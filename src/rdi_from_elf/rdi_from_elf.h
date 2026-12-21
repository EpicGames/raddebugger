// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef RDI_FROM_ELF_H
#define RDI_FROM_ELF_H

internal RDIM_BinarySectionList e2r_rdi_binary_sections_from_elf_section_table(Arena *arena, String8 data, ELF_Bin *bin, ELF_Shdr64Array *shdrs);

typedef struct E2R_SymbolSource
{
  ELF_Bin *bin;
  ELF_SymbolArray symbols;
} E2R_SymbolSource;

internal B32 e2r_symbol_is_code(ELF_Bin *bin, ELF_Symbol *symbol);
internal void e2r_add_public_procedures(Arena *arena, RDIM_BakeParams *params, U64 base_vaddr, E2R_SymbolSource *sources, U64 source_count);

#endif // RDI_FROM_ELF_H
