// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#undef LAYER_COLOR
#define LAYER_COLOR 0x4d9ae3ff

////////////////////////////////
//~ rjf: Basic Helpers

internal U64
d_hash_from_string(String8 string)
{
  return u64_hash_from_seed_str8(5381, string);
}

internal U64
d_hash_from_seed_string__case_insensitive(U64 seed, String8 string)
{
  U64 result = seed;
  for(U64 i = 0; i < string.size; i += 1)
  {
    result = ((result << 5) + result) + lower_from_char(string.str[i]);
  }
  return result;
}

internal U64
d_hash_from_string__case_insensitive(String8 string)
{
  return d_hash_from_seed_string__case_insensitive(5381, string);
}

////////////////////////////////
//~ rjf: Breakpoints

internal D_BreakpointArray
d_breakpoint_array_copy(Arena *arena, D_BreakpointArray *src)
{
  D_BreakpointArray dst = {0};
  dst.count = src->count;
  dst.v = push_array(arena, D_Breakpoint, dst.count);
  MemoryCopy(dst.v, src->v, sizeof(dst.v[0])*dst.count);
  for(U64 idx = 0; idx < dst.count; idx += 1)
  {
    dst.v[idx].file_path   = push_str8_copy(arena, dst.v[idx].file_path);
    dst.v[idx].vaddr_expr  = push_str8_copy(arena, dst.v[idx].vaddr_expr);
    dst.v[idx].condition   = push_str8_copy(arena, dst.v[idx].condition);
  }
  return dst;
}

////////////////////////////////
//~ rjf: Path Map Application

internal String8List
d_possible_path_overrides_from_maps_path(Arena *arena, D_PathMapArray *path_maps, String8 file_path)
{
  // NOTE(rjf): This path, given some target file path, scans all file path map
  // overrides, and collects the set of file paths which could've redirected
  // to the target file path given the set of file path maps.
  //
  // For example, if I have a rule saying D:/devel/ maps to C:/devel/, and I
  // feed in C:/devel/foo/bar.txt, then this path will construct
  // D:/devel/foo/bar.txt, as a possible option.
  //
  // It will also preserve C:/devel/foo/bar.txt in the resultant list, so that
  // overrideless files still work through this path, and both redirected
  // files and non-redirected files can go through the same path.
  //
  String8List result = {0};
  str8_list_push(arena, &result, file_path);
  Temp scratch = scratch_begin(&arena, 1);
  PathStyle pth_style = PathStyle_Relative;
  String8List pth_parts = path_normalized_list_from_string(scratch.arena, file_path, &pth_style);
  
  //- rjf: push possible overrides based on path map rules
  {
    for(U64 idx = 0; idx < path_maps->count; idx += 1)
    {
      //- rjf: unpack link
      D_PathMap *map = &path_maps->v[idx];
      PathStyle src_style = PathStyle_Relative;
      PathStyle dst_style = PathStyle_Relative;
      String8List src_parts = path_normalized_list_from_string(scratch.arena, map->src, &src_style);
      String8List dst_parts = path_normalized_list_from_string(scratch.arena, map->dst, &dst_style);
      
      //- rjf: determine if this link can possibly redirect to the target file path
      B32 dst_redirects_to_pth = 0;
      String8Node *non_redirected_pth_first = 0;
      if(dst_style == pth_style && dst_parts.first != 0 && pth_parts.first != 0)
      {
        dst_redirects_to_pth = 1;
        String8Node *dst_n = dst_parts.first;
        String8Node *pth_n = pth_parts.first;
        for(;dst_n != 0 && pth_n != 0; dst_n = dst_n->next, pth_n = pth_n->next)
        {
          if(!str8_match(dst_n->string, pth_n->string, StringMatchFlag_CaseInsensitive))
          {
            dst_redirects_to_pth = 0;
            break;
          }
          non_redirected_pth_first = pth_n->next;
        }
      }
      
      //- rjf: if this link can redirect to this path via `src` -> `dst`, compute
      // possible full source path, by taking `src` and appending non-redirected
      // suffix (which did not show up in `dst`)
      if(dst_redirects_to_pth)
      {
        String8List candidate_parts = src_parts;
        for(String8Node *p = non_redirected_pth_first; p != 0; p = p->next)
        {
          str8_list_push(scratch.arena, &candidate_parts, p->string);
        }
        StringJoin join = {0};
        join.sep = str8_lit("/");
        String8 candidate_path = str8_list_join(arena, &candidate_parts, &join);
        str8_list_push(arena, &result, candidate_path);
      }
    }
  }
  scratch_end(scratch);
  return result;
}

////////////////////////////////
//~ rjf: Debug Info Extraction Type Pure Functions

internal D_LineList
d_line_list_copy(Arena *arena, D_LineList *list)
{
  D_LineList dst = {0};
  for(D_LineNode *src_n = list->first; src_n != 0; src_n = src_n->next)
  {
    D_LineNode *dst_n = push_array(arena, D_LineNode, 1);
    MemoryCopyStruct(dst_n, src_n);
    dst_n->v.file_path = push_str8_copy(arena, dst_n->v.file_path);
    SLLQueuePush(dst.first, dst.last, dst_n);
    dst.count += 1;
  }
  return dst;
}

////////////////////////////////
//~ rjf: Command Type Functions

//- rjf: command parameters

internal D_CmdParams
d_cmd_params_copy(Arena *arena, D_CmdParams *src)
{
  D_CmdParams dst = {0};
  MemoryCopyStruct(&dst, src);
  dst.file_path = push_str8_copy(arena, dst.file_path);
  dst.targets.v = push_array(arena, D_Target, dst.targets.count);
  MemoryCopy(dst.targets.v, src->targets.v, sizeof(D_Target)*dst.targets.count);
  for(U64 idx = 0; idx < dst.targets.count; idx += 1)
  {
    D_Target *target = &dst.targets.v[idx];
    target->exe = str8_copy(arena, target->exe);
    target->args = str8_copy(arena, target->args);
    target->working_directory = str8_copy(arena, target->working_directory);
    target->custom_entry_point_name = str8_copy(arena, target->custom_entry_point_name);
    target->stdout_path = str8_copy(arena, target->stdout_path);
    target->stderr_path = str8_copy(arena, target->stderr_path);
    target->stdin_path = str8_copy(arena, target->stdin_path);
    target->env = str8_list_copy(arena, &target->env);
  }
  return dst;
}

//- rjf: command lists

internal void
d_cmd_list_push_new(Arena *arena, D_CmdList *cmds, D_CmdKind kind, D_CmdParams *params)
{
  D_CmdNode *n = push_array(arena, D_CmdNode, 1);
  n->cmd.kind = kind;
  n->cmd.params = d_cmd_params_copy(arena, params);
  DLLPushBack(cmds->first, cmds->last, n);
  cmds->count += 1;
}

////////////////////////////////
//~ rjf: Stepping "Trap Net" Builders

// NOTE(rjf): Stepping Algorithm Overview (2024/01/17)
//
// The basic idea behind all stepping algorithms in the debugger are setting up
// a "trap net". A "trap net" is just a collection of high-level traps that are
// meant to "catch" a thread after letting it run. This trap net is submitted
// when the debugger frontend sends a "run" command (it is just empty if doing
// an actual 'run' or 'continue'). The debugger control thread then uses this
// trap net to program a state machine, to appropriately respond to a variety
// of debug events which it is passed from the OS.
//
// These are "high-level traps" because they can have specific behavioral info
// attached to them. These are encoded via the `D_TrapFlags` type, which
// allow expression of the following behaviors:
//
//  - end-stepping: when this trap is hit, it will end the stepping operation,
//      and the target will not continue.
//  - ignore-stack-pointer-check: when a trap in the trap net is hit, it will
//      by-default be ignored if the thread's stack pointer has changed. this
//      flag disables that behavior, for when the stack pointer is expected to
//      change (e.g. step-out).
//  - single-step-after-hit: when a trap with this flag is hit, the debugger
//      will immediately single-step the thread which hit it.
//  - save-stack-pointer: when a trap with this flag is hit, it will rewrite
//      the stack pointer which is used to compare against, when deciding
//      whether or not to filter a trap (based on stack pointer changes).
//  - begin-spoof-mode: this enables "spoof mode". "spoof mode" is a special
//      mode that disables the trap net entirely, and lets the thread run
//      freely - but it catches the thread not with a trap, but a false return
//      address. the debugger will overwrite a specific return address on the
//      stack. this address will be overwritten with an address which does NOT
//      point to a valid page, such that when the thread returns out of a
//      particular call frame, the debugger will receive a debug event, at
//      which point it can move the thread back to the correct return address,
//      and resume with the trap net enabled. this is used in "step over"
//      operations, because it avoids target <-> debugger "roundtrips" (e.g.
//      target being stopped, debugger being called with debug events, then
//      target resumes when debugger's control thread is done running) for
//      recursions. (it doesn't make a difference with non-recursive calls,
//      but the debugger can't detect the difference).
//
// Each stepping command prepares its trap net differently.
//
// --- Instruction Step Into --------------------------------------------------
// In this case, no trap net is prepared, and only a low-level single-step is
// performed.
//
// --- Instruction Step Over --------------------------------------------------
// To build a trap net for an instruction-level step-over, the next instruction
// at the thread's current instruction pointer is decoded. If it is a call
// instruction, or if it is a repeating instruction, then a trap with the
// 'end-stepping' behavior is placed at the instruction immediately following
// the 'call' instruction.
//
// --- Line Step Into ---------------------------------------------------------
// For a source-line step-into, the thread's instruction pointer is first used
// to look up into the debug info's line info, to find the machine code in the
// thread's current source line. Every instruction in this range is decoded.
// Traps are then built in the following way:
//
// - 'call' instruction -> if can decode call destination address, place
//     "end-stepping | ignore-stack-pointer-check" trap at destination. if
//     can't, "end-stepping | single-step-after | ignore-stack-pointer-check"
//     trap at call.
// - 'jmp' (both unconditional & conditional) -> if can decode jump destination
//     address, AND if jump leaves the line, place "end-stepping | ignore-
//     stack-pointer-check" trap at destination. if can't, "end-stepping |
//     single-step-after | ignore-stack-pointer-check" trap at jmp. if jump
//     stays within the line, do nothing.
// - 'return' -> place "end-stepping | single-step-after" trap at return inst.
// - "end-stepping" trap is placed at the first address after the line, to
//     catch all steps which simply proceed linearly through the instruction
//     stream.
//
// --- Line Step Over ---------------------------------------------------------
// For a source-line step-over, the thread's instruction pointer is first used
// to look up into the debug info's line info, to find the machine code in the
// thread's current source line. Every instruction in this range is decoded.
// Traps are then built in the following way:
//
// - 'call' instruction -> place "single-step-after | begin-spoof-mode" trap at
//     call instruction.
// - 'jmp' (both unconditional & conditional) -> if can decode jump destination
//     address, AND if jump leaves the line, place "end-stepping" trap at
//     destination. if can't, "end-stepping | single-step-after" trap at jmp.
//     if jump stays within the line, do nothing.
// - 'return' -> place "end-stepping | single-step-after" trap at return inst.
// - "end-stepping" trap is placed at the first address after the line, to
//     catch all steps which simply proceed linearly through the instruction
//     stream.
// - for any instructions which may change the stack pointer, traps are placed
//     at them with the "save-stack-pointer | single-step-after" behaviors.

internal D_TrapNet
d_trap_net_from_thread__step_over_inst(Arena *arena, D_Entity *thread)
{
  Temp scratch = scratch_begin(&arena, 1);
  D_TrapNet result = {0};
  
  // rjf: thread => unpacked info
  D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
  Arch arch = thread->arch;
  U64 ip_vaddr = d_cached_ip_from_thread(thread->handle);
  
  // rjf: ip => machine code
  String8 machine_code = {0};
  B32 good_machine_code = 0;
  {
    Rng1U64 rng = r1u64(ip_vaddr, ip_vaddr+max_instruction_size_from_arch(arch));
    D_ProcessMemorySlice machine_code_slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process->handle, rng, 1, now_time_us()+10000);
    machine_code = machine_code_slice.data;
    good_machine_code = (machine_code.size != 0 && !machine_code_slice.any_byte_bad && !machine_code_slice.stale);
  }
  result.good_line_info = 1;
  
  // rjf: build traps if machine code was read successfully
  if(good_machine_code)
  {
    result.good_read = 1;
    
    // rjf: decode instruction
    DASM_Inst inst = dasm_inst_from_code(scratch.arena, arch, ip_vaddr, machine_code, DASM_Syntax_Intel);
    
    // rjf: call => run until call returns
    if(inst.flags & DASM_InstFlag_Call || inst.flags & DASM_InstFlag_Repeats)
    {
      D_Trap trap = {D_TrapFlag_EndStepping, ip_vaddr+inst.size};
      d_trap_list_push(arena, &result.traps, &trap);
    }
  }
  
  scratch_end(scratch);
  return result;
}

internal D_TrapNet
d_trap_net_from_thread__step_over_line(Arena *arena, D_Entity *thread)
{
  Temp scratch = scratch_begin(&arena, 1);
  log_infof("step_over_line:\n{\n");
  D_TrapNet result = {0};
  
  // rjf: thread => info
  Arch arch = thread->arch;
  U64 ip_vaddr = d_cached_ip_from_thread(thread->handle);
  D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
  D_Entity *module = d_module_from_process_vaddr(process, ip_vaddr);
  D_Entity *dbg_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
  String8 dbgi_path = dbg_path->string;
  DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(dbg_path);
  log_infof("ip_vaddr: 0x%I64x\n", ip_vaddr);
  log_infof("dbgi_key: {0x%I64x, 0x%I64x}\n", dbgi_key.u64[0], dbgi_key.u64[1]);
  
  // rjf: ip => line info
  String8 file_path = {0};
  S64 line_num = 0;
  Rng1U64 line_vaddr_rng = {0};
  {
    U64 ip_voff = d_voff_from_vaddr(module, ip_vaddr);
    D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, ip_voff);
    Rng1U64 line_voff_rng = {0};
    if(lines.first != 0)
    {
      line_voff_rng = lines.first->v.voff_range;
      file_path = lines.first->v.file_path;
      line_num = lines.first->v.pt.line;
      line_vaddr_rng = d_vaddr_range_from_voff_range(module, line_voff_rng);
      log_infof("line: {%S:%I64i}\n", lines.first->v.file_path, lines.first->v.pt.line);
    }
    log_infof("voff_range: {0x%I64x, 0x%I64x}\n", line_voff_rng.min, line_voff_rng.max);
    log_infof("vaddr_range: {0x%I64x, 0x%I64x}\n", line_vaddr_rng.min, line_vaddr_rng.max);
  }
  
  // rjf: gather other ranges on this same textual line, which we don't want to return to
  Rng1U64List all_vaddr_ranges_on_same_line = {0};
  {
    D_LineList lines = d_lines_from_dbgi_key_file_path_line_num(scratch.arena, dbgi_key, file_path, line_num, max_U64);
    for EachNode(n, D_LineNode, lines.first)
    {
      Rng1U64 voff_range = n->v.voff_range;
      Rng1U64 vaddr_range = d_vaddr_range_from_voff_range(module, voff_range);
      rng1u64_list_push(scratch.arena, &all_vaddr_ranges_on_same_line, vaddr_range);
    }
  }
  
  // extend trap-net range across contiguous same-source-line, possibly unsorted, ranges
  //
  // TODO: @ns: converter should never produce these ranges in the first place,
  //       once fixed, assert this invariant
  for(B32 changed = 1; changed;)
  {
    changed = 0;
    for EachNode(n, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
    {
      if(n->v.min <= line_vaddr_rng.max && line_vaddr_rng.max < n->v.max)
      {
        line_vaddr_rng.max = n->v.max;
        changed = 1;
      }
    }
  }
  
  // rjf: opl line_vaddr_rng -> 0xf00f00 or 0xfeefee? => include in line vaddr range
  //
  // MSVC exports line info at these line numbers when /JMC (Just My Code) debugging
  // is enabled. This is enabled by default normally.
  {
    U64 opl_line_voff_rng = d_voff_from_vaddr(module, line_vaddr_rng.max);
    D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, opl_line_voff_rng);
    if(lines.first != 0 && (lines.first->v.pt.line == 0xf00f00 || lines.first->v.pt.line == 0xfeefee))
    {
      line_vaddr_rng.max = d_vaddr_from_voff(module, lines.first->v.voff_range.max);
    }
  }
  
  // rjf: line vaddr range => did we find anything successfully?
  B32 good_line_info = (line_vaddr_rng.max != 0);
  
  // rjf: line vaddr range => line's machine code
  String8 machine_code = {0};
  B32 good_machine_code = 0;
  if(good_line_info)
  {
    D_ProcessMemorySlice machine_code_slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process->handle, line_vaddr_rng, 1, now_time_us()+10000);
    machine_code = machine_code_slice.data;
    good_machine_code = (machine_code.size >= dim_1u64(line_vaddr_rng) && !machine_code_slice.any_byte_bad && !machine_code_slice.stale);
    LogInfoNamedBlockF("machine_code_slice")
    {
      log_infof("stale: %i\n", machine_code_slice.stale);
      log_infof("any_byte_bad: %i\n", machine_code_slice.any_byte_bad);
      log_infof("any_byte_changed: %i\n", machine_code_slice.any_byte_changed);
      log_infof("bytes:\n[\n");
      for(U64 idx = 0; idx < machine_code_slice.data.size; idx += 1)
      {
        log_infof("0x%x,", machine_code_slice.data.str[idx]);
        if(idx%16 == 15 || idx+1 == machine_code_slice.data.size)
        {
          log_infof("\n");
        }
      }
      log_infof("]\n");
    }
  }
  
  // rjf: machine code => ctrl flow analysis
  DASM_CtrlFlowInfo ctrl_flow_info = {0};
  if(good_machine_code)
  {
    ctrl_flow_info = dasm_ctrl_flow_info_from_arch_vaddr_code(scratch.arena,
                                                              DASM_InstFlag_Call|
                                                              DASM_InstFlag_Branch|
                                                              DASM_InstFlag_UnconditionalJump|
                                                              DASM_InstFlag_ChangesStackPointer|
                                                              DASM_InstFlag_Return,
                                                              0,
                                                              arch,
                                                              line_vaddr_rng.min,
                                                              machine_code);
    LogInfoNamedBlockF("ctrl_flow_info")
    {
      LogInfoNamedBlockF("exit_points") for(DASM_CtrlFlowPointNode *n = ctrl_flow_info.exit_points.first; n != 0; n = n->next)
      {
        log_infof("{vaddr:0x%I64x, jump_dest_vaddr:0x%I64x, inst_flags:%x}\n", n->v.vaddr, n->v.jump_dest_vaddr, n->v.inst_flags);
      }
    }
  }
  
  // rjf: push traps for all exit points
  if(good_machine_code) for(DASM_CtrlFlowPointNode *n = ctrl_flow_info.exit_points.first; n != 0; n = n->next)
  {
    DASM_CtrlFlowPoint *point = &n->v;
    D_TrapFlags flags = 0;
    B32 add = 1;
    U64 trap_addr = point->vaddr;
    
    // rjf: branches/jumps/returns => single-step & end, OR trap @ destination.
    if(point->inst_flags & (DASM_InstFlag_Branch|
                            DASM_InstFlag_UnconditionalJump|
                            DASM_InstFlag_Return))
    {
      flags |= (D_TrapFlag_SingleStepAfterHit|D_TrapFlag_EndStepping);
      
      // rjf: omit if this jump stays inside of this line
      if(contains_1u64(line_vaddr_rng, point->jump_dest_vaddr))
      {
        add = 0;
      }
      
      // rjf: omit if this jump stays inside of any range on this same textual line
      for EachNode(n, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
      {
        if(contains_1u64(n->v, point->jump_dest_vaddr))
        {
          add = 0;
          break;
        }
      }
      
      // rjf: trap @ destination, if we can - we can avoid a single-step this way.
      if(point->jump_dest_vaddr != 0)
      {
        trap_addr = point->jump_dest_vaddr;
        flags &= ~D_TrapFlag_SingleStepAfterHit;
      }
      
    }
    
    // rjf: call => save stack pointer before, single-step to go into call; trap on return
    else if(point->inst_flags & DASM_InstFlag_Call)
    {
      flags |= (D_TrapFlag_SaveStackPointerBefore|D_TrapFlag_SingleStepAfterHit);
    }
    
#if 0 // TODO(rjf): @spoof_stepping
    // rjf: call => place spoof at return spot in stack, single-step after hitting
    else if(point->inst_flags & DASM_InstFlag_Call)
    {
      flags |= (D_TrapFlag_BeginSpoofMode|D_TrapFlag_SingleStepAfterHit);
    }
#endif
    
    // rjf: instruction changes stack pointer => single-step over, save off the stack pointer, keep stepping
    else if(point->inst_flags & DASM_InstFlag_ChangesStackPointer)
    {
      flags |= (D_TrapFlag_SingleStepAfterHit|D_TrapFlag_SaveStackPointerAfter);
    }
    
    // rjf: add if appropriate
    if(add)
    {
      D_Trap trap = {flags, trap_addr};
      d_trap_list_push(arena, &result.traps, &trap);
    }
  }
  
  // rjf: push traps for natural linear flow
  if(good_line_info && good_machine_code)
  {
    U64 line_opl_vaddr = line_vaddr_rng.max;
    for EachNode(n, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
    {
      U64 opl = n->v.max;
      B32 opl_in_line = 0;
      for EachNode(n2, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
      {
        if(n != n2 && opl == n2->v.min)
        {
          opl_in_line = 1;
          break;
        }
      }
      if(!opl_in_line)
      {
        D_Trap trap = {D_TrapFlag_EndStepping, opl};
        d_trap_list_push(arena, &result.traps, &trap);
      }
    }
  }
  
  // rjf: store goodness
  {
    result.good_line_info = good_line_info;
    result.good_read = good_machine_code;
  }
  
  // rjf: log
  LogInfoNamedBlockF("traps") for(D_TrapNode *n = result.traps.first; n != 0; n = n->next)
  {
    log_infof("{flags:0x%x, vaddr:0x%I64x}\n", n->v.flags, n->v.vaddr);
  }
  
  scratch_end(scratch);
  log_infof("}\n\n");
  return result;
}

internal D_TrapNet
d_trap_net_from_thread__step_into_line(Arena *arena, D_Entity *thread)
{
  Temp scratch = scratch_begin(&arena, 1);
  D_TrapNet result = {0};
  
  // rjf: thread => info
  Arch arch = thread->arch;
  U64 ip_vaddr = d_cached_ip_from_thread(thread->handle);
  D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
  D_Entity *module = d_module_from_process_vaddr(process, ip_vaddr);
  D_Entity *dbg_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
  String8 dbgi_path = dbg_path->string;
  DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(dbg_path);
  
  // rjf: ip => line info
  String8 file_path = {0};
  S64 line_num = 0;
  Rng1U64 line_vaddr_rng = {0};
  {
    U64 ip_voff = d_voff_from_vaddr(module, ip_vaddr);
    D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, ip_voff);
    Rng1U64 line_voff_rng = {0};
    if(lines.first != 0)
    {
      line_voff_rng = lines.first->v.voff_range;
      file_path = lines.first->v.file_path;
      line_num = lines.first->v.pt.line;
      line_vaddr_rng = d_vaddr_range_from_voff_range(module, line_voff_rng);
      log_infof("line: {%S:%I64i}\n", lines.first->v.file_path, lines.first->v.pt.line);
    }
    log_infof("voff_range: {0x%I64x, 0x%I64x}\n", line_voff_rng.min, line_voff_rng.max);
    log_infof("vaddr_range: {0x%I64x, 0x%I64x}\n", line_vaddr_rng.min, line_vaddr_rng.max);
  }
  
  // rjf: gather other ranges on this same textual line, which we don't want to return to
  Rng1U64List all_vaddr_ranges_on_same_line = {0};
  {
    D_LineList lines = d_lines_from_dbgi_key_file_path_line_num(scratch.arena, dbgi_key, file_path, line_num, max_U64);
    for EachNode(n, D_LineNode, lines.first)
    {
      Rng1U64 voff_range = n->v.voff_range;
      Rng1U64 vaddr_range = d_vaddr_range_from_voff_range(module, voff_range);
      rng1u64_list_push(scratch.arena, &all_vaddr_ranges_on_same_line, vaddr_range);
    }
  }
  
  // rjf: opl line_vaddr_rng -> 0xf00f00 or 0xfeefee? => include in line vaddr range
  //
  // MSVC exports line info at these line numbers when /JMC (Just My Code) debugging
  // is enabled. This is enabled by default normally.
  {
    U64 opl_line_voff_rng = d_voff_from_vaddr(module, line_vaddr_rng.max);
    D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, opl_line_voff_rng);
    if(lines.first != 0 && (lines.first->v.pt.line == 0xf00f00 || lines.first->v.pt.line == 0xfeefee))
    {
      line_vaddr_rng.max = d_vaddr_from_voff(module, lines.first->v.voff_range.max);
    }
  }
  
  // rjf: line vaddr range => did we find anything successfully?
  B32 good_line_info = (line_vaddr_rng.max != 0);
  
  // rjf: line vaddr range => line's machine code
  String8 machine_code = {0};
  B32 good_machine_code = 0;
  if(good_line_info)
  {
    D_ProcessMemorySlice machine_code_slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process->handle, line_vaddr_rng, 1, now_time_us()+10000);
    machine_code = machine_code_slice.data;
    good_machine_code = (machine_code.size >= dim_1u64(line_vaddr_rng) && !machine_code_slice.any_byte_bad && !machine_code_slice.stale);
  }
  
  // rjf: machine code => ctrl flow analysis
  DASM_CtrlFlowInfo ctrl_flow_info = {0};
  if(good_machine_code)
  {
    ctrl_flow_info = dasm_ctrl_flow_info_from_arch_vaddr_code(scratch.arena,
                                                              DASM_InstFlag_Call|
                                                              DASM_InstFlag_Branch|
                                                              DASM_InstFlag_UnconditionalJump|
                                                              DASM_InstFlag_ChangesStackPointer|
                                                              DASM_InstFlag_Return,
                                                              0,
                                                              arch,
                                                              line_vaddr_rng.min,
                                                              machine_code);
  }
  
  // rjf: determine last 
  DASM_CtrlFlowPoint *last_call_point = 0;
  if(good_machine_code) for(DASM_CtrlFlowPointNode *n = ctrl_flow_info.exit_points.first; n != 0; n = n->next)
  {
    if(n->v.inst_flags & DASM_InstFlag_Call)
    {
      last_call_point = &n->v;
    }
  }
  
  // rjf: push traps for all exit points
  if(good_machine_code) for(DASM_CtrlFlowPointNode *n = ctrl_flow_info.exit_points.first; n != 0; n = n->next)
  {
    DASM_CtrlFlowPoint *point = &n->v;
    D_TrapFlags flags = 0;
    B32 add = 1;
    U64 trap_addr = point->vaddr;
    
    // rjf: if this is not the last call instruction in the control flow,
    // and if we have no line info for this address, then do not add.
    if(point != last_call_point &&
       point->inst_flags & DASM_InstFlag_Call &&
       point->jump_dest_vaddr != 0)
    {
      U64 jump_dest_vaddr = point->jump_dest_vaddr;
      D_Entity *jump_dest_module = d_module_from_process_vaddr(process, jump_dest_vaddr);
      U64 jump_dest_voff = d_voff_from_vaddr(jump_dest_module, jump_dest_vaddr);
      D_Entity *jump_dest_dbg_path = d_entity_child_from_kind(jump_dest_module, D_EntityKind_DebugInfoPath);
      String8 jump_dest_dbgi_path = jump_dest_dbg_path->string;
      DI_Key jump_dest_dbgi_key = d_dbgi_key_from_debug_info_path(jump_dest_dbg_path);
      D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, jump_dest_dbgi_key, jump_dest_dbgi_path, jump_dest_voff);
      if(lines.count == 0)
      {
        add = 0;
      }
    }
    
    // rjf: branches/jumps/returns => single-step & end, OR trap @ destination.
    if(point->inst_flags & (DASM_InstFlag_Call|
                            DASM_InstFlag_Branch|
                            DASM_InstFlag_UnconditionalJump|
                            DASM_InstFlag_Return))
    {
      flags |= (D_TrapFlag_SingleStepAfterHit|D_TrapFlag_EndStepping|D_TrapFlag_IgnoreStackPointerCheck);
      
      // rjf: omit if this jump stays inside of this line
      if(contains_1u64(line_vaddr_rng, point->jump_dest_vaddr))
      {
        add = 0;
      }
      
      // rjf: omit if this jump stays inside of any range on this same textual line
      for EachNode(n, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
      {
        if(contains_1u64(n->v, point->jump_dest_vaddr))
        {
          add = 0;
          break;
        }
      }
      
      // rjf: trap @ destination, if we can - we can avoid a single-step this way.
      if(point->jump_dest_vaddr != 0)
      {
        trap_addr = point->jump_dest_vaddr;
        flags &= ~D_TrapFlag_SingleStepAfterHit;
      }
    }
    
    // rjf: instruction changes stack pointer => save off the stack pointer, single-step over, keep stepping
    else if(point->inst_flags & DASM_InstFlag_ChangesStackPointer)
    {
      flags |= (D_TrapFlag_SingleStepAfterHit|D_TrapFlag_SaveStackPointerAfter);
    }
    
    // rjf: add if appropriate
    if(add)
    {
      D_Trap trap = {flags, trap_addr};
      d_trap_list_push(arena, &result.traps, &trap);
    }
  }
  
  // rjf: push traps for natural linear flow
  if(good_line_info && good_machine_code)
  {
    U64 line_opl_vaddr = line_vaddr_rng.max;
    for EachNode(n, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
    {
      U64 opl = n->v.max;
      B32 opl_in_line = 0;
      for EachNode(n2, Rng1U64Node, all_vaddr_ranges_on_same_line.first)
      {
        if(n != n2 && opl == n2->v.min)
        {
          opl_in_line = 1;
          break;
        }
      }
      if(!opl_in_line)
      {
        D_Trap trap = {D_TrapFlag_EndStepping, opl};
        d_trap_list_push(arena, &result.traps, &trap);
      }
    }
  }
  
  // rjf: store goodness
  {
    result.good_line_info = good_line_info;
    result.good_read = good_machine_code;
  }
  
  scratch_end(scratch);
  return result;
}

internal D_TrapNet
d_trap_net_from_thread__step_out_scope(Arena *arena, D_Entity *thread)
{
  D_TrapNet result = {0};
  {
    U64 read_endt_us = now_time_us() + 1000000;
    Temp scratch = scratch_begin(&arena, 1);
    Access *access = access_open();
    
    // rjf: unpack thread
    Arch arch = thread->arch;
    U64 ip_vaddr = d_cached_ip_from_thread(thread->handle);
    D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
    D_Entity *module = d_module_from_process_vaddr(process, ip_vaddr);
    DI_Key dbgi_key = d_dbgi_key_from_module(module);
    D_CallStack callstack = d_call_stack_from_thread(access, thread->handle, 1, read_endt_us);
    
    // rjf: ip => enclosing scope's list(voff_range)
    Rng1U64List scope_voff_rngs = {0};
    {
      U64 ip_voff = d_voff_from_vaddr(module, ip_vaddr);
      RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, 0);
      if(rdi != &rdi_parsed_nil)
      {
        RDI_Scope *scope = rdi_scope_from_voff(rdi, ip_voff);
        U64 all_scope_voffs_count = 0;
        U64 *all_scope_voffs = rdi_table_from_name(rdi, ScopeVOffData, &all_scope_voffs_count);
        for(U64 voff_idx = scope->voff_range_first; voff_idx+1 < scope->voff_range_opl; voff_idx += 1)
        {
          Rng1U64 voff_range = r1u64(all_scope_voffs[voff_idx], all_scope_voffs[voff_idx+1]);
          rng1u64_list_push(scratch.arena, &scope_voff_rngs, voff_range);
        }
      }
    }
    
    // rjf: place traps at all possible exit points of all scope's ranges
    result.good_read = 1;
    for EachNode(n, Rng1U64Node, scope_voff_rngs.first)
    {
      Rng1U64 voff_range = n->v;
      Rng1U64 vaddr_range = d_vaddr_range_from_voff_range(module, voff_range);
      D_ProcessMemorySlice code_slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process->handle, vaddr_range, 0, read_endt_us);
      if(!code_slice.any_byte_bad)
      {
        result.good_read = 1;
        String8 code = code_slice.data;
        DASM_CtrlFlowInfo ctrl_flow_info = dasm_ctrl_flow_info_from_arch_vaddr_code(scratch.arena, DASM_InstFlag_Branch|DASM_InstFlag_UnconditionalJump|DASM_InstFlag_Return, 0, arch, vaddr_range.min, code);
        
        // rjf: add traps at all jump destinations which do *not* fall into any of the scope's ranges
        for EachNode(exit_pt_n, DASM_CtrlFlowPointNode, ctrl_flow_info.exit_points.first)
        {
          U64 jump_dest_vaddr = exit_pt_n->v.jump_dest_vaddr;
          B32 jump_dest_vaddr_is_out_of_scope = 1;
          for EachNode(scope_n, Rng1U64Node, scope_voff_rngs.first)
          {
            if(contains_1u64(scope_n->v, d_voff_from_vaddr(module, jump_dest_vaddr)))
            {
              jump_dest_vaddr_is_out_of_scope = 0;
              break;
            }
          }
          if(jump_dest_vaddr_is_out_of_scope)
          {
            D_Trap trap = {D_TrapFlag_EndStepping|D_TrapFlag_IgnoreStackPointerCheck, jump_dest_vaddr};
            d_trap_list_push(arena, &result.traps, &trap);
          }
        }
        
        // rjf: add trap at natural exit point of scope
        {
          U64 opl_vaddr = vaddr_range.max;
          B32 opl_vaddr_is_out_of_scope = 1;
          for EachNode(scope_n, Rng1U64Node, scope_voff_rngs.first)
          {
            if(contains_1u64(scope_n->v, d_voff_from_vaddr(module, opl_vaddr)))
            {
              opl_vaddr_is_out_of_scope = 0;
              break;
            }
          }
          if(opl_vaddr_is_out_of_scope)
          {
            D_Trap trap = {D_TrapFlag_EndStepping|D_TrapFlag_IgnoreStackPointerCheck, opl_vaddr};
            d_trap_list_push(arena, &result.traps, &trap);
          }
        }
      }
      else
      {
        result.good_read = 0;
        break;
      }
    }
    
    // rjf: use first unwind frame to generate trap
    if(result.good_read && callstack.concrete_frames_count > 1)
    {
      ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
      U64 vaddr = arch_ip_from_reg_block(arch_info, callstack.concrete_frames[1]->regs);
      D_Trap trap = {D_TrapFlag_EndStepping|D_TrapFlag_IgnoreStackPointerCheck, vaddr};
      d_trap_list_push(arena, &result.traps, &trap);
    }
    else
    {
      result.good_read = 0;
    }
    
    // NOTE(rjf): we always want to support missing line info for "step out", because
    // we should always be able to fall back to just using the unwind, so just always
    // mark this bit as a success.
    result.good_line_info = 1;
    access_close(access);
    scratch_end(scratch);
  }
  return result;
}

internal D_TrapNet
d_trap_net_from_thread__step_to_exit(Arena *arena, D_Entity *thread)
{
  D_TrapNet result = {0};
  {
    U64 read_endt_us = now_time_us() + 1000000;
    Temp scratch = scratch_begin(&arena, 1);
    Access *access = access_open();
    
    // rjf: unpack thread
    Arch arch = thread->arch;
    U64 ip_vaddr = d_cached_ip_from_thread(thread->handle);
    D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
    D_Entity *module = d_module_from_process_vaddr(process, ip_vaddr);
    DI_Key dbgi_key = d_dbgi_key_from_module(module);
    D_CallStack callstack = d_call_stack_from_thread(access, thread->handle, 1, read_endt_us);
    
    // rjf: ip => enclosing scope's list(voff_range)
    Rng1U64List scope_voff_rngs = {0};
    {
      U64 ip_voff = d_voff_from_vaddr(module, ip_vaddr);
      RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, 0);
      if(rdi != &rdi_parsed_nil)
      {
        RDI_Scope *scope = rdi_scope_from_voff(rdi, ip_voff);
        U64 all_scope_voffs_count = 0;
        U64 *all_scope_voffs = rdi_table_from_name(rdi, ScopeVOffData, &all_scope_voffs_count);
        for(U64 voff_idx = scope->voff_range_first; voff_idx+1 < scope->voff_range_opl; voff_idx += 1)
        {
          Rng1U64 voff_range = r1u64(all_scope_voffs[voff_idx], all_scope_voffs[voff_idx+1]);
          rng1u64_list_push(scratch.arena, &scope_voff_rngs, voff_range);
        }
      }
    }
    
    // rjf: place traps at all possible exit points of all scope's ranges
    result.good_read = 1;
    for EachNode(n, Rng1U64Node, scope_voff_rngs.first)
    {
      Rng1U64 voff_range = n->v;
      Rng1U64 vaddr_range = d_vaddr_range_from_voff_range(module, voff_range);
      D_ProcessMemorySlice code_slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process->handle, vaddr_range, 0, read_endt_us);
      if(!code_slice.any_byte_bad)
      {
        result.good_read = 1;
        String8 code = code_slice.data;
        DASM_CtrlFlowInfo ctrl_flow_info = dasm_ctrl_flow_info_from_arch_vaddr_code(scratch.arena, DASM_InstFlag_Branch|DASM_InstFlag_UnconditionalJump|DASM_InstFlag_Return, 1, arch, vaddr_range.min, code);
        
        // rjf: add traps at all jumps whose destinations do *not* fall into any of the scope's ranges
        for EachNode(exit_pt_n, DASM_CtrlFlowPointNode, ctrl_flow_info.exit_points.first)
        {
          U64 jump_vaddr = exit_pt_n->v.vaddr;
          U64 jump_dest_vaddr = exit_pt_n->v.jump_dest_vaddr;
          B32 jump_dest_vaddr_is_out_of_scope = 1;
          for EachNode(scope_n, Rng1U64Node, scope_voff_rngs.first)
          {
            if(contains_1u64(scope_n->v, d_voff_from_vaddr(module, jump_dest_vaddr)))
            {
              jump_dest_vaddr_is_out_of_scope = 0;
              break;
            }
          }
          if(jump_dest_vaddr_is_out_of_scope)
          {
            D_Trap trap = {D_TrapFlag_EndStepping|D_TrapFlag_IgnoreStackPointerCheck, jump_vaddr};
            d_trap_list_push(arena, &result.traps, &trap);
          }
        }
      }
      else
      {
        result.good_read = 0;
        break;
      }
    }
    
    // rjf: use first unwind frame to generate trap
    if(result.good_read && callstack.concrete_frames_count > 1)
    {
      ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
      U64 vaddr = arch_ip_from_reg_block(arch_info, callstack.concrete_frames[1]->regs);
      D_Trap trap = {D_TrapFlag_EndStepping|D_TrapFlag_IgnoreStackPointerCheck, vaddr};
      d_trap_list_push(arena, &result.traps, &trap);
    }
    else
    {
      result.good_read = 0;
    }
    
    // NOTE(rjf): we always want to support missing line info for "step to exit", because
    // we should always be able to fall back to just using the unwind, so just always
    // mark this bit as a success.
    result.good_line_info = 1;
    access_close(access);
    scratch_end(scratch);
  }
  return result;
}

////////////////////////////////
//~ rjf: Debug Info Lookups

//- rjf: voff -> line info

internal D_LineList
d_lines_from_dbgi_key_path_voff(Arena *arena, DI_Key dbgi_key, String8 dbgi_path, U64 voff)
{
  Temp scratch = scratch_begin(&arena, 1);
  Access *access = access_open();
  RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, 0);
  D_LineList result = {0};
  {
    //- rjf: gather line tables
    typedef struct LineTableNode LineTableNode;
    struct LineTableNode
    {
      LineTableNode *next;
      RDI_ParsedLineTable parsed_line_table;
    };
    LineTableNode start_line_table = {0};
    RDI_Unit *unit = rdi_unit_from_voff(rdi, voff);
    RDI_LineTable *unit_line_table = rdi_line_table_from_unit(rdi, unit);
    rdi_parsed_from_line_table(rdi, unit_line_table, &start_line_table.parsed_line_table);
    LineTableNode *top_line_table = 0;
    RDI_Scope *scope = rdi_scope_from_voff(rdi, voff);
    {
      for(RDI_Scope *s = scope;
          s->inline_site_idx != 0;
          s = rdi_element_from_name_idx(rdi, Scopes, s->parent_scope_idx))
      {
        RDI_InlineSite *inline_site = rdi_element_from_name_idx(rdi, InlineSites, s->inline_site_idx);
        if(inline_site->line_table_idx != 0)
        {
          LineTableNode *n = push_array(scratch.arena, LineTableNode, 1);
          SLLStackPush(top_line_table, n);
          RDI_LineTable *line_table = rdi_element_from_name_idx(rdi, LineTables, inline_site->line_table_idx);
          rdi_parsed_from_line_table(rdi, line_table, &n->parsed_line_table);
        }
      }
    }
    SLLStackPush(top_line_table, &start_line_table);
    
    //- rjf: gather lines in each line table
    Rng1U64 shallowest_voff_range = {0};
    for(LineTableNode *line_table_n = top_line_table; line_table_n != 0; line_table_n = line_table_n->next)
    {
      RDI_ParsedLineTable parsed_line_table = line_table_n->parsed_line_table;
      U64 line_info_idx = rdi_line_info_idx_from_voff(&parsed_line_table, voff);
      if(line_info_idx < parsed_line_table.count)
      {
        RDI_Line *line = &parsed_line_table.lines[line_info_idx];
        RDI_Column *column = (line_info_idx < parsed_line_table.col_count) ? &parsed_line_table.cols[line_info_idx] : 0;
        RDI_SourceFile *file = rdi_element_from_name_idx(rdi, SourceFiles, line->file_idx);
        RDI_SectionKind checksum_section_kind = rdi_section_kind_from_checksum_kind(file->checksum_kind);
        U64 checksum_size = rdi_section_element_size_table[checksum_section_kind];
        U8 *checksum_data = (U8 *)rdi_section_raw_element_from_kind_idx(rdi, checksum_section_kind, file->checksum_idx);
        String8 checksum_value = {0};
        if(file->checksum_idx != 0)
        {
          checksum_value = str8(checksum_data, checksum_size);
        }
        String8List path_parts = {0};
        for(RDI_FilePathNode *fpn = rdi_element_from_name_idx(rdi, FilePathNodes, file->file_path_node_idx);
            fpn != rdi_element_from_name_idx(rdi, FilePathNodes, 0);
            fpn = rdi_element_from_name_idx(rdi, FilePathNodes, fpn->parent_path_node))
        {
          String8 path_part = {0};
          path_part.str = rdi_string_from_idx(rdi, fpn->name_string_idx, &path_part.size);
          str8_list_push_front(scratch.arena, &path_parts, path_part);
        }
        StringJoin join = {0};
        join.sep = str8_lit("/");
        String8 file_normalized_full_path = str8_list_join(arena, &path_parts, &join);
        String8 file_normalized_full_path_absolute = file_normalized_full_path;
        if(dbgi_path.size != 0)
        {
          String8 dbgi_path_folder = str8_chop_last_slash(dbgi_path);
          file_normalized_full_path_absolute = path_absolute_dst_from_relative_dst_src(arena, file_normalized_full_path, dbgi_path_folder);
        }
        D_LineNode *n = push_array(arena, D_LineNode, 1);
        SLLQueuePush(result.first, result.last, n);
        result.count += 1;
        if(line->file_idx != 0 && file_normalized_full_path_absolute.size != 0)
        {
          n->v.file_path = file_normalized_full_path_absolute;
        }
        n->v.pt = txt_pt(line->line_num, column ? column->col_first : 1);
        n->v.voff_range = r1u64(parsed_line_table.voffs[line_info_idx], parsed_line_table.voffs[line_info_idx+1]);
        n->v.checksum_kind = file->checksum_kind;
        n->v.checksum_value = str8_copy(arena, checksum_value);
        n->v.dbgi_key = dbgi_key;
        if(line_table_n == top_line_table)
        {
          shallowest_voff_range = n->v.voff_range;
        }
      }
    }
    
    //- rjf: clamp all lines from all tables by shallowest (most unwound) range
    for(D_LineNode *n = result.first; n != 0; n = n->next)
    {
      n->v.voff_range = intersect_1u64(n->v.voff_range, shallowest_voff_range);
    }
  }
  access_close(access);
  scratch_end(scratch);
  return result;
}

//- rjf: file:line -> line info

// TODO(rjf): this depends on file path maps, needs to move

internal D_LineListArray
d_lines_array_from_dbgi_key_file_path_line_range(Arena *arena, DI_Key dbgi_key, String8 file_path, Rng1S64 line_num_range, U64 max_voffs_per_line)
{
  D_LineListArray array = {0};
  {
    array.count = dim_1s64(line_num_range)+1;
    array.v = push_array(arena, D_LineList, array.count);
    di_key_list_push(arena, &array.dbgi_keys, dbgi_key);
  }
  Temp scratch = scratch_begin(&arena, 1);
  U64 *lines_num_voffs = push_array(scratch.arena, U64, array.count);
  Access *access = access_open();
  String8List overrides = rd_possible_overrides_from_file_path(scratch.arena, file_path);
  for(String8Node *override_n = overrides.first;
      override_n != 0;
      override_n = override_n->next)
  {
    String8 file_path = override_n->string;
    String8 file_path_normalized = rdim_normalized_from_path(scratch.arena, file_path);
    
    // rjf: binary -> rdi
    RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
    
    // rjf: file_path_normalized * rdi -> src_id
    B32 good_src_id = 0;
    U32 src_id = 0;
    if(rdi != &rdi_parsed_nil) ProfScope("file_path_normalized * rdi -> src_id")
    {
      RDI_NameMap *mapptr = rdi_element_from_name_idx(rdi, NameMaps, RDI_NameMapKind_NormalSourcePaths);
      RDI_ParsedNameMap map = {0};
      rdi_parsed_from_name_map(rdi, mapptr, &map);
      RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, file_path_normalized.str, file_path_normalized.size);
      if(node != 0)
      {
        U32 id_count = 0;
        U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
        if(id_count > 0)
        {
          good_src_id = 1;
          src_id = ids[0];
        }
      }
    }
    
    // rjf: good src-id -> look up line info for visible range
    if(good_src_id) ProfScope("good src-id -> look up line info for visible range")
    {
      String8 match_file_path = str8_copy(arena, file_path);
      RDI_SourceFile *src = rdi_element_from_name_idx(rdi, SourceFiles, src_id);
      RDI_SourceLineMap *src_line_map = rdi_element_from_name_idx(rdi, SourceLineMaps, src->source_line_map_idx);
      RDI_ParsedSourceLineMap line_map = {0};
      rdi_parsed_from_source_line_map(rdi, src_line_map, &line_map);
      U64 line_idx = 0;
      for(S64 line_num = line_num_range.min;
          line_num <= line_num_range.max;
          line_num += 1, line_idx += 1)
      {
        D_LineList *list = &array.v[line_idx];
        U32 voff_count = 0;
        U64 *voffs = rdi_line_voffs_from_num(&line_map, u32_from_u64_saturate((U64)line_num), &voff_count);
        if(lines_num_voffs[line_idx] < max_voffs_per_line) ProfScope("iterate voffs (%i)", voff_count) for(U64 idx = 0; idx < voff_count; idx += 1)
        {
          U64 base_voff = voffs[idx];
          U64 unit_idx = rdi_vmap_idx_from_section_kind_voff(rdi, RDI_SectionKind_UnitVMap, base_voff);
          RDI_Unit *unit = rdi_element_from_name_idx(rdi, Units, unit_idx);
          RDI_LineTable *line_table = rdi_element_from_name_idx(rdi, LineTables, unit->line_table_idx);
          RDI_ParsedLineTable unit_line_info = {0};
          rdi_parsed_from_line_table(rdi, line_table, &unit_line_info);
          U64 line_info_idx = rdi_line_info_idx_from_voff(&unit_line_info, base_voff);
          if(unit_line_info.voffs != 0)
          {
            Rng1U64 range = r1u64(base_voff, unit_line_info.voffs[line_info_idx+1]);
            S64 actual_line = (S64)unit_line_info.lines[line_info_idx].line_num;
            D_LineNode *n = push_array(arena, D_LineNode, 1);
            n->v.file_path = match_file_path;
            n->v.voff_range = range;
            n->v.pt.line = (S64)actual_line;
            n->v.pt.column = 1;
            n->v.dbgi_key = dbgi_key;
            SLLQueuePush(list->first, list->last, n);
            list->count += 1;
            lines_num_voffs[line_idx] += 1;
            if(lines_num_voffs[line_idx] >= max_voffs_per_line)
            {
              break;
            }
          }
        }
      }
    }
  }
  access_close(access);
  scratch_end(scratch);
  return array;
}

internal D_LineListArray
d_lines_array_from_file_path_line_range(Arena *arena, String8 file_path, Rng1S64 line_num_range, U64 max_voffs_per_line)
{
  D_LineListArray array = {0};
  {
    array.count = dim_1s64(line_num_range)+1;
    array.v = push_array(arena, D_LineList, array.count);
  }
  Temp scratch = scratch_begin(&arena, 1);
  U64 *lines_num_voffs = push_array(scratch.arena, U64, array.count);
  DI_KeyArray dbgi_keys = di_push_all_loaded_keys(scratch.arena);
  String8List overrides = rd_possible_overrides_from_file_path(scratch.arena, file_path);
  for(String8Node *override_n = overrides.first;
      override_n != 0;
      override_n = override_n->next)
  {
    String8 file_path = override_n->string;
    String8 file_path_normalized = rdim_normalized_from_path(scratch.arena, file_path);
    for EachIndex(idx, dbgi_keys.count)
    {
      Access *access = access_open();
      
      // rjf: binary -> rdi
      DI_Key key = dbgi_keys.v[idx];
      RDI_Parsed *rdi = di_rdi_from_key(access, key, 1, 0);
      
      // rjf: file_path_normalized * rdi -> src_id
      B32 good_src_id = 0;
      U32 src_id = 0;
      if(rdi != &rdi_parsed_nil) ProfScope("file_path_normalized * rdi -> src_id")
      {
        RDI_NameMap *mapptr = rdi_element_from_name_idx(rdi, NameMaps, RDI_NameMapKind_NormalSourcePaths);
        RDI_ParsedNameMap map = {0};
        rdi_parsed_from_name_map(rdi, mapptr, &map);
        RDI_NameMapNode *node = rdi_name_map_lookup(rdi, &map, file_path_normalized.str, file_path_normalized.size);
        if(node != 0)
        {
          U32 id_count = 0;
          U32 *ids = rdi_matches_from_map_node(rdi, node, &id_count);
          if(id_count > 0)
          {
            good_src_id = 1;
            src_id = ids[0];
          }
        }
      }
      
      // rjf: good src-id -> look up line info for visible range
      if(good_src_id) ProfScope("good src-id -> look up line info for visible range")
      {
        RDI_SourceFile *src = rdi_element_from_name_idx(rdi, SourceFiles, src_id);
        RDI_SourceLineMap *src_line_map = rdi_element_from_name_idx(rdi, SourceLineMaps, src->source_line_map_idx);
        RDI_ParsedSourceLineMap line_map = {0};
        rdi_parsed_from_source_line_map(rdi, src_line_map, &line_map);
        U64 line_idx = 0;
        for(S64 line_num = line_num_range.min;
            line_num <= line_num_range.max;
            line_num += 1, line_idx += 1)
        {
          D_LineList *list = &array.v[line_idx];
          U32 voff_count = 0;
          U64 *voffs = rdi_line_voffs_from_num(&line_map, u32_from_u64_saturate((U64)line_num), &voff_count);
          if(lines_num_voffs[line_idx] < 8) ProfScope("iterate voffs (%i)", voff_count) for(U64 idx = 0; idx < voff_count; idx += 1)
          {
            U64 base_voff = voffs[idx];
            U64 unit_idx = rdi_vmap_idx_from_section_kind_voff(rdi, RDI_SectionKind_UnitVMap, base_voff);
            RDI_Unit *unit = rdi_element_from_name_idx(rdi, Units, unit_idx);
            RDI_LineTable *line_table = rdi_element_from_name_idx(rdi, LineTables, unit->line_table_idx);
            RDI_ParsedLineTable unit_line_info = {0};
            rdi_parsed_from_line_table(rdi, line_table, &unit_line_info);
            U64 line_info_idx = rdi_line_info_idx_from_voff(&unit_line_info, base_voff);
            if(unit_line_info.voffs != 0)
            {
              Rng1U64 range = r1u64(base_voff, unit_line_info.voffs[line_info_idx+1]);
              S64 actual_line = (S64)unit_line_info.lines[line_info_idx].line_num;
              D_LineNode *n = push_array(arena, D_LineNode, 1);
              n->v.voff_range = range;
              n->v.pt.line = (S64)actual_line;
              n->v.pt.column = 1;
              n->v.dbgi_key = key;
              SLLQueuePush(list->first, list->last, n);
              list->count += 1;
              lines_num_voffs[line_idx] += 1;
              if(lines_num_voffs[line_idx] >= 8)
              {
                break;
              }
            }
          }
        }
      }
      
      // rjf: good src id -> push to relevant dbgi keys
      if(good_src_id)
      {
        di_key_list_push(arena, &array.dbgi_keys, key);
      }
      
      access_close(access);
    }
  }
  scratch_end(scratch);
  return array;
}

internal D_LineList
d_lines_from_dbgi_key_file_path_line_num(Arena *arena, DI_Key dbgi_key, String8 file_path, S64 line_num, U64 max_voffs_per_line)
{
  D_LineListArray array = d_lines_array_from_dbgi_key_file_path_line_range(arena, dbgi_key, file_path, r1s64(line_num, line_num+1), max_voffs_per_line);
  D_LineList list = {0};
  if(array.count != 0)
  {
    list = array.v[0];
  }
  return list;
}

internal D_LineList
d_lines_from_file_path_line_num(Arena *arena, String8 file_path, S64 line_num, U64 max_voffs_per_line)
{
  D_LineListArray array = d_lines_array_from_file_path_line_range(arena, file_path, r1s64(line_num, line_num+1), max_voffs_per_line);
  D_LineList list = {0};
  if(array.count != 0)
  {
    list = array.v[0];
  }
  return list;
}

////////////////////////////////
//~ rjf: Target Controls

//- rjf: stopped info from the control thread

internal D_Event
d_ctrl_last_stop_event(void)
{
  return d_user_state->ctrl_last_stop_event;
}

////////////////////////////////
//~ rjf: Main State Accessors/Mutators

//- rjf: frame data

internal U64
d_frame_index(void)
{
  return d_user_state->frame_index;
}

//- rjf: control state

internal D_RunKind
d_ctrl_last_run_kind(void)
{
  return d_user_state->ctrl_last_run_kind;
}

internal U64
d_ctrl_last_run_frame_idx(void)
{
  return d_user_state->ctrl_last_run_frame_idx;
}

internal B32
d_ctrl_targets_running(void)
{
  return d_user_state->ctrl_is_running;
}

internal U64
d_stop_count(void)
{
  return d_user_state->stop_count;
}

//- rjf: active entity based queries

internal DI_KeyList
d_push_active_dbgi_key_list(Arena *arena)
{
  DI_KeyList dbgis = {0};
  D_EntityArray modules = d_entity_array_from_kind(D_EntityKind_Module);
  for EachIndex(idx, modules.count)
  {
    D_Entity *module = modules.v[idx];
    DI_Key key = d_dbgi_key_from_module(module);
    di_key_list_push(arena, &dbgis, key);
  }
  return dbgis;
}

//- rjf: per-run caches

internal U64
d_cached_ip_from_thread_frame_idx(D_Entity *thread, U64 frame_idx)
{
  U64 result = 0;
  if(frame_idx == 0)
  {
    result = d_cached_ip_from_thread(thread->handle);
  }
  else
  {
    Access *access = access_open();
    D_CallStack callstack = d_call_stack_from_thread(access, thread->handle, 1, 0);
    if(callstack.frames_count != 0)
    {
      ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
      result = arch_ip_from_reg_block(arch_info, callstack.frames[frame_idx%callstack.frames_count].regs);
    }
    access_close(access);
  }
  return result;
}

internal U64
d_cached_cfa_from_thread_frame_idx(D_Entity *thread, U64 frame_idx)
{
  U64 cfa = 0;
  Access *access = access_open();
  D_CallStack callstack = d_call_stack_from_thread(access, thread->handle, 1, 0);
  if(callstack.frames_count != 0)
  {
    cfa = callstack.frames[frame_idx%callstack.frames_count].cfa;
  }
  access_close(access);
  return cfa;
}

internal U64
d_cached_ip_from_thread_unwind(D_Entity *thread, U64 unwind_count)
{
  U64 result = 0;
  if(unwind_count == 0)
  {
    result = d_cached_ip_from_thread(thread->handle);
  }
  else
  {
    Access *access = access_open();
    D_CallStack callstack = d_call_stack_from_thread(access, thread->handle, 1, 0);
    if(callstack.concrete_frames_count != 0)
    {
      ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
      result = arch_ip_from_reg_block(arch_info, callstack.concrete_frames[unwind_count%callstack.concrete_frames_count]->regs);
    }
    access_close(access);
  }
  return result;
}

internal U64
d_cached_cfa_from_thread_unwind(D_Entity *thread, U64 unwind_count)
{
  U64 cfa = 0;
  Access *access = access_open();
  D_CallStack callstack = d_call_stack_from_thread(access, thread->handle, 1, 0);
  if(callstack.concrete_frames_count != 0)
  {
    cfa = callstack.concrete_frames[unwind_count%callstack.concrete_frames_count]->cfa;
  }
  access_close(access);
  return cfa;
}

internal E_String2NumMap *
d_cached_locals_map_from_dbgi_key_voff(DI_Key dbgi_key, U64 voff)
{
  ProfBeginFunction();
  E_String2NumMap *map = &e_string2num_map_nil;
  for(U64 cache_idx = 0; cache_idx < ArrayCount(d_user_state->locals_caches); cache_idx += 1)
  {
    D_RunLocalsCache *cache = &d_user_state->locals_caches[(d_user_state->locals_cache_gen+cache_idx)%ArrayCount(d_user_state->locals_caches)];
    if(cache_idx == 0 && cache->table_size == 0)
    {
      cache->table_size = 256;
      cache->table = push_array(cache->arena, D_RunLocalsCacheSlot, cache->table_size);
    }
    else if(cache->table_size == 0)
    {
      break;
    }
    U64 hash = u64_hash_from_str8(str8_struct(&dbgi_key));
    U64 slot_idx = hash % cache->table_size;
    D_RunLocalsCacheSlot *slot = &cache->table[slot_idx];
    D_RunLocalsCacheNode *node = 0;
    for(D_RunLocalsCacheNode *n = slot->first; n != 0; n = n->hash_next)
    {
      if(di_key_match(n->dbgi_key, dbgi_key) && n->voff == voff)
      {
        node = n;
        break;
      }
    }
    if(node == 0)
    {
      Access *access = access_open();
      RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, 0);
      E_String2NumMap *map = e_push_locals_map_from_rdi_voff(cache->arena, rdi, voff);
      if(map->slots_count != 0)
      {
        node = push_array(cache->arena, D_RunLocalsCacheNode, 1);
        node->dbgi_key = dbgi_key;
        node->voff = voff;
        node->locals_map = map;
        SLLQueuePush_N(slot->first, slot->last, node, hash_next);
      }
      access_close(access);
    }
    if(node != 0 && node->locals_map->slots_count != 0)
    {
      map = node->locals_map;
      break;
    }
  }
  ProfEnd();
  return map;
}

internal E_String2NumMap *
d_cached_member_map_from_dbgi_key_voff(DI_Key dbgi_key, U64 voff)
{
  ProfBeginFunction();
  E_String2NumMap *map = &e_string2num_map_nil;
  for(U64 cache_idx = 0; cache_idx < ArrayCount(d_user_state->member_caches); cache_idx += 1)
  {
    D_RunLocalsCache *cache = &d_user_state->member_caches[(d_user_state->member_cache_gen+cache_idx)%ArrayCount(d_user_state->member_caches)];
    if(cache_idx == 0 && cache->table_size == 0)
    {
      cache->table_size = 256;
      cache->table = push_array(cache->arena, D_RunLocalsCacheSlot, cache->table_size);
    }
    else if(cache->table_size == 0)
    {
      break;
    }
    U64 hash = u64_hash_from_str8(str8_struct(&dbgi_key));
    U64 slot_idx = hash % cache->table_size;
    D_RunLocalsCacheSlot *slot = &cache->table[slot_idx];
    D_RunLocalsCacheNode *node = 0;
    for(D_RunLocalsCacheNode *n = slot->first; n != 0; n = n->hash_next)
    {
      if(di_key_match(n->dbgi_key, dbgi_key) && n->voff == voff)
      {
        node = n;
        break;
      }
    }
    if(node == 0)
    {
      Access *access = access_open();
      RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, 0);
      E_String2NumMap *map = e_push_member_map_from_rdi_voff(cache->arena, rdi, voff);
      if(map->slots_count != 0)
      {
        node = push_array(cache->arena, D_RunLocalsCacheNode, 1);
        node->dbgi_key = dbgi_key;
        node->voff = voff;
        node->locals_map = map;
        SLLQueuePush_N(slot->first, slot->last, node, hash_next);
      }
      access_close(access);
    }
    if(node != 0 && node->locals_map->slots_count != 0)
    {
      map = node->locals_map;
      break;
    }
  }
  ProfEnd();
  return map;
}

//- rjf: top-level command dispatch

internal void
d_push_cmd(D_CmdKind kind, D_CmdParams *params)
{
  d_cmd_list_push_new(d_user_state->cmds_arena, &d_user_state->cmds, kind, params);
}

//- rjf: command iteration

internal B32
d_next_cmd(D_Cmd **cmd)
{
  D_CmdNode *start_node = d_user_state->cmds.first;
  if(cmd[0] != 0)
  {
    start_node = CastFromMember(D_CmdNode, cmd, cmd[0]);
    start_node = start_node->next;
  }
  cmd[0] = 0;
  if(start_node != 0)
  {
    cmd[0] = &start_node->cmd;
  }
  return !!cmd[0];
}

////////////////////////////////
//~ rjf: Main Layer Top-Level Calls

internal D_EventList
d_tick(Arena *arena, D_TargetArray *targets, D_BreakpointArray *breakpoints, D_PathMapArray *path_maps, D_Handle selected_thread, U64 exception_code_filters[(D_ExceptionCodeKind_COUNT+63)/64], B32 auto_download_debug_info)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(&arena, 1);
  d_user_state->frame_index += 1;
  
  //////////////////////////////
  //- rjf: sync with ctrl thread
  //
  D_EventList events = {0};
  ProfScope("sync with ctrl thread")
  {
    //- rjf: grab next reggen/memgen
    U64 new_mem_gen = d_mem_gen();
    U64 new_reg_gen = d_reg_gen();
    
    //- rjf: consume & process events
    events = d_c2u_pop_events(arena);
    d_entity_store_apply_events(d_user_state->ctrl_entity_store, &events);
    for(D_EventNode *event_n = events.first;
        event_n != 0;
        event_n = event_n->next)
    {
      D_Event *event = &event_n->v;
      log_infof("ctrl_event:\n{\n");
      log_infof("kind: \"%S\"\n", d_string_from_event_kind(event->kind));
      log_infof("os_id: %u\n", event->os_id);
      switch(event->kind)
      {
        default:{}break;
        
        case D_EventKind_Error:
        {
          log_user_error(event->string);
        }break;
        
        case D_EventKind_Started:
        {
          d_user_state->ctrl_is_running = 1;
          d_user_state->ctrl_thread_run_state = 1;
        }break;
        
        case D_EventKind_Stopped:
        {
          d_user_state->stop_count += 1;
          d_user_state->ctrl_is_running = 0;
          d_user_state->ctrl_thread_run_state = 0;
          d_user_state->ctrl_soft_halt_issued = 0;
          
          // rjf: exception or unexpected trap -> push error
          if(event->cause == D_EventCause_InterruptedByException ||
             event->cause == D_EventCause_InterruptedByTrap)
          {
            log_user_error(str8_zero());
          }
          
          // rjf: gather stop info
          {
            arena_clear(d_user_state->ctrl_stop_arena);
            MemoryCopyStruct(&d_user_state->ctrl_last_stop_event, event);
            d_user_state->ctrl_last_stop_event.string = str8_copy(d_user_state->ctrl_stop_arena, d_user_state->ctrl_last_stop_event.string);
          }
        }break;
        
        case D_EventKind_Status:
        {
          arena_clear(d_user_state->last_ctrl_status_arena);
          d_user_state->last_ctrl_status = str8_copy(d_user_state->last_ctrl_status_arena, event->string);
        }break;
      }
      log_infof("}\n\n");
    }
    
    //- rjf: clear locals cache
    if(d_user_state->locals_cache_reggen_idx != new_reg_gen &&
       !d_ctrl_targets_running())
    {
      d_user_state->locals_cache_gen += 1;
      D_RunLocalsCache *cache = &d_user_state->locals_caches[d_user_state->locals_cache_gen%ArrayCount(d_user_state->locals_caches)];
      arena_clear(cache->arena);
      cache->table_size = 0;
      cache->table = 0;
      d_user_state->locals_cache_reggen_idx = new_reg_gen;
    }
    
    //- rjf: clear members cache
    if(d_user_state->member_cache_reggen_idx != new_reg_gen &&
       !d_ctrl_targets_running())
    {
      d_user_state->member_cache_gen += 1;
      D_RunLocalsCache *cache = &d_user_state->member_caches[d_user_state->member_cache_gen%ArrayCount(d_user_state->member_caches)];
      arena_clear(cache->arena);
      cache->table_size = 0;
      cache->table = 0;
      d_user_state->member_cache_reggen_idx = new_reg_gen;
    }
  }
  
  //////////////////////////////
  //- rjf: hash ctrl parameterization state
  //
  U128 ctrl_param_state_hash = {0};
  {
    // rjf: build data strings of all param data
    String8List strings = {0};
    {
      str8_list_push(scratch.arena, &strings, str8_struct(&selected_thread));
      D_EntityArray threads = d_entity_array_from_kind(D_EntityKind_Thread);
      for EachIndex(idx, threads.count)
      {
        D_Entity *thread = threads.v[idx];
        if(thread->is_frozen)
        {
          str8_list_push(scratch.arena, &strings, str8_struct(&thread->handle.server_id));
          str8_list_push(scratch.arena, &strings, str8_struct(&thread->handle.controller_kind));
          str8_list_push(scratch.arena, &strings, str8_struct(&thread->os_id));
          str8_list_push(scratch.arena, &strings, str8_struct(&thread->is_frozen));
        }
      }
      for(U64 idx = 0; idx < breakpoints->count; idx += 1)
      {
        D_Breakpoint *bp = &breakpoints->v[idx];
        str8_list_push(scratch.arena, &strings, str8_struct(&bp->flags));
        str8_list_push(scratch.arena, &strings, bp->file_path);
        str8_list_push(scratch.arena, &strings, str8_struct(&bp->pt));
        str8_list_push(scratch.arena, &strings, bp->vaddr_expr);
        str8_list_push(scratch.arena, &strings, bp->condition);
        str8_list_push(scratch.arena, &strings, str8_struct(&bp->size));
      }
    }
    
    // rjf: join & hash to produce result
    String8 string = str8_list_join(scratch.arena, &strings, 0);
    ctrl_param_state_hash = u128_hash_from_str8(string);
  }
  
  //////////////////////////////
  //- rjf: if ctrl thread is running, and our ctrl parameterization
  // state hash has changed since the last run, we should soft-
  // halt-refresh to inform the ctrl thread about the updated
  // state
  //
  if(d_ctrl_targets_running() && !u128_match(ctrl_param_state_hash, d_user_state->ctrl_last_run_param_state_hash))
  {
    d_cmd(D_CmdKind_SoftHaltRefresh);
  }
  
  //////////////////////////////
  //- rjf: process top-level commands
  //
  D_CmdList deferred_cmds = {0};
  D_MsgList ctrl_msgs = {0};
  ProfScope("process top-level commands")
  {
    D_BreakpointArray run_extra_bps = {0};
    for(D_Cmd *cmd = 0; d_next_cmd(&cmd);)
    {
      // rjf: unpack command
      D_CmdParams *params = &cmd->params;
      
      // rjf: prep ctrl running arguments
      B32 need_run = 0;
      D_RunKind run_kind = D_RunKind_Run;
      D_Entity *run_thread = &d_entity_nil;
      D_RunFlags run_flags = 0;
      D_TrapList run_traps = {0};
      
      // rjf: process command
      switch(cmd->kind)
      {
        default:{}break;
        
        //- rjf: low-level target control operations
        case D_CmdKind_LaunchAndRun:
        case D_CmdKind_LaunchAndStepInto:
        {
          // rjf: get list of targets to launch
          D_TargetArray *targets_to_launch = &params->targets;
          
          // rjf: no targets => assume all active targets
          if(targets_to_launch->count == 0)
          {
            targets_to_launch = targets;
          }
          
          // rjf: launch
          if(targets_to_launch->count != 0)
          {
            for(U64 idx = 0; idx < targets_to_launch->count; idx += 1)
            {
              // rjf: unpack target
              D_Target *target = &targets_to_launch->v[idx];
              String8 exe                     = str8_skip_chop_whitespace(target->exe);
              String8 args                    = str8_skip_chop_whitespace(target->args);
              String8 working_directory       = str8_skip_chop_whitespace(target->working_directory);
              String8 custom_entry_point_name = str8_skip_chop_whitespace(target->custom_entry_point_name);
              String8 stdout_path             = str8_skip_chop_whitespace(target->stdout_path);
              String8 stderr_path             = str8_skip_chop_whitespace(target->stderr_path);
              String8 stdin_path              = str8_skip_chop_whitespace(target->stdin_path);
              String8 remote_address          = str8_skip_chop_whitespace(target->remote_address);
              String8List env                 = target->env;
              if(working_directory.size == 0)
              {
                working_directory = get_current_path(scratch.arena);
              }
              
              // rjf: build launch options
              String8List cmdln_strings = {0};
              {
                str8_list_push(scratch.arena, &cmdln_strings, exe);
                {
                  U64 start_split_idx = 0;
                  B32 quoted = 0;
                  for(U64 idx = 0; idx <= args.size; idx += 1)
                  {
                    U8 byte = idx < args.size ? args.str[idx] : 0;
                    if(byte == '"')
                    {
                      quoted ^= 1;
                    }
                    B32 splitter_found = (!quoted && (byte == 0 || char_is_space(byte)));
                    if(splitter_found)
                    {
                      String8 string = str8_substr(args, r1u64(start_split_idx, idx));
                      if(string.size > 0)
                      {
                        str8_list_push(scratch.arena, &cmdln_strings, string);
                      }
                      start_split_idx = idx+1;
                    }
                  }
                }
              }
              
              // rjf: push message to launch
              {
                D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
                msg->msg_id = target->msg_id;
                msg->kind = D_MsgKind_Launch;
                msg->address = str8_copy(scratch.arena, remote_address);
                msg->path = str8_copy(scratch.arena, working_directory);
                msg->cmd_line_string_list = str8_list_copy(scratch.arena, &cmdln_strings);
                msg->stdout_path = str8_copy(scratch.arena, stdout_path);
                msg->stderr_path = str8_copy(scratch.arena, stderr_path);
                msg->stdin_path = str8_copy(scratch.arena, stdin_path);
                msg->debug_subprocesses = target->debug_subprocesses;
                msg->deploy = target->deploy;
                msg->env_inherit = 1;
                MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
                msg->auto_download_debug_info = auto_download_debug_info;
                str8_list_push(scratch.arena, &msg->entry_points, custom_entry_point_name);
                msg->env_string_list = env;
              }
            }
            
            // rjf: run
            need_run = 1;
            run_kind = D_RunKind_Run;
            run_thread = &d_entity_nil;
            run_flags = (cmd->kind == D_CmdKind_LaunchAndStepInto) ? D_RunFlag_StopOnEntryPoint : 0;
          }
          
          // rjf: no targets -> error
          if(targets_to_launch->count == 0)
          {
            log_user_error(s("No active targets exist; cannot launch. You must select a target first."));
          }
        }break;
        case D_CmdKind_Kill:
        {
          D_Entity *process = d_entity_from_handle(params->process);
          if(process == &d_entity_nil)
          {
            log_user_error(s("Cannot kill; no process was specified."));
          }
          else
          {
            D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
            msg->kind = D_MsgKind_Kill;
            msg->exit_code = 1;
            msg->entity = process->handle;
            MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
            msg->auto_download_debug_info = auto_download_debug_info;
          }
        }break;
        case D_CmdKind_KillAll:
        {
          D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
          msg->kind = D_MsgKind_KillAll;
          msg->exit_code = 1;
          MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
          msg->auto_download_debug_info = auto_download_debug_info;
        }break;
        case D_CmdKind_Detach:
        {
          D_Entity *process = d_entity_from_handle(params->process);
          if(process == &d_entity_nil)
          {
            log_user_error(s("Cannot detach; no process specified."));
          }
          else
          {
            D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
            msg->kind   = D_MsgKind_Detach;
            msg->entity = process->handle;
            MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
            msg->auto_download_debug_info = auto_download_debug_info;
          }
        }break;
        case D_CmdKind_Continue:
        {
          B32 good_to_run = 0;
          B32 any_non_dump_threads = 0;
          D_EntityArray threads = d_entity_array_from_kind(D_EntityKind_Thread);
          if(threads.count > 0)
          {
            for EachIndex(idx, threads.count)
            {
              D_Entity *thread = threads.v[idx];
              if(threads.v[idx]->handle.controller_kind != D_ControllerKind_Dump)
              {
                any_non_dump_threads = 1;
              }
              if(!thread->is_frozen)
              {
                good_to_run = 1;
                break;
              }
            }
            if(!any_non_dump_threads)
            {
              log_user_error(s("Cannot run with only dump file threads."));
            }
            else if(good_to_run)
            {
              need_run = 1;
              run_kind = D_RunKind_Run;
              run_thread = d_entity_from_handle(params->thread);
            }
            else
            {
              log_user_error(s("Cannot run with all threads frozen."));
            }
          }
          else
          {
            log_user_error(s("Cannot run with no attached processes."));
          }
        }break;
        case D_CmdKind_StepIntoInst:
        case D_CmdKind_StepOverInst:
        case D_CmdKind_StepIntoLine:
        case D_CmdKind_StepOverLine:
        case D_CmdKind_StepOut:
        case D_CmdKind_StepToExit:
        {
          D_Entity *thread = d_entity_from_handle(params->thread);
          if(thread == &d_entity_nil)
          {
            log_user_error(s("Must have a selected thread to step."));
          }
          else if(thread->handle.controller_kind == D_ControllerKind_Dump)
          {
            log_user_error(s("Cannot step a thread from a dump file."));
          }
          else if(d_ctrl_targets_running())
          {
            if(d_ctrl_last_run_kind() == D_RunKind_Run)
            {
              log_user_error(s("Must halt before stepping."));
            }
          }
          else if(thread->is_frozen)
          {
            log_user_error(s("Must thaw selected thread before stepping."));
          }
          else
          {
            D_TrapNet trap_net = {0};
            switch(cmd->kind)
            {
              default: break;
              case D_CmdKind_StepIntoInst: {trap_net.good_read = 1;}break;
              case D_CmdKind_StepOverInst: {trap_net = d_trap_net_from_thread__step_over_inst(scratch.arena, thread);}break;
              case D_CmdKind_StepIntoLine: {trap_net = d_trap_net_from_thread__step_into_line(scratch.arena, thread);}break;
              case D_CmdKind_StepOverLine: {trap_net = d_trap_net_from_thread__step_over_line(scratch.arena, thread);}break;
              case D_CmdKind_StepOut:      {trap_net = d_trap_net_from_thread__step_out_scope(scratch.arena, thread);}break;
              case D_CmdKind_StepToExit:   {trap_net = d_trap_net_from_thread__step_to_exit(scratch.arena, thread);}break;
            }
            B32 good_trap_net = (trap_net.good_read || !trap_net.good_line_info);
            if(good_trap_net && trap_net.traps.count != 0)
            {
              need_run   = 1;
              run_kind   = D_RunKind_Step;
              run_thread = thread;
              run_flags  = 0;
              run_traps  = trap_net.traps;
            }
            else if(good_trap_net && trap_net.traps.count == 0)
            {
              need_run   = 1;
              run_kind   = D_RunKind_SingleStep;
              run_thread = thread;
              run_flags  = 0;
              run_traps  = trap_net.traps;
            }
            else if(!good_trap_net && params->retry_idx < 100)
            {
              D_CmdParams params_copy = *params;
              params_copy.retry_idx += 1;
              d_cmd_list_push_new(scratch.arena, &deferred_cmds, cmd->kind, &params_copy);
            }
            else if(!good_trap_net)
            {
              log_user_error(s("Could not successfully step."));
            }
          }
        }break;
        case D_CmdKind_Halt:
        if(d_ctrl_targets_running())
        {
          d_halt();
        }break;
        case D_CmdKind_SoftHaltRefresh:
        if(d_ctrl_targets_running())
        {
          need_run   = 1;
          run_kind   = d_user_state->ctrl_last_run_kind;
          run_thread = d_entity_from_handle(selected_thread);
          run_flags  = d_user_state->ctrl_last_run_flags;
          run_traps  = d_user_state->ctrl_last_run_traps;
        }break;
        case D_CmdKind_SetThreadIP:
        {
          D_Entity *thread = d_entity_from_handle(params->thread);
          if(thread->handle.controller_kind == D_ControllerKind_Dump)
          {
            log_user_error(s("Cannot write register values to dump file threads."));
          }
          else
          {
            ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
            U64 vaddr = params->vaddr;
            void *block = d_cached_reg_block_from_thread(scratch.arena, thread->handle);
            arch_reg_block_write_ip(arch_info, block, vaddr);
            B32 result = d_thread_write_reg_block(thread->handle, block);
            (void)result;
          }
        }break;
        
        //- rjf: high-level composite target control operations
        case D_CmdKind_RunToLine:
        {
          run_extra_bps.count = 1;
          run_extra_bps.v = push_array(scratch.arena, D_Breakpoint, 1);
          if(params->file_path.size != 0)
          {
            run_extra_bps.v[0].file_path = params->file_path;
            run_extra_bps.v[0].pt        = txt_pt((S64)params->line_num, (S64)params->column_num);
          }
          else if(params->vaddr != 0)
          {
            run_extra_bps.v[0].vaddr_expr = str8f(scratch.arena, "0x%I64x", params->vaddr);
          }
          run_extra_bps.v[0].flags |= D_BreakpointFlag_BreakSelectedThreadOnly;
          d_cmd(D_CmdKind_Run, .server = params->server, .process = params->process, .thread = params->thread);
        }break;
        case D_CmdKind_RunToName:
        {
          run_extra_bps.count = 1;
          run_extra_bps.v = push_array(scratch.arena, D_Breakpoint, 1);
          run_extra_bps.v[0].vaddr_expr = str8_copy(scratch.arena, params->string);
          d_cmd(D_CmdKind_Run, .server = params->server, .process = params->process, .thread = params->thread);
        }break;
        case D_CmdKind_Run:
        {
          D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
          if(processes.count != 0)
          {
            d_cmd(D_CmdKind_Continue, .server = params->server, .process = params->process, .thread = params->thread);
          }
          else if(!d_ctrl_targets_running())
          {
            d_cmd(D_CmdKind_LaunchAndRun);
          }
        }break;
        case D_CmdKind_Restart:
        {
          D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
          if(processes.count != 0)
          {
            d_cmd(D_CmdKind_KillAll);
          }
          d_cmd(D_CmdKind_LaunchAndRun);
        }break;
        case D_CmdKind_StepInto:
        case D_CmdKind_StepOver:
        {
          D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
          if(processes.count != 0)
          {
            D_CmdKind step_cmd_kind = (cmd->kind == D_CmdKind_StepInto
                                       ? D_CmdKind_StepIntoLine
                                       : D_CmdKind_StepOverLine);
            B32 prefer_disasm = params->prefer_disasm;
            if(prefer_disasm)
            {
              step_cmd_kind = (cmd->kind == D_CmdKind_StepInto
                               ? D_CmdKind_StepIntoInst
                               : D_CmdKind_StepOverInst);
            }
            d_cmd(step_cmd_kind, .thread = params->thread);
          }
          else if(!d_ctrl_targets_running())
          {
            d_cmd(D_CmdKind_LaunchAndStepInto, .targets = *targets);
          }
        }break;
        
        //- rjf: debug control context management operations
        case D_CmdKind_FreezeThread:
        case D_CmdKind_ThawThread:
        case D_CmdKind_FreezeProcess:
        case D_CmdKind_ThawProcess:
        case D_CmdKind_FreezeServer:
        case D_CmdKind_ThawServer:
        {
          D_CmdKind disptch_kind = ((cmd->kind == D_CmdKind_FreezeThread ||
                                     cmd->kind == D_CmdKind_FreezeProcess ||
                                     cmd->kind == D_CmdKind_FreezeServer)
                                    ? D_CmdKind_FreezeEntity
                                    : D_CmdKind_ThawEntity);
          d_push_cmd(disptch_kind, params);
        }break;
        case D_CmdKind_FreezeLocalServer:
        {
          D_ServerID server_id = D_ServerID_LocalHost;
          d_cmd(D_CmdKind_FreezeServer, .entity = d_handle_from_dmn(server_id, dmn_handle_zero()));
        }break;
        case D_CmdKind_ThawLocalServer:
        {
          D_ServerID server_id = D_ServerID_LocalHost;
          d_cmd(D_CmdKind_ThawServer, .entity = d_handle_from_dmn(server_id, dmn_handle_zero()));
        }break;
        case D_CmdKind_FreezeEntity:
        case D_CmdKind_ThawEntity:
        {
          B32 should_freeze = (cmd->kind == D_CmdKind_FreezeEntity);
          D_Entity *root = d_entity_from_handle(params->entity);
          for(D_Entity *e = root; e != &d_entity_nil; e = d_entity_rec_depth_first_pre(e, root).next)
          {
            if(e->kind == D_EntityKind_Thread)
            {
              e->is_frozen = should_freeze;
              D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
              msg->kind   = (should_freeze ? D_MsgKind_FreezeThread : D_MsgKind_ThawThread);
              msg->entity = e->handle;
              MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
              msg->auto_download_debug_info = auto_download_debug_info;
            }
          }
          if(d_ctrl_targets_running())
          {
            need_run   = 1;
            run_kind   = d_user_state->ctrl_last_run_kind;
            run_thread = d_entity_from_handle(selected_thread);
            run_flags  = d_user_state->ctrl_last_run_flags;
            run_traps  = d_user_state->ctrl_last_run_traps;
          }
        }break;
        
        //- rjf: entity decoration
        case D_CmdKind_SetEntityColor:
        {
          D_Entity *entity = d_entity_from_handle(params->entity);
          entity->rgba = params->rgba;
        }break;
        case D_CmdKind_SetEntityName:
        {
          D_Entity *entity = d_entity_from_handle(params->entity);
          d_entity_equip_string(d_user_state->ctrl_entity_store, entity, params->string);
        }break;
        
        //- rjf: modules
        case D_CmdKind_DownloadModuleDebugInfo:
        {
          Access *access = access_open();
          D_ModuleInfo *info = d_info_from_module(access, params->entity);
          String8 symbol_server_local_cache_path = smsv_local_debug_info_path_from_key(scratch.arena, info->dbg_name, info->dbg_guid, info->dbg_age);
          smsv_fill_local_path(symbol_server_local_cache_path);
          D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
          msg->kind = D_MsgKind_SetModuleDebugInfoPath;
          msg->entity = params->entity;
          msg->path = symbol_server_local_cache_path;
          MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
          msg->auto_download_debug_info = auto_download_debug_info;
          access_close(access);
        }break;
        
        //- rjf: attaching
        case D_CmdKind_Attach:
        {
          U32 pid = params->pid;
          if(pid != 0)
          {
            D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
            msg->kind  = D_MsgKind_Attach;
            msg->os_id = pid;
            MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
            msg->auto_download_debug_info = auto_download_debug_info;
          }
        }break;
        
        //- rjf: opening crash dumps
        case D_CmdKind_OpenCrashDump:
        {
          String8 file_path = params->file_path;
          D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
          msg->kind      = D_MsgKind_OpenCrashDump;
          msg->path      = str8_copy(scratch.arena, file_path);
          MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
          msg->auto_download_debug_info = auto_download_debug_info;
        }break;
        
        //- rjf: opening/closing remote debuggers
        case D_CmdKind_OpenRemoteServer:
        {
          D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
          msg->kind      = D_MsgKind_OpenRemoteServer;
          msg->address   = str8_copy(scratch.arena, params->string);
          MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
          msg->auto_download_debug_info = auto_download_debug_info;
        }break;
        case D_CmdKind_CloseRemoteServer:
        {
          D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
          msg->kind      = D_MsgKind_CloseRemoteServer;
          msg->entity    = params->entity;
          MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
          msg->auto_download_debug_info = auto_download_debug_info;
        }break;
      }
      
      // rjf: do run if needed
      if(need_run)
      {
        // rjf: compute hash of all run-parameterization entities, store
        {
          d_user_state->ctrl_last_run_param_state_hash = ctrl_param_state_hash;
        }
        
        // rjf: push & fill run message
        D_Msg *msg = d_msg_list_push(scratch.arena, &ctrl_msgs);
        {
          D_Entity *process = d_entity_ancestor_from_kind(run_thread, D_EntityKind_Process);
          msg->kind = (run_kind == D_RunKind_Run || run_kind == D_RunKind_Step) ? D_MsgKind_Run : D_MsgKind_SingleStep;
          msg->run_flags  = run_flags;
          msg->entity     = run_thread->handle;
          msg->parent     = process->handle;
          MemoryCopyArray(msg->exception_code_filters, exception_code_filters);
          msg->auto_download_debug_info = auto_download_debug_info;
          MemoryCopyStruct(&msg->traps, &run_traps);
          D_BreakpointArray *bp_batches[] =
          {
            breakpoints,
            &run_extra_bps,
          };
          for(U64 batch_idx = 0; batch_idx < ArrayCount(bp_batches); batch_idx += 1)
          {
            D_BreakpointArray *batch_breakpoints = bp_batches[batch_idx];
            for(U64 idx = 0; idx < batch_breakpoints->count; idx += 1)
            {
              // rjf: unpack user breakpoint entity
              D_Breakpoint *bp = &batch_breakpoints->v[idx];
              
              // rjf: textual location -> add breakpoints for all possible override locations
              if(bp->file_path.size != 0 && bp->pt.line != 0)
              {
                String8List overrides = d_possible_path_overrides_from_maps_path(scratch.arena, path_maps, bp->file_path);
                for(String8Node *n = overrides.first; n != 0; n = n->next)
                {
                  D_Breakpoint dst_bp = {0};
                  MemoryCopyStruct(&dst_bp, bp);
                  dst_bp.file_path = n->string;
                  d_breakpoint_list_push(scratch.arena, &msg->user_bps, &dst_bp);
                }
              }
              
              // rjf: all other cases - just copy the breakpoint info
              else
              {
                d_breakpoint_list_push(scratch.arena, &msg->user_bps, bp);
              }
            }
          }
        }
        
        // rjf: copy run traps to scratch (needed, if run_traps can be `d_user_state->ctrl_last_run_traps`)
        D_TrapList run_traps_copy = d_trap_list_copy(scratch.arena, &run_traps);
        D_BreakpointArray run_extra_bps_copy = d_breakpoint_array_copy(scratch.arena, &run_extra_bps);
        
        // rjf: store last run info
        arena_clear(d_user_state->ctrl_last_run_arena);
        d_user_state->ctrl_last_run_kind              = run_kind;
        d_user_state->ctrl_last_run_frame_idx         = d_frame_index();
        d_user_state->ctrl_last_run_flags             = run_flags;
        d_user_state->ctrl_last_run_traps             = d_trap_list_copy(d_user_state->ctrl_last_run_arena, &run_traps_copy);
        d_user_state->ctrl_last_run_extra_bps         = d_breakpoint_array_copy(d_user_state->ctrl_last_run_arena, &run_extra_bps_copy);
        d_user_state->ctrl_is_running                 = 1;
      }
    }
  }
  
  //////////////////////////////
  //- rjf: clear command batch
  //
  {
    arena_clear(d_user_state->cmds_arena);
    MemoryZeroStruct(&d_user_state->cmds);
  }
  
  //////////////////////////////
  //- rjf: push deferred commands
  //
  for EachNode(n, D_CmdNode, deferred_cmds.first)
  {
    d_cmd_list_push_new(d_user_state->cmds_arena, &d_user_state->cmds, n->cmd.kind, &n->cmd.params);
  }
  
  //////////////////////////////
  //- rjf: push new control messages to queue - try to send queue to control,
  // clear queue if successful (if not, we'll just keep them around until
  // the next tick)
  //
  {
    D_MsgList msgs_copy = d_msg_list_deep_copy(d_user_state->ctrl_msg_arena, &ctrl_msgs);
    d_msg_list_concat_in_place(&d_user_state->ctrl_msgs, &msgs_copy);
    if(d_user_state->ctrl_msgs.count != 0)
    {
      if(!d_user_state->ctrl_soft_halt_issued && d_user_state->ctrl_thread_run_state)
      {
        d_user_state->ctrl_soft_halt_issued = 1;
        d_halt();
      }
      if(d_u2c_push_msgs(&d_user_state->ctrl_msgs, now_time_us()+100))
      {
        MemoryZeroStruct(&d_user_state->ctrl_msgs);
        arena_clear(d_user_state->ctrl_msg_arena);
      }
    }
  }
  
  ProfEnd();
  scratch_end(scratch);
  return events;
}
