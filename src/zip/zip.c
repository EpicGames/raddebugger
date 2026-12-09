// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef SINFL_IMPLEMENTATION
#define SINFL_IMPLEMENTATION
#endif
#include "third_party/sinfl/sinfl.h"

internal String8
zip_read_extra(String8 extra, U64 *uncompressed, U64 *compressed, U64 *offset, U32 *disk)
{
  String8 result      = str8_zero();
  Rng1U64 bounds      = r1u64(0, extra.size + 1);
  B32     need_u      = *uncompressed == max_U32;
  B32     need_c      = *compressed == max_U32;
  B32     need_o      = offset != 0 && *offset == max_U32;
  B32     need_d      = disk != 0 && *disk == max_U16;
  B32     found_zip64 = 0;

  for (U64 cursor = 0; cursor < extra.size;) {
    ZIP_ExtraFieldHeader header;
    result = s("Truncated ZIP extra field");
    TryRead(str8_deserial_read_struct(extra, cursor, &header), cursor, fail);

    if ( ! contains_1u64(bounds, cursor) || ! contains_1u64(r1u64(cursor, bounds.max), cursor + header.size)) {
      result = s("Invalid ZIP extra field size");
      goto fail;
    }

    if (header.kind == ZIP_ExtraFieldKind_Zip64) {
      if (found_zip64) { result = s("Duplicate ZIP64 extra field"); goto fail; }
      found_zip64 = 1;

      // APPNOTE 4.5.3 omits each value whose corresponding header field fits.
      // Unlike the fixed headers, this block must be read sequentially.
      String8 block     = str8(extra.str + cursor, header.size);
      U64     block_cursor = 0;
      result = s("Truncated ZIP64 extra field");
      if (need_u) { TryRead(str8_deserial_read_struct(block, block_cursor, uncompressed), block_cursor, fail); }
      if (need_c) { TryRead(str8_deserial_read_struct(block, block_cursor, compressed),   block_cursor, fail); }
      if (need_o) { TryRead(str8_deserial_read_struct(block, block_cursor, offset),       block_cursor, fail); }
      if (need_d) { TryRead(str8_deserial_read_struct(block, block_cursor, disk),         block_cursor, fail); }
    }

    cursor += header.size;
  }

  if ( ! found_zip64 && (need_u || need_c || need_o || need_d)) { result = s("Missing ZIP64 extra field"); goto fail; }
  result = str8_zero();
  fail:;
  return result;
}

internal ZIP_Archive
zip_archive_from_eocd(Arena *arena, String8 data, U64 eocd, ZIP_EndOfCentralDirectory *header)
{
  ZIP_Archive result         = {0};
  U64         count          = header->entry_count;
  U64         central_size   = header->central_size;
  U64         central_offset = header->central_offset;
  U64         metadata       = eocd;
  B32         need_zip64     = header->disk == max_U16 || header->central_disk == max_U16 || central_size == max_U32 || central_offset == max_U32;

  // without a locator, max_U16 counts can mean exactly 65535 classic entries
  ZIP_Zip64Locator locator = {0};
  if (eocd >= sizeof(locator)) {
    MemoryCopyStruct(&locator, data.str + eocd - sizeof(locator));
  }
  B32 has_locator = locator.signature == ZIP_Signature_Zip64Locator;

  // a classic directory's last filename/comment may look like a locator
  if ( ! need_zip64 &&
      contains_1u64(r1u64(0, eocd + 1), central_offset) &&
      contains_1u64(r1u64(central_offset, eocd + 1), central_offset + central_size) &&
      central_size == eocd - central_offset) {
    has_locator = 0;
  }

  if (need_zip64 || has_locator) {
    if ( ! has_locator) {
      result.error = s("Missing ZIP64 EOCD locator");
      goto fail;
    }

    if (locator.disk != ZIP_Disk_First || locator.disk_count != ZIP_DiskCount_Single) {
      result.error = s("Multi-disk ZIP64 archives are unsupported");
      goto fail;
    }

    U64     record_offset  = locator.record_offset;
    U64     locator_offset = eocd - sizeof(locator);
    U64     record_cursor  = record_offset;
    String8 record_data    = str8_prefix(data, locator_offset);
    ZIP_Zip64EndOfCentralDirectory record;
    result.error = s("Invalid ZIP64 EOCD range");
    TryRead(str8_deserial_read_struct(record_data, record_cursor, &record), record_cursor, fail);

    // the stored length excludes the signature and length fields themselves
    U64 size_prefix = OffsetOf(ZIP_Zip64EndOfCentralDirectory, version_made_by);
    if (record.signature != ZIP_Signature_Zip64EndOfCentralDirectory ||
        record.record_size < sizeof(record) - size_prefix            ||
        record.record_size != locator_offset - record_offset - size_prefix) {
      result.error = s("Invalid ZIP64 EOCD record");
      goto fail;
    }

    if (record.disk != ZIP_Disk_First                 ||
        record.central_disk != ZIP_Disk_First         ||
        record.disk_entry_count != record.entry_count ||
         (header->disk != ZIP_Disk_First && header->disk != max_U16) ||
         (header->central_disk != ZIP_Disk_First && header->central_disk != max_U16)) {
      result.error = s("Multi-disk ZIP archives are unsupported");
      goto fail;
    }

    if ((header->disk_entry_count != max_U16 && header->disk_entry_count != record.entry_count) ||
        (count != max_U16 && count != record.entry_count)                ||
        (central_size != max_U32 && central_size != record.central_size) ||
        (central_offset != max_U32 && central_offset != record.central_offset)) {
      result.error = s("ZIP64 and classic directory metadata differ");
      goto fail;
    }

    count          = record.entry_count;
    central_size   = record.central_size;
    central_offset = record.central_offset;
    metadata       = record_offset;
  } else if (header->disk != ZIP_Disk_First || header->central_disk != ZIP_Disk_First || header->disk_entry_count != count) {
    result.error = s("Multi-disk ZIP archives are unsupported");
    goto fail;
  }

  Rng1U64 bounds = r1u64(0, metadata + 1);
  if ( ! contains_1u64(bounds, central_offset) ||
       ! contains_1u64(r1u64(central_offset, bounds.max), central_offset + central_size) ||
      central_size != metadata - central_offset || count > central_size / sizeof(ZIP_CentralDirectoryHeader)) {
    result.error = s("Invalid ZIP central directory range or count");
    goto fail;
  }

  if (count > max_S64 / sizeof(ZIP_Entry)) {
    result.error = s("ZIP entry count exceeds addressable range");
    goto fail;
  }

  // validate each entry once and retain its payload offset for extraction
  if (count > 0) {
    result.entries = push_array_no_zero(arena, ZIP_Entry, count);
  }

  String8 central_data = str8_prefix(data, metadata);
  String8 local_data   = str8_prefix(data, central_offset);
  Rng1U64 local_bounds = r1u64(0, central_offset + 1);
  U64     cursor       = central_offset;
  for EachIndex(idx, count) {
    ZIP_CentralDirectoryHeader central;
    result.error = s("Truncated ZIP central entry");
    TryRead(str8_deserial_read_struct(central_data, cursor, &central), cursor, fail);
    if (central.signature != ZIP_Signature_CentralDirectoryHeader) {
      result.error = s("Invalid ZIP central entry signature");
      goto fail;
    }

    ZIP_Entry entry = {0};
    entry.flags             = central.flags;
    entry.method            = central.method;
    entry.crc32             = central.crc32;
    entry.compressed_size   = central.compressed_size;
    entry.uncompressed_size = central.uncompressed_size;
    entry.local_offset      = central.local_offset;

    U32 entry_disk = central.disk;

    if ( ! contains_1u64(bounds, cursor) ||
         ! contains_1u64(r1u64(cursor, bounds.max), cursor + central.name_size + central.extra_size + central.comment_size)) {
      result.error = s("Truncated ZIP central entry fields");
      goto fail;
    }

    entry.name   = str8(data.str + cursor, central.name_size);
    result.error = zip_read_extra(str8(data.str + cursor + central.name_size, central.extra_size), &entry.uncompressed_size, &entry.compressed_size, &entry.local_offset, &entry_disk);
    if (result.error.size) {
      goto fail;
    }
    if (entry_disk != ZIP_Disk_First) {
      result.error = s("Multi-disk ZIP entries are unsupported");
      goto fail;
    }

    // validate supported entry features
    ZIP_Flags encryption_flags = ZIP_Flag_Encrypted | ZIP_Flag_StrongEncryption | ZIP_Flag_MaskedLocalHeaders;
    if (entry.flags & encryption_flags) {
      result.error = s("Encrypted ZIP entries are unsupported");
      goto fail;
    }
    if (entry.method != ZIP_CompressionMethod_Stored && entry.method != ZIP_CompressionMethod_Deflate) {
      result.error = s("Unsupported ZIP compression method");
      goto fail;
    }

    ZIP_Flags allowed_flags = ZIP_Flag_DataDescriptor | ZIP_Flag_UTF8;
    if (entry.method == ZIP_CompressionMethod_Deflate) {
      allowed_flags |= ZIP_Flag_DeflateCompressionLevelMask;
    }
    if (entry.flags & ~allowed_flags) {
      result.error = s("Unsupported ZIP entry flags");
      goto fail;
    }
    if (entry.uncompressed_size > max_S64) {
      result.error = s("ZIP output size exceeds addressable range");
      goto fail;
    }
    if (entry.method == ZIP_CompressionMethod_Stored && entry.compressed_size != entry.uncompressed_size) {
      result.error = s("Stored ZIP entry sizes differ");
      goto fail;
    }

    // validate the corresponding local header and locate the compressed data
    U64 local_cursor = entry.local_offset;
    ZIP_LocalFileHeader local;
    result.error = s("Invalid ZIP local header range");
    TryRead(str8_deserial_read_struct(local_data, local_cursor, &local), local_cursor, fail);
    if (local.signature != ZIP_Signature_LocalFileHeader) {
      result.error = s("Invalid ZIP local header signature");
      goto fail;
    }
    if (local.flags != entry.flags || local.method != entry.method) {
      result.error = s("ZIP local and central methods or flags differ");
      goto fail;
    }

    if ( ! contains_1u64(local_bounds, local_cursor) ||
         ! contains_1u64(r1u64(local_cursor, local_bounds.max), local_cursor + local.name_size + local.extra_size)) {
      result.error = s("Truncated ZIP local name or extra fields");
      goto fail;
    }
    if (local.name_size != entry.name.size ||
        ! MemoryMatch(data.str + local_cursor, entry.name.str, local.name_size)) {
      result.error = s("ZIP local and central names differ");
      goto fail;
    }

    U64 local_compressed_size   = local.compressed_size;
    U64 local_uncompressed_size = local.uncompressed_size;
    result.error = zip_read_extra(str8_substr(data, r1u64s(local_cursor + local.name_size, local.extra_size)), &local_uncompressed_size, &local_compressed_size, 0, 0);
    if (result.error.size) {
      goto fail;
    }

    // with a data descriptor, central sizes/CRC are authoritative; the descriptor
    // is not part of the compressed stream or used to discover its boundaries
    if ( ! (entry.flags & ZIP_Flag_DataDescriptor) &&
        (local.crc32 != entry.crc32 || local_compressed_size != entry.compressed_size || local_uncompressed_size != entry.uncompressed_size)) {
      result.error = s("ZIP local and central sizes or CRC differ");
      goto fail;
    }

    local_cursor += local.name_size + local.extra_size;
    if ( ! contains_1u64(local_bounds, local_cursor) ||
         ! contains_1u64(r1u64(local_cursor, local_bounds.max), local_cursor + entry.compressed_size)) {
      result.error = s("ZIP payload overlaps central metadata or is truncated");
      goto fail;
    }

    entry.data_offset = local_cursor;
    result.entries[idx] = entry;
    cursor += central.name_size + central.extra_size + central.comment_size;
  }

  if (cursor != metadata) { result.error = s("ZIP central directory count and size differ"); goto fail; }

  result.valid = 1;
  result.count = count;
  result.error = str8_zero();
  fail:
  return result;
}

internal ZIP_Archive
zip_archive_from_data(Arena *arena, String8 data)
{
  ZIP_Archive result = { .error = s("ZIP end of central directory not found") };

  if (data.size >= sizeof(ZIP_EndOfCentralDirectory)) {
    // the final record may be followed by a comment with a U16 byte length
    U64 first = data.size > sizeof(ZIP_EndOfCentralDirectory) + max_U16
                ? data.size - sizeof(ZIP_EndOfCentralDirectory) - max_U16
                : 0;

    for (U64 cursor = data.size - sizeof(ZIP_EndOfCentralDirectory);; cursor -= 1) {
      ZIP_EndOfCentralDirectory header;
      if (str8_deserial_read_struct(data, cursor, &header) == 0) { InvalidPath; }

      // a signature in the comment is only a candidate, not a reason to stop
      if (header.signature == ZIP_Signature_EndOfCentralDirectory && header.comment_size == data.size - cursor - sizeof(header)) {
        Temp temp = temp_begin(arena);
        result = zip_archive_from_eocd(arena, data, cursor, &header);
        if (result.valid) { return result; }
        temp_end(temp);

        result.entries = 0;
        result.count   = 0;
      }

      if (cursor == first) { break; }
    }
  }

  return result;
}

internal ZIP_Extract
zip_extract(Arena *arena, String8 data, ZIP_Entry *entry)
{
  Temp temp = temp_begin(arena);

  ZIP_Extract result = {0};

  String8  compressed = str8_substr(data, r1u64s(entry->data_offset, entry->compressed_size));
  U64      size       = entry->uncompressed_size;
  U8      *out        = push_array_no_zero(arena, U8, Max(size, 1));

  // decompress entry
  switch (entry->method) {
  case ZIP_CompressionMethod_Stored: {
    MemoryCopy(out, compressed.str, size);
  } break;
  case ZIP_CompressionMethod_Deflate: {
    struct sinfl_state state = {0};
    ptrdiff_t written = sinflate(&state, out, (size_t)size, compressed.str, (size_t)compressed.size);
    if (written != size) {
      result.error = s("Invalid ZIP Deflate stream or inflated size");
      goto fail;
    }
  } break;
  default: {
    result.error = s("unsupported compression method");
  } goto fail;
  }

  // compute & validate CRC32
  U32 crc = update_crc32(0, out, size);
  if (crc != entry->crc32) { result.error = s("ZIP CRC32 mismatch"); goto fail; }

  result.valid = 1;
  result.data  = str8(out, size);
  return result;

  fail:;
  temp_end(temp);
  return result;
}
