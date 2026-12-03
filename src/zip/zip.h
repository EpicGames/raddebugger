// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef ZIP_INCLUDE_H
#define ZIP_INCLUDE_H

// --- Types -------------------------------------------------------------------

// PKWARE APPNOTE 6.3.10, section 4.3: record signatures (little-endian "PK" tags).
typedef U32 ZIP_Signature;
enum
{
  ZIP_Signature_LocalFileHeader            = 0x04034b50,
  ZIP_Signature_CentralDirectoryHeader     = 0x02014b50,
  ZIP_Signature_EndOfCentralDirectory      = 0x06054b50,
  ZIP_Signature_Zip64EndOfCentralDirectory = 0x06064b50,
  ZIP_Signature_Zip64Locator               = 0x07064b50,
  ZIP_Signature_DataDescriptor             = 0x08074b50,
  ZIP_Signature_ArchiveExtraData           = 0x08064b50,
  ZIP_Signature_DigitalSignature           = 0x05054b50,
};

// PKWARE-defined extra-field IDs, APPNOTE 4.5.2. Third-party IDs are also allowed.
typedef U16 ZIP_ExtraFieldKind;
enum
{
  ZIP_ExtraFieldKind_Zip64                     = 0x0001,
  ZIP_ExtraFieldKind_AVInfo                    = 0x0007,
  ZIP_ExtraFieldKind_ExtendedLanguageReserved  = 0x0008,
  ZIP_ExtraFieldKind_OS2                       = 0x0009,
  ZIP_ExtraFieldKind_NTFS                      = 0x000a,
  ZIP_ExtraFieldKind_OpenVMS                   = 0x000c,
  ZIP_ExtraFieldKind_Unix                      = 0x000d,
  ZIP_ExtraFieldKind_StreamAndForkReserved     = 0x000e,
  ZIP_ExtraFieldKind_PatchDescriptor           = 0x000f,
  ZIP_ExtraFieldKind_PKCS7Store                = 0x0014,
  ZIP_ExtraFieldKind_X509FileSignature         = 0x0015,
  ZIP_ExtraFieldKind_X509DirectorySignature    = 0x0016,
  ZIP_ExtraFieldKind_StrongEncryption          = 0x0017,
  ZIP_ExtraFieldKind_RecordManagementControls  = 0x0018,
  ZIP_ExtraFieldKind_PKCS7RecipientList        = 0x0019,
  ZIP_ExtraFieldKind_TimestampReserved         = 0x0020,
  ZIP_ExtraFieldKind_PolicyDecryptionKey       = 0x0021,
  ZIP_ExtraFieldKind_SmartcryptKeyProvider     = 0x0022,
  ZIP_ExtraFieldKind_SmartcryptPolicyKeyData   = 0x0023,
  ZIP_ExtraFieldKind_IBMAttributes             = 0x0065,
  ZIP_ExtraFieldKind_IBMCompressedReserved     = 0x0066,
  ZIP_ExtraFieldKind_POSZIPReserved            = 0x4690,
};

enum
{
  ZIP_Disk_First       = 0, // ZIP disk numbers are zero-based.
  ZIP_DiskCount_Single = 1,
};

// PKWARE APPNOTE 6.3.10, section 4.4.5. Naming a method does not imply decoder support.
// https://pkware.cachefly.net/webdocs/casestudies/APPNOTE.TXT
typedef U16 ZIP_CompressionMethod;
enum
{
  ZIP_CompressionMethod_Stored              = 0,
  ZIP_CompressionMethod_Shrink              = 1,
  ZIP_CompressionMethod_ReduceFactor1       = 2,
  ZIP_CompressionMethod_ReduceFactor2       = 3,
  ZIP_CompressionMethod_ReduceFactor3       = 4,
  ZIP_CompressionMethod_ReduceFactor4       = 5,
  ZIP_CompressionMethod_Implode             = 6,
  ZIP_CompressionMethod_TokenizingReserved  = 7,
  ZIP_CompressionMethod_Deflate             = 8,
  ZIP_CompressionMethod_Deflate64           = 9,
  ZIP_CompressionMethod_DCLImplode          = 10, // Also used by old IBM TERSE.
  ZIP_CompressionMethod_Reserved11          = 11,
  ZIP_CompressionMethod_BZip2               = 12,
  ZIP_CompressionMethod_Reserved13          = 13,
  ZIP_CompressionMethod_LZMA                = 14,
  ZIP_CompressionMethod_Reserved15          = 15,
  ZIP_CompressionMethod_IBM_CMPSC           = 16,
  ZIP_CompressionMethod_Reserved17          = 17,
  ZIP_CompressionMethod_IBM_TERSE           = 18,
  ZIP_CompressionMethod_IBM_LZ77            = 19,
  ZIP_CompressionMethod_ZstandardDeprecated = 20, // Superseded by method 93.
  // Values 21-92 are unassigned in APPNOTE 6.3.10.
  ZIP_CompressionMethod_Zstandard           = 93,
  ZIP_CompressionMethod_MP3                 = 94,
  ZIP_CompressionMethod_XZ                  = 95,
  ZIP_CompressionMethod_JPEG                = 96,
  ZIP_CompressionMethod_WavPack             = 97,
  ZIP_CompressionMethod_PPMd                = 98, // Version I, revision 1.
  ZIP_CompressionMethod_AEEncryption        = 99, // AE-x encryption marker, not a compression codec.
};

typedef U16 ZIP_Flags;
enum
{
  ZIP_Flag_Encrypted                   = (1 << 0),
  ZIP_Flag_DeflateCompressionLevelMask = (3 << 1), // Compression-level hint; does not affect decoding.
  ZIP_Flag_DataDescriptor              = (1 << 3), // Sizes/CRC are supplied by the central directory.
  ZIP_Flag_StrongEncryption            = (1 << 6),
  ZIP_Flag_UTF8                        = (1 << 11), // UTF-8 filenames and comments.
  ZIP_Flag_MaskedLocalHeaders          = (1 << 13), // Used with central-directory encryption.
};

// --- On-Disk Records ---------------------------------------------------------

#pragma pack(push, 1)

typedef struct ZIP_LocalFileHeader
{
  ZIP_Signature         signature;
  U16                   version_needed;
  ZIP_Flags             flags;
  ZIP_CompressionMethod method;
  U16                   modification_time;
  U16                   modification_date;
  U32                   crc32;
  U32                   compressed_size;
  U32                   uncompressed_size;
  U16                   name_size;
  U16                   extra_size;
} ZIP_LocalFileHeader;

typedef struct ZIP_CentralDirectoryHeader
{
  ZIP_Signature         signature;
  U16                   version_made_by;
  U16                   version_needed;
  ZIP_Flags             flags;
  ZIP_CompressionMethod method;
  U16                   modification_time;
  U16                   modification_date;
  U32                   crc32;
  U32                   compressed_size;
  U32                   uncompressed_size;
  U16                   name_size;
  U16                   extra_size;
  U16                   comment_size;
  U16                   disk;
  U16                   internal_attributes;
  U32                   external_attributes;
  U32                   local_offset;
} ZIP_CentralDirectoryHeader;

typedef struct ZIP_EndOfCentralDirectory
{
  ZIP_Signature signature;
  U16           disk;
  U16           central_disk;
  U16           disk_entry_count;
  U16           entry_count;
  U32           central_size;
  U32           central_offset;
  U16           comment_size;
} ZIP_EndOfCentralDirectory;

typedef struct ZIP_Zip64EndOfCentralDirectory
{
  ZIP_Signature signature;
  U64           record_size; // Excludes signature and record_size itself.
  U16           version_made_by;
  U16           version_needed;
  U32           disk;
  U32           central_disk;
  U64           disk_entry_count;
  U64           entry_count;
  U64           central_size;
  U64           central_offset;
} ZIP_Zip64EndOfCentralDirectory;

typedef struct ZIP_Zip64Locator
{
  ZIP_Signature signature;
  U32           disk;
  U64           record_offset;
  U32           disk_count;
} ZIP_Zip64Locator;

typedef struct ZIP_ExtraFieldHeader
{
  ZIP_ExtraFieldKind kind;
  U16                size;
} ZIP_ExtraFieldHeader;

#pragma pack(pop)

StaticAssert(sizeof(ZIP_LocalFileHeader)            == 30, zip_local_file_header_size);
StaticAssert(sizeof(ZIP_CentralDirectoryHeader)     == 46, zip_central_directory_header_size);
StaticAssert(sizeof(ZIP_EndOfCentralDirectory)      == 22, zip_end_of_central_directory_size);
StaticAssert(sizeof(ZIP_Zip64EndOfCentralDirectory) == 56, zip_zip64_end_of_central_directory_size);
StaticAssert(sizeof(ZIP_Zip64Locator)               == 20, zip_zip64_locator_size);
StaticAssert(sizeof(ZIP_ExtraFieldHeader)           == 4,  zip_extra_field_header_size);

// --- Parsed Data -------------------------------------------------------------

typedef struct ZIP_Entry
{
  String8               name;
  U64                   compressed_size;
  U64                   uncompressed_size;
  U64                   local_offset;
  U64                   data_offset;
  U32                   crc32;
  ZIP_CompressionMethod method;
  ZIP_Flags             flags;
} ZIP_Entry;

typedef struct ZIP_Archive
{
  B32        valid;
  String8    error;
  ZIP_Entry *entries;
  U64        count;
} ZIP_Archive;

typedef struct ZIP_Extract
{
  B32     valid;
  String8 error;
  String8 data;
} ZIP_Extract;

// --- Parsing and Extraction --------------------------------------------------

internal ZIP_Archive zip_archive_from_data(Arena *arena, String8 data);
internal ZIP_Extract zip_extract(Arena *arena, String8 data, ZIP_Entry *entry);

#endif // ZIP_INCLUDE_H
