#if 0
Test(msf_unaligned_parse)
{
  U64 p = 4096;

  U64 sizes[] = {
    1, 2, 13, 56,
    p-1, p, p+1,
    2*p-1, 2*p, 2*p+1,
    3*p-1, 3*p, 3*p+1,
    278544,
  };

  for EachElement(size_idx, sizes) {
    Temp temp = temp_begin(arena);

    MSF_Context *msf = msf_alloc(p, 1);

    U64 mem_size = sizes[size_idx];
    U8 *mem = push_array(temp.arena, U8, mem_size);
    for EachIndex(i, mem_size) {
      mem[i] = (U8)((i * 31 + i/p) % 251);
    }

    MSF_StreamNumber sn = msf_stream_alloc_ex(msf, mem_size);
    AssertAlways(msf_stream_write(msf, sn, mem, mem_size));
    msf_build(msf);

    String8List pages = msf_get_page_data_nodes(temp.arena, msf);
    String8 data = str8_list_join(temp.arena, &pages, 0);
    MSF_RawStreamTable *st = msf_raw_stream_table_from_data(temp.arena, data);
    T_Ok(st);

    U64 offsets[] = {
      0, 1, 13, 31, 56,
      p-1, p, p+1,
      2*p-1, 2*p, 2*p+1,
      mem_size-1, mem_size, mem_size+1
    };

    for EachElement(off_idx, offsets) {
      U64 off       = offsets[off_idx];
      U64 remains   = mem_size - Min(off, mem_size);
      U64 page_left = p - off % p;

      U64 read_sizes[] = {
        0, 1, 2, 13, 56,
        p-1, p, p+1,
        2*p-1, 2*p, 2*p+1,
        page_left-1, page_left, page_left+1,
        remains, remains+1,
        max_U32,
      };

      for EachElement(read_idx, read_sizes) {
        Temp read_temp = temp_begin(temp.arena);

        U64 read_size = read_sizes[read_idx];
        Rng1U64 range = r1u64s(off, read_size);
        String8 got = msf_data_from_stream_number_ex(read_temp.arena, data, st, sn, range, sizeof(void*));
        U64 expected_size = Min(read_size, remains);
        T_Ok(got.size == expected_size);
        if (expected_size != 0) {
          T_Ok(MemoryMatch(got.str, mem+off, expected_size));
        }

        temp_end(read_temp);
      }
    }

    msf_release(msf);
    temp_end(temp);
  }
}
#endif
