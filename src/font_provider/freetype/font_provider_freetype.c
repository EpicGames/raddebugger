// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ rjf: Helpers

internal FP_FT_Font
fp_ft_font_from_handle(FP_Handle handle)
{
  FP_FT_Font result = {(FT_Face)handle.u64[0]};
  return result;
}

internal FP_Handle
fp_ft_handle_from_font(FP_FT_Font font)
{
  FP_Handle result = {(U64)font.face};
  return result;
}

////////////////////////////////
//~ rjf: Backend Implementations

fp_hook void
fp_init(void)
{
  Arena *arena = arena_alloc();
  fp_ft_state = push_array(arena, FP_FT_State, 1);
  fp_ft_state->arena = arena;
  FT_Init_FreeType(&fp_ft_state->library);
}

fp_hook FP_Handle
fp_font_open(String8 path)
{
  Temp scratch = scratch_begin(0, 0);
  String8 path_copy = push_str8_copy(scratch.arena, path);
  FP_FT_Font font = {0};
  FT_New_Face(fp_ft_state->library, (char *)path_copy.str, 0, &font.face);
  FP_Handle handle = fp_ft_handle_from_font(font);
  scratch_end(scratch);
  return handle;
}

fp_hook FP_Handle
fp_font_open_from_static_data_string(String8 *data_ptr)
{
  FP_FT_Font font = {0};
  FT_New_Memory_Face(fp_ft_state->library, data_ptr->str, (FT_Long)data_ptr->size, 0, &font.face);
  FP_Handle handle = fp_ft_handle_from_font(font);
  return handle;
}

fp_hook void
fp_font_close(FP_Handle handle)
{
  FP_FT_Font font = fp_ft_font_from_handle(handle);
  if(font.face != 0)
  {
    FT_Done_Face(font.face);
  }
}

fp_hook FP_Metrics
fp_metrics_from_font(FP_Handle handle)
{
  FP_FT_Font font = fp_ft_font_from_handle(handle);
  FP_Metrics result = {0};
  if(font.face != 0)
  {
    result.design_units_per_em = (F32)(font.face->units_per_EM);
    result.ascent              = (F32)font.face->ascender;
    result.descent             = -(F32)font.face->descender;
    result.line_gap            = (F32)(font.face->height - font.face->ascender + font.face->descender);
    result.capital_height      = (F32)(font.face->ascender);
  }
  return result;
}

fp_hook FP_RasterResult
fp_raster(Arena *arena, FP_Handle handle, F32 size, FP_RasterFlags flags, String8 string)
{
  ProfBeginFunction();
  FP_FT_Font font = fp_ft_font_from_handle(handle);
  FP_RasterResult result = {0};
  if(font.face != 0)
  {
    Temp scratch = scratch_begin(&arena, 1);
    
    //- rjf: unpack font
    FT_Face face = font.face;
    FT_Set_Pixel_Sizes(face, 0, (FT_UInt)((96.f/72.f) * size));
    S64 ascent = face->size->metrics.ascender >> 6;
    result.line_height = (face->size->metrics.height >> 6) + 1;
    String32 string32 = str32_from_8(scratch.arena, string);

    // measure the bitmap bounds in line coordinates, independently of pen advance
    Rng2S64 bounds = {0};
    B32 have_bitmap = 0;
    S64 pen_x = 0;
    for EachIndex(idx, string32.size)
    {
      if(FT_Load_Char(face, string32.str[idx], FT_LOAD_RENDER) != 0) { continue; }
      FT_GlyphSlot glyph = face->glyph;
      if(glyph->bitmap.width != 0 && glyph->bitmap.rows != 0)
      {
        S64 x = pen_x + glyph->bitmap_left;
        S64 y = ascent - glyph->bitmap_top;
        Rng2S64 box = r2s64p(x, y, x + glyph->bitmap.width, y + glyph->bitmap.rows);
        bounds = have_bitmap ? union_2s64(bounds, box) : box;
        have_bitmap = 1;
      }
      pen_x += glyph->advance.x >> 6;
    }
    result.advance = (F32)pen_x;

    // empty glyphs still advance the pen; leave room for the cache's two padding pixels
    Vec2S64 dim = dim_2s64(bounds);
    if(have_bitmap && dim.x <= max_S16-2 && dim.y <= max_S16-2 &&
       min_S16 <= bounds.x0 && bounds.x0 <= max_S16 &&
       min_S16 <= bounds.y0 && bounds.y0 <= max_S16)
    {
      U8 *atlas = push_array(arena, U8, dim.x*dim.y*4);
      result.atlas = atlas;
      result.atlas_dim = v2s16((S16)dim.x, (S16)dim.y);
      result.offset = v2s16((S16)bounds.x0, (S16)bounds.y0);
      pen_x = 0;
      for EachIndex(idx, string32.size)
      {
        if(FT_Load_Char(face, string32.str[idx], FT_LOAD_RENDER) != 0) { continue; }
        FT_GlyphSlot glyph = face->glyph;
        FT_Bitmap *bmp = &glyph->bitmap;
        S64 left = pen_x + glyph->bitmap_left - bounds.x0;
        S64 top = ascent - glyph->bitmap_top - bounds.y0;
        for(S64 row = 0; row < bmp->rows; row += 1)
        {
          S64 y = top + row;
          for(S64 col = 0; col < bmp->width; col += 1)
          {
            S64 x = left + col;
            if(0 <= x && x < dim.x && 0 <= y && y < dim.y)
            {
              U64 off = (y*dim.x + x)*4;
              atlas[off+0] = 255;
              atlas[off+1] = 255;
              atlas[off+2] = 255;
              atlas[off+3] = Max(atlas[off+3], bmp->buffer[row*bmp->pitch + col]);
            }
          }
        }
        pen_x += glyph->advance.x >> 6;
      }
    }
    scratch_end(scratch);
  }
  ProfEnd();
  return result;
}
