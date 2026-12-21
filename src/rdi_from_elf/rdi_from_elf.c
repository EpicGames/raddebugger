// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

internal RDIM_BinarySectionList
e2r_rdi_binary_sections_from_elf_section_table(Arena *arena, String8 data, ELF_Bin *bin, ELF_Shdr64Array *shdrs)
{
  RDIM_BinarySectionList result = {0};
  U64 base_vaddr = elf_base_addr_from_bin(bin);
  for EachIndex(idx, shdrs->count)
  {
    // rjf: unpack section
    ELF_Shdr64 *src_section = &shdrs->v[idx];
    String8 name = elf_name_from_shdr64(data, bin, src_section);

    U64 voff_first = 0;
    U64 voff_opl   = 0;
    if((src_section->sh_flags & ELF_Shf_Alloc) && src_section->sh_size != 0 && src_section->sh_addr >= base_vaddr && src_section->sh_size <= max_U64 - src_section->sh_addr)
    {
      voff_first = src_section->sh_addr - base_vaddr;
      voff_opl   = voff_first + src_section->sh_size;
    }

    U64 foff_first = src_section->sh_offset;
    U64 foff_opl   = foff_first + src_section->sh_size;
    
    // rjf: map flags -> rdi
    RDI_BinarySectionFlags flags = RDI_BinarySectionFlag_Read;
    if(src_section->sh_flags & ELF_Shf_Write)     { flags |= RDI_BinarySectionFlag_Write; }
    if(src_section->sh_flags & ELF_Shf_ExecInstr) { flags |= RDI_BinarySectionFlag_Execute; }
    
    // rjf: make rdi section if not empty
    if(name.size != 0 || voff_opl != voff_first || foff_opl != foff_first)
    {
      RDIM_BinarySection *dst_section = rdim_binary_section_list_push(arena, &result);
      dst_section->name       = name;
      dst_section->flags      = flags;
      dst_section->voff_first = voff_first;
      dst_section->voff_opl   = voff_opl;
      dst_section->foff_first = foff_first;
      dst_section->foff_opl   = foff_opl;
    }
  }
  return result;
}

internal B32
e2r_symbol_is_code(ELF_Bin *bin, ELF_Symbol *symbol)
{
  B32         result = 0;
  ELF_Sym64  *raw    = &symbol->raw;
  ELF_SymBind bind   = ELF_ST_BIND(raw->st_info);
  ELF_SymType type   = ELF_ST_TYPE(raw->st_info);
  if (symbol->name_valid && symbol->name.size != 0 &&
      (bind == ELF_SymBind_Local || bind == ELF_SymBind_Global || bind == ELF_SymBind_Weak) &&
      (type == ELF_SymType_Func || type == ELF_SymType_GNU_IFunc ||
       (type == ELF_SymType_NoType && (bind == ELF_SymBind_Global || bind == ELF_SymBind_Weak))) &&
      raw->st_shndx != ELF_SectionIndex_Undef && raw->st_shndx < ELF_SectionIndex_LoReserve &&
      raw->st_shndx < bin->shdrs.count) {
    ELF_Shdr64 *section = &bin->shdrs.v[raw->st_shndx];
    U64         flags   = ELF_Shf_Alloc | ELF_Shf_ExecInstr;
    if ((section->sh_flags & flags) == flags && section->sh_size != 0 &&
        section->sh_size <= max_U64 - section->sh_addr && raw->st_value >= section->sh_addr) {
      U64 off = raw->st_value - section->sh_addr;
      result = off < section->sh_size && raw->st_size <= section->sh_size - off;
    }
  }
  return result;
}

internal void
e2r_add_public_procedures(Arena *arena, RDIM_BakeParams *params, U64 base_vaddr, E2R_SymbolSource *sources, U64 source_count)
{
  Temp scratch = scratch_begin(&arena, 1);

  // collect code symbols from both symbol tables and any separate debug file
  U64 capacity = 0;
  for EachIndex(i, source_count) { capacity += sources[i].symbols.count; }
  RDIM_SortKey *keys = push_array_no_zero(scratch.arena, RDIM_SortKey, capacity);
  U64 count = 0;
  for EachIndex(i, source_count)
  {
    E2R_SymbolSource *src = &sources[i];
    for EachIndex(idx, src->symbols.count)
    {
      ELF_Symbol *sym = &src->symbols.v[idx];
      if(sym->raw.st_value >= base_vaddr && e2r_symbol_is_code(src->bin, sym))
      {
        keys[count++] = (RDIM_SortKey){sym->raw.st_value - base_vaddr, sym};
      }
    }
  }
  keys = rdim_sort_key_array(scratch.arena, keys, count);

  // sort every concrete DWARF procedure range so a single sweep can exclude overlaps
  U64 range_count = 0;
  RDIM_SortKey *ranges = 0;
  for(U64 pass = 0; pass < 2; pass += 1)
  {
    if(pass) { ranges = push_array_no_zero(scratch.arena, RDIM_SortKey, range_count); }
    range_count = 0;
    for EachNode(un, RDIM_UnitChunkNode, params->units.first)
    {
      for EachIndex(i, un->count)
      {
        for EachNode(chunk, RDIM_SymbolChunkNode, un->v[i].procedures.first)
        {
          for EachIndex(idx, chunk->count)
          {
            RDIM_Scope *scope = chunk->v[idx].root_scope;
            if(!scope) { continue; }
            for EachNode(n, RDIM_Rng1U64Node, scope->voff_ranges.first)
            {
              if(pass) { ranges[range_count] = (RDIM_SortKey){n->v.min, &n->v}; }
              range_count += 1;
            }
          }
        }
      }
    }
  }
  ranges = rdim_sort_key_array(scratch.arena, ranges, range_count);

  RDIM_Unit *unit = 0;
  U64 range_idx = 0, covered_opl = 0;
  for(U64 i = 0; i < count;)
  {
    // one scope per address; prefer sized functions, then global over weak/local aliases
    U64 voff = keys[i].key;
    ELF_Symbol *sym = 0;
    U32 best_rank = 0;
    for(; i < count && keys[i].key == voff; i += 1)
    {
      ELF_Symbol *candidate = keys[i].val;
      ELF_SymBind bind = ELF_ST_BIND(candidate->raw.st_info);
      U32 rank = 8*(candidate->raw.st_size != 0) + 4*(ELF_ST_TYPE(candidate->raw.st_info) != ELF_SymType_NoType) +
                 2*(bind == ELF_SymBind_Global) + (bind == ELF_SymBind_Weak);
      if(!sym || rank > best_rank) { sym = candidate; best_rank = rank; }
    }

    // a zero-size label only identifies its exact address
    RDIM_Rng1U64 range = {voff, voff + Max(1, sym->raw.st_size)};
    while(range_idx < range_count && ranges[range_idx].key <= voff)
    {
      RDIM_Rng1U64 *r = ranges[range_idx].val;
      covered_opl = Max(covered_opl, r->max);
      range_idx += 1;
    }
    if(voff < covered_opl || (range_idx < range_count && ranges[range_idx].key < range.max)) { continue; }
    covered_opl = range.max;

    if(!unit)
    {
      unit = rdim_unit_chunk_list_push(arena, &params->units, 1);
      unit->unit_name = str8_lit("ELF symbols");
    }
    RDIM_Symbol *proc = rdim_symbol_chunk_list_push(arena, &unit->procedures, 256);
    RDIM_Scope *scope = rdim_scope_chunk_list_push(arena, &unit->scopes, 256);
    proc->name = proc->link_name = sym->name;
    proc->is_extern = ELF_ST_BIND(sym->raw.st_info) != ELF_SymBind_Local;
    proc->root_scope = scope;
    scope->symbol = proc;
    rdim_rng1u64_list_push(arena, &scope->voff_ranges, range);
    unit->scopes.scope_voff_count += 2;
    if(!params->infer_unit_vmap) { rdim_rng1u64_chunk_list_push(arena, &unit->voff_ranges, 256, range); }
  }
  scratch_end(scratch);
}
