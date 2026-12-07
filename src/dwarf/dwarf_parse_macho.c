// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

internal DW_Raw
dw_raw_from_macho_bin(String8 data, MACHO_Bin *bin)
{
  DW_Raw result = {0};

  for EachIndex(idx, bin->section_count) {
    MACHO_Section *section = &bin->sections[idx];
    if (section->is_debug && str8_match(str8_prefix(section->name, 8), s("__zdebug"), 0)) {
      if (lane_idx() == 0) { log_user_errorf("Compressed Mach-O DWARF sections are not supported.\n"); }
      return (DW_Raw){0};
    }
    if (section->is_debug && section->is_file_backed) {
      // Mach-O section names are limited to 16 bytes
      DW_SectionKind kind = str8_match(section->name, s("__debug_str_offs"), 0) ? DW_SectionKind_StrOffsets : dw_section_kind_from_string(section->name);
      if (kind != DW_SectionKind_Null && result.sec[kind].data.size == 0) {
        result.sec[kind].name = section->name;
        result.sec[kind].data = str8_substr(data, section->frange);
      }
    }
  }

  return result;
}

