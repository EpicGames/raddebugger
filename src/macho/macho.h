// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef MACHO_H
#define MACHO_H

// mach-o/loader.h and mach-o/fat.h. CIGAM values identify swapped byte order.
typedef enum MACHO_Magic
{
  MACHO_Magic_32        = 0xfeedfaceu, // MH_MAGIC
  MACHO_Magic_32Swap    = 0xcefaedfeu, // MH_CIGAM
  MACHO_Magic_64        = 0xfeedfacfu, // MH_MAGIC_64
  MACHO_Magic_64Swap    = 0xcffaedfeu, // MH_CIGAM_64
  MACHO_Magic_Fat32     = 0xcafebabeu, // FAT_MAGIC
  MACHO_Magic_Fat32Swap = 0xbebafecau, // FAT_CIGAM
  MACHO_Magic_Fat64     = 0xcafebabfu, // FAT_MAGIC_64
  MACHO_Magic_Fat64Swap = 0xbfbafecau, // FAT_CIGAM_64
} MACHO_Magic;

// mach/machine.h: ABI bits are part of cpu_type, not cpu_subtype.
typedef enum MACHO_CPUType
{
  MACHO_CPUType_ABIMask  = 0xff000000u, // CPU_ARCH_MASK
  MACHO_CPUType_ABI64    = 0x01000000u, // CPU_ARCH_ABI64
  MACHO_CPUType_ABI64_32 = 0x02000000u, // CPU_ARCH_ABI64_32
  MACHO_CPUType_X86      = 7,
  MACHO_CPUType_X64      = MACHO_CPUType_X86 | MACHO_CPUType_ABI64,
  MACHO_CPUType_ARM      = 12,
  MACHO_CPUType_ARM64    = MACHO_CPUType_ARM | MACHO_CPUType_ABI64,
  MACHO_CPUType_ARM64_32 = MACHO_CPUType_ARM | MACHO_CPUType_ABI64_32,
} MACHO_CPUType;

// mach-o/loader.h: MH_* filetype values (MH_DSYM is 10, not MH_DYLIB_STUB).
typedef enum MACHO_FileType
{
  MACHO_FileType_Object     = 1,
  MACHO_FileType_Execute    = 2,
  MACHO_FileType_FVMLib     = 3,
  MACHO_FileType_Core       = 4,
  MACHO_FileType_Preload    = 5,
  MACHO_FileType_Dylib      = 6,
  MACHO_FileType_Dylinker   = 7,
  MACHO_FileType_Bundle     = 8,
  MACHO_FileType_DylibStub  = 9,
  MACHO_FileType_DSYM       = 10,
  MACHO_FileType_KextBundle = 11,
  MACHO_FileType_Fileset    = 12,
  MACHO_FileType_GPUExecute = 13,
  MACHO_FileType_GPUDylib   = 14,
} MACHO_FileType;

#pragma pack(push, 1)

// on-disk fat_header, fat_arch, fat_arch_64, and mach_header_64
typedef struct MACHO_FatHeader
{
  U32 magic;
  U32 arch_count;
} MACHO_FatHeader;

typedef struct MACHO_FatArch32
{
  U32 cpu_type;
  U32 cpu_subtype;
  U32 offset;
  U32 size;
  U32 align; // log2 of the required file offset alignment
} MACHO_FatArch32;

typedef struct MACHO_FatArch64
{
  U32 cpu_type;
  U32 cpu_subtype;
  U64 offset;
  U64 size;
  U32 align; // log2 of the required file offset alignment
  U32 reserved; // must be zero
} MACHO_FatArch64;

typedef struct MACHO_Header64
{
  U32 magic;
  U32 cpu_type;
  U32 cpu_subtype;
  U32 file_type;
  U32 command_count;
  U32 command_size;
  U32 flags;
  U32 reserved;
} MACHO_Header64;

#pragma pack(pop)

typedef struct MACHO_Slice
{
  B32     valid;
  String8 error;
  Arch    arch;
  Rng1U64 range; // relative to the input, including for thin images
  String8 data;
} MACHO_Slice;

typedef struct MACHO_Section
{
  String8 name;
  String8 segment_name;
  Rng1U64 vrange;
  Rng1U64 frange;
  U32     flags;
  U32     init_prot;
  B32     is_debug;
  B32     is_file_backed;
} MACHO_Section;

typedef struct MACHO_Bin
{
  B32            valid;
  String8        error;
  Arch           arch;
  U32            file_type;
  U64            base_vaddr;
  B32            has_uuid;
  U8             uuid[16];
  B32            has_symtab;
  U64            symbol_count;
  Rng1U64        symbol_table_range;
  Rng1U64        string_table_range;
  U64            section_count;
  MACHO_Section *sections;
} MACHO_Bin;

typedef struct MACHO_Symbol
{
  U32     strx;
  U8      type;
  U8      sect;
  U16     desc;
  U64     value;
  String8 name;
  B32     name_valid;
} MACHO_Symbol;

typedef struct MACHO_SymbolArray
{
  U64           count;
  MACHO_Symbol *v;
} MACHO_SymbolArray;

internal B32 macho_is_magic(U32 magic);
internal Arch arch_from_macho_cpu_type(U32 cpu_type);
internal MACHO_Slice macho_slice_from_data(Arena *arena, String8 data, Arch arch_hint);
internal MACHO_Bin macho_bin_from_data(Arena *arena, String8 data);
internal MACHO_SymbolArray macho_symbols_from_bin(Arena *arena, String8 data, MACHO_Bin *bin);

#endif // MACHO_H
