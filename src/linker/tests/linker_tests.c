// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// TODO:
//  [x] defer_duplicate_imp_link
//  [x] fold_two_funcs
//  [x] same_but_different
//  [x] fold_diamond
//  [x] cyclic_icf
//  [x] fold_with_largest_align
//  [ ] opt_ref_comdat_undef_section
//  [ ] opt_ref_weak_alias_comdat
//  [ ] reloc_apply_off_out_of_bounds
//  [ ] lib_member_reloc_apply_off_out_of_bounds
//  [ ] relocate_undefined_section_symbol

////////////////////////////////
// Def -> COFF

#define T_COFF_DefSetMachine(v)   &(COFF_MachineType){ COFF_MachineType_##v }
#define T_COFF_DefSetTimeStamp(v) &(COFF_TimeStamp){ v }
#define T_COFF_DefGetMachine(v)   (v ? *v : COFF_MachineType_X64)
#define T_COFF_DefGetTimeStamp(v) (v ? *v : 0)

typedef enum
{
  T_COFF_DefSymbol_Null,
  T_COFF_DefSymbol_Extern,
  T_COFF_DefSymbol_ExternFunc,
  T_COFF_DefSymbol_Static,
  T_COFF_DefSymbol_Secdef,
  T_COFF_DefSymbol_Associative,
  T_COFF_DefSymbol_Weak,
  T_COFF_DefSymbol_Abs,
  T_COFF_DefSymbol_Undef,
  T_COFF_DefSymbol_UndefFunc,
  T_COFF_DefSymbol_UndefSec,
  T_COFF_DefSymbol_Sect,
  T_COFF_DefSymbol_Common,
} T_COFF_DefSymbolType;

typedef struct
{
  T_COFF_DefSymbolType  type;
  char                 *name;
  char                 *section;
  char                 *head;
  char                 *associate;
  char                 *tag;
  U64                   value;
  U64                   size;
  COFF_ComdatSelectType selection;
  COFF_WeakExtType      characteristics;
  COFF_SymStorageClass  storage_class;
} T_COFF_DefSymbol;

#define T_COFF_DefSymbol_Abs(name_, value_, storage_class_, ...)  { .type = T_COFF_DefSymbol_Abs,        .name = name_, .value = value_, .storage_class = storage_class_,##__VA_ARGS__ }
#define T_COFF_DefSymbol_AbsExtern(name_, value_, ...)            T_COFF_DefSymbol_Abs(name_, value_, COFF_SymStorageClass_External, ## __VA_ARGS__)
#define T_COFF_DefSymbol_AbsStatic(name_, value_, ...)            T_COFF_DefSymbol_Abs(name_, value_, COFF_SymStorageClass_Static  , ## __VA_ARGS__)
#define T_COFF_DefSymbol_Associative(head_, associate_, ...)      { .type = T_COFF_DefSymbol_Associative, .head = head_, .associate = associate_                        , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Common(name_, size_, ...)                { .type = T_COFF_DefSymbol_Common,     .name = name_, .size = size_                                   , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Extern(name_, section_, value_, ...)     { .type = T_COFF_DefSymbol_Extern,     .name = name_, .section = section_, .value = value_            , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_ExternFunc(name_, section_, value_, ...) { .type = T_COFF_DefSymbol_ExternFunc, .name = name_, .section = section_, .value = value_            , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Secdef(section_, selection_, ...)        { .type = T_COFF_DefSymbol_Secdef, .section = section_, .selection = selection_                       , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Sect(name_, section_, ...)               { .type = T_COFF_DefSymbol_Sect,       .name = name_, .section = section_                             , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Static(name_, section_, value_, ...)     { .type = T_COFF_DefSymbol_Static,     .name = name_, .section = section_, .value = value_            , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Undef(name_, ...)                        { .type = T_COFF_DefSymbol_Undef,      .name = name_                                                  , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_UndefFunc(name_, ...)                    { .type = T_COFF_DefSymbol_UndefFunc,  .name = name_                                                  , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_UndefSec(name_, value_, ...)             { .type = T_COFF_DefSymbol_UndefSec,   .name = name_, .value = value_                                 , ## __VA_ARGS__ }
#define T_COFF_DefSymbol_Weak(name_, characteristics_, tag_, ...) { .type = T_COFF_DefSymbol_Weak,       .name = name_, .characteristics = characteristics_, .tag = tag_, ## __VA_ARGS__ }

#define T_COFF_DefReloc_SetType(v)  &(COFF_RelocType){ COFF_Reloc_##v }
#define T_COFF_DefReloc(type_, apply_off_, symbol_) { .type = T_COFF_DefReloc_SetType(type_), .apply_off = apply_off_, .symbol = symbol_ }
typedef struct
{
  COFF_RelocType *type;
  U64             apply_off;
  char           *symbol;
} T_COFF_DefReloc;

typedef struct
{
  char              *id;
  char              *name;
  String8            data;
  char              *flags;
  COFF_SectionFlags  raw_flags;
  T_COFF_DefReloc   *relocs;
} T_COFF_DefSection;

typedef struct
{
  COFF_MachineType  *machine;
  COFF_TimeStamp    *time_stamp;
  T_COFF_DefSection *sections;
  T_COFF_DefSymbol  *symbols;
  char             **directives;
  String8            path;
} T_COFF_DefObj;

typedef struct
{
  char              *dll;
  char              *name;
  COFF_ImportByType  import_by;
  COFF_ImportType    type;
  U64                hit_or_ordinal;
  COFF_TimeStamp    *time_stamp;
  COFF_MachineType  *machine;
} T_COFF_DefImport;

typedef struct
{
  char             *name;
  COFF_MachineType *machine;
  COFF_TimeStamp   *time_stamp;
} T_COFF_DefDllImport;

typedef enum
{
  T_COFF_DefLibMember_Null,
  T_COFF_DefLibMember_Obj,
  T_COFF_DefLibMember_Import,
  T_COFF_DefLibMember_DllImportStatic,
} T_COFF_DefLibMemberType;

typedef struct
{
  T_COFF_DefLibMemberType type;
  union {
    T_COFF_DefObj       obj;
    T_COFF_DefImport    import;
    T_COFF_DefDllImport dll_import;
  };
} T_COFF_DefLibMember;

typedef struct
{
  U16                  mode;
  B32                  emit_second_member;
  T_COFF_DefLibMember *members;
} T_COFF_DefLib;

typedef enum
{
  T_COFF_DefRootType_Null,
  T_COFF_DefRootType_Obj,
  T_COFF_DefRootType_Lib
} T_COFF_DefRootType;

typedef struct
{
  T_COFF_DefRootType type;
  union {
    T_COFF_DefObj obj;
    T_COFF_DefLib lib;
  };
} T_COFF_DefRoot;

internal COFF_ObjSection *
t_coff_from_def_require_section(HashTable *section_ht, String8 id)
{
  COFF_ObjSection *result = hash_table_search_string_raw(section_ht, id);
  AssertAlways(result != 0);
  return result;
}

internal COFF_ObjSymbol *
t_coff_from_def_require_symbol(HashTable *symbol_ht, String8 id)
{
  COFF_ObjSymbol *result = hash_table_search_string_raw(symbol_ht, id);
  AssertAlways(result != 0);
  return result;
}

internal COFF_SectionFlags
t_coff_section_flags_from_cstr(char *v)
{
  COFF_SectionFlags f = 0;
  for (char *p = v; p && *p; ++p) {
    switch (*p) {
    case 'r': f |= COFF_SectionFlag_MemRead; break;
    case 'w': f |= COFF_SectionFlag_MemWrite; break;
    case 'x': f |= COFF_SectionFlag_MemExecute; break;
    case ':': {
      char *type_begin = p + 1;
      char *type_end = type_begin;
      for (; *type_end && *type_end != '@'; ++type_end) {}
      String8 type = str8((U8 *)type_begin, (U64)(type_end - type_begin));
      if (str8_match(type, str8_lit("bss"), StringMatchFlag_CaseInsensitive)) {
        f |= COFF_SectionFlag_CntUninitializedData;
      } else if (str8_match(type, str8_lit("data"), StringMatchFlag_CaseInsensitive)) {
        f |= COFF_SectionFlag_CntInitializedData;
      } else if (str8_match(type, str8_lit("code"), StringMatchFlag_CaseInsensitive)) {
        f |= COFF_SectionFlag_CntCode;
      }
      p = type_end - 1;
    } break;
    case '@': {
      char *align_begin = p + 1;
      char *align_end = align_begin;
      for (; char_is_digit(*align_end, 10); ++align_end) {}
      AssertAlways(align_end > align_begin);
      U64 align = u64_from_str8(str8((U8 *)align_begin, (U64)(align_end - align_begin)), 10);
      COFF_SectionFlags align_flags = coff_section_flag_from_align_size(align);
      AssertAlways(align_flags != 0);
      f |= align_flags;
      p = align_end - 1;
    } break;
    default: AssertAlways(0 && "unknown flag"); break;
    }
  }
  return f;
}

internal String8
t_coff_from_def_obj(Arena *arena, T_COFF_DefObj obj)
{
  Temp scratch = scratch_begin(&arena, 1);
  HashTable *section_ht = hash_table_init(scratch.arena, 1000);
  HashTable *symbol_ht  = hash_table_init(scratch.arena, 1000);
  COFF_ObjWriter *writer = coff_obj_writer_alloc(T_COFF_DefGetTimeStamp(obj.time_stamp), T_COFF_DefGetMachine(obj.machine));

  // push sections
  for (T_COFF_DefSection *section = obj.sections; section && section->id != 0; ++section) {
    String8 id   = str8_cstring(section->id);
    String8 name = str8_cstring(section->name);
    if (hash_table_search_string_raw(section_ht, id) == 0) {
      COFF_SectionFlags flags = section->raw_flags;
      flags |= t_coff_section_flags_from_cstr(section->flags);
      COFF_ObjSection *sect = coff_obj_writer_push_section(writer, name, flags, section->data);
      hash_table_push_string_raw(scratch.arena, section_ht, id, sect);
    } else {
      AssertAlways(!"error: identifier is already reserved");
    }
  }

  // push directives
  for (char **dir = obj.directives; dir && *dir; ++dir) {
    coff_obj_writer_push_directive(writer, str8_cstring(*dir));
  }

  // push symbols
  for (T_COFF_DefSymbol *symbol = obj.symbols; symbol && symbol->type != 0; ++symbol) {
    String8 name      = str8_cstring(symbol->name);
    String8 section   = str8_cstring(symbol->section);
    String8 head      = str8_cstring(symbol->head);
    String8 associate = str8_cstring(symbol->associate);
    String8 tag       = str8_cstring(symbol->tag);

    COFF_ObjSymbol *ptr = 0;
    switch (symbol->type) {
    case T_COFF_DefSymbol_ExternFunc:  { ptr = coff_obj_writer_push_symbol_extern_func(writer, name, safe_cast_u32(symbol->value), t_coff_from_def_require_section(section_ht, section));                 } break;
    case T_COFF_DefSymbol_Extern:      { ptr = coff_obj_writer_push_symbol_extern     (writer, name, safe_cast_u32(symbol->value), t_coff_from_def_require_section(section_ht, section));                  } break;
    case T_COFF_DefSymbol_Static:      { ptr = coff_obj_writer_push_symbol_static     (writer, name, safe_cast_u32(symbol->value), t_coff_from_def_require_section(section_ht, section));                  } break;
    case T_COFF_DefSymbol_Secdef:      { ptr = coff_obj_writer_push_symbol_secdef     (writer, t_coff_from_def_require_section(section_ht, section), symbol->selection);                                   } break;
    case T_COFF_DefSymbol_Associative: { ptr = coff_obj_writer_push_symbol_associative(writer, t_coff_from_def_require_section(section_ht, head), t_coff_from_def_require_section(section_ht, associate)); } break;
    case T_COFF_DefSymbol_Weak:        { ptr = coff_obj_writer_push_symbol_weak       (writer, name, symbol->characteristics, t_coff_from_def_require_symbol(symbol_ht, tag));                             } break;
    case T_COFF_DefSymbol_Abs:         { ptr = coff_obj_writer_push_symbol_abs        (writer, name, safe_cast_u32(symbol->value), symbol->storage_class);                                                 } break;
    case T_COFF_DefSymbol_Undef:       { ptr = coff_obj_writer_push_symbol_undef      (writer, name);                                                                                                      } break;
    case T_COFF_DefSymbol_UndefFunc:   { ptr = coff_obj_writer_push_symbol_undef_func (writer, name);                                                                                                      } break;
    case T_COFF_DefSymbol_UndefSec:    { ptr = coff_obj_writer_push_symbol_undef_sect (writer, name, safe_cast_u32(symbol->value));                                                                        } break;
    case T_COFF_DefSymbol_Sect:        { ptr = coff_obj_writer_push_symbol_sect       (writer, name, t_coff_from_def_require_section(section_ht, section));                                                } break;
    case T_COFF_DefSymbol_Common:      { ptr = coff_obj_writer_push_symbol_common     (writer, name, safe_cast_u32(symbol->size));                                                                         } break;
    default: { InvalidPath; } break;
    }

    if (name.size != 0) {
      if (hash_table_search_string_raw(symbol_ht, name) == 0) {
        hash_table_push_string_raw(scratch.arena, symbol_ht, name, ptr);
      } else {
        AssertAlways(!"error: identifier is already reserved");
      }
    }
  }

  // push relocs
  for (T_COFF_DefSection *section = obj.sections; section && section->id != 0; ++section) {
    COFF_ObjSection *sect = t_coff_from_def_require_section(section_ht, str8_cstring(section->id));
    for (T_COFF_DefReloc *reloc = section->relocs; reloc && reloc->type != 0; ++reloc) {
      COFF_ObjSymbol *symbol = t_coff_from_def_require_symbol(symbol_ht, str8_cstring(reloc->symbol));
      coff_obj_writer_section_push_reloc(writer, sect, safe_cast_u32(reloc->apply_off), symbol, *reloc->type);
    }
  }

  String8 result = coff_obj_writer_serialize(arena, writer);
  coff_obj_writer_release(&writer);
  scratch_end(scratch);
  return result;
}

internal String8
t_coff_from_def_lib(Arena *arena, T_COFF_DefLib lib)
{
  COFF_LibWriter *writer = coff_lib_writer_alloc();
  COFF_TimeStamp time_stamp = 0;

  for (T_COFF_DefLibMember *member = lib.members; member && member->type != 0; ++member) {
    switch (member->type) {
    case T_COFF_DefLibMember_Obj:
    {
      T_COFF_DefObj obj  = member->obj;
      String8       path = obj.path.size == 0 ? push_str8f(arena, "member_%llu.obj", (U64)(member - lib.members)) : obj.path;
      String8       data = t_coff_from_def_obj(arena, obj);
      coff_lib_writer_push_obj(writer, path, data);
    } break;
    case T_COFF_DefLibMember_Import:
    {
      T_COFF_DefImport import = member->import;
      coff_lib_writer_push_import(writer,
                                  T_COFF_DefGetMachine(import.machine),
                                  T_COFF_DefGetTimeStamp(import.time_stamp),
                                  str8_cstring(import.dll),
                                  import.import_by,
                                  str8_cstring(import.name),
                                  safe_cast_u16(import.hit_or_ordinal),
                                  import.type);
    } break;
    case T_COFF_DefLibMember_DllImportStatic: {
      String8 dll_name          = str8_chop_last_dot(str8_cstring(member->dll_import.name));
      String8 null_import_debug = lnk_make_linker_debug_symbols(writer->arena, T_COFF_DefGetMachine(member->dll_import.machine));
      String8 import_entry_obj = pe_make_import_entry_obj(writer->arena,
                                                           dll_name,
                                                           T_COFF_DefGetTimeStamp(member->dll_import.time_stamp),
                                                           T_COFF_DefGetMachine(member->dll_import.machine),
                                                           null_import_debug);
      String8 null_import_obj = pe_make_null_import_descriptor_obj(writer->arena,
                                                                    T_COFF_DefGetTimeStamp(member->dll_import.time_stamp),
                                                                    T_COFF_DefGetMachine(member->dll_import.machine),
                                                                    null_import_debug);
      String8 null_thunk_obj = pe_make_null_thunk_data_obj(writer->arena,
                                                           dll_name,
                                                           T_COFF_DefGetTimeStamp(member->dll_import.time_stamp),
                                                           T_COFF_DefGetMachine(member->dll_import.machine),
                                                           null_import_debug);
      coff_lib_writer_push_obj(writer, dll_name, import_entry_obj);
      coff_lib_writer_push_obj(writer, dll_name, null_import_obj);
      coff_lib_writer_push_obj(writer, dll_name, null_thunk_obj);
    } break;
    case T_COFF_DefLibMember_Null: break;
    default: InvalidPath; break;
    }
  }

  String8 result = coff_lib_writer_serialize(arena, writer, time_stamp, lib.mode, lib.emit_second_member);
  coff_lib_writer_release(&writer);
  return result;
}

internal String8
t_coff_from_def_root(Arena *arena, T_COFF_DefRoot root)
{
  switch (root.type) {
  case T_COFF_DefRootType_Obj: return t_coff_from_def_obj(arena, root.obj);
  case T_COFF_DefRootType_Lib: return t_coff_from_def_lib(arena, root.lib);
  case T_COFF_DefRootType_Null: break;
  default: { NotImplemented; } break;
  }
  return str8_zero();
}

internal B32
t_write_def_obj(char *path, T_COFF_DefObj obj)
{
  Temp scratch = scratch_begin(0,0);
  B32 is_ok = t_write_file(str8_cstring(path), t_coff_from_def_obj(scratch.arena, obj));
  scratch_end(scratch);
  return is_ok;
}

internal B32
t_write_def_lib(char *path, T_COFF_DefLib lib)
{
  Temp scratch = scratch_begin(0,0);
  B32 is_ok = t_write_file(str8_cstring(path), t_coff_from_def_lib(scratch.arena, lib));
  scratch_end(scratch);
  return is_ok;
}

////////////////////////////////

internal String8
t_make_sec_defn_obj(Arena *arena, String8 payload)
{
  return t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "mysect", ".mysect", payload, .flags = "r:data@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("mysect", COFF_ComdatSelect_Null),
      {0}
    }
  });
}

internal String8
t_make_obj_with_directive(Arena *arena, String8 directive)
{
  String8 directive_cstr = push_cstr(arena, directive);
  return t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .directives = (char *[]){ (char *)directive_cstr.str, 0 }
  });
}

internal String8
t_make_entry_obj(Arena *arena)
{
  return t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]) {
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  });
}

internal B32
t_write_entry_obj(void)
{
  Temp scratch = scratch_begin(0,0);
  String8 obj   = t_make_entry_obj(scratch.arena);
  B32     is_ok = t_write_file(str8_lit("entry.obj"), obj);
  scratch_end(scratch);
  return is_ok;
}

////////////////////////////////

TEST(coff_writer_bigobj)
{
  // Exercise the standard-COFF boundary and an associative parent above 16 bits.
  U32 section_counts[] = {3, 0xfeff, 0xff00, 0x10002};
  for EachElement(case_idx, section_counts) {
    COFF_ObjWriter *writer = coff_obj_writer_alloc(0x12345678, COFF_MachineType_X64);

    U32 section_count = section_counts[case_idx];
    for (U32 i = 0; i < section_count - 2; i += 1) {
      coff_obj_writer_push_section(writer, str8_lit(".empty"), COFF_SectionFlag_LnkRemove, str8_zero());
    }

    COFF_SectionFlags  flags = COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead|COFF_SectionFlag_LnkCOMDAT;
    COFF_ObjSection   *head  = coff_obj_writer_push_section(writer, str8_lit(".long_head_section"), flags, str8_lit("head"));
    COFF_ObjSection   *assoc = coff_obj_writer_push_section(writer, str8_lit(".assoc"), flags, str8(push_array(arena, U8, 8), 8));
    coff_obj_writer_push_symbol_secdef(writer, head, COFF_ComdatSelect_Any);

    COFF_ObjSymbol *target    = coff_obj_writer_push_symbol_extern(writer, str8_lit("long_target_symbol"), 0, head);
    COFF_ObjSymbol *weak      = coff_obj_writer_push_symbol_weak(writer, str8_lit("weak"), COFF_WeakExt_SearchAlias, target);
    COFF_ObjSymbol *absolute  = coff_obj_writer_push_symbol_abs(writer, str8_lit("absolute"), 17, COFF_SymStorageClass_External);
    COFF_ObjSymbol *assoc_def = coff_obj_writer_push_symbol_associative(writer, assoc, head);
    COFF_ObjSymbol *undef     = coff_obj_writer_push_symbol_undef(writer, str8_lit("undef"));
    COFF_ObjSymbol *common    = coff_obj_writer_push_symbol_common(writer, str8_lit("common"), 32);

    coff_obj_writer_section_push_reloc_addr(writer, assoc, 0, weak);

    String8             data = coff_obj_writer_serialize(arena, writer);
    COFF_FileHeaderInfo info = coff_file_header_info_from_data(data);
    T_Ok(info.is_big_obj == (section_count > 0xfeff));
    T_Ok(info.section_count_no_null == section_count);
    T_Ok(info.symbol_size == (info.is_big_obj ? sizeof(COFF_Symbol32) : sizeof(COFF_Symbol16)));
    T_Ok(info.symbol_count == 10);

    String8           symbols       = str8_substr(data, info.symbol_table_range);
    String8           strings       = str8_substr(data, info.string_table_range);
    COFF_ParsedSymbol parsed_target = coff_parse_symbol(info, strings, symbols, target->idx);
    T_Ok(parsed_target.section_number == section_count - 1);
    T_Ok(str8_match(parsed_target.name, target->name, 0));

    COFF_ParsedSymbol     parsed_assoc = coff_parse_symbol(info, strings, symbols, assoc_def->idx);
    U32                   parent       = 0;
    COFF_ComdatSelectType selection    = 0;
    coff_parse_secdef(parsed_assoc, info.is_big_obj, &selection, &parent, 0, 0);
    T_Ok(parsed_assoc.section_number == section_count);
    T_Ok(selection == COFF_ComdatSelect_Associative && parent == section_count - 1);

    COFF_ParsedSymbol   parsed_weak = coff_parse_symbol(info, strings, symbols, weak->idx);
    COFF_SymbolWeakExt *weak_aux    = coff_parse_weak_tag(parsed_weak, info.is_big_obj);
    T_Ok(weak_aux->tag_index == target->idx && weak_aux->characteristics == COFF_WeakExt_SearchAlias);

    COFF_ParsedSymbol parsed_absolute = coff_parse_symbol(info, strings, symbols, absolute->idx);
    T_Ok(parsed_absolute.section_number == COFF_Symbol_AbsSection32 && parsed_absolute.value == 17);
    T_Ok(coff_parse_symbol(info, strings, symbols, undef->idx).section_number == COFF_Symbol_UndefinedSection);

    COFF_ParsedSymbol parsed_common = coff_parse_symbol(info, strings, symbols, common->idx);
    T_Ok(parsed_common.section_number == COFF_Symbol_UndefinedSection && parsed_common.value == 32);

    COFF_SectionHeader *sections = (COFF_SectionHeader *)(data.str + info.section_table_range.min);
    COFF_Reloc         *reloc    = (COFF_Reloc *)(data.str + sections[section_count - 1].relocs_foff);
    T_Ok(sections[section_count - 1].reloc_count == 1 && reloc->isymbol == weak->idx);
    T_Ok(t_write_file(str8f(arena, "writer_%u.obj", section_count), data));

    coff_obj_writer_release(&writer);
  }
}

TEST(machine_compat_check)
{
  // unknown.obj
  T_Ok(t_write_def_obj("unknown.obj", (T_COFF_DefObj){
    .machine = &(COFF_MachineType){ COFF_MachineType_Unknown },
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("unknown"), .flags = "rw:data" },
      {0}
    }
  }));

  // x64.obj
  T_Ok(t_write_def_obj("x64.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("x64"), .flags = "rw:data" },
      {0}
    }
  }));

  // entry.obj
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  // arm64.obj
  T_Ok(t_write_def_obj("arm64.obj", (T_COFF_DefObj){
    .machine = &(COFF_MachineType){ COFF_MachineType_Arm64 },
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("arm64"), .flags = "rw:data" },
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe entry.obj unknown.obj x64.obj");
  T_Ok(g_last_exit_code == 0);

  // test objs with conflicting machines
  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe entry.obj unknown.obj x64.obj arm64.obj");
  T_Ok(g_last_exit_code != 0);

  // check /MACHINE switch
  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe /machine:amd64 arm64.obj entry.obj");
  T_Ok(g_last_exit_code != 0);
}

TEST(simple_link_test)
{
  U8 text_payload[] = { 0xC3 };

  String8 main_obj;
  {
    main_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "text", ".text", str8_array_fixed(text_payload), .flags = "rx:code" },
        { "data", ".data", str8_lit("qwe"), .flags = "rw:data" },
        { "zero", ".zero", str8(0, 5), .flags = "rw:bss" },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Extern("my_entry", "text", 0),
        {0}
      }
    });
  }

  String8 main_obj_name = str8_lit("main.obj");
  T_Ok(t_write_file(main_obj_name, main_obj));

  int file_align = 512;
  int virt_align = 4096;
  String8 out_name = str8_lit("a.exe");
  t_invoke_linkerf("/entry:my_entry /subsystem:console /fixed /filealign:%d /align:%d /out:%S %S", file_align, virt_align, out_name, main_obj_name);
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, out_name);
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  T_Ok(!pe.is_pe32);
  T_Ok(pe.section_count == 3);
  T_Ok(pe.arch == Arch_x64);
  T_Ok(pe.subsystem == PE_WindowsSubsystem_WINDOWS_CUI);
  T_Ok(pe.virt_section_align == virt_align);
  T_Ok(pe.file_section_align == file_align);
  T_Ok(pe.symbol_count == 0);
  T_Ok(pe.data_dir_count == PE_DataDirectoryIndex_COUNT);

  // check section alignment
  for EachIndex(sect_idx, pe.section_count) {
    COFF_SectionHeader *sect_header = &section_table[sect_idx];
    T_Ok(AlignPadPow2(sect_header->fsize, file_align) == 0);
    T_Ok(AlignPadPow2(sect_header->voff, virt_align) == 0);
  }

  COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(text_section != 0);
  T_Ok(text_section->foff == file_align);
  T_Ok(pe.entry_point == text_section->voff);

  COFF_SectionHeader *data_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(data_section != 0);

  COFF_SectionHeader *zero_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".zero"));
  T_Ok(zero_section != 0);

  String8 text_data = str8_substr(exe, rng_1u64(text_section->foff, text_section->foff + text_section->vsize));
  T_Ok(str8_match(text_data, str8_array_fixed(text_payload), 0));

  PE_OptionalHeader32Plus *opt = str8_deserial_get_raw_ptr(exe, pe.optional_header_off, sizeof(*opt));
  T_Ok(opt->sizeof_code == text_section->fsize);
  T_Ok(opt->sizeof_inited_data == data_section->fsize);
  T_Ok(opt->sizeof_uninited_data == 0x200);
  T_Ok(opt->code_base == 0x1000);
  T_Ok(opt->image_base == 0x140000000);
  T_Ok(opt->major_os_ver == 6);
  T_Ok(opt->minor_os_ver == 0);
  T_Ok(opt->major_img_ver == 0);
  T_Ok(opt->minor_img_ver == 0);
  T_Ok(opt->major_subsystem_ver == 6);
  T_Ok(opt->minor_subsystem_ver == 0);
  T_Ok(opt->win32_version_value == 0);
  T_Ok(opt->sizeof_image == 0x4000);
  T_Ok(opt->sizeof_headers == 0x200);
  T_Ok(opt->dll_characteristics == 0x8120);
  T_Ok(opt->loader_flags == 0);
}

TEST(entry_point)
{
  // Give the user entry, CRT startup, and custom entry distinct offsets so that
  // the PE header tells us which symbol was selected, including CRT redirection.
  struct {
    char *user_entry;
    char *crt_entry;
  } entries[] = {
    { "main",     "mainCRTStartup"     },
    { "wmain",    "wmainCRTStartup"    },
    { "WinMain",  "WinMainCRTStartup"  },
    { "wWinMain", "wWinMainCRTStartup" },
    { "DllMain",  "_DllMainCRTStartup" },
  };
  for EachElement(i, entries) {
    T_COFF_DefObj obj = {
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "text", ".text", str8_lit_comp("\xc3\xc3\xc3"), .flags = "rx:code@1" },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_ExternFunc(entries[i].user_entry, "text", 0),
        T_COFF_DefSymbol_ExternFunc(entries[i].crt_entry, "text", 1),
        T_COFF_DefSymbol_ExternFunc("custom_entry", "text", 2),
        {0}
      }
    };
    T_Ok(t_write_def_obj((char *)str8f(arena, "%s.obj", entries[i].user_entry).str, obj));
    T_Ok(t_write_def_lib((char *)str8f(arena, "%s.lib", entries[i].user_entry).str, (T_COFF_DefLib){
      .members = (T_COFF_DefLibMember[]){
        { .type = T_COFF_DefLibMember_Obj, .obj = obj },
        {0}
      }
    }));
  }

  // Keep a real input section even when no startup object is needed.
  T_Ok(t_write_def_obj("data.obj", (T_COFF_DefObj){
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("data"), .flags = "rw:data" },
      {0}
    }
  }));
  T_Ok(t_write_def_obj("crt.obj", (T_COFF_DefObj){
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("mainCRTStartup", "text", 0),
      {0}
    }
  }));

  // /NOENTRY must not extract this member just to resolve DLL startup. Without /NOENTRY,
  // the missing dependency proves that the member was extracted.
  T_Ok(t_write_def_lib("bad_startup.lib", (T_COFF_DefLib){
    .members = (T_COFF_DefLibMember[]){
      { .type = T_COFF_DefLibMember_Obj, .obj = {
        .sections = (T_COFF_DefSection[]){
          { "text", ".text", str8_lit_comp("\xe8\0\0\0\0\xc3"), .flags = "rx:code@1",
            .relocs = (T_COFF_DefReloc[]){
              T_COFF_DefReloc(X64_Rel32, 1, "missing_dependency"),
              {0}
            }
          },
          {0}
        },
        .symbols = (T_COFF_DefSymbol[]){
          T_COFF_DefSymbol_ExternFunc("_DllMainCRTStartup", "text", 0),
          T_COFF_DefSymbol_UndefFunc("missing_dependency"),
          {0}
        }
      } },
      {0}
    }
  }));

  struct {
    char                *options;
    char                *inputs;
    PE_WindowsSubsystem  subsystem;
    S32                  entry_off; // -1 means no entry point.
    LNK_ErrorCode        error;
  } cases[] = {
    // Explicit /ENTRY bypasses CRT redirection and overrides default startup.
    { "/subsystem:console /entry:custom_entry", "main.obj",    PE_WindowsSubsystem_WINDOWS_CUI, 2 },
    { "/subsystem:console /entry:main",         "main.obj",    PE_WindowsSubsystem_WINDOWS_CUI, 0 },
    { "/entry:main",                            "main.obj",    PE_WindowsSubsystem_WINDOWS_CUI, 0 },
    { "/dll /entry:custom_entry",               "DllMain.obj", PE_WindowsSubsystem_WINDOWS_GUI, 2 },
    { "/subsystem:console /entry:custom_entry", "main.lib",    PE_WindowsSubsystem_WINDOWS_CUI, 2 },

    // Infer the subsystem and redirect each user entry to its CRT startup.
    { "",                   "main.obj",     PE_WindowsSubsystem_WINDOWS_CUI, 1 },
    { "",                   "wmain.obj",    PE_WindowsSubsystem_WINDOWS_CUI, 1 },
    { "",                   "WinMain.obj",  PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "",                   "wWinMain.obj", PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/subsystem:console", "main.obj",     PE_WindowsSubsystem_WINDOWS_CUI, 1 },
    { "/subsystem:console", "wmain.obj",    PE_WindowsSubsystem_WINDOWS_CUI, 1 },
    { "/subsystem:windows", "WinMain.obj",  PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/subsystem:windows", "wWinMain.obj", PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/subsystem:console", "crt.obj",      PE_WindowsSubsystem_WINDOWS_CUI, 0 },

    // Resolve startup from a library, or use the default DLL entry/subsystem.
    { "/subsystem:console",                           "main.lib",     PE_WindowsSubsystem_WINDOWS_CUI, 1 },
    { "/subsystem:console /entry:wmainCRTStartup",    "wmain.lib",    PE_WindowsSubsystem_WINDOWS_CUI, 1 },
    { "/subsystem:windows",                           "WinMain.lib",  PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/subsystem:windows /entry:wWinMainCRTStartup", "wWinMain.lib", PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/dll",                                         "DllMain.obj",  PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/dll",                                         "DllMain.lib",  PE_WindowsSubsystem_WINDOWS_GUI, 1 },
    { "/dll /subsystem:console",                      "DllMain.obj",  PE_WindowsSubsystem_WINDOWS_CUI, 1 },

    // /NOENTRY leaves a zero RVA even when default startup symbols are available.
    { "/dll /noentry",                    "",                PE_WindowsSubsystem_WINDOWS_GUI, -1 },
    { "/noentry /dll",                    "",                PE_WindowsSubsystem_WINDOWS_GUI, -1 },
    { "/dll /noentry",                    "DllMain.obj",     PE_WindowsSubsystem_WINDOWS_GUI, -1 },
    { "/dll /noentry",                    "DllMain.lib",     PE_WindowsSubsystem_WINDOWS_GUI, -1 },
    { "/dll /noentry",                    "bad_startup.lib", PE_WindowsSubsystem_WINDOWS_GUI, -1 },
    { "/dll /noentry /subsystem:console", "",                PE_WindowsSubsystem_WINDOWS_CUI, -1 },

    // Match LINK: the last /ENTRY or /NOENTRY wins, including undefined entries.
    { "/dll /entry:custom_entry /noentry",       "DllMain.obj", PE_WindowsSubsystem_WINDOWS_GUI, -1 },
    { "/dll /noentry /entry:custom_entry",       "DllMain.obj", PE_WindowsSubsystem_WINDOWS_GUI,  2 },
    { "/dll /entry:missing_entry /noentry",      "",            PE_WindowsSubsystem_WINDOWS_GUI, -1, LNK_Error_UnresolvedSymbol },
    { "/dll /noentry /entry:missing_entry",      "",            0,                               -1, LNK_Error_UnresolvedSymbol },
    { "/noentry /subsystem:console /entry:main", "main.obj",    PE_WindowsSubsystem_WINDOWS_CUI,  0 },

    // Missing startup, unresolved explicit entry, and invalid /NOENTRY usage.
    { "/subsystem:console",                      "",                0, 0, LNK_Error_EntryPoint            },
    { "/dll",                                    "",                0, 0, LNK_Error_EntryPoint            },
    { "/subsystem:console /entry:missing_entry", "main.obj",        0, 0, LNK_Error_UnresolvedSymbol      },
    { "/dll",                                    "bad_startup.lib", 0, 0, LNK_Error_UnresolvedSymbol      },
    { "/noentry /subsystem:console",             "",                0, 0, LNK_Error_IncomatibleCmdOptions },
    { "/subsystem:console /entry:main /noentry", "main.obj",        0, 0, LNK_Error_IncomatibleCmdOptions },
  };

  for EachElement(i, cases) {
    String8 out_name = str8f(arena, "entry_%u.dll", i);
    test_outf("entry configuration %u: %s data.obj %s\n", i, cases[i].options, cases[i].inputs);
    T_Ok(t_invoke_linkerf("/machine:x64 /nod /manifest:no /opt:ref /opt:noicf /out:%S %s data.obj %s", out_name, cases[i].options, cases[i].inputs));

    if (cases[i].error) {
      T_Ok(g_last_exit_code != 0);
      
      if (t_id_linker() == Linker_radlink) {
        T_Ok(g_last_exit_code == cases[i].error);
      }
    } else {
      T_Ok(g_last_exit_code == 0);

      String8    image = t_read_file(arena, out_name);
      PE_BinInfo pe    = pe_bin_info_from_data(arena, image);
      T_Ok(pe.arch == Arch_x64);
      T_Ok(pe.subsystem == cases[i].subsystem);

      if (cases[i].entry_off < 0) {
        T_Ok(pe.entry_point == 0);
      } else {
        COFF_SectionHeader *sections = (COFF_SectionHeader *)str8_substr(image, pe.section_table_range).str;
        String8             strings  = str8_substr(image, pe.string_table_range);
        COFF_SectionHeader *text     = coff_section_header_from_name(strings, sections, pe.section_count, str8_lit(".text"));
        T_Ok(text);
        T_Ok(pe.entry_point == text->voff + cases[i].entry_off);
      }
    }
  }
}

TEST(map)
{
  T_Ok(t_write_def_obj("map.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("map_entry", "text", 0),
      T_COFF_DefSymbol_Static("map_local", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/entry:map_entry /subsystem:console /out:mapped.exe /map:explicit.map map.obj");
  T_Ok(g_last_exit_code == 0);

  String8 map = t_read_file(arena, str8_lit("explicit.map"));
  T_Ok(str8_find_needle(map, 0, str8_lit(" Timestamp is "), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit(" Preferred load address is "), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit(" Start         Length     Name                   Class"), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit(" Publics by Value"), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit("map_entry"), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit(" entry point at"), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit(" Static symbols"), 0) < map.size);
  T_Ok(str8_find_needle(map, 0, str8_lit("map_local"), 0) < map.size);

  t_invoke_linkerf("/entry:map_entry /subsystem:console /out:default.exe /map map.obj");
  T_Ok(g_last_exit_code == 0);
  T_Ok(t_read_file(arena, str8_lit("default.map")).size > 0);

  t_invoke_linkerf("/entry:map_entry /subsystem:console /out:collision.exe /map:collision.exe map.obj");
  T_Ok(g_last_exit_code != 0);
}


TEST(out_of_bounds_section_number)
{
  // bad.obj
  {
    String8 obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "foo", ".foo", str8_lit("foo"), .flags = "rw:data" },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Extern("foo", "foo", 0),
        {0}
      }
    });
    {
      COFF_FileHeaderInfo header = coff_file_header_info_from_data(obj);
      String8 string_table = str8_substr(obj, header.string_table_range);
      String8 symbol_table = str8_substr(obj, header.symbol_table_range);
      COFF_ParsedSymbol symbol = coff_parse_symbol(header, string_table, symbol_table, 0);
      COFF_Symbol16 *symbol16 = symbol.raw_symbol;
      symbol16->section_number = 123;
    }
    T_Ok(t_write_file(str8_lit("bad.obj"), obj));
  }

  // entry.obj
  {
    String8 obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        {
          "text", ".text",
          str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00\xC3"),
          .flags = "rx:code",
          .relocs = (T_COFF_DefReloc[]){
            T_COFF_DefReloc(X64_Addr32Nb, 0, "foo"),
            {0}
          }
        },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Extern("entry", "text", 0),
        T_COFF_DefSymbol_Undef("foo"),
        {0}
      }
    });
    T_Ok(t_write_file(str8_lit("entry.obj"), obj));
  }

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj bad.obj");
  T_Ok(g_last_exit_code != 0);
}


TEST(merge)
{
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "test", ".test", str8_lit("hello, world"), .flags = "rw:data" },
      {0}
    }
  }));

  T_Ok(t_write_entry_obj());

  // circular merge
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.test=.test entry.obj test.obj");
  T_Ok(g_last_exit_code != 0);

  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_CircularMerge);
  }

  // circular merge with extra link
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.test=.data /merge:.data=.test entry.obj test.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_CircularMerge);
  }

  // merge with non-defined section
  {
    g_last_exit_code;

    t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.test=.qwe entry.obj test.obj");
    T_Ok(g_last_exit_code == 0);

    // make sure linker created .qwe and merged .test into it
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".qwe"));
    T_Ok(sect != 0);
    T_Ok(sect->flags == PE_DATA_SECTION_FLAGS);
    String8 qwe = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(qwe, str8_lit("hello, world"),0));
  }

  // illegal merge with .reloc
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.test=.reloc entry.obj test.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_IllegalSectionMerge);
  }

  // illegal merge with .rsrc
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.test=.rsrc entry.obj test.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_IllegalSectionMerge);
  }

  // merge non-defined section with defined section
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.qwe=.test entry.obj test.obj");
  T_Ok(g_last_exit_code == 0);

  // merged contribution groups retain lexical order
  {
    T_Ok(t_write_def_obj("order.obj", (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "a", ".a$m", str8_lit_comp("a"), .flags = "rw:data@1" },
        { "z", ".z$m", str8_lit_comp("z"), .flags = "rw:data@1" },
        {0}
      }
    }));

    t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.a=.z entry.obj order.obj");
    T_Ok(g_last_exit_code == 0);

    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".z"));
    T_Ok(sect != 0);
    String8 data = str8_substr(exe, rng_1u64(sect->foff, sect->foff + 2));
    T_Ok(str8_match(data, str8_lit("az"), 0));
  }

  // merge .test -> .qwe -> .data
  {
    t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /merge:.test=.qwe /merge:.qwe=.data entry.obj test.obj");
    T_Ok(g_last_exit_code == 0);

    // make sure linker merged .test into .data
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".data"));
    T_Ok(sect != 0);
    T_Ok(sect->flags == PE_DATA_SECTION_FLAGS);
    String8 data = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("hello, world"),0));
  }
}

TEST(section_directive_read_only_grouped_section)
{
  T_Ok(t_write_entry_obj());

  T_Ok(t_write_def_obj("prot.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "prot_a",   "prot$a",   str8_lit_comp("A"),   .flags = "rw:data@1" },
      { "prot_mem", "prot$mem", str8_lit_comp("mem"), .flags = "rw:data@1" },
      { "prot_z",   "prot$z",   str8_lit_comp("Z"),   .flags = "rw:data@1" },
      {0}
    },
    .directives = (char *[]){ "/SECTION:prot,R", 0 },
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj prot.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("prot"));
  T_Ok(sect != 0);
  T_Ok(sect->flags == (COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead));
}

TEST(section_directive_align_grouped_section)
{
  if (t_id_linker() != Linker_radlink) { return; }

  T_Ok(t_write_entry_obj());

  T_Ok(t_write_def_obj("prot.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "prot_mem", "prot$mem", str8_lit_comp("mem"), .flags = "rw:data@1" },
      {0}
    },
    .directives = (char *[]){ "/SECTION:prot,R,ALIGN=8192", 0 },
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj prot.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("prot"));
  T_Ok(sect != 0);
  T_Ok(sect->flags == (COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead|COFF_SectionFlag_Align8192Bytes));
}

TEST(link_undef)
{
  T_Ok(t_write_def_obj("undef.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("undef"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00\xC3"),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "undef"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("undef"),
      {0}
    }
  }));

  // try linking unresolved symbol and see if linker picks up on that
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj undef.obj");
  T_Ok(g_last_exit_code == LNK_Error_UnresolvedSymbol);
}

TEST(link_unref_undef)
{
  T_Ok(t_write_def_obj("undef.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("undef"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  // try linking unreferenced unresolved symbol, this must link
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj undef.obj");
  T_Ok(g_last_exit_code != 0);
}

TEST(weak_lib_vs_weak_lib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from a.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x111;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_lib_vs_weak_nolib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_lib_vs_weak_alias)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchAlias, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol);
}

TEST(weak_lib_vs_weak_antidep)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from a.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_alias_vs_weak_alias)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("qwe", 0x111),
      T_COFF_DefSymbol_Weak("sym", COFF_WeakExt_SearchAlias, "qwe"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("ewq", 0x222),
      T_COFF_DefSymbol_Weak("sym", COFF_WeakExt_SearchAlias, "ewq"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "sym"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("sym"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol);
}

TEST(weak_alias_vs_weak_lib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00"
          "\xC3"
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchAlias, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_alias_vs_weak_nolib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00"
          "\xC3"
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchAlias, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_alias_vs_weak_antidep)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "q"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00"
          "\xC3"
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchAlias, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_nolib_vs_weak_nolib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_nolib_vs_weak_lib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_nolib_vs_weak_alias)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchAlias, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol);
}

TEST(weak_nolib_vs_weak_antidep)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_antidep_vs_weak_antidep)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "e"),
      {0}
    }
  }));

  // linker must pick weak symbol from a.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x111;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }

  // linker must pick weak symbol from entry.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_antidep_vs_weak_nolib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_NoLibrary, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_antidep_vs_weak_lib)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                       "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x222;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_antidep_vs_weak_alias)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("q", 0x111),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchAlias, "q"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                                          "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 3, "w"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_AbsExtern("e", 0x222),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_AntiDependency, "e"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text_sect != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));
    String8 imm       = str8_substr(text_data, rng_1u64(3, 7));
    U32 expected = 0x111;
    T_Ok(str8_match(imm, str8_struct(&expected), 0));
  }
}

TEST(weak_vs_common)
{
  T_Ok(t_write_def_obj("weak.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "a", ".a", str8_lit("a"), .flags = "rw:data" }, {0} },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Static("_a", "a", 0),
      T_COFF_DefSymbol_Weak("w", COFF_WeakExt_SearchLibrary, "_a"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("common.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Common("w", 2),  {0} }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "w"), {0} }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("w"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe common.obj weak.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe weak.obj common.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *bss = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".bss"));
  T_Ok(bss);
  T_Ok(bss->fsize == 0);
  T_Ok(bss->vsize == 2);
}

TEST(abs_vs_weak)
{
  U32 abs_value   = 0x123;
  U8  text_code[] = { 0x48, 0xb8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC3 };

  T_Ok(t_write_def_obj("abs.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("foo", abs_value),
      {0},
    }
  }));

  T_Ok(t_write_def_obj("text.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "mydata", ".mydata", str8_lit("mydata"), .flags = "rx:code@1" },
      {
        "text", ".text", str8_array_fixed(text_code), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 2, "foo"),
          {0},
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("mydata", "mydata", 0),
      T_COFF_DefSymbol_Weak("foo", COFF_WeakExt_NoLibrary, "mydata"),
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe abs.obj text.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe text.obj abs.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(text_section != 0);

  String8 text_data = str8_substr(exe, rng_1u64(text_section->foff, text_section->foff + text_section->fsize));
  String8 inst      = str8_prefix(text_data, 2);
  T_Ok(str8_match(inst, str8_array(text_code, 2), 0));

  String8 imm          = str8_prefix(str8_skip(text_data, 2), 8);
  U64     expected_imm = abs_value;
  T_Ok(str8_match(imm, str8_struct(&expected_imm), 0));
}

TEST(abs_vs_regular)
{
  String8 shared_symbol_name = str8_lit("foo");

  U8 regular_payload[] = { 0xC0, 0xFF, 0xEE };
  String8 regular_obj_name = str8_lit("regular.obj");

  T_Ok(t_write_def_obj("regular.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "data", ".data", str8_array_fixed(regular_payload), .flags = "rw:data" }, {0}, },
    .symbols  = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern("foo", "data", 0), {0}, }
  }));

  String8 abs_obj_name = str8_lit("abs.obj");
  T_Ok(t_write_def_obj("abs.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_AbsExtern("foo", 0x1234), {0}, }
  }));

  U8 entry_text[] = { 
    0x48, 0xC7, 0xC0, 0x00, 0x00, 0x00, 0x00, // mov rax, $imm
    0xC3 // ret
  };
  String8 entry_obj_name = str8_lit("entry.obj");
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "foo"),
          {0},
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      T_COFF_DefSymbol_Undef("foo"),
      {0},
    }
  }));

  // TODO: validate that linker issues multiply defined symbol error
  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe abs.obj regular.obj entry.obj");
  // linker should complain about multiply defined symbol
  T_Ok(g_last_exit_code != 0);

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe regular.obj abs.obj entry.obj");
  // linker should complain even in case regular is before abs
  T_Ok(g_last_exit_code != 0);
}

TEST(abs_vs_common)
{
  String8 shared_symbol_name = str8_lit("foo");

  String8 common_obj_name = str8_lit("common.obj");

  T_Ok(t_write_def_obj("common.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Common("foo", 321), {0}, }
  }));

  String8 abs_obj_name = str8_lit("abs.obj");
  T_Ok(t_write_def_obj("abs.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_AbsExtern("foo", 0x1234), {0}, }
  }));

  U8 entry_text[] = { 0xC3 };
  String8 entry_obj_name = str8_lit("entry.obj");
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "text", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" }, {0}, },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern("my_entry", "text", 0), {0}, }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe abs.obj common.obj entry.obj");
  if (g_last_exit_code == 0) {
    // TODO: validate that linker issues multiply defined symbol error
    t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe common.obj abs.obj entry.obj");
    if (t_id_linker() == Linker_radlink) {
      T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol);
    } else {
      T_Ok(g_last_exit_code != 0);
    }
  }
}

TEST(abs_vs_abs)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_AbsExtern("foo", 'a'), {0}, },
  }));
  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_AbsExtern("foo", 'b'), {0}, },
  }));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol);
}

TEST(undef_weak_lib)
{
  T_Ok(t_write_def_obj("weak.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsExtern("b", 0xc3000000),
      T_COFF_DefSymbol_Weak("a", COFF_WeakExt_SearchLibrary, "b"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "a"), {0} }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("a"),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0},
    }
  }));

  // undefined symbol must always replace weak symbol with search library
  t_invoke_linkerf("/subsystem:console /out:a.exe /entry:entry entry.obj weak.obj");
  T_Ok(g_last_exit_code == LNK_Error_UnresolvedSymbol);
}

TEST(undef_weak_search_alias)
{
  Temp scratch = scratch_begin(0,0);

  T_Ok(t_write_def_obj("weak.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "data", ".data", str8_lit_comp("\xde\xad\xbe\xef"), .flags = "rw:data" }, {0} },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("ptr"),
      T_COFF_DefSymbol_Weak("foo", COFF_WeakExt_SearchAlias, "ptr"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("ptr.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("entry"),
      T_COFF_DefSymbol_Weak("ptr", COFF_WeakExt_SearchAlias, "entry"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("undef.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rw:data",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "foo"), {0} }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Undef("foo"), {0} }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" }, {0} },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern("entry", "text", 0), {0} }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe weak.obj entry.obj ptr.obj undef.obj");
  T_Ok(g_last_exit_code == 0);
}

TEST(weak_cycle)
{
  String8 ab_obj_name = str8_lit("ab.obj");

  T_Ok(t_write_def_obj("ab.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("B"),
      T_COFF_DefSymbol_Weak("A", COFF_WeakExt_SearchAlias, "B"),
      {0},
    }
  }));

  String8 ba_obj_name = str8_lit("ba.obj");
  T_Ok(t_write_def_obj("ba.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("A"),
      T_COFF_DefSymbol_Weak("B", COFF_WeakExt_SearchAlias, "A"),
      {0},
    }
  }));

  String8 entry_obj_name = str8_lit("entry.obj");
  U8 entry_payload[] = { 0xC3 };
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "text", ".text", str8_array_fixed(entry_payload), .flags = "rx:code@1" }, {0} },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern("my_entry", "text", 0), {0} }
  }));

  U64 timeout = now_time_us() + 3 * 1000 * 1000; // give a generous 3 seconds
  t_invoke_linker_timeoutf(timeout, "/subsystem:console /entry:my_entry %S %S %S", entry_obj_name, ab_obj_name, ba_obj_name);
}

TEST(weak_tag)
{
  U32     weak_tag_expected_value = 0x12345678;
  String8 weak_tag_obj_name       = str8_lit("weak_tag.obj");

  T_Ok(t_write_def_obj("weak_tag.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rw:data",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32, 0, "strong_second"), {0} }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsStatic("abs", weak_tag_expected_value),
      T_COFF_DefSymbol_Weak("strong_first", COFF_WeakExt_SearchAlias, "abs"),
      T_COFF_DefSymbol_Weak("strong_second", COFF_WeakExt_SearchAlias, "strong_first"),
      {0}
    }
  }));

  String8 entry_name     = str8_lit("my_entry");
  U8      entry_text[]   = { 0xC3 };
  String8 entry_obj_name = str8_lit("entry.obj");
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){ { "text", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" }, {0} },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern((char *)entry_name.str, "text", 0), {0} }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe %S %S", weak_tag_obj_name, entry_obj_name);
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  String8             data          = str8_substr(exe, rng_1u64(data_section->foff, data_section->foff + data_section->vsize));
  T_Ok(data_section);
  T_Ok(data_section->vsize == 4);
  T_Ok(str8_match(data, str8_struct(&weak_tag_expected_value), 0));
}

TEST(undef_section)
{
  U8 payload[] = { 1, 2, 3 };
  String8 sec_defn_obj = t_make_sec_defn_obj(arena, str8_array_fixed(payload));

  T_Ok(t_write_def_obj("main.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rw:data",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, ".mysect"),
          {0}
        }
      },
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_UndefSec(".mysect", COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead),
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));
  t_write_file(str8_lit("sec_defn.obj"), sec_defn_obj);

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe main.obj sec_defn.obj");
  if (g_last_exit_code == 0) {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);

    COFF_SectionHeader *data_section   = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
    COFF_SectionHeader *mysect_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".mysect"));
    if (data_section && mysect_section) {
      if (data_section->vsize == 4 && mysect_section->vsize == 3) {
        String8 addr32nb = str8_substr(exe, rng_1u64(data_section->foff, data_section->foff + data_section->vsize));
        String8 expected_voff = str8_struct(&mysect_section->voff);
        T_Ok(str8_match(addr32nb, expected_voff, 0));
      }
    }
  }
}

TEST(sect_symbol)
{
  String8 sect_payload = str8_lit("hello, world");
  T_Ok(t_write_def_obj("sect.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "mysect1", ".mysect$1", sect_payload, .flags = "rw:data@1" },
      {0}
    },
    .directives = (char *[]){ "/merge:.mysect=.data", 0 }
  }));

  T_Ok(t_write_def_obj("main.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_lit_comp("\x00\x00\x00\x00\x00\x00\x00\x00"), .flags = "rw:data",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, ".mysect$2222"),
          {0}
        }
      },
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_UndefSec(".mysect$2222", t_coff_section_flags_from_cstr("rw:data")),
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe main.obj sect.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *sect          = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));

  T_Ok(sect != 0);

  String8 sect_data = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));

  String8 addr_data = str8_substr(sect_data, rng_1u64(0, sizeof(U64)));
  T_Ok(addr_data.size == sizeof(U64));

  U64 addr = *(U64 *)addr_data.str;
  T_Ok(addr - (pe.image_base + sect->voff) == 8);

  String8 payload_got = str8_substr(sect_data, rng_1u64(8, sect_data.size));
  T_Ok(str8_match(payload_got, sect_payload, 0));
}

TEST(undef_reloc_section)
{
  U8 payload[] = { 1, 2, 3 };
  String8 sec_defn_obj = t_make_sec_defn_obj(arena, str8_array_fixed(payload));

  T_Ok(t_write_def_obj("main.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code" },
      {
        "data", ".data", str8_lit_comp("\x00\x00\x00\x00\x00\x00\x00\x00"), .flags = "rw:data",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, ".reloc"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      T_COFF_DefSymbol_UndefSec(".reloc", PE_RELOC_SECTION_FLAGS),
      {0}
    }
  }));
  T_Ok(t_write_file(str8_lit("sec_defn.obj"), sec_defn_obj));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe main.obj sec_defn.obj");
  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_SectRefsDiscardedMemory);
  } else {
    T_Ok(g_last_exit_code != 0);
  }
}

TEST(find_merged_pdata)
{
  U8 foobar_payload[] = {
    0x40, 0x57, 0x48, 0x81, 0xEC, 0x00, 0x02, 0x00, 0x00, 0x48, 0x8B, 0x05, 0x00, 0x00, 0x00, 0x00,
    0x48, 0x33, 0xC4, 0x48, 0x89, 0x84, 0x24, 0xF0, 0x01, 0x00, 0x00, 0x48, 0x8D, 0x04, 0x24, 0x48,
    0x8B, 0xF8, 0x33, 0xC0, 0xB9, 0xEC, 0x01, 0x00, 0x00, 0xF3, 0xAA, 0xB8, 0x04, 0x00, 0x00, 0x00,
    0x48, 0x6B, 0xC0, 0x02, 0x8B, 0x04, 0x04, 0x48, 0x8B, 0x8C, 0x24, 0xF0, 0x01, 0x00, 0x00, 0x48,
    0x33, 0xCC, 0xE8, 0x00, 0x00, 0x00, 0x00, 0x48, 0x81, 0xC4, 0x00, 0x02, 0x00, 0x00, 0x5F, 0xC3,
    0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC,
    0x48, 0x83, 0xEC, 0x28, 0xE8, 0x00, 0x00, 0x00, 0x00, 0x48, 0x83, 0xC4, 0x28, 0xC3      
  };
  U8 xdata_payload[] = {
    0x19, 0x1B, 0x03, 0x00, 0x09, 0x01, 0x40, 0x00, 0x02, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF0, 0x01, 0x00, 0x00, 0x01, 0x04, 0x01, 0x00, 0x04, 0x42, 0x00, 0x00
  };
  PE_IntelPdata intel_pdata = {0};
  U8 text_payload[]  = { 0xC3 };

  T_Ok(t_write_def_obj("main.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "xdata", ".xdata", str8_array_fixed(xdata_payload), .flags = "r:data@4" },
      {
        "pdata", ".pdata", str8_struct(&intel_pdata), .flags = "r:data@4",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_unwind_info), "$unwind$foobar"),
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_first), "foobar"),
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_one_past_last), "foobar"),
          {0}
        }
      },
      { "foobar", ".foobar", str8_array_fixed(foobar_payload), .flags = "rx:code@1" },
      { "text", ".text", str8_array_fixed(text_payload), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Static("foobar", "foobar", 0),
      T_COFF_DefSymbol_Secdef("xdata", COFF_ComdatSelect_Null),
      T_COFF_DefSymbol_Static("$unwind$foobar", "xdata", 0),
      T_COFF_DefSymbol_Secdef("pdata", COFF_ComdatSelect_Null),
      T_COFF_DefSymbol_Static("$pdata$foobar", "pdata", 0),
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe main.obj /merge:.pdata=.rdata");
  T_Ok(g_last_exit_code == 0);

  String8    exe = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo pe  = pe_bin_info_from_data(arena, exe);
  T_Ok(dim_1u64(pe.data_dir_franges[PE_DataDirectoryIndex_EXCEPTIONS]) == 0xC);
}

TEST(guard_cf_pulls_load_config)
{
  U8  load_config_data[0x40] = {0};
  U32 load_config_size       = sizeof(load_config_data);
  MemoryCopy(load_config_data, &load_config_size, sizeof(load_config_size));

  T_Ok(t_write_entry_obj());
  T_Ok(t_write_def_lib("loadcfg.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("loadcfg.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "loadcfg", ".rdata", str8_array_fixed(load_config_data), .flags = "r:data@8" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Extern("_load_config_used", "loadcfg", 0),
            {0}
          }
        }
      },
      {0}
    }
  }));

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:a.exe /guard:cf entry.obj loadcfg.lib");
  T_Ok(g_last_exit_code == 0);

  String8    exe = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo pe  = pe_bin_info_from_data(arena, exe);
  T_Ok(dim_1u64(pe.data_dir_franges[PE_DataDirectoryIndex_LOAD_CONFIG]) == load_config_size);

  PE_OptionalHeader32Plus *opt = str8_deserial_get_raw_ptr(exe, pe.optional_header_off, sizeof(*opt));
  if (t_id_linker() == Linker_radlink) {
    T_Ok(!(opt->dll_characteristics & PE_DllCharacteristic_GUARD_CF));
  }
}

TEST(guard_stack_pulls_load_config_before_imports)
{
  // No entry point, exports, /GUARD, or /INCLUDE: only /GS may pull in the
  // load-config member. Its import must be resolved before import generation.
  // Synthetic objects/imports avoid depending on an installed compiler or CRT.

  U8  load_config_data[0x40] = {0};
  U32 load_config_size = sizeof(load_config_data);
  U64 import_refs[2] = {0};
  U64 anchor = 0;
  MemoryCopy(load_config_data, &load_config_size, sizeof(load_config_size));

  T_Ok(t_write_def_lib("loadcfg.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("loadcfg.obj"),
          .sections = (T_COFF_DefSection[]){
            { "loadcfg", ".rdata", str8_array_fixed(load_config_data), .flags = "r:data@8" },
            {
              "refs", ".gsref", str8_array_fixed(import_refs), .flags = "r:data@8",
              .relocs = (T_COFF_DefReloc[]){
                T_COFF_DefReloc(X64_Addr64, 0, "gs_dependency"),
                T_COFF_DefReloc(X64_Addr64, 8, "__imp_gs_dependency"),
                {0},
              },
            },
            {0},
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Extern("_load_config_used", "loadcfg", 0),
            T_COFF_DefSymbol_UndefFunc("gs_dependency"),
            T_COFF_DefSymbol_Undef("__imp_gs_dependency"),
            {0},
          },
        },
      },
      {
        .type = T_COFF_DefLibMember_Import,
        .import = { "gs_dependency.dll", "gs_dependency", COFF_ImportBy_Name, COFF_ImportHeader_Code },
      },
      {0},
    },
  }));

  T_Ok(t_write_def_obj("root.obj", (T_COFF_DefObj){
    .sections = (T_COFF_DefSection[]){
      {
        "root", ".data", str8_struct(&anchor), .flags = "rw:data@8",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "gs_anchor"),
          {0},
        },
      },
      {0},
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("gs_anchor"),
      {0},
    },
  }));

  struct {
    char *name;
    B32 gs;
    B32 archived;
    B32 provider;
  } cases[] = {
    { "direct GS object, explicit load-config library", 1, 0, 1 },
    { "archived GS object introducing /DEFAULTLIB",     1, 1, 1 },
    { "direct object without GS",                       0, 0, 1 },
    { "archived object without GS",                     0, 1, 1 },
    { "GS without available load config",               1, 0, 0 },
  };
  for EachElement(case_idx, cases) {
    t_infof("%s\n", cases[case_idx].name);
   
    T_COFF_DefObj gs_obj = {
      .path = str8_lit("gs.obj"),
      .sections = (T_COFF_DefSection[]){
        { "anchor", ".data", str8_struct(&anchor), .flags = "rw:data@8" },
        {0},
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_AbsStatic("@feat.00", cases[case_idx].gs ? MSCRT_FeatFlag_GUARD_STACK : 0),
        T_COFF_DefSymbol_Extern("gs_anchor", "anchor", 0),
        {0},
      },
    };

    if (cases[case_idx].archived) {
      // Neither the feature bit nor the provider library is visible until this
      // member is extracted. /NODEFAULTLIB would defeat this part of the test.
      gs_obj.directives = (char *[]){ "/DEFAULTLIB:loadcfg.lib", 0 };
      T_Ok(t_write_def_lib("gs.lib", (T_COFF_DefLib){
        .emit_second_member = 1,
        .members = (T_COFF_DefLibMember[]){
          { .type = T_COFF_DefLibMember_Obj, .obj = gs_obj },
          {0},
        },
      }));
      t_invoke_linkerf("/dll /noentry /machine:x64 /opt:noref /opt:noicf /libpath:. /out:gs-image.dll root.obj gs.lib");
    } else {
      T_Ok(t_write_def_obj("gs.obj", gs_obj));
      t_invoke_linkerf("/nodefaultlib /dll /noentry /machine:x64 /opt:noref /opt:noicf /out:gs-image.dll gs.obj %s",
                      cases[case_idx].provider ? "loadcfg.lib" : "");
    }
    T_Ok(g_last_exit_code == 0);

    String8 image = t_read_file(arena, str8_lit("gs-image.dll"));
    PE_BinInfo bin = pe_bin_info_from_data(arena, image);
    T_Ok(bin.entry_point == 0);
    T_Ok(bin.data_dir_count > PE_DataDirectoryIndex_LOAD_CONFIG);
    B32 expect_load_config = cases[case_idx].gs && cases[case_idx].provider;
    T_Ok(dim_1u64(bin.data_dir_franges[PE_DataDirectoryIndex_LOAD_CONFIG]) == (expect_load_config ? load_config_size : 0));
    if ( ! expect_load_config) {
      T_Ok(dim_1u64(bin.data_dir_franges[PE_DataDirectoryIndex_IMPORT]) == 0);
      continue;
    }

    COFF_SectionHeader *sections = (COFF_SectionHeader *)(image.str + bin.section_table_range.min);
    PE_ParsedStaticImportTable imports = pe_static_imports_from_data(arena, bin.is_pe32, bin.section_count, sections, image, bin.data_dir_franges[PE_DataDirectoryIndex_IMPORT]);
    T_Ok(imports.count == 1);
    T_Ok(str8_match(imports.v[0].name, str8_lit("gs_dependency.dll"), 0));
    T_Ok(imports.v[0].import_count == 1);
    T_Ok(imports.v[0].imports[0].type == PE_ParsedImport_Name);
    T_Ok(str8_match(imports.v[0].imports[0].u.name.string, str8_lit("gs_dependency"), 0));

    // Finding the short-import member is insufficient: both the callable
    // thunk and the IAT definition must have been generated and relocated.
    COFF_SectionHeader *refs = coff_section_header_from_name(str8_zero(), sections, bin.section_count, str8_lit(".gsref"));
    T_Ok(refs != 0);
    U64 thunk_vaddr = 0, iat_vaddr = 0;
    T_Ok(str8_deserial_read_struct(image, refs->foff, &thunk_vaddr) == sizeof(thunk_vaddr));
    T_Ok(str8_deserial_read_struct(image, refs->foff + 8, &iat_vaddr) == sizeof(iat_vaddr));
    T_Ok(iat_vaddr == bin.image_base + imports.v[0].import_address_table_voff);
    T_Ok(thunk_vaddr >= bin.image_base);
    U64 thunk_voff = thunk_vaddr - bin.image_base;
    U64 thunk_off = pe_foff_from_voff(image, &bin, thunk_voff);
    T_Ok(str8_match(str8_substr(image, rng_1u64(thunk_off, thunk_off + 2)), str8_lit("\xFF\x25"), 0));
    S32 thunk_disp = 0;
    T_Ok(str8_deserial_read_struct(image, thunk_off + 2, &thunk_disp) == sizeof(thunk_disp));
    T_Ok((U64)((S64)thunk_voff + 6 + thunk_disp) == imports.v[0].import_address_table_voff);
  }
}

TEST(section_sort)
{
  COFF_SectionFlags data_flags = COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead|COFF_SectionFlag_MemWrite|COFF_SectionFlag_Align1Bytes;
  T_Ok(t_write_def_obj("data.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "idata_2", ".idata$2", str8_lit("last"), .flags = "rw:data@1" },
      { "idata_5", ".idata$5", str8_lit("first"), .flags = "rw:data@1" },
      { "rdata", ".rdata", str8_lit("middle"), .flags = "r:data@1" },
      { "data_z", ".data$z", str8_lit("five"), .raw_flags = data_flags },
      { "data_a", ".data$a", str8_lit("three"), .raw_flags = data_flags },
      { "data_bbbbb", ".data$bbbbb", str8_lit("four"), .raw_flags = data_flags },
      { "data_empty", ".data$", str8_lit("two"), .raw_flags = data_flags },
      { "data", ".data", str8_lit("one"), .raw_flags = data_flags },
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe data.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *data_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(data_section);

  String8 data = str8_substr(exe, rng_1u64(data_section->foff, data_section->foff + data_section->vsize));
  String8 expected_data = str8_lit("firstonetwothreefourfivelast");
  T_Ok(str8_match(data, expected_data, 0));

  COFF_SectionHeader *rdata_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  T_Ok(rdata_section);

  String8 rdata = str8_substr(exe, rng_1u64(rdata_section->foff, rdata_section->foff + rdata_section->vsize));
  T_Ok(str8_match(rdata, str8_lit("middle"), 0));
}

TEST(flag_conf)
{
  COFF_SectionFlags my_sect0_flags = COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead|COFF_SectionFlag_MemExecute;
  COFF_SectionFlags my_sect1_flags = COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead|COFF_SectionFlag_MemWrite;
  T_Ok(t_write_def_obj("conf.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".mysect", str8_lit("one"), .raw_flags = my_sect0_flags },
      { "b", ".mysect", str8_lit("two"), .raw_flags = my_sect1_flags },
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe conf.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeaderArray my_sects = coff_section_header_array_from_name(arena, string_table, section_table, pe.section_count, str8_lit(".mysect"));
  T_Ok(my_sects.count == 2);

  COFF_SectionHeader *my_sect0 = &my_sects.v[0];
  COFF_SectionHeader *my_sect1 = &my_sects.v[1];
  T_Ok(my_sect0->flags == my_sect0_flags);
  T_Ok(my_sect1->flags == my_sect1_flags);
}

TEST(invalid_bss)
{
  COFF_SectionFlags bss_flags = COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead;
  String8 bss_data = str8_lit("Hello, World");
  T_Ok(t_write_def_obj("bss.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "bss", ".bss", bss_data, .raw_flags = bss_flags },
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe bss.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *bss_sect = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".bss"));
  T_Ok(bss_sect != 0);
  T_Ok(bss_sect->vsize == 0xC);
  T_Ok(bss_sect->flags == bss_flags);
  String8 data = str8_substr(exe, rng_1u64(bss_sect->foff, bss_sect->foff + bss_sect->vsize));
  T_Ok(str8_match(data, bss_data, 0));
}

TEST(common_block)
{
  U8 a_data[6] = {0};
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_array_fixed(a_data), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 0, "A"),
          {0}
        }
      },
      { "bss", ".bss", str8(0, 1), .flags = "rw:bss" }, // shift common block's initial position
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Common("A", 3),
      {0}
    }
  }));

  U8 b_data[9] = { 0 };
  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_array_fixed(b_data), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "B"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Common("B", 6),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe /fixed /largeaddressaware:no /merge:.bss=.comm a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  COFF_SectionHeader *comm_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".comm"));
  COFF_SectionHeader *data_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(comm_sect != 0);
  T_Ok(data_sect != 0);

  // blocks must be sorted in descending order to reduce alignment padding
  T_Ok(comm_sect->vsize == 0x13);

  // ensure linker correctly patched addresses for symbols pointing into common block
  String8             data      = str8_substr(exe, rng_1u64(data_sect->foff, data_sect->foff + data_sect->fsize));
  U32                *a_addr    = (U32 *)data.str;
  U64                *b_addr    = (U64 *)(data.str + sizeof(a_data));
  T_Ok(*a_addr == (pe.image_base + comm_sect->voff + 0x10));
  T_Ok(*b_addr == (pe.image_base + comm_sect->voff + 0x8));
}

TEST(base_relocs)
{
  // main.obj
  String8 entry_name = str8_lit("my_entry");
  U64 mov_func_name64 = 2;
  U64 mov_func_name32 = 16;
  U8 main_text[] = {
    0x48, 0xb8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // mov rax, func_name
    0xff, 0xd0,                                                  // call rax
    0x48, 0x31, 0xc0,                                            // xor rax, rax
    0xb8, 0x00, 0x00, 0x00, 0x00,                                // mov eax, func_name
    0xff, 0xd0,                                                  // call rax
    0xc3                                                         // ret
  };

  // func.obj
  String8 func_name   = str8_lit("foo");
  U8      func_text[] = { 0xc3 };

  // linker must not produce base relocations for absolute symbol
  T_Ok(t_write_def_obj("main.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_array_fixed(main_text), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, mov_func_name64, "foo"),
          T_COFF_DefReloc(X64_Addr32, mov_func_name32, "foo"),
          {0}
        }
      },
      {
        "data", ".data", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rw:data",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, 0, "abs"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("foo"),
      T_COFF_DefSymbol_AbsStatic("abs", 0x12345678),
      T_COFF_DefSymbol_Extern((char *)entry_name.str, "text", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("func.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_array_fixed(func_text), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern((char *)func_name.str, "text", 0),
      {0}
    }
  }));

  String8 out_name = str8_lit("a.exe");
  t_invoke_linkerf("/subsystem:console /entry:my_entry /dynamicbase /largeaddressaware:no /out:a.exe main.obj func.obj");
  T_Ok(g_last_exit_code == 0);

  // it is illegal to merge .reloc with other sections
  t_invoke_linkerf("/subsystem:console /entry:my_entry /dynamicbase /largeaddressaware:no /out:a.exe /merge:.reloc=.rdata main.obj func.obj");
  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_IllegalSectionMerge);
  } else {
    T_Ok(g_last_exit_code != 0);
  }

  // the other way around is illegal too
  t_invoke_linkerf("/subsystem:console /entry:my_entry /dynamicbase /largeaddressaware:no /out:a.exe /merge:.rdata=.reloc main.obj func.obj");
  if (t_id_linker() == Linker_radlink) {
    T_Ok(g_last_exit_code == LNK_Error_IllegalSectionMerge);
  } else {
    T_Ok(g_last_exit_code != 0);
  }
}

TEST(default_lib_matches_explicit_path)
{
  COFF_ObjWriter  *entry = coff_obj_writer_alloc(0, COFF_MachineType_X64);
  COFF_ObjSection *text  = coff_obj_writer_push_section(entry, str8_lit(".text"), PE_TEXT_SECTION_FLAGS, str8_lit("\x31\xc0\xc3"));
  coff_obj_writer_push_symbol_extern_func(entry, str8_lit("entry"), 0, text);
  T_Ok(t_write_file(str8_lit("entry.obj"), coff_obj_writer_serialize(arena, entry)));
  coff_obj_writer_release(&entry);

  char *dirs[]    = {"sdk libs", "other libs"};
  char *symbols[] = {"first_provider", "second_provider"};
  for EachElement(i, dirs) {
    T_Ok(make_directory(t_make_file_path(arena, str8_cstring(dirs[i]))));
    COFF_ObjWriter *obj = coff_obj_writer_alloc(0, COFF_MachineType_X64);
    coff_obj_writer_push_symbol_abs(obj, str8_cstring(symbols[i]), 1, COFF_SymStorageClass_External);
    COFF_LibWriter *lib = coff_lib_writer_alloc();
    coff_lib_writer_push_obj(lib, str8_lit("provider.obj"), coff_obj_writer_serialize(arena, obj));
    T_Ok(t_write_file(str8f(arena, "%s/provider.lib", dirs[i]), coff_lib_writer_serialize(arena, lib, 0, 0, 1)));
    coff_lib_writer_release(&lib);
    coff_obj_writer_release(&obj);
  }

  // Debug builds also write normal progress to stderr; reject only the missing-library diagnostic.
  char    *names[] = {"provider.lib", "PROVIDER.LIB", "provider"};
  char    *args    = "/subsystem:console /entry:entry /out:default.exe entry.obj /include:first_provider";
  String8  paths[] = {str8_lit("sdk libs/provider.lib"), t_make_file_path(arena, str8_lit("sdk libs/provider.lib"))};

  for EachElement(path_idx, paths) {
    for EachElement(name_idx, names) {
      t_invoke_linkerf("%s \"%S\" /defaultlib:%s", args, paths[path_idx], names[name_idx]);
      T_Ok(g_last_exit_code == 0);
      T_Ok(str8_find_needle(g_errors, 0, str8_lit("unable to find library"), 0) == g_errors.size);
    }
  }

  // Embedded directives use a separate input-source queue from /DEFAULTLIB.
  COFF_ObjWriter *directive = coff_obj_writer_alloc(0, COFF_MachineType_X64);
  coff_obj_writer_push_directive(directive, str8_lit("/DEFAULTLIB:provider.lib"));
  T_Ok(t_write_file(str8_lit("directive.obj"), coff_obj_writer_serialize(arena, directive)));
  coff_obj_writer_release(&directive);
  t_invoke_linkerf("%s \"%S\" directive.obj", args, paths[1]);
  T_Ok(g_last_exit_code == 0);
  T_Ok(str8_find_needle(g_errors, 0, str8_lit("unable to find library"), 0) == g_errors.size);

  // A basename match must not swallow another explicitly named library, or a
  // path-qualified default, with the same basename but a different provider.
  t_invoke_linkerf("%s \"%S\" \"other libs/provider.lib\" /include:second_provider", args, paths[1]);
  T_Ok(g_last_exit_code == 0);
  T_Ok(str8_find_needle(g_errors, 0, str8_lit("unable to find library"), 0) == g_errors.size);
  t_invoke_linkerf("%s \"%S\" /defaultlib:\"other libs/provider.lib\" /include:second_provider", args, paths[1]);
  T_Ok(g_last_exit_code == 0);
  T_Ok(str8_find_needle(g_errors, 0, str8_lit("unable to find library"), 0) == g_errors.size);

  // Missing defaults must still warn; explicit bare paths are not defaults.
  t_invoke_linkerf("%s \"%S\" /defaultlib:missing_provider.lib", args, paths[1]);
  T_Ok(g_last_exit_code == 0);
  T_Ok(str8_find_needle(g_errors, 0, str8_lit("unable to find library `missing_provider.lib`"), 0) < g_errors.size);

  t_invoke_linkerf("%s \"%S\" provider.lib", args, paths[1]);
  T_Ok(g_last_exit_code == 0);
  T_Ok(str8_find_needle(g_errors, 0, str8_lit("unable to find library `provider.lib`"), 0) < g_errors.size);
}

TEST(simple_lib_test)
{
  String8 test_payload = str8_lit("The quick brown fox jumps over the lazy dog");

  T_Ok(t_write_def_lib("test.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("test.obj"),
          .machine = T_COFF_DefSetMachine(Unknown),
          .sections = (T_COFF_DefSection[]){
            { "data", ".data", str8(test_payload.str, test_payload.size+1), .flags = "rw:data" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Extern("test", "data", 0),
            {0}
          }
        }
      },
      {0}
    }
  }));

  U8 entry_text[] = {
    0x48, 0xC7, 0xC0, 0x00, 0x00, 0x00, 0x00,
    0xC3
  };
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "test"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("test"),
      T_COFF_DefSymbol_Extern("my_entry", "text", 7),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe entry.obj test.lib");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *text_sect = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  COFF_SectionHeader *data_sect = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));

  String8 text_data = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->fsize));
  String8 data_data = str8_substr(exe, rng_1u64(data_sect->foff, data_sect->foff + data_sect->fsize));

  // was test payload linked?
  String8 data_string = str8_cstring_capped(data_data.str, data_data.str + data_data.size);
  T_Ok(str8_match(data_string, test_payload, 0));

  // do we have enough bytes to read text?
  T_Ok(text_data.size >= sizeof(entry_text));

  // linker must pull-in test.obj and patch relocation for "test" symbol
  U32 *data_addr32nb = (U32 *)(text_data.str+3);
  T_Ok(*data_addr32nb == data_sect->voff);
}

TEST(lib_member_imp_and_regular_symbol_queued_once)
{
  T_Ok(t_write_def_lib("rust_style.rlib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("core-9f9efb2036858c45.core.78298229696da45f-cgu.0.rcgu.o"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code@1" },
            { "idata", ".idata", str8_lit_comp("\x00\x00\x00\x00\x00\x00\x00\x00"), .flags = "r:data@8" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_ExternFunc("foo", "text", 0),
            T_COFF_DefSymbol_Extern("__imp_foo", "idata", 0),
            {0}
          }
        }
      },
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00"
          "\x48\xC7\xC1\x00\x00\x00\x00"
          "\xC3"
        ),
        .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3,  "foo"),
          T_COFF_DefReloc(X64_Addr32Nb, 10, "__imp_foo"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("foo"),
      T_COFF_DefSymbol_Undef("__imp_foo"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj rust_style.rlib");
  T_Ok(g_last_exit_code == 0);
}

#if OS_WINDOWS
TEST(import_export)
{
  // write objs
  T_Ok(t_write_def_obj("import.obj", (T_COFF_DefObj){
     .machine = T_COFF_DefSetMachine(X64),
     .sections = (T_COFF_DefSection[]){
       {
         .id    = "data",
         .name  = ".data",
         .flags = "rw:data",
         .data  = str8_array_fixed((U8[1024]){0}),
         .relocs = (T_COFF_DefReloc[]){
           T_COFF_DefReloc(X64_Addr32Nb, 0*4, "__imp_foo"),
           T_COFF_DefReloc(X64_Addr32Nb, 1*4, "__imp_bar"),
           T_COFF_DefReloc(X64_Addr32Nb, 2*4, "__imp_baz"),
           T_COFF_DefReloc(X64_Addr32Nb, 3*4, "__imp_baf"),
           T_COFF_DefReloc(X64_Addr32Nb, 4*4, "__imp_ord"),
           T_COFF_DefReloc(X64_Addr32Nb, 5*4, "bar"),
           T_COFF_DefReloc(X64_Addr32Nb, 6*4, "foo"),
           T_COFF_DefReloc(X64_Addr32Nb, 7*4, "ord"),
           {0},
         }
       },
       {0}
     },
     .symbols = (T_COFF_DefSymbol[]){
       T_COFF_DefSymbol_Undef("__imp_foo"),
       T_COFF_DefSymbol_Undef("__imp_bar"),
       T_COFF_DefSymbol_Undef("__imp_baz"),
       T_COFF_DefSymbol_Undef("__imp_baf"),
       T_COFF_DefSymbol_Undef("__imp_ord"),
       T_COFF_DefSymbol_Undef("bar"),
       T_COFF_DefSymbol_Undef("foo"),
       T_COFF_DefSymbol_Undef("ord"),
       //"baf",
       //"baz",
       //"__imp_ord2",
       //"__imp_ord4",
       {0},
     },
   }));

  T_Ok(t_write_def_obj("export.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      // keep the separate from CRT/import data, and back every export
      // offset (including ord3 and ord4) with bytes in this section
      { "data", ".exports", str8_lit_comp("test\0\0\0\0\0\x09\x0A"), .flags = "rw:data" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("foo", "data", 0),
      T_COFF_DefSymbol_Extern("ord", "data", 1),
      T_COFF_DefSymbol_Extern("ord2", "data", 2),
      T_COFF_DefSymbol_Extern("ord3", "data", 9),
      T_COFF_DefSymbol_Extern("ord4", "data", 10),
      {0}
    },
    .directives = (char*[]){
      "/export:foo=foo",
      "/export:bar=foo",
      "/export:ord,@5",
      "/export:ord2,@6,DATA",
      "/export:ord3,@7,NONAME,PRIVATE",
      "/export:ord4,@8,NONAME,DATA",
      "/export:baz=BAZ.qwe",
      "/export:baf=BAZ.#1",
      0,
    }
  }));

  T_Ok(t_write_def_obj("baz.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "s1", ".s1", str8_lit("s1"), .flags = "rw:data" },
      { "s2", ".s2", str8_lit("s2"), .flags = "rw:data" },
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("_DllMainCRTStartup", "text", 0),
      T_COFF_DefSymbol_Extern("s1", "s1", 0),
      T_COFF_DefSymbol_Extern("s2", "s2", 0),
      {0}
    },
    .directives = (char*[]){
      "/export:baf=s1",
      "/export:baz=s2",
      0,
    }
  }));

  T_Ok(t_write_entry_obj());
  
  // link dlls
  t_invoke_linkerf("/dll /out:export.dll libcmt.lib export.obj"); // export.dll
  T_Ok(g_last_exit_code == 0);
  t_invoke_linkerf("/dll /out:baz.dll /export:s1,@1,NONAME /export:qwe=s2 baz.obj"); // baz.dll
  T_Ok(g_last_exit_code == 0);

  // validate export table in export.dll
  if (t_id_linker() == Linker_radlink) {
    // validate export table in export.dll
    {
      String8              dll           = t_read_file(arena, str8_lit("export.dll"));
      PE_BinInfo           pe            = pe_bin_info_from_data(arena, dll);
      COFF_SectionHeader  *section_table = (COFF_SectionHeader *)str8_substr(dll, pe.section_table_range).str;
      PE_ParsedExportTable export_table  = pe_exports_from_data(arena, pe.section_count, section_table, dll, pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);
      COFF_SectionHeader  *data_sect     = coff_section_header_from_name(str8_zero(), section_table, pe.section_count, str8_lit(".exports"));
      T_Ok(data_sect != 0);

      // validate header
      T_Ok(export_table.flags == 0);
      T_Ok(export_table.time_stamp == COFF_TimeStamp_Max);
      T_Ok(export_table.major_ver == 0);
      T_Ok(export_table.minor_ver == 0);
      T_Ok(export_table.ordinal_base == 5);
      T_Ok(export_table.export_count == 8);

      // validate names
      T_Ok(str8_match(export_table.exports[0].name, str8_lit("baf"), 0));
      T_Ok(str8_match(export_table.exports[1].name, str8_lit("bar"), 0));
      T_Ok(str8_match(export_table.exports[2].name, str8_lit("baz"), 0));
      T_Ok(str8_match(export_table.exports[3].name, str8_lit("foo"), 0));
      T_Ok(str8_match(export_table.exports[4].name, str8_lit("ord"), 0));
      T_Ok(str8_match(export_table.exports[5].name, str8_lit("ord2"), 0));
      T_Ok(export_table.exports[6].name.size == 0);
      T_Ok(export_table.exports[7].name.size == 0);

      // validate forwarders
      T_Ok(str8_match(export_table.exports[0].forwarder, str8_lit("BAZ.#1"), 0));
      T_Ok(export_table.exports[1].forwarder.size == 0);
      T_Ok(str8_match(export_table.exports[2].forwarder, str8_lit("BAZ.qwe"), 0));
      T_Ok(export_table.exports[3].forwarder.size == 0);
      T_Ok(export_table.exports[4].forwarder.size == 0);
      T_Ok(export_table.exports[5].forwarder.size == 0);
      T_Ok(export_table.exports[6].forwarder.size == 0);
      T_Ok(export_table.exports[7].forwarder.size == 0);

      // validate voffs
      T_Ok(export_table.exports[1].voff == data_sect->voff + 0x0);
      T_Ok(export_table.exports[3].voff == data_sect->voff + 0x0);
      T_Ok(export_table.exports[4].voff == data_sect->voff + 0x1);
      T_Ok(export_table.exports[5].voff == data_sect->voff + 0x2);
      T_Ok(export_table.exports[6].voff == data_sect->voff + 0x9);
      T_Ok(export_table.exports[7].voff == data_sect->voff + 0xa);

      // validate ordinals
      T_Ok(export_table.exports[0].ordinal == 9);
      T_Ok(export_table.exports[1].ordinal == 10);
      T_Ok(export_table.exports[2].ordinal == 11);
      T_Ok(export_table.exports[3].ordinal == 12);
      T_Ok(export_table.exports[4].ordinal == 5);
      T_Ok(export_table.exports[5].ordinal == 6);
      T_Ok(export_table.exports[6].ordinal == 7);
      T_Ok(export_table.exports[7].ordinal == 8);
    }

    // validate export table in baz.dll
    {
      String8              dll           = t_read_file(arena, str8_lit("baz.dll"));
      PE_BinInfo           pe            = pe_bin_info_from_data(arena, dll);
      COFF_SectionHeader  *section_table = (COFF_SectionHeader *)str8_substr(dll, pe.section_table_range).str;
      PE_ParsedExportTable export_table  = pe_exports_from_data(arena, pe.section_count, section_table, dll, pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);
      COFF_SectionHeader  *s1_sect       = coff_section_header_from_name(str8_zero(), section_table, pe.section_count, str8_lit(".s1"));
      COFF_SectionHeader  *s2_sect       = coff_section_header_from_name(str8_zero(), section_table, pe.section_count, str8_lit(".s2"));
      T_Ok(s1_sect != 0 && s2_sect != 0);

      // validate header
      T_Ok(export_table.flags == 0);
      T_Ok(export_table.time_stamp == COFF_TimeStamp_Max);
      T_Ok(export_table.major_ver == 0);
      T_Ok(export_table.minor_ver == 0);
      T_Ok(export_table.ordinal_base == 1);
      T_Ok(export_table.export_count == 4);

      // validate names
      T_Ok(str8_match(export_table.exports[0].name, str8_lit("baf"), 0));
      T_Ok(str8_match(export_table.exports[1].name, str8_lit("baz"), 0));
      T_Ok(str8_match(export_table.exports[2].name, str8_lit("qwe"), 0));
      T_Ok(str8_match(export_table.exports[3].name, str8_zero(), 0));

      // validate forwarders
      T_Ok(str8_match(export_table.exports[0].forwarder, str8_zero(), 0));
      T_Ok(str8_match(export_table.exports[1].forwarder, str8_zero(), 0));
      T_Ok(str8_match(export_table.exports[2].forwarder, str8_zero(), 0));
      T_Ok(str8_match(export_table.exports[3].forwarder, str8_zero(), 0));

      // validate voffs
      T_Ok(export_table.exports[0].voff == s1_sect->voff);
      T_Ok(export_table.exports[1].voff == s2_sect->voff);
      T_Ok(export_table.exports[2].voff == s2_sect->voff);
      T_Ok(export_table.exports[3].voff == s1_sect->voff);

      // validate ordinals
      T_Ok(export_table.exports[0].ordinal == 2);
      T_Ok(export_table.exports[1].ordinal == 3);
      T_Ok(export_table.exports[2].ordinal == 4);
      T_Ok(export_table.exports[3].ordinal == 1);
    }
  }

  {
    T_Ok(SetDllDirectoryA((LPCSTR)g_wdir.str));
    HANDLE export_dll = LoadLibrary("export.dll");
    T_Ok(export_dll);

    // test query by function name
    //T_Ok(GetProcAddress(export_dll, "baf"));
    T_Ok(GetProcAddress(export_dll, "bar"));
    //T_Ok(GetProcAddress(export_dll, "baz"));
    T_Ok(GetProcAddress(export_dll, "foo"));
    T_Ok(GetProcAddress(export_dll, "ord"));
    T_Ok(GetProcAddress(export_dll, "ord2"));

    // test query by ordinal
    //T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(9)));
    T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(10)));
    //T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(11)));
    T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(12)));
    T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(5)));
    T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(6)));
    T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(7)));
    T_Ok(GetProcAddress(export_dll, MAKEINTRESOURCE(8)));
  }

  //T_Ok(t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /delayload:export.dll /export:entry kernel32.Lib delayimp.lib libcmt.lib export.lib import.obj entry.obj") == 0);
  // TODO: check import table
}

TEST(def_file_full)
{
  if (t_id_linker() == Linker_lld) { return; }

  T_Ok(t_write_def_obj("def_full.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".rdata", str8_lit("test"), .flags = "rw:data" },
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Extern("foo", "data", 0),
      {0}
    },
  }));

  T_Ok(t_write_file(str8_lit("full.def"), str8_lit(
    "; leading comment\n"
    "NAME \"def full.exe\" BASE=0x140020000\n"
    "VERSION 7.8\n"
    "HEAPSIZE 0x30000, 0x4000\n"
    "STACKSIZE 0x50000,0x6000\n"
    "SECTIONS .rdata READ\n"
    "EXPORTS foo @ 2 DATA\n")));

  t_invoke_linkerf("/subsystem:console /entry:entry /def:full.def def_full.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("def full.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  PE_OptionalHeader32Plus *opt      = str8_deserial_get_raw_ptr(exe, pe.optional_header_off, sizeof(*opt));

  T_Ok(opt->image_base == 0x140020000);
  T_Ok(opt->major_img_ver == 7);
  T_Ok(opt->minor_img_ver == 8);
  T_Ok(opt->sizeof_heap_reserve == 0x30000);
  T_Ok(opt->sizeof_heap_commit == 0x4000);
  T_Ok(opt->sizeof_stack_reserve == 0x50000);
  T_Ok(opt->sizeof_stack_commit == 0x6000);

  COFF_SectionHeader *rdata = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  T_Ok(rdata != 0);
  T_Ok(rdata->flags == (COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead));

  PE_ParsedExportTable export_table = pe_exports_from_data(arena, pe.section_count, section_table, exe, pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);
  T_Ok(export_table.export_count == 1);
  T_Ok(str8_match(export_table.exports[0].name, str8_lit("foo"), 0));
  T_Ok(export_table.exports[0].ordinal == 2);

  T_Ok(t_write_file(str8_lit("bad_base_space.def"), str8_lit(
    "NAME bad_base_space BASE = 0x140020000\n"
    "EXPORTS foo @2 DATA\n")));
  T_Ok(t_write_file(str8_lit("bad_base_colon.def"), str8_lit(
    "NAME bad_base_colon BASE:0x140020000\n"
    "EXPORTS foo @2 DATA\n")));
  T_Ok(t_write_file(str8_lit("bad_section_align.def"), str8_lit(
    "NAME bad_section_align\n"
    "SECTIONS .rdata READ ALIGN=8192\n"
    "EXPORTS foo @2 DATA\n")));

  t_invoke_linkerf("/subsystem:console /entry:entry /def:bad_base_space.def /out:bad_base_space.exe def_full.obj");
  T_Ok(g_last_exit_code != 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /def:bad_base_colon.def /out:bad_base_colon.exe def_full.obj");
  T_Ok(g_last_exit_code != 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /def:bad_section_align.def /out:bad_section_align.exe def_full.obj");
  T_Ok(g_last_exit_code != 0);

  T_Ok(t_write_def_obj("def_full_dll.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("test"), .flags = "rw:data" },
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("_DllMainCRTStartup", "text", 0),
      T_COFF_DefSymbol_Extern("dll_foo", "data", 0),
      {0}
    },
  }));

  T_Ok(t_write_file(str8_lit("full_dll.def"), str8_lit(
    "LIBRARY folded BASE=0x180020000\n"
    "EXPORTS\n"
    "  dll_foo DATA\n")));

  t_invoke_linkerf("/dll /subsystem:console /def:full_dll.def def_full_dll.obj");
  T_Ok(g_last_exit_code == 0);

  String8              dll              = t_read_file(arena, str8_lit("folded.dll"));
  PE_BinInfo           dll_pe           = pe_bin_info_from_data(arena, dll);
  COFF_SectionHeader  *dll_section_table = (COFF_SectionHeader *)str8_substr(dll, dll_pe.section_table_range).str;
  PE_OptionalHeader32Plus *dll_opt       = str8_deserial_get_raw_ptr(dll, dll_pe.optional_header_off, sizeof(*dll_opt));
  PE_ParsedExportTable dll_export_table  = pe_exports_from_data(arena, dll_pe.section_count, dll_section_table, dll, dll_pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], dll_pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);

  T_Ok(dll_opt->image_base == 0x180020000);
  T_Ok(dll_export_table.export_count == 1);
  T_Ok(str8_match(dll_export_table.exports[0].name, str8_lit("dll_foo"), 0));
}

TEST(utf16_rsp)
{
  T_Ok(t_write_entry_obj());

  String8  rsp_text = str8_lit("/subsystem:console /entry:entry /out:a.exe entry.obj\n");
  String16 rsp16    = str16_from_8(arena, rsp_text);
  String8  rsp_file = str8_cat(arena, str8_lit("\xff\xfe"), str8_array(rsp16.str, rsp16.size));
  T_Ok(t_write_file(str8_lit("args.rsp"), rsp_file));

  t_invoke_linkerf("@args.rsp");
  T_Ok(g_last_exit_code == 0);
}
#endif

TEST(image_base)
{
  T_Ok(t_write_def_obj("image_base.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text",
        ".text",
        str8_lit_comp(
          "\x48\x8D\x0D\x00\x00\x00\x00"             // lea rcx, [__ImageBase]
          "\x48\xB8\x00\x00\x00\x00\x00\x00\x00\x00" // mov rax, __ImageBase
          "\xB8\x00\x00\x00\x00"                     // mov eax, __ImageBase
          "\xC3"                                     // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 3, "__ImageBase"),
          T_COFF_DefReloc(X64_Addr64, 9, "__ImageBase"),
          T_COFF_DefReloc(X64_Addr32Nb, 18, "__ImageBase"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("__ImageBase"),
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /base:0x2000000140000000 /out:a.exe image_base.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *text_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(text_section);

  U8 expected_text[] = {
    0x48, 0x8D, 0x0D, 0xF9, 0xEF, 0xFF, 0xFF,
    0x48, 0xB8, 0x00, 0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0x20,
    0xB8, 0x00, 0x00, 0x00, 0x00,
    0xC3
  };
  String8 text_data = str8_substr(exe, rng_1u64(text_section->foff, text_section->foff + sizeof(expected_text)));
  T_Ok(str8_match(text_data, str8_array_fixed(expected_text), 0));
}

TEST(comdat_any_nonzero_prefix)
{
  // The symbol value is the prefix length, not the length of the function.
  String8 plain    = str8_lit("\xB8\x01\x00\x00\x00\xC3");
  String8 zero     = str8_lit("\x00\x00\x00\x00\xB8\x02\x00\x00\x00\xC3");
  String8 nonzero  = str8_lit("\x00\x00\x00\xA5\xB8\x03\x00\x00\x00\xC3");
  String8 nonzero2 = str8_lit("\x5A\x00\x00\x00\xB8\x04\x00\x00\x00\xC3");
  struct {
    String8 data[2];
    U32 value[2];
    COFF_ComdatSelectType selection[2];
    S32 winner; // -1 means the first input must win.
  } cases[] = {
    {{plain, nonzero},    {0, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, 1},
    {{zero, nonzero},     {4, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, 1},
    {{nonzero, nonzero2}, {4, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, -1},
    {{plain, zero},       {0, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, -1},
    {{plain, plain},      {0, 0},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, -1},
    {{zero, zero},        {4, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, -1},
    // Out-of-range values must not turn function bytes into a valid prefix.
    {{plain, nonzero},    {7, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, 1},
    {{plain, nonzero},    {max_U32, 4}, {COFF_ComdatSelect_Any, COFF_ComdatSelect_Any}, 1},
    // Equal-sized Largest/SameSize and Any promoted to Largest retain input order.
    {{zero, nonzero},     {4, 4},       {COFF_ComdatSelect_Largest, COFF_ComdatSelect_Largest}, -1},
    {{zero, nonzero},     {4, 4},       {COFF_ComdatSelect_SameSize, COFF_ComdatSelect_SameSize}, -1},
    {{zero, nonzero},     {4, 4},       {COFF_ComdatSelect_Any, COFF_ComdatSelect_Largest}, -1},
  };
  for (U64 case_idx = 0; case_idx < ArrayCount(cases); case_idx += 1) {
    for (U32 obj_idx = 0; obj_idx < 2; obj_idx += 1) {
      T_Ok(t_write_def_obj(obj_idx ? "second.obj" : "first.obj", (T_COFF_DefObj){
        .machine = T_COFF_DefSetMachine(X64),
        .sections = (T_COFF_DefSection[]){
          {"text", ".text", cases[case_idx].data[obj_idx], .flags = "rx:code",
           .raw_flags = COFF_SectionFlag_LnkCOMDAT}, {0}},
        .symbols = (T_COFF_DefSymbol[]){
          T_COFF_DefSymbol_Secdef("text", cases[case_idx].selection[obj_idx]),
          T_COFF_DefSymbol_ExternFunc("entry", "text", cases[case_idx].value[obj_idx]), {0}},
      }));
    }
    for (U32 reverse = 0; reverse < 2; reverse += 1) {
      for (U32 workers = 1; workers <= 4; workers += 3) {
        t_invoke_linkerf("/subsystem:console /entry:entry /nodefaultlib /opt:ref,noicf /rad_workers:%u /out:prefix.exe %s",
                         workers, reverse ? "second.obj first.obj" : "first.obj second.obj");
        T_Ok(g_last_exit_code == 0);
        String8 image = t_read_file(arena, str8_lit("prefix.exe"));
        PE_BinInfo bin = pe_bin_info_from_data(arena, image);
        U32 winner = cases[case_idx].winner < 0 ? reverse : (U32)cases[case_idx].winner;
        U64 entry_off = pe_foff_from_voff(image, &bin, bin.entry_point);
        U32 prefix_size = cases[case_idx].value[winner];
        T_Ok(entry_off >= prefix_size);
        if (entry_off >= prefix_size) {
          String8 actual = str8_substr(image, r1u64s(entry_off - prefix_size, cases[case_idx].data[winner].size));
          T_Ok(str8_match(actual, cases[case_idx].data[winner], 0));
        }
      }
    }
  }
}

TEST(comdat_any)
{
  T_Ok(t_write_def_obj("1.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "test", ".test$mn", str8_lit("1"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("test", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_ExternFunc("TEST", "test", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("2.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "test", ".test$mn", str8_lit("2"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("test", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("TEST", "test", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
                      "\xC3"), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  {
    t_invoke_linkerf("/subsystem:console /entry:entry /out:1.exe 1.obj 2.obj entry.obj");
    T_Ok(g_last_exit_code == 0);
    String8             exe           = t_read_file(arena, str8_lit("1.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".test"));
    String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("1"), 0));
  }

  {
    t_invoke_linkerf("/subsystem:console /entry:entry /out:2.exe 2.obj 1.obj entry.obj");
    T_Ok(g_last_exit_code == 0);
    String8             exe           = t_read_file(arena, str8_lit("2.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".test"));
    String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("2"), 0));
  }
}

// MSVC vftables use COMDAT sections whose public symbol can start past the
// section definition symbol; references to a replaced copy must target the winner.
TEST(comdat_external_symbol_at_nonzero_offset)
{
  U8 data[16] = {0};
  U8 ptr[8] = {0};
  U8 text[] = {
    0x48, 0x8D, 0x05, 0, 0, 0, 0, // lea rax, [rip + foo]
    0xC3
  };

  T_Ok(t_write_def_obj("leader.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".rdata", str8_array_fixed(data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("foo", "data", 8),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("ref.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".rdata", str8_array_fixed(data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "ptr", ".data", str8_array_fixed(ptr), .flags = "rw:data@8", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "foo"),
        {0}
      }},
      { "text", ".text", str8_array_fixed(text), .flags = "rx:code@1", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Rel32, 3, "foo"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("foo", "data", 8),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:a.exe leader.obj ref.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *rdata_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  COFF_SectionHeader *text_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(rdata_section != 0);
  T_Ok(data_section != 0);
  T_Ok(text_section != 0);

  U64 actual_ptr = 0;
  str8_deserial_read_struct(exe, data_section->foff, &actual_ptr);
  U64 expected_ptr = pe.image_base + rdata_section->voff + 8;
  T_Ok(actual_ptr == expected_ptr);

  S32 lea_disp = 0;
  str8_deserial_read_struct(exe, text_section->foff + 3, &lea_disp);
  U64 actual_lea_target = text_section->voff + 7 + lea_disp;
  U64 expected_lea_target = rdata_section->voff + 8;
  T_Ok(actual_lea_target == expected_lea_target);
}

TEST(comdat_external_symbol_at_zero_offset)
{
  U8 data[8] = {0};
  U8 ptr[8] = {0};
  U8 text[] = {
    0x48, 0x8D, 0x05, 0, 0, 0, 0, // lea rax, [rip + foo]
    0xC3
  };

  T_Ok(t_write_def_obj("leader.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".rdata", str8_array_fixed(data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("foo", "data", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("ref.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".rdata", str8_array_fixed(data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "ptr", ".data", str8_array_fixed(ptr), .flags = "rw:data@8", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "foo"),
        {0}
      }},
      { "text", ".text", str8_array_fixed(text), .flags = "rx:code@1", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Rel32, 3, "foo"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("foo", "data", 0),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:a.exe leader.obj ref.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *rdata_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  COFF_SectionHeader *text_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(rdata_section != 0);
  T_Ok(data_section != 0);
  T_Ok(text_section != 0);

  U64 actual_ptr = 0;
  str8_deserial_read_struct(exe, data_section->foff, &actual_ptr);
  U64 expected_ptr = pe.image_base + rdata_section->voff;
  T_Ok(actual_ptr == expected_ptr);

  S32 lea_disp = 0;
  str8_deserial_read_struct(exe, text_section->foff + 3, &lea_disp);
  U64 actual_lea_target = text_section->voff + 7 + lea_disp;
  U64 expected_lea_target = rdata_section->voff;
  T_Ok(actual_lea_target == expected_lea_target);
}

// Duplicate COMDAT sections can have identical bytes while their symbol tables
// disagree about where a same-named public symbol points inside the section.
// This mirrors MSVC vftable COMDATs: the selected copy may have leading RTTI data
// at offset 0 and the vftable symbol at offset 8, while a discarded copy's
// vftable symbol is at offset 0. Relocations against the discarded symbol must
// use the selected symbol's value, not just the selected section contribution
// plus the discarded symbol's original offset.
TEST(comdat_external_symbol_uses_leader_offset)
{
  U8 leader_data[16] = {0};
  U8 ref_data[16] = {0};
  U8 ptr[8] = {0};
  U8 text[] = {
    0x48, 0x8D, 0x05, 0, 0, 0, 0, // lea rax, [rip + ??_7X]
    0xC3
  };

  T_Ok(t_write_def_obj("leader.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "vftable", ".rdata", str8_array_fixed(leader_data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("vftable", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("??_7X@@6B@", "vftable", 8),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("ref.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "vftable", ".rdata", str8_array_fixed(ref_data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "ptr", ".data", str8_array_fixed(ptr), .flags = "rw:data@8", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "??_7X@@6B@"),
        {0}
      }},
      { "text", ".text", str8_array_fixed(text), .flags = "rx:code@1", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Rel32, 3, "??_7X@@6B@"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("vftable", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("??_7X@@6B@", "vftable", 0),
      T_COFF_DefSymbol_ExternFunc("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:a.exe leader.obj ref.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *rdata_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  COFF_SectionHeader *text_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(rdata_section != 0);
  T_Ok(data_section != 0);
  T_Ok(text_section != 0);

  U64 actual_ptr = 0;
  str8_deserial_read_struct(exe, data_section->foff, &actual_ptr);
  U64 expected_ptr = pe.image_base + rdata_section->voff + 8;
  T_Ok(actual_ptr == expected_ptr);

  S32 lea_disp = 0;
  str8_deserial_read_struct(exe, text_section->foff + 3, &lea_disp);
  U64 actual_lea_target = text_section->voff + 7 + lea_disp;
  U64 expected_lea_target = rdata_section->voff + 8;
  T_Ok(actual_lea_target == expected_lea_target);
}

// Chromium has duplicate vftable COMDATs where the referencing copy is an
// IMAGE_COMDAT_SELECT_ANY section with the public vftable at offset 0, while
// the selected IMAGE_COMDAT_SELECT_LARGEST copy has the same public symbol at
// offset 8. Relocations in the discarded object must resolve to the selected
// public symbol, not to the discarded section.
TEST(comdat_largest_external_symbol_uses_selected_offset)
{
  U8 discarded_data[16] = {0};
  U8 selected_data[24] = {0};
  U8 ptr[16] = {0};
  U8 selected_text[] = { 0xC3 };
  U8 text[] = {
    0x48, 0x8D, 0x05, 0, 0, 0, 0, // lea rax, [rip + ??_7X]
    0xC3
  };

  T_Ok(t_write_def_obj("discarded.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "vftable", ".rdata", str8_array_fixed(discarded_data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "ptr", ".data", str8_array_fixed(ptr), .flags = "rw:data@8", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "??_7X@@6B@"),
        T_COFF_DefReloc(X64_Addr64, 8, "force_selected"),
        {0}
      }},
      { "text", ".text", str8_array_fixed(text), .flags = "rx:code@1", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Rel32, 3, "??_7X@@6B@"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("vftable", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("??_7X@@6B@", "vftable", 0),
      T_COFF_DefSymbol_Undef("force_selected"),
      T_COFF_DefSymbol_ExternFunc("entry", "text", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_lib("selected.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("selected.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "vftable", ".rdata", str8_array_fixed(selected_data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
            { "force_text", ".text", str8_array_fixed(selected_text), .flags = "rx:code@1" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Secdef("vftable", COFF_ComdatSelect_Largest),
            T_COFF_DefSymbol_Extern("??_7X@@6B@", "vftable", 8),
            T_COFF_DefSymbol_ExternFunc("force_selected", "force_text", 0),
            {0}
          }
        }
      },
      {0}
    }
  }));

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:a.exe /opt:ref,noicf discarded.obj selected.lib");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *rdata_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  COFF_SectionHeader *text_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(rdata_section != 0);
  T_Ok(data_section != 0);
  T_Ok(text_section != 0);

  U64 actual_ptr = 0;
  str8_deserial_read_struct(exe, data_section->foff, &actual_ptr);
  U64 expected_ptr = pe.image_base + rdata_section->voff + 8;
  T_Ok(actual_ptr == expected_ptr);

  S32 lea_disp = 0;
  str8_deserial_read_struct(exe, text_section->foff + 3, &lea_disp);
  U64 actual_lea_target = text_section->voff + 7 + lea_disp;
  U64 expected_lea_target = rdata_section->voff + 8;
  T_Ok(actual_lea_target == expected_lea_target);
}

TEST(icf_vftable_external_symbol_at_nonzero_offset)
{
  U8 entry_text[] = {
    0x48, 0x8D, 0x05, 0, 0, 0, 0, // lea rax, [rip + ??_7B]
    0xC3, // ret
  };
  U8 vftable_data[16] = {0};
  U8 addresses[16] = {0};

  T_Ok(t_write_def_obj("vftable.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Rel32, 3, "??_7B@@6B@"),
        {0}
      }},
      { "vftable_a", ".rdata$vt", str8_array_fixed(vftable_data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "vftable_b", ".rdata$vt", str8_array_fixed(vftable_data), .flags = "r:data@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@8", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "??_7A@@6B@"),
        T_COFF_DefReloc(X64_Addr64, 8, "??_7B@@6B@"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("vftable_a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("vftable_b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("??_R4A@@6B@", "vftable_a", 0),
      T_COFF_DefSymbol_Extern("??_7A@@6B@", "vftable_a", 8),
      T_COFF_DefSymbol_Extern("??_R4B@@6B@", "vftable_b", 0),
      T_COFF_DefSymbol_Extern("??_7B@@6B@", "vftable_b", 8),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses vftable.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *rdata_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".rdata"));
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  COFF_SectionHeader *text_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(rdata_section != 0);
  T_Ok(data_section != 0);
  T_Ok(text_section != 0);

  U64 a_vftable_ptr = 0;
  U64 b_vftable_ptr = 0;
  str8_deserial_read_struct(exe, data_section->foff + 0, &a_vftable_ptr);
  str8_deserial_read_struct(exe, data_section->foff + 8, &b_vftable_ptr);
  T_Ok(a_vftable_ptr != 0);
  T_Ok(b_vftable_ptr != 0);
  T_Ok((a_vftable_ptr - pe.image_base - rdata_section->voff) % sizeof(vftable_data) == 8);
  T_Ok((b_vftable_ptr - pe.image_base - rdata_section->voff) % sizeof(vftable_data) == 8);

  S32 lea_disp = 0;
  str8_deserial_read_struct(exe, text_section->foff + 3, &lea_disp);
  U64 actual_lea_target = text_section->voff + 7 + lea_disp;
  T_Ok(actual_lea_target == b_vftable_ptr - pe.image_base);
}

// A referenced zero-sized COMDAT symbol is meaningful enough for
// relocations, even though the COMDAT contributes no bytes to the image.
TEST(zero_length_comdat_referenced_by_reloc)
{
  U8 data[8] = {0};

  T_Ok(t_write_entry_obj());
  T_Ok(t_write_def_obj("ref.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "pad", ".rdata$a", str8_lit("xy"), .flags = "r:data@1" },
      { "empty", ".rdata$b", str8_zero(), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "data", ".data", str8_array_fixed(data), .flags = "rw:data", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "EMPTY"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("empty", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("EMPTY", "empty", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref entry.obj ref.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  COFF_SectionHeader *rdata_section = coff_section_header_from_name(str8_zero(), section_table, pe.section_count, str8_lit(".rdata"));
  COFF_SectionHeader *data_section  = coff_section_header_from_name(str8_zero(), section_table, pe.section_count, str8_lit(".data"));
  T_Ok(rdata_section != 0);
  T_Ok(data_section != 0);

  U64 empty_va = 0;
  str8_deserial_read_struct(exe, data_section->foff, &empty_va);
  B32 empty_after_pad = empty_va >= pe.image_base + rdata_section->voff + 2;
  T_Ok(empty_after_pad);

  U64 empty_off_in_rdata = empty_va - pe.image_base - rdata_section->voff;
  T_Ok(rdata_section->foff + empty_off_in_rdata <= exe.size);
  T_Ok(exe.str[rdata_section->foff + empty_off_in_rdata - 2] == 'x');
  T_Ok(exe.str[rdata_section->foff + empty_off_in_rdata - 1] == 'y');
}

TEST(zero_length_static_comdat_referenced_by_reloc)
{
  if (t_id_linker() != Linker_radlink) { return; }

  U8 text[] = {
    0x48, 0x8D, 0x05, 0, 0, 0, 0, // lea rax, [rip + EMPTY]
    0xC3
  };

  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "empty", ".rdata", str8_zero(), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "text", ".text", str8_array_fixed(text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Rel32, 3, "EMPTY"),
        {0}
      }},
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("empty", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Static("EMPTY", "empty", 0),
      T_COFF_DefSymbol_Secdef("text", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,noicf test.obj");
  T_Ok(g_last_exit_code == 0);
}

TEST(comdat_no_duplicates)
{
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "a"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("a"),
      {0}
    }
  }));

  String8 test_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "test", ".test", str8_lit("a"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("test", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("a", "test", 0),
      {0}
    }
  });
  T_Ok(t_write_file(str8_lit("a.obj"), test_obj));
  T_Ok(t_write_file(str8_lit("b.obj"), test_obj));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) { T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol); }

  t_invoke_linkerf("/subsystem:console /entry:entry /out:b.exe a.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("b.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".test"));
  T_Ok(sect);
  String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
  T_Ok(str8_match(data, str8_lit("a"), 0));
}

TEST(comdat_same_size)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".a", str8_lit("a"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_SameSize),
      T_COFF_DefSymbol_Extern("TEST", "a", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "b", ".b", str8_lit("b"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_SameSize),
      T_COFF_DefSymbol_Extern("TEST", "b", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("c.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "c", ".c", str8_lit("cc"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("c", COFF_ComdatSelect_SameSize),
      T_COFF_DefSymbol_Extern("TEST", "c", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a"));
    T_Ok(sect != 0);
    String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("a"), 0));
  }

  t_invoke_linkerf("/subsystem:console /entry:entry /out:b.exe a.obj b.obj c.obj entry.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) { T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol); }
}

TEST(comdat_exact_match)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".a", str8_lit("a"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_ExactMatch),
      T_COFF_DefSymbol_Extern("TEST", "a", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("a2.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a2", ".a2", str8_lit("a"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a2", COFF_ComdatSelect_ExactMatch),
      T_COFF_DefSymbol_Extern("TEST", "a2", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "b", ".b", str8_lit("b"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_ExactMatch),
      T_COFF_DefSymbol_Extern("TEST", "b", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj b.obj");
  T_Ok(g_last_exit_code != 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:b.exe entry.obj a2.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("b.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a2"));
    T_Ok(sect != 0);
    String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("a"), 0));
  }
}

TEST(comdat_largest)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".a", str8_lit("a"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "a", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "b", ".b", str8_lit("bb"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "b", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("c.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "c", ".c", str8_lit("c"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("c", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "c", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /out:a.exe /entry:entry entry.obj a.obj b.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *discard_sect  = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a"));
    T_Ok(discard_sect == 0);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".b"));
    T_Ok(sect != 0);
    String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("bb"), 0));
  }

  t_invoke_linkerf("/subsystem:console /out:b.exe /entry:entry entry.obj c.obj a.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("b.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".c"));
    T_Ok(sect != 0);
    String8             data          = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));
    T_Ok(str8_match(data, str8_lit("c"), 0));
  }
}

TEST(comdat_associative)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", "a", str8_lit("a"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "aa", "aa", str8_lit("aa"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "a", 0),
      T_COFF_DefSymbol_Associative("aa", "a"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "bb", "bb", str8_lit("bb"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "b", "b", str8_lit("b"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "bbb", "bbb", str8_lit("bbb"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("bb", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Associative("b", "bb"),
      T_COFF_DefSymbol_Associative("bbb", "bb"),
      T_COFF_DefSymbol_Extern("TEST", "bb", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj b.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *a   = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("a"));
  COFF_SectionHeader *aa  = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("aa"));
  COFF_SectionHeader *b   = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("b"));
  COFF_SectionHeader *bb  = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("bb"));
  COFF_SectionHeader *bbb = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit("bbb"));
  T_Ok(a == 0);
  T_Ok(aa == 0);
  T_Ok(b != 0);
  T_Ok(bb != 0);
  T_Ok(bbb != 0);
  String8 b_data = str8_substr(exe, rng_1u64(b->foff, b->foff + b->vsize));
  String8 bb_data = str8_substr(exe, rng_1u64(bb->foff, bb->foff + bb->vsize));
  String8 bbb_data = str8_substr(exe, rng_1u64(bbb->foff, bbb->foff + bbb->vsize));
  T_Ok(str8_match(b_data, str8_lit("b"), 0));
  T_Ok(str8_match(bb_data, str8_lit("bb"), 0));
  T_Ok(str8_match(bbb_data, str8_lit("bbb"), 0));
}

TEST(comdat_associative_loop)
{
  T_Ok(t_write_def_obj("loop.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "aaaa", ".aaaa", str8_lit("aaaa"), .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "aa",   ".aa",   str8_lit("aa"),   .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "a",    ".a",    str8_lit("a"),    .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "aaa",  ".aaa",  str8_lit("aaa"),  .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Associative("aaa", "aa"),
      T_COFF_DefSymbol_Associative("aaaa", "aaa"),
      T_COFF_DefSymbol_Associative("a", "aa"),
      T_COFF_DefSymbol_Associative("aa", "a"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe loop.obj entry.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) { T_Ok(g_last_exit_code == LNK_Error_AssociativeLoop); }
}

TEST(comdat_associative_non_comdat)
{
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".a", str8_lit("a"), .flags = "rw:data" },
      { "b", ".b", str8_lit("b"), .flags = "rw:data" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("TEST", "a", 0),
      T_COFF_DefSymbol_Associative("b", "a"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj test.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *a             = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a"));
  COFF_SectionHeader *b             = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".b"));
  T_Ok(a != 0);
  T_Ok(b != 0);
  String8             a_data        = str8_substr(exe, rng_1u64(a->foff, a->foff + a->vsize));
  String8             b_data        = str8_substr(exe, rng_1u64(b->foff, b->foff + b->vsize));
  T_Ok(str8_match(a_data, str8_lit("a"), 0));
  T_Ok(str8_match(b_data, str8_lit("b"), 0));
}

TEST(comdat_associative_out_of_bounds)
{
  {
    String8 obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "a", ".a", str8_lit("a"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
        { "aa", ".aa", str8_lit("aa"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_Any),
        T_COFF_DefSymbol_Extern("TEST", "a", 0),
        T_COFF_DefSymbol_Associative("aa", "a"),
        {0}
      }
    });
    {
      COFF_FileHeaderInfo header = coff_file_header_info_from_data(obj);
      String8 string_table = str8_substr(obj, header.string_table_range);
      String8 symbol_table = str8_substr(obj, header.symbol_table_range);
      COFF_ParsedSymbol symbol = coff_parse_symbol(header, string_table, symbol_table, 3);
      AssertAlways(str8_match(symbol.name, str8_lit(".aa"), 0));
      AssertAlways(symbol.aux_symbol_count == 1);
      COFF_Symbol16 *symbol16 = symbol.raw_symbol;
      COFF_SymbolSecDef *secdef = (COFF_SymbolSecDef *)(symbol16 + 1);
      secdef->number_lo = 321;
    }
    T_Ok(t_write_file(str8_lit("bad.obj"), obj));
  }

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj bad.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) { T_Ok(g_last_exit_code == LNK_Error_IllData); }
}

TEST(comdat_with_offset)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "rdata", ".rdata", str8_lit_cstr("1Hello, World!"), .flags = "r:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("rdata", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "rdata", 1),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "rdata", ".rdata", str8_lit_cstr("Hello, World!"), .flags = "r:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("rdata", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "rdata", 1),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);
}

TEST(reloc_against_removed_comdat)
{
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "rdata", ".rdata", str8_lit_cstr("1Hello, World!"), .flags = "r:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("rdata", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "rdata", 1),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "comdat", ".rdata", str8_lit_cstr("H"), .flags = "r:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "regular", ".rdata", str8_lit_comp("\x00\x00\x00\x00"), .flags = "r:data",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "STATIC"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("comdat", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "comdat", 1),
      T_COFF_DefSymbol_Static("STATIC", "comdat", 2),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);
}

TEST(comdat_vs_larger_common)
{
  T_Ok(t_write_def_obj("comdat.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "rdata", ".rdata", str8_lit_comp("\x01\x02\x03\x04"), .flags = "r:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("rdata", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("TEST", "rdata", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("common.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Common("TEST", 16), {0} }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"                         // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 3, "TEST"), {0} }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  char *orders[] = {
    "comdat.obj common.obj entry.obj", // COMDAT defined first, replaced by common
    "common.obj comdat.obj entry.obj", // common defined first, COMDAT discarded on arrival
  };
  for EachElement(i, orders) {
    t_invoke_linkerf("/subsystem:console /entry:entry /nodefaultlib /opt:noref,noicf /out:a.exe %s", orders[i]);
    T_Ok(g_last_exit_code == 0);

    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);

    // common symbol must win and land in .bss
    COFF_SectionHeader *bss = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".bss"));
    T_Ok(bss != 0);
    T_Ok(bss->vsize >= 16);

    // reloc against TEST must resolve into the common block, not the discarded COMDAT
    COFF_SectionHeader *text = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
    T_Ok(text != 0);
    String8 text_data = str8_substr(exe, rng_1u64(text->foff, text->foff + text->fsize));
    T_Ok(text_data.size >= 7);
    U32     test_rva  = *(U32 *)(text_data.str + 3);
    T_Ok(bss->voff <= test_rva && test_rva < bss->voff + bss->vsize);
  }
}

TEST(sect_align)
{
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "shift", ".a", str8_lit("q"), .flags = "rw:data" },
      { "none", ".a", str8_lit("abc"), .flags = "rw:data" },
      { "a1", ".a", str8_lit("wr"), .flags = "rw:data@1" },
      { "a2", ".a", str8_lit("e"), .flags = "rw:data@2" },
      { "a4", ".a", str8_lit("ttttt"), .flags = "rw:data@4" },
      { "a8", ".a", str8_lit("g"), .flags = "rw:data@8" },
      { "a16", ".a", str8_lit("o"), .flags = "rw:data@16" },
      { "a32", ".a", str8_lit("p"), .flags = "rw:data@32" },
      { "a64", ".a", str8_lit("f"), .flags = "rw:data@64" },
      { "a128", ".a", str8_lit("x"), .flags = "rw:data@128" },
      { "a256", ".a", str8_lit("c"), .flags = "rw:data@256" },
      { "a512", ".a", str8_lit("v"), .flags = "rw:data@512" },
      { "a1024", ".a", str8_lit("b"), .flags = "rw:data@1024" },
      { "a2048", ".a", str8_lit("n"), .flags = "rw:data@2048" },
      { "a4096", ".a", str8_lit("m"), .flags = "rw:data@4096" },
      { "a8192", ".a", str8_lit("z"), .flags = "rw:data@8192" },
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("my_entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:my_entry /out:a.exe /align:8192 test.obj");

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *sect = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".a"));
  T_Ok(sect);
  String8 sect_data = str8_substr(exe, rng_1u64(sect->foff, sect->foff + sect->vsize));

  String8 shift = str8_substr(sect_data, rng_1u64(0, 1));
  T_Ok(str8_match(shift, str8_lit("q"), 0));
  String8 a_none = str8_substr(sect_data, rng_1u64(16, 16 + 3));
  T_Ok(str8_match(a_none, str8_lit("abc"), 0));
  String8 a_1 = str8_substr(sect_data, rng_1u64(19, 21));
  T_Ok(str8_match(a_1, str8_lit("wr"), 0));
  String8 a_2 = str8_substr(sect_data, rng_1u64(22, 23));
  T_Ok(str8_match(a_2, str8_lit("e"), 0));
  String8 a_4 = str8_substr(sect_data, rng_1u64(24, 29));
  T_Ok(str8_match(a_4, str8_lit("ttttt"), 0));
  String8 a_8 = str8_substr(sect_data, rng_1u64(32, 33));
  T_Ok(str8_match(a_8, str8_lit("g"), 0));
  String8 a_16 = str8_substr(sect_data, rng_1u64(48, 49));
  T_Ok(str8_match(a_16, str8_lit("o"), 0));
  String8 a_32 = str8_substr(sect_data, rng_1u64(64, 65));
  T_Ok(str8_match(a_32, str8_lit("p"), 0));
  String8 a_64 = str8_substr(sect_data, rng_1u64(128, 129));
  T_Ok(str8_match(a_64, str8_lit("f"), 0));
  String8 a_128 = str8_substr(sect_data, rng_1u64(256, 257));
  T_Ok(str8_match(a_128, str8_lit("x"), 0));
  String8 a_256 = str8_substr(sect_data, rng_1u64(512, 513));
  T_Ok(str8_match(a_256, str8_lit("c"), 0));
  String8 a_512 = str8_substr(sect_data, rng_1u64(1024, 1025));
  T_Ok(str8_match(a_512, str8_lit("v"), 0));
  String8 a_1024 = str8_substr(sect_data, rng_1u64(2048, 2049));
  T_Ok(str8_match(a_1024, str8_lit("b"), 0));
  String8 a_2048 = str8_substr(sect_data, rng_1u64(4096, 4097));
  T_Ok(str8_match(a_2048, str8_lit("n"), 0));
  String8 a_4096 = str8_substr(sect_data, rng_1u64(8192, 8193));
  T_Ok(str8_match(a_4096, str8_lit("m"), 0));
  String8 a_8192 = str8_substr(sect_data, rng_1u64(16384, 16385));
  T_Ok(str8_match(a_8192, str8_lit("z"), 0));
}

TEST(alt_name)
{
  // Inspect an RVA relocation instead of merely accepting a successful link.
  // Separate sections and nonzero symbol offsets distinguish the selected target
  // without depending on a particular linker's section ordering or image layout.
  T_COFF_DefObj target = {
    .machine  = T_COFF_DefSetMachine(X64),
    .path     = str8_lit("target.obj"),
    .sections = (T_COFF_DefSection[]){
      { "data", ".target", str8_lit("pad!TEST"), .flags = "rw:data@4" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("test", "data", 4),
      {0}
    }
  };

  T_COFF_DefObj primary = {
    .machine  = T_COFF_DefSetMachine(X64),
    .path     = str8_lit("foo.obj"),
    .sections = (T_COFF_DefSection[]){
      { "data", ".primary", str8_lit("pad!REAL"), .flags = "rw:data@4" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("foo", "data", 4),
      {0}
    }
  };

  T_COFF_DefObj weak = {
    .machine = T_COFF_DefSetMachine(X64),
    .path    = str8_lit("weak.obj"),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("test"),
      T_COFF_DefSymbol_Weak("altsym", COFF_WeakExt_SearchAlias, "test"),
      T_COFF_DefSymbol_AbsExtern("alias_anchor", 1),
      {0}
    }
  };

  T_Ok(t_write_def_obj("target.obj", target));
  T_Ok(t_write_def_obj("foo.obj", primary));
  T_Ok(t_write_def_obj("weak.obj", weak));
  T_Ok(t_write_entry_obj());
  T_Ok(t_write_def_obj("ref.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "probe", ".probe", str8_lit_comp("\0\0\0\0"), .flags = "rw:data@4",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "foo"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Undef("foo"), {0} }
  }));

  // Use ADDR32 for the absolute target: LINK rejects absolute ADDR32NB fixups.
  T_Ok(t_write_def_obj("ref_absolute.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "probe", ".probe", str8_lit_comp("\0\0\0\0"), .flags = "rw:data@4",
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32, 0, "foo"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Undef("foo"), {0} }
  }));

  // Same-object weak target, as in LLVM's alternatename-alias.s.
  T_Ok(t_write_def_obj("weak_local.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = target.sections,
    .symbols  = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("test", "data", 4),
      T_COFF_DefSymbol_Weak("altsym", COFF_WeakExt_SearchAlias, "test"),
      {0}
    }
  }));
  // A local default is identified by its object-local tag, not its spelling.
  T_Ok(t_write_def_obj("weak_static.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = target.sections,
    .symbols  = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Static("local_target", "data", 4),
      T_COFF_DefSymbol_Weak("altsym", COFF_WeakExt_SearchAlias, "local_target"),
      {0}
    }
  }));
  T_Ok(t_write_def_obj("global_target.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = primary.sections,
    .symbols  = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern("local_target", "data", 4), {0} }
  }));
  T_Ok(t_write_def_obj("override.obj", (T_COFF_DefObj){
    .machine  = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".chosen", str8_lit("pad!OVER"), .flags = "rw:data@4" }, {0}
    },
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_Extern("altsym", "data", 4), {0} }
  }));
  T_Ok(t_write_def_obj("absolute.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){ T_COFF_DefSymbol_AbsExtern("absolute", 0x1234), {0} }
  }));

  struct {
    char             *path;
    char             *name;
    char             *tag;
    COFF_WeakExtType  type;
  } aliases[] = {
    { "weak_chain.obj",  "altsym", "middle",  COFF_WeakExt_SearchAlias    },
    { "weak_middle.obj", "middle", "test",    COFF_WeakExt_SearchAlias    },
    { "anti.obj",        "altsym", "test",    COFF_WeakExt_AntiDependency },
    { "anti_middle.obj", "middle", "test",    COFF_WeakExt_AntiDependency },
    { "missing.obj",     "altsym", "missing", COFF_WeakExt_SearchAlias    },
    { "cycle_tail.obj",  "middle", "altsym",  COFF_WeakExt_SearchAlias    },
    { "source_weak.obj", "foo",    "test",    COFF_WeakExt_SearchAlias    },
    { "weak_nolib.obj",  "altsym", "test",    COFF_WeakExt_NoLibrary      },
    { "weak_lib.obj",    "altsym", "test",    COFF_WeakExt_SearchLibrary  },
  };
  for EachElement(i, aliases) {
    T_Ok(t_write_def_obj(aliases[i].path, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Undef(aliases[i].tag),
        T_COFF_DefSymbol_Weak(aliases[i].name, aliases[i].type, aliases[i].tag),
        {0}
      }
    }));
  }

  T_Ok(t_write_def_obj("directive.obj",      (T_COFF_DefObj){ .directives = (char *[]){ "/alternatename:foo=test",   0 } }));
  T_Ok(t_write_def_obj("weak_directive.obj", (T_COFF_DefObj){ .directives = (char *[]){ "/alternatename:foo=altsym", 0 } }));
  T_Ok(t_write_def_obj("conflict.obj",       (T_COFF_DefObj){ .directives = (char *[]){ "/alternatename:foo=other",  0 } }));
  T_Ok(t_write_file(str8_lit("alternate.rsp"), str8_lit("/alternatename:foo=test")));

  T_COFF_DefObj  lib_objs[]  = { target, primary, weak };
  char          *lib_paths[] = { "target.lib", "foo.lib", "weak.lib" };
  for EachElement(i, lib_objs) {
    T_Ok(t_write_def_lib(lib_paths[i], (T_COFF_DefLib){
      .emit_second_member = 1,
      .members            = (T_COFF_DefLibMember[]){ { .type = T_COFF_DefLibMember_Obj, .obj = lib_objs[i] }, {0} }
    }));
  }

  // Extracting the fallback unnecessarily must fail, even if its data is unused.
  T_Ok(t_write_def_lib("poison.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){ { .type = T_COFF_DefLibMember_Obj, .obj = {
      .path     = str8_lit("poison.obj"),
      .machine  = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "data", ".poison", str8_lit_comp("\0\0\0\0"), .flags = "rw:data@4",
          .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "poison_missing"), {0} } },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Extern("test", "data", 0),
        T_COFF_DefSymbol_Undef("poison_missing"),
        {0}
      }
    } }, {0} }
  }));

  struct {
    char *name;
    char *options;
    char *inputs;
    B32   success;
    char *section; // NULL on success means an absolute symbol value.
    U32   offset;
    LNK_ErrorCode error; // Defaults to UnresolvedSymbol for negative cases.
  } cases[] = {
    { "direct",              "/alternatename:foo=test",                          "target.obj",         1, ".target",   4 },
    { "identical_duplicate", "/alternatename:foo=test /alternatename:foo=test", "target.obj",          1, ".target",   4 },
    { "absolute",            "/alternatename:foo=absolute",                      "absolute.obj",       1, 0,           0x1234 },
    { "primary_before",      "/alternatename:foo=test",                          "foo.obj target.obj", 1, ".primary",  4 },
    { "primary_after",       "/alternatename:foo=test",                          "target.obj foo.obj", 1, ".primary",  4 },
    { "primary_missing_alt", "/alternatename:foo=missing",                       "foo.obj",            1, ".primary",  4 },
    { "primary_self",        "/alternatename:foo=foo",                           "foo.obj",            1, ".primary",  4 },
    { "unused_mapping",      "/alternatename:unused=missing",                    "foo.obj",            1, ".primary",  4 },
    { "unused_cycle",        "/alternatename:unused=other /alternatename:other=unused", "foo.obj",     1, ".primary",  4 },

    // Object-file and response-file directives have the same fallback semantics.
    { "directive_before",    "",                                                 "directive.obj target.obj",       1, ".target",   4 },
    { "directive_after",     "",                                                 "target.obj directive.obj",       1, ".target",   4 },
    { "directive_duplicate", "/alternatename:foo=test",                          "directive.obj target.obj",       1, ".target",   4 },
    { "response_file",       "@alternate.rsp",                                   "target.obj",                     1, ".target",   4 },

    // Archive search must prefer the primary name and avoid unused fallbacks.
    { "archive_target",      "/alternatename:foo=test",                          "target.lib",                     1, ".target",   4 },
    { "archive_primary",     "/alternatename:foo=test",                          "target.obj foo.lib",             1, ".primary",  4 },
    { "archives_before",     "/alternatename:foo=test",                          "foo.lib target.lib",             1, ".primary",  4 },
    { "archives_after",      "/alternatename:foo=test",                          "target.lib foo.lib",             1, ".primary",  4 },
    { "unused_fallback_lib", "/alternatename:foo=test",                          "foo.obj poison.lib",             1, ".primary",  4 },
    { "unused_mapping_lib",  "/alternatename:unused=test",                       "foo.obj poison.lib",             1, ".primary",  4 },
    { "required_poison_lib", "/alternatename:foo=test",                          "poison.lib",                     0 },

    // An ordinary weak alias is a valid target; its prevailing definition wins.
    { "weak_local",          "/alternatename:foo=altsym",                        "weak_local.obj",                            1, ".target", 4 },
    { "weak_before",         "/alternatename:foo=altsym",                        "weak.obj target.obj",                       1, ".target", 4 },
    { "weak_after",          "/alternatename:foo=altsym",                        "target.obj weak.obj",                       1, ".target", 4 },
    { "weak_chain_before",   "/alternatename:foo=altsym",                        "weak_chain.obj weak_middle.obj target.obj", 1, ".target", 4 },
    { "weak_chain_after",    "/alternatename:foo=altsym",                        "target.obj weak_middle.obj weak_chain.obj", 1, ".target", 4 },
    { "weak_override_first", "/alternatename:foo=altsym",                        "override.obj weak.obj target.obj",          1, ".chosen", 4 },
    { "weak_override_last",  "/alternatename:foo=altsym",                        "weak.obj target.obj override.obj",          1, ".chosen", 4 },
    { "weak_source",         "/alternatename:foo=missing",                       "source_weak.obj target.obj",                1, ".target", 4 },
    { "weak_directive",      "",                                                 "weak_directive.obj weak.obj target.obj",    1, ".target", 4 },
    { "weak_archive",        "/alternatename:foo=altsym /include:alias_anchor",  "weak.lib target.obj",                       1, ".target", 4 },
    { "weak_target_archive", "/alternatename:foo=altsym",                        "weak.obj target.lib",                       1, ".target", 4 },
    { "weak_nolib_target",   "/alternatename:foo=altsym",                        "weak_nolib.obj target.obj",                 1, ".target", 4 },
    { "weak_lib_target",     "/alternatename:foo=altsym",                        "weak_lib.obj target.obj",                   1, ".target", 4 },
    // LINK rejects a section-defined static weak default; RAD and LLD support it.
    { "weak_static_target",  "/alternatename:foo=altsym",                        "weak_static.obj global_target.obj", t_id_linker() != Linker_msvc, ".target", 4 },

    // altsym is discovered only after both synthetic fallback pairs exist.
    { "late_weak_archive",   "/alternatename:foo=altsym /alternatename:trigger=alias_anchor /include:trigger", "weak.lib target.obj", 1, ".target", 4 },

    // Unlike an ordinary alias, an anti-dependency cannot be chained through.
    { "anti_before",         "/alternatename:foo=altsym",                        "anti.obj target.obj",                       0 },
    { "anti_after",          "/alternatename:foo=altsym",                        "target.obj anti.obj",                       0 },
    { "nested_anti",         "/alternatename:foo=altsym",                        "weak_chain.obj anti_middle.obj target.obj", 0 },
    { "anti_override_first", "/alternatename:foo=altsym",                        "override.obj anti.obj target.obj",          1, ".chosen", 4 },
    { "anti_override_last",  "/alternatename:foo=altsym",                        "anti.obj target.obj override.obj",          1, ".chosen", 4 },

    // Unreferenced intermediate command-line alternate names are not alias chains.
    { "command_chain",       "/alternatename:foo=bar /alternatename:bar=test",   "target.obj",                    0 },
    { "command_chain_order", "/alternatename:bar=test /alternatename:foo=bar",   "target.obj",                    0 },
    { "missing_target",      "/alternatename:foo=missing",                       "target.obj",                    0 },
    { "case_sensitive_from", "/alternatename:Foo=test",                          "target.obj",                    0 },
    { "case_sensitive_to",   "/alternatename:foo=TEST",                          "target.obj",                    0 },
    { "missing_weak_target", "/alternatename:foo=altsym",                        "missing.obj",                   0 },
    { "undefined_self",      "/alternatename:foo=foo",                           "target.obj",                    0 },
    { "command_cycle",       "/alternatename:foo=bar /alternatename:bar=foo",    "target.obj",                    0 },
    { "weak_cycle",          "/alternatename:foo=altsym",                        "weak_chain.obj cycle_tail.obj", 0 },

    // RAD and LLD reject conflicts even for defined sources; LINK keeps the first mapping.
    { "conflict",            "/alternatename:foo=test /alternatename:foo=other", "target.obj",                            t_id_linker() == Linker_msvc, ".target",  4, LNK_Error_AlternateNameConflict },
    { "defined_conflict",    "/alternatename:foo=test /alternatename:foo=other", "foo.obj",                               t_id_linker() == Linker_msvc, ".primary", 4, LNK_Error_AlternateNameConflict },
    { "directive_conflict",  "/alternatename:foo=test",                          "conflict.obj target.obj",               t_id_linker() == Linker_msvc, ".target",  4, LNK_Error_AlternateNameConflict },
    { "two_directives",      "",                                                 "directive.obj conflict.obj target.obj", t_id_linker() == Linker_msvc, ".target",  4, LNK_Error_AlternateNameConflict },
    { "missing_equals",      "/alternatename:foo",                               "foo.obj",                        0, 0, 0, LNK_Error_Cmdl },
    { "wrong_separator",     "/alternatename:foo-oof",                           "foo.obj",                        0, 0, 0, LNK_Error_Cmdl },
    { "empty_target",        "/alternatename:foo=",                              "foo.obj",                        0, 0, 0, LNK_Error_Cmdl },

    // LINK accepts an empty (unused) source; RAD and LLD diagnose it.
    { "empty_source",        "/alternatename:=test",                             "foo.obj", t_id_linker() == Linker_msvc, ".primary", 4, LNK_Error_Cmdl },
    { "empty_both",          "/alternatename:=",                                 "foo.obj",                        0, 0, 0, LNK_Error_Cmdl },
    { "empty_option",        "/alternatename:",                                  "foo.obj",                        0, 0, 0, LNK_Error_Cmdl },
    
    // LLD and LINK accept the extra '=' with a defined source; RAD rejects it.
    { "extra_equals",        "/alternatename:foo=test=bar",                       "foo.obj", t_id_linker() != Linker_radlink, ".primary", 4, LNK_Error_Cmdl },
  };

  B32 all_ok          = 1;
  U32 worker_counts[] = { 1, 4 };
  U64 pass_count      = t_id_linker() == Linker_radlink ? ArrayCount(worker_counts) : 1;
  for EachIndex(pass_idx, pass_count) {
    for EachElement(case_idx, cases) {
      String8  out_name = str8f(arena, "alt_%s_%u.exe", cases[case_idx].name, worker_counts[pass_idx]);
      String8  workers  = t_id_linker() == Linker_radlink ? str8f(arena, "/rad_workers:%u", worker_counts[pass_idx]) : str8_zero();
      char    *ref_obj  = cases[case_idx].success && !cases[case_idx].section ? "ref_absolute.obj" : "ref.obj";
      String8  cmdline  = str8f(arena, "/subsystem:console /entry:entry /nodefaultlib /opt:noref,noicf /out:%S %S %s entry.obj %s %s",
                             out_name, workers, cases[case_idx].options, ref_obj, cases[case_idx].inputs);
      test_outf("alt_name %s (workers %u): %S\n", cases[case_idx].name, worker_counts[pass_idx], cmdline);

      // Bound cycles require a normal exit: a crash/timeout is not an expected failure.
      B32 invoked     = t_invoke(t_linker_path(), cmdline, 10 * 1000 * 1000);
      B32 normal_exit = invoked && g_last_exit_code < 0x80000000 && g_last_exit_code != 999;
      B32 case_ok     = normal_exit && ((g_last_exit_code == 0) == cases[case_idx].success);
      if (case_ok && !cases[case_idx].success && t_id_linker() == Linker_radlink) {
        LNK_ErrorCode expected_error = cases[case_idx].error ? cases[case_idx].error : LNK_Error_UnresolvedSymbol;
        case_ok = g_last_exit_code == expected_error;
        if (!case_ok) { test_outf("  expected error code %u\n", expected_error); }
      }

      if (normal_exit && g_last_exit_code == 0 && cases[case_idx].success) {
        String8             image        = t_read_file(arena, out_name);
        PE_BinInfo          pe           = pe_bin_info_from_data(arena, image);
        COFF_SectionHeader *sections     = (COFF_SectionHeader *)str8_substr(image, pe.section_table_range).str;
        String8             strings      = str8_substr(image, pe.string_table_range);
        COFF_SectionHeader *probe        = coff_section_header_from_name(strings, sections, pe.section_count, str8_lit(".probe"));
        U64                 expected_rva = cases[case_idx].offset;

        case_ok = pe.arch == Arch_x64 && probe && probe->vsize == sizeof(U32);
        if (cases[case_idx].section) {
          COFF_SectionHeader *dest = coff_section_header_from_name(strings, sections, pe.section_count, str8_cstring(cases[case_idx].section));
          case_ok &= dest != 0 && dest->vsize >= cases[case_idx].offset + sizeof(U32);
          if (dest) { expected_rva += dest->voff; }
        }

        if (case_ok) {
          String8 data = str8_substr(image, rng_1u64(probe->foff, (U64)probe->foff + sizeof(U32)));
          case_ok = data.size == sizeof(U32) && memory_read32(data.str) == expected_rva;
          if (!case_ok) { test_outf("  incorrect relocated RVA; expected %#llx\n", expected_rva); }
        }
      }

      test_outf("  %s: normal exit %u, exit code %llu, expected %s\n", case_ok ? "PASS" : "FAIL", normal_exit, g_last_exit_code, cases[case_idx].success ? "success with correct RVA" : "failure");
      T_Ok(case_ok);
    }
  }

  T_Ok(all_ok);
}

TEST(export_alt_name)
{
  // compiler-rt's Windows weak-interface exports can be the only reference to
  // an /ALTERNATENAME source. Do not add an undefined symbol, relocation, or
  // /INCLUDE for that name: doing so masks the export-resolution regression.

  T_COFF_DefObj runtime = {
    .machine  = T_COFF_DefSetMachine(X64),
    .path     = str8_lit("sanitizer_coverage_libcdep_new.cpp.obj"),
    .sections = (T_COFF_DefSection[]){
      { "anchor", ".anchor", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      { "target", ".target", str8_lit_comp("\xCC\xCC\xCC\xCC\xC3"), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "dead",   ".dead",   str8_lit_comp("\xCC"), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("coverage_anchor", "anchor", 0),
      T_COFF_DefSymbol_Secdef("target", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("coverage_target_key", "target", 0),
      T_COFF_DefSymbol_Extern("__sanitizer_cov_trace_pc_guard_default", "target", 4),
      T_COFF_DefSymbol_Secdef("dead", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("coverage_dead", "dead", 0),
      {0}
    },
    .directives = (char *[]){
      "/alternatename:__sanitizer_cov_trace_pc_guard=__sanitizer_cov_trace_pc_guard_default",
      "/export:__sanitizer_cov_trace_pc_guard_dll=__sanitizer_cov_trace_pc_guard",
      0
    }
  };
  T_Ok(t_write_def_obj("runtime.obj", runtime));
  T_Ok(t_write_def_lib("clang_rt.ubsan_standalone.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      { .type = T_COFF_DefLibMember_Obj, .obj = runtime },
      {0}
    }
  }));

  struct {
    char *name;
    char *input;
    char *opt;
  } cases[] = {
    { "archive_ref",   "clang_rt.ubsan_standalone.lib", "ref"   },
    { "archive_noref", "clang_rt.ubsan_standalone.lib", "noref" },
    { "object_ref",    "runtime.obj",                  "ref"   },
    { "object_noref",  "runtime.obj",                  "noref" },
  };

  B32 all_ok = 1;
  for EachElement(i, cases) {
    String8 out_name = str8f(arena, "%s.dll", cases[i].name);
    // Extract the archive member through an unrelated symbol, so the export
    // and alternate-name directives are discovered during input loading.
    B32 invoked = t_invoke_linkerf("/dll /noentry /machine:x64 /nodefaultlib /opt:%s,noicf /include:coverage_anchor /out:%S %s",
                                  cases[i].opt, out_name, cases[i].input);
    B32 linked = invoked && g_last_exit_code == 0;
    test_outf("export_alt_name %s: exit code %llu\n", cases[i].name, g_last_exit_code);
    all_ok &= linked;
    if (!linked) { continue; }

    String8              image    = t_read_file(arena, out_name);
    PE_BinInfo           pe       = pe_bin_info_from_data(arena, image);
    COFF_SectionHeader  *sections = (COFF_SectionHeader *)str8_substr(image, pe.section_table_range).str;
    COFF_SectionHeader  *target   = coff_section_header_from_name(str8_zero(), sections, pe.section_count, str8_lit(".target"));
    PE_ParsedExportTable exports  = pe_exports_from_data(arena, pe.section_count, sections, image, pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);

    T_Ok(pe.arch == Arch_x64);
    T_Ok(target != 0);
    T_Ok(exports.export_count == 1);
    T_Ok(str8_match(exports.exports[0].name, str8_lit("__sanitizer_cov_trace_pc_guard_dll"), 0));
    T_Ok(exports.exports[0].forwarder.size == 0);
    T_Ok(exports.exports[0].voff == target->voff + 4);
    COFF_SectionHeader *dead = coff_section_header_from_name(str8_zero(), sections, pe.section_count, str8_lit(".dead"));
    T_Ok((dead != 0) == str8_match(str8_cstring(cases[i].opt), str8_lit("noref"), 0));
  }
  T_Ok(all_ok);
}
TEST(include)
{
  T_Ok(t_write_def_lib("include.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("include.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "data", ".data", str8_lit("foo"), .flags = "rw:data" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Extern("foo", "data", 0),
            {0}
          }
        }
      },
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "entry"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  // simple include test
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /include:foo entry.obj include.lib");
  T_Ok(g_last_exit_code == 0);

  // validate that linker pulled-in include.obj
  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *foo_sect      = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
    T_Ok(foo_sect != 0);
    String8             foo_data      = str8_substr(exe, rng_1u64(foo_sect->foff, foo_sect->foff + foo_sect->vsize));
    T_Ok(str8_match(foo_data, str8_lit("foo"), 0));
  }

  // test unresolved include
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /include:ewq entry.obj");
  T_Ok(g_last_exit_code != 0);
  if (t_id_linker() == Linker_radlink) { T_Ok(g_last_exit_code == LNK_Error_UnresolvedSymbol); }
}

TEST(communal_var_vs_regular)
{
  T_Ok(t_write_def_obj("communal.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Common("TEST", 1),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("defn.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("test"), .flags = "rw:data" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("TEST", "data", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  // linker should replace communal TEST with .data TEST

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe communal.obj defn.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:b.exe defn.obj communal.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  char *exes[] = { "a.exe", "b.exe" };
  for EachElement(i, exes) {
    String8             exe           = t_read_file(arena, str8_cstring(exes[i]));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *data_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
    T_Ok(data_sect);
    String8             data          = str8_substr(exe, rng_1u64(data_sect->foff, data_sect->foff + data_sect->vsize));
    T_Ok(str8_match(data, str8_lit("test"), 0));
  }
}

TEST(communal_var_vs_regular_comdat)
{
  T_Ok(t_write_def_obj("communal.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Common("TEST", 1),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("large.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit("test"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("TEST", "data", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("TEST"),
      {0}
    }
  }));

  // linker should replace communal TEST with .data TEST
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe communal.obj large.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:b.exe large.obj communal.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  char *exes[] = { "a.exe", "b.exe" };
  for EachElement(i, exes) {
    String8             exe           = t_read_file(arena, str8_cstring(exes[i]));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *data_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
    T_Ok(data_sect);
    String8             data          = str8_substr(exe, rng_1u64(data_sect->foff, data_sect->foff + data_sect->vsize));
    T_Ok(str8_match(data, str8_lit("test"), 0));
  }
}

TEST(import_name_no_prefix)
{
  // IMPORT_NAME_NOPREFIX removes exactly one leading '?', '@', or '_'.
  // Unlike IMPORT_NAME_UNDECORATE, it must preserve the rest of the name.
  struct {
    char *symbol_name;
    char *export_name;
  } cases[] = {
    { "_add",                       "add" },
    { "_StdcallImport@8",            "StdcallImport@8" },
    { "@FastcallImport@8",           "FastcallImport@8" },
    { "?Method@Class@@QEAAXXZ",       "Method@Class@@QEAAXXZ" },
    { "__DoublePrefix",              "_DoublePrefix" },
    { "PlainImport@8",               "PlainImport@8" },
  };
  struct {
    char *args;
    B32 delayed;
  } opts[] = {
    { "/opt:ref", 0 },
    { "/opt:noref", 0 },
    { "/opt:ref /delayload:noprefix.dll", 1 },
    { "/opt:noref /delayload:noprefix.dll", 1 },
  };

  for EachElement(case_idx, cases) {
    String8 symbol_name = str8_cstring(cases[case_idx].symbol_name);
    String8 iat_name = str8f(arena, "__imp_%S", symbol_name);

    // Synthetic x64 inputs isolate the import-name encoding from compiler
    // name decoration and do not require a DLL or an x86 toolchain to run.
    T_Ok(t_write_def_lib("noprefix.lib", (T_COFF_DefLib){
      .emit_second_member = 1,
      .members = (T_COFF_DefLibMember[]){
        {
          .type = T_COFF_DefLibMember_Import,
          .import = { "noprefix.dll", cases[case_idx].symbol_name,
                      COFF_ImportBy_NameNoPrefix, COFF_ImportHeader_Code,
                      .hit_or_ordinal = 17 },
        },
        {0},
      },
    }));
    T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
      .sections = (T_COFF_DefSection[]){
        {
          "text", ".text",
          str8_lit_comp(
            "\x48\x83\xEC\x28"     // sub rsp,28h
            "\xE8\0\0\0\0"        // call decorated function's jump thunk
            "\xFF\x15\0\0\0\0"    // call [__imp_decorated_function]
            "\x48\x83\xC4\x28\xC3" // add rsp,28h; ret
          ),
          .flags = "rx:code",
          .relocs = (T_COFF_DefReloc[]){
            T_COFF_DefReloc(X64_Rel32, 5, cases[case_idx].symbol_name),
            T_COFF_DefReloc(X64_Rel32, 11, (char *)iat_name.str),
            {0},
          },
        },
        {0},
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_ExternFunc("entry", "text", 0),
        // Link-only test: the delay helper only needs to resolve to a ret.
        T_COFF_DefSymbol_ExternFunc("__delayLoadHelper2", "text", 19),
        T_COFF_DefSymbol_UndefFunc(cases[case_idx].symbol_name),
        T_COFF_DefSymbol_Undef((char *)iat_name.str),
        {0},
      },
    }));

    for EachElement(opt_idx, opts) {
      t_infof("NameNoPrefix import %S -> %s (%s)\n", symbol_name, cases[case_idx].export_name, opts[opt_idx].args);
      t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:noprefix.exe %s entry.obj noprefix.lib", opts[opt_idx].args);
      T_Ok(g_last_exit_code == 0);

      String8 image = t_read_file(arena, str8_lit("noprefix.exe"));
      PE_BinInfo bin = pe_bin_info_from_data(arena, image);
      COFF_SectionHeader *sections = (COFF_SectionHeader *)(image.str + bin.section_table_range.min);
      PE_ParsedImport *import = 0;
      U64 iat_voff = 0;
      if (opts[opt_idx].delayed) {
        T_Ok(bin.data_dir_count > PE_DataDirectoryIndex_DELAY_IMPORT);
        PE_ParsedDelayImportTable imports = pe_delay_imports_from_data(arena, bin.is_pe32, bin.section_count, sections, image, bin.data_dir_franges[PE_DataDirectoryIndex_DELAY_IMPORT]);
        T_Ok(imports.count == 1);
        T_Ok(str8_match(imports.v[0].name, str8_lit("noprefix.dll"), 0));
        T_Ok(imports.v[0].import_count == 1);
        import = &imports.v[0].imports[0];
        iat_voff = imports.v[0].iat_voff;
      } else {
        T_Ok(bin.data_dir_count > PE_DataDirectoryIndex_IMPORT);
        PE_ParsedStaticImportTable imports = pe_static_imports_from_data(arena, bin.is_pe32, bin.section_count, sections, image, bin.data_dir_franges[PE_DataDirectoryIndex_IMPORT]);
        T_Ok(imports.count == 1);
        T_Ok(str8_match(imports.v[0].name, str8_lit("noprefix.dll"), 0));
        T_Ok(imports.v[0].import_count == 1);
        import = &imports.v[0].imports[0];
        iat_voff = imports.v[0].import_address_table_voff;
      }
      T_Ok(import->type == PE_ParsedImport_Name);
      if (!opts[opt_idx].delayed) {
        T_Ok(import->u.name.hint == 17);
      }
      T_Ok(str8_match(import->u.name.string, str8_cstring(cases[case_idx].export_name), 0));

      // Prefix stripping must not rename the COFF symbols or disconnect the
      // direct-call thunk from the slot referenced by __imp_<original name>.
      U64 entry_off = pe_foff_from_voff(image, &bin, bin.entry_point);
      S32 call_disp = 0, iat_disp = 0, thunk_disp = 0;
      T_Ok(str8_deserial_read_struct(image, entry_off + 5, &call_disp) == sizeof(call_disp));
      T_Ok(str8_deserial_read_struct(image, entry_off + 11, &iat_disp) == sizeof(iat_disp));
      U64 thunk_voff = (U64)((S64)bin.entry_point + 9 + call_disp);
      U64 thunk_off = pe_foff_from_voff(image, &bin, thunk_voff);
      T_Ok(str8_match(str8_substr(image, rng_1u64(thunk_off, thunk_off + 2)), str8_lit("\xFF\x25"), 0));
      T_Ok(str8_deserial_read_struct(image, thunk_off + 2, &thunk_disp) == sizeof(thunk_disp));
      T_Ok((U64)((S64)bin.entry_point + 15 + iat_disp) == iat_voff);
      T_Ok((U64)((S64)thunk_voff + 6 + thunk_disp) == iat_voff);
      U64 iat_off = pe_foff_from_voff(image, &bin, iat_voff);
      U64 iat_entry = 0, iat_end = 1;
      T_Ok(str8_deserial_read_struct(image, iat_off, &iat_entry) == sizeof(iat_entry));
      T_Ok(str8_deserial_read_struct(image, iat_off + 8, &iat_end) == sizeof(iat_end));
      T_Ok(iat_entry != 0 && iat_end == 0);
    }
  }
}

TEST(import_undecorate)
{
  // Keep the decorated COFF symbols, but use the undecorated DLL export name
  // in the hint/name table. An empty ILT/IAT still links, but calls through its
  // jump thunk reach address zero at runtime.
  struct {
    char *symbol_name;
    char *export_name;
  } cases[] = {
    { "?CppImport@@YAHXZ", "CppImport" },
    { "_StdcallImport@8",  "StdcallImport" },
    { "@FastcallImport@8", "FastcallImport" },
    { "PlainImport",       "PlainImport" },
  };
  struct {
    char *args;
    B32 delayed;
  } opts[] = {
    { "/opt:ref", 0 },
    { "/opt:noref", 0 },
    { "/opt:ref /delayload:undecorate.dll", 1 },
    { "/opt:noref /delayload:undecorate.dll", 1 },
  };

  for EachElement(case_idx, cases) {
    String8 symbol_name = str8_cstring(cases[case_idx].symbol_name);
    String8 iat_name = str8f(arena, "__imp_%S", symbol_name);
    U16 hint = 17;

    T_Ok(t_write_def_lib("undecorate.lib", (T_COFF_DefLib){
      .emit_second_member = 1,
      .members = (T_COFF_DefLibMember[]){
        {
          .type = T_COFF_DefLibMember_Import,
          .import = { "undecorate.dll", cases[case_idx].symbol_name,
                      COFF_ImportBy_Undecorate, COFF_ImportHeader_Code,
                      .hit_or_ordinal = hint },
        },
        {0},
      },
    }));
    T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
      .sections = (T_COFF_DefSection[]){
        {
          "text", ".text",
          str8_lit_comp(
            "\x48\x83\xEC\x28"     // sub rsp,28h
            "\xE8\0\0\0\0"        // call decorated function's jump thunk
            "\xFF\x15\0\0\0\0"    // call [__imp_decorated_function]
            "\x48\x83\xC4\x28\xC3" // add rsp,28h; ret
          ),
          .flags = "rx:code",
          .relocs = (T_COFF_DefReloc[]){
            T_COFF_DefReloc(X64_Rel32, 5, cases[case_idx].symbol_name),
            T_COFF_DefReloc(X64_Rel32, 11, (char *)iat_name.str),
            {0},
          },
        },
        {0},
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_ExternFunc("entry", "text", 0),
        // Link-only test: the delay helper only needs to resolve to a ret.
        T_COFF_DefSymbol_ExternFunc("__delayLoadHelper2", "text", 19),
        T_COFF_DefSymbol_UndefFunc(cases[case_idx].symbol_name),
        T_COFF_DefSymbol_Undef((char *)iat_name.str),
        {0},
      },
    }));

    for EachElement(opt_idx, opts) {
      t_infof("Undecorate import %S -> %s (%s)\n", symbol_name, cases[case_idx].export_name, opts[opt_idx].args);
      t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:undecorate.exe %s entry.obj undecorate.lib", opts[opt_idx].args);
      T_Ok(g_last_exit_code == 0);

      String8 image = t_read_file(arena, str8_lit("undecorate.exe"));
      PE_BinInfo bin = pe_bin_info_from_data(arena, image);
      COFF_SectionHeader *sections = (COFF_SectionHeader *)(image.str + bin.section_table_range.min);
      PE_ParsedImport *import = 0;
      U64 iat_voff = 0, ilt_voff = 0;

      if (opts[opt_idx].delayed) {
        T_Ok(bin.data_dir_count > PE_DataDirectoryIndex_DELAY_IMPORT);
        PE_ParsedDelayImportTable imports = pe_delay_imports_from_data(arena, bin.is_pe32, bin.section_count, sections, image, bin.data_dir_franges[PE_DataDirectoryIndex_DELAY_IMPORT]);
        T_Ok(imports.count == 1);
        T_Ok(str8_match(imports.v[0].name, str8_lit("undecorate.dll"), 0));
        T_Ok(imports.v[0].import_count == 1);
        import = &imports.v[0].imports[0];
        iat_voff = imports.v[0].iat_voff;
        ilt_voff = imports.v[0].name_table_voff;
      } else {
        T_Ok(bin.data_dir_count > PE_DataDirectoryIndex_IMPORT);
        PE_ParsedStaticImportTable imports = pe_static_imports_from_data(arena, bin.is_pe32, bin.section_count, sections, image, bin.data_dir_franges[PE_DataDirectoryIndex_IMPORT]);
        T_Ok(imports.count == 1);
        T_Ok(str8_match(imports.v[0].name, str8_lit("undecorate.dll"), 0));
        T_Ok(imports.v[0].import_count == 1);
        import   = &imports.v[0].imports[0];
        iat_voff = imports.v[0].import_address_table_voff;
        ilt_voff = imports.v[0].import_name_table_voff;
      }
      T_Ok(import->type == PE_ParsedImport_Name);

      // Delay-load linkers may replace the advisory import hint with zero.
      if (!opts[opt_idx].delayed) {
        T_Ok(import->u.name.hint == hint);
      }
      T_Ok(str8_match(import->u.name.string, str8_cstring(cases[case_idx].export_name), 0));

      // Both call forms must resolve to the same populated IAT slot.
      U64 entry_off = pe_foff_from_voff(image, &bin, bin.entry_point);
      S32 call_disp = 0, iat_disp = 0, thunk_disp = 0;
      T_Ok(str8_deserial_read_struct(image, entry_off + 5, &call_disp) == sizeof(call_disp));
      T_Ok(str8_deserial_read_struct(image, entry_off + 11, &iat_disp) == sizeof(iat_disp));

      U64 thunk_voff = (U64)((S64)bin.entry_point + 9 + call_disp);
      U64 thunk_off = pe_foff_from_voff(image, &bin, thunk_voff);
      T_Ok(str8_match(str8_substr(image, rng_1u64(thunk_off, thunk_off + 2)), str8_lit("\xFF\x25"), 0));
      T_Ok(str8_deserial_read_struct(image, thunk_off + 2, &thunk_disp) == sizeof(thunk_disp));
      T_Ok((U64)((S64)bin.entry_point + 15 + iat_disp) == iat_voff);
      T_Ok((U64)((S64)thunk_voff + 6 + thunk_disp) == iat_voff);

      U64 iat_off = pe_foff_from_voff(image, &bin, iat_voff);
      U64 ilt_off = pe_foff_from_voff(image, &bin, ilt_voff);
      U64 iat_entry = 0, iat_end = 1, ilt_entry = 0;
      T_Ok(str8_deserial_read_struct(image, iat_off, &iat_entry) == sizeof(iat_entry));
      T_Ok(str8_deserial_read_struct(image, iat_off + 8, &iat_end) == sizeof(iat_end));
      T_Ok(str8_deserial_read_struct(image, ilt_off, &ilt_entry) == sizeof(ilt_entry));
      T_Ok(iat_entry != 0 && iat_end == 0);

      if (opts[opt_idx].delayed) {
        // Delay-load IAT entries start at the load thunk, rather than the name.
        T_Ok(iat_entry >= bin.image_base);
        T_Ok(pe_foff_from_voff(image, &bin, iat_entry - bin.image_base) != 0);
      } else {
        T_Ok(iat_entry == ilt_entry);
      }
    }
  }
}

TEST(link_large_import_object)
{
  // Each named import creates three sections in the synthesized DLL object.
  // Add a direct function reference as well to exercise its jump thunk.

  U32 import_count = 22000;
  COFF_LibWriter  *lib  = coff_lib_writer_alloc();
  COFF_ObjWriter  *obj  = coff_obj_writer_alloc(0, COFF_MachineType_X64);
  COFF_ObjSection *refs = coff_obj_writer_push_section(obj, str8_lit(".data"),
      COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead|COFF_SectionFlag_MemWrite|COFF_SectionFlag_Align8Bytes,
      str8(push_array(arena, U8, (import_count + 1)*8), (import_count + 1)*8));

  for EachIndex(i, import_count) {
    String8 name = str8f(arena, "import_%05u", i);
    coff_lib_writer_push_import(lib, COFF_MachineType_X64, 0, str8_lit("large.dll"), COFF_ImportBy_Name, name, 0, COFF_ImportHeader_Code);
    COFF_ObjSymbol *symbol = coff_obj_writer_push_symbol_undef(obj, str8f(arena, "__imp_%S", name));
    coff_obj_writer_section_push_reloc_addr(obj, refs, i*8, symbol);
  }

  COFF_ObjSymbol *func = coff_obj_writer_push_symbol_undef_func(obj, str8f(arena, "import_%05u", import_count - 1));
  coff_obj_writer_section_push_reloc_addr(obj, refs, import_count*8, func);
  T_Ok(t_write_file(str8_lit("refs.obj"), coff_obj_writer_serialize(arena, obj)));
  T_Ok(t_write_file(str8_lit("large.lib"), coff_lib_writer_serialize(arena, lib, 0, 0, 1)));

  coff_obj_writer_release(&obj);
  coff_lib_writer_release(&lib);

  T_Ok(t_write_entry_obj());
  t_invoke_linkerf("/subsystem:console /entry:entry /debug:full /opt:ref /out:large.exe entry.obj refs.obj large.lib");
  T_Ok(g_last_exit_code == 0);

  String8 image = t_read_file(arena, str8_lit("large.exe"));
  PE_BinInfo bin = pe_bin_info_from_data(arena, image);
  T_Ok(bin.data_dir_count > PE_DataDirectoryIndex_IMPORT);

  COFF_SectionHeader *sections = (COFF_SectionHeader *)(image.str + bin.section_table_range.min);
  PE_ParsedStaticImportTable imports = pe_static_imports_from_data(arena, bin.is_pe32, bin.section_count, sections, image, bin.data_dir_franges[PE_DataDirectoryIndex_IMPORT]);
  T_Ok(imports.count == 1);
  T_Ok(str8_match(imports.v[0].name, str8_lit("large.dll"), 0));
  T_Ok(imports.v[0].import_count == import_count);

  for EachIndex(i, import_count) {
    PE_ParsedImport *import = &imports.v[0].imports[i];
    T_Ok(import->type == PE_ParsedImport_Name);
    T_Ok(str8_match(import->u.name.string, str8f(arena, "import_%05u", i), 0));
  }
}

#if OS_WINDOWS
TEST(import_kernel32)
{
  T_Ok(t_write_def_obj("import.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "data", ".data", str8_lit_cstr("test"), .flags = "rw:data" },
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\x83\xEC\x68"                           // sub  rsp,68h                        ; alloc space on stack
          "\xC7\x44\x24\x48\x18\x00\x00\x00"           // mov  dword ptr [rsp+48h],18h        ; SECURITY_ATTRIBUTES.nLength
          "\x48\xC7\x44\x24\x50\x00\x00\x00\x00"       // mov  qword ptr [rsp+50h],0          ; SECURITY_ATTRIBUTES.lpSecurityDescriptor
          "\xC7\x44\x24\x58\x00\x00\x00\x00"           // mov  dword ptr [rsp+58h],0          ; SECURITY_ATTRIBUTES.bInheritHandle
          "\x48\xC7\x44\x24\x30\x00\x00\x00\x00"       // mov  qword ptr [rsp+30h],0          ; hTemplateFile
          "\xC7\x44\x24\x28\x80\x00\x00\x00"           // mov  dword ptr [rsp+28h],80h        ; dwFlagsAndAttributes
          "\xC7\x44\x24\x20\x02\x00\x00\x00"           // mov  dword ptr [rsp+20h],2          ; dwCreationDisposition
          "\x4C\x8D\x4C\x24\x48"                       // lea  r9,[rsp+48h]                   ; lpSecurityAttributes
          "\x45\x33\xC0"                               // xor  r8d,r8d                        ; dwShareMode
          "\xBA\x00\x00\x00\x40"                       // mov  edx,40000000h                  ; dwDesiredAccess
          "\x48\x8D\x0D\x00\x00\x00\x00"               // lea  rcx,[test]                     ; lpFileName
          "\xFF\x15\x00\x00\x00\x00"                   // call qword ptr [__imp_CreateFileA]  ; call CreateFileA
          "\x48\x89\xC1"                               // mov  rcx,rax                        ; hObject
          "\xFF\x15\x00\x00\x00\x00"                   // call qword ptr [__imp_CloseHandle]  ; call CloseHandle
          "\x33\xC0"                                   // xor  eax,eax                        ; clear result
          "\x48\x83\xC4\x68"                           // add  rsp,68h                        ; dealloc stack
          "\xC3"                                       // ret                                 ; return
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 70, "test"),
          T_COFF_DefReloc(X64_Rel32, 76, "__imp_CreateFileA"),
          T_COFF_DefReloc(X64_Rel32, 85, "__imp_CloseHandle"),
          {0},
        }
      },
      {
        "dead", ".text$dead", str8(0, 4),
        .flags = "rx:code@1",
        .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "__imp_CompareStringW"),
          {0},
        }
      },
      {0},
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("dead", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("test", "data", 0),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_ExternFunc("dead", "dead", 0),
      T_COFF_DefSymbol_Undef("__imp_CreateFileA"),
      T_COFF_DefSymbol_Undef("__imp_CloseHandle"),
      T_COFF_DefSymbol_Undef("__imp_CompareStringW"),
      {0},
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /fixed /opt:ref import.obj kernel32.lib");
  T_Ok(g_last_exit_code == 0);

  {
    String8             exe           = t_read_file(arena, str8_lit("a.exe"));
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    PE_ParsedStaticImportTable imports = pe_static_imports_from_data(arena, pe.is_pe32, pe.section_count, section_table, exe, pe.data_dir_franges[PE_DataDirectoryIndex_IMPORT]);
    B32 found_create = 0;
    B32 found_close  = 0;
    B32 found_dead   = 0;
    for EachIndex(dll_idx, imports.count) {
      PE_ParsedStaticDLLImport *dll = &imports.v[dll_idx];
      for EachIndex(import_idx, dll->import_count) {
        PE_ParsedImport *import = &dll->imports[import_idx];
        if (import->type == PE_ParsedImport_Name) {
          found_create |= str8_match(import->u.name.string, str8_lit("CreateFileA"), 0);
          found_close  |= str8_match(import->u.name.string, str8_lit("CloseHandle"), 0);
          found_dead   |= str8_match(import->u.name.string, str8_lit("CompareStringW"), 0);
        }
      }
    }
    T_Ok(found_create);
    T_Ok(found_close);
    T_Ok(!found_dead);

    String8 test_file_path = push_str8f(arena, "%S/test", g_wdir);
    delete_file_at_path(test_file_path);

    ProcessLaunchParams launch_opts = {0};
    launch_opts.inherit_env = 0;
    launch_opts.path = g_wdir;
    str8_list_pushf(arena, &launch_opts.cmd_line, "%S/a.exe", g_wdir);
    Process handle = process_launch(&launch_opts);
    AssertAlways(!process_match(handle, process_zero()));
    U64 exit_code = max_U64;
    process_join(handle, max_U64, &exit_code);
    T_Ok(exit_code == 0);
    T_Ok(file_path_exists(test_file_path));
  }
}

TEST(delay_import)
{
  {
    U8 return_0[] = {
      0x48, 0xC7, 0xC0, 0x00, 0x00, 0x00, 0x00, // mov rax, 0
      0xc3 // ret
    };
    U8 return_1[] = {
      0x48, 0xC7, 0xC0, 0x01, 0x00, 0x00, 0x00, // mov rax, 1
      0xc3 // ret
    };
    U8 return_2[] = {
      0x48, 0xC7, 0xC0, 0x02, 0x00, 0x00, 0x00, // mov rax, 2
      0xc3 // ret
    };
    T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "return_0", ".text", str8_array_fixed(return_0), .flags = "rx:code@1" },
        { "return_1", ".text", str8_array_fixed(return_1), .flags = "rx:code@1" },
        { "return_2", ".text", str8_array_fixed(return_2), .flags = "rx:code@1" },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_ExternFunc("return_1", "return_1", 0),
        T_COFF_DefSymbol_ExternFunc("return_2", "return_2", 0),
        {0}
      }
    }));
  }

  {
    U8 return_0[] = {
      0x48, 0xC7, 0xC0, 0x00, 0x00, 0x00, 0x00, // mov rax, 0
      0xc3 // ret
    };
    U8 return_123[] = {
      0x48, 0xC7, 0xC0, 0x7B, 0x00, 0x00, 0x00, // mov rax, 123
      0xc3 // ret
    };
    U8 return_321[] = {
      0x48, 0xC7, 0xC0, 0x41, 0x01, 0x00, 0x00, // mov rax, 321 
      0xc3 // ret
    };
    T_Ok(t_write_def_obj("b.obj", (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "return_0", ".text", str8_array_fixed(return_0), .flags = "rx:code@1" },
        { "return_123", ".text", str8_array_fixed(return_123), .flags = "rx:code@1" },
        { "return_321", ".text", str8_array_fixed(return_321), .flags = "rx:code@1" },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_ExternFunc("return_123", "return_123", 0),
        T_COFF_DefSymbol_ExternFunc("return_321", "return_321", 0),
        {0}
      }
    }));
  }

  {
    U8 text[] = {
      0x56,                         // push  rsi
      0x57,                         // push  rdi
      0x48, 0x83, 0xEC, 0x28,       // sub   rsp,28h
      0xE8, 0x00, 0x00, 0x00, 0x00, // call  return_1
      0x89, 0xC6,                   // mov   esi,eax
      0xE8, 0x00, 0x00, 0x00, 0x00, // call  return_2
      0x89, 0xC7,                   // mov   edi,eax
      0x01, 0xF7,                   // add   edi,esi
      0xE8, 0x00, 0x00, 0x00, 0x00, // call  return_123
      0x89, 0xC6,                   // mov   esi,eax
      0xE8, 0x00, 0x00, 0x00, 0x00, // call  return_321
      0x01, 0xF0,                   // add   eax,esi
      0x01, 0xF8,                   // add   eax,edi
      0x48, 0x83, 0xC4, 0x28,       // add   rsp,28h
      0x5F,                         // pop   rdi
      0x5E,                         // pop   rsi
      0xC3,                         // ret
    };
    T_Ok(t_write_def_obj("main.obj", (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        {
          "text", ".text", str8_array_fixed(text), .flags = "rx:code@1",
          .relocs = (T_COFF_DefReloc[]){
            T_COFF_DefReloc(X64_Rel32, 7, "return_1"),
            T_COFF_DefReloc(X64_Rel32, 14, "return_2"),
            T_COFF_DefReloc(X64_Rel32, 23, "return_123"),
            T_COFF_DefReloc(X64_Rel32, 30, "return_321"),
            {0}
          }
        },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Extern("entry", "text", 0),
        T_COFF_DefSymbol_Undef("return_1"),
        T_COFF_DefSymbol_Undef("return_2"),
        T_COFF_DefSymbol_Undef("return_123"),
        T_COFF_DefSymbol_Undef("return_321"),
        {0}
      }
    }));
  }

  t_invoke_linkerf("/dll /implib:a.lib /export:return_1 /export:return_2 /rad_time_stamp:0x69EB0E28 a.obj libcmt.lib");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/dll /implib:b.lib /export:return_123 /export:return_321 /rad_time_stamp:0x69EB0E28 b.obj libcmt.lib");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /fixed /debug:full /rad_time_stamp:0x69EB0E28 main.obj a.lib b.lib kernel32.lib delayimp.lib libcmt.lib /delayload:a.dll /delayload:b.dll");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  PE_ParsedDelayImportTable delay_import_table = pe_delay_imports_from_data(arena, pe.is_pe32, pe.section_count, section_table, exe, pe.data_dir_franges[PE_DataDirectoryIndex_DELAY_IMPORT]);

  PE_ParsedDelayDLLImport *a_import = &delay_import_table.v[0];
  T_Ok(a_import->attributes == 1);
  T_Ok(str8_match(a_import->name, str8_lit("a.dll"), 0));
  T_Ok(a_import->module_handle_voff != 0);
  T_Ok(a_import->name_table_voff != 0);
  T_Ok(a_import->bound_table_voff != 0);
  T_Ok(a_import->unload_table_voff != 0);
  T_Ok(a_import->time_stamp == 0);
  T_Ok(a_import->bound_table_count == 2);
  T_Ok(a_import->unload_table_count == 2);
  T_Ok(a_import->import_count == 2);

  PE_ParsedImport *return_1 = &a_import->imports[0];
  T_Ok(return_1->type == PE_ParsedImport_Name);
  T_Ok(str8_match(return_1->u.name.string, str8_lit("return_1"), 0));
  T_Ok(return_1->u.name.hint == 0);

  PE_ParsedImport *return_2 = &a_import->imports[1];
  T_Ok(return_2->type == PE_ParsedImport_Name);
  T_Ok(str8_match(return_2->u.name.string, str8_lit("return_2"), 0));
  T_Ok(return_2->u.name.hint == 1);

  PE_ParsedDelayDLLImport *b_import = &delay_import_table.v[1];
  T_Ok(b_import->attributes == 1);
  T_Ok(str8_match(b_import->name, str8_lit("b.dll"), 0));
  T_Ok(b_import->module_handle_voff != 0);
  T_Ok(b_import->name_table_voff != 0);
  T_Ok(b_import->bound_table_voff != 0);
  T_Ok(b_import->unload_table_voff != 0);
  T_Ok(b_import->time_stamp == 0);
  T_Ok(b_import->bound_table_count == 2);
  T_Ok(b_import->unload_table_count == 2);
  T_Ok(b_import->import_count == 2);

  PE_ParsedImport *return_123 = &b_import->imports[0];
  T_Ok(return_123->type == PE_ParsedImport_Name);
  T_Ok(str8_match(return_123->u.name.string, str8_lit("return_123"), 0));
  T_Ok(return_123->u.name.hint == 0);

  PE_ParsedImport *return_321 = &b_import->imports[1];
  T_Ok(return_321->type == PE_ParsedImport_Name);
  T_Ok(str8_match(return_321->u.name.string, str8_lit("return_321"), 0));
  T_Ok(return_321->u.name.hint == 1);
}

TEST(delay_import_user32)
{
  {
    U64 msg_off = 0;
    U64 caption_off = 5;
    String8 str_payload = str8_lit_comp("test\0foo\0");
    U8 text[] = {
      0x48, 0x83, 0xEC, 0x28,                   // sub  rsp,28h
      0x45, 0x33, 0xC9,                         // xor  r9d,r9d
      0x4C, 0x8D, 0x05, 0x00, 0x00, 0x00, 0x00, // lea  r8,[msg]
      0x48, 0x8D, 0x15, 0x00, 0x00, 0x00, 0x00, // lea  rdx,[caption]
      0x33, 0xC9,                               // xor  ecx,ecx
      0xFF, 0x15, 0x00, 0x00, 0x00, 0x00,       // call qword ptr [__imp_MessageBoxA]
      0x33, 0xC0,                               // xor  eax,eax
      0x48, 0x83, 0xC4, 0x28,                   // add  rsp,28h
      0xC3,                                     // ret
    };
    T_Ok(t_write_def_obj("delay_import.obj", (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "str", ".str", str_payload, .flags = "rw:data" },
        {
          "text", ".text", str8_array_fixed(text), .flags = "rx:code@1",
          .relocs = (T_COFF_DefReloc[]){
            T_COFF_DefReloc(X64_Rel32, 10, "msg"),
            T_COFF_DefReloc(X64_Rel32, 17, "caption"),
            T_COFF_DefReloc(X64_Rel32, 25, "__imp_MessageBoxA"),
            {0}
          }
        },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Extern("msg", "str", msg_off),
        T_COFF_DefSymbol_Extern("caption", "str", caption_off),
        T_COFF_DefSymbol_Extern("entry", "text", 0),
        T_COFF_DefSymbol_Undef("__imp_MessageBoxA"),
        {0}
      }
    }));
  }

  t_invoke_linkerf("/subsystem:console /out:a.exe /entry:entry /fixed /delayload:user32.dll kernel32.lib user32.lib libcmt.lib delayimp.lib delay_import.obj /debug:full");
  T_Ok(g_last_exit_code == 0);
}

#endif

TEST(empty_section)
{
  T_Ok(t_write_def_obj("empty_section.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "test", ".test", str8(0,0), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("TEST", "test", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("TEST"),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe empty_section.obj entry.obj");
  T_Ok(g_last_exit_code != 0);
}

TEST(removed_section)
{
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "test", ".test", str8_lit_comp("\xC3"), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkRemove },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("TEST", "test", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "TEST"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("TEST"),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe test.obj entry.obj");
  T_Ok(g_last_exit_code != 0);
}

TEST(function_pad_min)
{
  T_Ok(t_write_def_obj("funcs.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@4" },
      { "b", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@4" },
      { "c", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0},
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("A", "a", 0),
      T_COFF_DefSymbol_ExternFunc("B", "b", 0),
      T_COFF_DefSymbol_ExternFunc("C", "c", 0),
      {0},
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:A /functionpadmin:1 /out:a.exe funcs.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *text_sect     = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));
  T_Ok(text_sect != 0);
  String8             text_data     = str8_substr(exe, rng_1u64(text_sect->foff, text_sect->foff + text_sect->vsize));

  U8 expected_text[] = {
    0xcc, 0xcc, 0xcc, 0xcc, 0xc3, 
    0xcc, 0xcc, 0xcc, 0xc3, 
    0xcc, 0xc3, 
  };
  T_Ok(str8_match(text_data, str8_array_fixed(expected_text), 0));
}

TEST(first_member_header)
{
  T_Ok(t_write_def_lib("test.lib", (T_COFF_DefLib){
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("obj.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_AbsExtern("8", 0x8),
            T_COFF_DefSymbol_AbsExtern("1", 0x1),
            T_COFF_DefSymbol_AbsExtern("9", 0x9),
            T_COFF_DefSymbol_AbsExtern("7", 0x7),
            T_COFF_DefSymbol_AbsExtern("4", 0x4),
            T_COFF_DefSymbol_AbsExtern("5", 0x5),
            T_COFF_DefSymbol_AbsExtern("2", 0x2),
            T_COFF_DefSymbol_AbsExtern("3", 0x3),
            T_COFF_DefSymbol_AbsExtern("6", 0x6),
            {0}
          }
        }
      },
      {0}
    }
  }));
  T_Ok(t_write_entry_obj());

  String8 lib_before = t_read_file(arena, str8_lit("test.lib"));
  String8 obj_before = t_read_file(arena, str8_lit("entry.obj"));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe test.lib entry.obj /include:1 /include:2 /include:3 /include:4 /include:5 /include:6 /include:7 /include:8 /include:9");
  T_Ok(g_last_exit_code == 0);
  T_Ok(str8_match(lib_before, t_read_file(arena, str8_lit("test.lib")), 0));
  T_Ok(str8_match(obj_before, t_read_file(arena, str8_lit("entry.obj")), 0));
}

TEST(second_member_header)
{
  T_Ok(t_write_def_lib("test.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("obj.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_AbsExtern("8", 0x8),
            T_COFF_DefSymbol_AbsExtern("1", 0x1),
            T_COFF_DefSymbol_AbsExtern("9", 0x9),
            T_COFF_DefSymbol_AbsExtern("7", 0x7),
            T_COFF_DefSymbol_AbsExtern("4", 0x4),
            T_COFF_DefSymbol_AbsExtern("5", 0x5),
            T_COFF_DefSymbol_AbsExtern("2", 0x2),
            T_COFF_DefSymbol_AbsExtern("3", 0x3),
            T_COFF_DefSymbol_AbsExtern("6", 0x6),
            {0}
          }
        }
      },
      {0}
    }
  }));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe test.lib entry.obj /include:1 /include:2 /include:3 /include:4 /include:5 /include:6 /include:7 /include:8 /include:9");
  T_Ok(g_last_exit_code == 0);
}

TEST(defer_impl_link_to_second_search_pass)
{
  T_Ok(t_write_def_obj("imp_ref.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("entry", "text", 0),
      T_COFF_DefSymbol_Undef("__imp_foo"),
      T_COFF_DefSymbol_Undef("func"),
      {0}
    }
  }));

  T_Ok(t_write_def_lib("impl_ref.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("impl_ref.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "text", ".text", str8_lit_comp("\xc3"), .flags = "rx:code" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_ExternFunc("func", "text", 0),
            T_COFF_DefSymbol_Undef("foo"),
            {0}
          }
        }
      },
      {0}
    }
  }));

  T_Ok(t_write_def_lib("foo.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Import,
        .import = {
          "foo.dll", "foo", COFF_ImportBy_Name, COFF_ImportHeader_Code,
          .hit_or_ordinal = 0,
          .time_stamp = T_COFF_DefSetTimeStamp(~0u),
          .machine = T_COFF_DefSetMachine(X64)
        }
      },
      {0}
    }
  }));

  T_Ok(t_write_def_lib("foo2.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Import,
        .import = {
          "foo.dll", "foo", COFF_ImportBy_Name, COFF_ImportHeader_Code,
          .hit_or_ordinal = 0,
          .time_stamp = T_COFF_DefSetTimeStamp(~0u),
          .machine = T_COFF_DefSetMachine(X64)
        }
      },
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe foo.lib foo2.lib imp_ref.obj impl_ref.lib");
  T_Ok(g_last_exit_code == 0);
}

TEST(defer_duplicate_imp_link)
{
  T_COFF_DefLib bar_lib_any = {
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_DllImportStatic,
        .dll_import = { .name = "bar.dll" }
      },
      {
        .type = T_COFF_DefLibMember_Import,
        .import = { "bar.dll", "bar", COFF_ImportBy_Name, COFF_ImportHeader_Code, .hit_or_ordinal = 0 }
      },
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .machine  = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            {
              "text", ".text", str8_lit_comp("\xff\x25\x00\x00\x00\x00"), .flags = "rx:code"
            },
            {0}
          },
          .symbols  = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Undef("__imp_bar"),
            T_COFF_DefSymbol_ExternFunc("qwe", "text", 0),
            {0},
          }
        }
      },
      {0}
    }
  };

  T_COFF_DefLib foo_lib_any = {
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_DllImportStatic,
        .dll_import = { .name = "foo.dll" }
      },
      {
        .type = T_COFF_DefLibMember_Import,
        .import = { "foo.dll", "bar", COFF_ImportBy_Name, COFF_ImportHeader_Code, .hit_or_ordinal = 0 }
      },
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .machine  = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            {
              "text", ".text",
              str8_lit_comp("\xff\x25\x00\x00\x00\x00"),
              .flags = "rx:code",
              .relocs = (T_COFF_DefReloc[]){
                T_COFF_DefReloc(X64_Rel32, 2, "bar"),
                {0}
              }
            },
            {0}
          },
          .symbols  = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Undef("bar"),
            T_COFF_DefSymbol_Undef("qwe"),
            T_COFF_DefSymbol_ExternFunc("thunk", "text", 0),
            {0},
          }
        }
      },
      {0}
    }
  };

  String8 bar_lib = t_coff_from_def_lib(arena, bar_lib_any);
  String8 foo_lib = t_coff_from_def_lib(arena, foo_lib_any);

  T_Ok(t_write_file(str8_lit("bar.lib"), bar_lib));
  T_Ok(t_write_file(str8_lit("foo.lib"), foo_lib));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe bar.lib foo.lib entry.obj /include:thunk");
  T_Ok(g_last_exit_code == 0);

  String8                     exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo                  pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader         *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  PE_ParsedStaticImportTable  static_imptab = pe_static_imports_from_data(arena, pe.is_pe32, pe.section_count, section_table, exe, pe.data_dir_franges[PE_DataDirectoryIndex_IMPORT]);
  COFF_SectionHeader         *data_sect     = coff_section_header_from_name(str8_zero(), section_table, pe.section_count, str8_lit(".data"));

  T_Ok(static_imptab.count == 1);

  PE_ParsedStaticDLLImport *dll = &static_imptab.v[0];
  T_Ok(str8_match(dll->name, str8_lit("foo.dll"), StringMatchFlag_CaseInsensitive));

  T_Ok(dll->import_count == 1);
  PE_ParsedImport *imp = &dll->imports[0];
  T_Ok(imp->type == PE_ParsedImport_Name);
  T_Ok(str8_match(imp->u.name.string, str8_lit("bar"), 0));

  U64 iat_foff = pe_foff_from_voff(exe, &pe, dll->import_address_table_voff);
  U64 ilt_foff = pe_foff_from_voff(exe, &pe, dll->import_name_table_voff);

  U64 bar_idx      = 0;
  U64 bar_iat_addr = 0;
  U64 bar_ilt_addr = 0;
  str8_deserial_read_struct(exe, iat_foff + bar_idx * sizeof(U64), &bar_iat_addr);
  str8_deserial_read_struct(exe, ilt_foff + bar_idx * sizeof(U64), &bar_ilt_addr);

  T_Ok(bar_iat_addr != 0);
  T_Ok(bar_ilt_addr != 0);
  T_Ok(bar_iat_addr == bar_ilt_addr);
  T_Ok(data_sect->voff <= bar_iat_addr && bar_iat_addr < data_sect->voff + data_sect->vsize);
}

TEST(opt_ref_dangling_section)
{
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3"
        ), // ret
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "f"),
          {0}
        }
      },
      {0},
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("f"),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "data", ".data", str8_lit_cstr("A0000"), .flags = "rw:data", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 0, "q"),
          {0}
        }
      },
      {0},
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Undef("q"),
      T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_Extern("f", "data", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_lib("b.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("b.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "q", ".q", str8_lit_comp("\x1\x2\x3\x4"), .flags = "rw:data" },
            {
              "data", ".data", str8_lit_cstr("BBBBBBBBBBBBBBB"),
              .flags = "rw:data",
              .raw_flags = COFF_SectionFlag_LnkCOMDAT
            },
            {0},
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Extern("q", "q", 0),
            T_COFF_DefSymbol_Secdef("data", COFF_ComdatSelect_Largest),
            T_COFF_DefSymbol_Extern("f", "data", 0),
            {0},
          }
        }
      },
      {0},
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe entry.obj a.obj b.lib");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *sect          = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".q"));
  T_Ok(sect != 0);
}

// TODO: relocations against undefined section symbols
#if 1
TEST(relocate_undefined_section_symbol)
{
  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00\xC3"), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "caller"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("caller"),
      {0}
    }
  }));

  U64 target_count = 25;

  String8           caller_data    = str8(
                                     push_array(arena, U8,               target_count * 4), target_count * 4);
  T_COFF_DefReloc  *caller_relocs  = push_array(arena, T_COFF_DefReloc,  target_count + 1);
  T_COFF_DefSymbol *caller_symbols = push_array(arena, T_COFF_DefSymbol, target_count + 3);

  caller_symbols[0] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Secdef("caller", COFF_ComdatSelect_Any);
  caller_symbols[1] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Extern("caller", "caller", 0);

  String8List targets = {0};

  for EachIndex(i, target_count) {
    char *obj_name    = (char *)str8f(arena, "target%u.obj", i).str;
    char *target_name = (char *)str8f(arena, "target%u", i).str;
    char *sect_name   = (char *)str8f(arena, ".target%u", i).str;
    T_Ok(t_write_def_obj(obj_name, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { target_name, sect_name, str8_cstring(target_name), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_Secdef(target_name, COFF_ComdatSelect_Any),
        T_COFF_DefSymbol_Extern(target_name, target_name, 0),
        {0}
      }
    }));

    caller_relocs[i]      = (T_COFF_DefReloc)T_COFF_DefReloc(X64_Addr32Nb, i * 4, sect_name);
    caller_symbols[i + 2] = (T_COFF_DefSymbol)T_COFF_DefSymbol_UndefSec(sect_name, COFF_SectionFlag_CntInitializedData|COFF_SectionFlag_MemRead);

    str8_list_pushf(arena, &targets, obj_name);
  }

  T_Ok(t_write_def_obj("caller.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
        { "caller", ".caller", caller_data, .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = caller_relocs},
        {0}
      },
    .symbols = caller_symbols,
  }));

  String8 target_paths = str8_list_join(arena, &targets, &(StringJoin){.sep=str8_lit(" ")});
  T_Ok(t_invoke_linkerf("/subsystem:console /entry:entry /opt:ref /out:a.exe entry.obj caller.obj %S", target_paths) && g_last_exit_code == 0);

  String8 output      = g_errors;
  U64     match_count = 0;
  while (output.size) {
    if (t_match_line(&output, str8_lit("WARNING(*): *: relocation * in section *+* points to an undefined symbol *(*)"))) {
      match_count += 1;
    }
  }
  //T_Ok(match_count > 0);
}
#endif

#if 1
TEST(weak_alias_comdat_duplicate_fallback)
{
  U64 dummy_count = 64;

  for EachIndex(obj_idx, 2) {
    char prefix = obj_idx == 0 ? 'a' : 'b';
    T_COFF_DefSection *sections = push_array(arena, T_COFF_DefSection, dummy_count + 5);
    T_COFF_DefSymbol  *symbols  = push_array(arena, T_COFF_DefSymbol, dummy_count*2 + 11);
    U64 section_idx = 0;
    U64 symbol_idx = 0;

    for EachIndex(i, dummy_count) {
      char *id = (char *)str8f(arena, "dummy_%c_%I64u", prefix, i).str;
      char *name = (char *)str8f(arena, "?dummy_%c_%I64u@@YAXXZ", prefix, i).str;
      sections[section_idx++] = (T_COFF_DefSection){ id, ".text", str8_lit_comp("\xC3"), .flags = "rx:code@16", .raw_flags = COFF_SectionFlag_LnkCOMDAT };
      symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Secdef(id, COFF_ComdatSelect_Any);
      symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_ExternFunc(name, id, 0);
    }

    sections[section_idx++] = (T_COFF_DefSection){ "text0", ".text",  str8_lit_comp("\x33\xC0"), .flags = "rx:code@16", .raw_flags = COFF_SectionFlag_LnkCOMDAT };
    sections[section_idx++] = (T_COFF_DefSection){ "text1", ".text",  str8_lit_comp("\x33\xC0"), .flags = "rx:code@16", .raw_flags = COFF_SectionFlag_LnkCOMDAT };
    sections[section_idx++] = (T_COFF_DefSection){ "xdata0", ".xdata", str8_lit_comp("\x01\x00\x00\x00"), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT };
    sections[section_idx++] = (T_COFF_DefSection){ "text2", ".text",  str8_lit_comp("\x33\xC0\xC3"), .flags = "rx:code@16", .raw_flags = COFF_SectionFlag_LnkCOMDAT };

    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Secdef("text0", COFF_ComdatSelect_Any);
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_ExternFunc("??_G__shared_count@__Cr@std@@MEAAPEAXI@Z", "text0", 0);
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Secdef("text1", COFF_ComdatSelect_Any);
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_ExternFunc("??_G__shared_weak_count@__Cr@std@@MEAAPEAXI@Z", "text1", 0);
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Associative("xdata0", "text0");
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Secdef("text2", COFF_ComdatSelect_Any);

    if (obj_idx == 0) {
      symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_ExternFunc("??_G?$__shared_ptr_emplace@A@@UEAAPEAXI@Z", "text2", 0);
      symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Weak("??_E?$__shared_ptr_emplace@A@@UEAAPEAXI@Z", COFF_WeakExt_SearchAlias, "??_G?$__shared_ptr_emplace@A@@UEAAPEAXI@Z");
    } else {
      symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_ExternFunc("??_G?$__shared_ptr_emplace@B@@UEAAPEAXI@Z", "text2", 0);
      symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Weak("??_E?$__shared_ptr_emplace@B@@UEAAPEAXI@Z", COFF_WeakExt_SearchAlias, "??_G?$__shared_ptr_emplace@B@@UEAAPEAXI@Z");
    }
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Weak("??_E__shared_count@__Cr@std@@MEAAPEAXI@Z", COFF_WeakExt_SearchAlias, "??_G__shared_count@__Cr@std@@MEAAPEAXI@Z");
    symbols[symbol_idx++] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Weak("??_E__shared_weak_count@__Cr@std@@MEAAPEAXI@Z", COFF_WeakExt_SearchAlias, "??_G__shared_weak_count@__Cr@std@@MEAAPEAXI@Z");

    T_Ok(t_write_def_obj(obj_idx == 0 ? "a.obj" : "b.obj", (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = sections,
      .symbols = symbols,
    }));
  }

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text",
        str8_lit_comp(
          "\x48\xC7\xC0\x00\x00\x00\x00" // mov rax, $imm
          "\xC3" // ret
        ),
        .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "??_E__shared_count@__Cr@std@@MEAAPEAXI@Z"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("??_E__shared_count@__Cr@std@@MEAAPEAXI@Z"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe b.obj a.obj entry.obj");
  T_Ok(g_last_exit_code == 0);
}
#endif

#if 1
TEST(opt_ref_weak_alias_comdat)
{
  T_Ok(t_write_def_obj("weak.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "target", ".target", str8_lit("target"), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("target", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Extern("target", "target", 0),
      T_COFF_DefSymbol_Weak("weak_target", COFF_WeakExt_SearchAlias, "target"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_lit_comp("\x48\xC7\xC0\x00\x00\x00\x00\xC3"), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, 3, "weak_target"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      T_COFF_DefSymbol_Undef("weak_target"),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /opt:ref /out:a.exe entry.obj weak.obj");
  T_Ok(g_last_exit_code == 0);

  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *target_sect   = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".target"));
  T_Ok(target_sect != 0);
}
#endif


TEST(fail_if_mismatch)
{
  T_Ok(t_write_entry_obj());

  // ------------------------------------------------------------
  // try linking two objs with mismatching directives

  String8 a1 = t_make_obj_with_directive(arena, str8_lit("/FAILIFMISMATCH:a=1"));
  String8 a2 = t_make_obj_with_directive(arena, str8_lit("/FAILIFMISMATCH:a=2"));
  T_Ok(t_write_file(str8_lit("a1.obj"), a1));
  T_Ok(t_write_file(str8_lit("a2.obj"), a2));

  t_invoke_linkerf("entry.obj a1.obj a2.obj /entry:entry /subsystem:console /out:a2.exe");
  if (t_id_linker() == Linker_radlink) T_Ok(g_last_exit_code == LNK_Error_FailIfMismatch);
  else                               T_Ok(g_last_exit_code != 0);

  // ------------------------------------------------------------
  // happy case

  T_Ok(t_write_file(str8_lit("a1_copy.obj"), a1));

  t_invoke_linkerf("entry.obj a1.obj a1_copy.obj /entry:entry /subsystem:console /out:a1.exe");
  T_Ok(g_last_exit_code == 0);

  // ------------------------------------------------------------
  // test conflicting directives in obj

  String8 conf_dirs = t_make_obj_with_directive(arena, str8_lit("/FAILIFMISMATCH:a=1 /FAILIFMISMATCH:a=2"));
  T_Ok(t_write_file(str8_lit("conf_dirs.obj"), conf_dirs));

  t_invoke_linkerf("entry.obj conf_dirs.obj /entry:entry /subsystem:console /out:conf_dirs.exe");
  if (t_id_linker() == Linker_radlink) T_Ok(g_last_exit_code == LNK_Error_FailIfMismatch);
  else                               T_Ok(g_last_exit_code != 0);

  // ------------------------------------------------------------
  // passing switch on command line

  t_invoke_linkerf("entry.obj a1.obj /FAILIFMISMATCH:a=2 /out:cmddir.exe");
  if (t_id_linker() == Linker_radlink) T_Ok(g_last_exit_code == LNK_Error_FailIfMismatch);
  else                               T_Ok(g_last_exit_code != 0);
}

TEST(guardsym_directive)
{
  T_Ok(t_write_entry_obj());

  // MSVC link accepts GUARDSYM without treating the named symbol as /INCLUDE.
  String8 guardsym = t_make_obj_with_directive(arena, str8_lit("/GUARDSYM:missing,S"));
  T_Ok(t_write_file(str8_lit("guardsym.obj"), guardsym));

  t_invoke_linkerf("entry.obj guardsym.obj /entry:entry /subsystem:console /out:guardsym.exe");
  T_Ok(g_last_exit_code == 0);
}

TEST(long_section_name)
{
  Arch arch = Arch_x64;

  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code" },
      { "debug_info", ".debug_info", str8_lit("DEBUG_INFO"), .flags = "rw:data" },
      { "debug_abbrev", ".debug_abbrev", str8_lit("DEBUG_ABBREV"), .flags = "rw:data" },
      {0},
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  // link test.obj
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe test.obj");
  T_Ok(g_last_exit_code == 0);

  // load linked exe
  String8             exe           = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);

  COFF_SectionHeader *debug_info = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".debug_info"));
  T_Ok(debug_info);

  COFF_SectionHeader *debug_abbrev = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".debug_abbrev"));
  T_Ok(debug_abbrev);
}

TEST(debug_p_sig_mismatch)
{
  String8 a_obj_name = str8_lit("a.obj");
  String8 b_obj_name = str8_lit("b.obj");
  U32     a_sig      = 0xCAFEBABE;
  U32     b_sig      = 0xDEADBEEF;

  String8 a_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = a_sig;
    String8 obj_name_string = a_obj_name;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    String8 comp3_data = cv_make_comp3(arena,
                                       0,
                                       CV_Language_C,
                                       CV_Arch_X64,
                                       /* ver_fe_major */ 0,
                                       /* ver_fe_minor */ 0,
                                       /* ver_fe_build */ 0,
                                       /* ver_feqfe    */ 0,
                                       /* ver_major    */ 14,
                                       /* ver_minor    */ 36,
                                       /* ver_build    */ 32537,
                                       /* ver_qfe      */ 0,
                                       str8_lit(BUILD_TITLE));
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
    str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
    str8_serial_push_string(arena, &srl, comp3_data);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    a_debug_s = str8_serial_end(arena, &srl);
  }
  String8 a_debug_p;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);
    
    // signature
    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    // duplicate in a.obj
    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(ptr));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // unique procedure type
    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearPascal };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(proc));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // PCH ender
    CV_LeafEndPreComp endprecomp = { .sig = a_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(endprecomp));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_ENDPRECOMP);
    str8_serial_push_struct(arena, &srl, &endprecomp);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    a_debug_p = str8_serial_end(arena, &srl);
  }

  String8 b_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = b_sig;
    String8 obj_name_string = a_obj_name;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    String8 comp3_data = cv_make_comp3(arena,
                                       0,
                                       CV_Language_C,
                                       CV_Arch_X64,
                                       /* ver_fe_major */ 0,
                                       /* ver_fe_minor */ 0,
                                       /* ver_fe_build */ 0,
                                       /* ver_feqfe    */ 0,
                                       /* ver_major    */ 14,
                                       /* ver_minor    */ 36,
                                       /* ver_build    */ 32537,
                                       /* ver_qfe      */ 0,
                                       str8_lit(BUILD_TITLE));
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
    str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
    str8_serial_push_string(arena, &srl, comp3_data);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    b_debug_s = str8_serial_end(arena, &srl);
  }

  String8 b_debug_t;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_LeafPreComp precomp = { .start_index = CV_MinComplexTypeIndex, .count = 2, sig = b_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(precomp) + a_obj_name.size + 1);
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PRECOMP);
    str8_serial_push_struct(arena, &srl, &precomp);
    str8_serial_push_cstr(arena, &srl, a_obj_name);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafPointer));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearC };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafProcedure));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    b_debug_t = str8_serial_end(arena, &srl);
  }

  String8 a_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_p", ".debug$P", a_debug_p, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", a_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  String8 b_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", b_debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", b_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("a.obj"), a_obj));
  T_Ok(t_write_file(str8_lit("b.obj"), b_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  B32     found_error = 0;
  String8 a_obj_path    = t_make_file_path(arena, str8_lit("a.obj"));
  String8 b_obj_path    = t_make_file_path(arena, str8_lit("b.obj"));
  String8 expected_line = str8f(arena, "Error(%03d): %S: PCH signature mismatch, expected 0x%x got 0x%x; PCH obj %S", LNK_Error_PrecompSigMismatch, b_obj_path, b_sig, a_sig, a_obj_path);

  String8 output = g_errors;
  while (output.size) {
    String8 line = t_chop_line(&output);
    found_error = str8_match(line, expected_line, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive);
    if (found_error) { break; }
  }
  T_Ok(found_error);
}

TEST(pch_sig_fallback)
{
  String8 a_obj_file_path = t_make_file_path(arena, str8_lit("a.obj"));
  String8 b_obj_file_path = t_make_file_path(arena, str8_lit("b.obj"));
  U32     a_sig           = 0xCAFEBABE;
  U32     b_sig           = 0xCAFEBABE;

  String8 a_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = a_sig;
    String8 obj_name_string = a_obj_file_path;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    String8 comp3_data = cv_make_comp3(arena,
                                       0,
                                       CV_Language_C,
                                       CV_Arch_X64,
                                       /* ver_fe_major */ 0,
                                       /* ver_fe_minor */ 0,
                                       /* ver_fe_build */ 0,
                                       /* ver_feqfe    */ 0,
                                       /* ver_major    */ 14,
                                       /* ver_minor    */ 36,
                                       /* ver_build    */ 32537,
                                       /* ver_qfe      */ 0,
                                       str8_lit(BUILD_TITLE));
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
    str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
    str8_serial_push_string(arena, &srl, comp3_data);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    a_debug_s = str8_serial_end(arena, &srl);
  }
  String8 a_debug_p;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);
    
    // signature
    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    // duplicate in a.obj
    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(ptr));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // unique procedure type
    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearPascal };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(proc));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // PCH ender
    CV_LeafEndPreComp endprecomp = { .sig = a_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(endprecomp));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_ENDPRECOMP);
    str8_serial_push_struct(arena, &srl, &endprecomp);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    a_debug_p = str8_serial_end(arena, &srl);
  }

  String8 b_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = b_sig;
    String8 obj_name_string = a_obj_file_path;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    String8 comp3_data = cv_make_comp3(arena,
                                       0,
                                       CV_Language_C,
                                       CV_Arch_X64,
                                       /* ver_fe_major */ 0,
                                       /* ver_fe_minor */ 0,
                                       /* ver_fe_build */ 0,
                                       /* ver_feqfe    */ 0,
                                       /* ver_major    */ 14,
                                       /* ver_minor    */ 36,
                                       /* ver_build    */ 32537,
                                       /* ver_qfe      */ 0,
                                       str8_lit(BUILD_TITLE));
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
    str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
    str8_serial_push_string(arena, &srl, comp3_data);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    b_debug_s = str8_serial_end(arena, &srl);
  }

  String8 b_debug_t;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    String8 corrupt_pch_path = str8_lit("corrupt-pch-file-path.obj");

    CV_LeafPreComp precomp = { .start_index = CV_MinComplexTypeIndex, .count = 2, sig = b_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(precomp) + corrupt_pch_path.size + 1);
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PRECOMP);
    str8_serial_push_struct(arena, &srl, &precomp);
    str8_serial_push_cstr(arena, &srl, corrupt_pch_path);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafPointer));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearC };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafProcedure));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    b_debug_t = str8_serial_end(arena, &srl);
  }

  String8 a_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_p", ".debug$P", a_debug_p, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", a_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  String8 b_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", b_debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", b_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(write_data_to_file_path(a_obj_file_path, a_obj));
  T_Ok(write_data_to_file_path(b_obj_file_path, b_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);
}

TEST(gen_rrt)
{
  String8 a_obj_file_path = t_make_file_path(arena, str8_lit("a.obj"));
  String8 b_obj_file_path = t_make_file_path(arena, str8_lit("b.obj"));
  U32     a_sig           = 0xCAFEBABE;
  U32     b_sig           = 0xCAFEBABE;

  String8 a_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = a_sig;
    String8 obj_name_string = a_obj_file_path;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    String8 comp3_data = cv_make_comp3(arena,
                                       0,
                                       CV_Language_C,
                                       CV_Arch_X64,
                                       /* ver_fe_major */ 0,
                                       /* ver_fe_minor */ 0,
                                       /* ver_fe_build */ 0,
                                       /* ver_feqfe    */ 0,
                                       /* ver_major    */ 14,
                                       /* ver_minor    */ 36,
                                       /* ver_build    */ 32537,
                                       /* ver_qfe      */ 0,
                                       str8_lit(BUILD_TITLE));
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
    str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
    str8_serial_push_string(arena, &srl, comp3_data);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    a_debug_s = str8_serial_end(arena, &srl);
  }
  String8 a_debug_p;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);
    
    // signature
    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    // duplicate in a.obj
    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(ptr));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // unique procedure type
    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearPascal };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(proc));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // PCH ender
    CV_LeafEndPreComp endprecomp = { .sig = a_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(endprecomp));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_ENDPRECOMP);
    str8_serial_push_struct(arena, &srl, &endprecomp);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    a_debug_p = str8_serial_end(arena, &srl);
  }

  String8 b_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = b_sig;
    String8 obj_name_string = a_obj_file_path;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    String8 comp3_data = cv_make_comp3(arena,
                                       0,
                                       CV_Language_C,
                                       CV_Arch_X64,
                                       /* ver_fe_major */ 0,
                                       /* ver_fe_minor */ 0,
                                       /* ver_fe_build */ 0,
                                       /* ver_feqfe    */ 0,
                                       /* ver_major    */ 14,
                                       /* ver_minor    */ 36,
                                       /* ver_build    */ 32537,
                                       /* ver_qfe      */ 0,
                                       str8_lit(BUILD_TITLE));
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
    str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
    str8_serial_push_string(arena, &srl, comp3_data);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    b_debug_s = str8_serial_end(arena, &srl);
  }

  String8 b_debug_t;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    String8 corrupt_pch_path = str8_lit("corrupt-pch-file-path.obj");

    CV_LeafPreComp precomp = { .start_index = CV_MinComplexTypeIndex, .count = 2, sig = b_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(precomp) + corrupt_pch_path.size + 1);
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PRECOMP);
    str8_serial_push_struct(arena, &srl, &precomp);
    str8_serial_push_cstr(arena, &srl, corrupt_pch_path);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafPointer));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearC };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafProcedure));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    b_debug_t = str8_serial_end(arena, &srl);
  }

  String8 a_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_p", ".debug$P", a_debug_p, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", a_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  String8 b_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", b_debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", b_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(write_data_to_file_path(a_obj_file_path, a_obj));
  T_Ok(write_data_to_file_path(b_obj_file_path, b_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full /rad_type_server:foo.rrt a.obj b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash a.obj foo.rrt b.obj entry.obj");
  T_Ok(g_last_exit_code == 0);
}

TEST(debug_p_and_debug_t_in_obj)
{
  U32     pch_sig      = 0xCAFEBABE;
  String8 pch_obj_name = str8_lit("pch.obj");

  String8 pch_debug_s;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
    U64 ss_start_off = srl.total_size;

    CV_SymObjName obj_name = {0};
    obj_name.sig = pch_sig;
    String8 obj_name_string = pch_obj_name;
    str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
    str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
    str8_serial_push_struct(arena, &srl, &obj_name);
    str8_serial_push_cstr(arena, &srl, obj_name_string);
    str8_serial_push_align(arena, &srl, CV_SymbolAlign);

    ss_header->kind = CV_C13SubSectionKind_Symbols;
    ss_header->size = srl.total_size - ss_start_off;
    str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

    pch_debug_s = str8_serial_end(arena, &srl);
  }

  String8 pch_debug_p;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    // signature
    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(ptr));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    // PCH ender
    CV_LeafEndPreComp endprecomp = { .sig = pch_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(endprecomp));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_ENDPRECOMP);
    str8_serial_push_struct(arena, &srl, &endprecomp);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    pch_debug_p = str8_serial_end(arena, &srl);
  }

  String8 pch_debug_t;
  {
    String8List srl;
    str8_serial_begin(arena, &srl);

    CV_Signature sig = CV_Signature_C13;
    str8_serial_push_struct(arena, &srl, &sig);

    CV_LeafPreComp precomp = { .start_index = CV_MinComplexTypeIndex, .count = 1, sig = pch_sig };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(precomp) + pch_obj_name.size + 1);
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PRECOMP);
    str8_serial_push_struct(arena, &srl, &precomp);
    str8_serial_push_cstr(arena, &srl, pch_obj_name);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafPointer));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
    str8_serial_push_struct(arena, &srl, &ptr);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearC };
    str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafProcedure));
    str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
    str8_serial_push_struct(arena, &srl, &proc);
    str8_serial_push_align(arena, &srl, CV_LeafAlign);

    pch_debug_t = str8_serial_end(arena, &srl);
  }

  T_Ok(t_write_def_obj("pch.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_p", ".debug$P", pch_debug_p, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_t", ".debug$T", pch_debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", pch_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  }));
  T_Ok(t_write_entry_obj());
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full pch.obj entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8 output        = g_errors;
  B32     found_warning = 0;
  String8 pch_obj_path  = t_make_file_path(arena, str8_lit("pch.obj"));
  String8 expected_line = str8f(arena, "Warning(%03d): %S: multiple sections with debug types detected, obj must have either .debug$T or .debug$P; discarding both sections", LNK_Warning_MultipleDebugTAndDebugP, pch_obj_path);
  while (output.size) {
    String8 line = t_chop_line(&output);
    found_warning = str8_match(line, expected_line, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive);
    if (found_warning) { break; }
  }
  T_Ok(found_warning);
}

TEST(merge_duplicate_types)
{
  {
    U32     pch_sig      = 0xCAFEBABE;
    String8 pch_obj_name = str8_lit("pch.obj");
    String8 a_obj_name   = str8_lit("a.obj");
    String8 c_obj_name   = str8_lit("c.obj");

    String8 pch_debug_s;
    {
      String8List srl;
      str8_serial_begin(arena, &srl);

      CV_Signature sig = CV_Signature_C13;
      str8_serial_push_struct(arena, &srl, &sig);

      CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
      U64 ss_start_off = srl.total_size;

      CV_SymObjName obj_name = {0};
      obj_name.sig = pch_sig;
      String8 obj_name_string = pch_obj_name;
      str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
      str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
      str8_serial_push_struct(arena, &srl, &obj_name);
      str8_serial_push_cstr(arena, &srl, obj_name_string);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      String8 comp3_data = cv_make_comp3(arena,
                                         0,
                                         CV_Language_C,
                                         CV_Arch_X64,
                                         /* ver_fe_major */ 0,
                                         /* ver_fe_minor */ 0,
                                         /* ver_fe_build */ 0,
                                         /* ver_feqfe    */ 0,
                                         /* ver_major    */ 14,
                                         /* ver_minor    */ 36,
                                         /* ver_build    */ 32537,
                                         /* ver_qfe      */ 0,
                                         str8_lit(BUILD_TITLE));
      str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
      str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
      str8_serial_push_string(arena, &srl, comp3_data);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      ss_header->kind = CV_C13SubSectionKind_Symbols;
      ss_header->size = srl.total_size - ss_start_off;
      str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

      pch_debug_s = str8_serial_end(arena, &srl);
    }
    String8 debug_p;
    {
      String8List srl;
      str8_serial_begin(arena, &srl);
      
      // signature
      CV_Signature sig = CV_Signature_C13;
      str8_serial_push_struct(arena, &srl, &sig);

      // duplicate in a.obj
      CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(ptr));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
      str8_serial_push_struct(arena, &srl, &ptr);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      // unique procedure type
      CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearPascal };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(proc));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
      str8_serial_push_struct(arena, &srl, &proc);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      // PCH ender
      CV_LeafEndPreComp endprecomp = { .sig = pch_sig };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(endprecomp));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_ENDPRECOMP);
      str8_serial_push_struct(arena, &srl, &endprecomp);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      debug_p = str8_serial_end(arena, &srl);
    }

    String8 a_debug_s;
    {
      String8List srl;
      str8_serial_begin(arena, &srl);

      CV_Signature sig = CV_Signature_C13;
      str8_serial_push_struct(arena, &srl, &sig);

      CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
      U64 ss_start_off = srl.total_size;

      CV_SymObjName obj_name = {0};
      obj_name.sig = pch_sig;
      String8 obj_name_string = a_obj_name;
      str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
      str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
      str8_serial_push_struct(arena, &srl, &obj_name);
      str8_serial_push_cstr(arena, &srl, obj_name_string);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      String8 comp3_data = cv_make_comp3(arena,
                                         0,
                                         CV_Language_C,
                                         CV_Arch_X64,
                                         /* ver_fe_major */ 0,
                                         /* ver_fe_minor */ 0,
                                         /* ver_fe_build */ 0,
                                         /* ver_feqfe    */ 0,
                                         /* ver_major    */ 14,
                                         /* ver_minor    */ 36,
                                         /* ver_build    */ 32537,
                                         /* ver_qfe      */ 0,
                                         str8_lit(BUILD_TITLE));
      str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
      str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
      str8_serial_push_string(arena, &srl, comp3_data);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      ss_header->kind = CV_C13SubSectionKind_Symbols;
      ss_header->size = srl.total_size - ss_start_off;
      str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

      a_debug_s = str8_serial_end(arena, &srl);
    }

    String8 debug_t;
    {
      String8List srl;
      str8_serial_begin(arena, &srl);

      CV_Signature sig = CV_Signature_C13;
      str8_serial_push_struct(arena, &srl, &sig);

      CV_LeafPreComp precomp = { .start_index = CV_MinComplexTypeIndex, .count = 2, sig = pch_sig };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(precomp) + pch_obj_name.size + 1);
      str8_serial_push_u16(arena, &srl, CV_LeafKind_PRECOMP);
      str8_serial_push_struct(arena, &srl, &precomp);
      str8_serial_push_cstr(arena, &srl, pch_obj_name);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      CV_LeafPointer ptr = { .itype = CV_BasicType_VOID };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafPointer));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
      str8_serial_push_struct(arena, &srl, &ptr);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearC };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafProcedure));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
      str8_serial_push_struct(arena, &srl, &proc);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      debug_t = str8_serial_end(arena, &srl);
    }

    String8 c_debug_t;
    {
      String8List srl;
      str8_serial_begin(arena, &srl);

      CV_Signature sig = CV_Signature_C13;
      str8_serial_push_struct(arena, &srl, &sig);

      CV_LeafPointer ptr = { .itype = CV_BasicType_SHORT };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafPointer));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_POINTER);
      str8_serial_push_struct(arena, &srl, &ptr);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      CV_LeafProcedure proc = { .ret_itype = 0x1000, .call_kind = CV_CallKind_NearC };
      str8_serial_push_u16(arena, &srl, sizeof(CV_LeafKind) + sizeof(CV_LeafProcedure));
      str8_serial_push_u16(arena, &srl, CV_LeafKind_PROCEDURE);
      str8_serial_push_struct(arena, &srl, &proc);
      str8_serial_push_align(arena, &srl, CV_LeafAlign);

      c_debug_t = str8_serial_end(arena, &srl);
    }

    String8 c_debug_s;
    {
      String8List srl;
      str8_serial_begin(arena, &srl);

      CV_Signature sig = CV_Signature_C13;
      str8_serial_push_struct(arena, &srl, &sig);

      CV_C13SubSectionHeader *ss_header = str8_serial_push_size(arena, &srl, sizeof(*ss_header));
      U64 ss_start_off = srl.total_size;

      // S_OBJNAME
      CV_SymObjName obj_name = {0};
      obj_name.sig = pch_sig;
      String8 obj_name_string = c_obj_name;
      str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + sizeof(obj_name) + obj_name_string.size + 1);
      str8_serial_push_u16(arena, &srl, CV_SymKind_OBJNAME);
      str8_serial_push_struct(arena, &srl, &obj_name);
      str8_serial_push_cstr(arena, &srl, obj_name_string);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      // S_COMPILE3
      String8 comp3_data = cv_make_comp3(arena,
                                         0,
                                         CV_Language_C,
                                         CV_Arch_X64,
                                         /* ver_fe_major */ 0,
                                         /* ver_fe_minor */ 0,
                                         /* ver_fe_build */ 0,
                                         /* ver_feqfe    */ 0,
                                         /* ver_major    */ 14,
                                         /* ver_minor    */ 36,
                                         /* ver_build    */ 32537,
                                         /* ver_qfe      */ 0,
                                         str8_lit(BUILD_TITLE));
      str8_serial_push_u16(arena, &srl, sizeof(CV_SymKind) + comp3_data.size);
      str8_serial_push_u16(arena, &srl, CV_SymKind_COMPILE3);
      str8_serial_push_string(arena, &srl, comp3_data);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      // S_LPROC32
      U16 *foo_size = str8_serial_push_size(arena, &srl, sizeof(*foo_size));
      U64  foo_off  = srl.total_size;
      str8_serial_push_u16(arena, &srl, CV_SymKind_LPROC32);
      CV_SymProc32 *foo_proc = str8_serial_push_size(arena, &srl, sizeof(*foo_proc));
      foo_proc->itype = 0x1001;
      foo_proc->sec = 1;
      foo_proc->len = 1;
      str8_serial_push_cstr(arena, &srl, str8_lit("foo"));
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);
      *foo_size = srl.total_size - foo_off;

      // S_PROC_ID_END
      str8_serial_push_u16(arena, &srl, 2);
      str8_serial_push_u16(arena, &srl, CV_SymKind_END);
      str8_serial_push_align(arena, &srl, CV_SymbolAlign);

      // $$Symbols header
      ss_header->kind = CV_C13SubSectionKind_Symbols;
      ss_header->size = srl.total_size - ss_start_off;
      str8_serial_push_align(arena, &srl, CV_C13SubSectionAlign);

      c_debug_s = str8_serial_end(arena, &srl);
    }

    String8 pch_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "debug_p", ".debug$P", debug_p, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        { "debug_s", ".debug$S", pch_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });

    String8 a_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "debug_t", ".debug$T", debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        { "debug_s", ".debug$S", a_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });

    String8 b_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "debug_t", ".debug$T", debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });

    String8 c_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "text", ".text", str8_lit_comp(""), .flags = "rx:code" },
        { "debug_t", ".debug$T", c_debug_t, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        { "debug_s", ".debug$S", c_debug_s, .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });

    String8 entry_obj = t_make_entry_obj(arena);

    T_Ok(t_write_file(str8_lit("entry.obj"), entry_obj));
    T_Ok(t_write_file(str8_lit("pch.obj"), pch_obj));
    T_Ok(t_write_file(str8_lit("a.obj"), a_obj));
    T_Ok(t_write_file(str8_lit("b.obj"), b_obj));
    T_Ok(t_write_file(str8_lit("c.obj"), c_obj));

    t_invoke_linkerf("/subsystem:console /entry:entry /debug:full /out:a.exe pch.obj a.obj b.obj c.obj entry.obj");
    T_Ok(g_last_exit_code == 0);
  }

  // load msf
  String8     pdb = t_read_file(arena, str8_lit("a.pdb"));
  MSF_Parsed *msf = msf_parsed_from_data(arena, pdb);
  // find named streams
  String8                info_data     = msf_data_from_stream(msf, PDB_FixedStream_Info);
  PDB_Info              *pdb_info      = pdb_info_from_data(arena, info_data);
  PDB_NamedStreamTable  *named_streams = pdb_named_stream_table_from_info(arena, pdb_info);
  // find string table
  MSF_StreamNumber  strtbl_sn   = named_streams->sn[PDB_NamedStream_StringTable];
  String8           strtbl_data = msf_data_from_stream(msf, strtbl_sn);
  PDB_Strtbl       *strtbl      = pdb_strtbl_from_data(arena, strtbl_data);
  // find TPI
  String8       tpi_data = msf_data_from_stream(msf, PDB_FixedStream_Tpi);
  PDB_TpiParsed *tpi     = pdb_tpi_from_data(arena, tpi_data);

  U64 type_count = tpi->itype_opl - tpi->itype_first;
  T_Ok(type_count == 5);
  
  CV_DebugT debug_t = cv_debug_t_from_data(arena, pdb_leaf_data_from_tpi(tpi), 4);
  T_Ok(debug_t.leaf_stream.count == type_count);

  {
    CV_Leaf ptr_leaf  = cv_debug_t_get_leaf(&debug_t, 0);
    T_Ok(ptr_leaf.kind == CV_LeafKind_POINTER);
    T_Ok(ptr_leaf.data.size == sizeof(CV_LeafPointer));

    CV_LeafPointer *ptr = (CV_LeafPointer *)ptr_leaf.data.str;
    T_Ok(ptr->itype == CV_BasicType_VOID);
    T_Ok(ptr->attribs == 0);
  }

  {
    CV_Leaf proc_leaf = cv_debug_t_get_leaf(&debug_t, 1);
    T_Ok(proc_leaf.kind == CV_LeafKind_PROCEDURE);
    T_Ok(proc_leaf.data.size == sizeof(CV_LeafProcedure));

    CV_LeafProcedure *proc = (CV_LeafProcedure *)proc_leaf.data.str;
    T_Ok(proc->ret_itype == 0x1000);
    T_Ok(proc->call_kind == CV_CallKind_NearPascal);
  }

  {
    CV_Leaf proc_leaf = cv_debug_t_get_leaf(&debug_t, 2);
    T_Ok(proc_leaf.kind == CV_LeafKind_PROCEDURE);
    T_Ok(proc_leaf.data.size == sizeof(CV_LeafProcedure));

    CV_LeafProcedure *proc = (CV_LeafProcedure *)proc_leaf.data.str;
    T_Ok(proc->ret_itype == 0x1000);
    T_Ok(proc->call_kind == CV_CallKind_NearC);
  }

  {
    CV_Leaf ptr_leaf  = cv_debug_t_get_leaf(&debug_t, 3);
    T_Ok(ptr_leaf.kind == CV_LeafKind_POINTER);
    T_Ok(ptr_leaf.data.size == sizeof(CV_LeafPointer));

    CV_LeafPointer *ptr = (CV_LeafPointer *)ptr_leaf.data.str;
    T_Ok(ptr->itype == CV_BasicType_SHORT);
    T_Ok(ptr->attribs == 0);
  }

  {
    CV_Leaf proc_leaf = cv_debug_t_get_leaf(&debug_t, 4);
    T_Ok(proc_leaf.kind == CV_LeafKind_PROCEDURE);
    T_Ok(proc_leaf.data.size == sizeof(CV_LeafProcedure));

    CV_LeafProcedure *proc = (CV_LeafProcedure *)proc_leaf.data.str;
    T_Ok(proc->ret_itype == 0x1003);
    T_Ok(proc->call_kind == CV_CallKind_NearC);
  }
}

TEST(cyclic_type)
{
  String8List *debug_t = push_array(arena, String8List, 1);
  str8_serial_begin(arena, debug_t);
  str8_serial_push_u32(arena, debug_t, CV_Signature_C13);
  str8_serial_push_string(arena, debug_t, cv_make_leaf(arena, CV_LeafKind_POINTER, str8_struct((&(CV_LeafPointer){ .itype = 0x1001 })), CV_LeafAlign));
  str8_serial_push_string(arena, debug_t, cv_make_leaf(arena, CV_LeafKind_POINTER, str8_struct((&(CV_LeafPointer){ .itype = 0x1000 })), CV_LeafAlign));

  // make .debug$S with S_GPROC32 'foo'
  CV_DebugS debug_s = {0};
  String8 foo_proc = cv_make_symbol(arena, CV_SymKind_GPROC32, cv_make_proc32(arena, (CV_SymProc32){ .itype = 0x1001 }, str8_lit("foo")));
  String8 symbols = cv_c13_stream_alloc_subsection(arena, &debug_s, CV_C13SubSectionKind_Symbols, foo_proc.size);
  MemoryCopyStr8(symbols.str, foo_proc);
  String8List debug_s_string = cv_c13_stream_data(arena, &debug_s, 1);

  String8 raw_coff = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", str8_serial_end(arena, debug_t), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_s", ".debug$S", str8_list_join(arena, &debug_s_string, 0), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_entry_obj());
  T_Ok(t_write_file(str8_lit("cycle.obj"), raw_coff));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full /rad_ignore:-%u cycle.obj entry.obj", LNK_Error_InvalidTypeIndex);
  T_Ok(g_last_exit_code == 0);

  String8 output            = g_errors;
  B32     is_cycle_detected = 0;
  while (output.size && !is_cycle_detected) {
    String8 line = str8_chop_line(&output);
    is_cycle_detected = str8_match_wildcard(line, str8_lit("Error(*): *: LF_POINTER(type_index: *) forward refs member type index * (leaf struct offset: *)"), StringMatchFlag_CaseInsensitive);
    t_chop_line(&output);
  }
  T_Ok(is_cycle_detected);
}

TEST(msf_contiguous_stream)
{
  MSF_Context *msf = msf_alloc(MSF_DEFAULT_PAGE_SIZE, MSF_DEFAULT_FPM);

  {
    U64 stream_size = MB(150) + 1;

    MSF_StreamNumber sn = msf_stream_alloc_ex(msf, stream_size);

    U8 *test = push_array(arena, U8, stream_size);
    MemorySet(test, 0xca, stream_size/2);
    MemorySet(test + stream_size/2, 0xbe, stream_size/2);

    String8 stream_data = msf_stream_data(msf, sn);
    T_Ok(stream_data.size == stream_size);
    MemoryCopy(stream_data.str, test, stream_size);

    // Physical pages alias the one contiguous construction allocation, even
    // across reserved FPM slots and bitmap intervals.
    MSF_Stream *stream = msf_find_stream(msf, sn);
    U64 offset = 0;
    for EachNode(page, MSF_PageNode, stream->page_list.first) {
      T_Ok(msf_data_from_pn(msf, page->pn).str == stream_data.str + offset);
      offset += msf->page_size;
    }
    MSF_PageNumber first_pn = stream->page_list.first->pn;
    MSF_PageNumber last_pn = stream->page_list.last->pn;
    U64 before_build = arena_pos(msf->arena);
    String8 saved = {0};
    T_Ok(msf_save_arena(arena, msf, &saved) == MSF_Error_Ok);
    // Building adds metadata, not another 150 MiB payload allocation.
    T_Ok(arena_pos(msf->arena) - before_build < MB(1));
    T_Ok(stream->data == stream_data.str);
    T_Ok(stream->page_list.first->pn == first_pn);
    T_Ok(stream->page_list.last->pn == last_pn);
    MSF_Parsed *parsed = msf_parsed_from_data(arena, saved);
    T_Ok(parsed != 0);
    String8 cmp = msf_data_from_stream(parsed, sn);
    T_Ok(cmp.size == stream_size);
    T_Ok(MemoryCompare(cmp.str, test, stream_size) == 0);
  }

  {
    MSF_StreamNumber sn = msf_stream_alloc_ex(msf, 1);
    String8 stream_data = msf_stream_data(msf, sn);
    T_Ok(stream_data.size == 1);
  }

  msf_release(msf);
}

TEST(msf_stream_growth_and_page_references)
{
  MSF_Context *msf = msf_alloc(512, MSF_FPM1);
  U64 P = msf->page_size;
  MSF_StreamNumber a = msf_stream_alloc_ex(msf, P + 3);
  MSF_StreamNumber b = msf_stream_alloc_ex(msf, P);
  MSF_StreamNumber empty = msf_stream_alloc(msf);
  MSF_Stream *stream = msf_find_stream(msf, a);
  MSF_PageNumber first_pn = stream->page_list.first->pn;
  MSF_PageNumber second_pn = stream->page_list.last->pn;
  MSF_PageNumber b_pn = msf_find_stream(msf, b)->page_list.first->pn;
  MemorySet(stream->data, 0x5a, stream->size);

  T_Ok(msf_stream_resize(msf, a, 3 * P + 7));
  T_Ok(stream->page_list.first->pn == first_pn);
  T_Ok(stream->page_list.first->next->pn == second_pn);
  T_Ok(stream->page_list.first->next->next->pn != second_pn + 1);
  String8 data = msf_stream_data(msf, a);
  for EachIndex(i, P + 3) { T_Ok(data.str[i] == 0x5a); }
  for (U64 i = P + 3; i < data.size; i += 1) { T_Ok(data.str[i] == 0); }

  // Store a page reference before build and patch a field crossing the
  // boundary between two nonadjacent physical output pages.
  memory_write32(msf_stream_data(msf, b).str, first_pn);
  U8 patch[] = {1, 2, 3, 4, 5, 6, 7, 8};
  MemoryCopy(data.str + 2 * P - 3, patch, sizeof(patch));
  String8 expected = push_str8_copy(arena, data);

  // Reservation assigns identities but does not extend the logical stream.
  T_Ok(msf_stream_reserve(msf, empty, 2 * P));
  T_Ok(msf_stream_get_size(msf, empty) == 0);
  String8 saved = {0};
  T_Ok(msf_save_arena(arena, msf, &saved) == MSF_Error_Ok);
  MSF_RawStreamTable *table = msf_raw_stream_table_from_data(arena, saved);
  T_Ok(table->streams[a].u.page_indices_u32[0] == first_pn);
  T_Ok(table->streams[a].u.page_indices_u32[1] == second_pn);
  T_Ok(table->streams[empty].page_count == 0);
  T_Ok(str8_match(msf_data_from_stream_number(arena, saved, table, a), expected, 0));
  String8 b_data = msf_data_from_stream_number(arena, saved, table, b);
  T_Ok(memory_read32(b_data.str) == first_pn);

  // Removing a stream leaves a directory hole; later stream numbers remain
  // stable, and its physical page can be reused without stale payload bytes.
  T_Ok(msf_stream_free(msf, b));
  MSF_StreamNumber c = msf_stream_alloc_ex(msf, 1);
  T_Ok(c > empty);
  T_Ok(msf_find_stream(msf, c)->page_list.first->pn == b_pn);
  T_Ok(msf_stream_data(msf, c).str[0] == 0);
  T_Ok(msf_stream_write_u8(msf, c, 0x71));
  T_Ok(msf_stream_resize(msf, a, P + 1));
  T_Ok(msf_save_arena(arena, msf, &saved) == MSF_Error_Ok);
  table = msf_raw_stream_table_from_data(arena, saved);
  T_Ok(table->stream_count == c + 1);
  T_Ok(table->streams[b].size == 0);
  T_Ok(table->streams[empty].size == 0);
  T_Ok(str8_match(msf_data_from_stream_number(arena, saved, table, a), str8_prefix(expected, P + 1), 0));
  T_Ok(msf_data_from_stream_number(arena, saved, table, c).str[0] == 0x71);
  // The final partial page is padded, not populated with truncated bytes.
  U8 *tail = saved.str + (U64)second_pn * P;
  for (U64 i = 1; i < P; i += 1) { T_Ok(tail[i] == 0); }
  msf_release(msf);
}

TEST(msf_header_matches_saved_extent)
{
  MSF_UInt page_sizes[] = {512, KB(4)};
  MSF_UInt fpms[] = {MSF_FPM0, MSF_FPM1};

  for EachIndex(size_idx, ArrayCount(page_sizes)) {
    MSF_UInt P = page_sizes[size_idx];

    // Exercise physical FPM-slot boundaries and transitions between bitmap intervals.
    //                                                                                                                                                                     
    // P * 2 and P * 7: intermediate valid slot-zero pages.                                                                                                         
    // P * 16 - 1: end of the second bitmap interval.                                                                                                               
    // P * 16: first page in the third interval.                                                                                                                    
    // P * 16 + 3: first ordinary page after reserved FPM slots.                                                                                                    
    //
    // Both active FPM choices.                                                                                                                                     
    //
    MSF_PageNumber last_pages[] = {
      68,
      P - 1,
      P,
      P + 3,
      P * 2,
      P * 7,
      P * 8 - 1,
      P * 8,
      P * 8 + 3,
      P * 16 - 1,
      P * 16,
      P * 16 + 3,
    };
    // Full bitmap coverage is inexpensive with 512-byte pages. With 4 KiB
    // pages, stop after the first physical FPM-slot boundary.
    U64 case_count = P == 512 ? ArrayCount(last_pages) : 4;
    for EachIndex(fpm_idx, ArrayCount(fpms)) {
      for EachIndex(case_idx, case_count) {
        Temp temp = temp_begin(arena);
        MSF_Context *msf = msf_alloc(P, fpms[fpm_idx]);

        MSF_PageList gap = msf_alloc_pages(msf, 64);
        T_Ok(gap.first->pn == 4 && gap.last->pn == 67);

        // Cover an entire FPM's bitmap with small pages, and the default page size's
        // first interval without making this a large-memory test.
        MSF_PageNumber last_pn         = last_pages[case_idx];
        MSF_UInt       data_page_count = 0;
        for (MSF_PageNumber pn = 68; pn <= last_pn; ++pn) {
          MSF_UInt slot = pn % P;
          data_page_count += slot != MSF_FPM0 && slot != MSF_FPM1;
        }
        String8 payload = str8(push_array_no_zero(arena, U8, (U64)data_page_count * P),
                              (U64)data_page_count * P);
        MemorySet(payload.str, 0xA5, payload.size);

        MSF_StreamNumber sn = msf_stream_alloc(msf);
        T_Ok(msf_stream_write(msf, sn, payload.str, (MSF_UInt)payload.size));
        T_Ok(msf_find_stream(msf, sn)->page_list.last->pn == last_pn);

        // Free the low pages so metadata can reuse them while the payload remains at
        // high page numbers. Unused pages below EOF exercise sparse MSF page layouts.
        msf_free_pages(msf, &gap);
        T_Ok(msf_build(msf) == MSF_Error_Ok);
        T_Ok(msf->root.page_list.last->pn < last_pn);
        T_Ok(msf->stream_table.page_list.last->pn < last_pn);

        // validate that last page was assigned to the payload
        U64 save_size = msf_get_save_size(msf);
        T_Ok(save_size == ((U64)last_pn + 1) * P);

        // allocate buffer for the serialized MSF file
        String8 saved = str8(push_array_no_zero(arena, U8, save_size), save_size);
        T_Ok(msf_save(msf, saved.str, saved.size));

        // validate 'page_count' field matches the serialized file size
        MSF_Header70 *header = (MSF_Header70 *)saved.str;
        T_Ok((U64)header->page_count * header->page_size == saved.size);

        // Validate the serialized allocation bitmap, including free holes
        // and the reserved slots at every physical FPM interval.
        U8 *used = push_array(arena, U8, header->page_count);
        used[0] = 1;
        for (U64 pn = 0; pn < header->page_count; pn += 1) {
          if (pn % P == MSF_FPM0 || pn % P == MSF_FPM1) { used[pn] = 1; }
        }
        for EachNode(page, MSF_PageNode, msf->root.page_list.first) { used[page->pn] = 1; }
        for EachNode(page, MSF_PageNode, msf->stream_table.page_list.first) { used[page->pn] = 1; }
        for EachNode(page, MSF_PageNode, msf_find_stream(msf, sn)->page_list.first) { used[page->pn] = 1; }
        for (U64 pn = 0; pn < header->page_count; pn += 1) {
          U64 fpm_pn = (pn / (P * 8)) * P + header->active_fpm;
          U64 bit = pn % (P * 8);
          U8 free_bit = (saved.str[fpm_pn * P + bit / 8] >> (bit % 8)) & 1;
          T_Ok(free_bit == !used[pn]);
        }
        // CDB/DIA reject an otherwise readable PDB if the final bitmap
        // marks future reserved FPM slots beyond EOF as allocated.
        U64 last_fpm_pn = ((header->page_count - 1) / (P * 8)) * P + header->active_fpm;
        U64 end_bit = ((U64)header->page_count - 1) % (P * 8) + 1;
        for (U64 bit = end_bit; bit < P * 8; bit += 1) {
          U8 free_bit = (saved.str[last_fpm_pn * P + bit / 8] >> (bit % 8)) & 1;
          T_Ok(free_bit == 1);
        }

        // match internal page data list to the serialized file bytes
        String8List pages = msf_get_page_data_nodes(arena, msf);
        T_Ok(str8_match(saved, str8_list_join(arena, &pages, 0), 0));

        // Size agreement alone must not conceal a truncated final stream page.
        MSF_Parsed *parsed = msf_parsed_from_data(arena, saved);
        T_Ok(parsed != 0);

        // validate parsed stream against the expected payload
        if (parsed != 0 && sn < parsed->stream_count) {
          T_Ok(str8_match(parsed->streams[sn], payload, 0));
        } else {
          T_Ok(0);
        }

        msf_release(msf);
        temp_end(temp);
      }
    }
  }
}

TEST(pdb_header_matches_file_size)
{
  T_Ok(t_write_entry_obj());
  t_invoke_linkerf("/subsystem:console /entry:entry /debug:full /out:pages.exe /pdb:pages.pdb /pdbstripped:pages.stripped.pdb entry.obj");
  T_Ok(g_last_exit_code == 0);
  char *pdb_paths[] = {"pages.pdb", "pages.stripped.pdb"};
  for EachIndex(i, ArrayCount(pdb_paths)) {
    String8 pdb = t_read_file(arena, str8_cstring(pdb_paths[i]));
    T_Ok(pdb.size >= sizeof(MSF_Header70));
    if (pdb.size >= sizeof(MSF_Header70)) {
      MSF_Header70 *header = (MSF_Header70 *)pdb.str;
      T_Ok((U64)header->page_count * header->page_size == pdb.size);
    }
  }
}

internal String8
data_from_pdb(Arena *arena, PDB_Context *pdb)
{
  TP_Context *tp       = tp_alloc(arena, 1, 1, str8_lit("foo"));
  TP_Arena   *tp_arena = tp_arena_alloc(tp);
  pdb_build(tp, tp_arena, pdb, (CV_StringHashTable){0}, 1, 0, 0);

  AssertAlways(msf_build(pdb->msf) == MSF_Error_Ok);
  String8List raw_msf_list = msf_get_page_data_nodes(arena, pdb->msf);
  AssertAlways(t_write_file_list(str8_lit("test.pdb"), raw_msf_list));

  String8 data = str8_list_join(arena, &raw_msf_list, 0);

  tp_arena_release(&tp_arena);
  tp_release(tp);

  return data;
}

TEST(type_server_leaf_stream_round_trip)
{
  Guid         guid      = {1};
  U32          age       = 1;
  U32          page_size = 4096;
  PDB_Context *pdb       = pdb_alloc(page_size, COFF_MachineType_X64, 0x123, age, guid);

  PDB_TypeServer *tpi = pdb->type_servers[CV_TypeIndexSource_TPI];

  // 56 + 337*12 = 4100. The final pointer's attributes land on page two.
  CV_LeafPointer ptr = { .itype = CV_BasicType_VOID, .attribs = CV_PointerKind_64 | (8 << 13) };
  for EachIndex(i, 336) {
    pdb_type_server_make_leaf(tpi, CV_LeafKind_POINTER, str8_struct(&ptr));
  }

  CV_TypeId ptr_ti = tpi->ti_lo + tpi->leaf_list.node_count;

  ptr.itype = CV_BasicType_INT32;
  pdb_type_server_make_leaf(tpi, CV_LeafKind_POINTER, str8_struct(&ptr));

  String8 expected = str8_list_join(arena, &tpi->leaf_list, 0);
  T_Ok(expected.size <= page_size);
  T_Ok(sizeof(PDB_TpiHeader) + expected.size == page_size + sizeof(ptr.attribs));

  String8 data = data_from_pdb(arena, pdb);
  pdb_release(pdb);

  MSF_RawStreamTable *st = msf_raw_stream_table_from_data(arena, data);
  Rng1U64 ti_range   = {0};
  Rng1U64 leaf_range = {0};
  B32     valid      = st && pdb_extract_type_server_info(data, st, PDB_FixedStream_Tpi, &ti_range, &leaf_range);
  T_Ok(valid);

  if (valid) {
    T_Ok(ti_range.max == ptr_ti + 1);
    String8 got = msf_data_from_stream_number_ex(arena, data, st, PDB_FixedStream_Tpi, leaf_range, PDB_LEAF_ALIGN);
    T_Ok(str8_match(got, expected, 0));
  }

  CV_Signature       signature = CV_Signature_C13;
  CV_LeafTypeServer2 ts        = { .sig70 = guid, .age = age };
  String8            ts_data   = cv_record_named_data(arena, str8_struct(&ts), s("test.pdb"));
  String8List        debug_t   = {0};
  str8_list_push(arena, &debug_t, str8_struct(&signature));
  str8_list_push(arena, &debug_t, cv_make_leaf(arena, CV_LeafKind_TYPESERVER2, ts_data, CV_LeafAlign));

  String8List symbols = {0};
  str8_list_push(arena, &symbols, cv_make_symbol(arena, CV_SymKind_UDT, cv_make_udt(arena, (CV_SymUDT){ .itype = ptr_ti }, s("IntPtr"))));
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { ".debug$T", ".debug$T", str8_list_join(arena, &debug_t, 0) },
      { ".debug$S", ".debug$S", lnk_make_debug_s(arena, symbols) },
      {0},
    }
  }));
  T_Ok(t_write_entry_obj());
  T_Ok(t_invoke_linkerf("/wx /dll /noentry /debug:full /out:a.exe test.obj entry.obj"));
  T_Ok(g_last_exit_code == 0);

  // Resolve IntPtr through the global symbol index after type deduplication.
  MSF_Parsed    *msf         = msf_parsed_from_data(arena, t_read_file(arena, s("a.pdb")));
  PDB_DbiParsed *dbi         = pdb_dbi_from_data(arena, msf_data_from_stream(msf, PDB_FixedStream_Dbi));
  PDB_GsiParsed *gsi         = pdb_gsi_from_data(arena, msf_data_from_stream(msf, dbi->gsi_sn));
  String8        symbol_data = msf_data_from_stream(msf, dbi->sym_sn);
  U64            off         = pdb_gsi_symbol_from_string(gsi, symbol_data, s("IntPtr"));
  CV_Symbol      sym         = {0};
  T_Ok(off < symbol_data.size && cv_read_symbol(symbol_data, off, PDB_SYMBOL_ALIGN, &sym) > 0);
  T_Ok(sym.kind == CV_SymKind_UDT);

  CV_SymUDT *udt = str8_deserial_get_raw_ptr(sym.data, 0, sizeof(*udt));
  T_Ok(udt != 0);

  if (udt) {
    PDB_TpiParsed *linked = pdb_tpi_from_data(arena, msf_data_from_stream(msf, PDB_FixedStream_Tpi));
    CV_DebugT      types  = cv_debug_t_from_data(arena, pdb_leaf_data_from_tpi(linked), PDB_LEAF_ALIGN);
    U32            idx    = udt->itype - linked->itype_first;
    T_Ok(idx < types.leaf_stream.count);
    if (idx < types.leaf_stream.count) {
      CV_Leaf leaf = cv_debug_t_get_leaf(&types, idx);
      T_Ok(leaf.kind == CV_LeafKind_POINTER);
      T_Ok(str8_match(leaf.data, str8_struct(&ptr), 0));
    }
  }
}

TEST(validate_info_stream)
{
  COFF_TimeStamp  time_stamp = 123;
  U32             age        = 1;
  Guid            guid       = { .data1 = max_U32, .data2 = max_U16 - 1, .data3 = max_U16 - 2, .data4 = { 1, 2, 3, 4, 5, 6, 7, 8 } };
  PDB_Context    *pdb        = pdb_alloc(MSF_DEFAULT_PAGE_SIZE, COFF_MachineType_X64, time_stamp, age, guid);

  char *stream_names[] = { "one", "two", "three", "four", "five" };
  MSF_StreamNumber stream_numbers[ArrayCount(stream_names)] = {0};

  for EachElement(i, stream_names) {
    stream_numbers[i] = pdb_push_named_stream(&pdb->info->named_stream_ht, pdb->msf, str8_cstring(stream_names[i]));
    T_Ok(stream_numbers[i] != MSF_INVALID_STREAM_NUMBER);
  }
  
  String8     raw_msf    = data_from_pdb(arena, pdb);
  MSF_Parsed *msf_parsed = msf_parsed_from_data(arena, raw_msf);
  String8     info_data  = msf_data_from_stream(msf_parsed, PDB_FixedStream_Info);

#if 0
  fprintf(stderr, "\n");
  for EachIndex(i, info_data.size) {
    fprintf(stderr, "0x%02x, ", info_data.str[i]);
    if (i % 19 == 18 && i > 0) { fprintf(stderr, "\n"); }
  }
#endif
  U8 expected_info_data[] = {
    0x94, 0x2e, 0x31, 0x01, 0x7b, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xfe, 0xff, 0xfd,
    0xff, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x22, 0x00, 0x00, 0x00, 0x6f, 0x6e, 0x65, 0x00, 0x74, 0x77,
    0x6f, 0x00, 0x74, 0x68, 0x72, 0x65, 0x65, 0x00, 0x66, 0x6f, 0x75, 0x72, 0x00, 0x66, 0x69, 0x76, 0x65, 0x00, 0x2f,
    0x4c, 0x69, 0x6e, 0x6b, 0x49, 0x6e, 0x66, 0x6f, 0x00, 0x06, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00,
    0x00, 0x00, 0xb7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x13,
    0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xdc, 0x51, 0x33, 0x01,
  };
  T_Ok(str8_match(info_data, str8_array_fixed(expected_info_data), 0));

  pdb_release(pdb);
}

TEST(validate_gsi)
{
  String8 raw_symbols[] = {
    cv_make_symbol(arena, CV_SymKind_CONSTANT, cv_make_const(arena, (CV_SymConstant){ .itype = 0 }, 263, str8_lit("CV_SymKind_BLOCK16"))),
    cv_make_symbol(arena, CV_SymKind_GDATA32, cv_make_data32(arena, (CV_SymData32)  { .itype = 0, .off = 0x25440, .sec = 2 }, str8_lit("__newclmap"))),
    cv_make_symbol(arena, CV_SymKind_GDATA32, cv_make_data32(arena, (CV_SymData32)  { .itype = 0, .off = 123,     .sec = 1 }, str8_lit("coffeebabe"))),
    cv_make_symbol(arena, CV_SymKind_GDATA32, cv_make_data32(arena, (CV_SymData32)  { .itype = 0, .off = 123,     .sec = 1 }, str8_lit("deadbeef"))),
  };

  CV_Symbol symbols[ArrayCount(raw_symbols)] = {0};
  for EachElement(i, raw_symbols) { symbols[i] = cv_symbol_from_ptr(raw_symbols[i].str); }

  CV_DebugS debug_s = {0};
  for EachElement(i, symbols) {
    U64 size = cv_size_from_symbol(&symbols[i], CV_SymbolAlign);
    String8 payload = cv_c13_stream_alloc_subsection(arena, &debug_s, CV_C13SubSectionKind_Symbols, size);
    cv_write_symbol(payload.str, 0, payload.size, &symbols[i], CV_SymbolAlign);
  }
  String8List raw_debug_s_list = cv_c13_stream_data(arena, &debug_s, 1);
  String8     raw_debug_s      = str8_list_join(arena, &raw_debug_s_list, 0);

  T_Ok(t_write_def_obj("debug.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_s", ".debug$S", raw_debug_s, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  }));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /debug:full /out:a.exe entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  String8        raw_pdb     = t_read_file(arena, str8_lit("a.pdb"));
  MSF_Parsed    *msf         = msf_parsed_from_data(arena, raw_pdb);
  String8        dbi_data    = msf_data_from_stream(msf, PDB_FixedStream_Dbi);
  PDB_DbiParsed *dbi         = pdb_dbi_from_data(arena, dbi_data);
  String8        gsi_data    = msf_data_from_stream(msf, dbi->gsi_sn);
  PDB_GsiParsed *gsi         = pdb_gsi_from_data(arena, gsi_data);
  String8        symbol_data = msf_data_from_stream(msf, dbi->sym_sn);

  for EachElement(i, symbols) {
    CV_Symbol symbol = symbols[i];

    String8 string     = cv_name_from_symbol(symbols[i].kind, symbols[i].data);
    U64     symbol_off = pdb_gsi_symbol_from_string(gsi, symbol_data, string);
    T_Ok(symbol_off < symbol_data.size);

    CV_Symbol test_symbol = {0};
    U64 test_symbol_size = cv_read_symbol(str8_skip(symbol_data, symbol_off), 0, 1, &test_symbol);
    T_Ok(test_symbol_size > 0);

    String8 test_symbol_name = cv_name_from_symbol(test_symbol.kind, test_symbol.data);
    T_Ok(str8_match(test_symbol_name, string, 0));
  }
}

TEST(validate_gsi_procs_and_typedefs)
{
  String8 raw_symbols[] = {
    cv_make_symbol(arena, CV_SymKind_OBJNAME, cv_make_obj_name(arena, str8_lit("debug.obj"), 0x123)),
    cv_make_symbol(arena, CV_SymKind_GPROC32_ID, cv_make_proc32(arena, (CV_SymProc32){0}, str8_lit("global_proc"))),
    cv_make_symbol(arena, CV_SymKind_PROC_ID_END, cv_make_end(arena)),

    cv_make_symbol(arena, CV_SymKind_UDT, cv_make_udt(arena, (CV_SymUDT){0}, str8_lit("global_typedef"))),

    cv_make_symbol(arena, CV_SymKind_OBJNAME, cv_make_obj_name(arena, str8_lit("debug.obj"), 0x123)),
    cv_make_symbol(arena, CV_SymKind_LPROC32_ID, cv_make_proc32(arena, (CV_SymProc32){0}, str8_lit("local_proc"))),
    cv_make_symbol(arena, CV_SymKind_UDT, cv_make_udt(arena, (CV_SymUDT){0}, str8_lit("local_typedef"))),
    cv_make_symbol(arena, CV_SymKind_PROC_ID_END, cv_make_end(arena)),
  };

  CV_Symbol symbols[ArrayCount(raw_symbols)] = {0};
  for EachElement(i, raw_symbols) { symbols[i] = cv_symbol_from_ptr(raw_symbols[i].str); }

  CV_DebugS debug_s = {0};
  for EachElement(i, symbols) {
    U64 size = cv_size_from_symbol(&symbols[i], CV_SymbolAlign);
    String8 payload = cv_c13_stream_alloc_subsection(arena, &debug_s, CV_C13SubSectionKind_Symbols, size);
    cv_write_symbol(payload.str, 0, payload.size, &symbols[i], CV_SymbolAlign);
  }
  String8List raw_debug_s_list = cv_c13_stream_data(arena, &debug_s, 1);
  String8     raw_debug_s      = str8_list_join(arena, &raw_debug_s_list, 0);

  T_Ok(t_write_def_obj("debug.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_s", ".debug$S", raw_debug_s, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  }));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /debug:full /out:a.exe entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  String8        raw_pdb     = t_read_file(arena, str8_lit("a.pdb"));
  MSF_Parsed    *msf         = msf_parsed_from_data(arena, raw_pdb);
  String8        dbi_data    = msf_data_from_stream(msf, PDB_FixedStream_Dbi);
  PDB_DbiParsed *dbi         = pdb_dbi_from_data(arena, dbi_data);
  String8        gsi_data    = msf_data_from_stream(msf, dbi->gsi_sn);
  PDB_GsiParsed *gsi         = pdb_gsi_from_data(arena, gsi_data);
  String8        symbol_data = msf_data_from_stream(msf, dbi->sym_sn);

  struct {
    char *name;
    B32   is_global;
    U64   offset;
    U64   imod;
  } procs[] = {
    { "global_proc", 1, 0x18, 2, },
    { "local_proc",  0, 0x64, 2, },
  };
  for EachElement(i, procs) {
    U64 symbol_off = pdb_gsi_symbol_from_string(gsi, symbol_data, str8_cstring(procs[i].name));
    T_Ok(symbol_off < symbol_data.size);

    CV_Symbol test_symbol      = {0};
    U64       test_symbol_size = cv_read_symbol(str8_skip(symbol_data, symbol_off), 0, 1, &test_symbol);
    String8   test_symbol_name = cv_name_from_symbol(test_symbol.kind, test_symbol.data);
    T_Ok(test_symbol_size > 0);
    T_Ok(str8_match(str8_cstring(procs[i].name), test_symbol_name, 0));
    T_Ok(test_symbol.kind == (procs[i].is_global ? CV_SymKind_PROCREF : CV_SymKind_LPROCREF));

    CV_SymRef2 *proc_ref = str8_deserial_get_raw_ptr(test_symbol.data, 0, sizeof(*proc_ref));
    T_Ok(proc_ref->suc_name == 0);
    T_Ok(proc_ref->sym_off == procs[i].offset);
    T_Ok(proc_ref->imod == procs[i].imod);
  }

  struct {
    char *name;
    B32   is_global;
  } typedefs[] = {
    { "global_typedef", 1 },
    { "local_typedef",  0 },
  };
  for EachElement(i, typedefs) {
    U64 symbol_off = pdb_gsi_symbol_from_string(gsi, symbol_data, str8_cstring(typedefs[i].name));
    if (typedefs[i].is_global) {
      T_Ok(symbol_off < symbol_data.size);
      CV_Symbol test_symbol      = {0};
      U64       test_symbol_size = cv_read_symbol(str8_skip(symbol_data, symbol_off), 0, 1, &test_symbol);
      String8   test_symbol_name = cv_name_from_symbol(test_symbol.kind, test_symbol.data);
      T_Ok(test_symbol_size > 0);
      T_Ok(str8_match(str8_cstring(typedefs[i].name), test_symbol_name, 0));
      T_Ok(test_symbol.kind == CV_SymKind_UDT);
    } else {
      T_Ok(symbol_off >= symbol_data.size);
    }
  }
}

TEST(validate_psi)
{
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit("FOOBAR"), .flags = "rx:code" },
      { "data", ".data", str8_lit("QWE"), .flags = "rw:data" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("global_func", "text", 1),
      T_COFF_DefSymbol_Extern("global_var", "data", 1),
      T_COFF_DefSymbol_Static("static_var", "data", 1),
      {0}
    }
  }));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full entry.obj test.obj");
  T_Ok(g_last_exit_code == 0);

  String8        raw_pdb      = t_read_file(arena, str8_lit("a.pdb"));
  MSF_Parsed    *msf          = msf_parsed_from_data(arena, raw_pdb);
  String8        dbi_data     = msf_data_from_stream(msf, PDB_FixedStream_Dbi);
  PDB_DbiParsed *dbi          = pdb_dbi_from_data(arena, dbi_data);
  String8        psi_data     = msf_data_from_stream(msf, dbi->psi_sn);
  String8        psi_gsi_data = str8_range(psi_data.str + sizeof(PDB_PsiHeader), psi_data.str+psi_data.size);
  PDB_GsiParsed *psi          = pdb_gsi_from_data(arena, psi_gsi_data);
  String8        symbol_data  = msf_data_from_stream(msf, dbi->sym_sn);

  struct {
    char *name;
    B32 is_global;
    CV_Pub32Flags flags;
  }  pubs[] = {
    { "global_func", 1, CV_Pub32Flag_Function },
    { "global_var", 1, 0 },
    { "static_var", 0, 0 },
  };
  for EachElement(i, pubs) {
    U64 symbol_off = pdb_gsi_symbol_from_string(psi, symbol_data, str8_cstring(pubs[i].name));
    if (pubs[i].is_global) {
      T_Ok(symbol_off < symbol_data.size);
      CV_Symbol test_symbol      = {0};
      U64       test_symbol_size = cv_read_symbol(str8_skip(symbol_data, symbol_off), 0, 1, &test_symbol);
      String8   test_symbol_name = cv_name_from_symbol(test_symbol.kind, test_symbol.data);
      T_Ok(test_symbol_size > 0);
      T_Ok(str8_match(str8_cstring(pubs[i].name), test_symbol_name, 0));
      T_Ok(test_symbol.kind == CV_SymKind_PUB32);
      CV_SymPub32 *pub32 = str8_deserial_get_raw_ptr(test_symbol.data, 0, sizeof(*pub32));
      T_Ok(pub32->sec > 0);
      T_Ok(pubs[i].flags == pub32->flags);
    } else {
      T_Ok(symbol_off >= symbol_data.size);
    }
  }

  U64 pub32_count = 0;
  for EachElement(i, psi->buckets) {
    PDB_GsiBucket bucket = psi->buckets[i];
    for EachIndex(k, bucket.count) {
      CV_Symbol test_symbol      = {0};
      U64       test_symbol_size = cv_read_symbol(str8_skip(symbol_data, bucket.offs[k]), 0, 1, &test_symbol);
      T_Ok(test_symbol_size >= sizeof(CV_SymPub32));
      T_Ok(test_symbol.kind == CV_SymKind_PUB32);
      pub32_count += 1;
    }
  }
  T_Ok(pub32_count > 0);
}

TEST(psi_addr_map_radix_sort)
{
  String8 names[] = {
    str8_lit("alpha"),
    str8_lit("bravo"),
    str8_lit("charlie"),
    str8_lit("delta"),
  };
  U64 address_count = (1 << 15) + 1;
  U64 record_count  = address_count * ArrayCount(names);

  PDB_GsiSortRecord *records  = push_array_no_zero(arena, PDB_GsiSortRecord, record_count);
  PDB_GsiSortRecord *expected = push_array_no_zero(arena, PDB_GsiSortRecord, record_count);
  for EachIndex(i, record_count) {
    U64 address_idx = address_count - 1 - i / ArrayCount(names);
    records[i].isect_off.isect = 1 + address_idx % 257;
    records[i].isect_off.off   = address_idx / 257;
    records[i].name            = names[ArrayCount(names) - 1 - i % ArrayCount(names)];
    records[i].offset          = i * sizeof(U32);
  }
  MemoryCopyTyped(expected, records, record_count);
  radsort(expected, record_count, psi_addr_map_compar_is_before);

  TP_Context *tp = tp_alloc(arena, 1, 1, str8_lit("psi addr map sort test"));
  U32 *addr_map = psi_addr_map_from_gsi_records(tp, arena, records, record_count);

  for EachIndex(i, record_count) {
    T_Ok(addr_map[i] == expected[i].offset);
  }
  tp_release(tp);
}

TEST(u64_array_radix_sort_parallel)
{
  TP_Context *tp = tp_alloc(arena, 1, 1, str8_zero());

  U64 small_values[] = { max_U64, 0, 7, 1, 7, 0x100000000ull, 2 };
  u64_array_sort_radix_parallel(tp,  ArrayCount(small_values), small_values);
  for (U64 i = 1; i < ArrayCount(small_values); i += 1) {
    T_Ok(small_values[i-1] <= small_values[i]);
  }

  U64  count      = 200003;
  U64 *values     = push_array_no_zero(arena, U64, count);
  U64  state      = 0x9e3779b97f4a7c15ull;
  U64  sum_before = 0;
  U64  xor_before = 0;
  for EachIndex(i, count) {
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    values[i] = state * 0x2545f4914f6cdd1dull;
    if ((i % 97) == 0) { values[i] = 0; }
    if ((i % 193) == 0) { values[i] = max_U64; }
    if ((i % 389) == 0) { values[i] = 0x100000001ull; }
    sum_before += values[i];
    xor_before ^= values[i];
  }

  u64_array_sort_radix_parallel(tp, count, values);
  U64 sum_after = 0;
  U64 xor_after = 0;
  B32 is_sorted = 1;
  for EachIndex(i, count) {
    if (i > 0 && values[i-1] > values[i]) { is_sorted = 0; }
    sum_after += values[i];
    xor_after ^= values[i];
  }
  T_Ok(is_sorted);
  T_Ok(sum_before == sum_after);
  T_Ok(xor_before == xor_after);
  tp_release(tp);
}

TEST(pdbstripped)
{
  String8 debug_obj;
  {
    String8 raw_symbols[] = {
      cv_make_symbol(arena, CV_SymKind_OBJNAME, cv_make_obj_name(arena, str8_lit("debug.obj"), 0x123)),
      cv_make_symbol(arena, CV_SymKind_GPROC32_ID, cv_make_proc32(arena, (CV_SymProc32){0}, str8_lit("global_proc"))),
      cv_make_symbol(arena, CV_SymKind_PROC_ID_END, cv_make_end(arena)),

      cv_make_symbol(arena, CV_SymKind_UDT, cv_make_udt(arena, (CV_SymUDT){0}, str8_lit("global_typedef"))),

      cv_make_symbol(arena, CV_SymKind_LPROC32_ID, cv_make_proc32(arena, (CV_SymProc32){0}, str8_lit("local_proc"))),
      cv_make_symbol(arena, CV_SymKind_UDT, cv_make_udt(arena, (CV_SymUDT){0}, str8_lit("local_typedef"))),
      cv_make_symbol(arena, CV_SymKind_PROC_ID_END, cv_make_end(arena)),
    };

    CV_Symbol symbols[ArrayCount(raw_symbols)] = {0};
    for EachElement(i, raw_symbols) { symbols[i] = cv_symbol_from_ptr(raw_symbols[i].str); }

    CV_DebugS debug_s = {0};
    for EachElement(i, symbols) {
      U64 size = cv_size_from_symbol(&symbols[i], CV_SymbolAlign);
      String8 payload = cv_c13_stream_alloc_subsection(arena, &debug_s, CV_C13SubSectionKind_Symbols, size);
      cv_write_symbol(payload.str, 0, payload.size, &symbols[i], CV_SymbolAlign);
    }
    String8List raw_debug_s_list = cv_c13_stream_data(arena, &debug_s, 1);
    String8     raw_debug_s      = str8_list_join(arena, &raw_debug_s_list, 0);

    debug_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "debug_s", ".debug$S", raw_debug_s, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });
  }

  String8 pub_obj;
  {
    pub_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "text", ".text", str8_lit("FOOBAR"), .flags = "rx:code" },
        { "data", ".data", str8_lit("QWE"), .flags = "rw:data" },
        {0}
      },
      .symbols = (T_COFF_DefSymbol[]){
        T_COFF_DefSymbol_ExternFunc("global_func", "text", 1),
        T_COFF_DefSymbol_Extern("global_var", "data", 1),
        T_COFF_DefSymbol_Static("static_var", "data", 1),
        {0}
      }
    });
  }

  T_Ok(t_write_file(str8_lit("debug.obj"), debug_obj));
  T_Ok(t_write_file(str8_lit("pub.obj"), pub_obj));
  T_Ok(t_write_entry_obj());
  t_invoke_linkerf("/subsystem:console /entry:entry /debug:full /out:a.exe /pdbstripped:a.stripped.pdb entry.obj pub.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  String8        raw_pdb     = t_read_file(arena, str8_lit("a.stripped.pdb"));
  MSF_Parsed    *msf         = msf_parsed_from_data(arena, raw_pdb);
  String8        dbi_data    = msf_data_from_stream(msf, PDB_FixedStream_Dbi);
  PDB_DbiParsed *dbi         = pdb_dbi_from_data(arena, dbi_data);

  String8 mods_data = pdb_data_from_dbi_range(dbi, PDB_DbiRange_ModuleInfo);
  PDB_CompUnitArray *mods = pdb_comp_unit_array_from_data(arena, mods_data);
  T_Ok(mods->count > 0);

  // modules must contain only stubs for static procs
  for EachIndex(i, mods->count) {
    PDB_CompUnit *mod = mods->units[i];
    U64 sym_data_size = mod->range_off[PDB_DbiCompUnitRange_Symbols + 1] - mod->range_off[PDB_DbiCompUnitRange_Symbols];
    U64 c11_data_size = mod->range_off[PDB_DbiCompUnitRange_C11 + 1] - mod->range_off[PDB_DbiCompUnitRange_C11];
    U64 c13_data_size = mod->range_off[PDB_DbiCompUnitRange_C13 + 1] - mod->range_off[PDB_DbiCompUnitRange_C13];
    T_Ok(c11_data_size == 0);
    T_Ok(c13_data_size == 0);
    if (str8_match(str8_skip_last_slash(mod->obj_name), str8_lit("debug.obj"), 0)) {
      T_Ok(sym_data_size > 0);
    } else {
      T_Ok(sym_data_size == 0);
    }

    String8 mod_data = msf_data_from_stream(msf, mod->sn);
    String8 sym_data = str8_substr(mod_data, r1u64(mod->range_off[PDB_DbiCompUnitRange_Symbols], mod->range_off[PDB_DbiCompUnitRange_Symbols + 1]));
    for (U64 cursor = 0; cursor < sym_data_size; ) {
      CV_Symbol symbol = {0};
      U64 read_size = cv_read_symbol(sym_data, cursor, PDB_SYMBOL_ALIGN, &symbol);
      T_Ok(read_size > 0);
      cursor += read_size;
      T_Ok(symbol.kind == CV_SymKind_LPROC32 || symbol.kind == CV_SymKind_END);
    }
  }

  // global symbol stream must have public and references to the static stubs
  String8 symbol_data = msf_data_from_stream(msf, dbi->sym_sn);
  for (U64 cursor = 0; cursor < symbol_data.size; ) {
    CV_Symbol symbol = {0};
    U64 read_size = cv_read_symbol(symbol_data, cursor, PDB_SYMBOL_ALIGN, &symbol);
    T_Ok(read_size > 0);
    cursor += read_size;
    T_Ok(symbol.kind == CV_SymKind_PUB32 ||
         symbol.kind == CV_SymKind_LPROCREF);
  }

  // types must be stripped
  String8 tpi = msf_data_from_stream(msf, PDB_FixedStream_Tpi);
  T_Ok(tpi.size == sizeof(PDB_TpiHeader));
  String8 ipi = msf_data_from_stream(msf, PDB_FixedStream_Ipi);
  T_Ok(ipi.size == sizeof(PDB_TpiHeader));
}

TEST(ghash_check_corrupt)
{
  String8List t = {0}; str8_serial_begin(arena, &t);
    str8_serial_push_u32(arena, &t, CV_Signature_C13);
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
  String8 debug_t = str8_serial_end(arena, &t);

  String8List h = {0}; str8_serial_begin(arena, &h);
  String8 debug_h = str8_serial_end(arena, &h);

  String8 debug_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("debug.obj"), debug_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  B32 is_warning_found = 0;
  String8 debug_obj_path = t_make_file_path(arena, str8_lit("debug.obj"));
  String8 expected_line = str8f(arena, "Warning(*): *: .debug$H section is too small to contain the header");
  for (String8 i = g_errors; i.size > 0 && !is_warning_found; ) {
    String8 line = t_chop_line(&i);
    is_warning_found = str8_match_wildcard(line, expected_line, StringMatchFlag_CaseInsensitive);
  }
  T_Ok(is_warning_found);
}

TEST(ghash_check_magic)
{
  String8List t = {0}; str8_serial_begin(arena, &t);
    str8_serial_push_u32(arena, &t, CV_Signature_C13);
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
  String8 debug_t = str8_serial_end(arena, &t);

#if 0
  U64 *hashes = push_array(arena, U64, t.node_count);
  U64 i = 0;
  for EachNode(n, String8Node, t.first->next) {
    blake3(&hashes[i], sizeof(hashes[i]), n->string.str, n->string.size);
    i += 1;
  }
#endif
  String8List h = {0}; str8_serial_begin(arena, &h);
    str8_serial_push_struct(arena, &h, (&(LLVM_GHash){ .magic = 123, .hash_alg = LLVM_GHashAlg_BLAKE3, .version = LLVM_GHash_CurrentVersion }));
    str8_serial_push_u64(arena, &h, 0x6ebacae08af4fda5ull);
    str8_serial_push_u64(arena, &h, 0xc385876694f9769aull);
    str8_serial_push_u64(arena, &h, 0x7ea8a529a89b2288ull);
  String8 debug_h = str8_serial_end(arena, &h);

  String8 debug_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("debug.obj"), debug_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  B32 is_warning_found = 0;
  String8 debug_obj_path = t_make_file_path(arena, str8_lit("debug.obj"));
  String8 expected_line = str8f(arena, "Warning(*): *: .debug$H contains invalid magic: got 0x7b, expected 0x%x", LLVM_GHash_Magic);
  for (String8 i = g_errors; i.size > 0 && !is_warning_found; ) {
    String8 line = t_chop_line(&i);
    is_warning_found = str8_match_wildcard(line, expected_line, StringMatchFlag_CaseInsensitive);
  }
  T_Ok(is_warning_found);
}

TEST(ghash_check_version)
{
  String8List t = {0}; str8_serial_begin(arena, &t);
    str8_serial_push_u32(arena, &t, CV_Signature_C13);
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
  String8 debug_t = str8_serial_end(arena, &t);

#if 0
  U64 *hashes = push_array(arena, U64, t.node_count);
  U64 i = 0;
  for EachNode(n, String8Node, t.first->next) {
    blake3(&hashes[i], sizeof(hashes[i]), n->string.str, n->string.size);
    i += 1;
  }
#endif
  String8List h = {0}; str8_serial_begin(arena, &h);
    str8_serial_push_struct(arena, &h, (&(LLVM_GHash){ .magic = LLVM_GHash_Magic, .hash_alg = LLVM_GHashAlg_BLAKE3, .version = 0xbeef }));
    str8_serial_push_u64(arena, &h, 0x6ebacae08af4fda5ull);
    str8_serial_push_u64(arena, &h, 0xc385876694f9769aull);
    str8_serial_push_u64(arena, &h, 0x7ea8a529a89b2288ull);
  String8 debug_h = str8_serial_end(arena, &h);

  String8 debug_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("debug.obj"), debug_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  B32 is_warning_found = 0;
  String8 debug_obj_path = t_make_file_path(arena, str8_lit("debug.obj"));
  String8 expected_line = str8f(arena, "Warning(*): *: mismatched .debug$H version: got %u, expected %u", 0xbeef, LLVM_GHash_CurrentVersion);
  for (String8 i = g_errors; i.size > 0 && !is_warning_found; ) {
    String8 line = t_chop_line(&i);
    is_warning_found = str8_match_wildcard(line, expected_line, StringMatchFlag_CaseInsensitive);
  }
  T_Ok(is_warning_found);
}

TEST(ghash_check_hash_alg)
{
  String8List t = {0}; str8_serial_begin(arena, &t);
    str8_serial_push_u32(arena, &t, CV_Signature_C13);
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
  String8 debug_t = str8_serial_end(arena, &t);

  String8List h = {0}; str8_serial_begin(arena, &h);
    str8_serial_push_struct(arena, &h, (&(LLVM_GHash){ .magic = LLVM_GHash_Magic, .hash_alg = LLVM_GHashAlg_SHA1_8, .version = LLVM_GHash_CurrentVersion }));
    str8_serial_push_u64(arena, &h, 0x6ebacae08af4fda5ull);
    str8_serial_push_u64(arena, &h, 0xc385876694f9769aull);
    str8_serial_push_u64(arena, &h, 0x7ea8a529a89b2288ull);
  String8 debug_h = str8_serial_end(arena, &h);

  String8 debug_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("debug.obj"), debug_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  B32     is_warning_found = 0;
  String8 debug_obj_path   = t_make_file_path(arena, str8_lit("debug.obj"));
  String8 expected_line    = str8f(arena, "Warning(*): *: mismatched .debug$H hash algorithm: got SHA1_8, expected *");
  for (String8 i = g_errors; i.size > 0 && !is_warning_found; ) {
    String8 line = t_chop_line(&i);
    is_warning_found = str8_match_wildcard(line, expected_line, StringMatchFlag_CaseInsensitive);
  }
  T_Ok(is_warning_found);
}

TEST(ghash_match_debug_t)
{
  String8List t = {0}; str8_serial_begin(arena, &t);
    str8_serial_push_u32(arena, &t, CV_Signature_C13);
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    //str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
  String8 debug_t = str8_serial_end(arena, &t);

  String8List h = {0}; str8_serial_begin(arena, &h);
    str8_serial_push_struct(arena, &h, (&(LLVM_GHash){ .magic = LLVM_GHash_Magic, .hash_alg = LLVM_GHashAlg_BLAKE3, .version = LLVM_GHash_CurrentVersion }));
    str8_serial_push_u64(arena, &h, 0x6ebacae08af4fda5ull);
    str8_serial_push_u64(arena, &h, 0xc385876694f9769aull);
    str8_serial_push_u64(arena, &h, 0x7ea8a529a89b2288ull);
  String8 debug_h = str8_serial_end(arena, &h);

  String8 debug_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("debug.obj"), debug_obj));
  T_Ok(t_write_entry_obj());

  String8 output = {0};
  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash entry.obj debug.obj");
  T_Ok(g_last_exit_code == 0);

  B32     is_warning_found = 0;
  String8 debug_obj_path   = t_make_file_path(arena, str8_lit("debug.obj"));
  String8 expected_line    = str8f(arena, "Warning(*): *: mismatched .debug$H hash count and type count: got 3 hashes for 2 types");
  for (String8 i = g_errors; i.size > 0 && !is_warning_found; ) {
    String8 line = t_chop_line(&i);
    is_warning_found = str8_match_wildcard(line, expected_line, StringMatchFlag_CaseInsensitive);
  }
  T_Ok(is_warning_found);
}

TEST(ghash_basic)
{
  String8 a_obj;
  {
    String8List t = {0}; str8_serial_begin(arena, &t);
      str8_serial_push_u32(arena, &t, CV_Signature_C13);
      str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
      str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
      str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    String8 debug_t = str8_serial_end(arena, &t);

    String8List h = {0}; str8_serial_begin(arena, &h);
      str8_serial_push_struct(arena, &h, (&(LLVM_GHash){ .magic = LLVM_GHash_Magic, .hash_alg = LLVM_GHashAlg_BLAKE3, .version = LLVM_GHash_CurrentVersion }));
      str8_serial_push_u64(arena, &h, 1);
      str8_serial_push_u64(arena, &h, 2);
      str8_serial_push_u64(arena, &h, 3);
    String8 debug_h = str8_serial_end(arena, &h);

    a_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
        { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });
  }

  String8 b_obj;
  {
    String8List t = {0}; str8_serial_begin(arena, &t);
      str8_serial_push_u32(arena, &t, CV_Signature_C13);
      str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_STRUCTURE, str8_struct(&(CV_LeafStruct){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
      str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_UNION, str8_struct(&(CV_LeafUnion){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
      str8_serial_push_string(arena, &t, cv_make_leaf(arena, CV_LeafKind_ENUM, str8_struct(&(CV_LeafEnum){ .props = CV_TypeProp_FwdRef }), CV_LeafAlign));
    String8 debug_t = str8_serial_end(arena, &t);

    String8List h = {0}; str8_serial_begin(arena, &h);
      str8_serial_push_struct(arena, &h, (&(LLVM_GHash){ .magic = LLVM_GHash_Magic, .hash_alg = LLVM_GHashAlg_BLAKE3, .version = LLVM_GHash_CurrentVersion }));
      str8_serial_push_u64(arena, &h, 4);
      str8_serial_push_u64(arena, &h, 5);
      str8_serial_push_u64(arena, &h, 6);
    String8 debug_h = str8_serial_end(arena, &h);

    b_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),
      .sections = (T_COFF_DefSection[]){
        { "debug_t", ".debug$T", debug_t, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
        { "debug_h", ".debug$H", debug_h, .flags = "r:data", .raw_flags = COFF_SectionFlag_MemDiscardable },
        {0}
      }
    });
  }

  T_Ok(t_write_file(str8_lit("a.obj"), a_obj));
  T_Ok(t_write_file(str8_lit("b.obj"), b_obj));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:ghash entry.obj a.obj b.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8        raw_pdb    = t_read_file(arena, str8_lit("a.pdb"));
    MSF_Parsed    *msf_parsed = msf_parsed_from_data(arena, raw_pdb);
    String8        raw_tpi    = msf_data_from_stream(msf_parsed, PDB_FixedStream_Tpi);
    PDB_TpiParsed *tpi        = pdb_tpi_from_data(arena, raw_tpi);
    U64 leaf_count = tpi->itype_opl - tpi->itype_first;
    T_Ok(leaf_count == 6);
  }

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /debug:full entry.obj a.obj b.obj");
  T_Ok(g_last_exit_code == 0);

  {
    String8        raw_pdb    = t_read_file(arena, str8_lit("a.pdb"));
    MSF_Parsed    *msf_parsed = msf_parsed_from_data(arena, raw_pdb);
    String8        raw_tpi    = msf_data_from_stream(msf_parsed, PDB_FixedStream_Tpi);
    PDB_TpiParsed *tpi        = pdb_tpi_from_data(arena, raw_tpi);
    U64 leaf_count = tpi->itype_opl - tpi->itype_first;
    T_Ok(leaf_count == 3);
  }
}

// Empty translation units can carry C13 file information without any symbol
// records. The module then starts with a FileChksms header, not a CV signature
// followed by a symbol stream.
TEST(pdb_c13_without_symbols)
{
  CV_DebugS debug_s = {0};
  CV_C13Checksum checksum = { .name_off = 1, .kind = CV_C13ChecksumKind_Null };
  U64 checksum_size = AlignPow2(sizeof(checksum), CV_C13SubSectionAlign);
  String8 checksums = cv_c13_stream_alloc_subsection(arena, &debug_s, CV_C13SubSectionKind_FileChksms, checksum_size);
  MemoryCopy(checksums.str, &checksum, sizeof(checksum));

  String8 file_names = str8_lit("\0checksums_only.c\0");
  String8 strings = cv_c13_stream_alloc_subsection(arena, &debug_s, CV_C13SubSectionKind_StringTable, file_names.size);
  MemoryCopyStr8(strings.str, file_names);

  String8List debug_data = cv_c13_stream_data(arena, &debug_s, 1);
  T_Ok(t_write_def_obj("checksums_only.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "debug_s", ".debug$S", str8_list_join(arena, &debug_data, 0), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_MemDiscardable },
      {0}
    },
  }));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /nodefaultlib /debug:full /out:a.exe entry.obj checksums_only.obj");
  T_Ok(g_last_exit_code == 0);

  String8 raw_pdb = t_read_file(arena, str8_lit("a.pdb"));
  MSF_Parsed *msf = msf_parsed_from_data(arena, raw_pdb);
  PDB_DbiParsed *dbi = pdb_dbi_from_data(arena, msf_data_from_stream(msf, PDB_FixedStream_Dbi));
  PDB_CompUnitArray *modules = pdb_comp_unit_array_from_data(arena, pdb_data_from_dbi_range(dbi, PDB_DbiRange_ModuleInfo));
  B32 found = 0;
  for EachIndex(i, modules->count) {
    PDB_CompUnit *mod = modules->units[i];
    if (str8_match(str8_skip_last_slash(mod->obj_name), str8_lit("checksums_only.obj"), 0)) {
      found = 1;
      T_Ok(mod->range_off[PDB_DbiCompUnitRange_Symbols] == mod->range_off[PDB_DbiCompUnitRange_Symbols + 1]);
      T_Ok(mod->range_off[PDB_DbiCompUnitRange_C13] == 0);
      String8 module = msf_data_from_stream(msf, mod->sn);
      T_Ok(module.size >= sizeof(CV_C13SubSectionHeader) + checksum_size);
      CV_C13SubSectionHeader header;
      MemoryCopy(&header, module.str, sizeof(header));
      T_Ok(header.kind == CV_C13SubSectionKind_FileChksms);
      T_Ok(header.size == checksum_size);
    }
  }
  T_Ok(found);
}

TEST(patch_cv_symbol_tree)
{
  String8List raw_symbols = {0};
  str8_list_push(arena, &raw_symbols, cv_make_symbol(arena, CV_SymKind_OBJNAME,        cv_make_obj_name(arena, str8_lit("foo.obj"), 123)));
  str8_list_push(arena, &raw_symbols, cv_make_symbol(arena, CV_SymKind_GPROC32,        cv_make_proc32(arena, (CV_SymProc32){0}, str8_lit("Proc"))));
  str8_list_push(arena, &raw_symbols, cv_make_symbol(arena, CV_SymKind_INLINESITE,     cv_make_inline_site(arena, (CV_SymInlineSite){0}, str8_zero())));
  str8_list_push(arena, &raw_symbols, cv_make_symbol(arena, CV_SymKind_INLINESITE_END, cv_make_inline_site_end(arena)));
  str8_list_push(arena, &raw_symbols, cv_make_symbol(arena, CV_SymKind_END,            cv_make_end(arena)));

  String8 symbol_data = str8_list_join(arena, &raw_symbols, 0);
  U64 tree_size = 0;
  T_Ok(cv_patch_symbol_tree_offsets(symbol_data, sizeof(CV_Signature), 4, &tree_size));
  T_Ok(tree_size == 84);

  {
    String8Node buf     = { .string = symbol_data };
    U64         buf_pos = 0;

    CV_SymbolHeader obj_header;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(obj_header), &obj_header) == sizeof(obj_header));
    T_Ok(obj_header.kind == CV_SymKind_OBJNAME);
    T_Ok(str8_buffer_skip(&buf, &buf_pos, obj_header.size - sizeof(CV_SymKind)));

    CV_SymbolHeader proc_header;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(proc_header), &proc_header) == sizeof(proc_header));
    T_Ok(proc_header.kind == CV_SymKind_GPROC32);

    CV_SymProc32 proc;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(proc), &proc) == sizeof(proc));
    T_Ok(proc.end == 0x54);
    T_Ok(str8_buffer_skip(&buf, &buf_pos, proc_header.size - sizeof(CV_SymKind) - sizeof(proc)));

    CV_SymbolHeader inline_site_header;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(inline_site_header), &inline_site_header) == sizeof(inline_site_header));
    T_Ok(inline_site_header.kind == CV_SymKind_INLINESITE);

    CV_SymInlineSite inline_site;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(inline_site), &inline_site));
    T_Ok(inline_site.parent == 0x14);
    T_Ok(inline_site.end == 0x50);
    T_Ok(str8_buffer_skip(&buf, &buf_pos, inline_site_header.size - sizeof(CV_SymKind) - sizeof(inline_site)));

    CV_SymbolHeader inline_end_header;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(inline_end_header), &inline_end_header) == sizeof(inline_end_header));
    T_Ok(inline_end_header.kind == CV_SymKind_INLINESITE_END);

    CV_SymbolHeader proc_end_header;
    T_Ok(str8_buffer_read(&buf, &buf_pos, sizeof(proc_end_header), &proc_end_header) == sizeof(proc_end_header));
    T_Ok(proc_end_header.kind == CV_SymKind_END);

    T_Ok(buf.string.size == 0);
    T_Ok(buf.string.str == 0);
    T_Ok(buf_pos == 0);
  }
}

TEST(whole_archive)
{
  T_Ok(t_write_entry_obj());
  T_Ok(t_write_def_lib("a.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("a.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "a", ".a", str8_lit("a"), .flags = "rw:data" },
            {0}
          }
        }
      },
      {0}
    }
  }));
  T_Ok(t_write_def_lib("b.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("b.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            { "b", ".b", str8_lit("b"), .flags = "rw:data" },
            {0}
          }
        }
      },
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:all_libs.exe entry.obj /wholearchive a.lib b.lib");
  T_Ok(g_last_exit_code == 0);
  {
    String8              exe           = t_read_file(arena, str8_lit("all_libs.exe"));
    PE_BinInfo           pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader  *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8              string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader  *a_sect        = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a"));
    COFF_SectionHeader  *b_sect        = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".b"));
    T_Ok(a_sect != 0);
    T_Ok(b_sect != 0);
  }

  t_invoke_linkerf("/subsystem:console /entry:entry /out:only_a.exe entry.obj /wholearchive:a.lib a.lib b.lib");
  T_Ok(g_last_exit_code == 0);
  {
    String8              exe           = t_read_file(arena, str8_lit("only_a.exe"));
    PE_BinInfo           pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader  *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8              string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader  *a_sect        = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a"));
    COFF_SectionHeader  *b_sect        = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".b"));
    T_Ok(a_sect != 0);
    T_Ok(b_sect == 0);
  }

  t_invoke_linkerf("/subsystem:console /entry:entry /out:only_b.exe /wholearchive:b.lib a.lib b.lib entry.obj");
  T_Ok(g_last_exit_code == 0);
  {
    String8              exe           = t_read_file(arena, str8_lit("only_b.exe"));
    PE_BinInfo           pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader  *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8              string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader  *a_sect        = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".a"));
    COFF_SectionHeader  *b_sect        = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".b"));
    T_Ok(a_sect == 0);
    T_Ok(b_sect != 0);
  }
}

#if 0
TEST(infer_asan_command_line_no)
{
  Linker linker = t_id_linker();
  if (linker != Linker_Null && linker != Linker_radlink) { return; }

  T_Ok(t_write_entry_obj());

  // Model LLVM's explicitly supplied runtime and an inferred MSVC runtime thunk
  // defining the same symbol. Use local stub libraries so no ASAN installation is needed.
  T_COFF_DefLib runtime = {
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .sections = (T_COFF_DefSection[]){
            { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code" },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Extern("asan_runtime", "text", 0),
            {0}
          }
        }
      },
      {0}
    }
  };
  T_Ok(t_write_def_lib("explicit_asan.lib", runtime));
  T_Ok(t_write_def_lib("clang_rt.asan_dynamic_runtime_thunk-x86_64.lib", runtime));
  T_Ok(t_write_def_lib("clang_rt.asan_dynamic-x86_64.lib", (T_COFF_DefLib){ .emit_second_member = 1 }));
  T_Ok(t_write_def_lib("msvcrt.lib", (T_COFF_DefLib){ .emit_second_member = 1 }));

  char *args = "/entry:entry /subsystem:console /out:asan.exe /include:asan_runtime entry.obj explicit_asan.lib msvcrt.lib";
  String8 illegal_directive = str8_lit("illegal directive \"INFERASANLIBS\"");
  String8 directives[] = { str8_lit("/INFERASANLIBS"), str8_lit("/INFERASANLIBS:YES") };
  for EachElement(i, directives) {
    T_Ok(t_write_file(str8_lit("msvc.obj"), t_make_obj_with_directive(arena, directives[i])));

    // Without a command-line override, the directive pulls in the duplicate thunk.
    t_invoke_linkerf("%s msvc.obj", args);
    T_Ok(g_last_exit_code == LNK_Error_MultiplyDefinedSymbol);
    T_Ok(str8_find_needle(g_errors, 0, illegal_directive, 0) == g_errors.size);

    // /NO must reject the directive and leave the explicit runtime as the sole provider.
    t_invoke_linkerf("%s /INFERASANLIBS:NO msvc.obj", args);
    T_Ok(g_last_exit_code == 0);
    T_Ok(str8_find_needle(g_errors, 0, illegal_directive, 0) < g_errors.size);
  }
}
#endif

#if OS_WINDOWS

internal B32
t_radlink_validate_asan_out(String8 obj_name)
{
  Temp scratch = scratch_begin(0,0);
  B32 is_ok = 0;

  t_invoke_linkerf("%S /debug:full", obj_name);
  if (g_last_exit_code != 0) { goto exit; }

  String8 exe_path = t_make_file_path(scratch.arena, str8f(scratch.arena, "%S.exe", str8_chop_last_dot(obj_name)));

  char *old_path_cstr = getenv("PATH");
  String8List env = {0};
  str8_list_pushf(scratch.arena, &env, "PATH=%S;%S", str8_chop_last_slash(t_cl_path()), str8_cstring(old_path_cstr));
  t_invoke_env(exe_path, str8_zero(), env, max_U64);

  String8 s = g_errors;

  String8 header = t_chop_line(&s);
  if ( ! str8_match(header, str8_lit("================================================================="), 0)) {
    goto exit;
  }

  String8 cause = t_chop_line(&s);
  if ( str8_find_needle(cause, 0, str8_lit("AddressSanitizer: heap-use-after-free on address"), 0) >= cause.size) {
    goto exit;
  }

  is_ok = 1;
  exit:;
  scratch_end(scratch);
  return is_ok;
}

TEST(infer_asan)
{
  char *program = 
    "#include <stdlib.h>\n"
    " int main(void) {\n"
    "int *foo = malloc(sizeof(*foo));\n"
    "free(foo);\n"
    "*foo = 1;\n"
    "}\n"
    ;

  // /MD
  {
    T_Ok(t_write_file(str8_lit("main.c"), str8_cstring(program)));
    t_invoke_cl("/MD /fsanitize=address /Z7 /c /Fo:main_md.obj main.c");
    T_Ok(g_last_exit_code == 0);
    T_Ok(t_radlink_validate_asan_out(str8_lit("main_md.obj")));
  }

  // /MDd
  {
    T_Ok(t_write_file(str8_lit("main.c"), str8_cstring(program)));
    t_invoke_cl("/MDd /fsanitize=address /Z7 /c /Fo:main_mdd.obj main.c");
    T_Ok(g_last_exit_code == 0);
    T_Ok(t_radlink_validate_asan_out(str8_lit("main_mdd.obj")));
  }

  // /MT
  {
    T_Ok(t_write_file(str8_lit("main.c"), str8_cstring(program)));
    t_invoke_cl("/MT /fsanitize=address /Z7 /c /Fo:main_mt.obj main.c");
    T_Ok(g_last_exit_code == 0);
    T_Ok(t_radlink_validate_asan_out(str8_lit("main_mt.obj")));
  }

  // /MTd
  {
    T_Ok(t_write_file(str8_lit("main.c"), str8_cstring(program)));
    t_invoke_cl("/MT /fsanitize=address /Z7 /c /Fo:main_mtd.obj main.c");
    T_Ok(g_last_exit_code == 0);
    T_Ok(t_radlink_validate_asan_out(str8_lit("main_mtd.obj")));
  }
}

#endif

#if OS_WINDOWS
TEST(determ_test)
{
  // compile the test target (torture)
  t_invoke_cl("/Brepro /fsanitize=address /c /Z7 /DBUILD_GIT_HASH=Stringify() /Fo:test.obj -I\"%S\" /Zc:preprocessor \"%S/torture/torture_main.c\"", t_src_path(), t_src_path());
  T_Ok(g_last_exit_code == 0);

  U64 run_count = 25;
  T_Ok(run_count > 1);
  String8 test_path = t_make_file_path(arena, str8_lit("test.obj"));
  String8 lib_path = str8_chop_last_slash(t_linker_path());

  // multi-threaded links
  ProcessList linkers = {0};
  for EachIndex(i, run_count) {
    // TODO: use an argument list: launch_cmd_line splits on spaces without parsing
    // quotes. Match the baseline link's working directory as well

    T_Ok(t_make_dir(str8f(arena, "%d", i)));

    ProcessLaunchParams params = {0};
    params.path        = str8f(arena, "%S/%d", g_wdir, i);
    params.inherit_env = 1;
    str8_list_push(arena, &params.cmd_line, t_linker_path());
    str8_list_push(arena, &params.cmd_line, test_path);
    str8_list_pushf(arena, &params.cmd_line, "/libpath:%S", lib_path);
    str8_list_pushf(arena, &params.cmd_line, "/debug:full");
    str8_list_pushf(arena, &params.cmd_line, "/brepro");
    str8_list_pushf(arena, &params.cmd_line, "/rad_log:-all");
    str8_list_pushf(arena, &params.cmd_line, "/rad_ignore:74");
    str8_list_pushf(arena, &params.cmd_line, "/pdbaltpath:main.pdb");
    str8_list_pushf(arena, &params.cmd_line, "/rad_imagealtpath:main.exe");
    str8_list_pushf(arena, &params.cmd_line, "/rad_cwdaltpath:%S", t_make_file_path(arena, s("")));
    str8_list_pushf(arena, &params.cmd_line, "/out:main.exe");

    // link base EXE and PDB with single other links must match against it
    if (i == 0) { str8_list_pushf(arena, &params.env, "RADLINK_WORKER_COUNT=1"); }

    Process process_handle = process_launch(&params);
    T_Ok(!process_match(process_zero(), process_handle));
    process_list_push(arena, &linkers, process_handle);
  }

  // wait for linkers
  for EachNode(n, ProcessNode, linkers.first) {
    U64 exit_code = 1;
    T_Ok(process_join(n->v, max_U64, &exit_code));
    T_Ok(exit_code == 0);
  }

  String8 main_exe_name = s("0/main.exe");
  String8 main_pdb_name = s("0/main.pdb");
  String8 main_exe_path = t_make_file_path(arena, main_exe_name);
  String8 main_pdb_path = t_make_file_path(arena, main_pdb_name);
  String8 main_exe      = data_from_file_path(arena, main_exe_path);
  String8 main_pdb      = data_from_file_path(arena, main_pdb_path);

  T_Ok(run_count > 1);
  for (U64 i = 1; i < run_count; ++i) {
    Temp temp = temp_begin(arena);

    String8 exe_name = str8f(temp.arena, "%d/main.exe", i);
    String8 pdb_name = str8f(temp.arena, "%d/main.pdb", i);
    String8 exe_path = t_make_file_path(temp.arena, exe_name);
    String8 pdb_path = t_make_file_path(temp.arena, pdb_name);
    String8 exe      = data_from_file_path(temp.arena, exe_path);
    String8 pdb      = data_from_file_path(temp.arena, pdb_path);

    if (exe.size == 0) {
      t_errorf("Linker produced a zero-sied EXE file for %S\n", exe_path);
      T_Ok(0);
    }
    if ( ! str8_match(main_exe, exe, 0)) {
      t_errorf("EXE mismatch detected:\n%S\n%S\n", main_exe_path, exe_path);
      T_Ok(0);
    }

    if (pdb.size == 0) {
      t_errorf("Linker produced a zero-sized PDB for %S\n", pdb_path);
      T_Ok(0);
    }
    if ( ! str8_match(main_pdb, pdb, 0)) {
      t_errorf("PDB mismatch detected:\n%S\n%S\n", main_pdb_path, pdb_path);
      T_Ok(0);
    }

    temp_end(temp);
  }
}

#endif

internal B32 t_read_exe_data_vaddrs(Arena *arena, String8 exe_path, U64 *vaddrs, U64 count);

#if OS_WINDOWS
TEST(ms_link_icfs_identical_comdats)
{
  U8 same_text[] = {
    0x48, 0x31, 0xc0, // xor rax, rax
    0xc3              // ret
  };
  U8 entry_text[] = {
    0xc3, // ret
  };
  U8 addresses[] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
  };

  T_Ok(t_write_def_obj("ms_icf.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text$mn", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "a",     ".text$mn", str8_array_fixed(same_text),  .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "b",     ".text$mn", str8_array_fixed(same_text),  .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "a"),
          T_COFF_DefReloc(X64_Addr64, 8, "b"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("a", "a", 0),
      T_COFF_DefSymbol_ExternFunc("b", "b", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  B32 is_invoke_ok = t_invoke(str8_lit("link.exe"), str8_lit("/nologo /nodefaultlib /subsystem:console /entry:entry /out:ms_icf.exe /opt:ref,icf /include:a /include:b /include:addresses ms_icf.obj"), max_U64);
  T_Ok(is_invoke_ok);
  T_Ok(g_last_exit_code == 0);

  String8 exe = t_read_file(arena, str8_lit("ms_icf.exe"));
  T_Ok(exe.size);

  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(data_section != 0);
  T_Ok(data_section->foff + sizeof(addresses) <= exe.size);

  String8 data = str8_substr(exe, r1u64(data_section->foff, data_section->foff + sizeof(addresses)));
  U64 a_addr = 0;
  U64 b_addr = 0;
  str8_deserial_read_struct(data, 0, &a_addr);
  str8_deserial_read_struct(data, 8, &b_addr);
  T_Ok(a_addr != 0);
  T_Ok(a_addr == b_addr); // COMDAT are folded
}

#if 0
TEST(ms_link_icf_section_flag_eligibility)
{
  U8 ret_text[] = {
    0xc3, // ret
  };
  U8 data_bytes[] = {
    1, 2, 3, 4, 5, 6, 7, 8,
  };
  U8 addresses[] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
  };

  T_Ok(t_write_def_obj("ms_icf_flags.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text$mn", str8_array_fixed(ret_text), .flags = "rx:code@1" },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64,  0, "code_comdat_a"),
          T_COFF_DefReloc(X64_Addr64,  8, "code_comdat_b"),
          T_COFF_DefReloc(X64_Addr64, 16, "code_plain_a"),
          T_COFF_DefReloc(X64_Addr64, 24, "code_plain_b"),
          T_COFF_DefReloc(X64_Addr64, 32, "rdata_comdat_a"),
          T_COFF_DefReloc(X64_Addr64, 40, "rdata_comdat_b"),
          T_COFF_DefReloc(X64_Addr64, 48, "wdata_comdat_a"),
          T_COFF_DefReloc(X64_Addr64, 56, "wdata_comdat_b"),
          T_COFF_DefReloc(X64_Addr64, 64, "ro_code_comdat_a"),
          T_COFF_DefReloc(X64_Addr64, 72, "ro_code_comdat_b"),
          T_COFF_DefReloc(X64_Addr64, 80, "rw_code_comdat_a"),
          T_COFF_DefReloc(X64_Addr64, 88, "rw_code_comdat_b"),
          {0}
        }
      },
      { "code_comdat_a",    ".text$mn", str8_array_fixed(ret_text),    .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "code_comdat_b",    ".text$mn", str8_array_fixed(ret_text),    .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "code_plain_a",     ".text$mn", str8_array_fixed(ret_text),    .flags = "rx:code@1" },
      { "code_plain_b",     ".text$mn", str8_array_fixed(ret_text),    .flags = "rx:code@1" },
      { "ro_code_comdat_a", ".text$mn", str8_array_fixed(ret_text),    .flags = "r:code@1",  .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "ro_code_comdat_b", ".text$mn", str8_array_fixed(ret_text),    .flags = "r:code@1",  .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "rw_code_comdat_a", ".text$mn", str8_array_fixed(ret_text),    .flags = "rw:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "rw_code_comdat_b", ".text$mn", str8_array_fixed(ret_text),    .flags = "rw:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "rdata_comdat_a",   ".rdata$mn", str8_array_fixed(data_bytes), .flags = "r:data@1",  .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "rdata_comdat_b",   ".rdata$mn", str8_array_fixed(data_bytes), .flags = "r:data@1",  .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "wdata_comdat_a",   ".data$mn", str8_array_fixed(data_bytes),  .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "wdata_comdat_b",   ".data$mn", str8_array_fixed(data_bytes),  .flags = "rw:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },

      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("code_comdat_a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("code_comdat_b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("rdata_comdat_a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("rdata_comdat_b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("wdata_comdat_a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("wdata_comdat_b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("ro_code_comdat_a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("ro_code_comdat_b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("rw_code_comdat_a", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_Secdef("rw_code_comdat_b", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("code_comdat_a", "code_comdat_a", 0),
      T_COFF_DefSymbol_ExternFunc("code_comdat_b", "code_comdat_b", 0),
      T_COFF_DefSymbol_ExternFunc("code_plain_a", "code_plain_a", 0),
      T_COFF_DefSymbol_ExternFunc("code_plain_b", "code_plain_b", 0),
      T_COFF_DefSymbol_ExternFunc("ro_code_comdat_a", "ro_code_comdat_a", 0),
      T_COFF_DefSymbol_ExternFunc("ro_code_comdat_b", "ro_code_comdat_b", 0),
      T_COFF_DefSymbol_ExternFunc("rw_code_comdat_a", "rw_code_comdat_a", 0),
      T_COFF_DefSymbol_ExternFunc("rw_code_comdat_b", "rw_code_comdat_b", 0),
      T_COFF_DefSymbol_Extern("rdata_comdat_a", "rdata_comdat_a", 0),
      T_COFF_DefSymbol_Extern("rdata_comdat_b", "rdata_comdat_b", 0),
      T_COFF_DefSymbol_Extern("wdata_comdat_a", "wdata_comdat_a", 0),
      T_COFF_DefSymbol_Extern("wdata_comdat_b", "wdata_comdat_b", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  B32 is_invoke_ok = t_invoke(str8_lit("link.exe"), str8_lit("/nologo /nodefaultlib /subsystem:console /entry:entry /out:ms_icf_flags.exe /opt:ref,icf /include:addresses ms_icf_flags.obj"), max_U64);
  T_Ok(is_invoke_ok);
  T_Ok(g_last_exit_code == 0);

  String8 exe = t_read_file(arena, str8_lit("ms_icf_flags.exe"));
  T_Ok(exe.size);

  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(data_section != 0);
  T_Ok(data_section->foff + sizeof(addresses) <= exe.size);

  String8 data = str8_substr(exe, r1u64(data_section->foff, data_section->foff + sizeof(addresses)));
  U64 code_comdat_a_addr = 0;
  U64 code_comdat_b_addr = 0;
  U64 code_plain_a_addr  = 0;
  U64 code_plain_b_addr  = 0;
  U64 rdata_comdat_a_addr = 0;
  U64 rdata_comdat_b_addr = 0;
  U64 wdata_comdat_a_addr = 0;
  U64 wdata_comdat_b_addr = 0;
  U64 ro_code_comdat_a_addr = 0;
  U64 ro_code_comdat_b_addr = 0;
  U64 rw_code_comdat_a_addr = 0;
  U64 rw_code_comdat_b_addr = 0;
  str8_deserial_read_struct(data,  0, &code_comdat_a_addr);
  str8_deserial_read_struct(data,  8, &code_comdat_b_addr);
  str8_deserial_read_struct(data, 16, &code_plain_a_addr);
  str8_deserial_read_struct(data, 24, &code_plain_b_addr);
  str8_deserial_read_struct(data, 32, &rdata_comdat_a_addr);
  str8_deserial_read_struct(data, 40, &rdata_comdat_b_addr);
  str8_deserial_read_struct(data, 48, &wdata_comdat_a_addr);
  str8_deserial_read_struct(data, 56, &wdata_comdat_b_addr);
  str8_deserial_read_struct(data, 64, &ro_code_comdat_a_addr);
  str8_deserial_read_struct(data, 72, &ro_code_comdat_b_addr);
  str8_deserial_read_struct(data, 80, &rw_code_comdat_a_addr);
  str8_deserial_read_struct(data, 88, &rw_code_comdat_b_addr);

  T_Ok(code_comdat_a_addr != 0);
  T_Ok(code_comdat_a_addr == code_comdat_b_addr); // executable code COMDATs fold
  T_Ok(ro_code_comdat_a_addr == ro_code_comdat_b_addr); // read-only code COMDATs fold
  T_Ok(code_plain_a_addr != code_plain_b_addr);   // non-COMDAT code does not fold
  T_Ok(wdata_comdat_a_addr != wdata_comdat_b_addr); // writable data COMDATs do not fold
  T_Ok(rw_code_comdat_a_addr != rw_code_comdat_b_addr); // writable code COMDATs do not 
  T_Ok(rdata_comdat_a_addr == rdata_comdat_b_addr); // read-only data COMDATs fold
}
#endif

#endif

#if 1

internal B32
t_read_exe_data_vaddrs(Arena *arena, String8 exe_path, U64 *vaddrs, U64 count)
{
  B32 result = 0;
  String8 exe = t_read_file(arena, exe_path);
  if (exe.size) {
    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
    if (data_section != 0 && data_section->foff + count*sizeof(U64) <= exe.size) {
      String8 data = str8_substr(exe, r1u64(data_section->foff, data_section->foff + count*sizeof(U64)));
      result = str8_deserial_read_array(data, 0, vaddrs, count);
    }
  }
  return result;
}

TEST(icf_fold_two_funcs)
{
  U8 same_text[] = {
    0x48, 0x31, 0xc0, // xor rax, rax
    0xc3              // ret
  };
  U8 entry_text[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00, // call a
    0xe8, 0x00, 0x00, 0x00, 0x00, // call b
    0xc3,                         // ret
  };
  T_Ok(t_write_def_obj("ident_funcs.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "a", ".text$mn", str8_array_fixed(same_text), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "b", ".text$mb", str8_array_fixed(same_text), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "a"),
          T_COFF_DefReloc(X64_Rel32, 6, "b"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("a", "a", 0),
      T_COFF_DefSymbol_ExternFunc("b", "b", 0),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:icf ident_funcs.obj");
  T_Ok(g_last_exit_code == 0);

  String8 exe = t_read_file(arena, str8_lit("a.exe"));
  T_Ok(exe.size);

  PE_BinInfo           pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader  *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8              string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader  *text_sect     = coff_section_header_from_name(exe, section_table, pe.section_count, str8_lit(".text"));

  // validate .text header
  T_Ok(text_sect->voff  == 0x1000);
  T_Ok(text_sect->vsize >= 0x14);
  T_Ok(text_sect->fsize == 0x200);

  T_Ok(text_sect->foff + text_sect->vsize <= exe.size);
  String8 text_data = str8_substr(exe, r1u64(text_sect->foff, text_sect->foff + 0x14));

  U8 expected_text[] = {
    // entry
    0xe8, 0x0b, 0x00, 0x00, 0x00,
    0xe8, 0x06, 0x00, 0x00, 0x00,
    0xc3,

    // pad
    0xcc, 0xcc, 0xcc, 0xcc, 0xcc,

    // a and b folded
    0x48, 0x31, 0xc0,
    0xc3,
  };
  T_Ok(str8_match(text_data, str8_array_fixed(expected_text), 0));
}

TEST(icf_associative_child_prevents_fold)
{
  U8 ret_text[] = { 0xc3 };
  U8 handler_a[] = { 1, 2, 3, 4 };
  U8 handler_b[] = { 4, 3, 2, 1 };
  U8 addresses[2 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_associative_child.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(ret_text), .flags = "rx:code@1" },
      { "fn_a", ".text$mn", str8_array_fixed(ret_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "fn_b", ".text$mn", str8_array_fixed(ret_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "handler_a", ".xdata", str8_array_fixed(handler_a), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "handler_b", ".xdata", str8_array_fixed(handler_b), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "fn_a"),
          T_COFF_DefReloc(X64_Addr64, sizeof(U64), "fn_b"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("fn_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Associative("handler_a", "fn_a"),
      T_COFF_DefSymbol_Associative("handler_b", "fn_b"),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("fn_a", "fn_a", 0),
      T_COFF_DefSymbol_ExternFunc("fn_b", "fn_b", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_associative_child.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[ArrayCount(addresses) / sizeof(U64)] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[1] != 0);
  T_Ok(vaddrs[0] != vaddrs[1]);
}

TEST(icf_comdat_reloc_targets_fold)
{
  U8 fn_text[] = {
    0x48, 0xb8, 0, 0, 0, 0, 0, 0, 0, 0, // mov rax, shared
    0xc3,                                 // ret
  };
  U8 shared_data[] = { 0 };
  U8 entry_text[] = { 0xc3 };
  U8 addresses[2 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_comdat_reloc_a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn_a", ".text$mn", str8_array_fixed(fn_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 2, "shared_local_a"), {0} } },
      { "shared", ".rdata", str8_array_fixed(shared_data), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("shared", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_ExternFunc("fn_a", "fn_a", 0),
      T_COFF_DefSymbol_Extern("shared", "shared", 0),
      T_COFF_DefSymbol_Static("shared_local_a", "shared", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_comdat_reloc_b.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn_b", ".text$mn", str8_array_fixed(fn_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 2, "shared_local_b"), {0} } },
      { "shared", ".rdata", str8_array_fixed(shared_data), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("shared", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_ExternFunc("fn_b", "fn_b", 0),
      T_COFF_DefSymbol_Extern("shared", "shared", 0),
      T_COFF_DefSymbol_Static("shared_local_b", "shared", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_comdat_reloc_entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1", .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "fn_a"), T_COFF_DefReloc(X64_Addr64, sizeof(U64), "fn_b"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_UndefFunc("fn_a"),
      T_COFF_DefSymbol_UndefFunc("fn_b"),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_comdat_reloc_entry.obj icf_comdat_reloc_a.obj icf_comdat_reloc_b.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[ArrayCount(addresses) / sizeof(U64)] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[0] == vaddrs[1]);
}

TEST(icf_same_but_different)
{
  U8 text[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00, // call $
    0xc3
  };
  U8 return_1[] = {
    0x48, 0xc7, 0xc0, 0x01, 0x00, 0x00, 0x00, // mov rax, 1
    0xc3                                      // ret
  };
  U8 return_2[] = {
    0x48, 0xc7, 0xc0, 0x02, 0x00, 0x00, 0x00, // mov rax, 2
    0xc3                                      // ret
  };
  U8 call_a_and_b[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xc3
  };
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "entry", ".text", str8_array_fixed(call_a_and_b), .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "a"),
          T_COFF_DefReloc(X64_Rel32, 6, "b"),
          {0}
        }
      },
      {
        "a", ".text", str8_array_fixed(text), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "c"),
          {0}
        }
      },
      {
        "b", ".text", str8_array_fixed(text), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "d"),
          {0}
        }
      },
      { "c", ".text", str8_array_fixed(return_1), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "d", ".text", str8_array_fixed(return_2), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("c", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("d", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("entry", "entry", 0),
      T_COFF_DefSymbol_Extern("a", "a", 0),
      T_COFF_DefSymbol_Extern("b", "b", 0),
      T_COFF_DefSymbol_Extern("c", "c", 0),
      T_COFF_DefSymbol_Extern("d", "d", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:icf a.obj");
  T_Ok(g_last_exit_code == 0);

  // validate output
  {
    U8 expected_text[] = {
      0xe8, 0x0b, 0x00, 0x00, 0x00, // call a
      0xe8, 0x16, 0x00, 0x00, 0x00, // call b
      0xc3,                        
      0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 
      0xe8, 0x1b, 0x00, 0x00, 0x00, // call c
      0xc3,                         
      0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc,
      0xe8, 0x1b, 0x00, 0x00, 0x00, // call d
      0xc3,
      0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc,
      0x48, 0xc7, 0xc0, 0x01, 0x00, 0x00, 0x00, // mov rax, 1
      0xc3,
      0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc,
      0x48, 0xc7, 0xc0, 0x02, 0x00, 0x00, 0x00, // mov rax, 2
      0xc3,
    };

    String8 exe = t_read_file(arena, str8_lit("a.exe"));
    T_Ok(exe.size);

    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));

    T_Ok(text_section);
    T_Ok(text_section->foff + sizeof(expected_text) <= exe.size);

    String8 text = str8_substr(exe, r1u64(text_section->foff, text_section->foff + text_section->vsize));
    T_Ok(str8_match(text, str8_array_fixed(expected_text), 0));
  }
}

TEST(icf_fold_diamond)
{
  U8 call_b_and_c[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xc3 
  };
  U8 call_and_return[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xc3 
  };
  U8 clear_and_return[] = {
    0x48, 0x31, 0xc0,
    0xc3
  };
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "a", ".text", str8_array_fixed(call_b_and_c), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "b"),
          T_COFF_DefReloc(X64_Rel32, 6, "c"),
          {0}
        }
      },
      {
        "b", ".text", str8_array_fixed(call_and_return), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "d"),
          {0}
        }
      },
      {
        "c", ".text", str8_array_fixed(call_and_return), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "d"),
          {0}
        }
      },
      { "d", ".text", str8_array_fixed(clear_and_return), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("c", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("d", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("a", "a", 0),
      T_COFF_DefSymbol_Extern("b", "b", 0),
      T_COFF_DefSymbol_Extern("c", "c", 0),
      T_COFF_DefSymbol_Extern("d", "d", 0),
      {0}
    }
  }));
  t_invoke_linkerf("/subsystem:console /entry:a /out:a.exe /opt:icf a.obj");
  T_Ok(g_last_exit_code == 0);

  // validate output
  {
    U8 expected_text[] = {
      0xe8, 0x0b, 0x00, 0x00, 0x00,
      0xe8, 0x06, 0x00, 0x00, 0x00,
      0xc3,

      0xcc, 0xcc, 0xcc, 0xcc, 0xcc,

      0xe8, 0x0b, 0x00, 0x00, 0x00,
      0xc3,

      0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc,

      0x48, 0x31, 0xc0,
      0xc3
    };

    String8 exe = t_read_file(arena, str8_lit("a.exe"));
    T_Ok(exe.size);

    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));

    T_Ok(text_section);
    T_Ok(text_section->foff + sizeof(expected_text) <= exe.size);

    String8 text = str8_substr(exe, r1u64(text_section->foff, text_section->foff + text_section->vsize));
    T_Ok(str8_match(text, str8_array_fixed(expected_text), 0));
  }
}

TEST(icf_cyclic_icf)
{
  U8 text[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xc3
  };
  T_Ok(t_write_def_obj("a.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "a", ".text", str8_array_fixed(text), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "b"),
          {0}
        }
      },
      {
        "b", ".text", str8_array_fixed(text), .flags = "rx:code", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "a"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("a", "a", 0),
      T_COFF_DefSymbol_Static("b", "b", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /out:a.exe /entry:a /opt:icf a.obj");
  T_Ok(g_last_exit_code == 0);

  // validate output
  {
    U8 expected_text[] = {
      0xe8, 0xfb, 0xff, 0xff, 0xff, // a and b folded into a self-call
      0xc3,
    };

    String8 exe = t_read_file(arena, str8_lit("a.exe"));
    T_Ok(exe.size);

    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));

    T_Ok(text_section);
    T_Ok(text_section->foff + sizeof(expected_text) <= exe.size);

    String8 text = str8_substr(exe, r1u64(text_section->foff, text_section->foff + text_section->vsize));
    T_Ok(str8_match(text, str8_array_fixed(expected_text), 0));
  }
}

// ICF must preserve identical sections with different symbol targets
TEST(icf_reloc_target_symbol_types_do_not_fold)
{
  U8 reloc_text[] = {
    0x48, 0xc7, 0xc0, 0x00, 0x00, 0x00, 0x00, // mov rax, target
    0xc3                                      // ret
  };
  U8 ret_text[] = {
    0xc3, // ret
  };
  U8 target_data[] = {
    0x00,
  };
  U8 addresses[3 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_interp_entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(ret_text), .flags = "rx:code@1" },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64,  0, "fn_regular"),
          T_COFF_DefReloc(X64_Addr64,  8, "fn_common"),
          T_COFF_DefReloc(X64_Addr64, 16, "fn_abs"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      T_COFF_DefSymbol_Undef("fn_regular"),
      T_COFF_DefSymbol_Undef("fn_common"),
      T_COFF_DefSymbol_Undef("fn_abs"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_interp_regular.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn",     ".text$mn",  str8_array_fixed(reloc_text),  .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "target_regular"), {0} } },
      { "target", ".rdata$mn", str8_array_fixed(target_data), .flags = "r:data@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("fn_regular", "fn", 0),
      T_COFF_DefSymbol_Extern("target_regular", "target", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_interp_common.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn", ".text$mn", str8_array_fixed(reloc_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "target_common"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("fn_common", "fn", 0),
      T_COFF_DefSymbol_Common("target_common", 8),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_interp_abs.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn", ".text$mn", str8_array_fixed(reloc_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "target_abs"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("fn_abs", "fn", 0),
      T_COFF_DefSymbol_AbsExtern("target_abs", 0x1234),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf icf_interp_entry.obj icf_interp_regular.obj icf_interp_common.obj icf_interp_abs.obj");
  T_Ok(g_last_exit_code == 0);

  U64     fn_vaddrs[ArrayCount(addresses) / sizeof(U64)] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), fn_vaddrs, ArrayCount(fn_vaddrs)));

  for EachElement(i, fn_vaddrs) {
    for (U64 j = i + 1; j < ArrayCount(fn_vaddrs); j += 1) {
      T_Ok(fn_vaddrs[i] != fn_vaddrs[j]);
    }
  }
}

// ICF must preserve sections with unresolved target symbols (with /FORCE)
TEST(icf_unresolved_reloc_targets_do_not_fold)
{
  U8 reloc_text[] = {
    0x48, 0xc7, 0xc0, 0x00, 0x00, 0x00, 0x00, // mov rax, target
    0xc3                                      // ret
  };
  U8 ret_text[] = {
    0xc3, // ret
  };
  U8 addresses[2 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_unresolved_entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(ret_text), .flags = "rx:code@1" },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "fn_undef"),
          T_COFF_DefReloc(X64_Addr64, 8, "fn_weak"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      T_COFF_DefSymbol_Undef("fn_undef"),
      T_COFF_DefSymbol_Undef("fn_weak"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_unresolved_undef.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn", ".text$mn", str8_array_fixed(reloc_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "target_undef"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("fn_undef", "fn", 0),
      T_COFF_DefSymbol_Undef("target_undef"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_unresolved_weak.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "fn", ".text$mn", str8_array_fixed(reloc_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "target_weak"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("fn_weak", "fn", 0),
      T_COFF_DefSymbol_AbsExtern("target_weak_fallback", 0),
      T_COFF_DefSymbol_Weak("target_weak", COFF_WeakExt_NoLibrary, "target_weak_fallback"),
      {0}
    }
  }));

  t_invoke_linkerf("/force /subsystem:console /entry:entry /out:a.exe /opt:ref,icf icf_unresolved_entry.obj icf_unresolved_undef.obj icf_unresolved_weak.obj");
  T_Ok(g_last_exit_code == 0);

  String8 exe = t_read_file(arena, str8_lit("a.exe"));
  T_Ok(exe.size);

  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(data_section != 0);
  T_Ok(data_section->foff + sizeof(addresses) <= exe.size);

  String8 data = str8_substr(exe, r1u64(data_section->foff, data_section->foff + sizeof(addresses)));
  U64 undef_vaddr = 0;
  U64 weak_vaddr  = 0;
  str8_deserial_read_struct(data, 0, &undef_vaddr);
  str8_deserial_read_struct(data, 8, &weak_vaddr);
  T_Ok(undef_vaddr != 0);
  T_Ok(weak_vaddr != 0);
  T_Ok(undef_vaddr != weak_vaddr);
}

TEST(icf_fold_with_largest_align)
{
  U8 text[] = {
    0x48, 0xc7, 0xc0, 0x01, 0x00, 0x00, 0x00, // mov rax, 1
    0xc3
  };
  U8 call_a_and_b[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xc3 
  };

  String8 a_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "entry", ".text", str8_array_fixed(call_a_and_b), .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "a"),
          T_COFF_DefReloc(X64_Rel32, 6, "b"),
          {0}
        }
      },
      { "a", ".text", str8_array_fixed(text), .flags = "rx:code@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "b", ".text", str8_array_fixed(text), .flags = "rx:code@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("entry", "entry", 0),
      T_COFF_DefSymbol_Static("a", "a", 0),
      T_COFF_DefSymbol_Static("b", "b", 0),
      {0}
    }
  });

  // swap sections for a and b
  String8 b_obj = t_coff_from_def_obj(arena, (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "entry", ".text", str8_array_fixed(call_a_and_b), .flags = "rx:code",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Rel32, 1, "a"),
          T_COFF_DefReloc(X64_Rel32, 6, "b"),
          {0}
        }
      },
      { "a", ".text", str8_array_fixed(text), .flags = "rx:code@8", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "b", ".text", str8_array_fixed(text), .flags = "rx:code@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Extern("entry", "entry", 0),
      T_COFF_DefSymbol_Static("a", "a", 0),
      T_COFF_DefSymbol_Static("b", "b", 0),
      {0}
    }
  });

  T_Ok(t_write_file(str8_lit("a.obj"), a_obj));
  T_Ok(t_write_file(str8_lit("b.obj"), b_obj));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:icf a.obj");
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/subsystem:console /entry:entry /out:b.exe /opt:icf b.obj");
  T_Ok(g_last_exit_code == 0);

  U8 expected_text[] = {
    0xe8, 0x0b, 0x00, 0x00, 0x00,   
    0xe8, 0x06, 0x00, 0x00, 0x00,   
    0xc3,               
    0xcc,
    0xcc,
    0xcc,
    0xcc,
    0xcc,
    0x48, 0xc7, 0xc0, 0x01, 0x00, 0x00,
    0x00,
    0xc3,
  };

  // validate output in a.exe
  {
    String8 exe = t_read_file(arena, str8_lit("a.exe"));
    T_Ok(exe.size);

    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));

    T_Ok(text_section);
    T_Ok(text_section->foff + sizeof(expected_text) <= exe.size);

    String8 text = str8_substr(exe, r1u64(text_section->foff, text_section->foff + text_section->vsize));
    T_Ok(str8_match(text, str8_array_fixed(expected_text), 0));
  }

  // validate output in b.exe
  {
    String8 exe = t_read_file(arena, str8_lit("b.exe"));
    T_Ok(exe.size);

    PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
    COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
    String8             string_table  = str8_substr(exe, pe.string_table_range);
    COFF_SectionHeader *text_section = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".text"));

    T_Ok(text_section);
    T_Ok(text_section->foff + sizeof(expected_text) <= exe.size);

    String8 text = str8_substr(exe, r1u64(text_section->foff, text_section->foff + text_section->vsize));
    T_Ok(str8_match(text, str8_array_fixed(expected_text), 0));
  }
}

TEST(icf_identical_bytes_different_color_spaces_do_not_fold)
{
  U8 same_bytes[] = {
    0xc3,
  };
  U8 entry_text[] = {
    0xc3,
  };
  U8 addresses[2 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_color_spaces.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry",   ".text",    str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "text",    ".text$mn",  str8_array_fixed(same_bytes), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "vftable", ".rdata$mn", str8_array_fixed(same_bytes), .flags = "r:data@1",  .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "text"),
          T_COFF_DefReloc(X64_Addr64, 8, "??_7type@@6B@"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("text", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("vftable", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("text", "text", 0),
      T_COFF_DefSymbol_Extern("??_7type@@6B@", "vftable", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_color_spaces.obj");
  T_Ok(g_last_exit_code == 0);

  String8 exe = t_read_file(arena, str8_lit("a.exe"));
  T_Ok(exe.size);

  PE_BinInfo          pe            = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  String8             string_table  = str8_substr(exe, pe.string_table_range);
  COFF_SectionHeader *data_section  = coff_section_header_from_name(string_table, section_table, pe.section_count, str8_lit(".data"));
  T_Ok(data_section != 0);
  T_Ok(data_section->foff + sizeof(addresses) <= exe.size);

  String8 data = str8_substr(exe, r1u64(data_section->foff, data_section->foff + sizeof(addresses)));
  U64 text_vaddr = 0;
  U64 vftable_vaddr = 0;
  str8_deserial_read_struct(data, 0, &text_vaddr);
  str8_deserial_read_struct(data, 8, &vftable_vaddr);
  T_Ok(text_vaddr != 0);
  T_Ok(vftable_vaddr != 0);
  T_Ok(text_vaddr != vftable_vaddr);
}

TEST(icf_multihop_reloc_target_colors_do_not_fold)
{
  U8 call_text[] = {
    0xe8, 0x00, 0x00, 0x00, 0x00,
    0xc3,
  };
  U8 return_1[] = {
    0x48, 0xc7, 0xc0, 0x01, 0x00, 0x00, 0x00,
    0xc3,
  };
  U8 return_2[] = {
    0x48, 0xc7, 0xc0, 0x02, 0x00, 0x00, 0x00,
    0xc3,
  };
  U8 entry_text[] = {
    0xc3,
  };
  U8 addresses[6 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_multihop.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      {
        "top_a", ".text$mn", str8_array_fixed(call_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 1, "mid_a"), {0} }
      },
      {
        "top_b", ".text$mn", str8_array_fixed(call_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 1, "mid_b"), {0} }
      },
      {
        "mid_a", ".text$mn", str8_array_fixed(call_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 1, "leaf_a"), {0} }
      },
      {
        "mid_b", ".text$mn", str8_array_fixed(call_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 1, "leaf_b"), {0} }
      },
      { "leaf_a", ".text$mn", str8_array_fixed(return_1), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "leaf_b", ".text$mn", str8_array_fixed(return_2), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64,  0, "top_a"),
          T_COFF_DefReloc(X64_Addr64,  8, "top_b"),
          T_COFF_DefReloc(X64_Addr64, 16, "mid_a"),
          T_COFF_DefReloc(X64_Addr64, 24, "mid_b"),
          T_COFF_DefReloc(X64_Addr64, 32, "leaf_a"),
          T_COFF_DefReloc(X64_Addr64, 40, "leaf_b"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("top_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("top_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("mid_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("mid_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("leaf_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("leaf_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("top_a", "top_a", 0),
      T_COFF_DefSymbol_ExternFunc("top_b", "top_b", 0),
      T_COFF_DefSymbol_ExternFunc("mid_a", "mid_a", 0),
      T_COFF_DefSymbol_ExternFunc("mid_b", "mid_b", 0),
      T_COFF_DefSymbol_ExternFunc("leaf_a", "leaf_a", 0),
      T_COFF_DefSymbol_ExternFunc("leaf_b", "leaf_b", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_multihop.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[ArrayCount(addresses) / sizeof(U64)] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  for EachIndex(i, ArrayCount(vaddrs)) {
    T_Ok(vaddrs[i] != 0);
  }
  T_Ok(vaddrs[0] != vaddrs[1]);
  T_Ok(vaddrs[2] != vaddrs[3]);
  T_Ok(vaddrs[4] != vaddrs[5]);
}

TEST(icf_nonzero_local_reloc_targets_do_not_fold)
{
  U8 address_of_local[] = {
    0x48, 0x8d, 0x05, 0x00, 0x00, 0x00, 0x00, // lea rax, [rip + local]
    0xc3,                                     // ret
    0x90,                                     // nop
  };
  U8 entry_text[] = { 0xc3 };
  U8 addresses[2 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_nonzero_local.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      {
        "func_a", ".text$mn", str8_array_fixed(address_of_local), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "local_a"), {0} }
      },
      {
        "func_b", ".text$mn", str8_array_fixed(address_of_local), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Rel32, 3, "local_b"), {0} }
      },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "func_a"),
          T_COFF_DefReloc(X64_Addr64, 8, "func_b"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("func_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("func_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("func_a", "func_a", 0),
      T_COFF_DefSymbol_ExternFunc("func_b", "func_b", 0),
      T_COFF_DefSymbol_Static("local_a", "func_a", 7),
      T_COFF_DefSymbol_Static("local_b", "func_b", 8),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_nonzero_local.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[ArrayCount(addresses) / sizeof(U64)] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[1] != 0);
  T_Ok(vaddrs[0] != vaddrs[1]);
}

TEST(icf_comdat_symlink_chain)
{
  U8 ret_small[] = { 0xc3 };
  U8 ret_large[] = { 0xc3, 0x90 };
  U8 entry_text[] = { 0xc3 };
  U8 addresses[2 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_chain_leader.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "leader", ".text$mn", str8_array_fixed(ret_large), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("leader", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("leader", "leader", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_chain_duplicate.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "dup", ".text$mn", str8_array_fixed(ret_small), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64, 0, "local_dup"),
          T_COFF_DefReloc(X64_Addr64, 8, "leader"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("dup", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_ExternFunc("dup", "dup", 0),
      T_COFF_DefSymbol_Static("local_dup", "dup", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      T_COFF_DefSymbol_UndefFunc("leader"),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_chain_selected.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "dup", ".text$mn", str8_array_fixed(ret_large), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("dup", COFF_ComdatSelect_Largest),
      T_COFF_DefSymbol_ExternFunc("dup", "dup", 0),
      {0}
    }
  }));

  T_Ok(t_write_def_obj("icf_chain_entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_chain_leader.obj icf_chain_duplicate.obj icf_chain_selected.obj icf_chain_entry.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[ArrayCount(addresses) / sizeof(U64)] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[0] == vaddrs[1]);
}

TEST(icf_llvm_addrsig)
{
  char *main_c = "int foo() { return 123; }\n"
                 "int bar() { return 123; }\n"
                 "int main() {\n"
                 "int (*fn)() = &foo;\n"
                 "return fn != bar;\n"
                 "}\n";
  String8 main_path = t_make_file_path(arena, str8_lit("main.c"));
  T_Ok(write_data_to_file_path(main_path, str8_cstring(main_c)));

  String8 main_obj_path = t_make_file_path(arena, str8_lit("main.obj"));;
  t_invoke(t_clang_path(), str8f(arena, "%S -o %S -c -ffunction-sections -target x86_64-pc-windows-msvc", main_path, main_obj_path), max_U64);
  T_Ok(g_last_exit_code == 0);

  String8 a_path = t_make_file_path(arena, str8_lit("a.exe"));

  t_invoke_linkerf("%S /opt:icf /out:a.exe libcmt.lib", main_obj_path);
  T_Ok(g_last_exit_code == 0);
  t_invoke(a_path, str8_zero(), max_U64);
  T_Ok(g_last_exit_code == 1);

  t_invoke_linkerf("%S /opt:icf /out:a.exe libcmt.lib /llvm_addrsig:no", main_obj_path);
  T_Ok(g_last_exit_code == 0);
  t_invoke(a_path, str8_zero(), max_U64);
  T_Ok(g_last_exit_code == 0);
}

// .llvm_addrsig can name an undefined external whose definition is in another
// object; ICF must parse and mark the resolved symbol's object, not the referrer.
TEST(icf_llvm_addrsig_external_symbol)
{
  char *ref_c = "extern int ext_sig();\n"
                "int (*ext_sig_addr)() = &ext_sig;\n"
                "int entry() { return ext_sig_addr(); }\n";
  char *def_c = "int dummy0() { return 0; }\n"
                "int dummy1() { return 1; }\n"
                "int dummy2() { return 2; }\n"
                "int dummy3() { return 3; }\n"
                "int dummy4() { return 4; }\n"
                "int ext_sig() { return 0; }\n";
  String8 ref_path = t_make_file_path(arena, str8_lit("ref.c"));
  String8 def_path = t_make_file_path(arena, str8_lit("def.c"));
  T_Ok(write_data_to_file_path(ref_path, str8_cstring(ref_c)));
  T_Ok(write_data_to_file_path(def_path, str8_cstring(def_c)));

  String8 ref_obj_path = t_make_file_path(arena, str8_lit("ref.obj"));
  String8 def_obj_path = t_make_file_path(arena, str8_lit("def.obj"));
  t_invoke(t_clang_path(), str8f(arena, "%S -o %S -c -ffunction-sections -target x86_64-pc-windows-msvc", ref_path, ref_obj_path), max_U64);
  T_Ok(g_last_exit_code == 0);
  t_invoke(t_clang_path(), str8f(arena, "%S -o %S -c -ffunction-sections -target x86_64-pc-windows-msvc", def_path, def_obj_path), max_U64);
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("%S %S /subsystem:console /entry:entry /opt:icf /out:addrsig_ext.exe libcmt.lib", ref_obj_path, def_obj_path);
  T_Ok(g_last_exit_code == 0);
}

TEST(icf_pdata_xdata_fold)
{
  U8 ret_text[] = { 0xc3 };
  U8 xdata[] = { 0x01, 0x00, 0x00, 0x00 };
  PE_IntelPdata pdata = {0};
  U8 entry_text[] = { 0xc3 };
  U8 addresses[4 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_pdata_xdata_fold.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "fn_a", ".text$mn", str8_array_fixed(ret_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "fn_b", ".text$mn", str8_array_fixed(ret_text), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "xdata_a", ".xdata", str8_array_fixed(xdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "xdata_b", ".xdata", str8_array_fixed(xdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      {
        "pdata_a", ".pdata", str8_struct(&pdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_first), "fn_a"),
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_one_past_last), "fn_a"),
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_unwind_info), "$unwind$a"),
          {0}
        }
      },
      {
        "pdata_b", ".pdata", str8_struct(&pdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT,
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_first), "fn_b"),
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_one_past_last), "fn_b"),
          T_COFF_DefReloc(X64_Addr32Nb, OffsetOf(PE_IntelPdata, voff_unwind_info), "$unwind$b"),
          {0}
        }
      },
      {
        "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr64,  0, "$pdata$a"),
          T_COFF_DefReloc(X64_Addr64,  8, "$pdata$b"),
          T_COFF_DefReloc(X64_Addr64, 16, "$unwind$a"),
          T_COFF_DefReloc(X64_Addr64, 24, "$unwind$b"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("fn_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("xdata_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("xdata_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("pdata_a", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("pdata_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_ExternFunc("fn_a", "fn_a", 0),
      T_COFF_DefSymbol_ExternFunc("fn_b", "fn_b", 0),
      T_COFF_DefSymbol_Extern("$unwind$a", "xdata_a", 0),
      T_COFF_DefSymbol_Extern("$unwind$b", "xdata_b", 0),
      T_COFF_DefSymbol_Extern("$pdata$a", "pdata_a", 0),
      T_COFF_DefSymbol_Extern("$pdata$b", "pdata_b", 0),
      T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_pdata_xdata_fold.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[4] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[0] == vaddrs[1]);
  T_Ok(vaddrs[2] != 0);
  T_Ok(vaddrs[2] == vaddrs[3]);
}

TEST(icf_pdata_differs_by_function_color)
{
  U8 ret_1[] = { 0xb8, 1, 0, 0, 0, 0xc3 };
  U8 ret_2[] = { 0xb8, 2, 0, 0, 0, 0xc3 };
  U8 xdata[] = { 0x01, 0x00, 0x00, 0x00 };
  PE_IntelPdata pdata = {0};
  U8 entry_text[] = { 0xc3 };
  U8 addresses[3 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_pdata_diff.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "fn_a", ".text$mn", str8_array_fixed(ret_1), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "fn_b", ".text$mn", str8_array_fixed(ret_2), .flags = "rx:code@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "xdata_a", ".xdata", str8_array_fixed(xdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "xdata_b", ".xdata", str8_array_fixed(xdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "pdata_a", ".pdata", str8_struct(&pdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "fn_a"), T_COFF_DefReloc(X64_Addr32Nb, 4, "fn_a"), T_COFF_DefReloc(X64_Addr32Nb, 8, "$unwind$a"), {0} } },
      { "pdata_b", ".pdata", str8_struct(&pdata), .flags = "r:data@4", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr32Nb, 0, "fn_b"), T_COFF_DefReloc(X64_Addr32Nb, 4, "fn_b"), T_COFF_DefReloc(X64_Addr32Nb, 8, "$unwind$b"), {0} } },
      { "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1", .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "$pdata$a"), T_COFF_DefReloc(X64_Addr64, 8, "$pdata$b"), T_COFF_DefReloc(X64_Addr64, 16, "$unwind$a"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("fn_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("fn_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("xdata_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("xdata_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("pdata_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("pdata_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0), T_COFF_DefSymbol_ExternFunc("fn_a", "fn_a", 0), T_COFF_DefSymbol_ExternFunc("fn_b", "fn_b", 0),
      T_COFF_DefSymbol_Extern("$unwind$a", "xdata_a", 0), T_COFF_DefSymbol_Extern("$unwind$b", "xdata_b", 0),
      T_COFF_DefSymbol_Extern("$pdata$a", "pdata_a", 0), T_COFF_DefSymbol_Extern("$pdata$b", "pdata_b", 0), T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_pdata_diff.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[3] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[1] != 0);
  T_Ok(vaddrs[0] != vaddrs[1]);
}

TEST(icf_vftable_and_vbtable_policy)
{
  U8 table_bytes[sizeof(U64)] = {0};
  U8 target_a[] = { 1 };
  U8 target_b[] = { 2 };
  U8 entry_text[] = { 0xc3 };
  U8 addresses[8 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_tables.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "vf_a", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "vf_b", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "vb_a", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "vb_b", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "rtti_a", ".rdata$mn", str8_array_fixed(target_a), .flags = "r:data@1" },
      { "rtti_b", ".rdata$mn", str8_array_fixed(target_b), .flags = "r:data@1" },
      { "vf_ref_a", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "rtti_a"), {0} } },
      { "vf_ref_b", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "rtti_b"), {0} } },
      { "vb_ref_a", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "rtti_a"), {0} } },
      { "vb_ref_b", ".rdata$mn", str8_array_fixed(table_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT, .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "rtti_b"), {0} } },
      { "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1", .relocs = (T_COFF_DefReloc[]){
        T_COFF_DefReloc(X64_Addr64, 0, "??_7a@@6B@"), T_COFF_DefReloc(X64_Addr64, 8, "??_7b@@6B@"),
        T_COFF_DefReloc(X64_Addr64, 16, "??_8a@@7B@"), T_COFF_DefReloc(X64_Addr64, 24, "??_8b@@7B@"),
        T_COFF_DefReloc(X64_Addr64, 32, "??_7ra@@6B@"), T_COFF_DefReloc(X64_Addr64, 40, "??_7rb@@6B@"),
        T_COFF_DefReloc(X64_Addr64, 48, "??_8ra@@7B@"), T_COFF_DefReloc(X64_Addr64, 56, "??_8rb@@7B@"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("vf_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("vf_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("vb_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("vb_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("vf_ref_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("vf_ref_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("vb_ref_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("vb_ref_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0),
      T_COFF_DefSymbol_Extern("??_7a@@6B@", "vf_a", 0), T_COFF_DefSymbol_Extern("??_7b@@6B@", "vf_b", 0),
      T_COFF_DefSymbol_Extern("??_8a@@7B@", "vb_a", 0), T_COFF_DefSymbol_Extern("??_8b@@7B@", "vb_b", 0),
      T_COFF_DefSymbol_Extern("??_7ra@@6B@", "vf_ref_a", 0), T_COFF_DefSymbol_Extern("??_7rb@@6B@", "vf_ref_b", 0),
      T_COFF_DefSymbol_Extern("??_8ra@@7B@", "vb_ref_a", 0), T_COFF_DefSymbol_Extern("??_8rb@@7B@", "vb_ref_b", 0),
      T_COFF_DefSymbol_Extern("rtti_a", "rtti_a", 0), T_COFF_DefSymbol_Extern("rtti_b", "rtti_b", 0), T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_tables.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[8] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] == vaddrs[1]);
  T_Ok(vaddrs[2] != vaddrs[3]);
  T_Ok(vaddrs[4] != vaddrs[5]);
  T_Ok(vaddrs[6] != vaddrs[7]);
}

TEST(icf_readonly_non_vftable_data_policy)
{
  U8 data_bytes[] = { 1, 2, 3, 4 };
  U8 entry_text[] = { 0xc3 };
  U8 addresses[4 * sizeof(U64)] = {0};

  T_Ok(t_write_def_obj("icf_rdata_policy.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "entry", ".text", str8_array_fixed(entry_text), .flags = "rx:code@1" },
      { "data_a", ".rdata$mn", str8_array_fixed(data_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "data_b", ".rdata$mn", str8_array_fixed(data_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "data_c", ".rdata$mn", str8_array_fixed(data_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "data_d", ".rdata$mn", str8_array_fixed(data_bytes), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT },
      { "addresses", ".data", str8_array_fixed(addresses), .flags = "rw:data@1", .relocs = (T_COFF_DefReloc[]){ T_COFF_DefReloc(X64_Addr64, 0, "data_a"), T_COFF_DefReloc(X64_Addr64, 8, "data_b"), T_COFF_DefReloc(X64_Addr64, 16, "data_c"), T_COFF_DefReloc(X64_Addr64, 24, "data_d"), {0} } },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Secdef("data_a", COFF_ComdatSelect_NoDuplicates), T_COFF_DefSymbol_Secdef("data_b", COFF_ComdatSelect_NoDuplicates),
      T_COFF_DefSymbol_Secdef("data_c", COFF_ComdatSelect_Any), T_COFF_DefSymbol_Secdef("data_d", COFF_ComdatSelect_Any),
      T_COFF_DefSymbol_ExternFunc("entry", "entry", 0), T_COFF_DefSymbol_Extern("data_a", "data_a", 0), T_COFF_DefSymbol_Extern("data_b", "data_b", 0), T_COFF_DefSymbol_Extern("data_c", "data_c", 0), T_COFF_DefSymbol_Extern("data_d", "data_d", 0), T_COFF_DefSymbol_Extern("addresses", "addresses", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /opt:ref,icf /include:addresses icf_rdata_policy.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[4] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("a.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[1] != 0);
  T_Ok(vaddrs[0] != vaddrs[1]);
  T_Ok(vaddrs[2] != 0);
  T_Ok(vaddrs[2] == vaddrs[3]);
}

TEST(icf_cpp_identical_functions_fold)
{
  char source[] =
    "extern \"C\" __declspec(noinline) int a(void) { return 42; }\n"
    "extern \"C\" __declspec(noinline) int b(void) { return 42; }\n"
    "extern \"C\" int (* volatile pa)(void) = a;\n"
    "extern \"C\" int (* volatile pb)(void) = b;\n"
    "extern \"C\" int entry(void) { return pa == pb ? 0 : 1; }\n";

  T_Ok(t_write_file(str8_lit("icf_cpp_fold.cpp"), str8_cstring(source)));
  T_Ok(t_invoke_cl("/nologo /c /O2 /Gy /Zc:preprocessor /Fo:icf_cpp_fold.obj icf_cpp_fold.cpp"));
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:icf_cpp_fold.exe /opt:ref,icf /include:pa /include:pb icf_cpp_fold.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[2] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("icf_cpp_fold.exe"), vaddrs, ArrayCount(vaddrs)));
  T_Ok(vaddrs[0] != 0);
  T_Ok(vaddrs[0] == vaddrs[1]);
}

TEST(icf_cpp_multihop_functions_do_not_fold)
{
  char source[] =
    "__declspec(noinline) int leaf_a(void) { return 1; }\n"
    "__declspec(noinline) int leaf_b(void) { return 2; }\n"
    "__declspec(noinline) int mid_a(void) { return leaf_a(); }\n"
    "__declspec(noinline) int mid_b(void) { return leaf_b(); }\n"
    "__declspec(noinline) int top_a(void) { return mid_a(); }\n"
    "__declspec(noinline) int top_b(void) { return mid_b(); }\n"
    "int (* volatile p_top_a)(void) = top_a;\n"
    "int (* volatile p_top_b)(void) = top_b;\n"
    "int (* volatile p_mid_a)(void) = mid_a;\n"
    "int (* volatile p_mid_b)(void) = mid_b;\n"
    "int (* volatile p_leaf_a)(void) = leaf_a;\n"
    "int (* volatile p_leaf_b)(void) = leaf_b;\n"
    "int entry(void) {\n"
    "  if (p_top_a == p_top_b) { return 1; }\n"
    "  if (p_mid_a == p_mid_b) { return 2; }\n"
    "  if (p_leaf_a == p_leaf_b) { return 3; }\n"
    "  return 0;\n"
    "}\n";

  T_Ok(t_write_file(str8_lit("icf_cpp_multihop.c"), str8_cstring(source)));
  T_Ok(t_invoke_cl("/nologo /c /O2 /Gy /Zc:preprocessor /Fo:icf_cpp_multihop.obj icf_cpp_multihop.c"));
  T_Ok(g_last_exit_code == 0);

  t_invoke_linkerf("/nodefaultlib /subsystem:console /entry:entry /out:icf_cpp_multihop.exe /opt:ref,icf /include:p_top_a /include:p_top_b /include:p_mid_a /include:p_mid_b /include:p_leaf_a /include:p_leaf_b icf_cpp_multihop.obj");
  T_Ok(g_last_exit_code == 0);

  U64 vaddrs[6] = {0};
  T_Ok(t_read_exe_data_vaddrs(arena, str8_lit("icf_cpp_multihop.exe"), vaddrs, ArrayCount(vaddrs)));
  for EachIndex(i, ArrayCount(vaddrs)) {
    T_Ok(vaddrs[i] != 0);
  }
  T_Ok(vaddrs[0] != vaddrs[1]);
  T_Ok(vaddrs[2] != vaddrs[3]);
  T_Ok(vaddrs[4] != vaddrs[5]);
}

#endif

TEST(asan_discarded_associative_metadata)
{
  // ASan can share a filename across metadata belonging to different COMDATs.
  // link.exe tombstones references to a discarded associative child at RVA 0;
  // it does not redirect them to the winning owner's child or retain the loser.

  U8 pointers[24] = {5};
  pointers[8]  = 7;
  pointers[12] = 9;
  pointers[16] = 2;
  pointers[20] = 11;

  for EachIndex(obj_idx, 2) {
    T_Ok(t_write_def_obj(obj_idx ? "second.obj" : "first.obj",
                         ((T_COFF_DefObj){
      .machine = T_COFF_DefSetMachine(X64),

      .sections = (T_COFF_DefSection[]){
        {"owner", ".owner", obj_idx ? str8_lit("OWNER_B")    : str8_lit("OWNER_A"),   .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT},
        {"meta",  ".names", obj_idx ? str8_lit("SECOND.c\0") : str8_lit("FIRST.c\0"), .flags = "r:data@1", .raw_flags = COFF_SectionFlag_LnkCOMDAT},
        {"entry", ".text", str8_lit("\xC3"), .flags = "rx:code@1"},
        {obj_idx ? "pointers" : 0, ".data", str8_array_fixed(pointers), .flags = "rw:data@8",
          .relocs = (T_COFF_DefReloc[]){
            T_COFF_DefReloc(X64_Addr64,   0,  "filename"),
            T_COFF_DefReloc(X64_Addr32Nb, 8,  "filename"),
            T_COFF_DefReloc(X64_SecRel,   12, "filename"),
            T_COFF_DefReloc(X64_Section,  16, "filename"),
            T_COFF_DefReloc(X64_Rel32,    20, "filename"),
            {0}
          }
        },
        {0}
      },

      .symbols = (T_COFF_DefSymbol[]){
        {.type = obj_idx ? T_COFF_DefSymbol_Static : T_COFF_DefSymbol_ExternFunc, .name = "entry", .section = "entry"},
        T_COFF_DefSymbol_Secdef("owner", COFF_ComdatSelect_Any),
        T_COFF_DefSymbol_Extern("shared", "owner", 0),
        T_COFF_DefSymbol_Associative("meta", "owner"),
        T_COFF_DefSymbol_Static("filename", "meta", 3),
        {.type = obj_idx ? T_COFF_DefSymbol_Extern : 0, .name = "pointers", .section = "pointers"},
        {0}
      }

    })));
  }

  for EachIndex(reverse, 2) {
    for EachIndex(ref, 2) {
      t_invoke_linkerf("/subsystem:console /entry:entry /nodefaultlib /fixed:no /include:shared /include:pointers /out:assoc.exe /opt:%s,noicf %s",
                       ref     ? "ref" : "noref",
                       reverse ? "second.obj first.obj" : "first.obj second.obj");
      T_Ok(g_last_exit_code == 0);

      String8             image        = t_read_file(arena, str8_lit("assoc.exe"));
      PE_BinInfo          bin          = pe_bin_info_from_data(arena, image);
      COFF_SectionHeader *sections     = (COFF_SectionHeader *)(image.str + bin.section_table_range.min);
      COFF_SectionHeader *data         = 0;
      COFF_SectionHeader *names        = 0;
      COFF_SectionHeader *owner        = 0;
      COFF_SectionHeader *base_relocs  = 0;
      U32                 names_number = 0;

      for EachIndex(i, bin.section_count) {
        if (MemoryMatch(sections[i].name, ".data", 6))  { data = &sections[i];                      }
        if (MemoryMatch(sections[i].name, ".names", 7)) { names = &sections[i]; names_number = i+1; }
        if (MemoryMatch(sections[i].name, ".owner", 7)) { owner = &sections[i];                     }
        if (MemoryMatch(sections[i].name, ".reloc", 7)) { base_relocs = &sections[i];               }
      }

      T_Ok(data && names && owner && base_relocs);
      T_Ok(MemoryMatch(image.str + owner->foff, reverse ? "OWNER_B" : "OWNER_A", 7));
      T_Ok(MemoryMatch(image.str + names->foff, reverse ? "SECOND.c" : "FIRST.c", reverse ? 8 : 7));

      U64 addr64;
      U32 addr32nb, secrel, rel32; U16 section;
      MemoryCopy(&addr64,   image.str + data->foff, 8);
      MemoryCopy(&addr32nb, image.str + data->foff + 8, 4);
      MemoryCopy(&secrel,   image.str + data->foff + 12, 4);
      MemoryCopy(&section,  image.str + data->foff + 16, 2);
      MemoryCopy(&rel32,    image.str + data->foff + 20, 4);

      U32 target_voff = reverse ? names->voff + 3 : 0;
      T_Ok(addr64   == bin.image_base + target_voff + 5);
      T_Ok(addr32nb == target_voff + 7);
      T_Ok(secrel   == (reverse ? 3 : 0) + 9);
      T_Ok(section  == (reverse ? names_number : 0) + 2);
      T_Ok(rel32    == (target_voff - data->voff - 24 + 11));

      // Even the tombstoned ADDR64 still needs loader rebasing.
      U32 page;
      U16 fixup;
      MemoryCopy(&page, image.str + base_relocs->foff, 4);
      MemoryCopy(&fixup, image.str + base_relocs->foff + 8, 2);
      T_Ok((fixup >> 12) == 10 && page + (fixup & 0xfff) == data->voff);
    }
  }
}

TEST(coff_section_name_offsets)
{
  String8 expected  = str8_lit(".lcovfun$M");
  String8 encoded[] = {
    str8_lit("//AAAAAE"), str8_lit("//AAAAA+"), str8_lit("//AAAAA/"),
    str8_lit("//AAAABA"), str8_lit("//AAmJZ/"), str8_lit("//AAmJaA"),
    str8_lit("//AAyPM2"),
  };
  U64     offsets[] = {4, 62, 63, 64, 9999999, 10000000, 13169462};
  String8 table     = str8(push_array(arena, U8, 13169462 + 32), 13169462 + 32);
  for EachElement(i, offsets) {
    MemoryCopy(table.str + offsets[i], expected.str, expected.size + 1);

    COFF_SectionHeader header = {0};
    MemoryCopy(header.name, encoded[i].str, encoded[i].size);
    T_Ok(str8_match(coff_name_from_section_header(table, &header), expected, 0));

    if (offsets[i] <= 9999999) {
      String8 decimal = str8f(arena, "/%llu", offsets[i]);
      MemoryZeroStruct(&header);
      MemoryCopy(header.name, decimal.str, decimal.size);
      T_Ok(str8_match(coff_name_from_section_header(table, &header), expected, 0));
    }
  }

  String8 invalid[] = {
    str8_lit("//AAAAA!"),
    str8_lit("//"),
    str8_lit("////////"),
    str8_lit("//AAAAAE"), // offset exactly at the end of the short table below
    str8_lit("/9999999"),
  };
  String8 short_table = str8_prefix(table, 4);
  for EachElement(i, invalid) {
    COFF_SectionHeader header = {0};
    MemoryCopy(header.name, invalid[i].str, invalid[i].size);
    T_Ok(coff_name_from_section_header(short_table, &header).size == 0);
  }

  COFF_SectionHeader inline_header = {0};
  MemoryCopy(inline_header.name, ".text$mn", 8);
  T_Ok(str8_match(coff_name_from_section_header(str8_zero(), &inline_header), str8_lit(".text$mn"), 0));

  MemoryZeroStruct(&inline_header);
  T_Ok(coff_name_from_section_header(str8_zero(), &inline_header).size == 0);
}

TEST(overflow_export_ordinals)
{
  U64 export_count = max_U16 + 1;
  T_COFF_DefSymbol *symbols = push_array(arena, T_COFF_DefSymbol, export_count + 1);
  for EachIndex(i, export_count) {
    String8 name = str8f(arena, "foo_%llu", i);
    symbols[i] = (T_COFF_DefSymbol)T_COFF_DefSymbol_Extern((char*)name.str, "text", 0);
  }

  T_Ok(t_write_file(str8_lit("test.obj"), t_coff_from_def_obj(arena,
      (T_COFF_DefObj){
        .machine = T_COFF_DefSetMachine(X64),
        .sections = (T_COFF_DefSection[]){
          { "text", ".text", str8_lit("\xC3"), .flags="rx:code@1" },
          {0},
        },
        .symbols = symbols
      })));

  String8List list = {0};
  for EachIndex(i, export_count) {
    str8_list_pushf(arena, &list, "/EXPORT:foo_%llu,@%llu,NONAME", i, i);
  }
  String8 exports = str8_list_join(arena, &list, &(StringJoin){.sep = str8_lit("\n") });

  t_write_file(str8_lit("exports.rsp"), exports);

  t_invoke_linkerf("/subsystem:console /entry:foo test.obj @exports.rsp");

  T_Ok(g_errors.size > t_find_matchf(g_errors, "Error(*): exporting too many ordinals; PE doesn't support more than 0xffff ordinals"));
}

TEST(ambiguous_export)
{
  T_Ok(t_write_file(str8_lit("test.obj"), t_coff_from_def_obj(arena,
      (T_COFF_DefObj){
        .machine = T_COFF_DefSetMachine(X64),
        .sections = (T_COFF_DefSection[]){
          { "targets", ".exptest", str8_lit("\xC3\x90\xC3"), .flags="rx:code@1" },
          {0},
        },
        .symbols = (T_COFF_DefSymbol[]){
          T_COFF_DefSymbol_Extern("foo", "targets", 0),
          T_COFF_DefSymbol_Extern("bar", "targets", 2),
          {0}
        },
      })));

  enum {
    Expected_Noname  = 1 << 0,
    Expected_Private = 1 << 1,
    Expected_Data    = 1 << 2,
  };
  struct {
    char *directives;
    U64   warning_count;
    U64   target_offset;
    U64   ordinal;
    char *forwarder;
    U32   flags;
  } test_cases[] = {
    { "/export:foo /export:foo",       0, 0, 1, "", 0 },
    { "/export:foo,@3 /export:foo,@3", 0, 0, 3, "", 0 },

    { "/export:foo /export:foo=bar", 1, 0, 1, "", 0 },
    { "/export:foo=bar /export:foo", 1, 2, 1, "", 0 },

    { "/export:foo /export:foo=KERNEL32.Sleep",                     1, 0, 1, "", 0 },
    { "/export:foo=KERNEL32.Sleep /export:foo",                     1, 0, 1, "KERNEL32.Sleep", 0 },
    { "/export:foo=KERNEL32.Sleep /export:foo=KERNEL32.LoadModule", 1, 0, 1, "KERNEL32.Sleep", 0 },
    { "/export:foo=KERNEL32.LoadModule /export:foo=KERNEL32.Sleep", 1, 0, 1, "KERNEL32.LoadModule", 0 },
    { "/export:foo=KERNEL32.Sleep /export:foo=KERNEL32.Sleep",      0, 0, 1, "KERNEL32.Sleep", 0 },

    { "/export:foo /export:foo,PRIVATE",         1, 0, 1, "", 0 },
    { "/export:foo,PRIVATE /export:foo",         1, 0, 1, "", Expected_Private },
    { "/export:foo,PRIVATE /export:foo,PRIVATE", 0, 0, 1, "", Expected_Private },

    { "/export:foo /export:foo,DATA",      1, 0, 1, "", 0 },
    { "/export:foo,DATA /export:foo",      1, 0, 1, "", Expected_Data },
    { "/export:foo,DATA /export:foo,DATA", 0, 0, 1, "", Expected_Data },

    { "/export:foo,@3 /export:foo,@3,NONAME",        1, 0, 3, "", 0 },
    { "/export:foo,@3,NONAME /export:foo,@3",        1, 0, 3, "", Expected_Noname },
    { "/export:foo,@3,NONAME /export:foo,@3,NONAME", 0, 0, 3, "", Expected_Noname },

    { "/export:foo /export:foo,@0", 1, 0, 1, "", 0 },
    { "/export:foo /export:foo,@3", 1, 0, 1, "", 0 },
    { "/export:foo,@3 /export:foo", 1, 0, 3, "", 0 },

    { "/export:foo,@4 /export:foo,@3", 1, 0, 4, "", 0 },
    { "/export:foo,@3 /export:foo,@4", 1, 0, 3, "", 0 },
  };

  for EachElement(i, test_cases) {
    String8 dll_path = str8f(arena, "ambiguous_%llu.dll", i);
    String8 lib_path = str8f(arena, "ambiguous_%llu.lib", i);

    t_invoke_linkerf("test.obj /dll /noentry /nodefaultlib /opt:ref /opt:noicf /out:%S /implib:%S %s", dll_path, lib_path, test_cases[i].directives);
    T_Ok(g_last_exit_code == 0);

    // check both warning presence and absence
    U64 warning_count = 0;
    for (String8 text = g_errors; text.size; ) {
      warning_count += t_match_line(&text, str8_lit("Warning(*): RADLINK: conflicting declarations for export \"foo\"; keeping first declaration"));
    }
    if (warning_count != test_cases[i].warning_count) {
      t_errorf("case %llu: expected %llu ambiguity warnings, got %llu: %s\n",
               i, test_cases[i].warning_count, warning_count,
               test_cases[i].directives);
    }
    T_Ok(warning_count == test_cases[i].warning_count);

    if (test_cases[i].warning_count) {
      T_Ok(t_find_matchf(g_errors, "  first /EXPORT declared at: Command Line") != max_U64);
    } else {
      T_Ok(g_errors.size == 0);
    }

    String8 dll = t_read_file(arena, dll_path);
    T_Ok(dll.size != 0);

    PE_BinInfo            pe       = pe_bin_info_from_data(arena, dll);
    COFF_SectionHeader   *sections = (COFF_SectionHeader *)str8_substr(dll, pe.section_table_range).str;
    PE_ParsedExportTable  exports  = pe_exports_from_data(arena, pe.section_count, sections, dll, pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);

    T_Ok(exports.export_count == 1);
    if (exports.export_count != 1) { continue; }

    PE_ParsedExport exp = exports.exports[0];
    T_Ok(exp.ordinal == test_cases[i].ordinal);
    if (test_cases[i].flags & Expected_Noname) {
      T_Ok(exp.name.size == 0);
    } else {
      T_Ok(str8_match(exp.name, str8_lit("foo"), 0));
    }

    String8 expected_forwarder = str8_cstring(test_cases[i].forwarder);
    T_Ok(str8_match(exp.forwarder, expected_forwarder, 0));
    if (expected_forwarder.size == 0) {
      COFF_SectionHeader *target_section = coff_section_header_from_name(str8_zero(), sections, pe.section_count, str8_lit(".exptest"));
      T_Ok(target_section != 0);
      if (target_section) {
        T_Ok(exp.voff == target_section->voff + test_cases[i].target_offset);
      }
    }

    // verify short imports
    String8 lib        = t_read_file(arena, lib_path);
    B32     is_archive = coff_is_regular_archive(lib);
    T_Ok(is_archive);

    U64 short_import_count = 0;
    U64 foo_import_count = 0;
    U64 cursor = coff_regular_archive_member_iter_init(lib);
    COFF_ArchiveMember member = {0};
    while (coff_regular_archive_member_iter_next(lib, &cursor, &member)) {
      if ( ! coff_is_import(member.data)) {
        continue;
      }

      COFF_ShortImport imp = {0};
      U64              parsed_size = coff_parse_short_import(member.data, 0, &imp);
      T_Ok(parsed_size != 0);

      short_import_count += 1;
      if (str8_match(imp.func_name, str8_lit("foo"), 0)) {
        foo_import_count += 1;
        COFF_ImportType expected_type = (test_cases[i].flags & Expected_Data)
                                       ? COFF_ImportHeader_Data
                                       : COFF_ImportHeader_Code;
        T_Ok(imp.machine == COFF_MachineType_X64);
        T_Ok(imp.type == expected_type);
        if (test_cases[i].flags & Expected_Noname) {
          T_Ok(imp.import_by == COFF_ImportBy_Ordinal);
          T_Ok(imp.hint_or_ordinal == test_cases[i].ordinal);
        }
      }
    }

    U64 expected_import_count = (test_cases[i].flags & Expected_Private) ? 0 : 1;
    T_Ok(short_import_count == expected_import_count);
    T_Ok(foo_import_count == expected_import_count);
  }
}

TEST(force_missing_export)
{
  T_Ok(t_write_entry_obj());
  t_invoke_linkerf("/force /dll /noentry entry.obj /export:foo");
  T_Ok(g_last_exit_code == 0);
  T_Ok(g_errors.size > t_find_matchf(g_errors, "Error(*): RADLINK: unresolved export symbol: foo"));
}

#if 0

TEST(compressed_obj)
{
  T_Ok(t_write_entry_obj());
  T_Ok(t_invoke_linkerf("/compress entry.obj"));
  T_Ok(t_invoke_linkerf("/subsystem:console /entry:entry /nod entry.obj"));
}

TEST(mixed_segment_sizes)
{
  // generate object files with mixed segment sizes, linker must allocate correct backing for each object
  U64      segment_sizes[]  = { KB(64), KB(128), KB(512) };
  U64      segment_counts[] = { 3, 3, 3 };
  U64      segment_tails[]  = { 137, 11, 231 };
  char    *obj_names[]      = { "small.obj", "medium.obj", "large.obj" };
  char    *sect_names[]     = { ".small", ".medium", ".large" };
  String8  expected[ArrayCount(segment_sizes)] = {0};
  for EachElement(i, segment_sizes) {
    U64 size = segment_counts[i] * segment_sizes[i] + segment_tails[i];
    expected[i] = str8(push_array_no_zero(arena, U8, size), size);

    // populate sections with deterministic data
    U32 state = 0x12345678u + (U32)i;
    for EachIndex(k, size) {
      state ^= state << 13;
      state ^= state >> 17;
      state ^= state << 5;
      expected[i].str[k] = (U8)state;
    }

    T_Ok(t_write_def_obj(obj_names[i], (T_COFF_DefObj){
                         .machine = T_COFF_DefSetMachine(X64),
                         .sections = (T_COFF_DefSection[]){
                            { "payload", sect_names[i], expected[i], .flags = "rw:data@1" },
                            {0},
                         },
                        }));

    T_Ok(t_invoke_linkerf("/compress /rad_obj_segment_size:%llu %s", segment_sizes[i], obj_names[i]));
  }

  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/rad_log:debug /subsystem:console /entry:entry /nod /opt:noref /opt:noicf /rad_cfm_cache_cap:%llu /rad_cfm_worker_count:1 /out:a.exe entry.obj small.obj large.obj medium.obj", MB(8));

  // verify that linker prints correct error message on mixed segment sizes
  String8 output      = g_errors;
  U64     match_count = 0;
  while (output.size) {
    if (t_match_line(&output, str8_lit("Error(*): mixed segment sizes is not a supported case; please compress objects with the same segment size;*"))) {
      match_count += 1;
    }
  }
  T_Ok(match_count == 1);
}

TEST(pressure_cfm_cache)
{
  // generate object files with mixed segment sizes, linker must allocate correct backing for each object
  U64      segment_counts[] = { 30, 40, 30 };
  U64      segment_tails[]  = { 137, 11, 231 };
  char    *obj_names[]      = { "small.obj", "medium.obj", "large.obj" };
  char    *sect_names[]     = { ".small", ".medium", ".large" };
  String8  expected[ArrayCount(segment_counts)] = {0};

  U64 segment_size = KB(512);
  for EachElement(i, segment_counts) {
    U64 size = segment_counts[i] * segment_size + segment_tails[i];
    expected[i] = str8(push_array_no_zero(arena, U8, size), size);

    // populate sections with deterministic data
    U32 state = 0x12345678u + (U32)i;
    for EachIndex(k, size) {
      state ^= state << 13;
      state ^= state >> 17;
      state ^= state << 5;
      expected[i].str[k] = (U8)state;
    }

    T_Ok(t_write_def_obj(obj_names[i], (T_COFF_DefObj){
                         .machine = T_COFF_DefSetMachine(X64),
                         .sections = (T_COFF_DefSection[]){
                            { "payload", sect_names[i], expected[i], .flags = "rw:data@1" },
                            {0},
                         },
                        }));

    T_Ok(t_invoke_linkerf("/compress /rad_obj_segment_size:%llu %s", segment_size, obj_names[i]));
  }

  String8List objs_list = {0};
  for EachElement(i, obj_names) { str8_list_pushf(arena, &objs_list, obj_names[i]); }
  String8 objs = str8_list_join(arena, &objs_list, &(StringJoin){.sep=str8_lit(" ")});

  T_Ok(t_write_entry_obj());

  // retained payloads require the linker to read more segments than the CFM cache can hold;
  // by forcing a small cache cap, successful linking requires eviction
  T_Ok(t_invoke_linkerf("/rad_log:debug /subsystem:console /entry:entry /nod /opt:noref,noicf /rad_workers:1 /rad_cfm_worker_count:1 /rad_cfm_prefetch_size:0 /rad_cfm_cache_cap:%llu /out:a.exe entry.obj %S", 4 * segment_size, objs));

  // segment sizes that are greater than cache size must produce a linker error
  {
    t_invoke_linkerf("/rad_log:debug /subsystem:console /entry:entry /nod /opt:noref,noicf /rad_workers:1 /rad_cfm_worker_count:1 /rad_cfm_prefetch_size:0 /rad_cfm_cache_cap:%llu /out:a.exe entry.obj %S", KB(64), objs);

    U64 match_count = 0;
    for (String8 output = g_errors; output.size; ) {
      if (t_match_line(&output, str8_lit("Error(*): failed to open compressed file map, reason OutOfMemory, path *"))) {
        match_count += 1;
      }
    }
    T_Ok(match_count == 1);
  }
}
#endif

TEST(basic_librarian_test)
{
  T_Ok(t_write_def_obj("test.obj", (T_COFF_DefObj){
                       .machine  = T_COFF_DefSetMachine(X64),
                       .sections = (T_COFF_DefSection[]){
                         { "text", ".text", str8_lit_comp("foobar") },
                         {0}
                       },
                       .symbols = (T_COFF_DefSymbol[]){
                         T_COFF_DefSymbol_ExternFunc("foobar", "text", 0),
                         {0},
                       }
                       }));

  t_invoke_linkerf("/lib test.obj /out:test.lib");
  T_Ok(g_last_exit_code == 0);

  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /include:foobar /export:foobar /out:a.exe test.lib entry.obj");
  T_Ok(g_last_exit_code == 0);

  String8              exe    = t_read_file(arena, str8_lit("a.exe"));
  PE_BinInfo           pe     = pe_bin_info_from_data(arena, exe);
  COFF_SectionHeader  *sectab = (COFF_SectionHeader *)str8_substr(exe, pe.section_table_range).str;
  PE_ParsedExportTable exptab = pe_exports_from_data(arena, pe.section_count, sectab, exe, pe.data_dir_franges[PE_DataDirectoryIndex_EXPORT], pe.data_dir_vranges[PE_DataDirectoryIndex_EXPORT]);
  T_Ok(exptab.export_count == 1);
  PE_ParsedExport foobar = exptab.exports[0];
  T_Ok(str8_match(foobar.name, str8_lit("foobar"), 0));
}

#if OS_WINDOWS
TEST(input_with_long_path)
{
  String8 cwd = t_make_file_path(arena, str8_zero());

  U8 *folder      = push_array(arena, U8, 100 + 1);
  MemorySet(folder, 'f', 100);

  U8* filename = push_array(arena, U8, 100 + 1);
  MemorySet(filename, 'f', 100);

  String8 path1 = str8f(arena, "\\\\?\\%S%s", cwd, folder);
  T_Ok(make_directory(path1));

  String8 path2 = str8f(arena, "\\\\?\\%S%s\\%s", cwd, folder, folder);
  T_Ok(make_directory(path2));

  String8 obj = str8f(arena, "%S\\%s.obj", path2, filename);

  T_Ok(write_data_to_file_path(obj, t_make_entry_obj(arena)));
  t_invoke_linkerf("%S /dll /entry:entry", str8_skip(obj,4));
  T_Ok(g_last_exit_code == 0);
}
#endif

// TODO: linker currenlty skips over the IFC records and should instead load the .ifc; type merger also has to expand type index space with the help of IFC records
#if 0 && OS_WINDOWS
TEST(msvc_cpp_module)
{
  char *types_h = "#pragma once\n\
  struct Point {\n\
    int x;\n\
    int y;\n\
    __declspec(noinline) int sum() const {\n\
        return x + y;\n\
    }\n\
  };\n";

  char *main_cpp = "import \"types.h\";\n\
  int main() {\n\
    Point p{20, 22};\n\
    return p.sum();\n\
  }\n";

  T_Ok(t_write_file(str8_lit("types.h"), str8_cstring(types_h)));
  T_Ok(t_write_file(str8_lit("main.cpp"), str8_cstring(main_cpp)));

  T_Ok(t_invoke_cl("/experimental:ifcDebugRecords /nologo /std:c++20 /EHsc /MD /Od /Z7 /c /exportHeader /headerName:quote types.h /ifcOutput types.ifc /Fotypes.obj"));
  T_Ok(t_invoke_cl("/experimental:ifcDebugRecords /nologo /std:c++20 /EHsc /MD /Od /Z7 /c main.cpp /headerUnit:quote types.h=types.ifc /Fomain.obj"));
}
#endif

#if 0
TEST(defer_imp_link)
{
  T_COFF_DefLib bar_lib_any = {
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_DllImportStatic,
        .dll_import = { .name = "bar.dll" }
      },
      {
        .type = T_COFF_DefLibMember_Import,
        .import = { "bar.dll", "bar", COFF_ImportBy_Name, COFF_ImportHeader_Code, .hit_or_ordinal = 0 }
      },
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .machine  = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            {
              "text", ".text", str8_lit_comp("\xff\x25\x00\x00\x00\x00"), .flags = "rx:code"
            },
            {0}
          },
          .symbols  = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Undef("__imp_bar"),
            T_COFF_DefSymbol_ExternFunc("qwe", "text", 0),
            {0},
          }
        }
      },
      {0}
    }
  };

  T_COFF_DefLib foo_lib_any = {
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_DllImportStatic,
        .dll_import = { .name = "foo.dll" }
      },
      {
        .type = T_COFF_DefLibMember_Import,
        .import = { "foo.dll", "bar", COFF_ImportBy_Name, COFF_ImportHeader_Code, .hit_or_ordinal = 0 }
      },
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .machine  = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            {
              "text", ".text",
              str8_lit_comp("\xff\x25\x00\x00\x00\x00"),
              .flags = "rx:code",
              .relocs = (T_COFF_DefReloc[]){
                T_COFF_DefReloc(X64_Rel32, 2, "bar"),
                {0}
              }
            },
            {0}
          },
          .symbols  = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_Undef("bar"),
            T_COFF_DefSymbol_Undef("qwe"),
            T_COFF_DefSymbol_ExternFunc("thunk", "text", 0),
            {0},
          }
        }
      },
      {0}
    }
  };

  String8 bar_lib = t_coff_from_def_lib(arena, bar_lib_any);
  String8 foo_lib = t_coff_from_def_lib(arena, foo_lib_any);

  T_Ok(t_write_file(str8_lit("bar.lib"), bar_lib));
  T_Ok(t_write_file(str8_lit("foo.lib"), foo_lib));
  T_Ok(t_write_entry_obj());

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe bar.lib foo.lib entry.obj /include:thunk");
  T_Ok(g_last_exit_code == 0);
}
#endif

#if 0
TEST(reloc_apply_off_out_of_bounds)
{
  T_Ok(t_write_def_obj("bad.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      {
        "text", ".text", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rx:code@1",
        .relocs = (T_COFF_DefReloc[]){
          T_COFF_DefReloc(X64_Addr32, max_U32, "target"),
          {0}
        }
      },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_AbsStatic("target", 0),
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe bad.obj");
  T_Ok(g_last_exit_code != 0);
}
#endif

#if 0
TEST(lib_member_reloc_apply_off_out_of_bounds)
{
  T_Ok(t_write_def_lib("bad.lib", (T_COFF_DefLib){
    .emit_second_member = 1,
    .members = (T_COFF_DefLibMember[]){
      {
        .type = T_COFF_DefLibMember_Obj,
        .obj = {
          .path = str8_lit("bad_member.obj"),
          .machine = T_COFF_DefSetMachine(X64),
          .sections = (T_COFF_DefSection[]){
            {
              "data", ".data", str8_lit_comp("\x00\x00\x00\x00"), .flags = "rw:data@1",
              .relocs = (T_COFF_DefReloc[]){
                T_COFF_DefReloc(X64_Addr32, max_U32, "target"),
                {0}
              }
            },
            {0}
          },
          .symbols = (T_COFF_DefSymbol[]){
            T_COFF_DefSymbol_AbsStatic("target", 0),
            T_COFF_DefSymbol_Extern("bad", "data", 0),
            {0}
          }
        }
      },
      {0}
    }
  }));

  T_Ok(t_write_def_obj("entry.obj", (T_COFF_DefObj){
    .machine = T_COFF_DefSetMachine(X64),
    .sections = (T_COFF_DefSection[]){
      { "text", ".text", str8_lit_comp("\xC3"), .flags = "rx:code@1" },
      {0}
    },
    .symbols = (T_COFF_DefSymbol[]){
      T_COFF_DefSymbol_Extern("entry", "text", 0),
      {0}
    }
  }));

  t_invoke_linkerf("/subsystem:console /entry:entry /out:a.exe /include:bad entry.obj bad.lib");
  T_Ok(g_last_exit_code != 0);
}
#endif
