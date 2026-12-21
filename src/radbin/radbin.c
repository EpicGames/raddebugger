// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

global read_only String8 rb_file_format_display_name_table[] =
{
#define X(id, str, ...) str8_lit_comp(str),
  RB_FileFormat_XList
#undef X
};

typedef struct RB_OutputKindInfo RB_OutputKindInfo;
struct RB_OutputKindInfo
{
  String8 arg;
  String8 title;
};

global read_only RB_OutputKindInfo rb_output_kind_info_table[] =
{
#define X(id, arg_str, title_str) {str8_lit_comp(arg_str), str8_lit_comp(title_str)},
  RB_OutputKind_XList
#undef X
};

internal void
rb_print_help_divider(String8 title)
{
  char dashes[100];
  MemorySet(dashes, '-', sizeof(dashes));
  if (title.size != 0) {
    U64 prefix_len = 4 + title.size + 1;
    U64 tail_len   = prefix_len < sizeof(dashes) ? sizeof(dashes) - prefix_len : 3;
    fprintf(stderr, "--- %.*s %.*s\n", str8_varg(title), (int)tail_len, dashes);
  } else {
    fprintf(stderr, "%.*s\n", (int)sizeof(dashes), dashes);
  }
}

internal void
rb_help(void)
{
  fprintf(stderr, "  Options:\n");
  fprintf(stderr, "    --rdi            Specifies that the utility should convert debug information\n");
  fprintf(stderr, "                     data to the RAD Debug Info (.rdi) format.\n");
  fprintf(stderr, "    --dump           Specifies that the utility should dump textualized contents of\n");
  fprintf(stderr, "                     all input files.\n");
  fprintf(stderr, "    --breakpad       Specifies that the utility should convert debug information\n");
  fprintf(stderr, "                     data to the textual Breakpad format.\n");
  fprintf(stderr, "    --stripped       Converts the same debug information subset as --breakpad,\n");
  fprintf(stderr, "                     but writes RAD Debug Info (.rdi) instead of Breakpad text.\n");
  fprintf(stderr, "    --voff2line      Specifies that the utility should map a virtual offset to a line.\n");
  fprintf(stderr, "    --out:<path>     Specifies the path to which output data should be written. If\n");
  fprintf(stderr, "                     not specified, the utility will choose a fallback. If dumping\n");
  fprintf(stderr, "                     textual contents, the utility will write to `stdout`. If\n");
  fprintf(stderr, "                     converting to another format, the utility will form a path by\n");
  fprintf(stderr, "                     changing the extension of input files accordingly.\n");
  fprintf(stderr, "    --arch:<name>    Architecture hint for all inputs and their debug companions.\n");
  fprintf(stderr, "                     Names: x64 (x86_64/amd64), x86 (i386/i686), arm64 (aarch64),\n");
  fprintf(stderr, "                     arm32 (arm). Defaults to the host architecture for multi-image\n");
  fprintf(stderr, "                     selection; exactly one matching slice must exist. Thin inputs\n");
  fprintf(stderr, "                     keep their architecture unless an explicit hint requires a match.\n");
  fprintf(stderr, "    --deterministic  Turns off all sources of non-determinism in generated output,\n");
  fprintf(stderr, "                     like build names, versions, and dates.\n");
  fprintf(stderr, "    --force          Skips executable and debug file identity matching (PE/PDB\n");
  fprintf(stderr, "                     GUID/age, ELF build ID, and Mach-O UUID).\n");
  fprintf(stderr, "    --verbose        Outputs all log information collected during execution.\n");
  
  fprintf(stderr, "\n");
  fprintf(stderr, "  There are also operation-specific arguments. To see them, run this binary with\n");
  fprintf(stderr, "  the operation selected, with no additional inputs (e.g. `radbin --rdi`).\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("Usage Examples"));
  
  fprintf(stderr, "  radbin --rdi program.exe\n");
  fprintf(stderr, "  Find the debug info for `program.exe`, if any, and converts it to RDI.\n");
  fprintf(stderr, "\n");
  
  fprintf(stderr, "  radbin program.pdb --out:program.rdi\n");
  fprintf(stderr, "  Converts `program.pdb` to RDI, and stores it in `program.rdi`.\n");
  fprintf(stderr, "\n");
  
  fprintf(stderr, "  radbin --dump program.rdi\n");
  fprintf(stderr, "  Outputs the textual dump of the debug information stored in `program.rdi`.\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("Description"));
  fprintf(stderr, "  This utility provides a number of operations relating to executable image and\n");
  fprintf(stderr, "  debug information formats. It can convert debug information to the RAD Debug\n");
  fprintf(stderr, "  Info (.rdi) format. It can also parse and dump textualized contents of several\n");
  fprintf(stderr, "  formats, including PDB, PE, ELF, Mach-O, and RDI. It also supports converting debug\n");
  fprintf(stderr, "  information to the textual Breakpad format.\n");
}

internal void
rb_converter_help(void)
{
  fprintf(stderr, "  Options:\n");
  fprintf(stderr, "    --compress                       Compresses the RDI file's contents with LZB.\n");
  fprintf(stderr, "    --compress-zstd[:LEVEL]          Uses Zstd (default level 9); overrides --compress.\n");
  fprintf(stderr, "                                     Negative levels favor speed; 0 selects Zstd's default (3).\n");
  fprintf(stderr, "    --only:<comma delimited names>   Specifies that only the named subsets of debug\n");
  fprintf(stderr, "                                     information should be generated. See below for\n");
  fprintf(stderr, "                                     a list of valid debug info subset names.\n");
  fprintf(stderr, "    --omit:<comma delimited names>   Specifies that the named subsets of debug\n");
  fprintf(stderr, "                                     information should not be generated. See below\n");
  fprintf(stderr, "                                     for a list of valid debug info subset names.\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("RAD Debug Info Subset Names"));
#define X(name, name_lower) fprintf(stderr, "  - " #name_lower "\n");
#define Y(name, name_lower) X(name, name_lower)
  RDIM_Subset_XList
#undef X
#undef Y
}

internal void
rb_breakpad_help(void)
{
  fprintf(stderr, "  Options:\n");
  fprintf(stderr, "    --breakpad_module_name:<name>\n");
  fprintf(stderr, "                     Override the module name emitted in the MODULE header.\n");
  fprintf(stderr, "    --breakpad_remap_path:<from>=<to>\n");
  fprintf(stderr, "                     Remap a directory prefix in FILE records before optional case fixup\n");
  fprintf(stderr, "                     and prefix stripping. May be specified multiple times (or comma-separated);\n");
  fprintf(stderr, "                     prefixes are matched case-insensitively and slash-insensitively, longest first.\n");
  fprintf(stderr, "                     Example: \"-breakpad_remap_path:Z:/UEVFS/Root=C:/devel/project\"\n");
  fprintf(stderr, "    --breakpad_fix_path_case\n");
  fprintf(stderr, "                     Resolve real filesystem casing for FILE paths on disk (Windows).\n");
  fprintf(stderr, "                     When --breakpad_strip_path_prefix is also set, only paths matching\n");
  fprintf(stderr, "                     the strip prefix are resolved against the local filesystem.\n");
  fprintf(stderr, "    --breakpad_strip_path_prefix:<path>\n");
  fprintf(stderr, "                     Match a directory prefix case-insensitively, ignoring slash direction,\n");
  fprintf(stderr, "                     then remove it and normalize remaining slashes to '/'.\n");
  fprintf(stderr, "                     Unmatched paths are unchanged; no filesystem lookups are performed\n");
  fprintf(stderr, "                     unless --breakpad_fix_path_case is also set.\n");
  fprintf(stderr, "                     Example: \"-breakpad_strip_path_prefix:c:\\devel\\projects\"\n");
  fprintf(stderr, "    --breakpad_multiple_symbols\n");
  fprintf(stderr, "                     Emit the 'm' marker on PUBLIC records with multiple aliased symbols.\n");
  fprintf(stderr, "    --breakpad_inlines\n");
  fprintf(stderr, "                     Emit INLINE_ORIGIN and INLINE records and expand line spans to innermost inlined lines.\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("Description"));
  fprintf(stderr, "  All input files specified on the command line will be dumped. The following\n");
  fprintf(stderr, "  formats are currently supported: PE, COFF, RDI, ELF, and x64/ARM64 Mach-O.\n");
  fprintf(stderr, "\n");
  fprintf(stderr, "  Pass a dSYM bundle (.dSYM), its DWARF file, or a .dSYM.zip archive.\n");
  fprintf(stderr, "  ZIP/ZIP64 Stored and Deflate archives are read in memory; exactly one\n");
  fprintf(stderr, "  DWARF member is required. Use the global --arch:<name> option to select\n");
  fprintf(stderr, "  a unique slice in a fat Mach-O input (including zipped dSYMs).\n");
}

internal void
rb_stripped_help(void)
{
  fprintf(stderr, "  Options:\n");
  fprintf(stderr, "    --compress               Compresses the RDI file's contents with LZB.\n");
  fprintf(stderr, "    --compress-zstd[:LEVEL]  Uses Zstd (default level 9); overrides --compress.\n");
  fprintf(stderr, "                             Negative levels favor speed; 0 selects Zstd's default (3).\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("Usage Examples"));
  fprintf(stderr, "  radbin --stripped program.pdb --out:program.stripped.rdi\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("Description"));
  fprintf(stderr, "  Converts native debug information to a stripped version of RDI,\n");
  fprintf(stderr, "  that can be used to symbolize callstacks.\n");
  fprintf(stderr, "\n");
  fprintf(stderr, "  Existing RDI inputs are not supported for stripping.\n");
}

internal void
rb_voff2line_help(void)
{
  fprintf(stderr, "  Options:\n");
  fprintf(stderr, "    --voff:<offset>  Specifies the virtual offset to map to a source line.\n");
}

internal void
rb_dump_help(void)
{
  fprintf(stderr, "  Options:\n");
  fprintf(stderr, "    --only:<comma delimited names>   Specifies that only the named subsets should\n");
  fprintf(stderr, "                                     be dumped. See below for a list of valid\n");
  fprintf(stderr, "                                     subset names.\n");
  fprintf(stderr, "    --omit:<comma delimited names>   Specifies that the named subsets should not\n");
  fprintf(stderr, "                                     be dumped. See below for a list of valid\n");
  fprintf(stderr, "                                     subset names.\n");
  fprintf(stderr, "    --verbose                        Dump more format details.\n");
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("RDI Sections"));
#define X(name, name_lower, title) fprintf(stderr, "  - " #name_lower "\n");
  RDI_DumpSubset_XList
#undef X
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("DWARF Sections"));
#define X(_N, _L, ...) if (DW_SectionKind_##_N != DW_SectionKind_Null) { fprintf(stderr, "  - " _L "\n"); }
  DW_SectionKind_XList
#undef X
  fprintf(stderr, "\n");
  
  rb_print_help_divider(s("Description"));
  fprintf(stderr, "  All input files specified on the command line will be dumped. Currently, only\n");
  fprintf(stderr, "  RDI files are supported.\n");
}

internal void
rb_print_help(RB_OutputKind output_kind)
{
  Temp scratch = scratch_begin(0, 0);
  if (output_kind != RB_OutputKind_Null) {
    rb_print_help_divider(str8f(scratch.arena, "%S Help", rb_output_kind_info_table[output_kind].title));
  } else {
    rb_print_help_divider(s("Help"));
  }
  fprintf(stderr, "  %s\n\n", BUILD_TITLE_STRING_LITERAL);
  if (output_kind != RB_OutputKind_Null) {
    fprintf(stderr, "  To see top-level options for radbin, run the binary with no arguments.\n\n");
  }
  scratch_end(scratch);
  
  switch (output_kind) {
    default:
    case RB_OutputKind_Null:      { rb_help();           } break;
    case RB_OutputKind_RDI:       { rb_converter_help(); } break;
    case RB_OutputKind_Dump:      { rb_dump_help();      } break;
    case RB_OutputKind_Breakpad:  { rb_breakpad_help();  } break;
    case RB_OutputKind_Stripped:  { rb_stripped_help();  } break;
    case RB_OutputKind_VOff2Line: { rb_voff2line_help(); } break;
  }
}

internal ZIP_Entry *
rb_find_dwarf_input_in_dsym_zip(ZIP_Archive *zip, String8 *error)
{
  ZIP_Entry *result          = 0;
  String8    bundle_marker   = s(".dSYM/Contents/Resources/DWARF/");
  String8    contents_marker = s("Contents/Resources/DWARF/");
  for EachIndex(idx, zip->count) {
    ZIP_Entry *entry = &zip->entries[idx];
    String8    name  = entry->name;
    if (str8_match(str8_prefix(name, 9), s("__MACOSX/"), 0) || str8_find_needle(name, 0, s("/__MACOSX/"), 0) < name.size) {
      continue;
    }
    
    U64     marker = str8_find_needle(name, 0, bundle_marker, 0);
    String8 leaf   = {0};
    if (marker < name.size) {
      leaf = str8_skip(name, marker + bundle_marker.size);
    }
    // also accept an archive made from inside the dSYM bundle
    else if (str8_match(str8_prefix(name, contents_marker.size), contents_marker, 0)) {
      leaf = str8_skip(name, contents_marker.size);
    }
    
    // no matching DWARF directory, or the entry names the directory itself
    if (leaf.size == 0) { continue; }
    
    // DWARF image must be a direct child, not a subdirectory or nested file
    if (str8_find_needle(leaf, 0, s("/"), StringMatchFlag_SlashInsensitive) < leaf.size) { continue; }
    
    // AppleDouble entries contain resource forks/metadata, not the image bytes
    if (str8_match(str8_prefix(leaf, 2), s("._"), 0)) {
      continue;
    }
    
    // finder may include its directory-view metadata in the archive
    if (str8_match(leaf, s(".DS_Store"), 0)) {
      continue;
    }
    
    // current-directory component does not identify a DWARF file
    if (str8_match(leaf, s("."), 0)) { continue; }
    
    // parent-directory component does not identify a DWARF file either
    if (str8_match(leaf, s(".."), 0)) { continue; }
    
    for EachIndex(ch, leaf.size) {
      if (leaf.str[ch] < 0x20 || leaf.str[ch] == 0x7f) {
        *error = s("Invalid DWARF member filename in dSYM ZIP");
        result = 0;
        goto done;
      }
    }
    
    if (result != 0) {
      *error = s("Multiple DWARF files in dSYM ZIP; provide one dSYM per input");
      result = 0;
      goto done;
    }
    
    result = entry;
  }
  
  if (result == 0) {
    *error = s("No DWARF file found in dSYM ZIP");
  }
  
  done:;
  return result;
}

internal String8
rb_normalize_dir_prefix(Arena *arena, String8 dir)
{
  String8 result = str8_copy(arena, dir);
  for EachIndex(i, result.size) {
    if (result.str[i] == '\\') {
      result.str[i] = '/';
    }
  }
  while (result.size > 1 && result.str[result.size - 1] == '/' && result.str[result.size - 2] == '/') {
    result.size -= 1;
  }
  if (result.size != 0 && result.str[result.size - 1] != '/') {
    result = str8_cat(arena, result, s("/"));
  }
  return result;
}

internal String8
rb_forward_slashes_from_str8(Arena *arena, String8 path)
{
  B32 has_backslash = 0;
  for EachIndex(i, path.size) {
    if (path.str[i] == '\\') {
      has_backslash = 1;
      break;
    }
  }
  if ( ! has_backslash) {
    return path;
  }
  String8 result = str8_copy(arena, path);
  for EachIndex(i, result.size) {
    if (result.str[i] == '\\') {
      result.str[i] = '/';
    }
  }
  return result;
}

internal B32
rb_parse_breakpad_path_remaps(Arena *arena, CmdLine *cmdline, String8Array *from_out, String8Array *to_out, String8 *error_out)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8List from_list = {0};
  String8List to_list   = {0};
  B32 ok = 1;
  B32 after_passthrough = 0;
  
  for (U64 arg_idx = 1; arg_idx < cmdline->argc; arg_idx += 1) {
    String8 raw = str8_cstring(cmdline->argv[arg_idx]);
    if (after_passthrough) {
      break;
    }
    if (str8_match(raw, s("--"), 0)) {
      after_passthrough = 1;
      continue;
    }
    
    String8 opt = raw;
    if (str8_match(str8_prefix(opt, 2), s("--"), 0)) {
      opt = str8_skip(opt, 2);
    } else if (str8_match(str8_prefix(opt, 1), s("-"), 0)) {
      opt = str8_skip(opt, 1);
    } else if (OperatingSystem_CURRENT == OperatingSystem_Windows && str8_match(str8_prefix(opt, 1), s("/"), 0)) {
      opt = str8_skip(opt, 1);
    } else {
      continue;
    }
    
    U64 colon_pos = str8_find_needle(opt, 0, s(":"), 0);
    U64 eq_pos    = str8_find_needle(opt, 0, s("="), 0);
    U64 sep_pos   = Min(colon_pos, eq_pos);
    String8 name  = str8_prefix(opt, sep_pos);
    if ( ! str8_match(name, s("breakpad_remap_path"), 0)) {
      continue;
    }
    if (sep_pos >= opt.size) {
      *error_out = s("--breakpad_remap_path requires <from>=<to>.");
      ok = 0;
      break;
    }
    String8 spec = str8_skip(opt, sep_pos + 1);
    U8 splits[] = { ',' };
    String8List entries = str8_split(scratch.arena, spec, splits, ArrayCount(splits), StringSplitFlag_KeepEmpties);
    if (entries.node_count == 0) {
      *error_out = s("--breakpad_remap_path requires <from>=<to>.");
      ok = 0;
      break;
    }
    for EachNode(n, String8Node, entries.first) {
      U64 map_eq = str8_find_needle(n->string, 0, s("="), 0);
      if (map_eq == 0 || map_eq + 1 >= n->string.size ||
          str8_find_needle(n->string, map_eq + 1, s("="), 0) < n->string.size) {
        *error_out = s("--breakpad_remap_path entries must be <from>=<to> with nonempty paths.");
        ok = 0;
        break;
      }
      String8 from = rb_normalize_dir_prefix(arena, str8_prefix(n->string, map_eq));
      String8 to   = rb_normalize_dir_prefix(arena, str8_skip(n->string, map_eq + 1));
      str8_list_push(scratch.arena, &from_list, from);
      str8_list_push(scratch.arena, &to_list, to);
    }
    if ( ! ok) {
      break;
    }
  }
  
  if (ok && from_list.node_count != 0) {
    String8Array from_arr = str8_array_from_list(arena, &from_list);
    String8Array to_arr   = str8_array_from_list(arena, &to_list);
    // Stable insertion sort by descending from-prefix length so more specific prefixes match first.
    for (U64 i = 1; i < from_arr.count; i += 1) {
      String8 key_from = from_arr.v[i];
      String8 key_to   = to_arr.v[i];
      U64 j = i;
      while (j > 0 && from_arr.v[j - 1].size < key_from.size) {
        from_arr.v[j] = from_arr.v[j - 1];
        to_arr.v[j]   = to_arr.v[j - 1];
        j -= 1;
      }
      from_arr.v[j] = key_from;
      to_arr.v[j]   = key_to;
    }
    *from_out = from_arr;
    *to_out   = to_arr;
  }
  
  scratch_end(scratch);
  return ok;
}

#if OS_WINDOWS
typedef struct RB_DirCaseEntry RB_DirCaseEntry;
struct RB_DirCaseEntry
{
  RB_DirCaseEntry *next;
  U64              hash;
  String8          lower_name;
  String8          real_name;
};

typedef struct RB_DirCaseNode RB_DirCaseNode;
struct RB_DirCaseNode
{
  RB_DirCaseNode   *next;
  U64               hash;
  String8           lower_dir;
  U64               entry_slots_count;
  RB_DirCaseEntry **entry_slots;
};

typedef struct RB_PathCaseCache
{
  Arena           *arena;
  RWMutex          rw_mutex;
  U64              dir_slots_count;
  RB_DirCaseNode **dir_slots;
} RB_PathCaseCache;

internal RB_PathCaseCache *
rb_path_case_cache_alloc(Arena *arena)
{
  RB_PathCaseCache *cache = push_array(arena, RB_PathCaseCache, 1);
  cache->arena            = arena_alloc();
  cache->rw_mutex         = rw_mutex_alloc();
  cache->dir_slots_count  = 4096;
  cache->dir_slots        = push_array(arena, RB_DirCaseNode *, cache->dir_slots_count);
  return cache;
}

internal void
rb_path_case_cache_release(RB_PathCaseCache *cache)
{
  if (cache != 0) {
    rw_mutex_release(cache->rw_mutex);
    arena_release(cache->arena);
  }
}

internal String8
rb_path_case_lookup_child(Arena *arena, RB_PathCaseCache *cache, String8 dir_path, String8 child_name)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8 lower_dir  = lower_from_str8(scratch.arena, dir_path);
  String8 lower_name = lower_from_str8(scratch.arena, child_name);
  U64 dir_hash       = u64_hash_from_str8(lower_dir);
  U64 dir_slot       = dir_hash % cache->dir_slots_count;
  
  RB_DirCaseNode *dir_node = 0;
  RWMutexScope(cache->rw_mutex, 0) {
    for (RB_DirCaseNode *n = cache->dir_slots[dir_slot]; n != 0; n = n->next) {
      if (n->hash == dir_hash && str8_match(n->lower_dir, lower_dir, 0)) {
        dir_node = n;
        break;
      }
    }
  }
  
  if (dir_node == 0) {
    // Enumerate the directory outside the write lock, then commit once.
    String8List real_names = {0};
    FileIter *iter = file_iter_begin(scratch.arena, dir_path, 0);
    for (FileInfo info = {0}; file_iter_next(scratch.arena, iter, &info);) {
      str8_list_push(scratch.arena, &real_names, info.name);
    }
    file_iter_end(iter);
    
    RWMutexScope(cache->rw_mutex, 1) {
      for (RB_DirCaseNode *n = cache->dir_slots[dir_slot]; n != 0; n = n->next) {
        if (n->hash == dir_hash && str8_match(n->lower_dir, lower_dir, 0)) {
          dir_node = n;
          break;
        }
      }
      if (dir_node == 0) {
        dir_node = push_array(cache->arena, RB_DirCaseNode, 1);
        dir_node->hash      = dir_hash;
        dir_node->lower_dir = str8_copy(cache->arena, lower_dir);
        if (real_names.node_count != 0) {
          dir_node->entry_slots_count = Max(16, real_names.node_count * 2);
          dir_node->entry_slots       = push_array(cache->arena, RB_DirCaseEntry *, dir_node->entry_slots_count);
          for EachNode(rn, String8Node, real_names.first) {
            String8 e_lower = lower_from_str8(cache->arena, rn->string);
            U64     e_hash  = u64_hash_from_str8(e_lower);
            U64     e_slot  = e_hash % dir_node->entry_slots_count;
            RB_DirCaseEntry *entry = push_array(cache->arena, RB_DirCaseEntry, 1);
            entry->hash       = e_hash;
            entry->lower_name = e_lower;
            entry->real_name  = str8_copy(cache->arena, rn->string);
            SLLStackPush(dir_node->entry_slots[e_slot], entry);
          }
        }
        SLLStackPush(cache->dir_slots[dir_slot], dir_node);
      }
    }
  }
  
  String8 result = {0};
  if (dir_node != 0 && dir_node->entry_slots_count != 0) {
    U64 name_hash = u64_hash_from_str8(lower_name);
    U64 name_slot = name_hash % dir_node->entry_slots_count;
    for EachNode(e, RB_DirCaseEntry, dir_node->entry_slots[name_slot]) {
      if (e->hash == name_hash && str8_match(e->lower_name, lower_name, 0)) {
        result = str8_copy(arena, e->real_name);
        break;
      }
    }
  }
  
  scratch_end(scratch);
  return result;
}

internal String8
rb_fix_path_case_under_root(Arena *arena, RB_PathCaseCache *cache, String8 root_prefix, String8 path)
{
  // root_prefix is normalized with forward slashes and trailing '/'.
  // path is normalized with forward slashes.
  // If root_prefix is nonempty, resolve components starting after root_prefix; otherwise resolve after drive prefix (e.g. "C:/").
  U64 start_off = 0;
  if (root_prefix.size != 0) {
    if (path.size <= root_prefix.size ||
        !str8_match(str8_prefix(path, root_prefix.size), root_prefix, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive)) {
      return path;
    }
    start_off = root_prefix.size;
  } else if (path.size >= 3 && path.str[1] == ':' && path.str[2] == '/') {
    start_off = 3;
  } else {
    return path;
  }
  
  Temp scratch = scratch_begin(&arena, 1);
  String8 result = str8_copy(arena, path);
  // Copy root_prefix casing for the prefix portion so filesystem queries use its casing.
  if (root_prefix.size != 0) {
    MemoryCopy(result.str, root_prefix.str, root_prefix.size);
  }
  
  U64 cursor = start_off;
  while (cursor < result.size) {
    U64 seg_start = cursor;
    while (cursor < result.size && result.str[cursor] != '/') {
      cursor += 1;
    }
    U64 seg_len = cursor - seg_start;
    if (seg_len != 0) {
      String8 parent_dir = str8_prefix(result, seg_start > 1 ? seg_start - 1 : seg_start);
      String8 seg        = str8(result.str + seg_start, seg_len);
      String8 real_name  = rb_path_case_lookup_child(scratch.arena, cache, parent_dir, seg);
      if (real_name.size == 0) {
        // Component does not exist on disk; leave remaining segments unchanged.
        break;
      }
      if (real_name.size == seg_len) {
        MemoryCopy(result.str + seg_start, real_name.str, seg_len);
      } else {
        // Rare case where UTF-8 byte length differs after case resolution.
        String8 prefix = str8_prefix(result, seg_start);
        String8 suffix = str8_skip(result, seg_start + seg_len);
        result = str8f(arena, "%S%S%S", prefix, real_name, suffix);
        cursor = seg_start + real_name.size;
      }
    }
    if (cursor < result.size && result.str[cursor] == '/') {
      cursor += 1;
    }
  }
  
  scratch_end(scratch);
  return result;
}
#endif

internal String8
rb_breakpad_file_path(Arena        *arena,
                      String8Array  remap_from,
                      String8Array  remap_to,
                      B32           fix_path_case,
                      void         *case_cache,
                      String8       strip_prefix,
                      String8       path)
{
  String8 result = path;
  
  // 1. Remap virtual/build prefixes to local paths (longest matching prefix first).
  for EachIndex(i, remap_from.count) {
    String8 from = remap_from.v[i];
    if (from.size != 0 && result.size > from.size &&
        str8_match(str8_prefix(result, from.size), from, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive)) {
      String8 tail = rb_forward_slashes_from_str8(arena, str8_skip(result, from.size));
      result = str8_cat(arena, remap_to.v[i], tail);
      break;
    }
  }
  
  // 2. Optionally resolve real on-disk casing (Windows only).
#if OS_WINDOWS
  if (fix_path_case && case_cache != 0) {
    result = rb_forward_slashes_from_str8(arena, result);
    result = rb_fix_path_case_under_root(arena, (RB_PathCaseCache *)case_cache, strip_prefix, result);
  }
#else
  (void)fix_path_case;
  (void)case_cache;
#endif
  
  // 3. Strip root prefix and normalize remaining slashes to '/'.
  if (strip_prefix.size != 0 && result.size > strip_prefix.size &&
      str8_match(str8_prefix(result, strip_prefix.size), strip_prefix, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive)) {
    result = rb_forward_slashes_from_str8(arena, str8_skip(result, strip_prefix.size));
  }
  
  return result;
}

internal String8
rb_breakpad_cpu_from_arch(Arch arch)
{
  String8 result = {0};
  switch (arch) {
    case Arch_x64:   result = s("x86_64"); break;
    case Arch_x86:   result = s("x86");    break;
    case Arch_arm64: result = s("arm64");  break;
    default: break;
  }
  return result;
}

internal Arch
rb_pdb_arch_from_stream_table(Arena *arena, String8 data, MSF_RawStreamTable *streams)
{
  String8        dbi_data = msf_data_from_stream_number(arena, data, streams, PDB_FixedStream_Dbi);
  PDB_DbiParsed *dbi      = pdb_dbi_from_data(arena, dbi_data);
  return arch_from_coff_machine(dbi->machine_type);
}

internal String8
rb_hex_upper_from_data(Arena *arena, String8 data)
{
  String8 result = str8(push_array_no_zero(arena, U8, data.size*2), data.size*2);
  for EachIndex(idx, data.size) {
    result.str[idx*2 + 0] = "0123456789ABCDEF"[data.str[idx] >> 4];
    result.str[idx*2 + 1] = "0123456789ABCDEF"[data.str[idx] & 15];
  }
  return result;
}

internal String8
rb_string_from_rdi_parse_status(RDI_ParseStatus status)
{
  String8 result = s("unknown error");
  switch (status) {
    case RDI_ParseStatus_Good:                       result = s("good");                         break;
    case RDI_ParseStatus_HeaderDoesNotMatch:         result = s("header does not match");        break;
    case RDI_ParseStatus_UnsupportedVersionNumber:   result = s("unsupported version");          break;
    case RDI_ParseStatus_InvalidDataSecionLayout:    result = s("invalid data section layout");  break;
    case RDI_ParseStatus_UnsupportedSectionEncoding: result = s("unsupported section encoding"); break;
    case RDI_ParseStatus_DecompressionFailed:        result = s("section decompression failed"); break;
    default: break;
  }
  return result;
}

internal RDI_ParseStatus
rb_rdi_parse_and_decompress(Arena *arena, String8 data, B32 decompress, RDI_Parsed *out)
{
  RDI_ParseStatus status = rdi_parse(data.str, data.size, out);
  if (status == RDI_ParseStatus_Good && decompress && rdi_has_compressed_sections(out)) {
    U64  size    = rdi_decompressed_size_from_parsed(out);
    U8  *decoded = size != 0 ? push_array_no_zero(arena, U8, size) : 0;
    status = rdi_decompress_parsed(decoded, size, out);
    if (status == RDI_ParseStatus_Good) {
      status = rdi_parse(decoded, size, out);
    }
  }
  return status;
}

internal RB_FileFormat
rb_file_format_from_data(String8 data)
{
  RB_FileFormat result    = RB_FileFormat_Null;
  U64           rdi_magic = RDI_MAGIC_CONSTANT;
  if      (msf_check_magic_20(data) || msf_check_magic_70(data)) { result = RB_FileFormat_PDB; }
  else if (pe_check_magic(data))                                 { result = RB_FileFormat_PE;  }
  else if (str8_match(str8_prefix(data, sizeof(rdi_magic)), str8_struct(&rdi_magic), 0))                                 { result = RB_FileFormat_RDI;              }
  else if (str8_match(str8_prefix(data, sizeof(g_coff_archive_sig)), str8_array_fixed(g_coff_archive_sig), 0))           { result = RB_FileFormat_COFF_Archive;     }
  else if (str8_match(str8_prefix(data, sizeof(g_coff_thin_archive_sig)), str8_array_fixed(g_coff_thin_archive_sig), 0)) { result = RB_FileFormat_COFF_ThinArchive; }
  else if (macho_check_magic(data))                              { result = RB_FileFormat_Macho;       }
  else if (elf_check_magic(data))                                { result = RB_FileFormat_ELF;         }
  else if (coff_is_big_obj(data))                                { result = RB_FileFormat_COFF_BigOBJ; }
  else if (coff_is_obj(data))                                    { result = RB_FileFormat_COFF_OBJ;    }
  return result;
}

internal String8
rb_breakpad_debug_id_from_guid_age(Arena *arena, Guid guid, U32 age)
{
  return str8f(arena, "%08X%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X%X",
               guid.data1, guid.data2, guid.data3,
               guid.data4[0], guid.data4[1], guid.data4[2], guid.data4[3],
               guid.data4[4], guid.data4[5], guid.data4[6], guid.data4[7], age);
}

internal RB_InputImage
rb_input_image_from_data(Arena *arena, RB_FileFormat format, String8 data, Arch arch_hint, B32 arch_hint_is_explicit)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  RB_InputImage result        = {.data = data};
  Arch          required_arch = arch_hint_is_explicit ? arch_hint : Arch_Null;
  
  if (format == RB_FileFormat_Macho) {
    B32         is_fat = data.size >= sizeof(U32) && macho_is_fat_magic(memory_read32(data.str));
    MACHO_Slice slice  = macho_slice_from_data(scratch.arena, data, is_fat ? arch_hint : required_arch);
    result.error = slice.error;
    result.arch  = slice.arch;
    if (slice.valid) { result.data = slice.data; }
  } else if (arch_hint_is_explicit) {
    switch (format) {
      case RB_FileFormat_PE: {
        PE_BinInfo bin = pe_bin_info_from_data(scratch.arena, data);
        result.arch = bin.arch;
      } break;
      case RB_FileFormat_ELF: {
        ELF_Bin bin = elf_bin_from_data(scratch.arena, data);
        result.arch = arch_from_elf_machine(bin.hdr.e_machine);
      } break;
      case RB_FileFormat_COFF_OBJ:
      case RB_FileFormat_COFF_BigOBJ: {
        COFF_FileHeaderInfo bin = coff_file_header_info_from_data(data);
        result.arch = arch_from_coff_machine(bin.machine);
      } break;
      case RB_FileFormat_PDB: {
        MSF_RawStreamTable *streams = msf_raw_stream_table_from_data(scratch.arena, data);
        result.arch = rb_pdb_arch_from_stream_table(scratch.arena, data, streams);
      } break;
      case RB_FileFormat_RDI: {
        RDI_Parsed      rdi    = {0};
        RDI_ParseStatus status = rb_rdi_parse_and_decompress(scratch.arena, data, 1, &rdi);
        if (status == RDI_ParseStatus_Good) {
          RDI_TopLevelInfo *info = rdi_element_from_name_idx(&rdi, TopLevelInfo, 0);
          result.arch = arch_from_rdi_arch(info->arch);
        } else {
          result.error = s("Cannot read RDI architecture");
        }
      } break;
      default: {
        result.error = s("Architecture selection is not supported for this input format");
      } break;
    }
  }
  
  if (result.error.size == 0 && required_arch != Arch_Null) {
    if (result.arch == Arch_Null) {
      result.error = s("Cannot determine the input architecture for --arch");
    } else if (result.arch != arch_hint) {
      result.error = str8f(arena, "Input architecture %S does not match --arch:%S", string_from_arch(result.arch), string_from_arch(arch_hint));
    }
  }
  result.valid = result.error.size == 0;
  
  scratch_end(scratch);
  return result;
}

internal void
rb_release_input_file(RB_File *file)
{
  if (file->data_arena) {
    arena_release(file->data_arena);
  }
  if (file->mapped_data.str) {
    file_map_view_close(file->file_map, file->mapped_data.str, r1u64(0, file->mapped_data.size));
  }
  if ( ! MemoryIsZeroStruct(&file->file_map)) {
    file_map_close(file->file_map);
  }
  if ( ! MemoryIsZeroStruct(&file->file)) {
    file_close(file->file);
  }
  file->data_arena  = 0;
  file->mapped_data = str8_zero();
  file->data        = str8_zero();
  file->file_map    = (FileMap){0};
  file->file        = (File){0};
}

internal B32
rb_breakpad_elf_text_identifier(String8 data, ELF_Bin *bin, U8 identifier[16])
{
  B32       result    = 0;
  ELF_Class elf_class = bin->hdr.e_ident[ELF_Identifier_Class];
  if (bin->hdr.e_ident[ELF_Identifier_Data] != ELF_Data_2LSB ||
      (elf_class != ELF_Class_32 && elf_class != ELF_Class_64)) {
    goto done;
  }
  
  U64 entry_size = elf_shdr_size_from_class(elf_class);
  if (data.size < elf_hdr_size_from_class(elf_class) ||
      bin->hdr.e_shentsize != entry_size || bin->hdr.e_shoff > data.size ||
      bin->shdrs.count > (data.size - bin->hdr.e_shoff)/entry_size ||
      bin->sh_name_range.min > bin->sh_name_range.max || bin->sh_name_range.max > data.size) {
    goto done;
  }
  
  // use Breakpad's section preference and fold at most one page of code
  String8 names[] = {s(".text"), s("text")};
  for EachElement(name_idx, names) {
    for EachIndex(section_idx, bin->shdrs.count) {
      ELF_Shdr64 *section = &bin->shdrs.v[section_idx];
      if (section->sh_type != ELF_ShType_ProgBits ||
          !str8_match(elf_name_from_shdr64(data, bin, section), names[name_idx], 0)) {
        continue;
      }
      if (section->sh_size == 0 || (section->sh_flags & ELF_Shf_Compressed) ||
          section->sh_offset > data.size || section->sh_size > data.size - section->sh_offset) {
        goto done;
      }
      
      MemoryZero(identifier, 16);
      U64 size = Min(section->sh_size, 4096);
      for EachIndex(idx, size) {
        identifier[idx % 16] ^= data.str[section->sh_offset + idx];
      }
      result = 1;
      goto done;
    }
  }
  
  done:;
  return result;
}

internal B32
rb_macho_symbol_is_code(MACHO_Bin *bin, MACHO_Symbol *symbol)
{
  // ignore STABS, undefined, absolute, indirect, and non-instruction symbols
  B32 result = 0;
  if (symbol->name_valid && symbol->name.size != 0 &&
      (symbol->type & 0xe0) == 0 && (symbol->type & 0x0e) == 0x0e &&
      symbol->sect != 0 && symbol->sect <= bin->section_count) {
    MACHO_Section *section = &bin->sections[symbol->sect - 1];
    result = ! section->is_debug && (section->flags & (0x80000000u | 0x400u)) != 0 && contains_1u64(section->vrange, symbol->value);
  }
  return result;
}

internal B32
rb_public_symbol_is_before(void *a, void *b)
{
  RB_PublicSymbol *l = a, *r = b;
  return l->voff < r->voff || (l->voff == r->voff && l->order < r->order);
}

internal B32
rb_func_range_is_before(void *a, void *b)
{
  Rng1U64 *l = a, *r = b;
  return l->min < r->min || (l->min == r->min && l->max < r->max);
}

internal String8List
rb_breakpad_public_records(Arena      *arena,
                           RDI_Parsed *rdi,
                           RB_File    *exe,
                           RB_File    *dbg,
                           B32         emit_multiple_marker)
{
  String8List result  = {0};
  Temp        scratch = scratch_begin(&arena, 1);
  
  if (exe == 0 || (exe->format != RB_FileFormat_ELF && exe->format != RB_FileFormat_Macho)) {
    goto done;
  }
  
  RB_File *base_file  = dbg != 0 ? dbg : exe;
  U64      base_vaddr = exe->format == RB_FileFormat_ELF
    ? elf_base_addr_from_bin(&base_file->elf)
    : base_file->macho.base_vaddr;
  
  RB_File          *sources[]        = {exe, dbg};
  ELF_SymbolArray   elf_symbols[2]   = {0};
  MACHO_SymbolArray macho_symbols[2] = {0};
  U64               source_counts[2] = {0};
  U64               capacity         = 0;
  for EachElement(source_idx, sources) {
    RB_File *src = sources[source_idx];
    if (src == 0 || src->data.size == 0 ||
        (source_idx != 0 && sources[0] != 0 &&
         sources[0]->data.str == src->data.str && sources[0]->data.size == src->data.size)) {
      continue;
    }
    
    if (exe->format == RB_FileFormat_ELF) {
      ELF_Bin *bin          = &src->elf;
      B32      linked_image = bin->hdr.e_type == ELF_Type_Exec || bin->hdr.e_type == ELF_Type_Dyn;
      if (bin->hdr.e_type >= ELF_Type_LoOs && bin->hdr.e_type < ELF_Type_LoProc) {
        for EachIndex(idx, bin->phdrs.count) {
          linked_image |= bin->phdrs.v[idx].p_type == ELF_PType_Load;
        }
      }
      
      if ( ! linked_image) {
        continue;
      }
      
      elf_symbols[source_idx]   = elf_symbols_from_bin(scratch.arena, src->data, bin);
      source_counts[source_idx] = elf_symbols[source_idx].count;
    } else {
      macho_symbols[source_idx] = macho_symbols_from_bin(scratch.arena, src->data, &src->macho);
      source_counts[source_idx] = macho_symbols[source_idx].count;
    }
    if (source_counts[source_idx] > max_U64/sizeof(RB_PublicSymbol) - capacity) {
      log_user_errorf("Too many image symbols for Breakpad PUBLIC output.\n");
      goto done;
    }
    capacity += source_counts[source_idx];
  }
  
  if (capacity != 0) {
    // cover exactly the ranges used by emitted FUNC records, not all
    // scopes or CU ranges; PUBLIC is only a fallback where FUNC has no coverage
    U64          procedure_count  = 0;
    RDI_Symbol  *procedures       = rdi_table_from_name(rdi, Procedures, &procedure_count);
    U64          scope_voff_count = 0;
    U64         *scope_voffs      = rdi_table_from_name(rdi, ScopeVOffData, &scope_voff_count);
    U64          range_capacity   = 0;
    for EachIndex(idx, procedure_count) {
      RDI_Scope *scope = rdi_element_from_name_idx(rdi, Scopes, procedures[idx].root_scope_idx);
      U64        first = Min(scope->voff_range_first, scope_voff_count);
      U64        opl   = Min(scope->voff_range_opl, scope_voff_count);
      if (opl > first) {
        range_capacity += (opl - first) / 2;
      }
    }
    
    Rng1U64Array covered = {0};
    covered.v = push_array_no_zero(scratch.arena, Rng1U64, range_capacity);
    for EachIndex(idx, procedure_count) {
      RDI_Scope *scope = rdi_element_from_name_idx(rdi, Scopes, procedures[idx].root_scope_idx);
      U64        first = Min(scope->voff_range_first, scope_voff_count);
      U64        opl   = Min(scope->voff_range_opl, scope_voff_count);
      for (U64 voff_idx = first; voff_idx + 1 < opl; voff_idx += 2) {
        U64 min = scope_voffs[voff_idx + 0];
        U64 max = scope_voffs[voff_idx + 1];
        if (min < max) {
          covered.v[covered.count++] = r1u64(min, max);
        }
      }
    }
    
    if (covered.count > 1) {
      radsort(covered.v, covered.count, rb_func_range_is_before);
    }
    
    U64 merged_count = 0;
    for EachIndex(idx, covered.count) {
      Rng1U64 range = covered.v[idx];
      if (merged_count != 0 && range.min <= covered.v[merged_count - 1].max) {
        covered.v[merged_count - 1].max = Max(covered.v[merged_count - 1].max, range.max);
      } else {
        covered.v[merged_count++] = range;
      }
    }
    covered.count = merged_count;
    
    RB_PublicSymbol *symbols = push_array_no_zero(scratch.arena, RB_PublicSymbol, capacity);
    U64              count   = 0;
    for EachElement(source_idx, sources) {
      for EachIndex(idx, source_counts[source_idx]) {
        B32 is_code = exe->format == RB_FileFormat_ELF
          ? e2r_symbol_is_code(&sources[source_idx]->elf, &elf_symbols[source_idx].v[idx])
          : rb_macho_symbol_is_code(&sources[source_idx]->macho, &macho_symbols[source_idx].v[idx]);
        if ( ! is_code) {
          continue;
        }
        U64 vaddr = exe->format == RB_FileFormat_ELF
          ? elf_symbols[source_idx].v[idx].raw.st_value
          : macho_symbols[source_idx].v[idx].value;
        if (vaddr < base_vaddr || rng1u64_array_num_from_value__binary_search(&covered, vaddr - base_vaddr) != 0) {
          continue;
        }
        String8 name = exe->format == RB_FileFormat_ELF
          ? elf_symbols[source_idx].v[idx].name
          : macho_symbols[source_idx].v[idx].name;
        if (exe->format == RB_FileFormat_Macho && name.size != 0 && name.str[0] == '_') {
          name = str8_skip(name, 1); // remove exactly one Mach-O ABI prefix; no demangling
        }
        B32 single_line = name.size != 0;
        for EachIndex(char_idx, name.size) {
          if (name.str[char_idx] == '\r' || name.str[char_idx] == '\n') {
            single_line = 0;
            break;
          }
        }
        if (single_line) {
          symbols[count] = (RB_PublicSymbol){vaddr - base_vaddr, count, name};
          count += 1;
        }
      }
    }
    
    if (count > 1) {
      radsort(symbols, count, rb_public_symbol_is_before);
    }
    
    for (U64 idx = 0; idx < count;) {
      U64 end     = idx + 1;
      B32 aliases = 0;
      for (; end < count && symbols[end].voff == symbols[idx].voff; end += 1) {
        aliases |= ! str8_match(symbols[idx].name, symbols[end].name, 0);
      }
      str8_list_pushf(arena, &result, "PUBLIC %s%I64x 0 %S\n", (emit_multiple_marker && aliases) ? "m " : "", symbols[idx].voff, symbols[idx].name);
      idx = end;
    }
  }
  
  done:;
  scratch_end(scratch);
  return result;
}

typedef struct RB_SelectedInputs RB_SelectedInputs;
struct RB_SelectedInputs
{
  RB_File *exe;
  RB_File *dbg;
  String8  error;
};

internal B32
rb_pe_pdb70_guid_age(RB_File *pe, Guid *out_guid, U32 *out_age)
{
  Temp scratch = scratch_begin(0, 0);
  B32 found = 0;
  PE_DebugInfoList debug_info = pe_debug_info_list_from_raw_debug_dir(scratch.arena, pe->data, str8_substr(pe->data, pe->pe.data_dir_franges[PE_DataDirectoryIndex_DEBUG]));
  for EachNode(n, PE_DebugInfoNode, debug_info.first) {
    if (n->v.cv_pdb70_header.magic == PE_CODEVIEW_PDB70_MAGIC &&
        n->v.header.size >= sizeof(PE_CvHeaderPDB70) &&
        n->v.header.foff <= pe->data.size && n->v.header.size <= pe->data.size - n->v.header.foff) {
      *out_guid = n->v.guid;
      *out_age  = n->v.age;
      found     = 1;
      break;
    }
  }
  scratch_end(scratch);
  return found;
}

internal B32
rb_pdb_guid_age_arch(RB_File *pdb, Guid *out_guid, U32 *out_age, Arch *out_arch)
{
  Temp scratch = scratch_begin(0, 0);
  MSF_RawStreamTable *st        = msf_raw_stream_table_from_data(scratch.arena, pdb->data);
  String8             info_data = msf_data_from_stream_number(scratch.arena, pdb->data, st, PDB_FixedStream_Info);
  PDB_InfoParse       info      = {0};
  pdb_info_parse_from_data(info_data, &info);
  *out_arch = rb_pdb_arch_from_stream_table(scratch.arena, pdb->data, st);
  B32 got_guid = info.version >= PDB_InfoVersion_VC70_DEP;
  if (got_guid) {
    *out_guid = info.guid;
    *out_age  = info.age;
  }
  scratch_end(scratch);
  return got_guid;
}

internal RB_SelectedInputs
rb_select_inputs(RB_FileList *input_files_from_format_table, RB_OutputKind output_kind, B32 force)
{
  RB_SelectedInputs result = {0};
  
  B32 allow_no_dwarf = output_kind == RB_OutputKind_Breakpad || output_kind == RB_OutputKind_Stripped;

  // Mach-O (thin / dSYM / .dSYM.zip)
  if (input_files_from_format_table[RB_FileFormat_Macho].count != 0) {
    B32 supported = 1;
    for EachEnumVal(RB_FileFormat, format) {
      if (format != RB_FileFormat_Macho && input_files_from_format_table[format].count != 0) {
        supported = 0;
      }
    }
    for EachNode(n, RB_FileNode, input_files_from_format_table[RB_FileFormat_Macho].first) {
      MACHO_Bin *bin = &n->v->macho;
      if ( ! bin->valid) {
        supported = 0;
        continue;
      }
      if (bin->file_type == MACHO_FileType_DSYM) {
        if (result.dbg != 0) { supported = 0; }
        result.dbg = n->v;
      } else {
        if (result.exe != 0) { supported = 0; }
        result.exe = n->v;
      }
    }
    if (result.exe == 0) { result.exe = result.dbg; }
    if (result.dbg == 0) { result.dbg = result.exe; }
    
    if (result.exe == 0 || result.dbg == 0) {
      supported = 0;
    } else {
      MACHO_Bin *exe_bin = &result.exe->macho;
      MACHO_Bin *dbg_bin = &result.dbg->macho;
      supported = supported &&
        exe_bin->arch == dbg_bin->arch &&
        exe_bin->base_vaddr == dbg_bin->base_vaddr &&
        exe_bin->has_uuid &&
        dbg_bin->has_uuid &&
      (allow_no_dwarf || (result.dbg->format_flags & RB_FileFormatFlag_HasDWARF) != 0);
      if (supported && ! force && ! MemoryMatch(exe_bin->uuid, dbg_bin->uuid, sizeof(exe_bin->uuid))) {
        result = (RB_SelectedInputs){
          .error = s("Mach-O executable and dSYM UUIDs do not match; use -force to skip this check.\n"),
        };
        goto done;
      }
    }
    
    if ( ! supported) {
      result = (RB_SelectedInputs){
        .error = s("Provide one supported thin Mach-O with DWARF and a UUID, optionally with its matching executable; mixed formats are unsupported.\n"),
      };
    }
    goto done;
  }
  
  // PE (+ optional DWARF) / PDB
  RB_File *pe_exe = 0;
  for EachNode(n, RB_FileNode, input_files_from_format_table[RB_FileFormat_PE].first) {
    if (n->v->format_flags & RB_FileFormatFlag_HasDWARF) {
      pe_exe = n->v;
      break;
    }
  }
  if (pe_exe == 0 && input_files_from_format_table[RB_FileFormat_PE].count != 0) {
    pe_exe = input_files_from_format_table[RB_FileFormat_PE].first->v;
  }
  
  RB_File *pdb_dbg = 0;
  if (input_files_from_format_table[RB_FileFormat_PDB].count != 0) {
    pdb_dbg = input_files_from_format_table[RB_FileFormat_PDB].first->v;
  }
  
  if (pdb_dbg != 0) {
    if (input_files_from_format_table[RB_FileFormat_ELF].count != 0) {
      result.error = s("Cannot mix ELF and PDB inputs.\n");
      goto done;
    }
    if (pe_exe != 0) {
      Guid pdb_guid = {0}, pe_guid = {0};
      U32  pdb_age  = 0,   pe_age  = 0;
      Arch pdb_arch = Arch_Null;
      B32  got_pdb  = rb_pdb_guid_age_arch(pdb_dbg, &pdb_guid, &pdb_age, &pdb_arch);
      if (pdb_arch != Arch_Null && pe_exe->pe.arch != Arch_Null && pdb_arch != pe_exe->pe.arch) {
        result.error = s("PE executable and PDB architectures do not match.\n");
        goto done;
      }
      if ( ! force && got_pdb && rb_pe_pdb70_guid_age(pe_exe, &pe_guid, &pe_age) &&
          (!MemoryMatchStruct(&pdb_guid, &pe_guid) || pdb_age != pe_age)) {
        result.error = s("PE executable and PDB GUID/age do not match; use -force to skip this check.\n");
        goto done;
      }
    }
    result.exe = pe_exe;
    result.dbg = pdb_dbg;
    goto done;
  }
  
  if (pe_exe != 0 && (pe_exe->format_flags & RB_FileFormatFlag_HasDWARF)) {
    result.exe = pe_exe;
    result.dbg = pe_exe;
    goto done;
  }
  
  // ELF (embedded DWARF, split .debug, or stripped image with code symbols)
  RB_File *elf_exe = 0;
  RB_File *elf_dbg = 0;
  for EachNode(n, RB_FileNode, input_files_from_format_table[RB_FileFormat_ELF].first) {
    B32 has_dwarf = (n->v->format_flags & RB_FileFormatFlag_HasDWARF) != 0;
    if ( ! has_dwarf && (elf_exe == 0 || (elf_exe->format_flags & RB_FileFormatFlag_HasDWARF))) {
      elf_exe = n->v;
    } else if (elf_exe == 0) {
      elf_exe = n->v;
    }
    if (has_dwarf && elf_dbg == 0) {
      elf_dbg = n->v;
    }
  }
  // a linked image without DWARF can still provide PUBLIC symbols
  if (elf_exe != 0 && elf_dbg == 0 &&
      (allow_no_dwarf || (output_kind == RB_OutputKind_RDI &&
                          (elf_exe->elf.hdr.e_type == ELF_Type_Exec || elf_exe->elf.hdr.e_type == ELF_Type_Dyn)))) {
    elf_dbg = elf_exe;
  }
  if (elf_exe != 0 && elf_dbg != 0) {
    if (elf_exe != elf_dbg) {
      if (elf_exe->elf.hdr.e_machine != elf_dbg->elf.hdr.e_machine ||
          elf_exe->elf.hdr.e_ident[ELF_Identifier_Class] != elf_dbg->elf.hdr.e_ident[ELF_Identifier_Class]) {
        result.error = s("ELF executable and debug file architectures do not match.\n");
        goto done;
      }
      if ( ! force) {
        String8 exe_build_id = elf_note_desc_from_bin(elf_exe->data, &elf_exe->elf, s("GNU"), GNU_NoteType_BuildId);
        String8 dbg_build_id = elf_note_desc_from_bin(elf_dbg->data, &elf_dbg->elf, s("GNU"), GNU_NoteType_BuildId);
        if (exe_build_id.size != 0 && dbg_build_id.size != 0 && !str8_match(exe_build_id, dbg_build_id, 0)) {
          result.error = s("ELF executable and debug file build IDs do not match; use -force to skip this check.\n");
          goto done;
        }
      }
    }
    result.exe = elf_exe;
    result.dbg = elf_dbg;
  }
  
  done:;
  return result;
}

internal String8
rb_elf_debug_path(Arena *arena, RB_File *image)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  String8 result = {0};
  
  String8          id            = elf_note_desc_from_bin(image->data, &image->elf, s("GNU"), GNU_NoteType_BuildId);
  ELF_GnuDebugLink link          = elf_gnu_debug_link_from_bin(image->data, &image->elf);
  String8          folder        = str8_chop_last_slash(image->path);
  String8          candidates[4] = {0};

#if OS_LINUX
  // keep the hex suffix and ".debug" within a 255-byte filename
  if(id.size >= 2 && id.size-1 <= (255-6)/2) {
    String8List hex = {0};
    for(U64 i = 1; i < id.size; i += 1) {
      str8_list_pushf(scratch.arena, &hex, "%02x", id.str[i]);
    }
    candidates[0] = str8f(scratch.arena, "/usr/lib/debug/.build-id/%02x/%S.debug", id.str[0], str8_list_join(scratch.arena, &hex, 0));
  }
#endif
  if(link.path.size != 0) {
    candidates[1] = str8f(scratch.arena, "%S/%S", folder, link.path);
    candidates[2] = str8f(scratch.arena, "%S/.debug/%S", folder, link.path);
#if OS_LINUX
    candidates[3] = str8f(scratch.arena, "/usr/lib/debug%S/%S", folder, link.path);
#endif
  }
  for EachElement(i, candidates) {
    String8 path = candidates[i];
    if(path.size == 0 || !file_path_exists(path)) { continue; }

    RB_File candidate = { .file = file_open(AccessFlag_Read|AccessFlag_ShareRead, path) };
    U64     size      = properties_from_file(candidate.file).size;
    if(size != 0) {
      candidate.file_map = file_map_open(AccessFlag_Read, candidate.file);
      void *base = file_map_view_open(candidate.file_map, AccessFlag_Read, r1u64(0, size));
      if(base != 0) {
        String8 data = candidate.mapped_data = str8(base, size);
        ELF_Bin bin  = elf_bin_from_data(scratch.arena, data);
        if(bin.hdr.e_machine == image->elf.hdr.e_machine &&
           bin.hdr.e_ident[ELF_Identifier_Class] == image->elf.hdr.e_ident[ELF_Identifier_Class] &&
           dw_is_dwarf_present_from_elf_bin(data, &bin)) {
          String8 other_id = elf_note_desc_from_bin(data, &bin, s("GNU"), GNU_NoteType_BuildId);
          B32     match    = str8_match(id, other_id, 0);
          if(i != 0) {
            // debug links require a CRC even when the build IDs agree
            B32 compatible = (id.size == 0 || other_id.size == 0 || match);
            match = compatible && crc32_from_string(data) == link.checksum;
          }
          if(match) {
            result = str8_copy(arena, path);
          }
        }
      }
    }
    rb_release_input_file(&candidate);
    if(result.size != 0) { break; }
  }
  scratch_end(scratch);
  return result;
}

internal U64
rb_elf_debug_file_size(String8 path)
{
  Temp scratch = scratch_begin(0, 0);

  U64     result = 0;
  RB_File image  = { .path = path,
                     .file = file_open(AccessFlag_Read|AccessFlag_ShareRead, path) };
  U64     size   = properties_from_file(image.file).size;
  if(size != 0) {
    image.file_map = file_map_open(AccessFlag_Read, image.file);
    void *base = file_map_view_open(image.file_map, AccessFlag_Read, r1u64(0, size));
    if(base != 0) {
      image.data = image.mapped_data = str8(base, size);
      image.elf  = elf_bin_from_data(scratch.arena, image.data);
      if(elf_check_magic(image.data) && !dw_is_dwarf_present_from_elf_bin(image.data, &image.elf)) {
        String8 debug_path = rb_elf_debug_path(scratch.arena, &image);
        if(debug_path.size != 0) {
          result = properties_from_file_path(debug_path).size;
        }
      }
    }
  }
  rb_release_input_file(&image);

  scratch_end(scratch);
  return result;
}

internal String8
rb_resolve_companion_path(Arena *arena, String8 ref_path, String8 parent_file)
{
  String8 result = {0};
  if (path_style_from_str8(ref_path) == PathStyle_Relative) {
    result = path_absolute_dst_from_relative_dst_src(arena, ref_path, str8_chop_last_slash(parent_file));
  } else {
    result = str8_copy(arena, ref_path);
  }
  return result;
}

internal String8
rb_find_dwarf_input_in_dsym_bundle(Arena *arena, String8 bundle_path, String8 *error)
{
  Temp    scratch   = scratch_begin(&arena, 1);
  String8 result    = {0};
  String8 dwarf_dir = str8f(scratch.arena, "%S/Contents/Resources/DWARF", bundle_path);
  if (folder_path_exists(dwarf_dir)) {
    FileIter *iter = file_iter_begin(scratch.arena, dwarf_dir, FileIterFlag_SkipFolders);
    FileInfo  info = {0};
    while (file_iter_next(scratch.arena, iter, &info)) {
      if (str8_match(str8_prefix(info.name, 2), s("._"), 0) ||
          str8_match(info.name, s(".DS_Store"), 0)) {
        continue;
      }
      if (result.size != 0) {
        if (error) { *error = s("Multiple DWARF files in dSYM bundle; provide one dSYM per input"); }
        result = str8_zero();
        break;
      }
      result = str8f(arena, "%S/%S", dwarf_dir, info.name);
    }
    file_iter_end(iter);
    if (result.size == 0 && error && error->size == 0) {
      *error = s("No DWARF file found in dSYM bundle");
    }
  } else if (error) {
    *error = s("No Contents/Resources/DWARF directory found in dSYM bundle");
  }
  scratch_end(scratch);
  return result;
}

internal void
rb_load_input_files(Arena *arena, CmdLine *cmdline)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  String8List input_file_path_tasks = str8_list_copy(arena, &cmdline->inputs);
  String8List companion_tasks       = {0};
  B32         explicit_pass         = 1;
  for (String8Node *n = input_file_path_tasks.first; ;) {
    if (n == 0) {
      if ( ! explicit_pass) { break; }
      // prefer explicitly supplied ELF pairs and embedded DWARF
      RB_FileList *elfs = &rb_shared->input_files_from_format_table[RB_FileFormat_ELF];
      if (elfs->count == 1 && !(elfs->first->v->format_flags & RB_FileFormatFlag_HasDWARF)) {
        String8 path = rb_elf_debug_path(arena, elfs->first->v);
        if (path.size != 0) {
          log_infof("Found separate ELF debug info: %S\n", path);
          str8_list_push(arena, &companion_tasks, path);
        }
      }
      if (companion_tasks.first == 0) { break; }
      explicit_pass = 0;
      n = companion_tasks.first;
    }
    Temp iter_temp = temp_begin(scratch.arena);
    
    String8 input_file_path = full_path_from_path(arena, n->string);
    if (input_file_path.size > 1 &&
        (input_file_path.str[input_file_path.size - 1] == '/' || input_file_path.str[input_file_path.size - 1] == '\\')) {
      input_file_path = str8_chop(input_file_path, 1);
    }
    if (str8_match_wildcard(input_file_path, s("*.dSYM"), StringMatchFlag_CaseInsensitive) &&
        folder_path_exists(input_file_path)) {
      String8 error      = {0};
      String8 dwarf_path = rb_find_dwarf_input_in_dsym_bundle(arena, input_file_path, &error);
      if (dwarf_path.size == 0) {
        log_user_errorf("%S: %S\n", input_file_path, error);
        rb_shared->input_error = 1;
        temp_end(iter_temp);
        n = n->next;
        continue;
      }
      input_file_path = dwarf_path;
    }
    
    // skip companion if the user already provided an explicit debug file or this exact path
    if ( ! explicit_pass) {
      B32 skip = 0;
      if (str8_match_wildcard(input_file_path, s("*.pdb"), StringMatchFlag_CaseInsensitive) &&
          rb_shared->input_files_from_format_table[RB_FileFormat_PDB].count != 0) {
        skip = 1;
      }
      if ( ! skip) {
        for EachNode(existing, RB_FileNode, rb_shared->input_files.first) {
          if (str8_match(existing->v->path, input_file_path, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive) ||
              (existing->v->format == RB_FileFormat_Macho && existing->v->macho.file_type == MACHO_FileType_DSYM &&
               (str8_match_wildcard(input_file_path, s("*.dSYM/Contents/Resources/DWARF/*"), StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive) ||
                str8_match_wildcard(input_file_path, s("*.dSYM.zip"), StringMatchFlag_CaseInsensitive)))) {
            skip = 1;
            break;
          }
        }
      }
      if (skip) {
        temp_end(iter_temp);
        n = n->next;
        continue;
      }
    }
    
    B32            is_dsym_zip     = str8_match_wildcard(input_file_path, s("*.dSYM.zip"), StringMatchFlag_CaseInsensitive);
    File           file            = file_open(AccessFlag_Read|AccessFlag_ShareRead, input_file_path);
    FileMap        file_map        = file_map_open(AccessFlag_Read, file);
    FileProperties props           = properties_from_file(file);
    void          *base            = file_map_view_open(file_map, AccessFlag_Read, r1u64(0, props.size));
    String8        mapped_data     = base != 0 ? str8(base, props.size) : str8_zero();
    String8        file_data       = mapped_data;
    String8        archive_member  = str8_zero();
    Arena         *data_arena      = 0;
    
    // override input file data with the archive member (Mach-O with DWARF)
    if (is_dsym_zip) {
      ZIP_Archive  zip       = zip_archive_from_data(iter_temp.arena, file_data);
      String8      error     = zip.error;
      ZIP_Entry   *entry     = zip.valid ? rb_find_dwarf_input_in_dsym_zip(&zip, &error) : 0;
      ZIP_Extract  extracted = {0};
      if (entry) {
        data_arena = arena_alloc();
        extracted  = zip_extract(data_arena, file_data, entry);
        error      = extracted.error;
        if (extracted.valid) {
          archive_member = str8_copy(arena, entry->name);
        }
      }
      
      // the ZIP mapping is independent of the inflated image and its slice
      RB_File archive = {.file = file, .file_map = file_map, .mapped_data = mapped_data};
      rb_release_input_file(&archive);
      mapped_data = str8_zero();
      file_map    = (FileMap){0};
      file        = (File){0};
      
      if ( ! extracted.valid) {
        log_user_errorf("%S: %S\n", input_file_path, error);
        rb_shared->input_error = 1;
        if (data_arena) { arena_release(data_arena); }
        temp_end(iter_temp);
        n = n->next;
        continue;
      }
      file_data = extracted.data;
      log_infof("%S recognized as dSYM ZIP\n", n->string);
    }
    
    RB_FileFormat      file_format       = is_dsym_zip ? RB_FileFormat_Macho : rb_file_format_from_data(file_data);
    RB_FileFormatFlags file_format_flags = explicit_pass ? RB_FileFormatFlag_Explicit : 0;
    if ( ! is_dsym_zip) {
      if (file_format != RB_FileFormat_Null) {
        log_infof("%S recognized as %S\n", n->string, rb_file_format_display_name_table[file_format]);
      } else {
        log_infof("%S was not recognized as a supported format.\n", n->string);
      }
    }
    
    if (file_format != RB_FileFormat_Null) {
      RB_InputImage image = rb_input_image_from_data(arena, file_format, file_data, rb_shared->arch_hint, rb_shared->arch_hint_is_explicit);
      if ( ! image.valid) {
        log_user_errorf("%S: %S\n", input_file_path, image.error);
        rb_shared->input_error = 1;
        RB_File input = {.data_arena = data_arena, .file = file, .file_map = file_map, .mapped_data = mapped_data};
        rb_release_input_file(&input);
        temp_end(iter_temp);
        n = n->next;
        continue;
      }
      file_data = image.data;
    }
    
    PE_BinInfo pe_bin_info = {0};
    ELF_Bin    elf_bin     = {0};
    MACHO_Bin  macho_bin   = {0};
    
    switch (file_format) {
      case RB_FileFormat_PE: {
        pe_bin_info = pe_bin_info_from_data(arena, file_data);
        
        String8          raw_debug_dir = str8_substr(file_data, pe_bin_info.data_dir_franges[PE_DataDirectoryIndex_DEBUG]);
        PE_DebugInfoList debug_dir     = pe_debug_info_list_from_raw_debug_dir(iter_temp.arena, file_data, raw_debug_dir);
        for EachNode(dn, PE_DebugInfoNode, debug_dir.first) {
          if (dn->v.path.size == 0) { continue; }
          log_infof("Found reference to separate debug info file in %S (%S) at %S\n", input_file_path, rb_file_format_display_name_table[file_format], dn->v.path);
          
          String8 debug_info_path = rb_resolve_companion_path(arena, dn->v.path, input_file_path);
          if ( ! file_path_exists(debug_info_path)) {
            String8 sibling_path = str8f(arena, "%S/%S", str8_chop_last_slash(input_file_path), str8_skip_last_slash(dn->v.path));
            if (file_path_exists(sibling_path)) {
              debug_info_path = sibling_path;
            } else {
              log_infof("Failed to find debug PE debug info file: %S", dn->v.path);
              continue;
            }
          }
          str8_list_push(arena, &companion_tasks, debug_info_path);
        }
        
        String8             raw_section_table = str8_substr(file_data, pe_bin_info.section_table_range);
        String8             string_table      = str8_substr(file_data, pe_bin_info.string_table_range);
        U64                 section_count     = raw_section_table.size / sizeof(COFF_SectionHeader);
        COFF_SectionHeader *section_table     = (COFF_SectionHeader *)raw_section_table.str;
        if (dw_is_dwarf_present_coff_section_table(string_table, section_count, section_table)) {
          log_infof("DWARF data detected in %S (%S)\n", n->string, rb_file_format_display_name_table[file_format]);
          file_format_flags |= RB_FileFormatFlag_HasDWARF;
        }
      } break;
      
      case RB_FileFormat_ELF: {
        elf_bin = elf_bin_from_data(arena, file_data);
        if (dw_is_dwarf_present_from_elf_bin(file_data, &elf_bin)) {
          log_infof("DWARF data detected in %S (%S)\n", n->string, rb_file_format_display_name_table[file_format]);
          file_format_flags |= RB_FileFormatFlag_HasDWARF;
        }
        
        for EachIndex(sect_idx, elf_bin.hdr.e_shnum) {
          String8 name = elf_name_from_shdr64(file_data, &elf_bin, &elf_bin.shdrs.v[sect_idx]);
          if (str8_match(name, s(".eh_frame_hdr"), 0)) {
            log_infof("EH frame data detected in %S (%S)\n", n->string, rb_file_format_display_name_table[file_format]);
            file_format_flags |= RB_FileFormatFlag_HasEhFrame;
            break;
          }
        }
      } break;
      
      case RB_FileFormat_Macho: {
        macho_bin = macho_bin_from_data(arena, file_data);
        if ( ! macho_bin.valid) {
          log_user_errorf("%S: %S\n", input_file_path, macho_bin.error);
          rb_shared->input_error = 1;
        } else if (is_dsym_zip && macho_bin.file_type != MACHO_FileType_DSYM) {
          log_user_errorf("%S: DWARF member is not a Mach-O dSYM image\n", input_file_path);
          rb_shared->input_error = 1;
        } else {
          DW_Raw raw = dw_raw_from_macho_bin(file_data, &macho_bin);
          if (raw.sec[DW_SectionKind_Info].data.size != 0 && raw.sec[DW_SectionKind_Abbrev].data.size != 0) {
            file_format_flags |= RB_FileFormatFlag_HasDWARF;
            log_infof("DWARF data detected in %S (Mach-O)\n", input_file_path);
          } else if (macho_bin.file_type != MACHO_FileType_DSYM) {
            String8 dsym_bundle = str8f(iter_temp.arena, "%S.dSYM", input_file_path);
            String8 dsym_path   = str8f(iter_temp.arena, "%S/Contents/Resources/DWARF/%S", dsym_bundle, str8_skip_last_slash(input_file_path));
            String8 dsym_zip    = str8f(iter_temp.arena, "%S.dSYM.zip", input_file_path);
            if (file_path_exists(dsym_path)) {
              log_infof("Found sibling dSYM for %S at %S\n", input_file_path, dsym_path);
              str8_list_push(arena, &companion_tasks, str8_copy(arena, dsym_path));
            } else if (folder_path_exists(dsym_bundle)) {
              String8 found = rb_find_dwarf_input_in_dsym_bundle(arena, dsym_bundle, 0);
              if (found.size != 0) {
                log_infof("Found sibling dSYM for %S at %S\n", input_file_path, found);
                str8_list_push(arena, &companion_tasks, found);
              }
            } else if (file_path_exists(dsym_zip)) {
              log_infof("Found sibling dSYM ZIP for %S at %S\n", input_file_path, dsym_zip);
              str8_list_push(arena, &companion_tasks, str8_copy(arena, dsym_zip));
            }
          }
        }
      } break;
      
      case RB_FileFormat_COFF_OBJ:
      case RB_FileFormat_COFF_BigOBJ: {
        COFF_FileHeaderInfo coff_obj      = coff_file_header_info_from_data(file_data);
        String8             string_table  = str8_substr(file_data, coff_obj.string_table_range);
        U64                 section_count = coff_obj.section_count_no_null;
        COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(file_data, coff_obj.section_table_range).str;
        if (dw_is_dwarf_present_coff_section_table(string_table, section_count, section_table)) {
          log_infof("DWARF data detected in %S (%S)\n", n->string, rb_file_format_display_name_table[file_format]);
          file_format_flags |= RB_FileFormatFlag_HasDWARF;
        }
      } break;
      
      case RB_FileFormat_PDB:
      case RB_FileFormat_COFF_Archive:
      case RB_FileFormat_COFF_ThinArchive:
      case RB_FileFormat_RDI:
      case RB_FileFormat_Null:
      break;
      default: InvalidPath;
    }
    
    RB_File *f = push_array(arena, RB_File, 1);
    f->data_arena     = data_arena;
    f->format         = file_format;
    f->format_flags   = file_format_flags;
    f->path           = input_file_path;
    f->archive_member = archive_member;
    f->file           = file;
    f->file_map       = file_map;
    f->mapped_data    = mapped_data;
    f->data           = file_data;
    switch (file_format) {
      case RB_FileFormat_PE:    f->pe    = pe_bin_info; break;
      case RB_FileFormat_ELF:   f->elf   = elf_bin;     break;
      case RB_FileFormat_Macho: f->macho = macho_bin;   break;
      default: break;
    }
    
    RB_FileNode *file_n = push_array(arena, RB_FileNode, 1);
    file_n->v = f;
    SLLQueuePush(rb_shared->input_files.first, rb_shared->input_files.last, file_n);
    rb_shared->input_files.count += 1;
    
    RB_FileList *bucket   = &rb_shared->input_files_from_format_table[file_format];
    RB_FileNode *bucket_n = push_array(arena, RB_FileNode, 1);
    bucket_n->v = f;
    SLLQueuePush(bucket->first, bucket->last, bucket_n);
    bucket->count += 1;
    
    temp_end(iter_temp);
    n = n->next;
  }
  
  scratch_end(scratch);
}

internal RB_OutputKind
rb_output_kind_from_cmdline(CmdLine *cmdline, String8 output_path)
{
  RB_OutputKind result = RB_OutputKind_Null;
  for EachNonZeroEnumVal(RB_OutputKind, k) {
    if (cmd_line_has_flag(cmdline, rb_output_kind_info_table[k].arg)) {
      log_infof("User specified --%S; performing `%S`\n", rb_output_kind_info_table[k].arg, rb_output_kind_info_table[k].title);
      result = k;
      break;
    }
  }
  
  if (result == RB_OutputKind_Null) {
    String8 ext = str8_skip_last_dot(output_path);
    if (str8_match(ext, s("rdi"), StringMatchFlag_CaseInsensitive)) {
      log_infof("Output path has .rdi extension; performing `%S`\n", rb_output_kind_info_table[RB_OutputKind_RDI].title);
      result = RB_OutputKind_RDI;
    } else if (str8_match(ext, s("dump"), StringMatchFlag_CaseInsensitive) ||
               str8_match(ext, s("txt"), StringMatchFlag_CaseInsensitive)) {
      log_infof("Output path has .dump or .txt extension; performing `%S`\n", rb_output_kind_info_table[RB_OutputKind_Dump].title);
      result = RB_OutputKind_Dump;
    } else if (str8_match(ext, s("psym"), StringMatchFlag_CaseInsensitive) ||
               str8_match(ext, s("psyms"), StringMatchFlag_CaseInsensitive)) {
      log_infof("Output path has .psym or .psyms extension; performing `%S`\n", rb_output_kind_info_table[RB_OutputKind_Breakpad].title);
      result = RB_OutputKind_Breakpad;
    }
  }
  
  return result;
}

typedef struct RB_BreakpadLineSpan
{
  U64 voff_min;
  U64 voff_opl;
  U32 line_num;
  U32 file_idx;
  U32 priority;
} RB_BreakpadLineSpan;

typedef struct RB_BreakpadLineSpanList
{
  RB_BreakpadLineSpan *v;
  U64                  count;
  U64                  cap;
} RB_BreakpadLineSpanList;

internal void
rb_breakpad_line_span_list_push(Arena *arena, RB_BreakpadLineSpanList *list, RB_BreakpadLineSpan span)
{
  if (list->count == list->cap) {
    U64                  new_cap = list->cap ? list->cap * 2 : 64;
    RB_BreakpadLineSpan *new_v   = push_array_no_zero(arena, RB_BreakpadLineSpan, new_cap);
    if (list->count != 0) {
      MemoryCopy(new_v, list->v, sizeof(list->v[0]) * list->count);
    }
    list->v   = new_v;
    list->cap = new_cap;
  }
  list->v[list->count++] = span;
}

internal void
rb_breakpad_line_spans_append_from_table(Arena                   *arena,
                                         RDI_ParsedLineTable     *line_info,
                                         U64                      range_min,
                                         U64                      range_max,
                                         U64                      source_file_count,
                                         U32                      priority,
                                         RB_BreakpadLineSpanList *out)
{
  if (line_info->count == 0 || range_min >= range_max) { return; }
  U64 first = rdi_line_info_idx_range_from_voff(line_info, range_min, 0);
  if (first == max_U64) {
    first = 0;
    if (range_min >= line_info->voffs[line_info->count - 1]) {
      first = line_info->count - 1;
    }
  }
  U64 prev_opl = 0;
  B32 has_prev = 0;
  for (U64 line_info_idx = first > 0 ? first - 1 : 0;
       line_info_idx < line_info->count && line_info->voffs[line_info_idx] < range_max;
       line_info_idx += 1) {
    RDI_Line *line          = &line_info->lines[line_info_idx];
    U64       line_voff_min = Max(line_info->voffs[line_info_idx], range_min);
    U64       line_voff_opl = Min(line_info->voffs[line_info_idx + 1], range_max);
    if (line->file_idx != 0 && line->file_idx < source_file_count && line_voff_min < line_voff_opl) {
      if (has_prev && prev_opl > line_voff_min) {
        line_voff_min = prev_opl;
        if (line_voff_min >= line_voff_opl) { continue; }
      }
      rb_breakpad_line_span_list_push(arena, out, (RB_BreakpadLineSpan){
                                        .voff_min = line_voff_min,
                                        .voff_opl = line_voff_opl,
                                        .line_num = line->line_num,
                                        .file_idx = line->file_idx,
                                        .priority = priority,
                                      });
      prev_opl = line_voff_opl;
      has_prev = 1;
    }
  }
}

internal B32
rb_breakpad_line_span_is_before(void *a, void *b)
{
  RB_BreakpadLineSpan *l = (RB_BreakpadLineSpan *)a;
  RB_BreakpadLineSpan *r = (RB_BreakpadLineSpan *)b;
  if (l->voff_min != r->voff_min) { return l->voff_min < r->voff_min; }
  if (l->priority != r->priority) { return l->priority < r->priority; }
  return l->voff_opl > r->voff_opl;
}

internal void
rb_breakpad_line_spans_resolve(Arena *arena, RB_BreakpadLineSpanList *raw_spans, RB_BreakpadLineSpanList *out)
{
  U64 n = raw_spans->count;
  if (n == 0) { return; }
  if (n == 1) {
    rb_breakpad_line_span_list_push(arena, out, raw_spans->v[0]);
    return;
  }
  
  radsort(raw_spans->v, n, rb_breakpad_line_span_is_before);
  
  // stack invariant: priority non-decreasing and voff_opl strictly decreasing
  // from bottom to top, so stack[top] is always the active innermost span and
  // always expires first
  RB_BreakpadLineSpan  inline_stack[256];
  RB_BreakpadLineSpan *stack       = inline_stack;
  U64                  stack_cap   = ArrayCount(inline_stack);
  U64                  stack_count = 0;
  U64                  cur_voff    = 0;
  
  for (U64 idx = 0; idx <= n; idx += 1) {
    U64 next_voff = idx < n ? raw_spans->v[idx].voff_min : max_U64;
    
    // pop and emit active spans that end at or before next_voff
    while (stack_count > 0 && stack[stack_count - 1].voff_opl <= next_voff) {
      RB_BreakpadLineSpan top = stack[--stack_count];
      if (cur_voff < top.voff_opl) {
        top.voff_min = cur_voff;
        rb_breakpad_line_span_list_push(arena, out, top);
        cur_voff = top.voff_opl;
      }
    }
    
    if (idx == n) { break; }
    
    RB_BreakpadLineSpan s = raw_spans->v[idx];
    
    // find insertion slot by priority (higher priority = deeper inline scope)
    U64 k = stack_count;
    while (k > 0 && stack[k - 1].priority >= s.priority) {
      k -= 1;
    }
    
    if (k == stack_count) {
      // nested / highest-priority span becomes active at s.voff_min
      if (stack_count > 0 && cur_voff < s.voff_min) {
        RB_BreakpadLineSpan prefix = stack[stack_count - 1];
        prefix.voff_min = cur_voff;
        prefix.voff_opl = s.voff_min;
        rb_breakpad_line_span_list_push(arena, out, prefix);
      }
      cur_voff = s.voff_min;
      while (stack_count > 0 && stack[stack_count - 1].voff_opl <= s.voff_opl) {
        stack_count -= 1;
      }
      if (stack_count == stack_cap) {
        U64                  new_cap   = stack_cap * 2;
        RB_BreakpadLineSpan *new_stack = push_array_no_zero(arena, RB_BreakpadLineSpan, new_cap);
        MemoryCopy(new_stack, stack, sizeof(stack[0]) * stack_count);
        stack     = new_stack;
        stack_cap = new_cap;
      }
      stack[stack_count++] = s;
    } else if (stack[k].voff_opl < s.voff_opl) {
      // lower-priority span extends past the shadowing entries above it
      U64 keep = k;
      while (keep > 0 && stack[keep - 1].voff_opl <= s.voff_opl) {
        keep -= 1;
      }
      U64 above_count = stack_count - k;
      U64 new_count   = keep + 1 + above_count;
      if (new_count > stack_cap) {
        U64                  new_cap   = Max(stack_cap * 2, new_count);
        RB_BreakpadLineSpan *new_stack = push_array_no_zero(arena, RB_BreakpadLineSpan, new_cap);
        MemoryCopy(new_stack, stack, sizeof(stack[0]) * keep);
        MemoryCopy(new_stack + keep + 1, stack + k, sizeof(stack[0]) * above_count);
        stack     = new_stack;
        stack_cap = new_cap;
      } else {
        MemoryCopy(stack + keep + 1, stack + k, sizeof(stack[0]) * above_count);
      }
      stack[keep] = s;
      stack_count = new_count;
    }
  }
}

internal B32
rb_breakpad_lookup_line_at_voff(RDI_ParsedLineTable *line_info, U64 voff, U32 *out_line_num, U32 *out_file_idx)
{
  U64 idx = rdi_line_info_idx_from_voff(line_info, voff);
  if (idx < line_info->count && line_info->voffs[idx] <= voff && voff < line_info->voffs[idx + 1]) {
    *out_line_num = line_info->lines[idx].line_num;
    *out_file_idx = line_info->lines[idx].file_idx;
    return 1;
  }
  return 0;
}

// TODO: make a generic primite out of this for future large file prints

typedef struct RB_BreakpadWriter
{
  Arena       *arena;
  String8List *out;
  U8          *buf;
  U64          base;
  U64          used;
  U64          cap;
} RB_BreakpadWriter;

internal void
rb_bp_writer_commit(RB_BreakpadWriter *w)
{
  if (w->used > w->base) {
    str8_list_push(w->arena, w->out, str8(w->buf + w->base, w->used - w->base));
    w->base = w->used;
  }
}

internal inline U8 *
rb_bp_writer_reserve(RB_BreakpadWriter *w, U64 needed)
{
  if (w->used + needed > w->cap) {
    rb_bp_writer_commit(w);
    w->cap  = Max(MB(4), needed);
    w->buf  = push_array_no_zero(w->arena, U8, w->cap);
    w->base = 0;
    w->used = 0;
  }
  return w->buf + w->used;
}

internal inline U8 *
rb_bp_write_str8(U8 *dst, String8 s)
{
  MemoryCopy(dst, s.str, s.size);
  return dst + s.size;
}

internal inline U8 *
rb_bp_write_u64_hex(U8 *dst, U64 x)
{
  // this must be implemented with xor so msvc can do decent codegen
  U32 zcount = (bsr64(x) ^ 63) / 4;
  
#if ARCH_X64
  __m128i bytes = _mm_cvtsi64_si128(bswap_u64(x << (zcount * 4)));
  
  // 4-bit nibbles
  __m128i nibbles = _mm_unpacklo_epi8(_mm_srli_epi64(bytes, 4), bytes);
  nibbles = _mm_and_si128(nibbles, _mm_set1_epi8(0xf));
  
  // if nibble > 9
  __m128i mask = _mm_cmpgt_epi8(nibbles, _mm_set1_epi8(9));
  
  // result for 0..9
  __m128i result = _mm_add_epi8(nibbles, _mm_set1_epi8('0'));
  
  // update for a..f
  const char offset = 'a' - '0' - 10;
  result = _mm_add_epi8(result, _mm_and_si128(mask, _mm_set1_epi8(offset)));
  
  _mm_storeu_si128((__m128i*)dst, result);
  
  return dst + 16 - zcount;
#elif ARCH_ARM64
  uint8x8_t bytes = vreinterpret_u8_u64(vcreate_u64(bswap_u64(x << (zcount * 4))));
  
  // 4-bit nibbles
  uint8x8x2_t nibbles2 = vzip_u8(vshr_n_u8(bytes, 4), bytes);
  uint8x16_t nibbles = vcombine_u8(nibbles2.val[0], nibbles2.val[1]);
  nibbles = vandq_u8(nibbles, vdupq_n_u8(0xf));
  
  // nibbles -> ascii digit
  const char* table = "0123456789abcdef";
  uint8x16_t result = vqtbl1q_u8(vld1q_u8((const U8*)table), nibbles);
  
  vst1q_u8(dst, result);
  
  return dst + 16 - zcount;
#else
  read_only local_persist U8 hex_chars[16] = "0123456789abcdef";
  U8  tmp[16];
  U64 n = 0;
  do {
    tmp[n++] = hex_chars[x & 0xf];
    x >>= 4;
  } while (x != 0);
  for (U64 i = 0; i < n; i += 1) {
    dst[i] = tmp[n - 1 - i];
  }
  return dst + n;
#endif
}

internal inline U8 *
rb_bp_write_u64_dec(U8 *dst, U64 val)
{
  U8  tmp[24];
  U64 n = 0;
  do {
    tmp[n++] = (U8)('0' + (val % 10));
    val /= 10;
  } while (val != 0);
  for (U64 i = 0; i < n; i += 1) {
    dst[i] = tmp[n - 1 - i];
  }
  return dst + n;
}

internal inline U8 *
rb_bp_write_s64_dec(U8 *dst, S64 val)
{
  if (val < 0) {
    *dst++ = '-';
    return rb_bp_write_u64_dec(dst, (U64)(-val));
  }
  return rb_bp_write_u64_dec(dst, (U64)val);
}

internal inline void
rb_bp_write_inline_origin_line(RB_BreakpadWriter *w, U32 origin_id, String8 site_name)
{
  // "INLINE_ORIGIN " + dec + " " + site_name + "\n"
  U64 max_len = 14 + 12 + 1 + site_name.size + 1;
  U8 *start   = rb_bp_writer_reserve(w, max_len);
  U8 *dst     = start;
  MemoryCopy(dst, "INLINE_ORIGIN ", 14); dst += 14;
  dst = rb_bp_write_u64_dec(dst, origin_id);
  *dst++ = ' ';
  dst = rb_bp_write_str8(dst, site_name);
  *dst++ = '\n';
  w->used += (U64)(dst - start);
}

internal inline void
rb_bp_write_func_line(RB_BreakpadWriter *w, U64 voff_min, U64 size, String8 name)
{
  // "FUNC " + hex + " " + hex + " 0 " + name + "\n"
  U64 max_len = 5 + 16 + 1 + 16 + 3 + name.size + 1;
  U8 *start   = rb_bp_writer_reserve(w, max_len);
  U8 *dst     = start;
  MemoryCopy(dst, "FUNC ", 5); dst += 5;
  dst = rb_bp_write_u64_hex(dst, voff_min);
  *dst++ = ' ';
  dst = rb_bp_write_u64_hex(dst, size);
  *dst++ = ' ';
  *dst++ = '0';
  *dst++ = ' ';
  dst = rb_bp_write_str8(dst, name);
  *dst++ = '\n';
  w->used += (U64)(dst - start);
}

internal inline void
rb_bp_write_inline_line(RB_BreakpadWriter *w, U32 nest_level, U32 call_line, S64 call_file_id, U32 origin_id, Rng1U64 *clipped, U64 clipped_count)
{
  // "INLINE " + dec + " " + dec + " " + sdec + " " + dec + clipped_count * (" " + hex + " " + hex) + "\n"
  U64 max_len = 7 + 12 + 12 + 24 + 12 + clipped_count * 34 + 2;
  U8 *start   = rb_bp_writer_reserve(w, max_len);
  U8 *dst     = start;
  MemoryCopy(dst, "INLINE ", 7); dst += 7;
  dst = rb_bp_write_u64_dec(dst, nest_level);
  *dst++ = ' ';
  dst = rb_bp_write_u64_dec(dst, call_line);
  *dst++ = ' ';
  dst = rb_bp_write_s64_dec(dst, call_file_id);
  *dst++ = ' ';
  dst = rb_bp_write_u64_dec(dst, origin_id);
  for EachIndex(k, clipped_count) {
    *dst++ = ' ';
    dst = rb_bp_write_u64_hex(dst, clipped[k].min);
    *dst++ = ' ';
    dst = rb_bp_write_u64_hex(dst, clipped[k].max - clipped[k].min);
  }
  *dst++ = '\n';
  w->used += (U64)(dst - start);
}

internal inline void
rb_bp_write_line_span(RB_BreakpadWriter *w, U64 voff_min, U64 size, U32 line_num, U32 file_id)
{
  // hex + " " + hex + " " + dec + " " + dec + "\n"
  U8 *start = rb_bp_writer_reserve(w, 64);
  U8 *dst   = start;
  dst = rb_bp_write_u64_hex(dst, voff_min);
  *dst++ = ' ';
  dst = rb_bp_write_u64_hex(dst, size);
  *dst++ = ' ';
  dst = rb_bp_write_u64_dec(dst, line_num);
  *dst++ = ' ';
  dst = rb_bp_write_u64_dec(dst, file_id);
  *dst++ = '\n';
  w->used += (U64)(dst - start);
}

internal void
rb_breakpad_emit_inline_scopes(Arena                   *temp_arena,
                               RDI_Parsed              *rdi,
                               RDI_Scope               *scopes,
                               U64                      scope_count,
                               U64                     *scope_voffs,
                               U64                      scope_voff_count,
                               RDI_InlineSite          *inline_sites,
                               U64                      inline_site_count,
                               U32                     *origin_id_from_str_idx,
                               U64                      string_table_count,
                               U64                      source_file_count,
                               RDI_Scope               *parent_scope,
                               RDI_ParsedLineTable     *parent_line_info,
                               RDIM_Rng1U64             func_range,
                               U32                      nest_level,
                               U32                     *next_span_priority,
                               RB_BreakpadWriter       *out,
                               RB_BreakpadLineSpanList *spans)
{
  for (U32 child_idx = parent_scope->first_child_scope_idx;
       child_idx != 0 && child_idx < scope_count;
       child_idx = scopes[child_idx].next_sibling_scope_idx) {
    RDI_Scope *child = &scopes[child_idx];
    if (child->inline_site_idx != 0 && child->inline_site_idx < inline_site_count) {
      RDI_InlineSite      *site       = &inline_sites[child->inline_site_idx];
      RDI_ParsedLineTable  child_info = {0};
      if (site->line_table_idx != 0) {
        RDI_LineTable *child_lt = rdi_element_from_name_idx(rdi, LineTables, site->line_table_idx);
        rdi_parsed_from_line_table(rdi, child_lt, &child_info);
      }
      
      U64 vfirst = Min(child->voff_range_first, scope_voff_count);
      U64 vopl   = Min(child->voff_range_opl, scope_voff_count);
      
      // Collect ranges of this inline site that overlap the current FUNC range.
      Rng1U64  inline_clipped[8];
      Temp     rng_temp = {0};
      U64      max_rngs = vopl > vfirst ? (vopl - vfirst) / 2 : 0;
      Rng1U64 *clipped  = inline_clipped;
      if (max_rngs > ArrayCount(inline_clipped)) {
        rng_temp = scratch_begin(&temp_arena, 1);
        clipped  = push_array_no_zero(rng_temp.arena, Rng1U64, max_rngs);
      }
      U64 clipped_count = 0;
      for (U64 vi = vfirst; vi + 1 < vopl; vi += 2) {
        U64 rmin = Max(scope_voffs[vi + 0], func_range.min);
        U64 rmax = Min(scope_voffs[vi + 1], func_range.max);
        if (rmin < rmax) {
          clipped[clipped_count++] = r1u64(rmin, rmax);
        }
      }
      
      if (clipped_count != 0) {
        U32 call_line = 0;
        U32 call_file_idx = 0;
        if (parent_line_info != 0 && parent_line_info->count != 0) {
          rb_breakpad_lookup_line_at_voff(parent_line_info, clipped[0].min, &call_line, &call_file_idx);
        }
        S64 call_file_id = -1;
        if (call_file_idx != 0 && call_file_idx < source_file_count) {
          call_file_id = (S64)(call_file_idx - 1);
        }
        U32 name_idx  = site->name_string_idx < string_table_count ? site->name_string_idx : 0;
        U32 origin_id = origin_id_from_str_idx[name_idx];
        
        rb_bp_write_inline_line(out, nest_level, call_line, call_file_id, origin_id, clipped, clipped_count);
        
        // collect this inline site's own line spans with monotonically increasing DFS priority
        if (child_info.count != 0) {
          U32 priority = (*next_span_priority)++;
          for EachIndex(k, clipped_count) {
            rb_breakpad_line_spans_append_from_table(temp_arena, &child_info, clipped[k].min, clipped[k].max, source_file_count, priority, spans);
          }
        }
        
        // Recurse into nested inlines in DFS order so parent INLINE precedes child INLINE.
        rb_breakpad_emit_inline_scopes(temp_arena, rdi, scopes, scope_count, scope_voffs, scope_voff_count,
                                       inline_sites, inline_site_count, origin_id_from_str_idx, string_table_count,
                                       source_file_count, child, &child_info, func_range, nest_level + 1, next_span_priority, out, spans);
      }
      if (rng_temp.arena != 0) {
        scratch_end(rng_temp);
      }
    } else {
      // Lexical block: preserve nest_level and parent_line_info.
      rb_breakpad_emit_inline_scopes(temp_arena, rdi, scopes, scope_count, scope_voffs, scope_voff_count,
                                     inline_sites, inline_site_count, origin_id_from_str_idx, string_table_count,
                                     source_file_count, child, parent_line_info, func_range, nest_level, next_span_priority, out, spans);
    }
  }
}

internal B32
rb_emit_breakpad(Arena        *arena,
                 RDI_Parsed   *rdi,
                 RB_File      *exe,
                 RB_File      *dbg,
                 String8       module_name_override,
                 String8Array  remap_from,
                 String8Array  remap_to,
                 B32           fix_path_case,
                 String8       strip_prefix,
                 B32           emit_multiple_marker,
                 B32           emit_inlines,
                 String8List  *out_blobs)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  typedef struct {
    String8List  dump;
    String8List *lane_file_dumps;
    String8List *lane_origin_dumps;
    U64         *lane_origin_counts;
    String8List  public_dumps;
    String8List *func_chunk_dumps;
    U64          func_chunk_count;
    U64          func_chunk_cursor;
    U64          inline_site_count;
    U64          string_table_count;
    U8          *str_used;
    U32         *origin_id_from_str_idx;
    void        *case_cache;
  } P2B_Shared;
  enum { RB_BREAKPAD_PROC_CHUNK_SIZE = 256 };
  P2B_Shared *p2b_shared = 0;
  if (lane_idx() == 0) {
    U64 inline_site_count  = 0;
    U64 string_table_count = 0;
    U64 proc_count         = 0;
    rdi_table_from_name(rdi, Procedures, &proc_count);
    if (emit_inlines) {
      rdi_table_from_name(rdi, InlineSites, &inline_site_count);
      rdi_table_from_name(rdi, StringTable, &string_table_count);
    }
    U64 func_chunk_count = (proc_count + RB_BREAKPAD_PROC_CHUNK_SIZE - 1) / RB_BREAKPAD_PROC_CHUNK_SIZE;
    p2b_shared                     = push_array(arena, P2B_Shared, 1);
    p2b_shared->lane_file_dumps    = push_array(arena, String8List, lane_count());
    p2b_shared->lane_origin_dumps  = push_array(arena, String8List, lane_count());
    p2b_shared->lane_origin_counts = push_array(scratch.arena, U64, lane_count() + 1);
    p2b_shared->func_chunk_count   = func_chunk_count;
    p2b_shared->func_chunk_dumps   = push_array(arena, String8List, Max(1, func_chunk_count));
    p2b_shared->inline_site_count  = inline_site_count;
    p2b_shared->string_table_count = Max(1, string_table_count);
    if (emit_inlines && inline_site_count > 1) {
      p2b_shared->str_used               = push_array(scratch.arena, U8,  p2b_shared->string_table_count);
      p2b_shared->origin_id_from_str_idx = push_array(scratch.arena, U32, p2b_shared->string_table_count);
    }
#if OS_WINDOWS
    if (fix_path_case) {
      p2b_shared->case_cache = rb_path_case_cache_alloc(scratch.arena);
    }
#endif
  }
  lane_sync_u64(&p2b_shared, 0);
  
  // MODULE + INFO
  U64 module_valid = 0;
  if (lane_idx() == 0) ProfScope("Dump MODULE + INFO") {
    RDI_TopLevelInfo *tli = rdi_element_from_name_idx(rdi, TopLevelInfo, 0);
    
    // infer module name: explicit override, else PDB filename on Windows PDB, else exe/archive member, else RDI/dbg
    String8 module_name_string = module_name_override;
    if (module_name_string.size == 0) {
      if (dbg != 0 && dbg->format == RB_FileFormat_PDB) {
        module_name_string = dbg->path;
      } else if (exe != 0) {
        module_name_string = exe->archive_member.size != 0 ? exe->archive_member : exe->path;
      }
      if (module_name_string.size == 0) {
        module_name_string = str8_from_rdi_string_idx(rdi, tli->exe_name_string_idx);
      }
      if (module_name_string.size == 0 && dbg != 0) {
        module_name_string = dbg->archive_member.size != 0 ? dbg->archive_member : dbg->path;
      }
      module_name_string = str8_skip_last_slash(module_name_string);
    }
    
    String8 os        = s("");
    String8 cpu       = rb_breakpad_cpu_from_arch(arch_from_rdi_arch(tli->arch));
    String8 debug_id  = s("");
    String8 code_id   = s("");
    String8 code_file = s("");
    
    if (exe != 0 && exe->format == RB_FileFormat_Macho) {
      os       = s("mac");
      cpu      = rb_breakpad_cpu_from_arch(exe->macho.arch);
      debug_id = str8f(arena, "%S0", rb_hex_upper_from_data(scratch.arena, str8_array_fixed(exe->macho.uuid)));
    } else if (exe != 0 && exe->format == RB_FileFormat_ELF) {
      RB_File *elf_dbg = dbg != 0 ? dbg : exe;
      os  = s("Linux");
      cpu = rb_breakpad_cpu_from_arch(arch_from_elf_machine(exe->elf.hdr.e_machine));
      if (cpu.size == 0) {
        log_user_errorf("unsupported ELF machine %u\n", exe->elf.hdr.e_machine);
        goto done;
      }
      
      String8 build_id = elf_note_desc_from_bin(exe->data, &exe->elf, s("GNU"), GNU_NoteType_BuildId);
      if (build_id.size == 0 && exe != elf_dbg) {
        build_id = elf_note_desc_from_bin(elf_dbg->data, &elf_dbg->elf, s("GNU"), GNU_NoteType_BuildId);
      }
      
      U8      text_identifier[16] = {0};
      String8 identifier          = build_id;
      if (identifier.size == 0 &&
          (rb_breakpad_elf_text_identifier(exe->data, &exe->elf, text_identifier) ||
           (exe != elf_dbg && rb_breakpad_elf_text_identifier(elf_dbg->data, &elf_dbg->elf, text_identifier)))) {
        identifier = str8(text_identifier, sizeof(text_identifier));
      }
      
      if (identifier.size) {
        // debug ID uses GUID byte ordering plus age zero; CODE_ID preserves the
        // complete build ID, or the raw 16-byte text fallback when no ID exists
        Guid guid = {0};
        MemoryCopy(&guid, identifier.str, Min(sizeof(guid), identifier.size));
        debug_id = rb_breakpad_debug_id_from_guid_age(arena, guid, 0);
        code_id  = rb_hex_upper_from_data(arena, identifier);
      }
    } else if ((exe != 0 && exe->format == RB_FileFormat_PE) ||
               (dbg != 0 && dbg->format == RB_FileFormat_PDB)) {
      os = s("windows");
      
      Guid guid     = {0};
      U32  age      = 0;
      B32  got_guid = 0;
      if (dbg != 0 && dbg->format == RB_FileFormat_PDB) {
        Arch pdb_arch = Arch_Null;
        got_guid = rb_pdb_guid_age_arch(dbg, &guid, &age, &pdb_arch);
        cpu      = rb_breakpad_cpu_from_arch(pdb_arch);
      }
      
      if (exe != 0 && exe->format == RB_FileFormat_PE) {
        if (exe->pe.arch != Arch_Null) {
          cpu = rb_breakpad_cpu_from_arch(exe->pe.arch);
        }
        if (exe->pe.image_size != 0 && exe->path.size != 0) {
          code_id   = str8f(arena, "%08X%X", exe->pe.timestamp, exe->pe.image_size);
          code_file = str8_skip_last_slash(exe->path);
        }
        if ( ! got_guid) {
          got_guid = rb_pe_pdb70_guid_age(exe, &guid, &age);
        }
      }
      
      if (got_guid) {
        debug_id = rb_breakpad_debug_id_from_guid_age(arena, guid, age);
      }
    }
    done:;
    
    module_valid = debug_id.size != 0 && cpu.size != 0 && module_name_string.size != 0;
    if (module_valid) {
      str8_list_pushf(arena, &p2b_shared->dump, "MODULE %S %S %S %S\n", os, cpu, debug_id, module_name_string);
      if (code_id.size) {
        if (code_file.size) {
          str8_list_pushf(arena, &p2b_shared->dump, "INFO CODE_ID %S %S\n", code_id, code_file);
        } else {
          str8_list_pushf(arena, &p2b_shared->dump, "INFO CODE_ID %S\n", code_id);
        }
      }
    } else {
      if (cpu.size == 0) {
        log_user_errorf("Cannot emit Breakpad symbols: unsupported or missing module CPU architecture.\n");
      } else if (debug_id.size == 0) {
        log_user_errorf("Cannot emit Breakpad symbols: provide an ELF build ID or file-backed text, a Mach-O UUID, or a PDB/PE GUID and age.\n");
      } else {
        log_user_errorf("Cannot emit Breakpad symbols: missing module name.\n");
      }
    }
  }
  lane_sync_u64(&module_valid, 0);
  if (module_valid) {
    U64             source_file_count       = 0;
    RDI_SourceFile *source_files            = rdi_table_from_name(rdi, SourceFiles, &source_file_count);
    U64             inline_site_count       = p2b_shared->inline_site_count;
    U64             string_table_count      = p2b_shared->string_table_count;
    U32            *origin_id_from_str_idx  = p2b_shared->origin_id_from_str_idx;
    RDI_InlineSite *inline_sites            = 0;
    if (emit_inlines) {
      inline_sites = rdi_table_from_name(rdi, InlineSites, &inline_site_count);
    }
    U64             scope_count             = 0;
    RDI_Scope      *scopes                  = rdi_table_from_name(rdi, Scopes, &scope_count);
    U64             proc_count              = 0;
    RDI_Symbol     *procs                   = rdi_table_from_name(rdi, Procedures, &proc_count);
    U64             scope_voff_count        = 0;
    U64            *scope_voffs             = rdi_table_from_name(rdi, ScopeVOffData, &scope_voff_count);
    B32             have_inlines            = emit_inlines && inline_site_count > 1 && origin_id_from_str_idx != 0;
    
    ProfScope("dump FILE records") {
      if (strip_prefix.size != 0) {
        strip_prefix = rb_normalize_dir_prefix(scratch.arena, strip_prefix);
      }
      if (source_file_count > 0) {
        Rng1U64 range = lane_range(source_file_count - 1);
        for EachInRange(idx, range) {
          Temp temp = temp_begin(scratch.arena);
          String8 src_path = str8_from_rdi_path_node_idx(temp.arena, rdi, source_files[idx + 1].file_path_node_idx);
          src_path = rb_breakpad_file_path(temp.arena, remap_from, remap_to, fix_path_case, p2b_shared->case_cache, strip_prefix, src_path);
          str8_list_pushf(arena, &p2b_shared->lane_file_dumps[lane_idx()], "FILE %I64u %S\n", idx, src_path);
          temp_end(temp);
        }
      }
      lane_sync();
    }
    
    if (have_inlines) ProfScope("dump INLINE_ORIGIN records") {
      U64  string_offs_count = 0;
      U32 *string_offs       = rdi_table_from_name(rdi, StringTable, &string_offs_count);
      U64  string_data_size  = 0;
      U8  *string_data       = rdi_table_from_name(rdi, StringData, &string_data_size);
      U8  *str_used          = p2b_shared->str_used;
      
      // Pass 1: mark every StringTable index referenced by an inline site (parallel).
      Rng1U64 site_range = lane_range(inline_site_count - 1);
      for EachInRange(idx, site_range) {
        U32 name_idx = inline_sites[idx + 1].name_string_idx;
        if (name_idx >= string_table_count) {
          name_idx = 0;
        }
        if (str_used[name_idx] == 0) {
          str_used[name_idx] = 1;
        }
      }
      lane_sync();
      
      // Pass 2: normalize empty strings to index 0 and count unique non-empty names per lane.
      Rng1U64 str_range = lane_range(string_table_count);
      U64 local_count = 0;
      for EachInRange(str_idx, str_range) {
        if (str_used[str_idx] == 0) { continue; }
        if (str_idx == 0) {
          continue;
        }
        U64 len = 0;
        if (str_idx < string_offs_count && string_offs_count > 1) {
          U32 off_raw = string_offs[str_idx];
          U32 opl_raw = str_idx + 1 < string_offs_count ? string_offs[str_idx + 1] : (U32)string_data_size;
          U32 opl     = Min(opl_raw, (U32)string_data_size);
          U32 off     = Min(off_raw, opl);
          len         = opl - off;
        }
        if (len == 0) {
          str_used[str_idx] = 2; // empty string -> shares omitted origin at index 0
          if (str_used[0] == 0) {
            str_used[0] = 1;
          }
        } else {
          local_count += 1;
        }
      }
      p2b_shared->lane_origin_counts[lane_idx()] = local_count;
      lane_sync();
      
      // prefix-sum origin base IDs per lane on lane 0 (reserving ID 0 if omitted name is used)
      if (lane_idx() == 0) {
        U64 cursor = (str_used[0] != 0) ? 1 : 0;
        for EachIndex(ln_idx, lane_count()) {
          U64 cnt = p2b_shared->lane_origin_counts[ln_idx];
          p2b_shared->lane_origin_counts[ln_idx] = cursor;
          cursor += cnt;
        }
        p2b_shared->lane_origin_counts[lane_count()] = cursor;
      }
      lane_sync();
      
      // Pass 3: assign origin_ids and emit INLINE_ORIGIN lines into per-lane buffers in parallel.
      RB_BreakpadWriter writer = {
        .arena = arena,
        .out   = &p2b_shared->lane_origin_dumps[lane_idx()],
      };
      if (lane_idx() == 0 && str_used[0] != 0) {
        origin_id_from_str_idx[0] = 0;
        rb_bp_write_inline_origin_line(&writer, 0, s("<name omitted>"));
      }
      U32 next_origin = (U32)p2b_shared->lane_origin_counts[lane_idx()];
      for EachInRange(str_idx, str_range) {
        U8 flag = str_used[str_idx];
        if (flag == 0 || str_idx == 0) { continue; }
        if (flag == 2) {
          origin_id_from_str_idx[str_idx] = 0;
          continue;
        }
        U32 off_raw = string_offs[str_idx];
        U32 opl_raw = str_idx + 1 < string_offs_count ? string_offs[str_idx + 1] : (U32)string_data_size;
        U32 opl     = Min(opl_raw, (U32)string_data_size);
        U32 off     = Min(off_raw, opl);
        String8 site_name = str8(string_data + off, opl - off);
        U32 origin_id = next_origin++;
        origin_id_from_str_idx[str_idx] = origin_id;
        rb_bp_write_inline_origin_line(&writer, origin_id, site_name);
      }
      rb_bp_writer_commit(&writer);
      lane_sync();
    }
    
    ProfScope("dump FUNC + PUBLIC records") {
      // overlap PUBLIC record generation with parallel FUNC dumping when multiple lanes are active
      if (lane_count() > 1 && lane_idx() == 0) {
        ProfScope("dump PUBLIC records") {
          p2b_shared->public_dumps = rb_breakpad_public_records(arena, rdi, exe, dbg, emit_multiple_marker);
        }
      }
      
      U64 chunk_count = p2b_shared->func_chunk_count;
      RB_BreakpadWriter writer = {
        .arena = arena,
      };
      for (;;) {
        U64 chunk_idx = ins_atomic_u64_inc_eval(&p2b_shared->func_chunk_cursor) - 1;
        if (chunk_idx >= chunk_count) { break; }
        
        U64 idx_min = chunk_idx * RB_BREAKPAD_PROC_CHUNK_SIZE;
        U64 idx_opl = Min(idx_min + RB_BREAKPAD_PROC_CHUNK_SIZE, proc_count);
        writer.out  = &p2b_shared->func_chunk_dumps[chunk_idx];
        
        for (U64 idx = idx_min; idx < idx_opl; idx += 1) {
          // breakpad FUNC records carry a single contiguous range, so emit one
          // FUNC + clipped line block per non-empty voff range of the procedure
          RDI_Symbol *proc       = &procs[idx];
          RDI_Scope  *root_scope = rdi_element_from_name_idx(rdi, Scopes, proc->root_scope_idx);
          
          U64 voff_first = Min(root_scope->voff_range_first, scope_voff_count);
          U64 voff_opl   = Min(root_scope->voff_range_opl, scope_voff_count);
          if (voff_first + 1 >= voff_opl) { continue; }
          
          Temp    temp = temp_begin(scratch.arena);
          String8 name = {0};
          
          for (U64 voff_idx = voff_first; voff_idx + 1 < voff_opl; voff_idx += 2) {
            RDIM_Rng1U64 voff_range = {
              scope_voffs[voff_idx + 0],
              scope_voffs[voff_idx + 1],
            };
            if (voff_range.min >= voff_range.max) { continue; }
            
            // dump function header
            if (name.size == 0) {
              if (str8_from_rdi_string_idx(rdi, proc->name_string_idx).size == 0) {
                name = str8_from_rdi_string_idx(rdi, proc->link_name_string_idx);
              }
              if (name.size == 0) {
                name = fully_qualified_str8_from_rdi_symbol(temp.arena, rdi, proc);
              }
            }
            rb_bp_write_func_line(&writer, voff_range.min, voff_range.max - voff_range.min, name);
            
            // extract unit line table
            RDI_Unit            *unit       = rdi_unit_from_voff(rdi, voff_range.min);
            RDI_LineTable       *line_table = rdi_line_table_from_unit(rdi, unit);
            RDI_ParsedLineTable  line_info  = {0};
            rdi_parsed_from_line_table(rdi, line_table, &line_info);
            
            if (have_inlines && root_scope->first_child_scope_idx != 0) {
              Temp                    inline_temp        = temp_begin(temp.arena);
              RB_BreakpadLineSpanList raw_spans          = {0};
              RB_BreakpadLineSpanList resolved_spans     = {0};
              U32                     next_span_priority = 1;
              rb_breakpad_line_spans_append_from_table(inline_temp.arena, &line_info, voff_range.min, voff_range.max, source_file_count, 0, &raw_spans);
              rb_breakpad_emit_inline_scopes(inline_temp.arena, rdi, scopes, scope_count,
                                             scope_voffs, scope_voff_count, inline_sites, inline_site_count,
                                             origin_id_from_str_idx, string_table_count, source_file_count,
                                             root_scope, &line_info, voff_range, 0, &next_span_priority, &writer, &raw_spans);
              rb_breakpad_line_spans_resolve(inline_temp.arena, &raw_spans, &resolved_spans);
              for EachIndex(s_idx, resolved_spans.count) {
                RB_BreakpadLineSpan span = resolved_spans.v[s_idx];
                rb_bp_write_line_span(&writer,
                                      span.voff_min,
                                      span.voff_opl - span.voff_min,
                                      span.line_num,
                                      span.file_idx - 1);
              }
              temp_end(inline_temp);
            } else {
              // find the interval containing the range start
              U64 first = rdi_line_info_idx_range_from_voff(&line_info, voff_range.min, 0);
              if (first == max_U64) {
                first = 0;
                if (line_info.count > 0 && voff_range.min >= line_info.voffs[line_info.count - 1]) {
                  first = line_info.count - 1;
                }
              }
              
              // advance by index so empty intervals and sequence-end gaps cannot stop
              // the rest of the range; only emit nonempty spans clipped to the FUNC
              for (U64 line_info_idx = first > 0 ? first - 1 : 0;
                   line_info_idx < line_info.count && line_info.voffs[line_info_idx] < voff_range.max;
                   line_info_idx += 1) {
                RDI_Line *line          = &line_info.lines[line_info_idx];
                U64       line_voff_min = Max(line_info.voffs[line_info_idx], voff_range.min);
                U64       line_voff_opl = Min(line_info.voffs[line_info_idx + 1], voff_range.max);
                if (line->file_idx != 0 && line->file_idx < source_file_count && line_voff_min < line_voff_opl) {
                  rb_bp_write_line_span(&writer,
                                        line_voff_min,
                                        line_voff_opl - line_voff_min,
                                        line->line_num,
                                        line->file_idx - 1);
                }
              }
            }
          }
          temp_end(temp);
        }
        rb_bp_writer_commit(&writer);
      }
      
      if (lane_count() == 1 && lane_idx() == 0) {
        ProfScope("dump PUBLIC records") {
          p2b_shared->public_dumps = rb_breakpad_public_records(arena, rdi, exe, dbg, emit_multiple_marker);
        }
      }
    }
    lane_sync();
    
    if (lane_idx() == 0) {
      for EachIndex(ln_idx, lane_count()) {
        str8_list_concat_in_place(&p2b_shared->dump, &p2b_shared->lane_file_dumps[ln_idx]);
      }
      if (have_inlines) {
        for EachIndex(ln_idx, lane_count()) {
          str8_list_concat_in_place(&p2b_shared->dump, &p2b_shared->lane_origin_dumps[ln_idx]);
        }
      }
      for EachIndex(chunk_idx, p2b_shared->func_chunk_count) {
        str8_list_concat_in_place(&p2b_shared->dump, &p2b_shared->func_chunk_dumps[chunk_idx]);
      }
      str8_list_concat_in_place(&p2b_shared->dump, &p2b_shared->public_dumps);
    }
    lane_sync();
    
    *out_blobs = p2b_shared->dump;
  }
  
#if OS_WINDOWS
  if (lane_idx() == 0 && p2b_shared->case_cache != 0) {
    rb_path_case_cache_release((RB_PathCaseCache *)p2b_shared->case_cache);
    p2b_shared->case_cache = 0;
  }
#endif
  
  scratch_end(scratch);
  return module_valid != 0;
}

internal void
rb_emit_voff2line(Arena *arena, RDI_Parsed *rdi, CmdLine *cmdline, String8List *out_blobs)
{
  if (lane_idx() == 0) {
    Temp scratch = scratch_begin(&arena, 1);
    
    U64 voff = 0;
    {
      String8 voff_str = cmd_line_string(cmdline, s("voff"));
      try_u64_from_str8_c_rules(voff_str, &voff);
      log_infof("User specified \"%S\" as virtual offset; parsed as 0x%I64x", voff_str, voff);
    }
    
    RDI_Line        line     = rdi_line_from_voff(rdi, voff);
    RDI_SourceFile *src_file = rdi_element_from_name_idx(rdi, SourceFiles, line.file_idx);
    
    RDI_Scope *voff_scope = rdi_scope_from_voff(rdi, voff);
    for (RDI_Scope *scope = voff_scope, *null_scope = rdi_element_from_name_idx(rdi, Scopes, 0);
         scope != 0 && scope != null_scope;
         scope = rdi_parent_from_scope(rdi, scope)) {
      RDI_InlineSite *inline_site      = rdi_inline_site_from_scope(rdi, scope);
      RDI_InlineSite *null_inline_site = rdi_element_from_name_idx(rdi, InlineSites, 0);
      if (inline_site && inline_site != null_inline_site) {
        RDI_LineTable *inline_line_table      = rdi_element_from_name_idx(rdi, LineTables, inline_site->line_table_idx);
        RDI_LineTable *null_inline_line_table = rdi_element_from_name_idx(rdi, LineTables, 0);
        if (inline_line_table && inline_line_table != null_inline_line_table) {
          String8         inline_name          = str8_from_rdi_string_idx(rdi, inline_site->name_string_idx);
          RDI_Line        inline_line          = rdi_line_from_line_table_voff(rdi, inline_line_table, voff);
          RDI_SourceFile *inline_src_file      = rdi_element_from_name_idx(rdi, SourceFiles, inline_line.file_idx);
          RDI_SourceFile *null_inline_src_file = rdi_element_from_name_idx(rdi, SourceFiles, 0);
          if (inline_src_file && inline_src_file != null_inline_src_file) {
            String8 path = str8_from_rdi_path_node_idx(scratch.arena, rdi, inline_src_file->file_path_node_idx);
            str8_list_pushf(arena, out_blobs, "[inlined] %S %S:%u\n", inline_name, path, inline_line.line_num);
          }
        }
      }
    }
    
    String8 path = str8_from_rdi_path_node_idx(scratch.arena, rdi, src_file->file_path_node_idx);
    str8_list_pushf(arena, out_blobs, "%S:%u\n", path, line.line_num);
    
    scratch_end(scratch);
  }
}

internal B32
rb_emit_dump(Arena *arena, CmdLine *cmdline, RB_FileList input_files, String8List *out_blobs)
{
  B32 deterministic = cmd_line_has_flag(cmdline, s("deterministic"));
  
  // unpack dump subset flags
  RDI_DumpSubsetFlags rdi_dump_subset_flags = RDI_DumpSubsetFlag_All;
  DW_SectionFlags     dw_dump_subset_flags  = DW_SectionFlag_All;
  EH_DumpSubsetFlags  eh_dump_subset_flags  = EH_DumpSubsetFlag_All;
  ELF_DumpSubsetFlags elf_dump_subset_flags = ELF_DumpSubsetFlag_All;
  {
    String8List only_names = cmd_line_strings(cmdline, s("only"));
    if (only_names.node_count != 0) {
      rdi_dump_subset_flags = 0;
      dw_dump_subset_flags  = 0;
      eh_dump_subset_flags  = 0;
      elf_dump_subset_flags = 0;
    }
    for EachNode(n, String8Node, only_names.first) {
#define X(name, name_lower, title) if (str8_match(n->string, s(#name_lower), 0)) { rdi_dump_subset_flags |= RDI_DumpSubsetFlag_##name; continue; }
      RDI_DumpSubset_XList
#undef X
#define X(_N, _L, ...) if (str8_match(n->string, str8_skip(s(_L), 1), 0)) { dw_dump_subset_flags |= DW_SectionFlag_##_N; continue; }
      DW_SectionKind_XList
#undef X
#define X(name, name_lower, title) if (str8_match(n->string, s(#name_lower), 0)) { eh_dump_subset_flags |= EH_DumpSubsetFlag_##name; continue; }
      EH_DumpSubset_XList
#undef X
#define X(name, name_lower, title) if (str8_match(n->string, s(#name_lower), 0)) { elf_dump_subset_flags |= ELF_DumpSubsetFlag_##name; continue; }
      ELF_DumpSubset_XList
#undef X
    }
    String8List omit_names = cmd_line_strings(cmdline, s("omit"));
    for EachNode(n, String8Node, omit_names.first) {
#define X(name, name_lower, title) if (str8_match(n->string, s(#name_lower), 0)) { rdi_dump_subset_flags &= ~RDI_DumpSubsetFlag_##name; continue; }
      RDI_DumpSubset_XList
#undef X
#define X(_N, _L, ...) if (str8_match(n->string, str8_skip(s(_L), 1), 0)) { dw_dump_subset_flags &= ~DW_SectionFlag_##_N; continue; }
      DW_SectionKind_XList
#undef X
#define X(name, name_lower, title) if (str8_match(n->string, s(#name_lower), 0)) { eh_dump_subset_flags &= ~EH_DumpSubsetFlag_##name; continue; }
      EH_DumpSubset_XList
#undef X
#define X(name, name_lower, title) if (str8_match(n->string, s(#name_lower), 0)) { elf_dump_subset_flags &= ~ELF_DumpSubsetFlag_##name; continue; }
      ELF_DumpSubset_XList
#undef X
    }
  }
  
  // dump input files in order
  B32 ok = 1;
  for EachNode(n, RB_FileNode, input_files.first) {
    RB_File *f = n->v;
    if (lane_idx() == 0 && ! deterministic) {
      str8_list_pushf(arena, out_blobs, "// %S (%S)\n\n", f->path, rb_file_format_display_name_table[f->format]);
    }
    lane_sync();
    
    Arch    arch               = Arch_Null;
    DW_Raw  dw                 = {0};
    U64     eh_frame_hdr_vaddr = 0;
    U64     eh_frame_vaddr     = 0;
    String8 eh_frame_hdr       = {0};
    String8 eh_frame           = {0};
    switch (f->format) {
      case RB_FileFormat_PE: {
        arch = f->pe.arch;
        if (f->format_flags & RB_FileFormatFlag_HasDWARF) {
          String8             raw_sections  = str8_substr(f->data, f->pe.section_table_range);
          U64                 section_count = raw_sections.size / sizeof(COFF_SectionHeader);
          COFF_SectionHeader *section_table = (COFF_SectionHeader *)raw_sections.str;
          String8             string_table  = str8_substr(f->data, f->pe.string_table_range);
          dw = dw_raw_from_coff_section_table(arena, f->data, string_table, section_count, section_table);
        }
      } break;
      
      case RB_FileFormat_ELF: {
        arch = arch_from_elf_machine(f->elf.hdr.e_machine);
        for EachIndex(sect_idx, f->elf.hdr.e_shnum) {
          ELF_Shdr64 *shdr = &f->elf.shdrs.v[sect_idx];
          String8     name = elf_name_from_shdr64(f->data, &f->elf, shdr);
          if (str8_match(name, s(".eh_frame_hdr"), 0)) {
            eh_frame_hdr       = str8_substr(f->data, r1u64s(shdr->sh_offset, shdr->sh_size));
            eh_frame_hdr_vaddr = shdr->sh_addr;
          } else if (str8_match(name, s(".eh_frame"), 0)) {
            eh_frame       = str8_substr(f->data, r1u64s(shdr->sh_offset, shdr->sh_size));
            eh_frame_vaddr = shdr->sh_addr;
          }
        }
        if (f->format_flags & RB_FileFormatFlag_HasDWARF) {
          DW_Raw *shared_raw = 0;
          if (lane_idx() == 0) {
            shared_raw  = push_array(arena, DW_Raw, 1);
            *shared_raw = dw_raw_from_elf_bin(arena, f->data, &f->elf);
          }
          lane_sync_u64(&shared_raw, 0);
          dw = *shared_raw;
        }
        if (lane_idx() == 0) {
          String8List elf_strings = elf_dump(arena, f->data, elf_dump_subset_flags);
          str8_list_concat_in_place(out_blobs, &elf_strings);
        }
      } break;
      
      case RB_FileFormat_Macho: {
        arch = f->macho.arch;
        dw   = dw_raw_from_macho_bin(f->data, &f->macho);
      } break;
      
      case RB_FileFormat_COFF_OBJ:
      case RB_FileFormat_COFF_BigOBJ: {
        COFF_FileHeaderInfo coff_obj      = coff_file_header_info_from_data(f->data);
        String8             string_table  = str8_substr(f->data, coff_obj.string_table_range);
        U64                 section_count = coff_obj.section_count_no_null;
        COFF_SectionHeader *section_table = (COFF_SectionHeader *)str8_substr(f->data, coff_obj.section_table_range).str;
        dw = dw_raw_from_coff_section_table(arena, f->data, string_table, section_count, section_table);
      } break;
      
      case RB_FileFormat_RDI: {
        RDI_Parsed      rdi        = {0};
        B32             decompress = (rdi_dump_subset_flags & ~RDI_DumpSubsetFlag_DataSections) != 0;
        RDI_ParseStatus rdi_status = rb_rdi_parse_and_decompress(arena, f->data, decompress, &rdi);
        if (rdi_status == RDI_ParseStatus_Good) {
          String8List dump = rdi_dump_list_from_parsed(arena, &rdi, rdi_dump_subset_flags);
          if (lane_idx() == 0) {
            str8_list_concat_in_place(out_blobs, &dump);
          }
        } else {
          if (lane_idx() == 0) {
            log_user_errorf("RDI parse failure: %S\n", rb_string_from_rdi_parse_status(rdi_status));
          }
          ok = 0;
          goto done;
        }
      } break;
      
      default: break;
    }
    
    if (f->format_flags & RB_FileFormatFlag_HasDWARF) {
      if (lane_idx() == 0) {
        str8_list_pushf(arena, out_blobs, "\n// %S (%S) (DWARF)\n\n",
                        deterministic ? str8_skip_last_slash(f->path) : f->path,
                        rb_file_format_display_name_table[f->format]);
      }
      String8List dump = dw_dump_list_from_raw(arena, &dw, arch, dw_dump_subset_flags);
      if (lane_idx() == 0) {
        str8_list_concat_in_place(out_blobs, &dump);
      }
      lane_sync();
    }
    
    if (f->format_flags & RB_FileFormatFlag_HasEhFrame) {
      if (lane_idx() == 0) {
        String8List dump = eh_dump_list_from_data(arena, arch, eh_frame_hdr_vaddr, eh_frame_vaddr, eh_frame_hdr, eh_frame, eh_dump_subset_flags);
        str8_list_concat_in_place(out_blobs, &dump);
      }
      lane_sync();
    }
  }
  
  done:;
  return ok;
}

internal B32
rb_write_outputs(String8 output_path, String8List output_blobs)
{
  B32 ok = 1;
  if (output_path.size != 0) {
    ProfScope("write outputs [file]") {
      ok = write_data_list_to_file_path(output_path, output_blobs);
      if (ok) {
        log_infof("Results written to %S", output_path);
      } else {
        log_user_errorf("ERROR: failed to write file %S\n", output_path);
      }
    }
  } else {
    ProfScope("write outputs [stdout]") {
      for EachNode(n, String8Node, output_blobs.first) {
        for (U64 off = 0; off < n->string.size;) {
          U64 size_to_write = Min(n->string.size - off, GB(2));
          if (fwrite(n->string.str + off, 1, size_to_write, stdout) != size_to_write) {
            ok = 0;
            break;
          }
          off += size_to_write;
        }
        if ( ! ok) { break; }
      }
      if (fflush(stdout) != 0) {
        ok = 0;
      }
      if (ok) {
        log_info(s("Results written to stdout"));
      } else {
        log_user_errorf("ERROR: failed to write stdout\n");
      }
    }
  }
  return ok;
}

internal void
rb_print_log_lines(Arena *arena, String8 text)
{
  if (text.size != 0) {
    String8List lines = wrapped_lines_from_string(arena, text, 80, 80, 0);
    for EachNode(n, String8Node, lines.first) {
      fprintf(stderr, "%.*s\n", str8_varg(n->string));
    }
  }
}

internal void
rb_entry_point(CmdLine *cmdline)
{
  Temp scratch = scratch_begin(0, 0);
  
  U64     threads_count                     = get_system_info()->logical_processor_count;
  String8 threads_count_from_cmdline_string = cmd_line_string(cmdline, str8_lit("thread_count"));
  if (threads_count_from_cmdline_string.size != 0) {
    U64 threads_count_from_cmdline = 0;
    if (try_u64_from_str8_c_rules(threads_count_from_cmdline_string, &threads_count_from_cmdline)) {
      threads_count = threads_count_from_cmdline;
    }
  }
  
  Thread          *threads        = push_array(scratch.arena, Thread, threads_count);
  RB_ThreadParams *threads_params = push_array(scratch.arena, RB_ThreadParams, threads_count);
  Barrier          barrier        = barrier_alloc(threads_count);
  U64              broadcast_val  = 0;
  for EachIndex(idx, threads_count) {
    threads_params[idx].cmdline                   = cmdline;
    threads_params[idx].lane_ctx.lane_idx         = idx;
    threads_params[idx].lane_ctx.lane_count       = threads_count;
    threads_params[idx].lane_ctx.barrier          = barrier;
    threads_params[idx].lane_ctx.broadcast_memory = &broadcast_val;
    threads[idx] = thread_launch(rb_thread_entry_point, &threads_params[idx]);
  }
  
  for EachIndex(idx, threads_count) {
    thread_join(threads[idx], max_U64);
  }
  
  scratch_end(scratch);
}

internal void
rb_thread_entry_point(void *p)
{
  Temp scratch = scratch_begin(0, 0);
  
  RB_ThreadParams *params           = p;
  CmdLine         *cmdline          = params->cmdline;
  LaneCtx          lctx             = params->lane_ctx;
  ThreadNameF("radbin_thread_%I64u", lctx.lane_idx);
  lane_ctx(lctx);
  
  Arena *arena            = arena_alloc();
  Arena *conversion_arena = 0;
  Arena *bake_arena       = 0;
  Arena *flat_rdi_arena   = 0;
  Log   *log              = log_alloc();
  log_select(log);
  log_scope_begin();
  
  enum { ExitCode_Ok, ExitCode_Error };
  int exit_code = ExitCode_Error;
  
  //
  // Shared state
  //
  if (lane_idx() == 0) {
    rb_shared = push_array(arena, RB_Shared, 1);
    rb_shared->arch_hint             = Arch_CURRENT;
    rb_shared->arch_hint_is_explicit = cmd_line_has_flag(cmdline, s("arch"));
    if (rb_shared->arch_hint_is_explicit) {
      rb_shared->arch_hint = arch_from_string(cmd_line_string(cmdline, s("arch")));
      if (rb_shared->arch_hint == Arch_Null) {
        log_user_errorf("--arch requires one architecture: x64 (x86_64/amd64), x86 (i386/i686), arm64 (aarch64), or arm32 (arm).\n");
        rb_shared->input_error = 1;
      }
    }
  }
  lane_sync();
  if (rb_shared->input_error) {
    goto exit;
  }
  
  String8       output_path = cmd_line_string(cmdline, s("out"));
  RB_OutputKind output_kind = rb_output_kind_from_cmdline(cmdline, output_path);
  
  //
  // Help
  //
  if (output_kind == RB_OutputKind_Null || cmdline->inputs.node_count == 0) {
    if (lane_idx() == 0) {
      rb_print_help(output_kind);
    }
    exit_code = ExitCode_Error;
    goto exit;
  }
  
  //
  // Load inputs
  //
  if (lane_idx() == 0) ProfScope("analyze & load command line input files") {
    rb_load_input_files(arena, cmdline);
  }
  lane_sync();
  RB_FileList  input_files                   = rb_shared->input_files;
  RB_FileList *input_files_from_format_table = rb_shared->input_files_from_format_table;
  if (rb_shared->input_error) {
    goto exit;
  }
  
  //
  // Run selected tool
  //
  String8List output_blobs = {0};
  switch (output_kind) {
    default: InvalidPath;
    
    case RB_OutputKind_RDI:
    case RB_OutputKind_Breakpad:
    case RB_OutputKind_Stripped:
    case RB_OutputKind_VOff2Line: {
      if (output_kind == RB_OutputKind_Stripped && input_files_from_format_table[RB_FileFormat_RDI].count != 0) {
        if (lane_idx() == 0) {
          log_user_errorf("--stripped does not support existing RDI inputs; provide native debug information instead.\n");
        }
        goto exit;
      }
      
      B32          breakpad_subset           = output_kind == RB_OutputKind_Breakpad || output_kind == RB_OutputKind_Stripped;
      String8      breakpad_strip_prefix     = cmd_line_string(cmdline, s("breakpad_strip_path_prefix"));
      String8      breakpad_module_name      = cmd_line_string(cmdline, s("breakpad_module_name"));
      B32          breakpad_multiple_symbols = cmd_line_has_flag(cmdline, s("breakpad_multiple_symbols"));
      B32          breakpad_inlines          = cmd_line_has_flag(cmdline, s("breakpad_inlines"));
      B32          breakpad_fix_path_case    = cmd_line_has_flag(cmdline, s("breakpad_fix_path_case"));
      String8Array breakpad_remap_from       = {0};
      String8Array breakpad_remap_to         = {0};
      if (output_kind == RB_OutputKind_Breakpad) {
        String8 remap_error = {0};
        if ( ! rb_parse_breakpad_path_remaps(arena, cmdline, &breakpad_remap_from, &breakpad_remap_to, &remap_error)) {
          if (lane_idx() == 0) {
            log_user_errorf("%S\n", remap_error);
          }
          goto exit;
        }
        if (cmd_line_has_flag(cmdline, s("breakpad_strip_path_prefix")) && breakpad_strip_prefix.size == 0) {
          if (lane_idx() == 0) {
            log_user_errorf("--breakpad_strip_path_prefix requires a nonempty directory prefix.\n");
          }
          goto exit;
        }
        if (cmd_line_has_flag(cmdline, s("breakpad_module_name"))) {
          B32 valid_module_name = breakpad_module_name.size != 0;
          for EachIndex(i, breakpad_module_name.size) {
            U8 ch = breakpad_module_name.str[i];
            if (ch < 0x20 || ch == 0x7f || char_is_slash(ch)) {
              valid_module_name = 0;
              break;
            }
          }
          if ( ! valid_module_name) {
            if (lane_idx() == 0) {
              log_user_errorf("--breakpad_module_name requires a nonempty module name without slashes or control characters.\n");
            }
            goto exit;
          }
        }
      }
      
      // unpack subset flags
      RDIM_SubsetFlags subset_flags = ~0;
      switch (output_kind) {
        default: InvalidPath;
        case RB_OutputKind_RDI: {
          String8List only_names = cmd_line_strings(cmdline, s("only"));
          if (only_names.node_count != 0) {
            subset_flags = 0;
          }
          for EachNode(n, String8Node, only_names.first) {
#define X(name, name_lower) if (str8_match(n->string, s(#name_lower), 0)) { subset_flags |= RDIM_SubsetFlag_##name; continue; }
#define Y(name, name_lower) X(name, name_lower)
            RDIM_Subset_XList
#undef X
#undef Y
          }
          String8List omit_names = cmd_line_strings(cmdline, s("omit"));
          for EachNode(n, String8Node, omit_names.first) {
#define X(name, name_lower) if (str8_match(n->string, s(#name_lower), 0)) { subset_flags &= ~RDIM_SubsetFlag_##name; continue; }
#define Y(name, name_lower) X(name, name_lower)
            RDIM_Subset_XList
#undef X
#undef Y
          }
        } break;
        case RB_OutputKind_Breakpad: {
          subset_flags = (RDIM_SubsetFlag_Units|RDIM_SubsetFlag_Procedures|RDIM_SubsetFlag_LineInfo|RDIM_SubsetFlag_Namespaces);
          if (breakpad_inlines) {
            subset_flags |= (RDIM_SubsetFlag_Scopes|RDIM_SubsetFlag_InlineLineInfo);
          }
        } break;
        case RB_OutputKind_Stripped: {
          subset_flags = (RDIM_SubsetFlag_Units|RDIM_SubsetFlag_Procedures|RDIM_SubsetFlag_LineInfo|RDIM_SubsetFlag_InlineLineInfo|RDIM_SubsetFlag_Namespaces);
        } break;
        case RB_OutputKind_VOff2Line: {
          subset_flags = (RDIM_SubsetFlag_Units|RDIM_SubsetFlag_LineInfo|RDIM_SubsetFlag_InlineLineInfo|RDIM_SubsetFlag_Procedures);
        } break;
      }
      
      // mixed native/RDI conversion is unsupported; otherwise a single RDI can
      // be silently ignored instead of being decoded and checked
      U64 rdi_input_count = input_files_from_format_table[RB_FileFormat_RDI].count;
      if (rdi_input_count != 0 && rdi_input_count != input_files.count) {
        if (lane_idx() == 0) {
          log_user_errorf("RDI inputs cannot be mixed with native inputs for conversion.\n");
        }
        goto exit;
      }
      
      // validate every RDI input before any joining/conversion work begins
      U64 rdi_inputs_valid = 1;
      if (lane_idx() == 0) {
        for EachNode(n, RB_FileNode, input_files_from_format_table[RB_FileFormat_RDI].first) {
          RDI_Parsed      rdi    = {0};
          RDI_ParseStatus status = rdi_parse(n->v->data.str, n->v->data.size, &rdi);
          if (status != RDI_ParseStatus_Good) {
            log_user_errorf("RDI parse failure for %S (%S)\n", n->v->path, rb_string_from_rdi_parse_status(status));
            rdi_inputs_valid = 0;
          }
        }
      }
      lane_sync_u64(&rdi_inputs_valid, 0);
      if ( ! rdi_inputs_valid) {
        goto exit;
      }
      
      // select exe/dbg inputs up front for converters and Breakpad
      B32               force    = cmd_line_has_flag(cmdline, s("force"));
      RB_SelectedInputs selected = rb_select_inputs(input_files_from_format_table, output_kind, force);
      if (selected.error.size != 0) {
        if (lane_idx() == 0) {
          log_user_errorf("%S", selected.error);
        }
        goto exit;
      }
      
      // warn about explicit inputs that are not used by the conversion
      if (lane_idx() == 0) {
        B32 using_rdi = rdi_input_count != 0;
        for EachNode(n, RB_FileNode, input_files.first) {
          RB_File *f = n->v;
          if ( ! (f->format_flags & RB_FileFormatFlag_Explicit)) { continue; }
          B32 used = f == selected.exe || f == selected.dbg || (using_rdi && f->format == RB_FileFormat_RDI);
          if ( ! used) {
            fprintf(stderr, "warning: unused input file '%.*s'\n", str8_varg(f->path));
          }
        }
      }
      
      // loose conversion objects are needed only until all lanes finish baking
      conversion_arena = arena_alloc();
      
      // convert inputs to RDI info
      B32                  convert_done          = 0;
      RDIM_BakeParams      pdb_bake_params       = {0};
      RDIM_BakeParams      dwarf_bake_params     = {0};
      RDIM_BakeParamsNode *first_rdi_bake_params = 0;
      RDIM_BakeParamsNode *last_rdi_bake_params  = 0;
      {
        // DWARF Converter (PE / ELF / Mach-O)
        B32 convert_dwarf = selected.exe != 0 &&
        ((selected.exe->format == RB_FileFormat_PE && (selected.exe->format_flags & RB_FileFormatFlag_HasDWARF)) ||
         (selected.exe->format == RB_FileFormat_ELF && selected.dbg != 0 && selected.dbg->format == RB_FileFormat_ELF) ||
         (selected.exe->format == RB_FileFormat_Macho && selected.dbg != 0 && selected.dbg->format == RB_FileFormat_Macho));
        if (convert_dwarf) {
          RB_File           *exe_file             = selected.exe;
          RB_File           *dbg_file             = selected.exe->format == RB_FileFormat_PE ? selected.exe : selected.dbg;
          D2R_ConvertParams *dwarf_convert_params = 0;
          String8            image_name           = exe_file->archive_member.size != 0 ? str8_skip_last_slash(exe_file->archive_member) : exe_file->path;
          if (lane_idx() == 0) {
            dwarf_convert_params = push_array(conversion_arena, D2R_ConvertParams, 1);
            dwarf_convert_params->exe_name           = image_name;
            dwarf_convert_params->exe_data           = exe_file->data;
            dwarf_convert_params->subset_flags       = subset_flags;
            dwarf_convert_params->deterministic      = cmd_line_has_flag(cmdline, s("deterministic"));
            dwarf_convert_params->skip_exe_hash      = breakpad_subset;
            dwarf_convert_params->single_symbol_name = breakpad_subset;
            dwarf_convert_params->fold_inlined_lines = output_kind == RB_OutputKind_Breakpad;
            
            switch (exe_file->format) {
              case RB_FileFormat_PE: {
                log_infof("PEs w/ DWARF specified; converting DWARF data to RDI\n");
                
                PE_BinInfo          bin           = exe_file->pe;
                String8             raw_sections  = str8_substr(exe_file->data, bin.section_table_range);
                COFF_SectionHeader *section_table = str8_deserial_get_raw_ptr(raw_sections, 0, sizeof(COFF_SectionHeader)*bin.section_count);
                String8             string_table  = str8_substr(exe_file->data, bin.string_table_range);
                dwarf_convert_params->arch            = bin.arch;
                dwarf_convert_params->base_vaddr      = bin.image_base;
                dwarf_convert_params->raw             = dw_raw_from_coff_section_table(conversion_arena, exe_file->data, string_table, bin.section_count, section_table);
                dwarf_convert_params->path_style      = PathStyle_WindowsAbsolute;
                dwarf_convert_params->binary_sections = c2r_rdi_binary_sections_from_coff_sections(conversion_arena, exe_file->data, string_table, bin.section_count, section_table);
              } break;
              case RB_FileFormat_ELF: {
                log_infof("ELFs specified; converting DWARF data to RDI\n");
                
                ELF_Bin *dbg_bin = &dbg_file->elf;
                dwarf_convert_params->arch            = arch_from_elf_machine(dbg_bin->hdr.e_machine);
                dwarf_convert_params->base_vaddr      = elf_base_addr_from_bin(dbg_bin);
                dwarf_convert_params->raw             = dw_raw_from_elf_bin(conversion_arena, dbg_file->data, dbg_bin);
                dwarf_convert_params->path_style      = PathStyle_UnixAbsolute;
                dwarf_convert_params->binary_sections = e2r_rdi_binary_sections_from_elf_section_table(conversion_arena, dbg_file->data, dbg_bin, &dbg_bin->shdrs);
              } break;
              case RB_FileFormat_Macho: {
                log_infof("Mach-O specified; converting DWARF data to RDI\n");
                
                MACHO_Bin *dbg_bin = &dbg_file->macho;
                dwarf_convert_params->arch            = dbg_bin->arch;
                dwarf_convert_params->base_vaddr      = dbg_bin->base_vaddr;
                dwarf_convert_params->raw             = dw_raw_from_macho_bin(dbg_file->data, dbg_bin);
                dwarf_convert_params->path_style      = PathStyle_UnixAbsolute;
                dwarf_convert_params->binary_sections = m2r_rdi_binary_section_from_macho_sections(conversion_arena, dbg_bin);
              } break;
              default: InvalidPath;
            }
          }
          lane_sync_u64(&dwarf_convert_params, 0);
          
          ProfScope("Convert DWARF") dwarf_bake_params = d2r_convert(conversion_arena, dwarf_convert_params);
          if (output_kind == RB_OutputKind_RDI && exe_file->format == RB_FileFormat_ELF &&
              (subset_flags & (RDIM_SubsetFlag_Procedures|RDIM_SubsetFlag_ProcedureNameMap)) &&
              (exe_file->elf.hdr.e_type == ELF_Type_Exec || exe_file->elf.hdr.e_type == ELF_Type_Dyn)) {
            lane_sync();
            if (lane_idx() == 0) ProfScope("Convert ELF code symbols") {
              Temp temp = scratch_begin(&conversion_arena, 1);
              RB_File *files[] = {exe_file, dbg_file};
              E2R_SymbolSource sources[ArrayCount(files)] = {0};
              U64 source_count = exe_file == dbg_file ? 1 : 2;
              for EachIndex(i, source_count) {
                sources[i].bin = &files[i]->elf;
                sources[i].symbols = elf_symbols_from_bin(temp.arena, files[i]->data, sources[i].bin);
              }
              e2r_add_public_procedures(conversion_arena, &dwarf_bake_params, dwarf_convert_params->base_vaddr, sources, source_count);
              scratch_end(temp);
            }
          }
          convert_done = 1;
        }
        
        // PDB Converter
        if (selected.dbg != 0 && selected.dbg->format == RB_FileFormat_PDB) {
          log_infof("PDBs specified; converting PDB data to RDI\n");
          
          RB_File *exe_file = selected.exe != 0 ? selected.exe : &rb_file_nil;
          RB_File *pdb_file = selected.dbg;
          
          P2R_ConvertParams pdb_convert_params = {
            .input_pdb_name     = pdb_file->path,
            .input_exe_name     = exe_file->path,
            .input_pdb_data     = pdb_file->data,
            .input_exe_data     = exe_file->data,
            .subset_flags       = subset_flags,
            .deterministic      = cmd_line_has_flag(cmdline, s("deterministic")),
            .single_symbol_name = breakpad_subset,
          };
          ProfScope("Convert PDB") pdb_bake_params = p2r_convert2(conversion_arena, &pdb_convert_params);
          convert_done = 1;
        }
        
        // RDI joining
        if (rdi_input_count > 1) {
          convert_done = 1;
          log_infof("RDIs specified; joining RDIs\n");
          
          RDI_Parsed *rdis = 0;
          if (lane_idx() == 0) {
            rdis = push_array(conversion_arena, RDI_Parsed, rdi_input_count);
            U64 rdi_idx = 0;
            for EachNode(n, RB_FileNode, input_files_from_format_table[RB_FileFormat_RDI].first) {
              RB_File         *f          = n->v;
              RDI_Parsed      *rdi        = &rdis[rdi_idx++];
              RDI_ParseStatus  rdi_status = rb_rdi_parse_and_decompress(conversion_arena, f->data, 1, rdi);
              if (rdi_status != RDI_ParseStatus_Good) {
                *rdi             = rdi_parsed_nil;
                rdi_inputs_valid = 0;
                log_user_errorf("RDI parse/decompression failure for %S (%S)\n", f->path, rb_string_from_rdi_parse_status(rdi_status));
              }
            }
          }
          lane_sync_u64(&rdis, 0);
          lane_sync_u64(&rdi_inputs_valid, 0);
          
          if (rdi_inputs_valid) {
            for EachIndex(rdi_idx, rdi_input_count) {
              RDIM_BakeParamsNode *n = push_array(conversion_arena, RDIM_BakeParamsNode, 1);
              n->v = rdim_loose_from_rdi(conversion_arena, subset_flags, &rdis[rdi_idx]);
              SLLQueuePush(first_rdi_bake_params, last_rdi_bake_params, n);
            }
          }
        }
      }
      lane_sync();
      if ( ! rdi_inputs_valid) {
        goto exit;
      }
      
      // no output path? -> pick one based on input files
      if (output_path.size == 0) {
        RB_FileFormat priority[]         = {RB_FileFormat_PDB, RB_FileFormat_PE, RB_FileFormat_ELF, RB_FileFormat_Macho, RB_FileFormat_RDI};
        String8       output_path__noext = {0};
        for EachElement(idx, priority) {
          RB_File *f = rb_file_list_first(&input_files_from_format_table[priority[idx]]);
          if (f->path.size != 0) {
            output_path__noext = str8_chop_last_dot(f->path);
            if (f->archive_member.size != 0) {
              output_path__noext = str8_chop_last_dot(output_path__noext);
            }
            break;
          }
        }
        switch (output_kind) {
          default: break;
          case RB_OutputKind_RDI:
          case RB_OutputKind_Stripped: { output_path = str8f(arena, "%S.rdi",  output_path__noext); } break;
          case RB_OutputKind_Breakpad: { output_path = str8f(arena, "%S.psym", output_path__noext); } break;
        }
      }
      
      // single RDI passthrough
      B32 noop_conversion = input_files.count == 1 && rb_file_list_first(&input_files)->format == RB_FileFormat_RDI;
      if (noop_conversion) {
        convert_done = 1;
        log_infof("Single RDI specified; passing through (skipping conversion)");
      }
      
      if ( ! convert_done) {
        if (lane_idx() == 0) {
          log_user_errorf("Could not load debug info from the specified inputs. You must provide a valid PDB file, a PE/ELF/Mach-O file with DWARF debug info, or RDI file(s).");
        }
        goto exit;
      }
      
      // bake & serialize (or unpack single RDI passthrough)
      bake_arena = arena_alloc();
      RDIM_SerializedSectionBundle *serialized_section_bundle = 0;
      if (noop_conversion) {
        if (lane_idx() == 0) {
          serialized_section_bundle = push_array(arena, RDIM_SerializedSectionBundle, 1);
          RB_File         *f          = rb_file_list_first(&input_files);
          RDI_Parsed       rdi        = {0};
          RDI_ParseStatus  rdi_status = rb_rdi_parse_and_decompress(bake_arena, f->data, 1, &rdi);
          if (rdi_status != RDI_ParseStatus_Good) {
            rdi_inputs_valid = 0;
            log_user_errorf("RDI parse/decompression failure for %S (%S)\n", f->path, rb_string_from_rdi_parse_status(rdi_status));
          } else {
            for EachIndex(idx, Min(rdi.sections_count, RDI_SectionKind_COUNT)) {
              serialized_section_bundle->sections[idx] = rdim_serialized_section_make_unpacked(rdi.raw_data + rdi.sections[idx].off, rdi.sections[idx].unpacked_size);
            }
          }
        }
        lane_sync_u64(&serialized_section_bundle, 0);
        lane_sync_u64(&rdi_inputs_valid, 0);
        if ( ! rdi_inputs_valid) {
          goto exit;
        }
      } else {
        RDIM_BakeParams *bake_params = 0;
        if (lane_idx() == 0) {
          bake_params = push_array(conversion_arena, RDIM_BakeParams, 1);
          
          // TODO: this rebuilds whole unit map when both converters contribute units;
          // PDB always supplies the contribution map however DWARF makes it optional
          // and ideally we should lazy infer only missing ranges
          if(pdb_bake_params.units.total_count && dwarf_bake_params.units.total_count) {
            bake_params->infer_unit_vmap = 1;
          }
          
          rdim_bake_params_concat_in_place(bake_params, &pdb_bake_params);
          rdim_bake_params_concat_in_place(bake_params, &dwarf_bake_params);
          for EachNode(n, RDIM_BakeParamsNode, first_rdi_bake_params) {
            rdim_bake_params_concat_in_place(bake_params, &n->v);
          }
          bake_params->skip_scope_vmap = (output_kind == RB_OutputKind_Breakpad);
        }
        lane_sync_u64(&bake_params, 0);
        
        RDIM_BakeResults bake_results = {0};
        ProfScope("bake") {
          bake_results = rdim_bake(bake_arena, bake_params);
        }
        
        if (lane_idx() == 0) ProfScope("serialize") {
          serialized_section_bundle    = push_array(arena, RDIM_SerializedSectionBundle, 1);
          serialized_section_bundle[0] = bake_results.section_bundle;
        }
        lane_sync_u64(&serialized_section_bundle, 0);
      }
      
      ProfScope("release conversion data") {
        lane_sync();
        arena_release(conversion_arena);
        conversion_arena = 0;
        lane_sync();
      }
      
      // consumers share one independent flat RDI image
      RDI_Parsed *flat_rdi = 0;
      if (output_kind == RB_OutputKind_Breakpad || output_kind == RB_OutputKind_VOff2Line) {
        ProfScope("flatten to RDI data") {
          typedef struct {
            U8         *dst;
            U64         total_size;
            U64         blob_count;
            String8    *blobs;
            U64        *blob_offs;
          } RB_FlattenShared;
          RB_FlattenShared *flatten_shared = 0;
          Temp flatten_temp = temp_begin(scratch.arena);
          if (lane_idx() == 0) {
            flat_rdi_arena = arena_alloc();
            String8List rdi_blobs = rdim_file_blobs_from_section_bundle(flatten_temp.arena, serialized_section_bundle);
            flatten_shared             = push_array(flatten_temp.arena, RB_FlattenShared, 1);
            flatten_shared->total_size = rdi_blobs.total_size;
            flatten_shared->dst        = push_array_no_zero(flat_rdi_arena, U8, rdi_blobs.total_size);
            flatten_shared->blob_count = rdi_blobs.node_count;
            flatten_shared->blobs      = push_array_no_zero(flatten_temp.arena, String8, rdi_blobs.node_count);
            flatten_shared->blob_offs  = push_array_no_zero(flatten_temp.arena, U64, rdi_blobs.node_count);
            U64 off = 0;
            U64 idx = 0;
            for EachNode(n, String8Node, rdi_blobs.first) {
              flatten_shared->blobs[idx]     = n->string;
              flatten_shared->blob_offs[idx] = off;
              off += n->string.size;
              idx += 1;
            }
          }
          lane_sync_u64(&flatten_shared, 0);
          
          // parallel slice copy across all lanes so large RDI sections and initial page faults scale wide
          Rng1U64 copy_range = lane_range(flatten_shared->total_size);
          if (copy_range.min < copy_range.max) {
            for EachIndex(b_idx, flatten_shared->blob_count) {
              U64 blob_min = flatten_shared->blob_offs[b_idx];
              U64 blob_max = blob_min + flatten_shared->blobs[b_idx].size;
              if (blob_max <= copy_range.min) { continue; }
              if (blob_min >= copy_range.max) { break; }
              U64 seg_min = Max(blob_min, copy_range.min);
              U64 seg_max = Min(blob_max, copy_range.max);
              MemoryCopy(flatten_shared->dst + seg_min,
                         flatten_shared->blobs[b_idx].str + (seg_min - blob_min),
                         seg_max - seg_min);
            }
          }
          lane_sync();
          
          if (lane_idx() == 0) {
            flat_rdi                   = push_array(flat_rdi_arena, RDI_Parsed, 1);
            RDI_ParseStatus rdi_status = rdi_parse(flatten_shared->dst, flatten_shared->total_size, flat_rdi);
            if (rdi_status != RDI_ParseStatus_Good) {
              rdi_inputs_valid = 0;
              log_user_errorf("RDI parse failure after serialization (%S)\n", rb_string_from_rdi_parse_status(rdi_status));
            }
          }
          lane_sync_u64(&flat_rdi, 0);
          lane_sync_u64(&rdi_inputs_valid, 0);
          temp_end(flatten_temp);
        }
        
        ProfScope("release baked sections") {
          arena_release(bake_arena);
          bake_arena = 0;
          lane_sync();
        }
        if ( ! rdi_inputs_valid) {
          goto exit;
        }
      }
      
      // generate output
      switch (output_kind) {
        default: break;
        
        case RB_OutputKind_RDI:
        case RB_OutputKind_Stripped: {
          B32 compress_zstd     = cmd_line_has_flag(cmdline, s("compress-zstd"));
          S32 compression_level = 9;
#if RDI_USE_ZSTD
          if (compress_zstd) {
            String8 level_string = cmd_line_string(cmdline, s("compress-zstd"));
            if (level_string.size != 0) {
              String8 digits    = {0};
              S64     sign      = sign_from_str8(level_string, &digits);
              B32     valid     = digits.size <= 10 && level_string.size - digits.size <= 1 && str8_is_integer(digits, 10);
              S64     level     = valid ? sign*(S64)u64_from_str8(digits, 10) : 0;
              S32     min_level = ZSTD_minCLevel();
              S32     max_level = ZSTD_maxCLevel();
              if ( ! valid || level < min_level || level > max_level) {
                if (lane_idx() == 0) {
                  log_user_errorf("--compress-zstd expects a decimal level between %d and %d (0 selects Zstd's default).\n", min_level, max_level);
                }
                goto exit;
              }
              compression_level = (S32)level;
            }
          }
#else
          if (compress_zstd) {
            if (lane_idx() == 0) { log_user_errorf("--compress-zstd requires a build with RDI_USE_ZSTD enabled.\n"); }
            goto exit;
          }
#endif
          
          RDIM_SerializedSectionBundle compressed_bundle = serialized_section_bundle[0];
          if (compress_zstd || cmd_line_has_flag(cmdline, s("compress"))) ProfScope("compress") {
            RDI_SectionEncoding encoding = compress_zstd ? RDI_SectionEncoding_Zstd : RDI_SectionEncoding_LZB;
            compressed_bundle = rdim_compress(arena, serialized_section_bundle, encoding, compression_level);
          }
          
          String8List blobs = rdim_file_blobs_from_section_bundle(arena, &compressed_bundle);
          str8_list_concat_in_place(&output_blobs, &blobs);
        } break;
        
        case RB_OutputKind_Breakpad: {
          if ( ! rb_emit_breakpad(arena, flat_rdi, selected.exe, selected.dbg, breakpad_module_name, breakpad_remap_from, breakpad_remap_to, breakpad_fix_path_case, breakpad_strip_prefix, breakpad_multiple_symbols, breakpad_inlines, &output_blobs)) {
            goto exit;
          }
        } break;
        
        case RB_OutputKind_VOff2Line: {
          rb_emit_voff2line(arena, flat_rdi, cmdline, &output_blobs);
        } break;
      }
    } break;
    
    case RB_OutputKind_Dump: {
      if ( ! rb_emit_dump(arena, cmdline, input_files, &output_blobs)) {
        goto exit;
      }
    } break;
  }
  
  //
  // Write outputs
  //
  U64 write_ok = 1;
  if (lane_idx() == 0) {
    write_ok = rb_write_outputs(output_path, output_blobs);
  }
  lane_sync_u64(&write_ok, 0);
  if (write_ok && ! rb_shared->input_error) {
    exit_code = ExitCode_Ok;
  }
  
  exit:;
  lane_sync();
  if (flat_rdi_arena   != 0) { arena_release(flat_rdi_arena);   flat_rdi_arena   = 0; }
  if (bake_arena       != 0) { arena_release(bake_arena);       bake_arena       = 0; }
  if (conversion_arena != 0) { arena_release(conversion_arena); conversion_arena = 0; }
  if (lane_idx() == 0) {
    for EachNode(n, RB_FileNode, rb_shared->input_files.first) {
      rb_release_input_file(n->v);
    }
  }
  
  //
  // Print logs
  //
  LogScopeResult log_scope = log_scope_end(arena);
  if (lane_idx() == 0) {
    if (cmd_line_has_flag(cmdline, s("verbose"))) {
      rb_print_log_lines(arena, log_scope.strings[LogMsgKind_Info]);
    }
    rb_print_log_lines(arena, log_scope.strings[LogMsgKind_UserError]);
  }
  lane_sync();
  
  if (lane_idx() == 0 && exit_code != 0 && !cmd_line_has_flag(cmdline, s("no_abort_on_failure"))) {
    abort_self(exit_code);
  }
  
  scratch_end(scratch);
}
