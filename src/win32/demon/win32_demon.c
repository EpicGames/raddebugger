// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ rjf: Implicit Layer Dependencies

#include "coff/coff.c"
#include "coff/coff_parse.c"
#include "pe/pe.c"

////////////////////////////////
//~ rjf: Entity Helpers

//- rjf: entity <-> handle

internal DMN_Handle
w32_dmn_handle_from_entity(W32_DMN_Entity *entity)
{
  DMN_Handle handle = {0};
  U64 index = (U64)(entity - w32_dmn_shared->entities_base);
  if(index <= max_U32)
  {
    handle.u32[0] = (U32)index;
    handle.u32[1] = entity->gen;
  }
  return handle;
}

internal W32_DMN_Entity *
w32_dmn_entity_from_handle(DMN_Handle handle)
{
  U32 idx = handle.u32[0];
  U32 gen = handle.u32[1];
  W32_DMN_Entity *entity = w32_dmn_shared->entities_base + idx;
  if(entity->gen != gen)
  {
    entity = &w32_dmn_entity_nil;
  }
  return entity;
}

//- rjf: entity allocation/deallocation

internal W32_DMN_Entity *
w32_dmn_entity_alloc(W32_DMN_Entity *parent, W32_DMN_EntityKind kind, U64 id)
{
  // rjf: allocate
  W32_DMN_Entity *e = w32_dmn_shared->entities_first_free;
  {
    U32 gen = 0;
    if(e != 0)
    {
      SLLStackPop(w32_dmn_shared->entities_first_free);
      gen = e->gen;
    }
    else
    {
      e = push_array_no_zero(w32_dmn_shared->entities_arena, W32_DMN_Entity, 1);
      w32_dmn_shared->entities_count += 1;
    }
    MemoryZeroStruct(e);
    e->gen = gen+1;
  }
  
  // rjf: fill
  {
    e->kind = kind;
    e->id = id;
    e->parent = parent;
    e->next = e->prev = e->first = e->last = &w32_dmn_entity_nil;
    if(parent != &w32_dmn_entity_nil)
    {
      DLLPushBack_NPZ(&w32_dmn_entity_nil, parent->first, parent->last, e, next, prev);
    }
  }
  
  // rjf: insert into id -> entity map
  if(id != 0)
  {
    U64 hash = u64_hash_from_str8(str8_struct(&id));
    U64 slot_idx = hash%w32_dmn_shared->entities_id_hash_slots_count;
    W32_DMN_EntityIDHashSlot *slot = &w32_dmn_shared->entities_id_hash_slots[slot_idx];
    W32_DMN_EntityIDHashNode *node = 0;
    for(W32_DMN_EntityIDHashNode *n = slot->first; n != 0; n = n->next)
    {
      if(n->id == id)
      {
        node = n;
        break;
      }
    }
    if(node == 0)
    {
      node = w32_dmn_shared->entities_id_hash_node_free;
      if(node != 0)
      {
        SLLStackPop(w32_dmn_shared->entities_id_hash_node_free);
      }
      else
      {
        node = push_array(w32_dmn_shared->arena, W32_DMN_EntityIDHashNode, 1);
      }
      DLLPushBack(slot->first, slot->last, node);
    }
    node->id = id;
    node->entity = e;
  }
  
  return e;
}

internal void
w32_dmn_entity_release(W32_DMN_Entity *entity)
{
  // rjf: unhook root
  if(entity->parent != &w32_dmn_entity_nil)
  {
    DLLRemove_NPZ(&w32_dmn_entity_nil, entity->parent->first, entity->parent->last, entity, next, prev);
  }
  
  // rjf: walk every entity in this tree, free each
  if(entity != &w32_dmn_entity_nil)
  {
    Temp scratch = scratch_begin(0, 0);
    typedef struct Task Task;
    struct Task
    {
      Task *next;
      W32_DMN_Entity *e;
    };
    Task start_task = {0, entity};
    Task *first_task = &start_task;
    Task *last_task = &start_task;
    for(Task *t = first_task; t != 0; t = t->next)
    {
      for(W32_DMN_Entity *child = t->e->first; child != &w32_dmn_entity_nil; child = child->next)
      {
        Task *t = push_array(scratch.arena, Task, 1);
        t->e = child;
        SLLQueuePush(first_task, last_task, t);
      }
      
      // rjf: free entity
      SLLStackPush(w32_dmn_shared->entities_first_free, t->e);
      t->e->gen += 1;
      if(t->e->kind == W32_DMN_EntityKind_Module)
      {
        CloseHandle(t->e->handle);
      }
      t->e->kind = W32_DMN_EntityKind_Null;
      
      // rjf: remove from id -> entity map
      if(t->e->id != 0)
      {
        U64 hash = u64_hash_from_str8(str8_struct(&t->e->id));
        U64 slot_idx = hash%w32_dmn_shared->entities_id_hash_slots_count;
        W32_DMN_EntityIDHashSlot *slot = &w32_dmn_shared->entities_id_hash_slots[slot_idx];
        W32_DMN_EntityIDHashNode *node = 0;
        for(W32_DMN_EntityIDHashNode *n = slot->first; n != 0; n = n->next)
        {
          if(n->id == t->e->id && n->entity == t->e)
          {
            DLLRemove(slot->first, slot->last, n);
            SLLStackPush(w32_dmn_shared->entities_id_hash_node_free, n);
            break;
          }
        }
      }
    }
    scratch_end(scratch);
  }
}

//- rjf: kind*id -> entity

internal W32_DMN_Entity *
w32_dmn_entity_from_kind_id(W32_DMN_EntityKind kind, U64 id)
{
  W32_DMN_Entity *result = &w32_dmn_entity_nil;
  U64 hash = u64_hash_from_str8(str8_struct(&id));
  U64 slot_idx = hash%w32_dmn_shared->entities_id_hash_slots_count;
  W32_DMN_EntityIDHashSlot *slot = &w32_dmn_shared->entities_id_hash_slots[slot_idx];
  W32_DMN_EntityIDHashNode *node = 0;
  for(W32_DMN_EntityIDHashNode *n = slot->first; n != 0; n = n->next)
  {
    if(n->entity->kind == kind && n->id == id)
    {
      node = n;
      break;
    }
  }
  if(node != 0)
  {
    result = node->entity;
  }
  return result;
}

////////////////////////////////
//~ rjf: Module Info Extraction

internal String8
w32_dmn_full_path_from_module(Arena *arena, W32_DMN_Entity *module)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  //- rjf: extract path from module
  String16 path16 = {0};
  String8 path8 = {0};
  {
    // rjf: handle -> full path
    if(module->handle != 0)
    {
      DWORD cap16 = GetFinalPathNameByHandleW(module->handle, 0, 0, VOLUME_NAME_DOS);
      U16 *buffer16 = push_array_no_zero(scratch.arena, U16, cap16);
      DWORD size16 = GetFinalPathNameByHandleW(module->handle, (WCHAR*)buffer16, cap16, VOLUME_NAME_DOS);
      path16 = str16(buffer16, size16);
    }
    
    // rjf: fallback (main module only): process -> full path
    if(path16.size == 0 && module->module.is_main)
    {
      W32_DMN_Entity *process = module->parent;
      DWORD size = KB(4);
      U16 *buf = push_array_no_zero(scratch.arena, U16, size);
      if(QueryFullProcessImageNameW(process->handle, 0, (WCHAR*)buf, &size))
      {
        path16 = str16(buf, size);
      }
    }
    
    // rjf: fallback (any module - no guarantee): address_of_name -> full path
    if(path16.size == 0 && module->module.address_of_name_pointer != 0)
    {
      W32_DMN_Entity *process = module->parent;
      U64 ptr_size = bit_size_from_arch(process->arch)/8;
      U64 name_pointer = 0;
      if(w32_dmn_process_read(process->handle, r1u64(module->module.address_of_name_pointer, module->module.address_of_name_pointer+ptr_size), &name_pointer))
      {
        if(name_pointer != 0)
        {
          if(module->module.name_is_unicode)
          {
            path16 = w32_dmn_read_memory_str16(scratch.arena, process->handle, name_pointer);
          }
          else
          {
            path8 = w32_dmn_read_memory_str(scratch.arena, process->handle, name_pointer);
          }
        }
      }
    }
  }
  
  // rjf: produce finalized result
  String8 result = {0};
  {
    if(path16.size > 0)
    {
      // rjf: skip the extended path thing if necessary
      if(path16.size >= 4 &&
         path16.str[0] == L'\\' &&
         path16.str[1] == L'\\' &&
         path16.str[2] == L'?' &&
         path16.str[3] == L'\\')
      {
        path16.size -= 4;
        path16.str += 4;
      }
      
      // rjf: convert to UTF-8
      result = str8_from_16(arena, path16);
    }
    else
    {
      // rjf: skip the extended path thing if necessary
      if (path8.size >= 4 &&
          path8.str[0] == L'\\' &&
          path8.str[1] == L'\\' &&
          path8.str[2] == L'?' &&
          path8.str[3] == L'\\')
      {
        path8.size -= 4;
        path8.str += 4;
      }
      
      // rjf: copy to output arena
      result = push_str8_copy(arena, path8);
    }
  }
  
  scratch_end(scratch);
  return result;
}

////////////////////////////////
//~ rjf: Win32-Level Process/Thread Reads/Writes

//- rjf: processes

internal U64
w32_dmn_process_read(HANDLE process, Rng1U64 range, void *dst)
{
  U64 bytes_read = 0;
  U8 *ptr = (U8*)dst;
  U8 *opl = ptr + dim_1u64(range);
  U64 cursor = range.min;
  for(;ptr < opl;)
  {
    SIZE_T to_read = (SIZE_T)(opl - ptr);
    SIZE_T actual_read = 0;
    if(!ReadProcessMemory(process, (LPCVOID)cursor, ptr, to_read, &actual_read))
    {
      DWORD error = GetLastError();
      log_infof("'Win32 ReadProcessMemory failure': { [0x%I64x, 0x%I64x), code: %i }\n", range.min, range.max, error);
      // NOTE(rjf): I have discovered that `actual_read` is *NOT* guaranteed to have
      // a usable value if `ReadProcessMemory` fails!
      // bytes_read += actual_read;
      (void)error;
      break;
    }
    ptr += actual_read;
    cursor += actual_read;
    bytes_read += actual_read;
  }
  return bytes_read;
}

internal B32
w32_dmn_process_write(HANDLE process, Rng1U64 range, void *src)
{
  B32 result = 1;
  U8 *ptr = (U8*)src;
  U8 *opl = ptr + dim_1u64(range);
  U64 cursor = range.min;
  for(;ptr < opl;)
  {
    SIZE_T to_write = (SIZE_T)(opl - ptr);
    SIZE_T actual_write = 0;
    if(!WriteProcessMemory(process, (LPVOID)cursor, ptr, to_write, &actual_write))
    {
      result = 0;
      break;
    }
    ptr += actual_write;
    cursor += actual_write;
  }
  return result;
}

internal String8
w32_dmn_str8_cstring_from_process_vaddr(Arena *arena, HANDLE process, U64 vaddr)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8List pieces = {0};
  U64 chunk_cap = 256;
  U64 chunk_size = chunk_cap;
  U64 vaddr_opl = vaddr + 16384;
  U8 *chunk_buffer = push_array(scratch.arena, U8, chunk_cap);
  for(U64 read_vaddr = vaddr; read_vaddr < vaddr_opl;)
  {
    // rjf: zero / read next chunk - shrink chunk size if needed
    MemoryZero(chunk_buffer, chunk_size);
    U64 bytes_read = 0;
    for(;bytes_read == 0 && chunk_size != 0;)
    {
      bytes_read = w32_dmn_process_read(process, r1u64(vaddr, vaddr+chunk_size), chunk_buffer);
      if(bytes_read == 0)
      {
        chunk_size /= 2;
      }
    }
    
    // rjf: advance
    vaddr += bytes_read;
    
    // rjf: look for null terminator
    B32 found_null_terminator = 0;
    U64 read_chunk_size = bytes_read;
    for(U64 idx = 0; idx < bytes_read; idx += 1)
    {
      if(chunk_buffer[idx] == 0)
      {
        read_chunk_size = idx;
        found_null_terminator = 1;
        break;
      }
    }
    
    // rjf: nonzero chunk size -> push to piece list
    if(read_chunk_size != 0)
    {
      str8_list_push(scratch.arena, &pieces, str8_copy(scratch.arena, str8(chunk_buffer, read_chunk_size)));
    }
    
    // rjf: if this chunk contained a null terminator, or if we didn't read anything -> we're done
    if(found_null_terminator || bytes_read == 0)
    {
      break;
    }
  }
  String8 result = str8_list_join(arena, &pieces, 0);
  scratch_end(scratch);
  return result;
}

internal String8
w32_dmn_read_memory_str(Arena *arena, HANDLE process_handle, U64 address)
{
  // TODO(rjf): @rewrite
  //
  // OLD: this could be done better with a demon_w32_read_memory
  // that returns a read amount instead of a success/fail.
  //
  // (w32_dmn_process_read now does this, so we can switch to it)
  
  // scan piece by piece
  Temp scratch = scratch_begin(&arena, 1);
  String8List list = {0};
  
  U64 max_cap = 256;
  U64 cap = max_cap;
  U64 read_p = address;
  for (;;){
    U8 *block = push_array(scratch.arena, U8, cap);
    for (;cap > 0;){
      if (w32_dmn_process_read(process_handle, r1u64(read_p, read_p+cap), block)){
        break;
      }
      cap /= 2;
    }
    read_p += cap;
    
    U64 block_opl = 0;
    for (;block_opl < cap; block_opl += 1){
      if (block[block_opl] == 0){
        break;
      }
    }
    
    if (block_opl > 0){
      str8_list_push(scratch.arena, &list, str8(block, block_opl));
    }
    
    if (block_opl < cap || cap == 0){
      break;
    }
  }
  
  // assemble results
  String8 result = str8_list_join(arena, &list, 0);
  scratch_end(scratch);
  return(result);
}

internal String16
w32_dmn_read_memory_str16(Arena *arena, HANDLE process_handle, U64 address)
{
  // TODO(rjf): @rewrite
  //
  // OLD: this could be done better with a demon_w32_read_memory
  // that returns a read amount instead of a success/fail.
  //
  // (w32_dmn_process_read now does this, so we can switch to it)
  
  // scan piece by piece
  Temp scratch = scratch_begin(&arena, 1);
  String8List list = {0};
  
  U64 max_cap = 256;
  U64 cap = max_cap;
  U64 read_p = address;
  for (;;){
    U8 *block = push_array(scratch.arena, U8, cap);
    for (;cap > 1;){
      if (w32_dmn_process_read(process_handle, r1u64(read_p, read_p+cap), block)){
        break;
      }
      cap /= 2;
    }
    read_p += cap;
    
    U16 *block16 = (U16*)block;
    (void)block16;
    U64 block_opl = 0;
    for (;block_opl < cap; block_opl += 2){
      if (*(U16*)(block + block_opl) == 0){
        break;
      }
    }
    
    if (block_opl > 0){
      str8_list_push(scratch.arena, &list, str8(block, block_opl));
    }
    
    if (block_opl < cap || cap == 0){
      break;
    }
  }
  
  // assemble results
  String8 joined = str8_list_join(arena, &list, 0);
  String16 result = {(U16*)joined.str, joined.size/2};
  scratch_end(scratch);
  return(result);
}

//- rjf: modules

internal DMN_ModuleInfo *
w32_dmn_module_info_from_process_module(Arena *arena, HANDLE process, HANDLE module, U64 base_vaddr, U64 module_name_vaddr, B32 module_name_is_unicode, B32 is_main_module, U64 dbg_path_vaddr)
{
  DMN_ModuleInfo *info = push_array(arena, DMN_ModuleInfo, 1);
  Temp scratch = scratch_begin(&arena, 1);
  {
    B32 is_good = 1;
    
    //- rjf: read DOS header
    PE_DosHeader dos_header = {0};
    if(is_good)
    {
      w32_dmn_process_read_struct(process, base_vaddr, &dos_header);
      is_good = (dos_header.magic == PE_DOS_MAGIC);
    }
    
    //- rjf: read PE magic
    U32 pe_magic = 0;
    if(is_good)
    {
      w32_dmn_process_read_struct(process, base_vaddr + dos_header.coff_file_offset, &pe_magic);
      is_good = (pe_magic == PE_MAGIC);
    }
    
    //- rjf: read COFF header
    U64 file_header_off = dos_header.coff_file_offset + sizeof(pe_magic);
    COFF_FileHeader file_header = {0};
    if(is_good)
    {
      w32_dmn_process_read_struct(process, base_vaddr + file_header_off, &file_header);
    }
    
    //- rjf: get architecture
    Arch arch = arch_from_coff_machine(file_header.machine);
    
    //- rjf: get module path
    String8 module_path = {0};
    {
      String8 module_path8 = {0};
      String16 module_path16 = {0};
      
      // rjf: try to get module path from handle
      if(module_path16.size == 0 && module != 0)
      {
        DWORD cap16 = GetFinalPathNameByHandleW(module, 0, 0, VOLUME_NAME_DOS);
        U16 *buffer16 = push_array_no_zero(scratch.arena, U16, cap16);
        DWORD size16 = GetFinalPathNameByHandleW(module, (WCHAR*)buffer16, cap16, VOLUME_NAME_DOS);
        module_path16 = str16(buffer16, size16);
      }
      
      // rjf: fallback (main module only): process -> full path
      if(module_path16.size == 0 && is_main_module)
      {
        DWORD size = 4096;
        U16 *buf = push_array_no_zero(scratch.arena, U16, size);
        if(QueryFullProcessImageNameW(process, 0, (WCHAR*)buf, &size))
        {
          module_path16 = str16(buf, size);
        }
      }
      
      // rjf: fallback (any module - no guarantee): address_of_name -> full path
      if(module_path16.size == 0 && module_name_vaddr != 0)
      {
        U64 ptr_size = bit_size_from_arch(arch)/8;
        U64 name_pointer = 0;
        if(w32_dmn_process_read(process, r1u64(module_name_vaddr, module_name_vaddr+ptr_size), &name_pointer))
        {
          if(name_pointer != 0)
          {
            if(module_name_is_unicode)
            {
              module_path16 = w32_dmn_read_memory_str16(scratch.arena, process, name_pointer);
            }
            else
            {
              module_path8 = w32_dmn_read_memory_str(scratch.arena, process, name_pointer);
            }
          }
        }
      }
      
      // rjf: skip the extended path thing if necessary
      {
        if(module_path16.size >= 4 &&
           module_path16.str[0] == L'\\' &&
           module_path16.str[1] == L'\\' &&
           module_path16.str[2] == L'?' &&
           module_path16.str[3] == L'\\')
        {
          module_path16.size -= 4;
          module_path16.str += 4;
        }
        else if(module_path8.size >= 4 &&
                module_path8.str[0] == L'\\' &&
                module_path8.str[1] == L'\\' &&
                module_path8.str[2] == L'?' &&
                module_path8.str[3] == L'\\')
        {
          module_path8.size -= 4;
          module_path8.str += 4;
        }
      }
      
      // rjf: 16 -> 8
      if(module_path16.size != 0)
      {
        module_path = str8_from_16(arena, module_path16);
      }
      else if(module_path8.size != 0)
      {
        module_path = str8_copy(arena, module_path8);
      }
    }
    
    //- rjf: unpack range of optional extension header
    U32 opt_ext_size = file_header.optional_header_size;
    Rng1U64 opt_ext_off_range = r1u64(file_header_off + sizeof(COFF_FileHeader),
                                      file_header_off + sizeof(COFF_FileHeader) + opt_ext_size);
    
    //- rjf: read optional header
    U64 image_vsize = 0;
    U64 entry_point_voff = 0;
    U64 tls_index = 0;
    String8 debug_info_path = {0};
    Guid debug_info_guid = {0};
    U64 debug_info_timestamp = 0;
    U64 debug_info_age = 0;
    Rng1U64 pe_intel_pdatas_vaddr_range = {0};
    Rng1U64 raddbg_info_voff_range = {0};
    U64 raddbg_is_attached_marker_voff = 0;
    if(opt_ext_size > 0)
    {
      // rjf: read magic number
      U16 opt_ext_magic = 0;
      w32_dmn_process_read_struct(process, base_vaddr + opt_ext_off_range.min, &opt_ext_magic);
      
      // rjf: read info
      U32 reported_data_dir_offset = 0;
      U32 reported_data_dir_count = 0;
      switch(opt_ext_magic)
      {
        case PE_PE32_MAGIC:
        {
          PE_OptionalHeader32 pe_optional = {0};
          w32_dmn_process_read_struct(process, base_vaddr + opt_ext_off_range.min, &pe_optional);
          image_vsize = pe_optional.sizeof_image;
          entry_point_voff = pe_optional.entry_point_va;
          reported_data_dir_offset = sizeof(pe_optional);
          reported_data_dir_count = pe_optional.data_dir_count;
        }break;
        case PE_PE32PLUS_MAGIC:
        {
          PE_OptionalHeader32Plus pe_optional = {0};
          w32_dmn_process_read_struct(process, base_vaddr + opt_ext_off_range.min, &pe_optional);
          image_vsize = pe_optional.sizeof_image;
          entry_point_voff = pe_optional.entry_point_va;
          reported_data_dir_offset = sizeof(pe_optional);
          reported_data_dir_count = pe_optional.data_dir_count;
        }break;
      }
      
      // rjf: find number of data directories
      U32 data_dir_max = (opt_ext_size - reported_data_dir_offset) / sizeof(PE_DataDirectory);
      U32 data_dir_count = ClampTop(reported_data_dir_count, data_dir_max);
      
      // rjf: extract sections
      U64 sec_array_off = opt_ext_off_range.max;
      U64 sec_count = file_header.section_count;
      COFF_SectionHeader *sec = push_array(scratch.arena, COFF_SectionHeader, sec_count);
      w32_dmn_process_read(process, r1u64(base_vaddr + sec_array_off, base_vaddr + sec_array_off + sec_count*sizeof(COFF_SectionHeader)), sec);
      
      // rjf: grab pdatas range from exceptions section
      if(data_dir_count > PE_DataDirectoryIndex_EXCEPTIONS)
      {
        PE_DataDirectory dir = {0};
        w32_dmn_process_read_struct(process, base_vaddr + opt_ext_off_range.min + reported_data_dir_offset + sizeof(PE_DataDirectory)*PE_DataDirectoryIndex_EXCEPTIONS, &dir);
        Rng1U64 pdatas_voff_range = r1u64((U64)dir.virt_off, (U64)dir.virt_off + (U64)dir.virt_size);
        pe_intel_pdatas_vaddr_range = r1u64(pdatas_voff_range.min + base_vaddr, pdatas_voff_range.max + base_vaddr);
      }
      
      // rjf: grab tls info
      if(data_dir_count > PE_DataDirectoryIndex_TLS)
      {
        PE_DataDirectory tls_dir = {0};
        w32_dmn_process_read_struct(process, base_vaddr + opt_ext_off_range.min + reported_data_dir_offset + sizeof(PE_DataDirectory)*PE_DataDirectoryIndex_TLS, &tls_dir);
        if(tls_dir.virt_size == sizeof(PE_TLSHeader64))
        {
          PE_TLSHeader64 tls_header = {0};
          w32_dmn_process_read_struct(process, base_vaddr + tls_dir.virt_off, &tls_header);
          U64 tls_index64 = 0;
          w32_dmn_process_read_struct(process, tls_header.index_address, &tls_index64);
          tls_index = tls_index64;
        }
        else if(tls_dir.virt_size == sizeof(PE_TLSHeader32))
        {
          PE_TLSHeader32 tls_header = {0};
          w32_dmn_process_read_struct(process, base_vaddr + tls_dir.virt_off, &tls_header);
          U32 tls_index32 = 0;
          w32_dmn_process_read_struct(process, tls_header.index_address, &tls_index32);
          tls_index = (U64)tls_index32;
        }
      }
      
      // rjf: grab data about DWARF debug info, hinted at via symbol array in header
      {
        U64 symbol_array_off = file_header.symbol_table_foff;
        U64 symbol_count = file_header.symbol_count;
        if(symbol_array_off != 0)
        {
          debug_info_path = module_path;
        }
      }
      
      // rjf: grab data about PDB/RDI debug info, expressed via debug data directory
      if(debug_info_path.size == 0 && data_dir_count > PE_DataDirectoryIndex_DEBUG)
      {
        // rjf: read data dir
        PE_DataDirectory dir = {0};
        w32_dmn_process_read_struct(process, base_vaddr + opt_ext_off_range.min + reported_data_dir_offset + sizeof(PE_DataDirectory)*PE_DataDirectoryIndex_DEBUG, &dir);
        
        U64 dbg_dir_count = dir.virt_size / sizeof(PE_DebugDirectory);
        for(U64 dbg_dir_idx = 0; dbg_dir_idx < dbg_dir_count; dbg_dir_idx += 1)
        {
          // rjf: read debug directory
          U64 dir_addr = base_vaddr + dir.virt_off + dbg_dir_idx * sizeof(PE_DebugDirectory);
          PE_DebugDirectory dbg_data = {0};
          w32_dmn_process_read_struct(process, dir_addr, &dbg_data);
          
          // rjf: extract external file info from codeview header
          if(dbg_data.type == PE_DebugDirectoryType_CODEVIEW)
          {
            U32 cv_magic = 0;
            w32_dmn_process_read_struct(process, base_vaddr + dbg_data.voff, &cv_magic);
            switch(cv_magic)
            {
              default:break;
              case PE_CODEVIEW_PDB20_MAGIC:
              {
                PE_CvHeaderPDB20 cv = {0};
                U64 read_size = w32_dmn_process_read_struct(process, base_vaddr+dbg_data.voff, &cv);
                if(read_size == sizeof(cv))
                {
                  U64 pdb_dbg_path_vaddr = base_vaddr + dbg_data.voff + sizeof(cv);
                  debug_info_timestamp = cv.time_stamp;
                  debug_info_age       = cv.age;
                  debug_info_path      = w32_dmn_str8_cstring_from_process_vaddr(arena, process, pdb_dbg_path_vaddr);
                }
              }break;
              case PE_CODEVIEW_PDB70_MAGIC:
              {
                PE_CvHeaderPDB70 cv = {0};
                U64 read_size = w32_dmn_process_read_struct(process, base_vaddr + dbg_data.voff, &cv);
                if(read_size == sizeof(cv))
                {
                  U64 pdb_dbg_path_vaddr = base_vaddr + dbg_data.voff + sizeof(cv);
                  debug_info_guid      = cv.guid;
                  debug_info_age       = cv.age;
                  debug_info_path      = w32_dmn_str8_cstring_from_process_vaddr(arena, process, pdb_dbg_path_vaddr);
                }
              }break;
              case PE_CODEVIEW_RDI_MAGIC:
              {
                PE_CvHeaderRDI cv = {0};
                U64 read_size = w32_dmn_process_read_struct(process, base_vaddr + dbg_data.voff, &cv);
                if(read_size == sizeof(cv))
                {
                  U64 rdi_dbg_path_vaddr = base_vaddr + dbg_data.voff + sizeof(cv);
                  debug_info_guid = cv.guid;
                  debug_info_path = w32_dmn_str8_cstring_from_process_vaddr(arena, process, rdi_dbg_path_vaddr);
                }
              }break;
            }
          }
        }
      }
      
      // rjf: find ranges of special raddbg data
      {
        for EachIndex(idx, sec_count)
        {
          String8 section_name = str8_cstring((char *)sec[idx].name);
          if(str8_match(section_name, str8_lit(".raddbg"), 0))
          {
            raddbg_info_voff_range.min = sec[idx].voff;
            raddbg_info_voff_range.max = sec[idx].voff + sec[idx].vsize;
          }
          else if(str8_match(section_name, str8_lit(".rdbgia"), 0))
          {
            raddbg_is_attached_marker_voff = sec[idx].voff;
          }
        }
      }
    }
    
    //- rjf: nonzero debug path address -> try to read new path from it
    if(dbg_path_vaddr != 0)
    {
      String8 debug_path_override_maybe = w32_dmn_str8_cstring_from_process_vaddr(arena, process, dbg_path_vaddr);
      if(debug_path_override_maybe.size != 0)
      {
        debug_info_path = debug_path_override_maybe;
      }
    }
    
    //- rjf: fill info
    info->arch                           = arch;
    info->vsize                          = image_vsize;
    info->entry_point_voff               = entry_point_voff;
    info->module_path                    = module_path;
    info->debug_info_path                = debug_info_path;
    info->debug_info_guid                = debug_info_guid;
    info->debug_info_timestamp           = debug_info_timestamp;
    info->debug_info_age                 = debug_info_age;
    info->tls_index                      = tls_index;
    info->pe_intel_pdatas_vaddr_range    = pe_intel_pdatas_vaddr_range;
    info->raddbg_info_voff_range         = raddbg_info_voff_range;
    info->raddbg_is_attached_marker_voff = raddbg_is_attached_marker_voff;
  }
  scratch_end(scratch);
  return info;
}

//- rjf: threads

internal B32
w32_dmn_thread_read_reg_block(Arch arch, HANDLE thread, void *reg_block)
{
  B32 result = 0;
  ProfBeginFunction();
  switch(arch)
  {
    ////////////////////////////
    //- rjf: unimplemented win32/arch combos
    //
    case Arch_Null:
    case Arch_COUNT:
    {}break;
    case Arch_arm64:
    case Arch_arm32:
    case Arch_x86:
    {NotImplemented;}break;
    
    ////////////////////////////
    //- rjf: x64
    //
    case Arch_x64:
    {
      Temp scratch = scratch_begin(0, 0);
      X64_RegBlock *dst = (X64_RegBlock *)reg_block;
      
      //- rjf: unpack info about available features
      U32 feature_mask = GetEnabledXStateFeatures();
      B32 xstate_enabled = (feature_mask & (XSTATE_MASK_AVX | XSTATE_MASK_AVX512 | XSTATE_MASK_CET_U)) != 0;
      
      //- rjf: set up context
      CONTEXT *ctx = 0;
      U32 ctx_flags = W32_DMN_CTX_X64_ALL | (xstate_enabled ? W32_DMN_CTX_INTEL_XSTATE : 0);
      DWORD size = 0;
      InitializeContext(0, ctx_flags, 0, &size);
      if(GetLastError() == ERROR_INSUFFICIENT_BUFFER)
      {
        void *ctx_memory = push_array(scratch.arena, U8, size);
        if(!InitializeContext(ctx_memory, ctx_flags, &ctx, &size))
        {
          ctx = 0;
        }
      }
      
      //- rjf: unpack features available on this context
      if(xstate_enabled)
      {
        SetXStateFeaturesMask(ctx, XSTATE_MASK_AVX | XSTATE_MASK_AVX512 | XSTATE_MASK_CET_U);
      }
      
      //- rjf: get thread context
      if(!GetThreadContext(thread, ctx))
      {
        ctx = 0;
      }
      
      //- rjf: bad context -> abort
      if(ctx == 0)
      {
        break;
      }
      result = 1;
      
      DWORD64 xstate_mask = 0;
      GetXStateFeaturesMask(ctx, &xstate_mask);
      
      //- rjf: convert context -> X64_RegBlock
      XSAVE_FORMAT *xsave = &ctx->FltSave;
      dst->rax = ctx->Rax;
      dst->rcx = ctx->Rcx;
      dst->rdx = ctx->Rdx;
      dst->rbx = ctx->Rbx;
      dst->rsp = ctx->Rsp;
      dst->rbp = ctx->Rbp;
      dst->rsi = ctx->Rsi;
      dst->rdi = ctx->Rdi;
      dst->r8  = ctx->R8;
      dst->r9  = ctx->R9;
      dst->r10 = ctx->R10;
      dst->r11 = ctx->R11;
      dst->r12 = ctx->R12;
      dst->r13 = ctx->R13;
      dst->r14 = ctx->R14;
      dst->r15 = ctx->R15;
      dst->rip = ctx->Rip;
      dst->cs  = ctx->SegCs;
      dst->ds  = ctx->SegDs;
      dst->es  = ctx->SegEs;
      dst->fs  = ctx->SegFs;
      dst->gs  = ctx->SegGs;
      dst->ss  = ctx->SegSs;
      dst->dr0 = ctx->Dr0;
      dst->dr1 = ctx->Dr1;
      dst->dr2 = ctx->Dr2;
      dst->dr3 = ctx->Dr3;
      dst->dr6 = ctx->Dr6;
      dst->dr7 = ctx->Dr7;
      // NOTE(rjf): this bit is "supposed to always be 1", according to old info.
      // may need to be investigated.
      dst->rflags = ctx->EFlags | 0x2;
      dst->fcw = xsave->ControlWord;
      dst->fsw = xsave->StatusWord;
      dst->ftw     = xsave->TagWord;
      dst->fop = xsave->ErrorOpcode;
      MemoryCopy(&dst->fip, &xsave->ErrorOffset, sizeof(U64));
      MemoryCopy(&dst->fdp, &xsave->DataOffset, sizeof(U64));
      dst->mxcsr = xsave->MxCsr;
      dst->mxcsr_mask = xsave->MxCsr_Mask;
      {
        M128A *float_s = xsave->FloatRegisters;
        U80 *float_d = &dst->st0;
        for(U32 n = 0; n < 8; n += 1, float_s += 1, float_d += 1)
        {
          MemoryCopy(float_d, float_s, sizeof(*float_d));
        }
      }
      
      // SSE registers are always available in x64
      {
        M128A *xmm_s = xsave->XmmRegisters;
        U512 *zmm_d = &dst->zmm0;
        for(U32 n = 0; n < 16; n += 1, xmm_s += 1, zmm_d += 1)
        {
          MemoryCopy(zmm_d, xmm_s, sizeof(*xmm_s));
        }
      }
      
      // AVX
      if(xstate_mask & XSTATE_MASK_AVX)
      {
        DWORD avx_length = 0;
        U8 *avx_s = (U8*)LocateXStateFeature(ctx, XSTATE_AVX, &avx_length);
        if(avx_length == 16 * sizeof(U128))
        {
          U512 *zmm_d = &dst->zmm0;
          for(U32 n = 0; n < 16; n += 1, avx_s += sizeof(U128), zmm_d += 1)
          {
            MemoryCopy(&zmm_d->u8[16], avx_s, sizeof(U128));
          }
        }
      }
      else
      {
        U512 *zmm_d = &dst->zmm0;
        for(U32 n = 0; n < 16; n += 1, zmm_d += 1)
        {
          MemoryZero(&zmm_d->u8[16], sizeof(U128));
        }
      }
      
      // AVX-512
      if(xstate_mask & XSTATE_MASK_AVX512)
      {
        // rjf: kmask
        DWORD kmask_length = 0;
        U64 *kmask_s = (U64*)LocateXStateFeature(ctx, XSTATE_AVX512_KMASK, &kmask_length);
        if(kmask_length == 8 * sizeof(U64))
        {
          U64 *kmask_d = &dst->k0;
          for(U32 n = 0; n < 8; n += 1, kmask_s += 1, kmask_d += 1)
          {
            MemoryCopy(kmask_d, kmask_s, sizeof(*kmask_s));
          }
        }
        
        // rjf: zmmh
        DWORD avx512h_length = 0;
        U8 *avx512h_s = (U8*)LocateXStateFeature(ctx, XSTATE_AVX512_ZMM_H, &avx512h_length);
        if(avx512h_length == 16 * sizeof(U256))
        {
          U512 *zmmh_d = &dst->zmm0;
          for(U32 n = 0; n < 16; n += 1, avx512h_s += sizeof(U256), zmmh_d += 1)
          {
            MemoryCopy(&zmmh_d->u8[32], avx512h_s, sizeof(U256));
          }
        }
        
        // rjf: zmm
        DWORD avx512_length = 0;
        U8 *avx512_s = (U8 *)LocateXStateFeature(ctx, XSTATE_AVX512_ZMM, &avx512_length);
        if(avx512_length == 16 * sizeof(U512))
        {
          U512 *zmm_d = &dst->zmm16;
          for(U32 n = 0; n < 16; n += 1, avx512_s += sizeof(U512), zmm_d += 1)
          {
            MemoryCopy(zmm_d, avx512_s, sizeof(U512));
          }
        }
      }
      else
      {
        U64 *kmask_d = &dst->k0;
        for(U32 n = 0; n < 8; n += 1, kmask_d += 1)
        {
          MemoryZero(kmask_d, sizeof(*kmask_d));
        }
        U512 *zmmh_d = &dst->zmm0;
        for(U32 n = 0; n < 16; n += 1, zmmh_d += 1)
        {
          MemoryZero(&zmmh_d->u8[32], sizeof(U256));
        }
        U512 *zmm_d = &dst->zmm16;
        for(U32 n = 0; n < 16; n += 1, zmm_d += 1)
        {
          MemoryZero(zmm_d, sizeof(*zmm_d));
        }
      }
      
      // CET / Shadow Stack
      if(xstate_mask & XSTATE_MASK_CET_U)
      {
        DWORD cet_length = 0;
        XSAVE_CET_U_FORMAT *cet = LocateXStateFeature(ctx, XSTATE_CET_U, &cet_length);
        if (cet_length == sizeof(*cet))
        {
          dst->cetmsr = cet->Ia32CetUMsr;
          dst->cetssp = cet->Ia32Pl3SspMsr;
        }
      }
      
      scratch_end(scratch);
    }break;
  }
  ProfEnd();
  return result;
}

internal B32
w32_dmn_thread_write_reg_block(Arch arch, HANDLE thread, void *reg_block)
{
  B32 result = 0;
  ProfBeginFunction();
  switch(arch)
  {
    ////////////////////////////
    //- rjf: unimplemented win32/arch combos
    //
    case Arch_Null:
    case Arch_COUNT:
    {}break;
    case Arch_arm64:
    case Arch_arm32:
    case Arch_x86:
    {NotImplemented;}break;
    
    ////////////////////////////
    //- rjf: x64
    //
    case Arch_x64:
    {
      Temp scratch = scratch_begin(0, 0);
      X64_RegBlock *src = (X64_RegBlock *)reg_block;
      
      //- rjf: unpack info about available features
      U32 feature_mask = GetEnabledXStateFeatures();
      B32 xstate_enabled = (feature_mask & (XSTATE_MASK_AVX | XSTATE_MASK_AVX512)) != 0;
      
      //- rjf: set up context
      CONTEXT *ctx = 0;
      U32 ctx_flags = W32_DMN_CTX_X64_ALL | (xstate_enabled ? W32_DMN_CTX_INTEL_XSTATE : 0);
      DWORD size = 0;
      InitializeContext(0, ctx_flags, 0, &size);
      if(GetLastError() == ERROR_INSUFFICIENT_BUFFER)
      {
        void *ctx_memory = push_array(scratch.arena, U8, size);
        if(!InitializeContext(ctx_memory, ctx_flags, &ctx, &size))
        {
          ctx = 0;
        }
      }
      
      //- rjf: unpack features available on this context
      if (xstate_enabled)
      {
        SetXStateFeaturesMask(ctx, XSTATE_MASK_AVX | XSTATE_MASK_AVX512);
      }
      
      //- rjf: bad context -> abort
      if(ctx == 0)
      {
        break;
      }
      
      //- rjf: convert X64_RegBlock -> CONTEXT
      XSAVE_FORMAT *fxsave = &ctx->FltSave;
      ctx->ContextFlags = ctx_flags;
      ctx->MxCsr = src->mxcsr & src->mxcsr_mask;
      ctx->Rax = src->rax;
      ctx->Rcx = src->rcx;
      ctx->Rdx = src->rdx;
      ctx->Rbx = src->rbx;
      ctx->Rsp = src->rsp;
      ctx->Rbp = src->rbp;
      ctx->Rsi = src->rsi;
      ctx->Rdi = src->rdi;
      ctx->R8  = src->r8;
      ctx->R9  = src->r9;
      ctx->R10 = src->r10;
      ctx->R11 = src->r11;
      ctx->R12 = src->r12;
      ctx->R13 = src->r13;
      ctx->R14 = src->r14;
      ctx->R15 = src->r15;
      ctx->Rip = src->rip;
      ctx->SegCs = src->cs;
      ctx->SegDs = src->ds;
      ctx->SegEs = src->es;
      ctx->SegFs = src->fs;
      ctx->SegGs = src->gs;
      ctx->SegSs = src->ss;
      ctx->Dr0 = src->dr0;
      ctx->Dr1 = src->dr1;
      ctx->Dr2 = src->dr2;
      ctx->Dr3 = src->dr3;
      ctx->Dr6 = src->dr6;
      ctx->Dr7 = src->dr7;
      ctx->EFlags = src->rflags;
      fxsave->ControlWord = src->fcw;
      fxsave->StatusWord = src->fsw;
      fxsave->TagWord = src->ftw;
      fxsave->ErrorOpcode = src->fop;
      MemoryCopy(&fxsave->ErrorOffset, &src->fip, sizeof(U64));
      MemoryCopy(&fxsave->DataOffset, &src->fdp, sizeof(U64));
      {
        M128A *float_d = fxsave->FloatRegisters;
        U80 *float_s = &src->st0;
        for(U32 n = 0; n < 8; n += 1, float_s += 1, float_d += 1)
        {
          MemoryCopy(float_d, float_s, 10);
        }
      }
      
      // SSE registers are always available in x64
      {
        M128A *xmm_d = fxsave->XmmRegisters;
        U512 *zmm_s = &src->zmm0;
        for(U32 n = 0; n < 16; n += 1, xmm_d += 1, zmm_s += 1)
        {
          MemoryCopy(xmm_d, zmm_s, sizeof(*xmm_d));
        }
      }
      
      // AVX
      if(feature_mask & XSTATE_MASK_AVX)
      {
        DWORD avx_length = 0;
        U8* avx_d = (U8*)LocateXStateFeature(ctx, XSTATE_AVX, &avx_length);
        if(avx_length == 16 * sizeof(U128))
        {
          U512 *zmm_s = &src->zmm0;
          for(U32 n = 0; n < 16; n += 1, avx_d += sizeof(U128), zmm_s += 1)
          {
            MemoryCopy(avx_d, &zmm_s->u8[16], sizeof(U128));
          }
        }
      }
      
      // AVX-512
      if(feature_mask & XSTATE_MASK_AVX512)
      {
        DWORD kmask_length = 0;
        U64* kmask_d = (U64*)LocateXStateFeature(ctx, XSTATE_AVX512_KMASK, &kmask_length);
        if(kmask_length == 8 * sizeof(*kmask_d))
        {
          U64 *kmask_s = &src->k0;
          for(U32 n = 0; n < 8; n += 1, kmask_s += 1, kmask_d += 1)
          {
            MemoryCopy(kmask_d, kmask_s, sizeof(*kmask_d));
          }
        }
        
        DWORD avx512h_length = 0;
        U8* avx512h_d = (U8*)LocateXStateFeature(ctx, XSTATE_AVX512_ZMM_H, &avx512h_length);
        if(avx512h_length == 16 * sizeof(U256))
        {
          U512 *zmmh_s = &src->zmm0;
          for(U32 n = 0; n < 16; n += 1, avx512h_d += sizeof(U256), zmmh_s += 1)
          {
            MemoryCopy(avx512h_d, &zmmh_s->u8[32], sizeof(U256));
          }
        }
        
        DWORD avx512_length = 0;
        U8* avx512_d = (U8*)LocateXStateFeature(ctx, XSTATE_AVX512_ZMM, &avx512_length);
        if(avx512_length == 16 * sizeof(U512))
        {
          U512 *zmm_s = &src->zmm16;
          for(U32 n = 0; n < 16; n += 1, avx512_d += sizeof(U512), zmm_s += 1)
          {
            MemoryCopy(avx512_d, zmm_s, sizeof(U512));
          }
        }
      }
      
      //- rjf: set thread context
      if(SetThreadContext(thread, ctx))
      {
        result = 1;
      }
      scratch_end(scratch);
    }break;
  }
  ProfEnd();
  return result;
}

internal U64
w32_dmn_thread_stack_base_vaddr_from_tlb_vaddr(HANDLE process, Arch arch, U64 tlb_vaddr)
{
  U64 stack_base_vaddr = 0;
  {
    switch(arch)
    {
      case Arch_Null:
      case Arch_COUNT:
      case Arch_arm64:
      case Arch_arm32:
      case Arch_x86:
      {}break;
      case Arch_x64:
      {
        U64 stack_base_vaddr = tlb_vaddr + 0x8;
        w32_dmn_process_read(process, r1u64(stack_base_vaddr, stack_base_vaddr+8), &stack_base_vaddr);
      }break;
    }
  }
  return stack_base_vaddr;
}

internal U64
w32_dmn_thread_tls_root_vaddr_from_tlb_vaddr(Arch arch, U64 tlb_vaddr)
{
  U64 result = 0;
  switch(arch)
  {
    case Arch_Null:
    case Arch_COUNT:
    {}break;
    case Arch_arm64:
    case Arch_arm32:
    case Arch_x86:
    {}break;
    case Arch_x64:
    {
      result = tlb_vaddr + 88;
    }break;
  }
  return result;
}

//- rjf: remote thread injection

internal DWORD
w32_dmn_inject_thread(HANDLE process, U64 start_address)
{
  LPTHREAD_START_ROUTINE start = (LPTHREAD_START_ROUTINE)start_address;
  DWORD thread_id = 0;
  HANDLE thread = CreateRemoteThread(process, 0, 0, start, 0, 0, &thread_id);
  if(thread != 0)
  {
    CloseHandle(thread);
  }
  return thread_id;
}

////////////////////////////////
//~ rjf: @dmn_os_hooks Main Layer Initialization (Implemented Per-OS)

internal void
dmn_init(void)
{
  Arena *arena = arena_alloc();
  w32_dmn_shared = push_array(arena, W32_DMN_Shared, 1);
  w32_dmn_shared->arena = arena;
  w32_dmn_shared->access_mutex = mutex_alloc();
  w32_dmn_shared->detach_arena = arena_alloc();
  w32_dmn_shared->entities_arena = arena_alloc(.reserve_size = GB(8), .commit_size = KB(64));
  w32_dmn_shared->entities_base = w32_dmn_entity_alloc(&w32_dmn_entity_nil, W32_DMN_EntityKind_Root, 0);
  w32_dmn_shared->entities_id_hash_slots_count = 4096;
  w32_dmn_shared->entities_id_hash_slots = push_array(arena, W32_DMN_EntityIDHashSlot, w32_dmn_shared->entities_id_hash_slots_count);
  
  // rjf: load Windows 10+ GetThreadDescription API
  {
    w32_dmn_GetThreadDescription = (W32_DMN_GetThreadDescriptionFunctionType *)GetProcAddress(GetModuleHandleA("Kernel32.dll"), "GetThreadDescription");
  }
  
  // rjf: setup environment variables
  {
    WCHAR *this_proc_env = GetEnvironmentStringsW();
    U64 start_idx = 0;
    for(U64 idx = 0;; idx += 1)
    {
      if(this_proc_env[idx] == 0)
      {
        if(start_idx == idx)
        {
          break;
        }
        else
        {
          String16 string16 = str16((U16 *)this_proc_env + start_idx, idx - start_idx);
          String8 string = str8_from_16(w32_dmn_shared->arena, string16);
          str8_list_push(w32_dmn_shared->arena, &w32_dmn_shared->env_strings, string);
          start_idx = idx+1;
        }
      }
    }
  }
}

////////////////////////////////
//~ rjf: @dmn_os_hooks Blocking Control Thread Operations (Implemented Per-OS)

internal DMN_CtrlCtx *
dmn_ctrl_begin(void)
{
  DMN_CtrlCtx *ctx = (DMN_CtrlCtx *)1;
  w32_dmn_ctrl_thread = 1;
  return ctx;
}

internal void
dmn_ctrl_exclusive_access_begin(void)
{
  MutexScope(w32_dmn_shared->access_mutex)
  {
    w32_dmn_shared->access_run_state = 1;
  }
}

internal void
dmn_ctrl_exclusive_access_end(void)
{
  MutexScope(w32_dmn_shared->access_mutex)
  {
    w32_dmn_shared->access_run_state = 0;
  }
}

internal U32
dmn_ctrl_launch(DMN_CtrlCtx *ctx, ProcessLaunchParams *params)
{
  Temp scratch = scratch_begin(0, 0);
  U32 result = 0;
  
  //- rjf: produce exe / arguments string
  String8 cmd = {0};
  if(params->cmd_line.first != 0)
  {
    String8List args = {0};
    String8 exe_path = params->cmd_line.first->string;
    String8List exe_path_parts = str8_split_path(scratch.arena, exe_path);
    exe_path = str8_list_join(scratch.arena, &exe_path_parts, &(StringJoin){.sep = str8_lit("\\")});
    str8_list_pushf(scratch.arena, &args, "\"%S\"", exe_path);
    for(String8Node *n = params->cmd_line.first->next; n != 0; n = n->next)
    {
      str8_list_push(scratch.arena, &args, n->string);
    }
    StringJoin join_params = {0};
    join_params.sep = str8_lit(" ");
    cmd = str8_list_join(scratch.arena, &args, &join_params);
  }
  
  //- rjf: produce environment strings
  String8 env = {0};
  {
    String8List all_opts = params->env;
    if(params->inherit_env != 0)
    {
      MemoryZeroStruct(&all_opts);
      str8_list_push(scratch.arena, &all_opts, str8_lit("_NO_DEBUG_HEAP=1"));
      for(String8Node *n = params->env.first; n != 0; n = n->next)
      {
        str8_list_push(scratch.arena, &all_opts, n->string);
      }
      for(String8Node *n = w32_dmn_shared->env_strings.first; n != 0; n = n->next)
      {
        str8_list_push(scratch.arena, &all_opts, n->string);
      }
    }
    StringJoin join_params2 = {0};
    join_params2.sep = str8_lit("\0");
    join_params2.post = str8_lit("\0");
    env = str8_list_join(scratch.arena, &all_opts, &join_params2);
  }
  
  //- rjf: produce utf-16 strings
  String16 cmd16 = str16_from_8(scratch.arena, cmd);
  String16 dir16 = str16_from_8(scratch.arena, params->path);
  String16 env16 = str16_from_8(scratch.arena, env);
  
  //- rjf: launch
  DWORD creation_flags = CREATE_UNICODE_ENVIRONMENT;
  if(params->debug_subprocesses)
  {
    creation_flags |= DEBUG_PROCESS;
  }
  else
  {
    creation_flags |= DEBUG_ONLY_THIS_PROCESS;
  }
  BOOL inherit_handles = 0;
  STARTUPINFOW startup_info = {sizeof(startup_info)};
  if(!file_match(params->stdout_file, file_zero()))
  {
    HANDLE stdout_handle = (HANDLE)params->stdout_file.u64[0];
    startup_info.hStdOutput = stdout_handle;
    startup_info.dwFlags |= STARTF_USESTDHANDLES;
    inherit_handles = 1;
  }
  if(!file_match(params->stderr_file, file_zero()))
  {
    HANDLE stderr_handle = (HANDLE)params->stderr_file.u64[0];
    startup_info.hStdError = stderr_handle;
    startup_info.dwFlags |= STARTF_USESTDHANDLES;
    inherit_handles = 1;
  }
  if(!file_match(params->stdin_file, file_zero()))
  {
    HANDLE stdin_handle = (HANDLE)params->stdin_file.u64[0];
    startup_info.hStdInput = stdin_handle;
    startup_info.dwFlags |= STARTF_USESTDHANDLES;
    inherit_handles = 1;
  }
  PROCESS_INFORMATION process_info = {0};
  if(CreateProcessW(0, (WCHAR*)cmd16.str, 0, 0, 1, creation_flags, (WCHAR*)env16.str, (WCHAR*)dir16.str, &startup_info, &process_info))
  {
    // check if we are 32-bit app, and just close it immediately
    BOOL is_wow = 0;
    IsWow64Process(process_info.hProcess, &is_wow);
    if(is_wow)
    {
      log_user_errorf("Only 64-bit applications can be debugged currently.");
      DebugActiveProcessStop(process_info.dwProcessId);
      TerminateProcess(process_info.hProcess,0xffffffff);
    }
    else
    {
      result = process_info.dwProcessId;
      w32_dmn_shared->new_process_pending = 1;
    }
    CloseHandle(process_info.hProcess);
    CloseHandle(process_info.hThread);
  }
  else
  {
    DWORD error = GetLastError();
    LPWSTR message = 0;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, 0, error, MAKELANGID(LANG_NEUTRAL,SUBLANG_NEUTRAL), (LPWSTR)&message, 0, 0);
    String8 message8 = message ? str8_from_16(scratch.arena, str16_cstring(message)) : str8_lit("unknown error");
    LocalFree(message);
    log_user_errorf("There was an error starting %S: %S", params->cmd_line.first->string, message8);
  }
  
  scratch_end(scratch);
  return result;
}

internal B32
dmn_ctrl_attach(DMN_CtrlCtx *ctx, U32 pid)
{
  B32 result = 0;
  if(DebugActiveProcess((DWORD)pid))
  {
    result = 1;
    w32_dmn_shared->new_process_pending = 1;
    
#if 0
    // TODO(rjf): JIT debugging info
    {
      typedef struct JIT_DEBUG_INFO JIT_DEBUG_INFO;
      struct JIT_DEBUG_INFO
      {
        DWORD dwSize;
        DWORD dwProcessorArchitecture;
        DWORD dwThreadID;
        DWORD dwReserved0;
        ULONG64 lpExceptionAddress;
        ULONG64 lpExceptionRecord;
        ULONG64 lpContextRecord;
      };
    }
#endif
  }
  return result;
}

internal B32
dmn_ctrl_kill(DMN_CtrlCtx *ctx, DMN_Handle process, U32 exit_code)
{
  B32 result = 0;
  W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
  if(TerminateProcess(process_entity->handle, exit_code))
  {
    result = 1;
  }
  return result;
}

internal B32
dmn_ctrl_detach(DMN_CtrlCtx *ctx, DMN_Handle process)
{
  B32 result = 0;
  {
    W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
    
    // rjf: resume threads
    for(W32_DMN_Entity *child = process_entity->first;
        child != &w32_dmn_entity_nil;
        child = child->next)
    {
      if(child->kind == W32_DMN_EntityKind_Thread)
      {
        DWORD resume_result = ResumeThread(child->handle);
        (void)resume_result;
      }
    }
    
    // rjf: detach
    {
      DWORD pid = (DWORD)process_entity->id;
      if(DebugActiveProcessStop(pid))
      {
        result = 1;
      }
    }
    
    // rjf: push into list of processes to generate events for later
    if(result != 0)
    {
      dmn_handle_list_push(w32_dmn_shared->detach_arena, &w32_dmn_shared->detach_processes, process);
    }
  }
  return result;
}

internal DMN_EventList
dmn_ctrl_run(Arena *arena, DMN_CtrlCtx *ctx, DMN_RunCtrls *ctrls)
{
  DMN_EventList events = {0};
  
  //////////////////////////////
  //- rjf: determine event generation path
  //
  typedef enum W32_DMN_EventGenPath
  {
    W32_DMN_EventGenPath_NotAttached,
    W32_DMN_EventGenPath_Run,
    W32_DMN_EventGenPath_DetachProcesses,
  }
  W32_DMN_EventGenPath;
  W32_DMN_EventGenPath event_gen_path = W32_DMN_EventGenPath_Run;
  if(w32_dmn_shared->detach_processes.first != 0)
  {
    event_gen_path = W32_DMN_EventGenPath_DetachProcesses;
  }
  else
  {
    B32 any_processes_live = w32_dmn_shared->new_process_pending;
    if(!any_processes_live)
    {
      for(W32_DMN_Entity *process = w32_dmn_shared->entities_base->first;
          process != &w32_dmn_entity_nil;
          process = process->next)
      {
        if(process->kind == W32_DMN_EntityKind_Process)
        {
          any_processes_live = 1;
          break;
        }
      }
    }
    if(!any_processes_live)
    {
      event_gen_path = W32_DMN_EventGenPath_NotAttached;
    }
  }
  
  //////////////////////////////
  //- rjf: produce debug events
  //
  switch(event_gen_path)
  {
    ////////////////////////////
    //- rjf: produce not-attached error events
    //
    case W32_DMN_EventGenPath_NotAttached:
    {
      DMN_Event *e = dmn_event_list_push(arena, &events);
      e->kind       = DMN_EventKind_Error;
      e->error_kind = DMN_ErrorKind_NotAttached;
    }break;
    
    ////////////////////////////
    //- rjf: produce debug events from regular running
    //
    case W32_DMN_EventGenPath_Run:
    {
      Temp scratch = scratch_begin(&arena, 1);
      
      //////////////////////////
      //- rjf: get single step thread's context (x64 single-step-set fast path)
      //
      CONTEXT *single_step_thread_ctx = 0;
      if(!dmn_handle_match(ctrls->single_step_thread, dmn_handle_zero()))
      {
        W32_DMN_Entity *thread = w32_dmn_entity_from_handle(ctrls->single_step_thread);
        Arch arch = thread->arch;
        switch(arch)
        {
          default:{}break;
          case Arch_x64:
          {
            U32 ctx_flags = W32_DMN_CTX_X64|W32_DMN_CTX_INTEL_CONTROL;
            DWORD size = 0;
            InitializeContext(0, ctx_flags, 0, &size);
            if(GetLastError() == ERROR_INSUFFICIENT_BUFFER)
            {
              void *ctx_memory = push_array(scratch.arena, U8, size);
              if(!InitializeContext(ctx_memory, ctx_flags, &single_step_thread_ctx, &size))
              {
                single_step_thread_ctx = 0;
              }
            }
          }break;
        }
      }
      
      //////////////////////////
      //- rjf: set single step bit
      //
      if(!dmn_handle_match(ctrls->single_step_thread, dmn_handle_zero())) ProfScope("set single step bit")
      {
        W32_DMN_Entity *thread = w32_dmn_entity_from_handle(ctrls->single_step_thread);
        Arch arch = thread->arch;
        switch(arch)
        {
          //- rjf: unimplemented win32/arch combos
          case Arch_Null:
          case Arch_COUNT:
          {}break;
          case Arch_arm64:
          case Arch_arm32:
          case Arch_x86:
          {NotImplemented;}break;
          
          //- rjf: x64
          case Arch_x64:
          {
            if(!GetThreadContext(thread->handle, single_step_thread_ctx))
            {
              single_step_thread_ctx = 0;
            }
            if(single_step_thread_ctx != 0)
            {
              U64 rflags = single_step_thread_ctx->EFlags|0x2;
              U64 new_rflags = rflags|X64_RFlag_Trap;
              single_step_thread_ctx->EFlags = new_rflags;
              SetThreadContext(thread->handle, single_step_thread_ctx);
            }
          }break;
        }
      }
      
      //////////////////////////
      //- rjf: read all initial memory at trap locations
      //
      U8 *trap_swap_bytes = push_array(scratch.arena, U8, ctrls->traps.trap_count);
      {
        U64 trap_idx = 0;
        for(DMN_TrapChunkNode *n = ctrls->traps.first; n != 0; n = n->next)
        {
          for(U64 n_idx = 0; n_idx < n->count; n_idx += 1, trap_idx += 1)
          {
            DMN_Trap *trap = n->v+n_idx;
            if(trap->flags == 0)
            {
              // TODO(rjf): assumes x86
              trap_swap_bytes[trap_idx] = 0xCC;
              dmn_process_read(trap->process, r1u64(trap->vaddr, trap->vaddr+1), trap_swap_bytes+trap_idx);
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: write all traps into memory
      //
      ProfScope("write all traps into memory")
      {
        U64 trap_idx = 0;
        for(DMN_TrapChunkNode *n = ctrls->traps.first; n != 0; n = n->next)
        {
          for(U64 n_idx = 0; n_idx < n->count; n_idx += 1, trap_idx += 1)
          {
            DMN_Trap *trap = n->v+n_idx;
            if(trap->flags == 0)
            {
              // TODO(rjf): assumes x86
              U8 int3 = 0xCC;
              dmn_process_write(trap->process, r1u64(trap->vaddr, trap->vaddr+1), &int3);
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: gather all flagged traps, bucketed by process
      //
      typedef struct DMN_FlaggedTrapTask DMN_FlaggedTrapTask;
      struct DMN_FlaggedTrapTask
      {
        DMN_FlaggedTrapTask *next;
        DMN_Handle process;
        DMN_TrapChunkList traps;
      };
      DMN_FlaggedTrapTask *first_flagged_trap_task = 0;
      DMN_FlaggedTrapTask *last_flagged_trap_task= 0;
      for(DMN_TrapChunkNode *n = ctrls->traps.first; n != 0; n = n->next)
      {
        for(U64 n_idx = 0; n_idx < n->count; n_idx += 1)
        {
          DMN_Trap *trap = n->v+n_idx;
          if(trap->flags != 0)
          {
            DMN_FlaggedTrapTask *task = 0;
            for(DMN_FlaggedTrapTask *t = first_flagged_trap_task; t != 0; t = t->next)
            {
              if(dmn_handle_match(t->process, trap->process))
              {
                task = t;
                break;
              }
            }
            if(task == 0)
            {
              task = push_array(scratch.arena, DMN_FlaggedTrapTask, 1);
              SLLQueuePush(first_flagged_trap_task, last_flagged_trap_task, task);
              task->process = trap->process;
            }
            B32 already_in_task = 0;
            for(DMN_TrapChunkNode *n = task->traps.first; n != 0; n = n->next)
            {
              for(U64 n_idx = 0; n_idx < n->count; n_idx += 1)
              {
                if(n->v[n_idx].id == trap->id)
                {
                  already_in_task = 1;
                  goto end_look_for_existing_trap_in_task;
                }
              }
            }
            end_look_for_existing_trap_in_task:;
            if(!already_in_task)
            {
              dmn_trap_chunk_list_push(scratch.arena, &task->traps, 8, trap);
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: write all debug register states, for flagged-traps
      //
      ProfScope("write all debug register states, for flagged-traps")
      {
        //- rjf: for each flagged trap task, iterate all threads in the
        // associated process, and prepare debug registers accordingly
        for(DMN_FlaggedTrapTask *t = first_flagged_trap_task; t != 0; t = t->next)
        {
          DMN_Handle process = t->process;
          W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
          for(W32_DMN_Entity *child = process_entity->first;
              child != &w32_dmn_entity_nil;
              child = child->next)
          {
            if(child->kind == W32_DMN_EntityKind_Thread)
            {
              switch(child->arch)
              {
                default:{}break;
                
                //- rjf: x64
                case Arch_x64:
                {
                  X64_RegBlock regs = {0};
                  w32_dmn_thread_read_reg_block(child->arch, child->handle, &regs);
                  {
                    U64 trap_idx = 0;
                    for(DMN_TrapChunkNode *n = t->traps.first; n != 0; n = n->next)
                    {
                      for(U64 n_idx = 0; n_idx < n->count && trap_idx < 4; n_idx += 1, trap_idx += 1)
                      {
                        DMN_Trap *trap = &n->v[n_idx];
                        U64 *addr_reg = &regs.dr0;
                        switch(trap_idx)
                        {
                          default:{}break;
                          case 0:{addr_reg = &regs.dr0;}break;
                          case 1:{addr_reg = &regs.dr1;}break;
                          case 2:{addr_reg = &regs.dr2;}break;
                          case 3:{addr_reg = &regs.dr3;}break;
                        }
                        addr_reg[0] = trap->vaddr;
                        regs.dr7 |= bit9|bit10|bit11;
                        regs.dr7 |= (1ull << (trap_idx*2));
                        // NOTE(rjf): global-enable regs.dr7.u64 |= (1ull << (trap_idx*2+1));
                        regs.dr7 &= ~((U64)(bit17|bit18|bit19|bit20) << (trap_idx*4));
                        regs.dr7 &= ~((U64)(bit15|bit16));
                        switch(trap->flags)
                        {
                          case DMN_TrapFlag_BreakOnExecute:
                          default:{}break;
                          case DMN_TrapFlag_BreakOnWrite:
                          case DMN_TrapFlag_BreakOnWrite|DMN_TrapFlag_BreakOnExecute:
                          {
                            regs.dr7 |= ((U64)bit17) << (trap_idx*4);
                          }break;
                          case DMN_TrapFlag_BreakOnRead|DMN_TrapFlag_BreakOnWrite|DMN_TrapFlag_BreakOnExecute:
                          case DMN_TrapFlag_BreakOnRead|DMN_TrapFlag_BreakOnWrite:
                          case DMN_TrapFlag_BreakOnRead:
                          {
                            regs.dr7 |= (((U64)bit17) << (trap_idx*4));
                            regs.dr7 |= (((U64)bit18) << (trap_idx*4));
                          }break;
                        }
                        switch(trap->size)
                        {
                          case 1:
                          default:{}break;
                          case 2:
                          {
                            regs.dr7 |= (((U64)bit19) << (trap_idx*4));
                          }break;
                          case 4:
                          {
                            regs.dr7 |= (((U64)bit19) << (trap_idx*4));
                            regs.dr7 |= (((U64)bit20) << (trap_idx*4));
                          }break;
                          case 8:
                          {
                            regs.dr7 |= (((U64)bit20) << (trap_idx*4));
                          }break;
                        }
                      }
                    }
                  }
                  w32_dmn_thread_write_reg_block(child->arch, child->handle, &regs);
                }break;
              }
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: produce list of threads which will run
      //
      W32_DMN_EntityNode *first_run_thread = 0;
      W32_DMN_EntityNode *last_run_thread = 0;
      ProfScope("produce list of threads which will run")
      {
        //- rjf: scan all processes
        for(W32_DMN_Entity *process = w32_dmn_shared->entities_base->first;
            process != &w32_dmn_entity_nil;
            process = process->next)
        {
          if(process->kind != W32_DMN_EntityKind_Process) {continue;}
          
          //- rjf: determine if this process is frozen
          B32 process_is_frozen = 0;
          if(ctrls->run_entities_are_processes)
          {
            for(U64 idx = 0; idx < ctrls->run_entity_count; idx += 1)
            {
              if(dmn_handle_match(ctrls->run_entities[idx], w32_dmn_handle_from_entity(process)))
              {
                process_is_frozen = 1;
                break;
              }
            }
          }
          
          //- rjf: scan all threads in this process
          for(W32_DMN_Entity *thread = process->first;
              thread != &w32_dmn_entity_nil;
              thread = thread->next)
          {
            if(thread->kind != W32_DMN_EntityKind_Thread) {continue;}
            
            //- rjf: determine if this thread is frozen
            B32 is_frozen = 0;
            {
              // rjf: single-step? freeze if not the single-step thread.
              if(!dmn_handle_match(dmn_handle_zero(), ctrls->single_step_thread))
              {
                is_frozen = !dmn_handle_match(w32_dmn_handle_from_entity(thread), ctrls->single_step_thread);
              }
              
              // rjf: not single-stepping? determine based on run controls freezing info
              else
              {
                if(ctrls->run_entities_are_processes)
                {
                  is_frozen = process_is_frozen;
                }
                else for(U64 idx = 0; idx < ctrls->run_entity_count; idx += 1)
                {
                  if(dmn_handle_match(ctrls->run_entities[idx], w32_dmn_handle_from_entity(thread)))
                  {
                    is_frozen = 1;
                    break;
                  }
                }
                if(ctrls->run_entities_are_unfrozen)
                {
                  is_frozen ^= 1;
                }
              }
            }
            
            //- rjf: disregard all other rules if this is the halter thread
            if(w32_dmn_shared->halter_tid == thread->id)
            {
              is_frozen = 0;
            }
            
            //- rjf: add to list
            if(!is_frozen)
            {
              W32_DMN_EntityNode *n = push_array(scratch.arena, W32_DMN_EntityNode, 1);
              n->v = thread;
              SLLQueuePush(first_run_thread, last_run_thread, n);
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: loop, consume win32 debug events until we produce the relevant demon events
      //
      B32 priority_mode = !dmn_handle_match(dmn_handle_zero(), ctrls->priority_thread);
      B32 did_priority_mode = priority_mode;
      B32 do_threads_resume = 1;
      W32_DMN_EntityNode *first_ran_thread = 0;
      W32_DMN_EntityNode *last_ran_thread = 0;
      U64 begin_time = now_time_us();
      String8List debug_strings = {0};
      DMN_Event *debug_strings_event = 0;
      B32 pending_halt = 0;
      for(B32 keep_going = 1; keep_going || pending_halt;)
      {
        keep_going = 0;
        
        ////////////////////////
        //- rjf: resume threads that we want to run
        //
        // if priority mode? => first, just resume priority thread
        // if not? => resume all non-priority threads
        //
        if(do_threads_resume) ProfScope("resume threads that we want to run")
        {
          do_threads_resume = 0;
          for(W32_DMN_EntityNode *n = first_run_thread; n != 0; n = n->next)
          {
            W32_DMN_Entity *thread = n->v;
            B32 thread_is_priority = dmn_handle_match(w32_dmn_handle_from_entity(thread), ctrls->priority_thread);
            if((priority_mode && !thread_is_priority) ||
               (!priority_mode && did_priority_mode && thread_is_priority))
            {
              continue;
            }
            DWORD resume_result = ResumeThread(thread->handle);
            W32_DMN_EntityNode *n = push_array(scratch.arena, W32_DMN_EntityNode, 1);
            SLLQueuePush(first_ran_thread, last_ran_thread, n);
            n->v = thread;
            switch(resume_result)
            {
              case 0xffffffffu:
              {
                // TODO(rjf): error - unknown cause. need to do GetLastError, FormatMessage
              }break;
              default:
              {
                DWORD desired_counter = 0;
                DWORD current_counter = resume_result - 1;
                if(current_counter != desired_counter)
                {
                  // NOTE(rjf): Warning. The user has manually suspended this thread,
                  // so even though from Demon's perspective it thinks this thread
                  // should run, it will not, because the user has manually called
                  // SuspendThread or used CREATE_SUSPENDED or whatever.
                }
              }break;
            }
            if(priority_mode && thread_is_priority)
            {
              break;
            }
          }
        }
        
        ////////////////////////
        //- rjf: choose win32 resume code
        //
        DWORD resume_code = DBG_CONTINUE;
        {
          if(w32_dmn_shared->exception_not_handled && !ctrls->ignore_previous_exception)
          {
            log_infof("using DBG_EXCEPTION_NOT_HANDLED\n");
            resume_code = DBG_EXCEPTION_NOT_HANDLED;
          }
          else
          {
            log_infof("using DBG_CONTINUE\n");
          }
          w32_dmn_shared->exception_not_handled = 0;
        }
        
        ////////////////////////
        //- rjf: inform windows that we're resuming, run, & obtain next debug event
        //
        DEBUG_EVENT evt = {0};
        B32 evt_good = 0;
        ProfScope("inform windows that we're resuming, run, & obtain next debug event")
        {
          B32 resume_good = 1;
          if(w32_dmn_shared->resume_needed)
          {
            w32_dmn_shared->resume_needed = 0;
            resume_good = !!ContinueDebugEvent(w32_dmn_shared->resume_pid, w32_dmn_shared->resume_tid, resume_code);
            DWORD error = GetLastError();
            w32_dmn_shared->resume_needed = 0;
            w32_dmn_shared->resume_tid = 0;
            w32_dmn_shared->resume_pid = 0;
          }
          if(resume_good)
          {
            DWORD wait_ms = 100;
            if(priority_mode)
            {
              wait_ms = 30;
            }
            evt_good = !!WaitForDebugEvent(&evt, wait_ms);
            if(evt_good)
            {
              w32_dmn_shared->resume_needed = 1;
              w32_dmn_shared->resume_pid = evt.dwProcessId;
              w32_dmn_shared->resume_tid = evt.dwThreadId;
            }
            else
            {
              DWORD err = GetLastError();
              (void)err;
              keep_going = 1;
            }
            if(priority_mode)
            {
              priority_mode = 0;
              do_threads_resume = 1;
            }
          }
        }
        
        ////////////////////////
        //- rjf: process the new event
        //
        if(evt_good) ProfScope("process the new event")
        {
          switch(evt.dwDebugEventCode)
          {
            //////////////////////
            //- rjf: process was created
            //
            case CREATE_PROCESS_DEBUG_EVENT:
            {
              // rjf: zero out "process pending" state
              w32_dmn_shared->new_process_pending = 0;
              
              // rjf: unpack event
              HANDLE process_handle = evt.u.CreateProcessInfo.hProcess;
              HANDLE thread_handle = evt.u.CreateProcessInfo.hThread;
              HANDLE module_handle = evt.u.CreateProcessInfo.hFile;
              U64 tls_base = (U64)evt.u.CreateProcessInfo.lpThreadLocalBase;
              U64 module_base = (U64)evt.u.CreateProcessInfo.lpBaseOfImage;
              U64 module_name_vaddr = (U64)evt.u.CreateProcessInfo.lpImageName;
              B32 module_name_is_unicode = (evt.u.CreateProcessInfo.fUnicode != 0);
              
              // rjf: parse module info
              DMN_ModuleInfo *module_info = w32_dmn_module_info_from_process_module(arena, process_handle, module_handle, module_base, module_name_vaddr, module_name_is_unicode, 1, 0);
              
              // rjf: create process/module entities (module is implied for processes - not reported directly via module events)
              W32_DMN_Entity *process = w32_dmn_entity_alloc(w32_dmn_shared->entities_base, W32_DMN_EntityKind_Process, evt.dwProcessId);
              W32_DMN_Entity *module = w32_dmn_entity_alloc(process, W32_DMN_EntityKind_Module, module_base);
              {
                process->handle = process_handle;
                process->arch   = module_info->arch;
                module->handle                         = module_handle;
                module->module.vaddr_range             = r1u64(module_base, module_base + module_info->vsize);
                module->module.is_main                 = 1;
                module->module.address_of_name_pointer = module_name_vaddr;
                module->module.name_is_unicode         = module_name_is_unicode;
              }
              
              // rjf: create main thread entity (implied from process event, see above)
              W32_DMN_Entity *thread = w32_dmn_entity_alloc(process, W32_DMN_EntityKind_Thread, evt.dwThreadId);
              {
                thread->handle                   = thread_handle;
                thread->arch                     = module_info->arch;
                thread->thread.thread_local_base = tls_base;
              }
              
              // rjf: unpack thread addresses
              U64 stack_base_vaddr = w32_dmn_thread_stack_base_vaddr_from_tlb_vaddr(process_handle, module_info->arch, tls_base);
              U64 tls_root_vaddr = w32_dmn_thread_tls_root_vaddr_from_tlb_vaddr(module_info->arch, tls_base);
              
              // rjf: put thread into suspended state, so it matches expected initial state
              SuspendThread(thread_handle);
              
              // rjf: set up per-process injected code (to run halter threads on &
              // generate debug events)
              {
                U8 injection_code[W32_DMN_INJECTED_CODE_SIZE];
                MemorySet(injection_code, 0xCC, W32_DMN_INJECTED_CODE_SIZE);
                injection_code[0] = 0xC3;
                U64 injection_size = W32_DMN_INJECTED_CODE_SIZE + sizeof(W32_DMN_InjectedBreak);
                U64 injection_address = (U64)VirtualAllocEx(process_handle, 0, injection_size, MEM_COMMIT|MEM_RESERVE, PAGE_EXECUTE);
                w32_dmn_process_write(process_handle, r1u64(injection_address, injection_address+sizeof(injection_code)), injection_code);
                process->proc.injection_address = injection_address;
              }
              
              // rjf: generate events
              {
                // rjf: create process
                {
                  DMN_Event *e = dmn_event_list_push(arena, &events);
                  e->kind      = DMN_EventKind_CreateProcess;
                  e->process   = w32_dmn_handle_from_entity(process);
                  e->arch      = module_info->arch;
                  e->code      = evt.dwProcessId;
                  e->size      = get_system_info()->page_size;
                }
                
                // rjf: create thread
                {
                  DMN_Event *e = dmn_event_list_push(arena, &events);
                  e->kind          = DMN_EventKind_CreateThread;
                  e->process       = w32_dmn_handle_from_entity(process);
                  e->thread        = w32_dmn_handle_from_entity(thread);
                  e->arch          = module_info->arch;
                  e->code          = evt.dwThreadId;
                  e->stack_pointer = stack_base_vaddr;
                  e->tls_root_vaddr= tls_root_vaddr;
                }
                
                // rjf: load module
                {
                  DMN_Event *e = dmn_event_list_push(arena, &events);
                  e->kind        = DMN_EventKind_LoadModule;
                  e->process     = w32_dmn_handle_from_entity(process);
                  e->module      = w32_dmn_handle_from_entity(module);
                  e->arch        = module_info->arch;
                  e->address     = module_base;
                  e->size        = module_info->vsize;
                  e->string      = module_info->module_path;
                  e->module_info = module_info;
                }
              }
            }break;
            
            //////////////////////
            //- rjf: process exited
            //
            case EXIT_PROCESS_DEBUG_EVENT:
            {
              W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
              
              // rjf: if this was the process we were going to resume, then we will
              // just not resume, and wait for another debug event
              if(evt.dwProcessId == w32_dmn_shared->resume_pid)
              {
                w32_dmn_shared->resume_needed = 0;
                w32_dmn_shared->resume_tid = 0;
                w32_dmn_shared->resume_pid = 0;
              }
              
              // rjf: generate events for children
              for(W32_DMN_Entity *child = process->first; child != &w32_dmn_entity_nil; child = child->next)
              {
                switch(child->kind)
                {
                  default:{}break;
                  case W32_DMN_EntityKind_Thread:
                  {
                    DMN_Event *e = dmn_event_list_push(arena, &events);
                    e->kind = DMN_EventKind_ExitThread;
                    e->process = w32_dmn_handle_from_entity(process);
                    e->thread = w32_dmn_handle_from_entity(child);
                  }break;
                  case W32_DMN_EntityKind_Module:
                  {
                    DMN_Event *e = dmn_event_list_push(arena, &events);
                    e->kind = DMN_EventKind_UnloadModule;
                    e->process = w32_dmn_handle_from_entity(process);
                    e->module = w32_dmn_handle_from_entity(child);
                  }break;
                }
              }
              
              // rjf: generate event for process
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind = DMN_EventKind_ExitProcess;
                e->process = w32_dmn_handle_from_entity(process);
                e->code = evt.u.ExitProcess.dwExitCode;
              }
              
              // rjf: release entity storage
              w32_dmn_entity_release(process);
              
              // rjf: detach
              DebugActiveProcessStop(evt.dwProcessId);
            }break;
            
            //////////////////////
            //- rjf: thread was created
            //
            case CREATE_THREAD_DEBUG_EVENT:
            {
              W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
              
              // rjf: determine if this is a "halter thread" - the threads we spawn to halt processes
              B32 is_halter = (evt.dwThreadId == w32_dmn_shared->halter_tid);
              
              // rjf: create thread entity
              W32_DMN_Entity *thread = w32_dmn_entity_alloc(process, W32_DMN_EntityKind_Thread, evt.dwThreadId);
              {
                thread->handle                   = evt.u.CreateThread.hThread;
                thread->arch                     = process->arch;
                thread->thread.thread_local_base = (U64)evt.u.CreateThread.lpThreadLocalBase;
              }
              
              // rjf: if halter -> keep loop alive, add to run thread list
              if(is_halter)
              {
                pending_halt = 1;
                W32_DMN_EntityNode *n = push_array(scratch.arena, W32_DMN_EntityNode, 1);
                n->v = thread;
                SLLQueuePush(first_run_thread, last_run_thread, n);
              }
              
              // rjf: suspend non-halter threads immediately upon creation, to match with expected suspension state
              if(!is_halter)
              {
                DWORD sus_result = SuspendThread(thread->handle);
                (void)sus_result;
              }
              
              // rjf: unpack thread addresses
              U64 stack_base_vaddr = w32_dmn_thread_stack_base_vaddr_from_tlb_vaddr(process->handle, thread->arch, (U64)evt.u.CreateThread.lpThreadLocalBase);
              U64 tls_root_vaddr = w32_dmn_thread_tls_root_vaddr_from_tlb_vaddr(thread->arch, (U64)evt.u.CreateThread.lpThreadLocalBase);
              
              // rjf: unpack thread name
              String8 thread_name = {0};
              if(w32_dmn_GetThreadDescription != 0)
              {
                WCHAR *thread_name_w = 0;
                HRESULT hr = w32_dmn_GetThreadDescription(thread->handle, &thread_name_w);
                if(SUCCEEDED(hr))
                {
                  thread_name = str8_from_16(arena, str16_cstring((U16 *)thread_name_w));
                  LocalFree(thread_name_w);
                }
              }
              
              // rjf: generate events for non-halter threads
              if(!is_halter)
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind = DMN_EventKind_CreateThread;
                e->process        = w32_dmn_handle_from_entity(process);
                e->thread         = w32_dmn_handle_from_entity(thread);
                e->arch           = thread->arch;
                e->code           = evt.dwThreadId;
                e->string         = thread_name;
                e->stack_pointer  = stack_base_vaddr;
                e->tls_root_vaddr = tls_root_vaddr;
              }
            }break;
            
            //////////////////////
            //- rjf: thread exited
            //
            case EXIT_THREAD_DEBUG_EVENT:
            {
              W32_DMN_Entity *thread = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Thread, evt.dwThreadId);
              W32_DMN_Entity *process = thread->parent;
              
              // rjf: determine if this is the halter thread
              B32 is_halter = (evt.dwThreadId == w32_dmn_shared->halter_tid);
              
              // rjf: generate a halt event if this thread is the halter
              if(is_halter)
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind = DMN_EventKind_Halt;
                pending_halt = 0;
                w32_dmn_shared->halter_process = dmn_handle_zero();
                w32_dmn_shared->halter_tid = 0;
                keep_going = 0;
              }
              
              // rjf: if this thread is *not* the halter, then generate a regular exit-thread event
              if(!is_halter)
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind    = DMN_EventKind_ExitThread;
                e->process = w32_dmn_handle_from_entity(process);
                e->thread  = w32_dmn_handle_from_entity(thread);
                e->code    = evt.u.ExitThread.dwExitCode;
              }
              
              // rjf: release entity storage
              w32_dmn_entity_release(thread);
            }break;
            
            //////////////////////
            //- rjf: DLL was loaded
            //
            case LOAD_DLL_DEBUG_EVENT:
            {
              W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
              
              // rjf: extract image info
              U64 module_base = (U64)evt.u.LoadDll.lpBaseOfDll;
              HANDLE module_handle = evt.u.LoadDll.hFile;
              U64 module_name_vaddr = (U64)evt.u.LoadDll.lpImageName;
              B32 module_name_is_unicode = (evt.u.LoadDll.fUnicode != 0);
              DMN_ModuleInfo *module_info = w32_dmn_module_info_from_process_module(arena, process->handle, module_handle, module_base, module_name_vaddr, module_name_is_unicode, 0, 0);
              
              // rjf: create module entity
              W32_DMN_Entity *module = w32_dmn_entity_alloc(process, W32_DMN_EntityKind_Module, module_base);
              {
                module->handle                         = module_handle;
                module->arch                           = module_info->arch;
                module->module.vaddr_range             = r1u64(module_base, module_base+module_info->vsize);
                module->module.address_of_name_pointer = module_name_vaddr;
                module->module.name_is_unicode         = module_name_is_unicode;
              }
              
              // rjf: generate event
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind        = DMN_EventKind_LoadModule;
                e->process     = w32_dmn_handle_from_entity(process);
                e->module      = w32_dmn_handle_from_entity(module);
                e->arch        = module_info->arch;
                e->address     = module_base;
                e->size        = module_info->vsize;
                e->string      = module_info->module_path;
                e->module_info = module_info;
              }
            }break;
            
            //////////////////////
            //- rjf: DLL was unloaded
            //
            case UNLOAD_DLL_DEBUG_EVENT:
            {
              U64 module_base = (U64)evt.u.UnloadDll.lpBaseOfDll;
              W32_DMN_Entity *module = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Module, module_base);
              W32_DMN_Entity *process = module->parent;
              
              // rjf: generate event, if this is a valid module (in some niche scenarios -
              // potentially related to antivirus - spurious unload dll events are generated
              // for modules we've never seen before!)
              if(module != &w32_dmn_entity_nil)
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind = DMN_EventKind_UnloadModule;
                e->process = w32_dmn_handle_from_entity(process);
                e->module  = w32_dmn_handle_from_entity(module);
              }
              
              // rjf: release entity storage
              w32_dmn_entity_release(module);
            }break;
            
            //////////////////////
            //- rjf: exception was hit
            //
            case EXCEPTION_DEBUG_EVENT:
            {
              //- NOTE(rjf): Notes on multithreaded breakpoint events
              // (2021/11/1):
              //
              // When many threads are simultaneously running, multiple threads
              // may hit a trap "at the same time". When this happens there will be
              // multiple events in an internal queue that we cannot see. If there
              // is another event in the queue we will not see it until we call
              // ContinueDebugEvent again, in a subsequent call to demon_os_run.
              //
              // When we get a trap event, the instruction pointer stored
              // in the event will have the address of the int 3 instruction that
              // was hit. Our RIP register, however, will be one byte past that.
              // So, to get the behavior we want, we need to set the RIP register
              // back to the address of the int 3.
              //
              // To deal with the fact that we may get breakpoint events later that
              // were actually from this run what we do is:
              //
              // #1. If we get a trap event, and it corresponds to a user submitted
              //     trap, then we treat it is a breakpoint event.
              // #2. If we get a trap event, and it does NOT correspond to a user
              //     trap in this call:
              //   #A. If the actual unmodified instruction byte is NOT an int 3,
              //       then this is a queued event from a previous run that is no
              //       longer applicable and we skip it.
              //   #B. If the actual unmodified instruction is an int 3, then this
              //       becomes a trap event and we do not reset RIP.
              
              //- NOTE(rjf): Further notes on MULTITHREADED STEPPING ACCESS VIOLATION
              // EVENTS! @rjf @rjf @rjf
              // (2024/05/29):
              //
              // Just adding another comment here to document that the above long
              // comment went completely unnoticed by me during a pass over demon,
              // and I had removed the proper rollback stuff here without reading
              // the above comment. So this comment just serves to make that
              // original comment even heftier.
              
              //- NOTE(rjf): The exception record struct has a 32-bit version and a
              // 64-bit version. We only currently handle the 64-bit version.
              
              //- rjf: unpack
              W32_DMN_Entity *thread = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Thread, evt.dwThreadId);
              W32_DMN_Entity *process = thread->parent;
              EXCEPTION_DEBUG_INFO *edi = &evt.u.Exception;
              EXCEPTION_RECORD *exception = &edi->ExceptionRecord;
              U64 instruction_pointer = (U64)exception->ExceptionAddress;
              
              //- rjf: determine if this is the first breakpoint in a process
              // (breakpoint notifying us that the debugger is attached)
              B32 first_bp = 0;
              if(!process->proc.did_first_bp && exception->ExceptionCode == W32_DMN_EXCEPTION_BREAKPOINT)
              {
                process->proc.did_first_bp = 1;
                first_bp = 1;
              }
              
              //- rjf: determine if this exception is a trap
              B32 is_trap = (!first_bp &&
                             (exception->ExceptionCode == W32_DMN_EXCEPTION_BREAKPOINT ||
                              exception->ExceptionCode == W32_DMN_EXCEPTION_STACK_BUFFER_OVERRUN));
              
              //- rjf: check if this trap is a usage-code-specified trap or something else
              B32 hit_user_trap = 0;
              U64 user_trap_id = 0;
              if(is_trap)
              {
                for(DMN_TrapChunkNode *n = ctrls->traps.first; n != 0; n = n->next)
                {
                  for(U64 idx = 0; idx < n->count; idx += 1)
                  {
                    if(dmn_handle_match(n->v[idx].process, w32_dmn_handle_from_entity(process)) && n->v[idx].vaddr == instruction_pointer)
                    {
                      hit_user_trap = 1;
                      user_trap_id = n->v[idx].id;
                      goto end_find_user_trap;
                    }
                  }
                }
                end_find_user_trap:;
              }
              
              //- rjf: check if trap is explicit in the actual code memory
              B32 hit_explicit_trap = 0;
              if(is_trap && !hit_user_trap)
              {
                U8 instruction_byte = 0;
                if(w32_dmn_process_read_struct(process->handle, instruction_pointer, &instruction_byte))
                {
                  hit_explicit_trap = (instruction_byte == 0xCC || instruction_byte == 0xCD);
                }
              }
              
              //- rjf: determine whether to roll back instruction pointer
              B32 should_do_rollback = (hit_user_trap || (is_trap && !hit_explicit_trap));
              
              //- rjf: roll back thread's instruction pointer
              if(should_do_rollback) ProfScope("roll back thread's instruction pointer")
              {
                switch(thread->arch)
                {
                  //- rjf: default, general path
                  default:
                  {
                    Temp temp = temp_begin(scratch.arena);
                    ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
                    U64 regs_block_size = arch_info->reg_block_size;
                    void *regs_block = push_array(scratch.arena, U8, regs_block_size);
                    if(w32_dmn_thread_read_reg_block(thread->arch, thread->handle, regs_block))
                    {
                      arch_reg_block_write_ip(arch_info, regs_block, instruction_pointer);
                      w32_dmn_thread_write_reg_block(thread->arch, thread->handle, regs_block);
                    }
                    temp_end(temp);
                  }break;
                  
                  //- rjf: x64 (fastpath)
                  case Arch_x64:
                  {
                    CONTEXT *ctx = 0;
                    U32 ctx_flags = W32_DMN_CTX_X64|W32_DMN_CTX_INTEL_CONTROL;
                    DWORD size = 0;
                    InitializeContext(0, ctx_flags, 0, &size);
                    if(GetLastError() == ERROR_INSUFFICIENT_BUFFER)
                    {
                      void *ctx_memory = push_array(scratch.arena, U8, size);
                      if(!InitializeContext(ctx_memory, ctx_flags, &ctx, &size))
                      {
                        ctx = 0;
                      }
                    }
                    if(!GetThreadContext(thread->handle, ctx))
                    {
                      ctx = 0;
                    }
                    if(ctx != 0)
                    {
                      U64 rip = ctx->Rip;
                      U64 new_rip = instruction_pointer;
                      ctx->Rip = new_rip;
                      SetThreadContext(thread->handle, ctx);
                    }
                  }break;
                }
              }
              
              //- rjf: not a user trap, not an explicit trap, then it's a trap that
              // this thread hit previously but has since skipped
              B32 hit_previous_trap = (is_trap && !hit_user_trap && !hit_explicit_trap);
              
              //- rjf: determine whether to skip this event
              B32 skip_event = (hit_previous_trap);
              
              //- rjf: generate event
              if(!skip_event)
              {
                // rjf: fill top-level info
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind    = DMN_EventKind_Exception;
                e->process = w32_dmn_handle_from_entity(process);
                e->thread  = w32_dmn_handle_from_entity(thread);
                e->code    = exception->ExceptionCode;
                e->flags   = exception->ExceptionFlags;
                e->instruction_pointer = (U64)exception->ExceptionAddress;
                e->user_data = user_trap_id;
                
                //- rjf: fill according to exception code
                switch(exception->ExceptionCode)
                {
                  //- rjf: fill breakpoint event info
                  case W32_DMN_EXCEPTION_BREAKPOINT:
                  {
                    DMN_EventKind report_event_kind = DMN_EventKind_Trap;
                    if(first_bp)
                    {
                      report_event_kind = DMN_EventKind_HandshakeComplete;
                    }
                    else if(hit_user_trap)
                    {
                      report_event_kind = DMN_EventKind_Breakpoint;
                    }
                    e->kind = report_event_kind;
                  }break;
                  
                  //- rjf: fill stack buffer overrun event info
                  case W32_DMN_EXCEPTION_STACK_BUFFER_OVERRUN:
                  {
                    e->kind = DMN_EventKind_Trap;
                    if(exception->ExceptionInformation[0] == W32_DMN_FAST_FAIL_CONTROL_INVALID_RETURN_ADDRESS)
                    {
                      // TODO(rjf): this is a shadow stack violation - this can imply that the spoof was hit.
                      // need to handle this correctly in the ctrl layer when stepping w/ a spoof set.
                      //
                      // @shadow_stack_step
                    }
                  }break;
                  
                  //- rjf: fill single-step event info
                  case W32_DMN_EXCEPTION_SINGLE_STEP:
                  {
                    e->kind = DMN_EventKind_SingleStep;
                    
                    // NOTE(rjf): data breakpoints are reported via single-steps
                    // over the instructions which caused the breakpoint to be
                    // hit - so if we have data breakpoints set, we need to
                    // check this thread's debug registers, to determine if this
                    // is a regular single-step or a data breakpoint hit.
                    {
                      // rjf: first determine the flagged trap index
                      U64 flagged_trap_idx = 0;
                      switch(thread->arch)
                      {
                        default:{NotImplemented;}break;
                        case Arch_x64:
                        {
                          X64_RegBlock regs = {0};
                          w32_dmn_thread_read_reg_block(thread->arch, thread->handle, &regs);
                          if(regs.dr6 & 0xF)
                          {
                            e->kind = DMN_EventKind_Breakpoint;
                            if(0){}
                            else if(regs.dr7 & (1ull<<0) && regs.dr6 & (1ull<<0)) { flagged_trap_idx = 0; e->address = regs.dr0; }
                            else if(regs.dr7 & (1ull<<2) && regs.dr6 & (1ull<<1)) { flagged_trap_idx = 1; e->address = regs.dr1; }
                            else if(regs.dr7 & (1ull<<4) && regs.dr6 & (1ull<<2)) { flagged_trap_idx = 2; e->address = regs.dr2; }
                            else if(regs.dr7 & (1ull<<8) && regs.dr6 & (1ull<<3)) { flagged_trap_idx = 3; e->address = regs.dr3; }
                          }
                        }break;
                      }
                      
                      // rjf: find the flagged trap task for this thread's process
                      W32_DMN_Entity *process = thread->parent;
                      DMN_FlaggedTrapTask *task = 0;
                      for(DMN_FlaggedTrapTask *t = first_flagged_trap_task; t != 0; t = t->next)
                      {
                        if(dmn_handle_match(t->process, w32_dmn_handle_from_entity(process)))
                        {
                          task = t;
                          break;
                        }
                      }
                      
                      // rjf: find the trap
                      DMN_Trap *trap = 0;
                      if(task != 0)
                      {
                        U64 trap_idx = 0;
                        for(DMN_TrapChunkNode *n = task->traps.first; n != 0; n = n->next)
                        {
                          for(U64 n_idx = 0; n_idx < n->count; n_idx += 1, trap_idx += 1)
                          {
                            if(trap_idx == flagged_trap_idx)
                            {
                              trap = &n->v[n_idx];
                              goto break_search_for_flagged_trap;
                            }
                          }
                        }
                        break_search_for_flagged_trap:;
                      }
                      
                      // rjf: fill event based on trap
                      if(trap != 0)
                      {
                        e->user_data = trap->id;
                      }
                    }
                  }break;
                  
                  //- rjf: fill throw info
                  case W32_DMN_EXCEPTION_THROW:
                  {
                    U64 exception_sp = 0;
                    U64 exception_ip = 0;
                    if(exception->NumberParameters >= 3)
                    {
                      exception_sp = (U64)exception->ExceptionInformation[1];
                      exception_ip = (U64)exception->ExceptionInformation[2];
                    }
                    e->stack_pointer = exception_sp;
                    e->exception_kind = DMN_ExceptionKind_CppThrow;
                    e->exception_repeated = (edi->dwFirstChance == 0);
                    w32_dmn_shared->exception_not_handled = (edi->dwFirstChance != 0);
                  }break;
                  
                  //- rjf: fill access violation info
                  case W32_DMN_EXCEPTION_ACCESS_VIOLATION:
                  case W32_DMN_EXCEPTION_IN_PAGE_ERROR:
                  {
                    U64 exception_address = 0;
                    DMN_ExceptionKind exception_kind = DMN_ExceptionKind_Null;
                    if(exception->NumberParameters >= 2)
                    {
                      switch(exception->ExceptionInformation[0])
                      {
                        case 0: exception_kind = DMN_ExceptionKind_MemoryRead;    break;
                        case 1: exception_kind = DMN_ExceptionKind_MemoryWrite;   break;
                        case 8: exception_kind = DMN_ExceptionKind_MemoryExecute; break;
                      }
                      exception_address = exception->ExceptionInformation[1];
                    }
                    e->address = exception_address;
                    e->exception_kind = exception_kind;
                    e->exception_repeated = (edi->dwFirstChance == 0);
                    w32_dmn_shared->exception_not_handled = (edi->dwFirstChance != 0);
                  }break;
                  
                  //- rjf: fill set-thread-name info
                  case W32_DMN_EXCEPTION_SET_THREAD_NAME:
                  if(exception->NumberParameters >= 2)
                  {
                    U64 thread_name_address = exception->ExceptionInformation[1];
                    W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
                    String8List thread_name_strings = {0};
                    {
                      U64 read_addr = thread_name_address;
                      U64 total_string_size = 0;
                      for(;total_string_size < KB(4);)
                      {
                        U8 *buffer = push_array(scratch.arena, U8, 256);
                        B32 good_read = w32_dmn_process_read(process->handle, r1u64(read_addr, read_addr+256), buffer);
                        if(good_read)
                        {
                          U64 size = 256;
                          for(U64 idx = 0; idx < 256; idx += 1)
                          {
                            if(buffer[idx] == 0)
                            {
                              size = idx;
                              break;
                            }
                          }
                          String8 string_part = str8(buffer, size);
                          str8_list_push(scratch.arena, &thread_name_strings, string_part);
                          total_string_size += size;
                          read_addr += size;
                          if(size < 256)
                          {
                            break;
                          }
                        }
                        else
                        {
                          break;
                        }
                      }
                    }
                    e->kind = DMN_EventKind_SetThreadName;
                    e->string = str8_list_join(arena, &thread_name_strings, 0);
                    if(exception->NumberParameters > 2)
                    {
                      e->code = exception->ExceptionInformation[2];
                    }
                  }break;
                  
                  //- rjf: fill set-thread-color info
                  case W32_DMN_EXCEPTION_RADDBG_SET_THREAD_COLOR:
                  {
                    e->kind = DMN_EventKind_SetThreadColor;
                    e->code = exception->ExceptionInformation[0];
                    e->user_data = exception->ExceptionInformation[1];
                  }break;
                  
                  //- rjf: fill set-data-breakpoint info
                  case W32_DMN_EXCEPTION_RADDBG_SET_BREAKPOINT:
                  {
                    U64 vaddr = exception->ExceptionInformation[0];
                    U64 size  = exception->ExceptionInformation[1];
                    U64 read  = exception->ExceptionInformation[2];
                    U64 write = exception->ExceptionInformation[3];
                    U64 exec  = exception->ExceptionInformation[4];
                    U64 set   = exception->ExceptionInformation[5];
                    e->kind = set ? DMN_EventKind_SetBreakpoint : DMN_EventKind_UnsetBreakpoint;
                    e->address = vaddr;
                    e->size    = size;
                    if(read)  { e->flags |= DMN_TrapFlag_BreakOnRead; }
                    if(write) { e->flags |= DMN_TrapFlag_BreakOnWrite; }
                    if(exec)  { e->flags |= DMN_TrapFlag_BreakOnExecute; }
                  }break;
                  
                  //- rjf: fill set-vaddr-range-note info
                  case W32_DMN_EXCEPTION_RADDBG_SET_VADDR_RANGE_NOTE:
                  {
                    U64 vaddr      = exception->ExceptionInformation[0];
                    U64 size       = exception->ExceptionInformation[1];
                    U64 name_vaddr = exception->ExceptionInformation[2];
                    U64 name_size  = exception->ExceptionInformation[3];
                    U8 *name_buffer = push_array(arena, U8, name_size);
                    w32_dmn_process_read(process->handle, r1u64(name_vaddr, name_vaddr+name_size), name_buffer), 
                    e->kind = DMN_EventKind_SetVAddrRangeNote;
                    e->address = vaddr;
                    e->size    = size;
                    e->string  = str8(name_buffer, name_size);
                  }break;
                  
                  //- rjf: fill load-library info
                  case W32_DMN_EXCEPTION_RADDBG_LOAD_MODULE:
                  {
                    // rjf: unpack parameters
                    U64 vaddr          = exception->ExceptionInformation[0];
                    U64 size           = exception->ExceptionInformation[1];
                    U64 name_vaddr     = exception->ExceptionInformation[2];
                    U64 dbg_path_vaddr = exception->ExceptionInformation[3];
                    
                    // rjf: parse module info
                    W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
                    DMN_ModuleInfo *module_info = w32_dmn_module_info_from_process_module(arena, process->handle, 0, vaddr, name_vaddr, 0, 0, dbg_path_vaddr);
                    
                    // rjf: create module entity
                    W32_DMN_Entity *module = w32_dmn_entity_alloc(process, W32_DMN_EntityKind_Module, vaddr);
                    {
                      module->handle                         = 0;
                      module->arch                           = process->arch;
                      module->module.vaddr_range             = r1u64(vaddr, vaddr + Max(module_info->vsize, size));
                      module->module.address_of_name_pointer = name_vaddr;
                      module->module.name_is_unicode         = 0;
                    }
                    
                    // rjf: fill event
                    e->kind        = DMN_EventKind_LoadModule;
                    e->process     = w32_dmn_handle_from_entity(process);
                    e->module      = w32_dmn_handle_from_entity(module);
                    e->arch        = module_info->arch;
                    e->address     = vaddr;
                    e->size        = Max(module_info->vsize, size);
                    e->string      = module_info->module_path;
                    e->module_info = module_info;
                  }break;
                  
                  //- rjf: unhandled exception case
                  default:
                  {
                    e->exception_repeated = (edi->dwFirstChance == 0);
                    w32_dmn_shared->exception_not_handled = (edi->dwFirstChance != 0);
                  }break;
                }
              }
            }break;
            
            //////////////////////
            //- rjf: output debug string was gathered
            //
            case OUTPUT_DEBUG_STRING_EVENT:
            {
              // rjf: unpack event
              W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
              W32_DMN_Entity *thread = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Thread, evt.dwThreadId);
              DMN_Handle process_handle = w32_dmn_handle_from_entity(process);
              DMN_Handle thread_handle = w32_dmn_handle_from_entity(thread);
              U64 string_address = (U64)evt.u.DebugString.lpDebugStringData;
              U64 string_size = (U64)evt.u.DebugString.nDebugStringLength;
              
              // rjf: read memory
              U8 *buffer = push_array_no_zero(scratch.arena, U8, string_size + 1);
              w32_dmn_process_read(process->handle, r1u64(string_address, string_address+string_size), buffer);
              buffer[string_size] = 0;
              
              // rjf: extract into string
              String8 debug_string = str8(buffer, string_size);
              if(debug_string.size != 0 && buffer[string_size-1] == 0)
              {
                debug_string.size -= 1;
              }
              
              // rjf: complete last debug string event, if we need to
              if(debug_strings_event != 0 && !dmn_handle_match(process_handle, debug_strings_event->process))
              {
                String8 debug_strings_joined = str8_list_join(arena, &debug_strings, 0);
                debug_strings_event->string = debug_strings_joined;
                debug_strings_event = 0;
                MemoryZeroStruct(&debug_strings);
              }
              
              // rjf: make debug string event if we need one
              if(debug_strings_event == 0)
              {
                debug_strings_event = dmn_event_list_push(arena, &events);
                debug_strings_event->kind = DMN_EventKind_DebugString;
                debug_strings_event->process = process_handle;
                debug_strings_event->thread  = thread_handle;
              }
              
              // rjf: push into debug strings
              str8_list_push(scratch.arena, &debug_strings, debug_string);
              keep_going = 1;
              
              // rjf: exit loop, given sufficient amount of text
              if(debug_strings.total_size >= KB(4))
              {
                keep_going = 0;
              }
            }break;
            
            //////////////////////
            //- rjf: a "rip event" - a "system debugging error".
            //
            case RIP_EVENT:
            {
              W32_DMN_Entity *process = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Process, evt.dwProcessId);
              W32_DMN_Entity *thread = w32_dmn_entity_from_kind_id(W32_DMN_EntityKind_Thread, evt.dwThreadId);
              DMN_Event *e = dmn_event_list_push(arena, &events);
              e->kind    = DMN_EventKind_Exception;
              e->process = w32_dmn_handle_from_entity(process);
              e->thread  = w32_dmn_handle_from_entity(thread);
            }break;
            
            //////////////////////
            //- rjf: default case - some kind of debugging event that we don't currently consume.
            //
            default:
            {
              NoOp;
            }break;
          }
        }
        
        ////////////////////////
        //- rjf: loop again if we did not generate any usable events.
        //
        if(!keep_going && events.count == 0 && debug_strings.total_size == 0)
        {
          keep_going = 1;
        }
        
        ////////////////////////
        //- rjf: exit loop after a little while, so we keep pumping e.g. debug strings
        //
        if(now_time_us() >= begin_time+100000 && debug_strings.total_size != 0)
        {
          keep_going = 0;
        }
      }
      
      ////////////////////////
      //- rjf: send out event for any remaining debug strings
      //
      if(debug_strings.total_size != 0 && debug_strings_event != 0)
      {
        String8 debug_strings_joined = str8_list_join(arena, &debug_strings, 0);
        debug_strings_event->string = debug_strings_joined;
      }
      
      ////////////////////////
      //- rjf: suspend threads which ran
      //
      ProfScope("suspend threads which ran")
      {
        for(W32_DMN_EntityNode *n = first_ran_thread; n != 0; n = n->next)
        {
          W32_DMN_Entity *thread = n->v;
          if(thread->kind != W32_DMN_EntityKind_Thread)
          {
            continue;
          }
          DWORD suspend_result = SuspendThread(thread->handle);
          switch(suspend_result)
          {
            case 0xffffffffu:
            {
              // TODO(rjf): error - unknown cause. need to do do GetLastError, FormatMessage
              //
              // NOTE(rjf): this can happen when the event is EXIT_THREAD_DEBUG_EVENT
              // or EXIT_PROCESS_DEBUG_EVENT. after such an event, SuspendThread
              // gives error code 5 (access denied). this has no adverse effects, but
              // if we want to start reporting errors we should take care to avoid
              // calling SuspendThread in that case.
            }break;
            default:
            {
              DWORD desired_counter = 1;
              DWORD current_counter = suspend_result + 1;
              if(current_counter != desired_counter)
              {
                // NOTE(rjf): Warning. We've suspended to something higher than 1.
                // In this case, it means the user probably created the thread in
                // a suspended state, or they called SuspendThread.
              }
            }break;
          }
        }
      }
      
      ////////////////////////
      //- rjf: gather new thread-names
      //
      ProfScope("gather new thread names") if(w32_dmn_GetThreadDescription != 0)
      {
        for(W32_DMN_Entity *process = w32_dmn_shared->entities_base->first;
            process != &w32_dmn_entity_nil;
            process = process->next)
        {
          if(process->kind != W32_DMN_EntityKind_Process) { continue; }
          for(W32_DMN_Entity *thread = process->first;
              thread != &w32_dmn_entity_nil;
              thread = thread->next)
          {
            if(thread->kind != W32_DMN_EntityKind_Thread) { continue; }
            if(thread->thread.last_name_hash == 0 ||
               thread->thread.name_gather_time_us+1000000 <= now_time_us())
            {
              String8 name = {0};
              {
                WCHAR *thread_name_w = 0;
                HRESULT hr = w32_dmn_GetThreadDescription(thread->handle, &thread_name_w);
                if(SUCCEEDED(hr))
                {
                  name = str8_from_16(scratch.arena, str16_cstring((U16 *)thread_name_w));
                  LocalFree(thread_name_w);
                }
              }
              U64 name_hash = u64_hash_from_str8(name);
              if(name.size != 0 && name_hash != thread->thread.last_name_hash)
              {
                DMN_Event *e = dmn_event_list_push(arena, &events);
                e->kind    = DMN_EventKind_SetThreadName;
                e->process = w32_dmn_handle_from_entity(process);
                e->thread  = w32_dmn_handle_from_entity(thread);
                e->string  = push_str8_copy(arena, name);
              }
              thread->thread.name_gather_time_us = now_time_us();
              thread->thread.last_name_hash = name_hash;
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: restore original memory at trap locations
      //
      ProfScope("restore original memory at trap locations")
      {
        U64 trap_idx = 0;
        for(DMN_TrapChunkNode *n = ctrls->traps.first; n != 0; n = n->next)
        {
          for(U64 n_idx = 0; n_idx < n->count; n_idx += 1, trap_idx += 1)
          {
            DMN_Trap *trap = n->v+n_idx;
            if(trap->flags == 0)
            {
              U8 og_byte = trap_swap_bytes[trap_idx];
              if(og_byte != 0xCC)
              {
                dmn_process_write(trap->process, r1u64(trap->vaddr, trap->vaddr+1), &og_byte);
              }
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: clear all debug register states, for flagged-traps
      //
      ProfScope("clear all debug register states, for flagged-traps")
      {
        for(DMN_FlaggedTrapTask *t = first_flagged_trap_task; t != 0; t = t->next)
        {
          DMN_Handle process = t->process;
          W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
          for(W32_DMN_Entity *child = process_entity->first;
              child != &w32_dmn_entity_nil;
              child = child->next)
          {
            if(child->kind == W32_DMN_EntityKind_Thread)
            {
              switch(child->arch)
              {
                default:{}break;
                
                //- rjf: x64
                case Arch_x64:
                {
                  X64_RegBlock regs = {0};
                  w32_dmn_thread_read_reg_block(child->arch, child->handle, &regs);
                  regs.dr7 = 0;
                  w32_dmn_thread_write_reg_block(child->arch, child->handle, &regs);
                }break;
              }
            }
          }
        }
      }
      
      //////////////////////////
      //- rjf: unset single step bit
      //
      if(!dmn_handle_match(ctrls->single_step_thread, dmn_handle_zero())) ProfScope("unset single step bit")
      {
        W32_DMN_Entity *thread = w32_dmn_entity_from_handle(ctrls->single_step_thread);
        Arch arch = thread->arch;
        switch(arch)
        {
          //- rjf: unimplemented win32/arch combos
          case Arch_Null:
          case Arch_COUNT:
          {}break;
          case Arch_arm64:
          case Arch_arm32:
          case Arch_x86:
          {NotImplemented;}break;
          
          case Arch_x64:
          {
            if(!GetThreadContext(thread->handle, single_step_thread_ctx))
            {
              single_step_thread_ctx = 0;
            }
            if(single_step_thread_ctx != 0)
            {
              U64 rflags = single_step_thread_ctx->EFlags|0x2;
              U64 new_rflags = rflags & ~X64_RFlag_Trap;
              single_step_thread_ctx->EFlags = new_rflags;
              SetThreadContext(thread->handle, single_step_thread_ctx);
            }
          }break;
        }
      }
      
      scratch_end(scratch);
    }break;
    
    ////////////////////////////
    //- rjf: produce debug events from queued up detached processes
    //
    case W32_DMN_EventGenPath_DetachProcesses:
    {
      for(DMN_HandleNode *n = w32_dmn_shared->detach_processes.first; n != 0; n = n->next)
      {
        W32_DMN_Entity *process = w32_dmn_entity_from_handle(n->v);
        
        // rjf: push exit thread events
        for(W32_DMN_Entity *child = process->first; child != &w32_dmn_entity_nil; child = child->next)
        {
          if(child->kind == W32_DMN_EntityKind_Thread)
          {
            DMN_Event *e = dmn_event_list_push(arena, &events);
            e->kind    = DMN_EventKind_ExitThread;
            e->process = w32_dmn_handle_from_entity(process);
            e->thread  = w32_dmn_handle_from_entity(child);
          }
        }
        
        // rjf: push unload module events
        for(W32_DMN_Entity *child = process->first; child != &w32_dmn_entity_nil; child = child->next)
        {
          if(child->kind == W32_DMN_EntityKind_Module)
          {
            DMN_Event *e = dmn_event_list_push(arena, &events);
            e->kind    = DMN_EventKind_UnloadModule;
            e->process = w32_dmn_handle_from_entity(process);
            e->module  = w32_dmn_handle_from_entity(child);
          }
        }
        
        // rjf: push exit process event
        {
          DMN_Event *e = dmn_event_list_push(arena, &events);
          e->kind    = DMN_EventKind_ExitProcess;
          e->process = w32_dmn_handle_from_entity(process);
        }
        
        // rjf: free process
        w32_dmn_entity_release(process);
      }
      
      // rjf: reset queued up detached processes
      MemoryZeroStruct(&w32_dmn_shared->detach_processes);
      arena_clear(w32_dmn_shared->detach_arena);
    }break;
  }
  
  return events;
}

////////////////////////////////
//~ rjf: @dmn_os_hooks Halting (Implemented Per-OS)

internal B32
dmn_halt(U64 code, U64 user_data)
{
  B32 result = 0;
  if(dmn_handle_match(dmn_handle_zero(), w32_dmn_shared->halter_process))
  {
    W32_DMN_Entity *process = &w32_dmn_entity_nil;
    for(W32_DMN_Entity *entity = w32_dmn_shared->entities_base->first;
        entity != &w32_dmn_entity_nil;
        entity = entity->next)
    {
      if(entity->kind == W32_DMN_EntityKind_Process)
      {
        process = entity;
        break;
      }
    }
    if(process != &w32_dmn_entity_nil)
    {
      w32_dmn_shared->halter_process = w32_dmn_handle_from_entity(process);
      W32_DMN_InjectedBreak injection = {code, user_data};
      U64 data_injection_address = process->proc.injection_address + W32_DMN_INJECTED_CODE_SIZE;
      w32_dmn_process_write_struct(process->handle, data_injection_address, &injection);
      w32_dmn_shared->halter_tid = w32_dmn_inject_thread(process->handle, process->proc.injection_address);
      result = 1;
    }
  }
  return result;
}

////////////////////////////////
//~ rjf: @dmn_os_hooks Introspection Functions (Implemented Per-OS)

//- rjf: non-blocking-control-thread access barriers

internal B32
dmn_access_open(void)
{
  B32 result = 0;
  if(w32_dmn_ctrl_thread)
  {
    result = 1;
  }
  else
  {
    mutex_take(w32_dmn_shared->access_mutex);
    result = !w32_dmn_shared->access_run_state;
  }
  return result;
}

internal void
dmn_access_close(void)
{
  if(!w32_dmn_ctrl_thread)
  {
    mutex_drop(w32_dmn_shared->access_mutex);
  }
}

//- rjf: processes

internal U64
dmn_process_memory_reserve(DMN_Handle process, U64 vaddr, U64 size)
{
  U64 result = 0;
  DMN_AccessScope
  {
    W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
    result = (U64)VirtualAllocEx(process_entity->handle, (void *)vaddr, size, MEM_RESERVE, PAGE_READWRITE);
    if(result == 0)
    {
      result = (U64)VirtualAllocEx(process_entity->handle, 0, size, MEM_RESERVE, PAGE_READWRITE);
    }
  }
  return result;
}

internal void
dmn_process_memory_commit(DMN_Handle process, U64 vaddr, U64 size)
{
  DMN_AccessScope
  {
    W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
    (U64)VirtualAllocEx(process_entity->handle, (void *)vaddr, size, MEM_COMMIT, PAGE_READWRITE);
  }
}

internal void
dmn_process_memory_decommit(DMN_Handle process, U64 vaddr, U64 size)
{
  DMN_AccessScope
  {
    W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
    VirtualFreeEx(process_entity->handle, (void *)vaddr, size, MEM_DECOMMIT);
  }
}

internal void
dmn_process_memory_release(DMN_Handle process, U64 vaddr, U64 size)
{
  DMN_AccessScope
  {
    W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
    VirtualFreeEx(process_entity->handle, (void *)vaddr, 0, MEM_RELEASE);
  }
}

internal void
dmn_process_memory_protect(DMN_Handle process, U64 vaddr, U64 size, AccessFlags flags)
{
  DMN_AccessScope
  {
    W32_DMN_Entity *process_entity = w32_dmn_entity_from_handle(process);
    DWORD old_flags = 0;
    DWORD new_flags = PAGE_NOACCESS;
    switch(flags)
    {
      default:{}break;
      case AccessFlag_Execute:{new_flags = PAGE_EXECUTE;}break;
      case AccessFlag_Execute|AccessFlag_Read:{new_flags = PAGE_EXECUTE_READ;}break;
      case AccessFlag_Execute|AccessFlag_Read|AccessFlag_Write:{new_flags = PAGE_EXECUTE_READWRITE;}break;
      case AccessFlag_Read:{new_flags = PAGE_READONLY;}break;
      case AccessFlag_Read|AccessFlag_Write:{new_flags = PAGE_READWRITE;}break;
    }
    VirtualProtectEx(process_entity->handle, (void *)vaddr, size, new_flags, &old_flags);
  }
}

internal U64
dmn_process_read(DMN_Handle process, Rng1U64 range, void *dst)
{
  U64 result = 0;
  DMN_AccessScope
  {
    W32_DMN_Entity *entity = w32_dmn_entity_from_handle(process);
    result = w32_dmn_process_read(entity->handle, range, dst);
  }
  return result;
}

internal B32
dmn_process_write(DMN_Handle process, Rng1U64 range, void *src)
{
  B32 result = 0;
  DMN_AccessScope
  {
    W32_DMN_Entity *entity = w32_dmn_entity_from_handle(process);
    result = w32_dmn_process_write(entity->handle, range, src);
  }
  return result;
}

//- rjf: threads

internal B32
dmn_thread_read_reg_block(DMN_Handle handle, void *reg_block)
{
  B32 result = 0;
  DMN_AccessScope
  {
    W32_DMN_Entity *thread = w32_dmn_entity_from_handle(handle);
    result = w32_dmn_thread_read_reg_block(thread->arch, thread->handle, reg_block);
  }
  return result;
}

internal B32
dmn_thread_write_reg_block(DMN_Handle handle, void *reg_block)
{
  B32 result = 0;
  DMN_AccessScope
  {
    W32_DMN_Entity *thread = w32_dmn_entity_from_handle(handle);
    result = w32_dmn_thread_write_reg_block(thread->arch, thread->handle, reg_block);
  }
  return result;
}

internal B32
dmn_thread_get_module_tls_vaddr(DMN_Handle thread_handle, DMN_Handle module_handle, U64 *vaddr_out)
{
  B32 result = 0;
  DMN_AccessScope
  {
    W32_DMN_Entity *thread = w32_dmn_entity_from_handle(thread_handle);
    W32_DMN_Entity *process = thread->parent;
    W32_DMN_Entity *module = w32_dmn_entity_from_handle(module_handle);
    Arch arch = thread->arch;
    U64 addr_size = byte_size_from_arch(arch);
    U64 tls_vaddr = w32_dmn_thread_tls_root_vaddr_from_tlb_vaddr(arch, thread->thread.thread_local_base);
    U64 tls_addr_array_vaddr = 0;
    if(w32_dmn_process_read_struct(process->handle, tls_vaddr, &tls_addr_array_vaddr) == addr_size)
    {
      U64 tls_ptr_vaddr = tls_addr_array_vaddr + module->module.tls_index*addr_size;
      if(w32_dmn_process_read_struct(process->handle, tls_ptr_vaddr, vaddr_out) == addr_size)
      {
        result = 1;
      }
    }
  }
  return result;
}

//- rjf: system process listing

internal void
dmn_process_iter_begin(DMN_ProcessIter *iter)
{
  MemoryZeroStruct(iter);
  iter->v[0] = (U64)CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
}

internal B32
dmn_process_iter_next(Arena *arena, DMN_ProcessIter *iter, DMN_ProcessInfo *info_out)
{
  B32 result = 0;
  
  //- rjf: get the next process entry
  PROCESSENTRY32W process_entry = {sizeof(process_entry)};
  HANDLE snapshot = (HANDLE)iter->v[0];
  if(iter->v[1] == 0)
  {
    if(Process32FirstW(snapshot, &process_entry))
    {
      result = 1;
    }
  }
  else
  {
    if(Process32NextW(snapshot, &process_entry))
    {
      result = 1;
    }
  }
  
  //- rjf: increment counter
  iter->v[1] += 1;
  
  //- rjf: convert to process info
  if(result)
  {
    info_out->name = str8_from_16(arena, str16_cstring((U16*)process_entry.szExeFile));
    info_out->pid = (U32)process_entry.th32ProcessID;
  }
  
  return result;
}

internal void
dmn_process_iter_end(DMN_ProcessIter *iter)
{
  CloseHandle((HANDLE)iter->v[0]);
  MemoryZeroStruct(iter);
}
