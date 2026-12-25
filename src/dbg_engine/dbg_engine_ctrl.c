// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ rjf: Basic Type Functions

internal U64
d_hash_from_handle(D_Handle handle)
{
  U64 buf[] = {handle.server_id, handle.controller_kind, handle.control_id};
  U64 hash = u64_hash_from_str8(str8_struct(&handle));
  return hash;
}

internal D_EventCause
d_event_cause_from_dmn_event_kind(DMN_EventKind event_kind)
{
  D_EventCause cause = D_EventCause_Null;
  switch(event_kind)
  {
    default:{}break;
    case DMN_EventKind_Error:    {cause = D_EventCause_Error;}break;
    case DMN_EventKind_Exception:{cause = D_EventCause_InterruptedByException;}break;
    case DMN_EventKind_Trap:     {cause = D_EventCause_InterruptedByTrap;}break;
    case DMN_EventKind_Halt:     {cause = D_EventCause_InterruptedByHalt;}break;
  }
  return cause;
}

internal D_ExceptionKind
d_exception_kind_from_dmn(DMN_ExceptionKind kind)
{
  D_ExceptionKind result = D_ExceptionKind_Null;
  switch(kind)
  {
    default:{}break;
    case DMN_ExceptionKind_MemoryRead:    {result = D_ExceptionKind_MemoryRead;}break;
    case DMN_ExceptionKind_MemoryWrite:   {result = D_ExceptionKind_MemoryWrite;}break;
    case DMN_ExceptionKind_MemoryExecute: {result = D_ExceptionKind_MemoryExecute;}break;
    case DMN_ExceptionKind_CppThrow:      {result = D_ExceptionKind_CppThrow;}break;
  }
  return result;
}

internal String8
d_string_from_event_kind(D_EventKind kind)
{
  String8 result = {0};
  switch(kind)
  {
    default:{}break;
    case D_EventKind_Null:                              { result = str8_lit("Null");}break;
    case D_EventKind_Error:                             { result = str8_lit("Error");}break;
    case D_EventKind_Started:                           { result = str8_lit("Started");}break;
    case D_EventKind_Stopped:                           { result = str8_lit("Stopped");}break;
    case D_EventKind_NewProc:                           { result = str8_lit("NewProc");}break;
    case D_EventKind_NewThread:                         { result = str8_lit("NewThread");}break;
    case D_EventKind_NewModule:                         { result = str8_lit("NewModule");}break;
    case D_EventKind_EndProc:                           { result = str8_lit("EndProc");}break;
    case D_EventKind_EndThread:                         { result = str8_lit("EndThread");}break;
    case D_EventKind_EndModule:                         { result = str8_lit("EndModule");}break;
    case D_EventKind_ModuleDebugInfoPathChange:         { result = str8_lit("ModuleDebugInfoPathChange");}break;
    case D_EventKind_DebugString:                       { result = str8_lit("DebugString");}break;
    case D_EventKind_ThreadName:                        { result = str8_lit("ThreadName");}break;
    case D_EventKind_MemReserve:                        { result = str8_lit("MemReserve");}break;
    case D_EventKind_MemCommit:                         { result = str8_lit("MemCommit");}break;
    case D_EventKind_MemDecommit:                       { result = str8_lit("MemDecommit");}break;
    case D_EventKind_MemRelease:                        { result = str8_lit("MemRelease");}break;
  }
  return result;
}

internal String8
d_string_from_msg_kind(D_MsgKind kind)
{
  String8 result = {0};
  switch(kind)
  {
    default:{}break;
    case D_MsgKind_Launch:                    {result = str8_lit("Launch");}break;
    case D_MsgKind_Attach:                    {result = str8_lit("Attach");}break;
    case D_MsgKind_OpenCrashDump:             {result = str8_lit("OpenCrashDump");}break;
    case D_MsgKind_Kill:                      {result = str8_lit("Kill");}break;
    case D_MsgKind_KillAll:                   {result = str8_lit("KillAll");}break;
    case D_MsgKind_Detach:                    {result = str8_lit("Detach");}break;
    case D_MsgKind_Run:                       {result = str8_lit("Run");}break;
    case D_MsgKind_SingleStep:                {result = str8_lit("SingleStep");}break;
    case D_MsgKind_SetUserEntryPoints:        {result = str8_lit("SetUserEntryPoints");}break;
    case D_MsgKind_SetModuleDebugInfoPath:    {result = str8_lit("SetModuleDebugInfoPath");}break;
  }
  return result;
}

internal D_EntityKind
d_entity_kind_from_string(String8 string)
{
  D_EntityKind result = D_EntityKind_Null;
  for EachNonZeroEnumVal(D_EntityKind, k)
  {
    if(str8_match(d_entity_kind_code_name_table[k], string, 0))
    {
      result = k;
      break;
    }
  }
  return result;
}

internal DMN_TrapFlags
d_dmn_trap_flags_from_breakpoint_flags(D_BreakpointFlags flags)
{
  DMN_TrapFlags result = 0;
  if(flags & D_BreakpointFlag_BreakOnWrite)    { result |= DMN_TrapFlag_BreakOnWrite; }
  if(flags & D_BreakpointFlag_BreakOnRead)     { result |= DMN_TrapFlag_BreakOnRead; }
  if(flags & D_BreakpointFlag_BreakOnExecute)  { result |= DMN_TrapFlag_BreakOnExecute; }
  return result;
}

internal D_BreakpointFlags
d_breakpoint_flags_from_dmn_trap_flags(DMN_TrapFlags flags)
{
  D_BreakpointFlags result = 0;
  if(flags & DMN_TrapFlag_BreakOnWrite)    { result |= D_BreakpointFlag_BreakOnWrite; }
  if(flags & DMN_TrapFlag_BreakOnRead)     { result |= D_BreakpointFlag_BreakOnRead; }
  if(flags & DMN_TrapFlag_BreakOnExecute)  { result |= D_BreakpointFlag_BreakOnExecute; }
  return result;
}

////////////////////////////////
//~ rjf: Machine/Handle Pair Type Functions

internal D_Handle
d_handle_zero(void)
{
  D_Handle handle = {0};
  return handle;
}

internal B32
d_handle_match(D_Handle a, D_Handle b)
{
  B32 result = MemoryMatchStruct(&a, &b);
  return result;
}

internal void
d_handle_list_push(Arena *arena, D_HandleList *list, D_Handle handle)
{
  D_HandleNode *n = push_array(arena, D_HandleNode, 1);
  n->v = handle;
  SLLQueuePush(list->first, list->last, n);
  list->count += 1;
}

internal D_HandleList
d_handle_list_copy(Arena *arena, D_HandleList *src)
{
  D_HandleList dst = {0};
  for(D_HandleNode *n = src->first; n != 0; n = n->next)
  {
    d_handle_list_push(arena, &dst, n->v);
  }
  return dst;
}

internal D_HandleArray
d_handle_array_from_list(Arena  *arena, D_HandleList *src)
{
  D_HandleArray array = {0};
  array.count = src->count;
  array.v = push_array_no_zero(arena, D_Handle, array.count);
  {
    U64 idx = 0;
    for(D_HandleNode *n = src->first; n != 0; n = n->next, idx += 1)
    {
      array.v[idx] = n->v;
    }
  }
  return array;
}

internal String8
d_string_from_handle(Arena *arena, D_Handle handle)
{
  String8 result = str8f(arena, "$%x$%x$%I64x", handle.server_id, handle.controller_kind, handle.control_id);
  return result;
}

internal D_Handle
d_handle_from_string(String8 string)
{
  D_Handle handle = {0};
  {
    Temp scratch = scratch_begin(0, 0);
    U8 split = '$';
    String8List parts = str8_split(scratch.arena, string, &split, 1, 0);
    if(parts.first && parts.first->next && parts.first->next->next)
    {
      D_ServerID server_id = (U32)u64_from_str8(parts.first->string, 16);
      D_ControllerKind controller_kind = (U32)u64_from_str8(parts.first->next->string, 16);
      U64 control_id = u64_from_str8(parts.first->next->next->string, 16);
      handle.server_id = server_id;
      handle.controller_kind = controller_kind;
      handle.control_id = control_id;
    }
    scratch_end(scratch);
  }
  return handle;
}

internal DMN_Handle
d_dmn_from_handle(D_Handle handle)
{
  DMN_Handle result = {0};
  if(handle.controller_kind == D_ControllerKind_Demon)
  {
    result.u64[0] = handle.control_id;
  }
  return result;
}

internal D_Handle
d_handle_from_dmn(D_ServerID server_id, DMN_Handle handle)
{
  D_Handle result = {0};
  {
    result.server_id = server_id;
    result.controller_kind = D_ControllerKind_Demon;
    result.control_id = handle.u64[0];
  }
  return result;
}

internal D_Handle
d_dump_handle_make(D_ServerID server_id, U64 id)
{
  D_Handle result = {0};
  {
    result.server_id = server_id;
    result.controller_kind = D_ControllerKind_Dump;
    result.control_id = id;
  }
  return result;
}

internal D_Handle
d_handle_from_server_id(D_ServerID server_id)
{
  D_Handle handle = {0};
  {
    handle.server_id = server_id;
  }
  return handle;
}

////////////////////////////////
//~ rjf: Trap Type Functions

internal void
d_trap_list_push(Arena *arena, D_TrapList *list, D_Trap *trap)
{
  D_TrapNode *node = push_array(arena, D_TrapNode, 1);
  MemoryCopyStruct(&node->v, trap);
  SLLQueuePush(list->first, list->last, node);
  list->count += 1;
}

internal D_TrapList
d_trap_list_copy(Arena *arena, D_TrapList *src)
{
  D_TrapList dst = {0};
  for(D_TrapNode *src_n = src->first; src_n != 0; src_n = src_n->next)
  {
    d_trap_list_push(arena, &dst, &src_n->v);
  }
  return dst;
}

////////////////////////////////
//~ rjf: User Breakpoint Type Functions

internal void
d_breakpoint_list_push(Arena *arena, D_BreakpointList *list, D_Breakpoint *bp)
{
  D_BreakpointNode *n = push_array(arena, D_BreakpointNode, 1);
  MemoryCopyStruct(&n->v, bp);
  SLLQueuePush(list->first, list->last, n);
  list->count += 1;
}

internal D_BreakpointList
d_breakpoint_list_copy(Arena *arena, D_BreakpointList *src)
{
  D_BreakpointList dst = {0};
  for(D_BreakpointNode *src_n = src->first; src_n != 0; src_n = src_n->next)
  {
    D_Breakpoint dst_bp = zero_struct;
    MemoryCopyStruct(&dst_bp, &src_n->v);
    dst_bp.file_path  = str8_copy(arena, src_n->v.file_path);
    dst_bp.vaddr_expr = str8_copy(arena, src_n->v.vaddr_expr);
    dst_bp.condition  = str8_copy(arena, src_n->v.condition);
    d_breakpoint_list_push(arena, &dst, &dst_bp);
  }
  return dst;
}

////////////////////////////////
//~ rjf: Message Type Functions

//- rjf: deep copying

internal void
d_msg_deep_copy(Arena *arena, D_Msg *dst, D_Msg *src)
{
  MemoryCopyStruct(dst, src);
  dst->path                 = str8_copy(arena, src->path);
  dst->entry_points         = str8_list_copy(arena, &src->entry_points);
  dst->cmd_line_string_list = str8_list_copy(arena, &src->cmd_line_string_list);
  dst->env_string_list      = str8_list_copy(arena, &src->env_string_list);
  dst->traps                = d_trap_list_copy(arena, &src->traps);
  dst->user_bps             = d_breakpoint_list_copy(arena, &src->user_bps);
}

//- rjf: list building

internal D_Msg *
d_msg_list_push(Arena *arena, D_MsgList *list)
{
  D_MsgNode *n = push_array(arena, D_MsgNode, 1);
  SLLQueuePush(list->first, list->last, n);
  list->count += 1;
  D_Msg *msg = &n->v;
  return msg;
}

internal D_MsgList
d_msg_list_deep_copy(Arena *arena, D_MsgList *src)
{
  D_MsgList dst = {0};
  for(D_MsgNode *n = src->first; n != 0; n = n->next)
  {
    D_Msg *src_msg = &n->v;
    D_Msg *dst_msg = d_msg_list_push(arena, &dst);
    d_msg_deep_copy(arena, dst_msg, src_msg);
  }
  return dst;
}

internal void
d_msg_list_concat_in_place(D_MsgList *dst, D_MsgList *src)
{
  if(dst->last && src->first)
  {
    dst->last->next = src->first;
    dst->last = src->last;
    dst->count += src->count;
  }
  else if(src->first)
  {
    MemoryCopyStruct(dst, src);
  }
  MemoryZeroStruct(src);
}

//- rjf: serialization

internal String8
d_serialized_string_from_msg_list(Arena *arena, D_MsgList *msgs)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8List msgs_srlzed = {0};
  str8_serial_begin(scratch.arena, &msgs_srlzed);
  {
    // rjf: write message count
    str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msgs->count);
    
    // rjf: write all message data
    for(D_MsgNode *msg_n = msgs->first; msg_n != 0; msg_n = msg_n->next)
    {
      D_Msg *msg = &msg_n->v;
      
      // rjf: write flat parts
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->kind);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->run_flags);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->msg_id);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->entity);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->parent);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->os_id);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->exit_code);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->env_inherit);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->debug_subprocesses);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->auto_download_debug_info);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->deploy);
      str8_serial_push_array (scratch.arena, &msgs_srlzed, &msg->exception_code_filters[0], ArrayCount(msg->exception_code_filters));
      
      // rjf: write address string
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->address.size);
      str8_serial_push_data(scratch.arena, &msgs_srlzed, msg->address.str, msg->address.size);
      
      // rjf: write path string
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->path.size);
      str8_serial_push_data(scratch.arena, &msgs_srlzed, msg->path.str, msg->path.size);
      
      // rjf: write entry point string list
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->entry_points.node_count);
      for(String8Node *n = msg->entry_points.first; n != 0; n = n->next)
      {
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &n->string.size);
        str8_serial_push_data(scratch.arena, &msgs_srlzed, n->string.str, n->string.size);
      }
      
      // rjf: write command line string list
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->cmd_line_string_list.node_count);
      for(String8Node *n = msg->cmd_line_string_list.first; n != 0; n = n->next)
      {
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &n->string.size);
        str8_serial_push_data(scratch.arena, &msgs_srlzed, n->string.str, n->string.size);
      }
      
      // rjf: write environment string list
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->env_string_list.node_count);
      for(String8Node *n = msg->env_string_list.first; n != 0; n = n->next)
      {
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &n->string.size);
        str8_serial_push_data(scratch.arena, &msgs_srlzed, n->string.str, n->string.size);
      }
      
      // rjf: write stdout/stderr/stdin paths
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->stdout_path.size);
      str8_serial_push_string(scratch.arena, &msgs_srlzed, msg->stdout_path);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->stderr_path.size);
      str8_serial_push_string(scratch.arena, &msgs_srlzed, msg->stderr_path);
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->stdin_path.size);
      str8_serial_push_string(scratch.arena, &msgs_srlzed, msg->stdin_path);
      
      // rjf: write trap list
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->traps.count);
      for(D_TrapNode *n = msg->traps.first; n != 0; n = n->next)
      {
        D_Trap *trap = &n->v;
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &trap->flags);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &trap->vaddr);
      }
      
      // rjf: write user breakpoint list
      str8_serial_push_struct(scratch.arena, &msgs_srlzed, &msg->user_bps.count);
      for(D_BreakpointNode *n = msg->user_bps.first; n != 0; n = n->next)
      {
        D_Breakpoint *bp = &n->v;
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->flags);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->id);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->file_path.size);
        str8_serial_push_data(scratch.arena, &msgs_srlzed, bp->file_path.str, bp->file_path.size);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->pt);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->vaddr_expr.size);
        str8_serial_push_data(scratch.arena, &msgs_srlzed, bp->vaddr_expr.str, bp->vaddr_expr.size);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->condition.size);
        str8_serial_push_data(scratch.arena, &msgs_srlzed, bp->condition.str, bp->condition.size);
        str8_serial_push_struct(scratch.arena, &msgs_srlzed, &bp->size);
      }
    }
  }
  String8 string = str8_serial_end(arena, &msgs_srlzed);
  scratch_end(scratch);
  return string;
}

internal D_MsgList
d_msg_list_from_serialized_string(Arena *arena, String8 string)
{
  D_MsgList msgs = {0};
  {
    U64 read_off = 0;
    
    // rjf: read message count
    U64 msg_count = 0;
    read_off += str8_deserial_read_struct(string, read_off, &msg_count);
    
    // rjf: read data for all messages
    for(U64 msg_idx = 0; msg_idx < msg_count; msg_idx += 1)
    {
      // rjf: construct message
      D_MsgNode *msg_node = push_array(arena, D_MsgNode, 1);
      SLLQueuePush(msgs.first, msgs.last, msg_node);
      msgs.count += 1;
      D_Msg *msg = &msg_node->v;
      
      // rjf: read flat data
      read_off += str8_deserial_read_struct(string, read_off, &msg->kind);
      read_off += str8_deserial_read_struct(string, read_off, &msg->run_flags);
      read_off += str8_deserial_read_struct(string, read_off, &msg->msg_id);
      read_off += str8_deserial_read_struct(string, read_off, &msg->entity);
      read_off += str8_deserial_read_struct(string, read_off, &msg->parent);
      read_off += str8_deserial_read_struct(string, read_off, &msg->os_id);
      read_off += str8_deserial_read_struct(string, read_off, &msg->exit_code);
      read_off += str8_deserial_read_struct(string, read_off, &msg->env_inherit);
      read_off += str8_deserial_read_struct(string, read_off, &msg->debug_subprocesses);
      read_off += str8_deserial_read_struct(string, read_off, &msg->auto_download_debug_info);
      read_off += str8_deserial_read_struct(string, read_off, &msg->deploy);
      read_off += str8_deserial_read_array (string, read_off, &msg->exception_code_filters[0], ArrayCount(msg->exception_code_filters));
      
      // rjf: read address string
      read_off += str8_deserial_read_struct(string, read_off, &msg->address.size);
      msg->address.str = push_array_no_zero(arena, U8, msg->address.size);
      read_off += str8_deserial_read(string, read_off, msg->address.str, msg->address.size, 1);
      
      // rjf: read path string
      read_off += str8_deserial_read_struct(string, read_off, &msg->path.size);
      msg->path.str = push_array_no_zero(arena, U8, msg->path.size);
      read_off += str8_deserial_read(string, read_off, msg->path.str, msg->path.size, 1);
      
      // rjf: read entry point string list
      U64 entry_point_list_string_count = 0;
      read_off += str8_deserial_read_struct(string, read_off, &entry_point_list_string_count);
      for(U64 idx = 0; idx < entry_point_list_string_count; idx += 1)
      {
        String8 str = {0};
        read_off += str8_deserial_read_struct(string, read_off, &str.size);
        str.str = push_array_no_zero(arena, U8, str.size);
        read_off += str8_deserial_read(string, read_off, str.str, str.size, 1);
        str8_list_push(arena, &msg->entry_points, str);
      }
      
      // rjf: read command line string list
      U64 cmd_line_string_count = 0;
      read_off += str8_deserial_read_struct(string, read_off, &cmd_line_string_count);
      for(U64 idx = 0; idx < cmd_line_string_count; idx += 1)
      {
        String8 cmd_line_str = {0};
        read_off += str8_deserial_read_struct(string, read_off, &cmd_line_str.size);
        cmd_line_str.str = push_array_no_zero(arena, U8, cmd_line_str.size);
        read_off += str8_deserial_read(string, read_off, cmd_line_str.str, cmd_line_str.size, 1);
        str8_list_push(arena, &msg->cmd_line_string_list, cmd_line_str);
      }
      
      // rjf: read environment string list
      U64 env_string_count = 0;
      read_off += str8_deserial_read_struct(string, read_off, &env_string_count);
      for(U64 idx = 0; idx < env_string_count; idx += 1)
      {
        String8 env_str = {0};
        read_off += str8_deserial_read_struct(string, read_off, &env_str.size);
        env_str.str = push_array_no_zero(arena, U8, env_str.size);
        read_off += str8_deserial_read(string, read_off, env_str.str, env_str.size, 1);
        str8_list_push(arena, &msg->env_string_list, env_str);
      }
      
      // rjf: read stdout/stderr/stdin paths
      read_off += str8_deserial_read_struct(string, read_off, &msg->stdout_path.size);
      msg->stdout_path.str = push_array(arena, U8, msg->stdout_path.size);
      read_off += str8_deserial_read(string, read_off, msg->stdout_path.str, msg->stdout_path.size, 1);
      read_off += str8_deserial_read_struct(string, read_off, &msg->stderr_path.size);
      msg->stderr_path.str = push_array(arena, U8, msg->stderr_path.size);
      read_off += str8_deserial_read(string, read_off, msg->stderr_path.str, msg->stderr_path.size, 1);
      read_off += str8_deserial_read_struct(string, read_off, &msg->stdin_path.size);
      msg->stdin_path.str = push_array(arena, U8, msg->stdin_path.size);
      read_off += str8_deserial_read(string, read_off, msg->stdin_path.str, msg->stdin_path.size, 1);
      
      // rjf: read trap list
      U64 trap_count = 0;
      read_off += str8_deserial_read_struct(string, read_off, &trap_count);
      for(U64 idx = 0; idx < trap_count; idx += 1)
      {
        D_TrapNode *n = push_array(arena, D_TrapNode, 1);
        SLLQueuePush(msg->traps.first, msg->traps.last, n);
        msg->traps.count += 1;
        D_Trap *trap = &n->v;
        read_off += str8_deserial_read_struct(string, read_off, &trap->flags);
        read_off += str8_deserial_read_struct(string, read_off, &trap->vaddr);
      }
      
      // rjf: read user breakpoint list
      U64 user_bp_count = 0;
      read_off += str8_deserial_read_struct(string, read_off, &user_bp_count);
      for(U64 idx = 0; idx < user_bp_count; idx += 1)
      {
        D_BreakpointNode *n = push_array(arena, D_BreakpointNode, 1);
        SLLQueuePush(msg->user_bps.first, msg->user_bps.last, n);
        msg->user_bps.count += 1;
        D_Breakpoint *bp = &n->v;
        read_off += str8_deserial_read_struct(string, read_off, &bp->flags);
        read_off += str8_deserial_read_struct(string, read_off, &bp->id);
        read_off += str8_deserial_read_struct(string, read_off, &bp->file_path.size);
        bp->file_path.str = push_array_no_zero(arena, U8, bp->file_path.size);
        read_off += str8_deserial_read(string, read_off, bp->file_path.str, bp->file_path.size, 1);
        read_off += str8_deserial_read_struct(string, read_off, &bp->pt);
        read_off += str8_deserial_read_struct(string, read_off, &bp->vaddr_expr.size);
        bp->vaddr_expr.str = push_array_no_zero(arena, U8, bp->vaddr_expr.size);
        read_off += str8_deserial_read(string, read_off, bp->vaddr_expr.str, bp->vaddr_expr.size, 1);
        read_off += str8_deserial_read_struct(string, read_off, &bp->condition.size);
        bp->condition.str = push_array_no_zero(arena, U8, bp->condition.size);
        read_off += str8_deserial_read(string, read_off, bp->condition.str, bp->condition.size, 1);
        read_off += str8_deserial_read_struct(string, read_off, &bp->size);
      }
    }
  }
  return msgs;
}

////////////////////////////////
//~ rjf: Event Type Functions

//- rjf: list building

internal D_Event *
d_event_list_push(Arena *arena, D_EventList *list)
{
  D_EventNode *n = push_array(arena, D_EventNode, 1);
  SLLQueuePush(list->first, list->last, n);
  list->count += 1;
  D_Event *event = &n->v;
  return event;
}

internal void
d_event_list_concat_in_place(D_EventList *dst, D_EventList *to_push)
{
  if(dst->last == 0)
  {
    MemoryCopyStruct(dst, to_push);
  }
  else if(to_push->first != 0)
  {
    dst->last->next = to_push->first;
    dst->last = to_push->last;
    dst->count += to_push->count;
  }
  MemoryZeroStruct(to_push);
}

//- rjf: serialization

internal String8
d_serialized_string_from_event(Arena *arena, D_Event *event, U64 max)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8List srl = {0};
  str8_serial_begin(scratch.arena, &srl);
  {
    str8_serial_push_struct(scratch.arena, &srl, &event->kind);
    str8_serial_push_struct(scratch.arena, &srl, &event->cause);
    str8_serial_push_struct(scratch.arena, &srl, &event->exception_kind);
    str8_serial_push_struct(scratch.arena, &srl, &event->msg_id);
    str8_serial_push_struct(scratch.arena, &srl, &event->entity);
    str8_serial_push_struct(scratch.arena, &srl, &event->parent);
    str8_serial_push_struct(scratch.arena, &srl, &event->arch);
    str8_serial_push_struct(scratch.arena, &srl, &event->u64_code);
    str8_serial_push_struct(scratch.arena, &srl, &event->os_id);
    str8_serial_push_struct(scratch.arena, &srl, &event->vaddr_rng);
    str8_serial_push_struct(scratch.arena, &srl, &event->rip_vaddr);
    str8_serial_push_struct(scratch.arena, &srl, &event->stack_base);
    str8_serial_push_struct(scratch.arena, &srl, &event->tls_root);
    str8_serial_push_struct(scratch.arena, &srl, &event->tls_index);
    str8_serial_push_struct(scratch.arena, &srl, &event->tls_offset);
    str8_serial_push_struct(scratch.arena, &srl, &event->timestamp);
    str8_serial_push_struct(scratch.arena, &srl, &event->exception_code);
    str8_serial_push_struct(scratch.arena, &srl, &event->rgba);
    str8_serial_push_struct(scratch.arena, &srl, &event->bp_flags);
    str8_serial_push_struct(scratch.arena, &srl, &event->os);
    String8 string = event->string;
    string.size = Min(string.size, max-srl.total_size);
    str8_serial_push_struct(scratch.arena, &srl, &string.size);
    str8_serial_push_data(scratch.arena, &srl, string.str, string.size);
  }
  String8 string = str8_serial_end(arena, &srl);
  scratch_end(scratch);
  return string;
}

internal D_Event
d_event_from_serialized_string(Arena *arena, String8 string)
{
  D_Event event = zero_struct;
  {
    U64 read_off = 0;
    read_off += str8_deserial_read_struct(string, read_off, &event.kind);
    read_off += str8_deserial_read_struct(string, read_off, &event.cause);
    read_off += str8_deserial_read_struct(string, read_off, &event.exception_kind);
    read_off += str8_deserial_read_struct(string, read_off, &event.msg_id);
    read_off += str8_deserial_read_struct(string, read_off, &event.entity);
    read_off += str8_deserial_read_struct(string, read_off, &event.parent);
    read_off += str8_deserial_read_struct(string, read_off, &event.arch);
    read_off += str8_deserial_read_struct(string, read_off, &event.u64_code);
    read_off += str8_deserial_read_struct(string, read_off, &event.os_id);
    read_off += str8_deserial_read_struct(string, read_off, &event.vaddr_rng);
    read_off += str8_deserial_read_struct(string, read_off, &event.rip_vaddr);
    read_off += str8_deserial_read_struct(string, read_off, &event.stack_base);
    read_off += str8_deserial_read_struct(string, read_off, &event.tls_root);
    read_off += str8_deserial_read_struct(string, read_off, &event.tls_index);
    read_off += str8_deserial_read_struct(string, read_off, &event.tls_offset);
    read_off += str8_deserial_read_struct(string, read_off, &event.timestamp);
    read_off += str8_deserial_read_struct(string, read_off, &event.exception_code);
    read_off += str8_deserial_read_struct(string, read_off, &event.rgba);
    read_off += str8_deserial_read_struct(string, read_off, &event.bp_flags);
    read_off += str8_deserial_read_struct(string, read_off, &event.os);
    read_off += str8_deserial_read_struct(string, read_off, &event.string.size);
    event.string.str = push_array_no_zero(arena, U8, event.string.size);
    read_off += str8_deserial_read(string, read_off, event.string.str, event.string.size, 1);
  }
  return event;
}

////////////////////////////////
//~ rjf: Entity Type Functions

//- rjf: entity context selection

internal D_EntityCtx *
d_select_entity_ctx(D_EntityCtx *ctx)
{
  D_EntityCtx *popped = d_entity_ctx;
  d_entity_ctx = ctx;
  return popped;
}

//- rjf: entity list data structures

internal void
d_entity_list_push(Arena *arena, D_EntityList *list, D_Entity *entity)
{
  D_EntityNode *n = push_array(arena, D_EntityNode, 1);
  n->v = entity;
  SLLQueuePush(list->first, list->last, n);
  list->count += 1;
}

internal D_EntityList
d_entity_list_from_handle_list(Arena *arena, D_HandleList *list)
{
  D_EntityList result = {0};
  for(D_HandleNode *n = list->first; n != 0; n = n->next)
  {
    D_Entity *entity = d_entity_from_handle(n->v);
    d_entity_list_push(arena, &result, entity);
  }
  return result;
}

//- rjf: entity array data structure

internal D_EntityArray
d_entity_array_from_list(Arena *arena, D_EntityList *list)
{
  D_EntityArray result = {0};
  result.count = list->count;
  result.v = push_array_no_zero(arena, D_Entity *, result.count);
  U64 idx = 0;
  for(D_EntityNode *n = list->first; n != 0; n = n->next, idx += 1)
  {
    result.v[idx] = n->v;
  }
  return result;
}

//- rjf: entity context (entity group read-only) functions

internal D_Entity *
d_entity_from_handle(D_Handle handle)
{
  D_Entity *entity = &d_entity_nil;
  if(!d_handle_match(handle, d_handle_zero()))
  {
    U64 hash = d_hash_from_handle(handle);
    U64 slot_idx = hash%d_entity_ctx->hash_slots_count;
    D_EntityHashSlot *slot = &d_entity_ctx->hash_slots[slot_idx];
    for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
    {
      if(d_handle_match(n->entity->handle, handle))
      {
        entity = n->entity;
        break;
      }
    }
  }
  return entity;
}

internal D_Entity *
d_entity_from_id(D_EntityID id)
{
  D_Entity *entity = &d_entity_nil;
  {
    U64 slot_idx = id%d_entity_ctx->id_slots_count;
    D_EntityHashSlot *slot = &d_entity_ctx->id_slots[slot_idx];
    for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
    {
      if(id == n->entity->id)
      {
        entity = n->entity;
        break;
      }
    }
  }
  return entity;
}

internal D_Entity *
d_entity_from_string_kind(String8 string, D_EntityKind kind)
{
  D_Entity *result = &d_entity_nil;
  {
    U64 hash = u64_hash_from_str8(string);
    U64 slot_idx = hash%d_entity_ctx->string_slots_count;
    for(D_EntityHashNode *n = d_entity_ctx->string_slots[slot_idx].first; n != 0; n = n->next)
    {
      if(n->entity->kind == kind && str8_match(n->entity->string, string, 0))
      {
        result = n->entity;
        break;
      }
    }
  }
  return result;
}

internal D_Entity *
d_entity_child_from_kind(D_Entity *parent, D_EntityKind kind)
{
  D_Entity *result = &d_entity_nil;
  for(D_Entity *child = parent->first;
      child != &d_entity_nil;
      child = child->next)
  {
    if(child->kind == kind)
    {
      result = child;
      break;
    }
  }
  return result;
}

internal D_Entity *
d_entity_ancestor_from_kind(D_Entity *entity, D_EntityKind kind)
{
  D_Entity *result = &d_entity_nil;
  for(D_Entity *p = entity->parent; p != &d_entity_nil; p = p->parent)
  {
    if(p->kind == kind)
    {
      result = p;
      break;
    }
  }
  return result;
}

internal D_Entity *
d_process_from_entity(D_Entity *entity)
{
  D_Entity *result = &d_entity_nil;
  if(entity->kind == D_EntityKind_Process)
  {
    result = entity;
  }
  else
  {
    result = d_entity_ancestor_from_kind(entity, D_EntityKind_Process);
  }
  return result;
}

internal D_Entity *
d_module_from_process_vaddr(D_Entity *process, U64 vaddr)
{
  D_Entity *result = &d_entity_nil;
  for(D_Entity *child = process->first;
      child != &d_entity_nil;
      child = child->next)
  {
    if(child->kind == D_EntityKind_Module && contains_1u64(child->vaddr_range, vaddr))
    {
      result = child;
      break;
    }
  }
  return result;
}

internal DI_Key
d_dbgi_key_from_module(D_Entity *module)
{
  D_Entity *debug_info_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
  DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(debug_info_path);
  return dbgi_key;
}

internal DI_Key
d_dbgi_key_from_debug_info_path(D_Entity *dbg_path)
{
  DI_Key dbgi_key = di_key_from_path_timestamp(dbg_path->string, dbg_path->timestamp);
  return dbgi_key;
}

internal D_Entity *
d_module_from_thread_candidates(D_Entity *thread, D_EntityList *candidates)
{
  D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
  U64 thread_rip_vaddr = d_cached_ip_from_thread(thread->handle);
  D_Entity *src_module = d_module_from_process_vaddr(process, thread_rip_vaddr);
  D_Entity *module = &d_entity_nil;
  for(D_EntityNode *n = candidates->first; n != 0; n = n->next)
  {
    D_Entity *candidate_module = n->v;
    D_Entity *candidate_process = d_entity_ancestor_from_kind(candidate_module, D_EntityKind_Process);
    if(candidate_process == process)
    {
      module = candidate_module;
    }
    if(candidate_module == src_module)
    {
      break;
    }
  }
  return module;
}

internal U64
d_vaddr_from_voff(D_Entity *module, U64 voff)
{
  U64 result = voff + module->vaddr_range.min;
  return result;
}

internal U64
d_voff_from_vaddr(D_Entity *module, U64 vaddr)
{
  U64 result = vaddr - module->vaddr_range.min;
  return result;
}

internal Rng1U64
d_vaddr_range_from_voff_range(D_Entity *module, Rng1U64 voff_range)
{
  U64 dim = dim_1u64(voff_range);
  U64 min = d_vaddr_from_voff(module, voff_range.min);
  Rng1U64 result = {min, min+dim};
  return result;
}

internal Rng1U64
d_voff_range_from_vaddr_range(D_Entity *module, Rng1U64 vaddr_range)
{
  U64 dim = dim_1u64(vaddr_range);
  U64 min = d_voff_from_vaddr(module, vaddr_range.min);
  Rng1U64 result = {min, min+dim};
  return result;
}

internal B32
d_entity_tree_is_frozen(D_Entity *root)
{
  B32 is_frozen = 1;
  for(D_Entity *e = root; e != &d_entity_nil; e = d_entity_rec_depth_first_pre(e, root).next)
  {
    if(e->kind == D_EntityKind_Thread && !e->is_frozen)
    {
      is_frozen = 0;
      break;
    }
  }
  return is_frozen;
}

//- rjf: entity ctx r/w store state functions

internal D_EntityCtxRWStore *
d_entity_ctx_rw_store_alloc(void)
{
  Arena *arena = arena_alloc();
  D_EntityCtxRWStore *store = push_array(arena, D_EntityCtxRWStore, 1);
  store->arena = arena;
  store->ctx.hash_slots_count = 4096;
  store->ctx.hash_slots = push_array(arena, D_EntityHashSlot, store->ctx.hash_slots_count);
  store->ctx.id_slots_count = 4096;
  store->ctx.id_slots = push_array(arena, D_EntityHashSlot, store->ctx.id_slots_count);
  store->ctx.string_slots_count = 4096;
  store->ctx.string_slots = push_array(arena, D_EntityHashSlot, store->ctx.string_slots_count);
  D_Entity *root = store->ctx.root = d_entity_alloc(store, &d_entity_nil, D_EntityKind_Root, Arch_Null, d_handle_zero(), 0);
  D_Entity *local_server = d_entity_alloc(store, root, D_EntityKind_Server, Arch_CURRENT, d_handle_from_server_id(D_ServerID_LocalHost), 0);
  Temp scratch = scratch_begin(0, 0);
  String8 local_server_name = str8f(scratch.arena, "Local (%S)", get_system_info()->machine_name);
  d_entity_equip_string(store, local_server, local_server_name);
  scratch_end(scratch);
  return store;
}

internal void
d_entity_ctx_rw_store_release(D_EntityCtxRWStore *store)
{
  arena_release(store->arena);
}

//- rjf: string allocation/deletion

internal U64
d_name_bucket_num_from_string_size(U64 size)
{
  U64 bucket_num = 0;
  if(size > 0)
  {
    for EachElement(idx, d_entity_string_bucket_chunk_sizes)
    {
      if(size <= d_entity_string_bucket_chunk_sizes[idx])
      {
        bucket_num = idx+1;
        break;
      }
    }
  }
  return bucket_num;
}

internal String8
d_entity_string_alloc(D_EntityCtxRWStore *store, String8 string)
{
  //- rjf: allocate node
  D_EntityStringChunkNode *node = 0;
  {
    U64 bucket_num = d_name_bucket_num_from_string_size(string.size);
    if(bucket_num == ArrayCount(d_entity_string_bucket_chunk_sizes))
    {
      D_EntityStringChunkNode *best_node = 0;
      D_EntityStringChunkNode *best_node_prev = 0;
      U64 best_node_size = max_U64;
      {
        for(D_EntityStringChunkNode *n = store->free_string_chunks[bucket_num-1], *prev = 0; n != 0; (prev = n, n = n->next))
        {
          if(n->size >= string.size && n->size < best_node_size)
          {
            best_node = n;
            best_node_prev = prev;
            best_node_size = n->size;
          }
        }
      }
      if(best_node != 0)
      {
        node = best_node;
        if(best_node_prev)
        {
          best_node_prev->next = best_node->next;
        }
        else
        {
          store->free_string_chunks[bucket_num-1] = best_node->next;
        }
      }
      else
      {
        U64 chunk_size = u64_up_to_pow2(string.size);
        node = (D_EntityStringChunkNode *)push_array(store->arena, U8, chunk_size);
      }
    }
    else if(bucket_num != 0)
    {
      node = store->free_string_chunks[bucket_num-1];
      if(node != 0)
      {
        SLLStackPop(store->free_string_chunks[bucket_num-1]);
      }
      else
      {
        node = (D_EntityStringChunkNode *)push_array(store->arena, U8, d_entity_string_bucket_chunk_sizes[bucket_num-1]);
      }
    }
  }
  
  //- rjf: fill node
  String8 result = {0};
  if(node != 0)
  {
    result.str = (U8 *)node;
    result.size = string.size;
    MemoryCopy(result.str, string.str, result.size);
  }
  return result;
}

internal void
d_entity_string_release(D_EntityCtxRWStore *store, String8 string)
{
  U64 bucket_num = d_name_bucket_num_from_string_size(string.size);
  if(1 <= bucket_num && bucket_num <= ArrayCount(d_entity_string_bucket_chunk_sizes))
  {
    U64 bucket_idx = bucket_num-1;
    D_EntityStringChunkNode *node = (D_EntityStringChunkNode *)string.str;
    SLLStackPush(store->free_string_chunks[bucket_idx], node);
    node->size = u64_up_to_pow2(string.size);
  }
}

//- rjf: entity construction/deletion

internal D_Entity *
d_entity_alloc(D_EntityCtxRWStore *store, D_Entity *parent, D_EntityKind kind, Arch arch, D_Handle handle, U64 os_id)
{
  D_Entity *entity = &d_entity_nil;
  {
    // rjf: allocate
    entity = store->free;
    {
      if(entity != 0)
      {
        SLLStackPop(store->free);
      }
      else
      {
        entity = push_array_no_zero(store->arena, D_Entity, 1);
      }
      MemoryZeroStruct(entity);
    }
    
    // rjf: fill
    {
      store->entity_id_gen += 1;
      entity->kind        = kind;
      entity->id          = store->entity_id_gen;
      entity->arch        = arch;
      entity->handle      = handle;
      entity->os_id       = os_id;
      entity->parent      = parent;
      entity->next = entity->prev = entity->first = entity->last = &d_entity_nil;
      if(parent != &d_entity_nil)
      {
        DLLPushBack_NPZ(&d_entity_nil, parent->first, parent->last, entity, next, prev);
      }
    }
    
    // rjf: insert into hash map
    {
      U64 hash = d_hash_from_handle(handle);
      U64 slot_idx = hash%store->ctx.hash_slots_count;
      D_EntityHashSlot *slot = &store->ctx.hash_slots[slot_idx];
      D_EntityHashNode *node = 0;
      for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
      {
        if(d_handle_match(n->entity->handle, handle))
        {
          node = n;
          break;
        }
      }
      if(node == 0)
      {
        node = store->hash_node_free;
        if(node != 0)
        {
          SLLStackPop(store->hash_node_free);
        }
        else
        {
          node = push_array_no_zero(store->arena, D_EntityHashNode, 1);
        }
        MemoryZeroStruct(node);
        DLLPushBack(slot->first, slot->last, node);
        node->entity = entity;
      }
    }
    
    // rjf: insert into ID map
    {
      U64 slot_idx = entity->id%store->ctx.id_slots_count;
      D_EntityHashSlot *slot = &store->ctx.id_slots[slot_idx];
      D_EntityHashNode *node = 0;
      for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
      {
        if(n->entity->id == entity->id)
        {
          node = n;
          break;
        }
      }
      if(node == 0)
      {
        node = store->hash_node_free;
        if(node != 0)
        {
          SLLStackPop(store->hash_node_free);
        }
        else
        {
          node = push_array_no_zero(store->arena, D_EntityHashNode, 1);
        }
        MemoryZeroStruct(node);
        DLLPushBack(slot->first, slot->last, node);
        node->entity = entity;
      }
    }
    
    // rjf: bump counters
    store->ctx.entity_kind_counts[kind] += 1;
    store->ctx.entity_kind_alloc_gens[kind] += 1;
  }
  return entity;
}

internal void
d_entity_release(D_EntityCtxRWStore *store, D_Entity *entity)
{
  // rjf: unhook root
  if(entity->parent != &d_entity_nil)
  {
    DLLRemove_NPZ(&d_entity_nil, entity->parent->first, entity->parent->last, entity, next, prev);
  }
  
  // rjf: walk every entity in this tree, free each
  if(entity != &d_entity_nil)
  {
    Temp scratch = scratch_begin(0, 0);
    typedef struct Task Task;
    struct Task
    {
      Task *next;
      D_Entity *e;
    };
    Task start_task = {0, entity};
    Task *first_task = &start_task;
    Task *last_task = &start_task;
    for(Task *t = first_task; t != 0; t = t->next)
    {
      for(D_Entity *child = t->e->first; child != &d_entity_nil; child = child->next)
      {
        Task *t = push_array(scratch.arena, Task, 1);
        t->e = child;
        SLLQueuePush(first_task, last_task, t);
      }
      
      // rjf: free entity
      SLLStackPush(store->free, t->e);
      
      // rjf: remove from hash map
      {
        U64 hash = d_hash_from_handle(t->e->handle);
        U64 slot_idx = hash%store->ctx.hash_slots_count;
        D_EntityHashSlot *slot = &store->ctx.hash_slots[slot_idx];
        D_EntityHashNode *node = 0;
        for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
        {
          if(d_handle_match(n->entity->handle, t->e->handle))
          {
            DLLRemove(slot->first, slot->last, n);
            SLLStackPush(store->hash_node_free, n);
            break;
          }
        }
      }
      
      // rjf: remove from ID map
      {
        U64 slot_idx = t->e->id%store->ctx.id_slots_count;
        D_EntityHashSlot *slot = &store->ctx.id_slots[slot_idx];
        D_EntityHashNode *node = 0;
        for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
        {
          if(n->entity->id == t->e->id)
          {
            DLLRemove(slot->first, slot->last, n);
            SLLStackPush(store->hash_node_free, n);
            break;
          }
        }
      }
      
      // rjf: dec counter
      store->ctx.entity_kind_counts[t->e->kind] -= 1;
      store->ctx.entity_kind_alloc_gens[t->e->kind] += 1;
    }
    scratch_end(scratch);
  }
}

//- rjf: entity equipment

internal void
d_entity_equip_string(D_EntityCtxRWStore *store, D_Entity *entity, String8 string)
{
  //- rjf: unequip old string, remove from name lookup accelerator table
  if(entity->string.size != 0)
  {
    U64 hash = u64_hash_from_str8(entity->string);
    U64 slot_idx = hash%store->ctx.string_slots_count;
    for(D_EntityHashNode *n = store->ctx.string_slots[slot_idx].first; n != 0; n = n->next)
    {
      if(n->entity == entity)
      {
        DLLRemove(store->ctx.string_slots[slot_idx].first, store->ctx.string_slots[slot_idx].last, n);
        SLLStackPush(store->hash_node_free, n);
        break;
      }
    }
    d_entity_string_release(store, entity->string);
  }
  
  //- rjf: equip new string, add to name lookup accelerator table
  {
    entity->string = d_entity_string_alloc(store, string);
    U64 hash = u64_hash_from_str8(string);
    U64 slot_idx = hash%store->ctx.string_slots_count;
    D_EntityHashNode *n = store->hash_node_free;
    if(n != 0)
    {
      SLLStackPop(store->hash_node_free);
    }
    else
    {
      n = push_array(store->arena, D_EntityHashNode, 1);
    }
    n->entity = entity;
    DLLPushBack(store->ctx.string_slots[slot_idx].first, store->ctx.string_slots[slot_idx].last, n);
  }
}

//- rjf: accelerated entity context lookups

internal D_EntityCtxLookupAccel *
d_thread_entity_ctx_lookup_accel(void)
{
  if(d_entity_ctx_lookup_accel == 0)
  {
    Arena *arena = arena_alloc();
    d_entity_ctx_lookup_accel = push_array(arena, D_EntityCtxLookupAccel, 1);
    d_entity_ctx_lookup_accel->arena = arena;
    for EachEnumVal(D_EntityKind, k)
    {
      d_entity_ctx_lookup_accel->entity_kind_arrays_arenas[k] = arena_alloc();
    }
  }
  return d_entity_ctx_lookup_accel;
}

internal D_EntityArray
d_entity_array_from_kind(D_EntityKind kind)
{
  D_EntityCtxLookupAccel *accel = d_thread_entity_ctx_lookup_accel();
  if(accel->entity_kind_arrays_gens[kind] != d_entity_ctx->entity_kind_alloc_gens[kind])
  {
    Temp scratch = scratch_begin(0, 0);
    D_EntityList entities = {0};
    for(D_Entity *e = d_entity_ctx->root;
        e != &d_entity_nil;
        e = d_entity_rec_depth_first_pre(e, d_entity_ctx->root).next)
    {
      if(e->kind == kind)
      {
        d_entity_list_push(scratch.arena, &entities, e);
      }
    }
    accel->entity_kind_arrays_gens[kind] = d_entity_ctx->entity_kind_alloc_gens[kind];
    arena_clear(accel->entity_kind_arrays_arenas[kind]);
    accel->entity_kind_arrays[kind] = d_entity_array_from_list(accel->entity_kind_arrays_arenas[kind], &entities);
    scratch_end(scratch);
  }
  return accel->entity_kind_arrays[kind];
}

internal D_EntityList
d_modules_from_dbgi_key(Arena *arena, DI_Key dbgi_key)
{
  D_EntityList list = {0};
  D_EntityArray all_modules = d_entity_array_from_kind(D_EntityKind_Module);
  for EachIndex(idx, all_modules.count)
  {
    D_Entity *module = all_modules.v[idx];
    DI_Key module_dbgi_key = d_dbgi_key_from_module(module);
    if(di_key_match(module_dbgi_key, dbgi_key))
    {
      d_entity_list_push(arena, &list, module);
    }
  }
  return list;
}

internal D_Entity *
d_process_from_os_id(U64 os_id)
{
  // TODO(rjf): @multimachine need machine ID here?
  D_Entity *process = &d_entity_nil;
  D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
  for EachIndex(idx, processes.count)
  {
    if(processes.v[idx]->os_id == os_id)
    {
      process = processes.v[idx];
    }
  }
  return process;
}

internal D_Entity *
d_thread_from_os_id(U64 os_id)
{
  // TODO(rjf): @multimachine need machine ID here?
  D_Entity *thread = &d_entity_nil;
  D_EntityArray threads = d_entity_array_from_kind(D_EntityKind_Thread);
  for EachIndex(idx, threads.count)
  {
    if(threads.v[idx]->os_id == os_id)
    {
      thread = threads.v[idx];
    }
  }
  return thread;
}

//- rjf: entity tree iteration

internal D_EntityRec
d_entity_rec_depth_first(D_Entity *entity, D_Entity *subtree_root, U64 sib_off, U64 child_off)
{
  D_EntityRec result = {0};
  result.next = &d_entity_nil;
  if((*MemberFromOffset(D_Entity **, entity, child_off)) != &d_entity_nil)
  {
    result.next = *MemberFromOffset(D_Entity **, entity, child_off);
    result.push_count = 1;
  }
  else for(D_Entity *parent = entity; parent != subtree_root && parent != &d_entity_nil; parent = parent->parent)
  {
    if(parent != subtree_root && (*MemberFromOffset(D_Entity **, parent, sib_off)) != &d_entity_nil)
    {
      result.next = *MemberFromOffset(D_Entity **, parent, sib_off);
      break;
    }
    result.pop_count += 1;
  }
  return result;
}

//- rjf: applying events to entity caches

internal void
d_entity_store_apply_events(D_EntityCtxRWStore *store, D_EventList *list)
{
  D_EntityCtx *ctx_restore = d_select_entity_ctx(&store->ctx);
  
  //- rjf: scan events & construct entities
  for(D_EventNode *n = list->first; n != 0; n = n->next)
  {
    D_Event *event = &n->v;
    switch(event->kind)
    {
      default:{}break;
      
      //- rjf: processes
      case D_EventKind_NewProc:
      {
        D_Entity *machine = d_entity_from_handle(d_handle_from_dmn(event->entity.server_id, dmn_handle_zero()));
        if(machine != &d_entity_nil)
        {
          D_Entity *process = d_entity_alloc(store, machine, D_EntityKind_Process, event->arch, event->entity, event->os_id);
          process->os = event->os;
          process->src_msg_id = event->msg_id;
          d_entity_equip_string(store, process, event->string);
        }
      }break;
      case D_EventKind_EndProc:
      {
        D_Entity *process = d_entity_from_handle(event->entity);
        d_entity_release(store, process);
        for(D_Entity *entry = store->ctx.root->first, *next = &d_entity_nil;
            entry != &d_entity_nil;
            entry = next)
        {
          next = entry->next;
          if(entry->os_id == process->os_id &&
             (entry->kind == D_EntityKind_EntryPoint || entry->kind == D_EntityKind_LaunchMsgID))
          {
            d_entity_release(store, entry);
          }
        }
      }break;
      
      //- rjf: threads
      case D_EventKind_NewThread:
      {
        D_Entity *process = d_entity_from_handle(event->parent);
        if(process != &d_entity_nil)
        {
          D_Entity *thread = d_entity_alloc(store, process, D_EntityKind_Thread, event->arch, event->entity, event->os_id);
          thread->os = process->os;
          D_Entity *first_thread = d_entity_child_from_kind(process, D_EntityKind_Thread);
          if(first_thread == thread)
          {
            d_entity_equip_string(store, thread, str8_lit("main_thread"));
          }
          D_EntityArray pending_thread_names = d_entity_array_from_kind(D_EntityKind_PendingThreadName);
          for EachIndex(idx, pending_thread_names.count)
          {
            D_Entity *entity = pending_thread_names.v[idx];
            if(entity->os_id == event->os_id)
            {
              d_entity_equip_string(store, thread, entity->string);
              d_entity_release(store, entity);
              break;
            }
          }
          D_EntityArray pending_thread_colors = d_entity_array_from_kind(D_EntityKind_PendingThreadColor);
          for EachIndex(idx, pending_thread_colors.count)
          {
            D_Entity *entity = pending_thread_colors.v[idx];
            if(entity->os_id == event->os_id)
            {
              thread->rgba = entity->rgba;
              d_entity_release(store, entity);
              break;
            }
          }
          thread->stack_base = event->stack_base;
          thread->tls_root_vaddr = event->tls_root;
        }
      }break;
      case D_EventKind_EndThread:
      {
        D_Entity *thread = d_entity_from_handle(event->entity);
        d_entity_release(store, thread);
      }break;
      case D_EventKind_ThreadName:
      {
        D_Entity *process = d_entity_from_handle(event->parent);
        D_Entity *thread = &d_entity_nil;
        if(event->os_id == 0)
        {
          thread = d_entity_from_handle(event->entity);
        }
        else
        {
          thread = d_thread_from_os_id(event->os_id);
        }
        if(thread != &d_entity_nil)
        {
          d_entity_equip_string(store, thread, event->string);
        }
        else if(process != &d_entity_nil)
        {
          D_Entity *pending_name = d_entity_alloc(store, process, D_EntityKind_PendingThreadName, Arch_Null, d_handle_zero(), event->os_id);
          d_entity_equip_string(store, pending_name, event->string);
        }
      }break;
      case D_EventKind_ThreadColor:
      {
        D_Entity *process = d_entity_from_handle(event->parent);
        D_Entity *thread = &d_entity_nil;
        if(event->os_id == 0)
        {
          thread = d_entity_from_handle(event->entity);
        }
        else
        {
          thread = d_thread_from_os_id(event->os_id);
        }
        if(thread != &d_entity_nil)
        {
          thread->rgba = event->rgba;
        }
        else if(process != &d_entity_nil)
        {
          D_Entity *pending = d_entity_alloc(store, process, D_EntityKind_PendingThreadColor, Arch_Null, d_handle_zero(), event->os_id);
          pending->rgba = event->rgba;
        }
      }break;
      case D_EventKind_ThreadFrozen:
      {
        D_Entity *thread = d_entity_from_handle(event->entity);
        if(thread != &d_entity_nil)
        {
          thread->is_frozen = 1;
        }
      }break;
      case D_EventKind_ThreadThawed:
      {
        D_Entity *thread = d_entity_from_handle(event->entity);
        if(thread != &d_entity_nil)
        {
          thread->is_frozen = 0;
        }
      }break;
      
      //- rjf: modules
      case D_EventKind_NewModule:
      {
        Temp scratch = scratch_begin(0, 0);
        D_Entity *process = d_entity_from_handle(event->parent);
        D_Entity *module = d_entity_alloc(store, process, D_EntityKind_Module, event->arch, event->entity, event->vaddr_rng.min);
        d_entity_equip_string(store, module, event->string);
        module->timestamp = event->timestamp;
        module->vaddr_range = event->vaddr_rng;
        module->os = process->os;
        D_Entity *first_module = d_entity_child_from_kind(process, D_EntityKind_Module);
        if(first_module == module && process->string.size == 0)
        {
          d_entity_equip_string(store, process, event->string);
        }
        scratch_end(scratch);
      }break;
      case D_EventKind_EndModule:
      {
        D_Entity *module = d_entity_from_handle(event->entity);
        d_entity_release(store, module);
      }break;
      case D_EventKind_ModuleDebugInfoPathChange:
      {
        Temp scratch = scratch_begin(0, 0);
        D_Entity *module = d_entity_from_handle(event->entity);
        D_Entity *debug_info_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
        if(debug_info_path == &d_entity_nil)
        {
          debug_info_path = d_entity_alloc(store, module, D_EntityKind_DebugInfoPath, Arch_Null, d_handle_zero(), 0);
        }
        d_entity_equip_string(store, debug_info_path, path_normalized_from_string(scratch.arena, event->string));
        debug_info_path->timestamp = event->timestamp;
        scratch_end(scratch);
      }break;
      
      //- rjf: dynamic, program-created breakpoints
      case D_EventKind_SetBreakpoint:
      {
        D_Entity *process = d_entity_from_handle(event->parent);
        D_Entity *bp = d_entity_alloc(store, process, D_EntityKind_Breakpoint, Arch_Null, d_handle_zero(), 0);
        bp->vaddr_range = event->vaddr_rng;
        bp->bp_flags = event->bp_flags;
      }break;
      case D_EventKind_UnsetBreakpoint:
      {
        D_Entity *process = d_entity_from_handle(event->parent);
        for(D_Entity *child = process->first; child != &d_entity_nil; child = child->next)
        {
          if(child->kind == D_EntityKind_Breakpoint &&
             child->vaddr_range.min == event->vaddr_rng.min &&
             child->vaddr_range.max == event->vaddr_rng.max &&
             child->bp_flags == event->bp_flags)
          {
            d_entity_release(store, child);
            break;
          }
        }
      }break;
      
      //- rjf: address range annotations
      case D_EventKind_SetVAddrRangeNote:
      {
        D_Entity *process = d_entity_from_handle(event->parent);
        D_Entity *annotation = d_entity_alloc(store, process, D_EntityKind_AddressRangeAnnotation, Arch_Null, d_handle_zero(), 0);
        annotation->vaddr_range = event->vaddr_rng;
        d_entity_equip_string(store, annotation, event->string);
      }break;
      
      //- rjf: remote server connections
      case D_EventKind_ServerConnect:
      {
        D_Handle handle = {0};
        handle.server_id = event->u64_code;
        D_Entity *server = d_entity_alloc(store, d_entity_ctx->root, D_EntityKind_Server, Arch_Null, handle, 0);
        d_entity_equip_string(store, server, event->string);
      }break;
      case D_EventKind_ServerDisconnect:
      {
        D_Entity *server = d_entity_from_handle(event->entity);
        d_entity_release(store, server);
      }break;
    }
  }
  
  d_select_entity_ctx(ctx_restore);
}

////////////////////////////////
//~ rjf: Wakeup Callback Registration

internal void
d_set_wakeup_hook(D_WakeupFunctionType *wakeup_hook)
{
  d_ctrl_state->wakeup_hook = wakeup_hook;
}

////////////////////////////////
//~ rjf: Thread Register Functions

//- rjf: thread handle read/write

internal B32
d_thread_read_reg_block(D_Handle handle, void *reg_block)
{
  B32 result = 0;
  switch((D_ControllerKindEnum)handle.controller_kind)
  {
    //- rjf: demon case
    case D_ControllerKind_Demon:
    {
      //- rjf: local server case
      if(handle.server_id == D_ServerID_LocalHost)
      {
        result = dmn_thread_read_reg_block(d_dmn_from_handle(handle), reg_block);
      }
      
      //- rjf: remote server case
      else if(handle.server_id != 0)
      {
        Temp scratch = scratch_begin(0, 0);
        SOCK_Endpoint endpoint = d_endpoint_from_server_id(handle.server_id);
        DS_Msg msg = {DS_MsgKind_ThreadRegBlockRead, .entity = d_dmn_from_handle(handle)};
        DS_Response response = d_server_msg(scratch.arena, endpoint, &msg);
        result = response.good;
        if(result)
        {
          MemoryCopy(reg_block, response.data.str, response.data.size);
        }
        scratch_end(scratch);
      }
    }break;
    
    //- rjf: dump case
    case D_ControllerKind_Dump:
    {
      D_Entity *thread = d_entity_from_handle(handle);
      D_Entity *process = d_process_from_entity(thread);
      D_DumpCache *cache = &d_ctrl_state->dump_cache;
      U64 hash = d_hash_from_handle(process->handle);
      U64 slot_idx = hash%cache->slots_count;
      Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
      RWMutexScope(stripe->rw_mutex, 0)
      {
        // rjf: process -> dump node
        D_DumpNode *node = 0;
        for(D_DumpNode *n = cache->slots[slot_idx].first; n != 0; n = n->next)
        {
          if(d_handle_match(n->process, process->handle))
          {
            node = n;
            break;
          }
        }
        
        // rjf: thread -> context in dump
        void *thread_ctx = 0;
        if(node != 0)
        {
          for EachIndex(idx, node->threads_count)
          {
            if(d_handle_match(thread->handle, node->threads[idx].thread_handle))
            {
              thread_ctx = (U8 *)node->base + node->threads[idx].context_foff;
            }
          }
        }
        
        // rjf: read context structure into reg block
        if(thread_ctx != 0)
        {
          Arch arch = thread->arch;
          OperatingSystem os = process->os;
          result = arch_os_write_reg_block_from_thread_ctx(arch, os, reg_block, thread_ctx);
        }
      }
    }break;
  }
  return result;
}

internal B32
d_thread_write_reg_block(D_Handle thread, void *block)
{
  B32 result = 0;
  switch((D_ControllerKindEnum)thread.controller_kind)
  {
    //- rjf: demon debugging
    case D_ControllerKind_Demon:
    {
      // TODO(rjf): @callstacks immediately reflect this in the call stack cache
      DMN_Handle handle_dmn = d_dmn_from_handle(thread);
      
      //- rjf: local demon case
      if(thread.server_id == D_ServerID_LocalHost)
      {
        result = dmn_thread_write_reg_block(handle_dmn, block);
      }
      
      //- rjf: remote demon case
      else
      {
#if 0 // TODO(rjf): need architecture
        Temp scratch = scratch_begin(0, 0);
        
        // rjf: get server id's endpoint
        SOCK_Endpoint endpoint = d_endpoint_from_server_id(process.server_id);
        
        // rjf: reserve a sock ring
        U16 sock_ring_id = d_server_io_begin();
        
        // rjf: send message
        DS_Msg msg = {DS_MsgKind_ThreadRegBlockWrite, .msg_id = d_packet_msg_id(sock_ring_id, 0), .entity = handle_dmn, .data = };
        String8 packet = ds_packet_from_msg(scratch.arena, &msg);
        sock_send(d_ctrl_state->sock_session, SOCK_Protocol_TCP, endpoint, packet, max_U64);
        
        // rjf: receive next response
        DS_Response response = d_server_io_recv_response(scratch.arena, sock_ring_id);
        result = response.good;
        if(result)
        {
          MemoryCopy(reg_block, response.data.str, response.data.size);
        }
        
        // rjf: release receive ring
        d_server_io_end(sock_ring_id);
        
        scratch_end(scratch);
#endif
      }
      
      //- rjf: dirty register gen
      if(result)
      {
        ins_atomic_u64_inc_eval(&d_ctrl_state->reg_gen);
      }
    }break;
    
    //- rjf: dump debugging
    case D_ControllerKind_Dump:
    {
      // TODO(rjf)
    }break;
  }
  return result;
}

internal U64
d_ip_from_thread(D_Handle handle)
{
  U64 result = 0;
  Temp scratch = scratch_begin(0, 0);
  D_Entity *thread = d_entity_from_handle(handle);
  Arch arch = thread->arch;
  ARCH_Info *arch_info = arch_info_from_arch(arch);
  U64 reg_block_size = arch_info->reg_block_size;
  void *reg_block = push_array(scratch.arena, U8, reg_block_size);
  if(d_thread_read_reg_block(handle, reg_block))
  {
    result = arch_ip_from_reg_block(arch_info, reg_block);
  }
  scratch_end(scratch);
  return result;
}

internal U64
d_sp_from_thread(D_Handle handle)
{
  U64 result = 0;
  Temp scratch = scratch_begin(0, 0);
  D_Entity *thread = d_entity_from_handle(handle);
  Arch arch = thread->arch;
  ARCH_Info *arch_info = arch_info_from_arch(arch);
  U64 reg_block_size = arch_info->reg_block_size;
  void *reg_block = push_array(scratch.arena, U8, reg_block_size);
  if(d_thread_read_reg_block(handle, reg_block))
  {
    result = arch_sp_from_reg_block(arch_info, reg_block);
  }
  scratch_end(scratch);
  return result;
}

internal B32
d_thread_get_module_tls_vaddr(D_Handle thread, D_Handle module, U64 *vaddr_out)
{
  B32 result = 0;
  
  //- rjf: resolve to demon
  DMN_Handle thread_dmn = d_dmn_from_handle(thread);
  DMN_Handle module_dmn = d_dmn_from_handle(module);
  
  //- rjf: read TLS vaddr
  if(!dmn_handle_match(thread_dmn, dmn_handle_zero()) &&
     !dmn_handle_match(module_dmn, dmn_handle_zero()))
  {
    //- rjf: local demon version
    if(thread.server_id == D_ServerID_LocalHost)
    {
      result = dmn_thread_get_module_tls_vaddr(thread_dmn, module_dmn, vaddr_out);
    }
    
    //- rjf: remote demon version
    else if(thread.server_id != 0)
    {
      Temp scratch = scratch_begin(0, 0);
      SOCK_Endpoint endpoint = d_endpoint_from_server_id(thread.server_id);
      DS_Msg msg = {DS_MsgKind_ThreadGetModuleTLSVAddr, .entity = thread_dmn, .module = module_dmn};
      DS_Response response = d_server_msg(scratch.arena, endpoint, &msg);
      result = response.good;
      if(vaddr_out)
      {
        vaddr_out[0] = response.vaddr;
      }
      scratch_end(scratch);
    }
  }
  
  return result;
}

//- rjf: thread register cache reading

internal void *
d_cached_reg_block_from_thread(Arena *arena, D_Handle handle)
{
  D_ThreadRegCache *cache = &d_ctrl_state->thread_reg_cache;
  D_Entity *thread_entity = d_entity_from_handle(handle);
  Arch arch = thread_entity->arch;
  ARCH_Info *arch_info = arch_info_from_arch(arch);
  U64 reg_block_size = arch_info->reg_block_size;
  U64 hash = d_hash_from_handle(handle);
  U64 slot_idx = hash%cache->slots_count;
  U64 stripe_idx = slot_idx%cache->stripes_count;
  D_ThreadRegCacheSlot *slot = &cache->slots[slot_idx];
  D_ThreadRegCacheStripe *stripe = &cache->stripes[stripe_idx];
  void *result = push_array(arena, U8, reg_block_size);
  MutexScopeW(stripe->rw_mutex)
  {
    // rjf: find existing node
    D_ThreadRegCacheNode *node = 0;
    for(D_ThreadRegCacheNode *n = slot->first; n != 0; n = n->next)
    {
      if(d_handle_match(n->handle, handle))
      {
        node = n;
        break;
      }
    }
    
    // rjf: allocate existing node
    if(!node)
    {
      node = push_array(stripe->arena, D_ThreadRegCacheNode, 1);
      DLLPushBack(slot->first, slot->last, node);
      node->handle     = handle;
      node->block_size = reg_block_size;
      node->block      = push_array(stripe->arena, U8, reg_block_size);
    }
    
    // rjf: copy from node
    if(node)
    {
      U64 current_reg_gen = d_reg_gen();
      B32 need_stale = 1;
      if(node->reg_gen != current_reg_gen && d_thread_read_reg_block(handle, result))
      {
        if(node != 0)
        {
          need_stale = 0;
          node->reg_gen = current_reg_gen;
          MemoryCopy(node->block, result, reg_block_size);
        }
      }
      if(need_stale)
      {
        MemoryCopy(result, node->block, reg_block_size);
      }
    }
  }
  return result;
}

internal U64
d_cached_ip_from_thread(D_Handle handle)
{
  Temp scratch = scratch_begin(0, 0);
  D_Entity *thread_entity = d_entity_from_handle(handle);
  Arch arch = thread_entity->arch;
  ARCH_Info *arch_info = arch_info_from_arch(arch);
  void *block = d_cached_reg_block_from_thread(scratch.arena, handle);
  U64 result = arch_ip_from_reg_block(arch_info, block);
  scratch_end(scratch);
  return result;
}

internal U64
d_cached_sp_from_thread(D_Handle handle)
{
  Temp scratch = scratch_begin(0, 0);
  D_Entity *thread_entity = d_entity_from_handle(handle);
  Arch arch = thread_entity->arch;
  ARCH_Info *arch_info = arch_info_from_arch(arch);
  void *block = d_cached_reg_block_from_thread(scratch.arena, handle);
  U64 result = arch_sp_from_reg_block(arch_info, block);
  scratch_end(scratch);
  return result;
}

////////////////////////////////
//~ rjf: Module Image Info Functions

//- rjf: module info stores / evictions

internal void
d_module_info_store(D_Handle module, Arena **stored_arena, D_ModuleInfo *info)
{
  D_ModuleInfoCache *cache = &d_ctrl_state->module_info_cache;
  U64 hash = d_hash_from_handle(module);
  U64 slot_idx = hash%cache->slots_count;
  D_ModuleInfoCacheSlot *slot = &cache->slots[slot_idx];
  Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
  MutexScopeW(stripe->rw_mutex)
  {
    D_ModuleInfoCacheNode *node = 0;
    for EachNode(n, D_ModuleInfoCacheNode, slot->first)
    {
      if(d_handle_match(n->module, module))
      {
        node = n;
        break;
      }
    }
    if(!node)
    {
      node = push_array(*stored_arena, D_ModuleInfoCacheNode, 1);
      DLLPushBack(slot->first, slot->last, node);
      node->module  = module;
      node->arena   = *stored_arena;
      node->v       = *info;
    }
  }
  *stored_arena = 0;
}

internal void
d_module_info_evict(D_Handle module)
{
  D_ModuleInfoCache *cache = &d_ctrl_state->module_info_cache;
  U64 hash = d_hash_from_handle(module);
  U64 slot_idx = hash%cache->slots_count;
  Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
  D_ModuleInfoCacheSlot *slot = &cache->slots[slot_idx];
  MutexScopeW(stripe->rw_mutex) for(;;)
  {
    D_ModuleInfoCacheNode *node = 0;
    for(D_ModuleInfoCacheNode *n = slot->first; n != 0; n = n->next)
    {
      if(d_handle_match(n->module, module))
      {
        node = n;
        break;
      }
    }
    if(node && access_pt_is_expired(&node->access_pt, .time = 0, .update_idxs = 0))
    {
      DLLRemove(slot->first, slot->last, node);
      arena_release(node->arena);
      break;
    }
    if(node)
    {
      cond_var_wait_rw_w(stripe->cv, stripe->rw_mutex, max_U64);
    }
    else
    {
      break;
    }
  }
}

//- rjf: cache lookups

internal D_ModuleInfo *
d_info_from_module(Access *access, D_Handle module)
{
  D_ModuleInfo *result = &d_module_info_nil;
  {
    D_ModuleInfoCache *cache = &d_ctrl_state->module_info_cache;
    U64 hash = d_hash_from_handle(module);
    U64 slot_idx = hash%cache->slots_count;
    D_ModuleInfoCacheSlot *slot = &cache->slots[slot_idx];
    Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
    MutexScopeR(stripe->rw_mutex) for(D_ModuleInfoCacheNode *n = slot->first; n != 0; n = n->next)
    {
      if(d_handle_match(n->module, module))
      {
        access_touch(access, &n->access_pt, stripe->cv);
        result = &n->v;
        break;
      }
    }
  }
  return result;
}

internal U64
d_entry_point_voff_from_module(D_Handle module_handle)
{
  Access *access = access_open();
  U64 result = d_info_from_module(access, module_handle)->entry_point_voff;
  access_close(access);
  return result;
}

internal U64
d_raddbg_attached_marker_voff_from_module(D_Handle module_handle)
{
  Access *access = access_open();
  U64 result = d_info_from_module(access, module_handle)->raddbg_attached_marker_voff;
  access_close(access);
  return result;
}

internal String8
d_initial_debug_info_path_from_module(Arena *arena, D_Handle module_handle)
{
  Access *access = access_open();
  String8 result = str8_copy(arena, d_info_from_module(access, module_handle)->local_debug_info_path);
  access_close(access);
  return result;
}

////////////////////////////////
//~ rjf: Server Cache Lookups

internal SOCK_Endpoint
d_endpoint_from_server_id(D_ServerID server_id)
{
  SOCK_Endpoint endpoint = {0};
  RWMutexScope(d_ctrl_state->open_server_cache.rw_mutex, 0)
  {
    U64 slot_idx = server_id%d_ctrl_state->open_server_cache.slots_count;
    for(D_OpenServerNode *n = d_ctrl_state->open_server_cache.slots[slot_idx].first; n != 0; n = n->next)
    {
      if(n->server_id == server_id)
      {
        endpoint = n->endpoint;
        break;
      }
    }
  }
  return endpoint;
}

////////////////////////////////
//~ rjf: Server Sends/Receives

internal D_ServerIOCtx
d_server_io_begin(void)
{
  D_ServerIOCtx result = {0};
  RWMutexScope(d_ctrl_state->sock_ring_alloc_rw_mutex, 1) for(;;)
  {
    if(d_ctrl_state->free_sock_ring)
    {
      D_SockRingSlot *sock_ring = d_ctrl_state->free_sock_ring;
      SLLStackPop(d_ctrl_state->free_sock_ring);
      result.ring_id = (U16)(sock_ring - d_ctrl_state->sock_rings);
      break;
    }
    cond_var_wait_rw_w(d_ctrl_state->sock_ring_alloc_cv, d_ctrl_state->sock_ring_alloc_rw_mutex, max_U64);
  }
  return result;
}

internal B32
d_server_io_send_msg(D_ServerIOCtx ctx, SOCK_Endpoint endpoint, DS_Msg *msg)
{
  Temp scratch = scratch_begin(0, 0);
  
  // rjf: unpack ctx
  GuardedRing *completion_ring = d_ctrl_state->sock_rings[ctx.ring_id].completion_ring;
  
  // rjf: msg -> packets
  DS_Msg msg_copy = {0};
  MemoryCopyStruct(&msg_copy, msg);
  msg_copy.msg_id = d_packet_msg_id(ctx.ring_id, 0);
  String8 data = ds_data_from_msg(scratch.arena, &msg_copy);
  String8List packets = ds_packets_from_data(scratch.arena, DS_PacketKind_Msg, data);
  
  // rjf: send all packets
  RWMutexScope(d_ctrl_state->sock_send_mutex, 1)
  {
    for EachNode(n, String8Node, packets.first)
    {
      sock_send(d_ctrl_state->sock_session, endpoint, SOCK_Protocol_TCP, n->string, max_U64, .out_ring = completion_ring);
    }
  }
  
  // rjf: wait for send completions
  B32 result = 1;
  for EachIndex(idx, packets.node_count)
  {
    SOCK_SendCompletion completion = {0};
    sock_wait_for_send_completion(completion_ring, &completion, max_U64);
    result = result && completion.good;
  }
  
  scratch_end(scratch);
  return result;
}

internal DS_Response
d_server_io_recv_response(Arena *arena, D_ServerIOCtx ctx)
{
  Temp scratch = scratch_begin(&arena, 1);
  
  // rjf: unpack ctx
  D_SockRingSlot *sock_ring = d_ctrl_state->sock_rings + ctx.ring_id;
  GuardedRing *guarded_ring = sock_ring->recv_ring;
  
  // rjf: read packet group
  String8List packets = {0};
  {
    RingGuard g = guarded_ring_open(guarded_ring);
    for(B32 done = 0; !done;)
    {
      U64 packet_size = 0;
      if(guarded_ring_read_struct_or_wait(&g, &packet_size, max_U64))
      {
        U8 *packet_data = push_array(scratch.arena, U8, packet_size);
        guarded_ring_read_or_wait(&g, packet_size, packet_data, max_U64);
        String8 packet = str8(packet_data, packet_size);
        if(packet.size >= sizeof(DS_PacketHeader))
        {
          DS_PacketHeader *header = (DS_PacketHeader *)packet.str;
          str8_list_push(scratch.arena, &packets, packet);
          if(header->flags & DS_PacketFlag_Terminal)
          {
            done = 1;
          }
        }
      }
    }
    guarded_ring_close(&g);
  }
  
  // rjf: packet group -> data
  DS_PacketKind packet_kind = DS_PacketKind_Null;
  String8 data = ds_data_from_packets(scratch.arena, packets, &packet_kind);
  
  // rjf: data -> response
  DS_Response response = {0};
  if(packet_kind == DS_PacketKind_Response)
  {
    response = ds_response_from_data(data);
  }
  
  scratch_end(scratch);
  return response;
}

internal void
d_server_io_end(D_ServerIOCtx ctx)
{
  RWMutexScope(d_ctrl_state->sock_ring_alloc_rw_mutex, 1)
  {
    D_SockRingSlot *sock_ring = d_ctrl_state->sock_rings + ctx.ring_id;
    SLLStackPush(d_ctrl_state->free_sock_ring, sock_ring);
  }
  cond_var_broadcast(d_ctrl_state->sock_ring_alloc_cv);
}

internal DS_Response
d_server_msg(Arena *arena, SOCK_Endpoint endpoint, DS_Msg *msg)
{
  DS_Response response = {0};
  D_ServerIOCtx ctx = d_server_io_begin();
  if(d_server_io_send_msg(ctx, endpoint, msg))
  {
    response = d_server_io_recv_response(arena, ctx);
  }
  d_server_io_end(ctx);
  return response;
}

////////////////////////////////
//~ rjf: Unwinding Functions

internal D_Unwind
d_unwind_from_thread(Arena *arena, D_Handle thread, U64 endt_us)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(&arena, 1);
  D_Unwind unwind = { .flags = D_UnwindFlag_Error };
  
  //////////////////////////////
  //- rjf: grab generations pre-unwind computing
  //
  U64 mem_gen = d_mem_gen();
  U64 reg_gen = d_reg_gen();
  
  //////////////////////////////
  //- rjf: unpack args
  //
  D_Entity *thread_entity = d_entity_from_handle(thread);
  D_Entity *process_entity = thread_entity->parent;
  Arch arch = thread_entity->arch;
  ARCH_Info *arch_info = arch_info_from_arch(arch);
  U64 arch_reg_block_size = arch_info->reg_block_size;
  
  //////////////////////////////
  //- rjf: grab initial register block
  //
  void *regs_block = d_cached_reg_block_from_thread(scratch.arena, thread);
  B32 regs_block_good = (arch != Arch_Null && regs_block != 0);
  void *regs_block_restore = push_array(scratch.arena, U8, arch_reg_block_size);
  
  //////////////////////////////
  //- rjf: set up empty memory map (will be lazily filled out via unwinding)
  //
  MemoryMap memory_map = {0};
  
  //////////////////////////////
  //- rjf: push one frame for register block we already have
  //
  D_UnwindFrameNode *first_frame_node = 0;
  D_UnwindFrameNode *last_frame_node = 0;
  U64 frame_node_count = 0;
  if(regs_block_good)
  {
    D_UnwindFrameNode *frame_node = push_array(scratch.arena, D_UnwindFrameNode, 1);
    D_UnwindFrame *f = &frame_node->v;
    f->regs = push_array_no_zero(arena, U8, arch_reg_block_size);
    MemoryCopy(f->regs, regs_block, arch_reg_block_size);
    DLLPushBack(first_frame_node, last_frame_node, frame_node);
    frame_node_count += 1;
  }
  
  //////////////////////////////
  //- rjf: loop & unwind
  //
  if(regs_block_good)
  {
    unwind.flags = 0;
    for(;!unwind.flags;)
    {
      U64 start_ip = arch_ip_from_reg_block(arch_info, regs_block);
      U64 start_sp = arch_sp_from_reg_block(arch_info, regs_block);
      
      //- rjf: cancel on zero rip (except the top frame)
      if(start_ip == 0 && frame_node_count > 1)
      {
        break;
      }
      
      //- rjf: open access for this step
      Access *access = access_open();
      
      //- rjf: ip -> module / unpack
      D_Entity *module_entity = d_module_from_process_vaddr(process_entity, start_ip);
      D_ModuleInfo *module_info = d_info_from_module(access, module_entity->handle);
      UWND_Unwinder unwinder = module_info->unwinder;
      UWND_ModuleInfo unwinder_module_info = {module_entity->vaddr_range.min, module_info->unwind_info};
      
      //- rjf: thread * module -> tls vaddr
      U64 tls_vaddr = 0;
      d_thread_get_module_tls_vaddr(thread_entity->handle, module_entity->handle, &tls_vaddr);
      
      //- rjf: clear memory map every so many frames, heuristically. preemptively pull in next 4k of stack.
      if(frame_node_count%10 == 0)
      {
        // rjf: compute the next 4k of stack memory addresses
        U64 sp_rounded_down = AlignDownPow2(start_sp, KB(4));
        Rng1U64 top_of_stack_vaddr_range = r1u64(sp_rounded_down, sp_rounded_down+KB(4));
        
        // rjf: determine if we already have this stack
        B32 already_have_this_portion_of_stack = 0;
        for(MemoryMapRangeNode *n = memory_map.first_range; n != 0; n = n->next)
        {
          if(n->v.vaddr_range.min == top_of_stack_vaddr_range.min && n->v.vaddr_range.max == top_of_stack_vaddr_range.max)
          {
            already_have_this_portion_of_stack = 1;
            break;
          }
        }
        
        // rjf: if we've moved to a new 4k region of stack, clear memory map, read the new portion of stack, & push
        if(!already_have_this_portion_of_stack)
        {
          MemoryZeroStruct(&memory_map);
          String8 data = d_data_from_process_vaddr_range(scratch.arena, process_entity->handle, top_of_stack_vaddr_range, 0);
          memory_map_push(scratch.arena, &memory_map, top_of_stack_vaddr_range, data.str);
        }
      }
      
      //- rjf: do one unwind step
      B32 step_is_good = 0;
      for(;!unwind.flags && !step_is_good;)
      {
        // rjf: remember registers pre-step
        MemoryCopy(regs_block_restore, regs_block, arch_reg_block_size);
        
        // rjf: try step
        U64 cfa = 0;
        UWND_StepResult step = uwnd_step(unwinder, arch, &memory_map, &unwinder_module_info, tls_vaddr, regs_block, &cfa);
        
        // rjf: if the step failed -> restore original register values
        if(step.status != UWND_StepStatus_Good)
        {
          MemoryCopy(regs_block, regs_block_restore, arch_reg_block_size);
        }
        
        // rjf: if we failed to read memory, read that memory, and add to memory map.
        //
        // first, we try to read that memory, but rounded up/down to 4k boundaries. if that fails,
        // we just fall back to doing a tiny read.
        //
        // this is a bit aggressive, e.g. we read a whole 4k chunk even if we just touch a small
        // # of bytes in that chunk, but this is likely more optimal on average, and it avoids
        // tons of roundtrips, which matters especially when doing remote debugging.
        //
        // if it can't be read at all, the unwind fails.
        //
        if(step.status == UWND_StepStatus_FailedMemoryRead)
        {
          // rjf: try reading the 4K-granularity chunks containing this read.
          B32 read_good = 0;
          {
            Rng1U64 missed_read_vaddr_range_rounded = r1u64(AlignDownPow2(step.missed_read_vaddr_range.min, KB(4)),
                                                            AlignPow2(step.missed_read_vaddr_range.max, KB(4)));
            U64 size_desired = dim_1u64(missed_read_vaddr_range_rounded);
            U8 *data = push_array(scratch.arena, U8, size_desired);
            U64 size = d_process_read(process_entity->handle, missed_read_vaddr_range_rounded, data);
            if(size == size_desired)
            {
              memory_map_push(scratch.arena, &memory_map, missed_read_vaddr_range_rounded, data);
              read_good = 1;
            }
          }
          
          // rjf: if read still isn't good, try just reading the part we need.
          if(!read_good)
          {
            U64 size_desired = dim_1u64(step.missed_read_vaddr_range);
            U8 *data = push_array(scratch.arena, U8, size_desired);
            U64 size = d_process_read(process_entity->handle, step.missed_read_vaddr_range, data);
            if(size == size_desired)
            {
              memory_map_push(scratch.arena, &memory_map, step.missed_read_vaddr_range, data);
              read_good = 1;
            }
          }
          
          // rjf: if read still isn't good, we failed.
          if(!read_good)
          {
            unwind.flags |= D_UnwindFlag_Error;
          }
        }
        
        // rjf: if the step itself failed, we just fail out.
        else if(step.status == UWND_StepStatus_Error)
        {
          unwind.flags |= D_UnwindFlag_Error;
        }
        
        // rjf: if the step worked, we're good. equip this step's CFA to the previously added frame,
        // then exit the step loop.
        else if(step.status == UWND_StepStatus_Good)
        {
          last_frame_node->v.cfa = cfa;
          step_is_good = 1;
        }
      }
      
      //- rjf: push successful steps to frame list - we disqualify steps that are:
      //
      // (a) bad
      // (b) advance ip to 0
      // (c) do not modify either ip *or* sp (just one is fine)
      //
      B32 step_made_progress = (arch_ip_from_reg_block(arch_info, regs_block) != start_ip ||
                                arch_sp_from_reg_block(arch_info, regs_block) != start_sp);
      if(step_is_good && step_made_progress && arch_ip_from_reg_block(arch_info, regs_block) != 0)
      {
        D_UnwindFrameNode *frame_node = push_array(scratch.arena, D_UnwindFrameNode, 1);
        D_UnwindFrame *f = &frame_node->v;
        f->regs = push_array_no_zero(arena, U8, arch_reg_block_size);
        MemoryCopy(f->regs, regs_block, arch_reg_block_size);
        DLLPushBack(first_frame_node, last_frame_node, frame_node);
        frame_node_count += 1;
      }
      
      //- rjf: close access
      access_close(access);
      
      //- rjf: exit if we made no progress on the unwind
      if(!step_made_progress)
      {
        break;
      }
    }
  }
  
  //- rjf: if we failed, but our generations changed, mark the 'stale' bit
  if(unwind.flags & D_UnwindFlag_Error)
  {
    U64 post_reg_gen = d_reg_gen();
    U64 post_mem_gen = d_mem_gen();
    if(post_reg_gen != reg_gen ||
       post_mem_gen != mem_gen)
    {
      unwind.flags |= D_UnwindFlag_Stale;
    }
  }
  
  //- rjf: bake frames list into result array
  {
    unwind.frames.count = frame_node_count;
    unwind.frames.v = push_array(arena, D_UnwindFrame, unwind.frames.count);
    U64 idx = 0;
    for(D_UnwindFrameNode *n = first_frame_node; n != 0; n = n->next, idx += 1)
    {
      unwind.frames.v[idx] = n->v;
    }
  }
  
  scratch_end(scratch);
  ProfEnd();
  return unwind;
}

////////////////////////////////
//~ rjf: Call Stack Building Functions

internal D_CallStack
d_call_stack_from_unwind(Arena *arena, D_Entity *process, D_Unwind *base_unwind)
{
  Temp scratch = scratch_begin(&arena, 1);
  Access *access = access_open();
  Arch arch = process->arch;
  D_CallStack result = {0};
  {
    typedef struct FrameNode FrameNode;
    struct FrameNode
    {
      FrameNode *next;
      D_CallStackFrame v;
    };
    
    //- rjf: gather all frames
    FrameNode *first_frame = 0;
    FrameNode *last_frame = 0;
    U64 frame_count = 0;
    for(U64 base_frame_idx = 0; base_frame_idx < base_unwind->frames.count; base_frame_idx += 1)
    {
      // rjf: unpack
      ARCH_Info *arch_info = arch_info_from_arch(arch);
      D_UnwindFrame *src = &base_unwind->frames.v[base_frame_idx];
      U64 rip_vaddr = arch_ip_from_reg_block(arch_info, src->regs);
      D_Entity *module = d_module_from_process_vaddr(process, rip_vaddr);
      U64 rip_voff = d_voff_from_vaddr(module, rip_vaddr);
      DI_Key dbgi_key = d_dbgi_key_from_module(module);
      RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
      RDI_Scope *scope = rdi_scope_from_voff(rdi, rip_voff);
      
      // rjf: build inline frames (minus parent & inline depth)
      FrameNode *first_inline_frame = 0;
      FrameNode *last_inline_frame = 0;
      U64 inline_frame_count = 0;
      for(RDI_Scope *s = scope;
          s->inline_site_idx != 0;
          s = rdi_element_from_name_idx(rdi, Scopes, s->parent_scope_idx))
      {
        FrameNode *dst_inline = push_array(scratch.arena, FrameNode, 1);
        if(first_inline_frame == 0)
        {
          first_inline_frame = dst_inline;
        }
        last_inline_frame = dst_inline;
        SLLQueuePush(first_frame, last_frame, dst_inline);
        dst_inline->v.unwind_count = base_frame_idx;
        dst_inline->v.regs         = src->regs;
        dst_inline->v.cfa          = src->cfa;
        frame_count += 1;
        inline_frame_count += 1;
      }
      
      // rjf: build concrete frame
      FrameNode *dst_base = push_array(scratch.arena, FrameNode, 1);
      SLLQueuePush(first_frame, last_frame, dst_base);
      dst_base->v.unwind_count = base_frame_idx;
      dst_base->v.regs         = src->regs;
      dst_base->v.cfa          = src->cfa;
      frame_count += 1;
      
      // rjf: hook up inline frames to point to concrete frame, and to account for inline depth
      U64 inline_frame_idx = 0;
      for(FrameNode *inline_frame = first_inline_frame; inline_frame != 0; inline_frame = inline_frame->next, inline_frame_idx += 1)
      {
        inline_frame->v.inline_depth = inline_frame_count - inline_frame_idx;
        if(inline_frame == last_inline_frame)
        {
          break;
        }
      }
    }
    
    //- rjf: package
    result.frames_count = frame_count; 
    result.frames = push_array(arena, D_CallStackFrame, result.frames_count);
    result.concrete_frames_count = base_unwind->frames.count;
    result.concrete_frames = push_array(arena, D_CallStackFrame *, result.concrete_frames_count);
    {
      U64 idx = 0;
      U64 concrete_idx = 0;
      for(FrameNode *n = first_frame; n != 0; n = n->next, idx += 1)
      {
        MemoryCopyStruct(&result.frames[idx], &n->v);
        if(n->v.inline_depth == 0 && concrete_idx < result.concrete_frames_count)
        {
          result.concrete_frames[concrete_idx] = &result.frames[idx];
          concrete_idx += 1;
        }
      }
    }
  }
  access_close(access);
  scratch_end(scratch);
  return result;
}

internal D_CallStackFrame *
d_call_stack_frame_from_unwind_and_inline_depth(D_CallStack *call_stack, U64 unwind_count, U64 inline_depth)
{
  D_CallStackFrame *f = 0;
  {
    U64 base_frame_idx = 0;
    for(U64 idx = 0; idx < call_stack->frames_count; idx += 1)
    {
      if(call_stack->frames[idx].inline_depth == 0)
      {
        if(base_frame_idx == unwind_count)
        {
          f = &call_stack->frames[idx];
          break;
        }
        base_frame_idx += 1;
      }
    }
    if(f != 0 && call_stack->frames + inline_depth < f)
    {
      f -= inline_depth;
    }
  }
  return f;
}

////////////////////////////////
//~ rjf: Halting All Attached Processes

internal void
d_halt(void)
{
  dmn_halt(0, 0);
}

////////////////////////////////
//~ rjf: Shared Accessor Functions

//- rjf: generation counters

internal U64
d_run_gen(void)
{
  U64 result = ins_atomic_u64_eval(&d_ctrl_state->run_gen);
  return result;
}

internal U64
d_mem_gen(void)
{
  U64 result = ins_atomic_u64_eval(&d_ctrl_state->mem_gen);
  return result;
}

internal U64
d_reg_gen(void)
{
  U64 result = ins_atomic_u64_eval(&d_ctrl_state->reg_gen);
  return result;
}

//- rjf: name -> register/alias hash tables, for eval

internal E_String2NumMap *
d_string2reg_from_arch(Arch arch)
{
  return &d_ctrl_state->arch_string2reg_tables[arch];
}

////////////////////////////////
//~ rjf: Control-Thread Functions

//- rjf: user -> control thread communication

internal B32
d_u2c_push_msgs(D_MsgList *msgs, U64 endt_us)
{
  Temp scratch = scratch_begin(0, 0);
  String8 msgs_srlzed_baked = d_serialized_string_from_msg_list(scratch.arena, msgs);
  B32 good = 0;
  MutexScope(d_ctrl_state->u2c_ring_mutex) for(;;)
  {
    U64 unconsumed_size = (d_ctrl_state->u2c_ring_write_pos-d_ctrl_state->u2c_ring_read_pos);
    U64 available_size = d_ctrl_state->u2c_ring_size-unconsumed_size;
    U64 needed_size = sizeof(msgs_srlzed_baked.size) + msgs_srlzed_baked.size;
    if(available_size >= needed_size)
    {
      d_ctrl_state->u2c_ring_write_pos += wrapped_write_struct(d_ctrl_state->u2c_ring_base, d_ctrl_state->u2c_ring_size, d_ctrl_state->u2c_ring_write_pos, &msgs_srlzed_baked.size);
      d_ctrl_state->u2c_ring_write_pos += wrapped_write(d_ctrl_state->u2c_ring_base, d_ctrl_state->u2c_ring_size, d_ctrl_state->u2c_ring_write_pos, msgs_srlzed_baked.str, msgs_srlzed_baked.size);
      good = 1;
      break;
    }
    if(now_time_us() >= endt_us)
    {
      break;
    }
    cond_var_wait(d_ctrl_state->u2c_ring_cv, d_ctrl_state->u2c_ring_mutex, endt_us);
  }
  if(good)
  {
    cond_var_broadcast(d_ctrl_state->u2c_ring_cv);
  }
  scratch_end(scratch);
  return good;
}

internal D_MsgList
d_u2c_pop_msgs(Arena *arena)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8 msgs_srlzed_baked = {0};
  MutexScope(d_ctrl_state->u2c_ring_mutex) for(;;)
  {
    U64 unconsumed_size = (d_ctrl_state->u2c_ring_write_pos-d_ctrl_state->u2c_ring_read_pos);
    if(unconsumed_size >= sizeof(U64))
    {
      U64 size_to_decode = 0;
      d_ctrl_state->u2c_ring_read_pos += wrapped_read_struct(d_ctrl_state->u2c_ring_base, d_ctrl_state->u2c_ring_size, d_ctrl_state->u2c_ring_read_pos, &size_to_decode);
      msgs_srlzed_baked.size = size_to_decode;
      msgs_srlzed_baked.str = push_array_no_zero(scratch.arena, U8, msgs_srlzed_baked.size);
      d_ctrl_state->u2c_ring_read_pos += wrapped_read(d_ctrl_state->u2c_ring_base, d_ctrl_state->u2c_ring_size, d_ctrl_state->u2c_ring_read_pos, msgs_srlzed_baked.str, size_to_decode);
      break;
    }
    cond_var_wait(d_ctrl_state->u2c_ring_cv, d_ctrl_state->u2c_ring_mutex, max_U64);
  }
  cond_var_broadcast(d_ctrl_state->u2c_ring_cv);
  D_MsgList msgs = d_msg_list_from_serialized_string(arena, msgs_srlzed_baked);
  scratch_end(scratch);
  return msgs;
}

//- rjf: control -> user thread communication

internal void
d_c2u_push_events(D_EventList *events)
{
  if(events->count != 0) ProfScope("d_c2u_push_events")
  {
    MutexScopeW(d_ctrl_state->ctrl_thread_entity_ctx_rw_mutex)
    {
      d_entity_store_apply_events(d_ctrl_state->ctrl_thread_entity_store, events);
    }
    for(D_EventNode *n = events->first; n != 0; n = n ->next)
    {
      Temp scratch = scratch_begin(0, 0);
      String8 event_srlzed = d_serialized_string_from_event(scratch.arena, &n->v, d_ctrl_state->c2u_ring_size-sizeof(U64));
      MutexScope(d_ctrl_state->c2u_ring_mutex) for(;;)
      {
        U64 unconsumed_size = (d_ctrl_state->c2u_ring_write_pos-d_ctrl_state->c2u_ring_read_pos);
        U64 available_size = d_ctrl_state->c2u_ring_size-unconsumed_size;
        U64 needed_size = sizeof(event_srlzed.size) + event_srlzed.size;
        if(available_size >= needed_size)
        {
          d_ctrl_state->c2u_ring_write_pos += wrapped_write_struct(d_ctrl_state->c2u_ring_base, d_ctrl_state->c2u_ring_size, d_ctrl_state->c2u_ring_write_pos, &event_srlzed.size);
          d_ctrl_state->c2u_ring_write_pos += wrapped_write(d_ctrl_state->c2u_ring_base, d_ctrl_state->c2u_ring_size, d_ctrl_state->c2u_ring_write_pos, event_srlzed.str, event_srlzed.size);
          break;
        }
        cond_var_wait(d_ctrl_state->c2u_ring_cv, d_ctrl_state->c2u_ring_mutex, now_time_us()+100);
      }
      cond_var_broadcast(d_ctrl_state->c2u_ring_cv);
      if(d_ctrl_state->wakeup_hook != 0)
      {
        d_ctrl_state->wakeup_hook();
      }
      scratch_end(scratch);
    }
  }
}

internal D_EventList
d_c2u_pop_events(Arena *arena)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(&arena, 1);
  D_EventList events = {0};
  MutexScope(d_ctrl_state->c2u_ring_mutex) for(;;)
  {
    U64 unconsumed_size = (d_ctrl_state->c2u_ring_write_pos-d_ctrl_state->c2u_ring_read_pos);
    if(unconsumed_size >= sizeof(U64))
    {
      U64 size_to_decode = 0;
      d_ctrl_state->c2u_ring_read_pos += wrapped_read_struct(d_ctrl_state->c2u_ring_base, d_ctrl_state->c2u_ring_size, d_ctrl_state->c2u_ring_read_pos, &size_to_decode);
      String8 event_srlzed = {0};
      event_srlzed.size = size_to_decode;
      event_srlzed.str = push_array_no_zero(scratch.arena, U8, event_srlzed.size);
      d_ctrl_state->c2u_ring_read_pos += wrapped_read(d_ctrl_state->c2u_ring_base, d_ctrl_state->c2u_ring_size, d_ctrl_state->c2u_ring_read_pos, event_srlzed.str, event_srlzed.size);
      D_Event *new_event = d_event_list_push(arena, &events);
      *new_event = d_event_from_serialized_string(arena, event_srlzed);
    }
    else
    {
      break;
    }
  }
  cond_var_broadcast(d_ctrl_state->c2u_ring_cv);
  scratch_end(scratch);
  ProfEnd();
  return events;
}

//- rjf: entry point

internal void
d_ctrl_thread__entry_point(void *p)
{
  ThreadNameF("ctrl_thread");
  ProfBeginFunction();
  DMN_CtrlCtx *ctrl_ctx = dmn_ctrl_begin();
  log_select(d_ctrl_state->ctrl_thread_log);
  d_select_entity_ctx(&d_ctrl_state->ctrl_thread_entity_store->ctx);
  
  //- rjf: loop
  Temp scratch = scratch_begin(0, 0);
  for(;;)
  {
    temp_end(scratch);
    log_scope_begin();
    
    //- rjf: get next messages
    D_MsgList msgs = d_u2c_pop_msgs(scratch.arena);
    
    //- rjf: process messages
    DMN_CtrlExclusiveAccessScope
    {
      ins_atomic_u64_eval_assign(&d_ctrl_state->ctrl_thread_run_state, 1);
      for(D_MsgNode *msg_n = msgs.first; msg_n != 0; msg_n = msg_n->next)
      {
        D_Msg *msg = &msg_n->v;
        {
          log_infof("user2ctrl_msg:{kind:\"%S\"}\n", d_string_from_msg_kind(msg->kind));
        }
        
        //- rjf: reset per-message state
        ProfScope("reset per-message state")
        {
          arena_clear(d_ctrl_state->ctrl_thread_msg_process_arena);
          d_ctrl_state->module_req_cache_slots_count = 4096;
          d_ctrl_state->module_req_cache_slots = push_array(d_ctrl_state->ctrl_thread_msg_process_arena, D_ModuleReqCacheNode *, d_ctrl_state->module_req_cache_slots_count);
          MemoryZeroStruct(&d_ctrl_state->msg_user_bp_touched_files);
          MemoryZeroStruct(&d_ctrl_state->msg_user_bp_touched_symbols);
          MemoryCopyArray(d_ctrl_state->exception_code_filters, msg->exception_code_filters);
          d_ctrl_state->auto_download_debug_info = msg->auto_download_debug_info;
        }
        
        //- rjf: gather all touched symbols by user breakpoints
        {
          Temp scratch = scratch_begin(0, 0);
          for(D_BreakpointNode *n = msg->user_bps.first; n != 0; n = n->next)
          {
            if(n->v.vaddr_expr.size == 0)
            {
              continue;
            }
            E_Parse addr_parse = e_push_parse_from_string(scratch.arena, n->v.vaddr_expr);
            E_Parse cnd_parse = e_push_parse_from_string(scratch.arena, n->v.condition);
            E_Expr *exprs[] = {addr_parse.expr, cnd_parse.expr};
            for EachElement(idx, exprs)
            {
              typedef struct ExprWalkTask ExprWalkTask;
              struct ExprWalkTask
              {
                ExprWalkTask *next;
                E_Expr *expr;
              };
              ExprWalkTask start_task = {0, exprs[idx]};
              ExprWalkTask *first_task = &start_task;
              for(ExprWalkTask *t = first_task; t != 0; t = t->next)
              {
                E_Expr *expr = t->expr;
                if(expr->ref != &e_expr_nil)
                {
                  expr = expr->ref;
                }
                if(expr->kind == E_ExprKind_LeafIdentifier)
                {
                  str8_list_push(d_ctrl_state->ctrl_thread_msg_process_arena, &d_ctrl_state->msg_user_bp_touched_symbols, expr->string);
                }
                if(expr->next != &e_expr_nil)
                {
                  ExprWalkTask *task = push_array(scratch.arena, ExprWalkTask, 1);
                  task->expr = expr->next;
                  task->next = t->next;
                  t->next = task;
                }
                if(expr->first != &e_expr_nil)
                {
                  ExprWalkTask *task = push_array(scratch.arena, ExprWalkTask, 1);
                  task->expr = expr->first;
                  task->next = t->next;
                  t->next = task;
                }
              }
            }
          }
          scratch_end(scratch);
        }
        
        //- rjf: gather all touched files by user breakpoints
        for(D_BreakpointNode *n = msg->user_bps.first; n != 0; n = n->next)
        {
          if(n->v.file_path.size == 0) { continue; }
          str8_list_push(d_ctrl_state->ctrl_thread_msg_process_arena, &d_ctrl_state->msg_user_bp_touched_files, n->v.file_path);
        }
        
        //- rjf: process message
        switch(msg->kind)
        {
          case D_MsgKind_Null:
          case D_MsgKind_COUNT:{}break;
          
          //- rjf: remote debuggers
          case D_MsgKind_OpenRemoteServer: {d_ctrl_thread__open_remote_server(ctrl_ctx, msg);}break;
          case D_MsgKind_CloseRemoteServer:{d_ctrl_thread__close_remote_server(ctrl_ctx, msg);}break;
          
          //- rjf: target operations
          case D_MsgKind_Launch:            {d_ctrl_thread__launch              (ctrl_ctx, msg);}break;
          case D_MsgKind_Attach:            {d_ctrl_thread__attach              (ctrl_ctx, msg);}break;
          case D_MsgKind_OpenCrashDump:     {d_ctrl_thread__open_crash_dump     (ctrl_ctx, msg);}break;
          case D_MsgKind_Kill:              {d_ctrl_thread__kill                (ctrl_ctx, msg);}break;
          case D_MsgKind_KillAll:           {d_ctrl_thread__kill_all            (ctrl_ctx, msg);}break;
          case D_MsgKind_Detach:            {d_ctrl_thread__detach              (ctrl_ctx, msg);}break;
          case D_MsgKind_Run:               {d_ctrl_thread__run                 (ctrl_ctx, msg);}break;
          case D_MsgKind_SingleStep:        {d_ctrl_thread__single_step         (ctrl_ctx, msg);}break;
          
          //- rjf: configuration
          case D_MsgKind_SetUserEntryPoints:
          {
            arena_clear(d_ctrl_state->user_entry_point_arena);
            MemoryZeroStruct(&d_ctrl_state->user_entry_points);
            for(String8Node *n = msg->entry_points.first; n != 0; n = n->next)
            {
              str8_list_push(d_ctrl_state->user_entry_point_arena, &d_ctrl_state->user_entry_points, n->string);
            }
          }break;
          case D_MsgKind_SetModuleDebugInfoPath:
          {
            String8 path = msg->path;
            D_Entity *module = d_entity_from_handle(msg->entity);
            if(module != &d_entity_nil)
            {
              D_Entity *debug_info_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
              DI_Key old_dbgi_key = di_key_from_path_timestamp(debug_info_path->string, debug_info_path->timestamp);
              di_close(old_dbgi_key, 0);
              MutexScopeW(d_ctrl_state->ctrl_thread_entity_ctx_rw_mutex)
              {
                d_entity_equip_string(d_ctrl_state->ctrl_thread_entity_store, debug_info_path, path_normalized_from_string(scratch.arena, path));
              }
              U64 new_dbgi_timestamp = properties_from_file_path(path).modified;
              debug_info_path->timestamp = new_dbgi_timestamp;
              DI_Key new_dbgi_key = di_key_from_path_timestamp(debug_info_path->string, new_dbgi_timestamp);
              di_open(new_dbgi_key);
              D_EventList evts = {0};
              D_Event *evt = d_event_list_push(scratch.arena, &evts);
              evt->kind       = D_EventKind_ModuleDebugInfoPathChange;
              evt->entity     = msg->entity;
              evt->string     = path;
              evt->timestamp  = new_dbgi_timestamp;
              d_c2u_push_events(&evts);
            }
          }break;
          case D_MsgKind_FreezeThread:
          {
            D_EventList evts = {0};
            D_Event *evt = d_event_list_push(scratch.arena, &evts);
            evt->kind       = D_EventKind_ThreadFrozen;
            evt->entity     = msg->entity;
            d_c2u_push_events(&evts);
          }break;
          case D_MsgKind_ThawThread:
          {
            D_EventList evts = {0};
            D_Event *evt = d_event_list_push(scratch.arena, &evts);
            evt->kind       = D_EventKind_ThreadThawed;
            evt->entity     = msg->entity;
            d_c2u_push_events(&evts);
          }break;
        }
      }
      ins_atomic_u64_eval_assign(&d_ctrl_state->ctrl_thread_run_state, 0);
    }
    ins_atomic_u64_inc_eval(&d_ctrl_state->run_gen);
    ins_atomic_u64_inc_eval(&d_ctrl_state->mem_gen);
    ins_atomic_u64_inc_eval(&d_ctrl_state->reg_gen);
    
    //- rjf: update thread register cache
    ProfScope("update thread register cache")
    {
      D_EntityArray threads = d_entity_array_from_kind(D_EntityKind_Thread);
      for EachIndex(idx, threads.count)
      {
        Temp scratch = scratch_begin(0, 0);
        d_cached_reg_block_from_thread(scratch.arena, threads.v[idx]->handle);
        scratch_end(scratch);
      }
    }
    
    //- rjf: gather & output logs
    d_ctrl_thread__end_and_flush_log();
  }
  
  scratch_end(scratch);
  ProfEnd();
}

//- rjf: breakpoint resolution

internal void
d_ctrl_thread__append_resolved_module_user_bp_traps(Arena *arena, D_EvalScope *eval_scope, D_Handle process, D_Handle module, D_BreakpointList *user_bps, DMN_TrapChunkList *traps_out)
{
  if(user_bps->first == 0) { return; }
  ProfBeginFunction();
  Temp scratch = scratch_begin(&arena, 1);
  Access *access = eval_scope->access;
  D_Entity *module_entity = d_entity_from_handle(module);
  D_Entity *debug_info_path_entity = d_entity_child_from_kind(module_entity, D_EntityKind_DebugInfoPath);
  DMN_Handle process_dmn = d_dmn_from_handle(process);
  String8 dbgi_path = debug_info_path_entity->string;
  String8 module_path = module_entity->string;
  DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(debug_info_path_entity);
  RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
  U64 base_vaddr = module_entity->vaddr_range.min;
  for(D_BreakpointNode *n = user_bps->first; n != 0; n = n->next)
  {
    D_Breakpoint *bp = &n->v;
    
    //- rjf: file:line-based breakpoints
    if(bp->file_path.size != 0)
    {
      // rjf: unpack & normalize
      TxtPt pt = bp->pt;
      String8 filename = bp->file_path;
      String8 filename_normalized = str8_copy(scratch.arena, filename);
      for(U64 idx = 0; idx < filename_normalized.size; idx += 1)
      {
        filename_normalized.str[idx] = lower_from_char(filename_normalized.str[idx]);
        filename_normalized.str[idx] = correct_slash_from_char(filename_normalized.str[idx]);
      }
      
      // rjf: gather filename candidates - the path passed down by the frontend *may*
      // exactly match what the debug info stores, but it may be absolute whereas our
      // debug info stores relative paths. so we'll try both.
      String8 filename_candidates[] =
      {
        filename_normalized,
        path_relative_dst_from_absolute_dst_src(scratch.arena, filename_normalized, str8_chop_last_slash(dbgi_path)),
        path_relative_dst_from_absolute_dst_src(scratch.arena, filename_normalized, str8_chop_last_slash(module_path)),
      };
      
      // rjf: filename -> src_id
      U32 src_id = 0;
      {
        RDI_NameMap *mapptr = rdi_element_from_name_idx(rdi, NameMaps, RDI_NameMapKind_NormalSourcePaths);
        if(mapptr != 0)
        {
          RDI_ParsedNameMap map = {0};
          rdi_parsed_from_name_map(rdi, mapptr, &map);
          for EachElement(idx, filename_candidates)
          {
            RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, filename_candidates[idx].str, filename_candidates[idx].size);
            if(node != 0)
            {
              U32 id_count = 0;
              U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
              if(id_count > 0)
              {
                src_id = ids[0];
              }
            }
            if(src_id != 0)
            {
              break;
            }
          }
        }
      }
      
      // rjf: src_id * pt -> push
      if(src_id != 0)
      {
        RDI_SourceFile *src = rdi_element_from_name_idx(rdi, SourceFiles, src_id);
        RDI_SourceLineMap *src_line_map = rdi_element_from_name_idx(rdi, SourceLineMaps, src->source_line_map_idx);
        RDI_ParsedSourceLineMap line_map = {0};
        rdi_parsed_from_source_line_map(rdi, src_line_map, &line_map);
        U32 voff_count = 0;
        U64 *voffs = rdi_line_voffs_from_num(&line_map, pt.line, &voff_count);
        for(U32 i = 0; i < voff_count; i += 1)
        {
          U64 vaddr = voffs[i] + base_vaddr;
          DMN_Trap trap = {process_dmn, vaddr, (U64)bp};
          dmn_trap_chunk_list_push(arena, traps_out, 256, &trap);
        }
      }
    }
    
    //- rjf: expression-based breakpoints
    else if(bp->vaddr_expr.size != 0)
    {
      String8 expr = bp->vaddr_expr;
      E_Eval eval = e_eval_from_string(expr);
      U64 vaddr = eval.value.u64;
      if(eval.irtree.mode == E_Mode_Value)
      {
        vaddr = e_value_eval_from_eval(eval).value.u64;
      }
      if(vaddr != 0 || bp->flags != 0)
      {
        DMN_Trap trap = {process_dmn, vaddr, (U64)bp};
        trap.flags = d_dmn_trap_flags_from_breakpoint_flags(bp->flags);
        trap.size = bp->size;
        dmn_trap_chunk_list_push(arena, traps_out, 256, &trap);
      }
    }
  }
  scratch_end(scratch);
  ProfEnd();
}

internal void
d_ctrl_thread__append_resolved_process_user_bp_traps(Arena *arena, D_EvalScope *eval_scope, D_Handle process, D_BreakpointList *user_bps, DMN_TrapChunkList *traps_out)
{
  DMN_Handle process_dmn = d_dmn_from_handle(process);
  for(D_BreakpointNode *n = user_bps->first; n != 0; n = n->next)
  {
    D_Breakpoint *bp = &n->v;
    if(bp->vaddr_expr.size != 0)
    {
      String8 expr = bp->vaddr_expr;
      E_Value value = e_value_from_string(expr);
      if(value.u64 != 0 || bp->flags != 0)
      {
        DMN_Trap trap = {process_dmn, value.u64, (U64)bp};
        trap.flags = d_dmn_trap_flags_from_breakpoint_flags(bp->flags);
        trap.size = bp->size;
        dmn_trap_chunk_list_push(arena, traps_out, 256, &trap);
      }
    }
  }
}

internal void
d_ctrl_thread__append_program_defined_bp_traps(Arena *arena, D_Entity *bp, DMN_TrapChunkList *traps_out)
{
  D_Entity *process = bp->parent;
  DMN_Handle process_dmn = d_dmn_from_handle(process->handle);
  DMN_Trap trap =
  {
    .process = process_dmn,
    .vaddr   = bp->vaddr_range.min,
    .id      = ((U64)bp|bit64),
    .flags   = d_dmn_trap_flags_from_breakpoint_flags(bp->bp_flags),
    .size    = (U32)dim_1u64(bp->vaddr_range),
  };
  dmn_trap_chunk_list_push(arena, traps_out, 256, &trap);
}

//- rjf: dump process closing work

internal void
d_ctrl_thread__close_dump_process(D_MsgID msg_id, D_Handle process)
{
  // rjf: unpack dump cache
  D_DumpCache *cache = &d_ctrl_state->dump_cache;
  U64 hash = d_hash_from_handle(process);
  U64 slot_idx = hash%cache->slots_count;
  Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
  
  // rjf: remove node from cache
  D_DumpNode *node = 0;
  {
    RWMutexScope(stripe->rw_mutex, 1)
    {
      for(D_DumpNode *n = cache->slots[slot_idx].first; n != 0; n = n->next)
      {
        if(d_handle_match(n->process, process))
        {
          node = n;
          break;
        }
      }
      if(node != 0)
      {
        DLLRemove(cache->slots[slot_idx].first, cache->slots[slot_idx].last, node);
      }
    }
  }
  
  // rjf: evict module infos
  for EachIndex(idx, node->modules_count)
  {
    d_module_info_evict(node->modules[idx].module_handle);
  }
  
  // rjf: close debug infos
  for EachIndex(idx, node->modules_count)
  {
    D_Entity *module_ent = d_entity_from_handle(node->modules[idx].module_handle);
    DI_Key dbgi_key = d_dbgi_key_from_module(module_ent);
    di_close(dbgi_key, 0);
  }
  
  // rjf: send events for modules being unloaded
  for EachIndex(idx, node->modules_count)
  {
    Temp scratch = scratch_begin(0, 0);
    D_EventList evts = {0};
    D_Event *evt = d_event_list_push(scratch.arena, &evts);
    evt->kind   = D_EventKind_EndModule;
    evt->msg_id = msg_id;
    evt->entity = node->modules[idx].module_handle;
    d_c2u_push_events(&evts);
    scratch_end(scratch);
  }
  
  // rjf: send events for threads being ended
  for EachIndex(idx, node->threads_count)
  {
    Temp scratch = scratch_begin(0, 0);
    D_EventList evts = {0};
    D_Event *evt = d_event_list_push(scratch.arena, &evts);
    evt->kind   = D_EventKind_EndThread;
    evt->msg_id    = msg_id;
    evt->entity    = node->threads[idx].thread_handle;
    evt->os_id     = node->threads[idx].id;
    d_c2u_push_events(&evts);
    scratch_end(scratch);
  }
  
  // rjf: send debug event for process closing
  {
    Temp scratch = scratch_begin(0, 0);
    D_EventList evts = {0};
    D_Event *evt = d_event_list_push(scratch.arena, &evts);
    evt->kind   = D_EventKind_EndProc;
    evt->msg_id = msg_id;
    evt->entity = process;
    d_c2u_push_events(&evts);
    scratch_end(scratch);
  }
  
  // rjf: bump counters
  ins_atomic_u64_inc_eval(&d_ctrl_state->mem_gen);
  ins_atomic_u64_inc_eval(&d_ctrl_state->reg_gen);
  ins_atomic_u64_inc_eval(&d_ctrl_state->run_gen);
  
  // rjf: release node contents
  if(node != 0)
  {
    for EachIndex(idx, node->modules_count)
    {
      file_map_view_close(node->modules[idx].map, node->modules[idx].base, r1u64(0, node->modules[idx].props.size));
      file_map_close(node->modules[idx].map);
      file_close(node->modules[idx].file);
    }
    file_map_view_close(node->map, node->base, r1u64(0, node->props.size));
    file_map_close(node->map);
    file_close(node->file);
    arena_release(node->arena);
  }
  
  // rjf: attach node to free list
  if(node != 0) RWMutexScope(stripe->rw_mutex, 1)
  {
    node->next = (D_DumpNode *)stripe->free;
    stripe->free = node;
  }
}

//- rjf: run controls building

internal D_RunCtrls *
d_ctrl_thread__run_ctrls(Arena *arena)
{
  D_RunCtrls *ctrls = push_array(arena, D_RunCtrls, 1);
  ctrls->slots_count = 8;
  ctrls->slots = push_array(arena, D_ServerRunCtrlsSlot, ctrls->slots_count);
  return ctrls;
}

internal D_ServerRunCtrls *
d_ctrl_thread__server_run_ctrls_from_id_or_push(Arena *arena, D_RunCtrls *ctrls, D_ServerID server_id)
{
  D_ServerRunCtrls *result = 0;
  U64 slot_idx = server_id%ctrls->slots_count;
  for(D_ServerRunCtrlsNode *n = ctrls->slots[slot_idx].first; n != 0; n = n->next)
  {
    if(n->server_id == server_id)
    {
      result = &n->v;
      break;
    }
  }
  if(result == 0)
  {
    D_ServerRunCtrlsNode *node = push_array(arena, D_ServerRunCtrlsNode, 1);
    SLLQueuePush(ctrls->slots[slot_idx].first, ctrls->slots[slot_idx].last, node);
    node->server_id = server_id;
    result = &node->v;
  }
  return result;
}

internal D_ServerRunCtrls *
d_ctrl_thread__server_run_ctrls_from_id(D_RunCtrls *ctrls, D_ServerID server_id)
{
  D_ServerRunCtrls *result = 0;
  U64 slot_idx = server_id%ctrls->slots_count;
  for(D_ServerRunCtrlsNode *n = ctrls->slots[slot_idx].first; n != 0; n = n->next)
  {
    if(n->server_id == server_id)
    {
      result = &n->v;
      break;
    }
  }
  return result;
}

internal B32
d_ctrl_thread__server_is_scheduled(D_ServerState *ss, D_ServerRunCtrls *ctrls)
{
  B32 result = (ss->launch_or_attach_counter > 0 || ss->process_counter > 0);
  // TODO(rjf): we can avoid no-op runs by checking if there are any unfrozen threads on `ctrls`
  return result;
}

//- rjf: attached process running/event gathering

internal DMN_Event *
d_ctrl_thread__next_dmn_event(Arena *arena, DMN_CtrlCtx *ctrl_ctx, D_Msg *msg, D_RunCtrls *run_ctrls, D_Spoof *spoof, D_ServerID *server_id_out)
{
  ProfBeginFunction();
  DMN_Event *event = push_array(arena, DMN_Event, 1);
  D_ServerID server_id = D_ServerID_LocalHost;
  Temp scratch = scratch_begin(&arena, 1);
  
  //////////////////////////////
  //- rjf: loop -> try to get event, run if we don't have any, repeat
  //
  U64 spoof_old_ip_value = 0;
  ProfScope("loop -> try to get event, run, repeat") for(B32 got_event = 0; !got_event;)
  {
    ////////////////////////////
    //- rjf: get next event
    //
    ProfScope("get next event")
    {
      B32 first = 1;
      D_ServerState *start_dequeue_server = d_ctrl_state->next_dequeue_server;
      for(D_ServerState *ss = d_ctrl_state->next_dequeue_server;
          ss != start_dequeue_server || first;
          (first = 0, ss = (ss->order_next == 0 ? d_ctrl_state->first_server : ss->order_next), d_ctrl_state->next_dequeue_server = ss))
      {
        //- rjf: if we got an event from a previous server, we're done.
        if(got_event)
        {
          break;
        }
        
        //- rjf: if this server is not scheduled, never return debug events from it
        {
          D_ServerRunCtrls *server_run_ctrls = d_ctrl_thread__server_run_ctrls_from_id(run_ctrls, ss->server_id);
          B32 is_server_scheduled = d_ctrl_thread__server_is_scheduled(ss, server_run_ctrls);
          if(!is_server_scheduled)
          {
            continue;
          }
        }
        
        //- rjf: grab first event from this server
        DMN_EventNode *next_event_node = ss->first_dmn_event_node;
        if(next_event_node != 0)
        {
          DMN_Event *ev = &next_event_node->v;
          LogInfoNamedBlockF("dmn_event")
          {
            log_infof("kind:           %S\n",       dmn_event_kind_string_table[ev->kind]);
            log_infof("exception_kind: %S\n",       dmn_exception_kind_string_table[ev->exception_kind]);
            log_infof("process:        [%I64u]\n",  ev->process.u64[0]);
            log_infof("thread:         [%I64u]\n",  ev->thread.u64[0]);
            log_infof("module:         [%I64u]\n",  ev->module.u64[0]);
            log_infof("arch:           %S\n",       string_from_arch(ev->arch));
            log_infof("address:        0x%I64x\n",  ev->address);
            log_infof("string:         \"%S\"\n",   ev->string);
            log_infof("ip_vaddr:       0x%I64x\n",  ev->instruction_pointer);
          }
        }
        
        //- rjf: determine if we should filter
        B32 should_filter_event = 0;
        if(next_event_node != 0)
        {
          DMN_Event *ev = &next_event_node->v;
          switch(ev->kind)
          {
            default:{}break;
            case DMN_EventKind_Exception:
            {
              // NOTE(rjf): first chance exceptions -> try ignoring
              should_filter_event = (ev->exception_repeated == 0 && (spoof == 0 || ev->instruction_pointer != spoof->new_ip_value));
              
              // rjf: exception code -> kind
              D_ExceptionCodeKind code_kind = D_ExceptionCodeKind_Null;
              if(should_filter_event)
              {
                for(D_ExceptionCodeKind k = (D_ExceptionCodeKind)0; k < D_ExceptionCodeKind_COUNT; k = (D_ExceptionCodeKind)(k+1))
                {
                  if(d_exception_code_kind_code_table[k] == ev->code)
                  {
                    code_kind = k;
                    break;
                  }
                }
              }
              
              // rjf: exception code kind -> shouldn't stop? if so, do not filter
              if(should_filter_event)
              {
                B32 shouldnt_filter = !!(d_ctrl_state->exception_code_filters[code_kind/64] & (1ull<<(code_kind%64)));
                if(should_filter_event && shouldnt_filter)
                {
                  should_filter_event = 0;
                }
              }
              
              // rjf: special case: be gracious with ASan modules or symbols if
              // they do their cute little 0xc0000005 exception trick...
              if(!should_filter_event && ev->code == 0xc0000005 && (spoof == 0 || ev->instruction_pointer != spoof->new_ip_value))
              {
                Access *access = access_open();
                D_Handle process_handle = d_handle_from_dmn(server_id, ev->process);
                D_Entity *process = d_entity_from_handle(process_handle);
                D_Entity *module = d_module_from_process_vaddr(process, ev->instruction_pointer);
                if(module != &d_entity_nil)
                {
                  // rjf: determine base address of asan shadow space
                  U64 asan_shadow_base_vaddr = 0;
                  B32 asan_shadow_variable_exists_but_is_zero = 0;
                  DI_Key dbgi_key = d_dbgi_key_from_module(module);
                  RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, max_U64);
                  RDI_NameMap *unparsed_map = rdi_element_from_name_idx(rdi, NameMaps, RDI_NameMapKind_GlobalVariables);
                  {
                    RDI_ParsedNameMap map = {0};
                    rdi_parsed_from_name_map(rdi, unparsed_map, &map);
                    String8 name = str8_lit("__asan_shadow_memory_dynamic_address");
                    RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
                    if(node != 0)
                    {
                      U32 id_count = 0;
                      U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
                      if(id_count > 0)
                      {
                        RDI_Symbol *global_var = rdi_element_from_name_idx(rdi, GlobalVariables, ids[0]);
                        U64 global_var_voff = rdi_voff_from_location(global_var->location);
                        U64 global_var_vaddr = global_var_voff + module->vaddr_range.min;
                        Arch arch = process->arch;
                        U64 addr_size = bit_size_from_arch(arch)/8;
                        d_process_read(process_handle, r1u64(global_var_vaddr, global_var_vaddr+addr_size), &asan_shadow_base_vaddr);
                        asan_shadow_variable_exists_but_is_zero = (asan_shadow_base_vaddr == 0);
                      }
                    }
                  }
                  
                  // rjf: determine if this was a read/write to the shadow space
                  B32 violation_in_shadow_space = 0;
                  if(asan_shadow_base_vaddr != 0)
                  {
                    U64 asan_shadow_space_size = TB(128)/8;
                    if(asan_shadow_base_vaddr <= ev->address && ev->address < asan_shadow_base_vaddr+asan_shadow_space_size)
                    {
                      violation_in_shadow_space = 1;
                    }
                  }
                  
                  // rjf: filter event if this violation occurred in asan's shadow space
                  if(violation_in_shadow_space || asan_shadow_variable_exists_but_is_zero)
                  {
                    should_filter_event = 1;
                  }
                }
                
                access_close(access);
              }
            }break;
          }
        }
        
        //- rjf: good event & unfiltered? -> pop from queue & grab as result
        if(next_event_node != 0 && !should_filter_event)
        {
          got_event = 1;
          SLLQueuePop(ss->first_dmn_event_node, ss->last_dmn_event_node);
          dmn_event_deep_copy(arena, event, &next_event_node->v);
          server_id = ss->server_id;
          D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(arena, run_ctrls, server_id);
          server_ctrls->ignore_previous_exception = 1;
        }
        
        //- rjf: good event but filtered? pop from queue, but we don't have a result yet.
        if(next_event_node != 0 && should_filter_event)
        {
          SLLQueuePop(ss->first_dmn_event_node, ss->last_dmn_event_node);
          D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(arena, run_ctrls, server_id);
          server_ctrls->ignore_previous_exception = 0;
        }
        
        //- rjf: out of queued up demon events -> clear event arena
        if(ss->first_dmn_event_node == 0)
        {
          ss->free_dmn_event_node = 0;
          arena_clear(ss->dmn_event_arena);
        }
      }
    }
    
    ////////////////////////////
    //- rjf: no event -> run all servers until we get a new one
    //
    B32 new_events = 0;
    if(!got_event) ProfScope("no event -> run all servers until we get a new one")
    {
      //- rjf: prep spoof
#if 0 // TODO(rjf): @multimachine not doing spoofs anymore, turning this off for cross-server stuff for now
      B32 do_spoof = (spoof != 0 && dmn_handle_match(run_ctrls->single_step_thread, dmn_handle_zero()));
      U64 size_of_spoof = 0;
      if(do_spoof) ProfScope("prep spoof")
      {
        D_Entity *spoof_process = d_entity_from_handle(spoof->process);
        Arch arch = spoof_process->arch;
        size_of_spoof = bit_size_from_arch(arch)/8;
        d_process_read(spoof->process, r1u64(spoof->vaddr, spoof->vaddr+size_of_spoof), &spoof_old_ip_value);
      }
      //- rjf: set spoof
      if(do_spoof) ProfScope("set spoof")
      {
        d_process_write(spoof->process, r1u64(spoof->vaddr, spoof->vaddr+size_of_spoof), &spoof->new_ip_value);
      }
#endif
      
      //- rjf: run for new events
      ProfScope("run for new events")
      {
        //- rjf: log run controls
#if 0 // TODO(rjf): @multimachine
        LogInfoNamedBlockF("run")
        {
          log_infof("single_step_thread:         [0x%I64x]\n", run_ctrls->single_step_thread);
          log_infof("ignore_previous_exception:  %i\n", !!run_ctrls->ignore_previous_exception);
          log_infof("run_entities_are_unfrozen:  %i\n", !!run_ctrls->run_entities_are_unfrozen);
          log_infof("run_entities_are_processes: %i\n", !!run_ctrls->run_entities_are_processes);
          log_infof("run_entity_count:           %I64u\n", run_ctrls->run_entity_count);
          LogInfoNamedBlockF("run_entities") for(U64 idx = 0; idx < run_ctrls->run_entity_count; idx += 1)
          {
            log_infof("[0x%I64x]\n", run_ctrls->run_entities[idx]);
          }
          log_infof("trap_count:                 %I64u\n", run_ctrls->traps.trap_count);
          LogInfoNamedBlockF("traps") for(DMN_TrapChunkNode *n = run_ctrls->traps.first; n != 0; n = n->next)
          {
            for(U64 idx = 0; idx < n->count; idx += 1)
            {
              log_infof("{process:[0x%I64x], vaddr:0x%I64x, id:0x%I64x}\n", n->v[idx].process.u64[0], n->v[idx].vaddr, n->v[idx].id);
            }
          }
        }
#endif
        
        //- rjf: turn off group halt guard
        ins_atomic_u32_eval_assign(&d_ctrl_state->ctrl_thread_local_server_group_halt_guard, 0);
        
        //- rjf: open server I/O for this run
        D_ServerIOCtx server_io_ctx = d_server_io_begin();
        
        //- rjf: send run message to all *remote* servers - shouldn't matter much, but send starting at the
        // current server position, so that we also fairly order the runs (assuming equal network latency)
        U64 num_servers_running = 0;
        {
          B32 first = 1;
          D_ServerState *start_dequeue_server = d_ctrl_state->next_dequeue_server;
          for(D_ServerState *ss = d_ctrl_state->next_dequeue_server;
              ss != start_dequeue_server || first;
              (first = 0, ss = (ss->order_next == 0 ? d_ctrl_state->first_server : ss->order_next), d_ctrl_state->next_dequeue_server = ss))
          {
            if(ss->server_id != D_ServerID_LocalHost)
            {
              // rjf: is this server being scheduled?
              D_ServerRunCtrls *server_run_ctrls = d_ctrl_thread__server_run_ctrls_from_id(run_ctrls, ss->server_id);
              B32 is_server_scheduled = d_ctrl_thread__server_is_scheduled(ss, server_run_ctrls);
              
              // rjf: if this server is not being scheduled, skip
              if(!is_server_scheduled)
              {
                continue;
              }
              
              // rjf: unpack server
              D_Handle server_handle = {.server_id = ss->server_id};
              D_Entity *server = d_entity_from_handle(server_handle);
              String8 server_addr = server->string;
              SOCK_Endpoint server_endpoint = sock_endpoint_from_string(server_addr);
              
              // rjf: form run message
              DS_Msg msg = {0};
              {
                msg.kind   = (!d_handle_match(run_ctrls->single_step_thread, d_handle_zero()) ? DS_MsgKind_SingleStep : DS_MsgKind_Run);
                msg.flags |= (DS_MsgFlag_IgnorePreviousException*(server_run_ctrls ? (!!server_run_ctrls->ignore_previous_exception) : 0));
                msg.flags |= (DS_MsgFlag_RunEntitiesAreUnfrozen*!!run_ctrls->run_entities_are_unfrozen);
                msg.flags |= (DS_MsgFlag_RunEntitiesAreProcesses*!!run_ctrls->run_entities_are_processes);
                msg.entity = (run_ctrls->single_step_thread.server_id == ss->server_id ? d_dmn_from_handle(run_ctrls->single_step_thread) : 
                              run_ctrls->priority_thread.server_id == ss->server_id ? d_dmn_from_handle(run_ctrls->priority_thread) : 
                              dmn_handle_zero());
                D_ServerRunCtrls *server_run_ctrls = d_ctrl_thread__server_run_ctrls_from_id(run_ctrls, ss->server_id);
                if(server_run_ctrls)
                {
                  msg.traps        = server_run_ctrls->traps;
                  msg.run_entities = server_run_ctrls->run_entities;
                }
              }
              
              // rjf: send message, set run state
              if(d_server_io_send_msg(server_io_ctx, server_endpoint, &msg))
              {
                num_servers_running += 1;
                ss->run_state = 1;
              }
            }
          }
        }
        
        //- rjf: run the local server synchronously - if we get a response from another server mid-run,
        // it will halt the local one.
        B32 local_server_halted = 0;
        {
          // rjf: unpack local server state
          D_ServerState *local_server_state = d_server_state_from_id(D_ServerID_LocalHost);
          D_ServerRunCtrls *local_server_run_ctrls = d_ctrl_thread__server_run_ctrls_from_id(run_ctrls, D_ServerID_LocalHost);
          
          // rjf: if scheduled, or if no other servers are running? -> run
          if(d_ctrl_thread__server_is_scheduled(local_server_state, local_server_run_ctrls))
          {
            // rjf: form local run controls
            DMN_RunCtrls local_run_ctrls = {0};
            {
              if(local_server_run_ctrls != 0)
              {
                local_run_ctrls.ignore_previous_exception  = local_server_run_ctrls->ignore_previous_exception;
                local_run_ctrls.run_entities               = local_server_run_ctrls->run_entities.handles;
                local_run_ctrls.run_entity_count           = local_server_run_ctrls->run_entities.count;
                local_run_ctrls.traps                      = local_server_run_ctrls->traps;
              }
              if(run_ctrls->priority_thread.server_id == D_ServerID_LocalHost)
              {
                local_run_ctrls.priority_thread = d_dmn_from_handle(run_ctrls->priority_thread);
              }
              if(run_ctrls->single_step_thread.server_id == D_ServerID_LocalHost)
              {
                local_run_ctrls.single_step_thread = d_dmn_from_handle(run_ctrls->single_step_thread);
              }
              local_run_ctrls.run_entities_are_processes = run_ctrls->run_entities_are_processes;
              local_run_ctrls.run_entities_are_unfrozen  = run_ctrls->run_entities_are_unfrozen;
            }
            
            // rjf: run for new events
            DMN_EventList events = dmn_ctrl_run(scratch.arena, ctrl_ctx, &local_run_ctrls);
            
            // rjf: determine if this event return is a group halt
            B32 group_halt_set = ins_atomic_u32_eval(&d_ctrl_state->ctrl_thread_local_server_group_halt);
            
            // rjf: store the new events in the local server queue
            {
              D_ServerID server_id = D_ServerID_LocalHost;
              U64 slot_idx = server_id%d_ctrl_state->server_slots_count;
              for(D_ServerState *ss = d_ctrl_state->server_slots[slot_idx].first; ss != 0; ss = ss->order_next)
              {
                if(ss->server_id == server_id)
                {
                  for EachNode(src_n, DMN_EventNode, events.first)
                  {
                    if(src_n->v.kind != DMN_EventKind_Halt || !group_halt_set)
                    {
                      DMN_EventNode *dst_n = ss->free_dmn_event_node;
                      if(dst_n != 0)
                      {
                        SLLStackPop(ss->free_dmn_event_node);
                      }
                      else
                      {
                        dst_n = push_array(ss->dmn_event_arena, DMN_EventNode, 1);
                      }
                      dmn_event_deep_copy(ss->dmn_event_arena, &dst_n->v, &src_n->v);
                      SLLQueuePush(ss->first_dmn_event_node, ss->last_dmn_event_node, dst_n);
                      new_events = 1;
                    }
                  }
                }
              }
            }
            
            // rjf: if we got anything other than a 'not-attached' error, or a group halt,
            // then this debug event requires that we halt all running servers
            if(events.first != 0 &&
               (events.first->v.kind != DMN_EventKind_Error || events.first->v.error_kind != DMN_ErrorKind_NotAttached) &&
               (events.first->v.kind != DMN_EventKind_Halt || !group_halt_set))
            {
              B32 first = 1;
              D_ServerState *start_dequeue_server = d_ctrl_state->next_dequeue_server;
              for(D_ServerState *ss = d_ctrl_state->next_dequeue_server;
                  ss != start_dequeue_server || first;
                  (first = 0, ss = (ss->order_next == 0 ? d_ctrl_state->first_server : ss->order_next), d_ctrl_state->next_dequeue_server = ss))
              {
                if(ss->server_id != D_ServerID_LocalHost && ss->run_state && !ss->group_halt)
                {
                  // rjf: block group halts from servers -> local
                  ins_atomic_u32_eval_assign(&d_ctrl_state->ctrl_thread_local_server_group_halt_guard, 1);
                  
                  // rjf: unpack server
                  D_Handle server_handle = d_handle_from_server_id(ss->server_id);
                  D_Entity *server = d_entity_from_handle(server_handle);
                  String8 server_addr = server->string;
                  SOCK_Endpoint server_endpoint = sock_endpoint_from_string(server_addr);
                  
                  // rjf: send
                  DS_Msg group_halt_msg = {DS_MsgKind_Halt};
                  DS_Response group_halt_response = d_server_msg(scratch.arena, server_endpoint, &group_halt_msg);
                  
                  // rjf: set group halt state (to skip halt event)
                  ss->group_halt = group_halt_response.good;
                }
              }
            }
            
            // rjf: determine if we got a halt event
            {
              for EachNode(n, DMN_EventNode, events.first)
              {
                if(n->v.kind == DMN_EventKind_Halt)
                {
                  local_server_halted = 1;
                  break;
                }
              }
            }
          }
        }
        
        //- rjf: wait for all running servers to stop (either we're waiting on them for events, *or* we generated
        // a halt, and we're waiting for that)
        {
          for(;num_servers_running > 0;)
          {
            // rjf: drain next running response
            DS_Response response = d_server_io_recv_response(scratch.arena, server_io_ctx);
            num_servers_running -= 1;
            
            // rjf: drain event packets
            String8List packets = {0};
            SOCK_Endpoint endpoint = {0};
            B32 got_server_events = 0;
            {
              GuardedRing *ring = d_ctrl_state->sock_event_ring;
              RingGuard g = guarded_ring_open(ring);
              for(B32 done = 0; !done;)
              {
                // rjf: read next events packet
                String8 packet = {0};
                {
                  U64 packet_size = 0;
                  if(guarded_ring_try_read_struct(&g, &endpoint))
                  {
                    guarded_ring_try_read_struct(&g, &packet_size);
                    U8 *packet_data = push_array(scratch.arena, U8, packet_size);
                    guarded_ring_read_or_wait(&g, packet_size, packet_data, max_U64);
                    packet = str8(packet_data, packet_size);
                    got_server_events = 1;
                  }
                }
                
                // rjf: extract packet header
                DS_PacketHeader header = {0};
                if(packet.size >= sizeof(header))
                {
                  MemoryCopy(&header, packet.str, sizeof(header));
                }
                
                // rjf: valid event packet -> store
                if((DS_PacketKind)(header.flags & DS_PacketFlag_KindMask) == DS_PacketKind_Event &&
                   header.magic == DS_PACKET_MAGIC &&
                   header.version == DS_PACKET_VERSION)
                {
                  str8_list_push(scratch.arena, &packets, packet);
                }
                
                // rjf: terminal? -> done
                if(header.flags & DS_PacketFlag_Terminal || packet.size == 0)
                {
                  break;
                }
              }
              guarded_ring_close(&g);
            }
            
            // rjf: packets -> data
            String8 data = ds_data_from_packets(scratch.arena, packets, 0);
            
            // rjf: data -> events
            DMN_EventList events = ds_dmn_events_from_data(scratch.arena, data);
            
            // rjf: endpoint -> server state
            D_ServerState *ss = 0;
            if(got_server_events)
            {
              String8 address = sock_string_from_endpoint(scratch.arena, endpoint);
              D_Handle server_handle = d_ctrl_thread__handle_from_addr_or_connect(address);
              U64 slot_idx = server_handle.server_id%d_ctrl_state->server_slots_count;
              for(D_ServerState *s = d_ctrl_state->server_slots[slot_idx].first; s != 0; s = s->hash_next)
              {
                if(s->server_id == server_handle.server_id)
                {
                  ss = s;
                  break;
                }
              }
            }
            
            // rjf: store events in server state - move to stopped state
            if(ss != 0)
            {
              for EachNode(n, DMN_EventNode, events.first)
              {
                if(!ss->group_halt || n->v.kind != DMN_EventKind_Halt)
                {
                  DMN_EventNode *dst_n = ss->free_dmn_event_node;
                  if(dst_n != 0)
                  {
                    SLLStackPop(ss->free_dmn_event_node);
                  }
                  else
                  {
                    dst_n = push_array(ss->dmn_event_arena, DMN_EventNode, 1);
                  }
                  SLLQueuePush(ss->first_dmn_event_node, ss->last_dmn_event_node, dst_n);
                  dmn_event_deep_copy(ss->dmn_event_arena, &dst_n->v, &n->v);
                  new_events = 1;
                }
              }
              ss->run_state = 0;
            }
            
            // rjf: if ss has group halt set, unset
            if(ss != 0 && ss->group_halt)
            {
              ss->group_halt = 0;
            }
          }
        }
        
        //- rjf: we received all we needed to, so close the sock ring.
        d_server_io_end(server_io_ctx);
        
        //- rjf: reset the local server group halt flag if we saw a halt.
        if(local_server_halted)
        {
          ins_atomic_u32_eval_assign(&d_ctrl_state->ctrl_thread_local_server_group_halt, 0);
        }
        
        //- rjf: bump all debuggee state generations
        ins_atomic_u64_inc_eval(&d_ctrl_state->mem_gen);
        ins_atomic_u64_inc_eval(&d_ctrl_state->reg_gen);
        ins_atomic_u64_inc_eval(&d_ctrl_state->run_gen);
      }
      
      //- rjf: unset spoof
#if 0 // TODO(rjf): @multimachine
      if(do_spoof) ProfScope("unset spoof")
      {
        d_process_write(spoof->process, r1u64(spoof->vaddr, spoof->vaddr+size_of_spoof), &spoof_old_ip_value);
      }
#endif
      
      //- rjf: irrespective of what event came back, we should ALWAYS check the
      // spoof's thread and see if it hit the spoof address, because we may have
      // simply been sent other debug events first
#if 0 // TODO(rjf): @multimachine
      if(spoof != 0)
      {
        D_Entity *thread = d_entity_from_handle(spoof->thread);
        Arch arch = thread->arch;
        ARCH_Info *arch_info = arch_info_from_arch(arch);
        U64 arch_reg_block_size = arch_info->reg_block_size;
        void *regs_block = push_array(scratch.arena, U8, arch_reg_block_size);
        d_thread_read_reg_block(spoof->thread, regs_block);
        U64 spoof_thread_rip = arch_ip_from_reg_block(arch_info, regs_block);
        if(spoof_thread_rip == spoof->new_ip_value)
        {
          arch_reg_block_write_ip(arch_info, regs_block, spoof_old_ip_value);
          d_thread_write_reg_block(spoof->thread, regs_block);
        }
      }
#endif
    }
    
    ////////////////////////////
    //- rjf: no event, *and* our run didn't cause any new events -> not attached error
    //
    if(!got_event && !new_events)
    {
      event->kind = DMN_EventKind_Error;
      event->error_kind = DMN_ErrorKind_NotAttached;
      got_event = 1;
    }
  }
  
  //- rjf: push ctrl events associated with this demon event
  D_EventList evts = {0};
  ProfScope("push ctrl events associated with this demon event") switch(event->kind)
  {
    default:{}break;
    
    //- rjf: process creation
    case DMN_EventKind_CreateProcess:
    {
      // rjf: process ID -> message ID
      D_MsgID msg_id = 0;
      for(D_Entity *entry = d_ctrl_state->ctrl_thread_entity_store->ctx.root->first;
          entry != &d_entity_nil;
          entry = entry->next)
      {
        if(entry->os_id == event->code && entry->kind == D_EntityKind_LaunchMsgID)
        {
          msg_id = entry->src_msg_id;
          d_entity_release(d_ctrl_state->ctrl_thread_entity_store, entry);
          break;
        }
      }
      
      // rjf: was this process launched by us? -> tick the 'launch' counter down
      if(msg_id != 0)
      {
        D_ServerState *ss = d_server_state_from_id(server_id);
        ss->launch_or_attach_counter -= 1;
      }
      
      // rjf: count this process
      {
        D_ServerState *ss = d_server_state_from_id(server_id);
        ss->process_counter += 1;
      }
      
      // rjf: push
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind      = D_EventKind_NewProc;
      out_evt->msg_id    = msg_id;
      out_evt->entity    = d_handle_from_dmn(server_id, event->process);
      out_evt->arch      = event->arch;
      out_evt->os_id     = event->code;
      out_evt->os        = OperatingSystem_CURRENT; // TODO(rjf): @multimachine operating system of the remote target machine
    }break;
    
    //- rjf: create thread
    case DMN_EventKind_CreateThread:
    {
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_NewThread;
      out_evt->msg_id     = msg->msg_id;
      out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
      out_evt->parent     = d_handle_from_dmn(server_id, event->process);
      out_evt->arch       = event->arch;
      out_evt->os_id      = event->code;
      out_evt->stack_base = event->stack_pointer;
      out_evt->tls_root   = event->tls_root_vaddr;
      out_evt->rip_vaddr  = event->instruction_pointer;
      out_evt->string     = event->string;
    }break;
    
    //- rjf: load module
    case DMN_EventKind_LoadModule:
    {
      Temp scratch2 = scratch_begin(&scratch.arena, 1);
      
      //- rjf: unpack module
      D_Handle process_handle = d_handle_from_dmn(server_id, event->process);
      D_Handle module_handle = d_handle_from_dmn(server_id, event->module);
      String8 module_path = path_normalized_from_string(scratch2.arena, event->string);
      U64 exe_timestamp = properties_from_file_path(module_path).modified;
      DMN_ModuleInfo *module_info = event->module_info;
      U64 base_vaddr = event->address;
      
      //- rjf: allocate / set up basic per-module info
      Arena *arena = arena_alloc();
      String8 raddbg_data = d_data_from_process_vaddr_range(arena, process_handle, shift_1u64(module_info->raddbg_info_voff_range, base_vaddr), 0);
      
      //- rjf: prepare unwind info
      UWND_Unwinder unwinder = UWND_Unwinder_Null;
      void *unwind_info_opaque = 0;
      {
        //- rjf: PE/x64 unwinder
        if(dim_1u64(module_info->pe_intel_pdatas_vaddr_range) != 0)
        {
          unwinder = UWND_Unwinder_PEx64;
          PE_X64_UWND_ModuleUnwindInfo *unwind_info = push_array(arena, PE_X64_UWND_ModuleUnwindInfo, 1);
          {
            U64 pdatas_count = dim_1u64(module_info->pe_intel_pdatas_vaddr_range) / sizeof(PE_IntelPdata);
            String8 pdatas_data = d_data_from_process_vaddr_range(arena, process_handle, module_info->pe_intel_pdatas_vaddr_range, 0);
            pdatas_count = Min(pdatas_count, pdatas_data.size / sizeof(PE_IntelPdata));
            PE_IntelPdata *pdatas = (PE_IntelPdata *)pdatas_data.str;
            unwind_info->pdatas = pdatas;
            unwind_info->pdatas_count = pdatas_count;
          }
          unwind_info_opaque = unwind_info;
        }
        
        //- rjf: .eh_frame unwinder
        else if(dim_1u64(module_info->eh_frame_header_vaddr_range) != 0)
        {
          unwinder = UWND_Unwinder_EHFrame;
          EH_UWND_ModuleUnwindInfo *unwind_info = push_array(arena, EH_UWND_ModuleUnwindInfo, 1);
          {
            String8 eh_frame_hdr_data = d_data_from_process_vaddr_range(arena, process_handle, module_info->eh_frame_header_vaddr_range, 0);
            unwind_info->ptr_ctx.pc_vaddr   = module_info->eh_frame_header_vaddr_range.min;
            unwind_info->ptr_ctx.data_vaddr = module_info->eh_frame_header_vaddr_range.min;
            unwind_info->header = eh_parse_frame_hdr(eh_frame_hdr_data, byte_size_from_arch(module_info->arch), &unwind_info->ptr_ctx);
          }
          unwind_info_opaque = unwind_info;
        }
      }
      
      //- rjf: compute local symbol server cache path for this debug info
      String8 local_symbol_server_cache_path = smsv_local_debug_info_path_from_key(scratch2.arena, str8_skip_last_slash(module_info->debug_info_path), module_info->debug_info_guid, module_info->debug_info_age);
      
      //- rjf: pick default initial debug info path
      String8 initial_debug_info_path = {0};
      {
        String8List candidates = {0};
        
        // rjf: push module-embedded debug info paths, try both relative-to-exe & absolute
        if(module_info->debug_info_path.size != 0)
        {
          PathStyle path_style = path_style_from_str8(module_info->debug_info_path);
          if(path_style == PathStyle_Relative)
          {
            String8 module_image_folder = str8_chop_last_slash(module_info->module_path);
            str8_list_pushf(scratch2.arena, &candidates, "%S/%S", module_image_folder, module_info->debug_info_path);
          }
          str8_list_push(scratch2.arena, &candidates, module_info->debug_info_path);
        }
        
        // rjf: push heuristic-based debug info paths
        {
          String8 exe_path = module_info->module_path;
          String8 exe_path_no_ext = str8_chop_last_dot(exe_path);
          str8_list_pushf(scratch2.arena, &candidates, "%S.pdb", exe_path_no_ext);
          str8_list_pushf(scratch2.arena, &candidates, "%S.pdb", exe_path);
          str8_list_pushf(scratch2.arena, &candidates, "%S.rdi", exe_path_no_ext);
          str8_list_pushf(scratch2.arena, &candidates, "%S.rdi", exe_path);
        }
        
        // rjf: push local symbol server cache's path
        if(local_symbol_server_cache_path.size != 0)
        {
          str8_list_push(scratch2.arena, &candidates, local_symbol_server_cache_path);
        }
        
        // rjf: pick first candidate that works
        for EachNode(n, String8Node, candidates.first)
        {
          String8 candidate_path = n->string;
          FileProperties props = properties_from_file_path(candidate_path);
          if(props.modified != 0 && props.size != 0)
          {
            initial_debug_info_path = str8_copy(arena, path_normalized_from_string(scratch2.arena, candidate_path));
            break;
          }
        }
      }
      
      //- rjf: no found debug info path -> try to fall back on symbol server cache path.
      //
      // if it exists, we can just use it. if it doesn't, then we only want to pick it *if*
      // automatic downloads are enabled.
      //
      if(initial_debug_info_path.size == 0 && d_ctrl_state->auto_download_debug_info && local_symbol_server_cache_path.size != 0)
      {
        initial_debug_info_path = str8_copy(arena, local_symbol_server_cache_path);
      }
      
      //- rjf: write 1 at attachment marker, to signify attachment
      if(module_info->raddbg_is_attached_marker_voff != 0)
      {
        U8 new_value = 1;
        d_process_write_struct(process_handle, base_vaddr + module_info->raddbg_is_attached_marker_voff, &new_value);
      }
      
      //- rjf: fill info
      D_ModuleInfo info = {0};
      {
        info.entry_point_voff             = module_info->entry_point_voff;
        info.unwinder                     = unwinder;
        info.unwind_info                  = unwind_info_opaque;
        info.local_debug_info_path        = initial_debug_info_path;
        info.dbg_name                     = str8_copy(arena, str8_skip_last_slash(module_info->debug_info_path));
        info.dbg_guid                     = module_info->debug_info_guid;
        info.dbg_age                      = module_info->debug_info_age;
        info.raddbg_attached_marker_voff  = module_info->raddbg_is_attached_marker_voff;
        info.raddbg_data                  = raddbg_data;
      }
      
      //- rjf: insert info into cache
      d_module_info_store(module_handle, &arena, &info);
      
      //- rjf: push module load
      D_Event *out_evt1 = d_event_list_push(scratch.arena, &evts);
      out_evt1->kind       = D_EventKind_NewModule;
      out_evt1->msg_id     = msg->msg_id;
      out_evt1->entity     = module_handle;
      out_evt1->parent     = process_handle;
      out_evt1->arch       = event->arch;
      out_evt1->os_id      = event->code;
      out_evt1->vaddr_rng  = r1u64(event->address, event->address+event->size);
      out_evt1->rip_vaddr  = event->address;
      out_evt1->timestamp  = exe_timestamp;
      out_evt1->string     = str8_copy(scratch.arena, module_path);
      out_evt1->tls_index  = event->module_info->tls_index;
      out_evt1->tls_offset = event->module_info->tls_offset;
      
      //- rjf: push initial debug info path set
      D_Event *out_evt2 = d_event_list_push(scratch.arena, &evts);
      U64 debug_info_timestamp = properties_from_file_path(initial_debug_info_path).modified;
      out_evt2->kind       = D_EventKind_ModuleDebugInfoPathChange;
      out_evt2->msg_id     = msg->msg_id;
      out_evt2->entity     = module_handle;
      out_evt2->parent     = process_handle;
      out_evt2->timestamp  = debug_info_timestamp;
      out_evt2->string     = initial_debug_info_path;
      
      // rjf: open debug info
      DI_Key initial_dbgi_key = di_key_from_path_timestamp(initial_debug_info_path, debug_info_timestamp);
      di_open(initial_dbgi_key);
      scratch_end(scratch2);
    }break;
    
    //- rjf: exit process
    case DMN_EventKind_ExitProcess:
    {
      // rjf: uncount this process
      D_ServerState *ss = d_server_state_from_id(server_id);
      ss->process_counter -= 1;
      
      // rjf: push
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_EndProc;
      out_evt->msg_id     = msg->msg_id;
      out_evt->entity     = d_handle_from_dmn(server_id, event->process);
      out_evt->u64_code   = event->code;
    }break;
    
    //- rjf: exit thread
    case DMN_EventKind_ExitThread:
    {
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_EndThread;
      out_evt->msg_id     = msg->msg_id;
      out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
      out_evt->os_id      = event->code;
    }break;
    
    //- rjf: unload module
    case DMN_EventKind_UnloadModule:
    {
      //- rjf: unpack module
      D_Handle module_handle = d_handle_from_dmn(server_id, event->module);
      D_Entity *module_ent = d_entity_from_handle(module_handle);
      D_Entity *process_ent = d_process_from_entity(module_ent);
      String8 module_path = event->string;
      U64 base_vaddr = module_ent->vaddr_range.min;
      U64 raddbg_attached_marker_voff = d_raddbg_attached_marker_voff_from_module(module_handle);
      
      //- rjf: evict module info from cache
      d_module_info_evict(module_handle);
      
      //- rjf: write 0 at attachment marker, to signify detachment
      if(raddbg_attached_marker_voff != 0)
      {
        U8 new_value = 0;
        d_process_write_struct(process_ent->handle, base_vaddr + raddbg_attached_marker_voff, &new_value);
      }
      
      //- rjf: push event
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_EndModule;
      out_evt->msg_id     = msg->msg_id;
      out_evt->entity     = module_handle;
      
      //- rjf: close debug info
      DI_Key dbgi_key = d_dbgi_key_from_module(module_ent);
      di_close(dbgi_key, 0);
    }break;
    
    //- rjf: debug string
    case DMN_EventKind_DebugString:
    {
      U64 num_strings = (event->string.size + d_ctrl_state->c2u_ring_max_string_size-1) / d_ctrl_state->c2u_ring_max_string_size;
      for(U64 string_idx = 0; string_idx < num_strings; string_idx += 1)
      {
        D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
        out_evt->kind       = D_EventKind_DebugString;
        out_evt->msg_id     = msg->msg_id;
        out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
        out_evt->parent     = d_handle_from_dmn(server_id, event->process);
        out_evt->string     = str8_substr(event->string, r1u64(string_idx*d_ctrl_state->c2u_ring_max_string_size, (string_idx+1)*d_ctrl_state->c2u_ring_max_string_size));
      }
    }break;
    
    //- rjf: thread names
    case DMN_EventKind_SetThreadName:
    {
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_ThreadName;
      out_evt->msg_id     = msg->msg_id;
      out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
      out_evt->parent     = d_handle_from_dmn(server_id, event->process);
      out_evt->string     = event->string;
      out_evt->os_id      = event->code;
    }break;
    
    //- rjf: thread color
    case DMN_EventKind_SetThreadColor:
    {
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_ThreadColor;
      out_evt->msg_id     = msg->msg_id;
      out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
      out_evt->parent     = d_handle_from_dmn(server_id, event->process);
      out_evt->os_id      = event->code;
      out_evt->rgba       = event->user_data;
    }break;
    
    //- rjf: vaddr range notes
    case DMN_EventKind_SetVAddrRangeNote:
    {
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_SetVAddrRangeNote;
      out_evt->parent     = d_handle_from_dmn(server_id, event->process);
      out_evt->msg_id     = msg->msg_id;
      out_evt->vaddr_rng  = r1u64(event->address, event->address + event->size);
      out_evt->string     = event->string;
    }break;
    
    //- rjf: programmatic breakpoint sets
    case DMN_EventKind_SetBreakpoint:
    {
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_SetBreakpoint;
      out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
      out_evt->parent     = d_handle_from_dmn(server_id, event->process);
      out_evt->vaddr_rng  = r1u64(event->address, event->address+event->size);
      out_evt->bp_flags   = d_breakpoint_flags_from_dmn_trap_flags(event->flags);
    }break;
    
    //- rjf: programmatic breakpoint unsets
    case DMN_EventKind_UnsetBreakpoint:
    {
      // TODO(rjf): this needs to be reflected in the resolved trap list too!!!!!!!!
      D_Event *out_evt = d_event_list_push(scratch.arena, &evts);
      out_evt->kind       = D_EventKind_UnsetBreakpoint;
      out_evt->entity     = d_handle_from_dmn(server_id, event->thread);
      out_evt->parent     = d_handle_from_dmn(server_id, event->process);
      out_evt->vaddr_rng  = r1u64(event->address, event->address+event->size);
      out_evt->bp_flags   = d_breakpoint_flags_from_dmn_trap_flags(event->flags);
    }break;
  }
  d_c2u_push_events(&evts);
  
  //- rjf: set server id
  if(server_id_out)
  {
    *server_id_out = server_id;
  }
  
  scratch_end(scratch);
  ProfEnd();
  return event;
}

//- rjf: eval helpers

internal U64
d_ctrl_eval_space_gen(E_Space space)
{
  U64 result = 0;
  switch(space.kind)
  {
    default:{}break;
    case D_EvalSpaceKind_Entity:
    {
      result = d_mem_gen();
    }break;
  }
  return result;
}

internal B32
d_ctrl_eval_space_read(E_Space space, void *out, E_SpaceRangeInfo *out_range_info, Rng1U64 range)
{
  B32 result = 0;
  switch(space.kind)
  {
    default:{}break;
    
    //- rjf: intra-entity reads (process memory or thread registers)
    case D_EvalSpaceKind_Entity:
    {
      D_Entity *entity = (D_Entity *)space.u64_0;
      switch(entity->kind)
      {
        default:{}break;
        case D_EntityKind_Process:
        {
          U64 read_size = d_process_read(entity->handle, range, out);
          result = (read_size == dim_1u64(range));
        }break;
        case D_EntityKind_Thread:
        {
          Temp scratch = scratch_begin(0, 0);
          ARCH_Info *arch_info = arch_info_from_arch(entity->arch);
          U64 regs_size = arch_info->reg_block_size;
          void *regs = d_cached_reg_block_from_thread(scratch.arena, entity->handle);
          Rng1U64 legal_range = r1u64(0, regs_size);
          Rng1U64 read_range = intersect_1u64(legal_range, range);
          U64 read_size = dim_1u64(read_range);
          MemoryCopy(out, (U8 *)regs + read_range.min, read_size);
          result = (read_size == dim_1u64(range));
          scratch_end(scratch);
        }break;
      }
    }break;
  }
  return result;
}

//- rjf: control thread eval scopes

internal D_EvalScope *
d_ctrl_thread__eval_scope_begin(Arena *arena, D_BreakpointList *user_bps, D_Entity *thread)
{
  ProfBeginFunction();
  D_EntityCtx *entity_ctx = &d_ctrl_state->ctrl_thread_entity_store->ctx;
  D_EvalScope *scope = push_array(arena, D_EvalScope, 1);
  scope->access = access_open();
  
  //////////////////////////////
  //- rjf: unpack thread
  //
  Arch arch = thread->arch;
  U64 thread_rip_vaddr = d_ip_from_thread(thread->handle);
  D_Entity *process = d_process_from_entity(thread);
  D_Entity *module = d_module_from_process_vaddr(process, thread_rip_vaddr);
  U64 thread_rip_voff = d_voff_from_vaddr(module, thread_rip_vaddr);
  
  //////////////////////////////
  //- rjf: gather evaluation debug infos & modules
  //
  U64 eval_modules_count = Max(1, entity_ctx->entity_kind_counts[D_EntityKind_Module]);
  E_Module *eval_modules = push_array(arena, E_Module, eval_modules_count);
  E_Module *eval_modules_primary = &e_module_nil;
  E_String2NumMap *eval_module_from_name_map = push_array(arena, E_String2NumMap, 1);
  eval_module_from_name_map[0] = e_string2num_map_make(arena, eval_modules_count*2);
  U64 eval_dbg_infos_count = Max(1, entity_ctx->entity_kind_counts[D_EntityKind_Module]);
  E_DbgInfo *eval_dbg_infos = push_array(arena, E_DbgInfo, eval_dbg_infos_count);
  E_DbgInfo *eval_dbg_infos_primary = &e_dbg_info_nil;
  E_String2NumMap *eval_dbg_info_from_name_map = push_array(arena, E_String2NumMap, 1);
  eval_dbg_info_from_name_map[0] = e_string2num_map_make(arena, eval_dbg_infos_count*2);
  {
    U64 eval_module_idx = 0;
    U64 eval_dbg_info_idx = 0;
    for(D_Entity *server = entity_ctx->root->first;
        server != &d_entity_nil;
        server = server->next)
    {
      if(server->kind != D_EntityKind_Server) { continue; }
      for(D_Entity *process = server->first;
          process != &d_entity_nil;
          process = process->next)
      {
        if(process->kind != D_EntityKind_Process) { continue; }
        for(D_Entity *mod = process->first;
            mod != &d_entity_nil;
            mod = mod->next)
        {
          if(mod->kind != D_EntityKind_Module) { continue; }
          DI_Key dbgi_key = d_dbgi_key_from_module(mod);
          
          //- rjf: try to obtain this module's RDI
          RDI_Parsed *rdi = di_rdi_from_key(scope->access, dbgi_key, 0, 0);
          
          //- rjf: if this RDI is not yet ready => determine if we need to wait for it
          //
          // (we *always* wait for the initial module)
          //
          B32 rdi_is_necessary = 1;
          if(user_bps->count == 0)
          {
            rdi_is_necessary = 0;
          }
          else if(rdi == &rdi_parsed_nil) ProfScope("determine if RDI is necessary")
          {
            // rjf: find cached result
            U64 hash = d_hash_from_handle(mod->handle);
            U64 slot_idx = hash%d_ctrl_state->module_req_cache_slots_count;
            D_ModuleReqCacheNode *slot = d_ctrl_state->module_req_cache_slots[slot_idx];
            D_ModuleReqCacheNode *node = 0;
            for(D_ModuleReqCacheNode *n = slot; n != 0; n = n->next)
            {
              if(d_handle_match(n->module, mod->handle))
              {
                node = n;
                break;
              }
            }
            
            // rjf: cached? -> take cached result
            if(node != 0)
            {
              rdi_is_necessary = node->required;
            }
            
            // rjf: not cached -> compute & store
            else ProfScope("cache miss")
            {
              D_Entity *debug_info_path = d_entity_child_from_kind(mod, D_EntityKind_DebugInfoPath);
              File file = file_open(AccessFlag_Read|AccessFlag_ShareRead, debug_info_path->string);
              ProfScope("determine if %.*s is necessary", str8_varg(debug_info_path->string))
              {
                //- rjf: determine if file is PDB
                B32 file_is_pdb = 0;
                if(!file_is_pdb)
                {
                  U8 msf70_magic_maybe[sizeof(msf_msf70_magic)] = {0};
                  file_read(file, r1u64(0, sizeof(msf70_magic_maybe)), msf70_magic_maybe);
                  if(MemoryMatch(msf70_magic_maybe, msf_msf70_magic, sizeof(msf70_magic_maybe)))
                  {
                    file_is_pdb = 1;
                  }
                }
                if(!file_is_pdb)
                {
                  U8 msf20_magic_maybe[sizeof(msf_msf20_magic)] = {0};
                  file_read(file, r1u64(0, sizeof(msf20_magic_maybe)), msf20_magic_maybe);
                  if(MemoryMatch(msf20_magic_maybe, msf_msf20_magic, sizeof(msf20_magic_maybe)))
                  {
                    file_is_pdb = 1;
                  }
                }
                
                //- rjf: file is PDB -> do thin parse & lookup of all breakpoint files/symbols.
                // if any are found in the PDB, then this RDI is necessary.
                if(file_is_pdb)
                {
                  FileProperties props = properties_from_file(file);
                  FileMap map = file_map_open(AccessFlag_Read, file);
                  void *file_base = file_map_view_open(map, AccessFlag_Read, r1u64(0, props.size));
                  String8 file_data = str8(file_base, props.size);
                  {
                    rdi_is_necessary = pdb_has_symbol_or_file_ref(file_data, d_ctrl_state->msg_user_bp_touched_symbols, d_ctrl_state->msg_user_bp_touched_files);
                  }
                  file_map_view_close(map, file_base, r1u64(0, props.size));
                  file_map_close(map);
                }
              }
              file_close(file);
              node = push_array(d_ctrl_state->ctrl_thread_msg_process_arena, D_ModuleReqCacheNode, 1);
              node->next = slot;
              d_ctrl_state->module_req_cache_slots[slot_idx] = node;
              node->module = mod->handle;
              node->required = rdi_is_necessary;
            }
          }
          
          //- rjf: if this RDI is necessary, but we do not have it => wait for it forever
          if(rdi == &rdi_parsed_nil && rdi_is_necessary) ProfScope("RDI is necessary -> wait")
          {
            rdi = di_rdi_from_key(scope->access, dbgi_key, 1, max_U64);
          }
          
          //- rjf: fill debug info
          String8 debug_info_path = d_entity_child_from_kind(mod, D_EntityKind_DebugInfoPath)->string;
          eval_dbg_infos[eval_dbg_info_idx].dbgi_key = dbgi_key;
          eval_dbg_infos[eval_dbg_info_idx].rdi      = rdi;
          eval_dbg_infos[eval_dbg_info_idx].name     = debug_info_path;
          if(mod == module)
          {
            eval_dbg_infos_primary = &eval_dbg_infos[eval_dbg_info_idx];
          }
          e_string2num_map_insert(arena, eval_dbg_info_from_name_map, debug_info_path, eval_dbg_info_idx+1);
          e_string2num_map_insert(arena, eval_dbg_info_from_name_map, str8_skip_last_slash(debug_info_path), eval_dbg_info_idx+1);
          eval_dbg_info_idx += 1;
          
          //- rjf: fill evaluation module info
          eval_modules[eval_module_idx].arch        = arch;
          eval_modules[eval_module_idx].dbg_info_num= (U32)eval_dbg_info_idx;
          eval_modules[eval_module_idx].vaddr_range = mod->vaddr_range;
          eval_modules[eval_module_idx].space       = e_space_make(D_EvalSpaceKind_Entity);
          eval_modules[eval_module_idx].space.u64_0 = (U64)process;
          eval_modules[eval_module_idx].name        = mod->string;
          if(mod == module)
          {
            eval_modules_primary = &eval_modules[eval_module_idx];
          }
          e_string2num_map_insert(arena, eval_module_from_name_map, mod->string, eval_module_idx+1);
          e_string2num_map_insert(arena, eval_module_from_name_map, str8_skip_last_slash(mod->string), eval_module_idx+1);
          eval_module_idx += 1;
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: select evaluation cache
  //
  e_select_cache(d_ctrl_state->ctrl_thread_eval_cache);
  
  //////////////////////////////
  //- rjf: build base evaluation context
  //
  {
    E_BaseCtx *ctx = &scope->base_ctx;
    
    //- rjf: fill instruction pointer info
    ctx->thread_ip_voff      = thread_rip_voff;
    ctx->thread_arch         = thread->arch;
    ctx->thread_reg_space = e_space_make(D_EvalSpaceKind_Entity);
    ctx->thread_reg_space.u64_0 = (U64)thread;
    ctx->thread_process_space = e_space_make(D_EvalSpaceKind_Entity);
    ctx->thread_process_space.u64_0 = (U64)process;
    
    //- rjf: fill debug infos
    ctx->dbg_infos        = eval_dbg_infos;
    ctx->dbg_infos_count  = eval_dbg_infos_count;
    ctx->primary_dbg_info = eval_dbg_infos_primary;
    ctx->dbg_info_from_name_map = eval_dbg_info_from_name_map;
    
    //- rjf: fill modules
    ctx->modules        = eval_modules;
    ctx->modules_count  = eval_modules_count;
    ctx->primary_module = eval_modules_primary;
    ctx->module_from_name_map = eval_module_from_name_map;
    
    //- rjf: fill space hooks
    ctx->space_gen   = d_ctrl_eval_space_gen;
    ctx->space_read  = d_ctrl_eval_space_read;
  }
  e_select_base_ctx(&scope->base_ctx);
  
  //////////////////////////////
  //- rjf: build IR evaluation context
  //
  {
    E_IRCtx *ctx = &scope->ir_ctx;
    ctx->regs_map      = d_string2reg_from_arch(arch);
    ctx->locals_map    = e_push_locals_map_from_rdi_voff(arena, eval_dbg_infos_primary->rdi, thread_rip_voff);
    ctx->member_map    = e_push_member_map_from_rdi_voff(arena, eval_dbg_infos_primary->rdi, thread_rip_voff);
    ctx->macro_map     = push_array(arena, E_String2ExprMap, 1);
    ctx->macro_map[0]  = e_string2expr_map_make(arena, 512);
    ctx->auto_hook_map = push_array(arena, E_AutoHookMap, 1);
    ctx->auto_hook_map[0] = e_auto_hook_map_make(arena, 512);
  }
  e_select_ir_ctx(&scope->ir_ctx);
  
  //////////////////////////////
  //- rjf: build eval interpretation context
  //
  {
    E_InterpretCtx *ctx = &scope->interpret_ctx;
    ctx->primary_space = eval_modules_primary->space;
    ctx->reg_arch      = eval_modules_primary->arch;
    ctx->reg_space     = e_space_make(D_EvalSpaceKind_Entity);
    ctx->reg_space.u64_0 = (U64)thread;
    ctx->module_base   = push_array(arena, U64, 1);
    ctx->module_base[0]= module->vaddr_range.min;
    ctx->frame_base    = push_array(arena, U64, 1);
    // TODO(rjf): need to compute this out here somehow... ctx->frame_base[0] = ;
    ctx->tls_base      = push_array(arena, U64, 1);
    // TODO: compute CFA
    ctx->cfa           = 0;
  }
  e_select_interpret_ctx(&scope->interpret_ctx, eval_dbg_infos_primary->rdi, thread_rip_voff);
  
  ProfEnd();
  return scope;
}

internal void
d_ctrl_thread__eval_scope_end(D_EvalScope *scope)
{
  access_close(scope->access);
}

//- rjf: server connection lookups

internal D_Handle
d_ctrl_thread__handle_from_addr_or_connect(String8 addr)
{
  D_Handle handle = {0};
  if(addr.size == 0)
  {
    handle = d_handle_from_server_id(D_ServerID_LocalHost);
  }
  
  //- rjf: try to find existing handle for this server address
  B32 found = 0;
  if(addr.size != 0)
  {
    D_EntityArray servers = d_entity_array_from_kind(D_EntityKind_Server);
    for EachIndex(idx, servers.count)
    {
      if(str8_match(servers.v[idx]->string, addr, 0))
      {
        handle = servers.v[idx]->handle;
        found = 1;
        break;
      }
    }
  }
  
  //- rjf: if not found, connect to server & handshake
  if(!found && addr.size != 0)
  {
    Temp scratch = scratch_begin(0, 0);
    SOCK_Endpoint endpoint = sock_endpoint_from_string(addr);
    
    // rjf: handshake & get state
    B32 good_handshake = 1;
    D_CtrlThread_StatusF("Connecting to server at %S.", sock_string_from_endpoint(scratch.arena, endpoint))
    {
      // rjf: handshake & get state
      DS_Msg server_msg = {DS_MsgKind_Handshake};
      DS_Response response = d_server_msg(scratch.arena, endpoint, &server_msg);
      good_handshake = response.good;
      
      // rjf: report failure
      if(!good_handshake)
      {
        log_user_errorf("Couldn't successfully connect to server at %S (%S).", sock_string_from_endpoint(scratch.arena, endpoint), addr);
      }
    }
    
    // rjf: push connect event
    D_ServerID server_id = 0;
    if(good_handshake)
    {
      Temp scratch = scratch_begin(0, 0);
      D_EventList evts = {0};
      D_Event *evt = d_event_list_push(scratch.arena, &evts);
      d_ctrl_state->server_id_gen += 1;
      server_id = D_ServerID_LocalHost + d_ctrl_state->server_id_gen;
      evt->kind = D_EventKind_ServerConnect;
      evt->u64_code = server_id;
      evt->string = addr;
      d_c2u_push_events(&evts);
      scratch_end(scratch);
    }
    
    // rjf: set up server state
    if(good_handshake)
    {
      D_ServerState *ss = d_ctrl_state->free_server;
      if(ss != 0)
      {
        SLLStackPop_N(d_ctrl_state->free_server, order_next);
      }
      else
      {
        ss = push_array_no_zero(d_ctrl_state->arena, D_ServerState, 1);
      }
      MemoryZeroStruct(ss);
      ss->server_id = server_id;
      ss->dmn_event_arena = arena_alloc();
      DLLPushBack_NP(d_ctrl_state->first_server, d_ctrl_state->last_server, ss, order_next, order_prev);
      U64 slot_idx = server_id%d_ctrl_state->server_slots_count;
      DLLPushBack_NP(d_ctrl_state->server_slots[slot_idx].first, d_ctrl_state->server_slots[slot_idx].last, ss, hash_next, hash_prev);
    }
    
    // rjf: cache (server_id -> endpoint) mapping
    if(good_handshake)
    {
      U64 slot_idx = server_id%d_ctrl_state->open_server_cache.slots_count;
      RWMutexScope(d_ctrl_state->open_server_cache.rw_mutex, 1)
      {
        D_OpenServerNode *node = 0;
        for(D_OpenServerNode *n = d_ctrl_state->open_server_cache.slots[slot_idx].first; n != 0; n = n->next)
        {
          if(n->server_id == server_id)
          {
            node = n;
            break;
          }
        }
        if(node == 0)
        {
          node = d_ctrl_state->open_server_cache.free_node;
          if(node)
          {
            SLLStackPop(d_ctrl_state->open_server_cache.free_node);
          }
          else
          {
            node = push_array(d_ctrl_state->open_server_cache.arena, D_OpenServerNode, 1);
          }
          DLLPushBack(d_ctrl_state->open_server_cache.slots[slot_idx].first, d_ctrl_state->open_server_cache.slots[slot_idx].last, node);
          node->server_id = server_id;
        }
        node->endpoint = endpoint;
      }
    }
    
    // rjf: form handle
    handle.server_id = server_id;
    scratch_end(scratch);
  }
  
  return handle;
}

internal D_ServerState *
d_server_state_from_id(D_ServerID id)
{
  D_ServerState *result = 0;
  U64 slot_idx = id%d_ctrl_state->server_slots_count;
  for(D_ServerState *ss = d_ctrl_state->server_slots[slot_idx].first; ss != 0; ss = ss->hash_next)
  {
    if(ss->server_id == id)
    {
      result = ss;
      break;
    }
  }
  return result;
}

//- rjf: log flusher

internal void
d_ctrl_thread__end_and_flush_log(void)
{
  Temp scratch = scratch_begin(0, 0);
  LogScopeResult log = log_scope_end(scratch.arena);
  append_data_to_file_path(d_ctrl_state->ctrl_thread_log_path, log.strings[LogMsgKind_Info]);
  if(log.strings[LogMsgKind_UserError].size != 0)
  {
    D_EventList evts = {0};
    D_Event *evt = d_event_list_push(scratch.arena, &evts);
    evt->kind       = D_EventKind_Error;
    evt->string     = log.strings[LogMsgKind_UserError];
    d_c2u_push_events(&evts);
  }
  scratch_end(scratch);
}

//- rjf: msg kind implementations

internal void
d_ctrl_thread__status(String8 string)
{
  Temp scratch = scratch_begin(0, 0);
  D_EventList evts = {0};
  D_Event *evt = d_event_list_push(scratch.arena, &evts);
  evt->kind = D_EventKind_Status;
  evt->string = string;
  d_c2u_push_events(&evts);
  scratch_end(scratch);
}

internal void
d_ctrl_thread__statusf(char *fmt, ...)
{
  Temp scratch = scratch_begin(0, 0);
  va_list args;
  va_start(args, fmt);
  String8 string = str8fv(scratch.arena, fmt, args);
  d_ctrl_thread__status(string);
  va_end(args);
  scratch_end(scratch);
}

internal void
d_ctrl_thread__open_remote_server(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  d_ctrl_thread__handle_from_addr_or_connect(msg->address);
}

internal void
d_ctrl_thread__close_remote_server(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  Temp scratch = scratch_begin(0, 0);
  D_Entity *machine = d_entity_from_handle(msg->entity);
  D_EventList evts = {0};
  D_Event *evt = d_event_list_push(scratch.arena, &evts);
  evt->kind = D_EventKind_ServerDisconnect;
  evt->entity = machine->handle;
  d_c2u_push_events(&evts);
  scratch_end(scratch);
}

internal void
d_ctrl_thread__launch(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  Temp scratch = scratch_begin(0, 0);
  SOCK_Endpoint server_endpoint = sock_endpoint_from_string(msg->address);
  String8 server_endpoint_string = sock_string_from_endpoint(scratch.arena, server_endpoint);
  
  //////////////////////////////
  //- rjf: message -> launch parameters for debug servers
  //
  DS_LaunchParams launch_params =
  {
    .command_line       = msg->cmd_line_string_list,
    .path               = msg->path,
    .env                = msg->env_string_list,
    .stdout_path        = msg->stdout_path,
    .stdin_path         = msg->stdin_path,
    .stderr_path        = msg->stderr_path,
    .debug_subprocesses = msg->debug_subprocesses,
    .inherit_env        = msg->env_inherit,
  };
  
  //////////////////////////////
  //- rjf: remote & deploy? -> deploy
  //
  if(msg->address.size != 0 && msg->deploy)
  {
    // rjf: get executable path
    String8 exe_path = str8_list_first(&launch_params.command_line);
    
    // rjf: executable path -> data
    String8 exe_data = data_from_file_path(scratch.arena, exe_path);
    
    // rjf: data -> hash
    U128 exe_hash = u128_hash_from_str8(exe_data);
    
    // rjf: determine if this hash exists remotely
    B32 already_deployed = 0;
    D_CtrlThread_StatusF("Checking if \"%S\" (ID: `%I64x_%I64x`) is deployed.", exe_path, exe_hash.u64[0], exe_hash.u64[1])
    {
      DS_Msg msg = {DS_MsgKind_DeployStatus, .path = exe_path, .hash = exe_hash};
      DS_Response response = d_server_msg(scratch.arena, server_endpoint, &msg);
      already_deployed = response.good;
    }
    
    // rjf: if this hash does *not* exist remotely -> deploy
    if(!already_deployed) D_CtrlThread_StatusF("\"%S\" (ID: `%I64x_%I64x`) not yet deployed. Uploading...", exe_path, exe_hash.u64[0], exe_hash.u64[1])
    {
      DS_Msg msg = {DS_MsgKind_Deploy, .path = exe_path, .hash = exe_hash, .data = exe_data};
      DS_Response response = d_server_msg(scratch.arena, server_endpoint, &msg);
    }
  }
  
  //////////////////////////////
  //- rjf: remote? -> send message to launch, wait on new PID
  //
  U64 pid = 0;
  if(msg->address.size != 0) D_CtrlThread_StatusF("Launching target on %S...", server_endpoint_string)
  {
    Temp scratch = scratch_begin(0, 0);
    DS_Msg server_msg = {DS_MsgKind_Launch, .launch_params = &launch_params};
    DS_Response response = d_server_msg(scratch.arena, server_endpoint, &server_msg);
    pid = response.pid;
    if(!response.good)
    {
      log_user_errorf("Couldn't launch target on server at %S.", server_endpoint_string);
    }
    scratch_end(scratch);
  }
  
  //////////////////////////////
  //- rjf: local? -> launch locally
  //
  else
  {
    pid = ds_ctrl_launch(ctrl_ctx, &launch_params);
  }
  
  //////////////////////////////
  //- rjf: connect to server if needed, tick up launch/attach counter
  //
  if(pid != 0)
  {
    D_Handle server_handle = d_ctrl_thread__handle_from_addr_or_connect(msg->address);
    D_ServerID server_id = server_handle.server_id;
    D_ServerState *ss = d_server_state_from_id(server_id);
    ss->launch_or_attach_counter += 1;
  }
  
  //////////////////////////////
  //- rjf: record (id -> entry points), and (id -> msg_id) so that we know custom entry points for this PID
  //
  // TODO(rjf): PID is not unique across machines. these should be under a server. @multimachine
  //
  D_EntityCtxRWStore *entity_ctx_rw_store = d_ctrl_state->ctrl_thread_entity_store;
  MutexScopeW(d_ctrl_state->ctrl_thread_entity_ctx_rw_mutex)
  {
    for(String8Node *n = msg->entry_points.first; n != 0; n = n->next)
    {
      {
        String8 string = n->string;
        D_Entity *entry = d_entity_alloc(entity_ctx_rw_store, entity_ctx_rw_store->ctx.root, D_EntityKind_EntryPoint, Arch_Null, d_handle_zero(), pid);
        d_entity_equip_string(entity_ctx_rw_store, entry, string);
      }
      {
        D_Entity *entry = d_entity_alloc(entity_ctx_rw_store, entity_ctx_rw_store->ctx.root, D_EntityKind_LaunchMsgID, Arch_Null, d_handle_zero(), pid);
        entry->src_msg_id = msg->msg_id;
      }
    }
  }
  
  scratch_end(scratch);
}

internal void
d_ctrl_thread__attach(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  
  //- rjf: local? -> attach locally
  B32 attach_good = 0;
  if(msg->address.size == 0)
  {
    attach_good = ds_ctrl_attach(ctrl_ctx, msg->os_id);
  }
  
  //- rjf: remote? -> attach remotely, wait for response
  else
  {
    String8 address = msg->address;
    SOCK_Endpoint endpoint = sock_endpoint_from_string(address);
    DS_Msg attach_msg = {DS_MsgKind_Attach, .pid = msg->os_id};
    DS_Response response = d_server_msg(scratch.arena, endpoint, &attach_msg);
    attach_good = response.good;
  }
  
  //- rjf: connect to server if needed & inc launch/attach counter
  if(attach_good)
  {
    D_Handle server_handle = d_ctrl_thread__handle_from_addr_or_connect(msg->address);
    D_ServerID server_id = server_handle.server_id;
    D_ServerState *ss = d_server_state_from_id(server_id);
    ss->launch_or_attach_counter += 1;
  }
  
  //- rjf: run to handshake
  if(attach_good)
  {
    D_Handle server = d_ctrl_thread__handle_from_addr_or_connect(msg->address);
    D_ServerID server_id = server.server_id;
    DMN_Handle unfrozen_process = {0};
    D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
    run_ctrls->run_entities_are_processes = 1;
    run_ctrls->run_entities_are_unfrozen = 1;
    for(B32 done = 0; done == 0;)
    {
      DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, 0, 0);
      switch(event->kind)
      {
        default:{}break;
        case DMN_EventKind_CreateProcess:
        {
          unfrozen_process = event->process;
          D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, run_ctrls, server_id);
          server_ctrls->run_entities.count = 1;
          server_ctrls->run_entities.handles = &unfrozen_process;
        }break;
        case DMN_EventKind_Halt:
        case DMN_EventKind_Exception:
        case DMN_EventKind_Error:
        case DMN_EventKind_HandshakeComplete:
        {
          done = 1;
        }break;
      }
    }
  }
  
  //- rjf: record stop
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind       = D_EventKind_Stopped;
    event->cause      = D_EventCause_Finished;
    event->msg_id     = msg->msg_id;
    event->os_id      = !!attach_good * msg->os_id;
    d_c2u_push_events(&evts);
  }
  
  scratch_end(scratch);
  ProfEnd();
}

internal void
d_ctrl_thread__open_crash_dump(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  Temp scratch = scratch_begin(0, 0);
  
  //////////////////////////////
  //- rjf: unpack path
  //
  String8 path = msg->path;
  File file = file_open(AccessFlag_Read, path);
  FileProperties props = properties_from_file(file);
  FileMap map = file_map_open(AccessFlag_Read, file);
  void *base = file_map_view_open(map, AccessFlag_Read, r1u64(0, props.size));
  String8 data = str8(base, base ? props.size : 0);
  
  //////////////////////////////
  //- rjf: try to parse file data as a dump file, extract abstracted (over format) dump info
  //
  B32 stored = 0;
  D_EventList evts = {0};
  Arena *arena = 0;
  D_DumpMemoryRange *memory_ranges = 0;
  U64 memory_ranges_count = 0;
  D_DumpThread *dump_threads = 0;
  U64 dump_threads_count = 0;
  D_DumpModule *dump_modules = 0;
  U64 dump_modules_count = 0;
  D_Handle process = {0};
  Arch process_arch = Arch_Null;
  OperatingSystem process_os = OperatingSystem_Null;
  U64 exception_vaddr = 0;
  U32 exception_thread_id = 0;
  U32 exception_code = 0;
  U64 exception_context_foff = 0;
  {
    ////////////////////////////
    //- rjf: try minidump parse -> construct events for entity creation
    //
    {
      MDMP_Header header = {0};
      str8_deserial_read_struct(data, 0, &header);
      if(header.magic == MDMP_MAGIC)
      {
        stored = 1;
        arena = arena_alloc();
        
        // rjf: extract directories
        U64 directories_count = 0;
        MDMP_Directory *directories = 0;
        {
          U64 directories_foff = header.stream_directory_foff;
          if(directories_foff < data.size)
          {
            U64 max_directories_count = (data.size - directories_foff) / sizeof(MDMP_Directory);
            directories_count = Min(header.number_of_streams, max_directories_count);
            directories = (MDMP_Directory *)(data.str + directories_foff);
          }
        }
        
        // rjf: gather specific directories
        MDMP_SystemInfo *system_info = 0;
        MDMP_Thread *threads = 0;
        U64 threads_count = 0;
        MDMP_Module *modules = 0;
        U64 modules_count = 0;
        MDMP_MemoryDescriptor32 *memories = 0;
        U64 memories_count = 0;
        MDMP_MemoryDescriptor64 *memories64 = 0;
        U64 memories64_count = 0;
        U64 memories64_base_foff = 0;
        MDMP_ThreadName *thread_names = 0;
        U64 thread_names_count = 0;
        {
          for EachIndex(idx, directories_count)
          {
            MDMP_Directory *dir = &directories[idx];
            switch(dir->stream_kind)
            {
              default:{}break;
              case MDMP_StreamKind_SystemInfo:
              if(data.str + dir->location.foff + dir->location.data_size < data.str + data.size)
              {
                system_info = (MDMP_SystemInfo *)(data.str + dir->location.foff);
              }break;
              case MDMP_StreamKind_ThreadList:
              {
                U32 threads_count_32 = 0;
                U64 off = dir->location.foff;
                off += str8_deserial_read_struct(data, off, &threads_count_32);
                U64 threads_count_max = (data.size - off) / sizeof(MDMP_Thread);
                threads = (MDMP_Thread *)(data.str + off);
                threads_count = Min(threads_count_32, threads_count_max);
              }break;
              case MDMP_StreamKind_ThreadNames:
              {
                U32 thread_names_count_32 = 0;
                U64 off = dir->location.foff;
                off += str8_deserial_read_struct(data, off, &thread_names_count_32);
                U64 thread_names_count_max = (data.size - off) / sizeof(MDMP_ThreadName);
                thread_names = (MDMP_ThreadName *)(data.str + off);
                thread_names_count = Min(thread_names_count_32, thread_names_count_max);
              }break;
              case MDMP_StreamKind_ModuleList:
              {
                U32 modules_count_32 = 0;
                U64 off = dir->location.foff;
                off += str8_deserial_read_struct(data, off, &modules_count_32);
                U64 modules_count_max = (data.size - off) / sizeof(MDMP_Module);
                modules = (MDMP_Module *)(data.str + off);
                modules_count = Min(modules_count_32, modules_count_max);
              }break;
              case MDMP_StreamKind_MemoryList:
              {
                U32 memories_count_32 = 0;
                U64 off = dir->location.foff;
                off += str8_deserial_read_struct(data, off, &memories_count_32);
                U64 memories_count_max = (data.size - off) / sizeof(MDMP_MemoryDescriptor32);
                memories = (MDMP_MemoryDescriptor32 *)(data.str + off);
                memories_count = Min(memories_count_32, memories_count_max);
              }break;
              case MDMP_StreamKind_Memory64List:
              {
                U64 off = dir->location.foff;
                off += str8_deserial_read_struct(data, off, &memories64_count);
                off += str8_deserial_read_struct(data, off, &memories64_base_foff);
                U64 memories64_count_max = (data.size - off) / sizeof(MDMP_MemoryDescriptor64);
                memories64 = (MDMP_MemoryDescriptor64 *)(data.str + off);
                memories64_count = Min(memories64_count, memories64_count_max);
              }break;
              case MDMP_StreamKind_Exception:
              {
                MDMP_ExceptionStream stream = {0};
                str8_deserial_read_struct(data, dir->location.foff, &stream);
                exception_vaddr = stream.exception.exception_addr;
                exception_thread_id = stream.thread_id;
                exception_code = stream.exception.exception_code;
                if(stream.thread_context.data_size != 0 &&
                   stream.thread_context.foff != 0 &&
                   stream.thread_context.foff <= data.size &&
                   stream.thread_context.data_size <= data.size - stream.thread_context.foff)
                {
                  exception_context_foff = stream.thread_context.foff;
                }
              }break;
            }
          }
        }
        
        // rjf: gather memory ranges
        memory_ranges_count = memories_count + memories64_count;
        memory_ranges = push_array(arena, D_DumpMemoryRange, memory_ranges_count);
        for EachIndex(idx, memories_count)
        {
          memory_ranges[idx].base_vaddr = memories[idx].start_of_memory_range;
          memory_ranges[idx].foff_range = r1u64(memories[idx].memory_location.foff, memories[idx].memory_location.foff+memories[idx].memory_location.data_size);
        }
        {
          U64 foff = memories64_base_foff;
          for EachIndex(idx, memories64_count)
          {
            memory_ranges[memories_count + idx].base_vaddr = memories64[memories_count + idx].start_of_memory_range;
            memory_ranges[memories_count + idx].foff_range = r1u64(foff, foff+memories64[idx].size);
            foff += memories64[idx].size;
          }
        }
        
        // rjf: system info -> arch
        if(system_info != 0) switch(system_info->processor_architecture)
        {
          default:{}break;
          case MDMP_Arch_x86:{process_arch = Arch_x86;}break;
          case MDMP_Arch_x64:{process_arch = Arch_x64;}break;
        }
        
        // rjf: system info -> os
        if(system_info != 0) switch(system_info->platform_id)
        {
          default:{}break;
          case MDMP_PlatformID_Win32s:
          case MDMP_PlatformID_Win32Windows:
          case MDMP_PlatformID_Win32NT:
          {
            process_os = OperatingSystem_Windows;
          }break;
        }
        
        // rjf: create process handle
        d_ctrl_state->ctrl_thread_dump_handle_id_gen += 1;
        process = d_dump_handle_make(D_ServerID_LocalHost, d_ctrl_state->ctrl_thread_dump_handle_id_gen);
        
        // rjf: gather threads
        dump_threads_count = threads_count;
        dump_threads = push_array(arena, D_DumpThread, dump_threads_count);
        typedef struct DumpThreadNode DumpThreadNode;
        struct DumpThreadNode
        {
          DumpThreadNode *next;
          D_DumpThread *v;
        };
        U64 dump_thread_from_id_slots_count = threads_count;
        DumpThreadNode **dump_thread_from_id_slots = push_array(scratch.arena, DumpThreadNode *, dump_thread_from_id_slots_count);
        for EachIndex(idx, threads_count)
        {
          d_ctrl_state->ctrl_thread_dump_handle_id_gen += 1;
          MDMP_Thread *thread = &threads[idx];
          D_Handle thread_handle = d_dump_handle_make(D_ServerID_LocalHost, d_ctrl_state->ctrl_thread_dump_handle_id_gen);
          dump_threads[idx].thread_handle = thread_handle;
          dump_threads[idx].id = thread->id;
          B32 is_exception_thread = (thread->id == exception_thread_id && exception_context_foff != 0);
          dump_threads[idx].context_foff = is_exception_thread ? exception_context_foff : thread->thread_context.foff;
          U64 slot_idx = u64_hash_from_str8(str8_struct(&thread->id))%dump_thread_from_id_slots_count;
          DumpThreadNode *n = push_array(scratch.arena, DumpThreadNode, 1);
          n->v = &dump_threads[idx];
          SLLStackPush(dump_thread_from_id_slots[slot_idx], n);
        }
        
        // rjf: equip thread names
        for EachIndex(idx, thread_names_count)
        {
          MDMP_ThreadName *thread_name = &thread_names[idx];
          U64 slot_idx = u64_hash_from_str8(str8_struct(&thread_name->thread_id))%dump_thread_from_id_slots_count;
          D_DumpThread *thread = 0;
          for(DumpThreadNode *n = dump_thread_from_id_slots[slot_idx]; n != 0; n = n->next)
          {
            if(n->v->id == thread_name->thread_id)
            {
              thread = n->v;
              break;
            }
          }
          if(thread != 0)
          {
            U64 name_foff = thread_name->thread_name_foff;
            U32 name_size_supposedly = 0;
            U64 off = name_foff;
            off += str8_deserial_read_struct(data, off, &name_size_supposedly);
            U64 name_size_max = (data.size - off);
            U64 name_size = Min(name_size_max, name_size_supposedly);
            String16 name16 = str16((U16 *)(data.str + off), name_size/sizeof(U16));
            String8 name8 = str8_from_16(arena, name16);
            thread->name = name8;
          }
        }
        
        // rjf: gather modules
        dump_modules_count = modules_count;
        dump_modules = push_array(arena, D_DumpModule, dump_modules_count);
        for EachIndex(idx, modules_count)
        {
          // rjf: unpack module
          MDMP_Module *module = &modules[idx];
          Rng1U64 vaddr_range = r1u64(module->image_base_vaddr, module->image_base_vaddr + module->image_size);
          String8 module_name = {0};
          {
            U64 module_name_off = module->module_name_foff;
            U64 off = module_name_off;
            U32 module_name_size = 0;
            off += str8_deserial_read_struct(data, off, &module_name_size);
            String8 module_name_raw_data = str8_prefix(str8_skip(data, off), module_name_size);
            String16 module_name_16 = str16((U16 *)module_name_raw_data.str, module_name_raw_data.size / sizeof(U16));
            module_name = str8_from_16(scratch.arena, module_name_16);
            module_name = path_normalized_from_string(scratch.arena, module_name);
          }
          
          // rjf: relativize module path to the dmp file, if needed
          {
            String8 relative_module_path = str8f(scratch.arena, "%S/%S", str8_chop_last_slash(path), str8_skip_last_slash(module_name));
            if(properties_from_file_path(relative_module_path).created != 0)
            {
              module_name = relative_module_path;
            }
          }
          
          // rjf: check if the local module matches the dump's version
          B32 local_module_matches = 1;
          {
            File file = file_open(AccessFlag_Read|AccessFlag_ShareRead, module_name);
            if(file_match(file, file_zero()))
            {
              local_module_matches = 0;
            }
            else
            {
              FileProperties props = properties_from_file(file);
              FileMap map = file_map_open(AccessFlag_Read, file);
              void *base = file_map_view_open(map, AccessFlag_Read, r1u64(0, props.size));
              String8 data = str8((U8 *)base, props.size);
              PE_BinInfo pe = pe_bin_info_from_data(scratch.arena, data);
              local_module_matches = (pe.timestamp == module->time_date_stamp);
            }
            file_close(file);
          }
          
          // rjf: download module if needed
#if defined(SYMBOL_SERVER_H)
          if(!local_module_matches)
          {
            module_name = smsv_local_module_path_from_key(scratch.arena, str8_skip_last_slash(module_name), module->time_date_stamp, module->image_size);
            smsv_fill_local_path(module_name);
            smsv_wait_local_path(module_name, max_U64);
          }
#endif
          
          // rjf: unpack module file
          File module_file = file_open(AccessFlag_Read|AccessFlag_ShareRead, module_name);
          FileProperties module_props = properties_from_file(module_file);
          FileMap module_map = file_map_open(AccessFlag_Read, module_file);
          void *module_base = file_map_view_open(module_map, AccessFlag_Read, r1u64(0, module_props.size));
          String8 module_data = str8(module_base, module_props.size);
          
          // rjf: store
          d_ctrl_state->ctrl_thread_dump_handle_id_gen += 1;
          dump_modules[idx].module_handle = d_dump_handle_make(D_ServerID_LocalHost, d_ctrl_state->ctrl_thread_dump_handle_id_gen);
          dump_modules[idx].vaddr_range   = vaddr_range;
          dump_modules[idx].path          = str8_copy(arena, module_name);
          dump_modules[idx].file          = module_file;
          dump_modules[idx].props         = module_props;
          dump_modules[idx].map           = module_map;
          dump_modules[idx].base          = module_base;
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: record process creation
  //
  {
    D_Event *evt = d_event_list_push(scratch.arena, &evts);
    evt->kind      = D_EventKind_NewProc;
    evt->msg_id    = msg->msg_id;
    evt->entity    = process;
    evt->arch      = process_arch;
    evt->os        = process_os;
    evt->string    = path;
  }
  
  //////////////////////////////
  //- rjf: store the dump parse artifacts in the dump cache, otherwise release
  //
  if(stored)
  {
    U64 hash = d_hash_from_handle(process);
    D_DumpCache *cache = &d_ctrl_state->dump_cache;
    U64 slot_idx = hash%cache->slots_count;
    Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
    RWMutexScope(stripe->rw_mutex, 1)
    {
      D_DumpNode *node = stripe->free;
      if(node != 0)
      {
        stripe->free = node->next;
      }
      else
      {
        node = push_array(stripe->arena, D_DumpNode, 1);
      }
      DLLPushBack(cache->slots[slot_idx].first, cache->slots[slot_idx].last, node);
      node->process             = process;
      node->file                = file;
      node->props               = props;
      node->map                 = map;
      node->base                = base;
      node->arena               = arena;
      node->memory_ranges       = memory_ranges;
      node->memory_ranges_count = memory_ranges_count;
      node->threads             = dump_threads;
      node->threads_count       = dump_threads_count;
      node->modules             = dump_modules;
      node->modules_count       = dump_modules_count;
    }
  }
  else
  {
    if(arena != 0)
    {
      arena_release(arena);
    }
    file_map_view_close(map, base, r1u64(0, props.size));
    file_map_close(map);
    file_close(file);
  }
  
  //////////////////////////////
  //- rjf: record thread creation
  //
  for EachIndex(idx, dump_threads_count)
  {
    D_Handle thread_handle = dump_threads[idx].thread_handle;
    D_Event *evt = d_event_list_push(scratch.arena, &evts);
    evt->kind       = D_EventKind_NewThread;
    evt->msg_id     = msg->msg_id;
    evt->entity     = thread_handle;
    evt->parent     = process;
    evt->arch       = process_arch;
    evt->os_id      = dump_threads[idx].id;
    // TODO(rjf): evt->stack_base = ; (use thread->stack)
    // TODO(rjf): evt->tls_root   = ; (use thread->thread_context)
    if(dump_threads[idx].name.size != 0)
    {
      D_Event *evt2 = d_event_list_push(scratch.arena, &evts);
      evt2->kind       = D_EventKind_ThreadName;
      evt2->msg_id     = msg->msg_id;
      evt2->entity     = thread_handle;
      evt2->parent     = process;
      evt2->string     = dump_threads[idx].name;
      evt2->os_id      = dump_threads[idx].id;
    }
  }
  
  //////////////////////////////
  //- rjf: record module loading
  //
  for EachIndex(idx, dump_modules_count)
  {
    //- rjf: open module
    D_Handle module_handle = dump_modules[idx].module_handle;
    Rng1U64 vaddr_range = dump_modules[idx].vaddr_range;
    
    //- rjf: analyze module file, produce module info
    Arena *module_info_arena = arena_alloc();
    D_ModuleInfo module_info = {0};
    {
      String8 module_data = str8((U8 *)dump_modules[idx].base, dump_modules[idx].props.size);
      
      //- rjf: PEs
      PE_BinInfo pe = pe_bin_info_from_data(scratch.arena, module_data);
      if(pe.arch != Arch_Null)
      {
        //- rjf: fill basics
        module_info.entry_point_voff = pe.entry_point;
        
        //- rjf: fill unwinder info
        switch(pe.arch)
        {
          default:{}break;
          case Arch_x64:
          if(PE_DataDirectoryIndex_EXCEPTIONS < pe.data_dir_count)
          {
            Rng1U64 pdatas_foff_range = pe.data_dir_franges[PE_DataDirectoryIndex_EXCEPTIONS];
            U64 pdatas_count_supposedly = dim_1u64(pdatas_foff_range) / sizeof(PE_IntelPdata);
            U64 pdatas_count_possible = pdatas_foff_range.min < module_data.size ? (module_data.size - pdatas_foff_range.min) / sizeof(PE_IntelPdata) : 0;
            U64 pdatas_count = Min(pdatas_count_possible, pdatas_count_supposedly);
            PE_X64_UWND_ModuleUnwindInfo *module_unwind_info = push_array(module_info_arena, PE_X64_UWND_ModuleUnwindInfo, 1);
            module_unwind_info->pdatas_count = pdatas_count;
            module_unwind_info->pdatas       = (PE_IntelPdata *)(module_data.str + pdatas_foff_range.min);
            module_info.unwinder     = UWND_Unwinder_PEx64;
            module_info.unwind_info  = module_unwind_info;
          }break;
        }
        
        //- rjf: fill debug path info
        {
          String8 raw_debug_dir = str8_substr(module_data, pe.data_dir_franges[PE_DataDirectoryIndex_DEBUG]);
          PE_DebugInfoList debug_dir = pe_debug_info_list_from_raw_debug_dir(scratch.arena, module_data, raw_debug_dir);
          for(PE_DebugInfoNode *n = debug_dir.first; n != 0; n = n->next)
          {
            if(n->v.path.size != 0)
            {
              String8 debug_path_absolutified = n->v.path;
              if(path_style_from_str8(n->v.path) == PathStyle_Relative)
              {
                debug_path_absolutified = path_absolute_dst_from_relative_dst_src(scratch.arena, n->v.path, str8_chop_last_slash(dump_modules[idx].path));
              }
              module_info.local_debug_info_path = str8_copy(module_info_arena, debug_path_absolutified);
              module_info.dbg_name = str8_skip_last_slash(module_info.local_debug_info_path);
              module_info.dbg_guid = n->v.guid;
              module_info.dbg_age  = n->v.age;
              break;
            }
          }
        }
        
        //- TODO(rjf): still missing: raddbg data (rare but in theory possible)
      }
    }
    
    //- rjf: store module info
    d_module_info_store(module_handle, &module_info_arena, &module_info);
    
    //- rjf: open debug info
    String8 initial_debug_info_path = d_initial_debug_info_path_from_module(scratch.arena, module_handle);
    U64 debug_info_timestamp = properties_from_file_path(initial_debug_info_path).modified;
    DI_Key initial_dbgi_key = di_key_from_path_timestamp(initial_debug_info_path, debug_info_timestamp);
    di_open(initial_dbgi_key);
    
    //- rjf: push module load event
    {
      D_Event *evt = d_event_list_push(scratch.arena, &evts);
      evt->kind       = D_EventKind_NewModule;
      evt->msg_id     = msg->msg_id;
      evt->entity     = module_handle;
      evt->parent     = process;
      evt->arch       = process_arch;
      evt->vaddr_rng  = vaddr_range;
      evt->string     = dump_modules[idx].path;
      // TODO(rjf): evt->stack_base = ; (use thread->stack)
      // TODO(rjf): evt->tls_root   = ; (use thread->thread_context)
    }
    
    //- rjf: push debug info initial path set event
    {
      D_Event *evt = d_event_list_push(scratch.arena, &evts);
      evt->kind       = D_EventKind_ModuleDebugInfoPathChange;
      evt->msg_id     = msg->msg_id;
      evt->entity     = module_handle;
      evt->parent     = process;
      evt->timestamp  = debug_info_timestamp;
      evt->string     = initial_debug_info_path;
    }
  }
  
  //- rjf: record stop
  {
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind   = D_EventKind_Stopped;
    event->cause  = D_EventCause_Finished;
    event->msg_id = msg->msg_id;
    if(exception_thread_id != 0)
    {
      D_Handle thread = {0};
      for EachIndex(idx, dump_threads_count)
      {
        if(dump_threads[idx].id == exception_thread_id)
        {
          thread = dump_threads[idx].thread_handle;
          break;
        }
      }
      event->cause = D_EventCause_InterruptedByException;
      event->exception_code = exception_code;
      event->entity = thread;
      event->parent = process;
    }
  }
  
  //- rjf: push all events from the parse
  ins_atomic_u64_inc_eval(&d_ctrl_state->mem_gen);
  ins_atomic_u64_inc_eval(&d_ctrl_state->reg_gen);
  ins_atomic_u64_inc_eval(&d_ctrl_state->run_gen);
  d_c2u_push_events(&evts);
  
  scratch_end(scratch);
}

internal void
d_ctrl_thread__kill(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  B32 kill_worked = 0;
  D_EventCause cause = D_EventCause_Finished;
  switch(msg->entity.controller_kind)
  {
    //////////////////////////////
    //- rjf: demon debugging
    //
    case D_ControllerKind_Demon:
    {
      D_Entity *process = d_entity_from_handle(msg->entity);
      D_Entity *server = d_entity_ancestor_from_kind(process, D_EntityKind_Server);
      DMN_Handle process_dmn = d_dmn_from_handle(process->handle);
      
      //- rjf: send kill - local demon debugging case
      if(msg->entity.server_id == D_ServerID_LocalHost)
      {
        U32 exit_code = msg->exit_code;
        kill_worked = ds_ctrl_kill(ctrl_ctx, process_dmn, exit_code);
      }
      
      //- rjf: send kill - remote demon debugging case
      else if(msg->entity.server_id != D_ServerID_LocalHost)
      {
        SOCK_Endpoint endpoint = d_endpoint_from_server_id(process->handle.server_id);
        DS_Msg kill_msg = {DS_MsgKind_Kill, .entity = d_dmn_from_handle(process->handle)};
        DS_Response response = d_server_msg(scratch.arena, endpoint, &kill_msg);
        kill_worked = response.good;
      }
      
      //- rjf: wait for process to be dead
      if(kill_worked)
      {
        // rjf: set up run controls for the server which owns this process
        D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
        run_ctrls->run_entities_are_unfrozen = 1;
        run_ctrls->run_entities_are_processes = 1;
        D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, run_ctrls, server->handle.server_id);
        server_ctrls->run_entities.count = 1;
        server_ctrls->run_entities.handles = &process_dmn;
        
        // rjf: wait for the kill event
        for(B32 done = 0; done == 0;)
        {
          DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, 0, 0);
          switch(event->kind)
          {
            default:{}break;
            case DMN_EventKind_ExitProcess:
            if(dmn_handle_match(event->process, process_dmn))
            {
              done = 1;
            }break;
            case DMN_EventKind_Error:{done = 1; cause = D_EventCause_Error;}break;
            case DMN_EventKind_Halt: {done = 1; cause = D_EventCause_InterruptedByHalt;}break;
          }
        }
      }
    }break;
    
    //////////////////////////////
    //- rjf: dump debugging
    //
    case D_ControllerKind_Dump:
    {
      kill_worked = 1;
      d_ctrl_thread__close_dump_process(msg->msg_id, msg->entity);
    }
  }
  
  //////////////////////////////
  //- rjf: record stop
  //
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind       = D_EventKind_Stopped;
    event->cause      = cause;
    event->msg_id     = msg->msg_id;
    if(kill_worked)
    {
      event->entity = msg->entity;
    }
    d_c2u_push_events(&evts);
  }
  
  scratch_end(scratch);
  ProfEnd();
}

internal void
d_ctrl_thread__kill_all(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  U32 exit_code = msg->exit_code;
  D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
  
  //- rjf: gather all currently existing processes
  D_EntityArray initial_processes = d_entity_array_from_kind(D_EntityKind_Process);
  typedef struct Task Task;
  struct Task
  {
    Task *next;
    Task *prev;
    D_Entity *process;
  };
  Task *first_task = 0;
  Task *last_task = 0;
  for EachIndex(idx, initial_processes.count)
  {
    D_Entity *entity = initial_processes.v[idx];
    Task *t = push_array(scratch.arena, Task, 1);
    t->process = entity;
    DLLPushBack(first_task, last_task, t);
  }
  
  //- rjf: kill processes as needed, wait for all processes to be dead
  D_EventCause cause = D_EventCause_Finished;
  if(first_task != 0)
  {
    for(B32 done = 0; !done;)
    {
      // rjf: kill remaining processes
      for(Task *t = first_task, *next = 0; t != 0; t = next)
      {
        next = t->next;
        B32 kill_worked = 0;
        switch((D_ControllerKindEnum)t->process->handle.controller_kind)
        {
          case D_ControllerKind_Demon:
          {
            D_Entity *process = d_entity_from_handle(t->process->handle);
            D_Entity *server = d_entity_ancestor_from_kind(process, D_EntityKind_Server);
            DMN_Handle process_dmn = d_dmn_from_handle(process->handle);
            
            //- rjf: send kill - local demon debugging case
            if(t->process->handle.server_id == D_ServerID_LocalHost)
            {
              U32 exit_code = msg->exit_code;
              kill_worked = ds_ctrl_kill(ctrl_ctx, process_dmn, exit_code);
            }
            
            //- rjf: send kill - remote demon debugging case
            else if(t->process->handle.server_id != D_ServerID_LocalHost)
            {
              SOCK_Endpoint endpoint = d_endpoint_from_server_id(process->handle.server_id);;
              DS_Msg kill_msg = {DS_MsgKind_Kill, .entity = d_dmn_from_handle(t->process->handle)};
              DS_Response response = d_server_msg(scratch.arena, endpoint, &kill_msg);
              kill_worked = response.good;
            }
          }break;
          case D_ControllerKind_Dump: {kill_worked = 1; d_ctrl_thread__close_dump_process(msg->msg_id, t->process->handle);}break;
        }
        if(kill_worked)
        {
          DLLRemove(first_task, last_task, t);
        }
      }
      
      // rjf: get next event
      D_ServerID event_server_id = 0;
      DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, 0, &event_server_id);
      
      // rjf: process event
      switch(event->kind)
      {
        default:{}break;
        case DMN_EventKind_CreateProcess:
        {
          D_Entity *new_process = d_entity_from_handle(d_handle_from_dmn(event_server_id, event->process));
          Task *t = push_array(scratch.arena, Task, 1);
          t->process = new_process;
          DLLPushBack(first_task, last_task, t);
        }break;
        case DMN_EventKind_Error:{done = 1; cause = D_EventCause_Error;}break;
        case DMN_EventKind_Halt: {done = 1; cause = D_EventCause_InterruptedByHalt;}break;
      }
      
      // rjf: end if all processes are gone
      D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
      if(processes.count == 0)
      {
        done = 1;
      }
    }
  }
  
  //- rjf: record stop
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind       = D_EventKind_Stopped;
    event->cause      = cause;
    event->msg_id     = msg->msg_id;
    d_c2u_push_events(&evts);
  }
  
  scratch_end(scratch);
  ProfEnd();
}

internal void
d_ctrl_thread__detach(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  B32 detach_worked = 0;
  D_EventCause cause = D_EventCause_Finished;
  
  //- rjf: detach
  switch(msg->entity.controller_kind)
  {
    //////////////////////////////
    //- rjf: demon debugging
    //
    case D_ControllerKind_Demon:
    {
      //- rjf: send detach - local demon debugging case
      if(msg->entity.server_id == D_ServerID_LocalHost)
      {
        detach_worked = ds_ctrl_detach(ctrl_ctx, d_dmn_from_handle(msg->entity));
      }
      
      //- rjf: send detach - remote demon debugging case
      else
      {
        String8 address = msg->address;
        SOCK_Endpoint endpoint = sock_endpoint_from_string(address);
        DS_Msg detach_msg = {DS_MsgKind_Detach, .entity = d_dmn_from_handle(msg->entity)};
        DS_Response response = d_server_msg(scratch.arena, endpoint, &detach_msg);
        detach_worked = response.good;
      }
      
      //- rjf: wait for process to be dead
      DMN_Handle process_dmn = d_dmn_from_handle(msg->entity);
      D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
      run_ctrls->run_entities_are_unfrozen = 1;
      run_ctrls->run_entities_are_processes = 1;
      D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, run_ctrls, msg->entity.server_id);
      server_ctrls->run_entities.handles = &process_dmn;
      server_ctrls->run_entities.count = 1;
      for(B32 done = 0; !done;)
      {
        DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, 0, 0);
        switch(event->kind)
        {
          default:{}break;
          case DMN_EventKind_ExitProcess:
          if(dmn_handle_match(event->process, process_dmn))
          {
            done = 1;
          }break;
          case DMN_EventKind_Error:{done = 1; cause = D_EventCause_Error;}break;
          case DMN_EventKind_Halt: {done = 1; cause = D_EventCause_InterruptedByHalt;}break;
        }
      }
    }break;
    
    //////////////////////////////
    //- rjf: dump debugging
    //
    case D_ControllerKind_Dump:
    {
      detach_worked = 1;
      d_ctrl_thread__close_dump_process(msg->msg_id, msg->entity);
    }break;
  }
  
  //- rjf: record stop
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind       = D_EventKind_Stopped;
    event->cause      = cause;
    event->msg_id     = msg->msg_id;
    if(detach_worked)
    {
      event->entity = msg->entity;
    }
    d_c2u_push_events(&evts);
  }
  
  scratch_end(scratch);
  ProfEnd();
}

internal void
d_ctrl_thread__run(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  DMN_Event *stop_event = 0;
  D_ServerID stop_event_server_id = 0;
  D_EventCause stop_cause = D_EventCause_Null;
  D_EntityCtx *entity_ctx = &d_ctrl_state->ctrl_thread_entity_store->ctx;
  D_Handle target_thread = msg->entity;
  D_Handle target_process = msg->parent;
  DMN_Handle target_thread_dmn = d_dmn_from_handle(target_thread);
  DMN_Handle target_process_dmn = d_dmn_from_handle(target_process);
  D_Entity *target_process_entity = d_entity_from_handle(target_process);
  U64 spoof_ip_vaddr = 911;
  log_infof("d_ctrl_thread__run:\n{\n");
  
  //////////////////////////////
  //- rjf: gather all initial breakpoints
  //
  typedef struct ServerTrapListNode ServerTrapListNode;
  struct ServerTrapListNode
  {
    ServerTrapListNode *next;
    D_ServerID server_id;
    DMN_TrapChunkList trap_net_traps;
    DMN_TrapChunkList joined_traps;
  };
  U64 server_trap_list_slots_count = 8;
  ServerTrapListNode **server_trap_list_slots = push_array(scratch.arena, ServerTrapListNode *, server_trap_list_slots_count);
  {
    D_Entity *thread = d_entity_from_handle(target_thread);
    D_EvalScope *eval_scope = d_ctrl_thread__eval_scope_begin(scratch.arena, &msg->user_bps, thread);
    for(D_Entity *server = entity_ctx->root->first;
        server != &d_entity_nil;
        server = server->next)
    {
      if(server->kind != D_EntityKind_Server) { continue; }
      
      //- rjf: push server trap list node
      ServerTrapListNode *trap_list_node = push_array(scratch.arena, ServerTrapListNode, 1);
      SLLStackPush(server_trap_list_slots[server->handle.server_id%server_trap_list_slots_count], trap_list_node);
      trap_list_node->server_id = server->handle.server_id;
      
      //- rjf: for each process in each server, resolve traps
      for(D_Entity *process = server->first; process != &d_entity_nil; process = process->next)
      {
        if(process->kind != D_EntityKind_Process) { continue; }
        
        // rjf: resolve module-dependent user bps
        for(D_Entity *module = process->first; module != &d_entity_nil; module = module->next)
        {
          if(module->kind != D_EntityKind_Module) { continue; }
          d_ctrl_thread__append_resolved_module_user_bp_traps(scratch.arena, eval_scope, process->handle, module->handle, &msg->user_bps, &trap_list_node->joined_traps);
        }
        
        // rjf: push process-declared breakpoins
        for(D_Entity *bp = process->first; bp != &d_entity_nil; bp = bp->next)
        {
          if(bp->kind != D_EntityKind_Breakpoint) { continue; }
          d_ctrl_thread__append_program_defined_bp_traps(scratch.arena, bp, &trap_list_node->joined_traps);
        }
        
        // rjf: push virtual-address user breakpoints per-process
        d_ctrl_thread__append_resolved_process_user_bp_traps(scratch.arena, eval_scope, process->handle, &msg->user_bps, &trap_list_node->joined_traps);
      }
    }
    d_ctrl_thread__eval_scope_end(eval_scope);
  }
  
  //////////////////////////////
  //- rjf: read initial stack-pointer-check value
  //
  // This MUST happen before any threads move, including single-stepping stuck
  // threads, because otherwise, their stack pointer may change, if single-stepping
  // causes e.g. entrance into a function via a call instruction.
  //
  U64 sp_check_value = d_sp_from_thread(target_thread);
  log_infof("sp_check_value := 0x%I64x\n", sp_check_value);
  
  //////////////////////////////
  //- rjf: single step "stuck threads"
  //
  // "Stuck threads" are threads that are already on a User BP and would hit
  // it immediately if resumed with all User BPs enabled. To get them "unstuck"
  // we just need to single step them to get them off their current instruction.
  //
  // This only applies to threads OTHER THAN the target thread. If the target
  // thread is on a user breakpoint, then we need to let trap net logic run,
  // which may include features put on a trap net trap at the same address as
  // the user breakpoint.
  //
  B32 target_thread_is_on_user_bp_and_trap_net_trap = 0;
  if(stop_event == 0)
  {
    // rjf: gather stuck threads
    D_HandleList stuck_threads = {0};
    for(D_Entity *server = entity_ctx->root->first;
        server != &d_entity_nil;
        server = server->next)
    {
      if(server->kind != D_EntityKind_Server) { continue; }
      ServerTrapListNode *trap_list_node = 0;
      {
        U64 slot_idx = server->handle.server_id%server_trap_list_slots_count;
        for(ServerTrapListNode *n = server_trap_list_slots[slot_idx]; n != 0; n = n->next)
        {
          if(n->server_id == server->handle.server_id)
          {
            trap_list_node = n;
            break;
          }
        }
      }
      for(D_Entity *process = server->first; process != &d_entity_nil; process = process->next)
      {
        if(process->kind != D_EntityKind_Process) { continue; }
        for(D_Entity *thread = process->first; thread != &d_entity_nil; thread = thread->next)
        {
          if(thread->kind != D_EntityKind_Thread) { continue; }
          U64 rip = d_ip_from_thread(thread->handle);
          
          // rjf: determine if thread is frozen
          B32 thread_is_frozen = thread->is_frozen;
          
          // rjf: not frozen? -> check if stuck & gather if so
          if(!thread_is_frozen)
          {
            for(DMN_TrapChunkNode *n = trap_list_node->joined_traps.first; n != 0; n = n->next)
            {
              B32 is_on_user_bp = 0;
              for(DMN_Trap *trap_ptr = n->v; trap_ptr < n->v+n->count; trap_ptr += 1)
              {
                if(dmn_handle_match(trap_ptr->process, d_dmn_from_handle(process->handle)) && trap_ptr->vaddr == rip)
                {
                  is_on_user_bp = 1;
                }
              }
              
              B32 is_on_net_trap = 0;
              for(D_TrapNode *n = msg->traps.first; n != 0; n = n->next)
              {
                if(n->v.vaddr == rip)
                {
                  is_on_net_trap = 1;
                }
              }
              
              if(is_on_user_bp && (!is_on_net_trap || !d_handle_match(thread->handle, target_thread)))
              {
                d_handle_list_push(scratch.arena, &stuck_threads, thread->handle);
              }
              
              if(is_on_user_bp && is_on_net_trap && d_handle_match(thread->handle, target_thread))
              {
                target_thread_is_on_user_bp_and_trap_net_trap = 1;
              }
            }
          }
        }
      }
    }
    
    // rjf: actually step stuck threads
    for(D_HandleNode *node = stuck_threads.first;
        node != 0;
        node = node->next)
    {
      D_Handle thread = node->v;
      DMN_Handle thread_dmn = d_dmn_from_handle(thread);
      U64 thread_pre_rip = d_ip_from_thread(thread);
      U64 thread_post_rip = thread_pre_rip;
      D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
      run_ctrls->run_entities_are_unfrozen = 1;
      D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, run_ctrls, thread.server_id);
      server_ctrls->run_entities.handles = &thread_dmn;
      server_ctrls->run_entities.count = 1;
      for(B32 done = 0; !done;)
      {
        if(thread_post_rip == thread_pre_rip)
        {
          run_ctrls->single_step_thread = thread;
        }
        D_ServerID server_id = 0;
        DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, 0, &server_id);
        thread_post_rip = d_ip_from_thread(thread);
        switch(event->kind)
        {
          default:{}break;
          case DMN_EventKind_ExitThread:
          if(d_handle_match(d_handle_from_dmn(server_id, event->thread), thread))
          {
            stop_cause = D_EventCause_Error;
            goto stop;
          }break;
          case DMN_EventKind_Error:      stop_cause = D_EventCause_Error; goto stop;
          case DMN_EventKind_Exception:  stop_cause = D_EventCause_InterruptedByException; goto stop;
          case DMN_EventKind_Trap:       stop_cause = D_EventCause_InterruptedByTrap; goto stop;
          case DMN_EventKind_Halt:       stop_cause = D_EventCause_InterruptedByHalt; goto stop;
          stop:;
          {
            stop_event = event;
            stop_event_server_id = server_id;
            done = 1;
          }break;
          case DMN_EventKind_SingleStep:
          {
            done = dmn_handle_match(thread_dmn, event->thread);
          }break;
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: gather frozen threads for all servers
  //
  typedef struct ServerFrozenThreadsNode ServerFrozenThreadsNode;
  struct ServerFrozenThreadsNode
  {
    ServerFrozenThreadsNode *next;
    D_ServerID server_id;
    DMN_HandleArray frozen_threads;
  };
  U64 server_frozen_threads_slots_count = 8;
  ServerFrozenThreadsNode **server_frozen_threads_slots = push_array(scratch.arena, ServerFrozenThreadsNode *, server_frozen_threads_slots_count);
  {
    for(D_Entity *server = entity_ctx->root->first;
        server != &d_entity_nil;
        server = server->next)
    {
      if(server->kind != D_EntityKind_Server) { continue; }
      Temp scratch2 = scratch_begin(&scratch.arena, 1);
      
      // rjf: gather frozen threads on this server
      DMN_HandleList frozen_threads_list = {0};
      for(D_Entity *process = server->first; process != &d_entity_nil; process = process->next)
      {
        if(process->kind != D_EntityKind_Process) { continue; }
        for(D_Entity *thread = process->first; thread != &d_entity_nil; thread = thread->next)
        {
          if(thread->is_frozen)
          {
            dmn_handle_list_push(scratch2.arena, &frozen_threads_list, d_dmn_from_handle(thread->handle));
          }
        }
      }
      
      // rjf: store
      ServerFrozenThreadsNode *frozen_threads_node = push_array(scratch.arena, ServerFrozenThreadsNode, 1);
      SLLStackPush(server_frozen_threads_slots[server->handle.server_id%server_frozen_threads_slots_count], frozen_threads_node);
      frozen_threads_node->server_id = server->handle.server_id;
      frozen_threads_node->frozen_threads = dmn_handle_array_from_list(scratch.arena, &frozen_threads_list);
      
      scratch_end(scratch2);
    }
  }
  
  //////////////////////////////
  //- rjf: resolve trap net - add to server(s)
  //
  {
    // rjf: for now, we can only have one selected thread, so we just have one list of
    // trap net traps, and then we just need to add those to the target thread server.
    DMN_TrapChunkList trap_net_traps = {0};
    for(D_TrapNode *node = msg->traps.first;
        node != 0;
        node = node->next)
    {
      DMN_Trap trap = {d_dmn_from_handle(target_process), node->v.vaddr};
      dmn_trap_chunk_list_push(scratch.arena, &trap_net_traps, 256, &trap);
    }
    
    // rjf: add to server
    {
      D_ServerID server_id = target_thread.server_id;
      U64 slot_idx = server_id%server_trap_list_slots_count;
      for(ServerTrapListNode *n = server_trap_list_slots[slot_idx]; n != 0; n = n->next)
      {
        if(n->server_id == server_id)
        {
          n->trap_net_traps = trap_net_traps;
          dmn_trap_chunk_list_concat_shallow_copy(scratch.arena, &n->joined_traps, &n->trap_net_traps);
          break;
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: record start
  //
  if(stop_event == 0)
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind = D_EventKind_Started;
    d_c2u_push_events(&evts);
  }
  
  //////////////////////////////
  //- rjf: run loop
  //
  if(stop_event == 0)
  {
    B32 spoof_mode = 0;
    D_Spoof spoof = {0};
    DMN_TrapChunkList entry_traps = {0};
    
    ////////////////////////////
    //- rjf: produce run controls, fill controls that are loop invariants
    //
    D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
    {
      run_ctrls->priority_thread = target_thread;
      for(D_Entity *server = entity_ctx->root->first;
          server != &d_entity_nil;
          server = server->next)
      {
        if(server->kind != D_EntityKind_Server) { continue; }
        D_ServerID server_id = server->handle.server_id;
        
        // rjf: server ID -> frozen threads on that server
        DMN_HandleArray frozen_threads = {0};
        {
          U64 slot_idx = server_id%server_frozen_threads_slots_count;
          for(ServerFrozenThreadsNode *n = server_frozen_threads_slots[slot_idx]; n != 0; n = n->next)
          {
            if(n->server_id == server_id)
            {
              frozen_threads = n->frozen_threads;
              break;
            }
          }
        }
        
        // rjf: server ID -> joined traps (both trap net & user bp traps)
        DMN_TrapChunkList trap_list = {0};
        {
          U64 slot_idx = server_id%server_trap_list_slots_count;
          for(ServerTrapListNode *n = server_trap_list_slots[slot_idx]; n != 0; n = n->next)
          {
            if(n->server_id == server_id)
            {
              trap_list = n->joined_traps;
              break;
            }
          }
        }
        
        // rjf: fill the run controls for this server
        D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, run_ctrls, server_id);
        server_ctrls->run_entities = frozen_threads;
        server_ctrls->traps = trap_list;
        server_ctrls->ignore_previous_exception = 1;
      }
    }
    
    //- rjf: loop
    for(U64 run_loop_idx = 0;; run_loop_idx += 1)
    {
      //////////////////////////
      //- rjf: choose spoof
      //
      D_Spoof *run_spoof = 0;
#if 0 // TODO(rjf): @multimachine not doing spoofs anymore, turning this off for cross-server stuff for now
      if(spoof_mode)
      {
        run_spoof = &spoof;
      }
#endif
      
      //////////////////////////
      //- rjf: choose low level traps
      //
#if 0 // TODO(rjf): @multimachine not doing spoofs anymore, turning this off for cross-server stuff for now
      DMN_TrapChunkList *trap_list = &joined_traps;
      if(spoof_mode)
      {
        trap_list = &user_traps;
      }
#endif
      
      //////////////////////////
      //- rjf: stop prioritizing scheduling the priority thread after loop 0
      //
      if(run_loop_idx == 1)
      {
        run_ctrls->priority_thread = d_handle_zero();
      }
      
      //////////////////////////
      //- rjf: setup run controls
      //
#if 0 // TODO(rjf): @multimachine
      DMN_RunCtrls run_ctrls = {0};
      if(run_loop_idx == 0)
      {
        run_ctrls.priority_thread = target_thread_dmn;
      }
      run_ctrls.ignore_previous_exception = 1;
      run_ctrls.run_entity_count = frozen_threads.count;
      run_ctrls.run_entities     = push_array(scratch.arena, DMN_Handle, run_ctrls.run_entity_count);
      run_ctrls.run_entities_are_unfrozen = 0;
      {
        U64 idx = 0;
        for(D_EntityNode *n = frozen_threads.first; n != 0; n = n->next)
        {
          run_ctrls.run_entities[idx] = d_dmn_from_handle(n->v->handle);
          idx += 1;
        }
      }
      run_ctrls.traps = *trap_list;
#endif
      
      //////////////////////////
      //- rjf: get next run-related event
      //
      log_infof("get_next_event:\n{\n");
      D_ServerID server_id = D_ServerID_LocalHost;
      DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, run_spoof, &server_id);
      log_infof("}\n\n");
      
      //////////////////////////
      //- rjf: determine event handling
      //
      B32 launch_done_first_module = 0;
      B32 hard_stop = 0;
      D_EventCause hard_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
      B32 use_stepping_logic = 0;
      DMN_TrapChunkList new_traps = {0};
      switch(event->kind)
      {
        default:{}break;
        case DMN_EventKind_Error:
        case DMN_EventKind_Halt:
        case DMN_EventKind_SingleStep:
        case DMN_EventKind_Trap:
        {
          hard_stop = 1;
          log_infof("step_rule: unexpected -> hard_stop\n");
        }break;
        case DMN_EventKind_Exception:
        case DMN_EventKind_Breakpoint:
        {
          use_stepping_logic = 1;
          log_infof("step_rule: exception/breakpoint -> stepping_logic\n");
        }break;
        case DMN_EventKind_CreateProcess:
        {
          D_EvalScope *eval_scope = d_ctrl_thread__eval_scope_begin(scratch.arena, &msg->user_bps, &d_entity_nil);
          {
            d_ctrl_thread__append_resolved_process_user_bp_traps(scratch.arena, eval_scope, d_handle_from_dmn(server_id, event->process), &msg->user_bps, &new_traps);
          }
          d_ctrl_thread__eval_scope_end(eval_scope);
        }break;
        case DMN_EventKind_LoadModule:
        {
          D_Entity *thread = d_entity_from_handle(d_handle_from_dmn(server_id, event->thread));
          D_EvalScope *eval_scope = d_ctrl_thread__eval_scope_begin(scratch.arena, &msg->user_bps, thread);
          {
            d_ctrl_thread__append_resolved_module_user_bp_traps(scratch.arena, eval_scope, d_handle_from_dmn(server_id, event->process), d_handle_from_dmn(server_id, event->module), &msg->user_bps, &new_traps);
          }
          d_ctrl_thread__eval_scope_end(eval_scope);
        }break;
        case DMN_EventKind_SetBreakpoint:
        {
          D_Entity *bp = &d_entity_nil;
          {
            D_Entity *process = d_entity_from_handle(d_handle_from_dmn(server_id, event->process));
            for(D_Entity *child = process->first; child != &d_entity_nil; child = child->next)
            {
              if(child->kind == D_EntityKind_Breakpoint &&
                 child->vaddr_range.min == event->address &&
                 child->vaddr_range.max == event->address + event->size &&
                 child->bp_flags == d_breakpoint_flags_from_dmn_trap_flags(event->flags))
              {
                bp = child;
                break;
              }
            }
          }
          if(bp != &d_entity_nil)
          {
            d_ctrl_thread__append_program_defined_bp_traps(scratch.arena, bp, &new_traps);
          }
        }break;
      }
      
      //////////////////////////
      //- rjf: on launches, detect entry points, place traps
      //
      if(msg->run_flags & D_RunFlag_StopOnEntryPoint && !launch_done_first_module && event->kind == DMN_EventKind_HandshakeComplete)
      {
        launch_done_first_module = 1;
        Access *access = access_open();
        
        //- rjf: unpack process/module info
        D_Entity *process = d_entity_from_handle(d_handle_from_dmn(server_id, event->process));
        D_Entity *module = d_entity_child_from_kind(process, D_EntityKind_Module);
        U64 module_base_vaddr = module->vaddr_range.min;
        DI_Key dbgi_key = d_dbgi_key_from_module(module);
        RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, max_U64);
        RDI_NameMap *unparsed_map = rdi_element_from_name_idx(rdi, NameMaps, RDI_NameMapKind_Procedures);
        RDI_ParsedNameMap map = {0};
        rdi_parsed_from_name_map(rdi, unparsed_map, &map);
        
        //- rjf: add traps for user-specified entry points on this message, if specified
        B32 entries_found = 0;
        if(!entries_found)
        {
          for(String8Node *n = msg->entry_points.first; n != 0; n = n->next)
          {
            U32 procedure_id = 0;
            {
              String8 name = n->string;
              RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
              U32 id_count = 0;
              U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
              if(id_count > 0)
              {
                procedure_id = ids[0];
              }
            }
            RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, procedure_id);
            U64 voff = rdi_first_voff_from_procedure(rdi, procedure);
            if(voff != 0)
            {
              entries_found = 1;
              DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
              dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
            }
          }
        }
        
        //- rjf: add traps for module-baked entry points, if specified
        if(!entries_found)
        {
          Access *access = access_open();
          D_ModuleInfo *module_info = d_info_from_module(access, module->handle);
          String8 raddbg_data = module_info->raddbg_data;
          U8 split_char = 0;
          String8List raddbg_data_text_parts = str8_split(scratch.arena, raddbg_data, &split_char, 1, 0);
          for(String8Node *text_n = raddbg_data_text_parts.first; text_n != 0; text_n = text_n->next)
          {
            String8 text = text_n->string;
            MD_Node *root = md_tree_from_string(scratch.arena, text);
            if(str8_match(root->first->string, str8_lit("entry_point"), 0))
            {
              String8 name = root->first->first->string;
              U32 procedure_id = 0;
              {
                RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
                U32 id_count = 0;
                U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
                if(id_count > 0)
                {
                  procedure_id = ids[0];
                }
              }
              RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, procedure_id);
              U64 voff = rdi_first_voff_from_procedure(rdi, procedure);
              if(voff != 0)
              {
                entries_found = 1;
                DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
                dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
              }
            }
          }
          access_close(access);
        }
        
        //- rjf: add traps for PID-correllated entry points
        if(!entries_found)
        {
          for(D_Entity *e = entity_ctx->root->first; e != &d_entity_nil; e = e->next)
          {
            if(e->os_id == process->os_id)
            {
              U32 procedure_id = 0;
              {
                String8 name = e->string;
                RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
                U32 id_count = 0;
                U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
                if(id_count > 0)
                {
                  procedure_id = ids[0];
                }
              }
              RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, procedure_id);
              U64 voff = rdi_first_voff_from_procedure(rdi, procedure);
              if(voff != 0)
              {
                entries_found = 1;
                DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
                dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
              }
            }
          }
        }
        
        //- rjf: add traps for all custom user entry points
        if(!entries_found)
        {
          for(String8Node *n = d_ctrl_state->user_entry_points.first; n != 0; n = n->next)
          {
            U32 procedure_id = 0;
            {
              String8 name = n->string;
              RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
              U32 id_count = 0;
              U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
              if(id_count > 0)
              {
                procedure_id = ids[0];
              }
            }
            RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, procedure_id);
            U64 voff = rdi_first_voff_from_procedure(rdi, procedure);
            if(voff != 0)
            {
              DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
              dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
              break;
            }
          }
        }
        
        //- rjf: add traps for all high-level entry points
        if(!entries_found)
        {
          String8 hi_entry_points[] =
          {
            str8_lit("WinMain"),
            str8_lit("wWinMain"),
            str8_lit("main"),
            str8_lit("wmain"),
          };
          for(U64 idx = 0; idx < ArrayCount(hi_entry_points); idx += 1)
          {
            U32 procedure_id = 0;
            {
              String8 name = hi_entry_points[idx];
              RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
              U32 id_count = 0;
              U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
              if(id_count > 0)
              {
                procedure_id = ids[0];
              }
            }
            RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, procedure_id);
            U64 voff = rdi_first_voff_from_procedure(rdi, procedure);
            if(voff != 0)
            {
              entries_found = 1;
              DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
              dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
            }
          }
        }
        
        //- rjf: add trap for PE header entry
        if(!entries_found)
        {
          U64 voff = d_entry_point_voff_from_module(module->handle);
          if(voff != 0)
          {
            DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
            dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
          }
        }
        
        //- rjf: add traps for all low-level entry points
        if(!entries_found)
        {
          String8 lo_entry_points[] =
          {
            str8_lit("WinMainCRTStartup"),
            str8_lit("wWinMainCRTStartup"),
            str8_lit("mainCRTStartup"),
            str8_lit("wmainCRTStartup"),
          };
          for(U64 idx = 0; idx < ArrayCount(lo_entry_points); idx += 1)
          {
            U32 procedure_id = 0;
            {
              String8 name = lo_entry_points[idx];
              RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, name.str, name.size);
              U32 id_count = 0;
              U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
              if(id_count > 0)
              {
                procedure_id = ids[0];
              }
            }
            RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, procedure_id);
            U64 voff = rdi_first_voff_from_procedure(rdi, procedure);
            if(voff != 0)
            {
              entries_found = 1;
              DMN_Trap trap = {d_dmn_from_handle(process->handle), module_base_vaddr + voff};
              dmn_trap_chunk_list_push(scratch.arena, &entry_traps, 256, &trap);
            }
          }
        }
        
        //- rjf: no entry point found -> done
        if(entry_traps.trap_count == 0)
        {
          hard_stop = 1;
        }
        
        //- rjf: found entry points -> add to joined traps
        dmn_trap_chunk_list_concat_shallow_copy(scratch.arena, &new_traps, &entry_traps);
        
        access_close(access);
      }
      
      //////////////////////////
      //- rjf: if we got new traps, contribute them to the event-generating-server's run controls
      //
      if(new_traps.trap_count != 0)
      {
        // rjf: log
        log_infof("step_rule: new traps -> resolve traps\n");
        log_infof("new_traps:\n{\n");
        for(DMN_TrapChunkNode *n = new_traps.first; n != 0; n = n->next)
        {
          for(U64 idx = 0; idx < n->count; idx += 1)
          {
            DMN_Trap *trap = &n->v[idx];
            log_infof("{process:[0x%I64x], vaddr:0x%I64x}\n", trap->process.u64[0], trap->vaddr);
          }
        }
        log_infof("}\n\n");
        
        // rjf: contribute to server
        D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id(run_ctrls, server_id);
        dmn_trap_chunk_list_concat_shallow_copy(scratch.arena, &server_ctrls->traps, &new_traps);
      }
      
      //////////////////////////
      //- rjf: unpack info about thread attached to event
      //
      D_Entity *thread = d_entity_from_handle(d_handle_from_dmn(server_id, event->thread));
      D_Entity *process = d_entity_from_handle(d_handle_from_dmn(server_id, event->process));
      Arch arch = thread->arch;
      U64 thread_rip_vaddr = d_ip_from_thread(thread->handle);
      D_Entity *module = d_module_from_process_vaddr(process, thread_rip_vaddr);
      
      //////////////////////////
      //- rjf: extract module-dependent info
      //
      U64 thread_rip_voff = thread_rip_vaddr - module->vaddr_range.min;
      
      //////////////////////////
      //- rjf: stepping logic
      //
      //{
      
      //////////////////////////
      //- rjf: handle if hitting a spoof
      //
      B32 exception_stop = 0;
      B32 hit_spoof = 0;
      if(!hard_stop && use_stepping_logic && event->kind == DMN_EventKind_Exception)
      {
        if(spoof_mode &&
           dmn_handle_match(target_process_dmn, event->process) &&
           dmn_handle_match(target_thread_dmn, event->thread) &&
           spoof.new_ip_value == event->address)
        {
          hit_spoof = 1;
          log_infof("hit_spoof\n");
        }
        else
        {
          exception_stop = 1;
          use_stepping_logic = 0;
        }
      }
      
      //- rjf: handle spoof hit
      if(hit_spoof)
      {
        log_infof("exit_spoof_mode\n");
        
        // rjf: clear spoof mode
        spoof_mode = 0;
        MemoryZeroStruct(&spoof);
        
        // rjf: skip remainder of handling
        use_stepping_logic = 0;
      }
      
      //- rjf: for breakpoint events, gather bp info
      B32 hit_entry = 0;
      B32 hit_user_bp = 0;
      B32 hit_trap_net_bp = 0;
      B32 hit_conditional_bp_but_filtered = 0;
      D_TrapFlags hit_trap_flags = 0;
      if(!hard_stop && use_stepping_logic && event->kind == DMN_EventKind_Breakpoint)
        ProfScope("for breakpoint events, gather bp info")
      {
        Temp temp = temp_begin(scratch.arena);
        String8List conditions = {0};
        B32 filter_unselected_threads = 0;
        
        // rjf: entry breakpoints
        for(DMN_TrapChunkNode *n = entry_traps.first; n != 0; n = n->next)
        {
          DMN_Trap *trap = n->v;
          DMN_Trap *opl = n->v + n->count;
          for(;trap < opl; trap += 1)
          {
            if(dmn_handle_match(trap->process, event->process) && trap->vaddr == event->instruction_pointer)
            {
              hit_entry = 1;
            }
          }
        }
        
        // rjf: user breakpoints
        {
          D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id(run_ctrls, server_id);
          if(server_ctrls != 0)
          {
            if(event->user_data != 0)
            {
              hit_user_bp = 1;
            }
            for(DMN_TrapChunkNode *n = server_ctrls->traps.first; n != 0; n = n->next)
            {
              DMN_Trap *trap = n->v;
              DMN_Trap *opl = n->v + n->count;
              for(;trap < opl; trap += 1)
              {
                if(dmn_handle_match(trap->process, event->process) &&
                   trap->vaddr == event->instruction_pointer &&
                   (!dmn_handle_match(event->thread, d_dmn_from_handle(target_thread)) || !target_thread_is_on_user_bp_and_trap_net_trap))
                {
                  D_Breakpoint *user_bp = (D_Breakpoint *)trap->id;
                  hit_user_bp = (hit_user_bp || (user_bp != 0));
                  if(user_bp != 0 && !(trap->id & bit64) && user_bp->condition.size != 0)
                  {
                    str8_list_push(temp.arena, &conditions, user_bp->condition);
                  }
                  if(user_bp != 0 && !(trap->id & bit64) && user_bp->flags & D_BreakpointFlag_BreakSelectedThreadOnly)
                  {
                    filter_unselected_threads = 1;
                  }
                }
              }
            }
          }
        }
        
        // rjf: programmatic user breakpoints (we do not have state for it,
        // but the target program(s) did something breakpoint-like, and we
        // want to treat it as if we did)
        if(event->address != 0)
        {
          hit_user_bp = 1;
        }
        
        // rjf: if this breakpoint filters unselected threads, check that the current thread matches
        // the selected, *or* that we have no selected thread at all.
        if(!hit_conditional_bp_but_filtered && filter_unselected_threads)
        {
          B32 thread_is_selected = (d_handle_match(thread->handle, msg->entity) || d_handle_match(msg->entity, d_handle_zero()));
          if(!thread_is_selected)
          {
            hit_user_bp = 0;
            hit_conditional_bp_but_filtered = 1;
            log_infof("thread_filtered_breakpoint_hit: 'not selected thread, and so filtered'\n");
          }
        }
        
        // rjf: evaluate hit stop conditions
        if(conditions.node_count != 0) ProfScope("evaluate hit stop conditions")
        {
          D_EvalScope *eval_scope = d_ctrl_thread__eval_scope_begin(temp.arena, &msg->user_bps, thread);
          for(String8Node *condition_n = conditions.first; condition_n != 0; condition_n = condition_n->next)
          {
            // rjf: evaluate
            E_Eval eval = zero_struct;
            ProfScope("evaluate expression")
            {
              eval = e_eval_from_string(condition_n->string);
            }
            
            // rjf: interpret evaluation
            if(eval.code == E_InterpretationCode_Good && eval.value.u64 == 0)
            {
              hit_user_bp = 0;
              hit_conditional_bp_but_filtered = 1;
              log_infof("conditional_breakpoint_hit: 'condition eval'd to 0, and so filtered'\n");
            }
            else
            {
              hit_user_bp = 1;
              hit_conditional_bp_but_filtered = 0;
              log_infof("conditional_breakpoint_hit: 'conditional eval'd to nonzero, hit'\n");
              break;
            }
          }
          d_ctrl_thread__eval_scope_end(eval_scope);
        }
        
        // rjf: gather trap net hits
        ProfScope("gather trap net hits")
        {
          if(!hit_user_bp && dmn_handle_match(event->process, d_dmn_from_handle(target_process)))
          {
            for(D_TrapNode *node = msg->traps.first;
                node != 0;
                node = node->next)
            {
              if(node->v.vaddr == event->instruction_pointer)
              {
                hit_trap_net_bp = 1;
                hit_trap_flags |= node->v.flags;
              }
            }
          }
        }
        
        log_infof("user_breakpoint_hit: %i\n", hit_user_bp);
        log_infof("entry_point_hit: %i\n", hit_entry);
        temp_end(temp);
      }
      
      //- rjf: hit conditional user bp but filtered -> single step
      B32 cond_bp_single_step_stop = 0;
      D_EventCause cond_bp_single_step_stop_cause = D_EventCause_Null;
      if(hit_conditional_bp_but_filtered) LogInfoNamedBlockF("conditional_bp_hit_single_step")
      {
        D_Handle thread = d_handle_from_dmn(server_id, event->thread);
        U64 thread_pre_rip = d_ip_from_thread(thread);
        U64 thread_post_rip = thread_pre_rip;
        D_RunCtrls *single_step_run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
        single_step_run_ctrls->run_entities_are_unfrozen = 1;
        D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, single_step_run_ctrls, server_id);
        server_ctrls->run_entities.handles = &event->thread;
        server_ctrls->run_entities.count = 1;
        for(B32 single_step_done = 0; !single_step_done;)
        {
          if(thread_post_rip == thread_pre_rip)
          {
            single_step_run_ctrls->single_step_thread = thread;
          }
          event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, single_step_run_ctrls, 0, 0);
          thread_post_rip = d_ip_from_thread(thread);
          switch(event->kind)
          {
            default:{}break;
            case DMN_EventKind_Error:
            case DMN_EventKind_Exception:
            case DMN_EventKind_Halt:
            case DMN_EventKind_Trap:
            {
              cond_bp_single_step_stop = 1;
              single_step_done = 1;
              use_stepping_logic = 0;
              cond_bp_single_step_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
            }break;
            case DMN_EventKind_SingleStep:
            {
              single_step_done = d_handle_match(d_handle_from_dmn(server_id, event->thread), thread);
              cond_bp_single_step_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
            }break;
          }
        }
      }
      
      //- rjf: hit entry points on *any thread* cause a stop, if this msg says as such
      B32 entry_stop = 0;
      if(msg->run_flags & D_RunFlag_StopOnEntryPoint && hit_entry)
      {
        entry_stop = 1;
        use_stepping_logic = 0;
      }
      
      //- rjf: user breakpoints on *any thread* cause a stop
      B32 user_bp_stop = 0;
      if(!hard_stop && use_stepping_logic && hit_user_bp)
      {
        user_bp_stop = 1;
        use_stepping_logic = 0;
      }
      
      //- rjf: trap net on off-target threads are ignored
      B32 step_past_trap_net = 0;
      if(!hard_stop && use_stepping_logic && hit_trap_net_bp)
      {
        if(!dmn_handle_match(event->thread, d_dmn_from_handle(target_thread)))
        {
          step_past_trap_net = 1;
          use_stepping_logic = 0;
        }
      }
      
      //- rjf: trap net logic: stack pointer check on target thread
      B32 stack_pointer_check_passes = 0;
      if(!hard_stop && use_stepping_logic && hit_trap_net_bp && dmn_handle_match(event->thread, d_dmn_from_handle(target_thread)))
      {
        U64 sp = d_sp_from_thread(target_thread);
        stack_pointer_check_passes = ((hit_trap_flags & D_TrapFlag_IgnoreStackPointerCheck) || (sp == sp_check_value));
      }
      
      //- rjf: trap net on on-target threads trigger trap net logic, *if* the stack pointer check passes.
      // if it doesn't -> step over trap net & continue
      B32 use_trap_net_logic = 0;
      if(!hard_stop && use_stepping_logic && hit_trap_net_bp && dmn_handle_match(event->thread, d_dmn_from_handle(target_thread)))
      {
        if(stack_pointer_check_passes)
        {
          use_trap_net_logic = 1;
        }
        else
        {
          step_past_trap_net = 1;
          use_stepping_logic = 0;
        }
      }
      
      //- rjf: trap net logic: save stack pointer *before* step-over
      if(!hard_stop && use_trap_net_logic)
      {
        if(hit_trap_flags & D_TrapFlag_SaveStackPointerBefore)
        {
          sp_check_value = d_sp_from_thread(target_thread);
          log_infof("sp_check_value = 0x%I64x\n", sp_check_value);
        }
      }
      
      //- rjf: trap net logic: single step after hit
      B32 single_step_stop = 0;
      D_EventCause single_step_stop_cause = D_EventCause_Null;
      if(!hard_stop && use_trap_net_logic)
      {
        if(hit_trap_flags & D_TrapFlag_SingleStepAfterHit) LogInfoNamedBlockF("trap_net__single_step_after_hit")
        {
          U64 thread_pre_rip = d_ip_from_thread(target_thread);
          U64 thread_post_rip = thread_pre_rip;
          D_RunCtrls *single_step_run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
          single_step_run_ctrls->run_entities_are_unfrozen = 1;
          D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, single_step_run_ctrls, server_id);
          server_ctrls->run_entities.handles = &event->thread;
          server_ctrls->run_entities.count = 1;
          for(B32 single_step_done = 0; !single_step_done;)
          {
            if(thread_post_rip == thread_pre_rip)
            {
              single_step_run_ctrls->single_step_thread = target_thread;
            }
            event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, single_step_run_ctrls, 0, 0);
            thread_post_rip = d_ip_from_thread(target_thread);
            switch(event->kind)
            {
              default:{}break;
              case DMN_EventKind_Error:
              case DMN_EventKind_Exception:
              case DMN_EventKind_Halt:
              case DMN_EventKind_Trap:
              {
                single_step_stop = 1;
                single_step_done = 1;
                use_stepping_logic = 0;
                use_trap_net_logic = 0;
                single_step_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
              }break;
              case DMN_EventKind_SingleStep:
              {
                single_step_done = dmn_handle_match(event->thread, target_thread_dmn);
                single_step_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
              }break;
            }
          }
        }
      }
      
      //- rjf: trap net logic: save stack pointer *after* step-over
      if(!hard_stop && use_trap_net_logic)
      {
        if(hit_trap_flags & D_TrapFlag_SaveStackPointerAfter)
        {
          sp_check_value = d_sp_from_thread(target_thread);
          log_infof("sp_check_value = 0x%I64x\n", sp_check_value);
        }
      }
      
      //- rjf: trap net logic: begin spoof mode
      B32 begin_spoof_mode = 0;
      if(!hard_stop && use_trap_net_logic)
      {
        if(hit_trap_flags & D_TrapFlag_BeginSpoofMode) LogInfoNamedBlockF("trap_net__begin_spoof_mode")
        {
          // rjf: setup spoof mode
          begin_spoof_mode = 1;
          U64 spoof_sp = d_sp_from_thread(target_thread);
          spoof_mode = 1;
          spoof.process = target_process;
          spoof.thread  = target_thread;
          spoof.vaddr   = spoof_sp;
          spoof.new_ip_value = spoof_ip_vaddr;
        }
      }
      
      //- rjf: trap net logic: end stepping
      B32 trap_net_stop = 0;
      if(!hard_stop && use_trap_net_logic)
      {
        if(hit_trap_flags & D_TrapFlag_EndStepping) LogInfoNamedBlockF("trap_net__end_step")
        {
          trap_net_stop = 1;
          use_trap_net_logic = 0;
        }
      }
      
      //}
      //
      //- rjf: stepping logic
      ////////////////////////////////
      
      //- rjf: handle step past trap net
      B32 step_past_trap_net_stop = 0;
      D_EventCause step_past_trap_net_stop_cause = D_EventCause_Null;
      if(step_past_trap_net) LogInfoNamedBlockF("trap_net__single_step_past_trap_net")
      {
        D_Handle thread = d_handle_from_dmn(server_id, event->thread);
        U64 thread_pre_rip = d_ip_from_thread(thread);
        U64 thread_post_rip = thread_pre_rip;
        D_RunCtrls *single_step_run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
        single_step_run_ctrls->run_entities_are_unfrozen = 1;
        D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, single_step_run_ctrls, server_id);
        server_ctrls->run_entities.handles = &event->thread;
        server_ctrls->run_entities.count = 1;
        for(B32 single_step_done = 0; !single_step_done;)
        {
          if(thread_post_rip == thread_pre_rip)
          {
            single_step_run_ctrls->single_step_thread = thread;
          }
          DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, single_step_run_ctrls, 0, 0);
          thread_post_rip = d_ip_from_thread(thread);
          switch(event->kind)
          {
            default:{}break;
            case DMN_EventKind_Error:
            case DMN_EventKind_Exception:
            case DMN_EventKind_Halt:
            case DMN_EventKind_Trap:
            {
              step_past_trap_net_stop = 1;
              single_step_done = 1;
              step_past_trap_net_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
            }break;
            case DMN_EventKind_SingleStep:
            {
              single_step_done = d_handle_match(d_handle_from_dmn(server_id, event->thread), thread);
              step_past_trap_net_stop_cause = d_event_cause_from_dmn_event_kind(event->kind);
            }break;
          }
        }
      }
      
      //- rjf: loop exit condition
      D_EventCause stage_stop_cause = D_EventCause_Null;
      if(hard_stop)
      {
        stage_stop_cause = hard_stop_cause;
      }
      else if(cond_bp_single_step_stop)
      {
        stage_stop_cause = cond_bp_single_step_stop_cause;
      }
      else if(single_step_stop)
      {
        stage_stop_cause = single_step_stop_cause;
      }
      else if(step_past_trap_net_stop)
      {
        stage_stop_cause = step_past_trap_net_stop_cause;
      }
      else if(exception_stop)
      {
        stage_stop_cause = D_EventCause_InterruptedByException;
      }
      else if(user_bp_stop)
      {
        stage_stop_cause = D_EventCause_UserBreakpoint;
      }
      else if(entry_stop)
      {
        stage_stop_cause = D_EventCause_EntryPoint;
      }
      else if(trap_net_stop)
      {
        stage_stop_cause = D_EventCause_Finished;
      }
      log_infof("stop_cause: %i\n", stage_stop_cause);
      if(stage_stop_cause != D_EventCause_Null)
      {
        stop_event = event;
        stop_event_server_id = server_id;
        stop_cause = stage_stop_cause;
        break;
      }
    }
  }
  
  //////////////////////////////
  //- rjf: record stop
  //
  if(stop_event != 0)
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind = D_EventKind_Stopped;
    event->cause = stop_cause;
    event->entity = d_handle_from_dmn(stop_event_server_id, stop_event->thread);
    event->parent = d_handle_from_dmn(stop_event_server_id, stop_event->process);
    event->exception_code = stop_event->code;
    event->exception_kind = d_exception_kind_from_dmn(stop_event->exception_kind);
    event->vaddr_rng = r1u64(stop_event->address, stop_event->address);
    event->rip_vaddr = stop_event->instruction_pointer;
    if(stop_cause == D_EventCause_UserBreakpoint && stop_event->user_data != 0)
    {
      if(!(stop_event->user_data & bit64))
      {
        D_Breakpoint *user_bp = (D_Breakpoint *)stop_event->user_data;
        event->u64_code = user_bp->id;
      }
    }
    d_c2u_push_events(&evts);
  }
  
  log_infof("}\n\n");
  scratch_end(scratch);
  ProfEnd();
}

internal void
d_ctrl_thread__single_step(DMN_CtrlCtx *ctrl_ctx, D_Msg *msg)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  
  //- rjf: record start
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind = D_EventKind_Started;
    d_c2u_push_events(&evts);
  }
  
  //- rjf: single step
  D_Handle thread = msg->entity;
  B32 thread_is_valid = !d_handle_match(thread, d_handle_zero());
  DMN_Event *stop_event = 0;
  D_ServerID stop_event_server_id = D_ServerID_LocalHost;
  D_EventCause stop_cause = D_EventCause_Null;
  if(thread_is_valid)
  {
    DMN_Handle thread_dmn = d_dmn_from_handle(thread);
    D_RunCtrls *run_ctrls = d_ctrl_thread__run_ctrls(scratch.arena);
    run_ctrls->run_entities_are_unfrozen = 1;
    D_ServerRunCtrls *server_ctrls = d_ctrl_thread__server_run_ctrls_from_id_or_push(scratch.arena, run_ctrls, thread.server_id);
    server_ctrls->run_entities.handles = &thread_dmn;
    server_ctrls->run_entities.count = 1;
    U64 thread_pre_rip = d_ip_from_thread(thread);
    U64 thread_post_rip = thread_pre_rip;
    for(B32 done = 0; !done;)
    {
      if(thread_post_rip == thread_pre_rip)
      {
        run_ctrls->single_step_thread = thread;
      }
      D_ServerID server_id = 0;
      DMN_Event *event = d_ctrl_thread__next_dmn_event(scratch.arena, ctrl_ctx, msg, run_ctrls, 0, &server_id);
      thread_post_rip = d_ip_from_thread(thread);
      switch(event->kind)
      {
        default:{}break;
        case DMN_EventKind_Error:      {stop_cause = D_EventCause_Error;}goto end_single_step;
        case DMN_EventKind_Exception:  {stop_cause = D_EventCause_InterruptedByException;}goto end_single_step;
        case DMN_EventKind_Halt:       {stop_cause = D_EventCause_InterruptedByHalt;}goto end_single_step;
        case DMN_EventKind_Trap:       {stop_cause = D_EventCause_InterruptedByTrap;}goto end_single_step;
        case DMN_EventKind_Breakpoint: {stop_cause = D_EventCause_UserBreakpoint;}goto end_single_step;
        case DMN_EventKind_SingleStep: {stop_cause = D_EventCause_Finished;}goto end_single_step;
        end_single_step:
        {
          stop_event = event;
          stop_event_server_id = server_id;
          done = 1;
        }break;
      }
    }
  }
  
  //- rjf: record stop
  {
    D_EventList evts = {0};
    D_Event *event = d_event_list_push(scratch.arena, &evts);
    event->kind = D_EventKind_Stopped;
    event->cause = stop_cause;
    if(stop_event != 0)
    {
      event->entity = d_handle_from_dmn(stop_event_server_id, stop_event->thread);
      event->parent = d_handle_from_dmn(stop_event_server_id, stop_event->process);
      event->exception_code = stop_event->code;
      event->exception_kind = d_exception_kind_from_dmn(stop_event->exception_kind);
      event->vaddr_rng = r1u64(stop_event->address, stop_event->address);
      event->rip_vaddr = stop_event->instruction_pointer;
    }
    d_c2u_push_events(&evts);
  }
  
  scratch_end(scratch);
  ProfEnd();
}

////////////////////////////////
//~ rjf: Process Memory Artifact Cache Hooks / Lookups

//- rjf: synchronous process memory reading helpers

internal U64
d_process_read(D_Handle process, Rng1U64 range, void *dst)
{
  U64 result = 0;
  switch((D_ControllerKindEnum)process.controller_kind)
  {
    //- rjf: demon process reads
    case D_ControllerKind_Demon:
    {
      //- rjf: local server reads
      if(process.server_id == D_ServerID_LocalHost)
      {
        result = dmn_process_read(d_dmn_from_handle(process), range, dst);
      }
      
      //- rjf: remote server reads
      else if(process.server_id != 0)
      {
        Temp scratch = scratch_begin(0, 0);
        SOCK_Endpoint endpoint = d_endpoint_from_server_id(process.server_id);
        DS_Msg msg = {DS_MsgKind_MemoryRead, .entity = d_dmn_from_handle(process), .vaddr_range = range};
        DS_Response response = d_server_msg(scratch.arena, endpoint, &msg);
        U64 bytes_read_desired = dim_1u64(range);
        U64 bytes_read = Min(response.data.size, bytes_read_desired);
        MemoryCopy(dst, response.data.str, bytes_read);
        result = bytes_read;
        scratch_end(scratch);
      }
    }break;
    
    //- rjf: dump process reads
    case D_ControllerKind_Dump:
    {
      D_DumpCache *cache = &d_ctrl_state->dump_cache;
      U64 hash = d_hash_from_handle(process);
      U64 slot_idx = hash%cache->slots_count;
      Stripe *stripe = stripe_from_slot_idx(&cache->stripes, slot_idx);
      RWMutexScope(stripe->rw_mutex, 0)
      {
        // rjf: handle -> node
        D_DumpNode *node = 0;
        for(D_DumpNode *n = cache->slots[slot_idx].first; n != 0; n = n->next)
        {
          if(d_handle_match(n->process, process))
          {
            node = n;
            break;
          }
        }
        
        // rjf: find all overlapping memory ranges, & fill respective portion of output
        if(node != 0)
        {
          B32 range_found = 0;
          for EachIndex(idx, node->memory_ranges_count)
          {
            D_DumpMemoryRange *r = &node->memory_ranges[idx];
            Rng1U64 foff_range = r->foff_range;
            Rng1U64 vaddr_range = r1u64(r->base_vaddr, r->base_vaddr + dim_1u64(foff_range));
            Rng1U64 legal_vaddr_range = intersect_1u64(vaddr_range, range);
            if(legal_vaddr_range.min < legal_vaddr_range.max)
            {
              range_found = 1;
              Rng1U64 legal_foff_range = r1u64(legal_vaddr_range.min - r->base_vaddr + foff_range.min, legal_vaddr_range.max - r->base_vaddr + foff_range.min);
              Rng1U64 dst_off_range = r1u64(legal_vaddr_range.min - range.min, legal_vaddr_range.max - range.min);
              MemoryCopy((U8 *)dst + dst_off_range.min, (U8 *)node->base + legal_foff_range.min, dim_1u64(dst_off_range));
            }
          }
          if(range_found)
          {
            result = dim_1u64(range);
          }
        }
      }
    }break;
  }
  return result;
}

internal B32
d_process_write(D_Handle process, Rng1U64 range, void *src)
{
  B32 result = 0;
  switch((D_ControllerKindEnum)process.controller_kind)
  {
    //- rjf: demon process writes
    case D_ControllerKind_Demon:
    {
      //- rjf: local server writes
      if(process.server_id == D_ServerID_LocalHost)
      {
        result = dmn_process_write(d_dmn_from_handle(process), range, src);
      }
      
      //- rjf: remote server writes
      else if(process.server_id != 0)
      {
        Temp scratch = scratch_begin(0, 0);
        SOCK_Endpoint endpoint = d_endpoint_from_server_id(process.server_id);
        DS_Msg msg = {DS_MsgKind_MemoryWrite, .entity = d_dmn_from_handle(process), .vaddr_range = range, .data = str8((U8 *)src, dim_1u64(range))};
        DS_Response response = d_server_msg(scratch.arena, endpoint, &msg);
        result = response.good;
        scratch_end(scratch);
      }
      
      //- rjf: success -> increment memory gen counter
      if(result)
      {
        ins_atomic_u64_inc_eval(&d_ctrl_state->mem_gen);
      }
    }break;
    
    //- rjf: dump process writes
    case D_ControllerKind_Dump:
    {
      // TODO(rjf)
    }break;
  }
  
  return result;
}

internal String8
d_data_from_process_vaddr_range(Arena *arena, D_Handle process, Rng1U64 vaddr_range, B32 zero_terminated)
{
  U64 desired_read_size = dim_1u64(vaddr_range);
  void *buffer = push_array(arena, U8, desired_read_size);
  U64 read_size = d_process_read(process, vaddr_range, buffer);
  U64 num_bytes_overallocated = (desired_read_size - read_size);
  arena_pop(arena, num_bytes_overallocated);
  String8 result = str8((U8 *)buffer, read_size);
  if(zero_terminated)
  {
    U64 pre_zero_termination_size = result.size;
    result = str8_cstring_capped((U8 *)result.str, (U8 *)result.str + result.size);
    U64 post_zero_termination_size = result.size;
    U64 num_bytes_overallocated_after_zero_termination = post_zero_termination_size - pre_zero_termination_size;
    arena_pop(arena, num_bytes_overallocated_after_zero_termination);
  }
  return result;
}

//- rjf: process memory artifact cache

internal AC_Artifact
d_memory_artifact_create(String8 key, B32 *cancel_signal, AC_Status *status_out, U64 *gen_out)
{
  AC_Artifact artifact = {0};
  {
    //- rjf: unpack key
    D_Handle process = {0};
    Rng1U64 vaddr_range = {0};
    B32 zero_terminated = 0;
    {
      U64 key_read_off = 0;
      key_read_off += str8_deserial_read_struct(key, key_read_off, &process);
      key_read_off += str8_deserial_read_struct(key, key_read_off, &vaddr_range);
      key_read_off += str8_deserial_read_struct(key, key_read_off, &zero_terminated);
    }
    
    //- rjf: clamp vaddr range
    Rng1U64 vaddr_range_clamped = vaddr_range;
    {
      vaddr_range_clamped.max = Max(vaddr_range_clamped.max, vaddr_range_clamped.min);
      U64 max_size_cap = Min(max_U64-vaddr_range_clamped.min, GB(1));
      vaddr_range_clamped.max = Min(vaddr_range_clamped.max, vaddr_range_clamped.min+max_size_cap);
    }
    
    //- rjf: do read
    U64 range_size = dim_1u64(vaddr_range_clamped);
    Arena *range_arena = 0;
    void *range_base = 0;
    U64 zero_terminated_size = 0;
    U64 pre_read_mem_gen = d_mem_gen();
    B32 pre_run_state = ins_atomic_u64_eval(&d_ctrl_state->ctrl_thread_run_state);
    if(range_size != 0)
    {
      // rjf: set up arena
      U64 page_size = get_system_info()->page_size; // TODO(rjf): @multimachine @page_size_from_process
      U64 arena_size = AlignPow2(range_size + ARENA_HEADER_SIZE, page_size);
      range_arena = arena_alloc(.reserve_size = range_size+ARENA_HEADER_SIZE, .commit_size = range_size+ARENA_HEADER_SIZE);
      
      // rjf: if we got an arena -> push buffer & read
      if(range_arena != 0)
      {
        // rjf: read as much as possible
        range_base = push_array_no_zero(range_arena, U8, range_size);
        U64 bytes_read = 0;
        U64 retry_count = 0;
        U64 retry_limit = range_size > page_size ? 64 : 0;
        for(Rng1U64 vaddr_range_clamped_retry = vaddr_range_clamped;
            retry_count <= retry_limit;
            retry_count += 1)
        {
          bytes_read = d_process_read(process, vaddr_range_clamped_retry, range_base);
          if(bytes_read == 0 && vaddr_range_clamped_retry.max > vaddr_range_clamped_retry.min)
          {
            U64 diff = (vaddr_range_clamped_retry.max-vaddr_range_clamped_retry.min)/2;
            vaddr_range_clamped_retry.max -= diff;
            vaddr_range_clamped_retry.max = AlignDownPow2(vaddr_range_clamped_retry.max, page_size);
            if(diff == 0)
            {
              break;
            }
          }
          else
          {
            break;
          }
        }
        
        // rjf: if we read nothing, release arena
        if(bytes_read == 0)
        {
          arena_release(range_arena);
          range_base = 0;
          range_arena = 0;
        }
        
        // rjf: if we only got a partial read, zero the rest
        else if(bytes_read < range_size)
        {
          MemoryZero((U8 *)range_base + bytes_read, range_size-bytes_read);
        }
        
        // rjf: determine final size; zero terminate if needed; pop any unneeded bytes if zero-terminating
        zero_terminated_size = bytes_read;
        if(zero_terminated && range_base != 0)
        {
          for(U64 idx = 0; idx < bytes_read; idx += 1)
          {
            if(((U8 *)range_base)[idx] == 0)
            {
              zero_terminated_size = idx;
              break;
            }
          }
          U64 bytes_overkill = (bytes_read - zero_terminated_size);
          arena_pop(range_arena, bytes_overkill);
        }
      }
    }
    U64 post_read_mem_gen = d_mem_gen();
    B32 post_run_state = ins_atomic_u64_eval(&d_ctrl_state->ctrl_thread_run_state);
    
    //- rjf: form content key
    C_Key content_key = {0};
    {
      content_key.id.u128[0] = u128_hash_from_str8(key);
    }
    
    //- rjf: determine if we have any history for this key
    B32 key_has_history = 0;
    {
      U128 last_hash = c_hash_from_key(content_key, 0);
      if(!u128_match(last_hash, u128_zero()))
      {
        key_has_history = 1;
      }
    }
    
    //- rjf: read successful, OR we have no history -> submit to hash store
    U128 hash = {0};
    if((zero_terminated_size > 0 || !key_has_history) && range_base != 0 && range_size != 0 && pre_read_mem_gen == post_read_mem_gen)
    {
      hash = c_submit_data(content_key, &range_arena, str8((U8 *)range_base, zero_terminated_size));
      gen_out[0] = pre_read_mem_gen;
    }
    
    //- rjf: wakeup on new submissions
    if(!u128_match(u128_zero(), hash))
    {
      if(d_ctrl_state->wakeup_hook != 0)
      {
        d_ctrl_state->wakeup_hook();
      }
    }
    
    //- rjf: always release leftover arenas
    if(range_arena != 0)
    {
      arena_release(range_arena);
    }
    
    //- rjf: retry on mem gen "tearing"
    if(pre_read_mem_gen != post_read_mem_gen)
    {
      status_out[0] = AC_Status_NeedRetry;
    }
    
    //- rjf: bundle content key as artifact
    StaticAssert(sizeof(content_key) == sizeof(artifact), artifact_key_size_check);
    MemoryCopyStruct(&artifact, &content_key);
  }
  return artifact;
}

internal void
d_memory_artifact_destroy(AC_Artifact artifact)
{
  C_Key key = {0};
  MemoryCopyStruct(&key, &artifact);
  c_close_key(key);
}

internal C_Key
d_key_from_process_vaddr_range(D_Handle process, Rng1U64 vaddr_range, B32 zero_terminated, B32 wait_for_fresh, U64 endt_us, B32 *out_is_stale)
{
  ProfBeginFunction();
#pragma pack(push, 1)
  struct
  {
    D_Handle process;
    Rng1U64 vaddr_range;
    B32 zero_terminated;
  } key_data = {process, vaddr_range, zero_terminated};
#pragma pack(pop)
  String8 key = str8_struct(&key_data);
  Access *access = access_open();
  AC_Artifact artifact = ac_artifact_from_key(access, key, d_memory_artifact_create, d_memory_artifact_destroy, endt_us,
                                              .flags = AC_Flag_HighPriority | (wait_for_fresh ? AC_Flag_WaitForFresh : 0),
                                              .gen = d_mem_gen(),
                                              .slots_count = 2048,
                                              .stale_out = out_is_stale,
                                              .evict_threshold_us = 10000000);
  C_Key content_key = {0};
  MemoryCopyStruct(&content_key, &artifact);
  access_close(access);
  ProfEnd();
  return content_key;
}

//- rjf: process memory reading helpers

internal D_ProcessMemorySlice
d_process_memory_slice_from_vaddr_range(Arena *arena, D_Handle process, Rng1U64 range, B32 wait_for_fresh, U64 endt_us)
{
  ProfBeginFunction();
  D_ProcessMemorySlice result = {0};
  if(range.max > range.min &&
     dim_1u64(range) <= MB(256) &&
     range.min <= 0x000FFFFFFFFFFFFFull &&
     range.max <= 0x000FFFFFFFFFFFFFull)
  {
    Temp scratch = scratch_begin(&arena, 1);
    Access *access = access_open();
    
    //- rjf: unpack address range, prepare per-touched-page info
    U64 page_size = KB(4);
    Rng1U64 page_range = r1u64(AlignDownPow2(range.min, page_size), AlignPow2(range.max, page_size));
    U64 page_count = dim_1u64(page_range)/page_size;
    U128 *page_hashes = push_array(scratch.arena, U128, page_count);
    U128 *page_last_hashes = push_array(scratch.arena, U128, page_count);
    
    //- rjf: gather hashes & last-hashes for each page
    ProfScope("gather hashes & last-hashes for each page")
    {
      for(U64 page_idx = 0; page_idx < page_count; page_idx += 1)
      {
        U64 page_base_vaddr = page_range.min + page_idx*page_size;
        B32 page_is_stale = 0;
        C_Key page_key = d_key_from_process_vaddr_range(process, r1u64(page_base_vaddr, page_base_vaddr+page_size), 0, wait_for_fresh, endt_us, &page_is_stale);
        U128 page_hash = c_hash_from_key(page_key, 0);
        U128 page_last_hash = c_hash_from_key(page_key, 1);
        result.stale = (result.stale || page_is_stale);
        page_hashes[page_idx] = page_hash;
        page_last_hashes[page_idx] = page_last_hash;
      }
    }
    
    //- rjf: setup output buffers
    void *read_out = push_array(arena, U8, dim_1u64(range));
    U64 *byte_bad_flags = push_array(arena, U64, (dim_1u64(range)+63)/64);
    U64 *byte_changed_flags = push_array(arena, U64, (dim_1u64(range)+63)/64);
    
    //- rjf: iterate pages, fill output
    ProfScope("iterate pages, fill output")
    {
      U64 write_off = 0;
      for(U64 page_idx = 0; page_idx < page_count; page_idx += 1)
      {
        // rjf: read data for this page
        String8 data = c_data_from_hash(access, page_hashes[page_idx]);
        Rng1U64 data_vaddr_range = r1u64(page_range.min + page_idx*page_size, page_range.min + page_idx*page_size+data.size);
        
        // rjf: skip/chop bytes which are irrelevant for the actual requested read
        String8 in_range_data = data;
        if(page_idx == page_count-1 && data_vaddr_range.max > range.max)
        {
          in_range_data = str8_chop(in_range_data, data_vaddr_range.max-range.max);
        }
        if(page_idx == 0 && range.min > data_vaddr_range.min)
        {
          in_range_data = str8_skip(in_range_data, range.min-data_vaddr_range.min);
        }
        
        // rjf: write this chunk
        MemoryCopy((U8*)read_out+write_off, in_range_data.str, in_range_data.size);
        
        // rjf; if this page's data doesn't fill the entire range, mark
        // missing bytes as bad
        if(data.size < page_size) ProfScope("mark missing bytes as bad")
        {
          Rng1U64 invalid_range = r1u64(data_vaddr_range.min+data.size, data_vaddr_range.min + page_size);
          Rng1U64 in_range_invalid_range = intersect_1u64(invalid_range, range);
          for(U64 invalid_vaddr = in_range_invalid_range.min;
              invalid_vaddr < in_range_invalid_range.max;
              invalid_vaddr += 1)
          {
            U64 idx_in_range = invalid_vaddr - range.min;
            byte_bad_flags[idx_in_range/64] |= (1ull<<(idx_in_range%64));
          }
        }
        
        // rjf: if this page's hash & last_hash don't match, diff each byte &
        // fill out changed flags
        if(!u128_match(page_hashes[page_idx], page_last_hashes[page_idx])) ProfScope("hashes don't match; diff each byte")
        {
          String8 last_data = c_data_from_hash(access, page_last_hashes[page_idx]);
          String8 in_range_last_data = last_data;
          if(page_idx == page_count-1 && data_vaddr_range.max > range.max)
          {
            in_range_last_data = str8_chop(in_range_last_data, data_vaddr_range.max-range.max);
          }
          if(page_idx == 0 && range.min > data_vaddr_range.min)
          {
            in_range_last_data = str8_skip(in_range_last_data, range.min-data_vaddr_range.min);
          }
          for(U64 idx = 0; idx < in_range_data.size; idx += 1)
          {
            U8 last_byte = idx < in_range_last_data.size ? in_range_last_data.str[idx] : 0;
            U8 now_byte  = idx < in_range_data.size ? in_range_data.str[idx] : 0;
            if(last_byte != now_byte)
            {
              U64 idx_in_read_out = write_off+idx;
              byte_changed_flags[idx_in_read_out/64] |= (1ull<<(idx_in_read_out%64));
            }
          }
        }
        
        // rjf: increment past this chunk
        U64 bytes_to_skip = page_size;
        if(page_idx == 0 && range.min > data_vaddr_range.min)
        {
          bytes_to_skip -= (range.min-data_vaddr_range.min);
        }
        write_off += bytes_to_skip;
      }
    }
    
    //- rjf: fill result
    result.data.str = (U8*)read_out;
    result.data.size = dim_1u64(range);
    result.byte_bad_flags = byte_bad_flags;
    result.byte_changed_flags = byte_changed_flags;
    if(byte_bad_flags != 0)
    {
      for(U64 idx = 0; idx < (dim_1u64(range)+63)/64; idx += 1)
      {
        result.any_byte_bad = result.any_byte_bad || !!result.byte_bad_flags[idx];
      }
    }
    if(byte_changed_flags != 0)
    {
      for(U64 idx = 0; idx < (dim_1u64(range)+63)/64; idx += 1)
      {
        result.any_byte_changed = result.any_byte_changed || !!result.byte_changed_flags[idx];
      }
    }
    
    access_close(access);
    scratch_end(scratch);
  }
  ProfEnd();
  return result;
}

internal B32
d_process_memory_read(D_Handle process, Rng1U64 range, B32 *is_stale_out, void *out, U64 endt_us)
{
  Temp scratch = scratch_begin(0, 0);
  U64 needed_size = dim_1u64(range);
  D_ProcessMemorySlice slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process, range, 0, endt_us);
  B32 good = (slice.data.size >= needed_size && !slice.any_byte_bad);
  if(good)
  {
    MemoryCopy(out, slice.data.str, needed_size);
  }
  if(slice.stale && is_stale_out)
  {
    *is_stale_out = 1;
  }
  scratch_end(scratch);
  return good;
}

////////////////////////////////
//~ rjf: TLS Address Artifact Cache Hooks / Lookups

internal AC_Artifact
d_tls_vaddr_artifact_create(String8 key, B32 *cancel_signal, AC_Status *status_out, U64 *gen_out)
{
  // rjf: unpack key
  D_Handle thread = {0};
  D_Handle module = {0};
  {
    U64 off = 0;
    off += str8_deserial_read_struct(key, off, &thread);
    off += str8_deserial_read_struct(key, off, &module);
  }
  
  // rjf: compute vaddr
  U64 pre_run_gen = d_run_gen();
  U64 tls_vaddr = 0;
  B32 success = d_thread_get_module_tls_vaddr(thread, module, &tls_vaddr);
  U64 post_run_gen = d_run_gen();
  
  // rjf: if not successful due to run -> retry
  if(!success && (pre_run_gen != post_run_gen || d_ctrl_state->ctrl_thread_run_state))
  {
    status_out[0] = AC_Status_NeedRetry;
  }
  else if(!success)
  {
    status_out[0] = AC_Status_Failed;
  }
  
  // rjf: package as artifact
  AC_Artifact artifact = {0};
  artifact.u64[0] = tls_vaddr;
  return artifact;
}

internal U64
d_cached_tls_vaddr_from_thread_module(D_Handle thread_handle, D_Handle module_handle, U64 endt_us, B32 *stale_out)
{
  U64 result = 0;
  Access *access = access_open();
  D_Handle key_data[] = {thread_handle, module_handle};
  String8 key = str8((U8 *)&key_data[0], sizeof(key_data));
  AC_Artifact artifact = ac_artifact_from_key(access, key, d_tls_vaddr_artifact_create, 0, endt_us, .stale_out = stale_out);
  result = artifact.u64[0];
  access_close(access);
  return result;
}

////////////////////////////////
//~ rjf: Call Stack Artifact Cache Hooks / Lookups

internal AC_Artifact
d_call_stack_artifact_create(String8 key, B32 *cancel_signal, AC_Status *status_out, U64 *gen_out)
{
  AC_Artifact artifact = {0};
  {
    Temp scratch = scratch_begin(0, 0);
    
    //- rjf: unpack key
    D_Handle thread_handle = {0};
    str8_deserial_read_struct(key, 0, &thread_handle);
    
    //- rjf: produce mini entity context for just this call stack build
    D_EntityCtx *entity_ctx = push_array(scratch.arena, D_EntityCtx, 1);
    MutexScopeR(d_ctrl_state->ctrl_thread_entity_ctx_rw_mutex)
    {
      D_EntityCtx *src_ctx = &d_ctrl_state->ctrl_thread_entity_store->ctx;
      d_select_entity_ctx(src_ctx);
      D_EntityCtx *dst_ctx = entity_ctx;
      {
        dst_ctx->root = &d_entity_nil;
        dst_ctx->hash_slots_count = 1024;
        dst_ctx->hash_slots = push_array(scratch.arena, D_EntityHashSlot, dst_ctx->hash_slots_count);
        MemoryCopyArray(dst_ctx->entity_kind_counts, src_ctx->entity_kind_counts);
        MemoryCopyArray(dst_ctx->entity_kind_alloc_gens, src_ctx->entity_kind_alloc_gens);
      }
      D_Entity *src_thread = d_entity_from_handle(thread_handle);
      D_Entity *src_process = d_process_from_entity(src_thread);
      {
        D_EntityRec rec = {0};
        D_Entity *dst_parent = &d_entity_nil;
        for(D_Entity *src_e = src_process; src_e != &d_entity_nil; src_e = rec.next)
        {
          rec = d_entity_rec_depth_first_pre(src_e, src_process);
          
          // rjf: determine if we need this entity
          B32 need_this_entity = (d_handle_match(thread_handle, src_e->handle) || src_e->kind == D_EntityKind_Module || src_e->kind == D_EntityKind_Process || src_e->kind == D_EntityKind_DebugInfoPath);
          
          // rjf: copy this entity
          D_Entity *dst_e = &d_entity_nil;
          if(need_this_entity)
          {
            dst_e = push_array(scratch.arena, D_Entity, 1);
            {
              dst_e->first = dst_e->last = dst_e->next = dst_e->prev = &d_entity_nil;
              dst_e->parent           = dst_parent;
              dst_e->kind             = src_e->kind;
              dst_e->arch             = src_e->arch;
              dst_e->is_frozen        = src_e->is_frozen;
              dst_e->is_soloed        = src_e->is_soloed;
              dst_e->rgba             = src_e->rgba;
              dst_e->handle           = src_e->handle;
              dst_e->os_id            = src_e->os_id;
              dst_e->vaddr_range      = src_e->vaddr_range;
              dst_e->stack_base       = src_e->stack_base;
              dst_e->timestamp        = src_e->timestamp;
              dst_e->bp_flags         = src_e->bp_flags;
              dst_e->string           = str8_copy(scratch.arena, src_e->string);
              dst_e->os               = src_e->os;
            }
            if(dst_parent == &d_entity_nil)
            {
              dst_ctx->root = dst_e;
            }
            else
            {
              DLLPushBack_NPZ(&d_entity_nil, dst_parent->first, dst_parent->last, dst_e, next, prev);
            }
          }
          
          // rjf: insert into hash map
          if(dst_e != &d_entity_nil)
          {
            U64 hash = d_hash_from_handle(dst_e->handle);
            U64 slot_idx = hash%dst_ctx->hash_slots_count;
            D_EntityHashSlot *slot = &dst_ctx->hash_slots[slot_idx];
            D_EntityHashNode *node = 0;
            for(D_EntityHashNode *n = slot->first; n != 0; n = n->next)
            {
              if(d_handle_match(n->entity->handle, dst_e->handle))
              {
                node = n;
                break;
              }
            }
            if(node == 0)
            {
              node = push_array(scratch.arena, D_EntityHashNode, 1);
              MemoryZeroStruct(node);
              DLLPushBack(slot->first, slot->last, node);
              node->entity = dst_e;
            }
          }
          
          // rjf: push/pop
          if(rec.push_count)
          {
            dst_parent = dst_e;
          }
          else for(S32 pop_idx = 0; pop_idx < rec.pop_count; pop_idx += 1)
          {
            dst_parent = dst_parent->parent;
          }
        }
      }
    }
    
    //- rjf: select entity context
    d_select_entity_ctx(entity_ctx);
    
    //- rjf: compute call stack
    D_Entity *thread = d_entity_from_handle(thread_handle);
    B32 good = 1;
    B32 retry = 0;
    Arena *arena = 0;
    D_CallStack *call_stack = 0;
    if(thread != &d_entity_nil)
    {
      good = 0;
      arena = arena_alloc();
      call_stack = push_array(arena, D_CallStack, 1);
      D_Entity *process = d_process_from_entity(thread);
      U64 pre_reg_gen = 0;
      U64 post_reg_gen = 0;
      U64 pre_mem_gen = 0;
      U64 post_mem_gen = 0;
      D_Unwind unwind = {0};
      {
        pre_reg_gen = d_reg_gen();
        pre_mem_gen = d_mem_gen();
        unwind = d_unwind_from_thread(arena, thread_handle, now_time_us()+100);
        if(unwind.flags & D_UnwindFlag_Stale)
        {
          retry = 1;
        }
        else if(unwind.flags & D_UnwindFlag_Error)
        {
          good = 0;
          retry = 0;
        }
        else
        {
          good = 1;
          call_stack[0] = d_call_stack_from_unwind(arena, process, &unwind);
        }
        post_reg_gen = d_reg_gen();
        post_mem_gen = d_mem_gen();
      }
      if(pre_reg_gen != post_reg_gen || pre_mem_gen != post_mem_gen)
      {
        good = 0;
        retry = 1;
      }
      if(!good)
      {
        arena_release(arena);
      }
    }
    
    //- rjf: broadcast update
    if(good && d_ctrl_state->wakeup_hook != 0)
    {
      d_ctrl_state->wakeup_hook();
    }
    
    //- rjf: bundle call stack as artifact
    if(good)
    {
      artifact.u64[0] = (U64)arena;
      artifact.u64[1] = (U64)call_stack;
    }
    
    //- rjf: mark status
    if(retry)
    {
      status_out[0] = AC_Status_NeedRetry;
    }
    else if(good)
    {
      status_out[0] = AC_Status_Good;
    }
    else
    {
      status_out[0] = AC_Status_Failed;
    }
    
    scratch_end(scratch);
  }
  return artifact;
}

internal void
d_call_stack_artifact_destroy(AC_Artifact artifact)
{
  Arena *arena = (Arena *)artifact.u64[0];
  if(arena != 0)
  {
    arena_release(arena);
  }
}

internal D_CallStack
d_call_stack_from_thread(Access *access, D_Handle thread_handle, B32 high_priority, U64 endt_us)
{
  D_CallStack result = {0};
  {
    AC_Artifact artifact = ac_artifact_from_key(access, str8_struct(&thread_handle), d_call_stack_artifact_create, d_call_stack_artifact_destroy, endt_us,
                                                .gen = d_mem_gen() + d_reg_gen(),
                                                .evict_threshold_us = 10000000,
                                                .flags = high_priority ? AC_Flag_HighPriority : 0);
    if(artifact.u64[1] != 0)
    {
      MemoryCopyStruct(&result, (D_CallStack *)artifact.u64[1]);
    }
  }
  return result;
}

////////////////////////////////
//~ rjf: Call Stack Tree Artifact Cache Hooks / Lookups

internal AC_Artifact
d_call_stack_tree_artifact_create(String8 key, B32 *cancel_signal, AC_Status *status_out, U64 *gen_out)
{
  Temp scratch = scratch_begin(0, 0);
  Access *access = access_open();
  
  //- rjf: gather list of all thread handles
  U64 threads_count = 0;
  D_Handle *threads = 0;
  D_Handle *threads_processes = 0;
  Arch *threads_arches = 0;
  MutexScopeR(d_ctrl_state->ctrl_thread_entity_ctx_rw_mutex)
  {
    D_EntityArray thread_entities = d_entity_array_from_kind(D_EntityKind_Thread);
    threads_count = thread_entities.count;
    threads = push_array(scratch.arena, D_Handle, threads_count);
    threads_processes = push_array(scratch.arena, D_Handle, threads_count);
    threads_arches = push_array(scratch.arena, Arch, threads_count);
    for EachIndex(idx, threads_count)
    {
      threads[idx] = thread_entities.v[idx]->handle;
      threads_processes[idx] = thread_entities.v[idx]->parent->handle;
      threads_arches[idx] = thread_entities.v[idx]->arch;
    }
  }
  
  //- rjf: gather all callstacks
  B32 stale = 0;
  U64 pre_mem_gen = d_mem_gen();
  U64 pre_reg_gen = d_reg_gen();
  D_CallStack *call_stacks = push_array(scratch.arena, D_CallStack, threads_count);
  {
    for EachIndex(idx, threads_count)
    {
      call_stacks[idx] = d_call_stack_from_thread(access, threads[idx], 0, 0);
      if(call_stacks[idx].concrete_frames_count == 0)
      {
        stale = 1;
        break;
      }
    }
  }
  U64 post_mem_gen = d_mem_gen();
  U64 post_reg_gen = d_reg_gen();
  stale = (stale || pre_mem_gen != post_mem_gen || pre_reg_gen != post_reg_gen);
  
  //- rjf: build call stack tree
  Arena *arena = 0;
  D_CallStackTree *tree = 0;
  if(!stale)
  {
    U64 id_gen = 0;
    arena = arena_alloc();
    tree = push_array(arena, D_CallStackTree, 1);
    tree->root = push_array(arena, D_CallStackTreeNode, 1);
    MemoryCopyStruct(tree->root, &d_call_stack_tree_node_nil);
    tree->root->id = id_gen;
    tree->slots_count = Max(1, threads_count);
    tree->slots = push_array(arena, D_CallStackTreeNode *, tree->slots_count);
    id_gen += 1;
    for EachIndex(thread_idx, threads_count)
    {
      D_Handle thread = threads[thread_idx];
      D_Handle process = threads_processes[thread_idx];
      Arch arch = threads_arches[thread_idx];
      ARCH_Info *arch_info = arch_info_from_arch(arch);
      D_CallStack call_stack = call_stacks[thread_idx];
      D_CallStackTreeNode *thread_node = tree->root;
      for EachIndex(frame_idx, call_stack.frames_count)
      {
        U64 vaddr = arch_ip_from_reg_block(arch_info, call_stack.frames[frame_idx].regs);
        U64 depth = call_stack.frames[frame_idx].inline_depth;
        D_CallStackTreeNode *next_node = &d_call_stack_tree_node_nil;
        for(D_CallStackTreeNode *child = thread_node->first; child != &d_call_stack_tree_node_nil; child = child->next)
        {
          if(d_handle_match(child->process, process) && child->vaddr == vaddr && child->depth == depth)
          {
            next_node = child;
            break;
          }
        }
        if(next_node == &d_call_stack_tree_node_nil)
        {
          next_node = push_array(arena, D_CallStackTreeNode, 1);
          MemoryCopyStruct(next_node, &d_call_stack_tree_node_nil);
          next_node->id = id_gen;
          SLLStackPush_N(tree->slots[next_node->id%tree->slots_count], next_node, hash_next);
          id_gen += 1;
          SLLQueuePush_NZ(&d_call_stack_tree_node_nil, thread_node->first, thread_node->last, next_node, next);
          next_node->parent = thread_node;
          thread_node->child_count += 1;
        }
        thread_node = next_node;
      }
      d_handle_list_push(arena, &thread_node->threads, thread);
      for(D_CallStackTreeNode *n = thread_node; n != &d_call_stack_tree_node_nil; n = n->parent)
      {
        n->all_descendant_threads_count += 1;
      }
    }
  }
  
  //- rjf: produce artifact
  AC_Artifact artifact = {0};
  {
    artifact.u64[0] = (U64)arena;
    artifact.u64[1] = (U64)tree;
  }
  
  //- rjf: retry on stale
  if(stale)
  {
    status_out[0] = AC_Status_NeedRetry;
  }
  
  access_close(access);
  scratch_end(scratch);
  return artifact;
}

internal void
d_call_stack_tree_artifact_destroy(AC_Artifact artifact)
{
  Arena *arena = (Arena *)artifact.u64[0];
  if(arena != 0)
  {
    arena_release(arena);
  }
}

internal D_CallStackTree
d_call_stack_tree(Access *access, U64 endt_us)
{
  D_CallStackTree result = {&d_call_stack_tree_node_nil};
  {
    AC_Artifact artifact = ac_artifact_from_key(access, str8_zero(), d_call_stack_tree_artifact_create, d_call_stack_tree_artifact_destroy, endt_us);
    if(artifact.u64[1] != 0)
    {
      MemoryCopyStruct(&result, (D_CallStackTree *)artifact.u64[1]);
    }
  }
  return result;
}

////////////////////////////////
//~ rjf: Socket Traffic Distribution Threads

internal void
d_sock_recv_thread_entry_point(void *p)
{
  ThreadNameF("d_sock_recv_thread");
  U64 msg_id = 0;
  B32 need_new_msg_id = 1;
  for(;;)
  {
    Temp scratch = scratch_begin(0, 0);
    SOCK_Protocol protocol = SOCK_Protocol_TCP;
    SOCK_Endpoint endpoint = {0};
    U8 *packet_buffer = push_array(scratch.arena, U8, DS_PACKET_SIZE);
    if(sock_recv(d_ctrl_state->sock_session, &endpoint, &protocol, packet_buffer, max_U64))
    {
      String8 data = str8(packet_buffer, DS_PACKET_SIZE);
      
      // rjf: unpack header
      DS_PacketHeader header = {0};
      MemoryCopy(&header, data.str, sizeof(header));
      
      // rjf: determine if packet is valid, and where to send it
      B32 valid_packet = 0;
      B32 need_endpoint = 0;
      B32 need_local_server_wakeup = 0;
      GuardedRing *dst_ring = 0;
      if(header.magic == DS_PACKET_MAGIC && header.version == DS_PACKET_VERSION)
      {
        valid_packet = 1;
        if((DS_PacketKind)(header.flags & DS_PacketFlag_KindMask) == DS_PacketKind_Event)
        {
          need_endpoint = 1;
          dst_ring = d_ctrl_state->sock_event_ring;
          need_local_server_wakeup = 1;
        }
        else if((DS_PacketKind)(header.flags & DS_PacketFlag_KindMask) == DS_PacketKind_Response)
        {
          if(need_new_msg_id)
          {
            need_new_msg_id = 0;
            str8_deserial_read_struct(data, sizeof(header), &msg_id);
          }
          U16 ring_id = d_packet_ring_id_from_msg_id(msg_id);
          dst_ring = d_ctrl_state->sock_rings[ring_id].recv_ring;
        }
        else
        {
          valid_packet = 0;
        }
      }
      
      // rjf: valid packet? -> push into destination ring buffer
      if(valid_packet)
      {
        RingGuard g = guarded_ring_open(dst_ring);
        {
          if(need_endpoint)
          {
            guarded_ring_write_struct_or_wait(&g, &endpoint, max_U64);
          }
          guarded_ring_write_struct_or_wait(&g, &data.size, max_U64);
          guarded_ring_write_string_or_wait(&g, data, max_U64);
        }
        guarded_ring_close(&g);
      }
      
      // rjf: last packet in a sequence? -> look for new msg ids
      if(header.flags & DS_PacketFlag_Terminal)
      {
        need_new_msg_id = 1;
        msg_id = 0;
      }
      
      // rjf: last packet in an event sequence? -> if the local server is running, we want to wake it up with
      // a halt.
      if(header.flags & DS_PacketFlag_Terminal && need_local_server_wakeup && !ins_atomic_u32_eval(&d_ctrl_state->ctrl_thread_local_server_group_halt_guard))
      {
        ins_atomic_u32_eval_assign(&d_ctrl_state->ctrl_thread_local_server_group_halt, 1);
        dmn_halt(0, 0);
      }
    }
  }
}
