// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#undef LAYER_COLOR
#define LAYER_COLOR 0xf0a215ff

////////////////////////////////
//~ rjf: Generated Code

#include "generated/raddbg.meta.c"

////////////////////////////////
//~ rjf: Registers Type Functions

internal void
rd_regs_copy_contents(Arena *arena, RD_Regs *dst, RD_Regs *src)
{
  MemoryCopyStruct(dst, src);
  dst->cfg_list    = cfg_id_list_copy(arena, &src->cfg_list);
  dst->file_path   = push_str8_copy(arena, src->file_path);
  dst->lines       = d_line_list_copy(arena, &src->lines);
  dst->expr        = push_str8_copy(arena, src->expr);
  dst->string      = push_str8_copy(arena, src->string);
  dst->cmd_name    = push_str8_copy(arena, src->cmd_name);
  if(dst->cfg_list.count == 0 && dst->cfg != 0)
  {
    cfg_id_list_push(arena, &dst->cfg_list, dst->cfg);
  }
}

internal RD_Regs *
rd_regs_copy(Arena *arena, RD_Regs *src)
{
  RD_Regs *dst = push_array(arena, RD_Regs, 1);
  rd_regs_copy_contents(arena, dst, src);
  return dst;
}

////////////////////////////////
//~ rjf: Commands Type Functions

internal void
rd_cmd_list_push_new(Arena *arena, RD_CmdList *cmds, String8 name, RD_Regs *regs)
{
  RD_CmdNode *n = push_array(arena, RD_CmdNode, 1);
  n->cmd.name = push_str8_copy(arena, name);
  n->cmd.regs = rd_regs_copy(arena, regs);
  DLLPushBack(cmds->first, cmds->last, n);
  cmds->count += 1;
}

////////////////////////////////
//~ rjf: View UI Rule Functions

internal RD_ViewUIRuleMap *
rd_view_ui_rule_map_make(Arena *arena, U64 slots_count)
{
  RD_ViewUIRuleMap *map = push_array(arena, RD_ViewUIRuleMap, 1);
  map->slots_count = slots_count;
  map->slots = push_array(arena, RD_ViewUIRuleSlot, map->slots_count);
  return map;
}

internal void
rd_view_ui_rule_map_insert(Arena *arena, RD_ViewUIRuleMap *map, String8 string, RD_ViewUIFunctionType *ui)
{
  U64 hash = d_hash_from_string(string);
  U64 slot_idx = hash%map->slots_count;
  RD_ViewUIRuleNode *n = push_array(arena, RD_ViewUIRuleNode, 1);
  n->v.name = push_str8_copy(arena, string);
  n->v.ui = ui;
  SLLQueuePush(map->slots[slot_idx].first, map->slots[slot_idx].last, n);
}

internal RD_ViewUIRule *
rd_view_ui_rule_from_string(String8 string)
{
  RD_ViewUIRule *rule = &rd_nil_view_ui_rule;
  {
    RD_ViewUIRuleMap *map = rd_state->view_ui_rule_map;
    U64 hash = d_hash_from_string(string);
    U64 slot_idx = hash%map->slots_count;
    for(RD_ViewUIRuleNode *n = map->slots[slot_idx].first; n != 0; n = n->next)
    {
      if(str8_match(n->v.name, string, 0))
      {
        rule = &n->v;
        break;
      }
    }
  }
  return rule;
}

////////////////////////////////
//~ rjf: Global Cross-Window UI Interaction State Functions

internal B32
rd_drag_is_active(void)
{
  return ((rd_state->drag_drop_state == RD_DragDropState_Dragging) ||
          (rd_state->drag_drop_state == RD_DragDropState_Dropping));
}

internal void
rd_drag_begin(RD_RegSlot slot)
{
  if(!rd_drag_is_active())
  {
    arena_clear(rd_state->drag_drop_arena);
    rd_state->drag_drop_regs = rd_regs_copy(rd_state->drag_drop_arena, rd_regs());
    rd_state->drag_drop_regs_slot = slot;
    rd_state->drag_drop_state = RD_DragDropState_Dragging;
  }
}

internal B32
rd_drag_drop(void)
{
  B32 result = 0;
  if(rd_state->drag_drop_state == RD_DragDropState_Dropping)
  {
    result = 1;
    rd_state->drag_drop_state = RD_DragDropState_Null;
  }
  return result;
}

internal void
rd_drag_kill(void)
{
  rd_state->drag_drop_state = RD_DragDropState_Null;
}

internal void
rd_set_hover_regs(RD_RegSlot slot)
{
  rd_state->next_hover_regs = rd_regs_copy(rd_frame_arena(), rd_regs());
  rd_state->next_hover_regs_slot = slot;
}

internal RD_Regs *
rd_get_hover_regs(void)
{
  return rd_state->hover_regs;
}

////////////////////////////////
//~ rjf: Config Functions

internal B32
rd_cfg_is_project_filtered(CFG_Node *cfg)
{
  CFG_Node *project = cfg_node_child_from_string(cfg, str8_lit("project"));
  B32 result = (project != &cfg_nil_node && project->first->string.size != 0 && !path_match_normalized(rd_state->project_path, project->first->string));
  return result;
}

internal Vec4F32
rd_hsva_from_cfg(CFG_Node *cfg)
{
  Vec4F32 hsva = {0};
  CFG_Node *hsva_root = cfg_node_child_from_string(cfg, str8_lit("hsva"));
  CFG_Node *h = hsva_root->first;
  CFG_Node *s = h->next;
  CFG_Node *v = s->next;
  CFG_Node *a = v->next;
  hsva.x = (F32)f64_from_str8(h->string);
  hsva.y = (F32)f64_from_str8(s->string);
  hsva.z = (F32)f64_from_str8(v->string);
  hsva.w = (F32)f64_from_str8(a->string);
  return hsva;
}

internal Vec4F32
rd_color_from_cfg(CFG_Node *cfg)
{
  Vec4F32 hsva = rd_hsva_from_cfg(cfg);
  Vec4F32 rgba = linear_from_srgba(rgba_from_hsva(hsva));
  return rgba;
}

internal B32
rd_disabled_from_cfg(CFG_Node *cfg)
{
  Temp scratch = scratch_begin(0, 0);
  MD_Node *child_schema = &md_nil_node;
  MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, cfg->string);
  for(MD_NodePtrNode *n = schemas.first; n != 0 && child_schema == &md_nil_node; n = n->next)
  {
    child_schema = md_child_from_string(n->v, str8_lit("enabled"), 0);
  }
  MD_Node *default_tag = md_tag_from_string(child_schema, str8_lit("default"), 0);
  String8 value_string = cfg_node_child_from_string(cfg, str8_lit("enabled"))->first->string;
  if(value_string.size == 0)
  {
    value_string = default_tag->first->string;
  }
  B32 is_enabled = !!e_value_from_string(value_string).u64;
  B32 is_disabled = !is_enabled;
  if(value_string.size == 0)
  {
    is_disabled = 0;
  }
  scratch_end(scratch);
  return is_disabled;
}

internal RD_Location
rd_location_from_cfg(CFG_Node *cfg)
{
  RD_Location dst_loc = {0};
  {
    CFG_Node *src_loc = cfg_node_child_from_string(cfg, str8_lit("source_location"));
    CFG_Node *addr_loc = cfg_node_child_from_string(cfg, str8_lit("address_location"));
    if(src_loc != &cfg_nil_node)
    {
      String8TxtPtPair loc_description = str8_txt_pt_pair_from_string(src_loc->first->string);
      dst_loc.file_path = loc_description.string;
      dst_loc.pt = loc_description.pt;
    }
    else if(addr_loc != &cfg_nil_node)
    {
      dst_loc.expr = addr_loc->first->string;
    }
  }
  return dst_loc;
}

internal String8
rd_name_from_cfg(CFG_Node *cfg)
{
  CFG_Node *name_root = cfg_node_child_from_string(cfg, str8_lit("name"));
  String8 result = name_root->first->string;
  return result;
}

internal String8
rd_label_from_cfg(CFG_Node *cfg)
{
  CFG_Node *label_root = cfg_node_child_from_string(cfg, str8_lit("label"));
  String8 result = label_root->first->string;
  return result;
}

internal String8
rd_expr_from_cfg(CFG_Node *cfg)
{
  CFG_Node *expr_root = cfg_node_child_from_string(cfg, str8_lit("expression"));
  String8 result = expr_root->first->string;
  return result;
}

internal String8
rd_path_from_cfg(CFG_Node *cfg)
{
  CFG_Node *root = cfg_node_child_from_string(cfg, str8_lit("path"));
  String8 result = root->first->string;
  return result;
}

internal D_Target
rd_target_from_cfg(Arena *arena, CFG_Node *cfg)
{
  D_Target target = {0};
  target.exe                        = cfg_node_child_from_string(cfg, s("executable"))->first->string;
  target.args                       = cfg_node_child_from_string(cfg, s("arguments"))->first->string;
  target.working_directory          = cfg_node_child_from_string(cfg, s("working_directory"))->first->string;
  target.custom_entry_point_name    = cfg_node_child_from_string(cfg, s("entry_point"))->first->string;
  target.stdout_path                = cfg_node_child_from_string(cfg, s("stdout_path"))->first->string;
  target.stderr_path                = cfg_node_child_from_string(cfg, s("stderr_path"))->first->string;
  target.stdin_path                 = cfg_node_child_from_string(cfg, s("stdin_path"))->first->string;
  target.msg_id                     = cfg->id;
  target.debug_subprocesses         = !!e_value_from_string(cfg_node_child_from_string(cfg, s("debug_subprocesses"))->first->string).u64;
  for(CFG_Node *child = cfg->first; child != &cfg_nil_node; child = child->next)
  {
    if(str8_match(child->string, s("environment"), 0))
    {
      str8_list_push(arena, &target.env, child->first->string);
    }
  }
  B32 is_remote = !!e_value_from_string(cfg_node_child_from_string(cfg, s("remote"))->first->string).u64;
  if(is_remote)
  {
    target.remote_address = cfg_node_child_from_string(cfg, s("address"))->first->string;
    target.deploy         = !!e_value_from_string(cfg_node_child_from_string(cfg, s("deploy"))->first->string).u64;
  }
  return target;
}

internal String8
rd_default_setting_from_names(String8 schema_name, String8 setting_name)
{
  String8 result = {0};
  {
    Temp scratch = scratch_begin(0, 0);
    MD_Node *setting_schema = &md_nil_node;
    MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, schema_name);
    for(MD_NodePtrNode *n = schemas.first; n != 0 && setting_schema == &md_nil_node; n = n->next)
    {
      setting_schema = md_child_from_string(n->v, setting_name, 0);
    }
    if(setting_schema != &md_nil_node)
    {
      MD_Node *default_tag = md_tag_from_string(setting_schema, str8_lit("default"), 0);
      if(default_tag != &md_nil_node)
      {
        result = default_tag->first->string;
      }
    }
    scratch_end(scratch);
  }
  return result;
}

internal String8
rd_setting_from_name(String8 name)
{
  String8 result = {0};
  if(name.size != 0)
  {
    Temp scratch = scratch_begin(0, 0);
    
    // rjf: find most-granular config scopes to begin looking for the setting
    typedef struct CfgSeedTask CfgSeedTask;
    struct CfgSeedTask
    {
      CfgSeedTask *next;
      CFG_Node *cfg;
      B32 allow_bucket_chains;
    };
    CFG_Node *view_cfg = cfg_node_from_id(rd_regs()->view);
    if(view_cfg == &cfg_nil_node)
    {
      view_cfg = cfg_node_from_id(rd_regs()->tab);
    }
    CfgSeedTask panel_task = {0, &cfg_nil_node, 1};
    if(panel_task.cfg == &cfg_nil_node) { panel_task.cfg = cfg_node_from_id(rd_regs()->panel); }
    if(panel_task.cfg == &cfg_nil_node) { panel_task.cfg = cfg_node_from_id(rd_regs()->window); }
    if(panel_task.cfg == &cfg_nil_node) { panel_task.cfg = cfg_node_child_from_string(cfg_node_root(), s("user")); }
    CfgSeedTask view_task = {&panel_task, view_cfg, 1};
    CfgSeedTask *first_task = &view_task;
    CfgSeedTask *last_task = &panel_task;
    
    // rjf: for each task, look for the setting, follow parent chain upwards
    CFG_Node *setting = &cfg_nil_node;
    for(CfgSeedTask *t = first_task; t != 0; t = t->next)
    {
      for(CFG_Node *cfg = t->cfg; cfg != &cfg_nil_node; cfg = cfg->parent)
      {
        setting = cfg_node_child_from_string(cfg, name);
        if(setting != &cfg_nil_node)
        {
          goto break_all;
        }
        if(cfg->parent == cfg_node_root() && t->allow_bucket_chains)
        {
          String8 next_bucket = {0};
          B32 allow_bucket_chains = 0;
          if(str8_match(cfg->string, str8_lit("user"), 0))
          {
            next_bucket = str8_lit("project");
          }
          else if(str8_match(cfg->string, str8_lit("project"), 0))
          {
            next_bucket = str8_lit("user");
          }
          else
          {
            allow_bucket_chains = 1;
            next_bucket = str8_lit("user");
          }
          if(next_bucket.size != 0)
          {
            CfgSeedTask *task = push_array(scratch.arena, CfgSeedTask, 1);
            SLLQueuePush(first_task, last_task, task);
            task->cfg = cfg_node_child_from_string(cfg_node_root(), next_bucket);
            task->allow_bucket_chains = allow_bucket_chains;
          }
        }
      }
    }
    break_all:;
    
    // rjf: return resultant child string stored under this key
    result = setting->first->string;
    
    // rjf: no result -> look for default in schemas
    if(result.size == 0)
    {
      for(CfgSeedTask *t = first_task; t != 0; t = t->next)
      {
        for(CFG_Node *cfg = t->cfg; cfg != &cfg_nil_node; cfg = cfg->parent)
        {
          result = rd_default_setting_from_names(cfg->string, name);
          if(result.size != 0)
          {
            goto break_all2;
          }
        }
      }
      break_all2:;
    }
    
    scratch_end(scratch);
  }
  return result;
}

internal B32
rd_setting_b32_from_name(String8 name)
{
  B32 result = 0;
  String8 value = rd_setting_from_name(name);
  if(value.size != 0)
  {
    Temp scratch = scratch_begin(0, 0);
    String8 expr = push_str8f(scratch.arena, "raw((bool)(%S))", value);
    E_Eval eval = e_eval_from_string(expr);
    result = !!e_value_eval_from_eval(eval).value.u64;
    scratch_end(scratch);
  }
  return result;
}

internal U64
rd_setting_u64_from_name(String8 name)
{
  U64 result = 0;
  String8 value = rd_setting_from_name(name);
  if(value.size != 0)
  {
    Temp scratch = scratch_begin(0, 0);
    String8 expr = push_str8f(scratch.arena, "raw((uint64)(%S))", value);
    E_Eval eval = e_eval_from_string(expr);
    result = e_value_eval_from_eval(eval).value.u64;
    scratch_end(scratch);
  }
  return result;
}

internal F32
rd_setting_f32_from_name(String8 name)
{
  F32 result = 0.f;
  String8 value = rd_setting_from_name(name);
  if(value.size != 0)
  {
    Temp scratch = scratch_begin(0, 0);
    String8 expr = push_str8f(scratch.arena, "raw((float32)(%S))", value);
    E_Eval eval = e_eval_from_string(expr);
    result = e_value_eval_from_eval(eval).value.f32;
    scratch_end(scratch);
  }
  return result;
}

internal CFG_Node *
rd_immediate_cfg_from_key(String8 string)
{
  CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), str8_lit("transient"));
  CFG_Node *immediate = &cfg_nil_node;
  CFG_Node *cfg = &cfg_nil_node;
  for(CFG_Node *child = transient->first; child != &cfg_nil_node; child = child->next)
  {
    if(str8_match(child->string, str8_lit("immediate"), 0))
    {
      cfg = cfg_node_child_from_string(child, string);
      if(cfg != &cfg_nil_node)
      {
        immediate = child;
        break;
      }
    }
  }
  if(cfg == &cfg_nil_node)
  {
    immediate = cfg_node_new(rd_state->cfg, transient, str8_lit("immediate"));
    cfg = cfg_node_new(rd_state->cfg, immediate, string);
  }
  cfg_node_child_from_string_or_alloc(rd_state->cfg, immediate, str8_lit("hot"));
  return cfg;
}

internal CFG_Node *
rd_immediate_cfg_from_keyf(char *fmt, ...)
{
  Temp scratch = scratch_begin(0, 0);
  va_list args;
  va_start(args, fmt);
  String8 key = push_str8fv(scratch.arena, fmt, args);
  CFG_Node *result = rd_immediate_cfg_from_key(key);
  va_end(args);
  scratch_end(scratch);
  return result;
}

internal String8
rd_mapped_from_file_path(Arena *arena, String8 file_path)
{
  Temp scratch = scratch_begin(&arena, 1);
  if(file_path.size != 0)
  {
    String8List file_path_parts = str8_split_path(scratch.arena, file_path);
    CFG_NodePtrList maps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("file_path_map"));
    String8 best_map_dst = {0};
    U64 best_map_match_length = max_U64;
    String8Node *best_map_remaining_suffix_first = 0;
    for(CFG_NodePtrNode *n = maps.first; n != 0; n = n->next)
    {
      String8 map_src = cfg_node_child_from_string(n->v, str8_lit("source"))->first->string;
      String8List map_src_parts = str8_split_path(scratch.arena, map_src);
      B32 matches = 1;
      U64 match_length = 0;
      String8Node *file_path_part_n = file_path_parts.first;
      for(String8Node *map_src_n = map_src_parts.first;
          map_src_n != 0 && file_path_part_n != 0;
          map_src_n = map_src_n->next, file_path_part_n = file_path_part_n->next)
      {
        if(!str8_match(map_src_n->string, file_path_part_n->string, 0))
        {
          matches = 0;
          break;
        }
        match_length += 1;
      }
      if(matches && match_length < best_map_match_length)
      {
        best_map_match_length = match_length;
        best_map_dst = cfg_node_child_from_string(n->v, str8_lit("dest"))->first->string;
        best_map_remaining_suffix_first = file_path_part_n;
      }
    }
    if(best_map_dst.size != 0)
    {
      PathStyle dst_path_style = path_style_from_str8(best_map_dst);
      String8List best_map_dst_parts = str8_split_path(scratch.arena, best_map_dst);
      for(String8Node *n = best_map_remaining_suffix_first; n != 0; n = n->next)
      {
        str8_list_push(scratch.arena, &best_map_dst_parts, n->string);
      }
      file_path = str8_path_list_join_by_style(scratch.arena, &best_map_dst_parts, dst_path_style);
    }
  }
  String8 result = push_str8_copy(arena, file_path);
  scratch_end(scratch);
  return result;
}

internal String8List
rd_possible_overrides_from_file_path(Arena *arena, String8 file_path)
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
  
  //- rjf: push possible overrides for relativized-according-to-debug-info-and-module path
  {
    String8 module_folder = str8_chop_last_slash(e_base_ctx->primary_module->name);
    String8 path_relative_to_module = path_relative_dst_from_absolute_dst_src(arena, file_path, module_folder);
    String8 debug_info_folder = str8_chop_last_slash(e_base_ctx->primary_dbg_info->name);
    str8_list_push(arena, &result, path_relative_to_module);
    if(!path_match_normalized(debug_info_folder, module_folder))
    {
      String8 path_relative_to_debug_info = path_relative_dst_from_absolute_dst_src(arena, file_path, debug_info_folder);
      str8_list_push(arena, &result, path_relative_to_debug_info);
    }
  }
  
  //- rjf: push possible overrides from file path map rules
  {
    CFG_NodePtrList links = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("file_path_map"));
    for(CFG_NodePtrNode *n = links.first; n != 0; n = n->next)
    {
      //- rjf: unpack link
      CFG_Node *link = n->v;
      CFG_Node *src = cfg_node_child_from_string(link, str8_lit("source"));
      CFG_Node *dst = cfg_node_child_from_string(link, str8_lit("dest"));
      PathStyle src_style = PathStyle_Relative;
      PathStyle dst_style = PathStyle_Relative;
      String8List src_parts = path_normalized_list_from_string(scratch.arena, src->first->string, &src_style);
      String8List dst_parts = path_normalized_list_from_string(scratch.arena, dst->first->string, &dst_style);
      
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
        String8 candidate_path = str8_path_list_join_by_style(arena, &candidate_parts, src_style);
        str8_list_push(arena, &result, candidate_path);
      }
    }
  }
  
  scratch_end(scratch);
  return result;
}

////////////////////////////////
//~ rjf: Control Entity Info Extraction

internal Vec4F32
rd_color_from_ctrl_entity(D_Entity *entity)
{
  Vec4F32 result = {0};
  if(entity->rgba != 0)
  {
    result = linear_from_srgba(rgba_from_u32(entity->rgba));
  }
  if(entity->rgba == 0) switch(entity->kind)
  {
    default:{}break;
    case D_EntityKind_Thread:
    {
      D_Entity *process = d_entity_ancestor_from_kind(entity, D_EntityKind_Process);
      D_Entity *main_thread = d_entity_child_from_kind(process, D_EntityKind_Thread);
      if(main_thread != entity)
      {
        result = ui_color_from_name(str8_lit("thread_1"));
      }
      else
      {
        result = ui_color_from_name(str8_lit("thread_0"));
      }
    }break;
  }
  return result;
}

internal String8
rd_name_from_ctrl_entity(Arena *arena, D_Entity *entity)
{
  String8 string = entity->string;
  if(string.size == 0)
  {
    string = str8_lit("unnamed");
  }
  if(entity->kind == D_EntityKind_Module || entity->kind == D_EntityKind_Process)
  {
    string = str8_skip_last_slash(string);
  }
  return string;
}

////////////////////////////////
//~ rjf: Evaluation Spaces

//- rjf: cfg <-> eval space

internal CFG_Node *
rd_cfg_from_eval_space(E_Space space)
{
  CFG_Node *cfg = &cfg_nil_node;
  if(space.kind == RD_EvalSpaceKind_MetaCfg)
  {
    CFG_ID id = space.u64s[0];
    cfg = cfg_node_from_id(id);
  }
  return cfg;
}

internal E_Space
rd_eval_space_from_cfg(CFG_Node *cfg)
{
  E_Space space = e_space_make(RD_EvalSpaceKind_MetaCfg);
  space.u64s[0] = cfg->id;
  return space;
}

//- rjf: ctrl entity <-> eval space

internal D_Entity *
rd_ctrl_entity_from_eval_space(E_Space space)
{
  D_Entity *entity = &d_entity_nil;
  if(space.kind == D_EvalSpaceKind_Entity ||
     space.kind == RD_EvalSpaceKind_MetaCtrlEntity ||
     space.kind == RD_EvalSpaceKind_MetaCallStack ||
     space.kind == RD_EvalSpaceKind_MetaUnattachedProcess)
  {
    D_Handle handle;
    handle.server_id        = (U32)((space.u64s[0] & 0xffffffff00000000ull) >> 32);
    handle.controller_kind  = (U32)((space.u64s[0] & 0x00000000ffffffffull) >> 0);
    handle.control_id       = space.u64s[1];
    entity = d_entity_from_handle(handle);
  }
  return entity;
}

internal E_Space
rd_eval_space_from_ctrl_entity(D_Entity *entity, E_SpaceKind kind)
{
  E_Space space = {0};
  if(entity != &d_entity_nil)
  {
    space = e_space_make(kind);
    space.u64s[0] = (((U64)entity->handle.server_id) << 32) | (((U64)entity->handle.controller_kind) << 0);
    space.u64s[1] = entity->handle.control_id;
  }
  return space;
}

//- rjf: command name <-> eval space

internal String8
rd_cmd_name_from_eval(E_Eval eval)
{
  String8 result = {0};
  if(eval.space.kind == RD_EvalSpaceKind_MetaCmd)
  {
    result = e_string_from_id(eval.value.u64);
  }
  return result;
}

//- rjf: eval space reads/writes

internal U64
rd_eval_space_gen(E_Space space)
{
  U64 result = 0;
  switch(space.kind)
  {
    default:
    {
      result = d_ctrl_eval_space_gen(space);
    }break;
    case RD_EvalSpaceKind_MetaCfg:
    case RD_EvalSpaceKind_MetaQuery:
    {
      result = cfg_change_gen();
    }break;
  }
  return result;
}

internal B32
rd_eval_space_read(E_Space space, void *out, E_SpaceRangeInfo *out_range_info, Rng1U64 range)
{
  Temp scratch = scratch_begin(0, 0);
  B32 result = 0;
  switch(space.kind)
  {
    default:
    {
      result = d_ctrl_eval_space_read(space, out, out_range_info, range);
    }break;
    
    //- rjf: interior control entity reads (inside process address space or thread register block)
    case D_EvalSpaceKind_Entity:
    {
      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
      switch(entity->kind)
      {
        default:{}break;
        case D_EntityKind_Process:
        {
          D_ProcessMemorySlice slice = d_process_memory_slice_from_vaddr_range(scratch.arena, entity->handle, range, 0, rd_state->frame_eval_memread_endt_us);
          String8 data = slice.data;
          if(data.size == dim_1u64(range))
          {
            result = 1;
            MemoryCopy(out, data.str, data.size);
            if(out_range_info != 0 && out_range_info->byte_bad_flags)
            {
              MemoryCopy(out_range_info->byte_bad_flags, slice.byte_bad_flags, sizeof(U64) * (dim_1u64(range)+63)/64);
            }
            if(out_range_info != 0 && out_range_info->byte_changed_flags)
            {
              MemoryCopy(out_range_info->byte_changed_flags, slice.byte_changed_flags, sizeof(U64) * ((dim_1u64(range)+63)/64));
            }
            if(out_range_info != 0)
            {
              out_range_info->flags |= E_SpaceRangeFlag_Stale*!!slice.stale;
              out_range_info->flags |= E_SpaceRangeFlag_AnyByteChanged*!!slice.any_byte_changed;
              out_range_info->flags |= E_SpaceRangeFlag_AnyByteBad*!!slice.any_byte_bad;
            }
          }
        }break;
        case D_EntityKind_Thread:
        {
          Access *access = access_open();
          void *regs_block = 0;
          if(e_interpret_ctx->reg_unwind_count == 0)
          {
            regs_block = d_cached_reg_block_from_thread(scratch.arena, entity->handle);
          }
          else
          {
            D_CallStack call_stack = d_call_stack_from_thread(access, entity->handle, 1, rd_state->frame_eval_memread_endt_us);
            U64 concrete_frame_idx = e_interpret_ctx->reg_unwind_count;
            if(concrete_frame_idx < call_stack.concrete_frames_count)
            {
              D_CallStackFrame *f = call_stack.concrete_frames[concrete_frame_idx];
              regs_block = f->regs;
            }
          }
          if(regs_block != 0)
          {
            ARCH_Info *arch_info = arch_info_from_arch(entity->arch);
            U64 regs_size = arch_info->reg_block_size;
            Rng1U64 legal_range = r1u64(0, regs_size);
            Rng1U64 read_range = intersect_1u64(legal_range, range);
            U64 read_size = dim_1u64(read_range);
            MemoryCopy(out, (U8 *)regs_block + read_range.min, read_size);
            result = (read_size == dim_1u64(range));
          }
          access_close(access);
        }break;
      }
    }break;
    
    //- rjf: meta-config reads
    case RD_EvalSpaceKind_MetaCfg:
    {
      //- rjf: unpack cfg
      CFG_Node *root_cfg = rd_cfg_from_eval_space(space);
      String8 child_key = e_string_from_id(space.u64s[1]);
      CFG_Node *cfg = root_cfg;
      if(child_key.size != 0)
      {
        cfg = cfg_node_child_from_string(root_cfg, child_key);
      }
      
      //- rjf: determine data to read from, depending on child type in schema
      String8 read_data = {0};
      if(child_key.size != 0)
      {
        // rjf: get schemas for the accessed child
        MD_Node *child_schema = &md_nil_node;
        MD_Node *expr_child_schema = &md_nil_node;
        {
          MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, root_cfg->string);
          for(MD_NodePtrNode *n = schemas.first; n != 0 && child_schema == &md_nil_node; n = n->next)
          {
            child_schema = md_child_from_string(n->v, child_key, 0);
            if(child_schema != &md_nil_node)
            {
              expr_child_schema = md_child_from_string(n->v, str8_lit("expression"), 0);
            }
          }
        }
        String8 child_type_name = child_schema->first->string;
        
        // rjf: get value string (or default fallback)
        String8 value_string = cfg->first->string;
        if(value_string.size == 0)
        {
          value_string = md_tag_from_string(child_schema, str8_lit("default"), 0)->first->string;
        }
        
        // rjf: if this is an override child to a parent, fall back on defaults from parents
        if(value_string.size == 0 && !md_node_is_nil(md_tag_from_string(child_schema, str8_lit("override"), 0)))
        {
          for(CFG_Node *parent = root_cfg->parent; parent != &cfg_nil_node; parent = parent->parent)
          {
            CFG_Node *parent_child_w_key = cfg_node_child_from_string(parent, child_key);
            if(parent_child_w_key != &cfg_nil_node)
            {
              value_string = parent_child_w_key->first->string;
              break;
            }
            value_string = rd_default_setting_from_names(parent->string, child_key);
            if(value_string.size != 0)
            {
              break;
            }
          }
        }
        
        // rjf: if this is a query -> compute the value string based on query path
        if(md_node_has_tag(child_schema, str8_lit("query"), 0))
        {
          // TODO(rjf): this needs to be replaced by hooks
          if(str8_match(child_schema->string, str8_lit("guid"), 0))
          {
            Access *access = access_open();
            String8 path = rd_path_from_cfg(root_cfg);
            U64 timestamp = 0;
            try_u64_from_str8_c_rules(cfg_node_child_from_string(root_cfg, str8_lit("timestamp"))->first->string, &timestamp);
            DI_Key key = di_key_from_path_timestamp(path, timestamp);
            RDI_Parsed *rdi = di_rdi_from_key(access, key, 0, 0);
            RDI_TopLevelInfo *tli = rdi_element_from_name_idx(rdi, TopLevelInfo, 0);
            Guid guid = {0};
            MemoryCopy(&guid, &tli->guid, Min(sizeof guid, sizeof tli->guid));
            value_string = string_from_guid(scratch.arena, guid);
            access_close(access);
          }
        }
        
        // rjf: textual data
        if(str8_match(child_type_name, str8_lit("path"), 0) ||
           str8_match(child_type_name, str8_lit("path_pt"), 0) ||
           str8_match(child_type_name, str8_lit("code_string"), 0) ||
           str8_match(child_type_name, str8_lit("expr_string"), 0) ||
           str8_match(child_type_name, str8_lit("string"), 0))
        {
          read_data = value_string;
        }
        
        // rjf: non-textual data
        else
        {
          E_Key parent_key = {0};
          if(expr_child_schema != &md_nil_node && child_schema != expr_child_schema)
          {
            parent_key = e_key_from_string(cfg_node_child_from_string(root_cfg, expr_child_schema->string)->first->string);
          }
          E_ParentKey(parent_key)
          {
            if(str8_match(child_type_name, str8_lit("bool"), 0))
            {
              B32 value = !!e_value_from_stringf("(bool)(%S)", value_string).u64;
              read_data = push_str8_copy(scratch.arena, str8_struct(&value));
            }
            else if(str8_match(child_type_name, str8_lit("u64"), 0))
            {
              U64 value = e_value_from_stringf("(uint64)(%S)", value_string).u64;
              read_data = push_str8_copy(scratch.arena, str8_struct(&value));
            }
            else if(str8_match(child_type_name, str8_lit("u32"), 0))
            {
              U64 value = e_value_from_stringf("(uint32)(%S)", value_string).u64;
              read_data = push_str8_copy(scratch.arena, str8_struct(&value));
            }
            else if(str8_match(child_type_name, str8_lit("f32"), 0))
            {
              F32 value = e_value_from_stringf("(float32)(%S)", value_string).f32;
              read_data = push_str8_copy(scratch.arena, str8_struct(&value));
            }
          }
        }
      }
      
      // rjf: if no child key? -> just read from this cfg's child string - first 8 bytes -> offset of string (just 8), then string's content
      if(child_key.size == 0)
      {
        read_data = cfg->first->string;
      }
      
      // rjf: perform read
      Rng1U64 legal_range = r1u64(0, read_data.size);
      Rng1U64 read_range = intersect_1u64(range, legal_range);
      if(read_range.min < read_range.max)
      {
        result = 1;
        MemoryCopy(out, read_data.str + read_range.min, dim_1u64(read_range));
      }
    }break;
    
    //- rjf: meta-entity reads
    case RD_EvalSpaceKind_MetaCtrlEntity:
    {
      // rjf: unpack cfg
      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
      String8 child_key = e_string_from_id(space.u64s[2]);
      
      // rjf: determine data to read from, depending on child name in schema
      String8 read_data = {0};
      if(child_key.size != 0)
      {
        MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, d_entity_kind_code_name_table[entity->kind]);
        MD_Node *child_schema = &md_nil_node;
        for(MD_NodePtrNode *n = schemas.first; n != 0 && child_schema == &md_nil_node; n = n->next)
        {
          child_schema = md_child_from_string(n->v, child_key, 0);
        }
        if(str8_match(child_schema->string, str8_lit("exe"), 0) ||
           str8_match(child_schema->string, str8_lit("label"), 0))
        {
          read_data = entity->string;
        }
        else if(str8_match(child_schema->string, str8_lit("dbg"), 0))
        {
          read_data = d_entity_child_from_kind(entity, D_EntityKind_DebugInfoPath)->string;
        }
        else if(str8_match(child_schema->string, str8_lit("vaddr_range"), 0))
        {
          read_data = str8_struct(&entity->vaddr_range);
        }
        else if(str8_match(child_schema->string, str8_lit("id"), 0))
        {
          read_data = str8_struct(&entity->os_id);
        }
        else if(str8_match(child_schema->string, str8_lit("active"), 0))
        {
          B32 is_frozen = d_entity_tree_is_frozen(entity);
          B32 is_active = !is_frozen;
          read_data = push_str8_copy(scratch.arena, str8_struct(&is_active));
        }
      }
      
      // rjf: perform read
      Rng1U64 legal_range = r1u64(0, read_data.size);
      Rng1U64 read_range = intersect_1u64(range, legal_range);
      if(read_range.min < read_range.max)
      {
        result = 1;
        MemoryCopy(out, read_data.str + read_range.min, dim_1u64(read_range));
      }
    }break;
  }
  scratch_end(scratch);
  return result;
}

internal B32
rd_eval_space_write(E_Space space, void *in, Rng1U64 range)
{
  B32 result = 0;
  switch(space.kind)
  {
    default:{}break;
    
    //- rjf: interior control entity writes (inside process address space or
    // thread register block)
    case D_EvalSpaceKind_Entity:
    {
      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
      switch(entity->kind)
      {
        default:{}break;
        case D_EntityKind_Process:
        {
          result = d_process_write(entity->handle, range, in);
          
          //- rjf: success -> wait for cache updates, for small regions - prefer relatively seamless
          // writes within calling frame's "view" of the memory, at the expense of a small amount of
          // time.
          if(result)
          {
            U64 endt_us = now_time_us()+10000;
            U64 page_size = get_system_info()->page_size; // TODO(rjf): @page_size_from_process
            Rng1U64 page_range = r1u64(range.min/page_size, (range.max+page_size-1)/page_size);
            for EachInRange(page_idx, page_range)
            {
              Temp scratch = scratch_begin(0, 0);
              D_ProcessMemorySlice slice = d_process_memory_slice_from_vaddr_range(scratch.arena, entity->handle, r1u64(page_idx*page_size, (page_idx+1)*page_size), 1, endt_us);
              scratch_end(scratch);
              if(!slice.stale || now_time_us() >= endt_us)
              {
                break;
              }
            }
          }
        }break;
        case D_EntityKind_Thread:
        {
          Temp scratch = scratch_begin(0, 0);
          ARCH_Info *arch_info = arch_info_from_arch(entity->arch);
          U64 regs_size = arch_info->reg_block_size;
          Rng1U64 legal_range = r1u64(0, regs_size);
          Rng1U64 write_range = intersect_1u64(legal_range, range);
          U64 write_size = dim_1u64(write_range);
          void *new_regs = d_cached_reg_block_from_thread(scratch.arena, entity->handle);
          MemoryCopy((U8 *)new_regs + write_range.min, in, write_size);
          result = d_thread_write_reg_block(entity->handle, new_regs);
          scratch_end(scratch);
        }break;
      }
    }break;
    
    //- rjf: meta-config writes
    case RD_EvalSpaceKind_MetaCfg:
    {
      result = 1;
      
      // rjf: unpack write info
      String8 write_string = str8_cstring_capped(in, (U8 *)in + dim_1u64(range));
      
      // rjf: unpack cfg
      CFG_Node *root_cfg = rd_cfg_from_eval_space(space);
      String8 child_key = e_string_from_id(space.u64s[1]);
      
      // rjf: no child key? -> overwrite child string
      if(child_key.size == 0)
      {
        cfg_node_new_replace(rd_state->cfg, root_cfg, write_string);
      }
      
      // rjf: child key -> look up & edit child
      else
      {
        // rjf: modifying a label? -> poison this identifier in the macro map
        if(str8_match(child_key, str8_lit("label"), 0))
        {
          String8 pre_edit_label = rd_label_from_cfg(root_cfg);
          if(!str8_match(pre_edit_label, write_string, 0))
          {
            E_Expr *expr = e_string2expr_map_lookup(e_ir_ctx->macro_map, pre_edit_label);
            if(expr != &e_expr_nil)
            {
              e_string2expr_map_inc_poison(e_ir_ctx->macro_map, pre_edit_label);
              e_string2expr_map_insert(e_cache->arena, e_ir_ctx->macro_map, write_string, expr);
            }
          }
        }
        
        // rjf: zero-range? delete child
        if(range.min == range.max)
        {
          cfg_node_release(rd_state->cfg, cfg_node_child_from_string(root_cfg, child_key));
        }
        
        // rjf: non-zero-range? create child if needed & write value
        else
        {
          CFG_Node *child_cfg = cfg_node_child_from_string_or_alloc(rd_state->cfg, root_cfg, child_key);
          cfg_node_new_replace(rd_state->cfg, child_cfg, write_string);
        }
      }
    }break;
    
    //- rjf: meta-ctrl-entity writes
    case RD_EvalSpaceKind_MetaCtrlEntity:
    {
      Temp scratch = scratch_begin(0, 0);
      
      // rjf: unpack write info
      String8 write_string = str8_cstring_capped(in, (U8 *)in + dim_1u64(range));
      
      // rjf: unpack cfg
      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
      String8 child_key = e_string_from_id(space.u64s[2]);
      
      // rjf: perform write, based on child name in schema
      if(child_key.size != 0)
      {
        MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, d_entity_kind_code_name_table[entity->kind]);
        MD_Node *child_schema = &md_nil_node;
        for(MD_NodePtrNode *n = schemas.first; n != 0 && child_schema == &md_nil_node; n = n->next)
        {
          child_schema = md_child_from_string(n->v, child_key, 0);
        }
        if(str8_match(child_schema->string, str8_lit("label"), 0))
        {
          result = 1;
          d_entity_equip_string(d_user_state->ctrl_entity_store, entity, write_string);
          rd_cmd(D_CmdKind_SetEntityName, .ctrl_entity = entity->handle, .string = write_string);
        }
        else if(str8_match(child_schema->string, str8_lit("dbg"), 0))
        {
          // TODO(rjf)
        }
        else if(str8_match(child_schema->string, str8_lit("active"), 0))
        {
          result = 1;
          B32 new_active = 0;
          MemoryCopy(&new_active, in, dim_1u64(range));
          if(!new_active)
          {
            rd_cmd(D_CmdKind_FreezeEntity, .ctrl_entity = entity->handle);
          }
          else
          {
            rd_cmd(D_CmdKind_ThawEntity, .ctrl_entity = entity->handle);
          }
        }
      }
      
      scratch_end(scratch);
    }break;
  }
  return result;
}

//- rjf: asynchronous streamed reads -> hashes from spaces

internal C_Key
rd_key_from_eval_space_range(E_Space space, Rng1U64 range, B32 zero_terminated)
{
  C_Key result = {0};
  switch(space.kind)
  {
    case E_SpaceKind_HashStoreKey:
    {
      C_Root root = {space.u64_0};
      C_ID id = {space.u128};
      result = c_key_make(root, id);
    }break;
    case E_SpaceKind_File:
    {
      U64 file_path_string_id = space.u64_0;
      String8 file_path = e_string_from_id(file_path_string_id);
      result = fs_key_from_path_range(file_path, range, 0);
    }break;
    case D_EvalSpaceKind_Entity:
    {
      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
      if(entity->kind == D_EntityKind_Process)
      {
        result = d_key_from_process_vaddr_range(entity->handle, range, zero_terminated, 0, 0, 0);
      }
    }break;
  }
  return result;
}

//- rjf: space -> entire range

internal Rng1U64
rd_whole_range_from_eval_space(E_Space space)
{
  Rng1U64 result = {0};
  switch(space.kind)
  {
    case E_SpaceKind_HashStoreKey:
    {
      C_Root root = {space.u64_0};
      C_ID id = {space.u128};
      C_Key key = c_key_make(root, id);
      U128 hash = c_hash_from_key(key, 0);
      Access *access = access_open();
      {
        String8 data = c_data_from_hash(access, hash);
        result = r1u64(0, data.size);
      }
      access_close(access);
    }break;
    case E_SpaceKind_File:
    {
      U64 file_path_string_id = space.u64_0;
      String8 file_path = e_string_from_id(file_path_string_id);
      FileProperties props = properties_from_file_path(file_path);
      result = r1u64(0, props.size);
    }break;
    case D_EvalSpaceKind_Entity:
    {
      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
      if(entity->kind == D_EntityKind_Process)
      {
        result = r1u64(0, 0x7FFFFFFFFFFFull);
      }
    }break;
  }
  return result;
}

////////////////////////////////
//~ rjf: Evaluation View Visualization & Interaction

//- rjf: writing values back to child processes

internal B32
rd_commit_eval_value_string(E_Eval dst_eval, String8 string)
{
  B32 result = 0;
  if(dst_eval.irtree.mode == E_Mode_Offset)
  {
    Temp scratch = scratch_begin(0, 0);
    
    //- rjf: unpack type of destination
    E_TypeKey type_key = e_type_key_unwrap(dst_eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative);
    E_TypeKind type_kind = e_type_kind_from_key(type_key);
    E_TypeKey direct_type_key = e_type_key_unwrap(dst_eval.irtree.type_key, E_TypeUnwrapFlag_All);
    E_TypeKind direct_type_kind = e_type_kind_from_key(direct_type_key);
    
    //- rjf: determine data we'll write
    B32 got_commit_data = 0;
    String8 commit_data = {0};
    B32 commit_at_ptr_dest = 0;
    if(!e_type_key_match(e_type_key_zero(), type_key))
    {
      //- rjf: meta evaluations? -> always treat string as textual content, as-is,
      // and commit that.
      if(!got_commit_data && dst_eval.space.kind == RD_EvalSpaceKind_MetaCfg)
      {
        got_commit_data = 1;
        commit_data = string;
      }
      
      //- rjf: basic types or enums? treat string as an expression, cast to the
      // destination type, and compute commit data as being the binary representation
      // of the new value.
      if(!got_commit_data &&
         ((E_TypeKind_FirstBasic <= type_kind && type_kind <= E_TypeKind_LastBasic) ||
          type_kind == E_TypeKind_Enum))
      {
        got_commit_data = 1;
        E_Eval src_eval = e_eval_from_stringf("(%S)(%S)", e_type_string_from_key(scratch.arena, type_key), string);
        commit_data = push_str8_copy(scratch.arena, str8_struct(&src_eval.value));
        commit_data.size = Min(commit_data.size, e_type_byte_size_from_key(type_key));
      }
      
      //- rjf: determine if commit string is quoted
      B32 is_quoted = 0;
      if(string.size >= 1 && string.str[0] == '"')
      {
        string = str8_skip(string, 1);
        is_quoted = 1;
      }
      
      //- rjf: pointer or array to characters/integers? -> try to treat
      // new value string as textual data
      if(!got_commit_data &&
         (((is_quoted && type_kind == E_TypeKind_Ptr) || type_kind == E_TypeKind_Array) &&
          (direct_type_kind == E_TypeKind_Char8 ||
           direct_type_kind == E_TypeKind_Char16 ||
           direct_type_kind == E_TypeKind_Char32 ||
           direct_type_kind == E_TypeKind_UChar8 ||
           direct_type_kind == E_TypeKind_UChar16 ||
           direct_type_kind == E_TypeKind_UChar32 ||
           e_type_kind_is_integer(direct_type_kind))))
      {
        got_commit_data = 1;
        if(string.size >= 1 && string.str[string.size-1] == '"')
        {
          string = str8_chop(string, 1);
        }
        if(is_quoted)
        {
          commit_data = raw_from_escaped_str8(scratch.arena, string);
        }
        else
        {
          commit_data = push_str8_copy(scratch.arena, string);
        }
        commit_data.size += 1;
        if(type_kind == E_TypeKind_Ptr)
        {
          commit_at_ptr_dest = 1;
        }
        switch(direct_type_kind)
        {
          default:{}break;
          case E_TypeKind_S16:
          case E_TypeKind_U16:
          case E_TypeKind_Char16:
          case E_TypeKind_UChar16:
          {
            String16 data16 = str16_from_8(scratch.arena, commit_data);
            commit_data = str8((U8 *)data16.str, data16.size*sizeof(U16));
          }break;
          case E_TypeKind_Char32:
          case E_TypeKind_UChar32:
          case E_TypeKind_S32:
          case E_TypeKind_U32:
          {
            String32 data32 = str32_from_8(scratch.arena, commit_data);
            commit_data = str8((U8 *)data32.str, data32.size*sizeof(U32));
          }break;
        }
      }
      
      //- rjf: pointer? -> try to treat new value as numeric value
      if(!got_commit_data && type_kind == E_TypeKind_Ptr)
      {
        E_Eval src_eval = e_eval_from_string(string);
        E_Eval src_eval_value = e_value_eval_from_eval(src_eval);
        E_TypeKind src_eval_value_type_kind = e_type_kind_from_key(src_eval_value.irtree.type_key);
        if((e_type_kind_is_pointer_or_ref(src_eval_value_type_kind) ||
            e_type_kind_is_integer(src_eval_value_type_kind)) &&
           src_eval_value.irtree.mode == E_Mode_Value)
        {
          got_commit_data = 1;
          commit_data = str8_copy(scratch.arena, str8_struct(&src_eval.value));
          commit_data.size = Max(commit_data.size, e_type_byte_size_from_key(src_eval.irtree.type_key));
          commit_data.size = Max(commit_data.size, e_type_byte_size_from_key(type_key));
        }
      }
    }
    
    //- rjf: determine destination offset we'll write the new data to
    U64 dst_offset = dst_eval.value.u64;
    if(got_commit_data && commit_at_ptr_dest)
    {
      E_Eval dst_value_eval = e_value_eval_from_eval(dst_eval);
      dst_offset = dst_value_eval.value.u64;
    }
    
    //- rjf: if we have commit data, then write that data to the destination offset
    if(got_commit_data)
    {
      result = e_space_write(dst_eval.space, commit_data.str, r1u64(dst_offset, dst_offset + commit_data.size));
    }
    
    scratch_end(scratch);
  }
  return result;
}

//- rjf: eval <-> file path

internal String8
rd_file_path_from_eval(Arena *arena, E_Eval eval)
{
  String8 result = {0};
  switch(eval.space.kind)
  {
    default:{}break;
    case E_SpaceKind_File:
    {
      result = str8_copy(arena, e_string_from_id(eval.space.u64_0));
    }break;
    case E_SpaceKind_FileSystem:
    {
      result = str8_copy(arena, e_string_from_id(eval.value.u64));
    }break;
  }
  return result;
}

internal String8
rd_file_path_from_eval_string(Arena *arena, String8 string)
{
  String8 result = {0};
  {
    Temp scratch = scratch_begin(&arena, 1);
    E_Eval eval = e_eval_from_string(string);
    result = rd_file_path_from_eval(arena, eval);
    scratch_end(scratch);
  }
  return result;
}

internal String8
rd_eval_string_from_file_path(Arena *arena, String8 string)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8 string_escaped = escaped_from_raw_str8(scratch.arena, string);
  String8 result = push_str8f(arena, "file:\"%S\".data", string_escaped);
  scratch_end(scratch);
  return result;
}

//- rjf: eval -> query

internal String8
rd_query_from_eval_string(Arena *arena, String8 string)
{
  String8 result = {0};
  {
    Temp scratch = scratch_begin(&arena, 1);
    E_Expr *expr = e_parse_from_string(string).expr;
    if(expr->kind == E_ExprKind_LeafIdentifier &&
       str8_match(expr->qualifier, str8_lit("query"), 0))
    {
      result = expr->string;
    }
    scratch_end(scratch);
  }
  return result;
}

////////////////////////////////
//~ rjf: View Functions

internal CFG_Node *
rd_view_from_eval(CFG_Node *parent, E_Eval eval)
{
  Temp scratch = scratch_begin(0, 0);
  E_TypeKey type_key = eval.irtree.type_key;
  E_Type *type = e_type_from_key(type_key);
  String8 schema_name = str8_lit("watch");
  B32 type_is_visualizer = 0;
  if(type->kind == E_TypeKind_Lens)
  {
    RD_ViewUIRule *view_ui_rule = rd_view_ui_rule_from_string(type->name);
    if(view_ui_rule != &rd_nil_view_ui_rule)
    {
      schema_name = type->name;
      type_is_visualizer = 1;
    }
  }
  CFG_Node *view = cfg_node_child_from_string_or_alloc(rd_state->cfg, parent, schema_name);
  cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("selected"));
  {
    // rjf: get expression evaluation
    // TODO(rjf): we need to account for UFCS style expressions here...
    E_Eval expr_eval = eval;
    if(eval.expr->kind == E_ExprKind_Call && type_is_visualizer)
    {
      expr_eval = e_eval_from_expr(eval.expr->first->next);
    }
    
    // rjf: get arguments to view
    E_Expr **args = 0;
    U64 args_count = 0;
    if(type->args != 0)
    {
      args = type->args;
      args_count = type->count;
    }
    
    // rjf: reflect expr & arguments in cfg tree
    CFG_Node *expr_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("expression"));
    cfg_node_new_replace(rd_state->cfg, expr_root, e_full_expr_string_from_key(scratch.arena, expr_eval.key));
    {
      MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, schema_name);
      U64 unnamed_order_idx = 0;
      for EachIndex(arg_idx, args_count)
      {
        E_Expr *arg = args[arg_idx];
        String8 param_name = {0};
        E_Expr *arg_expr = arg;
        if(arg->kind == E_ExprKind_Define)
        {
          param_name = arg->first->string;
          arg_expr = arg->first->next;
        }
        else if(schemas.last != 0)
        {
          for MD_EachNode(schema_child, schemas.last->v->first)
          {
            MD_Node *order_tag = md_tag_from_string(schema_child, str8_lit("order"), 0);
            if(order_tag != &md_nil_node)
            {
              U64 schema_child_order_idx = 0;
              try_u64_from_str8_c_rules(order_tag->first->string, &schema_child_order_idx);
              if(schema_child_order_idx == unnamed_order_idx)
              {
                param_name = schema_child->string;
                arg_expr = arg;
                break;
              }
            }
          }
          unnamed_order_idx += 1;
        }
        CFG_Node *arg_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, param_name);
        cfg_node_new_replace(rd_state->cfg, arg_root, e_string_from_expr(scratch.arena, arg_expr, str8_zero()));
      }
    }
  }
  scratch_end(scratch);
  return view;
}

internal RD_ViewState *
rd_view_state_from_cfg(CFG_Node *cfg)
{
  RD_ViewState *view_state = &rd_nil_view_state;
  CFG_ID id = cfg->id;
  if(id != 0 &&
     id == rd_state->view_state_last_accessed_id &&
     id == rd_state->view_state_last_accessed->cfg_id)
  {
    view_state = rd_state->view_state_last_accessed;
  }
  else
  {
    U64 hash = d_hash_from_string(str8_struct(&id));
    U64 slot_idx = hash%rd_state->view_state_slots_count;
    RD_ViewStateSlot *slot = &rd_state->view_state_slots[slot_idx];
    for(RD_ViewState *v = slot->first; v != 0; v = v->hash_next)
    {
      if(v->cfg_id == id)
      {
        view_state = v;
        break;
      }
    }
  }
  if(view_state == &rd_nil_view_state)
  {
    view_state = rd_state->free_view_state;
    if(view_state)
    {
      SLLStackPop_N(rd_state->free_view_state, hash_next);
    }
    else
    {
      view_state = push_array(rd_state->arena, RD_ViewState, 1);
    }
    MemoryCopyStruct(view_state, &rd_nil_view_state);
    U64 hash = d_hash_from_string(str8_struct(&id));
    U64 slot_idx = hash%rd_state->view_state_slots_count;
    RD_ViewStateSlot *slot = &rd_state->view_state_slots[slot_idx];
    DLLPushBack_NP(slot->first, slot->last, view_state, hash_next, hash_prev);
    view_state->cfg_id = id;
    view_state->arena = arena_alloc();
    view_state->arena_reset_pos = arena_pos(view_state->arena);
    view_state->ev_view = ev_view_alloc();
  }
  if(view_state != &rd_nil_view_state)
  {
    view_state->last_frame_index_touched = rd_state->frame_index;
  }
  rd_state->view_state_last_accessed = view_state;
  rd_state->view_state_last_accessed_id = id;
  return view_state;
}

typedef struct RD_WatchRowExtrasDrawData RD_WatchRowExtrasDrawData;
struct RD_WatchRowExtrasDrawData
{
  B32 breaks_from_prev;
};

internal UI_BOX_CUSTOM_DRAW(rd_watch_row_extras_custom_draw)
{
  RD_WatchRowExtrasDrawData *draw_data = (RD_WatchRowExtrasDrawData *)user_data;
  if(draw_data->breaks_from_prev) DR_ClipScope(intersect_2f32(dr_top_clip(), box->rect))
  {
    Vec4F32 shadow_color = ui_color_from_name(str8_lit("drop_shadow"));
    R_Rect2DInst *inst = dr_rect(r2f32p(box->rect.x0, box->rect.y0, box->rect.x1, (box->rect.y0+box->rect.y1)/2), shadow_color, 0, 0, 0);
    inst->colors[Corner_01] = inst->colors[Corner_11] = v4f32(0, 0, 0, 0);
  }
}

internal void
rd_view_ui(Rng2F32 rect)
{
  ProfBeginFunction();
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *vs = rd_view_state_from_cfg(view);
  String8 view_name = view->string;
  String8 expr_string = rd_expr_from_cfg(view);
  B32 view_is_floating = 0;
  for(CFG_Node *p = view->parent; p != &cfg_nil_node; p = p->parent)
  {
    if(str8_match(p->string, str8_lit("immediate"), 0))
    {
      view_is_floating = 1;
      break;
    }
  }
  
  //////////////////////////////
  //- rjf: query extension
  //
  CFG_Node *query_root = cfg_node_child_from_string(view, str8_lit("query"));
  CFG_Node *input_root = cfg_node_child_from_string(query_root, str8_lit("input"));
  CFG_Node *cmd_root = cfg_node_child_from_string(query_root, str8_lit("cmd"));
  String8 current_input = input_root->first->string;
  B32 search_row_is_open = (vs->query_is_open);
  F32 search_row_open_t = ui_anim(ui_key_from_stringf(ui_key_zero(), "search_row_open_%p", view),
                                  (F32)!!search_row_is_open,
                                  .initial = (F32)!!search_row_is_open,
                                  .epsilon = 0.01f,
                                  .rate    = rd_state->menu_animation_rate);
  if(search_row_open_t > 0.001f)
  {
    String8 cmd_name = cmd_root->first->string;
    RD_IconKind icon = rd_icon_kind_from_code_name(cmd_name);
    RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
    
    //- rjf: store cfg's string into view's
    vs->query_string_size = Min(sizeof(vs->query_buffer), current_input.size);
    MemoryCopy(vs->query_buffer, current_input.str, vs->query_string_size);
    
    //- rjf: determine dimensions
    F32 search_row_height_target = ui_top_px_height();
    F32 search_row_height = search_row_open_t*search_row_height_target;
    search_row_height = Min(search_row_height, dim_2f32(rect).y);
    rect.y0 += search_row_height;
    rect.y0 = floor_f32(rect.y0);
    
    //- rjf: build container
    UI_Box *search_row = &ui_nil_box;
    UI_PrefHeight(ui_px(search_row_height, 1.f)) // UI_TagF("focus")
    {
      if(!vs->contents_are_focused) 
      {
        ui_set_next_border_color(ui_color_from_name(s("border")));
      }
      search_row = ui_build_box_from_stringf(UI_BoxFlag_DrawBorder|UI_BoxFlag_DrawDropShadow, "###search");
    }
    
    //- rjf: build contents
    UI_Parent(search_row) UI_WidthFill UI_HeightFill UI_Focus(vs->query_is_open && !vs->contents_are_focused ? UI_FocusKind_On : UI_FocusKind_Off)
      RD_Font(cmd_kind_info->query.flags & RD_QueryFlag_CodeInput ? RD_FontSlot_Code : RD_FontSlot_Main)
      UI_Flags(UI_BoxFlag_DisableFocusOverlay|UI_BoxFlag_DisableFocusBorder)
    {
      UI_TagF("weak")
      {
        if(cmd_name.size != 0)
        {
          ui_spacer(ui_em(0.5f, 1.f));
          UI_TextAlignment(UI_TextAlign_Center)
            UI_Transparency(1-search_row_open_t)
            UI_PrefWidth(ui_em(3.f, 1.f))
            RD_Font(RD_FontSlot_Icons)
            ui_label(rd_icon_kind_text_table[icon == RD_IconKind_Null ? RD_IconKind_Find : icon]);
          UI_Transparency(1-search_row_open_t)
            RD_Font(RD_FontSlot_Main) UI_PrefWidth(ui_text_dim(1, 1))
            UI_FontSize(ui_top_font_size()*0.85f)
            ui_label(rd_display_from_code_name(cmd_name));
        }
        else
        {
          ui_spacer(ui_em(0.5f, 1.f));
          UI_TextAlignment(UI_TextAlign_Center) RD_Font(RD_FontSlot_Icons) UI_PrefWidth(ui_em(2.f, 1.f))
            ui_label(rd_icon_kind_text_table[RD_IconKind_Find]);
        }
      }
      UI_Key line_edit_key = {0};
      RD_CellParams params = {0};
      {
        params.flags |= !!(cmd_kind_info->query.flags & RD_QueryFlag_CodeInput) * RD_CellFlag_CodeContents;
        params.flags |= RD_CellFlag_NoBackground;
        params.cursor               = &vs->query_cursor;
        params.mark                 = &vs->query_mark;
        params.edit_buffer          = vs->query_buffer;
        params.edit_string_size_out = &vs->query_string_size;
        params.edit_buffer_size     = sizeof(vs->query_buffer);
        params.pre_edit_value       = current_input;
        params.line_edit_key_out    = &line_edit_key;
      }
      UI_Transparency(1-search_row_open_t)
      {
        UI_Signal sig = rd_cellf(&params, "###search");
#if 0
        // TODO(rjf)
        if(ui_is_focus_active())
        {
          rd_set_autocomp_regs(e_eval_nil,
                               .ui_key = line_edit_key,
                               .string = str8(vs->query_buffer, vs->query_string_size), 
                               .cursor = vs->query_cursor);
        }
#endif
        if(ui_pressed(sig))
        {
          vs->query_is_open = 1;
          vs->contents_are_focused = 0;
          rd_cmd(RD_CmdKind_FocusPanel);
        }
      }
    }
    
    //- rjf: commit string to view
    if(input_root == &cfg_nil_node)
    {
      input_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, query_root, str8_lit("input"));
    }
    cfg_node_new_replace(rd_state->cfg, input_root, str8(vs->query_buffer, vs->query_string_size));
  }
  
  //////////////////////////////
  //- rjf: build main view container
  //
  UI_Box *view_container = &ui_nil_box;
  UI_WidthFill UI_HeightFill
  {
    view_container = ui_build_box_from_key(0, ui_key_zero());
  }
  
  //////////////////////////////
  //- rjf: fill view container
  //
  UI_Parent(view_container)
    UI_FontSize(rd_font_size())
    UI_PrefHeight(ui_px(floor_f32(ui_top_font_size()*rd_setting_f32_from_name(str8_lit("row_height"))), 1.f))
  {
    ////////////////////////////
    //- rjf: special-case view: "getting started"
    //
    if(0){}
    else if(str8_match(view_name, str8_lit("getting_started"), 0))
    {
      Temp scratch = scratch_begin(0, 0);
      ui_set_next_flags(UI_BoxFlag_DefaultFocusNav);
      UI_Focus(UI_FocusKind_On) UI_WidthFill UI_HeightFill UI_NamedColumn(s("empty_view"))
        UI_Padding(ui_pct(1, 0)) UI_Focus(UI_FocusKind_Null)
      {
        CFG_NodePtrList targets = cfg_node_top_level_list_from_string(scratch.arena, s("target"));
        D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
        Rng2F32 view_rect = ui_top_parent()->rect;
        
        //- rjf: icon & info
        UI_Padding(ui_em(2.f, 1.f))
        {
          //- rjf: icon
          {
            F32 icon_dim = ui_top_font_size()*10.f;
            ui_set_next_flags(UI_BoxFlag_AnimatePosY);
            UI_PrefHeight(ui_px(icon_dim, 1.f))
              UI_Row
              UI_Padding(ui_pct(1, 0))
              UI_PrefWidth(ui_px(icon_dim, 1.f))
            {
              R_Handle texture = rd_state->icon_texture;
              Vec2S32 texture_dim = r_size_from_tex2d(texture);
              ui_image(texture, R_Tex2DSampleKind_Linear, r2f32p(0, 0, texture_dim.x, texture_dim.y), v4f32(1, 1, 1, 1), 0, str8_lit(""));
            }
          }
          
          //- rjf: title
          ui_spacer(ui_em(2.f, 1.f));
          UI_WidthFill UI_PrefHeight(ui_em(2.f, 1.f))
            UI_Row
            UI_Padding(ui_pct(1, 0))
            UI_TextAlignment(UI_TextAlign_Center)
            UI_PrefWidth(ui_text_dim(1, 1))
            UI_FontSize(ui_top_font_size()*2.f)
          {
            ui_label(s(BUILD_TITLE));
          }
          
          //- rjf: info
          ui_spacer(ui_em(1.f, 1.f));
          UI_WidthFill UI_PrefHeight(ui_em(2.f, 1.f))
            UI_Row
            UI_Padding(ui_pct(1, 0))
            UI_TextAlignment(UI_TextAlign_Center)
            UI_PrefWidth(ui_text_dim(1, 1))
            UI_TagF("weak")
          {
            ui_label(s(BUILD_VERSION_STRING_LITERAL " " BUILD_RELEASE_PHASE_STRING_LITERAL));
#if defined(BUILD_GIT_HASH)
            ui_label(s(BUILD_GIT_HASH));
#endif
          }
        }
        
        //- rjf: helper for command lister activation
        UI_PrefHeight(ui_em(3.75f, 1.f))
          UI_Row
          UI_Padding(ui_pct(1, 0))
          UI_TextAlignment(UI_TextAlign_Center)
          UI_PrefWidth(ui_em(28.f, 1.f))
          UI_CornerRadius(ui_top_font_size()/2.f)
          if(ui_clicked(rd_icon_buttonf(RD_IconKind_List, 0, "Open Commands & Settings Palette")))
        {
          rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_OpenPalette].string);
        }
        
        //- rjf: targets state dependent helper
        B32 helper_built = 0;
        if(processes.count == 0)
        {
          helper_built = 1;
          switch(targets.count)
          {
            //- rjf: user has no targets. build helper for adding them
            case 0:
            {
              // rjf: drop target visualization
              ui_spacer(ui_em(2.f, 1.f));
              UI_PrefHeight(ui_em(30.f, 1.f)) UI_Row UI_Padding(ui_pct(1, 0)) UI_PrefWidth(ui_em(40.f, 1.f))
                UI_TextAlignment(UI_TextAlign_Center)
                UI_CornerRadius(ui_top_font_size()/2.f)
              {
                ui_set_next_child_layout_axis(Axis2_Y);
                UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_DrawBorder, "###add_target_drop_site");
                UI_Parent(box) UI_Padding(ui_pct(1, 0)) UI_PrefHeight(ui_em(2.5f, 1.f))
                {
                  UI_PrefHeight(ui_em(3.75f, 1.f))
                    UI_Row
                    UI_Padding(ui_pct(1, 0))
                    UI_TextAlignment(UI_TextAlign_Center)
                    UI_PrefWidth(ui_em(12.f, 1.f))
                    UI_CornerRadius(ui_top_font_size()/2.f)
                    UI_TagF("pop")
                    if(ui_clicked(rd_icon_buttonf(RD_IconKind_Add, 0, "Add Target")))
                  {
                    rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_AddTarget].string);
                  }
                  ui_spacer(ui_em(1.f, 1.f));
                  UI_TagF("weak")
                  {
                    ui_label(s("or drop target executable file"));
                  }
                }
                for(UI_Event *evt = 0; ui_next_event(&evt);)
                {
                  if(evt->kind == UI_EventKind_FileDrop &&
                     contains_2f32(view_rect, evt->pos) &&
                     evt->paths.node_count != 0)
                  {
                    rd_cmd(RD_CmdKind_AddTarget, .file_path = evt->paths.first->string);
                    ui_eat_event(evt);
                  }
                }
              }
              ui_spacer(ui_em(4.f, 1.f));
            }break;
            
            //- rjf: user has 1 target. build helper for launching it
            case 1:
            {
              ui_spacer(ui_em(1.f, 1.f));
              CFG_Node *target_cfg = cfg_node_ptr_list_first(&targets);
              D_Target target = rd_target_from_cfg(scratch.arena, target_cfg);
              String8 target_full_path = target.exe;
              String8 target_name = str8_skip_last_slash(target_full_path);
              UI_PrefHeight(ui_em(3.75f, 1.f))
                UI_Row
                UI_Padding(ui_pct(1, 0))
                UI_TextAlignment(UI_TextAlign_Center)
                UI_PrefWidth(ui_em(22.f, 1.f))
                UI_CornerRadius(ui_top_font_size()/2.f)
                UI_TagF("good_pop")
              {
                if(ui_clicked(rd_icon_buttonf(RD_IconKind_Play, 0, "Launch %S", target_name)))
                {
                  rd_cmd(RD_CmdKind_LaunchAndRun, .cfg = target_cfg->id);
                }
                ui_spacer(ui_em(1.f, 1));
                if(ui_clicked(rd_icon_buttonf(RD_IconKind_StepInto, 0, "Step Into %S", target_name)))
                {
                  rd_cmd(RD_CmdKind_LaunchAndStepInto, .cfg = target_cfg->id);
                }
              }
            }break;
            
            //- rjf: user has N targets.
            default:
            {
              helper_built = 0;
            }break;
          }
        }
      }
      scratch_end(scratch);
    }
    
    ////////////////////////////
    //- rjf: special-case view: pending
    //
    else if(str8_match(view_name, str8_lit("pending"), 0))
    {
      Temp scratch = scratch_begin(0, 0);
      typedef struct State State;
      struct State
      {
        Arena *deferred_cmd_arena;
        RD_CmdList deferred_cmds;
      };
      State *state = rd_view_state(State);
      if(state->deferred_cmd_arena == 0)
      {
        state->deferred_cmd_arena = rd_push_view_arena();
      }
      rd_store_view_loading_info(1, 0, 0);
      
      // rjf: any commands sent to this view need to be deferred until loading is complete
      for(RD_Cmd *cmd = 0; rd_next_view_cmd(&cmd);)
      {
        RD_CmdKind kind = rd_cmd_kind_from_string(cmd->name);
        switch(kind)
        {
          default:{}break;
          case RD_CmdKind_GoToLine:
          case RD_CmdKind_GoToAddress:
          case RD_CmdKind_CenterCursor:
          case RD_CmdKind_ContainCursor:
          {
            rd_cmd_list_push_new(state->deferred_cmd_arena, &state->deferred_cmds, cmd->name, cmd->regs);
          }break;
        }
      }
      
      // rjf: unpack view's target expression & hash
      E_Eval eval = e_eval_from_string(expr_string);
      Rng1U64 range = r1u64(0, 1024);
      C_Key key = rd_key_from_eval_space_range(eval.space, range, 0);
      U128 hash = c_hash_from_key(key, 0);
      
      // rjf: determine if hash's blob is ready, and which viewer to use
      B32 data_is_ready = 0;
      String8 new_view_name = {0};
      {
        Access *access = access_open();
        if(!u128_match(hash, u128_zero()))
        {
          String8 data = c_data_from_hash(access, hash);
          U64 num_utf8_bytes = 0;
          U64 num_unknown_bytes = 0;
          for(U64 idx = 0; idx < data.size && idx < range.max;)
          {
            UnicodeDecode decode = utf8_decode(data.str+idx, data.size-idx);
            if(decode.codepoint != max_U32 && (decode.inc > 1 ||
                                               (10 <= decode.codepoint && decode.codepoint <= 13) ||
                                               (32 <= decode.codepoint && decode.codepoint <= 126)))
            {
              num_utf8_bytes += decode.inc;
              idx += decode.inc;
            }
            else
            {
              num_unknown_bytes += 1;
              idx += 1;
            }
          }
          data_is_ready = 1;
          if(num_utf8_bytes > num_unknown_bytes*4 || num_unknown_bytes == 0)
          {
            new_view_name = str8_lit("text");
          }
          else
          {
            new_view_name = str8_lit("memory");
          }
        }
        access_close(access);
      }
      
      // rjf: if we don't have a viewer, just use the memory viewer.
      if(new_view_name.size == 0)
      {
        new_view_name = str8_lit("memory");
      }
      
      // rjf: if data is ready and we have the name of a new visualizer,
      // dispatch deferred commands & change this view's string to be
      // that of the new visualizer.
      if(data_is_ready && new_view_name.size != 0)
      {
        for(RD_CmdNode *cmd_node = state->deferred_cmds.first;
            cmd_node != 0;
            cmd_node = cmd_node->next)
        {
          RD_Cmd *cmd = &cmd_node->cmd;
          rd_push_cmd(cmd->name, cmd->regs);
        }
        CFG_Node *view = cfg_node_from_id(rd_regs()->view);
        cfg_node_equip_string(rd_state->cfg, view, new_view_name);
        RD_ViewState *vs = rd_view_state_from_cfg(view);
        for(RD_ArenaExt *ext = vs->first_arena_ext; ext != 0; ext = ext->next)
        {
          arena_release(ext->arena);
        }
        arena_pop_to(vs->arena, vs->arena_reset_pos);
        vs->user_data = 0;
        vs->first_arena_ext = vs->last_arena_ext = 0;
      }
      
      // rjf: if we don't have a viewer, for whatever reason, then just
      // close the tab.
      if(data_is_ready && new_view_name.size == 0)
      {
        rd_cmd(RD_CmdKind_CloseTab);
      }
      
      scratch_end(scratch);
    }
    
    ////////////////////////////
    //- rjf: watch view
    //
    else if(str8_match(view_name, str8_lit("watch"), 0))
    {
      Temp scratch = scratch_begin(0, 0);
      RD_Font(RD_FontSlot_Code)
      {
        if(expr_string.size == 0)
        {
          expr_string = str8f(scratch.arena, "query:config.$%I64x.watch_expressions", rd_regs()->view);
        }
        E_Eval eval = e_eval_from_string(expr_string);
        RD_WatchViewState *ewv = rd_view_state(RD_WatchViewState);
        UI_ScrollPt2 scroll_pos = rd_view_scroll_pos();
        F32 entity_hover_t_rate = rd_setting_b32_from_name(str8_lit("hover_animations")) ? (1 - pow_f32(2, (-60.f * rd_state->frame_dt))) : 1.f;
        B32 is_first_frame = 0;
        if(ewv->initialized == 0)
        {
          is_first_frame = 1;
          ewv->initialized = 1;
          ewv->filter_arena = rd_push_view_arena();
          ewv->text_edit_arena = rd_push_view_arena();
        }
        
        //////////////////////////////
        //- rjf: adjust locked expressions which have been invalidated
        //
        for(CFG_Node *child = view->first; child != &cfg_nil_node; child = child->next)
        {
          if(rd_cfg_is_project_filtered(child)) { continue; }
          if(str8_match(child->string, s("watch_expression"), 0))
          {
            CFG_Node *locked = cfg_node_child_from_string(child, s("locked"));
            if(locked != &cfg_nil_node)
            {
              CFG_Node *pid_cfg = cfg_node_child_from_string_or_alloc(rd_state->cfg, locked, s("pid"));
              U64 pid = u64_from_str8(pid_cfg->first->string, 10);
              D_Entity *process = d_process_from_os_id(pid);
              if(process == &d_entity_nil)
              {
                D_Entity *current_process = d_entity_from_handle(rd_regs()->process);
                if(current_process != &d_entity_nil)
                {
                  cfg_node_new_replacef(rd_state->cfg, pid_cfg, "%I64u", current_process->os_id);
                }
                else
                {
                  cfg_node_release(rd_state->cfg, locked);
                }
              }
            }
          }
        }
        
        //////////////////////////////
        //- rjf: unpack arguments
        //
        B32 is_autocomplete = cfg_node_child_from_string(view, str8_lit("autocomplete")) != &cfg_nil_node;
        EV_View *eval_view = rd_view_eval_view();
        F32 row_height_px = ui_top_px_height();
        S64 num_possible_visible_rows = (S64)(dim_2f32(rect).y/row_height_px);
        F32 row_string_max_size_px = dim_2f32(rect).x;
        EV_StringFlags string_flags = EV_StringFlag_ReadOnlyDisplayRules|rd_state->eval_viz_base_string_flags;
        if(is_autocomplete)
        {
          string_flags |= EV_StringFlag_DisablePrettyNames;
        }
        String8 filter = rd_view_query_input();
        Vec4F32 pop_background_rgba = {0};
        UI_TagF("pop") pop_background_rgba = ui_color_from_name(str8_lit("background"));
        
        //////////////////////////////
        //- rjf: whenever the filter changes, we want to reset the cursor/mark state
        //
        if(!str8_match(filter, ewv->last_filter, 0))
        {
          MemoryZeroStruct(&ewv->cursor);
          MemoryZeroStruct(&ewv->mark);
          MemoryZeroStruct(&ewv->next_cursor);
          MemoryZeroStruct(&ewv->next_mark);
          arena_clear(ewv->filter_arena);
          ewv->last_filter = push_str8_copy(ewv->filter_arena, filter);
        }
        
        //////////////////////////////
        //- rjf: decide if root should be implicit
        //
        // "implicit" means -> root is automatically expanded, row depth is 1 less than the
        // block tree structure would suggest. this would be used if the root is, for instance,
        // the "collection of all watches", to build a watch window. but this behavior is not
        // as desirable if we are just using some other expression as the root.
        //
        B32 implicit_root = (cfg_node_child_from_string(cfg_node_from_id(rd_regs()->view), str8_lit("explicit_root")) == &cfg_nil_node);
        
        //////////////////////////////
        //- rjf: get root contextual expression
        //
        String8 ctx_expr = cfg_node_child_from_string(cfg_node_from_id(rd_regs()->view), s("context_expression"))->first->string;
        
        //////////////////////////////
        //- rjf: decide single-click-to-activate preference
        //
        B32 prefer_single_click_to_activate = (cfg_node_child_from_string(cfg_node_from_id(rd_regs()->view), str8_lit("activate_with_single_click")) != &cfg_nil_node);
        
        //////////////////////////////
        //- rjf: determine autocompletion string
        //
        String8 autocomplete_hint_string = ui_autocomplete_string();
        
        //////////////////////////////
        //- rjf: process commands
        //
        for(RD_Cmd *cmd = 0; rd_next_view_cmd(&cmd);)
        {
          RD_CmdKind kind = rd_cmd_kind_from_string(cmd->name);
          switch(kind)
          {
            default:{}break;
            case RD_CmdKind_Search:
            case RD_CmdKind_SearchBackwards:
            {
              vs->query_is_open = 0;
            }break;
          }
        }
        
        //////////////////////////////
        //- rjf: consume events & perform navigations/edits - calculate state
        //
        EV_BlockTree block_tree = {0};
        EV_BlockRangeList block_ranges = {0};
        UI_ScrollListRowBlockArray row_blocks = {0};
        Vec2S64 cursor_tbl = {0};
        Vec2S64 mark_tbl = {0};
        Rng2S64 selection_tbl = {0};
        ProfScope("consume events & perform navigations/edits - calculate state") UI_Focus(UI_FocusKind_On)
        {
          B32 state_dirty = 1;
          B32 snap_to_cursor = 0;
          B32 cursor_dirty__tbl = 0;
          for(UI_Event *event = 0;;)
          {
            //////////////////////////
            //- rjf: state -> viz blocks
            //
            if(state_dirty) ProfScope("state -> viz blocks")
            {
              eval = e_eval_from_string(eval.string);
              MemoryZeroStruct(&block_tree);
              MemoryZeroStruct(&block_ranges);
              if(implicit_root || is_first_frame)
              {
                ev_key_set_expansion(eval_view, ev_key_root(), ev_key_make(ev_hash_from_key(ev_key_root()), 1), 1);
              }
              block_tree   = ev_block_tree_from_eval(scratch.arena, eval_view, filter, eval);
              block_ranges = ev_block_range_list_from_tree(scratch.arena, &block_tree);
              if(implicit_root && block_ranges.first != 0)
              {
                block_ranges.count -= 1;
                block_ranges.first = block_ranges.first->next;
              }
            }
            
            //////////////////////////
            //- rjf: block ranges -> ui row blocks
            //
            ProfScope("block ranges -> ui row blocks")
            {
              UI_ScrollListRowBlockChunkList row_block_chunks = {0};
              for(EV_BlockRangeNode *n = block_ranges.first; n != 0; n = n->next)
              {
                UI_ScrollListRowBlock block = {0};
                block.row_count  = dim_1u64(n->v.range);
                block.item_count = n->v.block->viz_expand_info.single_item ? 1 : dim_1u64(n->v.range);
                ui_scroll_list_row_block_chunk_list_push(scratch.arena, &row_block_chunks, 256, &block);
              }
              row_blocks = ui_scroll_list_row_block_array_from_chunk_list(scratch.arena, &row_block_chunks);
            }
            
            //////////////////////////
            //- rjf: conclude state update
            //
            if(state_dirty)
            {
              state_dirty = 0;
            }
            
            //////////////////////////////
            //- rjf: 2D table coordinates * blocks -> stable cursor state
            //
            if(cursor_dirty__tbl)
            {
              cursor_dirty__tbl = 0;
              struct
              {
                RD_WatchPt *pt_state;
                Vec2S64 pt_tbl;
              }
              points[] =
              {
                {&ewv->cursor, cursor_tbl},
                {&ewv->mark, mark_tbl},
              };
              for(U64 point_idx = 0; point_idx < ArrayCount(points); point_idx += 1)
              {
                EV_Key last_key = points[point_idx].pt_state->key;
                EV_Key last_parent_key = points[point_idx].pt_state->parent_key;
                points[point_idx].pt_state[0] = rd_watch_pt_from_tbl(&block_ranges, points[point_idx].pt_tbl);
                if(ev_key_match(ev_key_zero(), points[point_idx].pt_state->key) && points[point_idx].pt_tbl.y != 0)
                {
                  points[point_idx].pt_state->key = last_parent_key;
                  EV_ExpandNode *node = ev_expand_node_from_key(eval_view, last_parent_key);
                  for(EV_ExpandNode *n = node; n != 0; n = n->parent)
                  {
                    points[point_idx].pt_state->key = n->key;
                    if(n->expanded == 0)
                    {
                      break;
                    }
                  }
                }
                if(point_idx == 0 &&
                   (!ev_key_match(ewv->cursor.key, last_key) ||
                    !ev_key_match(ewv->cursor.parent_key, last_parent_key)))
                {
                  ewv->text_editing = 0;
                }
              }
              ewv->next_cursor = ewv->cursor;
              ewv->next_mark = ewv->mark;
            }
            
            //////////////////////////
            //- rjf: stable cursor state * blocks -> 2D table coordinates
            //
            EV_WindowedRowList mark_rows = {0};
            Rng2S64 cursor_tbl_range = {0};
            {
              // rjf: compute 2d table coordinates
              cursor_tbl = rd_tbl_from_watch_pt(&block_ranges, ewv->cursor);
              mark_tbl = rd_tbl_from_watch_pt(&block_ranges, ewv->mark);
              
              // rjf: compute legal coordinate range, given selection-defining row
              Rng1S64 cursor_x_range = {0};
              {
                EV_Row *row = ev_row_from_num(scratch.arena, eval_view, &block_ranges, mark_tbl.y);
                RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                cursor_x_range = r1s64(0, (S64)row_info.cells.count-1);
              }
              cursor_tbl_range = r2s64(v2s64(cursor_x_range.min, 0), v2s64(cursor_x_range.max, block_tree.total_item_count - implicit_root));
              
              // rjf: clamp x positions of cursor/mark tbl
              for EachEnumVal(Axis2, axis)
              {
                cursor_tbl.v[axis] = clamp_1s64(r1s64(cursor_tbl_range.min.v[axis], cursor_tbl_range.max.v[axis]), cursor_tbl.v[axis]);
                mark_tbl.v[axis] = clamp_1s64(r1s64(cursor_tbl_range.min.v[axis], cursor_tbl_range.max.v[axis]), mark_tbl.v[axis]);
              }
              
              // rjf: form selection range table coordinates
              selection_tbl = r2s64p(Min(cursor_tbl.x, mark_tbl.x), Min(cursor_tbl.y, mark_tbl.y),
                                     Max(cursor_tbl.x, mark_tbl.x), Max(cursor_tbl.y, mark_tbl.y));
            }
            
            //////////////////////////
            //- rjf: [table] snap to cursor
            //
            if(snap_to_cursor)
            {
              Rng1S64 global_vnum_range  = r1s64(1, block_tree.total_row_count+1);
              if(contains_1s64(global_vnum_range, cursor_tbl.y))
              {
                UI_ScrollPt *scroll_pt = &scroll_pos.y;
                
                //- rjf: compute visible row range
                Rng1S64 visible_row_num_range = r1s64(scroll_pt->idx + 1 - !!(scroll_pt->off < 0),
                                                      scroll_pt->idx + 1 + num_possible_visible_rows);
                
                //- rjf: compute cursor row range from cursor item
                Rng1S64 cursor_visibility_row_num_range = {0};
                cursor_visibility_row_num_range.min = ev_vnum_from_num(&block_ranges, cursor_tbl.y) - 1;
                cursor_visibility_row_num_range.max = cursor_visibility_row_num_range.min + 3;
                
                //- rjf: compute deltas & apply
                S64 min_delta = Min(0, cursor_visibility_row_num_range.min-visible_row_num_range.min);
                S64 max_delta = Max(0, cursor_visibility_row_num_range.max-visible_row_num_range.max);
                S64 new_num = (S64)scroll_pt->idx + 1 + min_delta + max_delta;
                new_num = clamp_1s64(global_vnum_range, new_num);
                if(new_num > 0)
                {
                  U64 new_idx = (U64)(new_num - 1);
                  ui_scroll_pt_target_idx(scroll_pt, new_idx);
                }
              }
            }
            
            //////////////////////////////
            //- rjf: apply cursor/mark rugpull change
            //
            B32 cursor_rugpull = 0;
            if(!rd_watch_pt_match(ewv->cursor, ewv->next_cursor))
            {
              cursor_rugpull = 1;
              ewv->cursor = ewv->next_cursor;
              ewv->mark = ewv->next_mark;
            }
            
            //////////////////////////
            //- rjf: grab next event, if any - otherwise exit the loop, as we now have
            // the most up-to-date state
            //
            B32 next_event_good = ui_next_event(&event);
            if(!cursor_rugpull && (!next_event_good || !ui_is_focus_active()))
            {
              break;
            }
            UI_Event dummy_evt = zero_struct;
            UI_Event *evt = &dummy_evt;
            if(next_event_good)
            {
              evt = event;
            }
            B32 taken = 0;
            
            //////////////////////////////
            //- rjf: consume query-completion events, if this view is being used as a lister
            //
            {
              if(evt->kind == UI_EventKind_Press &&
                 evt->slot == UI_EventActionSlot_Accept &&
                 selection_tbl.min.y == selection_tbl.max.y &&
                 (cfg_node_child_from_string(view, str8_lit("lister")) != &cfg_nil_node))
              {
                CFG_Node *query = cfg_node_child_from_string(view, str8_lit("query"));
                CFG_Node *cmd = cfg_node_child_from_string(query, str8_lit("cmd"));
                String8 cmd_name = cmd->first->string;
                
                // rjf: if we have no selection, just pick the first row
                B32 default_selection = 0;
                EV_Row *row = 0;
                if(selection_tbl.min.y == 0 && selection_tbl.max.y == 0)
                {
                  row = ev_row_from_num(scratch.arena, eval_view, &block_ranges, 1);
                  default_selection = 1;
                }
                
                // rjf: if we do have a selection, compute that row
                else
                {
                  row = ev_row_from_num(scratch.arena, eval_view, &block_ranges, selection_tbl.min.y);
                }
                
                // rjf: default selection, and we're making new item? -> pick currently browsed string
                if(cfg_node_child_from_string(view, s("create_new")) != &cfg_nil_node && default_selection)
                {
                  taken = 1;
                  rd_cmd(RD_CmdKind_CompleteQuery, .file_path = current_input);
                }
                
                // rjf: use row to complete query
                else if(row->eval.expr != &e_expr_nil)
                {
                  taken = 1;
                  E_Eval eval = row->eval;
                  
                  // rjf: if we have a specific command we are trying to complete, then
                  // fill registers based on this row's evaluation.
                  if(cmd_name.size != 0) switch(eval.space.kind)
                  {
                    default:
                    {
                      U64 voff = 0;
                      DI_Key dbgi_key = {0};
                      if(eval.space.kind == D_EvalSpaceKind_Entity)
                      {
                        U64 vaddr = eval.value.u64;
                        D_Entity *process = rd_ctrl_entity_from_eval_space(eval.space);
                        D_Entity *module = d_module_from_process_vaddr(process, vaddr);
                        dbgi_key = d_dbgi_key_from_module(module);
                        voff = d_voff_from_vaddr(module, vaddr);
                      }
                      else
                      {
                        voff = eval.value.u64;
                        E_DbgInfo *dbg_info = e_dbg_info_from_type_key(eval.irtree.type_key);
                        dbgi_key = dbg_info->dbgi_key;
                      }
                      {
                        Access *access = access_open();
                        RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
                        String8 name = {0};
                        if(name.size == 0)
                        {
                          RDI_Symbol *procedure = rdi_procedure_from_voff(rdi, voff);
                          name.str = rdi_name_from_procedure(rdi, procedure, &name.size);
                        }
                        if(name.size == 0)
                        {
                          RDI_Symbol *gvar = rdi_global_variable_from_voff(rdi, voff);
                          name.str = rdi_string_from_idx(rdi, gvar->name_string_idx, &name.size);
                        }
                        if(name.size != 0)
                        {
                          rd_cmd(RD_CmdKind_CompleteQuery, .string = name);
                        }
                        access_close(access);
                      }
                    }break;
                    case E_SpaceKind_File:
                    case E_SpaceKind_FileSystem:
                    {
                      E_Type *type = e_type_from_key(eval.irtree.type_key);
                      String8 file = rd_file_path_from_eval(scratch.arena, eval);
                      if(str8_match(type->name, s("folder"), 0))
                      {
                        String8 new_input_string = str8f(scratch.arena, "%S/", file);
                        rd_cmd(RD_CmdKind_UpdateQuery, .string = new_input_string);
                      }
                      else
                      {
                        rd_cmd(RD_CmdKind_CompleteQuery, .file_path = file);
                      }
                    }break;
                    case RD_EvalSpaceKind_MetaCfg:
                    {
                      CFG_Node *cfg = rd_cfg_from_eval_space(eval.space);
                      rd_cmd(RD_CmdKind_CompleteQuery, .cfg = cfg->id);
                    }break;
                    case RD_EvalSpaceKind_MetaCtrlEntity:
                    {
                      D_Entity *entity = rd_ctrl_entity_from_eval_space(eval.space);
                      RD_RegsScope(.ctrl_entity = entity->handle)
                      {
                        if(0){}
                        else if(entity->kind == D_EntityKind_Thread)  { rd_regs()->thread = entity->handle; }
                        else if(entity->kind == D_EntityKind_Module)  { rd_regs()->module = entity->handle; }
                        else if(entity->kind == D_EntityKind_Process) { rd_regs()->process = entity->handle; }
                        else if(entity->kind == D_EntityKind_Server)  { rd_regs()->server = entity->handle; }
                        rd_cmd(RD_CmdKind_CompleteQuery);
                      }
                    }break;
                    case RD_EvalSpaceKind_MetaUnattachedProcess:
                    {
                      U64 pid = eval.value.u128.u64[0];
                      rd_cmd(RD_CmdKind_CompleteQuery, .pid = pid);
                    }break;
                    case RD_EvalSpaceKind_MetaCmd:
                    {
                      String8 cmd_name = rd_cmd_name_from_eval(eval);
                      rd_cmd(RD_CmdKind_CompleteQuery, .cmd_name = cmd_name);
                    }break;
                    case RD_EvalSpaceKind_MetaTheme:
                    {
                      String8 name = e_string_from_id(eval.value.u64);
                      rd_cmd(RD_CmdKind_CompleteQuery, .string = name);
                    }break;
                  }
                  
                  // rjf: if we do not have a specific command, then we can just
                  // pick a sensible default based on what was selected.
                  if(cmd_name.size == 0)
                  {
                    B32 did_cmd = 1;
                    switch(eval.space.kind)
                    {
                      default:
                      {
                        // rjf: unpack voff / dbgi key from evaluation
                        U64 voff = 0;
                        DI_Key dbgi_key = {0};
                        if(eval.space.kind == D_EvalSpaceKind_Entity)
                        {
                          U64 vaddr = eval.value.u64;
                          D_Entity *process = rd_ctrl_entity_from_eval_space(eval.space);
                          D_Entity *module = d_module_from_process_vaddr(process, vaddr);
                          dbgi_key = d_dbgi_key_from_module(module);
                          voff = d_voff_from_vaddr(module, vaddr);
                        }
                        else
                        {
                          voff = eval.value.u64;
                          E_DbgInfo *dbg_info = e_dbg_info_from_type_key(eval.irtree.type_key);
                          dbgi_key = dbg_info->dbgi_key;
                        }
                        
                        // rjf: map voff / dbgi key to name
                        String8 name = {0};
                        B32 nav_to_name = 0;
                        {
                          Access *access = access_open();
                          RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 1, 0);
                          if(name.size == 0)
                          {
                            RDI_Symbol *procedure = rdi_procedure_from_voff(rdi, voff);
                            name = fully_qualified_str8_from_rdi_symbol(scratch.arena, rdi, procedure);
                            nav_to_name = (name.size != 0);
                          }
                          if(name.size == 0)
                          {
                            RDI_Symbol *gvar = rdi_global_variable_from_voff(rdi, voff);
                            name = fully_qualified_str8_from_rdi_symbol(scratch.arena, rdi, gvar);
                          }
                          access_close(access);
                        }
                        
                        // rjf: go to name if we can, otherwise just evaluate it in a sub-query
                        if(name.size != 0 && nav_to_name)
                        {
                          rd_cmd(RD_CmdKind_GoToName, .string = name);
                        }
                        else
                        {
                          rd_cmd(RD_CmdKind_CancelAllQueries);
                          rd_cmd(RD_CmdKind_PushQuery, .expr = e_string_from_expr(scratch.arena, eval.expr, str8_zero()));
                        }
                      }break;
                      case E_SpaceKind_File:
                      case E_SpaceKind_FileSystem:
                      {
                        String8 file = rd_file_path_from_eval(scratch.arena, eval);
                        rd_cmd(RD_CmdKind_FindCodeLocation, .file_path = file, .vaddr = 0, .prefer_new_tab = cfg_node_child_from_string(view, s("prefer_new_tab")) != &cfg_nil_node);
                      }break;
                      case RD_EvalSpaceKind_MetaCfg:
                      {
                        CFG_Node *cfg = rd_cfg_from_eval_space(eval.space);
                        if(str8_match(cfg->string, str8_lit("recent_project"), 0))
                        {
                          rd_cmd(RD_CmdKind_OpenRecentProject, .cfg = cfg->id);
                        }
                        else if(e_type_kind_from_key(e_type_key_unwrap(eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative)) == E_TypeKind_Set)
                        {
                          rd_cmd(RD_CmdKind_CancelAllQueries);
                          rd_cmd(RD_CmdKind_PushQuery, .expr = e_full_expr_string_from_key(scratch.arena, eval.key));
                        }
                        else
                        {
                          did_cmd = 0;
                        }
                      }break; 
                      case RD_EvalSpaceKind_MetaQuery:
                      {
                        rd_cmd(RD_CmdKind_CancelAllQueries);
                        rd_cmd(RD_CmdKind_PushQuery, .expr = e_full_expr_string_from_key(scratch.arena, eval.key));
                      }break;
                      case RD_EvalSpaceKind_MetaUnattachedProcess:
                      {
                        U64 pid = eval.value.u128.u64[0];
                      }break;
                      case RD_EvalSpaceKind_MetaCmd:
                      {
                        String8 cmd_name = rd_cmd_name_from_eval(eval);
                        RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
                        RD_RegsScope()
                        {
                          RD_RegSlot ctx_filled_reg_slot = rd_regs_fill_slot_from_cell_ctx(ctx_expr, row);
                          if(ctx_filled_reg_slot == cmd_kind_info->query.slot || !(cmd_kind_info->query.flags & RD_QueryFlag_Required))
                          {
                            rd_push_cmd(cmd_name, rd_regs());
                          }
                          else
                          {
                            rd_cmd(RD_CmdKind_RunCommand, .cmd_name = cmd_name);
                          }
                        }
                      }break;
                      case RD_EvalSpaceKind_MetaCtrlEntity:
                      {
                        D_Entity *entity = rd_ctrl_entity_from_eval_space(eval.space);
                        rd_cmd(RD_CmdKind_CancelAllQueries);
                        rd_cmd(RD_CmdKind_PushQuery, .expr = push_str8f(scratch.arena, "query:control.%S", d_string_from_handle(scratch.arena, entity->handle)));
                      }break;
                    }
                    if(did_cmd)
                    {
                      rd_cmd(RD_CmdKind_CompleteQuery);
                    }
                    else
                    {
                      taken = 0;
                    }
                  }
                }
              }
            }
            
            //////////////////////////
            //- rjf: begin editing on some operations
            //
            if(!ewv->text_editing &&
               (evt->kind == UI_EventKind_Text ||
                evt->flags & UI_EventFlag_Paste ||
                (evt->kind == UI_EventKind_Press && evt->slot == UI_EventActionSlot_Edit)) &&
               selection_tbl.min.x == selection_tbl.max.x &&
               (selection_tbl.min.y != 0 || selection_tbl.max.y != 0))
            {
              Vec2S64 selection_dim = dim_2s64(selection_tbl);
              arena_clear(ewv->text_edit_arena);
              ewv->text_edit_state_slots_count = u64_up_to_pow2(selection_dim.y+1);
              ewv->text_edit_state_slots_count = Max(ewv->text_edit_state_slots_count, 64);
              ewv->text_edit_state_slots = push_array(ewv->text_edit_arena, RD_WatchViewTextEditState*, ewv->text_edit_state_slots_count);
              EV_WindowedRowList rows = ev_rows_from_num_range(scratch.arena, eval_view, &block_ranges, r1u64(selection_tbl.min.y, selection_tbl.max.y+1));
              EV_WindowedRowNode *row_node = rows.first;
              B32 any_edits_started = 0;
              for(S64 y = selection_tbl.min.y; row_node != 0 && y <= selection_tbl.max.y; y += 1, row_node = row_node->next)
              {
                EV_Row *row = &row_node->row;
                RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                S64 cell_x = 0;
                for(RD_WatchCell *cell = row_info.cells.first; cell != 0; cell = cell->next, cell_x += 1)
                {
                  if(cell_x < selection_tbl.min.x || selection_tbl.max.x < cell_x)
                  {
                    continue;
                  }
                  RD_WatchRowCellInfo cell_info = rd_info_from_watch_row_cell(scratch.arena, row, string_flags & (~EV_StringFlag_ReadOnlyDisplayRules), &row_info, cell, ui_top_font(), ui_top_font_size(), row_string_max_size_px);
                  if(cell_info.flags & RD_WatchCellFlag_CanEdit)
                  {
                    any_edits_started = 1;
                    String8 string = {0};
                    if(cell_info.flags & RD_WatchCellFlag_NoEval)
                    {
                      string = cell->eval.string;
                    }
                    else
                    {
                      string = dr_string_from_fstrs(scratch.arena, &cell_info.eval_fstrs);
                    }
                    string.size = Min(string.size, sizeof(ewv->dummy_text_edit_state.input_buffer));
                    RD_WatchPt pt = {row->block->key, row->key, rd_id_from_watch_cell(cell)};
                    U64 hash = ev_hash_from_key(pt.key);
                    U64 slot_idx = hash%ewv->text_edit_state_slots_count;
                    RD_WatchViewTextEditState *edit_state = push_array(ewv->text_edit_arena, RD_WatchViewTextEditState, 1);
                    SLLStackPush_N(ewv->text_edit_state_slots[slot_idx], edit_state, pt_hash_next);
                    edit_state->pt           = pt;
                    edit_state->cursor       = string.size;
                    edit_state->mark         = 0;
                    edit_state->input_size   = string.size;
                    MemoryCopy(edit_state->input_buffer, string.str, string.size);
                    edit_state->initial_size = string.size;
                    MemoryCopy(edit_state->initial_buffer, string.str, string.size);
                  }
                }
              }
              ewv->text_editing = any_edits_started;
            }
            
            //////////////////////////
            //- rjf: [table] do cell-granularity multi-cursor 'accept' operations (expansions / etc.); if
            // cannot apply to multi-cursor, then just don't take the event
            //
            if(!ewv->text_editing && evt->slot == UI_EventActionSlot_Accept &&
               (selection_tbl.min.y != 0 || selection_tbl.max.y != 0) &&
               (selection_tbl.max.y - selection_tbl.min.y > 0))
            {
              EV_WindowedRowList rows = ev_rows_from_num_range(scratch.arena, eval_view, &block_ranges, r1u64(selection_tbl.min.y, selection_tbl.max.y+1));
              EV_WindowedRowNode *row_node = rows.first;
              if(row_node != 0)
              {
                taken = 1;
                for(S64 y = selection_tbl.min.y; y <= selection_tbl.max.y && row_node != 0; y += 1, row_node = row_node->next)
                {
                  // rjf: unpack row info
                  EV_Row *row = &row_node->row;
                  RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                  
                  // rjf: loop through X selections and perform operations for each
                  for(S64 x = selection_tbl.min.x; x <= selection_tbl.max.x; x += 1)
                  {
#if 0 // TODO(rjf): @cfg (multicursor watch window press operations)
                    //- rjf: determine operation for this cell
                    typedef enum OpKind
                    {
                      OpKind_Null,
                      OpKind_DoExpand,
                    }
                    OpKind;
                    OpKind kind = OpKind_Null;
                    switch(row_kind)
                    {
                      default:{}break;
                      case RD_WatchViewRowKind_Normal:
                      {
                        RD_WatchViewColumn *col = rd_watch_view_column_from_x(ewv, x);
                        switch(col->kind)
                        {
                          default:{}break;
                          case RD_WatchViewColumnKind_Expr: {kind = OpKind_DoExpand;}break;
                        }
                      }break;
                      case RD_WatchViewRowKind_PrettyEntityControls:
                      if((!rd_entity_is_nil(row_info.collection_entity) || row_info.collection_ctrl_entity != &d_entity_nil) && selection_tbl.min.x == 1 && selection_tbl.max.x == 1)
                      {
                        kind = OpKind_DoExpand;
                      }break;
                    }
                    
                    //- rjf: perform operation
                    switch(kind)
                    {
                      default:{taken = 0;}break;
                      case OpKind_DoExpand:
                      if(ev_row_is_expandable(row))
                      {
                        B32 is_expanded = ev_expansion_from_key(eval_view, row->key);
                        ev_key_set_expansion(eval_view, row->block->key, row->key, !is_expanded);
                      }break;
                    }
#endif
                  }
                }
              }
            }
            
            //////////////////////////
            //- rjf: [table] do cell-granularity lock operations
            //
            if(!ewv->text_editing &&
               (evt->slot == UI_EventActionSlot_Lock ||
                evt->slot == UI_EventActionSlot_Unlock ||
                evt->slot == UI_EventActionSlot_ToggleLock) &&
               (selection_tbl.min.y != 0 || selection_tbl.max.y != 0))
            {
              EV_WindowedRowList rows = ev_rows_from_num_range(scratch.arena, eval_view, &block_ranges, r1u64(selection_tbl.min.y, selection_tbl.max.y+1));
              EV_WindowedRowNode *row_node = rows.first;
              if(row_node != 0)
              {
                taken = 1;
                B32 next_locked = 0;
                B32 found_next_locked = 0;
                for(S64 y = selection_tbl.min.y; y <= selection_tbl.max.y && row_node != 0; y += 1, row_node = row_node->next)
                {
                  // rjf: unpack row info
                  EV_Row *row = &row_node->row;
                  RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                  CFG_Node *cfg = row_info.group_cfg_child;
                  
                  // rjf: determine if row can be locked
                  B32 row_can_be_locked = 0;
                  if(str8_match(row_info.group_cfg_name, s("watch_expression"), 0) &&
                     cfg != &cfg_nil_node &&
                     row->eval.string.size != 0)
                  {
                    E_Space space = row->eval.space;
                    D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
                    B32 is_memory_eval = (space.kind == D_EvalSpaceKind_Entity && entity->kind == D_EntityKind_Process);
                    row_can_be_locked = (is_memory_eval &&
                                         (row->eval.irtree.mode == E_Mode_Offset ||
                                          (row->eval.irtree.mode == E_Mode_Value &&
                                           e_type_kind_is_pointer_or_ref(e_type_kind_from_key(e_type_key_unwrap(row->eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative))))));
                  }
                  
                  // rjf: determine if row is locked
                  B32 row_is_locked = (cfg_node_child_from_string(cfg, s("locked")) != &cfg_nil_node);
                  if(row_can_be_locked && !found_next_locked)
                  {
                    found_next_locked = 1;
                    next_locked = !row_is_locked;
                  }
                  
                  // rjf: toggle lock on row
                  if(row_can_be_locked)
                  {
                    if(next_locked)
                    {
                      E_Space space = row->eval.space;
                      D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
                      CFG_Node *locked = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, s("locked"));
                      cfg_node_release_all_children(rd_state->cfg, locked);
                      CFG_Node *mid = cfg_node_new(rd_state->cfg, locked, s("mid"));
                      cfg_node_newf(rd_state->cfg, mid, "%I64u", entity->handle.server_id);
                      CFG_Node *pid = cfg_node_new(rd_state->cfg, locked, s("pid"));
                      cfg_node_newf(rd_state->cfg, pid, "%I64u", entity->os_id);
                      CFG_Node *addr = cfg_node_new(rd_state->cfg, locked, s("addr"));
                      cfg_node_newf(rd_state->cfg, addr, "0x%I64x", row->eval.value.u64);
                      CFG_Node *type = cfg_node_new(rd_state->cfg, locked, s("type"));
                      cfg_node_new(rd_state->cfg, type, e_type_string_from_key(scratch.arena, row->eval.irtree.type_key));
                    }
                    else
                    {
                      cfg_node_release(rd_state->cfg, cfg_node_child_from_string(cfg, s("locked")));
                    }
                  }
                }
              }
            }
            
            //////////////////////////
            //- rjf: [text] apply textual edits
            //
            if(ewv->text_editing)
            {
              B32 editing_complete = ((evt->kind == UI_EventKind_Press && (evt->slot == UI_EventActionSlot_Cancel || evt->slot == UI_EventActionSlot_Accept)) ||
                                      (evt->kind == UI_EventKind_Navigate && evt->delta_2s32.y != 0) ||
                                      cursor_rugpull);
              rd_state->text_edit_mode = 1;
              if(editing_complete ||
                 ((evt->kind == UI_EventKind_Edit ||
                   evt->kind == UI_EventKind_Navigate ||
                   evt->kind == UI_EventKind_Text) &&
                  evt->delta_2s32.y == 0))
              {
                taken = 1;
                EV_WindowedRowList rows = ev_rows_from_num_range(scratch.arena, eval_view, &block_ranges, r1u64(selection_tbl.min.y, selection_tbl.max.y+1));
                EV_WindowedRowNode *row_node = rows.first;
                for(S64 y = selection_tbl.min.y; row_node != 0 && y <= selection_tbl.max.y; y += 1, row_node = row_node->next)
                {
                  EV_Row *row = &row_node->row;
                  RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                  S64 cell_x = 0;
                  for(RD_WatchCell *cell = row_info.cells.first; cell != 0; cell = cell->next, cell_x += 1)
                  {
                    if(cell_x < selection_tbl.min.x || selection_tbl.max.x < cell_x)
                    {
                      continue;
                    }
                    RD_WatchPt pt = {row->block->key, row->key, rd_id_from_watch_cell(cell)};
                    RD_WatchViewTextEditState *edit_state = rd_watch_view_text_edit_state_from_pt(ewv, pt);
                    String8 string = str8(edit_state->input_buffer, edit_state->input_size);
                    UI_TxtOp op = ui_single_line_txt_op_from_event(scratch.arena, evt, string, r1u64(0, string.size), edit_state->cursor, edit_state->mark);
                    
                    // rjf: copy
                    if(evt->flags & UI_EventFlag_Copy && selection_tbl.min.x == selection_tbl.max.x && selection_tbl.min.y == selection_tbl.max.y)
                    {
                      wm_set_clipboard_text(op.copy);
                    }
                    
                    // rjf: any valid *additive* op & autocomplete hint? -> perform autocomplete first, then re-compute op
                    if(!(evt->flags & UI_EventFlag_Delete) && autocomplete_hint_string.size != 0)
                    {
                      String8 autocomplete_string = ui_autocomplete();
                      CFG_Node *window = cfg_node_from_id(rd_regs()->window);
                      RD_WindowState *ws = rd_window_state_from_cfg(window);
                      RD_AutocompCursorInfo *autocomp_cursor_info = &ws->autocomp_cursor_info;
                      String8 new_string = ui_push_string_replace_range(scratch.arena, string, autocomp_cursor_info->replaced_range, autocomplete_string);
                      new_string.size = Min(sizeof(edit_state->input_buffer), new_string.size);
                      MemoryCopy(edit_state->input_buffer, new_string.str, new_string.size);
                      edit_state->input_size = new_string.size;
                      edit_state->cursor = edit_state->mark = autocomp_cursor_info->replaced_range.min+autocomplete_string.size;
                      string = str8(edit_state->input_buffer, edit_state->input_size);
                      op = ui_single_line_txt_op_from_event(scratch.arena, evt, string, r1u64(0, string.size), edit_state->cursor, edit_state->mark);
                    }
                    
                    // rjf: cancel? -> revert to initial string
                    if(editing_complete && evt->slot == UI_EventActionSlot_Cancel)
                    {
                      string = str8(edit_state->initial_buffer, edit_state->initial_size);
                    }
                    
                    // rjf: obtain edited string
                    String8 new_string = string;
                    if(op.range.min != op.range.max || op.replace.size != 0)
                    {
                      new_string = ui_push_string_replace_range(scratch.arena, string, op.range, op.replace);
                    }
                    
                    // rjf: commit to edit state
                    new_string.size = Min(new_string.size, sizeof(edit_state->input_buffer));
                    MemoryCopy(edit_state->input_buffer, new_string.str, new_string.size);
                    edit_state->input_size = new_string.size;
                    edit_state->cursor = op.cursor;
                    edit_state->mark = op.mark;
                    
                    // rjf: commit edited cell string - first try to commit eval value, if that path is
                    // enabled on this cell, next try to commit expression string, if that path is enabled
                    if(cell->kind == RD_WatchCellKind_Eval)
                    {
                      if(cell->flags & RD_WatchCellFlag_Expr && cell->flags & RD_WatchCellFlag_NoEval)
                      {
                        CFG_Node *cfg = row_info.group_cfg_child;
                        String8 child_key = {0}; // str8_lit("expression");
                        if(str8_match(row_info.group_cfg_name, s("watch_expression"), 0))
                        {
                          child_key = s("expression");
                        }
                        if(cfg == &cfg_nil_node && editing_complete && new_string.size != 0)
                        {
                          CFG_Node *new_cfg_parent = row_info.group_cfg_parent;
                          if(new_cfg_parent == &cfg_nil_node)
                          {
                            CFG_NodePtrList all_cfgs = cfg_node_top_level_list_from_string(scratch.arena, row_info.group_cfg_name);
                            new_cfg_parent = cfg_node_ptr_list_last(&all_cfgs)->parent;
                          }
                          if(new_cfg_parent == &cfg_nil_node)
                          {
                            new_cfg_parent = cfg_node_child_from_string(cfg_node_root(), str8_lit("project"));
                          }
                          cfg = cfg_node_new(rd_state->cfg, new_cfg_parent, row_info.group_cfg_name);
                          CFG_Node *project = cfg_node_new(rd_state->cfg, cfg, s("project"));
                          cfg_node_new(rd_state->cfg, project, rd_state->project_path);
                          state_dirty = 1;
                          snap_to_cursor = 1;
                        }
                        if(cfg != &cfg_nil_node)
                        {
                          CFG_Node *expr = child_key.size != 0 ? cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, child_key) : cfg;
                          cfg_node_new_replace(rd_state->cfg, expr, new_string);
                        }
                      }
                      else
                      {
                        B32 should_commit_asap = editing_complete;
                        if(cell->eval.space.kind == RD_EvalSpaceKind_MetaCfg)
                        {
                          should_commit_asap = 1;
                        }
                        else if(evt->slot != UI_EventActionSlot_Cancel)
                        {
                          should_commit_asap = editing_complete;
                        }
                        if(should_commit_asap)
                        {
                          B32 success = 0;
                          success = rd_commit_eval_value_string(cell->eval, new_string);
                          state_dirty = 1;
                          if(!success)
                          {
                            log_user_error(str8_lit("Could not commit value successfully."));
                          }
                        }
                      }
                    }
                  }
                }
              }
              if(editing_complete)
              {
                ewv->text_editing = 0;
              }
            }
            
            //////////////////////////
            //- rjf: [table] do cell-granularity copies
            //
            if(!ewv->text_editing && evt->flags & UI_EventFlag_Copy)
            {
              taken = 1;
              String8List strs = {0};
              EV_WindowedRowList rows = ev_rows_from_num_range(scratch.arena, eval_view, &block_ranges, r1u64(selection_tbl.min.y, selection_tbl.max.y+1));
              EV_WindowedRowNode *row_node = rows.first;
              for(S64 y = selection_tbl.min.y; y <= selection_tbl.max.y && row_node != 0; y += 1, row_node = row_node->next)
              {
                EV_Row *row = &row_node->row;
                RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                S64 cell_x = 0;
                for(RD_WatchCell *cell = row_info.cells.first; cell != 0; cell = cell->next, cell_x += 1)
                {
                  if(cell_x < selection_tbl.min.x || selection_tbl.max.x < cell_x)
                  {
                    continue;
                  }
                  RD_WatchRowCellInfo cell_info = rd_info_from_watch_row_cell(scratch.arena, row, string_flags, &row_info, cell, ui_top_font(), ui_top_font_size(), row_string_max_size_px);
                  String8List cell_strings = {0};
                  str8_list_push(scratch.arena, &cell_strings, dr_string_from_fstrs(scratch.arena, &cell_info.expr_fstrs));
                  str8_list_push(scratch.arena, &cell_strings, dr_string_from_fstrs(scratch.arena, &cell_info.eval_fstrs));
                  String8 cell_string = str8_list_join(scratch.arena, &cell_strings, &(StringJoin){.sep = str8_lit(" ")});
                  cell_string = str8_skip_chop_whitespace(cell_string);
                  U64 comma_pos = str8_find_needle(cell_string, 0, str8_lit(","), 0);
                  if(selection_tbl.min.x != selection_tbl.max.x || selection_tbl.min.y != selection_tbl.max.y)
                  {
                    str8_list_pushf(scratch.arena, &strs, "%s%S%s%s",
                                    comma_pos < cell_string.size ? "\"" : "",
                                    cell_string,
                                    comma_pos < cell_string.size ? "\"" : "",
                                    cell_x+1 <= selection_tbl.max.x ? "," : "");
                  }
                  else
                  {
                    str8_list_push(scratch.arena, &strs, cell_string);
                  }
                }
                if(y+1 <= selection_tbl.max.y)
                {
                  str8_list_push(scratch.arena, &strs, str8_lit("\n"));
                }
              }
              String8 string = str8_list_join(scratch.arena, &strs, 0);
              wm_set_clipboard_text(string);
            }
            
            //////////////////////////
            //- rjf: [table] do cell-granularity deletions
            //
            if(!ewv->text_editing && evt->flags & UI_EventFlag_Delete)
            {
              taken = 1;
              state_dirty = 1;
              snap_to_cursor = 1;
              CFG_NodePtrList cfgs_to_remove = {0};
              RD_WatchPt next_cursor_pt = {0};
              B32 next_cursor_set = 0;
              EV_WindowedRowList rows = ev_rows_from_num_range(scratch.arena, eval_view, &block_ranges, r1u64(selection_tbl.min.y, selection_tbl.max.y+1));
              EV_WindowedRowNode *row_node = rows.first;
              for(S64 y = selection_tbl.min.y; row_node != 0 && y <= selection_tbl.max.y; y += 1, row_node = row_node->next)
              {
                EV_Row *row = &row_node->row;
                RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
                S64 cell_x = 0;
                for(RD_WatchCell *cell = row_info.cells.first; cell != 0; cell = cell->next, cell_x += 1)
                {
                  if(cell_x < selection_tbl.min.x || selection_tbl.max.x < cell_x)
                  {
                    continue;
                  }
                  RD_WatchPt pt = {row->block->key, row->key, rd_id_from_watch_cell(cell)};
                  if(cell->flags & RD_WatchCellFlag_Expr && cell->flags & RD_WatchCellFlag_NoEval)
                  {
                    CFG_Node *cfg = row_info.group_cfg_child;
                    if(cfg != &cfg_nil_node)
                    {
                      cfg_node_ptr_list_push(scratch.arena, &cfgs_to_remove, cfg);
                      U64 deleted_num = ev_block_num_from_id(row->block, row->key.child_id);
                      if(deleted_num != 0)
                      {
                        EV_Key parent_key = row->block->parent->key;
                        EV_Key key = row->block->key;
                        U64 fallback_id_prev = ev_block_id_from_num(row->block, deleted_num-1);
                        U64 fallback_id_next = ev_block_id_from_num(row->block, deleted_num+1);
                        if(fallback_id_next != 0)
                        {
                          parent_key = row->block->key;
                          key = ev_key_make(row->key.parent_hash, fallback_id_next);
                        }
                        else if(fallback_id_prev != 0)
                        {
                          parent_key = row->block->key;
                          key = ev_key_make(row->key.parent_hash, fallback_id_prev);
                        }
                        RD_WatchPt new_pt = {parent_key, key, pt.cell_id};
                        next_cursor_pt = new_pt;
                        next_cursor_set = 1;
                        state_dirty = 1;
                      }
                    }
                  }
                  else
                  {
                    rd_commit_eval_value_string(cell->eval, str8_zero());
                  }
                }
              }
              for(CFG_NodePtrNode *n = cfgs_to_remove.first; n != 0; n = n->next)
              {
                cfg_node_release(rd_state->cfg, n->v);
              }
              if(next_cursor_set)
              {
                ewv->cursor = ewv->mark = ewv->next_cursor = ewv->next_mark = next_cursor_pt;
              }
            }
            
            //////////////////////////
            //- rjf: [table] apply deltas to cursor & mark
            //
            if(!ewv->text_editing && !(evt->flags & UI_EventFlag_Delete) && !(evt->flags & UI_EventFlag_Reorder))
            {
              B32 cursor_tbl_min_is_empty_selection[Axis2_COUNT] = {0, 1};
              Vec2S32 delta = evt->delta_2s32;
              if(evt->flags & UI_EventFlag_PickSelectSide && !MemoryMatchStruct(&selection_tbl.min, &selection_tbl.max))
              {
                if(delta.x > 0 || delta.y > 0)
                {
                  cursor_tbl.x = selection_tbl.max.x;
                  cursor_tbl.y = selection_tbl.max.y;
                }
                else if(delta.x < 0 || delta.y < 0)
                {
                  cursor_tbl.x = selection_tbl.min.x;
                  cursor_tbl.y = selection_tbl.min.y;
                }
              }
              if(evt->flags & UI_EventFlag_ZeroDeltaOnSelect && !MemoryMatchStruct(&selection_tbl.min, &selection_tbl.max))
              {
                MemoryZeroStruct(&delta);
              }
              B32 moved = 1;
              switch(evt->delta_unit)
              {
                default:{moved = 0;}break;
                case UI_EventDeltaUnit_Char:
                {
                  for EachEnumVal(Axis2, axis)
                  {
                    cursor_tbl.v[axis] += delta.v[axis];
                    if(cursor_tbl.v[axis] < cursor_tbl_range.min.v[axis])
                    {
                      cursor_tbl.v[axis] = cursor_tbl_range.max.v[axis];
                    }
                    if(cursor_tbl.v[axis] > cursor_tbl_range.max.v[axis])
                    {
                      cursor_tbl.v[axis] = cursor_tbl_range.min.v[axis];
                    }
                    cursor_tbl.v[axis] = clamp_1s64(r1s64(cursor_tbl_range.min.v[axis], cursor_tbl_range.max.v[axis]), cursor_tbl.v[axis]);
                  }
                }break;
                case UI_EventDeltaUnit_Word:
                case UI_EventDeltaUnit_Line:
                case UI_EventDeltaUnit_Page:
                {
                  cursor_tbl.x  = (delta.x>0 ? (cursor_tbl_range.max.x) :
                                   delta.x<0 ? (cursor_tbl_range.min.x + !!cursor_tbl_min_is_empty_selection[Axis2_X]) :
                                   cursor_tbl.x);
                  cursor_tbl.y += ((delta.y>0 ? +(num_possible_visible_rows-3) :
                                    delta.y<0 ? -(num_possible_visible_rows-3) :
                                    0));
                  cursor_tbl.y = clamp_1s64(r1s64(cursor_tbl_range.min.y + !!cursor_tbl_min_is_empty_selection[Axis2_Y],
                                                  cursor_tbl_range.max.y),
                                            cursor_tbl.y);
                }break;
                case UI_EventDeltaUnit_Whole:
                {
                  for EachEnumVal(Axis2, axis)
                  {
                    cursor_tbl.v[axis] = (delta.v[axis]>0 ? cursor_tbl_range.max.v[axis] : delta.v[axis]<0 ? cursor_tbl_range.min.v[axis] + !!cursor_tbl_min_is_empty_selection[axis] : cursor_tbl.v[axis]);
                  }
                }break;
              }
              if(moved)
              {
                taken = 1;
                cursor_dirty__tbl = 1;
                snap_to_cursor = 1;
              }
            }
            
            //////////////////////////
            //- rjf: [table] stick table mark to cursor if needed
            //
            if(!ewv->text_editing)
            {
              if(taken && !(evt->flags & UI_EventFlag_KeepMark))
              {
                mark_tbl = cursor_tbl;
              }
            }
            
            //////////////////////////
            //- rjf: [table] do cell-granularity reorders
            //
            if(!ewv->text_editing && evt->flags & UI_EventFlag_Reorder)
            {
              taken = 1;
              if(filter.size == 0)
              {
                // rjf: determine blocks of each endpoint of the table selection
                EV_Block *selection_endpoint_blocks[2] =
                {
                  ev_block_range_from_num(&block_ranges, selection_tbl.min.y).block,
                  ev_block_range_from_num(&block_ranges, selection_tbl.max.y).block,
                };
                
                // rjf: pick shallowest block within which we can do reordering
                U64 selection_depths[2] =
                {
                  ev_depth_from_block(selection_endpoint_blocks[0]),
                  ev_depth_from_block(selection_endpoint_blocks[1]),
                };
                EV_Block *selection_block = (selection_depths[1] < selection_depths[0]
                                             ? selection_endpoint_blocks[1]
                                             : selection_endpoint_blocks[0]);
                
                // rjf: find selection keys within the block in which we are doing reordering
                EV_Key selection_keys_in_block[2] = {0};
                {
                  for EachElement(idx, selection_endpoint_blocks)
                  {
                    EV_Block *endpoint_block = selection_endpoint_blocks[idx];
                    if(endpoint_block == selection_block)
                    {
                      selection_keys_in_block[idx] = ev_key_from_num(&block_ranges, selection_tbl.v[idx].y);
                    }
                    else
                    {
                      for(;endpoint_block->parent != selection_block && endpoint_block != &ev_nil_block;)
                      {
                        endpoint_block = endpoint_block->parent;
                      }
                      if(endpoint_block->parent == selection_block)
                      {
                        selection_keys_in_block[idx] = endpoint_block->key;
                      }
                    }
                  }
                  EV_Key fallback_key = {0};
                  for EachElement(idx, selection_endpoint_blocks)
                  {
                    if(!ev_key_match(selection_keys_in_block[idx], ev_key_zero()))
                    {
                      fallback_key = selection_keys_in_block[idx];
                    }
                  }
                  for EachElement(idx, selection_endpoint_blocks)
                  {
                    if(ev_key_match(selection_keys_in_block[idx], ev_key_zero()))
                    {
                      selection_keys_in_block[idx] = fallback_key;
                    }
                  }
                }
                
                // rjf: determine collection info for the block
                String8 group_cfg_name = {0};
                {
                  E_IRTreeAndType block_irtree = selection_block->eval.irtree;
                  E_TypeKey block_type_key = e_type_key_unwrap(block_irtree.type_key, E_TypeUnwrapFlag_AllDecorative);
                  E_TypeKind block_type_kind = e_type_kind_from_key(block_type_key);
                  if(block_type_kind == E_TypeKind_Set)
                  {
                    E_Type *block_type = e_type_from_key(block_type_key);
                    group_cfg_name = rd_singular_from_code_name_plural(block_type->name);
                    if(group_cfg_name.size == 0)
                    {
                      group_cfg_name = block_type->name;
                    }
                  }
                }
                
                // rjf: map selection endpoints to cfgs
                CFG_Node *first_cfg = &cfg_nil_node;
                CFG_Node *last_cfg = &cfg_nil_node;
                if(group_cfg_name.size != 0)
                {
                  first_cfg = cfg_node_from_id(selection_keys_in_block[0].child_id);
                  last_cfg  = cfg_node_from_id(selection_keys_in_block[1].child_id);
                }
                
                // rjf: reorder
                if(first_cfg != &cfg_nil_node && last_cfg != &cfg_nil_node)
                {
                  CFG_Node *first_cfg_prev = &cfg_nil_node;
                  CFG_Node *last_cfg_next  = &cfg_nil_node;
                  for(CFG_Node *prev = first_cfg->prev; prev != &cfg_nil_node; prev = prev->prev)
                  {
                    if(str8_match(prev->string, first_cfg->string, 0))
                    {
                      first_cfg_prev = prev;
                      break;
                    }
                  }
                  for(CFG_Node *next = last_cfg->next; next != &cfg_nil_node; next = next->next)
                  {
                    if(str8_match(next->string, last_cfg->string, 0))
                    {
                      last_cfg_next = next;
                      break;
                    }
                  }
                  if(evt->delta_2s32.y < 0 && first_cfg != &cfg_nil_node && first_cfg_prev != &cfg_nil_node)
                  {
                    state_dirty = 1;
                    snap_to_cursor = 1;
                    CFG_Node *parent = first_cfg_prev->parent;
                    cfg_node_unhook(rd_state->cfg, parent, first_cfg_prev);
                    cfg_node_insert_child(rd_state->cfg, parent, last_cfg, first_cfg_prev);
                  }
                  if(evt->delta_2s32.y > 0 && last_cfg != &cfg_nil_node && last_cfg_next != &cfg_nil_node)
                  {
                    state_dirty = 1;
                    snap_to_cursor = 1;
                    CFG_Node *parent = last_cfg_next->parent;
                    cfg_node_unhook(rd_state->cfg, parent, last_cfg_next);
                    cfg_node_insert_child(rd_state->cfg, parent, first_cfg_prev, last_cfg_next);
                  }
                }
              }
            }
            
            //////////////////////////
            //- rjf: consume event, if taken
            //
            if(taken && evt != &dummy_evt)
            {
              ui_eat_event(evt);
            }
          }
        }
        
        //////////////////////////////
        //- rjf: autocomplete watches -> feed autocompletion info forward
        //
        if(rd_watch_pt_match(ewv->cursor, ewv->mark) && is_autocomplete)
        {
          U64 row_num = ev_num_from_key(&block_ranges, ewv->cursor.key);
          EV_Row *row = ev_row_from_num(scratch.arena, rd_view_eval_view(), &block_ranges, row_num);
          RD_WatchRowInfo row_info = rd_watch_row_info_from_row(scratch.arena, row);
          RD_WatchCell *cell = row_info.cells.first;
          if(cell != 0)
          {
            RD_WatchRowCellInfo cell_info = rd_info_from_watch_row_cell(scratch.arena, row, string_flags, &row_info, cell, ui_top_font(), ui_top_font_size(), dim_2f32(rect).y);
            String8 string = dr_string_from_fstrs(ui_build_arena(), &cell_info.eval_fstrs);
            if(string.size != 0)
            {
              ui_set_autocomplete_string(string);
            }
          }
        }
        
        //////////////////////////////
        //- rjf: build ui
        //
        E_Eval selected_eval = {0};
        B32 pressed = 0;
        ProfScope("build ui")
        {
          Vec2F32 rect_dim = dim_2f32(rect);
          F32 contents_width_px = (rect_dim.x - floor_f32(ui_bottom_font_size()*1.5f));
          Rng1S64 visible_row_rng = {0};
          UI_ScrollListParams scroll_list_params = {0};
          {
            scroll_list_params.flags         = UI_ScrollListFlag_All;
            scroll_list_params.row_height_px = row_height_px;
            scroll_list_params.dim_px        = rect_dim;
            scroll_list_params.cursor_range  = r2s64(v2s64(0, 0), v2s64(0, 0));
            scroll_list_params.item_range    = r1s64(0, block_tree.total_row_count - !!implicit_root);
            scroll_list_params.cursor_min_is_empty_selection[Axis2_Y] = 1;
            scroll_list_params.row_blocks    = row_blocks;
          }
          UI_BoxFlags disabled_flags = ui_top_flags();
          if(d_ctrl_targets_running())
          {
            disabled_flags |= UI_BoxFlag_Disabled;
          }
          UI_ScrollListSignal scroll_list_sig = {0};
          UI_Focus(UI_FocusKind_On)
            UI_ScrollList(&scroll_list_params, &scroll_pos.y,
                          0,
                          0,
                          &visible_row_rng,
                          &scroll_list_sig)
            UI_Focus(UI_FocusKind_Null)
          {
            ui_set_next_pref_height(ui_children_sum(1));
            ui_set_next_child_layout_axis(Axis2_Y);
            UI_Box *table = ui_build_box_from_string(0, str8_lit("table"));
            UI_Parent(table)
            {
              Vec2F32 scroll_list_view_off_px = ui_top_parent()->parent->view_off;
              
              ////////////////////////
              //- rjf: viz blocks -> rows
              //
              EV_WindowedRowList rows = {0};
              {
                rows = ev_windowed_row_list_from_block_range_list(scratch.arena, eval_view, &block_ranges, r1u64(visible_row_rng.min+1, visible_row_rng.max+2));
              }
              
              ////////////////////////
              //- rjf: rows -> row infos
              //
              RD_WatchRowInfo *row_infos = push_array(scratch.arena, RD_WatchRowInfo, rows.count);
              {
                U64 idx = 0;
                for(EV_WindowedRowNode *row_node = rows.first; row_node != 0; row_node = row_node->next, idx += 1)
                {
                  EV_Row *row = &row_node->row;
                  row_infos[idx] = rd_watch_row_info_from_row(scratch.arena, row);
                }
              }
              
              ////////////////////////
              //- rjf: build boundaries
              //
              B32 cell_pcts_are_dirty = 0;
              ProfScope("build boundaries")
              {
                U64 idx = 0;
                U64 boundary_start_idx = 0;
                EV_Row *last_row = 0;
                RD_WatchRowInfo *last_row_info = 0;
                for(EV_WindowedRowNode *row_node = rows.first;; row_node = row_node->next, idx += 1)
                {
                  //- rjf: determine if this row breaks the topology
                  B32 is_new_topology = (row_node == 0);
                  if(row_node != 0 && last_row_info != 0)
                  {
                    EV_Row *row = &row_node->row;
                    RD_WatchRowInfo *row_info = &row_infos[idx];
                    for(RD_WatchCell *last_cell = last_row_info->cells.first, *this_cell = row_info->cells.first;;
                        last_cell = last_cell->next, this_cell = this_cell->next)
                    {
                      if(last_cell == 0 && this_cell == 0)
                      {
                        break;
                      }
                      if((last_cell == 0 && this_cell != 0) || (last_cell != 0 && this_cell == 0))
                      {
                        is_new_topology = 1;
                        break;
                      }
                      if(rd_id_from_watch_cell(last_cell) != rd_id_from_watch_cell(this_cell))
                      {
                        is_new_topology = 1;
                        break;
                      }
                    }
                  }
                  
                  //- rjf: if we reached a new topology, or the end -> build boundaries for all cell separations
                  if(is_new_topology)
                  {
                    EV_Row *row = last_row;
                    RD_WatchRowInfo *row_info = last_row_info;
                    F32 row_width_px = contents_width_px;
                    if(row_info != 0)
                    {
                      U64 row_hash = ev_hash_from_key(row->key);
                      F32 cell_x_px = 0;
                      U64 cell_idx = 0;
                      for(RD_WatchCell *cell = row_info->cells.first; cell != 0 && cell->next != 0; cell = cell->next, cell_idx += 1)
                      {
                        if(cell->pct == 0 || cell->next->pct == 0)
                        {
                          continue;
                        }
                        U64 cell_id = rd_id_from_watch_cell(cell);
                        F32 cell_width_px = cell->px + cell->pct * row_width_px;
                        F32 next_cell_x_px = cell_x_px + cell_width_px;
                        {
                          Rng2F32 rect = r2f32p(next_cell_x_px - ui_top_font_size()*0.4f,
                                                boundary_start_idx*row_height_px,
                                                next_cell_x_px + ui_top_font_size()*0.4f,
                                                idx*row_height_px);
                          UI_Rect(rect) UI_HoverCursor(WM_Cursor_LeftRight)
                          {
                            UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|UI_BoxFlag_Floating, "boundary_%I64x_%I64x", row_hash, cell_id);
                            UI_Signal sig = ui_signal_from_box(box);
                            if(ui_dragging(sig))
                            {
                              typedef struct DragData DragData;
                              struct DragData
                              {
                                F32 min_pct;
                                F32 max_pct;
                              };
                              if(ui_pressed(sig))
                              {
                                DragData drag_data = {cell->pct, cell->next->pct};
                                ui_store_drag_struct(&drag_data);
                              }
                              DragData *drag_data = ui_get_drag_struct(DragData);
                              F32 min_pct__pre = drag_data->min_pct;
                              F32 max_pct__pre = drag_data->max_pct;
                              F32 min_px__pre = min_pct__pre*row_width_px;
                              F32 max_px__pre = max_pct__pre*row_width_px;
                              F32 min_px__post = min_px__pre + ui_drag_delta().x;
                              F32 max_px__post = max_px__pre - ui_drag_delta().x;
                              F32 min_pct__post = min_px__post/row_width_px;
                              F32 max_pct__post = max_px__post/row_width_px;
                              if(min_pct__post < 0.05f)
                              {
                                min_pct__post = 0.05f;
                                max_pct__post = (min_pct__pre + max_pct__pre) - min_pct__post;
                              }
                              if(max_pct__post < 0.05f)
                              {
                                max_pct__post = 0.05f;
                                min_pct__post = (min_pct__pre + max_pct__pre) - max_pct__post;
                              }
                              if(ui_double_clicked(sig))
                              {
                                F32 default_sum = cell->default_pct + cell->next->default_pct;
                                F32 current_sum = min_pct__pre + max_pct__pre;;
                                min_pct__post = current_sum * (cell->default_pct / default_sum);
                                max_pct__post = current_sum * (cell->next->default_pct / default_sum);
                                ui_kill_action();
                              }
                              CFG_Node *view = cfg_node_from_id(rd_regs()->view);
                              CFG_Node *style = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, row_info->cell_style_key);
                              CFG_Node *min_cfg = &cfg_nil_node;
                              CFG_Node *max_cfg = &cfg_nil_node;
                              {
                                CFG_Node *pct_child = style->first;
                                U64 c_idx = 0;
                                for(RD_WatchCell *c = row_info->cells.first; c != 0; c = c->next, c_idx += 1)
                                {
                                  if(pct_child == &cfg_nil_node)
                                  {
                                    pct_child = cfg_node_newf(rd_state->cfg, style, "%f", c->pct);
                                  }
                                  if(c_idx == cell_idx)
                                  {
                                    min_cfg = pct_child;
                                  }
                                  if(c_idx == cell_idx+1)
                                  {
                                    max_cfg = pct_child;
                                  }
                                  pct_child = pct_child->next;
                                }
                                cfg_node_equip_stringf(rd_state->cfg, min_cfg, "%f", min_pct__post);
                                cfg_node_equip_stringf(rd_state->cfg, max_cfg, "%f", max_pct__post);
                                cell_pcts_are_dirty = 1;
                              }
                            }
                          }
                        }
                        cell_x_px = next_cell_x_px;
                      }
                    }
                    boundary_start_idx = idx;
                  }
                  
                  //- rjf: advance
                  if(row_node == 0)
                  {
                    break;
                  }
                  else
                  {
                    last_row = &row_node->row;
                    last_row_info = &row_infos[idx];
                  }
                }
              }
              
              ////////////////////////
              //- rjf: if cell widths are dirty -> recompute row infos
              //
              if(cell_pcts_are_dirty)
              {
                U64 idx = 0;
                for(EV_WindowedRowNode *row_node = rows.first; row_node != 0; row_node = row_node->next, idx += 1)
                {
                  EV_Row *row = &row_node->row;
                  row_infos[idx] = rd_watch_row_info_from_row(scratch.arena, row);
                }
              }
              
              ////////////////////////
              //- rjf: do drag/drops
              //
              if(rd_drag_is_active())
              {
                Vec2F32 rect_dim = dim_2f32(rect);
                ui_set_next_rect(r2f32p(0, 0, rect_dim.x, rect_dim.y));
                UI_Box *drop_target = ui_build_box_from_stringf(UI_BoxFlag_DropSite|UI_BoxFlag_Floating, "watch_%I64x_drop", rd_regs()->view);
                UI_Signal sig = ui_signal_from_box(drop_target);
                if(ui_key_match(ui_drop_hot_key(), drop_target->key))
                {
                  Vec2F32 drag_pos = sub_2f32(ui_mouse(), rect.p0);
                  RD_RegSlot drag_slot = rd_state->drag_drop_regs_slot;
                  RD_Regs *drag_regs = rd_state->drag_drop_regs;
                  
                  //- rjf: obtain best fit for target block & prev-row for this drag
                  EV_Block *drag_block = &ev_nil_block;
                  U64 best_prev_row_block_num = 0;
                  F32 best_prev_row_y = 0;
                  {
                    F32 best_prev_row_distance = inf32();
                    U64 local_row_idx = 0;
                    F32 row_y = 0;
                    for(EV_WindowedRowNode *row_node = rows.first; row_node != 0; row_node = row_node->next, local_row_idx += 1)
                    {
                      // rjf: unpack row
                      EV_Row *row = &row_node->row;
                      F32 row_height = row_height_px*row->visual_size;
                      RD_WatchRowInfo *row_info = &row_infos[local_row_idx];
                      E_Type *block_type = e_type_from_key(row->block->eval.irtree.type_key);
                      
                      // rjf: determine if this row's block is good for the current drag/drop
                      B32 block_is_good_for_drop = 0;
                      if(drag_slot == RD_RegSlot_Expr && block_type->expand.id_from_num == E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(watches))
                      {
                        block_is_good_for_drop = (drag_regs->cfg == 0 || (drag_regs->cfg != row_info->group_cfg_child->id));
                      }
                      
                      // rjf: if this block is good, then test this row/block & grab if appropriate
                      if(block_is_good_for_drop)
                      {
                        if(drag_block == &ev_nil_block && row_y <= drag_pos.y && drag_pos.y <= row_y + row_height)
                        {
                          drag_block = row->block;
                        }
                        F32 row_distance = abs_f32(drag_pos.y - row_y);
                        if(row_distance <= best_prev_row_distance)
                        {
                          U64 row_num = ev_block_num_from_id(row->block, row->key.child_id);
                          best_prev_row_block_num = row_num-1;
                          best_prev_row_distance = row_distance;
                          best_prev_row_y = row_y;
                          drag_block = row->block;
                        }
                      }
                      row_y += row_height;
                    }
                  }
                  
                  //- rjf: unpack block/previous row info
                  B32 drag_target_is_good = 0;
                  CFG_Node *drag_parent_cfg = &cfg_nil_node;
                  CFG_Node *drag_prev_cfg = &cfg_nil_node;
                  if(drag_block != &ev_nil_block)
                  {
                    EV_Key prev_row_key = ev_key_make(ev_hash_from_key(drag_block->key), ev_block_id_from_num(drag_block, best_prev_row_block_num));
                    U64 prev_row_num = ev_num_from_key(&block_ranges, prev_row_key);
                    EV_Row *prev_row = ev_row_from_num(scratch.arena, eval_view, &block_ranges, prev_row_num);
                    RD_WatchRowInfo prev_row_info = rd_watch_row_info_from_row(scratch.arena, prev_row);
                    drag_parent_cfg = rd_cfg_from_eval_space(drag_block->eval.space);
                    drag_prev_cfg = prev_row_info.group_cfg_child;
                    if(drag_regs->cfg == 0 || drag_prev_cfg->id != drag_regs->cfg)
                    {
                      drag_target_is_good = 1;
                    }
                  }
                  
                  //- rjf: drop
                  if(drag_target_is_good && rd_drag_drop() && drag_parent_cfg != &cfg_nil_node)
                  {
                    switch(drag_slot)
                    {
                      default:{}break;
                      case RD_RegSlot_Expr:
                      {
                        CFG_Node *cfg = cfg_node_from_id(drag_regs->cfg);
                        if(cfg != &cfg_nil_node)
                        {
                          cfg_node_unhook(rd_state->cfg, cfg->parent, cfg);
                        }
                        if(cfg == &cfg_nil_node)
                        {
                          cfg = cfg_node_alloc(rd_state->cfg);
                          cfg_node_equip_stringf(rd_state->cfg, cfg, "watch_expression");
                          CFG_Node *expr = cfg_node_new(rd_state->cfg, cfg, s("expression"));
                          cfg_node_new(rd_state->cfg, expr, drag_regs->expr);
                          CFG_Node *project = cfg_node_new(rd_state->cfg, cfg, s("project"));
                          cfg_node_new(rd_state->cfg, project, rd_state->project_path);
                        }
                        cfg_node_insert_child(rd_state->cfg, drag_parent_cfg, drag_prev_cfg, cfg);
                      }break;
                    }
                  }
                  
                  //- rjf: draw drop position
                  if(drag_target_is_good)
                  {
                    DR_Bucket *bucket = dr_bucket_make();
                    DR_BucketScope(bucket) UI_TagF("pop")
                    {
                      Vec4F32 color = ui_color_from_name(str8_lit("background"));
                      Rng2F32 drop_line_rect = r2f32p(rect.x0,
                                                      rect.y0 + best_prev_row_y - ui_top_font_size()*0.5f,
                                                      rect.x1, 
                                                      rect.y0 + best_prev_row_y + ui_top_font_size()*0.5f);
                      R_Rect2DInst *inst = dr_rect(drop_line_rect, color, 0, 0, 1.f);
                      inst->colors[Corner_10] = inst->colors[Corner_11] = v4f32(color.x, color.y, color.z, 0);
                    }
                    ui_box_equip_draw_bucket(drop_target, bucket);
                  }
                }
              }
              
              ////////////////////////
              //- rjf: build table
              //
              ProfScope("build table")
              {
                UI_Key watch_rich_hover_key = ui_key_from_string(ui_active_seed_key(), str8_lit("###rich_hover"));
                F32 row_y_px = rect.y0;
                U64 local_row_idx = 0;
                U64 global_row_idx = rows.count_before_semantic;
                RD_WatchRowInfo last_row_info = {0};
                for(EV_WindowedRowNode *row_node = rows.first;
                    row_node != 0;
                    (row_y_px += row_height_px * (row_node->row.visual_size),
                     row_node = row_node->next,
                     global_row_idx += 1,
                     local_row_idx += 1))
                {
                  ////////////////////////
                  //- rjf: unpack row info
                  //
                  ProfBegin("unpack row info");
                  EV_Row *row = &row_node->row;
                  RD_WatchRowInfo *row_info = &row_infos[local_row_idx]; 
                  U64 row_hash = ev_hash_from_key(row->key);
                  U64 row_depth = ev_depth_from_block(row->block);
                  B32 row_selected = (selection_tbl.min.y <= global_row_idx+1 && global_row_idx+1 <= selection_tbl.max.y);
                  B32 row_expanded = ev_expansion_from_key(eval_view, row->key);
                  B32 next_row_expanded = row_expanded;
                  B32 row_is_expandable = row_info->can_expand;
                  if(implicit_root && row_depth > 0)
                  {
                    row_depth -= 1;
                  }
                  ProfEnd();
                  
                  ////////////////////////
                  //- rjf: determine if this row fits the last row's topology
                  //
                  B32 row_matches_last_row_topology = 1;
                  if(row_node != rows.first)
                  {
                    for(RD_WatchCell *last_cell = last_row_info.cells.first, *this_cell = row_info->cells.first;;
                        last_cell = last_cell->next, this_cell = this_cell->next)
                    {
                      if(last_cell == 0 && this_cell == 0)
                      {
                        break;
                      }
                      if((last_cell == 0 && this_cell != 0) || (last_cell != 0 && this_cell == 0))
                      {
                        row_matches_last_row_topology = 0;
                        break;
                      }
                      if(rd_id_from_watch_cell(last_cell) != rd_id_from_watch_cell(this_cell))
                      {
                        row_matches_last_row_topology = 0;
                        break;
                      }
                    }
                  }
                  
                  ////////////////////////
                  //- rjf: store last row's info, for next iteration
                  //
                  last_row_info = *row_info;
                  
                  ////////////////////////
                  //- rjf: determine row's flags & color palette
                  //
                  ProfBegin("determine row's flags & color palette");
                  UI_BoxFlags row_flags = UI_BoxFlag_DisableFocusOverlay;
                  {
                    if(global_row_idx & 1)
                    {
                      ui_set_next_tag(str8_lit("alt"));
                      row_flags |= UI_BoxFlag_DrawBackground;
                    }
                    if(!row_matches_last_row_topology)
                    {
                      row_flags |= UI_BoxFlag_DrawSideTop;
                    }
                  }
                  ProfEnd();
                  
                  ////////////////////////
                  //- rjf: build row box
                  //
                  ui_set_next_flags(disabled_flags);
                  ui_set_next_pref_width(ui_px(contents_width_px, 1.f));
                  ui_set_next_pref_height(ui_px(row_height_px*row->visual_size, 1.f));
                  ui_set_next_focus_hot(row_selected ? UI_FocusKind_On : UI_FocusKind_Off);
                  UI_Box *row_box = ui_build_box_from_stringf(row_flags|((!row_node->next)*UI_BoxFlag_DrawSideBottom)|UI_BoxFlag_Clickable, "row_%I64x", row_hash);
                  RD_WatchRowExtrasDrawData *row_draw_data = push_array(ui_build_arena(), RD_WatchRowExtrasDrawData, 1);
                  row_draw_data->breaks_from_prev = !row_matches_last_row_topology;
                  ui_box_equip_custom_draw(row_box, rd_watch_row_extras_custom_draw, row_draw_data);
                  
                  //////////////////////
                  //- rjf: build row contents
                  //
                  RD_RegsScope(.module = row_info->module->handle) UI_Parent(row_box)
                  {
                    ////////////////////
                    //- rjf: draw start of cache lines in expansions
                    //
                    if(row->eval.space.kind == D_EvalSpaceKind_Entity && row_info->view_ui_rule == &rd_nil_view_ui_rule)
                    {
                      D_Entity *space_entity = rd_ctrl_entity_from_eval_space(row->eval.space);
                      if(space_entity->kind == D_EntityKind_Process)
                      {
                        U64 row_offset = row->eval.value.u64;
                        if((row->eval.irtree.mode == E_Mode_Offset || row->eval.irtree.mode == E_Mode_Null) &&
                           row_offset%64 == 0 && row_depth > 0)
                        {
                          ui_set_next_fixed_x(0);
                          ui_set_next_fixed_y(0);
                          ui_set_next_fixed_height(ui_top_font_size()*0.2f);
                          ui_set_next_tag(str8_lit("pop"));
                          ui_build_box_from_key(UI_BoxFlag_Floating|UI_BoxFlag_DrawBackground, ui_key_zero());
                        }
                      }
                    }
                    
                    //////////////
                    //- rjf: draw mid-row cache line boundaries in expansions
                    //
                    if(row->eval.space.kind == D_EvalSpaceKind_Entity && row_info->view_ui_rule == &rd_nil_view_ui_rule)
                    {
                      D_Entity *space_entity = rd_ctrl_entity_from_eval_space(row->eval.space);
                      if(space_entity->kind == D_EntityKind_Process &&
                         (row->eval.irtree.mode == E_Mode_Offset || row->eval.irtree.mode == E_Mode_Null) &&
                         row->eval.value.u64%64 != 0 &&
                         row_depth > 0 &&
                         !row_expanded)
                      {
                        U64 next_off = (row->eval.value.u64 + e_type_byte_size_from_key(row->eval.irtree.type_key));
                        if(next_off%64 != 0 && row->eval.value.u64/64 < next_off/64)
                        {
                          ui_set_next_fixed_x(0);
                          ui_set_next_fixed_y(row_height_px - ui_top_font_size()*0.5f);
                          ui_set_next_fixed_height(ui_top_font_size()*1.f);
                          ui_set_next_tag(str8_lit("pop"));
                          ui_set_next_transparency(0.5f);
                          ui_build_box_from_key(UI_BoxFlag_Floating|UI_BoxFlag_DrawBackground, ui_key_zero());
                        }
                      }
                    }
                    
                    //////////////
                    //- rjf: build all cells
                    //
                    S64 cell_x = 0;
                    F32 cell_x_px = 0;
                    for(RD_WatchCell *cell = row_info->cells.first; cell != 0; cell = cell->next, cell_x += 1)
                    {
                      if(row_depth > 0) { ui_push_tagf("weak"); }
                      
                      ////////////
                      //- rjf: unpack cell info
                      //
                      F32 cell_width_px = cell->px + cell->pct * (dim_2f32(rect).x - floor_f32(ui_top_font_size()*1.5f));
                      F32 next_cell_x_px = cell_x_px + cell_width_px;
                      F32 cell_width_strictness = 0.f;
                      if(cell->px != 0)
                      {
                        cell_width_strictness = 1.f;
                      }
                      F32 visual_row_string_max_size_px = cell_width_px * 1.5f;
                      if(cell->flags & RD_WatchCellFlag_Expr && !(cell->flags & RD_WatchCellFlag_NoEval))
                      {
                        visual_row_string_max_size_px /= 2.f;
                      }
                      U64 cell_id = rd_id_from_watch_cell(cell);
                      RD_WatchPt cell_pt = {row->block->key, row->key, cell_id};
                      RD_WatchViewTextEditState *cell_edit_state = rd_watch_view_text_edit_state_from_pt(ewv, cell_pt);
                      B32 cell_selected = (row_selected && selection_tbl.min.x <= cell_x && cell_x <= selection_tbl.max.x);
                      RD_WatchRowCellInfo cell_info = rd_info_from_watch_row_cell(scratch.arena, row, string_flags, row_info, cell, ui_top_font(), ui_top_font_size(), visual_row_string_max_size_px);
                      E_TypeKey cell_type_key = cell->eval.irtree.type_key;
                      E_Type *cell_type = e_type_from_key(cell_type_key);
                      E_Eval cell_value_eval = e_value_eval_from_eval(cell->eval);
                      B32 cell_toggled = (cell_value_eval.value.u64 != 0);
                      B32 next_cell_toggled = cell_toggled;
                      
                      ////////////////////////
                      //- rjf: get selected eval from selected cell
                      //
                      if(cell_selected)
                      {
                        selected_eval = cell->eval;
                      }
                      
                      ////////////////////////
                      //- rjf: determine if cell evaluation's data is fresh and/or bad
                      //
                      ProfBegin("determine if cell evaluation's data is fresh and/or bad");
                      B32 cell_is_rich_hovered = 0;
                      B32 cell_is_fresh = 0;
                      B32 cell_is_bad = 0;
                      U64 cell_vaddr_rng_size = e_type_byte_size_from_key(cell->eval.irtree.type_key);
                      cell_vaddr_rng_size = Min(cell_vaddr_rng_size, 64);
                      Rng1U64 cell_vaddr_rng = r1u64(cell->eval.value.u64, cell->eval.value.u64+cell_vaddr_rng_size);
                      if(!(cell_info.flags & RD_WatchCellFlag_NoEval))
                      {
                        switch(cell->eval.irtree.mode)
                        {
                          default:{}break;
                          case E_Mode_Offset:
                          {
                            if(rd_state->hover_regs_slot == RD_RegSlot_VaddrRange &&
                               e_space_match(cell->eval.space, rd_get_hover_regs()->eval_space) &&
                               !ui_key_match(rd_get_hover_regs()->src_ui_key, watch_rich_hover_key))
                            {
                              Rng1U64 intersection = intersect_1u64(cell_vaddr_rng, rd_get_hover_regs()->vaddr_range);
                              cell_is_rich_hovered = (intersection.max > intersection.min);
                            }
                            D_Entity *space_entity = rd_ctrl_entity_from_eval_space(cell->eval.space);
                            if(cell->eval.space.kind == D_EvalSpaceKind_Entity && space_entity->kind == D_EntityKind_Process)
                            {
                              D_ProcessMemorySlice slice = d_process_memory_slice_from_vaddr_range(scratch.arena, space_entity->handle, cell_vaddr_rng, 0, rd_state->frame_eval_memread_endt_us);
                              for(U64 idx = 0; idx < (slice.data.size+63)/64; idx += 1)
                              {
                                if(slice.byte_changed_flags[idx] != 0)
                                {
                                  cell_is_fresh = 1;
                                }
                                if(slice.byte_bad_flags[idx] != 0)
                                {
                                  cell_is_bad = 1;
                                }
                              }
                            }
                          }break;
                        }
                      }
                      ProfEnd();
                      
                      ////////////
                      //- rjf: compute slider parameters
                      //
                      E_Value cell_slider_min = zero_struct;
                      E_Value cell_slider_max = zero_struct;
                      E_TypeKind slider_value_type_kind = E_TypeKind_Null;
                      F32 cell_slider_value = 0.f;
                      if(str8_match(cell_type->name, str8_lit("range1"), 0) && cell_type->args != 0 && cell_type->count >= 2)
                      {
                        E_Key min_key = e_key_from_expr(cell_type->args[0]);
                        E_Key max_key = e_key_from_expr(cell_type->args[1]);
                        E_ParentKey(cell->eval.key)
                        {
                          E_TypeKey slider_value_type = e_type_key_unwrap(cell_type->direct_type_key, E_TypeUnwrapFlag_AllDecorative);
                          slider_value_type_kind = e_type_kind_from_key(slider_value_type);
                          String8 slider_type_name = e_type_string_from_key(scratch.arena, slider_value_type);
                          cell_slider_min = e_value_from_key(e_key_wrapf(min_key, "(%S)$", slider_type_name));
                          cell_slider_max = e_value_from_key(e_key_wrapf(max_key, "(%S)$", slider_type_name));
                        }
                      }
                      switch(slider_value_type_kind)
                      {
                        default:
                        if(e_type_kind_is_integer(slider_value_type_kind))
                        {
                          cell_slider_value = ((F32)(cell_value_eval.value.s64 - cell_slider_min.s64)) / (cell_slider_max.s64 - cell_slider_min.s64);
                        }break;
                        case E_TypeKind_F32:
                        {
                          cell_slider_value = (cell_value_eval.value.f32 - cell_slider_min.f32) / (cell_slider_max.f32 - cell_slider_min.f32);
                        }break;
                        case E_TypeKind_F64:
                        {
                          cell_slider_value = (F32)((cell_value_eval.value.f64 - cell_slider_min.f64) / (cell_slider_max.f64 - cell_slider_min.f64));
                        }break;
                      }
                      F32 next_cell_slider_value = cell_slider_value;
                      
                      ////////////
                      //- rjf: determine cell's palette
                      //
                      Vec4F32 cell_background_color_override = {0};
                      {
                        if(cell_info.cfg->id == rd_get_hover_regs()->cfg &&
                           rd_state->hover_regs_slot == RD_RegSlot_Cfg)
                        {
                          CFG_Node *cfg = cell_info.cfg;
                          Vec4F32 rgba = rd_color_from_cfg(cfg);
                          rgba.w *= 0.05f;
                          if(rgba.w == 0)
                          {
                            rgba = pop_background_rgba;
                            rgba.w *= 0.5f;
                          }
                          rgba.w *= ui_anim(ui_key_from_stringf(ui_key_zero(), "###cfg_hover_t_%p", cfg), 1.f, .rate = entity_hover_t_rate);
                          cell_background_color_override = rgba;
                        }
                        else if(d_handle_match(cell_info.entity->handle, rd_get_hover_regs()->ctrl_entity) &&
                                rd_state->hover_regs_slot == RD_RegSlot_CtrlEntity)
                        {
                          D_Entity *entity = cell_info.entity;
                          Vec4F32 rgba = rd_color_from_ctrl_entity(entity);
                          rgba.w *= 0.05f;
                          if(rgba.w == 0)
                          {
                            rgba = pop_background_rgba;
                            rgba.w *= 0.5f;
                          }
                          rgba.w *= ui_anim(ui_key_from_stringf(ui_key_zero(), "###entity_hover_t_%p", entity), 1.f, .rate = entity_hover_t_rate);
                          cell_background_color_override = rgba;
                        }
                        else if(cell_is_rich_hovered)
                        {
                          UI_TagF(".") UI_TagF("pop")
                          {
                            cell_background_color_override = ui_color_from_name(str8_lit("background"));
                          }
                        }
                        else if(cell_is_fresh)
                        {
                          UI_TagF(".") UI_TagF("fresh")
                          {
                            cell_background_color_override = ui_color_from_name(str8_lit("background"));
                          }
                        }
                        else if(cell_is_bad)
                        {
                          UI_TagF(".") UI_TagF("bad_pop")
                          {
                            cell_background_color_override = ui_color_from_name(str8_lit("background"));
                            cell_background_color_override.w *= 0.2f;
                          }
                        }
                      }
                      
                      ////////////
                      //- rjf: build cell container
                      //
                      UI_Box *cell_box = &ui_nil_box;
                      UI_PrefWidth(ui_px(cell_width_px, cell_width_strictness))
                      {
                        ui_set_next_fixed_height(floor_f32(row->visual_size * row_height_px));
                        cell_box = ui_build_box_from_stringf(UI_BoxFlag_DrawSideLeft, "cell_%I64x_%I64x", row_hash, cell_id);
                      }
                      
                      ////////////
                      //- rjf: build cell contents
                      //
                      CFG_Node *cell_view = &cfg_nil_node;
                      B32 revert_cell = 0;
                      B32 browse_cell = 0;
                      B32 browse_folder = 0;
                      B32 path_can_not_exist = 0;
                      UI_Signal sig = {0};
                      ProfScope("build cell contents")
                        UI_Parent(cell_box)
                        UI_FocusHot(cell_selected ? UI_FocusKind_On : UI_FocusKind_Off)
                        UI_FocusActive((cell_selected && ewv->text_editing) ? UI_FocusKind_On : UI_FocusKind_Off)
                        RD_Font(RD_FontSlot_Code)
                        UI_TagF("weak")
                      {
                        //- rjf: cell has hook? -> build ui by calling hook
                        if(cell->kind == RD_WatchCellKind_ViewUI && cell_info.view_ui_rule != &rd_nil_view_ui_rule)
                        {
                          CFG_Node *root = rd_immediate_cfg_from_keyf("view%I64x_%I64x", rd_regs()->view, row_hash);
                          cell_view = rd_view_from_eval(root, cell->eval);
                          Rng2F32 cell_rect = r2f32p(cell_x_px, row_y_px, next_cell_x_px, row_y_px + row_height_px*(row_node->visual_size_skipped + row->visual_size + row_node->visual_size_chopped));
                          ui_set_next_fixed_y(-1.f * (row_node->visual_size_skipped) * row_height_px);
                          ui_set_next_fixed_height((row_node->visual_size_skipped + row->visual_size + row_node->visual_size_chopped) * row_height_px);
                          UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_Clip|UI_BoxFlag_Clickable|UI_BoxFlag_FloatingY, "###val_%I64x", row_hash);
                          UI_Parent(box)
                            RD_RegsScope(.view = cell_view->id, .file_path = rd_file_path_from_eval(scratch.arena, cell->eval))
                            UI_PermissionFlags(UI_PermissionFlag_Clicks|UI_PermissionFlag_ScrollX)
                            UI_Flags(0)
                          {
                            // rjf: 'pull out' button
                            UI_Signal pull_out_sig = {0};
                            UI_TagF(".") UI_TagF("tab") UI_Rect(r2f32p(floor_f32(ui_top_font_size()*1.5f),
                                                                       floor_f32(ui_top_font_size()*1.5f),
                                                                       floor_f32(ui_top_font_size()*1.5f + ui_top_font_size()*3.f),
                                                                       floor_f32(ui_top_font_size()*1.5f + ui_top_font_size()*3.f)))
                              UI_CornerRadius(floor_f32(ui_top_font_size()*1.5f))
                              UI_TextAlignment(UI_TextAlign_Center)
                              RD_Font(RD_FontSlot_Icons)
                              UI_FontSize(floor_f32(ui_top_font_size()*0.9f))
                            {
                              UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                                      UI_BoxFlag_Floating|
                                                                      UI_BoxFlag_DrawText|
                                                                      UI_BoxFlag_DrawBorder|
                                                                      UI_BoxFlag_DrawBackground|
                                                                      UI_BoxFlag_DrawActiveEffects|
                                                                      UI_BoxFlag_DrawHotEffects,
                                                                      "%S###pull_out",
                                                                      rd_icon_kind_text_table[RD_IconKind_Window]);
                              pull_out_sig = ui_signal_from_box(box);
                            }
                            if(ui_hovering(pull_out_sig)) UI_Tooltip RD_Font(RD_FontSlot_Main)
                            {
                              ui_state->tooltip_anchor_key = pull_out_sig.box->key;
                              ui_labelf("Pull Out As New Tab");
                            }
                            if(ui_dragging(pull_out_sig) && !contains_2f32(pull_out_sig.box->rect, ui_mouse()))
                            {
                              rd_drag_begin(RD_RegSlot_View);
                            }
                            
                            // rjf: loading animation container
                            UI_Box *loading_overlay_container = &ui_nil_box;
                            UI_Parent(box) UI_WidthFill UI_HeightFill
                            {
                              loading_overlay_container = ui_build_box_from_key(UI_BoxFlag_FloatingX|UI_BoxFlag_FloatingY, ui_key_zero());
                            }
                            
                            // rjf: view ui contents
                            E_ParentKey(cell->eval.key)
                            {
                              cell_info.view_ui_rule->ui(cell->eval, cell_rect);
                            }
                            
                            // rjf: loading fill
                            UI_Parent(loading_overlay_container)
                            {
                              RD_ViewState *vs = rd_view_state_from_cfg(cell_view);
                              rd_loading_overlay(cell_rect, vs->loading_t, vs->loading_progress_v, vs->loading_progress_v_target);
                            }
                          }
                          sig = ui_signal_from_box(box);
                        }
                        
                        //- rjf: cell is call stack frame? -> build arrow if this is the selected frame, otherwise leave empty
                        else if(cell->kind == RD_WatchCellKind_CallStackFrame)
                        {
                          UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_Clickable, "###%I64x_%I64x", cell_id, row_hash);
                          sig = ui_signal_from_box(box);
                          if(d_handle_match(row_info->callstack_thread->handle, rd_base_regs()->thread) &&
                             row_info->callstack_unwind_index == rd_base_regs()->unwind_count &&
                             row_info->callstack_inline_depth == rd_base_regs()->inline_depth)
                          {
                            UI_Parent(box) UI_Flags(0) UI_TextAlignment(UI_TextAlign_Center)
                            {
                              Vec4F32 color = rd_color_from_ctrl_entity(row_info->callstack_thread);
                              RD_Font(RD_FontSlot_Icons)
                                UI_Flags(UI_BoxFlag_DisableTextTrunc)
                                UI_TextColor(color)
                                ui_label(rd_icon_kind_text_table[RD_IconKind_RightArrow]);
                            }
                          }
                        }
                        
                        //- rjf: build general cell
                        else
                        {
                          // rjf: compute visual params
                          ProfBegin("compute visual params");
                          B32 cell_has_fancy_editors = (!(cell->flags & RD_WatchCellFlag_NoEval));
                          B32 is_button = !!(cell_info.flags & RD_WatchCellFlag_Button);
                          B32 has_background = !!(cell_info.flags & RD_WatchCellFlag_Background);
                          B32 is_toggle_switch = (cell_has_fancy_editors && cell->eval.irtree.mode != E_Mode_Null && e_type_kind_from_key(e_type_key_unwrap(cell->eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative)) == E_TypeKind_Bool);
                          B32 is_slider = (cell_has_fancy_editors && cell->eval.irtree.mode != E_Mode_Null && cell_type->kind == E_TypeKind_Lens && str8_match(cell_type->name, str8_lit("range1"), 0));
                          B32 is_activated_on_single_click = !!(cell_info.flags & RD_WatchCellFlag_ActivateWithSingleClick);
                          B32 is_non_code = !!(cell_info.flags & RD_WatchCellFlag_IsNonCode);
                          String8 ghost_text = {0};
                          if(cell_selected && ewv->text_editing && cell->flags & RD_WatchCellFlag_Expr && cell->flags & RD_WatchCellFlag_NoEval)
                          {
                            is_non_code = 0;
                            is_button = 0;
                            is_activated_on_single_click = 0;
                          }
                          ProfEnd();
                          
                          // rjf: determine query needle
                          String8 needle = rd_view_query_input();
                          if(cell->eval.space.kind == E_SpaceKind_FileSystem)
                          {
                            needle = str8_skip_last_slash(needle);
                          }
                          
                          // rjf: determine if this cell can be locked
                          B32 cell_can_be_locked = 0;
                          if(str8_match(row_info->group_cfg_name, s("watch_expression"), 0) &&
                             !(cell_info.flags & RD_WatchCellFlag_Expr) &&
                             cell->eval.string.size != 0)
                          {
                            E_Space space = row->eval.space;
                            D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
                            B32 is_memory_eval = (space.kind == D_EvalSpaceKind_Entity && entity->kind == D_EntityKind_Process);
                            cell_can_be_locked = (is_memory_eval &&
                                                  ((cell->eval.irtree.mode == E_Mode_Offset) ||
                                                   (cell->eval.irtree.mode == E_Mode_Value &&
                                                    e_type_kind_is_pointer_or_ref(e_type_kind_from_key(e_type_key_unwrap(cell->eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative))))));
                          }
                          
                          // rjf: determine if this cell is locked
                          B32 cell_is_locked = 0;
                          if(cell_can_be_locked)
                          {
                            CFG_Node *cfg = row_info->group_cfg_child;
                            cell_is_locked = (cfg_node_child_from_string(cfg, s("locked")) != &cfg_nil_node);
                          }
                          
                          // rjf: form cell build parameters
                          UI_Key line_edit_key = {0};
                          RD_CellParams cell_params = {0};
                          B32 next_cell_is_locked = cell_is_locked;
                          ProfScope("form cell build parameters")
                          {
                            E_Type *block_type = e_type_from_key(row->block->eval.irtree.type_key);
                            B32 cells_are_editable = !!(block_type->flags & E_TypeFlag_EditableChildren);
                            
                            // rjf: set up base parameters
                            cell_params.flags                = (RD_CellFlag_KeyboardClickable|RD_CellFlag_NoBackground|RD_CellFlag_CodeContents);
                            cell_params.depth                = (cell->flags & RD_WatchCellFlag_Indented ? row_depth : 0);
                            cell_params.cursor               = &cell_edit_state->cursor;
                            cell_params.mark                 = &cell_edit_state->mark;
                            cell_params.edit_buffer          = cell_edit_state->input_buffer;
                            cell_params.edit_buffer_size     = sizeof(cell_edit_state->input_buffer);
                            cell_params.edit_string_size_out = &cell_edit_state->input_size;
                            cell_params.line_edit_key_out    = &line_edit_key;
                            cell_params.expanded_out         = &next_row_expanded;
                            cell_params.lock_out             = &next_cell_is_locked;
                            cell_params.search_needle        = needle;
                            cell_params.meta_fstrs           = cell_info.expr_fstrs;
                            cell_params.value_fstrs          = cell_info.eval_fstrs;
                            if(row_height_px > ui_top_font_size()*3.5f)
                            {
                              cell_params.description = cell_info.description;
                            }
                            if(cell_selected && ewv->text_editing && cell->flags & RD_WatchCellFlag_NoEval)
                            {
                              MemoryZeroStruct(&cell_params.meta_fstrs);
                              MemoryZeroStruct(&cell_params.description);
                            }
                            
                            // rjf: browse button for cfg file paths
                            if(cell->eval.space.kind == RD_EvalSpaceKind_MetaCfg && !(cell->flags & RD_WatchCellFlag_NoEval))
                            {
                              CFG_Node *root_cfg = rd_cfg_from_eval_space(cell->eval.space);
                              String8 child_key = e_string_from_id(cell->eval.space.u64s[1]);
                              MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, root_cfg->string);
                              for EachNode(n, MD_NodePtrNode, schemas.first)
                              {
                                MD_Node *schema_child = md_child_from_string(n->v, child_key, 0);
                                if(schema_child != &md_nil_node)
                                {
                                  if(str8_match(schema_child->first->string, s("path"), 0))
                                  {
                                    cell_params.flags |= RD_CellFlag_BrowseButton;
                                    cell_params.browse_out = &browse_cell;
                                    path_can_not_exist = (md_node_has_tag(schema_child->first, s("folder"), 0) || md_node_has_tag(schema_child->first, s("can_not_exist"), 0));
                                  }
                                  break;
                                }
                              }
                            }
                            
                            // rjf: extra edit button for meta-cfg strings
                            if(cell->eval.space.kind == RD_EvalSpaceKind_MetaCfg)
                            {
                              cell_params.flags |= RD_CellFlag_EmptyEditButton;
                            }
                            
                            // rjf: extra revert button for non-default meta-cfgs
                            if(cell->eval.space.kind == RD_EvalSpaceKind_MetaCfg &&
                               !(cell->flags & RD_WatchCellFlag_NoEval))
                            {
                              CFG_Node *cfg = rd_cfg_from_eval_space(cell->eval.space);
                              String8 child_key = e_string_from_id(cell->eval.space.u64s[1]);
                              CFG_Node *child_cfg = cfg_node_child_from_string(cfg, child_key);
                              if(child_cfg != &cfg_nil_node)
                              {
                                MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, cfg->string);
                                if(schemas.count != 0)
                                {
                                  MD_Node *child_schema = &md_nil_node;
                                  for(MD_NodePtrNode *n = schemas.first; md_node_is_nil(child_schema) && n != 0; n = n->next)
                                  {
                                    child_schema = md_child_from_string(n->v, child_key, 0);
                                  }
                                  if((md_node_has_tag(child_schema, str8_lit("override"), 0) ||
                                      md_node_has_tag(child_schema, str8_lit("default"), 0)) &&
                                     !md_node_has_tag(child_schema, str8_lit("no_revert"), 0))
                                  {
                                    cell_params.flags |= RD_CellFlag_RevertButton;
                                    cell_params.revert_out = &revert_cell;
                                  }
                                }
                              }
                            }
                            
                            // rjf: apply expander (or substitute space)
                            if(!ewv->text_editing || !cell_selected || row_depth > 0)
                            {
                              if(row_is_expandable && cell == row_info->cells.first)
                              {
                                cell_params.flags |= RD_CellFlag_Expander;
                              }
                              else if(cells_are_editable && row_depth == !implicit_root && cell == row_info->cells.first)
                              {
                                cell_params.flags |= RD_CellFlag_ExpanderPlaceholder;
                              }
                              else if(row_depth != 0 && cell == row_info->cells.first)
                              {
                                cell_params.flags |= RD_CellFlag_ExpanderSpace;
                              }
                            }
                            
                            // rjf: apply blank cell ghost text
                            if(row_info->cells.first == row_info->cells.last &&
                               cells_are_editable &&
                               row->eval.expr == &e_expr_nil)
                            {
                              ghost_text = s("Add an expression to watch...");
                              is_non_code = (!cell_selected || !ewv->text_editing);
                              cell_params.flags &= ~(RD_CellFlag_Expander|RD_CellFlag_ExpanderSpace|RD_CellFlag_ExpanderPlaceholder);
                            }
                            
                            // rjf: apply single-click-activation
                            if(is_activated_on_single_click)
                            {
                              cell_params.flags |= RD_CellFlag_SingleClickActivate;
                            }
                            
                            // rjf: apply code styles
                            if(is_non_code)
                            {
                              cell_params.flags &= ~RD_CellFlag_CodeContents;
                            }
                            
                            // rjf: apply button styles
                            if(is_button)
                            {
                              cell_params.flags |= RD_CellFlag_Button;
                              cell_params.flags &= ~RD_CellFlag_NoBackground;
                              if(row_depth == 0)
                              {
                                cell_params.flags &= ~RD_CellFlag_ExpanderSpace;
                              }
                            }
                            
                            // rjf: apply background
                            if(has_background)
                            {
                              cell_params.flags &= ~RD_CellFlag_NoBackground;
                            }
                            
                            // rjf: watch expression values -> lock
                            if(cell_can_be_locked)
                            {
                              cell_params.flags |= RD_CellFlag_Lock;
                            }
                            
                            // rjf: apply toggle-switch
                            if(is_toggle_switch)
                            {
                              cell_params.flags |= RD_CellFlag_ToggleSwitch;
                              cell_params.toggled_out = &next_cell_toggled;
                            }
                            
                            // rjf: apply slider
                            if(is_slider)
                            {
                              cell_params.flags |= RD_CellFlag_Slider;
                              cell_params.slider_value_out = &next_cell_slider_value;
                            }
                            
                            // rjf: apply bindings
                            if(cell->px == 0 && cell->eval.space.kind == RD_EvalSpaceKind_MetaCmd)
                            {
                              String8 cmd_name = rd_cmd_name_from_eval(cell->eval);
                              RD_CmdKindInfo *info = rd_cmd_kind_info_from_string(cmd_name);
                              if(info->flags & RD_CmdKindFlag_ListInUI)
                              {
                                cell_params.flags |= RD_CellFlag_Bindings;
                                cell_params.bindings_name = cmd_name;
                              }
                            }
                            
                            // rjf: apply background override
                            if(cell_background_color_override.w != 0)
                            {
                              cell_params.flags &= ~RD_CellFlag_NoBackground;
                            }
                            
                            // rjf: apply type note
                            if(!(cell_info.flags & RD_WatchCellFlag_NoEval) &&
                               e_type_kind_from_key(cell->eval.irtree.type_key) != E_TypeKind_Null &&
                               (cell->eval.space.kind == E_SpaceKind_Null ||
                                cell->eval.space.kind == D_EvalSpaceKind_Entity) &&
                               row_info->callstack_thread == &d_entity_nil &&
                               e_type_kind_from_key(cell->eval.irtree.type_key) != E_TypeKind_Function)
                              UI_FontSize(ui_top_font_size()*0.9f)
                            {
                              if(cell_width_px >= ui_top_font_size()*8.f)
                              {
                                E_TypeKey type_key = cell->eval.irtree.type_key;
                                String8 note_string = {0};
                                if(cell->eval.irtree.mode == E_Mode_Null && (row->block->eval.irtree.mode != E_Mode_Null || row->block->parent == &ev_nil_block))
                                {
                                  note_string = str8f(scratch.arena, "type (size: %I64u)", e_type_byte_size_from_key(type_key));
                                }
                                else if(cell->eval.irtree.mode == E_Mode_Null)
                                {
                                  note_string = str8f(scratch.arena, "type (size: %I64u, offset: %I64u)",
                                                      e_type_byte_size_from_key(type_key),
                                                      cell->eval.value.u64);
                                }
                                else
                                {
                                  note_string = e_type_string_from_key(scratch.arena, type_key);
                                }
                                DR_FStrList note_fstrs = rd_fstrs_from_code_string(scratch.arena, 1, 0, ui_color_from_name(str8_lit("text")), note_string);
                                F32 note_fstrs_width_px = dr_dim_from_fstrs(0, &note_fstrs).x + 10;
                                note_fstrs_width_px = Min(note_fstrs_width_px, cell_width_px*0.5f);
                                cell_params.note_fstrs = note_fstrs;
                                cell_params.note_width = ui_px(note_fstrs_width_px, 1);
                              }
                            }
                          }
                          
                          // rjf: build
                          if(cell_background_color_override.w != 0)
                          {
                            ui_push_background_color(cell_background_color_override);
                          }
                          UI_TextAlignment(cell->px != 0 ? UI_TextAlign_Center : UI_TextAlign_Left)
                            RD_Font(is_non_code ? RD_FontSlot_Main : RD_FontSlot_Code)
                          {
                            sig = rd_cellf(&cell_params, "%S###%I64x_row_%I64x", ghost_text, cell_x, row_hash);
                          }
                          if(cell_background_color_override.w != 0)
                          {
                            ui_pop_background_color();
                          }
                          if(ui_is_focus_active() &&
                             selection_tbl.min.x == selection_tbl.max.x && selection_tbl.min.y == selection_tbl.max.y &&
                             cell_edit_state->cursor == cell_edit_state->mark)
                          {
                            String8 input = str8(cell_edit_state->input_buffer, cell_edit_state->input_size);
                            rd_set_autocomp_regs(cell->eval, .ui_key = line_edit_key, .string = input, .cursor = cell_edit_state->cursor);
                          }
                          
                          // rjf: @eval2 show tooltip for eval2 evaluation
#if 0
                          if(ui_hovering(sig) && row_depth == 0) UI_Tooltip RD_Font(RD_FontSlot_Code)
                          {
                            String8 expr = cell->eval.string;
                            D_Eval eval = d_eval_from_string(expr);
                            String8 indent = s("                                                                ");
                            
                            // rjf: log string
                            ui_label(expr);
                            
                            // rjf: log expression tree
                            if(eval.expr != &e2_expr_nil)
                            {
                              ui_spacer(ui_em(1.f, 1.f));
                              UI_TagF("weak") ui_label(s("--- Expression Tree ---"));
                              typedef struct Task Task;
                              struct Task
                              {
                                Task *next;
                                E2_Expr *expr;
                                E2_ExprNode *last_child;
                                S64 depth;
                              };
                              Task start_task = {0, eval.expr};
                              Task *top_task = &start_task;
                              Task *free_task = 0;
                              for(;top_task != 0;)
                              {
                                E2_Expr *expr = top_task->expr;
                                
                                // rjf: do this expr node
                                if(top_task->last_child == 0)
                                {
                                  String8 expr_kind_name = e2_expr_kind_string_table[expr->kind];
                                  if(expr_kind_name.size == 0)
                                  {
                                    expr_kind_name = s("[nil]");
                                  }
                                  String8 string_ext = {0};
                                  if(expr->string.size != 0)
                                  {
                                    string_ext = sf(" \"%S\"", expr->string);
                                  }
                                  ui_labelf("%.*s%S%S", top_task->depth, indent.str, expr_kind_name, string_ext);
                                  if(expr->kind == E2_ExprKind_Identifier)
                                  {
                                    for EachNode(n, String8Node, expr->qualifiers.first)
                                    {
                                      ui_labelf("%.*squalifier: %S", top_task->depth+1, indent.str, n->string);
                                    }
                                  }
                                }
                                
                                // rjf: try to push a child
                                B32 pushed_child = 0;
                                {
                                  E2_ExprNode *next_child = (top_task->last_child ? top_task->last_child->next : expr->first_child);
                                  top_task->last_child = next_child;
                                  if(next_child != 0)
                                  {
                                    Task *task = free_task;
                                    if(task != 0)
                                    {
                                      SLLStackPop(free_task);
                                    }
                                    else
                                    {
                                      task = push_array_no_zero(scratch.arena, Task, 1);
                                    }
                                    MemoryZeroStruct(task);
                                    task->expr = next_child->v;
                                    task->depth = top_task->depth+1;
                                    SLLStackPush(top_task, task);
                                    pushed_child = 1;
                                  }
                                }
                                
                                // rjf: if we didn't push a child -> we're done
                                if(!pushed_child)
                                {
                                  Task *popped = top_task;
                                  SLLStackPop(top_task);
                                  SLLStackPush(free_task, popped);
                                }
                              }
                            }
                            
                            // rjf: log IR tree
                            if(eval.irtree != &e2_irnode_nil)
                            {
                              ui_spacer(ui_em(1.f, 1.f));
                              UI_TagF("weak") ui_label(s("--- IR Tree ---"));
                              typedef struct Task Task;
                              struct Task
                              {
                                Task *next;
                                E2_IRNode *irnode;
                                E2_IRNodePtrNode *last_child;
                                S64 depth;
                              };
                              Task start_task = {0, eval.irtree};
                              Task *top_task = &start_task;
                              Task *free_task = 0;
                              for(;top_task != 0;)
                              {
                                E2_IRNode *irnode = top_task->irnode;
                                
                                // rjf: do this irnode
                                if(top_task->last_child == 0)
                                {
                                  String8 type_string = e2_string_from_type_key(scratch.arena, irnode->type_key);
                                  String8 op_name = e2_name_from_eval_op(irnode->op);
                                  String8 mode_ext = {0};
                                  if(top_task == &start_task)
                                  {
                                    mode_ext = (irnode->mode == E2_Mode_Type ? s(" *type*") :
                                                irnode->mode == E2_Mode_Value ? s(" *value*") :
                                                irnode->mode == E2_Mode_Address ? s(" *address*") :
                                                s(""));
                                  }
                                  ui_labelf("%.*s%S (type: %S)%S", top_task->depth, indent.str, op_name, e2_type_key_match(irnode->type_key, e2_type_key_zero()) ? s("none") : type_string, mode_ext);
                                }
                                
                                // rjf: try to push a child
                                B32 pushed_child = 0;
                                {
                                  E2_IRNodePtrNode *next_child = (top_task->last_child ? top_task->last_child->next : irnode->first_child);
                                  top_task->last_child = next_child;
                                  if(next_child != 0)
                                  {
                                    Task *task = free_task;
                                    if(task != 0)
                                    {
                                      SLLStackPop(free_task);
                                    }
                                    else
                                    {
                                      task = push_array_no_zero(scratch.arena, Task, 1);
                                    }
                                    MemoryZeroStruct(task);
                                    task->irnode = next_child->v;
                                    task->depth = top_task->depth+1;
                                    SLLStackPush(top_task, task);
                                    pushed_child = 1;
                                  }
                                }
                                
                                // rjf: if we didn't push a child -> we're done
                                if(!pushed_child)
                                {
                                  Task *popped = top_task;
                                  SLLStackPop(top_task);
                                  SLLStackPush(free_task, popped);
                                }
                              }
                            }
                            
                            // rjf: log bytecode
                            if(eval.bytecode.size != 0)
                            {
                              ui_spacer(ui_em(1.f, 1.f));
                              UI_TagF("weak") ui_label(s("--- Bytecode ---"));
                              String8 bytecode = eval.bytecode;
                              for(U64 off = 0; off < bytecode.size;)
                              {
                                Temp scratch = scratch_begin(0, 0);
                                U64 start_off = off;
                                
                                //- rjf: read next opcode
                                RDI_EvalOp op = 0;
                                off += str8_deserial_read_struct(bytecode, off, &op);
                                
                                //- rjf: opcode -> ctrl bits
                                U16 ctrlbits = 0;
                                switch(op)
                                {
                                  default:
                                  if(op < RDI_EvalOp_COUNT)
                                  {
                                    ctrlbits = rdi_eval_op_ctrlbits_table[op];
                                  }break;
                                  case E2_EvalOp_SetSpaceID:{ctrlbits = RDI_EVAL_CTRLBITS(8, 0, 0);}break;
                                }
                                
                                //- rjf: ctrlbits -> push/pop/decode count
                                U64 decode_size = RDI_DECODEN_FROM_CTRLBITS(ctrlbits);
                                U64 push_count = RDI_PUSHN_FROM_CTRLBITS(ctrlbits);
                                U64 pop_count = RDI_POPN_FROM_CTRLBITS(ctrlbits);
                                
                                //- rjf: do extra decode
                                String8 decode_data = str8_substr(bytecode, r1u64(off, off+decode_size));
                                E2_Val decode_val = {0};
                                MemoryCopy(&decode_val, decode_data.str, Min(sizeof(decode_val), decode_data.size));
                                RDI_EvalTypeGroup type_group = (RDI_EvalTypeGroup)decode_val.u512.u8[0];
                                U64 op_arithmetic_size = (U64)decode_val.u512.u8[1];
                                off += decode_size;
                                
                                //- rjf: do per-op stuff
                                String8 op_ext = {0};
                                switch(op)
                                {
                                  default:{}break;
                                  case RDI_EvalOp_ConstString:
                                  {
                                    op_ext = sf(" \"%S\"", str8_substr(bytecode, r1u64(off, off+decode_val.u64)));
                                    off += decode_val.u64;
                                  }break;
                                }
                                
                                //- rjf: label
                                String8 op_name = e2_name_from_eval_op(op);
                                ui_labelf("%S%s0x%I64x%s%S", op_name, (decode_size != 0 ? " (" : ""), decode_val.u64, (decode_size != 0 ? ")" : ""), op_ext);
                                
                                scratch_end(scratch);
                                if(off == start_off)
                                {
                                  break;
                                }
                              }
                            }
                            
                            // rjf: log value
                            {
                              ui_spacer(ui_em(1.f, 1.f));
                              UI_TagF("weak") ui_label(s("--- Value ---"));
                              String8 string = d_value_string_from_eval(scratch.arena, eval);
                              ui_label(string);
                            }
                            
                            // rjf: log messages
                            if(eval.msgs.count != 0)
                            {
                              ui_spacer(ui_em(1.f, 1.f));
                              UI_TagF("weak") ui_label(s("--- Messages ---"));
                              for EachNode(n, E2_Msg, eval.msgs.first)
                              {
                                ui_label(n->string);
                              }
                            }
                          }
#endif
                          
                          // rjf: apply locks
                          {
                            CFG_Node *cfg = row_info->group_cfg_child;
                            if(next_cell_is_locked != cell_is_locked && cfg != &cfg_nil_node)
                            {
                              if(next_cell_is_locked)
                              {
                                E_Space space = row->eval.space;
                                D_Entity *entity = rd_ctrl_entity_from_eval_space(space);
                                CFG_Node *locked = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, s("locked"));
                                cfg_node_release_all_children(rd_state->cfg, locked);
                                CFG_Node *mid = cfg_node_new(rd_state->cfg, locked, s("mid"));
                                cfg_node_newf(rd_state->cfg, mid, "%I64u", entity->handle.server_id);
                                CFG_Node *pid = cfg_node_new(rd_state->cfg, locked, s("pid"));
                                cfg_node_newf(rd_state->cfg, pid, "%I64u", entity->os_id);
                                CFG_Node *addr = cfg_node_new(rd_state->cfg, locked, s("addr"));
                                cfg_node_newf(rd_state->cfg, addr, "0x%I64x", row->eval.value.u64);
                                CFG_Node *type = cfg_node_new(rd_state->cfg, locked, s("type"));
                                cfg_node_new(rd_state->cfg, type, e_type_string_from_key(scratch.arena, row->eval.irtree.type_key));
                              }
                              else
                              {
                                cfg_node_release(rd_state->cfg, cfg_node_child_from_string(cfg, s("locked")));
                              }
                            }
                          }
                          
                          // rjf: apply browse
                          if(browse_cell)
                          {
                            String8 current_path = rd_file_path_from_eval(scratch.arena, cell->eval);
                            ewv->next_cursor = ewv->next_mark = cell_pt;
                            if(!rd_watch_pt_match(ewv->cursor, cell_pt) && ewv->text_editing)
                            {
                              rd_cmd(RD_CmdKind_Accept);
                            }
                            rd_cmd(RD_CmdKind_FocusPanel);
                            if(current_path.size != 0)
                            {
                              rd_cmd(RD_CmdKind_SetCurrentPath, .file_path = str8_chop_last_slash(current_path));
                            }
                            rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_PickFilePath].string, .create_new = path_can_not_exist);
                          }
                        }
                      }
                      
                      ////////////
                      //- rjf: handle interactions
                      //
                      {
                        // rjf: hover -> debug log
                        if(DEV_eval_compiler_tooltips)
                        {
                          if(ui_hovering(sig)) UI_Tooltip
                          {
                            String8 text = e_debug_log_from_expr_string(scratch.arena, cell->eval.string);
                            String8List lines = str8_split(scratch.arena, text, (U8 *)"\n", 1, StringSplitFlag_KeepEmpties);
                            for(String8Node *n = lines.first; n != 0; n = n->next)
                            {
                              if(n->string.size != 0)
                              {
                                ui_label(n->string);
                              }
                            }
                          }
                        }
                        
                        // rjf: hover -> rich hover cfgs
                        if(ui_hovering(sig) && cell_info.cfg != &cfg_nil_node)
                        {
                          RD_RegsScope(.cfg = cell_info.cfg->id, .no_rich_tooltip = 1) rd_set_hover_regs(RD_RegSlot_Cfg);
                        }
                        
                        // rjf: hover -> rich hover entities
                        else if(ui_hovering(sig) && cell_info.entity != &d_entity_nil)
                        {
                          RD_RegsScope(.ctrl_entity = cell_info.entity->handle, .no_rich_tooltip = 1) rd_set_hover_regs(RD_RegSlot_CtrlEntity);
                        }
                        
                        // rjf: hover -> rich hover commands (mini only)
                        else if(ui_hovering(sig) && cell_info.cmd_name.size != 0 && cell->px != 0)
                        {
                          RD_RegsScope(.cmd_name = cell_info.cmd_name, .ui_key = sig.box->key) rd_set_hover_regs(RD_RegSlot_CmdName);
                        }
                        
                        // rjf: hover -> rich hover address ranges
                        else if(ui_hovering(sig) && !(cell_info.flags & RD_WatchCellFlag_Expr))
                        {
                          RD_RegsScope(.eval_space = cell->eval.space, .vaddr_range = cell_vaddr_rng, .src_ui_key = watch_rich_hover_key) rd_set_hover_regs(RD_RegSlot_VaddrRange);
                        }
                        
                        // rjf: dragging -> drag/drop
                        if(ui_dragging(sig) && !contains_2f32(sig.box->rect, ui_mouse()) &&
                           (!cell_selected || !ewv->text_editing))
                        {
                          if(cell->eval.space.kind == E_SpaceKind_FileSystem)
                          {
                            String8 file_path = rd_file_path_from_eval(scratch.arena, cell->eval);
                            RD_RegsScope(.file_path = file_path) rd_drag_begin(RD_RegSlot_FilePath);
                          }
                          else if(cell_info.cfg != &cfg_nil_node)
                          {
                            RD_RegsScope(.cfg = cell_info.cfg->id) rd_drag_begin(RD_RegSlot_Cfg);
                          }
                          else if(cell_info.entity != &d_entity_nil)
                          {
                            RD_RegsScope(.ctrl_entity = cell_info.entity->handle) switch(cell_info.entity->kind)
                            {
                              default:{rd_drag_begin(RD_RegSlot_CtrlEntity);}break;
                              case D_EntityKind_Server:{RD_RegsScope(.server = cell_info.entity->handle) rd_drag_begin(RD_RegSlot_Server);}break;
                              case D_EntityKind_Process:{RD_RegsScope(.process = cell_info.entity->handle) rd_drag_begin(RD_RegSlot_Process);}break;
                              case D_EntityKind_Module:{RD_RegsScope(.module = cell_info.entity->handle) rd_drag_begin(RD_RegSlot_Module);}break;
                              case D_EntityKind_Thread:{RD_RegsScope(.thread = cell_info.entity->handle) rd_drag_begin(RD_RegSlot_Thread);}break;
                            }
                          }
                          else if(cell->eval.space.kind == D_EvalSpaceKind_Entity ||
                                  cell->eval.space.kind == E_SpaceKind_FileSystem ||
                                  cell->eval.space.kind == E_SpaceKind_File ||
                                  cell->eval.space.kind == E_SpaceKind_Null)
                          {
                            RD_RegsScope(.expr = e_full_expr_string_from_key(scratch.arena, cell->eval.key))
                            {
                              if(cell->flags & RD_WatchCellFlag_Expr)
                              {
                                rd_regs()->cfg = row_info->group_cfg_child->id;
                              }
                              rd_drag_begin(RD_RegSlot_Expr);
                            }
                          }
                        }
                        
                        // rjf: (normally) single-click -> move selection here
                        if(!(cell_info.flags & RD_WatchCellFlag_ActivateWithSingleClick) && ui_pressed(sig))
                        {
                          ewv->next_cursor = ewv->next_mark = cell_pt;
                          pressed = 1;
                        }
                        
                        // rjf: right-click -> move selection here, open query
                        if(ui_right_clicked(sig))
                        {
                          selected_eval = cell->eval;
                          ewv->next_cursor = ewv->next_mark = cell_pt;
                          pressed = 1;
                          D_Entity *entity = rd_ctrl_entity_from_eval_space(cell->eval.space);
                          if(cell->eval.space.kind == D_EvalSpaceKind_Entity)
                          {
                            rd_cmd(RD_CmdKind_CancelAllQueries);
                            rd_cmd(RD_CmdKind_PushQuery,
                                   .expr = s("query:memory_eval_commands"),
                                   .do_implicit_root = 1,
                                   .do_lister = 1,
                                   .activate_with_single_click = 1,
                                   .small_size = 1,
                                   .ui_key = cell_box->key);
                          }
                          else if(cell->eval.space.kind == RD_EvalSpaceKind_MetaCtrlEntity && entity->kind == D_EntityKind_Module)
                          {
                            rd_cmd(RD_CmdKind_CancelAllQueries);
                            rd_cmd(RD_CmdKind_PushQuery,
                                   .expr = s("query:module_commands"),
                                   .do_implicit_root = 1,
                                   .do_lister = 1,
                                   .activate_with_single_click = 1,
                                   .small_size = 1,
                                   .ui_key = cell_box->key,
                                   .ctx_expr = cell->eval.string);
                          }
                        }
                        
                        // rjf: reversion
                        if(revert_cell && cell->eval.space.kind == RD_EvalSpaceKind_MetaCfg)
                        {
                          CFG_Node *cfg = rd_cfg_from_eval_space(cell->eval.space);
                          String8 child_key = e_string_from_id(cell->eval.space.u64s[1]);
                          cfg_node_release(rd_state->cfg, cfg_node_child_from_string(cfg, child_key));
                        }
                        
                        // rjf: activation (double-click normally, or single-clicks with special buttons)
                        if((!(cell_info.flags & RD_WatchCellFlag_ActivateWithSingleClick) && ui_double_clicked(sig)) ||
                           ((cell_info.flags & RD_WatchCellFlag_ActivateWithSingleClick) && ui_clicked(sig)) ||
                           (prefer_single_click_to_activate && ui_pressed(sig)) ||
                           sig.f & UI_SignalFlag_KeyboardPressed)
                        {
                          // rjf: kill if a double-clickable cell
                          if(!(cell_info.flags & RD_WatchCellFlag_ActivateWithSingleClick))
                          {
                            ui_kill_action();
                          }
                          
                          // rjf: cell w/ a visualizer hook? ->
                          // if keyboard: open in tab, if within tab
                          // if double-click: focus this visualizer (via edit)
                          if(cell->kind == RD_WatchCellKind_ViewUI &&
                             cell_info.view_ui_rule != &rd_nil_view_ui_rule &&
                             cell_view != &cfg_nil_node)
                          {
                            if(!view_is_floating && sig.f & UI_SignalFlag_KeyboardPressed)
                            {
                              cfg_node_unhook(rd_state->cfg, cell_view->parent, cell_view);
                              cfg_node_insert_child(rd_state->cfg, view->parent, view, cell_view);
                              rd_cmd(RD_CmdKind_FocusTab, .tab = cell_view->id);
                            }
                            else if(sig.f & UI_SignalFlag_DoubleClicked)
                            {
                              ewv->next_cursor = ewv->next_mark = cell_pt;
                              if(!rd_watch_pt_match(ewv->cursor, cell_pt) && ewv->text_editing)
                              {
                                rd_cmd(RD_CmdKind_Accept);
                              }
                              rd_cmd(RD_CmdKind_Edit);
                            }
                          }
                          
                          // rjf: this watch window is a lister? -> move cursor & edit or accept
                          else if(cfg_node_child_from_string(view, str8_lit("lister")) != &cfg_nil_node ||
                                  cfg_node_child_from_string(view, str8_lit("autocomplete")) != &cfg_nil_node)
                          {
                            ewv->next_cursor = ewv->next_mark = cell_pt;
                            if(cell_info.flags & RD_WatchCellFlag_CanEdit)
                            {
                              // TODO(rjf): @hack - we really want navigations to be event-like, but we need
                              // to insert a dumb no-op here so that the "rugpull" cursor move can take effect
                              // before the edit command we are queueing up...
                              rd_cmd(RD_CmdKind_Edit);
                              rd_cmd(RD_CmdKind_Edit);
                            }
                            else
                            {
                              rd_cmd(RD_CmdKind_Edit);
                              ewv->next_cursor = ewv->next_mark = cell_pt;
                              rd_cmd(RD_CmdKind_Accept);
                            }
                          }
                          
                          // rjf: has a command name? -> push command
                          else if(cell_info.cmd_name.size != 0)
                          {
                            String8 cmd_name = cell_info.cmd_name;
                            RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
                            RD_RegsScope()
                            {
                              RD_RegSlot ctx_filled_reg_slot = rd_regs_fill_slot_from_cell_ctx(ctx_expr, row);
                              if(ctx_filled_reg_slot == cmd_kind_info->query.slot || !(cmd_kind_info->query.flags & RD_QueryFlag_Required))
                              {
                                rd_push_cmd(cmd_name, rd_regs());
                              }
                              else
                              {
                                rd_cmd(RD_CmdKind_RunCommand, .cmd_name = cmd_name);
                              }
                            }
#if 0
                            String8 cmd_name = cell_info.cmd_name;
                            RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
                            D_Entity *entity = rd_ctrl_entity_from_eval_space(row->eval.space);
                            CFG_Node *cfg = rd_cfg_from_eval_space(row->eval.space);
                            if(cfg == &cfg_nil_node)
                            {
                              cfg = rd_cfg_from_eval_space(row->block->eval.space);
                            }
                            if(entity == &d_entity_nil)
                            {
                              entity = rd_ctrl_entity_from_eval_space(row->eval.space);
                            }
                            RD_RegsScope(.cfg = cfg->id, .ctrl_entity = entity->handle)
                            {
                              if(cfg != &cfg_nil_node)
                              {
                                CFG_PanelTree panels = cfg_panel_tree_from_cfg(scratch.arena, cfg);
                                CFG_PanelNode *parent_panel_node = cfg_panel_node_from_tree_cfg(panels.root, cfg->parent);
                                if(parent_panel_node != &cfg_nil_panel_node)
                                {
                                  rd_regs()->tab = rd_regs()->view = cfg->id;
                                }
                              }
                              if(!(cmd_kind_info->query.flags & RD_QueryFlag_Required) ||
                                 (cmd_kind_info->query.slot == RD_RegSlot_Cfg && cfg != &cfg_nil_node) ||
                                 (cmd_kind_info->query.slot == RD_RegSlot_CtrlEntity && entity != &d_entity_nil))
                              {
                                rd_push_cmd(cell_info.cmd_name, rd_regs());
                              }
                              else
                              {
                                rd_cmd(RD_CmdKind_RunCommand, .cmd_name = cmd_name);
                              }
                            }
#endif
                          }
                          
                          // rjf: row has callstack info? -> select unwind
                          else if(row_info->callstack_thread != &d_entity_nil)
                          {
                            rd_cmd(RD_CmdKind_SelectThread, .thread = row_info->callstack_thread->handle);
                            rd_cmd(RD_CmdKind_SelectUnwind,
                                   .unwind_count = row_info->callstack_unwind_index,
                                   .inline_depth = row_info->callstack_inline_depth);
                          }
                          
                          // rjf: can edit? -> begin editing
                          else if(!(sig.f & UI_SignalFlag_KeyboardPressed) && cell_info.flags & RD_WatchCellFlag_CanEdit)
                          {
                            ewv->next_cursor = ewv->next_mark = cell_pt;
                            if(!rd_watch_pt_match(ewv->cursor, cell_pt))
                            {
                              // TODO(rjf): see above @hack
                              rd_cmd(RD_CmdKind_Edit);
                            }
                            rd_cmd(RD_CmdKind_Edit);
                          }
                          
                          // rjf: can expand? -> expand
                          else if(sig.f & UI_SignalFlag_KeyboardPressed && row_is_expandable)
                          {
                            next_row_expanded = !row_expanded;
                          }
                          
                          // rjf: can't edit, but evaluates w/ a type in debug info? -> go to voff
                          else if(e_type_key_unwrap(cell->eval.irtree.type_key, E_TypeUnwrapFlag_All).kind == E_TypeKeyKind_Ext ||
                                  cell->eval.space.kind == D_EvalSpaceKind_Entity)
                          {
                            // rjf: try to unpack debug info from type
                            E_TypeKey type_key = e_type_key_unwrap(cell->eval.irtree.type_key, E_TypeUnwrapFlag_All);
                            DI_Key dbgi_key = {0};
                            String8 dbgi_path = {0};
                            {
                              E_DbgInfo *dbg_info = e_dbg_info_from_type_key(type_key);
                              dbgi_key = dbg_info->dbgi_key;
                              dbgi_path = dbg_info->name;
                            }
                            
                            // rjf: if this is a vaddr evaluation, then unpack voff/vaddr & switch to module's debug info
                            U64 vaddr = 0;
                            U64 voff = cell->eval.value.u64;
                            D_Entity *process = rd_ctrl_entity_from_eval_space(cell->eval.space);
                            D_Entity *module = &d_entity_nil;
                            if(process->kind == D_EntityKind_Process)
                            {
                              vaddr = cell->eval.value.u64;
                              module = d_module_from_process_vaddr(process, vaddr);
                              voff = d_voff_from_vaddr(module, vaddr);
                              dbgi_key = d_dbgi_key_from_module(module);
                            }
                            
                            // rjf: voff * debug info -> lines
                            D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, voff);
                            
                            // rjf: snap to line
                            if(lines.first != 0)
                            {
                              String8 file_path = lines.first->v.file_path;
                              TxtPt pt = lines.first->v.pt;
                              rd_cmd(RD_CmdKind_FindCodeLocation,
                                     .file_path = file_path,
                                     .line_num = (U64)pt.line,
                                     .column_num = (U64)pt.column,
                                     .vaddr = vaddr,
                                     .process = process->handle,
                                     .module = module->handle,
                                     .dbgi_key = dbgi_key);
                            }
                          }
                          
                          // rjf: can't edit, but has cfg? -> find or select
                          else if(cell_info.cfg != &cfg_nil_node)
                          {
                            CFG_Node *cfg = cell_info.cfg;
                            RD_Location loc = rd_location_from_cfg(cfg);
                            if(loc.file_path.size != 0)
                            {
                              rd_cmd(RD_CmdKind_FindCodeLocation,
                                     .vaddr = 0,
                                     .file_path = loc.file_path,
                                     .line_num = (U64)loc.pt.line,
                                     .column_num = (U64)loc.pt.column);
                            }
                            else if(loc.expr.size != 0)
                            {
                              U64 value = e_value_from_string(loc.expr).u64;
                              rd_cmd(RD_CmdKind_FindCodeLocation, .vaddr = value);
                            }
                            else if(str8_match(cfg->string, str8_lit("target"), 0) && sig.event_flags & WM_Modifier_Ctrl)
                            {
                              rd_cmd(RD_CmdKind_EnableCfg, .cfg = cfg->id);
                            }
                            else if(str8_match(cfg->string, str8_lit("target"), 0))
                            {
                              rd_cmd(RD_CmdKind_SelectCfg, .cfg = cfg->id);
                            }
                          }
                          
                          // rjf: can't edit, but has thread? -> select
                          else if(cell_info.entity->kind == D_EntityKind_Thread)
                          {
                            rd_cmd(RD_CmdKind_SelectThread, .thread = cell_info.entity->handle);
                          }
                          
                          // rjf: other cases, but this watch window is floating, and this has a cfg/entity? -> push query
                          else if(view_is_floating && (cell_info.entity != &d_entity_nil || cell_info.cfg != &cfg_nil_node))
                          {
                            rd_cmd(RD_CmdKind_CancelAllQueries);
                            rd_cmd(RD_CmdKind_PushQuery, .expr = e_full_expr_string_from_key(scratch.arena, cell->eval.key));
                          }
                          
                          // rjf: is file eval? -> switch to file
                          else if(cell_info.file_path.size != 0)
                          {
                            rd_cmd(RD_CmdKind_FindCodeLocation, .cfg = 0, .file_path = cell_info.file_path, .line_num = 0, .column_num = 0);
                          }
                        }
                        
                        // rjf: hovering with inheritance string -> show tooltip
                        if(ui_hovering(sig) && cell_info.inheritance_tooltip.size != 0) UI_Tooltip
                        {
                          UI_PrefWidth(ui_children_sum(1)) UI_Row UI_PrefWidth(ui_text_dim(1, 1)) UI_TextPadding(0)
                          {
                            ui_labelf("Inherited from ");
                            RD_Font(RD_FontSlot_Code) rd_code_label(1.f, 0, ui_color_from_name(str8_lit("code_default")), cell_info.inheritance_tooltip);
                          }
                        }
                        
                        // rjf: hovering with error tooltip -> show tooltip
                        if(ui_hovering(sig) && cell_info.error_tooltip.size != 0) UI_Tooltip
                        {
                          UI_PrefWidth(ui_children_sum(1)) rd_error_label(cell_info.error_tooltip);
                        }
                      }
                      
                      ////////////
                      //- rjf: commit toggle changes
                      //
                      if(next_cell_toggled != cell_toggled)
                      {
                        rd_commit_eval_value_string(cell->eval, next_cell_toggled ? str8_lit("1") : str8_lit("0"));
                      }
                      
                      ////////////
                      //- rjf: commit slider changes
                      //
                      if(next_cell_slider_value != cell_slider_value)
                      {
                        String8 new_value_string = {0};
                        switch(slider_value_type_kind)
                        {
                          default:
                          if(e_type_kind_is_integer(slider_value_type_kind))
                          {
                            S64 new_value = (S64)((next_cell_slider_value * (cell_slider_max.s64 - cell_slider_min.s64)) + cell_slider_min.s64);
                            new_value = Clamp(cell_slider_min.s64, new_value, cell_slider_max.s64);
                            new_value_string = push_str8f(scratch.arena, "%I64d", new_value);
                          }break;
                          case E_TypeKind_F32:
                          {
                            F32 new_value = (next_cell_slider_value * (cell_slider_max.f32 - cell_slider_min.f32)) + cell_slider_min.f32;
                            new_value = Clamp(cell_slider_min.f32, new_value, cell_slider_max.f32);
                            new_value_string = push_str8f(scratch.arena, "%f", new_value);
                          }break;
                          case E_TypeKind_F64:
                          {
                            F64 new_value = (F64)((next_cell_slider_value * (cell_slider_max.f64 - cell_slider_min.f64)) + cell_slider_min.f64);
                            new_value = Clamp(cell_slider_min.f64, new_value, cell_slider_max.f64);
                            new_value_string = push_str8f(scratch.arena, "%f", new_value);
                          }break;
                        }
                        rd_commit_eval_value_string(cell->eval, new_value_string);
                      }
                      
                      ////////////
                      //- rjf: bump x pixel coordinate
                      //
                      cell_x_px = next_cell_x_px;
                      
                      if(row_depth > 0) { ui_pop_tag(); }
                    }
                  }
                  
                  //////////////////////
                  //- rjf: commit expansion state changes
                  //
                  if(next_row_expanded != row_expanded)
                  {
                    if(!ev_key_match(ev_key_root(), row->key))
                    {
                      ev_key_set_expansion(eval_view, row->block->key, row->key, next_row_expanded);
                    }
                  }
                }
              }
            }
          }
        }
        
        ////////////////////////
        //- rjf: fill registers
        //
        if(cfg_node_child_from_string(view, str8_lit("lister")) == &cfg_nil_node)
        {
          rd_regs()->expr = e_full_expr_string_from_key(rd_frame_arena(), selected_eval.key);
        }
        
        //////////////////////////////
        //- rjf: general table-wide press logic
        //
        if(pressed)
        {
          rd_cmd(RD_CmdKind_FocusPanel);
        }
        
        //////////////////////////////
        //- rjf: disable query if text editing is occurring
        //
        vs->contents_are_focused = ewv->text_editing;
        
        rd_store_view_scroll_pos(scroll_pos);
      }
      scratch_end(scratch);
    }
    
    ////////////////////////////
    //- rjf: visualizer hook
    //
    else
    {
      Temp scratch = scratch_begin(0, 0);
      RD_ViewUIRule *view_ui_rule = rd_view_ui_rule_from_string(view_name);
      E_Eval expr_eval = e_eval_from_string(expr_string);
      
      // rjf: peek presses, steal focus from query bar
      for(UI_Event *evt = 0; ui_next_event(&evt);)
      {
        if(evt->kind == UI_EventKind_Press && contains_2f32(rect, evt->pos))
        {
          vs->contents_are_focused = 1;
          break;
        }
      }
      
      // rjf: 'pull out' button, if floating
      if(view_is_floating)
      {
        UI_Signal pull_out_sig = {0};
        UI_TagF(".") UI_TagF("tab") UI_Rect(r2f32p(floor_f32(ui_top_font_size()*1.5f),
                                                   floor_f32(ui_top_font_size()*1.5f),
                                                   floor_f32(ui_top_font_size()*1.5f + ui_top_font_size()*3.f),
                                                   floor_f32(ui_top_font_size()*1.5f + ui_top_font_size()*3.f)))
          UI_CornerRadius(floor_f32(ui_top_font_size()*1.5f))
          UI_TextAlignment(UI_TextAlign_Center)
          RD_Font(RD_FontSlot_Icons)
          UI_FontSize(floor_f32(ui_top_font_size()*0.9f))
        {
          UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                  UI_BoxFlag_Floating|
                                                  UI_BoxFlag_DrawText|
                                                  UI_BoxFlag_DrawBorder|
                                                  UI_BoxFlag_DrawBackground|
                                                  UI_BoxFlag_DrawActiveEffects|
                                                  UI_BoxFlag_DrawHotEffects,
                                                  "%S###pull_out",
                                                  rd_icon_kind_text_table[RD_IconKind_Window]);
          pull_out_sig = ui_signal_from_box(box);
        }
        if(ui_dragging(pull_out_sig) && !contains_2f32(pull_out_sig.box->rect, ui_mouse()))
        {
          rd_drag_begin(RD_RegSlot_View);
        }
        if(ui_hovering(pull_out_sig)) UI_Tooltip RD_Font(RD_FontSlot_Main)
        {
          ui_state->tooltip_anchor_key = pull_out_sig.box->key;
          ui_labelf("Pull Out As New Tab");
        }
      }
      
      // rjf: build ui via hook
      E_ParentKey(expr_eval.key)
      {
        view_ui_rule->ui(expr_eval, rect);
      }
      
      scratch_end(scratch);
    }
  }
  
  ////////////////////////////
  //- rjf: catchall completion controls
  //
  if(vs->query_is_open) UI_Focus(UI_FocusKind_On)
  {
    if(ui_is_focus_active() && ui_slot_press(UI_EventActionSlot_Cancel))
    {
      vs->query_is_open = 0;
      vs->query_string_size = 0;
    }
    if(ui_is_focus_active() && ui_slot_press(UI_EventActionSlot_Accept))
    {
      String8 cmd_name = rd_view_query_cmd();
      String8 input = rd_view_query_input();
      RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
      RD_RegsScope()
      {
        rd_regs_fill_slot_from_string(cmd_kind_info->query.slot, str8_zero(), input);
        rd_cmd(RD_CmdKind_CompleteQuery);
      }
    }
  }
  
  vs->last_frame_index_built = rd_state->frame_index;
  ProfEnd();
}

////////////////////////////////
//~ rjf: View Building API

//- rjf: view info extraction

internal Arena *
rd_view_arena(void)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  return view_state->arena;
}

internal UI_ScrollPt2
rd_view_scroll_pos(void)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  return view_state->scroll_pos;
}

internal EV_View *
rd_view_eval_view(void)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  return view_state->ev_view;
}

internal String8
rd_view_query_cmd(void)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  CFG_Node *query = cfg_node_child_from_string(view, str8_lit("query"));
  CFG_Node *cmd = cfg_node_child_from_string(query, str8_lit("cmd"));
  String8 string = cmd->first->string;
  return string;
}

internal String8
rd_view_query_input(void)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  CFG_Node *query = cfg_node_child_from_string(view, str8_lit("query"));
  CFG_Node *input = cfg_node_child_from_string(query, str8_lit("input"));
  String8 string = input->first->string;
  return string;
}

internal String8
rd_view_setting_from_name(String8 name)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  String8 result = cfg_node_child_from_string(view, name)->first->string;
  if(result.size == 0)
  {
    result = rd_default_setting_from_names(view->string, name);
  }
  return result;
}

internal E_Value
rd_view_setting_value_from_name(String8 name)
{
  String8 expr = rd_view_setting_from_name(name);
  E_Eval eval = e_eval_from_string(expr);
  E_Value result = e_value_eval_from_eval(eval).value;
  return result;
}

internal B32
rd_view_setting_b32_from_name(String8 name)
{
  String8 string = rd_view_setting_from_name(name);
  B32 result = !!e_value_from_stringf("raw((bool)(%S))", string).u64;
  return result;
}

internal U64
rd_view_setting_u64_from_name(String8 name)
{
  String8 string = rd_view_setting_from_name(name);
  U64 result = e_value_from_stringf("raw((uint64)(%S))", string).u64;
  return result;
}

internal F32
rd_view_setting_f32_from_name(String8 name)
{
  String8 string = rd_view_setting_from_name(name);
  F32 result = e_value_from_stringf("raw((float32)(%S))", string).f32;
  return result;
}

internal U64
rd_view_setting_addr_from_name(String8 name)
{
  U64 result = 0;
  String8 string = rd_view_setting_from_name(name);
  E_Eval eval = e_eval_from_string(string);
  E_TypeKey type_key = e_type_key_unwrap(eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative);
  E_TypeKind type_kind = e_type_kind_from_key(type_key);
  if(eval.irtree.mode == E_Mode_Offset && e_space_match(e_base_ctx->thread_reg_space, eval.space))
  {
    E_Eval value_eval = e_value_eval_from_eval(eval);
    result = value_eval.value.u64;
  }
  else if(eval.irtree.mode == E_Mode_Offset && !e_type_kind_is_pointer_or_ref(type_kind))
  {
    result = eval.value.u64;
  }
  else
  {
    result = e_value_eval_from_eval(eval).value.u64;
  }
  return result;
}

//- rjf: evaluation & tag (a view's 'call') parameter extraction

internal Rng1U64
rd_space_range_from_eval(E_Eval eval)
{
  Rng1U64 range = e_range_from_eval(eval);
  U64 size_setting = rd_view_setting_value_from_name(str8_lit("size")).u64;
  if(size_setting != 0)
  {
    range.max = range.min + size_setting;
  }
  return range;
}

internal TXT_LangKind
rd_lang_kind_from_eval(E_Eval eval)
{
  TXT_LangKind lang_kind = TXT_LangKind_Null;
  Temp scratch = scratch_begin(0, 0);
  String8 file_path = rd_file_path_from_eval(scratch.arena, eval);
  if(file_path.size != 0)
  {
    lang_kind = txt_lang_kind_from_extension(str8_skip_last_dot(file_path));
  }
  scratch_end(scratch);
  return lang_kind;
}

internal Arch
rd_arch_from_eval(E_Eval eval)
{
  // rjf: try implicitly from either `eval` itself, or from context
  D_Entity *ctrl_entity = rd_ctrl_entity_from_eval_space(eval.space);
  D_Entity *process = d_process_from_entity(ctrl_entity);
  if(process == &d_entity_nil)
  {
    process = d_entity_from_handle(rd_regs()->process);
  }
  Arch arch = process->arch;
  if(arch == Arch_Null)
  {
    arch = Arch_CURRENT;
  }
  
  // rjf: try arch arguments
  E_Type *type = e_type_from_key(eval.irtree.type_key);
  if(type->kind == E_TypeKind_Lens)
  {
    for EachIndex(idx, type->count)
    {
      E_Expr *arg = type->args[idx];
      {
        String8 arg_arch_string = arg->string;
        if(arg->kind == E_ExprKind_Define && str8_match(arg->first->string, str8_lit("arch"), 0))
        {
          arg_arch_string = arg->first->next->string;
        }
        if(str8_match(arg->first->next->string, str8_lit("x64"), 0))
        {
          arch = Arch_x64;
          break;
        }
      }
    }
  }
  
  return arch;
}

//- rjf: pushing/attaching view resources

internal void *
rd_view_state_by_size(U64 size)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  if(view_state->user_data == 0)
  {
    view_state->user_data = push_array(view_state->arena, U8, size);
  }
  return view_state->user_data;
}

internal Arena *
rd_push_view_arena(void)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  RD_ArenaExt *ext = push_array(view_state->arena, RD_ArenaExt, 1);
  ext->arena = arena_alloc();
  SLLQueuePush(view_state->first_arena_ext, view_state->last_arena_ext, ext);
  return ext->arena;
}

//- rjf: storing view-attached state

internal void
rd_store_view_expr_string(String8 string)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  CFG_Node *expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("expression"));
  cfg_node_new_replace(rd_state->cfg, expr, string);
}

internal void
rd_store_view_loading_info(B32 is_loading, U64 progress_u64, U64 progress_u64_target)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  B32 loading_state_is_new = (is_loading && view_state->loading_t_target != (F32)!!is_loading);
  view_state->loading_t_target = (F32)!!is_loading;
  view_state->loading_progress_v = progress_u64;
  view_state->loading_progress_v_target = progress_u64_target;
  if(loading_state_is_new || view_state->last_frame_index_built+1 < rd_state->frame_index)
  {
    view_state->loading_t = view_state->loading_t_target;
  }
}

internal void
rd_store_view_scroll_pos(UI_ScrollPt2 pos)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  RD_ViewState *view_state = rd_view_state_from_cfg(view);
  view_state->scroll_pos = pos;
}

internal void
rd_store_view_param(String8 key, String8 value)
{
  CFG_Node *view = cfg_node_from_id(rd_regs()->view);
  CFG_Node *child = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, key);
  cfg_node_new_replace(rd_state->cfg, child, value);
}

internal void
rd_store_view_paramf(String8 key, char *fmt, ...)
{
  Temp scratch = scratch_begin(0, 0);
  va_list args;
  va_start(args, fmt);
  String8 string = push_str8fv(scratch.arena, fmt, args);
  rd_store_view_param(key, string);
  va_end(args);
  scratch_end(scratch);
}

////////////////////////////////
//~ rjf: Window Functions

internal String8
rd_push_window_title(Arena *arena)
{
  CFG_Node *root = cfg_node_root();
  CFG_Node *project = cfg_node_child_from_string(root, str8_lit("project"));
  CFG_Node *name = cfg_node_child_from_string(project, str8_lit("name"));
  String8 project_name = name->first->string;
  if(project_name.size == 0)
  {
    String8 prof_path = rd_state->project_path;
    prof_path = str8_chop_last_dot(prof_path);
    project_name = str8_skip_last_slash(prof_path);
  }
  String8 result = str8f(arena, "%S%s%s", project_name, project_name.size != 0 ? " - " : "", BUILD_TITLE " (" BUILD_VERSION_STRING_LITERAL " " BUILD_RELEASE_PHASE_STRING_LITERAL ")");
  return result;
}

internal CFG_Node *
rd_window_from_cfg(CFG_Node *cfg)
{
  CFG_Node *result = &cfg_nil_node;
  for(CFG_Node *c = cfg; c != &cfg_nil_node; c = c->parent)
  {
    if(c->parent->parent == cfg_node_root() && str8_match(c->string, s("window"), 0))
    {
      result = c;
      break;
    }
  }
  return result;
}

internal RD_WindowState *
rd_window_state_from_cfg(CFG_Node *cfg)
{
  //- rjf: unpack
  CFG_Node *window_cfg = rd_window_from_cfg(cfg);
  CFG_ID id = window_cfg->id;
  
  //- rjf: scan for existing window
  RD_WindowState *ws = &rd_nil_window_state;
  if(id != 0 &&
     id == rd_state->window_state_last_accessed_id &&
     id == rd_state->window_state_last_accessed->cfg_id)
  {
    ws = rd_state->window_state_last_accessed;
  }
  else
  {
    U64 hash = d_hash_from_string(str8_struct(&id));
    U64 slot_idx = hash%rd_state->window_state_slots_count;
    RD_WindowStateSlot *slot = &rd_state->window_state_slots[slot_idx];
    for(RD_WindowState *w = slot->first; w != 0; w = w->hash_next)
    {
      if(w->cfg_id == id)
      {
        ws = w;
        break;
      }
    }
  }
  
  //- rjf: allocate/open new window if one was not found
  B32 need_wm_state = !rd_state->hidden_mode;
  if(window_cfg != &cfg_nil_node && ws == &rd_nil_window_state)
  {
    // rjf: allocate window
    ws = rd_state->free_window_state;
    if(ws != 0)
    {
      SLLStackPop_N(rd_state->free_window_state, order_next);
    }
    else
    {
      ws = push_array_no_zero(rd_state->arena, RD_WindowState, 1);
    }
    MemoryZeroStruct(ws);
    
    // rjf: fill out window
    ws->cfg_id = id;
    ws->arena = arena_alloc();
    ws->ui = ui_state_alloc();
    ws->drop_completion_arena = arena_alloc();
    ws->query_arena = arena_alloc();
    ws->hover_eval_arena = arena_alloc();
    ws->autocomp_arena = arena_alloc();
    
    // rjf: hook up window links
    U64 hash = d_hash_from_string(str8_struct(&id));
    U64 slot_idx = hash%rd_state->window_state_slots_count;
    RD_WindowStateSlot *slot = &rd_state->window_state_slots[slot_idx];
    DLLPushBack_NPZ(&rd_nil_window_state, rd_state->first_window_state, rd_state->last_window_state, ws, order_next, order_prev);
    DLLPushBack_NP(slot->first, slot->last, ws, hash_next, hash_prev);
  }
  
  //- rjf: if we need a real window, and we don't have one -> create
  if(ws != &rd_nil_window_state && need_wm_state && wm_window_match(ws->os, wm_window_zero()))
  {
    Temp scratch = scratch_begin(0, 0);
    
    // rjf: reset 'frames alive' counter - controls first window show, etc.
    ws->frames_alive = 0;
    
    // rjf: unpack configuration options
    B32 has_pos = 0;
    Vec2F32 pos = {0};
    Vec2F32 size = {0};
    WM_Monitor preferred_monitor = {0};
    {
      CFG_Node *pos_cfg = cfg_node_child_from_string(window_cfg, s("pos"));
      has_pos = (pos_cfg != &cfg_nil_node);
      CFG_Node *size_cfg = cfg_node_child_from_string(window_cfg, s("size"));
      CFG_Node *monitor_cfg = cfg_node_child_from_string(window_cfg, s("monitor"));
      pos.x = (F32)f64_from_str8(pos_cfg->first->string);
      pos.y = (F32)f64_from_str8(pos_cfg->first->next->string);
      size.x = (F32)f64_from_str8(size_cfg->first->string);
      size.y = (F32)f64_from_str8(size_cfg->first->next->string);
      WM_MonitorArray monitors = wm_push_monitors_array(scratch.arena);
      for EachIndex(idx, monitors.count)
      {
        String8 monitor_name = wm_name_from_monitor(scratch.arena, monitors.v[idx]);
        if(str8_match(monitor_name, monitor_cfg->first->string, StringMatchFlag_CaseInsensitive))
        {
          preferred_monitor = monitors.v[idx];
          break;
        }
      }
    }
    
    // rjf: create wm window, equip for rendering
    String8 title = rd_push_window_title(scratch.arena);
    ws->os = wm_window_open(r2f32p(pos.x, pos.y, pos.x+size.x, pos.y+size.y), (!has_pos*WM_WindowFlag_UseDefaultPosition)|WM_WindowFlag_CustomBorder, title);
    ws->mica_requested = ws->mica_enabled = ws->mica_dark = ws->mica_alt = 0;
    ws->r = r_window_equip(ws->os);
    ws->last_dpi = wm_dpi_from_window(ws->os);
    WM_Monitor zero_monitor = {0};
    if(!wm_monitor_match(zero_monitor, preferred_monitor))
    {
      wm_window_set_monitor(ws->os, preferred_monitor);
    }
    if(cfg_node_child_from_string(window_cfg, s("fullscreen")) != &cfg_nil_node)
    {
      wm_window_set_fullscreen(ws->os, 1);
    }
    if(cfg_node_child_from_string(window_cfg, s("maximized")) != &cfg_nil_node)
    {
      wm_window_set_maximized(ws->os, 1);
    }
    
    scratch_end(scratch);
  }
  
  //- rjf: if we don't want a real window, but we have one -> destroy
  else if(ws != &rd_nil_window_state && !need_wm_state && !wm_window_match(ws->os, wm_window_zero()))
  {
    r_window_unequip(ws->os, ws->r);
    wm_window_close(ws->os);
    MemoryZeroStruct(&ws->os);
    MemoryZeroStruct(&ws->r);
  }
  
  //- rjf: touch window for this frame
  if(ws != &rd_nil_window_state)
  {
    ws->last_frame_index_touched = rd_state->frame_index;
  }
  
  rd_state->window_state_last_accessed_id = ws->cfg_id;
  rd_state->window_state_last_accessed = ws;
  return ws;
}

internal RD_WindowState *
rd_window_state_from_os_handle(WM_Window os)
{
  RD_WindowState *ws = &rd_nil_window_state;
  {
    for(RD_WindowState *w = rd_state->first_window_state;
        w != &rd_nil_window_state;
        w = w->order_next)
    {
      if(wm_window_match(w->os, os))
      {
        ws = w;
        break;
      }
    }
  }
  return ws;
}

#if COMPILER_MSVC && !BUILD_DEBUG
NO_OPTIMIZE_BEGIN
#endif

internal void
rd_window_frame(void)
{
  Temp scratch = scratch_begin(0, 0);
  ProfBeginFunction();
  
  //////////////////////////////
  //- rjf: @window_frame_part unpack context
  //
  CFG_Node *window        = cfg_node_from_id(rd_regs()->window);
  RD_WindowState *ws      = rd_window_state_from_cfg(cfg_node_from_id(rd_regs()->window));
  CFG_PanelTree panel_tree= cfg_panel_tree_from_cfg(scratch.arena, window);
  B32 window_is_focused   = (wm_window_is_focused(ws->os) || ws->window_temporarily_focused_ipc);
  B32 popup_is_open       = (rd_state->popup_active);
  B32 query_is_open       = (ws->query_top != 0);
  U64 hover_eval_open_delay_us = 400000;
  B32 hover_eval_is_open  = (!popup_is_open &&
                             !query_is_open &&
                             ws->hover_eval_string.size != 0 &&
                             ws->hover_eval_firstt_us+hover_eval_open_delay_us < ws->hover_eval_lastt_us &&
                             rd_state->time_in_us - ws->hover_eval_lastt_us < hover_eval_open_delay_us);
  if(!window_is_focused || popup_is_open)
  {
    ws->menu_bar_key_held = 0;
    ws->menu_bar_focus_press_started = 0;
  }
  ws->window_temporarily_focused_ipc = 0;
  ui_select_state(ws->ui);
  
  //////////////////////////////
  //- rjf: @window_frame_part fill panel/view interaction registers
  //
  rd_regs()->panel = panel_tree.focused->cfg->id;
  rd_regs()->tab   = panel_tree.focused->selected_tab->id;
  rd_regs()->view  = panel_tree.focused->selected_tab->id;
  
  //////////////////////////////
  //- rjf: @window_frame_part compute window's theme
  //
  {
    Access *access = access_open();
    
    //- rjf: try to find theme settings from the project, then the user.
    CFG_NodePtrList colors_cfgs = {0};
    CFG_Node *theme_parents[] =
    {
      cfg_node_child_from_string(cfg_node_root(), str8_lit("project")),
      cfg_node_child_from_string(cfg_node_root(), str8_lit("user"))
    };
    CFG_Node *theme_cfgs[] =
    {
      &cfg_nil_node,
      &cfg_nil_node,
    };
    for EachIndex(idx, ArrayCount(theme_parents))
    {
      CFG_Node *parent_cfg = theme_parents[idx];
      if(theme_cfgs[idx] == &cfg_nil_node)
      {
        CFG_Node *possible_theme_cfg = cfg_node_child_from_string(parent_cfg, str8_lit("theme"));
        if(possible_theme_cfg != &cfg_nil_node)
        {
          theme_cfgs[idx] = possible_theme_cfg;
        }
      }
      for(CFG_Node *child = parent_cfg->first; child != &cfg_nil_node; child = child->next)
      {
        if(str8_match(child->string, str8_lit("theme_color"), 0))
        {
          cfg_node_ptr_list_push_front(scratch.arena, &colors_cfgs, child);
        }
      }
    }
    
    //- rjf: choose which theme cfg to use
    CFG_Node *theme_cfg = theme_cfgs[1];
    if(rd_setting_b32_from_name(str8_lit("use_project_theme")))
    {
      theme_cfg = theme_cfgs[0];
      if(theme_cfg == &cfg_nil_node)
      {
        theme_cfg = theme_cfgs[1];
      }
    }
    
    //- rjf: map the theme config to the associated tree (either from a preset, or from a file)
    MD_Node *theme_tree = rd_theme_tree_from_name(scratch.arena, access, theme_cfg->first->string);
    if(colors_cfgs.count == 0 && theme_tree == &md_nil_node)
    {
      theme_tree = rd_state->theme_preset_trees[RD_ThemePreset_DefaultDark];
    }
    
    //- rjf: build tasks for color applications - each task comprises of a metadesk
    // tree, describing the color patterns
    typedef struct ThemeTask ThemeTask;
    struct ThemeTask
    {
      ThemeTask *next;
      MD_Node *tree;
    };
    ThemeTask start_task = {0, theme_tree};
    ThemeTask *first_task = &start_task;
    ThemeTask *last_task = first_task;
    {
      for(CFG_NodePtrNode *n = colors_cfgs.first; n != 0; n = n->next)
      {
        ThemeTask *t = push_array(scratch.arena, ThemeTask, 1);
        SLLQueuePushFront(first_task, last_task, t);
        t->tree = md_tree_from_string(scratch.arena, cfg_string_from_tree(scratch.arena, rd_state->cfg_schema_table, str8_zero(), n->v));
      }
    }
    
    //- rjf: apply theme tasks, build each color pattern for this window's
    // structured theme
    typedef struct ThemePatternNode ThemePatternNode;
    struct ThemePatternNode
    {
      ThemePatternNode *next;
      UI_ThemePattern pattern;
    };
    ThemePatternNode *first_pattern = 0;
    ThemePatternNode *last_pattern = 0;
    U64 pattern_count = 0;
    for(ThemeTask *t = first_task; t != 0; t = t->next)
    {
      MD_Node *tree_root = t->tree;
      for(MD_Node *n = tree_root; !md_node_is_nil(n); n = md_node_rec_depth_first_pre(n, tree_root).next)
      {
        if(str8_match(n->string, str8_lit("theme_color"), 0))
        {
          MD_Node *tags_child = md_child_from_string(n, str8_lit("tags"), 0);
          MD_Node *value_child = md_child_from_string(n, str8_lit("value"), 0);
          U8 split_char = ' ';
          String8List tags = str8_split(scratch.arena, tags_child->first->string, &split_char, 1, 0);
          U32 color_u32 = e_value_from_stringf("raw(%S)", value_child->first->string).u32;
          Vec4F32 color_linear = linear_from_srgba(rgba_from_u32(color_u32));
          ThemePatternNode *node = push_array(scratch.arena, ThemePatternNode, 1);
          node->pattern.tags = str8_array_from_list(rd_frame_arena(), &tags);
          node->pattern.linear = color_linear;
          SLLQueuePush(first_pattern, last_pattern, node);
          pattern_count += 1;
        }
      }
    }
    
    //- rjf: convert to final pattern array
    ws->theme = push_array(rd_frame_arena(), UI_Theme, 1);
    ws->theme->patterns_count = pattern_count;
    ws->theme->patterns = push_array(rd_frame_arena(), UI_ThemePattern, ws->theme->patterns_count);
    {
      U64 idx = 0;
      for(ThemePatternNode *n = first_pattern; n != 0; n = n->next, idx += 1)
      {
        ws->theme->patterns[idx] = n->pattern;
      }
    }
    
    access_close(access);
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part compute window's font raster flags
  //
  {
    ws->font_slot_raster_flags[RD_FontSlot_Icons] = FNT_RasterFlag_Smooth;
    ws->font_slot_raster_flags[RD_FontSlot_Main] = (rd_setting_b32_from_name(str8_lit("smooth_ui_text"))*FNT_RasterFlag_Smooth)|(rd_setting_b32_from_name(str8_lit("hint_ui_text"))*FNT_RasterFlag_Hinted);
    ws->font_slot_raster_flags[RD_FontSlot_Code] = (rd_setting_b32_from_name(str8_lit("smooth_code_text"))*FNT_RasterFlag_Smooth)|(rd_setting_b32_from_name(str8_lit("hint_code_text"))*FNT_RasterFlag_Hinted);
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part commit window's position/status to underlying cfg tree
  //
  {
    Temp scratch = scratch_begin(0, 0);
    B32 is_fullscreen = wm_window_is_fullscreen(ws->os);
    B32 is_maximized = wm_window_is_maximized(ws->os);
    B32 is_minimized = wm_window_is_minimized(ws->os);
    if(is_fullscreen)
    {
      cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("fullscreen"));
    }
    else
    {
      cfg_node_release(rd_state->cfg, cfg_node_child_from_string(window, str8_lit("fullscreen")));
    }
    if(is_maximized)
    {
      cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("maximized"));
    }
    else
    {
      cfg_node_release(rd_state->cfg, cfg_node_child_from_string(window, str8_lit("maximized")));
    }
    
    //- rjf: DPI changes -> xform font size / window size
    F32 dpi = wm_dpi_from_window(ws->os);
    if(dpi != ws->last_dpi)
    {
      fnt_reset();
      F32 current_font_size = rd_font_size();
      F32 new_font_size = current_font_size * (dpi / ws->last_dpi);
      new_font_size = Clamp(6.f, new_font_size, 72.f);
      CFG_Node *font_size_cfg = cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("font_size"));
      cfg_node_new_replacef(rd_state->cfg, font_size_cfg, "%I64u", (U64)new_font_size);
      ws->last_dpi = dpi;
    }
    
    //- rjf: commit position
    Rng2F32 window_rect = wm_rect_from_window(ws->os);
    if(!is_fullscreen && !is_maximized && !is_minimized)
    {
      Vec2F32 pos = window_rect.p0;
      CFG_Node *pos_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("pos"));
      if((S32)pos.x != (S32)f64_from_str8(pos_root->first->string) ||
         (S32)pos.y != (S32)f64_from_str8(pos_root->last->string))
      {
        CFG_Node *x = pos_root->first;
        if(x == &cfg_nil_node)
        {
          x= cfg_node_alloc(rd_state->cfg);
          cfg_node_insert_child(rd_state->cfg, pos_root, &cfg_nil_node, x);
        }
        CFG_Node *y = x->next;
        if(y == &cfg_nil_node)
        {
          y = cfg_node_alloc(rd_state->cfg);
          cfg_node_insert_child(rd_state->cfg, pos_root, x, y);
        }
        cfg_node_equip_stringf(rd_state->cfg, x, "%i", (S32)pos.x);
        cfg_node_equip_stringf(rd_state->cfg, y, "%i", (S32)pos.y);
      }
    }
    
    //- rjf: commit size
    if(!is_fullscreen && !is_maximized && !is_minimized)
    {
      Vec2F32 size = dim_2f32(window_rect);
      CFG_Node *size_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("size"));
      if((S32)size.x != (S32)f64_from_str8(size_root->first->string) ||
         (S32)size.y != (S32)f64_from_str8(size_root->last->string))
      {
        CFG_Node *width = size_root->first;
        if(width == &cfg_nil_node)
        {
          width = cfg_node_alloc(rd_state->cfg);
          cfg_node_insert_child(rd_state->cfg, size_root, &cfg_nil_node, width);
        }
        CFG_Node *height = width->next;
        if(height == &cfg_nil_node)
        {
          height = cfg_node_alloc(rd_state->cfg);
          cfg_node_insert_child(rd_state->cfg, size_root, width, height);
        }
        cfg_node_equip_stringf(rd_state->cfg, width, "%i", (S32)size.x);
        cfg_node_equip_stringf(rd_state->cfg, height, "%i", (S32)size.y);
      }
    }
    
    //- rjf: commit monitor
    if(!is_minimized)
    {
      WM_Monitor monitor = wm_monitor_from_window(ws->os);
      String8 monitor_name = wm_name_from_monitor(scratch.arena, monitor);
      CFG_Node *monitor_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("monitor"));
      if(!str8_match(monitor_root->first->string, monitor_name, 0))
      {
        cfg_node_new_replace(rd_state->cfg, monitor_root, monitor_name);
      }
    }
    scratch_end(scratch);
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part build UI
  //
  UI_Box *lister_box = &ui_nil_box;
  UI_Box *top_bar_box = &ui_nil_box;
  UI_Box *bottom_bar_box = &ui_nil_box;
  ProfScope("build UI")
  {
    ////////////////////////////
    //- rjf: @window_ui_part set up
    //
    {
      // rjf: get top-level font size info
      F32 top_level_font_size = 0;
      RD_RegsScope(.view = 0, .tab = 0) top_level_font_size = rd_font_size();
      
      // rjf: build icon info
      UI_IconInfo icon_info = {0};
      {
        icon_info.icon_font = rd_font_from_slot(RD_FontSlot_Icons);
        icon_info.icon_kind_text_map[UI_IconKind_RightArrow]     = rd_icon_kind_text_table[RD_IconKind_RightScroll];
        icon_info.icon_kind_text_map[UI_IconKind_DownArrow]      = rd_icon_kind_text_table[RD_IconKind_DownScroll];
        icon_info.icon_kind_text_map[UI_IconKind_LeftArrow]      = rd_icon_kind_text_table[RD_IconKind_LeftScroll];
        icon_info.icon_kind_text_map[UI_IconKind_UpArrow]        = rd_icon_kind_text_table[RD_IconKind_UpScroll];
        icon_info.icon_kind_text_map[UI_IconKind_RightCaret]     = rd_icon_kind_text_table[RD_IconKind_RightCaret];
        icon_info.icon_kind_text_map[UI_IconKind_DownCaret]      = rd_icon_kind_text_table[RD_IconKind_DownCaret];
        icon_info.icon_kind_text_map[UI_IconKind_LeftCaret]      = rd_icon_kind_text_table[RD_IconKind_LeftCaret];
        icon_info.icon_kind_text_map[UI_IconKind_UpCaret]        = rd_icon_kind_text_table[RD_IconKind_UpCaret];
        icon_info.icon_kind_text_map[UI_IconKind_CheckHollow]    = rd_icon_kind_text_table[RD_IconKind_CheckHollow];
        icon_info.icon_kind_text_map[UI_IconKind_CheckFilled]    = rd_icon_kind_text_table[RD_IconKind_CheckFilled];
      }
      
      // rjf: build animation info
      UI_AnimationInfo animation_info = {0};
      {
        animation_info.hot_animation_rate      = rd_state->catchall_animation_rate;
        animation_info.active_animation_rate   = rd_state->catchall_animation_rate;
        animation_info.focus_animation_rate    = 1.f;
        animation_info.tooltip_animation_rate  = rd_state->tooltip_animation_rate;
        animation_info.menu_animation_rate     = rd_state->menu_animation_rate;
        animation_info.scroll_animation_rate   = rd_state->scrolling_animation_rate;
      }
      
      // rjf: begin & push initial stack values
      ui_begin_build(ws->os, &ws->ui_events, &icon_info, ws->theme, &animation_info, rd_state->frame_dt, rd_state->frame_dt);
      ui_push_font(rd_font_from_slot(RD_FontSlot_Main));
      ui_push_font_size(top_level_font_size);
      ui_push_text_padding(floor_f32(ui_top_font_size()*0.3f));
      ui_push_pref_width(ui_px(floor_f32(ui_top_font_size()*20.f), 1.f));
      ui_push_pref_height(ui_px(floor_f32(ui_top_font_size()*3.f), 1.f));
      ui_push_blur_size(10.f);
      FNT_RasterFlags text_raster_flags = 0;
      if(rd_setting_b32_from_name(s("smooth_ui_text"))) {text_raster_flags |= FNT_RasterFlag_Smooth;}
      if(rd_setting_b32_from_name(s("hint_ui_text"))) {text_raster_flags |= FNT_RasterFlag_Hinted;}
      ui_push_text_raster_flags(text_raster_flags);
    }

    {
      B32 requested = rd_setting_b32_from_name(str8_lit("mica_backdrop"));
      B32 alt = requested && rd_setting_b32_from_name(str8_lit("mica_alt"));
      Vec4F32 background = ui_color_from_name(str8_lit("background"));
      B32 dark = (0.2126f*background.x + 0.7152f*background.y + 0.0722f*background.z < 0.5f);
      if(requested != ws->mica_requested || (requested && (dark != ws->mica_dark || alt != ws->mica_alt)))
      {
        ws->mica_enabled = wm_window_set_mica_backdrop(ws->os, requested, dark, alt);
        ws->mica_requested = requested;
        ws->mica_dark = dark;
        ws->mica_alt = alt;
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part calculate code color slot RGBAs
    //
    for EachEnumVal(RD_CodeColorSlot, s)
    {
      ws->theme_code_colors[s] = ui_color_from_name(rd_code_color_slot_name_table[s]);
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part calculate top-level rectangles/sizes
    //
    F32 window_edge_px = ui_top_font_size()*0.2f;
    Rng2F32 window_rect = wm_client_rect_from_window(ws->os);
    Vec2F32 window_rect_dim = dim_2f32(window_rect);
    F32 top_bar_dim_px = floor_f32(ui_top_font_size()*3.f);
    Rng2F32 top_bar_rect = r2f32p(window_rect.x0, window_rect.y0, window_rect.x0+window_rect_dim.x, window_rect.y0+top_bar_dim_px);
    Rng2F32 bottom_bar_rect = r2f32p(window_rect.x0, window_rect_dim.y - top_bar_dim_px, window_rect.x0+window_rect_dim.x, window_rect.y0+window_rect_dim.y);
    Rng2F32 content_rect = r2f32p(window_rect.x0, top_bar_rect.y1 + window_edge_px*1.5f, window_rect.x0+window_rect_dim.x, bottom_bar_rect.y0);
    content_rect = pad_2f32(content_rect, -window_edge_px);
    
    ////////////////////////////
    //- rjf: @window_ui_part truncated string hover
    //
    if(ui_string_hover_active()) UI_Tooltip
    {
      Temp scratch = scratch_begin(0, 0);
      DR_FStrList fstrs = ui_string_hover_fstrs(scratch.arena);
      UI_Box *box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
      ui_box_equip_display_fstrs(box, &fstrs);
      scratch_end(scratch);
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part rich hover / drag/drop tooltips
    //
    if((rd_state->hover_regs_slot != RD_RegSlot_Null && !rd_state->hover_regs->no_rich_tooltip) || (rd_state->drag_drop_regs_slot != RD_RegSlot_Null && rd_drag_is_active()))
    {
      Temp scratch = scratch_begin(0, 0);
      RD_RegSlot slot = ((rd_state->drag_drop_regs_slot != RD_RegSlot_Null && rd_drag_is_active()) ? rd_state->drag_drop_regs_slot : rd_state->hover_regs_slot);
      RD_Regs *regs = (((rd_state->drag_drop_regs_slot != RD_RegSlot_Null && rd_drag_is_active()) ? rd_state->drag_drop_regs : rd_state->hover_regs));
      D_Entity *ctrl_entity = &d_entity_nil;
      ui_state->tooltip_anchor_key = regs->ui_key;
      ui_state->tooltip_can_overflow_window = rd_drag_is_active();
      switch(slot)
      {
        default:{}break;
        
        ////////////////////////
        //- rjf: command tooltips
        //
        case RD_RegSlot_CmdName:
        UI_Tooltip
        {
          String8 cmd_name = regs->cmd_name;
          DR_FStrList fstrs = rd_title_fstrs_from_code_name(scratch.arena, cmd_name);
          UI_PrefWidth(ui_children_sum(1)) UI_Row UI_PrefWidth(ui_text_dim(5, 1))
          {
            UI_Box *box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
            ui_box_equip_display_fstrs(box, &fstrs);
            rd_cmd_binding_buttons(cmd_name, str8_zero(), 4, RD_CmdBindingButtonFlag_NoEdit);
          }
        }break;
        
        ////////////////////////
        //- rjf: file path tooltips
        //
        case RD_RegSlot_FilePath:
        UI_Tooltip
        {
          FileProperties props = properties_from_file_path(regs->file_path);
          ui_set_next_pref_width(ui_children_sum(1));
          UI_Row
          {
            RD_Font(RD_FontSlot_Icons) ui_label(rd_icon_kind_text_table[props.flags & FilePropertyFlag_IsFolder ? RD_IconKind_FolderClosedFilled : RD_IconKind_FileOutline]);
            ui_label(regs->file_path);
          }
        }break;
        
        ////////////////////////
        //- rjf: cfg tooltips
        //
        case RD_RegSlot_Cfg:
        UI_Tooltip
        {
          // rjf: unpack
          CFG_Node *cfg = cfg_node_from_id(regs->cfg);
          DR_FStrList fstrs = rd_title_fstrs_from_cfg(scratch.arena, cfg, 0);
          
          // rjf: title
          UI_PrefWidth(ui_children_sum(1)) UI_Row UI_PrefWidth(ui_text_dim(5, 1))
          {
            UI_Box *box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
            ui_box_equip_display_fstrs(box, &fstrs);
          }
        }break;
        
        ////////////////////////
        //- rjf: control entity tooltips
        //
        case RD_RegSlot_Server:    {ctrl_entity = d_entity_from_handle(regs->server);      }goto ctrl_entity_tooltip;
        case RD_RegSlot_Process:   {ctrl_entity = d_entity_from_handle(regs->process);     }goto ctrl_entity_tooltip;
        case RD_RegSlot_Module:    {ctrl_entity = d_entity_from_handle(regs->module);      }goto ctrl_entity_tooltip;
        case RD_RegSlot_Thread:    {ctrl_entity = d_entity_from_handle(regs->thread);      }goto ctrl_entity_tooltip;
        case RD_RegSlot_CtrlEntity:{ctrl_entity = d_entity_from_handle(regs->ctrl_entity); }goto ctrl_entity_tooltip;
        ctrl_entity_tooltip:;
        UI_Tooltip
        {
          // rjf: unpack
          Arch arch = ctrl_entity->arch;
          String8 arch_str = string_from_arch(arch);
          DR_FStrList fstrs = rd_title_fstrs_from_ctrl_entity(scratch.arena, ctrl_entity, 0);
          
          // rjf: title
          UI_PrefWidth(ui_children_sum(1)) UI_Row UI_PrefWidth(ui_text_dim(5, 1))
          {
            UI_Box *box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
            ui_box_equip_display_fstrs(box, &fstrs);
            ui_spacer(ui_em(0.5f, 1.f));
            UI_FontSize(ui_top_font_size() - 1.f)
              UI_CornerRadius(ui_top_font_size()*0.5f)
            {
              UI_TagF("weak") UI_FlagsAdd(UI_BoxFlag_DrawBorder) ui_label(arch_str);
              ui_spacer(ui_em(0.5f, 1.f));
              if(ctrl_entity->kind == D_EntityKind_Thread ||
                 ctrl_entity->kind == D_EntityKind_Process)
              {
                UI_TagF("weak") UI_FlagsAdd(UI_BoxFlag_DrawBorder) ui_labelf("ID: %i", (U32)ctrl_entity->os_id);
              }
            }
          }
          
          // rjf: debug info status
          if(ctrl_entity->kind == D_EntityKind_Module) UI_TagF("weak")
          {
            Access *access = access_open();
            D_Entity *dbg_info_entity = d_entity_child_from_kind(ctrl_entity, D_EntityKind_DebugInfoPath);
            DI_Key dbgi_key = d_dbgi_key_from_module(ctrl_entity);
            RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
            if(rdi->raw_data_size != 0)
            {
              ui_labelf("Debug info successfully loaded from %S", dbg_info_entity->string);
            }
            else if(dbg_info_entity->string.size != 0)
            {
              ui_labelf("Debug info not found at %S", dbg_info_entity->string);
            }
            else if(dbg_info_entity->string.size == 0)
            {
              ui_labelf("Debug info location not found in module file");
            }
            access_close(access);
          }
          
          // rjf: unwind
          if(ctrl_entity->kind == D_EntityKind_Thread) RD_Font(RD_FontSlot_Code)
          {
            Access *access = access_open();
            Vec4F32 code_color = ui_color_from_name(str8_lit("code_default"));
            Vec4F32 symbol_color = ui_color_from_name(str8_lit("code_symbol"));
            D_Entity *process = d_entity_ancestor_from_kind(ctrl_entity, D_EntityKind_Process);
            B32 call_stack_high_priority = d_handle_match(ctrl_entity->handle, rd_base_regs()->thread);
            D_CallStack call_stack = d_call_stack_from_thread(access, ctrl_entity->handle, call_stack_high_priority, call_stack_high_priority ? rd_state->frame_eval_memread_endt_us : 0);
            if(call_stack.frames_count != 0)
            {
              ui_spacer(ui_em(1.5f, 1.f));
            }
            EV_StringParams string_params = {EV_StringFlag_ReadOnlyDisplayRules|rd_state->eval_viz_base_string_flags, .radix = 16};
            String8 thread_handle_string = d_string_from_handle(scratch.arena, ctrl_entity->handle);
            for(U64 idx = 0; idx < 16; idx += 1)
            {
              E_Eval rip_eval = e_eval_from_stringf("query:control.%S.call_stack[%I64u].address", thread_handle_string, idx);
              if(rip_eval.irtree.mode != E_Mode_Value)
              {
                break;
              }
              String8 rip_value_string = rd_value_string_from_eval(scratch.arena, str8_zero(), &string_params, ui_top_font(), ui_top_font_size(), ui_top_font_size()*40.f, rip_eval);
              rd_code_label(1, 0, code_color, rip_value_string);
            }
            access_close(access);
          }
          
        }break;
        
        ////////////////////////
        //- rjf: expression tooltips
        //
        case RD_RegSlot_Expr:
        UI_Tooltip RD_Font(RD_FontSlot_Code)
        {
          ui_set_next_pref_width(ui_children_sum(1));
          UI_Row
          {
            rd_code_label(1.f, 0, ui_color_from_name(str8_lit("text")), rd_state->drag_drop_regs->expr);
            E_Eval eval = e_eval_from_string(rd_state->drag_drop_regs->expr);
            if(eval.irtree.mode != E_Mode_Null)
            {
              EV_StringParams string_params = {.flags = EV_StringFlag_ReadOnlyDisplayRules|rd_state->eval_viz_base_string_flags, .radix = 10};
              String8 value_string = rd_value_string_from_eval(scratch.arena, str8_zero(), &string_params, ui_top_font(), ui_top_font_size(), ui_top_font_size()*20.f, eval);
              if(value_string.size != 0)
              {
                ui_spacer(ui_em(2.f, 1.f));
                rd_code_label(1.f, 0, ui_color_from_name(str8_lit("text")), value_string);
              }
            }
          }
        }break;
      }
      scratch_end(scratch);
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part drag/drop visualization tooltips
    //
    if(rd_drag_is_active() && window_is_focused)
      RD_RegsScope(.window = rd_state->drag_drop_regs->window,
                   .panel = rd_state->drag_drop_regs->panel,
                   .tab = 0,
                   .view = rd_state->drag_drop_regs->view)
    {
      Temp scratch = scratch_begin(0, 0);
      CFG_Node *view = cfg_node_from_id(rd_state->drag_drop_regs->view);
      {
        //- rjf: tab dragging
        if(rd_state->drag_drop_regs_slot == RD_RegSlot_View && view != &cfg_nil_node)
        {
          CFG_Node *immediate_parent = &cfg_nil_node;
          for(CFG_Node *p = view->parent; p != &cfg_nil_node; p = p->parent)
          {
            if(str8_match(p->parent->string, str8_lit("immediate"), 0))
            {
              immediate_parent = p->parent;
              break;
            }
          }
          if(immediate_parent != &cfg_nil_node)
          {
            cfg_node_child_from_string_or_alloc(rd_state->cfg, immediate_parent, str8_lit("hot"));
          }
          UI_Size main_width = ui_top_pref_width();
          UI_Size main_height = ui_top_pref_height();
          UI_TextAlign main_text_align = ui_top_text_alignment();
          UI_Tooltip
            UI_PrefWidth(main_width)
            UI_PrefHeight(main_height)
            UI_TextAlignment(main_text_align)
          {
            ui_state->tooltip_can_overflow_window = 1;
            ui_set_next_pref_width(ui_em(60.f, 1.f));
            ui_set_next_pref_height(ui_em(40.f, 1.f));
            ui_set_next_child_layout_axis(Axis2_Y);
            UI_Box *container = ui_build_box_from_key(0, ui_key_zero());
            UI_Parent(container)
            {
              UI_Row UI_PrefWidth(ui_text_dim(10, 1))
              {
                DR_FStrList fstrs = rd_title_fstrs_from_cfg(scratch.arena, view, 0);
                UI_Box *name_box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
                ui_box_equip_display_fstrs(name_box, &fstrs);
              }
              ui_set_next_pref_width(ui_pct(1, 0));
              ui_set_next_pref_height(ui_pct(1, 0));
              ui_set_next_child_layout_axis(Axis2_Y);
              UI_Box *view_preview_container = ui_build_box_from_stringf(UI_BoxFlag_DrawBorder|UI_BoxFlag_DrawBackground|UI_BoxFlag_Clip, "###view_preview_container");
              UI_Parent(view_preview_container) UI_Focus(UI_FocusKind_Off) UI_WidthFill
              {
                rd_view_ui(view_preview_container->rect);
              }
            }
          }
        }
      }
      scratch_end(scratch);
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part developer menu
    //
    if(ws->dev_menu_is_open) RD_Font(RD_FontSlot_Code)
    {
      ui_set_next_flags(UI_BoxFlag_ViewScrollY|UI_BoxFlag_AllowOverflowY|UI_BoxFlag_ViewClamp);
      UI_PaneF(r2f32p(30, 30, 30+ui_top_font_size()*100, ui_top_font_size()*60), "###dev_ctx_menu")
      {
        //- rjf: capture
        if(!ProfIsCapturing() && ui_clicked(ui_buttonf("Begin Profiler Capture###prof_cap")))
        {
          ProfBeginCapture("raddbg");
        }
        else if(ProfIsCapturing() && ui_clicked(ui_buttonf("End Profiler Capture###prof_cap")))
        {
          ProfEndCapture();
        }
        
        //- rjf: toggles
        for(U64 idx = 0; idx < ArrayCount(DEV_toggle_table); idx += 1)
        {
          if(ui_clicked(rd_icon_button(*DEV_toggle_table[idx].value_ptr ? RD_IconKind_CheckFilled : RD_IconKind_CheckHollow, 0, DEV_toggle_table[idx].name)))
          {
            *DEV_toggle_table[idx].value_ptr ^= 1;
          }
        }
        
        ui_divider(ui_em(1.f, 1.f));
        
        //- rjf: draw registers
        ui_labelf("hover_reg_slot: %i", rd_state->hover_regs_slot);
        struct
        {
          String8 name;
          RD_Regs *regs;
        }
        regs_info[] =
        {
          {str8_lit("regs"),       rd_regs()},
          {str8_lit("hover_regs"), rd_state->hover_regs},
        };
        for EachElement(idx, regs_info)
        {
          ui_divider(ui_em(1.f, 1.f));
          ui_label(regs_info[idx].name);
          RD_Regs *regs = regs_info[idx].regs;
#define ID(name) ui_labelf("%s: $0x%I64x", #name, (regs->name))
          ID(window);
          ID(panel);
          ID(view);
#undef ID
#define Handle(name) ui_labelf("%s: [0x%x, 0x%x, 0x%I64x]", #name, (regs->name).server_id, (regs->name).controller_kind, (regs->name).control_id)
          Handle(server);
          Handle(process);
          Handle(module);
          Handle(thread);
#undef Handle
          ui_labelf("file_path: \"%S\"", regs->file_path);
          ui_labelf("expr: \"%S\"", regs->expr);
          ui_labelf("cursor: %I64u", regs->cursor);
          ui_labelf("mark: %I64u", regs->mark);
          ui_labelf("line_num: %I64u", regs->line_num);
          ui_labelf("column_num: %I64u", regs->column_num);
          ui_labelf("unwind_count: %I64u", regs->unwind_count);
          ui_labelf("inline_depth: %I64u", regs->inline_depth);
          ui_labelf("text_key: [0x%I64x / 0x%I64x:0x%I64x]", regs->text_key.root.u64[0], regs->text_key.id.u128[0].u64[0], regs->text_key.id.u128[0].u64[1]);
          ui_labelf("lang_kind: '%S'", txt_extension_from_lang_kind(regs->lang_kind));
          ui_labelf("vaddr_range: [0x%I64x, 0x%I64x)", regs->vaddr_range.min, regs->vaddr_range.max);
          ui_labelf("voff_range: [0x%I64x, 0x%I64x)", regs->voff_range.min, regs->voff_range.max);
          ui_labelf("prefer_disasm: %i", regs->prefer_disasm);
        }
        
        ui_divider(ui_em(1.f, 1.f));
        
        //- rjf: draw per-window stats
        for(RD_WindowState *w = rd_state->first_window_state; w != &rd_nil_window_state; w = w->order_next)
        {
          // rjf: calc ui hash chain length
          F64 avg_ui_hash_chain_length = 0;
          {
            F64 chain_count = 0;
            F64 chain_length_sum = 0;
            for(U64 idx = 0; idx < w->ui->box_table_size; idx += 1)
            {
              F64 chain_length = 0;
              for(UI_Box *b = w->ui->box_table[idx].hash_first; !ui_box_is_nil(b); b = b->hash_next)
              {
                chain_length += 1;
              }
              if(chain_length > 0)
              {
                chain_length_sum += chain_length;
                chain_count += 1;
              }
            }
            avg_ui_hash_chain_length = chain_length_sum / chain_count;
          }
          ui_labelf("Target Hz: %.2f", 1.f/rd_state->frame_dt);
          ui_labelf("Ctrl Run Index: %I64u", d_run_gen());
          ui_labelf("Ctrl Mem Gen Index: %I64u", d_mem_gen());
          ui_labelf("Window %p", w);
          ui_set_next_pref_width(ui_children_sum(1));
          ui_set_next_pref_height(ui_children_sum(1));
          UI_Row
          {
            ui_spacer(ui_em(2.f, 1.f));
            ui_labelf("Box Count: %I64u", w->ui->last_build_box_count);
          }
          ui_set_next_pref_width(ui_children_sum(1));
          ui_set_next_pref_height(ui_children_sum(1));
          UI_Row
          {
            ui_spacer(ui_em(2.f, 1.f));
            ui_labelf("Average UI Hash Chain Length: %f", avg_ui_hash_chain_length);
          }
        }
        
        ui_divider(ui_em(1.f, 1.f));
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part drop-completion context menu
    //
    if(ws->top_drop_completion_task != 0)
    {
      RD_DropCompletionTask *task = ws->top_drop_completion_task;
      B32 done = 0;
      UI_CtxMenu(rd_state->drop_completion_key) UI_PrefWidth(ui_em(40.f, 1.f)) UI_TagF("implicit")
      {
        // rjf: file names
        UI_TagF("weak") UI_Row UI_Padding(ui_em(1.25f, 1.f))
        {
          String8List strings = {0};
          U64 idx = 0;
          for(String8Node *n = task->paths.first; n != 0 && idx < 20; n = n->next, idx += 1)
          {
            str8_list_push(scratch.arena, &strings, str8_skip_last_slash(n->string));
            if(idx+1 == 20)
            {
              str8_list_push(scratch.arena, &strings, str8_lit("..."));
            }
          }
          StringJoin join = {.sep = str8_lit(", ")};
          String8 string = str8_list_join(scratch.arena, &strings, &join);
          UI_PrefWidth(ui_pct(1, 0)) ui_label(string);
        }
        
        // rjf: option to add EXEs as targets
        if(task->exe)
        {
          if(ui_clicked(rd_icon_buttonf(RD_IconKind_Target, 0, "Add as target%s", (task->paths.node_count > 1) ? "s" : "")))
          {
            for(String8Node *n = task->paths.first; n != 0; n = n->next)
            {
              rd_cmd(RD_CmdKind_AddTarget, .file_path = n->string);
            }
            done = 1;
          }
        }
        
        // rjf: option to load files as debug info
        if(task->dbg)
        {
          if(ui_clicked(rd_icon_buttonf(RD_IconKind_Module, 0, "Load as debug info")))
          {
            for(String8Node *n = task->paths.first; n != 0; n = n->next)
            {
              rd_cmd(RD_CmdKind_LoadDebugInfo, .file_path = n->string);
            }
            done = 1;
          }
        }
        
        // rjf: option to load dump files
        if(task->dmp)
        {
          if(ui_clicked(rd_icon_buttonf(RD_IconKind_Module, 0, "Load as debuggee dump")))
          {
            for(String8Node *n = task->paths.first; n != 0; n = n->next)
            {
              rd_cmd(RD_CmdKind_OpenCrashDump, .file_path = n->string);
            }
            done = 1;
          }
        }
        
        // rjf: option to just open & view the file contents
        if(ui_clicked(rd_icon_buttonf(RD_IconKind_FileOutline, 0, "View file%s contents", (task->paths.node_count > 1) ? "s'" : "")))
        {
          for(String8Node *n = task->paths.first; n != 0; n = n->next)
          {
            rd_cmd(RD_CmdKind_Open, .file_path = n->string);
          }
          done = 1;
        }
      }
      
      // rjf: pop task, close context menu if needed, when done
      if(done)
      {
        SLLStackPop(ws->top_drop_completion_task);
        if(ws->top_drop_completion_task == 0)
        {
          ui_ctx_menu_close();
        }
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part popup
    //
    {
      if(rd_state->popup_t > 0.005f) UI_TextAlignment(UI_TextAlign_Center) UI_Focus(rd_state->popup_active ? UI_FocusKind_Root : UI_FocusKind_Off)
      {
        Vec2F32 window_dim = dim_2f32(window_rect);
        UI_Box *bg_box = &ui_nil_box;
        Vec4F32 shadow_color = ui_color_from_name(str8_lit("drop_shadow"));
        shadow_color.w += (1.f - shadow_color.w) * 0.5f;
        UI_Rect(window_rect)
          UI_ChildLayoutAxis(Axis2_X)
          UI_Focus(UI_FocusKind_On)
          UI_Transparency(1-rd_state->popup_t)
          UI_TagF("floating")
          UI_BackgroundColor(shadow_color)
        {
          bg_box = ui_build_box_from_stringf(UI_BoxFlag_FixedSize|
                                             UI_BoxFlag_Floating|
                                             UI_BoxFlag_Clickable|
                                             UI_BoxFlag_Scroll|
                                             UI_BoxFlag_DefaultFocusNav|
                                             UI_BoxFlag_DisableFocusOverlay|
                                             UI_BoxFlag_DisableFocusBorder|
                                             UI_BoxFlag_DrawBackground, "###popup_%p", ws);
        }
        if(rd_state->popup_active) UI_Parent(bg_box) UI_Transparency(1-rd_state->popup_t)
        {
          ui_ctx_menu_close();
          UI_WidthFill UI_PrefHeight(ui_children_sum(1.f)) UI_Column UI_Padding(ui_pct(1, 0)) UI_TagF("floating")
          {
            ui_set_next_blur_size(10*rd_state->popup_t);
            ui_set_next_pref_width(ui_children_sum(1));
            ui_set_next_pref_height(ui_children_sum(1));
            ui_set_next_child_layout_axis(Axis2_Y);
            UI_Box *panel = ui_build_box_from_stringf(UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawBackgroundBlur|UI_BoxFlag_DrawBorder|UI_BoxFlag_DrawDropShadow, "");
            UI_Parent(panel)
            {
              ui_spacer(ui_em(1.5f, 1.f));
              UI_TextRasterFlags(rd_raster_flags_from_slot(RD_FontSlot_Main)) UI_FontSize(ui_top_font_size()*2.f) UI_PrefHeight(ui_em(3.f, 1.f)) ui_label(rd_state->popup_title);
              UI_PrefHeight(ui_em(3.f, 1.f)) UI_TagF("weak") ui_label(rd_state->popup_desc);
              ui_spacer(ui_em(1.5f, 1.f));
              UI_Row UI_Padding(ui_pct(1.f, 0.f)) UI_PrefWidth(ui_em(16.f, 1.f)) UI_PrefHeight(ui_em(3.5f, 1.f)) UI_CornerRadius(ui_top_font_size()*0.5f)
              {
                UI_TagF("pop")
                  if(ui_clicked(ui_buttonf("OK")) || (ui_key_match(bg_box->default_nav_focus_hot_key, ui_key_zero()) && ui_slot_press(UI_EventActionSlot_Accept)))
                {
                  rd_cmd(RD_CmdKind_PopupAccept);
                }
                ui_spacer(ui_em(1.f, 1.f));
                if(ui_clicked(ui_buttonf("Cancel")) || ui_slot_press(UI_EventActionSlot_Cancel))
                {
                  rd_cmd(RD_CmdKind_PopupCancel);
                }
              }
              ui_spacer(ui_em(3.f, 1.f));
            }
          }
        }
        ui_signal_from_box(bg_box);
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part build autocompletion callee info helper
    //
    F32 autocomp_callee_helper_height_px = 0;
    if(rd_setting_b32_from_name(str8_lit("view_call_argument_helper")) &&
       ws->autocomp_regs != 0 && ws->autocomp_last_frame_index+1 >= rd_state->frame_index &&
       ws->autocomp_cursor_info.callee_expr.size != 0)
    {
      E_Eval eval = e_eval_from_string(ws->autocomp_cursor_info.callee_expr);
      E_Type *type = e_type_from_key(eval.irtree.type_key);
      if(type->kind == E_TypeKind_LensSpec) UI_TagF("floating")
      {
        F32 open_t = ui_anim(ui_key_from_stringf(ui_key_zero(), "autocomp_callee_helper_t"), 1.f, .rate = rd_state->menu_animation_rate);
        
        //- rjf: determine rects/sizes
        F32 row_height_px = ui_top_font_size()*2.f;
        F32 padding_px = ui_top_font_size()*1.f;
        Vec2F32 callee_helper_pos = {0};
        {
          UI_Box *anchor_box = ui_box_from_key(ws->autocomp_regs->ui_key);
          callee_helper_pos.x = anchor_box->rect.x0;
          callee_helper_pos.y = anchor_box->rect.y1;
        }
        F32 height_px_target = row_height_px*1.f + padding_px*2.f;
        autocomp_callee_helper_height_px = height_px_target * open_t;
        
        //- rjf: build top-level callee helper box
        UI_Box *callee_helper = &ui_nil_box;
        UI_FixedPos(callee_helper_pos)
          UI_Squish(0.1f-0.1f*open_t)
          UI_Transparency(1.f-open_t)
          UI_CornerRadius(ui_top_font_size()*0.25f)
          UI_PrefWidth(ui_children_sum(1))
          UI_PrefHeight(ui_px(height_px_target, 1.f))
        {
          callee_helper = ui_build_box_from_stringf(UI_BoxFlag_DrawBorder|UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawDropShadow|
                                                    UI_BoxFlag_DrawBackgroundBlur|UI_BoxFlag_SquishAnchored|UI_BoxFlag_Clickable,
                                                    "top_level_window_callee_helper");
        }
        
        //- rjf: fill helper
        UI_Parent(callee_helper)
          UI_Padding(ui_px(padding_px, 1.f))
          UI_PrefWidth(ui_children_sum(1))
          UI_HeightFill
          UI_Column
          UI_PrefHeight(ui_px(row_height_px, 1.f))
          UI_Padding(ui_px(padding_px, 1.f))
        {
          // rjf: main name / args text
          UI_Row UI_TextPadding(0) UI_PrefWidth(ui_text_dim(0, 1)) RD_Font(RD_FontSlot_Code)
          {
            Vec4F32 code_default = ui_color_from_name(str8_lit("code_default"));
            String8 opener = push_str8f(scratch.arena, "%S(", type->name);
            rd_code_label(1, 0, code_default, opener);
            MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, type->name);
            B32 first = 1;
            UI_TagF(".") for(MD_NodePtrNode *n = schemas.first; n != 0; n = n->next)
            {
              for MD_EachNode(child, n->v->first)
              {
                if(md_node_has_tag(child, str8_lit("no_callee_helper"), 0))
                {
                  continue;
                }
                if(!first)
                {
                  rd_code_label(1, 0, code_default, str8_lit(", "));
                }
                first = 0;
                UI_Key arg_key = ui_key_from_stringf(ui_active_seed_key(), "###arg_%p", child);
                String8 arg_string = child->string;
                B32 is_optional = md_node_has_tag(child, str8_lit("optional"), 0);
                if(is_optional)
                {
                  arg_string = str8f(scratch.arena, "[%S=...]", child->string);
                }
                DR_FStrList arg_fstrs = rd_fstrs_from_code_string(scratch.arena, 1.f, 0, code_default, arg_string);
                if(child == ws->autocomp_cursor_info.arg_schema)
                {
                  ui_set_next_flags(UI_BoxFlag_DrawSideBottom);
                  ui_set_next_tag(str8_lit("good_pop"));
                }
                UI_Box *arg_box = ui_build_box_from_key(UI_BoxFlag_DrawText|UI_BoxFlag_Clickable|UI_BoxFlag_DrawHotEffects, arg_key);
                ui_box_equip_display_fstrs(arg_box, &arg_fstrs);
                UI_Signal arg_sig = ui_signal_from_box(arg_box);
                if(ui_hovering(arg_sig))
                {
                  String8 display_name = md_tag_from_string(child, str8_lit("display_name"), 0)->first->string;
                  String8 desc = md_tag_from_string(child, str8_lit("description"), 0)->first->string;
                  if(desc.size != 0)
                    UI_Tooltip RD_Font(RD_FontSlot_Main)
                  {
                    ui_state->tooltip_anchor_key = arg_box->key;
                    UI_Row
                    {
                      RD_Font(RD_FontSlot_Code) ui_label(child->string);
                      if(display_name.size != 0)
                      {
                        ui_spacer(ui_em(0.5f, 1.f));
                        UI_TagF("weak") ui_label(display_name);
                      }
                      if(is_optional)
                      {
                        ui_spacer(ui_em(0.5f, 1.f));
                        UI_TagF("weak") ui_labelf("(Optional)");
                      }
                    }
                    UI_TagF("weak") rd_label(desc);
                  }
                }
              }
            }
            rd_code_label(1, 0, code_default, str8_lit(")"));
          }
        }
        
        //- rjf: fall-through interactions with helper
        UI_Signal sig = ui_signal_from_box(callee_helper);
        (void)sig;
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part gather all tasks to build floating views
    //
    typedef struct FloatingViewTask FloatingViewTask;
    struct FloatingViewTask
    {
      FloatingViewTask *next;
      CFG_Node *view;
      RD_Regs *regs;
      Rng2F32 rect;
      B32 is_focused;
      B32 is_anchored;
      B32 force_inside_window_x;
      B32 force_inside_window_y;
      B32 only_secondary_navigation;
      B32 reset_open;
      B32 disable_open_animation;
      UI_Signal signal; // NOTE(rjf): output, from build
      B32 pressed;
      B32 pressed_outside;
    };
    FloatingViewTask *autocomp_floating_view_task = 0;
    FloatingViewTask *hover_eval_floating_view_task = 0;
    FloatingViewTask *query_floating_view_task = 0;
    FloatingViewTask *first_floating_view_task = 0;
    FloatingViewTask *last_floating_view_task = 0;
    RD_Font(RD_FontSlot_Code)
    {
      //- rjf: add autocompletion view task
      if(ws->autocomp_regs != 0 && ws->autocomp_last_frame_index+1 >= rd_state->frame_index)
      {
        // rjf: build view
        CFG_Node *root = rd_immediate_cfg_from_keyf("autocomp_view_%I64x", window->id);
        CFG_Node *view = cfg_node_child_from_string_or_alloc(rd_state->cfg, root, str8_lit("watch"));
        cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("autocomplete"));
        CFG_Node *query = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("query"));
        CFG_Node *input = cfg_node_child_from_string_or_alloc(rd_state->cfg, query, str8_lit("input"));
        cfg_node_new_replace(rd_state->cfg, input, ws->autocomp_cursor_info.filter);
        CFG_Node *expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("expression"));
        cfg_node_new_replace(rd_state->cfg, expr, ws->autocomp_cursor_info.list_expr);
        
        // rjf: determine container size
        EV_BlockTree predicted_block_tree = {0};
        RD_RegsScope(.view = view->id, .tab = 0)
        {
          String8 expr = rd_expr_from_cfg(view);
          E_Eval list_eval = e_eval_from_string(expr);
          ev_key_set_expansion(rd_view_eval_view(), ev_key_root(), ev_key_make(ev_hash_from_key(ev_key_root()), 1), 1);
          predicted_block_tree = ev_block_tree_from_eval(scratch.arena, rd_view_eval_view(), rd_view_query_input(), list_eval);
        }
        F32 row_height_px = ui_top_px_height();
        U64 max_row_count = (U64)floor_f32(ui_top_font_size()*30.f / row_height_px);
        U64 needed_row_count = Min(max_row_count, predicted_block_tree.total_row_count - 1);
        F32 width_px = floor_f32(30.f*ui_top_font_size());
        F32 height_px = needed_row_count*row_height_px;
        
        // rjf: determine list top-level rect
        Rng2F32 rect = r2f32p(0, 0, 0, 0);
        if(!ui_key_match(ui_key_zero(), ws->autocomp_regs->ui_key))
        {
          UI_Box *anchor_box = ui_box_from_key(ws->autocomp_regs->ui_key);
          rect.x0 = anchor_box->rect.x0;
          rect.y0 = anchor_box->rect.y1 + autocomp_callee_helper_height_px;
          rect.x1 = rect.x0 + width_px;
          rect.y1 = rect.y0 + height_px;
        }
        
        // rjf: push task
        if(predicted_block_tree.total_row_count > 1)
        {
          FloatingViewTask *t = push_array(scratch.arena, FloatingViewTask, 1);
          SLLQueuePush(first_floating_view_task, last_floating_view_task, t);
          autocomp_floating_view_task = t;
          t->view          = view;
          t->rect          = rect;
          t->is_focused    = 1;
          t->is_anchored   = 1;
          t->only_secondary_navigation = 1;
        }
      }
      
      //- rjf: try to add hover eval
      {
        B32 build_hover_eval = (hover_eval_is_open && !rd_drag_is_active());
        
        // rjf: reset hover eval timer if it's "open" but we aren't going to build it
        if(!build_hover_eval && hover_eval_is_open)
        {
          ws->hover_eval_firstt_us = rd_state->time_in_us;
        }
        
        // rjf: disable hover eval if hovered view is actively scrolling
        if(hover_eval_is_open)
        {
          for(CFG_PanelNode *panel = panel_tree.root;
              panel != &cfg_nil_panel_node;
              panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
          {
            if(panel->first != &cfg_nil_panel_node) { continue; }
            CFG_Node *tab = panel->selected_tab;
            if(tab != &cfg_nil_node)
            {
              RD_ViewState *vs = rd_view_state_from_cfg(tab);
              Rng2F32 panel_rect = cfg_target_rect_from_panel_node(content_rect, panel_tree.root, panel);
              if(contains_2f32(panel_rect, ui_mouse()) &&
                 (abs_f32(vs->scroll_pos.x.off) > 0.01f ||
                  abs_f32(vs->scroll_pos.y.off) > 0.01f))
              {
                build_hover_eval = 0;
                ws->hover_eval_firstt_us = rd_state->time_in_us;
              }
            }
          }
        }
        
        // rjf: choose hover evaluation expression
        String8 hover_eval_expr = ws->hover_eval_string;
        
        // rjf: evaluate hover evaluation expression, & determine if it evaluates
        // such that we want to build a hover eval.
        E_Eval hover_eval = e_eval_from_string(hover_eval_expr);
        {
          if(hover_eval.msgs.max_kind > E_MsgKind_Null)
          {
            build_hover_eval = 0;
          }
          else if(hover_eval.space.kind == RD_EvalSpaceKind_MetaCfg &&
                  rd_cfg_from_eval_space(hover_eval.space) == &cfg_nil_node)
          {
            build_hover_eval = 0;
          }
          else if((hover_eval.space.kind == RD_EvalSpaceKind_MetaCtrlEntity ||
                   hover_eval.space.kind == D_EvalSpaceKind_Entity) &&
                  rd_ctrl_entity_from_eval_space(hover_eval.space) == &d_entity_nil)
          {
            build_hover_eval = 0;
          }
        }
        
        // rjf: request frames if we're waiting to open
        if(ws->hover_eval_string.size != 0 &&
           !hover_eval_is_open &&
           ws->hover_eval_lastt_us < ws->hover_eval_firstt_us+hover_eval_open_delay_us &&
           rd_state->time_in_us - ws->hover_eval_lastt_us < hover_eval_open_delay_us*2)
        {
          rd_request_frame();
        }
        
        // rjf: build hover eval task
        if(build_hover_eval)
        {
          // rjf: determine if we have a top-level visualizer
          EV_ExpandRule *expand_rule = ev_expand_rule_from_type_key(hover_eval.irtree.type_key);
          RD_ViewUIRule *view_ui_rule = rd_view_ui_rule_from_string(expand_rule->string);
          
          // rjf: build view
          CFG_Node *root = rd_immediate_cfg_from_keyf("hover_eval_view_%I64x", ws->cfg_id);
          CFG_Node *view = rd_view_from_eval(root, hover_eval);
          cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("explicit_root"));
          
          // rjf: determine size of hover evaluation container
          EV_BlockTree predicted_block_tree = {0};
          RD_RegsScope(.view = view->id, .tab = 0)
          {
            ev_key_set_expansion(rd_view_eval_view(), ev_key_root(), ev_key_make(ev_hash_from_key(ev_key_root()), 1), 1);
            predicted_block_tree = ev_block_tree_from_eval(scratch.arena, rd_view_eval_view(), str8_zero(), hover_eval);
          }
          F32 row_height_px = floor_f32(ui_top_font_size()*rd_setting_f32_from_name(str8_lit("row_height")));
          U64 max_row_count = 12;
          U64 needed_row_count = Min(max_row_count, predicted_block_tree.total_row_count);
          F32 width_px = floor_f32(70.f*ui_top_font_size());
          F32 height_px = needed_row_count*row_height_px;
          
          // rjf: if arbitrary visualizer, pick catchall size
          if(view_ui_rule != &rd_nil_view_ui_rule)
          {
            height_px = floor_f32(40.f*ui_top_font_size());
          }
          
          // rjf: determine hover eval top-level rect
          Rng2F32 rect = r2f32p(ws->hover_eval_spawn_pos.x,
                                ws->hover_eval_spawn_pos.y,
                                ws->hover_eval_spawn_pos.x + width_px,
                                ws->hover_eval_spawn_pos.y + height_px);
          
          // rjf: push hover eval task
          {
            FloatingViewTask *t = push_array(scratch.arena, FloatingViewTask, 1);
            SLLQueuePush(first_floating_view_task, last_floating_view_task, t);
            hover_eval_floating_view_task = t;
            t->view          = view;
            t->rect          = rect;
            t->is_focused    = ws->hover_eval_focused;
            t->is_anchored   = 1;
            t->force_inside_window_x = 1;
          }
        }
        
        // rjf: reset focus state if hover eval is not being built
        if(!build_hover_eval || ws->hover_eval_string.size == 0 || !hover_eval_is_open)
        {
          ws->hover_eval_focused = 0;
        }
      }
      
      //- rjf: force-close queries if:
      //
      // - query is anchored, but box is gone
      // - query has expression, but that expression does not evaluate
      //
      RD_QueryView *top_query = ws->query_top;
      {
        U64 remove_q_count = 0;
        U64 q_count = 0;
        for(RD_QueryView *q = top_query; q != 0; q = q->next, q_count += 1)
        {
          // rjf: close if expression is busted
          if(q->regs->cmd_name.size == 0)
          {
            String8 expr = q->regs->expr;
            E_Eval eval = e_eval_from_string(expr);
            if(eval.msgs.max_kind > E_MsgKind_Null)
            {
              top_query = q->next;
              remove_q_count = q_count+1;
            }
            else if(eval.space.kind == RD_EvalSpaceKind_MetaCfg &&
                    rd_cfg_from_eval_space(eval.space) == &cfg_nil_node)
            {
              top_query = q->next;
              remove_q_count = q_count+1;
            }
            else if((eval.space.kind == RD_EvalSpaceKind_MetaCtrlEntity ||
                     eval.space.kind == D_EvalSpaceKind_Entity) &&
                    rd_ctrl_entity_from_eval_space(eval.space) == &d_entity_nil)
            {
              top_query = q->next;
              remove_q_count = q_count+1;
            }
          }
          
          // rjf: close if anchor box is gone
          {
            UI_Box *box = ui_box_from_key(q->regs->ui_key);
            if(!ui_key_match(ui_key_zero(), q->regs->ui_key) && ui_box_is_nil(box))
            {
              top_query = q->next;
              remove_q_count = q_count;
            }
          }
        }
        for EachIndex(idx, remove_q_count)
        {
          rd_cmd(RD_CmdKind_CancelQuery);
        }
      }
      query_is_open = (top_query != 0);
      
      //- rjf: touch immediate cfgs / view states for all active queries
      for(RD_QueryView *qv = top_query; qv != 0; qv = qv->next)
      {
        CFG_Node *root = rd_immediate_cfg_from_keyf("window_query_%p_%I64u", window, qv->q_arena_pos);
        CFG_Node *view = cfg_node_child_from_string(root, s("watch"));
        RD_ViewState *vs = rd_view_state_from_cfg(view);
      }
      
      //- rjf: try to add opened query
      if(query_is_open)
      {
        // rjf: unpack view for query
        RD_Regs *query_regs = top_query->regs;
        CFG_Node *root = rd_immediate_cfg_from_keyf("window_query_%p_%I64u", window, top_query->q_arena_pos);
        CFG_Node *view = cfg_node_child_from_string_or_alloc(rd_state->cfg, root, s("watch"));
        CFG_Node *query = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, s("query"));
        B32 is_lister = (cfg_node_child_from_string(view, s("lister")) != &cfg_nil_node);
        B32 is_small = (cfg_node_child_from_string(view, s("small")) != &cfg_nil_node);
        B32 root_is_explicit = (cfg_node_child_from_string(view, s("explicit_root")) != &cfg_nil_node);
        RD_ViewState *vs = rd_view_state_from_cfg(view);
        
        // rjf: if this is not the bottom of the query stack, never animate
        B32 disable_open_animation = 0;
        if(top_query->next != 0)
        {
          disable_open_animation = 1;
        }
        
        // rjf: did this view ID change? -> reset open animation (for bottom-of-stack queries)
        B32 reset_open = 0;
        if(top_query->next == 0 && view->id != ws->query_last_bottom_view_id)
        {
          ws->query_last_bottom_view_id = view->id;
          reset_open = 1;
        }
        else if(top_query->next == 0 && view->id == ws->query_last_bottom_view_id)
        {
          disable_open_animation = 1;
        }
        
        // rjf: unpack query info
        String8 cmd_name = query_regs->cmd_name;
        RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
        String8 query_expr = query_regs->expr;
        if(query_expr.size == 0 && cmd_name.size != 0)
        {
          query_expr = cmd_kind_info->query.expr;
        }
        B32 query_is_anchored = (!ui_box_is_nil(ui_box_from_key(query_regs->ui_key)));
        B32 size_query_by_expr_eval = (query_is_anchored || query_expr.size == 0);
        
        // rjf: compute query expression
        if(query_expr.size == 0)
        {
          query_expr = str8(vs->query_buffer, vs->query_string_size);
        }
        else
        {
          U64 input_insertion_pos = str8_find_needle(query_expr, 0, str8_lit("$input"), 0);
          if(input_insertion_pos < query_expr.size)
          {
            String8 pre_insertion  = str8_prefix(query_expr, input_insertion_pos);
            String8 post_insertion = str8_skip(query_expr, input_insertion_pos + 6);
            String8 input_text = str8(vs->query_buffer, vs->query_string_size);
            String8 input_text__escaped = escaped_from_raw_str8(scratch.arena, input_text);
            // TODO(rjf): @hack need to escape because this is putting the user's input
            // into a containing "folder:"..."" in all cases. but this is kinda shady
            // and should be replaced long-term with something more solid...
            query_expr = push_str8f(scratch.arena, "%S%S%S", pre_insertion, input_text__escaped, post_insertion);
          }
        }
        
        // rjf: store expression
        CFG_Node *expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("expression"));
        cfg_node_new_replace(rd_state->cfg, expr, query_expr);
        
        // rjf: evaluate query expression
        E_Eval query_eval = e_eval_from_string(query_expr);
        
        // rjf: determine & store row-height setting
        if(query_regs->do_big_rows)
        {
          F32 row_height = 5.f;
          F32 row_height_px = row_height * ui_top_font_size();
          CFG_Node *row_height_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("row_height"));
          cfg_node_new_replacef(rd_state->cfg, row_height_root, "%f", row_height);
        }
        
        // rjf: compute query view's top-level rectangle
        Rng2F32 rect = {0};
        RD_RegsScope(.view = view->id, .tab = 0)
        {
          F32 row_height_px = ui_top_font_size() * rd_setting_f32_from_name(str8_lit("row_height"));
          Vec2F32 content_rect_center = center_2f32(content_rect);
          Vec2F32 content_rect_dim = dim_2f32(content_rect);
          ev_key_set_expansion(rd_view_eval_view(), ev_key_root(), ev_key_make(ev_hash_from_key(ev_key_root()), 1), 1);
          EV_BlockTree predicted_block_tree = ev_block_tree_from_eval(scratch.arena, rd_view_eval_view(), rd_view_query_input(), query_eval);
          F32 query_width_px = floor_f32(content_rect_dim.x * 0.35f);
          F32 max_query_height_px = content_rect_dim.y*0.8f;
          if(is_small)
          {
            query_width_px = floor_f32(content_rect_dim.x * 0.15f);
            max_query_height_px = content_rect_dim.y*0.3f;
          }
          if(!ui_key_match(ui_key_zero(), query_regs->ui_key))
          {
            query_width_px = is_small ? (ui_top_font_size()*40.f) : (ui_top_font_size()*60.f);
            max_query_height_px = is_small ? (ui_top_font_size()*40.f) : (ui_top_font_size()*80.f);
          }
          F32 query_height_px = max_query_height_px;
          if(size_query_by_expr_eval)
          {
            F32 search_row_open_t = ui_anim(ui_key_from_stringf(ui_key_zero(), "search_row_open_%p", view),
                                            (F32)!!vs->query_is_open,
                                            .initial = (F32)!!vs->query_is_open,
                                            .epsilon = 0.01f,
                                            .rate    = rd_state->menu_animation_rate);
            query_height_px = row_height_px * (predicted_block_tree.total_row_count - !root_is_explicit) + ui_top_px_height()*search_row_open_t;
            query_height_px = Min(query_height_px, max_query_height_px);
          }
          rect = r2f32p(content_rect_center.x - query_width_px/2,
                        content_rect_center.y - max_query_height_px/2.f,
                        content_rect_center.x + query_width_px/2,
                        content_rect_center.y - max_query_height_px/2.f + query_height_px);
          if(!ui_key_match(ui_key_zero(), query_regs->ui_key))
          {
            UI_Box *anchor_box = ui_box_from_key(query_regs->ui_key);
            if(anchor_box != &ui_nil_box)
            {
              rect.x0 = anchor_box->rect.x0 + query_regs->off_px.x;
              rect.y0 = anchor_box->rect.y1 + query_regs->off_px.y;
              rect.x1 = rect.x0 + query_width_px;
              rect.y1 = rect.y0 + query_height_px;
            }
          }
        }
        
        // rjf: push query task
        {
          FloatingViewTask *t = push_array(scratch.arena, FloatingViewTask, 1);
          SLLQueuePush(first_floating_view_task, last_floating_view_task, t);
          query_floating_view_task = t;
          t->view          = view;
          t->regs          = query_regs;
          t->rect          = rect;
          t->is_focused    = 1;
          t->is_anchored   = query_is_anchored;
          t->reset_open    = reset_open;
          t->disable_open_animation = disable_open_animation;
          t->force_inside_window_x = 1;
          t->force_inside_window_y = 1;
        }
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part build all floating views
    //
    ProfScope("build all floating views")
      RD_Font(RD_FontSlot_Code)
      UI_TagF("floating")
      UI_Focus(ui_any_ctx_menu_is_open() || ws->menu_bar_focused ? UI_FocusKind_Off : UI_FocusKind_Null)
    {
      F32 fast_open_rate = rd_state->menu_animation_rate;
      F32 slow_open_rate = rd_state->menu_animation_rate__slow;
      for(FloatingViewTask *t = first_floating_view_task; t != 0; t = t->next)
      {
        // rjf: unpack
        CFG_Node *view    = t->view;    
        Rng2F32 rect      = t->rect;
        B32 is_focused    = t->is_focused;
        B32 is_anchored   = t->is_anchored;
        B32 is_lister = (cfg_node_child_from_string(view, str8_lit("lister")) != &cfg_nil_node);
        B32 only_secondary_navigation = t->only_secondary_navigation;
        F32 open_t        = ui_anim(ui_key_from_stringf(ui_key_zero(), "floating_view_open_%p", view), 1.f,
                                    .rate = is_anchored ? fast_open_rate : slow_open_rate,
                                    .reset = t->reset_open,
                                    .initial = t->disable_open_animation ? 1.f : 0.f);
        
        // rjf: force rect inside window if needed
        if(t->force_inside_window_x || t->force_inside_window_y)
        {
          B32 axis_mask[] = {t->force_inside_window_x, t->force_inside_window_y};
          Rng2F32 window_rect = wm_client_rect_from_window(ws->os);
          for EachEnumVal(Axis2, axis)
          {
            if(!axis_mask[axis]) { continue; }
            F32 max_delta = rect.p1.v[axis] - window_rect.p1.v[axis];
            F32 min_delta = window_rect.p0.v[axis] - rect.p0.v[axis];
            F32 total_delta = Max(min_delta, 0) - Max(max_delta, 0);
            rect.p0.v[axis] += total_delta;
            rect.p1.v[axis] += total_delta;
          }
        }
        
        // rjf: push view regs
        rd_push_regs();
        {
          if(t->regs != 0)
          {
            rd_regs()->cfg = t->regs->cfg;
          }
          rd_regs()->view = view->id;
          String8 view_expr = rd_expr_from_cfg(view);
          String8 view_file_path = rd_file_path_from_eval_string(rd_frame_arena(), view_expr);
          // NOTE(rjf): we want to only fill out this view's file path slot if it
          // evaluates one - this way, a view can use the slot to know the selected
          // file path (if there is one). this is useful when pushing commandas which
          // apply to a cursor, for example.
          if(view_file_path.size != 0)
          {
            rd_regs()->file_path = view_file_path;
          }
        }
        
        // rjf: build
        UI_Focus(is_focused ? UI_FocusKind_On : UI_FocusKind_Off)
          UI_PermissionFlags(only_secondary_navigation ?
                             UI_PermissionFlag_KeyboardSecondary|UI_PermissionFlag_Clicks|UI_PermissionFlag_ScrollX|UI_PermissionFlag_ScrollY :
                             UI_PermissionFlag_All)
        {
          B32 has_footer = (is_lister && !is_anchored);
          F32 container_corner_radius_px = has_footer ? ui_top_font_size()*1.f : ui_top_font_size()*0.15f;
          
          // rjf: build top-level container box
          UI_Box *container = &ui_nil_box;
          UI_Rect(rect) UI_ChildLayoutAxis(Axis2_Y)
            UI_Squish(0.1f-0.1f*open_t)
            UI_Transparency(1.f-open_t)
            UI_CornerRadius(container_corner_radius_px)
          {
            container = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                  UI_BoxFlag_DrawBorder|
                                                  UI_BoxFlag_DrawBackground|
                                                  UI_BoxFlag_DrawBackgroundBlur|
                                                  UI_BoxFlag_RoundChildrenByParent|
                                                  UI_BoxFlag_DisableFocusOverlay|
                                                  UI_BoxFlag_DrawDropShadow|
                                                  (UI_BoxFlag_SquishAnchored*!!is_anchored),
                                                  "floating_view_container_%p", view);
          }
          
          // rjf: peek press inside/outside events
          {
            for(UI_Event *evt = 0; ui_next_event(&evt);)
            {
              if(evt->kind == UI_EventKind_Press &&
                 evt->key == WM_Key_LeftMouseButton)
              {
                if(contains_2f32(container->rect, evt->pos))
                {
                  t->pressed = 1;
                }
                else
                {
                  t->pressed_outside = 1;
                }
              }
            }
          }
          
          // rjf: build overlay container for loading animation
          UI_Box *loading_overlay_container = &ui_nil_box;
          UI_Parent(container) UI_WidthFill UI_HeightFill
          {
            loading_overlay_container = ui_build_box_from_key(UI_BoxFlag_Floating, ui_key_zero());
          }
          
          // rjf: build contents
          F32 total_height_px = dim_2f32(rect).y;
          F32 footer_height_px = 0;
          if(has_footer)
          {
            footer_height_px = ui_top_font_size()*4.f;
          }
          UI_Parent(container) UI_Focus(is_focused ? UI_FocusKind_Null : UI_FocusKind_Off)
          {
            ui_set_next_pref_width(ui_pct(1, 0));
            ui_set_next_pref_height(ui_px(total_height_px - footer_height_px, 1));
            ui_set_next_child_layout_axis(Axis2_Y);
            UI_Box *view_contents_container = ui_build_box_from_stringf(UI_BoxFlag_Clip, "###view_contents_container");
            UI_Parent(view_contents_container) UI_WidthFill
            {
              rd_view_ui(rect);
            }
          }
          
          // rjf: build footer
          if(is_lister && !is_anchored) UI_Parent(container) UI_WidthFill UI_HeightFill UI_Focus(UI_FocusKind_Off)
          {
            ui_set_next_flags(UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawBorder);
            UI_Column UI_Padding(ui_em(1, 1))
            {
              UI_Row UI_Padding(ui_pct(1, 0)) RD_Font(RD_FontSlot_Main) UI_FontSize(ui_top_font_size()*0.8f) UI_TagF("alt")
                UI_PrefWidth(ui_text_dim(1, 1)) UI_TextAlignment(UI_TextAlign_Center)
              {
                rd_cmd_binding_buttons(rd_cmd_kind_info_table[RD_CmdKind_MoveUp].string, s(""), 1, RD_CmdBindingButtonFlag_NoEdit);
                ui_spacer(ui_em(1.f, 1.f));
                ui_label(s("/"));
                rd_cmd_binding_buttons(rd_cmd_kind_info_table[RD_CmdKind_MoveDown].string, s(""), 1, RD_CmdBindingButtonFlag_NoEdit);
                ui_label(s("to navigate"));
                
                ui_spacer(ui_em(1, 1));
                
                rd_cmd_binding_buttons(rd_cmd_kind_info_table[RD_CmdKind_Accept].string, s(""), 1, RD_CmdBindingButtonFlag_NoEdit);
                ui_label(s("to use"));
                
                ui_spacer(ui_em(1, 1));
                
                rd_cmd_binding_buttons(rd_cmd_kind_info_table[RD_CmdKind_Cancel].string, s(""), 1, RD_CmdBindingButtonFlag_NoEdit);
                ui_label(s("to cancel"));
              }
            }
          }
          
          // rjf: build loading overlay
          {
            RD_ViewState *vs = rd_view_state_from_cfg(view);
            F32 loading_t = vs->loading_t;
            if(loading_t > 0.01f) UI_Parent(loading_overlay_container)
            {
              rd_loading_overlay(rect, loading_t, vs->loading_progress_v, vs->loading_progress_v_target);
            }
          }
          
          // rjf: interact with container
          UI_Signal sig = ui_signal_from_box(container);
          t->signal = sig;
        }
        
        // rjf: pop interaction registers; commit if this is focused
        RD_Regs *view_regs = rd_pop_regs();
        if(is_focused)
        {
          MemoryCopyStruct(rd_regs(), view_regs);
        }
        
        // rjf: is not anchored? -> darken rest of screen
        if(!is_anchored)
        {
          UI_TagF("inactive") UI_Transparency(1-open_t) UI_Rect(content_rect) ui_build_box_from_key(UI_BoxFlag_DrawBackground|UI_BoxFlag_Floating, ui_key_zero());
        }
        
        //- rjf: autocompletion view early-closing rules
        if(t == autocomp_floating_view_task)
        {
          B32 has_autocomplete_hint = ui_autocomplete_string().size != 0;
          B32 has_accept_operation = 0;
          for(UI_Event *evt = 0; ui_next_event(&evt);)
          {
            if(evt->kind == UI_EventKind_Press && evt->slot == UI_EventActionSlot_Accept)
            {
              has_accept_operation = 1;
              break;
            }
          }
          if(has_autocomplete_hint && has_accept_operation)
          {
            autocomp_floating_view_task->signal.box->fixed_position = v2f32(10000, 10000);
          }
        }
        
        //- rjf: hover eval focus rules
        if(t == hover_eval_floating_view_task)
        {
          UI_Signal sig = hover_eval_floating_view_task->signal;
          if(ui_pressed(sig) || hover_eval_floating_view_task->pressed)
          {
            ws->hover_eval_focused = 1;
          }
          if(ui_mouse_over(sig) || ws->hover_eval_focused)
          {
            ws->hover_eval_lastt_us = rd_state->time_in_us;
          }
          else if(ws->hover_eval_lastt_us+1000000 < rd_state->time_in_us)
          {
            rd_request_frame();
          }
          if(hover_eval_floating_view_task->pressed_outside || ui_slot_press(UI_EventActionSlot_Cancel))
          {
            ws->hover_eval_focused = 0;
            MemoryZeroStruct(&ws->hover_eval_string);
            arena_clear(ws->hover_eval_arena);
            rd_request_frame();
          }
        }
        
        //- rjf: query interactions
        if(t == query_floating_view_task)
        {
          CFG_Node *view = query_floating_view_task->view;
          RD_ViewState *vs = rd_view_state_from_cfg(query_floating_view_task->view);
          String8 cmd_name = query_floating_view_task->regs->cmd_name;
          RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
          
          // rjf: close queries
          if(query_floating_view_task->pressed_outside ||
             (cfg_node_child_from_string(view, str8_lit("lister")) != &cfg_nil_node && !vs->query_is_open) ||
             (cmd_name.size != 0 && !vs->query_is_open) ||
             ui_slot_press(UI_EventActionSlot_Cancel))
          {
            rd_cmd(RD_CmdKind_CancelQuery);
          }
          
          // rjf: any queries which take a file path mutate the debugger's "current path"
          if(cmd_kind_info->query.slot == RD_RegSlot_FilePath)
          {
            CFG_Node *query = cfg_node_child_from_string(view, str8_lit("query"));
            CFG_Node *input = cfg_node_child_from_string(query, str8_lit("input"));
            if(input != &cfg_nil_node)
            {
              String8 path_chopped = str8_chop_last_slash(input->first->string);
              CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
              CFG_Node *current_path = cfg_node_child_from_string_or_alloc(rd_state->cfg, user, str8_lit("current_path"));
              if(!str8_match(current_path->first->string, path_chopped, 0))
              {
                rd_cmd(RD_CmdKind_SetCurrentPath, .file_path = path_chopped);
              }
            }
          }
        }
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part top bar
    //
    ProfScope("build top bar")
    {
      wm_window_clear_custom_border_data(ws->os);
      wm_window_push_custom_edges(ws->os, window_edge_px);
      wm_window_push_custom_title_bar(ws->os, dim_2f32(top_bar_rect).y);
      ui_set_next_flags(UI_BoxFlag_DefaultFocusNav|UI_BoxFlag_DisableFocusOverlay|UI_BoxFlag_DrawDropShadow);
      UI_Focus((ws->menu_bar_focused && window_is_focused && !ui_any_ctx_menu_is_open()) ? UI_FocusKind_On : UI_FocusKind_Null)
        UI_TagF("menu_bar")
        UI_Pane(top_bar_rect, str8_lit("###top_bar"))
        UI_WidthFill UI_Row
        UI_Focus(UI_FocusKind_Null)
      {
        top_bar_box = ui_top_parent()->parent;
        UI_Key menu_bar_group_key = ui_key_from_string(ui_key_zero(), str8_lit("###top_bar_group"));
        MemoryZeroArray(ui_top_parent()->parent->corner_radii);
        
        //- rjf: left column
        {
          ui_set_next_flags(UI_BoxFlag_Clip|UI_BoxFlag_ViewScrollX|UI_BoxFlag_ViewClamp);
          UI_WidthFill UI_NamedRow(str8_lit("###menu_bar"))
          {
            //- rjf: icon
            UI_Padding(ui_em(0.5f, 1.f))
            {
              UI_PrefWidth(ui_px(dim_2f32(top_bar_rect).y - ui_top_font_size()*0.8f, 1.f))
                UI_Column
                UI_Padding(ui_em(0.4f, 1.f))
                UI_HeightFill
              {
                R_Handle texture = rd_state->icon_texture;
                Vec2S32 texture_dim = r_size_from_tex2d(texture);
                ui_image(texture, R_Tex2DSampleKind_Linear, r2f32p(0, 0, texture_dim.x, texture_dim.y), v4f32(1, 1, 1, 1), 0, str8_lit(""));
              }
            }
            
            //- rjf: menu items
            if(dim_2f32(top_bar_rect).x > ui_top_font_size()*60)
            {
              ui_set_next_flags(ws->mica_enabled ? 0 : UI_BoxFlag_DrawBackground);
              UI_PrefWidth(ui_children_sum(1)) UI_Row UI_PrefWidth(ui_text_dim(20, 1)) UI_GroupKey(menu_bar_group_key)
              {
                // rjf: file menu
                UI_Key file_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_file_menu_key_"));
                UI_CtxMenu(file_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  String8 cmds[] =
                  {
                    rd_cmd_kind_info_table[RD_CmdKind_Open].string,
                    rd_cmd_kind_info_table[RD_CmdKind_OpenSourceFileFromDebugInfo].string,
                    rd_cmd_kind_info_table[RD_CmdKind_OpenCrashDump].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_NewProject].string,
                    rd_cmd_kind_info_table[RD_CmdKind_OpenProject].string,
                    rd_cmd_kind_info_table[RD_CmdKind_OpenRecentProject].string,
                    rd_cmd_kind_info_table[RD_CmdKind_SaveProject].string,
                    rd_cmd_kind_info_table[RD_CmdKind_ProjectSettings].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_NewUser].string,
                    rd_cmd_kind_info_table[RD_CmdKind_OpenUser].string,
                    rd_cmd_kind_info_table[RD_CmdKind_SaveUser].string,
                    rd_cmd_kind_info_table[RD_CmdKind_UserSettings].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_Exit].string,
                  };
                  U32 codepoints[] =
                  {
                    'o',
                    'i',
                    'd',
                    0,//-
                    'j',
                    'p',
                    'r',
                    'a',
                    't',
                    0,//-
                    'w',
                    'u',
                    's',
                    'e',
                    0,//-
                    'x',
                  };
                  StaticAssert(ArrayCount(codepoints) == ArrayCount(cmds), menu_button_check);
                  rd_cmd_list_menu_buttons(ArrayCount(cmds), cmds, codepoints);
                }
                
                // rjf: window menu
                UI_Key window_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_window_menu_key_"));
                UI_CtxMenu(window_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  String8 cmds[] =
                  {
                    rd_cmd_kind_info_table[RD_CmdKind_OpenWindow].string,
                    rd_cmd_kind_info_table[RD_CmdKind_CloseWindow].string,
                    rd_cmd_kind_info_table[RD_CmdKind_ToggleFullscreen].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_WindowSettings].string,
                  };
                  U32 codepoints[] =
                  {
                    'w',
                    'c',
                    'f',
                    0,//-
                    's',
                  };
                  StaticAssert(ArrayCount(codepoints) == ArrayCount(cmds), menu_button_check);
                  rd_cmd_list_menu_buttons(ArrayCount(cmds), cmds, codepoints);
                }
                
                // rjf: panel menu
                UI_Key panel_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_panel_menu_key_"));
                UI_CtxMenu(panel_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  String8 cmds[] =
                  {
                    rd_cmd_kind_info_table[RD_CmdKind_NewPanelUp].string,
                    rd_cmd_kind_info_table[RD_CmdKind_NewPanelDown].string,
                    rd_cmd_kind_info_table[RD_CmdKind_NewPanelRight].string,
                    rd_cmd_kind_info_table[RD_CmdKind_NewPanelLeft].string,
                    rd_cmd_kind_info_table[RD_CmdKind_ClosePanel].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_NextPanel].string,
                    rd_cmd_kind_info_table[RD_CmdKind_PrevPanel].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_ZoomPanel].string,
                    rd_cmd_kind_info_table[RD_CmdKind_UnzoomPanel].string,
                    rd_cmd_kind_info_table[RD_CmdKind_ToggleZoomPanel].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_TabBarTop].string,
                    rd_cmd_kind_info_table[RD_CmdKind_TabBarBottom].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_ResetToDefaultPanels].string,
                  };
                  U32 codepoints[] =
                  {
                    'u',
                    'd',
                    'r',
                    'l',
                    'o',
                    0,//-
                    'n',
                    'p',
                    0,//-
                    'z',
                    'm',
                    't',
                    0,//--
                    0,
                    0,
                    0,//-
                    0,
                  };
                  StaticAssert(ArrayCount(codepoints) == ArrayCount(cmds), menu_button_check);
                  rd_cmd_list_menu_buttons(ArrayCount(cmds), cmds, codepoints);
                }
                
                // rjf: view menu
                UI_Key tab_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_tab_menu_key_"));
                UI_CtxMenu(tab_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  String8 cmds[] =
                  {
                    rd_cmd_kind_info_table[RD_CmdKind_OpenTab].string,
                    rd_cmd_kind_info_table[RD_CmdKind_CloseTab].string,
                    rd_cmd_kind_info_table[RD_CmdKind_DuplicateTab].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_MoveTabLeft].string,
                    rd_cmd_kind_info_table[RD_CmdKind_MoveTabRight].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_NextTab].string,
                    rd_cmd_kind_info_table[RD_CmdKind_PrevTab].string,
                    {0},//-
                    rd_cmd_kind_info_table[RD_CmdKind_TabSettings].string,
                  };
                  U32 codepoints[] =
                  {
                    'o',
                    'c',
                    'd',
                    0,//-
                    'l',
                    'r',
                    0,//-
                    'n',
                    'p',
                    0,//-
                    's',
                  };
                  StaticAssert(ArrayCount(codepoints) == ArrayCount(cmds), menu_button_check);
                  rd_cmd_list_menu_buttons(ArrayCount(cmds), cmds, codepoints);
                }
                
                // rjf: targets menu
                UI_Key targets_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_targets_menu_key_"));
                UI_CtxMenu(targets_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  Temp scratch = scratch_begin(0, 0);
                  String8 cmds[] =
                  {
                    rd_cmd_kind_info_table[RD_CmdKind_AddTarget].string,
                    rd_cmd_kind_info_table[RD_CmdKind_LaunchAndRun].string,
                    rd_cmd_kind_info_table[RD_CmdKind_LaunchAndStepInto].string,
                  };
                  U32 codepoints[] =
                  {
                    'a',
                    'r',
                    's',
                  };
                  StaticAssert(ArrayCount(codepoints) == ArrayCount(cmds), menu_button_check);
                  rd_cmd_list_menu_buttons(ArrayCount(cmds), cmds, codepoints);
                  scratch_end(scratch);
                }
                
                // rjf: ctrl menu
                UI_Key ctrl_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_ctrl_menu_key_"));
                UI_CtxMenu(ctrl_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  String8 cmds[] =
                  {
                    rd_cmd_kind_info_table[D_CmdKind_Run].string,
                    rd_cmd_kind_info_table[D_CmdKind_KillAll].string,
                    rd_cmd_kind_info_table[D_CmdKind_Restart].string,
                    rd_cmd_kind_info_table[D_CmdKind_Halt].string,
                    {0},//-
                    rd_cmd_kind_info_table[D_CmdKind_StepInto].string,
                    rd_cmd_kind_info_table[D_CmdKind_StepOver].string,
                    rd_cmd_kind_info_table[D_CmdKind_StepOut].string,
                    {0},//-
                    rd_cmd_kind_info_table[D_CmdKind_Attach].string,
                    rd_cmd_kind_info_table[D_CmdKind_Detach].string,
                  };
                  U32 codepoints[] =
                  {
                    'r',
                    'k',
                    's',
                    'h',
                    0,//-
                    'i',
                    'o',
                    't',
                    0,//-
                    'a',
                    'd',
                  };
                  StaticAssert(ArrayCount(codepoints) == ArrayCount(cmds), menu_button_check);
                  rd_cmd_list_menu_buttons(ArrayCount(cmds), cmds, codepoints);
                }
                
                // rjf: help menu
                UI_Key help_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("_help_menu_key_"));
                UI_CtxMenu(help_menu_key) UI_PrefWidth(ui_em(50.f, 1.f)) UI_TagF("implicit")
                {
                  UI_Row UI_TextAlignment(UI_TextAlign_Center) UI_TagF("weak")
                    ui_label(str8_lit(BUILD_TITLE_STRING_LITERAL));
                  ui_spacer(ui_em(1.f, 1.f));
                  UI_PrefHeight(ui_children_sum(1)) UI_Row UI_Padding(ui_pct(1, 0))
                  {
                    R_Handle texture = rd_state->icon_texture;
                    Vec2S32 texture_dim = r_size_from_tex2d(texture);
                    UI_PrefWidth(ui_px(ui_top_font_size()*10.f, 1.f))
                      UI_PrefHeight(ui_px(ui_top_font_size()*10.f, 1.f))
                      ui_image(texture, R_Tex2DSampleKind_Linear, r2f32p(0, 0, texture_dim.x, texture_dim.y), v4f32(1, 1, 1, 1), 0, str8_lit(""));
                  }
                  ui_spacer(ui_em(1.f, 1.f));
                  CFG_KeyMapNodePtrList key_map_nodes = cfg_key_map_node_ptr_list_from_name(scratch.arena, rd_state->key_map, rd_cmd_kind_info_table[RD_CmdKind_OpenPalette].string);
                  CFG_Binding binding = {0};
                  String8 binding_str = {0};
                  if(key_map_nodes.first != 0)
                  {
                    binding = key_map_nodes.first->v->binding;
                    binding_str = wm_string_from_modifiers_key(scratch.arena, binding.modifiers, binding.key);
                  }
                  UI_TagF(".")
                    UI_Row
                    UI_TextAlignment(UI_TextAlign_Center)
                    UI_Padding(ui_pct(1, 0))
                  {
                    UI_Signal sig = {0};
                    UI_PrefWidth(ui_children_sum(1))
                      UI_Flags(UI_BoxFlag_DrawBorder)
                      UI_CornerRadius(ui_top_font_size()*0.5f)
                      sig = ui_buttonf("###open_palette");
                    UI_Parent(sig.box) UI_PrefWidth(ui_text_dim(ui_top_font_size()*2.f, 1))
                    {
                      ui_labelf("Search for commands & settings");
                      if(binding_str.size != 0)
                      {
                        UI_TagF("weak") ui_labelf("(%S)", binding_str);
                      }
                    }
                    if(ui_clicked(sig))
                    {
                      rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_OpenPalette].string);
                    }
                  }
                  ui_spacer(ui_em(1.f, 1.f));
                  UI_TagF("pop")
                    UI_Row UI_Padding(ui_pct(1, 0)) UI_TextAlignment(UI_TextAlign_Center) UI_PrefWidth(ui_text_dim(ui_top_font_size()*2.f, 1))
                    UI_CornerRadius(ui_top_font_size()*0.5f)
                  {
                    String8 url = str8_lit("https://github.com/EpicGames/raddebugger/issues");
                    UI_Signal sig = ui_button(str8_lit("Submit request, issue, or bug report"));
                    if(ui_clicked(sig))
                    {
                      sh_open_in_browser(url);
                    }
                  }
                  ui_spacer(ui_em(0.5f, 1.f));
                }
                
                // rjf: buttons
                UI_TextAlignment(UI_TextAlign_Center) UI_HeightFill
                {
                  // rjf: set up table
                  struct
                  {
                    String8 name;
                    U32 codepoint;
                    WM_Key key;
                    UI_Key menu_key;
                  }
                  items[] =
                  {
                    {str8_lit("File"),     'f', WM_Key_F, file_menu_key},
                    {str8_lit("Window"),   'w', WM_Key_W, window_menu_key},
                    {str8_lit("Panel"),    'p', WM_Key_P, panel_menu_key},
                    {str8_lit("Tab"),      'b', WM_Key_V, tab_menu_key},
                    {str8_lit("Targets"),  't', WM_Key_T, targets_menu_key},
                    {str8_lit("Control"),  'c', WM_Key_C, ctrl_menu_key},
                    {str8_lit("Help"),     'h', WM_Key_H, help_menu_key},
                  };
                  
                  // rjf: determine if one of the menus is already open
                  B32 menu_open = 0;
                  U64 open_menu_idx = 0;
                  for(U64 idx = 0; idx < ArrayCount(items); idx += 1)
                  {
                    if(ui_ctx_menu_is_open(items[idx].menu_key))
                    {
                      menu_open = 1;
                      open_menu_idx = idx;
                      break;
                    }
                  }
                  
                  // rjf: navigate between menus
                  U64 open_menu_idx_prime = open_menu_idx;
                  if(menu_open && ws->menu_bar_focused && window_is_focused)
                  {
                    for(UI_Event *evt = 0; ui_next_event(&evt);)
                    {
                      B32 taken = 0;
                      if(evt->delta_2s32.x > 0)
                      {
                        taken = 1;
                        open_menu_idx_prime += 1;
                        open_menu_idx_prime = open_menu_idx_prime%ArrayCount(items);
                      }
                      if(evt->delta_2s32.x < 0)
                      {
                        taken = 1;
                        open_menu_idx_prime = open_menu_idx_prime > 0 ? open_menu_idx_prime-1 : (ArrayCount(items)-1);
                      }
                      if(taken)
                      {
                        ui_eat_event(evt);
                      }
                    }
                  }
                  
                  // rjf: make ui
                  UI_TagF("implicit")
                    UI_VisualMarginX(ui_top_font_size()*0.45f)
                    UI_VisualMarginY(ui_top_font_size()*0.5f)
                    UI_CornerRadius(ui_top_font_size()*0.5f)
                    for(U64 idx = 0; idx < ArrayCount(items); idx += 1)
                  {
                    ui_set_next_fastpath_codepoint(items[idx].codepoint);
                    B32 alt_fastpath_key = 0;
                    if(rd_setting_b32_from_name(str8_lit("focus_menu_bar_with_alt")) && ui_key_press(WM_Modifier_Alt, items[idx].key))
                    {
                      alt_fastpath_key = 1;
                    }
                    if((ws->menu_bar_key_held || ws->menu_bar_focused) && !ui_any_ctx_menu_is_open())
                    {
                      ui_set_next_flags(UI_BoxFlag_DrawTextFastpathCodepoint);
                    }
                    UI_TagF(!ui_ctx_menu_is_open(items[idx].menu_key) ? "weak" : "")
                    {
                      UI_Signal sig = rd_menu_bar_button(items[idx].name);
                      if(ws->mica_enabled && !ui_ctx_menu_is_open(items[idx].menu_key))
                      {
                        sig.box->background_color.w = 0;
                      }
                      wm_window_push_custom_title_bar_client_area(ws->os, sig.box->rect);
                      if(menu_open)
                      {
                        if((ui_hovering(sig) && !ui_ctx_menu_is_open(items[idx].menu_key)) || (open_menu_idx_prime == idx && open_menu_idx_prime != open_menu_idx))
                        {
                          ui_ctx_menu_open(items[idx].menu_key, sig.box->key, v2f32(0, sig.box->rect.y1-sig.box->rect.y0));
                        }
                      }
                      else if(ui_pressed(sig) || alt_fastpath_key)
                      {
                        if(ui_ctx_menu_is_open(items[idx].menu_key))
                        {
                          ui_ctx_menu_close();
                        }
                        else
                        {
                          ui_ctx_menu_open(items[idx].menu_key, sig.box->key, v2f32(0, sig.box->rect.y1-sig.box->rect.y0));
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        
        //- rjf: center column
        if(dim_2f32(top_bar_rect).x > ui_top_font_size()*60)
          UI_PrefWidth(ui_children_sum(1.f)) UI_Row
          UI_PrefWidth(ui_px(dim_2f32(top_bar_rect).y, 1))
          RD_Font(RD_FontSlot_Icons)
          UI_FontSize(ui_top_font_size()*0.85f)
          UI_TagF("implicit")
          UI_CornerRadius(ui_top_font_size()*1.f)
          UI_VisualMargin(ui_top_font_size()*0.5f)
        {
          Temp scratch = scratch_begin(0, 0);
          CFG_NodePtrList targets = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("target"));
          D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
          B32 can_send_signal = !d_ctrl_targets_running();
          typedef struct CenterButtonTask CenterButtonTask;
          struct CenterButtonTask
          {
            String8 cmd_name;
            String8 tag;
            B32 is_enabled;
          };
          CenterButtonTask center_button_tasks[] =
          {
            {rd_cmd_kind_info_table[RD_CmdKind_Run].string,      s("good"),    (can_send_signal || d_ctrl_last_run_frame_idx()+4 > d_frame_index())},
            {rd_cmd_kind_info_table[RD_CmdKind_Restart].string,  s("neutral"), processes.count != 0},
            {rd_cmd_kind_info_table[RD_CmdKind_Halt].string,     s("weak"),    !can_send_signal},
            {rd_cmd_kind_info_table[RD_CmdKind_KillAll].string,  s("bad"),     processes.count != 0},
            {rd_cmd_kind_info_table[RD_CmdKind_StepOver].string, s(""),    can_send_signal},
            {rd_cmd_kind_info_table[RD_CmdKind_StepInto].string, s(""),    can_send_signal},
            {rd_cmd_kind_info_table[RD_CmdKind_StepOut].string,  s(""),    processes.count != 0 && can_send_signal},
          };
          UI_TextAlignment(UI_TextAlign_Center)
            for EachElement(idx, center_button_tasks)
            UI_Flags(center_button_tasks[idx].is_enabled ? 0 : UI_BoxFlag_Disabled)
            UI_Tag(center_button_tasks[idx].is_enabled ? center_button_tasks[idx].tag : str8_lit("weak"))
          {
            String8 cmd_name = center_button_tasks[idx].cmd_name;
            UI_Signal sig = ui_button(rd_icon_kind_text_table[rd_icon_kind_from_code_name(cmd_name)]);
            wm_window_push_custom_title_bar_client_area(ws->os, sig.box->rect);
            if(ui_hovering(sig))
            {
              RD_RegsScope(.cmd_name = cmd_name, .ui_key = sig.box->key) rd_set_hover_regs(RD_RegSlot_CmdName);
            }
            if(ui_clicked(sig))
            {
              rd_push_cmd(cmd_name, rd_regs());
            }
          }
          scratch_end(scratch);
        }
        
        //- rjf: right column
        UI_WidthFill UI_Row
        {
          B32 do_user_prof = (dim_2f32(top_bar_rect).x > ui_top_font_size()*80);
          
          ui_spacer(ui_pct(1, 0));
          
          // rjf: loaded user viz
          if(0)
          {
            if(do_user_prof) UI_TagF("pop")
            {
              ui_set_next_pref_width(ui_children_sum(1));
              ui_set_next_child_layout_axis(Axis2_X);
              UI_Box *user_box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                           UI_BoxFlag_DrawBorder|
                                                           UI_BoxFlag_DrawBackground|
                                                           UI_BoxFlag_DrawHotEffects|
                                                           UI_BoxFlag_DrawActiveEffects,
                                                           "###loaded_user_button");
              wm_window_push_custom_title_bar_client_area(ws->os, user_box->rect);
              UI_Parent(user_box) UI_PrefWidth(ui_text_dim(10, 0)) UI_TextAlignment(UI_TextAlign_Center)
              {
                String8 user_path = rd_state->user_path;
                user_path = str8_chop_last_dot(user_path);
                RD_Font(RD_FontSlot_Icons)
                  UI_TextRasterFlags(rd_raster_flags_from_slot(RD_FontSlot_Icons))
                  ui_label(rd_icon_kind_text_table[RD_IconKind_Person]);
                ui_label(str8_skip_last_slash(user_path));
              }
              UI_Signal user_sig = ui_signal_from_box(user_box);
              if(ui_clicked(user_sig))
              {
                rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_OpenUser].string);
              }
            }
            
            if(do_user_prof)
            {
              ui_spacer(ui_em(0.75f, 0));
            }
          }
          
          // rjf: remote controller viz
          {
            CFG_Node *root = cfg_node_root();
            CFG_Node *transient = cfg_node_child_from_string(root, s("transient"));
            CFG_NodePtrList remote_controllers = cfg_node_child_list_from_string(scratch.arena, transient, s("remote_controller"));
            for EachNode(n, CFG_NodePtrNode, remote_controllers.first)
            {
              CFG_Node *rc = n->v;
              String8 ip_addr = rc->first->string;
              {
                ui_set_next_pref_width(ui_children_sum(1));
                ui_set_next_child_layout_axis(Axis2_X);
                UI_Box *rc_box = &ui_nil_box;
                UI_VisualMargin(ui_top_font_size()*0.5f)
                  UI_CornerRadius(ui_top_font_size()*0.5f)
                {
                  rc_box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                     UI_BoxFlag_DrawBackground|
                                                     UI_BoxFlag_DrawHotEffects|
                                                     UI_BoxFlag_DrawActiveEffects,
                                                     "###rc_button");
                }
                wm_window_push_custom_title_bar_client_area(ws->os, rc_box->rect);
                UI_Parent(rc_box)
                  UI_PrefWidth(ui_text_dim(10, 0))
                  UI_TextAlignment(UI_TextAlign_Center)
                  UI_Padding(ui_em(0.5f, 1.f))
                  RD_Font(RD_FontSlot_Icons)
                  UI_TagF("pop")
                {
                  ui_label(rd_icon_kind_text_table[RD_IconKind_Machine]);
                }
                UI_Signal rc_sig = ui_signal_from_box(rc_box);
                if(ui_hovering(rc_sig)) UI_Tooltip
                {
                  ui_label(ip_addr);
                }
              }
            }
          }
          
          // rjf: loaded project viz
          if(do_user_prof)
          {
            CFG_Node *root = cfg_node_root();
            CFG_Node *project = cfg_node_child_from_string(root, s("project"));
            CFG_Node *name = cfg_node_child_from_string(project, s("name"));
            String8 project_name = name->first->string;
            if(project_name.size == 0)
            {
              String8 prof_path = rd_state->project_path;
              prof_path = str8_chop_last_dot(prof_path);
              project_name = str8_skip_last_slash(prof_path);
            }
            if(project_name.size != 0)
            {
              UI_VisualMargin(ui_top_font_size()*0.5f)
                UI_CornerRadius(ui_top_font_size()*0.5f)
              {
                ui_set_next_pref_width(ui_children_sum(1));
                ui_set_next_child_layout_axis(Axis2_X);
                UI_Box *prof_box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                             UI_BoxFlag_DrawBackground|
                                                             UI_BoxFlag_DrawHotEffects|
                                                             UI_BoxFlag_DrawActiveEffects,
                                                             "###loaded_project_button");
                wm_window_push_custom_title_bar_client_area(ws->os, prof_box->rect);
                UI_Parent(prof_box) UI_PrefWidth(ui_text_dim(10, 0)) UI_TextAlignment(UI_TextAlign_Center) UI_Padding(ui_em(0.5f, 1.f))
                {
                  ui_label(project_name);
                }
                UI_Signal prof_sig = ui_signal_from_box(prof_box);
                if(ui_clicked(prof_sig))
                {
                  rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_ProjectSettings].string);
                }
              }
            }
          }
          
          if(do_user_prof)
          {
            // ui_spacer(ui_em(2.f, 0));
          }
          
          // rjf: close dropdown
          UI_Key close_ctx_menu_key = ui_key_from_stringf(ui_key_zero(), "###close_ctx_menu");
          UI_CtxMenu(close_ctx_menu_key) UI_TagF("implicit")
          {
            if(ui_clicked(rd_icon_buttonf(RD_IconKind_Window, 0, "Close Window")))
            {
              rd_cmd(RD_CmdKind_CloseWindow);
            }
            if(ui_clicked(rd_icon_buttonf(RD_IconKind_X, 0, "Exit")))
            {
              rd_cmd(RD_CmdKind_Exit);
            }
          }
          
          // rjf: min/max/close buttons
          UI_TagF("implicit")
            UI_TagF("weak")
            UI_VisualMargin(ui_top_font_size()*0.5f)
            UI_CornerRadius(ui_top_font_size()*0.9f)
          {
            UI_Signal min_sig = {0};
            UI_Signal max_sig = {0};
            UI_Signal cls_sig = {0};
            Vec2F32 bar_dim = dim_2f32(top_bar_rect);
            F32 button_dim = floor_f32(bar_dim.y);
            UI_PrefWidth(ui_px(button_dim, 1.f))
              UI_FontSize(ui_top_font_size()*0.75f)
            {
              min_sig = rd_icon_buttonf(RD_IconKind_WindowMinimize,  0, "##minimize");
              max_sig = rd_icon_buttonf(wm_window_is_maximized(ws->os) ? RD_IconKind_WindowRestore : RD_IconKind_Window, 0, "##maximize");
            }
            UI_PrefWidth(ui_px(button_dim, 1.f))
              UI_FontSize(ui_top_font_size()*0.85f)
              // UI_TagF("bad_pop")
            {
              cls_sig = rd_icon_buttonf(RD_IconKind_X, 0, "##close");
            }
            if(ui_clicked(min_sig))
            {
              wm_window_set_minimized(ws->os, 1);
            }
            if(ui_clicked(max_sig))
            {
              wm_window_set_maximized(ws->os, !wm_window_is_maximized(ws->os));
            }
            if(ui_clicked(cls_sig))
            {
              if(ws->order_next != &rd_nil_window_state ||
                 ws->order_prev != &rd_nil_window_state)
              {
                ui_ctx_menu_open(close_ctx_menu_key, cls_sig.box->key, v2f32(0, dim_2f32(cls_sig.box->rect).y));
              }
              else
              {
                rd_cmd(RD_CmdKind_Exit);
              }
            }
            wm_window_push_custom_title_bar_client_area(ws->os, min_sig.box->rect);
            wm_window_push_custom_title_bar_client_area(ws->os, max_sig.box->rect);
            wm_window_push_custom_title_bar_client_area(ws->os, pad_2f32(cls_sig.box->rect, 2.f));
          }
        }
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part bottom bar
    //
    ProfScope("build bottom bar")
    {
      //- rjf: unpack status info
      B32 is_running = d_ctrl_targets_running() && d_ctrl_last_run_frame_idx() < d_frame_index();
      D_Event stop_event = d_ctrl_last_stop_event();
      String8 tag = str8_lit("pop");
      CFG_NodePtrList tasks = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("conversion_task"));
      CFG_NodePtrList long_running_tasks = {0};
      F32 alive_t_rate = 1 - pow_f32(2, (-5.f * rd_state->frame_dt));
      for(CFG_NodePtrNode *n = tasks.first; n != 0; n = n->next)
      {
        CFG_Node *task = n->v;
        F32 task_t = ui_anim(ui_key_from_stringf(ui_key_zero(), "task_anim_%I64u", task->id), 1.f, .rate = alive_t_rate);
        if(task_t > 0.5f)
        {
          cfg_node_ptr_list_push(scratch.arena, &long_running_tasks, task);
        }
      }
      if(rd_state->bind_change_active)
      {
        tag = str8_lit("pop");
      }
      else if(ws->error_t >= 0.01f && ws->error_string_size != 0)
      {
        tag = str8_lit("bad_pop");
      }
      else if(!is_running)
      {
        switch(stop_event.cause)
        {
          default:
          case D_EventCause_Finished:
          {
            tag = str8_lit("good_pop");
          }break;
          case D_EventCause_UserBreakpoint:
          case D_EventCause_InterruptedByException:
          case D_EventCause_InterruptedByTrap:
          case D_EventCause_InterruptedByHalt:
          {
            tag = str8_lit("bad_pop");
          }break;
        }
      }
      
      //- rjf: compute fstrs for status explanation
      DR_FStrList status_fstrs = {0};
      {
        if(rd_state->bind_change_active)
        {
          RD_CmdKindInfo *info = rd_cmd_kind_info_from_string(rd_state->bind_change_cmd_name);
          String8 display_name = rd_display_from_code_name(info->string);
          String8 string = push_str8f(scratch.arena, "Currently rebinding \"%S\"", display_name);
          DR_FStrParams params = {ui_top_font(), ui_top_text_raster_flags(), ui_color_from_name(str8_lit("text")), ui_top_font_size()};
          dr_fstrs_push_new(scratch.arena, &status_fstrs, &params, string);
        }
        else if(ws->error_t >= 0.01f && ws->error_string_size != 0)
        {
          String8 error_string = str8(ws->error_buffer, ws->error_string_size);
          ws->error_t -= rd_state->frame_dt/8.f;
          rd_request_frame();
          ui_set_next_pref_width(ui_children_sum(1));
          UI_CornerRadius(4)
            UI_Row
            UI_PrefWidth(ui_text_dim(10, 1))
            UI_TextAlignment(UI_TextAlign_Center)
          {
            DR_FStrList error_fstrs = rd_fstrs_from_rich_string(scratch.arena, error_string);
            DR_FStrParams params = {ui_top_font(), ui_top_text_raster_flags(), ui_color_from_name(str8_lit("text")), ui_top_font_size()};
            dr_fstrs_push_new(scratch.arena, &status_fstrs, &params, rd_icon_kind_text_table[RD_IconKind_WarningBig],
                              .font = rd_font_from_slot(RD_FontSlot_Icons),
                              .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
            dr_fstrs_push_new(scratch.arena, &status_fstrs, &params, str8_lit("  "));
            dr_fstrs_concat_in_place(&status_fstrs, &error_fstrs);
          }
        }
        else if(is_running)
        {
          DR_FStrParams params = {ui_top_font(), ui_top_text_raster_flags(), ui_color_from_name(str8_lit("text")), ui_top_font_size()};
          dr_fstrs_push_new(scratch.arena, &status_fstrs, &params, rd_icon_kind_text_table[RD_IconKind_Play],
                            .font = rd_font_from_slot(RD_FontSlot_Icons),
                            .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
          dr_fstrs_push_new(scratch.arena, &status_fstrs, &params, d_user_state->last_ctrl_status.size != 0 ? str8f(scratch.arena, "  %S", d_user_state->last_ctrl_status) : s("  Running..."));
          if(long_running_tasks.count != 0)
          {
            String8 string = push_str8f(scratch.arena, "  Loading %I64u debug information file%s...", long_running_tasks.count, long_running_tasks.count == 1 ? "" : "s");
            dr_fstrs_push_new(scratch.arena, &status_fstrs, &params, string);
          }
        }
        else
        {
          status_fstrs = rd_stop_explanation_fstrs_from_ctrl_event(scratch.arena, &stop_event);
        }
      }
      
      //- rjf: build bottom bar
      UI_Flags(UI_BoxFlag_DrawBackground) UI_CornerRadius(0)
        UI_Tag(tag)
        UI_Pane(bottom_bar_rect, str8_lit("###bottom_bar")) UI_WidthFill UI_Row
        UI_Flags(0)
      {
        bottom_bar_box = ui_top_parent()->parent;
        Temp scratch = scratch_begin(0, 0);
        
        // rjf: developer frame-time indicator
        if(DEV_updating_indicator)
        {
          F32 animation_t = pow_f32(sin_f32(rd_state->time_in_seconds/2.f), 2.f);
          ui_spacer(ui_em(0.3f, 1.f));
          ui_spacer(ui_em(1.5f*animation_t, 1.f));
          UI_PrefWidth(ui_text_dim(10, 1)) ui_labelf("*");
          ui_spacer(ui_em(1.5f*(1-animation_t), 1.f));
        }
        
        // rjf: build status
        UI_PrefWidth(ui_text_dim(10, 1))
        {
          ui_spacer(ui_em(1.f, 1.f));
          UI_Box *box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
          ui_box_equip_display_fstrs(box, &status_fstrs);
        }
        
        ui_spacer(ui_pct(1, 0));
        
        // rjf: version
        UI_FontSize(ui_top_font_size()*0.85f)
          UI_PrefWidth(ui_text_dim(10, 1))
          UI_TextAlignment(UI_TextAlign_Center)
        {
          ui_label(str8_lit(BUILD_TITLE_STRING_LITERAL));
        }
        
        // rjf: update available?
        if(rd_state->newer_update_available)
          UI_FontSize(ui_top_font_size()*0.85f)
          UI_PrefWidth(ui_text_dim(10, 1))
          UI_TextAlignment(UI_TextAlign_Center)
        {
          DR_FStrList fstrs = {0};
          ui_set_next_hover_cursor(WM_Cursor_HandPoint);
          UI_Box *label = ui_build_box_from_stringf(UI_BoxFlag_Clickable|UI_BoxFlag_DrawText, "##update");
          UI_Signal sig = ui_signal_from_box(label);
          DR_FStrParams p = {ui_top_font(), ui_top_text_raster_flags(), ui_color_from_name(s("text")), ui_top_font_size()};
          if(ui_key_match(ui_hot_key(), label->key))
          {
            p.underline_thickness = ui_top_font_size()*0.2f;
          }
          dr_fstrs_push_new(scratch.arena, &fstrs, &p, s("Update Available"));
          ui_box_equip_display_fstrs(label, &fstrs);
          if(ui_clicked(sig))
          {
            sh_open_in_browser(s("https://github.com/EpicGames/raddebugger/releases/latest"));
          }
        }
        
        scratch_end(scratch);
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part panel non-leaf UI (drag boundaries, drag/drop sites)
    //
    B32 is_changing_panel_boundaries = 0;
    ProfScope("non-leaf panel UI")
    {
      CFG_PanelNode *panel_tree_root = (panel_tree.zoom_root != &cfg_nil_panel_node) ? panel_tree.zoom_root : panel_tree.root;
      for(CFG_PanelNode *panel = panel_tree_root;
          panel != &cfg_nil_panel_node;
          panel = cfg_panel_node_rec__depth_first_pre(panel_tree_root, panel).next)
      {
        //////////////////////////
        //- rjf: continue on leaf panels
        //
        if(panel->first == &cfg_nil_panel_node)
        {
          continue;
        }
        
        //////////////////////////
        //- rjf: grab info
        //
        Axis2 split_axis = panel->split_axis;
        Rng2F32 panel_rect = cfg_target_rect_from_panel_node(content_rect, panel_tree_root, panel);
        if(panel == panel_tree.zoom_root)
        {
          panel_rect = content_rect;
        }
        
        //////////////////////////
        //- rjf: boundary tab-drag/drop sites
        //
        {
          CFG_Node *drag_view = cfg_node_from_id(rd_state->drag_drop_regs->view);
          if(rd_drag_is_active() && rd_state->drag_drop_regs_slot == RD_RegSlot_View && drag_view != &cfg_nil_node)
          {
            //- rjf: params
            F32 drop_site_major_dim_px = ceil_f32(ui_top_font_size()*7.f);
            F32 drop_site_minor_dim_px = ceil_f32(ui_top_font_size()*5.f);
            F32 corner_radius = ui_top_font_size()*0.5f;
            F32 padding = ceil_f32(ui_top_font_size()*0.5f);
            
            //- rjf: special case - build Y boundary drop sites on root panel
            //
            // (this does not naturally follow from the below algorithm, since the
            // root level panel only splits on X)
            if(panel == panel_tree_root) UI_CornerRadius(corner_radius)
            {
              Vec2F32 panel_rect_center = center_2f32(panel_rect);
              Axis2 axis = axis2_flip(panel_tree_root->split_axis);
              for EachEnumVal(Side, side)
              {
                UI_Key key = ui_key_from_stringf(ui_key_zero(), "root_extra_split_%i", side);
                Rng2F32 site_rect = panel_rect;
                site_rect.p0.v[axis2_flip(axis)] = panel_rect_center.v[axis2_flip(axis)] - drop_site_major_dim_px/2;
                site_rect.p1.v[axis2_flip(axis)] = panel_rect_center.v[axis2_flip(axis)] + drop_site_major_dim_px/2;
                site_rect.p0.v[axis] = panel_rect.v[side].v[axis] - drop_site_minor_dim_px/2;
                site_rect.p1.v[axis] = panel_rect.v[side].v[axis] + drop_site_minor_dim_px/2;
                
                // rjf: build
                UI_Box *site_box = &ui_nil_box;
                {
                  F32 site_open_t = ui_anim(ui_key_from_stringf(key, "open_t"), 1.f, .rate = rd_state->menu_animation_rate);
                  UI_Rect(site_rect) UI_Squish(0.1f-0.1f*site_open_t) UI_Transparency(1-site_open_t)
                  {
                    site_box = ui_build_box_from_key(UI_BoxFlag_DropSite|UI_BoxFlag_DrawHotEffects, key);
                    ui_signal_from_box(site_box);
                  }
                  UI_Box *site_box_viz = &ui_nil_box;
                  UI_Parent(site_box) UI_WidthFill UI_HeightFill
                    UI_Padding(ui_px(padding, 1.f))
                    UI_Column
                    UI_Padding(ui_px(padding, 1.f))
                    UI_GroupKey(key)
                  {
                    ui_set_next_child_layout_axis(axis2_flip(axis));
                    site_box_viz = ui_build_box_from_key(UI_BoxFlag_DrawBackground|
                                                         UI_BoxFlag_DrawBorder|
                                                         UI_BoxFlag_DrawDropShadow|
                                                         UI_BoxFlag_DrawBackgroundBlur|
                                                         UI_BoxFlag_DrawHotEffects, ui_key_zero());
                  }
                  UI_Parent(site_box_viz) UI_WidthFill UI_HeightFill UI_Padding(ui_px(padding, 1.f))
                  {
                    ui_set_next_child_layout_axis(axis);
                    UI_Box *row_or_column = ui_build_box_from_key(0, ui_key_zero()); UI_Parent(row_or_column) UI_Padding(ui_px(padding, 1.f))
                    {
                      ui_build_box_from_key(UI_BoxFlag_DrawBorder, ui_key_zero());
                      ui_spacer(ui_px(padding, 1.f));
                      ui_build_box_from_key(UI_BoxFlag_DrawBorder, ui_key_zero());
                    }
                  }
                }
                
                // rjf: viz
                if(ui_key_match(site_box->key, ui_drop_hot_key()))
                {
                  Rng2F32 future_split_rect_target = site_rect;
                  future_split_rect_target.p0.v[axis] -= drop_site_major_dim_px;
                  future_split_rect_target.p1.v[axis] += drop_site_major_dim_px;
                  future_split_rect_target.p0.v[axis2_flip(axis)] = panel_rect.p0.v[axis2_flip(axis)];
                  future_split_rect_target.p1.v[axis2_flip(axis)] = panel_rect.p1.v[axis2_flip(axis)];
                  future_split_rect_target = pad_2f32(future_split_rect_target, -ui_top_font_size()*2.f);
                  Vec2F32 future_split_rect_target_center = center_2f32(future_split_rect_target);
                  Rng2F32 future_split_rect =
                  {
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v0"), future_split_rect_target.x0, .initial = future_split_rect_target_center.x, .rate = rd_state->menu_animation_rate),
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v1"), future_split_rect_target.y0, .initial = future_split_rect_target_center.y, .rate = rd_state->menu_animation_rate),
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v2"), future_split_rect_target.x1, .initial = future_split_rect_target_center.x, .rate = rd_state->menu_animation_rate),
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v3"), future_split_rect_target.y1, .initial = future_split_rect_target_center.y, .rate = rd_state->menu_animation_rate),
                  };
                  UI_Rect(future_split_rect) UI_TagF("drop_site") UI_CornerRadius(ui_top_font_size()*2.f)
                  {
                    ui_build_box_from_key(UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawBorder, ui_key_zero());
                  }
                }
                
                // rjf: drop
                if(ui_key_match(site_box->key, ui_drop_hot_key()) && rd_drag_drop())
                {
                  Dir2 dir = (axis == Axis2_Y ? (side == Side_Min ? Dir2_Up : Dir2_Down) :
                              axis == Axis2_X ? (side == Side_Min ? Dir2_Left : Dir2_Right) :
                              Dir2_Invalid);
                  if(dir != Dir2_Invalid)
                  {
                    CFG_PanelNode *split_panel = panel;
                    rd_cmd(RD_CmdKind_SplitPanel,
                           .dst_panel  = split_panel->cfg->id,
                           .panel      = rd_state->drag_drop_regs->panel,
                           .view      = rd_state->drag_drop_regs->view,
                           .dir2       = dir);
                  }
                }
              }
            }
            
            //- rjf: iterate all children, build boundary drop sites
            Axis2 split_axis = panel->split_axis;
            UI_CornerRadius(corner_radius) for(CFG_PanelNode *child = panel->first;; child = child->next)
            {
              // rjf: form rect
              Rng2F32 child_rect = cfg_target_rect_from_panel_node_child(panel_rect, panel, child);
              Vec2F32 child_rect_center = center_2f32(child_rect);
              UI_Key key = ui_key_from_stringf(ui_key_zero(), "drop_boundary_%p_%p", panel->cfg, child->cfg);
              Rng2F32 site_rect = r2f32(child_rect_center, child_rect_center);
              site_rect.p0.v[split_axis] = child_rect.p0.v[split_axis] - drop_site_minor_dim_px/2;
              site_rect.p1.v[split_axis] = child_rect.p0.v[split_axis] + drop_site_minor_dim_px/2;
              site_rect.p0.v[axis2_flip(split_axis)] -= drop_site_major_dim_px/2;
              site_rect.p1.v[axis2_flip(split_axis)] += drop_site_major_dim_px/2;
              
              // rjf: build
              UI_Box *site_box = &ui_nil_box;
              {
                F32 site_open_t = ui_anim(ui_key_from_stringf(key, "open_t"), 1.f, .rate = rd_state->menu_animation_rate);
                UI_Rect(site_rect) UI_Squish(0.1f-0.1f*site_open_t) UI_Transparency(1-site_open_t)
                {
                  site_box = ui_build_box_from_key(UI_BoxFlag_DropSite|UI_BoxFlag_DrawHotEffects, key);
                  ui_signal_from_box(site_box);
                }
                UI_Box *site_box_viz = &ui_nil_box;
                UI_Parent(site_box) UI_WidthFill UI_HeightFill
                  UI_Padding(ui_px(padding, 1.f))
                  UI_Column
                  UI_Padding(ui_px(padding, 1.f))
                  UI_GroupKey(key)
                {
                  ui_set_next_child_layout_axis(axis2_flip(split_axis));
                  site_box_viz = ui_build_box_from_key(UI_BoxFlag_DrawBackground|
                                                       UI_BoxFlag_DrawBorder|
                                                       UI_BoxFlag_DrawDropShadow|
                                                       UI_BoxFlag_DrawBackgroundBlur|
                                                       UI_BoxFlag_DrawHotEffects, ui_key_zero());
                }
                UI_Parent(site_box_viz) UI_WidthFill UI_HeightFill UI_Padding(ui_px(padding, 1.f))
                {
                  ui_set_next_child_layout_axis(split_axis);
                  UI_Box *row_or_column = ui_build_box_from_key(0, ui_key_zero()); UI_Parent(row_or_column) UI_Padding(ui_px(padding, 1.f))
                  {
                    ui_build_box_from_key(UI_BoxFlag_DrawBorder, ui_key_zero());
                    ui_spacer(ui_px(padding, 1.f));
                    ui_build_box_from_key(UI_BoxFlag_DrawBorder, ui_key_zero());
                  }
                }
              }
              
              // rjf: viz
              if(ui_key_match(site_box->key, ui_drop_hot_key()))
              {
                Rng2F32 future_split_rect_target = site_rect;
                future_split_rect_target.p0.v[split_axis] -= drop_site_major_dim_px;
                future_split_rect_target.p1.v[split_axis] += drop_site_major_dim_px;
                future_split_rect_target.p0.v[axis2_flip(split_axis)] = child_rect.p0.v[axis2_flip(split_axis)];
                future_split_rect_target.p1.v[axis2_flip(split_axis)] = child_rect.p1.v[axis2_flip(split_axis)];
                future_split_rect_target = pad_2f32(future_split_rect_target, -ui_top_font_size()*2.f);
                Vec2F32 future_split_rect_target_center = center_2f32(future_split_rect_target);
                Rng2F32 future_split_rect =
                {
                  ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v0"), future_split_rect_target.x0, .initial = future_split_rect_target_center.x, .rate = rd_state->menu_animation_rate),
                  ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v1"), future_split_rect_target.y0, .initial = future_split_rect_target_center.y, .rate = rd_state->menu_animation_rate),
                  ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v2"), future_split_rect_target.x1, .initial = future_split_rect_target_center.x, .rate = rd_state->menu_animation_rate),
                  ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v3"), future_split_rect_target.y1, .initial = future_split_rect_target_center.y, .rate = rd_state->menu_animation_rate),
                };
                UI_Rect(future_split_rect) UI_TagF("drop_site") UI_CornerRadius(ui_top_font_size()*2.f)
                {
                  ui_build_box_from_key(UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawBorder, ui_key_zero());
                }
              }
              
              // rjf: drop
              if(ui_key_match(site_box->key, ui_drop_hot_key()) && rd_drag_drop())
              {
                Dir2 dir = (panel->split_axis == Axis2_X ? Dir2_Left : Dir2_Up);
                CFG_PanelNode *split_panel = child;
                if(split_panel == &cfg_nil_panel_node)
                {
                  split_panel = panel->last;
                  dir = (panel->split_axis == Axis2_X ? Dir2_Right : Dir2_Down);
                }
                rd_cmd(RD_CmdKind_SplitPanel,
                       .dst_panel  = split_panel->cfg->id,
                       .panel      = rd_state->drag_drop_regs->panel,
                       .view      = rd_state->drag_drop_regs->view,
                       .dir2       = dir);
              }
              
              // rjf: exit on opl child
              if(child == &cfg_nil_panel_node)
              {
                break;
              }
            }
          }
        }
        
        //////////////////////////
        //- rjf: do UI for drag boundaries between all children
        //
        for(CFG_PanelNode *child = panel->first;
            child != &cfg_nil_panel_node && child->next != &cfg_nil_panel_node;
            child = child->next)
        {
          CFG_PanelNode *min_child = child;
          CFG_PanelNode *max_child = min_child->next;
          Rng2F32 min_child_rect = cfg_target_rect_from_panel_node_child(panel_rect, panel, min_child);
          Rng2F32 max_child_rect = cfg_target_rect_from_panel_node_child(panel_rect, panel, max_child);
          Rng2F32 boundary_rect = {0};
          {
            boundary_rect.p0.v[split_axis] = min_child_rect.p1.v[split_axis] - ui_top_font_size()/3;
            boundary_rect.p1.v[split_axis] = max_child_rect.p0.v[split_axis] + ui_top_font_size()/3;
            boundary_rect.p0.v[axis2_flip(split_axis)] = panel_rect.p0.v[axis2_flip(split_axis)];
            boundary_rect.p1.v[axis2_flip(split_axis)] = panel_rect.p1.v[axis2_flip(split_axis)];
          }
          
          UI_Rect(boundary_rect)
          {
            ui_set_next_hover_cursor(split_axis == Axis2_X ? WM_Cursor_LeftRight : WM_Cursor_UpDown);
            UI_Box *box = ui_build_box_from_stringf(UI_BoxFlag_Clickable, "###%p_%p", min_child->cfg, max_child->cfg);
            UI_Signal sig = ui_signal_from_box(box);
            if(ui_double_clicked(sig))
            {
              ui_kill_action();
              F32 sum_pct = min_child->pct_of_parent + max_child->pct_of_parent;
              min_child->pct_of_parent = 0.5f * sum_pct;
              max_child->pct_of_parent = 0.5f * sum_pct;
              cfg_node_equip_stringf(rd_state->cfg, min_child->cfg, "%f", min_child->pct_of_parent);
              cfg_node_equip_stringf(rd_state->cfg, max_child->cfg, "%f", max_child->pct_of_parent);
            }
            else if(ui_pressed(sig))
            {
              Vec2F32 v = {min_child->pct_of_parent, max_child->pct_of_parent};
              ui_store_drag_struct(&v);
            }
            else if(ui_dragging(sig))
            {
              Vec2F32 v = *ui_get_drag_struct(Vec2F32);
              Vec2F32 mouse_delta      = ui_drag_delta();
              F32 total_size           = dim_2f32(panel_rect).v[split_axis];
              F32 min_pct__before      = v.v[0];
              F32 min_pixels__before   = min_pct__before * total_size;
              F32 min_pixels__after    = min_pixels__before + mouse_delta.v[split_axis];
              if(min_pixels__after < 50.f)
              {
                min_pixels__after = 50.f;
              }
              F32 min_pct__after       = min_pixels__after / total_size;
              F32 pct_delta            = min_pct__after - min_pct__before;
              F32 max_pct__before      = v.v[1];
              F32 max_pct__after       = max_pct__before - pct_delta;
              F32 max_pixels__after    = max_pct__after * total_size;
              if(max_pixels__after < 50.f)
              {
                max_pixels__after = 50.f;
                max_pct__after = max_pixels__after / total_size;
                pct_delta = -(max_pct__after - max_pct__before);
                min_pct__after = min_pct__before + pct_delta;
              }
              min_child->pct_of_parent = min_pct__after;
              max_child->pct_of_parent = max_pct__after;
              cfg_node_equip_stringf(rd_state->cfg, min_child->cfg, "%f", min_pct__after);
              cfg_node_equip_stringf(rd_state->cfg, max_child->cfg, "%f", max_pct__after);
              is_changing_panel_boundaries = 1;
            }
          }
        }
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part animate panels
    //
    {
      B32 window_is_resizing = (ws->last_window_rect.x1 != window_rect.x1 ||
                                ws->last_window_rect.y1 != window_rect.y1);
      Vec2F32 content_rect_dim = dim_2f32(content_rect);
      if(content_rect_dim.x > 0 && content_rect_dim.y > 0)
      {
        for(CFG_PanelNode *panel = panel_tree.root;
            panel != &cfg_nil_panel_node;
            panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
        {
          B32 is_in_zoom = 0;
          for(CFG_PanelNode *p = panel; p != &cfg_nil_panel_node; p = p->parent)
          {
            if(p == panel_tree.zoom_root)
            {
              is_in_zoom = 1;
              break;
            }
          }
          Rng2F32 target_rect_px = cfg_target_rect_from_panel_node(content_rect, is_in_zoom ? panel_tree.zoom_root : panel_tree.root, panel);
          if(panel == panel_tree.zoom_root)
          {
            target_rect_px = content_rect;
          }
          Rng2F32 target_rect_pct = r2f32p(target_rect_px.x0/content_rect_dim.x,
                                           target_rect_px.y0/content_rect_dim.y,
                                           target_rect_px.x1/content_rect_dim.x,
                                           target_rect_px.y1/content_rect_dim.y);
          B32 reset = (window_is_resizing || ws->window_layout_reset || ws->frames_alive < 5 || is_changing_panel_boundaries);
          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x0", panel->cfg), target_rect_pct.x0, .initial = target_rect_pct.x0, .reset = reset, .rate = rd_state->menu_animation_rate);
          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y0", panel->cfg), target_rect_pct.y0, .initial = target_rect_pct.y0, .reset = reset, .rate = rd_state->menu_animation_rate);
          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x1", panel->cfg), target_rect_pct.x1, .initial = target_rect_pct.x1, .reset = reset, .rate = rd_state->menu_animation_rate);
          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y1", panel->cfg), target_rect_pct.y1, .initial = target_rect_pct.y1, .reset = reset, .rate = rd_state->menu_animation_rate);
        }
      }
      ws->window_layout_reset = 0;
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part panel leaf UI
    //
    if(content_rect.x1 > content_rect.x0 && content_rect.y1 > content_rect.y0)
    {
      B32 any_disasm_open = 0;
      if(ws->panel_hoist_cfg_id != panel_tree.zoom_root->cfg->id && panel_tree.zoom_root->cfg->id != 0)
      {
        ws->panel_hoist_cfg_id = panel_tree.zoom_root->cfg->id;
      }
      CFG_PanelNode *front_panel = cfg_panel_node_from_tree_cfg(panel_tree.root, cfg_node_from_id(ws->panel_hoist_cfg_id));
      CFG_PanelNode *panel_trees[] = {front_panel, panel_tree.root};
      F32 panel_zoom_t = ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_zoom_t"), (F32)(panel_tree.zoom_root != &cfg_nil_panel_node), .initial = (F32)(panel_tree.zoom_root != &cfg_nil_panel_node));
      ProfScope("leaf panel UI")
        for EachElement(panel_tree_idx, panel_trees)
        for(CFG_PanelNode *panel = panel_trees[panel_tree_idx];
            panel != &cfg_nil_panel_node;
            panel = cfg_panel_node_rec__depth_first_pre(panel_trees[panel_tree_idx], panel).next)
      {
        if(panel_trees[panel_tree_idx] != front_panel && panel == front_panel)
        {
          continue;
        }
        B32 panel_is_focused = (window_is_focused &&
                                !rd_state->popup_active &&
                                !ws->menu_bar_focused &&
                                !query_is_open &&
                                !ui_any_ctx_menu_is_open() &&
                                !ws->hover_eval_focused &&
                                panel_tree.focused == panel);
        CFG_Node *selected_tab = panel->selected_tab;
        RD_ViewState *selected_tab_view_state = rd_view_state_from_cfg(selected_tab);
        if(str8_match(selected_tab->string, s("disasm"), 0))
        {
          any_disasm_open = 1;
        }
        ProfScope("leaf panel UI work - %.*s: %.*s", str8_varg(selected_tab->string), str8_varg(rd_expr_from_cfg(selected_tab)))
          UI_Focus(panel_is_focused ? UI_FocusKind_Null : UI_FocusKind_Off)
          UI_Transparency(panel_trees[panel_tree_idx] != front_panel ? panel_zoom_t : 0)
        {
          //////////////////////////
          //- rjf: calculate UI rectangles
          //
          Vec2F32 content_rect_dim = dim_2f32(content_rect);
          B32 is_in_zoom = 0;
          for(CFG_PanelNode *p = panel; p != &cfg_nil_panel_node; p = p->parent)
          {
            if(p == panel_tree.zoom_root)
            {
              is_in_zoom = 1;
              break;
            }
          }
          Rng2F32 target_rect_px = cfg_target_rect_from_panel_node(content_rect, is_in_zoom ? panel_tree.zoom_root : panel_tree.root, panel);
          if(panel == panel_tree.zoom_root)
          {
            target_rect_px = content_rect;
          }
          Rng2F32 target_rect_pct = r2f32p(target_rect_px.x0 / content_rect_dim.x,
                                           target_rect_px.y0 / content_rect_dim.y,
                                           target_rect_px.x1 / content_rect_dim.x,
                                           target_rect_px.y1 / content_rect_dim.y);
          Rng2F32 panel_rect_pct = r2f32p(ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x0", panel->cfg), target_rect_pct.x0, .initial = target_rect_pct.x0, .rate = rd_state->menu_animation_rate),
                                          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y0", panel->cfg), target_rect_pct.y0, .initial = target_rect_pct.y0, .rate = rd_state->menu_animation_rate),
                                          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x1", panel->cfg), target_rect_pct.x1, .initial = target_rect_pct.x1, .rate = rd_state->menu_animation_rate),
                                          ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y1", panel->cfg), target_rect_pct.y1, .initial = target_rect_pct.y1, .rate = rd_state->menu_animation_rate));
          Rng2F32 panel_rect = r2f32p(panel_rect_pct.x0*content_rect_dim.x,
                                      panel_rect_pct.y0*content_rect_dim.y,
                                      panel_rect_pct.x1*content_rect_dim.x,
                                      panel_rect_pct.y1*content_rect_dim.y);
          panel_rect = pad_2f32(panel_rect, floor_f32(-ui_top_font_size()*0.25f));
          panel_rect = r2f32p(round_f32(panel_rect.x0), round_f32(panel_rect.y0), round_f32(panel_rect.x1), round_f32(panel_rect.y1));
          F32 tab_bar_rheight = floor_f32(ui_top_font_size()*3.5f);
          F32 tab_bar_vheight = floor_f32(ui_top_font_size()*rd_setting_f32_from_name(str8_lit("tab_height")));
          F32 tab_bar_rv_diff = tab_bar_rheight - tab_bar_vheight;
          F32 tab_spacing = floor_f32(ui_top_font_size()*0.4f);
          Rng2F32 tab_bar_rect = r2f32p(panel_rect.x0, panel_rect.y0, panel_rect.x1, panel_rect.y0 + tab_bar_vheight);
          Rng2F32 content_rect = r2f32p(panel_rect.x0, panel_rect.y0+tab_bar_vheight, panel_rect.x1, panel_rect.y1);
          if(panel->tab_side == Side_Max)
          {
            tab_bar_rect.y0 = panel_rect.y1 - tab_bar_vheight;
            tab_bar_rect.y1 = panel_rect.y1;
            content_rect.y0 = panel_rect.y0;
            content_rect.y1 = panel_rect.y1 - tab_bar_vheight;
          }
          tab_bar_rect = intersect_2f32(tab_bar_rect, panel_rect);
          content_rect = intersect_2f32(content_rect, panel_rect);
          
          //////////////////////////
          //- rjf: for non-leaf panels with focus (subtree selection) -> draw border for all children
          //
          if(panel->first != &cfg_nil_panel_node && panel == panel_tree.focused) UI_Rect(pad_2f32(panel_rect, ui_top_font_size()*0.2f)) UI_Focus(UI_FocusKind_On)
          {
            ui_build_box_from_stringf(UI_BoxFlag_Clickable|UI_BoxFlag_DisableFocusOverlay, "###");
          }
          
          //////////////////////////
          //- rjf: decide to skip this panel (e.g. if it non-leaf, or is too small)
          //
          B32 build_panel = ((panel->first == &cfg_nil_panel_node) && content_rect.x1 > content_rect.x0 && content_rect.y1 > content_rect.y0 && ui_top_transparency() < 0.99f);
          
          //////////////////////////
          //- rjf: build combined split+movetab drag/drop sites
          //
          if(build_panel)
          {
            CFG_Node *view = cfg_node_from_id(rd_state->drag_drop_regs->view);
            if(rd_drag_is_active() && rd_state->drag_drop_regs_slot == RD_RegSlot_View && view != &cfg_nil_node && contains_2f32(panel_rect, ui_mouse()) && ui_key_match(ui_drop_hot_key(), ui_key_zero()))
            {
              F32 drop_site_dim_px = ceil_f32(ui_top_font_size()*7.f);
              drop_site_dim_px = Min(drop_site_dim_px, dim_2f32(panel_rect).v[panel->split_axis]/4.f);
              drop_site_dim_px = Max(drop_site_dim_px, ceil_f32(ui_top_font_size()*3.f));
              Vec2F32 drop_site_half_dim = v2f32(drop_site_dim_px/2, drop_site_dim_px/2);
              Vec2F32 panel_center = center_2f32(panel_rect);
              F32 corner_radius = ui_top_font_size()*0.5f;
              F32 padding = ceil_f32(ui_top_font_size()*0.5f);
              struct
              {
                UI_Key key;
                Dir2 split_dir;
                Rng2F32 rect;
              }
              sites[] =
              {
                {
                  ui_key_from_stringf(ui_key_zero(), "drop_split_center_%p", panel->cfg),
                  Dir2_Invalid,
                  r2f32(sub_2f32(panel_center, drop_site_half_dim),
                        add_2f32(panel_center, drop_site_half_dim))
                },
                {
                  ui_key_from_stringf(ui_key_zero(), "drop_split_up_%p", panel->cfg),
                  Dir2_Up,
                  r2f32p(panel_center.x-drop_site_half_dim.x,
                         panel_center.y-drop_site_half_dim.y - drop_site_half_dim.y*2,
                         panel_center.x+drop_site_half_dim.x,
                         panel_center.y+drop_site_half_dim.y - drop_site_half_dim.y*2),
                },
                {
                  ui_key_from_stringf(ui_key_zero(), "drop_split_down_%p", panel->cfg),
                  Dir2_Down,
                  r2f32p(panel_center.x-drop_site_half_dim.x,
                         panel_center.y-drop_site_half_dim.y + drop_site_half_dim.y*2,
                         panel_center.x+drop_site_half_dim.x,
                         panel_center.y+drop_site_half_dim.y + drop_site_half_dim.y*2),
                },
                {
                  ui_key_from_stringf(ui_key_zero(), "drop_split_left_%p", panel->cfg),
                  Dir2_Left,
                  r2f32p(panel_center.x-drop_site_half_dim.x - drop_site_half_dim.x*2,
                         panel_center.y-drop_site_half_dim.y,
                         panel_center.x+drop_site_half_dim.x - drop_site_half_dim.x*2,
                         panel_center.y+drop_site_half_dim.y),
                },
                {
                  ui_key_from_stringf(ui_key_zero(), "drop_split_right_%p", panel->cfg),
                  Dir2_Right,
                  r2f32p(panel_center.x-drop_site_half_dim.x + drop_site_half_dim.x*2,
                         panel_center.y-drop_site_half_dim.y,
                         panel_center.x+drop_site_half_dim.x + drop_site_half_dim.x*2,
                         panel_center.y+drop_site_half_dim.y),
                },
              };
              UI_CornerRadius(corner_radius)
                for(U64 idx = 0; idx < ArrayCount(sites); idx += 1)
              {
                UI_Key key = sites[idx].key;
                Dir2 dir = sites[idx].split_dir;
                Rng2F32 rect = sites[idx].rect;
                Axis2 split_axis = axis2_from_dir2(dir);
                Side split_side = side_from_dir2(dir);
                if(dir != Dir2_Invalid && split_axis == panel->parent->split_axis)
                {
                  continue;
                }
                UI_Box *site_box = &ui_nil_box;
                {
                  F32 site_open_t = ui_anim(ui_key_from_stringf(key, "open_t"), 1.f, .rate = rd_state->menu_animation_rate);
                  UI_Rect(rect) UI_Squish(0.1f-0.1f*site_open_t) UI_Transparency(1-site_open_t)
                  {
                    site_box = ui_build_box_from_key(UI_BoxFlag_DropSite|UI_BoxFlag_DrawHotEffects, key);
                    ui_signal_from_box(site_box);
                  }
                  UI_Box *site_box_viz = &ui_nil_box;
                  UI_GroupKey(key)
                    UI_Parent(site_box) UI_WidthFill UI_HeightFill
                    UI_Padding(ui_px(padding, 1.f))
                    UI_Column
                    UI_Padding(ui_px(padding, 1.f))
                  {
                    ui_set_next_child_layout_axis(axis2_flip(split_axis));
                    site_box_viz = ui_build_box_from_key(UI_BoxFlag_DrawBackground|
                                                         UI_BoxFlag_DrawBorder|
                                                         UI_BoxFlag_DrawDropShadow|
                                                         UI_BoxFlag_DrawBackgroundBlur|
                                                         UI_BoxFlag_DrawHotEffects, ui_key_zero());
                  }
                  if(dir != Dir2_Invalid)
                  {
                    UI_Parent(site_box_viz) UI_WidthFill UI_HeightFill UI_Padding(ui_px(padding, 1.f))
                    {
                      ui_set_next_child_layout_axis(split_axis);
                      UI_Box *row_or_column = ui_build_box_from_key(0, ui_key_zero());
                      UI_Parent(row_or_column) UI_Padding(ui_px(padding, 1.f)) UI_TagF("drop_site")
                      {
                        if(split_side == Side_Min) { ui_set_next_flags(UI_BoxFlag_DrawBackground); }
                        ui_build_box_from_key(UI_BoxFlag_DrawBorder, ui_key_zero());
                        ui_spacer(ui_px(padding, 1.f));
                        if(split_side == Side_Max) { ui_set_next_flags(UI_BoxFlag_DrawBackground); }
                        ui_build_box_from_key(UI_BoxFlag_DrawBorder, ui_key_zero());
                      }
                    }
                  }
                  else
                  {
                    UI_Parent(site_box_viz) UI_WidthFill UI_HeightFill UI_Padding(ui_px(padding, 1.f))
                    {
                      ui_set_next_child_layout_axis(split_axis);
                      UI_Box *row_or_column = ui_build_box_from_key(0, ui_key_zero());
                      UI_Parent(row_or_column) UI_Padding(ui_px(padding, 1.f)) UI_TagF("drop_site")
                      {
                        ui_build_box_from_key(UI_BoxFlag_DrawBorder|UI_BoxFlag_DrawBackground, ui_key_zero());
                      }
                    }
                  }
                }
                if(ui_key_match(site_box->key, ui_drop_hot_key()) && rd_drag_drop())
                {
                  if(dir != Dir2_Invalid)
                  {
                    rd_cmd(RD_CmdKind_SplitPanel,
                           .dst_panel = panel->cfg->id,
                           .panel = rd_state->drag_drop_regs->panel,
                           .view = rd_state->drag_drop_regs->view,
                           .dir2 = dir);
                  }
                  else
                  {
                    rd_cmd(RD_CmdKind_MoveView,
                           .dst_panel = panel->cfg->id,
                           .panel = rd_state->drag_drop_regs->panel,
                           .view = rd_state->drag_drop_regs->view,
                           .prev_tab = cfg_node_ptr_list_last(&panel->tabs)->id);
                  }
                }
              }
              for(U64 idx = 0; idx < ArrayCount(sites); idx += 1)
              {
                B32 is_drop_hot = ui_key_match(ui_drop_hot_key(), sites[idx].key);
                if(is_drop_hot)
                {
                  Axis2 split_axis = axis2_from_dir2(sites[idx].split_dir);
                  Side split_side = side_from_dir2(sites[idx].split_dir);
                  Rng2F32 future_split_rect_target = panel_rect;
                  if(sites[idx].split_dir != Dir2_Invalid)
                  {
                    Vec2F32 panel_center = center_2f32(panel_rect);
                    future_split_rect_target.v[side_flip(split_side)].v[split_axis] = panel_center.v[split_axis];
                  }
                  future_split_rect_target = pad_2f32(future_split_rect_target, -ui_top_font_size()*2.f);
                  Vec2F32 future_split_rect_target_center = center_2f32(future_split_rect_target);
                  Rng2F32 future_split_rect =
                  {
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v0"), future_split_rect_target.x0, .initial = future_split_rect_target_center.x, .rate = rd_state->menu_animation_rate),
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v1"), future_split_rect_target.y0, .initial = future_split_rect_target_center.y, .rate = rd_state->menu_animation_rate),
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v2"), future_split_rect_target.x1, .initial = future_split_rect_target_center.x, .rate = rd_state->menu_animation_rate),
                    ui_anim(ui_key_from_stringf(ui_key_zero(), "drop_site_v3"), future_split_rect_target.y1, .initial = future_split_rect_target_center.y, .rate = rd_state->menu_animation_rate),
                  };
                  UI_Rect(future_split_rect) UI_TagF("drop_site") UI_CornerRadius(ui_top_font_size()*2.f)
                  {
                    ui_build_box_from_key(UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawBorder, ui_key_zero());
                  }
                }
              }
            }
          }
          
          //////////////////////////
          //- rjf: build catch-all panel drop-site
          //
          UI_Key catchall_drop_site_key = ui_key_from_stringf(ui_key_zero(), "catchall_drop_site_%p", panel->cfg);
          if(build_panel && rd_drag_is_active() && rd_state->drag_drop_regs_slot == RD_RegSlot_View) UI_Rect(panel_rect)
          {
            UI_Box *catchall_drop_site = ui_build_box_from_key(UI_BoxFlag_DropSite, catchall_drop_site_key);
            ui_signal_from_box(catchall_drop_site);
          }
          
          //////////////////////////
          //- rjf: panel not selected? -> darken
          //
          if(build_panel) if(panel != panel_tree.focused)
          {
            UI_Rect(content_rect) UI_TagF("inactive")
              ui_build_box_from_key(UI_BoxFlag_DrawBackground, ui_key_zero());
          }
          
          //////////////////////////
          //- rjf: determine how much this panel is occluding others
          //
          B32 is_occluding = 0;
          if(panel_trees[panel_tree_idx] == front_panel && !ws->mica_enabled)
          {
            is_occluding = (abs_f32(panel_rect.x0 - target_rect_px.x0) > 2 ||
                            abs_f32(panel_rect.y0 - target_rect_px.y0) > 2);
          }
          
          //////////////////////////
          //- rjf: build panel container box
          //
          UI_Box *panel_box = &ui_nil_box;
          if(build_panel) UI_Rect(content_rect) UI_ChildLayoutAxis(Axis2_Y) UI_CornerRadius(0) UI_Focus(UI_FocusKind_On)
          {
            UI_Key panel_key = ui_key_from_stringf(ui_key_zero(), "panel_box_%p", panel->cfg);
            panel_box = ui_build_box_from_key(UI_BoxFlag_MouseClickable|
                                              UI_BoxFlag_Clip|
                                              UI_BoxFlag_DrawBorder|
                                              UI_BoxFlag_DisableFocusOverlay|
                                              (is_occluding*UI_BoxFlag_DrawBackground)|
                                              ((panel_tree.focused != panel)*UI_BoxFlag_DisableFocusBorder),
                                              panel_key);
          }
          
          //////////////////////////
          //- rjf: loading animation for stable view
          //
          UI_Box *loading_overlay_container = &ui_nil_box;
          if(build_panel) UI_Parent(panel_box) UI_WidthFill UI_HeightFill
          {
            loading_overlay_container = ui_build_box_from_key(UI_BoxFlag_Floating, ui_key_zero());
          }
          
          //////////////////////////
          //- rjf: build selected tab view
          //
          if(build_panel)
            UI_Parent(panel_box)
            UI_Focus(panel_is_focused ? UI_FocusKind_Null : UI_FocusKind_Off)
            UI_WidthFill
          {
            //- rjf: push interaction registers, fill with per-view states
            rd_push_regs(.panel = panel->cfg->id,
                         .tab = selected_tab->id,
                         .view = selected_tab->id);
            {
              String8 view_expr = rd_expr_from_cfg(selected_tab);
              String8 view_file_path = rd_file_path_from_eval_string(rd_frame_arena(), view_expr);
              // NOTE(rjf): we want to only fill out this view's file path slot if it
              // evaluates one - this way, a view can use the slot to know the selected
              // file path (if there is one). this is useful when pushing commandas which
              // apply to a cursor, for example.
              if(view_file_path.size != 0)
              {
                rd_regs()->file_path = view_file_path;
              }
            }
            
            //- rjf: visualizers -> accept expression drops
            UI_Box *view_drop_site = &ui_nil_box;
            {
              RD_ViewUIRule *view_ui_rule = rd_view_ui_rule_from_string(selected_tab->string);
              if(view_ui_rule != &rd_nil_view_ui_rule && rd_drag_is_active() && rd_state->drag_drop_regs_slot == RD_RegSlot_Expr &&
                 !str8_match(selected_tab->string, str8_lit("text"), 0) &&
                 !str8_match(selected_tab->string, str8_lit("disasm"), 0))
              {
                UI_FixedSize(dim_2f32(content_rect))
                  view_drop_site = ui_build_box_from_stringf(UI_BoxFlag_DropSite|UI_BoxFlag_Floating, "drop_site_%I64x", selected_tab->id);
              }
            }
            
            //- rjf: build view container
            UI_Box *view_container_box = &ui_nil_box;
            UI_FixedWidth(dim_2f32(content_rect).x)
              UI_FixedHeight(dim_2f32(content_rect).y)
              UI_ChildLayoutAxis(Axis2_Y)
            {
              view_container_box = ui_build_box_from_key(0, ui_key_zero());
            }
            
            //- rjf: build empty view
            UI_Parent(view_container_box) if(selected_tab == &cfg_nil_node && panel->parent != &cfg_nil_panel_node)
            {
              ui_set_next_flags(UI_BoxFlag_DefaultFocusNav);
              UI_Focus(UI_FocusKind_On) UI_WidthFill UI_HeightFill UI_NamedColumn(str8_lit("empty_view")) UI_TagF("weak")
                UI_Padding(ui_pct(1, 0)) UI_Focus(UI_FocusKind_Null)
              {
                UI_PrefHeight(ui_em(3.f, 1.f))
                  UI_Row
                  UI_Padding(ui_pct(1, 0))
                  UI_TextAlignment(UI_TextAlign_Center)
                  UI_PrefWidth(ui_em(15.f, 1.f))
                  UI_CornerRadius(ui_top_font_size()/2.f)
                  UI_TagF("bad_pop")
                {
                  if(ui_clicked(rd_icon_buttonf(RD_IconKind_X, 0, "Close Panel")))
                  {
                    rd_cmd(RD_CmdKind_ClosePanel);
                  }
                }
              }
            }
            
            //- rjf: build tab view
            UI_Parent(view_container_box) if(selected_tab != &cfg_nil_node) ProfScope("build tab view")
            {
              rd_view_ui(content_rect);
            }
            
            //- rjf: accept expression drops
            if(view_drop_site != &ui_nil_box)
            {
              UI_Signal sig = ui_signal_from_box(view_drop_site);
              if(ui_key_match(view_drop_site->key, ui_drop_hot_key()))
              {
                UI_Parent(view_drop_site) UI_WidthFill UI_HeightFill UI_TagF("drop_site")
                {
                  ui_build_box_from_key(UI_BoxFlag_DrawBackground|UI_BoxFlag_DrawBorder, ui_key_zero());
                }
                if(rd_drag_drop())
                {
                  rd_store_view_expr_string(rd_state->drag_drop_regs->expr);
                }
              }
            }
            
            //- rjf: pop interaction registers; commit if this is the selected view
            RD_Regs *view_regs = rd_pop_regs();
            if(panel_tree.focused == panel)
            {
              MemoryCopyStruct(rd_regs(), view_regs);
            }
          }
          
          ////////////////////////
          //- rjf: loading? -> fill loading overlay container
          //
          if(build_panel)
          {
            F32 selected_tab_loading_t = selected_tab_view_state->loading_t;
            if(selected_tab_loading_t > 0.01f) UI_Parent(loading_overlay_container)
            {
              rd_loading_overlay(panel_rect, selected_tab_loading_t, selected_tab_view_state->loading_progress_v, selected_tab_view_state->loading_progress_v_target);
            }
          }
          
          //////////////////////////
          //- rjf: consume panel fallthrough interaction events
          //
          if(build_panel)
          {
            UI_Signal panel_sig = ui_signal_from_box(panel_box);
            if(ui_pressed(panel_sig))
            {
              rd_cmd(RD_CmdKind_FocusPanel, .panel = panel->cfg->id);
            }
          }
          
          //////////////////////////
          //- rjf: build zoom button
          //
          if(panel_is_focused)
          {
            UI_TextAlignment(UI_TextAlign_Center)
              UI_TagF(".")
            {
              ui_set_next_child_layout_axis(Axis2_Y);
              UI_Box *container = &ui_nil_box;
              UI_Rect(r2f32p(tab_bar_rect.x1 - tab_bar_vheight, tab_bar_rect.y0, tab_bar_rect.x1, tab_bar_rect.y1))
              {
                container = ui_build_box_from_stringf(0, "###zoom_panel");
              }
              UI_Parent(container)
              {
                if(panel->tab_side == Side_Max)
                {
                  ui_spacer(ui_px(tab_bar_rv_diff-1.f, 1.f));
                }
                else
                {
                  ui_spacer(ui_px(1.f, 1.f));
                }
                {
                  UI_Box *zoom_box = &ui_nil_box;
                  RD_Font(RD_FontSlot_Icons)
                    UI_CornerRadius((tab_bar_vheight - tab_bar_vheight/4.f) / 3.f)
                    UI_VisualMargin(tab_bar_vheight/5.f)
                    UI_TagF("implicit")
                    UI_TagF("weak")
                    UI_FontSize(ui_top_font_size()*0.65f)
                  {
                    zoom_box = ui_build_box_from_stringf(UI_BoxFlag_DrawText|
                                                         UI_BoxFlag_DrawBorder|
                                                         UI_BoxFlag_DrawBackground|
                                                         UI_BoxFlag_DrawHotEffects|
                                                         UI_BoxFlag_DrawActiveEffects|
                                                         UI_BoxFlag_Clickable|
                                                         UI_BoxFlag_DisableTextTrunc,
                                                         "%S##zoom_panel_button_%p",
                                                         rd_icon_kind_text_table[panel_tree.zoom_root == panel ? RD_IconKind_WindowRestore : RD_IconKind_Window],
                                                         panel->cfg);
                  }
                  UI_Signal sig = ui_signal_from_box(zoom_box);
                  if(ui_pressed(sig))
                  {
                    rd_cmd(RD_CmdKind_ToggleZoomPanel, .panel = panel->cfg->id);
                  }
                  if(ui_hovering(sig)) UI_Tooltip
                  {
                    ui_state->tooltip_anchor_key = zoom_box->key;
                    ui_set_next_pref_width(ui_children_sum(1));
                    UI_Row
                    {
                      ui_labelf("Toggle Zoom Panel");
                      rd_cmd_binding_buttons(rd_cmd_kind_info_table[RD_CmdKind_ToggleZoomPanel].string, s(""), 1, RD_CmdBindingButtonFlag_NoEdit);
                    }
                  }
                }
              }
            }
          }
          
          //////////////////////////
          //- rjf: compute tab build tasks
          //
          typedef struct TabTask TabTask;
          struct TabTask
          {
            TabTask *next;
            CFG_Node *tab;
            DR_FStrList fstrs;
            F32 tab_width;
          };
          TabTask *first_tab_task = 0;
          TabTask *last_tab_task = 0;
          U64 tab_task_count = 0;
          F32 tab_close_width_px = ui_top_font_size()*2.5f;
          F32 max_tab_width_px = ui_top_font_size()*20.f;
          UI_TagF("tab")
          {
            B32 reset = (ws->window_layout_reset || ws->frames_alive < 5 || is_changing_panel_boundaries);
            for(CFG_NodePtrNode *n = panel->tabs.first; n != 0; n = n->next)
            {
              CFG_Node *tab = n->v;
              if(rd_cfg_is_project_filtered(tab))
              {
                continue;
              }
              UI_TagF(tab != panel->selected_tab ? "inactive" : "")
              {
                DR_FStrList tab_title_fstrs = rd_title_fstrs_from_cfg(scratch.arena, tab, 0);
                F32 tab_width_target = dr_dim_from_fstrs(ui_top_tab_size(), &tab_title_fstrs).x + tab_close_width_px + ui_top_font_size()*1.f;
                B32 tab_is_selected = (tab == panel->selected_tab);
                if(tab_is_selected && panel_tree.focused == panel)
                {
                  tab_width_target += tab_close_width_px;
                }
                tab_width_target = Min(max_tab_width_px, tab_width_target);
                F32 tab_width = floor_f32(ui_anim(ui_key_from_stringf(ui_key_zero(), "tab_width_%p", tab), tab_width_target, .initial = reset ? tab_width_target : 0, .rate = rd_state->menu_animation_rate));
                if(build_panel)
                {
                  TabTask *t = push_array(scratch.arena, TabTask, 1);
                  t->tab = tab;
                  t->fstrs = tab_title_fstrs;
                  t->tab_width = tab_width;
                  SLLQueuePush(first_tab_task, last_tab_task, t);
                  tab_task_count += 1;
                }
              }
            }
          }
          
          //////////////////////////
          //- rjf: build tab bar container
          //
          UI_Box *tab_bar_box = &ui_nil_box;
          if(build_panel) UI_CornerRadius(0) UI_Rect(tab_bar_rect)
          {
            tab_bar_box = ui_build_box_from_stringf(UI_BoxFlag_Clip|
                                                    UI_BoxFlag_AllowOverflowY|
                                                    UI_BoxFlag_ViewClampX|
                                                    UI_BoxFlag_ViewScrollX|
                                                    UI_BoxFlag_Clickable,
                                                    "tab_bar_%p", panel->cfg);
            if(panel->tab_side == Side_Max)
            {
              tab_bar_box->view_off.y = tab_bar_box->view_off_target.y = (tab_bar_rheight - tab_bar_vheight);
            }
            else
            {
              tab_bar_box->view_off.y = tab_bar_box->view_off_target.y = 0;
            }
          }
          
          //////////////////////////
          //- rjf: determine tab drop site
          //
          B32 tab_drop_is_active = rd_drag_is_active() && ui_key_match(ui_drop_hot_key(), catchall_drop_site_key);
          CFG_Node *tab_drop_prev = &cfg_nil_node;
          if(build_panel)
          {
            F32 best_prev_distance_px = 1000000.f;
            TabTask start_boundary_tab_task = {first_tab_task, &cfg_nil_node};
            F32 off = 0;
            for(TabTask *task = &start_boundary_tab_task; task != 0; task = task->next)
            {
              off += task->tab_width;
              Vec2F32 anchor_pt = v2f32(tab_bar_box->rect.x0 + off, tab_bar_box->rect.y1);
              F32 distance = length_2f32(sub_2f32(ui_mouse(), anchor_pt));
              if(distance < best_prev_distance_px)
              {
                best_prev_distance_px = distance;
                tab_drop_prev = task->tab;
              }
            }
          }
          
          //////////////////////////
          //- rjf: turn off drop visualization if this drag would be a no-op
          //
          if(tab_drop_is_active && rd_state->drag_drop_regs->panel == panel->cfg->id)
          {
            TabTask start_boundary_tab_task = {first_tab_task, &cfg_nil_node};
            if(tab_drop_prev->id == rd_state->drag_drop_regs->view)
            {
              tab_drop_is_active = 0;
            }
            if(tab_drop_is_active) for(TabTask *t = &start_boundary_tab_task; t != 0; t = t->next)
            {
              if(t->tab == tab_drop_prev && t->next != 0 && t->next->tab->id == rd_state->drag_drop_regs->view)
              {
                tab_drop_is_active = 0;
                break;
              }
            }
          }
          
          //////////////////////////
          //- rjf: build tab bar contents
          //
          if(build_panel) UI_Focus(UI_FocusKind_Off) UI_Parent(tab_bar_box) UI_Padding(ui_em(0.5f, 1.f)) UI_PrefHeight(ui_pct(1, 0)) UI_TagF("tab")
          {
            F32 corner_radius = ui_top_font_size()*0.6f;
            TabTask start_boundary_tab_task = {first_tab_task, &cfg_nil_node};
            UI_CornerRadius00(panel->tab_side == Side_Min ? corner_radius : 0)
              UI_CornerRadius01(panel->tab_side == Side_Min ? 0 : corner_radius)
              UI_CornerRadius10(panel->tab_side == Side_Min ? corner_radius : 0)
              UI_CornerRadius11(panel->tab_side == Side_Min ? 0 : corner_radius)
              for(TabTask *tab_task = &start_boundary_tab_task; tab_task != 0; tab_task = tab_task->next)
            {
              CFG_Node *tab = tab_task->tab;
              
              //- rjf: build tab
              DR_FStrList tab_fstrs = tab_task->fstrs;
              F32 tab_width_px = tab_task->tab_width;
              if(tab != &cfg_nil_node) RD_RegsScope(.panel = panel->cfg->id, .view = tab->id, .tab = tab->id)
              {
                // rjf: gather info for this tab
                B32 tab_is_selected = (tab == panel->selected_tab);
                B32 tab_is_auto = rd_view_setting_b32_from_name(str8_lit("auto"));
                
                // rjf: begin vertical region for this tab
                ui_set_next_child_layout_axis(Axis2_Y);
                ui_set_next_pref_width(ui_px(tab_width_px, 1));
                UI_Box *tab_column_box = ui_build_box_from_stringf(!is_changing_panel_boundaries*UI_BoxFlag_AnimatePosX, "tab_column_%p", tab);
                
                // rjf: choose palette
                B32 omit_name = 0;
                if(rd_drag_is_active() && rd_state->drag_drop_regs->view == tab->id && rd_state->drag_drop_regs_slot == RD_RegSlot_View)
                {
                  omit_name = 1;
                }
                
                // rjf: build tab container box
                UI_Parent(tab_column_box)
                  UI_PrefHeight(ui_px(tab_bar_vheight, 1))
                  UI_TagF(omit_name ? "hollow" : "")
                  UI_TagF(!omit_name && !tab_is_selected ? "inactive" : "")
                  UI_TagF(!omit_name && tab_is_auto ? "auto" : "")
                {
                  if(panel->tab_side == Side_Max)
                  {
                    ui_spacer(ui_px(tab_bar_rv_diff-1.f, 1.f));
                  }
                  else
                  {
                    ui_spacer(ui_px(1.f, 1.f));
                  }
                  UI_Box *tab_box = ui_build_box_from_stringf(UI_BoxFlag_DrawHotEffects|
                                                              UI_BoxFlag_DrawBackground|
                                                              UI_BoxFlag_DrawBorder|
                                                              (UI_BoxFlag_DrawDropShadow*tab_is_selected)|
                                                              UI_BoxFlag_Clickable,
                                                              "tab_%p", tab);
                  
                  // rjf: build tab contents
                  if(!omit_name) UI_Parent(tab_box)
                  {
                    UI_WidthFill UI_Row
                    {
                      ui_spacer(ui_em(0.5f, 1.f));
                      UI_PrefWidth(ui_text_dim(10, 0))
                      {
                        UI_Box *name_box = ui_build_box_from_key(UI_BoxFlag_DrawText, ui_key_zero());
                        ui_box_equip_display_fstrs(name_box, &tab_fstrs);
                      }
                    }
                    if(tab_is_selected && panel_tree.focused == panel)
                    {
                      UI_PrefWidth(ui_px(tab_close_width_px, 1.f))
                        UI_TextAlignment(UI_TextAlign_Center)
                        RD_Font(RD_FontSlot_Icons)
                        UI_FontSize(ui_top_font_size()*0.75f)
                        UI_TagF(".") UI_TagF("tab") UI_TagF("weak") UI_TagF("implicit")
                        UI_VisualMarginX(ceil_f32(ui_top_font_size()*0.5f))
                        UI_VisualMarginY(floor_f32(tab_bar_vheight - tab_close_width_px + ui_top_font_size()*0.25f))
                        UI_CornerRadius(ui_top_font_size()*1.f)
                      {
                        UI_Box *edit_box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                                     UI_BoxFlag_DrawBorder|
                                                                     UI_BoxFlag_DrawBackground|
                                                                     UI_BoxFlag_DrawText|
                                                                     UI_BoxFlag_DrawHotEffects|
                                                                     UI_BoxFlag_DrawActiveEffects,
                                                                     "%S###edit_view_%p", rd_icon_kind_text_table[RD_IconKind_Gear], tab);
                        UI_Signal sig = ui_signal_from_box(edit_box);
                        if(ui_pressed(sig))
                        {
                          rd_cmd(RD_CmdKind_CancelAllQueries);
                          if(ws->query_top == 0 || !ui_key_match(sig.box->key, ws->query_top->regs->ui_key))
                          {
                            rd_cmd(RD_CmdKind_PushQuery,
                                   .ui_key       = sig.box->key,
                                   .expr         = push_str8f(scratch.arena, "query:config.$%I64x", tab->id));
                          }
                        }
                      }
                    }
                    UI_PrefWidth(ui_px(tab_close_width_px, 1.f))
                      UI_TextAlignment(UI_TextAlign_Center)
                      RD_Font(RD_FontSlot_Icons)
                      UI_FontSize(ui_top_font_size()*0.75f)
                      UI_TagF(".") UI_TagF("tab") UI_TagF("weak") UI_TagF("implicit")
                      UI_VisualMarginX(ceil_f32(ui_top_font_size()*0.5f))
                      UI_VisualMarginY(floor_f32(tab_bar_vheight - tab_close_width_px + ui_top_font_size()*0.25f))
                      UI_CornerRadius(ui_top_font_size()*1.f)
                    {
                      UI_Box *close_box = ui_build_box_from_stringf(UI_BoxFlag_Clickable|
                                                                    UI_BoxFlag_DrawBorder|
                                                                    UI_BoxFlag_DrawBackground|
                                                                    UI_BoxFlag_DrawText|
                                                                    UI_BoxFlag_DrawHotEffects|
                                                                    UI_BoxFlag_DrawActiveEffects,
                                                                    "%S###close_view_%p", rd_icon_kind_text_table[RD_IconKind_X], tab);
                      UI_Signal sig = ui_signal_from_box(close_box);
                      if(ui_clicked(sig) || ui_middle_clicked(sig))
                      {
                        rd_cmd(RD_CmdKind_CloseTab);
                      }
                    }
                  }
                  
                  // rjf: consume events for tab clicking
                  {
                    UI_Signal sig = ui_signal_from_box(tab_box);
                    if(ui_pressed(sig))
                    {
                      rd_cmd(RD_CmdKind_FocusTab);
                      rd_cmd(RD_CmdKind_FocusPanel);
                    }
                    else if(ui_dragging(sig) && !rd_drag_is_active() && length_2f32(ui_drag_delta()) > 10.f)
                    {
                      rd_drag_begin(RD_RegSlot_View);
                    }
                    else if(ui_right_clicked(sig))
                    {
                      rd_cmd(RD_CmdKind_CancelAllQueries);
                      rd_cmd(RD_CmdKind_PushQuery,
                             .ui_key       = sig.box->key,
                             .expr         = push_str8f(scratch.arena, "query:config.$%I64x", tab->id));
                    }
                    else if(ui_middle_clicked(sig))
                    {
                      rd_cmd(RD_CmdKind_CloseTab);
                    }
                  }
                }
                
                // rjf: space for next tab
                {
                  ui_spacer(ui_px(floor_f32(ui_top_font_size()*0.4f), 1.f));
                }
              }
              
              //- rjf: if this is the currently active drop site's previous tab, then build empty space
              // to visualize where tab will be moved once dropped
              if(tab_drop_is_active &&
                 rd_drag_is_active() &&
                 rd_state->drag_drop_regs_slot == RD_RegSlot_View &&
                 tab == tab_drop_prev)
              {
                // rjf: begin vertical region for this spot
                ui_set_next_child_layout_axis(Axis2_Y);
                ui_set_next_pref_width(ui_px(ui_top_font_size()*4.f, 1));
                UI_Box *tab_column_box = ui_build_box_from_stringf(!is_changing_panel_boundaries*UI_BoxFlag_AnimatePosX, "tab_column_%p", tab);
                
                // rjf: build spot container box
                UI_Parent(tab_column_box)
                  UI_PrefHeight(ui_px(tab_bar_vheight, 1))
                  UI_TagF("hollow")
                {
                  if(panel->tab_side == Side_Max)
                  {
                    ui_spacer(ui_px(tab_bar_rv_diff-1.f, 1.f));
                  }
                  else
                  {
                    ui_spacer(ui_px(1.f, 1.f));
                  }
                  ui_set_next_group_key(catchall_drop_site_key);
                  UI_Box *tab_box = ui_build_box_from_key(UI_BoxFlag_DrawHotEffects|
                                                          UI_BoxFlag_DrawBackground|
                                                          UI_BoxFlag_DrawBorder|
                                                          UI_BoxFlag_Clickable,
                                                          ui_key_zero());
                }
                
                // rjf: space for next tab
                {
                  ui_spacer(ui_px(floor_f32(ui_top_font_size()*0.4f), 1.f));
                }
              }
            }
            
            // rjf: build add-new-tab button
            UI_TextAlignment(UI_TextAlign_Center)
              UI_PrefWidth(ui_px(tab_bar_vheight, 1.f))
              UI_PrefHeight(ui_px(tab_bar_vheight, 1.f))
              UI_TagF(".")
            {
              ui_set_next_child_layout_axis(Axis2_Y);
              UI_Box *container = ui_build_box_from_stringf(!is_changing_panel_boundaries*UI_BoxFlag_AnimatePosX, "###add_new_tab");
              UI_Parent(container)
              {
                if(panel->tab_side == Side_Max)
                {
                  ui_spacer(ui_px(tab_bar_rv_diff-1.f, 1.f));
                }
                else
                {
                  ui_spacer(ui_px(1.f, 1.f));
                }
                {
                  UI_Box *add_new_box = &ui_nil_box;
                  RD_Font(RD_FontSlot_Icons)
                    UI_CornerRadius((tab_bar_vheight - tab_bar_vheight/4.f) / 3.f)
                    UI_VisualMargin(tab_bar_vheight/5.f)
                    UI_TagF("implicit")
                    UI_TagF("weak")
                  {
                    add_new_box = ui_build_box_from_stringf(UI_BoxFlag_DrawText|
                                                            UI_BoxFlag_DrawBorder|
                                                            UI_BoxFlag_DrawBackground|
                                                            UI_BoxFlag_DrawHotEffects|
                                                            UI_BoxFlag_DrawActiveEffects|
                                                            UI_BoxFlag_Clickable|
                                                            UI_BoxFlag_DisableTextTrunc,
                                                            "%S##add_new_tab_button_%p",
                                                            rd_icon_kind_text_table[RD_IconKind_Add],
                                                            panel->cfg);
                  }
                  UI_Signal sig = ui_signal_from_box(add_new_box);
                  if(ui_pressed(sig))
                  {
                    rd_cmd(RD_CmdKind_FocusPanel, .panel = panel->cfg->id);
                    if(ws->query_top && ui_key_match(add_new_box->key, ws->query_top->regs->ui_key))
                    {
                      rd_cmd(RD_CmdKind_CancelAllQueries);
                    }
                    else
                    {
                      rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_OpenTab].string);
                    }
                  }
                  if(ui_hovering(sig)) UI_Tooltip
                  {
                    ui_state->tooltip_anchor_key = add_new_box->key;
                    ui_set_next_pref_width(ui_children_sum(1));
                    UI_Row
                    {
                      ui_labelf("Open New Tab");
                      rd_cmd_binding_buttons(rd_cmd_kind_info_table[RD_CmdKind_OpenTab].string, s(""), 1, RD_CmdBindingButtonFlag_NoEdit);
                    }
                  }
                }
              }
            }
            
            // rjf: interact with tab bar
            ui_signal_from_box(tab_bar_box);
          }
          
          //////////////////////////
          //- rjf: accept tab drops
          //
          if(tab_drop_is_active && rd_drag_drop() && rd_state->drag_drop_regs_slot == RD_RegSlot_View)
          {
            rd_cmd(RD_CmdKind_MoveView,
                   .dst_panel = panel->cfg->id,
                   .panel     = rd_state->drag_drop_regs->panel,
                   .view     = rd_state->drag_drop_regs->view,
                   .prev_tab  = tab_drop_prev->id);
          }
          
          //////////////////////////
          //- rjf: accept file drops
          //
          if(build_panel)
          {
            for(UI_Event *evt = 0; ui_next_event(&evt);)
            {
              if(evt->kind == UI_EventKind_FileDrop && contains_2f32(content_rect, evt->pos))
              {
                B32 need_drop_completion = 0;
                arena_clear(ws->drop_completion_arena);
                ws->top_drop_completion_task = 0;
                ws->drop_completion_panel = panel->cfg->id;
                String8List exe_paths = {0};
                String8List dbg_paths = {0};
                String8List dmp_paths = {0};
                for(String8Node *n = evt->paths.first; n != 0; n = n->next)
                {
                  Temp scratch = scratch_begin(0, 0);
                  String8 path = n->string;
                  String8 ext = str8_skip_last_dot(path);
                  if(str8_match(ext, str8_lit("exe"), StringMatchFlag_CaseInsensitive))
                  {
                    str8_list_push(ws->drop_completion_arena, &exe_paths, str8_copy(ws->drop_completion_arena, path));
                  }
                  else if(str8_match(ext, str8_lit("pdb"), StringMatchFlag_CaseInsensitive) ||
                          str8_match(ext, str8_lit("rdi"), StringMatchFlag_CaseInsensitive))
                  {
                    str8_list_push(ws->drop_completion_arena, &dbg_paths, str8_copy(ws->drop_completion_arena, path));
                  }
                  else if(str8_match(ext, str8_lit("dmp"), StringMatchFlag_CaseInsensitive))
                  {
                    str8_list_push(ws->drop_completion_arena, &dmp_paths, str8_copy(ws->drop_completion_arena, path));
                  }
                  else
                  {
                    rd_cmd(RD_CmdKind_Open, .file_path = path, .panel = panel->cfg->id);
                  }
                  scratch_end(scratch);
                }
                if(dbg_paths.node_count != 0)
                {
                  RD_DropCompletionTask *t = push_array(ws->drop_completion_arena, RD_DropCompletionTask, 1);
                  SLLStackPush(ws->top_drop_completion_task, t);
                  t->dbg = 1;
                  t->paths = dbg_paths;
                }
                if(exe_paths.node_count != 0)
                {
                  RD_DropCompletionTask *t = push_array(ws->drop_completion_arena, RD_DropCompletionTask, 1);
                  SLLStackPush(ws->top_drop_completion_task, t);
                  t->exe = 1;
                  t->paths = exe_paths;
                }
                if(dmp_paths.node_count != 0)
                {
                  RD_DropCompletionTask *t = push_array(ws->drop_completion_arena, RD_DropCompletionTask, 1);
                  SLLStackPush(ws->top_drop_completion_task, t);
                  t->dmp = 1;
                  t->paths = dmp_paths;
                }
                if(ws->top_drop_completion_task != 0)
                {
                  ui_ctx_menu_open(rd_state->drop_completion_key, ui_key_zero(), evt->pos);
                }
                ui_eat_event(evt);
              }
            }
          }
        }
      }
      if(!any_disasm_open && rd_regs()->prefer_disasm)
      {
        rd_regs()->prefer_disasm = 0;
      }
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part drag/drop cancelling
    //
    if(rd_drag_is_active() && ui_slot_press(UI_EventActionSlot_Cancel))
    {
      rd_drag_kill();
      ui_kill_action();
    }
    
    ////////////////////////////
    //- rjf: @window_ui_part top-level font size changing
    //
    for(UI_Event *evt = 0; ui_next_event(&evt);)
    {
      if(evt->kind == UI_EventKind_Scroll && evt->modifiers == WM_Modifier_Ctrl)
      {
        ui_eat_event(evt);
        if(evt->delta_2f32.y < 0)
        {
          rd_cmd(RD_CmdKind_IncWindowFontSize);
        }
        else if(evt->delta_2f32.y > 0)
        {
          rd_cmd(RD_CmdKind_DecWindowFontSize);
        }
      }
    }
    
    ui_end_build();
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part hover eval cancelling
  //
  if(ws->hover_eval_string.size != 0 && ui_slot_press(UI_EventActionSlot_Cancel))
  {
    MemoryZeroStruct(&ws->hover_eval_string);
    arena_clear(ws->hover_eval_arena);
    ws->hover_eval_focused = 0;
    rd_request_frame();
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part animate
  //
  if(ui_animating_from_state(ws->ui))
  {
    rd_request_frame();
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part draw UI
  //
  ws->draw_bucket = dr_bucket_make();
  DR_BucketScope(ws->draw_bucket)
    ProfScope("draw UI")
  {
    Temp scratch = scratch_begin(0, 0);
    F32 box_squish_epsilon = 0.001f;
    Rng2F32 window_rect = wm_client_rect_from_window(ws->os);
    
    //- rjf: unpack settings
    F32 rounded_corner_amount = rd_setting_f32_from_name(str8_lit("rounded_corner_amount"));
    F32 border_softness = 1.f;
    B32 do_background_blur = rd_setting_b32_from_name(str8_lit("background_blur"));
    B32 force_opaque_floating_backgrounds = rd_setting_b32_from_name(str8_lit("opaque_backgrounds"));
    B32 do_drop_shadows = rd_setting_b32_from_name(str8_lit("drop_shadows"));
    F32 panel_background_opacity = 1.f;
    F32 native_window_corner_radius = 0.f;
    if(ws->mica_enabled)
    {
      panel_background_opacity = rd_setting_f32_from_name(str8_lit("panel_background_opacity"));
      panel_background_opacity = Clamp(0.f, panel_background_opacity, 1.f);
      
      // NOTE: Windows 11 (required for mica) rounds non-maximized window corners by 8 DIPs.
      if(!wm_window_is_maximized(ws->os) && !wm_window_is_fullscreen(ws->os))
      {
        native_window_corner_radius = 8.f*wm_dpi_from_window(ws->os)/96.f;
      }
    }
    Vec4F32 base_background_color = ui_color_from_name(str8_lit("background"));
    Vec4F32 base_border_color = ui_color_from_name(str8_lit("border"));
    Vec4F32 drop_shadow_color = ui_color_from_name(str8_lit("drop_shadow"));
    
    //- rjf: set up heatmap buckets
    F32 heatmap_bucket_size = 32.f;
    U64 *heatmap_buckets = 0;
    U64 heatmap_bucket_pitch = 0;
    U64 heatmap_bucket_count = 0;
    if(DEV_draw_ui_box_heatmap)
    {
      Rng2F32 rect = wm_client_rect_from_window(ws->os);
      Vec2F32 size = dim_2f32(rect);
      Vec2S32 buckets_dim = {(S32)(size.x/heatmap_bucket_size), (S32)(size.y/heatmap_bucket_size)};
      heatmap_bucket_pitch = buckets_dim.x;
      heatmap_bucket_count = buckets_dim.x*buckets_dim.y;
      heatmap_buckets = push_array(scratch.arena, U64, heatmap_bucket_count);
    }
    
    //- rjf: draw background color
    {
      Rng2F32 background_rect = window_rect;
      Vec4F32 background_color = base_background_color;
      if(ws->mica_enabled)
      {
        background_rect.y0 = top_bar_box->rect.y1;
        background_rect.y1 = bottom_bar_box->rect.y0;
        background_color.w = panel_background_opacity;
      }
      dr_rect(background_rect, background_color, 0, 0, 0);
    }
    
    //- rjf: draw window border
    {
      dr_rect(wm_client_rect_from_window(ws->os), base_border_color, 0, 1.f, border_softness*0.5f);
    }
    
    //- rjf: recurse & draw
    U64 total_heatmap_sum_count = 0;
    UI_Box *hover_debug_box = &ui_nil_box;
    for(UI_Box *box = ui_root_from_state(ws->ui); !ui_box_is_nil(box);)
    {
      // rjf: get corner radii
      F32 box_corner_radii[Corner_COUNT] =
      {
        box->corner_radii[Corner_00]*rounded_corner_amount,
        box->corner_radii[Corner_01]*rounded_corner_amount,
        box->corner_radii[Corner_10]*rounded_corner_amount,
        box->corner_radii[Corner_11]*rounded_corner_amount,
      };
      
      // rjf: get recursion
      UI_BoxRec rec = ui_box_rec_df_post(box, &ui_nil_box);
      
      // rjf: sum to box heatmap
      if(DEV_draw_ui_box_heatmap)
      {
        Vec2F32 center = center_2f32(box->rect);
        Vec2S32 p = v2s32(center.x / heatmap_bucket_size, center.y / heatmap_bucket_size);
        U64 bucket_idx = p.y * heatmap_bucket_pitch + p.x;
        if(bucket_idx < heatmap_bucket_count)
        {
          heatmap_buckets[bucket_idx] += 1;
          total_heatmap_sum_count += 1;
        }
      }
      
      // rjf: grab if debug
      if(box->flags & UI_BoxFlag_Debug && contains_2f32(box->rect, ui_mouse()))
      {
        hover_debug_box = box;
      }
      
      // rjf: push transparency
      if(box->transparency != 0)
      {
        dr_push_transparency(box->transparency);
      }
      
      // rjf: push squish
      if(box->squish > box_squish_epsilon)
      {
        Vec2F32 box_dim = dim_2f32(box->rect);
        Vec2F32 anchor_off = {0};
        if(box->flags & UI_BoxFlag_SquishAnchored)
        {
          anchor_off.x = box_dim.x/2.f;
        }
        else
        {
          anchor_off.y = -box_dim.y/8.f;
        }
        Mat3x3F32 box2origin_xform = make_translate_3x3f32(v2f32(-box->rect.x0 - box_dim.x/2 + anchor_off.x, -box->rect.y0 + anchor_off.y));
        Mat3x3F32 scale_xform = make_scale_3x3f32(v2f32(1-box->squish, 1-box->squish));
        Mat3x3F32 origin2box_xform = make_translate_3x3f32(v2f32(box->rect.x0 + box_dim.x/2 - anchor_off.x, box->rect.y0 - anchor_off.y));
        Mat3x3F32 xform = mul_3x3f32(origin2box_xform, mul_3x3f32(scale_xform, box2origin_xform));
        dr_push_xform2d(xform);
        dr_push_tex2d_sample_kind(R_Tex2DSampleKind_Linear);
      }
      
      // rjf: draw drop shadow
      if(do_drop_shadows && box->flags & UI_BoxFlag_DrawDropShadow)
      {
        Rng2F32 drop_shadow_rect = shift_2f32(pad_2f32(box->rect, 8), v2f32(4, 4));
        R_Rect2DInst *inst = dr_rect(drop_shadow_rect, drop_shadow_color, 0.8f, 0, 8.f);
        MemoryCopyArray(inst->corner_radii, box_corner_radii);
      }
      
      // rjf: blur background
      if(do_background_blur && box->flags & UI_BoxFlag_DrawBackgroundBlur)
      {
        R_PassParams_Blur *params = dr_blur(pad_2f32(box->rect, 1.f), box->blur_size*(1-box->transparency), 0);
        MemoryCopyArray(params->corner_radii, box_corner_radii);
      }
      
      // rjf: compute effective active t
      F32 effective_active_t = box->active_t;
      if(!(box->flags & UI_BoxFlag_DrawActiveEffects))
      {
        effective_active_t = 0;
      }
      F32 t = box->hot_t*(1-effective_active_t);
      
      // rjf: compute background color
      Vec4F32 box_background_color = box->background_color;
      if(force_opaque_floating_backgrounds && box->flags & UI_BoxFlag_Floating && box->flags & UI_BoxFlag_DrawDropShadow)
      {
        box_background_color.w = 1.f;
      }
      if(ws->mica_enabled && (box == top_bar_box || box == bottom_bar_box))
      {
        box_background_color.w = 0.f;
      }
      else if(ws->mica_enabled && box->parent == bottom_bar_box)
      {
        box_background_color.w *= 0.35f;
      }
      
      // rjf: draw background
      if(box->flags & UI_BoxFlag_DrawBackground)
      {
        Rng2F32 box_bg_rect = r2f32p(box->rect.x0 + box->visual_margin.x,
                                     box->rect.y0 + box->visual_margin.y,
                                     box->rect.x1 - box->visual_margin.x,
                                     box->rect.y1 - box->visual_margin.y);
        
        // rjf: hot effect extension (drop shadow)
        if(box->flags & UI_BoxFlag_DrawHotEffects)
        {
          Rng2F32 drop_shadow_rect = shift_2f32(pad_2f32(box_bg_rect, 8), v2f32(4, 4));
          Vec4F32 color = drop_shadow_color;
          color.w *= t*box_background_color.w;
          dr_rect(drop_shadow_rect, color, 0.8f, 0, 8.f);
        }
        
        // rjf: draw background
        R_Rect2DInst *inst = dr_rect(pad_2f32(box_bg_rect, 1.f), box_background_color, 0, 0, border_softness*1.f);
        MemoryCopyArray(inst->corner_radii, box_corner_radii);
        
        // rjf: hot effect extension
        if(box->flags & UI_BoxFlag_DrawHotEffects)
        {
          B32 is_hot = !ui_key_match(box->key, ui_key_zero()) && ui_key_match(box->key, ui_hot_key());
          Vec4F32 hover_color = ui_color_from_tags_key_name(box->tags_key, str8_lit("hover"));
          
          // rjf: brighten
          if(is_hot)
          {
            Vec4F32 color = hover_color;
            color.w *= 0.015f;
            R_Rect2DInst *inst = dr_rect(pad_2f32(box_bg_rect, 1.f), v4f32(0, 0, 0, 0), 0, 0, border_softness*1.f);
            inst->colors[Corner_00] = color;
            inst->colors[Corner_10] = color;
            inst->colors[Corner_01] = color;
            inst->colors[Corner_11] = color;
            MemoryCopyArray(inst->corner_radii, box_corner_radii);
          }
          
          // rjf: soft circle around mouse
#if 0
          if(box->hot_t > 0.01f && dim_2f32(box->rect).x > box->font_size*8.f) DR_ClipScope(intersect_2f32(box_bg_rect, dr_top_clip()))
          {
            Vec4F32 color = hover_color;
            color.w *= 0.025f;
            if(!is_hot)
            {
              color.w *= t;
            }
            Vec2F32 center = ui_mouse();
            Vec2F32 box_dim = dim_2f32(box->rect);
            F32 max_dim = Max(box_dim.x, box_dim.y);
            F32 radius = box->font_size*24.f;
            radius = Min(max_dim, radius);
            dr_rect(pad_2f32(r2f32(center, center), radius*2.f), color, radius, 0, radius/2.f);
          }
#endif
        }
        
        // rjf: active effect extension
        if(box->flags & UI_BoxFlag_DrawActiveEffects)
        {
          Vec4F32 shadow_color = drop_shadow_color;
          shadow_color.w *= 0.5f*box->active_t;
          Vec2F32 shadow_size =
          {
            (box_bg_rect.x1 - box_bg_rect.x0)*0.60f*box->active_t,
            (box_bg_rect.y1 - box_bg_rect.y0)*0.60f*box->active_t,
          };
          shadow_size.x = Clamp(0, shadow_size.x, box->font_size*2.f);
          shadow_size.y = Clamp(0, shadow_size.y, box->font_size*2.f);
          
          // rjf: top -> bottom dark effect
          {
            R_Rect2DInst *inst = dr_rect(r2f32p(box_bg_rect.x0, box_bg_rect.y0, box_bg_rect.x1, box_bg_rect.y0 + shadow_size.y), v4f32(0, 0, 0, 0), 0, 0, 1.f);
            inst->colors[Corner_00] = inst->colors[Corner_10] = shadow_color;
            inst->colors[Corner_01] = inst->colors[Corner_11] = v4f32(0.f, 0.f, 0.f, 0.0f);
            MemoryCopyArray(inst->corner_radii, box_corner_radii);
          }
          
          // rjf: bottom -> top light effect
          {
            R_Rect2DInst *inst = dr_rect(r2f32p(box_bg_rect.x0, box_bg_rect.y1 - shadow_size.y, box_bg_rect.x1, box_bg_rect.y1), v4f32(0, 0, 0, 0), 0, 0, 1.f);
            inst->colors[Corner_00] = inst->colors[Corner_10] = v4f32(0, 0, 0, 0);
            inst->colors[Corner_01] = inst->colors[Corner_11] = v4f32(1.0f, 1.0f, 1.0f, 0.08f*box->active_t);
            MemoryCopyArray(inst->corner_radii, box_corner_radii);
          }
          
          // rjf: left -> right dark effect
          {
            R_Rect2DInst *inst = dr_rect(r2f32p(box_bg_rect.x0, box_bg_rect.y0, box_bg_rect.x0 + shadow_size.x, box_bg_rect.y1), v4f32(0, 0, 0, 0), 0, 0, 1.f);
            inst->colors[Corner_10] = inst->colors[Corner_11] = v4f32(0.f, 0.f, 0.f, 0.f);
            inst->colors[Corner_00] = shadow_color;
            inst->colors[Corner_01] = shadow_color;
            MemoryCopyArray(inst->corner_radii, box_corner_radii);
          }
          
          // rjf: right -> left dark effect
          {
            R_Rect2DInst *inst = dr_rect(r2f32p(box_bg_rect.x1 - shadow_size.x, box_bg_rect.y0, box_bg_rect.x1, box_bg_rect.y1), v4f32(0, 0, 0, 0), 0, 0, 1.f);
            inst->colors[Corner_00] = inst->colors[Corner_01] = v4f32(0.f, 0.f, 0.f, 0.f);
            inst->colors[Corner_10] = shadow_color;
            inst->colors[Corner_11] = shadow_color;
            MemoryCopyArray(inst->corner_radii, box_corner_radii);
          }
        }
      }
      
      // rjf: draw string
      if(box->flags & UI_BoxFlag_DrawText)
      {
        Vec2F32 text_position = ui_box_text_position(box);
        if(DEV_draw_ui_text_pos)
        {
          dr_rect(r2f32p(text_position.x-4, text_position.y-4, text_position.x+4, text_position.y+4),
                  v4f32(1, 0, 1, 1), 1, 0, 1);
        }
        F32 max_x = 100000.f;
        FNT_Run ellipses_run = {0};
        if(!(box->flags & UI_BoxFlag_DisableTextTrunc))
        {
          FNT_Tag ellipses_font = box->font;
          F32 ellipses_size = box->font_size;
          FNT_RasterFlags ellipses_raster_flags = box->text_raster_flags;
          if(box->display_fstrs.last)
          {
            ellipses_font = box->display_fstrs.last->v.params.font;
            ellipses_size = box->display_fstrs.last->v.params.size;
            ellipses_raster_flags = box->display_fstrs.last->v.params.raster_flags;
          }
          max_x = (box->rect.x1-text_position.x);
          ellipses_run = fnt_run_from_string(ellipses_font, ellipses_size, 0, box->tab_size, ellipses_raster_flags, str8_lit("..."));
        }
        if(box->flags & UI_BoxFlag_HasFuzzyMatchRanges) UI_TagF("match")
        {
          Vec4F32 match_color = ui_color_from_tags_key_name(ui_top_tags_key(), str8_lit("background"));
          dr_truncated_fancy_run_fuzzy_matches(text_position, &box->display_fruns, max_x, &box->fuzzy_match_ranges, match_color);
        }
        dr_truncated_fancy_run_list(text_position, &box->display_fruns, max_x, ellipses_run);
      }
      
      // rjf: draw focus viz
      if(DEV_draw_ui_focus_debug)
      {
        B32 focused = (box->flags & (UI_BoxFlag_FocusHot|UI_BoxFlag_FocusActive) &&
                       box->flags & UI_BoxFlag_Clickable);
        B32 disabled = 0;
        for(UI_Box *p = box; !ui_box_is_nil(p); p = p->parent)
        {
          if(p->flags & (UI_BoxFlag_FocusHotDisabled|UI_BoxFlag_FocusActiveDisabled))
          {
            disabled = 1;
            break;
          }
        }
        if(focused)
        {
          Vec4F32 color = v4f32(0.3f, 0.8f, 0.3f, 1.f);
          if(disabled)
          {
            color = v4f32(0.8f, 0.3f, 0.3f, 1.f);
          }
          dr_rect(r2f32p(box->rect.x0-6, box->rect.y0-6, box->rect.x0+6, box->rect.y0+6), color, 2, 0, 1);
          dr_rect(box->rect, color, 2, 2, 1);
        }
        if(box->flags & (UI_BoxFlag_FocusHot|UI_BoxFlag_FocusActive))
        {
          if(box->flags & (UI_BoxFlag_FocusHotDisabled|UI_BoxFlag_FocusActiveDisabled))
          {
            dr_rect(r2f32p(box->rect.x0-6, box->rect.y0-6, box->rect.x0+6, box->rect.y0+6), v4f32(1, 0, 0, 0.2f), 2, 0, 1);
          }
          else
          {
            dr_rect(r2f32p(box->rect.x0-6, box->rect.y0-6, box->rect.x0+6, box->rect.y0+6), v4f32(0, 1, 0, 0.2f), 2, 0, 1);
          }
        }
      }
      
      // rjf: push clip
      if(box->flags & UI_BoxFlag_Clip)
      {
        Rng2F32 top_clip = dr_top_clip();
        Rng2F32 new_clip = pad_2f32(box->rect, -1);
        if(top_clip.x1 != 0 || top_clip.y1 != 0)
        {
          new_clip = intersect_2f32(new_clip, top_clip);
        }
        dr_push_clip(new_clip);
      }
      
      // rjf: custom draw list
      if(box->flags & UI_BoxFlag_DrawBucket)
      {
        Mat3x3F32 xform = make_translate_3x3f32(box->position_delta);
        DR_XForm2DScope(xform)
        {
          dr_sub_bucket(box->draw_bucket);
        }
      }
      
      // rjf: call custom draw callback
      if(box->custom_draw != 0)
      {
        box->custom_draw(box, box->custom_draw_user_data);
      }
      
      // rjf: pop
      {
        S32 pop_idx = 0;
        for(UI_Box *b = box; !ui_box_is_nil(b) && pop_idx <= rec.pop_count; b = b->parent)
        {
          pop_idx += 1;
          if(b == box && rec.push_count != 0)
          {
            continue;
          }
          
          // rjf: pop clips
          if(b->flags & UI_BoxFlag_Clip)
          {
            dr_pop_clip();
          }
          
          // rjf: get corner radii
          F32 b_corner_radii[Corner_COUNT] =
          {
            b->corner_radii[Corner_00]*rounded_corner_amount,
            b->corner_radii[Corner_01]*rounded_corner_amount,
            b->corner_radii[Corner_10]*rounded_corner_amount,
            b->corner_radii[Corner_11]*rounded_corner_amount,
          };
          if(b == bottom_bar_box && native_window_corner_radius > 0)
          {
            b_corner_radii[Corner_01] = b_corner_radii[Corner_11] = native_window_corner_radius;
          }
          
          // rjf: draw border
          if(b->flags & UI_BoxFlag_DrawBorder)
          {
            Vec4F32 border_color = b->border_color;
            Rng2F32 b_border_rect = r2f32p(b->rect.x0 - 1.f + b->visual_margin.x,
                                           b->rect.y0 - 1.f + b->visual_margin.y,
                                           b->rect.x1 + 1.f - b->visual_margin.x,
                                           b->rect.y1 + 1.f - b->visual_margin.y);
            R_Rect2DInst *inst = dr_rect(b_border_rect, border_color, 0, 1.f, border_softness*1.f);
            MemoryCopyArray(inst->corner_radii, b_corner_radii);
            
            // rjf: hover effect
            if(b->flags & UI_BoxFlag_DrawHotEffects)
            {
              Vec4F32 color = ui_color_from_tags_key_name(box->tags_key, str8_lit("hover"));
              if(ui_key_match(b->key, ui_key_zero()) || !ui_key_match(b->key, ui_hot_key()))
              {
                color.w *= b->hot_t;
              }
              color.w *= 0.01f;
              R_Rect2DInst *inst = dr_rect(b_border_rect, color, 0, 1.f, 1.f);
              MemoryCopyArray(inst->corner_radii, b_corner_radii);
            }
          }
          
          // rjf: draw scroll fade
          if(b->flags & (UI_BoxFlag_DrawFadeTop|UI_BoxFlag_DrawFadeBottom|UI_BoxFlag_DrawFadeLeft|UI_BoxFlag_DrawFadeRight))
          {
            Vec2F32 fade_dim = scale_2f32(dim_2f32(b->rect), 0.05f);
            Vec4F32 fade_color = drop_shadow_color;
            if(b->flags & UI_BoxFlag_DrawFadeTop)
            {
              F32 t = ui_anim(ui_key_from_string(b->key, s("fade_top")), 1.f, .rate = rd_state->catchall_animation_rate);
              Rng2F32 rect = r2f32p(b->rect.x0, b->rect.y0, b->rect.x1, b->rect.y0 + fade_dim.y*t);
              R_Rect2DInst *r = dr_rect(rect, fade_color, 0, 0, 0);
              MemoryCopyArray(r->corner_radii, b_corner_radii);
              r->colors[Corner_01] = r->colors[Corner_11] = v4f32(0, 0, 0, 0);
            }
            if(b->flags & UI_BoxFlag_DrawFadeBottom)
            {
              F32 t = ui_anim(ui_key_from_string(b->key, s("fade_bottom")), 1.f, .rate = rd_state->catchall_animation_rate);
              Rng2F32 rect = r2f32p(b->rect.x0, b->rect.y1 - fade_dim.y*t, b->rect.x1, b->rect.y1);
              R_Rect2DInst *r = dr_rect(rect, fade_color, 0, 0, 0);
              MemoryCopyArray(r->corner_radii, b_corner_radii);
              r->colors[Corner_00] = r->colors[Corner_10] = v4f32(0, 0, 0, 0);
            }
            if(b->flags & UI_BoxFlag_DrawFadeLeft)
            {
              F32 t = ui_anim(ui_key_from_string(b->key, s("fade_left")), 1.f, .rate = rd_state->catchall_animation_rate);
              Rng2F32 rect = r2f32p(b->rect.x0, b->rect.y0, b->rect.x1+fade_dim.x*t, b->rect.y1);
              R_Rect2DInst *r = dr_rect(rect, fade_color, 0, 0, 0);
              MemoryCopyArray(r->corner_radii, b_corner_radii);
              r->colors[Corner_11] = r->colors[Corner_10] = v4f32(0, 0, 0, 0);
            }
            if(b->flags & UI_BoxFlag_DrawFadeRight)
            {
              F32 t = ui_anim(ui_key_from_string(b->key, s("fade_right")), 1.f, .rate = rd_state->catchall_animation_rate);
              Rng2F32 rect = r2f32p(b->rect.x1 - fade_dim.x*t, b->rect.y0, b->rect.x1, b->rect.y1);
              R_Rect2DInst *r = dr_rect(rect, fade_color, 0, 0, 0);
              MemoryCopyArray(r->corner_radii, b_corner_radii);
              r->colors[Corner_00] = r->colors[Corner_01] = v4f32(0, 0, 0, 0);
            }
          }
          
          // rjf: debug border rendering
          if(b->flags & UI_BoxFlag_Debug)
          {
            R_Rect2DInst *inst = dr_rect(b->rect, v4f32(1*box->pref_size[Axis2_X].strictness, 0, 1, 0.25f), 0, 1.f, 0);
            MemoryCopyArray(inst->corner_radii, b_corner_radii);
          }
          
          // rjf: draw sides
          if(b->flags & (UI_BoxFlag_DrawSideTop|UI_BoxFlag_DrawSideBottom|UI_BoxFlag_DrawSideLeft|UI_BoxFlag_DrawSideRight))
          {
            Vec4F32 border_color = b->border_color;
            Rng2F32 r = b->rect;
            F32 half_thickness = 1.f;
            F32 softness = 0.f;
            if(b->flags & UI_BoxFlag_DrawSideTop)
            {
              dr_rect(r2f32p(r.x0, r.y0, r.x1, r.y0+2*half_thickness), border_color, 0, 0, softness);
            }
            if(b->flags & UI_BoxFlag_DrawSideBottom)
            {
              dr_rect(r2f32p(r.x0, r.y1-2*half_thickness, r.x1, r.y1), border_color, 0, 0, softness);
            }
            if(b->flags & UI_BoxFlag_DrawSideLeft)
            {
              dr_rect(r2f32p(r.x0, r.y0, r.x0+2*half_thickness, r.y1), border_color, 0, 0, softness);
            }
            if(b->flags & UI_BoxFlag_DrawSideRight)
            {
              dr_rect(r2f32p(r.x1-2*half_thickness, r.y0, r.x1, r.y1), border_color, 0, 0, softness);
            }
          }
          
          // rjf: draw focus overlay
          if(b->flags & UI_BoxFlag_Clickable && !(b->flags & UI_BoxFlag_DisableFocusOverlay) && b->focus_hot_t > 0.01f)
          {
            String8 extras[] = {str8_lit("focus"), str8_lit("overlay")};
            String8Array extras_array = {extras, ArrayCount(extras)};
            Vec4F32 color = ui_color_from_tags_key_extras(b->tags_key, extras_array);
            color.w *= b->focus_hot_t;
            R_Rect2DInst *inst = dr_rect(b->rect, color, 0, 0, 0.f);
            MemoryCopyArray(inst->corner_radii, b_corner_radii);
          }
          
          // rjf: draw focus border
          if(b->flags & UI_BoxFlag_Clickable && !(b->flags & UI_BoxFlag_DisableFocusBorder) && b->focus_active_t > 0.01f)
          {
            Rng2F32 rect = b->rect;
            if(b->flags & UI_BoxFlag_Floating)
            {
              rect = pad_2f32(rect, 1.f);
              rect = intersect_2f32(window_rect, rect);
            }
            String8 extras[] = {str8_lit("focus"), str8_lit("border")};
            String8Array extras_array = {extras, ArrayCount(extras)};
            Vec4F32 color = ui_color_from_tags_key_extras(b->tags_key, extras_array);
            color.w *= b->focus_active_t;
            R_Rect2DInst *inst = dr_rect(rect, color, 0, 1.f, border_softness*1.f);
            MemoryCopyArray(inst->corner_radii, b_corner_radii);
          }
          
          // rjf: disabled overlay
          if(b->disabled_t >= 0.005f)
          {
            Vec4F32 disabled_overlay_color = v4f32(base_background_color.x, base_background_color.y, base_background_color.z, b->disabled_t*0.3f);
            R_Rect2DInst *inst = dr_rect(b->rect, disabled_overlay_color, 0, 0, 1);
            MemoryCopyArray(inst->corner_radii, b_corner_radii);
          }
          
          // rjf: pop squish
          if(b->squish > box_squish_epsilon)
          {
            dr_pop_xform2d();
            dr_pop_tex2d_sample_kind();
          }
          
          // rjf: pop transparency
          if(b->transparency != 0)
          {
            dr_pop_transparency();
          }
        }
      }
      
      // rjf: next
      box = rec.next;
    }
    
    //- rjf: draw heatmap
    if(DEV_draw_ui_box_heatmap)
    {
      U64 uniform_dist_count = total_heatmap_sum_count / heatmap_bucket_count;
      uniform_dist_count = ClampBot(uniform_dist_count, 10);
      for(U64 bucket_idx = 0; bucket_idx < heatmap_bucket_count; bucket_idx += 1)
      {
        U64 x = bucket_idx % heatmap_bucket_pitch;
        U64 y = bucket_idx / heatmap_bucket_pitch;
        U64 bucket = heatmap_buckets[bucket_idx];
        F32 pct = (F32)bucket / uniform_dist_count;
        pct = Clamp(0, pct, 1);
        Vec3F32 hsv = v3f32((1-pct) * 0.9411f, 1, 0.5f);
        Vec3F32 rgb = rgb_from_hsv(hsv);
        Rng2F32 rect = r2f32p(x*heatmap_bucket_size, y*heatmap_bucket_size, (x+1)*heatmap_bucket_size, (y+1)*heatmap_bucket_size);
        dr_rect(rect, v4f32(rgb.x, rgb.y, rgb.z, 0.3f), 0, 0, 0);
      }
    }
    
    //- rjf: draw hover debug box
    if(hover_debug_box != &ui_nil_box)
    {
      FNT_Tag font = rd_font_from_slot(RD_FontSlot_Code);
      Vec2F32 p = ui_mouse();
      dr_rect(hover_debug_box->rect, v4f32(1, 1, 1, 0.2f), 0, 0, 0);
      R_Rect2DInst *border = dr_rect(hover_debug_box->rect, v4f32(1, 0, 0, 1.f), 0, 0, 0);
      MemoryCopyArray(border->corner_radii, hover_debug_box->corner_radii);
      dr_text(font, 12.f, 0, 0, FNT_RasterFlag_Hinted, p, v4f32(1, 1, 1, 1), push_str8f(scratch.arena, "key: 0x%I64x", hover_debug_box->key.u64[0]));
      p.y += 20.f;
      dr_text(font, 12.f, 0, 0, FNT_RasterFlag_Hinted, p, v4f32(1, 1, 1, 1), push_str8f(scratch.arena, "string: '%S'", hover_debug_box->string));
      p.y += 20.f;
    }
    
    //- rjf: draw border/overlay color to signify error
    if(ws->error_t > 0.01f) UI_TagF("bad")
    {
      Vec4F32 color = ui_color_from_name(str8_lit("text"));
      color.w *= ws->error_t;
      Rng2F32 rect = wm_client_rect_from_window(ws->os);
      dr_rect(pad_2f32(rect, 24.f), color, 0, 16.f, 12.f);
      dr_rect(rect, v4f32(color.x, color.y, color.z, color.w*0.025f), 0, 0, 0);
    }
    
    //- rjf: draw border/overlay color to signify rebinding
    if(rd_state->bind_change_active) UI_TagF("pop")
    {
      Vec4F32 color = ui_color_from_name(str8_lit("background"));
      Rng2F32 rect = wm_client_rect_from_window(ws->os);
      dr_rect(pad_2f32(rect, 24.f), color, 0, 16.f, 12.f);
      dr_rect(rect, v4f32(color.x, color.y, color.z, color.w*0.025f), 0, 0, 0);
    }
    
    scratch_end(scratch);
  }
  
  //////////////////////////////
  //- rjf: @window_frame_part update per-window frame counters/info
  //
  ws->frames_alive += 1;
  ws->last_window_rect = wm_client_rect_from_window(ws->os);
  
  ProfEnd();
  scratch_end(scratch);
}

#if COMPILER_MSVC && !BUILD_DEBUG
NO_OPTIMIZE_END
#endif

////////////////////////////////
//~ rjf: Eval Visualization

internal String8
rd_value_string_from_eval(Arena *arena, String8 filter, EV_StringParams *params, FNT_Tag font, F32 font_size, F32 max_size, E_Eval eval)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8List strs = {0};
  {
    EV_StringIter *iter = ev_string_iter_begin(scratch.arena, eval, params);
    F32 space_taken_px = 0;
    for(String8 string = {0}; ev_string_iter_next(scratch.arena, iter, &string);)
    {
      if(space_taken_px > max_size)
      {
        str8_list_push(scratch.arena, &strs, str8_lit("..."));
        break;
      }
      else
      {
        str8_list_push(scratch.arena, &strs, string);
        space_taken_px += fnt_dim_from_tag_size_string(font, font_size, 0, 0, string).x;
      }
    }
  }
  String8 result = str8_list_join(arena, &strs, 0);
  scratch_end(scratch);
  return result;
}

////////////////////////////////
//~ rjf: Hover Eval

internal void
rd_set_hover_eval(Vec2F32 pos, String8 string)
{
  CFG_Node *window_cfg = cfg_node_from_id(rd_regs()->window);
  RD_WindowState *ws = rd_window_state_from_cfg(window_cfg);
  if(ws->hover_eval_lastt_us < rd_state->time_in_us &&
     ui_key_match(ui_active_key(UI_MouseButtonKind_Left), ui_key_zero()) &&
     ui_key_match(ui_active_key(UI_MouseButtonKind_Middle), ui_key_zero()) &&
     ui_key_match(ui_active_key(UI_MouseButtonKind_Right), ui_key_zero()))
  {
    B32 is_new_string = (!str8_match(ws->hover_eval_string, string, 0));
    if(is_new_string)
    {
      ws->hover_eval_firstt_us = ws->hover_eval_lastt_us = rd_state->time_in_us;
      arena_clear(ws->hover_eval_arena);
      ws->hover_eval_string = push_str8_copy(ws->hover_eval_arena, string);
      ws->hover_eval_focused = 0;
    }
    ws->hover_eval_spawn_pos = pos;
    ws->hover_eval_lastt_us = rd_state->time_in_us;
  }
}

////////////////////////////////
//~ rjf: Autocompletion Lister

internal void
rd_set_autocomp_regs_(E_Eval dst_eval, RD_Regs *regs)
{
  CFG_Node *window_cfg = cfg_node_from_id(rd_regs()->window);
  RD_WindowState *ws = rd_window_state_from_cfg(window_cfg);
  if(ws->autocomp_last_frame_index < rd_state->frame_index)
  {
    arena_clear(ws->autocomp_arena);
    
    //- rjf: calculate information about the cursor:
    // * what list should we generate?
    // * what string in the input should we replace?
    // etc.
    B32 is_allowed = 0;
    RD_AutocompCursorInfo cursor_info = {0};
    {
      Temp scratch = scratch_begin(0, 0);
      
      // rjf: calculate most general list expression, given the dst_eval space
      B32 force_allow = 0;
      B32 expr_based_replace = 1;
      String8 list_expr = str8_lit("query:locals, query:views, query:globals, query:thread_locals, query:procedures, query:types, query:constants");
      {
        E_TypeKey maybe_enum_type = e_type_key_unwrap(dst_eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative & ~E_TypeUnwrapFlag_Enums);
        if(dst_eval.space.kind == RD_EvalSpaceKind_MetaCfg)
        {
          CFG_Node *parent = rd_cfg_from_eval_space(dst_eval.space);
          String8 child_key = e_string_from_id(dst_eval.space.u64s[1]);
          MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, parent->string);
          MD_Node *child_schema = &md_nil_node;
          for(MD_NodePtrNode *n = schemas.first; n != 0 && md_node_is_nil(child_schema); n = n->next)
          {
            child_schema = md_child_from_string(n->v, child_key, 0);
          }
          if(str8_match(child_key, str8_lit("theme"), 0))
          {
            list_expr = str8_lit("query:themes");
            expr_based_replace = 0;
            force_allow = 1;
          }
          else if(!str8_match(child_schema->first->string, str8_lit("expr_string"), 0))
          {
            MemoryZeroStruct(&list_expr);
          }
        }
      }
      
      // rjf: determine if autocompletion lister is allowed
      is_allowed = (force_allow || rd_setting_b32_from_name(str8_lit("autocompletion_lister")));
      
      // rjf: tighten list_expr, and filter / replaced-range, if needed
      String8 filter = regs->string;
      Rng1U64 replaced_range = r1u64(0, filter.size);
      String8 callee_expr = {0};
      U64 cursor_arg_idx = 0;
      if(expr_based_replace)
      {
        U64 cursor_off = regs->cursor;
        E_Parse parse = e_parse_from_string(regs->string);
        
        //- rjf: cursor offset -> cursor containing node
        E_Expr *cursor_expr = &e_expr_nil;
        E_Expr *cursor_expr_parent = &e_expr_nil;
        {
          typedef struct ExprWalkTask ExprWalkTask;
          struct ExprWalkTask
          {
            ExprWalkTask *next;
            E_Expr *parent;
            E_Expr *expr;
            S32 depth;
          };
          ExprWalkTask start_task = {0, &e_expr_nil, parse.expr};
          ExprWalkTask *first_task = &start_task;
          ExprWalkTask *last_task = first_task;
          S32 best_depth = 0;
          for(E_Expr *chain = parse.expr->next; chain != &e_expr_nil; chain = chain->next)
          {
            ExprWalkTask *task = push_array(scratch.arena, ExprWalkTask, 1);
            SLLQueuePush(first_task, last_task, task);
            task->parent = &e_expr_nil;
            task->expr = chain;
          }
          for(ExprWalkTask *t = first_task; t != 0; t = t->next)
          {
            E_Expr *e = t->expr;
            if(t->depth >= best_depth && (contains_1u64(e->range, cursor_off) || cursor_off == e->range.max))
            {
              cursor_expr_parent = t->parent;
              cursor_expr = e;
              best_depth = t->depth;
            }
            for(E_Expr *child = e->first; child != &e_expr_nil; child = child->next)
            {
              ExprWalkTask *task = push_array(scratch.arena, ExprWalkTask, 1);
              SLLQueuePush(first_task, last_task, task);
              task->parent = e;
              task->expr = child;
              task->depth = t->depth+1;
            }
          }
        }
        
        //- rjf: cursor is within a call? -> generate an expression for the callee, determine
        // which argument the cursor is on
        if(cursor_expr_parent->kind == E_ExprKind_Call)
        {
          E_Key callee_key = e_key_from_expr(cursor_expr_parent->first);
          callee_expr = e_full_expr_string_from_key(scratch.arena, callee_key);
          for(E_Expr *arg = cursor_expr->prev; arg != cursor_expr_parent->first && arg != &e_expr_nil; arg = arg->prev)
          {
            cursor_arg_idx += 1;
          }
        }
        else if(cursor_expr->kind == E_ExprKind_Call)
        {
          E_Key callee_key = e_key_from_expr(cursor_expr->first);
          callee_expr = e_full_expr_string_from_key(scratch.arena, callee_key);
          for(E_Expr *arg = cursor_expr->first->next; arg != &e_expr_nil; arg = arg->next)
          {
            cursor_arg_idx += 1;
          }
        }
        
        //- rjf: cursor is on right-hand-side of dot? -> show members of left-hand-side
        B32 did_special_cursor_case = 0;
        if(!did_special_cursor_case)
        {
          E_Expr *dot_expr = &e_expr_nil;
          if(cursor_expr->kind == E_ExprKind_MemberAccess && cursor_off == cursor_expr->range.max)
          {
            dot_expr = cursor_expr;
          }
          else if(cursor_expr_parent->kind == E_ExprKind_MemberAccess && cursor_expr == cursor_expr_parent->first->next)
          {
            dot_expr = cursor_expr_parent;
          }
          if(dot_expr != &e_expr_nil)
          {
            did_special_cursor_case = 1;
            E_Eval lhs_eval = e_eval_from_expr(dot_expr->first);
            E_Eval type_of_lhs_eval = e_eval_wrapf(lhs_eval, "typeof($)");
            list_expr = e_full_expr_string_from_key(scratch.arena, type_of_lhs_eval.key);
            filter = cursor_expr->string;
            replaced_range = union_1u64(dot_expr->range, cursor_expr->range);
          }
        }
        
        //- rjf: cursor is on a leaf-identifier? -> replace just that identifier, keep the original list expression
        if(!did_special_cursor_case && cursor_expr->kind == E_ExprKind_LeafIdentifier)
        {
          did_special_cursor_case = 1;
          filter = str8_prefix(cursor_expr->string, cursor_off - cursor_expr->range.min);
          replaced_range = cursor_expr->range;
        }
      }
      
      // rjf: try to map the cursor, within a call, to some schema
      MD_Node *arg_schema = &md_nil_node;
      if(callee_expr.size != 0)
      {
        E_Eval callee_eval = e_eval_from_stringf("view:%S", callee_expr);
        E_Type *callee_type = e_type_from_key(callee_eval.irtree.type_key);
        if(callee_type->kind == E_TypeKind_LensSpec)
        {
          U64 arg_idx = 0;
          MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, callee_type->name);
          for(MD_NodePtrNode *n = schemas.first; n != 0; n = n->next)
          {
            MD_Node *schema = n->v;
            for MD_EachNode(child, schema->first)
            {
              if(!md_node_has_tag(child, str8_lit("no_callee_helper"), 0))
              {
                if(cursor_arg_idx == arg_idx)
                {
                  arg_schema = child;
                  goto end_schema_search;
                }
                arg_idx += 1;
              }
            }
          }
          end_schema_search:;
        }
      }
      
      // rjf: fill bundle
      cursor_info.list_expr = push_str8_copy(ws->autocomp_arena, list_expr);
      cursor_info.filter = push_str8_copy(ws->autocomp_arena, filter);
      cursor_info.replaced_range = replaced_range;
      cursor_info.callee_expr = str8f(ws->autocomp_arena, "view:%S", callee_expr);
      cursor_info.arg_schema = arg_schema;
      
      scratch_end(scratch);
    }
    
    //- rjf: commit autocompletion info
    if(is_allowed)
    {
      ws->autocomp_last_frame_index = rd_state->frame_index;
      ws->autocomp_regs = rd_regs_copy(ws->autocomp_arena, regs);
      ws->autocomp_cursor_info = cursor_info;
    }
  }
}

////////////////////////////////
//~ rjf: Colors, Fonts, Config

//- rjf: colors

internal MD_Node *
rd_theme_tree_from_name(Arena *arena, Access *access, String8 theme_name)
{
  Temp scratch = scratch_begin(&arena, 1);
  MD_Node *theme_tree = &md_nil_node;
  if(theme_name.size != 0)
  {
    for EachEnumVal(RD_ThemePreset, p)
    {
      if(str8_match(theme_name, rd_theme_preset_display_string_table[p], 0))
      {
        theme_tree = rd_state->theme_preset_trees[p];
        break;
      }
    }
    if(theme_tree == &md_nil_node)
    {
      String8 path = str8f(scratch.arena, "%S/raddbg/themes/%S", get_process_info()->user_program_config_data_path, theme_name);
      U64 endt_us = now_time_us()+100;
      if(rd_state->frame_index <= 5)
      {
        endt_us = now_time_us()+50000;
      }
      U128 hash = fs_hash_from_path_range(path, r1u64(0, max_U64), endt_us);
      String8 data = c_data_from_hash(access, hash);
      theme_tree = md_tree_from_string(arena, data);
    }
  }
  scratch_end(scratch);
  return theme_tree;
}

internal Vec4F32
rd_rgba_from_code_color_slot(RD_CodeColorSlot slot)
{
  RD_WindowState *ws = rd_window_state_from_cfg(cfg_node_from_id(rd_regs()->window));
  Vec4F32 result = ws->theme_code_colors[slot];
  return result;
}

internal RD_CodeColorSlot
rd_code_color_slot_from_txt_token_kind(TXT_TokenKind kind)
{
  RD_CodeColorSlot color = RD_CodeColorSlot_CodeDefault;
  switch(kind)
  {
    default:break;
    case TXT_TokenKind_Keyword:     {color = RD_CodeColorSlot_CodeKeyword;}break;
    case TXT_TokenKind_Numeric:     {color = RD_CodeColorSlot_CodeNumeric;}break;
    case TXT_TokenKind_String:      {color = RD_CodeColorSlot_CodeString;}break;
    case TXT_TokenKind_Char:        {color = RD_CodeColorSlot_CodeString;}break;
    case TXT_TokenKind_Meta:        {color = RD_CodeColorSlot_CodeMeta;}break;
    case TXT_TokenKind_LineComment: {color = RD_CodeColorSlot_CodeComment;}break;
    case TXT_TokenKind_BlockComment:{color = RD_CodeColorSlot_CodeComment;}break;
    case TXT_TokenKind_Symbol:      {color = RD_CodeColorSlot_CodeDelimiterOperator;}break;
  }
  return color;
}

internal RD_CodeColorSlot
rd_code_color_slot_from_txt_token_kind_lookup_string(TXT_TokenKind kind, String8 string, B32 allow_macros, B32 is_called)
{
  RD_CodeColorSlot color = RD_CodeColorSlot_CodeDefault;
  if(kind == TXT_TokenKind_Identifier || kind == TXT_TokenKind_Keyword)
  {
    B32 mapped = 0;
    
    // rjf: try to map as local
    if(!mapped && kind == TXT_TokenKind_Identifier)
    {
      U64 local_num = e_num_from_string(e_ir_ctx->locals_map, string);
      if(local_num != 0)
      {
        mapped = 1;
        color = RD_CodeColorSlot_CodeLocal;
      }
    }
    
    // rjf: try to map as member
    if(!mapped && kind == TXT_TokenKind_Identifier)
    {
      U64 member_num = e_num_from_string(e_ir_ctx->member_map, string);
      if(member_num != 0)
      {
        mapped = 1;
        color = RD_CodeColorSlot_CodeLocal;
      }
    }
    
    // rjf: try to map as register
    if(!mapped)
    {
      U64 reg_num = e_num_from_string(e_ir_ctx->regs_map, string);
      if(reg_num != 0)
      {
        mapped = 1;
        color = RD_CodeColorSlot_CodeRegister;
      }
    }
    
    // rjf: try to map as macro
    if((!mapped || is_called) && allow_macros)
    {
      E_Expr *expr = e_string2expr_map_lookup(e_ir_ctx->macro_map, string);
      if(expr != &e_expr_nil)
      {
        mapped = 1;
        color = RD_CodeColorSlot_CodeMeta;
      }
    }
    
    // rjf: try to map using asynchronous matching system
    if(!mapped && kind == TXT_TokenKind_Identifier)
    {
      DI_Match match = di_match_from_string(string, 0, 0, DI_MatchFlag_AllSymbols|DI_MatchFlag_AllowOtherDebugInfos, di_key_zero(), 0);
      RDI_SectionKind section_kind = match.section_kind;
      mapped = 1;
      switch(section_kind)
      {
        default:{mapped = 0;}break;
        case RDI_SectionKind_Procedures:
        case RDI_SectionKind_GlobalVariables:
        case RDI_SectionKind_ThreadVariables:
        {
          color = RD_CodeColorSlot_CodeSymbol;
        }break;
        case RDI_SectionKind_TypeNodes:
        {
          color = RD_CodeColorSlot_CodeType;
        }break;
      }
    }
  }
  return color;
}

//- rjf: fonts/sizes

internal F32
rd_font_size(void)
{
  F32 size = rd_setting_f32_from_name(str8_lit("font_size"));
  size = Clamp(6.f, size, 72.f);
  return size;
}

internal FNT_Tag
rd_font_from_slot(RD_FontSlot slot)
{
  FNT_Tag tag = rd_state->font_slot_table[slot];
  return tag;
}

internal FNT_RasterFlags
rd_raster_flags_from_slot(RD_FontSlot slot)
{
  CFG_Node *window = cfg_node_from_id(rd_regs()->window);
  RD_WindowState *ws = rd_window_state_from_cfg(window);
  FNT_RasterFlags flags = ws->font_slot_raster_flags[slot];
  return flags;
}

////////////////////////////////
//~ rjf: Process Control Info Stringification

internal String8
rd_string_from_exception_code(U32 code)
{
  String8 string = {0};
  for EachNonZeroEnumVal(D_ExceptionCodeKind, k)
  {
    if(code == d_exception_code_kind_code_table[k])
    {
      string = d_exception_code_kind_display_string_table[k];
      break;
    }
  }
  return string;
}

internal DR_FStrList
rd_stop_explanation_fstrs_from_ctrl_event(Arena *arena, D_Event *event)
{
  D_Entity *thread = d_entity_from_handle(event->entity);
  DR_FStrList thread_fstrs = rd_title_fstrs_from_ctrl_entity(arena, thread, 0);
  DR_FStrList fstrs = {0};
  DR_FStrParams params = {ui_top_font(), ui_top_text_raster_flags(), ui_color_from_name(str8_lit("text")), ui_top_font_size()};
  switch(event->cause)
  {
    default:
    {
      dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("Not running"));
    }break;
    
    //- rjf: finished operation; if active thread, completed thread, otherwise we're just stopped
    case D_EventCause_Finished:
    {
      if(thread != &d_entity_nil)
      {
        dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" completed step"));
      }
      else
      {
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("Stopped"));
      }
    }break;
    
    //- rjf: stopped at entry point
    case D_EventCause_EntryPoint:
    {
      if(thread != &d_entity_nil)
      {
        dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" stopped at entry point"));
      }
      else
      {
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("Stopped at entry point"));
      }
    }break;
    
    //- rjf: user breakpoint
    case D_EventCause_UserBreakpoint:
    {
      if(thread != &d_entity_nil)
      {
        dr_fstrs_push_new(arena, &fstrs, &params, rd_icon_kind_text_table[RD_IconKind_CircleFilled], .font = rd_font_from_slot(RD_FontSlot_Icons), .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
        dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit a breakpoint"));
        if(event->vaddr_rng.min != 0)
        {
          dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" (Address: "));
          dr_fstrs_push_new(arena, &fstrs, &params, push_str8f(arena, "0x%I64x", event->vaddr_rng.min),
                            .font = rd_font_from_slot(RD_FontSlot_Code),
                            .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Code));
          dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(")"));
        }
      }
    }break;
    
    //- rjf: exception
    case D_EventCause_InterruptedByException:
    {
      if(thread != &d_entity_nil)
      {
        dr_fstrs_push_new(arena, &fstrs, &params, rd_icon_kind_text_table[RD_IconKind_WarningBig], .font = rd_font_from_slot(RD_FontSlot_Icons), .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
        switch(event->exception_kind)
        {
          default:
          {
            dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit an exception: "));
            String8 exception_code_string = str8_from_u64(arena, event->exception_code, 16, 0, 0);
            String8 exception_explanation_string = rd_string_from_exception_code(event->exception_code);
            String8 exception_info_string = push_str8f(arena, "%S%s%S%s",
                                                       exception_code_string,
                                                       exception_explanation_string.size != 0 ? " (" : "",
                                                       exception_explanation_string,
                                                       exception_explanation_string.size != 0 ? ")" : "");
            dr_fstrs_push_new(arena, &fstrs, &params, exception_info_string);
          }break;
          case D_ExceptionKind_CppThrow:
          {
            dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit a C++ exception: "));
            String8 exception_code_string = str8_from_u64(arena, event->exception_code, 16, 0, 0);
            dr_fstrs_push_new(arena, &fstrs, &params, exception_code_string);
          }break;
          case D_ExceptionKind_MemoryRead:
          {
            dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit an exception: "));
            String8 exception_info_string = push_str8f(arena, "Access violation reading from address 0x%I64x", event->vaddr_rng.min);
            dr_fstrs_push_new(arena, &fstrs, &params, exception_info_string);
          }break;
          case D_ExceptionKind_MemoryWrite:
          {
            dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit an exception: "));
            String8 exception_info_string = push_str8f(arena, "Access violation writing to address 0x%I64x", event->vaddr_rng.min);
            dr_fstrs_push_new(arena, &fstrs, &params, exception_info_string);
          }break;
          case D_ExceptionKind_MemoryExecute:
          {
            dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
            dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit an exception: "));
            String8 exception_code_string = str8_from_u64(arena, event->exception_code, 16, 0, 0);
            String8 exception_info_string = push_str8f(arena, "Access violation executing at address 0x%I64x", event->vaddr_rng.min);
            dr_fstrs_push_new(arena, &fstrs, &params, exception_info_string);
          }break;
        }
      }
      else
      {
        dr_fstrs_push_new(arena, &fstrs, &params, rd_icon_kind_text_table[RD_IconKind_WarningBig], .font = rd_font_from_slot(RD_FontSlot_Icons), .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
        dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  Hit an exception: "));
        String8 exception_code_string = str8_from_u64(arena, event->exception_code, 16, 0, 0);
        String8 exception_explanation_string = rd_string_from_exception_code(event->exception_code);
        String8 exception_info_string = push_str8f(arena, "%S%s%S%s",
                                                   exception_code_string,
                                                   exception_explanation_string.size != 0 ? " (" : "",
                                                   exception_explanation_string,
                                                   exception_explanation_string.size != 0 ? ")" : "");
        dr_fstrs_push_new(arena, &fstrs, &params, exception_info_string);
      }
    }break;
    
    //- rjf: trap
    case D_EventCause_InterruptedByTrap:
    {
      dr_fstrs_push_new(arena, &fstrs, &params, rd_icon_kind_text_table[RD_IconKind_WarningBig], .font = rd_font_from_slot(RD_FontSlot_Icons), .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
      dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  "));
      dr_fstrs_concat_in_place(&fstrs, &thread_fstrs);
      dr_fstrs_push_new(arena, &fstrs, &params, str8_lit(" hit a trap"));
    }break;
    
    //- rjf: halt
    case D_EventCause_InterruptedByHalt:
    {
      dr_fstrs_push_new(arena, &fstrs, &params, rd_icon_kind_text_table[RD_IconKind_Pause], .font = rd_font_from_slot(RD_FontSlot_Icons), .raster_flags = rd_raster_flags_from_slot(RD_FontSlot_Icons));
      dr_fstrs_push_new(arena, &fstrs, &params, str8_lit("  Halted"));
    }break;
  }
  return fstrs;
}

////////////////////////////////
//~ rjf: Source File Checksum Calculations

internal AC_Artifact
rd_md5_artifact_create(String8 key, B32 *cancel_out, AC_Status *status_out, U64 *gen_out)
{
  AC_Artifact result = {0};
  {
    Access *access = access_open();
    U128 hash = {0};
    str8_deserial_read_struct(key, 0, &hash);
    String8 data = c_data_from_hash(access, hash);
    MD5 md5 = md5_from_data(data);
    StaticAssert(sizeof(result) >= sizeof(md5), artifact_size_check);
    MemoryCopy(&result, &md5, Min(sizeof(result), sizeof(md5)));
    access_close(access);
  }
  return result;
}

internal AC_Artifact
rd_sha1_artifact_create(String8 key, B32 *cancel_out, AC_Status *status_out, U64 *gen_out)
{
  AC_Artifact result = {0};
  {
    Access *access = access_open();
    U128 hash = {0};
    str8_deserial_read_struct(key, 0, &hash);
    String8 data = c_data_from_hash(access, hash);
    SHA1 sha1 = sha1_from_data(data);
    StaticAssert(sizeof(result) >= sizeof(sha1), artifact_size_check);
    MemoryCopy(&result, &sha1, Min(sizeof(result), sizeof(sha1)));
    access_close(access);
  }
  return result;
}

internal AC_Artifact
rd_sha256_artifact_create(String8 key, B32 *cancel_out, AC_Status *status_out, U64 *gen_out)
{
  AC_Artifact result = {0};
  {
    Access *access = access_open();
    U128 hash = {0};
    str8_deserial_read_struct(key, 0, &hash);
    String8 data = c_data_from_hash(access, hash);
    SHA256 sha256 = sha256_from_data(data);
    StaticAssert(sizeof(result) >= sizeof(sha256), artifact_size_check);
    MemoryCopy(&result, &sha256, Min(sizeof(result), sizeof(sha256)));
    access_close(access);
  }
  return result;
}

internal MD5
rd_md5_from_hash(U128 hash)
{
  Access *access = access_open();
  AC_Artifact artifact = ac_artifact_from_key(access, str8_struct(&hash), rd_md5_artifact_create, 0, 0);
  MD5 md5 = {0};
  MemoryCopy(&md5, &artifact, Min(sizeof(md5), sizeof(artifact)));
  access_close(access);
  return md5;
}

internal SHA1
rd_sha1_from_hash(U128 hash)
{
  Access *access = access_open();
  AC_Artifact artifact = ac_artifact_from_key(access, str8_struct(&hash), rd_sha1_artifact_create, 0, 0);
  SHA1 sha1 = {0};
  MemoryCopy(&sha1, &artifact, Min(sizeof(sha1), sizeof(artifact)));
  access_close(access);
  return sha1;
}

internal SHA256
rd_sha256_from_hash(U128 hash)
{
  Access *access = access_open();
  AC_Artifact artifact = ac_artifact_from_key(access, str8_struct(&hash), rd_sha256_artifact_create, 0, 0);
  SHA256 sha256 = {0};
  MemoryCopy(&sha256, &artifact, Min(sizeof(sha256), sizeof(artifact)));
  access_close(access);
  return sha256;
}

internal String8
rd_checksum_value_from_hash_kind(Arena *arena, U128 hash, RDI_ChecksumKind k)
{
  String8 result = {0};
  switch(k)
  {
    default:{}break;
    case RDI_ChecksumKind_MD5:
    {
      MD5 md5 = rd_md5_from_hash(hash);
      String8 md5_string = str8_struct(&md5);
      result = str8_copy(arena, md5_string);
    }break;
    case RDI_ChecksumKind_SHA1:
    {
      SHA1 sha1 = rd_sha1_from_hash(hash);
      String8 sha1_string = str8_struct(&sha1);
      result = str8_copy(arena, sha1_string);
    }break;
    case RDI_ChecksumKind_SHA256:
    {
      SHA256 sha256 = rd_sha256_from_hash(hash);
      String8 sha256_string = str8_struct(&sha256);
      result = str8_copy(arena, sha256_string);
    }break;
  }
  return result;
}

////////////////////////////////
//~ rjf: Vocab Info Lookups

internal RD_VocabInfo *
rd_vocab_info_from_code_name(String8 code_name)
{
  RD_VocabInfo *result = &rd_nil_vocab_info;
  if(code_name.size != 0)
  {
    U64 hash = d_hash_from_string(code_name);
    U64 slot_idx = hash%rd_state->vocab_info_map.single_slots_count;
    for(RD_VocabInfoMapNode *n = rd_state->vocab_info_map.single_slots[slot_idx].first;
        n != 0;
        n = n->single_next)
    {
      if(str8_match(n->v.code_name, code_name, 0))
      {
        result = &n->v;
        break;
      }
    }
  }
  return result;
}

internal RD_VocabInfo *
rd_vocab_info_from_code_name_plural(String8 code_name_plural)
{
  RD_VocabInfo *result = &rd_nil_vocab_info;
  if(code_name_plural.size != 0)
  {
    U64 hash = d_hash_from_string(code_name_plural);
    U64 slot_idx = hash%rd_state->vocab_info_map.plural_slots_count;
    for(RD_VocabInfoMapNode *n = rd_state->vocab_info_map.plural_slots[slot_idx].first;
        n != 0;
        n = n->plural_next)
    {
      if(str8_match(n->v.code_name_plural, code_name_plural, 0))
      {
        result = &n->v;
        break;
      }
    }
  }
  return result;
}

////////////////////////////////
//~ rjf: Auto Watch Computation

internal String8Array
rd_gather_auto_exprs(Arena *arena)
{
  Temp scratch = scratch_begin(&arena, 1);
  String8List auto_exprs = {0};
  ProfScope("compute all autos")
  {
    Access *access = access_open();
    U64 seen_expr_slots_count = 16;
    String8Node **seen_expr_slots = push_array(scratch.arena, String8Node *, seen_expr_slots_count);
    D_Handle thread_handle = rd_regs()->thread;
    D_Entity *thread = d_entity_from_handle(thread_handle);
    D_CallStack call_stack = d_call_stack_from_thread(access, thread->handle, 0, 0);
    if(call_stack.frames_count != 0)
    {
      //- rjf: unpack thread / module / debug info / lines
      ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
      D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
      U64 thread_ip_vaddr = d_cached_ip_from_thread(thread_handle);
      D_Entity *module = d_module_from_process_vaddr(process, thread_ip_vaddr);
      D_Entity *dbg_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
      String8 dbgi_path = dbg_path->string;
      DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(dbg_path);
      RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
      U64 thread_ip_voff = d_voff_from_vaddr(module, thread_ip_vaddr);
      D_LineList thread_ip_lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, thread_ip_voff);
      
      //- rjf: gather all relevant code vaddr ranges
      Rng1U64List code_vaddr_ranges = {0};
      {
        U64 line_range_limit = 0;
        for EachNode(n, D_LineNode, thread_ip_lines.first)
        {
          Rng1U64 line_voff_range = n->v.voff_range;
          Rng1U64 line_vaddr_range = d_vaddr_range_from_voff_range(module, line_voff_range);
          rng1u64_list_push(scratch.arena, &code_vaddr_ranges, line_vaddr_range);
          line_range_limit += 1;
          if(line_range_limit >= 16)
          {
            break;
          }
        }
        rng1u64_list_push(scratch.arena, &code_vaddr_ranges, rd_state->autos_determining_vaddr_range);
      }
      
      //- rjf: for each code vaddr range -> disassemble, look at src/dest of instructions,
      // map back to location info, & gather expressions for affected symbols
      for EachNode(n, Rng1U64Node, code_vaddr_ranges.first)
      {
        Rng1U64 vaddr_range = n->v;
        vaddr_range.max = Min(vaddr_range.min+64, vaddr_range.max);
        D_ProcessMemorySlice slice = d_process_memory_slice_from_vaddr_range(scratch.arena, process->handle, vaddr_range, 0, 0);
        for(U64 off = 0, next_off = 0; off < slice.data.size; off = next_off)
        {
          next_off = slice.data.size;
          
          // rjf: disassemble next instruction
          DASM_Inst inst = dasm_inst_from_code(scratch.arena, thread->arch, vaddr_range.min + off, str8_skip(slice.data, off), DASM_Syntax_Intel);
          next_off = off + inst.size;
          
          // rjf: gather locations from instruction
          struct
          {
            ARCH_RegCode reg_code;
            U64 reg_off;
          }
          inst_locations[] =
          {
            {inst.dst_reg_code, inst.dst_reg_off},
            {inst.src_reg_code, inst.src_reg_off},
          };
          
          // rjf: for each location -> map to symbols, gather
          for EachElement(location_idx, inst_locations)
          {
            if(inst_locations[location_idx].reg_code != 0)
            {
              U64 reg_value = 0;
              void *regs = call_stack.frames[0].regs;
              Rng1U16 reg_rng = arch_info->reg_code_rng_table[inst_locations[location_idx].reg_code];
              reg_rng.max = Min(reg_rng.max, reg_rng.min + sizeof(reg_value));
              if(arch_reg_block_read_range(arch_info, regs, reg_rng, &reg_value))
              {
                U64 affected_vaddr = reg_value + inst_locations[location_idx].reg_off;
                
                // rjf: compare against locals
                {
                  E_String2NumMap *locals_map = e_ir_ctx->locals_map;
                  for(E_String2NumMapNode *n = locals_map->first; n != 0; n = n->order_next)
                  {
                    U64 local_num = n->num;
                    if(local_num != 0)
                    {
                      U64 local_idx = local_num-1;
                      RDI_Symbol *local = rdi_element_from_name_idx(rdi, LocalVariables, local_idx);
                      if(rdi_kind_from_location(local->location) == RDI_LocationKind_AddrBytecodeStream ||
                         rdi_kind_from_location(local->location) == RDI_LocationKind_AddrRegPlusOff ||
                         rdi_kind_from_location(local->location) == RDI_LocationKind_AddrAddrRegPlusOff)
                      {
                        RDI_TypeNode *type_node = rdi_element_from_name_idx(rdi, TypeNodes, local->type_idx);
                        E_OpList local_ops = e_oplist_from_location(scratch.arena, rdi, local->location);
                        String8 local_bytecode = e_bytecode_from_oplist(scratch.arena, &local_ops);
                        E_Interpretation local_addr_interpret = e_interpret(local_bytecode);
                        U64 local_vaddr = local_addr_interpret.value.u64;
                        Rng1U64 local_vaddr_range = r1u64(local_vaddr, local_vaddr+type_node->byte_size);
                        if(contains_1u64(local_vaddr_range, affected_vaddr))
                        {
                          String8 local_name = str8_from_rdi_string_idx(rdi, local->name_string_idx);
                          U64 hash = u64_hash_from_str8(local_name);
                          U64 slot_idx = hash%seen_expr_slots_count;
                          B32 already_seen = 0;
                          for(String8Node *n = seen_expr_slots[slot_idx]; n != 0; n = n->next)
                          {
                            if(str8_match(n->string, local_name, 0))
                            {
                              already_seen = 1;
                              break;
                            }
                          }
                          if(!already_seen)
                          {
                            str8_list_push(scratch.arena, &auto_exprs, local_name);
                            String8Node *n = push_array(scratch.arena, String8Node, 1);
                            SLLStackPush(seen_expr_slots[slot_idx], n);
                            n->string = local_name;
                          }
                        }
                      }
                    }
                  }
                }
                
                // rjf: compare against global variables
                {
                  D_Entity *affected_module = d_module_from_process_vaddr(process, affected_vaddr);
                  U64 affected_voff = d_voff_from_vaddr(affected_module, affected_vaddr);
                  DI_Key affected_dbgi_key = d_dbgi_key_from_module(affected_module);
                  RDI_Parsed *affected_rdi = di_rdi_from_key(access, affected_dbgi_key, 0, 0);
                  RDI_Symbol *affected_gvar = rdi_global_variable_from_voff(affected_rdi, affected_voff);
                  if(affected_gvar->name_string_idx != 0)
                  {
                    String8 gvar_name = fully_qualified_str8_from_rdi_symbol(arena, affected_rdi, affected_gvar);
                    U64 hash = u64_hash_from_str8(gvar_name);
                    U64 slot_idx = hash%seen_expr_slots_count;
                    B32 already_seen = 0;
                    for(String8Node *n = seen_expr_slots[slot_idx]; n != 0; n = n->next)
                    {
                      if(str8_match(n->string, gvar_name, 0))
                      {
                        already_seen = 1;
                        break;
                      }
                    }
                    if(!already_seen)
                    {
                      str8_list_push(scratch.arena, &auto_exprs, gvar_name);
                      String8Node *n = push_array(scratch.arena, String8Node, 1);
                      SLLStackPush(seen_expr_slots[slot_idx], n);
                      n->string = gvar_name;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    access_close(access);
  }
  String8Array result = str8_array_from_list(arena, &auto_exprs);
  scratch_end(scratch);
  return result;
}

////////////////////////////////
//~ rjf: Continuous Frame Requests

internal void
rd_request_frame(void)
{
  rd_state->num_frames_requested = 4;
}

////////////////////////////////
//~ rjf: Main State Accessors

//- rjf: per-frame arena

internal Arena *
rd_frame_arena(void)
{
  return rd_state->frame_arenas[rd_state->frame_index%ArrayCount(rd_state->frame_arenas)];
}

////////////////////////////////
//~ rjf: Registers

internal RD_Regs *
rd_push_regs_(RD_Regs *regs)
{
  RD_RegsNode *n = push_array(rd_frame_arena(), RD_RegsNode, 1);
  rd_regs_copy_contents(rd_frame_arena(), &n->v, regs);
  SLLStackPush(rd_state->top_regs, n);
  return &n->v;
}

internal RD_Regs *
rd_pop_regs(void)
{
  RD_Regs *regs = &rd_state->top_regs->v;
  SLLStackPop(rd_state->top_regs);
  if(rd_state->top_regs == 0)
  {
    rd_state->top_regs = &rd_state->base_regs;
  }
  return regs;
}

internal void
rd_regs_fill_slot_from_string(RD_RegSlot slot, String8 query_expr, String8 string)
{
  switch(slot)
  {
    //- rjf: basic string cases
    default:
    case RD_RegSlot_String:
    case RD_RegSlot_FilePath:
    {
      String8TxtPtPair pair = str8_txt_pt_pair_from_string(string);
      rd_regs()->string = str8_copy(rd_frame_arena(), string);
      if(pair.pt.line != 0)
      {
        rd_regs()->file_path = str8_copy(rd_frame_arena(), pair.string);
        rd_regs()->line_num = (U64)pair.pt.line;
        rd_regs()->column_num = (U64)pair.pt.column;
      }
    }break;
    case RD_RegSlot_Expr:
    {
      rd_regs()->expr = str8_copy(rd_frame_arena(), string);
    }break;
    case RD_RegSlot_CmdName:
    {
      rd_regs()->cmd_name = str8_copy(rd_frame_arena(), string);
    }break;
    
    //- rjf: ctrl entities
    case RD_RegSlot_Server:
    case RD_RegSlot_Module:
    case RD_RegSlot_Process:
    case RD_RegSlot_Thread:
    case RD_RegSlot_CtrlEntity:
    {
      
    }break;
    
    //- rjf: cfgs
    case RD_RegSlot_Cfg:
    case RD_RegSlot_Window:
    case RD_RegSlot_Panel:
    case RD_RegSlot_Tab:
    case RD_RegSlot_View:
    case RD_RegSlot_PrevTab:
    case RD_RegSlot_DstPanel:
    {
      B32 good = 0;
      if(!good && str8_match(str8_prefix(string, 1), str8_lit("$"), 0))
      {
        String8 numeric_part = str8_skip(string, 1);
        CFG_ID id = u64_from_str8(numeric_part, 16);
        rd_regs()->cfg = id;
        good = 1;
      }
      if(!good && query_expr.size != 0)
      {
        Temp scratch = scratch_begin(0, 0);
        CFG_Node *immediate = rd_immediate_cfg_from_keyf("###regs_fill_slot_view");
        CFG_Node *view = cfg_node_newf(rd_state->cfg, immediate, "watch");
        cfg_node_newf(rd_state->cfg, view, "lister");
        RD_ViewState *vs = rd_view_state_from_cfg(view);
        EV_View *eval_view = vs->ev_view;
        {
          ev_key_set_expansion(eval_view, ev_key_root(), ev_key_make(ev_hash_from_key(ev_key_root()), 1), 1);
          E_Eval eval = e_eval_from_string(query_expr);
          EV_BlockTree block_tree = {0};
          EV_BlockRangeList block_ranges = {0};
          // TODO(rjf): @cleanup we only need to do this because we implicitly use
          // view info in the block tree build via raddbg-layer eval hooks, but we
          // should really keep all parameterization info in eval views themselves,
          // to not couple block tree building with frontend state...
          RD_RegsScope(.window = 0, .panel = 0, .view = view->id)
          {
            block_tree = ev_block_tree_from_eval(scratch.arena, eval_view, string, eval);
            block_ranges = ev_block_range_list_from_tree(scratch.arena, &block_tree);
            if(block_ranges.first != 0)
            {
              block_ranges.count -= 1;
              block_ranges.first = block_ranges.first->next;
            }
          }
          EV_Row *row = ev_row_from_num(scratch.arena, eval_view, &block_ranges, 1);
          rd_regs()->cfg = rd_cfg_from_eval_space(row->eval.space)->id;
          good = (rd_regs()->cfg != 0);
        }
        scratch_end(scratch);
      }
      if(!good)
      {
        E_Eval eval = e_eval_from_string(string);
        rd_regs()->cfg = rd_cfg_from_eval_space(eval.space)->id;
        good = (rd_regs()->cfg != 0);
      }
    }break;
    
    //- rjf: line numbers
    case RD_RegSlot_LineNum:
    {
      E_Eval eval = e_value_eval_from_eval(e_eval_from_string(string));
      if(eval.msgs.max_kind == E_MsgKind_Null)
      {
        rd_regs()->line_num = eval.value.u64;
      }
      else
      {
        log_user_errorf("Couldn't interpret \"`%S`\" as a line number.", string);
      }
    }break;
    case RD_RegSlot_Vaddr: goto use_numeric_eval;
    case RD_RegSlot_Voff: goto use_numeric_eval;
    case RD_RegSlot_UnwindCount: goto use_numeric_eval;
    case RD_RegSlot_InlineDepth: goto use_numeric_eval;
    case RD_RegSlot_PID: goto use_numeric_eval;
    use_numeric_eval:
    {
      E_Eval eval = e_eval_from_string(string);
      if(eval.msgs.max_kind == E_MsgKind_Null)
      {
        E_TypeKind eval_type_kind = e_type_kind_from_key(e_type_key_unwrap(eval.irtree.type_key, E_TypeUnwrapFlag_AllDecorative));
        if(eval_type_kind == E_TypeKind_Ptr ||
           eval_type_kind == E_TypeKind_LRef ||
           eval_type_kind == E_TypeKind_RRef ||
           e_space_match(eval.space, e_base_ctx->thread_reg_space))
        {
          eval = e_value_eval_from_eval(eval);
        }
        U64 u64 = eval.value.u64;
        MemoryCopy((U8 *)(rd_regs()) + rd_reg_slot_range_table[slot].min, &u64, dim_1u64(rd_reg_slot_range_table[slot]));
      }
      else
      {
        log_user_errorf("Couldn't evaluate `%S` as an address.", string);
      }
    }break;
  }
}

internal RD_RegSlot
rd_regs_fill_slot_from_ctx_eval(E_Eval eval)
{
  RD_RegSlot slot = RD_RegSlot_Null;
  {
    D_Entity *entity = rd_ctrl_entity_from_eval_space(eval.space);
    CFG_Node *cfg = rd_cfg_from_eval_space(eval.space);
    if(entity != &d_entity_nil)
    {
      rd_regs()->ctrl_entity = entity->handle;
      slot = RD_RegSlot_CtrlEntity;
    }
    if(cfg != &cfg_nil_node)
    {
      rd_regs()->cfg = cfg->id;
      slot = RD_RegSlot_Cfg;
      Temp scratch = scratch_begin(0, 0);
      CFG_PanelTree panels = cfg_panel_tree_from_cfg(scratch.arena, cfg);
      CFG_PanelNode *parent_panel_node = cfg_panel_node_from_tree_cfg(panels.root, cfg->parent);
      if(parent_panel_node != &cfg_nil_panel_node)
      {
        rd_regs()->tab = rd_regs()->view = cfg->id;
      }
      scratch_end(scratch);
    }
  }
  return slot;
}

////////////////////////////////
//~ rjf: Commands

//- rjf: name -> info

internal RD_CmdKind
rd_cmd_kind_from_string(String8 string)
{
  RD_CmdKind result = RD_CmdKind_Null;
  for(U64 idx = 0; idx < ArrayCount(rd_cmd_kind_info_table); idx += 1)
  {
    if(str8_match(string, rd_cmd_kind_info_table[idx].string, 0))
    {
      result = (RD_CmdKind)idx;
      break;
    }
  }
  return result;
}

internal RD_CmdKindInfo *
rd_cmd_kind_info_from_string(String8 string)
{
  RD_CmdKindInfo *info = &rd_nil_cmd_kind_info;
  {
    // TODO(rjf): @dynamic_cmds extend this by looking up into dynamically-registered commands by views
    RD_CmdKind kind = rd_cmd_kind_from_string(string);
    if(kind != RD_CmdKind_Null)
    {
      info = &rd_cmd_kind_info_table[kind];
    }
  }
  return info;
}

//- rjf: pushing

internal void
rd_push_cmd(String8 name, RD_Regs *regs)
{
  rd_cmd_list_push_new(rd_state->cmds_arenas[0], &rd_state->cmds[0], name, regs);
}

//- rjf: iterating

internal B32
rd_next_cmd(RD_Cmd **cmd)
{
  U64 slot = rd_state->cmds_gen%ArrayCount(rd_state->cmds);
  RD_CmdNode *start_node = rd_state->cmds[slot].first;
  if(cmd[0] != 0)
  {
    start_node = CastFromMember(RD_CmdNode, cmd, cmd[0]);
    start_node = start_node->next;
  }
  cmd[0] = 0;
  if(start_node != 0)
  {
    cmd[0] = &start_node->cmd;
  }
  return !!cmd[0];
}

internal B32
rd_next_view_cmd(RD_Cmd **cmd)
{
  for(;rd_next_cmd(cmd);)
  {
    if(rd_regs()->view == cmd[0]->regs->view)
    {
      break;
    }
  }
  B32 result = !!cmd[0];
  return result;
}

////////////////////////////////
//~ rjf: Main Layer Top-Level Calls

#if !defined(STBI_INCLUDE_STB_IMAGE_H)
# define STB_IMAGE_IMPLEMENTATION
# define STBI_ONLY_PNG
# define STBI_ONLY_BMP
# include "third_party/stb/stb_image.h"
#endif

internal void
rd_init(CmdLine *cmdln)
{
  Temp scratch = scratch_begin(0, 0);
  ProfBeginFunction();
  Arena *arena = arena_alloc();
  rd_state = push_array(arena, RD_State, 1);
  rd_state->arena = arena;
  rd_state->quit_after_success = (cmd_line_has_flag(cmdln, s("quit_after_success")) ||
                                  cmd_line_has_flag(cmdln, s("q")));
  rd_state->override_focus_on_stop = (cmd_line_has_flag(cmdln, s("no_focus_on_stop")));
  rd_state->hidden_mode = cmd_line_has_flag(cmdln, s("hide_ui"));
  rd_state->user_path_arena = arena_alloc();
  rd_state->project_path_arena = arena_alloc();
  rd_state->theme_path_arena = arena_alloc();
  rd_state->user_cfg_string_key      = c_key_make(c_root_alloc(), c_id_make(0, 0));
  rd_state->project_cfg_string_key   = c_key_make(c_root_alloc(), c_id_make(0, 0));
  rd_state->cmdln_cfg_string_key     = c_key_make(c_root_alloc(), c_id_make(0, 0));
  rd_state->transient_cfg_string_key = c_key_make(c_root_alloc(), c_id_make(0, 0));
  for(U64 idx = 0; idx < ArrayCount(rd_state->frame_arenas); idx += 1)
  {
    rd_state->frame_arenas[idx] = arena_alloc();
  }
  rd_state->log = log_alloc();
  log_select(rd_state->log);
  {
    Temp scratch = scratch_begin(0, 0);
    rd_state->log_path = push_str8f(rd_state->arena, "%S/ui_thread.raddbg_log", g_logs_folder);
    write_data_to_file_path(rd_state->log_path, str8_zero());
    scratch_end(scratch);
  }
  rd_state->num_frames_requested = 2;
  rd_state->seconds_until_autosave = 0.5f;
  rd_state->eval_cache = e_cache_alloc();
  rd_state->eval2_cache = d_eval_cache_alloc();
  for(U64 idx = 0; idx < ArrayCount(rd_state->cmds_arenas); idx += 1)
  {
    rd_state->cmds_arenas[idx] = arena_alloc();
  }
  rd_state->cmd_output_arena = arena_alloc();
  rd_state->popup_arena = arena_alloc();
  rd_state->ctx_menu_key = ui_key_from_string(ui_key_zero(), str8_lit("top_level_ctx_menu"));
  rd_state->drop_completion_key = ui_key_from_string(ui_key_zero(), str8_lit("drop_completion_ctx_menu"));
  rd_state->bind_change_arena = arena_alloc();
  rd_state->drag_drop_arena = arena_alloc();
  rd_state->drag_drop_regs = push_array(rd_state->drag_drop_arena, RD_Regs, 1);
  rd_state->top_regs = &rd_state->base_regs;
  
  // rjf: set up stub UI layer & drawing context - needed for stubbed out UI related functionality which is coupled
  // with other stuff - sometimes e.g. a path generates fancy strings using UI state, but we only want the string
  // when doing IPC stuff. this is just to stub that out if we never show a window (e.g. with hidden mode).
  rd_state->ui_stub = ui_state_alloc();
  {
    UI_EventList *evts = push_array(rd_state->ui_stub->arena, UI_EventList, 1);
    UI_IconInfo *info = push_array(rd_state->ui_stub->arena, UI_IconInfo, 1);
    UI_Theme *theme = push_array(rd_state->ui_stub->arena, UI_Theme, 1);
    UI_AnimationInfo *animation_info = push_array(rd_state->ui_stub->arena, UI_AnimationInfo, 1);
    ui_select_state(rd_state->ui_stub);
    ui_begin_build(wm_window_zero(), evts, info, theme, animation_info, 1.f, 1.f);
    dr_begin_frame(fnt_tag_from_static_data_string(&rd_icon_font_bytes));
  }
  
  // rjf: set up update check http ring & send request
  {
    rd_state->update_check_arena = arena_alloc();
    rd_state->update_check_http_ring = guarded_ring_alloc(rd_state->update_check_arena, KB(8));
  }
  
  // rjf: set up schemas
  {
    rd_state->cfg_schema_table = push_array(rd_state->arena, CFG_SchemaTable, 1);
    rd_state->cfg_schema_table->slots_count = 4096;
    rd_state->cfg_schema_table->slots = push_array(rd_state->arena, CFG_SchemaNode *, rd_state->cfg_schema_table->slots_count);
    for EachElement(idx, rd_name_schema_info_table)
    {
      MD_Node *schema = md_tree_from_string(rd_state->arena, rd_name_schema_info_table[idx].schema)->first;
      cfg_schema_table_insert(rd_state->arena, rd_state->cfg_schema_table, rd_name_schema_info_table[idx].name, schema);
    }
  }
  
  // rjf: set up theme presets
  {
    for EachEnumVal(RD_ThemePreset, p)
    {
      rd_state->theme_preset_trees[p] = md_tree_from_string(rd_state->arena, rd_theme_preset_cfg_string_table[p])->first;
    }
  }
  
  // rjf: set up vocab info map
  {
    rd_state->vocab_info_map.single_slots_count = 1024;
    rd_state->vocab_info_map.single_slots = push_array(rd_state->arena, RD_VocabInfoMapSlot, rd_state->vocab_info_map.single_slots_count);
    rd_state->vocab_info_map.plural_slots_count = 1024;
    rd_state->vocab_info_map.plural_slots = push_array(rd_state->arena, RD_VocabInfoMapSlot, rd_state->vocab_info_map.plural_slots_count);
    for EachElement(idx, rd_vocab_info_table)
    {
      RD_VocabInfoMapNode *n = push_array(rd_state->arena, RD_VocabInfoMapNode, 1);
      MemoryCopyStruct(&n->v, &rd_vocab_info_table[idx]);
      U64 single_hash = d_hash_from_string(n->v.code_name);
      U64 plural_hash = d_hash_from_string(n->v.code_name_plural);
      U64 single_slot_idx = single_hash%rd_state->vocab_info_map.single_slots_count;
      U64 plural_slot_idx = plural_hash%rd_state->vocab_info_map.plural_slots_count;
      if(n->v.code_name.size != 0)
      {
        SLLQueuePush_N(rd_state->vocab_info_map.single_slots[single_slot_idx].first, rd_state->vocab_info_map.single_slots[single_slot_idx].last, n, single_next);
      }
      if(n->v.code_name_plural.size != 0)
      {
        SLLQueuePush_N(rd_state->vocab_info_map.plural_slots[plural_slot_idx].first, rd_state->vocab_info_map.plural_slots[plural_slot_idx].last, n, plural_next);
      }
    }
  }
  
  // rjf: set up top-level config entity trees & tables
  {
    rd_state->cfg = cfg_state_alloc();
    cfg_ctx_select(cfg_state_ctx(rd_state->cfg));
    cfg_node_new(rd_state->cfg, cfg_node_root(), str8_lit("user"));
    cfg_node_new(rd_state->cfg, cfg_node_root(), str8_lit("project"));
    cfg_node_new(rd_state->cfg, cfg_node_root(), str8_lit("command_line"));
    cfg_node_new(rd_state->cfg, cfg_node_root(), str8_lit("transient"));
  }
  
  // rjf: set up loaded debug info cache
  {
    rd_state->loaded_dbg_info_slots_count = 4096;
    rd_state->loaded_dbg_info_slots = push_array(arena, RD_LoadedDbgInfoSlot, rd_state->loaded_dbg_info_slots_count);
  }
  
  // rjf: set up window cache
  {
    rd_state->window_state_slots_count = 64;
    rd_state->window_state_slots = push_array(arena, RD_WindowStateSlot, rd_state->window_state_slots_count);
    rd_state->first_window_state = rd_state->last_window_state = &rd_nil_window_state;
  }
  
  // rjf: set up view cache
  {
    rd_state->view_state_slots_count = 4096;
    rd_state->view_state_slots = push_array(arena, RD_ViewStateSlot, rd_state->view_state_slots_count);
  }
  
  //- rjf: setup initial target from command line args
  String8 implicit_user_arg = {0};
  String8 implicit_project_arg = {0};
  String8 implicit_dmp_arg = {0};
  {
    Temp scratch2 = scratch_begin(&scratch.arena, 1);
    String8List target_args = {0};
    {
      B32 after_first_non_flag = 0;
      for(U64 idx = 1; idx < cmdln->argc; idx += 1)
      {
        String8 arg = str8_cstring(cmdln->argv[idx]);
        B32 is_flag = (str8_match(str8_prefix(arg, 1), s("-"), 0) ||
                       str8_match(str8_prefix(arg, 1), s("--"), 0) ||
                       str8_match(str8_prefix(arg, 1), s("/"), 0));
        B32 is_cfg = 0;
        B32 is_dmp = 0;
        if(!is_flag && !after_first_non_flag)
        {
          File file = file_open(AccessFlag_Read|AccessFlag_ShareRead, arg);
          U8 raddbg_cfg_magic[] = "// raddbg ";
          U8 file_magic_maybe[ArrayCount(raddbg_cfg_magic)] = {0};
          file_read(file, r1u64(0, 10), file_magic_maybe);
          MDMP_Header mdmp_header_maybe = {0};
          file_read_struct(file, 0, &mdmp_header_maybe);
          if(MemoryMatchArray(raddbg_cfg_magic, file_magic_maybe))
          {
            is_cfg = 1;
            U8 header_suffix_buffer[256] = {0};
            String8 header_suffix = {0};
            header_suffix.str = header_suffix_buffer;
            header_suffix.size = file_read(file, r1u64(10, 10+256), header_suffix_buffer);
            String8 header_type_suffix = str8_skip(header_suffix, str8_find_needle(header_suffix, 0, s(" "), 0)+1);
            if(str8_match(header_type_suffix, s("user"), StringMatchFlag_RightSideSloppy))
            {
              implicit_user_arg = path_absolute_dst_from_relative_dst_src(scratch.arena, arg, get_process_info()->initial_path);
            }
            else if(str8_match(header_type_suffix, s("project"), StringMatchFlag_RightSideSloppy))
            {
              implicit_project_arg = path_absolute_dst_from_relative_dst_src(scratch.arena, arg, get_process_info()->initial_path);
            }
          }
          else if(mdmp_header_maybe.magic == MDMP_MAGIC)
          {
            is_dmp = 1;
            implicit_dmp_arg = arg;
          }
          file_close(file);
        }
        if(!is_flag)
        {
          after_first_non_flag = 1;
        }
        if(after_first_non_flag && !is_cfg && !is_dmp && (!is_flag || target_args.node_count != 0))
        {
          str8_list_push(scratch2.arena, &target_args, arg);
        }
      }
    }
    if(target_args.node_count > 0 && target_args.first->string.size != 0)
    {
      //- rjf: unpack command line inputs
      String8 executable_name_string = {0};
      String8 arguments_string = {0};
      String8 working_directory_string = {0};
      {
        // rjf: unpack full executable path
        if(target_args.first->string.size != 0)
        {
          String8 exe_name = target_args.first->string;
          PathStyle style = path_style_from_str8(exe_name);
          if(style == PathStyle_Relative)
          {
            String8 current_path = get_current_path(scratch2.arena);
            exe_name = push_str8f(scratch2.arena, "%S/%S", current_path, exe_name);
            exe_name = path_normalized_from_string(scratch2.arena, exe_name);
          }
          executable_name_string = exe_name;
        }
        
        // rjf: get current directory, use as working directory
        {
          working_directory_string = path_normalized_from_string(scratch2.arena, get_current_path(scratch2.arena));
        }
        
        // rjf: unpack arguments
        String8List passthrough_args_list = {0};
        for(String8Node *n = target_args.first->next; n != 0; n = n->next)
        {
          if(str8_find_needle(n->string, 0, str8_lit(" "), 0) < n->string.size)
          {
            str8_list_pushf(scratch2.arena, &passthrough_args_list, "\"%S\"", n->string);
          }
          else
          {
            str8_list_push(scratch2.arena, &passthrough_args_list, n->string);
          }
        }
        StringJoin join = {str8_lit(""), str8_lit(" "), str8_lit("")};
        arguments_string = str8_list_join(scratch2.arena, &passthrough_args_list, &join);
      }
      
      //- rjf: build config tree
      CFG_Node *command_line_root = cfg_node_child_from_string(cfg_node_root(), str8_lit("command_line"));
      CFG_Node *target = cfg_node_new(rd_state->cfg, command_line_root, str8_lit("target"));
      CFG_Node *exe    = cfg_node_new(rd_state->cfg, target, str8_lit("executable"));
      CFG_Node *args   = cfg_node_new(rd_state->cfg, target, str8_lit("arguments"));
      CFG_Node *wdir   = cfg_node_new(rd_state->cfg, target, str8_lit("working_directory"));
      cfg_node_new(rd_state->cfg, exe, executable_name_string);
      cfg_node_new(rd_state->cfg, args, arguments_string);
      cfg_node_new(rd_state->cfg, wdir, working_directory_string);
      rd_cmd(RD_CmdKind_SelectTarget, .cfg = target->id);
    }
    scratch_end(scratch2);
  }
  
  //- rjf: load dump arguments
  if(implicit_dmp_arg.size != 0)
  {
    rd_cmd(RD_CmdKind_OpenCrashDump, .file_path = implicit_dmp_arg);
  }
  
  //- rjf: set up user / project paths
  {
    Temp scratch2 = scratch_begin(&scratch.arena, 1);
    
    // rjf: unpack command line arguments
    String8 user_path = cmd_line_string(cmdln, str8_lit("user"));
    String8 project_path = cmd_line_string(cmdln, str8_lit("project"));
    {
      if(user_path.size != 0)
      {
        user_path = path_absolute_dst_from_relative_dst_src(scratch2.arena, user_path, get_process_info()->initial_path);
      }
      if(project_path.size != 0)
      {
        project_path = path_absolute_dst_from_relative_dst_src(scratch2.arena, project_path, get_process_info()->initial_path);
      }
    }
    {
      String8 user_program_config_data_path = get_process_info()->user_program_config_data_path;
      String8 user_data_folder = str8f(scratch2.arena, "%S/raddbg", user_program_config_data_path);
      make_directory(user_data_folder);
      if(user_path.size == 0)
      {
        user_path = implicit_user_arg;
      }
      if(user_path.size == 0)
      {
        String8 last_user_path = str8f(scratch2.arena, "%S/last_user", user_data_folder);
        user_path = data_from_file_path(scratch2.arena, last_user_path);
      }
      if(user_path.size == 0)
      {
        user_path = str8f(scratch2.arena, "%S/default.raddbg_user", user_data_folder);
      }
    }
    if(project_path.size == 0)
    {
      project_path = implicit_project_arg;
    }
    if(project_path.size != 0)
    {
      arena_clear(rd_state->project_path_arena);
      rd_state->project_path = push_str8_copy(rd_state->project_path_arena, project_path);
    }
    
    // rjf: do initial load of user/project
    rd_cmd(RD_CmdKind_OpenUser, .file_path = user_path, .non_graphical = 1);
    if(project_path.size != 0)
    {
      rd_cmd(RD_CmdKind_OpenProject, .file_path = project_path);
    }
    
    scratch_end(scratch2);
  }
  
  //- rjf: unpack icon image data
  {
    Temp scratch = scratch_begin(0, 0);
    String8 data = rd_icon_file_bytes;
    U8 *ptr = data.str;
    U8 *opl = ptr+data.size;
    
    // rjf: read header
#pragma pack(push, 1)
    typedef struct ICO_Header ICO_Header;
    struct ICO_Header
    {
      U16 reserved_padding; // must be 0
      U16 image_type; // if 1 -> ICO, if 2 -> CUR
      U16 num_images;
    };
    typedef struct ICO_Entry ICO_Entry;
    struct ICO_Entry
    {
      U8 image_width_px;
      U8 image_height_px;
      U8 num_colors;
      U8 reserved_padding; // should be 0
      union
      {
        U16 ico_color_planes; // in ICO
        U16 cur_hotspot_x_px; // in CUR
      };
      union
      {
        U16 ico_bits_per_pixel; // in ICO
        U16 cur_hotspot_y_px;   // in CUR
      };
      U32 image_data_size;
      U32 image_data_off;
    };
#pragma pack(pop)
    ICO_Header hdr = {0};
    if(ptr+sizeof(hdr) < opl)
    {
      MemoryCopy(&hdr, ptr, sizeof(hdr));
      ptr += sizeof(hdr);
    }
    
    // rjf: read image entries
    U64 entries_count = hdr.num_images;
    ICO_Entry *entries = push_array(scratch.arena, ICO_Entry, hdr.num_images);
    {
      U64 bytes_to_read = sizeof(ICO_Entry)*entries_count;
      bytes_to_read = Min(bytes_to_read, opl-ptr);
      MemoryCopy(entries, ptr, bytes_to_read);
      ptr += bytes_to_read;
    }
    
    // rjf: find largest image
    ICO_Entry *best_entry = 0;
    U64 best_entry_area = 0;
    for(U64 idx = 0; idx < entries_count; idx += 1)
    {
      ICO_Entry *entry = &entries[idx];
      U64 width = entry->image_width_px;
      if(width == 0) { width = 256; }
      U64 height = entry->image_height_px;
      if(height == 0) { height = 256; }
      U64 entry_area = width*height;
      if(entry_area > best_entry_area)
      {
        best_entry = entry;
        best_entry_area = entry_area;
      }
    }
    
    // rjf: deserialize raw image data from best entry's offset
    U8 *image_data = 0;
    Vec2S32 image_dim = {0};
    if(best_entry != 0)
    {
      U8 *file_data_ptr = data.str + best_entry->image_data_off;
      U64 file_data_size = best_entry->image_data_size;
      int width = 0;
      int height = 0;
      int components = 0;
      image_data = stbi_load_from_memory(file_data_ptr, file_data_size, &width, &height, &components, 4);
      image_dim.x = width;
      image_dim.y = height;
    }
    
    // rjf: upload to gpu texture
    rd_state->icon_texture = r_tex2d_alloc(R_ResourceKind_Static, image_dim, R_Tex2DFormat_RGBA8, image_data);
    
    // rjf: release
    stbi_image_free(image_data);
    scratch_end(scratch);
  }
  
  //- rjf: set up bitmap cache
  {
    rd_state->bitmap_cache_slots_count = 64;
    rd_state->bitmap_cache_slots = push_array(arena, RD_BitmapCacheSlot, rd_state->bitmap_cache_slots_count);
  }
  
  //- rjf: check initial installation status
  rd_state->installed = sh_install_or_uninstall_self(0, 0);
  
  ProfEnd();
  scratch_end(scratch);
}

internal void
rd_frame(void)
{
  ProfBeginFunction();
  Temp scratch = scratch_begin(0, 0);
  log_scope_begin();
  rd_state->frame_depth += 1;
  
  //////////////////////////////
  //- rjf: (DEBUG) take top-level cfg roots, stringize them, and store them to hash store
  //
#if 0
  {
    struct
    {
      C_Key key;
      String8 name;
    }
    table[] =
    {
      {rd_state->user_cfg_string_key, str8_lit("user")},
      {rd_state->project_cfg_string_key, str8_lit("project")},
      {rd_state->cmdln_cfg_string_key, str8_lit("command_line")},
      {rd_state->transient_cfg_string_key, str8_lit("transient")},
    };
    for EachElement(idx, table)
    {
      Arena *arena = arena_alloc();
      String8 data = cfg_string_from_tree(arena,
                                          rd_state->cfg_schema_table,
                                          str8_zero(),
                                          cfg_node_child_from_string(cfg_node_root(), table[idx].name));
      c_submit_data(table[idx].key, &arena, data);
    }
  }
#endif
  
  //////////////////////////////
  //- rjf: do per-frame resets
  //
  {
    Temp scratch = scratch_begin(0, 0);
    rd_state->top_regs = &rd_state->base_regs;
    rd_regs_copy_contents(scratch.arena, &rd_state->top_regs->v, &rd_state->top_regs->v);
    arena_clear(rd_frame_arena());
    rd_regs_copy_contents(rd_frame_arena(), &rd_state->top_regs->v, &rd_state->top_regs->v);
    scratch_end(scratch);
  }
  if(rd_state->next_hover_regs != 0)
  {
    rd_state->hover_regs = rd_regs_copy(rd_frame_arena(), rd_state->next_hover_regs);
    rd_state->hover_regs_slot = rd_state->next_hover_regs_slot;
    rd_state->next_hover_regs = 0;
  }
  else
  {
    rd_state->hover_regs = push_array(rd_frame_arena(), RD_Regs, 1);
    rd_state->hover_regs_slot = RD_RegSlot_Null;
  }
  B32 allow_text_hotkeys = !rd_state->text_edit_mode;
  B32 allow_text_multiline_hotkeys = !rd_state->text_edit_mode_multiline;
  rd_state->text_edit_mode = 0;
  rd_state->text_edit_mode_multiline = 0;
  if(rd_state->frame_depth == 1)
  {
    arena_clear(rd_state->cmd_output_arena);
    MemoryZeroStruct(&rd_state->cmd_outputs);
  }
  
  //////////////////////////////
  //- rjf: iterate all tabs, touch their view-states
  //
  if(rd_state->frame_depth == 1)
  {
    Temp scratch = scratch_begin(0, 0);
    CFG_NodePtrList windows = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("window"));
    for(CFG_NodePtrNode *n = windows.first; n != 0; n = n->next)
    {
      CFG_Node *window = n->v;
      CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
      for(CFG_PanelNode *p = panel_tree.root; p != &cfg_nil_panel_node; p = cfg_panel_node_rec__depth_first_pre(panel_tree.root, p).next)
      {
        CFG_Node *first_unfiltered_tab = &cfg_nil_node;
        for(CFG_NodePtrNode *n = p->tabs.first; n != 0; n = n->next)
        {
          CFG_Node *tab = n->v;
          if(rd_cfg_is_project_filtered(tab))
          {
            continue;
          }
          if(first_unfiltered_tab == &cfg_nil_node)
          {
            first_unfiltered_tab = tab;
          }
          rd_view_state_from_cfg(tab);
        }
        if(p->selected_tab == &cfg_nil_node && first_unfiltered_tab != &cfg_nil_node)
        {
          rd_cmd(RD_CmdKind_FocusTab, .panel = p->cfg->id, .tab = first_unfiltered_tab->id);
        }
      }
    }
    scratch_end(scratch);
  }
  
  //////////////////////////////
  //- rjf: apply debug info config trees -> loaded debug info cache
  //
  di_set_auto_downloads(rd_state->auto_download_debug_info);
  ProfScope("apply debug info config trees -> loaded debug info cache")
  {
    U64 current_update_tick_idx = update_tick_idx();
    
    //- rjf: for each debug info config, reflect in cache - open if needed
    CFG_NodePtrList dbg_infos = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("debug_info"));
    for EachNode(n, CFG_NodePtrNode, dbg_infos.first)
    {
      // rjf: skip debug infos for other projects
      if(rd_cfg_is_project_filtered(n->v))
      {
        continue;
      }
      
      // rjf: unpack debug info config
      CFG_Node *di = n->v;
      String8 path = rd_path_from_cfg(di);
      CFG_Node *di_timestamp = cfg_node_child_from_string(di, str8_lit("timestamp"));
      U64 timestamp = 0;
      try_u64_from_str8_c_rules(di_timestamp->first->string, &timestamp);
      DI_Key key = di_key_from_path_timestamp(path, timestamp);
      
      // rjf: touch in cache
      U64 hash = u64_hash_from_str8(str8_struct(&key));
      U64 slot_idx = hash%rd_state->loaded_dbg_info_slots_count;
      RD_LoadedDbgInfoSlot *slot = &rd_state->loaded_dbg_info_slots[slot_idx];
      RD_LoadedDbgInfoNode *node = 0;
      for(RD_LoadedDbgInfoNode *n = slot->first; n != 0; n = n->hash_next)
      {
        if(di_key_match(key, n->key))
        {
          node = n;
          break;
        }
      }
      if(node == 0)
      {
        node = rd_state->free_loaded_dbg_info_node;
        if(node)
        {
          SLLStackPop_N(rd_state->free_loaded_dbg_info_node, hash_next);
        }
        else
        {
          node = push_array(rd_state->arena, RD_LoadedDbgInfoNode, 1);
        }
        DLLPushBack_NP(slot->first, slot->last, node, hash_next, hash_prev);
        node->key = key;
        di_open(key);
      }
      node->last_tick_idx_touched = current_update_tick_idx;
      DLLRemove_NP(rd_state->loaded_dbg_info_lru_first, rd_state->loaded_dbg_info_lru_last, node, lru_next, lru_prev);
      DLLPushBack_NP(rd_state->loaded_dbg_info_lru_first, rd_state->loaded_dbg_info_lru_last, node, lru_next, lru_prev);
    }
    
    //- rjf: iterate least-recently-used loaded debug infos - if any have not been updated this tick,
    // then evict
    for(RD_LoadedDbgInfoNode *n = rd_state->loaded_dbg_info_lru_first, *next = 0; n != 0; n = next)
    {
      next = n->lru_next;
      if(n->last_tick_idx_touched >= current_update_tick_idx)
      {
        break;
      }
      U64 hash = u64_hash_from_str8(str8_struct(&n->key));
      U64 slot_idx = hash%rd_state->loaded_dbg_info_slots_count;
      RD_LoadedDbgInfoSlot *slot = &rd_state->loaded_dbg_info_slots[slot_idx];
      DLLRemove_NP(rd_state->loaded_dbg_info_lru_first, rd_state->loaded_dbg_info_lru_last, n, lru_next, lru_prev);
      DLLRemove_NP(slot->first, slot->last, n, hash_next, hash_prev);
      SLLStackPush_N(rd_state->free_loaded_dbg_info_node, n, hash_next);
      di_close(n->key, 0);
    }
  }
  
  //////////////////////////////
  //- rjf: garbage collect untouched immediate cfg trees
  //
  if(rd_state->frame_depth == 1)
  {
    CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), s("transient"));
    for(CFG_Node *tln = transient->first, *next = &cfg_nil_node; tln != &cfg_nil_node; tln = next)
    {
      next = tln->next;
      if(str8_match(tln->string, s("immediate"), 0))
      {
        if(cfg_node_child_from_string(tln, s("hot")) == &cfg_nil_node)
        {
          cfg_node_release(rd_state->cfg, tln);
        }
      }
    }
    for(CFG_Node *tln = transient->first; tln != &cfg_nil_node; tln = tln->next)
    {
      if(str8_match(tln->string, s("immediate"), 0))
      {
        for(CFG_Node *child = tln->first, *next = &cfg_nil_node; child != &cfg_nil_node; child = next)
        {
          next = child->next;
          if(str8_match(child->string, s("hot"), 0))
          {
            cfg_node_release(rd_state->cfg, child);
          }
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: garbage collect untouched view states
  //
  if(rd_state->frame_depth == 1)
  {
    for EachIndex(slot_idx, rd_state->view_state_slots_count)
    {
      for(RD_ViewState *vs = rd_state->view_state_slots[slot_idx].first, *next; vs != 0; vs = next)
      {
        next = vs->hash_next;
        if(vs->last_frame_index_touched+2 < rd_state->frame_index)
        {
          ev_view_release(vs->ev_view);
          for(RD_ArenaExt *ext = vs->first_arena_ext; ext != 0; ext = ext->next)
          {
            arena_release(ext->arena);
          }
          arena_release(vs->arena);
          DLLRemove_NP(rd_state->view_state_slots[slot_idx].first, rd_state->view_state_slots[slot_idx].last, vs, hash_next, hash_prev);
          SLLStackPush_N(rd_state->free_view_state, vs, hash_next);
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: sync with di parsers
  //
  ProfScope("sync with di parsers")
  {
    DI_EventList events = di_get_events(scratch.arena);
    for(DI_EventNode *n = events.first; n != 0; n = n->next)
    {
      DI_Event *event = &n->v;
      switch(event->kind)
      {
        default:{}break;
        case DI_EventKind_ConversionStarted:
        {
          CFG_Node *root = cfg_node_child_from_string(cfg_node_root(), str8_lit("transient"));
          CFG_Node *task = cfg_node_new(rd_state->cfg, root, str8_lit("conversion_task"));
          cfg_node_new(rd_state->cfg, task, event->string);
        }break;
        case DI_EventKind_ConversionEnded:
        {
          CFG_Node *root = cfg_node_child_from_string(cfg_node_root(), str8_lit("transient"));
          for(CFG_Node *tln = root->first; tln != &cfg_nil_node; tln = tln->next)
          {
            if(str8_match(tln->string, str8_lit("conversion_task"), 0) && str8_match(tln->first->string, event->string, 0))
            {
              cfg_node_release(rd_state->cfg, tln);
              break;
            }
          }
        }break;
      }
    }
  }
  
  //////////////////////////////
  //- rjf: animate all views
  //
  if(rd_state->frame_depth == 1)
  {
    B32 any_window_is_focused = 0;
    for(RD_WindowState *w = rd_state->first_window_state; w != &rd_nil_window_state; w = w->order_next)
    {
      if(wm_window_is_focused(w->os))
      {
        any_window_is_focused = 1;
        break;
      }
    }
    F32 slow_rate = 1 - pow_f32(2, (-10.f * rd_state->frame_dt));
    F32 fast_rate = 1 - pow_f32(2, (-40.f * rd_state->frame_dt));
    for EachIndex(slot_idx, rd_state->view_state_slots_count)
    {
      for(RD_ViewState *vs = rd_state->view_state_slots[slot_idx].first;
          vs != 0;
          vs = vs->hash_next)
      {
        F32 scroll_x_diff = (-vs->scroll_pos.x.off);
        F32 scroll_y_diff = (-vs->scroll_pos.y.off);
        F32 loading_t_diff = (vs->loading_t_target - vs->loading_t);
        vs->scroll_pos.x.off += scroll_x_diff*rd_state->scrolling_animation_rate;
        vs->scroll_pos.y.off += scroll_y_diff*rd_state->scrolling_animation_rate;
        vs->loading_t += loading_t_diff * slow_rate;
        if((any_window_is_focused && abs_f32(loading_t_diff) > 0.01f) ||
           abs_f32(scroll_x_diff) > 0.01f ||
           abs_f32(scroll_y_diff) > 0.01f)
        {
          rd_request_frame();
        }
        if(abs_f32(scroll_x_diff) <= 0.01f)
        {
          vs->scroll_pos.x.off = 0;
        }
        if(abs_f32(scroll_y_diff) <= 0.01f)
        {
          vs->scroll_pos.y.off = 0;
        }
        CFG_Node *vcfg = cfg_node_from_id(vs->cfg_id);
        if(cfg_node_child_from_string(vcfg, str8_lit("selected")) != &cfg_nil_node)
        {
          if(vs->loading_t_target > 0.5f && any_window_is_focused)
          {
            rd_request_frame();
          }
          vs->loading_t_target = 0;
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: get events from the OS
  //
  WM_EventList events = {0};
  if(rd_state->frame_depth == 1)
  {
    events = wm_get_events(scratch.arena, rd_state->num_frames_requested == 0 && !DEV_always_refresh);
  }
  
  //////////////////////////////
  //- rjf: push frame scopes
  //
  Access *frame_access_restore = rd_state->frame_access;
  rd_state->frame_access = access_open();
  
  //////////////////////////////
  //- rjf: calculate avg length in us of last many frames
  //
  U64 frame_time_history_avg_us = 0;
  {
    U64 num_frames_in_history = Min(ArrayCount(rd_state->frame_time_us_history), rd_state->frame_index);
    U64 frame_time_history_sum_us = 0;
    if(num_frames_in_history > 0)
    {
      for(U64 idx = 0; idx < num_frames_in_history; idx += 1)
      {
        frame_time_history_sum_us += rd_state->frame_time_us_history[idx];
      }
      frame_time_history_avg_us = frame_time_history_sum_us/num_frames_in_history;
    }
  }
  
  //////////////////////////////
  //- rjf: pick target hz
  //
  // pick among a number of sensible targets to snap to, given how well
  // we've been performing
  //
  // TODO(rjf): maximize target, given all windows and their monitors
  //
  F32 target_hz = wm_get_system_info()->default_refresh_rate;
  if(rd_state->frame_index > 32)
  {
    F32 possible_alternate_hz_targets[] = {target_hz, 60.f, 75.f, 120.f, 144.f, 165.f, 240.f, 360.f};
    F32 best_target_hz = target_hz;
    S64 best_target_hz_frame_time_us_diff = max_S64;
    for(U64 idx = 0; idx < ArrayCount(possible_alternate_hz_targets); idx += 1)
    {
      F32 candidate = possible_alternate_hz_targets[idx];
      if(candidate <= target_hz)
      {
        U64 candidate_frame_time_us = 1000000/(U64)candidate;
        S64 frame_time_us_diff = (S64)frame_time_history_avg_us - (S64)candidate_frame_time_us;
        if(abs_s64(frame_time_us_diff) < best_target_hz_frame_time_us_diff &&
           frame_time_history_avg_us < candidate_frame_time_us + candidate_frame_time_us/4)
        {
          best_target_hz = candidate;
          best_target_hz_frame_time_us_diff = frame_time_us_diff;
        }
      }
    }
    target_hz = best_target_hz;
  }
  
  //////////////////////////////
  //- rjf: given frame time history, decide on amount of time we're willing to wait for memory read results
  // for evaluations
  //
  {
    rd_state->frame_eval_memread_endt_us = 0;
    U64 frame_time_target_cap_us = (U64)(1000000/target_hz);
    if(frame_time_history_avg_us < frame_time_target_cap_us)
    {
      U64 spare_time = (frame_time_target_cap_us - frame_time_history_avg_us) + 4000;
      rd_state->frame_eval_memread_endt_us = now_time_us() + spare_time;
    }
  }
  
  //////////////////////////////
  //- rjf: target Hz -> delta time
  //
  rd_state->frame_dt = 1.f/target_hz;
  
  //////////////////////////////
  //- rjf: begin measuring actual per-frame work
  //
  U64 begin_time_us = now_time_us();
  
  //////////////////////////////
  //- rjf: bind change
  //
  if(!rd_state->popup_active && rd_state->bind_change_active)
  {
    if(wm_key_press(&events, wm_window_zero(), 0, WM_Key_Esc))
    {
      rd_request_frame();
      rd_state->bind_change_active = 0;
    }
    if(wm_key_press(&events, wm_window_zero(), 0, WM_Key_Delete))
    {
      rd_request_frame();
      cfg_node_release(rd_state->cfg, cfg_node_from_id(rd_state->bind_change_binding_id));
      rd_state->bind_change_active = 0;
    }
    for(WM_Event *event = events.first, *next = 0; event != 0; event = next)
    {
      if(event->kind == WM_EventKind_Press &&
         event->key != WM_Key_Esc &&
         event->key != WM_Key_Delete &&
         event->key != WM_Key_LeftMouseButton &&
         event->key != WM_Key_RightMouseButton &&
         event->key != WM_Key_MiddleMouseButton &&
         event->key != WM_Key_Ctrl &&
         event->key != WM_Key_Alt &&
         event->key != WM_Key_Shift)
      {
        rd_state->bind_change_active = 0;
        CFG_Node *binding = cfg_node_from_id(rd_state->bind_change_binding_id);
        if(binding == &cfg_nil_node)
        {
          CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
          CFG_Node *keybindings = cfg_node_child_from_string_or_alloc(rd_state->cfg, user, str8_lit("keybindings"));
          binding = cfg_node_new(rd_state->cfg, keybindings, str8_lit(""));
        }
        cfg_node_release_all_children(rd_state->cfg, binding);
        cfg_node_new(rd_state->cfg, binding, rd_state->bind_change_cmd_name);
        cfg_node_new(rd_state->cfg, binding, wm_key_cfg_name_table[event->key]);
        if(event->modifiers & WM_Modifier_Ctrl)  { cfg_node_new(rd_state->cfg, binding, str8_lit("ctrl")); }
        if(event->modifiers & WM_Modifier_Shift) { cfg_node_new(rd_state->cfg, binding, str8_lit("shift")); }
        if(event->modifiers & WM_Modifier_Alt)   { cfg_node_new(rd_state->cfg, binding, str8_lit("alt")); }
        U32 codepoint = wm_codepoint_from_modifiers_and_key(event->modifiers, event->key);
        wm_text(&events, event->window, codepoint);
        wm_eat_event(&events, event);
        rd_request_frame();
        break;
      }
    }
  }
  
  //////////////////////////////
  //- rjf: build key map from config
  //
  ProfScope("build key map from config")
  {
    rd_state->key_map = cfg_key_map_from_cfg(rd_frame_arena());
  }
  
  //////////////////////////////
  //- rjf: consume events
  //
  ProfScope("consume events")
  {
    for(WM_Event *event = events.first, *next = 0;
        event != 0;
        event = next)
      RD_RegsScope()
    {
      next = event->next;
      RD_WindowState *ws = rd_window_state_from_os_handle(event->window);
      if(ws != 0 && ws != rd_window_state_from_cfg(cfg_node_from_id(rd_regs()->window)))
      {
        Temp scratch = scratch_begin(0, 0);
        CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, cfg_node_from_id(ws->cfg_id));
        rd_regs()->window = ws->cfg_id;
        rd_regs()->panel  = panel_tree.focused->cfg->id;
        rd_regs()->tab    = panel_tree.focused->selected_tab->id;
        rd_regs()->view   = panel_tree.focused->selected_tab->id;
        scratch_end(scratch);
      }
      B32 take = 0;
      
      //- rjf: try drag/drop drop-kickoff
      if(rd_drag_is_active() && event->kind == WM_EventKind_Release && event->key == WM_Key_LeftMouseButton)
      {
        rd_state->drag_drop_state = RD_DragDropState_Dropping;
      }
      
      //- rjf: try window close
      if(!take && event->kind == WM_EventKind_WindowClose && ws != 0)
      {
        take = 1;
        rd_cmd(RD_CmdKind_Exit);
      }
      
      //- rjf: try menu bar operations
      if(rd_state->alt_menu_bar_enabled && wm_window_is_focused(ws->os))
      {
        if(!take && event->kind == WM_EventKind_Press && event->key == WM_Key_Alt && event->modifiers == 0 && event->is_repeat == 0)
        {
          take = 1;
          rd_request_frame();
          ws->menu_bar_focused_on_press = ws->menu_bar_focused;
          ws->menu_bar_key_held = 1;
          ws->menu_bar_focus_press_started = 1;
        }
        if(!take && event->kind == WM_EventKind_Release && event->key == WM_Key_Alt && event->modifiers == 0 && event->is_repeat == 0)
        {
          take = 1;
          rd_request_frame();
          ws->menu_bar_key_held = 0;
        }
        if(ws->menu_bar_focused && event->kind == WM_EventKind_Press && event->key == WM_Key_Alt && event->modifiers == 0 && event->is_repeat == 0)
        {
          take = 1;
          rd_request_frame();
          ws->menu_bar_focused = 0;
        }
        else if(ws->menu_bar_focus_press_started && !ws->menu_bar_focused && event->kind == WM_EventKind_Release && event->modifiers == 0 && event->key == WM_Key_Alt && event->is_repeat == 0)
        {
          take = 1;
          rd_request_frame();
          ws->menu_bar_focused = !ws->menu_bar_focused_on_press;
          ws->menu_bar_focus_press_started = 0;
        }
        else if(event->kind == WM_EventKind_Press && event->key == WM_Key_Esc && ws->menu_bar_focused && !ui_any_ctx_menu_is_open())
        {
          take = 1;
          rd_request_frame();
          ws->menu_bar_focused = 0;
        }
      }
      
      //- rjf: try hotkey presses
      if(!take && event->kind == WM_EventKind_Press)
      {
        CFG_Binding binding = {event->key, event->modifiers};
        CFG_KeyMapNodePtrList key_map_nodes = cfg_key_map_node_ptr_list_from_binding(scratch.arena, rd_state->key_map, binding);
        if(key_map_nodes.first != 0)
        {
          U32 hit_char = wm_codepoint_from_modifiers_and_key(event->modifiers, event->key);
          if((allow_text_hotkeys || hit_char == 0 || (hit_char == '\n' && allow_text_multiline_hotkeys)))
          {
            String8 cmd_name = key_map_nodes.first->v->name;
            for(U64 idx = 0; idx < ArrayCount(rd_binding_version_remap_old_name_table); idx += 1)
            {
              if(str8_match(rd_binding_version_remap_old_name_table[idx], cmd_name, StringMatchFlag_CaseInsensitive))
              {
                cmd_name = rd_binding_version_remap_new_name_table[idx];
              }
            }
            rd_cmd(RD_CmdKind_RunCommand, .cmd_name = cmd_name);
            wm_text(&events, event->window, hit_char);
            next = event->next;
            take = 1;
            if(event->modifiers & WM_Modifier_Alt)
            {
              ws->menu_bar_focus_press_started = 0;
            }
          }
        }
        else if(WM_Key_F1 <= event->key && event->key <= WM_Key_F19)
        {
          ws->menu_bar_focus_press_started = 0;
        }
        rd_request_frame();
      }
      
      //- rjf: try text events
      if(!take && event->kind == WM_EventKind_Text && (event->character != '\n' || !allow_text_multiline_hotkeys))
      {
        String32 insertion32 = str32(&event->character, 1);
        String8 insertion8 = str8_from_32(scratch.arena, insertion32);
        rd_cmd(RD_CmdKind_InsertText, .string = insertion8);
        rd_request_frame();
        take = 1;
        if(event->modifiers & WM_Modifier_Alt)
        {
          ws->menu_bar_focus_press_started = 0;
        }
      }
      
      //- rjf: do fall-through
      if(!take)
      {
        take = 1;
        rd_cmd(RD_CmdKind_WMEvent, .wm_event = event);
      }
      
      //- rjf: take
      if(take)
      {
        wm_eat_event(&events, event);
      }
    }
  }
  
  //////////////////////////////
  //- rjf: loop - consume events in core, tick engine, and repeat
  //
  D_Handle find_thread_retry = {0};
  RD_Cmd *cmd = 0;
  ProfScope("loop - consume events in core, tick engine, and repeat") for(U64 cmd_process_loop_idx = 0; cmd_process_loop_idx < 3; cmd_process_loop_idx += 1)
  {
    ////////////////////////////
    //- rjf: gather all unique debug info keys, build map
    //
    typedef struct DbgInfoNode DbgInfoNode;
    struct DbgInfoNode
    {
      DbgInfoNode *hash_next;
      DbgInfoNode *order_next;
      DI_Key key;
      U64 idx;
      String8 path;
    };
    U64 dbg_info_slots_count = 4096;
    DbgInfoNode **dbg_info_slots = push_array(scratch.arena, DbgInfoNode *, dbg_info_slots_count);
    DbgInfoNode *first_dbg_info = 0;
    DbgInfoNode *last_dbg_info = 0;
    U64 dbg_infos_count = 0;
    {
      CFG_NodePtrList dbg_infos = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("debug_info"));
      for EachNode(n, CFG_NodePtrNode, dbg_infos.first)
      {
        CFG_Node *di = n->v;
        if(rd_cfg_is_project_filtered(di)) { continue; }
        String8 path = rd_path_from_cfg(di);
        CFG_Node *timestamp_node = cfg_node_child_from_string(di, str8_lit("timestamp"));
        U64 timestamp = 0;
        try_u64_from_str8_c_rules(timestamp_node->first->string, &timestamp);
        DI_Key key = di_key_from_path_timestamp(path, timestamp);
        U64 hash = u64_hash_from_str8(str8_struct(&key));
        U64 slot_idx = hash%dbg_info_slots_count;
        DbgInfoNode *node = 0;
        for(DbgInfoNode *n = dbg_info_slots[slot_idx]; n != 0; n = n->hash_next)
        {
          if(di_key_match(n->key, key))
          {
            node = n;
            break;
          }
        }
        if(node == 0)
        {
          node = push_array(scratch.arena, DbgInfoNode, 1);
          SLLStackPush_N(dbg_info_slots[slot_idx], node, hash_next);
          SLLQueuePush_N(first_dbg_info, last_dbg_info, node, order_next);
          node->key = key;
          node->idx = dbg_infos_count;
          node->path = path;
          dbg_infos_count += 1;
        }
      }
    }
    
    ////////////////////////////
    //- rjf: unpack basic evaluation context
    //
    ProfBegin("unpack eval-dependent info");
    D_Entity *process = d_entity_from_handle(rd_regs()->process);
    D_Entity *thread = d_entity_from_handle(rd_regs()->thread);
    Arch arch = thread->arch;
    E_Space primary_space = rd_eval_space_from_ctrl_entity(process, D_EvalSpaceKind_Entity);
    U64 unwind_count = rd_regs()->unwind_count;
    U64 rip_vaddr = d_cached_ip_from_thread_unwind(thread, unwind_count);
    D_Entity *module = d_module_from_process_vaddr(process, rip_vaddr);
    U64 rip_voff = d_voff_from_vaddr(module, rip_vaddr);
    ProfEnd();
    
    ////////////////////////////
    //- rjf: produce all debug infos
    //
    U64 eval_dbg_infos_count = Max(1, dbg_infos_count);
    E_DbgInfo *eval_dbg_infos = push_array(scratch.arena, E_DbgInfo, eval_dbg_infos_count);
    E_DbgInfo *eval_dbg_infos_primary = &eval_dbg_infos[0];
    E_String2NumMap *eval_dbg_info_from_name_map = push_array(scratch.arena, E_String2NumMap, 1);
    eval_dbg_info_from_name_map[0] = e_string2num_map_make(scratch.arena, eval_dbg_infos_count*2);
    MemoryCopyStruct(eval_dbg_infos_primary, &e_dbg_info_nil);
    {
      U64 idx = 0;
      for(DbgInfoNode *n = first_dbg_info; n != 0; n = n->order_next)
      {
        eval_dbg_infos[idx].dbgi_key = n->key;
        eval_dbg_infos[idx].rdi = di_rdi_from_key(rd_state->frame_access, n->key, 0, 0);
        eval_dbg_infos[idx].name = n->path;
        e_string2num_map_insert(scratch.arena, eval_dbg_info_from_name_map, n->path, idx+1);
        e_string2num_map_insert(scratch.arena, eval_dbg_info_from_name_map, str8_skip_last_slash(n->path), idx+1);
        idx += 1;
      }
    }
    
    ////////////////////////////
    //- rjf: produce all eval modules
    //
    D_EntityArray all_modules = d_entity_array_from_kind(D_EntityKind_Module);
    U64 eval_modules_count = Max(1, all_modules.count);
    E_Module *eval_modules = push_array(scratch.arena, E_Module, eval_modules_count);
    E_Module *eval_modules_primary = &e_module_nil;
    E_String2NumMap *eval_module_from_name_map = push_array(scratch.arena, E_String2NumMap, 1);
    eval_module_from_name_map[0] = e_string2num_map_make(scratch.arena, eval_modules_count*2);
    ProfScope("produce all eval modules")
    {
      for EachIndex(eval_module_idx, all_modules.count)
      {
        D_Entity *m = all_modules.v[eval_module_idx];
        DI_Key dbgi_key = d_dbgi_key_from_module(m);
        
        // rjf: dbgi key -> eval dbg info num
        U32 dbg_info_num = 0;
        {
          U64 hash = u64_hash_from_str8(str8_struct(&dbgi_key));
          U64 slot_idx = hash%dbg_info_slots_count;
          for(DbgInfoNode *n = dbg_info_slots[slot_idx]; n != 0; n = n->hash_next)
          {
            if(di_key_match(n->key, dbgi_key))
            {
              dbg_info_num = n->idx+1;
              break;
            }
          }
        }
        
        // rjf: fill
        eval_modules[eval_module_idx].vaddr_range  = m->vaddr_range;
        eval_modules[eval_module_idx].arch         = m->arch;
        eval_modules[eval_module_idx].dbg_info_num = dbg_info_num;
        eval_modules[eval_module_idx].space        = rd_eval_space_from_ctrl_entity(d_entity_ancestor_from_kind(m, D_EntityKind_Process), D_EvalSpaceKind_Entity);
        eval_modules[eval_module_idx].name         = m->string;
        if(module == m)
        {
          eval_modules_primary = &eval_modules[eval_module_idx];
          eval_dbg_infos_primary = (0 < dbg_info_num && dbg_info_num <= eval_dbg_infos_count) ? &eval_dbg_infos[dbg_info_num-1] : &e_dbg_info_nil;
        }
        e_string2num_map_insert(scratch.arena, eval_module_from_name_map, m->string, eval_module_idx+1);
        e_string2num_map_insert(scratch.arena, eval_module_from_name_map, str8_skip_last_slash(m->string), eval_module_idx+1);
      }
    }
    
    ////////////////////////////
    //- rjf: begin evaluation
    //
    e_select_cache(rd_state->eval_cache);
    
    ////////////////////////////
    //- rjf: build base evaluation context
    //
    E_BaseCtx *eval_base_ctx = push_array(scratch.arena, E_BaseCtx, 1);
    {
      E_BaseCtx *ctx = eval_base_ctx;
      
      //- rjf: fill instruction pointer info
      ctx->thread_ip_voff      = rip_voff;
      ctx->thread_reg_space    = rd_eval_space_from_ctrl_entity(thread, D_EvalSpaceKind_Entity);
      ctx->thread_process_space= rd_eval_space_from_ctrl_entity(process, D_EvalSpaceKind_Entity);
      ctx->thread_arch         = thread->arch;
      ctx->thread_unwind_count = unwind_count;
      
      //- rjf: fill debug infos
      ctx->dbg_infos              = eval_dbg_infos;
      ctx->dbg_infos_count        = eval_dbg_infos_count;
      ctx->primary_dbg_info       = eval_dbg_infos_primary;
      ctx->dbg_info_from_name_map = eval_dbg_info_from_name_map;
      
      //- rjf: fill modules
      ctx->modules                = eval_modules;
      ctx->modules_count          = eval_modules_count;
      ctx->primary_module         = eval_modules_primary;
      ctx->module_from_name_map   = eval_module_from_name_map;
      
      //- rjf: fill space hooks
      ctx->space_gen   = rd_eval_space_gen;
      ctx->space_read  = rd_eval_space_read;
      ctx->space_write = rd_eval_space_write;
    }
    e_select_base_ctx(eval_base_ctx);
    
    ////////////////////////////
    //- rjf: build extra types & maps
    //
    E_String2ExprMap *macro_map = push_array(scratch.arena, E_String2ExprMap, 1);
    macro_map[0] = e_string2expr_map_make(scratch.arena, 512);
    E_AutoHookMap *auto_hook_map = push_array(scratch.arena, E_AutoHookMap, 1);
    auto_hook_map[0] = e_auto_hook_map_make(scratch.arena, 512);
    rd_state->meta_name2type_map = push_array(rd_frame_arena(), E_String2TypeKeyMap, 1);
    rd_state->meta_name2type_map[0] = e_string2typekey_map_make(rd_frame_arena(), 256);
    EV_ExpandRuleTable *expand_rule_table = push_array(scratch.arena, EV_ExpandRuleTable, 1);
    rd_state->view_ui_rule_map = rd_view_ui_rule_map_make(scratch.arena, 512);
    ProfScope("build extra types & maps")
    {
      //- rjf: add macros for command groups
      {
        String8 names[] =
        {
          s("commands"),
          s("tab_commands"),
          s("text_pt_commands"),
          s("disasm_pt_commands"),
          s("text_range_commands"),
          s("memory_eval_commands"),
          s("module_commands"),
        };
        for EachElement(idx, names)
        {
          String8 name = names[idx];
          E_TypeKey type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                               .flags = E_TypeFlag_StubSingleLineExpansion,
                                               .name = name,
                                               .access = E_TYPE_ACCESS_FUNCTION_NAME(commands),
                                               .expand =
                                               {
                                                 .info  = E_TYPE_EXPAND_INFO_FUNCTION_NAME(commands),
                                                 .range = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(commands),
                                               });
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          expr->type_key = type_key;
          expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
          e_string2expr_map_insert(scratch.arena, macro_map, name, expr);
        }
      }
      
      //- rjf: add macro for themes
      {
        String8 names[] =
        {
          str8_lit("themes"),
        };
        for EachElement(idx, names)
        {
          String8 name = names[idx];
          E_TypeKey type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                               .flags = E_TypeFlag_StubSingleLineExpansion,
                                               .name = name,
                                               .access = E_TYPE_ACCESS_FUNCTION_NAME(themes),
                                               .expand =
                                               {
                                                 .info  = E_TYPE_EXPAND_INFO_FUNCTION_NAME(themes),
                                                 .range = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(themes),
                                               });
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          expr->type_key = type_key;
          expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
          e_string2expr_map_insert(scratch.arena, macro_map, name, expr);
        }
      }
      
      //- rjf: add macro for views
      {
        String8 names[] =
        {
          str8_lit("views"),
        };
        for EachElement(idx, names)
        {
          String8 name = names[idx];
          E_TypeKey type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                               .flags = E_TypeFlag_StubSingleLineExpansion,
                                               .name = name,
                                               .access = E_TYPE_ACCESS_FUNCTION_NAME(views),
                                               .expand =
                                               {
                                                 .info  = E_TYPE_EXPAND_INFO_FUNCTION_NAME(views),
                                                 .range = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(views),
                                               });
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          expr->type_key = type_key;
          expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
          e_string2expr_map_insert(scratch.arena, macro_map, name, expr);
        }
      }
      
      //- rjf: build schema types & cache (name -> type) mapping
      for EachElement(idx, rd_name_schema_info_table)
      {
        String8 name = rd_name_schema_info_table[idx].name;
        E_TypeKey type_key = e_type_key_cons(.name = name,
                                             .kind = E_TypeKind_Set,
                                             .irext  = E_TYPE_IREXT_FUNCTION_NAME(schema),
                                             .access = E_TYPE_ACCESS_FUNCTION_NAME(schema),
                                             .expand =
                                             {
                                               .info  = E_TYPE_EXPAND_INFO_FUNCTION_NAME(schema),
                                               .range = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(schema),
                                             });
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, name, type_key);
      }
      
      //- rjf: add macro for top-level config root
      {
        String8 name = str8_lit("config");
        E_TypeKey type_key = e_type_key_cons(.name = name,
                                             .kind = E_TypeKind_Set,
                                             .access = E_TYPE_ACCESS_FUNCTION_NAME(cfgs));
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->type_key = type_key;
        expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
        e_string2expr_map_insert(scratch.arena, macro_map, name, expr);
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, name, type_key);
      }
      
      //- rjf: add macro for top-level control root
      {
        String8 name = str8_lit("control");
        E_TypeKey type_key = e_type_key_cons(.name = name,
                                             .kind = E_TypeKind_Set,
                                             .access = E_TYPE_ACCESS_FUNCTION_NAME(control));
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->type_key = type_key;
        expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
        e_string2expr_map_insert(scratch.arena, macro_map, name, expr);
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, name, type_key);
      }
      
      //- rjf: add macros for config "slice" collections (targets, breakpoints, etc.)
      String8 evallable_cfg_names[] =
      {
        str8_lit("breakpoint"),
        str8_lit("watch_pin"),
        str8_lit("target"),
        str8_lit("debug_info"),
        str8_lit("file_path_map"),
        str8_lit("type_view"),
        str8_lit("recent_project"),
      };
      for EachElement(cfg_name_idx, evallable_cfg_names)
      {
        String8 cfg_name = evallable_cfg_names[cfg_name_idx];
        String8 collection_name = rd_plural_from_code_name(cfg_name);
        E_TypeKey collection_type_key = e_type_key_cons(.kind = E_TypeKind_Set, .name = collection_name,
                                                        .irext = E_TYPE_IREXT_FUNCTION_NAME(cfgs_slice),
                                                        .access = E_TYPE_ACCESS_FUNCTION_NAME(cfgs_slice),
                                                        .expand =
                                                        {
                                                          .info = E_TYPE_EXPAND_INFO_FUNCTION_NAME(cfgs_slice),
                                                          .range= E_TYPE_EXPAND_RANGE_FUNCTION_NAME(cfgs_slice),
                                                          .id_from_num = E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(cfgs_slice),
                                                          .num_from_id = E_TYPE_EXPAND_NUM_FROM_ID_FUNCTION_NAME(cfgs_slice),
                                                        });
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->type_key = collection_type_key;
        expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
        e_string2expr_map_insert(scratch.arena, macro_map, collection_name, expr);
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, collection_name, collection_type_key);
      }
      
      //- rjf: add macros for evallable top-level individual config entity trees -
      // things with names either explicitly attached, or that we can infer
      for EachElement(idx, rd_name_schema_info_table)
      {
        String8 name = rd_name_schema_info_table[idx].name;
        MD_NodePtrList schemas = cfg_schemas_from_name(scratch.arena, rd_state->cfg_schema_table, name);
        B32 is_individually_evallable = 0;
        for(MD_NodePtrNode *n = schemas.first; n != 0; n = n->next)
        {
          if(md_node_has_child(n->v, str8_lit("label"), 0) ||
             md_node_has_child(n->v, str8_lit("executable"), 0))
          {
            is_individually_evallable = 1;
            break;
          }
        }
        if(is_individually_evallable)
        {
          E_TypeKey type_key = e_string2typekey_map_lookup(rd_state->meta_name2type_map, name);
          CFG_NodePtrList cfgs = cfg_node_top_level_list_from_string(scratch.arena, name);
          for(CFG_NodePtrNode *n = cfgs.first; n != 0; n = n->next)
          {
            CFG_Node *cfg = n->v;
            String8 label = rd_label_from_cfg(cfg);
            if(label.size != 0)
            {
              E_Space space = rd_eval_space_from_cfg(cfg);
              E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
              expr->space    = space;
              expr->mode     = E_Mode_Offset;
              expr->type_key = type_key;
              e_string2expr_map_insert(scratch.arena, macro_map, label, expr);
            }
          }
        }
      }
      
      //- rjf: add macros for windows/tabs
      CFG_NodePtrList watch_tabs = {0};
      {
        CFG_NodePtrList windows = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("window"));
        for(CFG_NodePtrNode *n = windows.first; n != 0; n = n->next)
        {
          CFG_Node *window = n->v;
          {
            E_TypeKey type_key = e_string2typekey_map_lookup(rd_state->meta_name2type_map, window->string);
            E_Space space = rd_eval_space_from_cfg(window);
            E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
            expr->space    = space;
            expr->mode     = E_Mode_Offset;
            expr->type_key = type_key;
            e_string2expr_map_insert(scratch.arena, macro_map, push_str8f(scratch.arena, "query:config.$%I64x", window->id), expr);
          }
          CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
          for(CFG_PanelNode *p = panel_tree.root;
              p != &cfg_nil_panel_node;
              p = cfg_panel_node_rec__depth_first_pre(panel_tree.root, p).next)
          {
            for(CFG_NodePtrNode *tab_n = p->tabs.first; tab_n != 0; tab_n = tab_n->next)
            {
              CFG_Node *tab = tab_n->v;
              E_TypeKey type_key = e_string2typekey_map_lookup(rd_state->meta_name2type_map, tab->string);
              E_Space space = rd_eval_space_from_cfg(tab);
              E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
              expr->space    = space;
              expr->mode     = E_Mode_Offset;
              expr->type_key = type_key;
              e_string2expr_map_insert(scratch.arena, macro_map, push_str8f(scratch.arena, "query:config.$%I64x", tab->id), expr);
              if(str8_match(tab->string, str8_lit("watch"), 0))
              {
                cfg_node_ptr_list_push(scratch.arena, &watch_tabs, tab);
              }
            }
          }
        }
      }
      
      //- rjf: add macros for all watches in all watch tabs which define identifiers
      for(CFG_NodePtrNode *n = watch_tabs.first; n != 0; n = n->next)
      {
        CFG_Node *watch_tab = n->v;
        for(CFG_Node *child = watch_tab->first; child != &cfg_nil_node; child = child->next)
        {
          if(rd_cfg_is_project_filtered(child))
          {
            continue;
          }
          if(str8_match(child->string, str8_lit("watch_expression"), 0))
          {
            CFG_Node *watch = child;
            String8 expr = cfg_node_child_from_string(watch, s("expression"))->first->string;
            E_Parse parse = e_parse_from_string(expr);
            if(parse.msgs.max_kind == E_MsgKind_Null)
            {
              for(E_Expr *expr = parse.expr; expr != &e_expr_nil; expr = expr->next)
              {
                typedef struct ExprWalkTask ExprWalkTask;
                struct ExprWalkTask
                {
                  ExprWalkTask *next;
                  E_Expr *expr;
                };
                ExprWalkTask start_task = {0, expr};
                ExprWalkTask *first_task = &start_task;
                ExprWalkTask *last_task = first_task;
                for(ExprWalkTask *t = first_task; t != 0; t = t->next)
                {
                  switch(t->expr->kind)
                  {
                    case E_ExprKind_Call:{}break;
                    case E_ExprKind_Define:
                    {
                      E_Expr *lhs = t->expr->first;
                      E_Expr *rhs = lhs->next;
                      if(lhs->kind == E_ExprKind_LeafIdentifier)
                      {
                        e_string2expr_map_insert(scratch.arena, macro_map, lhs->string, rhs);
                      }
                    }break;
                    default:
                    {
                      for(E_Expr *child = t->expr->first; child != &e_expr_nil; child = child->next)
                      {
                        ExprWalkTask *task = push_array(scratch.arena, ExprWalkTask, 1);
                        SLLQueuePush(first_task, last_task, task);
                        task->expr = child;
                      }
                    }break;
                  }
                }
              }
            }
          }
        }
      }
      
      //- rjf: add macros for user/project
      {
        E_TypeKey type_key = e_string2typekey_map_lookup(rd_state->meta_name2type_map, str8_lit("user"));
        E_Space space = rd_eval_space_from_cfg(cfg_node_child_from_string(cfg_node_root(), str8_lit("user")));
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->space    = space;
        expr->mode     = E_Mode_Offset;
        expr->type_key = type_key;
        e_string2expr_map_insert(scratch.arena, macro_map, str8_lit("user_settings"), expr);
      }
      {
        E_TypeKey type_key = e_string2typekey_map_lookup(rd_state->meta_name2type_map, str8_lit("project"));
        E_Space space = rd_eval_space_from_cfg(cfg_node_child_from_string(cfg_node_root(), str8_lit("project")));
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->space    = space;
        expr->mode     = E_Mode_Offset;
        expr->type_key = type_key;
        e_string2expr_map_insert(scratch.arena, macro_map, str8_lit("project_settings"), expr);
      }
      
      //- rjf: add macros for evallable control entities
      String8 evallable_ctrl_names[] =
      {
        str8_lit("server"),
        str8_lit("process"),
        str8_lit("thread"),
        str8_lit("module"),
      };
      for EachElement(idx, evallable_ctrl_names)
      {
        String8 name = evallable_ctrl_names[idx];
        D_EntityKind kind = d_entity_kind_from_string(name);
        D_EntityArray array = d_entity_array_from_kind(kind);
        E_TypeKey type_key = e_string2typekey_map_lookup(rd_state->meta_name2type_map, name);
        for EachIndex(idx, array.count)
        {
          D_Entity *entity = array.v[idx];
          E_Space space = rd_eval_space_from_ctrl_entity(entity, RD_EvalSpaceKind_MetaCtrlEntity);
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          expr->space    = space;
          expr->mode     = E_Mode_Offset;
          expr->type_key = type_key;
          if(entity->string.size != 0)
          {
            e_string2expr_map_insert(scratch.arena, macro_map, entity->string, expr);
          }
          if(kind == D_EntityKind_Server && entity->handle.server_id == D_ServerID_LocalHost)
          {
            e_string2expr_map_insert(scratch.arena, macro_map, str8_lit("local_server"), expr);
          }
          if(kind == D_EntityKind_Thread && d_handle_match(rd_base_regs()->thread, entity->handle))
          {
            e_string2expr_map_insert(scratch.arena, macro_map, str8_lit("current_thread"), expr);
          }
          if(kind == D_EntityKind_Process && d_handle_match(rd_base_regs()->process, entity->handle))
          {
            e_string2expr_map_insert(scratch.arena, macro_map, s("current_process"), expr);
          }
          if(kind == D_EntityKind_Module && d_handle_match(rd_base_regs()->module, entity->handle))
          {
            e_string2expr_map_insert(scratch.arena, macro_map, str8_lit("current_module"), expr);
          }
          if(kind == D_EntityKind_Process)
          {
            String8 pid_string = str8f(scratch.arena, "process_%I64u", entity->os_id);
            e_string2expr_map_insert(scratch.arena, macro_map, pid_string, expr);
          }
        }
      }
      
      //- rjf: add macros for all ctrl entity collections
      for EachElement(ctrl_name_idx, evallable_ctrl_names)
      {
        String8 kind_name = evallable_ctrl_names[ctrl_name_idx];
        String8 collection_name = rd_plural_from_code_name(kind_name);
        E_TypeKey collection_type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                                        .name = collection_name,
                                                        .access = E_TYPE_ACCESS_FUNCTION_NAME(ctrl_entities),
                                                        .expand =
                                                        {
                                                          .info   = E_TYPE_EXPAND_INFO_FUNCTION_NAME(ctrl_entities),
                                                          .range  = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(ctrl_entities)
                                                        });
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->type_key = collection_type_key;
        expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
        e_string2expr_map_insert(scratch.arena, macro_map, collection_name, expr);
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, collection_name, collection_type_key);
      }
      
      //- rjf: add macro for call stack tree
#if 0
      {
        String8 collection_name = str8_lit("call_stack_tree");
        E_TypeKey collection_type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                                        .name = collection_name,
                                                        .flags = E_TypeFlag_StubSingleLineExpansion|E_TypeFlag_ArrayLikeExpansion,
                                                        .access = E_TYPE_ACCESS_FUNCTION_NAME(call_stack_tree),
                                                        .expand =
                                                        {
                                                          .info   = E_TYPE_EXPAND_INFO_FUNCTION_NAME(call_stack_tree),
                                                          .range  = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(call_stack_tree)
                                                        });
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafValue, r1u64(0, 0));
        expr->value.u64 = 1;
        expr->type_key = collection_type_key;
        expr->space = e_space_make(RD_EvalSpaceKind_MetaCallStackTree);
        e_string2expr_map_insert(scratch.arena, macro_map, collection_name, expr);
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, collection_name, collection_type_key);
      }
#endif
      
      //- rjf: add macro / lookup rules for unattached processes
      {
        String8 collection_name = str8_lit("unattached_processes");
        E_TypeKey collection_type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                                        .name = collection_name,
                                                        .flags = E_TypeFlag_StubSingleLineExpansion,
                                                        .access = E_TYPE_ACCESS_FUNCTION_NAME(unattached_processes),
                                                        .expand =
                                                        {
                                                          .info   = E_TYPE_EXPAND_INFO_FUNCTION_NAME(unattached_processes),
                                                          .range  = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(unattached_processes)
                                                        });
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->type_key = collection_type_key;
        expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
        e_string2expr_map_insert(scratch.arena, macro_map, collection_name, expr);
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, collection_name, collection_type_key);
      }
      
      //- rjf: add macro for 'call_stack' -> 'query:current_thread.callstack'
      {
        E_Expr *expr = e_parse_from_string(str8_lit("query:current_thread.call_stack")).expr;
        e_string2expr_map_insert(scratch.arena, macro_map, str8_lit("call_stack"), expr);
      }
      
      
      //- rjf: add types for sets
      {
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, str8_lit("environment"),
                                    e_type_key_cons(.kind = E_TypeKind_Set,
                                                    .name = str8_lit("environment"),
                                                    .irext  = E_TYPE_IREXT_FUNCTION_NAME(environment),
                                                    .access = E_TYPE_ACCESS_FUNCTION_NAME(environment),
                                                    .expand =
                                                    {
                                                      .info        = E_TYPE_EXPAND_INFO_FUNCTION_NAME(environment),
                                                      .range       = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(environment),
                                                      .id_from_num = E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(environment),
                                                      .num_from_id = E_TYPE_EXPAND_NUM_FROM_ID_FUNCTION_NAME(environment),
                                                    }));
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, str8_lit("watch_expressions"),
                                    e_type_key_cons(.kind = E_TypeKind_Set,
                                                    .flags = E_TypeFlag_EditableChildren|E_TypeFlag_StubSingleLineExpansion,
                                                    .name = str8_lit("watch_expressions"),
                                                    .irext  = E_TYPE_IREXT_FUNCTION_NAME(watches),
                                                    .access = E_TYPE_ACCESS_FUNCTION_NAME(watches),
                                                    .expand =
                                                    {
                                                      .info        = E_TYPE_EXPAND_INFO_FUNCTION_NAME(watches),
                                                      .range       = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(watches),
                                                      .id_from_num = E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(watches),
                                                      .num_from_id = E_TYPE_EXPAND_NUM_FROM_ID_FUNCTION_NAME(watches),
                                                    }));
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, str8_lit("peek_types"),
                                    e_type_key_cons(.kind = E_TypeKind_Set,
                                                    .flags = E_TypeFlag_EditableChildren,
                                                    .name = str8_lit("peek_types"),
                                                    .irext  = E_TYPE_IREXT_FUNCTION_NAME(peek_types),
                                                    .access = E_TYPE_ACCESS_FUNCTION_NAME(peek_types),
                                                    .expand =
                                                    {
                                                      .info        = E_TYPE_EXPAND_INFO_FUNCTION_NAME(peek_types),
                                                      .range       = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(peek_types),
                                                      .id_from_num = E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(peek_types),
                                                      .num_from_id = E_TYPE_EXPAND_NUM_FROM_ID_FUNCTION_NAME(peek_types),
                                                    }));
        e_string2typekey_map_insert(rd_frame_arena(),
                                    rd_state->meta_name2type_map,
                                    str8_lit("call_stack_frame"),
                                    e_type_key_cons(.kind = E_TypeKind_Set,
                                                    .name = str8_lit("call_stack_frame"),
                                                    .irext  = E_TYPE_IREXT_FUNCTION_NAME(call_stack_frame),
                                                    .access = E_TYPE_ACCESS_FUNCTION_NAME(call_stack_frame),
                                                    .expand =
                                                    {
                                                      .info    = E_TYPE_EXPAND_INFO_FUNCTION_NAME(call_stack_frame),
                                                      .range   = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(call_stack_frame),
                                                    }));
        e_string2typekey_map_insert(rd_frame_arena(),
                                    rd_state->meta_name2type_map,
                                    str8_lit("call_stack"),
                                    e_type_key_cons(.kind = E_TypeKind_Set,
                                                    .name = str8_lit("call_stack"),
                                                    .irext  = E_TYPE_IREXT_FUNCTION_NAME(call_stack),
                                                    .access = E_TYPE_ACCESS_FUNCTION_NAME(call_stack),
                                                    .expand =
                                                    {
                                                      .info    = E_TYPE_EXPAND_INFO_FUNCTION_NAME(call_stack),
                                                    }));
        e_string2typekey_map_insert(rd_frame_arena(), rd_state->meta_name2type_map, str8_lit("theme_colors"),
                                    e_type_key_cons(.kind = E_TypeKind_Set,
                                                    .flags = E_TypeFlag_StubSingleLineExpansion,
                                                    .name = str8_lit("theme_colors"),
                                                    .irext  = E_TYPE_IREXT_FUNCTION_NAME(cfgs_slice),
                                                    .access = E_TYPE_ACCESS_FUNCTION_NAME(cfgs_slice),
                                                    .expand =
                                                    {
                                                      .info        = E_TYPE_EXPAND_INFO_FUNCTION_NAME(cfgs_query),
                                                      .range       = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(cfgs_slice),
                                                      .id_from_num = E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(cfgs_slice),
                                                      .num_from_id = E_TYPE_EXPAND_NUM_FROM_ID_FUNCTION_NAME(cfgs_slice),
                                                    }));
      }
      
      //- rjf: add macro for collections with specific lookup rules (but no unique id rules)
      {
        struct
        {
          String8 name;
          E_TypeIRExtFunctionType *irext;
          E_TypeExpandInfoFunctionType *info;
          E_TypeExpandRangeFunctionType *range;
        }
        collection_infos[] =
        {
#define Collection1(name) {str8_lit_comp(#name), 0, E_TYPE_EXPAND_INFO_FUNCTION_NAME(name), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(name)}
#define Collection2(name) {str8_lit_comp(#name), E_TYPE_IREXT_FUNCTION_NAME(name), E_TYPE_EXPAND_INFO_FUNCTION_NAME(name), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(name)}
          Collection1(locals),
          Collection1(registers),
          Collection2(autos),
#undef Collection1
#undef Collection2
        };
        for EachElement(idx, collection_infos)
        {
          String8 collection_name = collection_infos[idx].name;
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          expr->type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                           .name = collection_name,
                                           .irext = collection_infos[idx].irext,
                                           .expand =
                                           {
                                             .info  = collection_infos[idx].info,
                                             .range = collection_infos[idx].range,
                                           });
          expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
          e_string2expr_map_insert(scratch.arena, macro_map, collection_name, expr);
        }
      }
      
      //- rjf: add macros for debug info table collections
      String8 debug_info_table_collection_names[] =
      {
        str8_lit_comp("procedures"),
        str8_lit_comp("thread_locals"),
        str8_lit_comp("constants"),
        str8_lit_comp("globals"),
        str8_lit_comp("types"),
        str8_lit_comp("source_files"),
      };
      for EachElement(idx, debug_info_table_collection_names)
      {
        String8 name = debug_info_table_collection_names[idx];
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->space = e_space_make(RD_EvalSpaceKind_MetaQuery);
        expr->type_key = e_type_key_cons(.kind = E_TypeKind_Set,
                                         .flags = E_TypeFlag_StubSingleLineExpansion,
                                         .name = name,
                                         .expand =
                                         {
                                           .info        = E_TYPE_EXPAND_INFO_FUNCTION_NAME(debug_info_table),
                                           .range       = E_TYPE_EXPAND_RANGE_FUNCTION_NAME(debug_info_table),
                                           .id_from_num = E_TYPE_EXPAND_ID_FROM_NUM_FUNCTION_NAME(debug_info_table),
                                           .num_from_id = E_TYPE_EXPAND_NUM_FROM_ID_FUNCTION_NAME(debug_info_table)
                                         });
        e_string2expr_map_insert(scratch.arena, macro_map, name, expr);
      }
      
      //- rjf: add macro for output logs
      {
        CFG_NodePtrList targets = cfg_node_top_level_list_from_string(scratch.arena, s("target"));
        for EachNode(n, CFG_NodePtrNode, targets.first)
        {
          Access *access = access_open();
          CFG_Node *target = n->v;
          CFG_Node *output_label = cfg_node_child_from_string(target, s("output_label"));
          String8 output_label_string = output_label->first->string;
          if(output_label_string.size == 0)
          {
            output_label_string = rd_default_setting_from_names(s("target"), s("output_label"));
          }
          C_ID id = {u128_hash_from_str8(output_label_string)};
          C_Key key = c_key_make(d_user_state->output_log_root, id);
          U128 hash = c_hash_from_key(key, 0);
          if(u128_match(hash, u128_zero()))
          {
            c_submit_data(key, 0, s(""));
          }
          String8 data = c_data_from_hash(access, hash);
          E_Space space = e_space_make(E_SpaceKind_HashStoreKey);
          space.u64_0 = key.root.u64[0];
          space.u128 = key.id.u128[0];
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          expr->space    = space;
          expr->mode     = E_Mode_Offset;
          expr->type_key = e_type_key_cons_array(e_type_key_basic(E_TypeKind_U8), data.size, 0);
          e_string2expr_map_insert(scratch.arena, macro_map, output_label_string, expr);
          access_close(access);
        }
      }
      
      //- rjf: (DEBUG) add macro for cfg strings
#if 0
      {
        struct
        {
          C_Key key;
          String8 name;
        }
        table[] =
        {
          {rd_state->user_cfg_string_key, str8_lit("raddbg_user_data")},
          {rd_state->project_cfg_string_key, str8_lit("raddbg_project_data")},
          {rd_state->cmdln_cfg_string_key, str8_lit("raddbg_command_line_data")},
          {rd_state->transient_cfg_string_key, str8_lit("raddbg_transient_data")},
        };
        for EachElement(idx, table)
        {
          Access *access = access_open();
          C_Key key = table[idx].key;
          U128 hash = c_hash_from_key(key, 0);
          String8 data = c_data_from_hash(access, hash);
          E_Space space = e_space_make(E_SpaceKind_HashStoreKey);
          E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
          space.u64_0 = key.root.u64[0];
          space.u128 = key.id.u128[0];
          expr->space    = space;
          expr->mode     = E_Mode_Offset;
          expr->type_key = e_type_key_cons_array(e_type_key_basic(E_TypeKind_U8), data.size, 0);
          e_string2expr_map_insert(scratch.arena, macro_map, table[idx].name, expr);
          access_close(access);
        }
      }
#endif
      
      //- rjf: choose set of lenses
      // TODO(rjf): @lenses generate via metaprogram
      struct
      {
        String8 name;
        B32 inherited_by_members;
        B32 inherited_by_elements;
        B32 array_like;
        E_TypeIRExtFunctionType *irext;
        E_TypeAccessFunctionType *access;
        E_TypeExpandRule expand;
        RD_ViewUIFunctionType *ui;
        EV_ExpandRuleInfoHookFunctionType *ev_expand;
      }
      lens_table[] =
      {
        {str8_lit("raw"),         0, 0, 0,        0, 0, {0}},
        {str8_lit("bin"),         1, 1, 0,        0, 0, {0}},
        {str8_lit("oct"),         1, 1, 0,        0, 0, {0}},
        {str8_lit("dec"),         1, 1, 0,        0, 0, {0}},
        {str8_lit("hex"),         1, 1, 0,        0, 0, {0}},
        {str8_lit("digits"),      1, 1, 0,        0, 0, {0}},
        {str8_lit("no_string"),   1, 1, 0,        0, 0, {0}},
        {str8_lit("no_char"),     1, 1, 0,        0, 0, {0}},
        {str8_lit("no_addr"),     1, 1, 0,        0, 0, {0}},
        {str8_lit("sequence"),    0, 0, 1,        0, 0, {E_TYPE_EXPAND_INFO_FUNCTION_NAME(sequence), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(sequence)}},
        {str8_lit("rows"),        0, 0, 0,        0, 0, {E_TYPE_EXPAND_INFO_FUNCTION_NAME(rows), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(rows)}},
        {str8_lit("columns"),     0, 0, 0,        0, 0, {0}},
        {str8_lit("flatten"),     0, 0, 0,        0, 0, {0}},
        {str8_lit("omit"),        0, 0, 0,        0, 0, {E_TYPE_EXPAND_INFO_FUNCTION_NAME(omit), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(omit)}},
        {str8_lit("range1"),      0, 0, 0,        0, 0, {0}},
        {str8_lit("array"),       0, 0, 1,        0, 0, {E_TYPE_EXPAND_INFO_FUNCTION_NAME(array), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(array)}},
        {str8_lit("slice"),       0, 0, 1,        E_TYPE_IREXT_FUNCTION_NAME(slice), E_TYPE_ACCESS_FUNCTION_NAME(slice), {E_TYPE_EXPAND_INFO_FUNCTION_NAME(slice), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(slice)}},
        {str8_lit("list"),        0, 0, 1,        E_TYPE_IREXT_FUNCTION_NAME(list), E_TYPE_ACCESS_FUNCTION_NAME(list), {E_TYPE_EXPAND_INFO_FUNCTION_NAME(list), E_TYPE_EXPAND_RANGE_FUNCTION_NAME(list)}},
        {str8_lit("text"),        0, 0, 0,        0, 0, {0}, RD_VIEW_UI_FUNCTION_NAME(text),              EV_EXPAND_RULE_INFO_FUNCTION_NAME(text)},
        {str8_lit("disasm"),      0, 0, 0,        0, 0, {0}, RD_VIEW_UI_FUNCTION_NAME(disasm),            EV_EXPAND_RULE_INFO_FUNCTION_NAME(disasm)},
        {str8_lit("memory"),      0, 0, 0,        0, 0, {0}, RD_VIEW_UI_FUNCTION_NAME(memory),            EV_EXPAND_RULE_INFO_FUNCTION_NAME(memory)},
        {str8_lit("bitmap"),      0, 0, 0,        0, 0, {0}, RD_VIEW_UI_FUNCTION_NAME(bitmap),            EV_EXPAND_RULE_INFO_FUNCTION_NAME(bitmap)},
        {str8_lit("color"),       0, 0, 0,        0, 0, {0}, RD_VIEW_UI_FUNCTION_NAME(color),             EV_EXPAND_RULE_INFO_FUNCTION_NAME(color)},
        {str8_lit("geo3d"),       0, 0, 0,        0, 0, {0}, RD_VIEW_UI_FUNCTION_NAME(geo3d),             EV_EXPAND_RULE_INFO_FUNCTION_NAME(geo3d)},
      };
      
      //- rjf: fill lenses in ev expand rule map, rd view ui rule map
      {
        for EachElement(idx, lens_table)
        {
          if(lens_table[idx].ui != 0)
          {
            rd_view_ui_rule_map_insert(scratch.arena, rd_state->view_ui_rule_map, lens_table[idx].name, lens_table[idx].ui);
          }
          if(lens_table[idx].ev_expand != 0)
          {
            ev_expand_rule_table_push_new(scratch.arena, expand_rule_table, lens_table[idx].name, lens_table[idx].ev_expand);
          }
        }
      }
      
      //- rjf: fill macros w/ types for lenses
      for EachElement(idx, lens_table)
      {
        E_TypeFlags type_flags = 0;
        if(lens_table[idx].inherited_by_members)
        {
          type_flags |= E_TypeFlag_InheritedByMembers;
        }
        if(lens_table[idx].inherited_by_elements)
        {
          type_flags |= E_TypeFlag_InheritedByElements;
        }
        if(lens_table[idx].array_like)
        {
          type_flags |= E_TypeFlag_ArrayLikeExpansion;
        }
        E_Expr *expr = e_push_expr(scratch.arena, E_ExprKind_LeafOffset, r1u64(0, 0));
        expr->type_key = e_type_key_cons(.kind = E_TypeKind_LensSpec,
                                         .flags = type_flags,
                                         .name = lens_table[idx].name,
                                         .irext = lens_table[idx].irext,
                                         .access = lens_table[idx].access,
                                         .expand = lens_table[idx].expand);
        e_string2expr_map_insert(scratch.arena, macro_map, lens_table[idx].name, expr);
      }
    }
    ev_select_expand_rule_table(expand_rule_table);
    
    ////////////////////////////
    //- rjf: gather config from loaded modules
    //
    CFG_NodePtrList immediate_type_views = {0};
    D_EntityArray modules = d_entity_array_from_kind(D_EntityKind_Module);
    ProfScope("gather config from loaded modules")
    {
      for EachIndex(idx, modules.count)
      {
        Access *access = access_open();
        D_Entity *module = modules.v[idx];
        D_ModuleInfo *module_info = d_info_from_module(access, module->handle);
        String8 raddbg_data = module_info->raddbg_data;
        U8 split_char = 0;
        String8List raddbg_data_text_parts = str8_split(scratch.arena, raddbg_data, &split_char, 1, 0);
        U64 cfg_idx = 0;
        for(String8Node *text_n = raddbg_data_text_parts.first; text_n != 0; text_n = text_n->next)
        {
          String8 text = text_n->string;
          CFG_NodePtrList cfgs = cfg_node_ptr_list_from_string(scratch.arena, rd_state->cfg, rd_state->cfg_schema_table, str8_zero(), text);
          String8 module_name = d_string_from_handle(scratch.arena, module->handle);
          for(CFG_NodePtrNode *n = cfgs.first; n != 0; n = n->next, cfg_idx += 1)
          {
            CFG_Node *immediate_root = rd_immediate_cfg_from_keyf("module_%S_cfg_%I64x", module_name, cfg_idx);
            cfg_node_release_all_children(rd_state->cfg, immediate_root);
            cfg_node_insert_child(rd_state->cfg, immediate_root, immediate_root->last, n->v);
            cfg_node_ptr_list_push(scratch.arena, &immediate_type_views, n->v);
          }
        }
        access_close(access);
      }
    }
    
    ////////////////////////////
    //- rjf: construct default immediate-mode configs based on loaded modules
    //
    ProfScope("construct default immediate-mode configs based on loaded modules")
    {
      local_persist read_only struct
      {
        B32 stl;
        B32 ue;
        String8 pattern;
        String8 expr;
      }
      type_views[] =
      {
        { 1, 0, str8_lit_comp("std::vector<?>"),             str8_lit_comp("slice(_Mypair._Myval2)") },
        { 1, 0, str8_lit_comp("std::unique_ptr<?>"),         str8_lit_comp("_Mypair._Myval2") },
        { 1, 0, str8_lit_comp("std::basic_string<?>"),       str8_lit_comp("_Mypair._Myval2._Myres <= 15 ? _Mypair._Myval2._Bx._Buf : array(_Mypair._Myval2._Bx._Ptr, _Mypair._Myval2._Mysize)") },
        { 1, 0, str8_lit_comp("std::basic_string_view<?>"),  str8_lit_comp("array(_Mydata, _Mysize)") },
        { 0, 1, str8_lit_comp("FString"),                    str8_lit_comp("(TCHAR *)Data.AllocatorInstance.Data, Data.ArrayNum") },
        { 0, 1, str8_lit_comp("FAnsiString"),                str8_lit_comp("(ANSICHAR *)Data.AllocatorInstance.Data, Data.ArrayNum") },
        { 0, 1, str8_lit_comp("FUtf8String"),                str8_lit_comp("(UTF8CHAR *)Data.AllocatorInstance.Data, Data.ArrayNum") },
        { 0, 1, str8_lit_comp("TStringView<?>"),             str8_lit_comp("DataPtr, Size") },
        { 0, 1, str8_lit_comp("TArray<?{element_type}>"),    str8_lit_comp("array(cast(element_type *)AllocatorInstance.Data, ArrayNum)") },
        { 0, 1, str8_lit_comp("TSharedRef<?>"),              str8_lit_comp("Object") },
        { 0, 1, str8_lit_comp("TRefCountPtr<?>"),            str8_lit_comp("Reference") },
        { 0, 1, str8_lit_comp("FNameEntry"),                 str8_lit_comp("AnsiName, Header.Len") },
        { 0, 1, str8_lit_comp("FNameEntryId"),               str8_lit_comp("*(cast(FNameEntry *)(&GNameBlocksDebug[Value >> FNameDebugVisualizer::OffsetBits][FNameDebugVisualizer::EntryStride * (Value & FNameDebugVisualizer::OffsetMask)]))") },
        { 0, 1, str8_lit_comp("TObjectPtr<?>"),              str8_lit_comp("DebugPtr") },
        { 0, 1, str8_lit_comp("FColor"),                     str8_lit_comp("hex(color(Bits))") },
      };
      if(rd_state->use_default_stl_type_views)
      {
        for EachElement(idx, type_views)
        {
          if((type_views[idx].stl && rd_state->use_default_stl_type_views) ||
             (type_views[idx].ue  && rd_state->use_default_ue_type_views))
          {
            CFG_Node *immediate_root = rd_immediate_cfg_from_keyf("default_type_vis_%I64x", idx);
            CFG_Node *type_view = cfg_node_child_from_string_or_alloc(rd_state->cfg, immediate_root, str8_lit("type_view"));
            CFG_Node *type = cfg_node_child_from_string_or_alloc(rd_state->cfg, type_view, str8_lit("type"));
            CFG_Node *expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, type_view, str8_lit("expr"));
            cfg_node_new_replace(rd_state->cfg, type, type_views[idx].pattern);
            cfg_node_new_replace(rd_state->cfg, expr, type_views[idx].expr);
            cfg_node_ptr_list_push(scratch.arena, &immediate_type_views, type_view);
          }
        }
      }
    }
    
    ////////////////////////////
    //- rjf: add auto-hook rules for type views
    //
    {
      CFG_NodePtrList type_views = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("type_view"));
      CFG_NodePtrList rules_lists[] =
      {
        type_views,
        immediate_type_views,
      };
      for EachElement(list_idx, rules_lists)
      {
        CFG_NodePtrList list = rules_lists[list_idx];
        for(CFG_NodePtrNode *n = list.first; n != 0; n = n->next)
        {
          CFG_Node *rule = n->v;
          String8 type_string = cfg_node_child_from_string(rule, str8_lit("type"))->first->string;
          String8 expr_string = cfg_node_child_from_string(rule, str8_lit("expr"))->first->string;
          e_auto_hook_map_insert_new(scratch.arena, auto_hook_map, .type_pattern = type_string, .tag_expr_string = expr_string);
        }
      }
    }
    
    ////////////////////////////
    //- rjf: build IR evaluation context
    //
    E_IRCtx *ir_ctx = push_array(scratch.arena, E_IRCtx, 1);
    {
      E_IRCtx *ctx = ir_ctx;
      ctx->regs_map       = d_string2reg_from_arch(arch);
      ctx->locals_map     = d_cached_locals_map_from_dbgi_key_voff(eval_base_ctx->primary_dbg_info->dbgi_key, rip_voff);
      ctx->member_map     = d_cached_member_map_from_dbgi_key_voff(eval_base_ctx->primary_dbg_info->dbgi_key, rip_voff);
      ctx->macro_map      = macro_map;
      ctx->auto_hook_map  = auto_hook_map;
    }
    e_select_ir_ctx(ir_ctx);
    
    ////////////////////////////
    //- rjf: build eval interpretation context
    //
    E_InterpretCtx *interpret_ctx = push_array(scratch.arena, E_InterpretCtx, 1);
    {
      E_InterpretCtx *ctx = interpret_ctx;
      ctx->primary_space               = primary_space;
      ctx->reg_arch                    = arch;
      ctx->reg_space                   = rd_eval_space_from_ctrl_entity(thread, D_EvalSpaceKind_Entity);
      ctx->reg_unwind_count            = unwind_count;
      ctx->module_base                 = push_array(scratch.arena, U64, 1);
      ctx->module_base[0]              = module->vaddr_range.min;
      ctx->frame_base                  = push_array(scratch.arena, U64, 1);
      ctx->tls_base                    = push_array(scratch.arena, U64, 1);
      ctx->tls_base[0]                 = d_cached_tls_vaddr_from_thread_module(thread->handle, module->handle, rd_state->frame_eval_memread_endt_us, 0);
      ctx->cfa                         = d_cached_cfa_from_thread_unwind(thread, unwind_count);
    }
    e_select_interpret_ctx(interpret_ctx, eval_dbg_infos_primary->rdi, rip_voff);
    
    ////////////////////////////
    //- rjf: begin evaluation @eval2
    //
    d_eval_cache_select(rd_state->eval2_cache, d_entity_from_handle(rd_base_regs()->thread)->id, rd_base_regs()->unwind_count, 0);
    {
      E2_Assets *assets = push_array(scratch.arena, E2_Assets, 1);
      {
        assets->dbg_infos_count = dbg_infos_count;
        assets->dbg_infos = push_array(scratch.arena, E2_DbgInfo, assets->dbg_infos_count);
        {
          U64 idx = 0;
          for(DbgInfoNode *n = first_dbg_info; n != 0; n = n->order_next)
          {
            DI_Key dbgi_key = n->key;
            E2_DbgInfo *dbg_info = &assets->dbg_infos[idx];
            dbg_info->id = idx+1;
            dbg_info->dbgi_key = dbgi_key;
            dbg_info->rdi = di_rdi_from_key(rd_state->frame_access, dbgi_key, 0, 0);
            idx += 1;
          }
        }
      }
      e2_select_assets(assets);
    }
    
    ////////////////////////////
    //- rjf: evaluate unpacked settings (must be used earlier than this point in the frame,
    // but cannot evaluate before this point, so we need to prep for next frame
    //
    rd_state->alt_menu_bar_enabled = rd_setting_b32_from_name(s("focus_menu_bar_with_alt"));
    rd_state->use_default_stl_type_views = rd_setting_b32_from_name(s("use_default_stl_type_views"));
    rd_state->use_default_ue_type_views = rd_setting_b32_from_name(s("use_default_ue_type_views"));
    rd_state->auto_download_debug_info = rd_setting_b32_from_name(s("auto_download_debug_info"));
    rd_state->eval_viz_base_string_flags = 0;
    if(rd_setting_b32_from_name(s("display_pointer_addresses_before_contents")))
    {
      rd_state->eval_viz_base_string_flags |= EV_StringFlag_AddressesBeforeContent;
    }
    if(!d_user_state->ctrl_is_running)
    {
      rd_state->eval_viz_base_string_flags |= EV_StringFlag_DisplayAddressUnmappedStatus;
    }
    
    ////////////////////////////
    //- rjf: do installation/uninstallation of app
    //
    B32 installed = rd_setting_b32_from_name(s("install_to_system"));
    B32 last_installed = rd_state->installed;
    if(installed != last_installed)
    {
      sh_install_or_uninstall_self(1, installed);
      rd_state->installed = installed;
    }
    
    ////////////////////////////
    //- rjf: send update check if needed
    //
    if(!rd_state->sent_update_check && !rd_state->got_update_check && rd_setting_b32_from_name(s("check_for_updates")))
    {
      rd_state->sent_update_check = 1;
      Temp scratch = scratch_begin(0, 0);
      String8 cached_version_check_path = str8f(scratch.arena, "%S/raddbg/last_version_check", get_process_info()->user_program_config_data_path);
      String8 cached_version_check_data = data_from_file_path(scratch.arena, cached_version_check_path);
      MD_Node *root = md_tree_from_string(scratch.arena, cached_version_check_data)->first;
      U64 cached_dense_time = u64_from_str8(root->string, 10);
      DateTime cached_date_time = date_time_from_dense_time(cached_dense_time);
      DateTime now_date_time = now_time_universal();
      B32 should_rerequest = 0;
      if(now_date_time.day != cached_date_time.day ||
         now_date_time.month != cached_date_time.month ||
         now_date_time.year != cached_date_time.year)
      {
        should_rerequest = 1;
      }
      if(should_rerequest)
      {
        HTTP_RequestParams p =
        {
          .id = 1,
          .method = HTTP_Method_Get,
          .url = s("https://api.github.com/repos/EpicGames/raddebugger/releases/latest"),
          .user_agent = s("raddebugger"),
        };
        http_push_request(rd_state->update_check_http_ring, &p, 0);
      }
      else
      {
        rd_state->got_update_check = 1;
        rd_state->newer_update_available = (B32)u64_from_str8(root->first->string, 10);
      }
      scratch_end(scratch);
    }
    
    //////////////////////////////
    //- rjf: check for updates
    //
    if(rd_state->sent_update_check && !rd_state->got_update_check)
    {
      // rjf: pop all responses that we can
      B32 done = 0;
      for(HTTP_Response response = {0}; http_pop_response(rd_state->update_check_arena, rd_state->update_check_http_ring, &response, 0);)
      {
        str8_list_push(rd_state->update_check_arena, &rd_state->update_check_response_body_pieces, response.body);
        if(!response.has_more)
        {
          done = 1;
        }
      }
      
      // rjf: if we're done -> parse response & determine if there is a new version
      if(done)
      {
        rd_state->got_update_check = 1;
        Temp scratch = scratch_begin(0, 0);
        String8 response_body = str8_list_join(rd_state->update_check_arena, &rd_state->update_check_response_body_pieces, 0);
        MD_Node *root = md_tree_from_string(scratch.arena, response_body)->first;
        MD_Node *html_url = md_child_from_string(root, s("html_url"), 0);
        String8 newest_release_url = html_url->first->string;
        U64 tag_pos = str8_find_needle(newest_release_url, 0, s("tag/v"), 0);
        String8 tag_name = str8_skip(newest_release_url, tag_pos);
        U64 suffix_pos = str8_find_needle(tag_name, 0, s("-"), 0);
        String8 version_name = str8_prefix(tag_name, suffix_pos);
        U64 release_version = version_from_str8(version_name);
        U64 current_version = Version(BUILD_VERSION_MAJOR, BUILD_VERSION_MINOR, BUILD_VERSION_PATCH);
        if(current_version < release_version)
        {
          rd_state->newer_update_available = 1;
        }
        String8 cached_version_check_path = str8f(scratch.arena, "%S/raddbg/last_version_check", get_process_info()->user_program_config_data_path);
        write_data_to_file_path(cached_version_check_path, str8f(scratch.arena, "%I64u: %i", dense_time_from_date_time(now_time_universal()), !!rd_state->newer_update_available));
        guarded_ring_release(rd_state->update_check_http_ring);
        arena_release(rd_state->update_check_arena);
        rd_state->update_check_arena = 0;
        rd_state->update_check_http_ring = 0;
        MemoryZeroStruct(&rd_state->update_check_response_body_pieces);
        scratch_end(scratch);
      }
    }
    
    ////////////////////////////
    //- rjf: autosave if needed
    //
    {
      rd_state->seconds_until_autosave -= rd_state->frame_dt;
      if(rd_state->seconds_until_autosave <= 0.f)
      {
        rd_cmd(RD_CmdKind_WriteUserData);
        rd_cmd(RD_CmdKind_WriteProjectData);
        rd_state->seconds_until_autosave = 5.f;
      }
    }
    
    ////////////////////////////
    //- rjf: process top-level graphical commands
    //
    if(rd_state->frame_depth == 1) ProfScope("process top-level graphical commands")
    {
      for(;rd_next_cmd(&cmd);) RD_RegsScope()
      {
        // rjf: unpack command
        RD_CmdKind kind = rd_cmd_kind_from_string(cmd->name);
        rd_regs_copy_contents(rd_frame_arena(), rd_regs(), cmd->regs);
        
        // rjf: request frame
        rd_request_frame();
        
        // rjf: process command
        CFG_Node *cfg = &cfg_nil_node;
        String8 dst_path = {0};
        String8 bucket_name = {0};
        Dir2 split_dir = Dir2_Invalid;
        CFG_Node *split_panel = &cfg_nil_node;
        U64 panel_sib_off = 0;
        U64 panel_child_off = 0;
        Vec2S32 panel_change_dir = {0};
        switch(kind)
        {
          //- rjf: default cases
          case RD_CmdKind_Run:
          case RD_CmdKind_LaunchAndRun:
          case RD_CmdKind_LaunchAndStepInto:
          case RD_CmdKind_StepInto:
          case RD_CmdKind_StepOver:
          case RD_CmdKind_Restart:
          {
            // rjf: reset hit counts
            D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
            if(processes.count == 0 || kind == RD_CmdKind_Restart)
            {
              CFG_NodePtrList bps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("breakpoint"));
              for(CFG_NodePtrNode *n = bps.first; n != 0; n = n->next)
              {
                if(rd_cfg_is_project_filtered(n->v)){ continue; }
                CFG_Node *hit_count = cfg_node_child_from_string_or_alloc(rd_state->cfg, n->v, str8_lit("hit_count"));
                cfg_node_new_replace(rd_state->cfg, hit_count, str8_lit("0"));
              }
            }
            
            // rjf: determine if we have active targets
            CFG_NodePtrList targets = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("target"));
            B32 has_active_targets = 0;
            for(CFG_NodePtrNode *n = targets.first; n != 0; n = n->next)
            {
              CFG_Node *target = n->v;
              if(!rd_disabled_from_cfg(target))
              {
                has_active_targets = 1;
                break;
              }
            }
            
            // rjf: run -> refocus pre-stop focused window
            if(kind == RD_CmdKind_Run)
            {
              wm_focus_external_window(rd_state->prestop_focused_window);
            }
            
            // rjf: run -> no active targets, no processes, but we only have one target? -> just launch it, then select it
            if((kind == RD_CmdKind_Run ||
                kind == RD_CmdKind_StepInto ||
                kind == RD_CmdKind_StepOver) && processes.count == 0 && targets.count == 1 && !has_active_targets)
            {
              rd_cmd(kind == RD_CmdKind_Run ? RD_CmdKind_LaunchAndRun : RD_CmdKind_LaunchAndStepInto, .cfg = targets.first->v->id);
              rd_cmd(RD_CmdKind_SelectTarget, .cfg = targets.first->v->id);
              break;
            }
            
            // rjf: run -> no targets at all, no processes? -> do helper for add-target
            if((kind == RD_CmdKind_Run ||
                kind == RD_CmdKind_StepInto ||
                kind == RD_CmdKind_StepOver) && targets.count == 0 && processes.count == 0)
            {
              rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[RD_CmdKind_AddTarget].string);
              break;
            }
            
            // rjf: run -> no active targets, no processes? -> do helper for launch-and-run
            if((kind == RD_CmdKind_Run ||
                kind == RD_CmdKind_StepInto ||
                kind == RD_CmdKind_StepOver) && processes.count == 0 && !has_active_targets)
            {
              rd_cmd(RD_CmdKind_RunCommand, .cmd_name = rd_cmd_kind_info_table[kind == RD_CmdKind_Run ? RD_CmdKind_LaunchAndRun : RD_CmdKind_LaunchAndStepInto].string);
              break;
            }
            
            // rjf: if this is a low-level operation, e.g. launch-and-run or launch-and-step-into,
            // and we do not have any active targets, then let's just select the ones that we are
            // launching.
            if(!has_active_targets &&
               (kind == RD_CmdKind_LaunchAndRun ||
                kind == RD_CmdKind_LaunchAndStepInto))
            {
              rd_cmd(RD_CmdKind_SelectTarget, .cfg = rd_regs()->cfg);
            }
          } // fallthrough
          default:
          {
            // rjf: try to run engine command
            if(D_CmdKind_Null < (D_CmdKind)kind && (D_CmdKind)kind < D_CmdKind_COUNT)
            {
              D_CmdParams params = {0};
              params.server        = rd_regs()->server;
              params.process       = rd_regs()->process;
              params.thread        = rd_regs()->thread;
              params.entity        = rd_regs()->ctrl_entity;
              params.string        = rd_regs()->string;
              params.file_path     = rd_regs()->file_path;
              params.line_num      = rd_regs()->line_num;
              params.column_num    = rd_regs()->column_num;
              params.vaddr         = rd_regs()->vaddr;
              params.prefer_disasm = rd_regs()->prefer_disasm;
              params.pid           = rd_regs()->pid;
              params.targets.count = 1;
              params.targets.v = push_array(scratch.arena, D_Target, params.targets.count);
              params.targets.v[0] = rd_target_from_cfg(scratch.arena, cfg_node_from_id(rd_regs()->cfg));
              d_push_cmd((D_CmdKind)kind, &params);
            }
            
            // rjf: run-to-line? -> remember where we're running to, so we can render
            if((D_CmdKind)kind == D_CmdKind_RunToLine)
            {
              CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), s("transient"));
              CFG_Node *run_to_line = cfg_node_child_from_string_or_alloc(rd_state->cfg, transient, s("run_to_line"));
              if(rd_regs()->file_path.size != 0)
              {
                CFG_Node *src_loc = cfg_node_child_from_string_or_alloc(rd_state->cfg, run_to_line, s("source_location"));
                cfg_node_new_replacef(rd_state->cfg, src_loc, "%S:%I64u:%I64u", rd_regs()->file_path, rd_regs()->line_num, rd_regs()->column_num);
              }
              else
              {
                CFG_Node *addr_loc = cfg_node_child_from_string_or_alloc(rd_state->cfg, run_to_line, s("address_location"));
                cfg_node_new_replacef(rd_state->cfg, addr_loc, "0x%I64x", rd_regs()->vaddr);
              }
            }
            
            // rjf: try to open tabs, if this is a tab-fastpath-opener
            if(kind >= RD_CmdKind_FirstTabFastPathCmd)
            {
              U64 fast_path_idx = (kind - RD_CmdKind_FirstTabFastPathCmd);
              String8 view_name = rd_tab_fast_path_view_name_table[fast_path_idx];
              String8 query_name = rd_tab_fast_path_query_name_table[fast_path_idx];
              rd_cmd(RD_CmdKind_BuildTab, .string = view_name, .expr = query_name);
            }
          }break;
          
          //- rjf: open palette
          case RD_CmdKind_OpenPalette:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            CFG_Node *tab = panel_tree.focused->selected_tab;
            String8List exprs = {0};
            {
              str8_list_pushf(scratch.arena, &exprs, "query:commands");
              if(tab != &cfg_nil_node)
              {
                str8_list_pushf(scratch.arena, &exprs, "query:config.$%I64x", tab->id);
              }
              if(window != &cfg_nil_node)
              {
                str8_list_pushf(scratch.arena, &exprs, "query:config.$%I64x", window->id);
              }
              str8_list_pushf(scratch.arena, &exprs, "query:targets");
              str8_list_pushf(scratch.arena, &exprs, "query:breakpoints");
              str8_list_pushf(scratch.arena, &exprs, "query:recent_projects");
              str8_list_pushf(scratch.arena, &exprs, "query:servers");
              str8_list_pushf(scratch.arena, &exprs, "query:processes");
              str8_list_pushf(scratch.arena, &exprs, "query:threads");
              str8_list_pushf(scratch.arena, &exprs, "query:modules");
              str8_list_pushf(scratch.arena, &exprs, "query:user_settings");
              str8_list_pushf(scratch.arena, &exprs, "query:project_settings");
              str8_list_pushf(scratch.arena, &exprs, "query:procedures");
              str8_list_pushf(scratch.arena, &exprs, "query:types");
              str8_list_pushf(scratch.arena, &exprs, "query:globals");
              str8_list_pushf(scratch.arena, &exprs, "query:thread_locals");
              str8_list_pushf(scratch.arena, &exprs, "query:source_files");
            }
            String8 expr = str8_list_join(scratch.arena, &exprs, &(StringJoin){.sep = str8_lit(", ")});
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = expr, .do_implicit_root = 1, .do_lister = 1, .do_big_rows = 1, .view = tab->id, .tab = tab->id);
          }break;
          
          //- rjf: tab opening
          case RD_CmdKind_OpenTab:
          {
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = s("query:tab_commands, query:source_files"), .do_implicit_root = 1, .do_lister = 1, .prefer_new_tab = 1);
          }break;
          
          //- rjf: command fast paths
          case RD_CmdKind_RunCommand:
          {
            RD_CmdKindInfo *info = rd_cmd_kind_info_from_string(cmd->regs->cmd_name);
            
            // rjf: command does not have a query - simply execute with the current registers
            if(!(info->query.flags & RD_QueryFlag_Required))
            {
              RD_RegsScope(.cmd_name = str8_zero()) rd_push_cmd(cmd->regs->cmd_name, rd_regs());
            }
            
            // rjf: command has filesystem query, user wants native filesystem UI -> get the path then run the command
            else if(info->query.slot == RD_RegSlot_FilePath && rd_setting_b32_from_name(str8_lit("use_native_file_system_dialog")))
            {
              CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
              CFG_Node *current_path = cfg_node_child_from_string(user, str8_lit("current_path"));
              String8 current_path_string = current_path->first->string;
              if(current_path_string.size == 0)
              {
                current_path_string = path_normalized_from_string(scratch.arena, get_current_path(scratch.arena));
              }
              String8 cmd_title = rd_display_from_code_name(info->string);
              if(cmd_title.size == 0)
              {
                cmd_title = info->string;
              }
              String8 file_path = sh_pick_file(scratch.arena, cmd_title, current_path_string);
              file_path = path_normalized_from_string(scratch.arena, file_path);
              if(file_path.size != 0)
              {
                RD_RegsScope(.cmd_name = str8_zero(), .file_path = file_path) rd_push_cmd(cmd->regs->cmd_name, rd_regs());
                rd_cmd(RD_CmdKind_SetCurrentPath, .file_path = str8_chop_last_slash(file_path));
              }
            }
            
            // rjf: command has required query -> prep query
            else
            {
              rd_cmd(RD_CmdKind_PushQuery,
                     .do_implicit_root = 1,
                     .do_lister = (info->query.expr.size != 0),
                     .expr = info->query.expr);
            }
          }break;
          
          //- rjf: external drivers
          case RD_CmdKind_RunExternalDriverTextCommand:
          {
            String8 msg = rd_regs()->string;
            String8List msg_parts = str8_split(scratch.arena, msg, (U8 *)" ", 1, 0);
            str8_list_push_front(scratch.arena, &msg_parts, s("ipc_command"));
            CmdLine msg_cmd_line = cmd_line_from_string_list(scratch.arena, msg_parts);
            String8 cmd_kind_name = str8_list_first(&msg_cmd_line.inputs);
            RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_kind_name);
            if(cmd_kind_info != &rd_nil_cmd_kind_info) RD_RegsScope()
            {
              for EachNonZeroEnumVal(RD_RegSlot, s)
              {
                String8 reg_slot_name = rd_reg_slot_code_name_table[s];
                String8 value         = cmd_line_string(&msg_cmd_line, reg_slot_name);
                if(value.size != 0)
                {
                  rd_regs_fill_slot_from_string(s, cmd_kind_info->query.expr, value);
                }
              }
              String8 primary_args_string = {0};
              if(msg_cmd_line.inputs.first != 0)
              {
                String8List primary_args_strings = {0};
                for(String8Node *n = msg_cmd_line.inputs.first->next; n != 0; n = n->next)
                {
                  str8_list_push(scratch.arena, &primary_args_strings, n->string);
                }
                primary_args_string = str8_list_join(scratch.arena, &primary_args_strings, &(StringJoin){.sep = str8_lit(" ")});
              }
              rd_regs_fill_slot_from_string(cmd_kind_info->query.slot, cmd_kind_info->query.expr, primary_args_string);
              rd_regs()->disable_addresses = 1;
              rd_push_cmd(cmd_kind_name, rd_regs());
            }
            else
            {
              log_user_errorf("`%S` is not a command.", cmd_kind_name);
            }
          }break;
          case RD_CmdKind_State:
          {
            String8List state_parts = {0};
            str8_list_pushf(scratch.arena, &state_parts, "state:\n{\n");
            str8_list_pushf(scratch.arena, &state_parts, " version: \"%s\"\n", BUILD_TITLE_STRING_LITERAL);
            str8_list_pushf(scratch.arena, &state_parts, " running: %i\n", d_ctrl_targets_running());
            str8_list_pushf(scratch.arena, &state_parts, " run_gen: %I64u\n", d_run_gen());
            str8_list_pushf(scratch.arena, &state_parts, " stop_count: %I64u\n", d_stop_count());
            str8_list_pushf(scratch.arena, &state_parts, " ip: 0x%I64x\n", d_ctrl_last_stop_event().rip_vaddr);
            {
              Access *access = access_open();
              D_Event evt = d_ctrl_last_stop_event();
              U64 vaddr = evt.rip_vaddr;
              D_Entity *thread = d_entity_from_handle(rd_base_regs()->thread);
              D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
              D_Entity *module = d_module_from_process_vaddr(process, vaddr);
              U64 voff = d_voff_from_vaddr(module, vaddr);
              DI_Key dbgi_key = d_dbgi_key_from_module(module);
              RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
              RDI_Symbol *procedure = rdi_procedure_from_voff(rdi, voff);
              String8 name = fully_qualified_str8_from_rdi_symbol(scratch.arena, rdi, procedure);
              name = escaped_from_raw_str8(scratch.arena, name);
              str8_list_pushf(scratch.arena, &state_parts, " ip_module: \"%S\"\n", str8_skip_last_slash(module->string));
              str8_list_pushf(scratch.arena, &state_parts, " ip_voff: 0x%I64x\n", voff);
              str8_list_pushf(scratch.arena, &state_parts, " ip_voff_symbol: \"%S\"\n", name);
              access_close(access);
            }
            {
              D_Event evt = d_ctrl_last_stop_event();
              DR_FStrList explanation_fstrs = rd_stop_explanation_fstrs_from_ctrl_event(scratch.arena, &evt);
              String8 explanation_string = dr_string_from_fstrs(scratch.arena, &explanation_fstrs);
              str8_list_pushf(scratch.arena, &state_parts, " stop_event:\n {\n");
              str8_list_pushf(scratch.arena, &state_parts, "  arch: %S\n", string_from_arch(evt.arch));
              str8_list_pushf(scratch.arena, &state_parts, "  vaddr_range: [0x%I64x, 0x%I64x)\n", evt.vaddr_rng.min, evt.vaddr_rng.max);
              str8_list_pushf(scratch.arena, &state_parts, "  ip_vaddr: 0x%I64x\n", evt.rip_vaddr);
              str8_list_pushf(scratch.arena, &state_parts, "  stack_base: 0x%I64x\n", evt.stack_base);
              str8_list_pushf(scratch.arena, &state_parts, "  tls_root: 0x%I64x\n", evt.tls_root);
              str8_list_pushf(scratch.arena, &state_parts, "  tls_index: 0x%I64x\n", evt.tls_index);
              str8_list_pushf(scratch.arena, &state_parts, "  timestamp: 0x%I64x\n", evt.timestamp);
              str8_list_pushf(scratch.arena, &state_parts, "  exception_code: 0x%I64x\n", (U64)evt.exception_code);
              str8_list_pushf(scratch.arena, &state_parts, "  bp_flags: 0x%I64x\n", (U64)evt.bp_flags);
              str8_list_pushf(scratch.arena, &state_parts, "  string: \"%S\"\n", escaped_from_raw_str8(scratch.arena, evt.string));
              str8_list_pushf(scratch.arena, &state_parts, "  explanation: \"%S\"\n", escaped_from_raw_str8(scratch.arena, explanation_string));
              str8_list_pushf(scratch.arena, &state_parts, " }\n");
            }
            {
              Access *access = access_open();
              D_Event evt = d_ctrl_last_stop_event();
              U64 vaddr = evt.rip_vaddr;
              D_Entity *thread = d_entity_from_handle(rd_base_regs()->thread);
              D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
              D_Entity *module = d_module_from_process_vaddr(process, vaddr);
              U64 voff = d_voff_from_vaddr(module, vaddr);
              DI_Key dbgi_key = d_dbgi_key_from_module(module);
              RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
              E_String2NumMap *locals_map = e_push_locals_map_from_rdi_voff(scratch.arena, rdi, voff);
              str8_list_pushf(scratch.arena, &state_parts, " locals:\n {\n");
              for(E_String2NumMapNode *n = locals_map->first; n != 0; n = n->order_next)
              {
                str8_list_pushf(scratch.arena, &state_parts, " %S\n", n->string);
              }
              str8_list_pushf(scratch.arena, &state_parts, " }\n");
              access_close(access);
            }
            {
              D_Event evt = d_ctrl_last_stop_event();
              U64 vaddr = evt.rip_vaddr;
              D_Entity *thread = d_entity_from_handle(rd_base_regs()->thread);
              D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
              D_Entity *module = d_module_from_process_vaddr(process, vaddr);
              U64 voff = d_voff_from_vaddr(module, vaddr);
              D_Entity *dbg_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
              String8 dbgi_path = dbg_path->string;
              DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(dbg_path);
              D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, voff);
              str8_list_pushf(scratch.arena, &state_parts, " lines:\n {\n");
              for EachNode(n, D_LineNode, lines.first)
              {
                D_Line line = n->v;
                String8 line_file_name = str8_skip_last_slash(line.file_path);
                str8_list_pushf(scratch.arena, &state_parts, "  {\n");
                str8_list_pushf(scratch.arena, &state_parts, "   file_name:  \"%S\"\n", line_file_name);
                str8_list_pushf(scratch.arena, &state_parts, "   line_num:   %I64d\n", line.pt.line);
                str8_list_pushf(scratch.arena, &state_parts, "   column_num: %I64d\n", line.pt.column);
                str8_list_pushf(scratch.arena, &state_parts, "   voff_range: [0x%I64x, 0x%I64x)\n", line.voff_range.min, line.voff_range.max);
                str8_list_pushf(scratch.arena, &state_parts, "  }\n");
              }
              str8_list_pushf(scratch.arena, &state_parts, " }\n");
            }
            {
              str8_list_pushf(scratch.arena, &state_parts, " threads:\n {\n");
              D_EntityArray threads = d_entity_array_from_kind(D_EntityKind_Thread);
              for EachIndex(idx, threads.count)
              {
                D_Entity *thread = threads.v[idx];
                str8_list_pushf(scratch.arena, &state_parts, "  {\n");
                str8_list_pushf(scratch.arena, &state_parts, "   name: \"%S\"\n", escaped_from_raw_str8(scratch.arena, thread->string));
                str8_list_pushf(scratch.arena, &state_parts, "   id:   %I64u\n", thread->os_id);
                str8_list_pushf(scratch.arena, &state_parts, "   ip:   0x%I64x\n", d_cached_ip_from_thread(thread->handle));
                str8_list_pushf(scratch.arena, &state_parts, "  }\n");
              }
              str8_list_pushf(scratch.arena, &state_parts, " }\n");
            }
            {
              str8_list_pushf(scratch.arena, &state_parts, " modules:\n {\n");
              D_EntityArray modules = d_entity_array_from_kind(D_EntityKind_Module);
              for EachIndex(idx, modules.count)
              {
                D_Entity *module = modules.v[idx];
                str8_list_pushf(scratch.arena, &state_parts, "  {\n");
                str8_list_pushf(scratch.arena, &state_parts, "   name:        \"%S\"\n", escaped_from_raw_str8(scratch.arena, module->string));
                str8_list_pushf(scratch.arena, &state_parts, "   vaddr_range: [0x%I64x, 0x%I64x)\n",  module->vaddr_range.min, module->vaddr_range.max);
                str8_list_pushf(scratch.arena, &state_parts, "  }\n");
              }
              str8_list_pushf(scratch.arena, &state_parts, " }\n");
            }
            {
              str8_list_pushf(scratch.arena, &state_parts, " breakpoints:\n {\n");
              CFG_NodePtrList bps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("breakpoint"));
              for EachNode(n, CFG_NodePtrNode, bps.first)
              {
                RD_Location loc = rd_location_from_cfg(n->v);
                if(loc.expr.size != 0)
                {
                  str8_list_pushf(scratch.arena, &state_parts, "  {address: \"%S\"}\n", escaped_from_raw_str8(scratch.arena, loc.expr));
                }
                else if(loc.file_path.size != 0)
                {
                  str8_list_pushf(scratch.arena, &state_parts, "  {file: \"%S\", line: %I64d}\n", escaped_from_raw_str8(scratch.arena, loc.file_path), loc.pt.line);
                }
              }
              str8_list_pushf(scratch.arena, &state_parts, " }\n");
            }
            str8_list_pushf(scratch.arena, &state_parts, "}\n");
            String8 state = str8_list_join(rd_state->cmd_output_arena, &state_parts, 0);
            str8_list_push(rd_state->cmd_output_arena, &rd_state->cmd_outputs, state);
          }break;
          case RD_CmdKind_Eval:
          {
            // TODO(rjf): to use this for evaluation testing, we need some way to temporarily
            // call the eval system with ctrl-thread-like evaluation rules (e.g. waiting for
            // memory, never accepting stale results, not looking into caches, etc.). currently
            // we'd only be able to do that by setting up an entirely new evaluation context,
            // which is currently a ton of code & laborious & duplicative, so we need to tighten
            // that up first. @eval_regressions
            String8 expr = rd_regs()->expr;
            E_Eval eval = e_eval_from_string(expr);
            E_Eval type_eval = e_eval_from_stringf("typeof(%S)", expr);
            EV_StringParams string_params =
            {
              .flags = EV_StringFlag_ReadOnlyDisplayRules | rd_state->eval_viz_base_string_flags,
              .radix = 10,
            };
            if(rd_regs()->disable_addresses)
            {
              string_params.flags |= EV_StringFlag_DisableAddresses;
            }
            String8 value_string = ev_value_string_from_eval(scratch.arena, &string_params, eval, 512);
            String8 type_value_string = ev_value_string_from_eval(scratch.arena, &string_params, type_eval, 512);
            String8List msgs_strings = {0};
            for EachNode(msg, E_Msg, eval.msgs.first)
            {
              str8_list_push(scratch.arena, &msgs_strings, msg->text);
            }
            StringJoin join = {.sep = s(". ")};
            String8 msgs_string = str8_list_join(scratch.arena, &msgs_strings, &join);
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "eval:\n{\n");
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, " expr:  %S\n", expr);
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, " value: \"%S\"\n", escaped_from_raw_str8(scratch.arena, value_string));
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, " type:  \"%S\"\n", escaped_from_raw_str8(scratch.arena, type_value_string));
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, " msgs:  \"%S\"\n", escaped_from_raw_str8(scratch.arena, msgs_string));
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "}\n");
          }break;
          case RD_CmdKind_LineFromVAddr:
          {
            U64 vaddr = rd_regs()->vaddr;
            D_Entity *thread = d_entity_from_handle(rd_base_regs()->thread);
            D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
            D_Entity *module = d_module_from_process_vaddr(process, vaddr);
            U64 voff = d_voff_from_vaddr(module, vaddr);
            D_Entity *dbg_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
            String8 dbgi_path = dbg_path->string;
            DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(dbg_path);
            D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, voff);
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "lines:\n{\n");
            for EachNode(n, D_LineNode, lines.first)
            {
              D_Line line = n->v;
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, " {\n");
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "  file_path:  \"%S\"\n", line.file_path);
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "  line_num:   %I64d\n", line.pt.line);
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "  column_num: %I64d\n", line.pt.column);
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "  voff_range_min: 0x%I64x\n", line.voff_range.min);
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "  voff_range_max: 0x%I64x\n", line.voff_range.max);
              str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, " }\n");
            }
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "}\n");
          }break;
          case RD_CmdKind_HideUI:{rd_state->hidden_mode = 1;}break;
          case RD_CmdKind_ShowUI:{rd_state->hidden_mode = 0;}break;
          
          //- rjf: exiting
          case RD_CmdKind_Exit:
          {
            D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
            
            // rjf: determine if we're attached to live processes
            B32 attached_to_live_processes = 0;
            for EachIndex(idx, processes.count)
            {
              if(processes.v[idx]->handle.controller_kind != D_ControllerKind_Dump)
              {
                attached_to_live_processes = 1;
                break;
              }
            }
            
            // rjf: if control processes are live, but this is not force-confirmed, then
            // get confirmation from user
            UI_Key key = ui_key_from_string(ui_key_zero(), s("lossy_exit_confirmation"));
            if(attached_to_live_processes && !rd_regs()->force_confirm && !ui_key_match(rd_state->popup_key, key))
            {
              rd_state->popup_key = key;
              rd_state->popup_active = 1;
              arena_clear(rd_state->popup_arena);
              MemoryZeroStruct(&rd_state->popup_cmds);
              rd_state->popup_title = push_str8f(rd_state->popup_arena, "Are you sure you want to exit?");
              rd_state->popup_desc = push_str8f(rd_state->popup_arena, "The debugger is still attached to %slive process%s.",
                                                processes.count == 1 ? "a " : "",
                                                processes.count == 1 ? ""   : "es");
              RD_Regs *regs = rd_regs_copy(rd_frame_arena(), rd_regs());
              regs->force_confirm = 1;
              rd_cmd_list_push_new(rd_state->popup_arena, &rd_state->popup_cmds, rd_cmd_kind_info_table[RD_CmdKind_Exit].string, regs);
            }
            
            // rjf: otherwise, actually exit
            else
            {
              rd_cmd(RD_CmdKind_WriteUserData);
              rd_cmd(RD_CmdKind_WriteProjectData);
              rd_state->quit = 1;
            }
          }break;
          
          //- rjf: windows
          case RD_CmdKind_OpenWindow:
          {
            CFG_Node *old_window = cfg_node_from_id(rd_regs()->window);
            CFG_Node *bucket = old_window->parent;
            if(bucket == &cfg_nil_node)
            {
              bucket = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            }
            CFG_Node *new_window = cfg_node_new(rd_state->cfg, bucket, str8_lit("window"));
            CFG_Node *size = cfg_node_new(rd_state->cfg, new_window, str8_lit("size"));
            cfg_node_newf(rd_state->cfg, size, "1280");
            cfg_node_newf(rd_state->cfg, size, "720");
            for(CFG_Node *old_child = old_window->first; old_child != &cfg_nil_node; old_child = old_child->next)
            {
              if(!str8_match(old_child->string, str8_lit("panels"), 0) &&
                 !str8_match(old_child->string, str8_lit("size"), 0) &&
                 !str8_match(old_child->string, str8_lit("pos"), 0) &&
                 !str8_match(old_child->string, str8_lit("monitor"), 0) &&
                 !str8_match(old_child->string, str8_lit("fullscreen"), 0) &&
                 !str8_match(old_child->string, str8_lit("maximized"), 0))
              {
                CFG_Node *new_child = cfg_node_deep_copy(rd_state->cfg, old_child);
                cfg_node_insert_child(rd_state->cfg, new_window, new_window->last, new_child);
              }
            }
            CFG_Node *panels = cfg_node_new(rd_state->cfg, new_window, str8_lit("panels"));
            cfg_node_child_from_string_or_alloc(rd_state->cfg, panels, str8_lit("selected"));
          }break;
          case RD_CmdKind_WindowSettings:
          {
            String8 expr = push_str8f(scratch.arena, "query:config.$%I64x", rd_regs()->window);
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = expr, .do_implicit_root = 1, .do_big_rows = 1, .do_lister = 1);
          }break;
          case RD_CmdKind_CloseWindow:
          {
            CFG_NodePtrList all_windows = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("window"));
            CFG_Node *wcfg = cfg_node_from_id(rd_regs()->window);
            if(all_windows.count == 1 && all_windows.first->v == wcfg)
            {
              rd_cmd(RD_CmdKind_Exit);
            }
            else
            {
              cfg_node_release(rd_state->cfg, wcfg);
            }
          }break;
          case RD_CmdKind_ToggleFullscreen:
          {
            CFG_Node *wcfg = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(wcfg);
            if(ws != &rd_nil_window_state)
            {
              wm_window_set_fullscreen(ws->os, !wm_window_is_fullscreen(ws->os));
            }
          }break;
          case RD_CmdKind_BringToFront:
          {
            CFG_Node *last_focused_wcfg = cfg_node_from_id(rd_state->last_focused_window);
            RD_WindowState *last_focused_ws = rd_window_state_from_cfg(last_focused_wcfg);
            if(last_focused_ws == &rd_nil_window_state)
            {
              last_focused_ws = rd_state->first_window_state;
            }
            if(last_focused_ws != &rd_nil_window_state)
            {
              wm_window_set_minimized(last_focused_ws->os, 0);
              wm_window_focus(last_focused_ws->os);
            }
          }break;
          
          //- rjf: confirmations
          case RD_CmdKind_PopupAccept:
          {
            rd_state->popup_active = 0;
            rd_state->popup_key = ui_key_zero();
            for(RD_CmdNode *n = rd_state->popup_cmds.first; n != 0; n = n->next)
            {
              rd_push_cmd(n->cmd.name, n->cmd.regs);
            }
          }break;
          case RD_CmdKind_PopupCancel:
          {
            rd_state->popup_active = 0;
            rd_state->popup_key = ui_key_zero();
          }break;
          
          //- rjf: keybindings
          case RD_CmdKind_ResetToDefaultBindings:
          {
            CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            CFG_NodePtrList all_keybindings = cfg_node_child_list_from_string(scratch.arena, user, str8_lit("keybindings"));
            for(CFG_NodePtrNode *n = all_keybindings.first; n != 0; n = n->next)
            {
              cfg_node_release(rd_state->cfg, n->v);
            }
            CFG_Node *keybindings = cfg_node_new(rd_state->cfg, user, str8_lit("keybindings"));
            for EachElement(idx, rd_default_binding_table)
            {
              String8 name = rd_default_binding_table[idx].string;
              CFG_Binding binding = rd_default_binding_table[idx].binding;
              CFG_Node *binding_root = cfg_node_new(rd_state->cfg, keybindings, str8_zero());
              cfg_node_new(rd_state->cfg, binding_root, name);
              cfg_node_new(rd_state->cfg, binding_root, wm_key_cfg_name_table[binding.key]);
              if(binding.modifiers & WM_Modifier_Ctrl)  {cfg_node_newf(rd_state->cfg, binding_root, "ctrl");}
              if(binding.modifiers & WM_Modifier_Shift) {cfg_node_newf(rd_state->cfg, binding_root, "shift");}
              if(binding.modifiers & WM_Modifier_Alt)   {cfg_node_newf(rd_state->cfg, binding_root, "alt");}
            }
          }break;
          
          //- rjf: config path saving/loading/applying
          case RD_CmdKind_OpenRecentProject:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            CFG_Node *path = cfg_node_child_from_string(cfg, str8_lit("path"));
            if(str8_match(cfg->string, str8_lit("recent_project"), 0) &&
               path->first->string.size != 0)
            {
              rd_cmd(RD_CmdKind_OpenProject, .file_path = path->first->string);
            }
          }break;
          case RD_CmdKind_OpenUser:
          case RD_CmdKind_OpenProject:
          {
            String8 file_root_key = (kind == RD_CmdKind_OpenUser    ? str8_lit("user") :
                                     kind == RD_CmdKind_OpenProject ? str8_lit("project") :
                                     str8_lit("other"));
            CFG_Node *file_root = cfg_node_child_from_string(cfg_node_root(), file_root_key);
            
            //- rjf: load the new file's data
            String8 file_path = rd_regs()->file_path;
            String8 file_data = data_from_file_path(scratch.arena, file_path);
            FileProperties file_props = properties_from_file_path(file_path);
            
            //- rjf: determine if the file is good
            B32 file_is_okay = (file_data.size == 0 || str8_match(str8_prefix(file_data, 9), s("// raddbg"), 0));
            
            //- rjf: determine file's version
            String8 file_version = {0};
            if(file_is_okay && file_props.size != 0)
            {
              file_version = str8_skip(file_data, 10);
              U64 line_end = str8_find_needle(file_version, 0, str8_lit("\n"), 0);
              file_version = str8_prefix(file_version, line_end);
              U64 first_space = str8_find_needle(file_version, 0, str8_lit(" "), 0);
              file_version = str8_prefix(file_version, first_space);
              file_version = str8_skip_chop_whitespace(file_version);
            }
            
            //- rjf: bad file -> alert user
            if(!file_is_okay)
            {
              log_user_errorf("\"%S\" appears to refer to an existing file which is not a RADDBG config file. This would overwrite the file.", file_path);
            }
            
            //- rjf: eliminate all old state under this file tree
            if(file_is_okay)
            {
              cfg_node_release_all_children(rd_state->cfg, file_root);
            }
            
            //- rjf: parse the new file, generate cfg entities for it
            CFG_NodePtrList file_cfg_list = {0};
            if(file_is_okay)
            {
              U64 file_version_code = version_from_str8(file_version);
              if(file_version_code < Version(0, 9, 16))
              {
                CFG_NodePtrList (*legacy_parse_function)(Arena *arena, String8 file_path, String8 data) = rd_cfg_tree_list_from_string__pre_0_9_16;
                file_cfg_list = legacy_parse_function(scratch.arena, file_path, file_data);
              }
              else
              {
                file_cfg_list = cfg_node_ptr_list_from_string(scratch.arena, rd_state->cfg, rd_state->cfg_schema_table, str8_chop_last_slash(file_path), file_data);
              }
            }
            
            //- rjf: store path
            if(file_is_okay)
            {
              switch(kind)
              {
                default:{}break;
                case RD_CmdKind_OpenUser:
                {
                  arena_clear(rd_state->user_path_arena);
                  rd_state->user_path = str8_copy(rd_state->user_path_arena, file_path);
                }break;
                case RD_CmdKind_OpenProject:
                {
                  arena_clear(rd_state->project_path_arena);
                  rd_state->project_path = str8_copy(rd_state->project_path_arena, file_path);
                }break;
              }
            }
            
            //- rjf: insert the new cfg entities into this file tree
            if(file_is_okay)
            {
              for(CFG_NodePtrNode *n = file_cfg_list.first; n != 0; n = n->next)
              {
                cfg_node_insert_child(rd_state->cfg, file_root, file_root->last, n->v);
              }
            }
            
            //- rjf: if config did not open any windows for the user, then we need to open a sensible default
            if(file_is_okay && kind == RD_CmdKind_OpenUser)
            {
              CFG_NodePtrList all_user_windows = cfg_node_child_list_from_string(scratch.arena, file_root, str8_lit("window"));
              if(all_user_windows.count == 0)
              {
                WM_Monitor monitor   = wm_primary_monitor();
                String8 monitor_name = wm_name_from_monitor(scratch.arena, monitor);
                Vec2F32 monitor_dim  = wm_dim_from_monitor(monitor);
                F32 monitor_dpi      = wm_dpi_from_monitor(monitor);
                Vec2F32 window_dim   = v2f32(monitor_dim.x*4/5, monitor_dim.y*4/5);
                if(window_dim.x == 0 || window_dim.y == 0)
                {
                  window_dim = v2f32(1280, 720);
                }
                CFG_Node *new_window = cfg_node_new(rd_state->cfg, file_root, str8_lit("window"));
                CFG_Node *size = cfg_node_new(rd_state->cfg, new_window, str8_lit("size"));
                cfg_node_newf(rd_state->cfg, size, "%f", window_dim.x);
                cfg_node_newf(rd_state->cfg, size, "%f", window_dim.y);
                rd_cmd(RD_CmdKind_ResetToDefaultPanels, .window = new_window->id);
              }
            }
            
            //- rjf: if config did not define any keybindings for the user, then we need to build a sensible default
            if(file_is_okay && kind == RD_CmdKind_OpenUser)
            {
              CFG_NodePtrList all_keybindings = cfg_node_child_list_from_string(scratch.arena, file_root, str8_lit("keybindings"));
              if(all_keybindings.count == 0)
              {
                rd_cmd(RD_CmdKind_ResetToDefaultBindings);
              }
            }
            
            //- rjf: record last-opened user in config directory
            if(file_is_okay && kind == RD_CmdKind_OpenUser && !rd_regs()->non_graphical)
            {
              rd_cmd(RD_CmdKind_RecordUserAsLastOpened);
            }
            
            //- rjf: record recently-opened projects in the user
            if(file_is_okay && kind == RD_CmdKind_OpenProject)
            {
              rd_cmd(RD_CmdKind_RecordProjectInUser);
            }
            
            //- rjf: eliminate all project-filtered tab focuses
            if(file_is_okay && kind == RD_CmdKind_OpenProject)
            {
              CFG_NodePtrList windows = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("window"));
              for(CFG_NodePtrNode *n = windows.first; n != 0; n = n->next)
              {
                CFG_PanelTree panels = cfg_panel_tree_from_cfg(scratch.arena, n->v);
                for(CFG_PanelNode *panel = panels.root; panel != &cfg_nil_panel_node; panel = cfg_panel_node_rec__depth_first_pre(panels.root, panel).next)
                {
                  if(rd_cfg_is_project_filtered(panel->selected_tab))
                  {
                    CFG_Node *fallback_tab = &cfg_nil_node;
                    for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                    {
                      CFG_Node *tab = tab_n->v;
                      if(!rd_cfg_is_project_filtered(tab))
                      {
                        fallback_tab = tab;
                        break;
                      }
                    }
                    rd_cmd(RD_CmdKind_FocusTab, .panel = panel->cfg->id, .tab = fallback_tab->id);
                  }
                }
              }
            }
            
            //- rjf: if just opened project -> set new current path
            if(kind == RD_CmdKind_OpenProject)
            {
              String8 new_current_dir = str8_chop_last_slash(rd_regs()->file_path);
              if(new_current_dir.size != 0)
              {
                rd_cmd(RD_CmdKind_SetCurrentPath, .file_path = new_current_dir);
              }
            }
            
            //- rjf: if just opened user -> load last project, if enabled
            if(kind == RD_CmdKind_OpenUser && rd_setting_b32_from_name(s("auto_load_last_project")) && rd_state->project_path.size == 0)
            {
              CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), s("user"));
              CFG_NodePtrList recent_projects = cfg_node_child_list_from_string(scratch.arena, user, s("recent_project"));
              CFG_Node *recent_project = cfg_node_ptr_list_first(&recent_projects);
              if(recent_project != &cfg_nil_node)
              {
                rd_cmd(RD_CmdKind_OpenRecentProject, .cfg = recent_project->id);
              }
            }
          }break;
          case RD_CmdKind_NewUser:
          {
            rd_cmd(RD_CmdKind_OpenUser, .file_path = str8_zero());
          }break;
          case RD_CmdKind_NewProject:
          {
            rd_cmd(RD_CmdKind_OpenProject, .file_path = str8_zero());
          }break;
          case RD_CmdKind_SaveUser:
          case RD_CmdKind_SaveProject:
          {
            String8 new_path = rd_regs()->file_path;
            B32 file_will_be_overwritten = (properties_from_file_path(new_path).created != 0);
            UI_Key key = ui_key_from_string(ui_key_zero(), str8_lit("save_config_overwrite_confirm"));
            if(file_will_be_overwritten && !rd_regs()->force_confirm && !ui_key_match(rd_state->popup_key, key))
            {
              rd_state->popup_key = key;
              rd_state->popup_active = 1;
              arena_clear(rd_state->popup_arena);
              MemoryZeroStruct(&rd_state->popup_cmds);
              rd_state->popup_title = push_str8f(rd_state->popup_arena, "Are you sure you want to save to this path?");
              rd_state->popup_desc = push_str8f(rd_state->popup_arena, "The existing file at '%S' will be overwritten.", new_path);
              RD_Regs *regs = rd_regs_copy(rd_frame_arena(), rd_regs());
              regs->force_confirm = 1;
              rd_cmd_list_push_new(rd_state->popup_arena, &rd_state->popup_cmds, rd_cmd_kind_info_table[kind].string, regs);
            }
            else switch(kind)
            {
              default:{}break;
              case RD_CmdKind_SaveUser:
              {
                arena_clear(rd_state->user_path_arena);
                rd_state->user_path = push_str8_copy(rd_state->user_path_arena, new_path);
                rd_cmd(RD_CmdKind_WriteUserData);
                rd_cmd(RD_CmdKind_RecordUserAsLastOpened);
              }break;
              case RD_CmdKind_SaveProject:
              {
                arena_clear(rd_state->project_path_arena);
                rd_state->project_path = push_str8_copy(rd_state->project_path_arena, new_path);
                rd_cmd(RD_CmdKind_WriteProjectData);
                rd_cmd(RD_CmdKind_RecordProjectInUser);
              }break;
            }
          }break;
          case RD_CmdKind_RecordProjectInUser:
          if(rd_regs()->file_path.size != 0)
          {
            String8 file_path = rd_regs()->file_path;
            CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            CFG_NodePtrList recent_projects = cfg_node_child_list_from_string(scratch.arena, user, str8_lit("recent_project"));
            CFG_Node *recent_project = &cfg_nil_node;
            for(CFG_NodePtrNode *n = recent_projects.first; n != 0; n = n->next)
            {
              if(path_match_normalized(rd_path_from_cfg(n->v), file_path))
              {
                recent_project = n->v;
                break;
              }
            }
            if(recent_project == &cfg_nil_node)
            {
              recent_project = cfg_node_new(rd_state->cfg, user, str8_lit("recent_project"));
              CFG_Node *path_root = cfg_node_new(rd_state->cfg, recent_project, str8_lit("path"));
              cfg_node_new(rd_state->cfg, path_root, file_path);
            }
            {
              CFG_Node *root = cfg_node_root();
              CFG_Node *project = cfg_node_child_from_string(root, s("project"));
              CFG_Node *name = cfg_node_child_from_string(project, s("name"));
              CFG_Node *recent_project_name_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, recent_project, s("name"));
              cfg_node_new_replace(rd_state->cfg, recent_project_name_root, name->first->string);
            }
            cfg_node_unhook(rd_state->cfg, user, recent_project);
            cfg_node_insert_child(rd_state->cfg, user, &cfg_nil_node, recent_project);
            recent_projects = cfg_node_child_list_from_string(scratch.arena, user, str8_lit("recent_project"));
            if(recent_projects.count > 32)
            {
              cfg_node_release(rd_state->cfg, recent_projects.last->v);
            }
          }break;
          case RD_CmdKind_RecordUserAsLastOpened:
          {
            String8 file_path = rd_regs()->file_path;
            String8 last_user_path = str8f(scratch.arena, "%S/raddbg/last_user", get_process_info()->user_program_config_data_path);
            write_data_to_file_path(last_user_path, file_path);
          }break;
          
          //- rjf: writing config changes
          case RD_CmdKind_WriteUserData:    dst_path = rd_state->user_path; bucket_name = str8_lit("user"); goto write;
          case RD_CmdKind_WriteProjectData: dst_path = rd_state->project_path; bucket_name = str8_lit("project"); goto write;
          write:;
          if(dst_path.size != 0)
          {
            B32 dst_exists = (properties_from_file_path(dst_path).created != 0);
            String8 temp_path = push_str8f(scratch.arena, "%S.temp", dst_path);
            String8 overwritten_path = push_str8f(scratch.arena, "%S.old", dst_path);
            CFG_Node *tree_root = cfg_node_child_from_string(cfg_node_root(), bucket_name);
            String8List strings = {0};
            str8_list_pushf(scratch.arena, &strings, "// raddbg %s %S file\n\n", BUILD_VERSION_STRING_LITERAL, bucket_name);
            for(CFG_Node *child = tree_root->first; child != &cfg_nil_node; child = child->next)
            {
              str8_list_push(scratch.arena, &strings, cfg_string_from_tree(scratch.arena, rd_state->cfg_schema_table, str8_chop_last_slash(dst_path), child));
            }
            String8 data = str8_list_join(scratch.arena, &strings, 0);
            B32 temp_write_good = write_data_to_file_path(temp_path, data);
            B32 old_del_good    = (temp_write_good && delete_file_at_path(overwritten_path));
            B32 old_move_good   = (temp_write_good && (!dst_exists || move_file_path(overwritten_path, dst_path)));
            B32 new_move_good   = (old_move_good && move_file_path(dst_path, temp_path));
            if(new_move_good && dst_exists)
            {
              delete_file_at_path(overwritten_path);
            }
            else if(!new_move_good && old_move_good && dst_exists)
            {
              move_file_path(dst_path, overwritten_path);
            }
          }break;
          
          //- rjf: opening user/project settings
          case RD_CmdKind_UserSettings:
          {
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = str8_lit("query:user_settings"), .do_implicit_root = 1, .do_big_rows = 1, .do_lister = 1);
          }break;
          case RD_CmdKind_ProjectSettings:
          {
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = str8_lit("query:project_settings"), .do_implicit_root = 1, .do_big_rows = 1, .do_lister = 1);
          }break;
          
          //- rjf: font sizes
          case RD_CmdKind_IncWindowFontSize: cfg = cfg_node_from_id(rd_regs()->window); rd_regs()->view = 0; rd_regs()->tab = 0; goto inc_font_size;
          case RD_CmdKind_IncViewFontSize:   cfg = cfg_node_from_id(rd_regs()->view); goto inc_font_size;
          inc_font_size:;
          if(cfg != &cfg_nil_node)
          {
            fnt_reset();
            F32 current_font_size = rd_font_size();
            F32 new_font_size = current_font_size+1;
            new_font_size = Clamp(6.f, new_font_size, 72.f);
            CFG_Node *font_size_cfg = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("font_size"));
            cfg_node_new_replacef(rd_state->cfg, font_size_cfg, "%I64u", (U64)new_font_size);
          }break;
          case RD_CmdKind_DecWindowFontSize: cfg = cfg_node_from_id(rd_regs()->window); rd_regs()->view = 0; rd_regs()->tab = 0; goto dec_font_size;
          case RD_CmdKind_DecViewFontSize:   cfg = cfg_node_from_id(rd_regs()->view); goto dec_font_size;
          dec_font_size:;
          if(cfg != &cfg_nil_node)
          {
            fnt_reset();
            F32 current_font_size = rd_font_size();
            F32 new_font_size = current_font_size-1;
            new_font_size = Clamp(6.f, new_font_size, 72.f);
            CFG_Node *font_size_cfg = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("font_size"));
            cfg_node_new_replacef(rd_state->cfg, font_size_cfg, "%I64u", (U64)new_font_size);
          }break;
          
          //- rjf: panel creation
          case RD_CmdKind_NewPanelLeft: {split_dir = Dir2_Left;}goto split;
          case RD_CmdKind_NewPanelUp:   {split_dir = Dir2_Up;}goto split;
          case RD_CmdKind_NewPanelRight:{split_dir = Dir2_Right;}goto split;
          case RD_CmdKind_NewPanelDown: {split_dir = Dir2_Down;}goto split;
          case RD_CmdKind_SplitPanel:
          {
            split_dir = rd_regs()->dir2;
            split_panel = cfg_node_from_id(rd_regs()->dst_panel);
          }goto split;
          split:;
          if(split_dir != Dir2_Invalid)
          {
            // rjf: unpack
            Axis2 split_axis = axis2_from_dir2(split_dir);
            Side split_side = side_from_dir2(split_dir);
            if(split_panel == &cfg_nil_node)
            {
              split_panel = cfg_node_from_id(rd_regs()->panel);
            }
            CFG_Node *new_panel_cfg = &cfg_nil_node;
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, split_panel);
            CFG_PanelNode *panel_root = panel_tree.root;
            CFG_PanelNode *panel = cfg_panel_node_from_tree_cfg(panel_root, split_panel);
            CFG_PanelNode *parent = panel->parent;
            
            // rjf: splitting on same axis as parent -> insert new sibling on same axis, adjust sizes
            if(parent != &cfg_nil_panel_node && parent->split_axis == split_axis)
            {
              CFG_Node *parent_cfg = parent->cfg;
              CFG_Node *panel_cfg = panel->cfg;
              CFG_Node *new_cfg = cfg_node_alloc(rd_state->cfg);
              cfg_node_insert_child(rd_state->cfg, parent_cfg, split_side == Side_Max ? panel_cfg : panel_cfg->prev, new_cfg);
              cfg_node_equip_stringf(rd_state->cfg, new_cfg, "%f", 1.f/(parent->child_count+1));
              for(CFG_PanelNode *child = parent->first; child != &cfg_nil_panel_node; child = child->next)
              {
                F32 old_pct = child->pct_of_parent;
                F32 new_pct = old_pct * ((F32)(parent->child_count) / (parent->child_count+1));
                cfg_node_equip_stringf(rd_state->cfg, child->cfg, "%f", new_pct);
              }
              new_panel_cfg = new_cfg;
            }
            
            // rjf: splitting on opposite axis as parent - need to create new replacement node, + new sibling
            else
            {
              CFG_Node *split_panel_prev = panel->prev->cfg;
              CFG_Node *new_parent = cfg_node_alloc(rd_state->cfg);
              CFG_Node *new_sibling = cfg_node_alloc(rd_state->cfg);
              if(panel == panel_tree.zoom_root)
              {
                CFG_Node *zoom_panel = cfg_node_child_from_string_or_alloc(rd_state->cfg, split_panel, s("zoom_root"));
                cfg_node_insert_child(rd_state->cfg, new_parent, &cfg_nil_node, zoom_panel);
              }
              cfg_node_equip_string(rd_state->cfg, new_parent, split_panel->string);
              cfg_node_equip_string(rd_state->cfg, split_panel, str8_lit("0.5"));
              cfg_node_equip_string(rd_state->cfg, new_sibling, str8_lit("0.5"));
              if(parent->cfg != &cfg_nil_node)
              {
                cfg_node_unhook(rd_state->cfg, parent->cfg, split_panel);
                cfg_node_insert_child(rd_state->cfg, parent->cfg, split_panel_prev, new_parent);
              }
              else
              {
                cfg_node_equip_string(rd_state->cfg, new_parent, str8_lit("panels"));
                CFG_Node *window_cfg = rd_window_from_cfg(split_panel);
                cfg_node_insert_child(rd_state->cfg, window_cfg, window_cfg->last, new_parent);
                if(split_axis == Axis2_X)
                {
                  cfg_node_child_from_string_or_alloc(rd_state->cfg, window_cfg, str8_lit("split_x"));
                }
                else
                {
                  cfg_node_release(rd_state->cfg, cfg_node_child_from_string(window_cfg, str8_lit("split_x")));
                }
              }
              CFG_Node *min = split_panel;
              CFG_Node *max = new_sibling;
              if(split_side == Side_Min)
              {
                Swap(CFG_Node *, min, max);
              }
              cfg_node_insert_child(rd_state->cfg, new_parent, new_parent->last, min);
              cfg_node_insert_child(rd_state->cfg, new_parent, new_parent->last, max);
              new_panel_cfg = new_sibling;
            }
            
            // rjf: pre-emptively set up the animation rectangle, depending on where
            // the new panel was inserted
            {
              RD_WindowState *ws = rd_window_state_from_cfg(new_panel_cfg);
              if(ws != &rd_nil_window_state)
              {
                ui_select_state(ws->ui);
                CFG_PanelTree new_panel_tree = cfg_panel_tree_from_cfg(scratch.arena, new_panel_cfg);
                CFG_PanelNode *new_panel = cfg_panel_node_from_tree_cfg(new_panel_tree.root, new_panel_cfg);
                Rng2F32 stub_content_rect = r2f32p(0, 0, 1000, 1000);
                Vec2F32 stub_content_rect_dim = dim_2f32(stub_content_rect);
                Rng2F32 new_rect_px  = cfg_target_rect_from_panel_node(stub_content_rect, new_panel_tree.root, new_panel);
                Rng2F32 new_rect_pct = r2f32p(new_rect_px.x0/stub_content_rect_dim.x,
                                              new_rect_px.y0/stub_content_rect_dim.y,
                                              new_rect_px.x1/stub_content_rect_dim.x,
                                              new_rect_px.y1/stub_content_rect_dim.y);
                if(new_panel->prev != &cfg_nil_panel_node)
                {
                  Rng2F32 target_prev_rect_px  = cfg_target_rect_from_panel_node(stub_content_rect, panel_tree.root, cfg_panel_node_from_tree_cfg(panel_tree.root, new_panel->prev->cfg));
                  Rng2F32 target_prev_rect_pct = r2f32p(target_prev_rect_px.x0/stub_content_rect_dim.x,
                                                        target_prev_rect_px.y0/stub_content_rect_dim.y,
                                                        target_prev_rect_px.x1/stub_content_rect_dim.x,
                                                        target_prev_rect_px.y1/stub_content_rect_dim.y);
                  Rng2F32 prev_rect_pct = r2f32p(ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x0", new_panel->prev->cfg), target_prev_rect_pct.x0, .initial = target_prev_rect_pct.x0, .rate = rd_state->menu_animation_rate),
                                                 ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y0", new_panel->prev->cfg), target_prev_rect_pct.y0, .initial = target_prev_rect_pct.y0, .rate = rd_state->menu_animation_rate),
                                                 ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x1", new_panel->prev->cfg), target_prev_rect_pct.x1, .initial = target_prev_rect_pct.x1, .rate = rd_state->menu_animation_rate),
                                                 ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y1", new_panel->prev->cfg), target_prev_rect_pct.y1, .initial = target_prev_rect_pct.y1, .rate = rd_state->menu_animation_rate));
                  new_rect_pct = prev_rect_pct;
                  new_rect_pct.p0.v[split_axis] = new_rect_pct.p1.v[split_axis];
                }
                if(new_panel->next != &cfg_nil_panel_node)
                {
                  Rng2F32 target_next_rect_px  = cfg_target_rect_from_panel_node(stub_content_rect, panel_tree.root, cfg_panel_node_from_tree_cfg(panel_tree.root, new_panel->next->cfg));
                  Rng2F32 target_next_rect_pct = r2f32p(target_next_rect_px.x0/stub_content_rect_dim.x,
                                                        target_next_rect_px.y0/stub_content_rect_dim.y,
                                                        target_next_rect_px.x1/stub_content_rect_dim.x,
                                                        target_next_rect_px.y1/stub_content_rect_dim.y);
                  Rng2F32 next_rect_pct = r2f32p(ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x0", new_panel->next->cfg), target_next_rect_pct.x0, .initial = target_next_rect_pct.x0, .rate = rd_state->menu_animation_rate),
                                                 ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y0", new_panel->next->cfg), target_next_rect_pct.y0, .initial = target_next_rect_pct.y0, .rate = rd_state->menu_animation_rate),
                                                 ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x1", new_panel->next->cfg), target_next_rect_pct.x1, .initial = target_next_rect_pct.x1, .rate = rd_state->menu_animation_rate),
                                                 ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y1", new_panel->next->cfg), target_next_rect_pct.y1, .initial = target_next_rect_pct.y1, .rate = rd_state->menu_animation_rate));
                  new_rect_pct = next_rect_pct;
                  new_rect_pct.p1.v[split_axis] = new_rect_pct.p0.v[split_axis];
                }
                ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x0", new_panel->cfg), new_rect_pct.x0, .initial = new_rect_pct.x0, .reset = 1, .rate = rd_state->menu_animation_rate);
                ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_x1", new_panel->cfg), new_rect_pct.x1, .initial = new_rect_pct.x1, .reset = 1, .rate = rd_state->menu_animation_rate);
                ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y0", new_panel->cfg), new_rect_pct.y0, .initial = new_rect_pct.y0, .reset = 1, .rate = rd_state->menu_animation_rate);
                ui_anim(ui_key_from_stringf(ui_key_zero(), "panel_%p_y1", new_panel->cfg), new_rect_pct.y1, .initial = new_rect_pct.y1, .reset = 1, .rate = rd_state->menu_animation_rate);
              }
            }
            
            // rjf: if this split was caused by drag/dropping a tab, and the originating panel
            // has no further tabs, then close the originating panel
            CFG_Node *dragdrop_origin_panel_cfg = cfg_node_from_id(rd_regs()->panel);
            CFG_Node *dragdrop_tab = cfg_node_from_id(rd_regs()->view);
            if(kind == RD_CmdKind_SplitPanel &&
               new_panel_cfg != &cfg_nil_node && dragdrop_tab != &cfg_nil_node && dragdrop_origin_panel_cfg != &cfg_nil_node)
            {
              cfg_node_unhook(rd_state->cfg, dragdrop_origin_panel_cfg, dragdrop_tab);
              cfg_node_insert_child(rd_state->cfg, new_panel_cfg, new_panel_cfg->last, dragdrop_tab);
              CFG_PanelTree origin_panel_tree = cfg_panel_tree_from_cfg(scratch.arena, dragdrop_origin_panel_cfg);
              CFG_PanelNode *origin_panel = cfg_panel_node_from_tree_cfg(origin_panel_tree.root, dragdrop_origin_panel_cfg);
              if(origin_panel->selected_tab == &cfg_nil_node)
              {
                for(CFG_NodePtrNode *n = origin_panel->tabs.first; n != 0; n = n->next)
                {
                  if(!rd_cfg_is_project_filtered(n->v))
                  {
                    rd_cmd(RD_CmdKind_FocusTab, .panel = origin_panel->cfg->id, .tab = n->v->id);
                    break;
                  }
                }
              }
              if(origin_panel->cfg != split_panel && origin_panel->tabs.count == 0)
              {
                rd_cmd(RD_CmdKind_ClosePanel);
              }
              rd_cmd(RD_CmdKind_FocusTab, .panel = new_panel_cfg->id, .tab = dragdrop_tab->id);
            }
            
            // rjf: focus new panel
            if(new_panel_cfg != &cfg_nil_node)
            {
              rd_cmd(RD_CmdKind_FocusPanel, .panel = new_panel_cfg->id);
            }
            
            // rjf: tabs on bottom on split panel? -> tabs on bottom on new panel
            if(panel->tab_side == Side_Max && split_axis == Axis2_X)
            {
              rd_cmd(RD_CmdKind_TabBarBottom, .panel = new_panel_cfg->id);
            }
          }break;
          
          //- rjf: panel rotation
          case RD_CmdKind_RotatePanelColumns:
          {
            CFG_Node *panel_cfg = cfg_node_from_id(rd_regs()->panel);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, panel_cfg);
            CFG_PanelNode *panel = cfg_panel_node_from_tree_cfg(panel_tree.root, panel_cfg);
            CFG_PanelNode *parent = &cfg_nil_panel_node;
            for(CFG_PanelNode *p = panel->parent; p != &cfg_nil_panel_node; p = p->parent)
            {
              if(p->split_axis == Axis2_X)
              {
                parent = p;
                break;
              }
            }
            if(parent != &cfg_nil_panel_node && parent->child_count > 1)
            {
              CFG_Node *rotated = parent->first->cfg;
              cfg_node_unhook(rd_state->cfg, parent->cfg, parent->first->cfg);
              cfg_node_insert_child(rd_state->cfg, parent->cfg, parent->last->cfg, rotated);
            }
          }break;
          
          //- rjf: panel focusing
          case RD_CmdKind_NextPanel: panel_sib_off = OffsetOf(CFG_PanelNode, next); panel_child_off = OffsetOf(CFG_PanelNode, first); goto cycle;
          case RD_CmdKind_PrevPanel: panel_sib_off = OffsetOf(CFG_PanelNode, prev); panel_child_off = OffsetOf(CFG_PanelNode, last); goto cycle;
          cycle:;
          {
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, cfg_node_from_id(rd_regs()->window));
            CFG_PanelNode *panel_nav_root = (panel_tree.zoom_root != &cfg_nil_panel_node ? panel_tree.zoom_root : panel_tree.root);
            CFG_PanelNode *next_focused = &cfg_nil_panel_node;
            for(CFG_PanelNode *p = panel_tree.focused;
                p != &cfg_nil_panel_node;
                p = cfg_panel_node_rec__depth_first(panel_nav_root, p, panel_sib_off, panel_child_off).next)
            {
              if(p != panel_tree.focused && p->first == &cfg_nil_panel_node)
              {
                next_focused = p;
                break;
              }
            }
            if(next_focused == &cfg_nil_panel_node)
            {
              for(CFG_PanelNode *p = panel_nav_root;
                  p != &cfg_nil_panel_node;
                  p = cfg_panel_node_rec__depth_first(panel_nav_root, p, panel_sib_off, panel_child_off).next)
              {
                if(p != panel_tree.focused && p->first == &cfg_nil_panel_node)
                {
                  next_focused = p;
                  break;
                }
              }
            }
            rd_cmd(RD_CmdKind_FocusPanel, .panel = next_focused->cfg->id);
          }break;
          case RD_CmdKind_ParentPanel:
          {
            CFG_Node *panel = cfg_node_from_id(rd_regs()->panel);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, cfg_node_from_id(rd_regs()->window));
            CFG_PanelNode *panel_node = cfg_panel_node_from_tree_cfg(panel_tree.root, panel);
            CFG_PanelNode *parent_node = panel_node->parent;
            if(parent_node != &cfg_nil_panel_node)
            {
              rd_cmd(RD_CmdKind_FocusPanel, .panel = parent_node->cfg->id);
            }
          }break;
          case RD_CmdKind_FocusPanel:
          {
            CFG_Node *panel = cfg_node_from_id(rd_regs()->panel);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, panel);
            CFG_Node *selection_cfg = &cfg_nil_node;
            for(CFG_PanelNode *p = panel_tree.root;
                p != &cfg_nil_panel_node;
                p = cfg_panel_node_rec__depth_first_pre(panel_tree.root, p).next)
            {
              CFG_Node *p_cfg = p->cfg;
              CFG_Node *p_selection = cfg_node_child_from_string(p_cfg, str8_lit("selected"));
              if(selection_cfg == &cfg_nil_node)
              {
                selection_cfg = p_selection;
              }
              else for(CFG_Node *s = p_selection; s != &cfg_nil_node; s = cfg_node_child_from_string(p_cfg, str8_lit("selected")))
              {
                cfg_node_release(rd_state->cfg, s);
              }
            }
            if(selection_cfg == &cfg_nil_node)
            {
              selection_cfg = cfg_node_alloc(rd_state->cfg);
              cfg_node_equip_string(rd_state->cfg, selection_cfg, str8_lit("selected"));
            }
            if(panel != &cfg_nil_node)
            {
              cfg_node_insert_child(rd_state->cfg, panel, &cfg_nil_node, selection_cfg);
              CFG_Node *window = rd_window_from_cfg(panel);
              RD_WindowState *ws = rd_window_state_from_cfg(window);
              ws->menu_bar_focused = 0;
            }
          }break;
          
          //- rjf: directional panel focus changing
          case RD_CmdKind_FocusPanelRight: panel_change_dir = v2s32(+1, +0); goto focus_panel_dir;
          case RD_CmdKind_FocusPanelLeft:  panel_change_dir = v2s32(-1, +0); goto focus_panel_dir;
          case RD_CmdKind_FocusPanelUp:    panel_change_dir = v2s32(+0, -1); goto focus_panel_dir;
          case RD_CmdKind_FocusPanelDown:  panel_change_dir = v2s32(+0, +1); goto focus_panel_dir;
          focus_panel_dir:;
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            CFG_PanelNode *panel_nav_root = (panel_tree.zoom_root != &cfg_nil_panel_node ? panel_tree.zoom_root : panel_tree.root);
            CFG_PanelNode *src_panel = panel_tree.focused;
            Rng2F32 src_panel_rect = cfg_target_rect_from_panel_node(r2f32(v2f32(0, 0), v2f32(1000, 1000)), panel_nav_root, src_panel);
            Vec2F32 src_panel_center = center_2f32(src_panel_rect);
            Vec2F32 src_panel_half_dim = scale_2f32(dim_2f32(src_panel_rect), 0.5f);
            Vec2F32 travel_dim = add_2f32(src_panel_half_dim, v2f32(10.f, 10.f));
            Vec2F32 travel_dst = add_2f32(src_panel_center, mul_2f32(travel_dim, v2f32((F32)panel_change_dir.x, (F32)panel_change_dir.y)));
            CFG_PanelNode *dst_root = &cfg_nil_panel_node;
            for(CFG_PanelNode *p = panel_nav_root; p != &cfg_nil_panel_node; p = cfg_panel_node_rec__depth_first_pre(panel_nav_root, p).next)
            {
              if(p == src_panel || p->first != &cfg_nil_panel_node)
              {
                continue;
              }
              Rng2F32 p_rect = cfg_target_rect_from_panel_node(r2f32(v2f32(0, 0), v2f32(1000, 1000)), panel_nav_root, p);
              if(contains_2f32(p_rect, travel_dst))
              {
                dst_root = p;
                break;
              }
            }
            if(dst_root != &cfg_nil_panel_node)
            {
              CFG_PanelNode *dst_panel = &cfg_nil_panel_node;
              for(CFG_PanelNode *p = dst_root; p != &cfg_nil_panel_node; p = cfg_panel_node_rec__depth_first_pre(dst_root, p).next)
              {
                if(p->first == &cfg_nil_panel_node && p != src_panel)
                {
                  dst_panel = p;
                  break;
                }
              }
              rd_cmd(RD_CmdKind_FocusPanel, .panel = dst_panel->cfg->id);
            }
          }break;
          
          //- rjf: panel zooming
          case RD_CmdKind_ToggleZoomPanel:
          case RD_CmdKind_ZoomPanel:
          case RD_CmdKind_UnzoomPanel:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_Node *panel = cfg_node_from_id(rd_regs()->panel);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            ws->panel_hoist_cfg_id = rd_regs()->panel;
            
            // rjf: remove existing zoom
            B32 already_zoomed = 0;
            {
              CFG_PanelNode *zoom_root = panel_tree.zoom_root;
              if(zoom_root->cfg != &cfg_nil_node)
              {
                already_zoomed = 1;
                cfg_node_release(rd_state->cfg, cfg_node_child_from_string(zoom_root->cfg, s("zoom_root")));
              }
            }
            
            // rjf: not already zoomed? -> zoom
            if(!already_zoomed || kind == RD_CmdKind_ZoomPanel)
            {
              cfg_node_child_from_string_or_alloc(rd_state->cfg, panel, s("zoom_root"));
            }
          }break;
          
          //- rjf: undo/redo
          case RD_CmdKind_Undo:{}break;
          case RD_CmdKind_Redo:{}break;
          
          //- rjf: focus history
          case RD_CmdKind_GoBack:{}break;
          case RD_CmdKind_GoForward:{}break;
          
          //- rjf: files
          case RD_CmdKind_SetCurrentPath:
          {
            CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            CFG_Node *current_path = cfg_node_child_from_string_or_alloc(rd_state->cfg, user, str8_lit("current_path"));
            cfg_node_new_replace(rd_state->cfg, current_path, rd_regs()->file_path);
          }break;
          case RD_CmdKind_SetFileReplacementPath:
          {
            // NOTE(rjf):
            //
            // foo.c
            // C:/test/bar/baz/foo.c
            // -> override foo.c -> C:/test/bar/baz/foo.c
            //
            // C:/foo/bar/baz.c
            // D:/foo/bar/baz.c
            // -> override C: -> D:
            //
            // C:/1/2/foo/bar.c
            // C:/2/3/foo/bar.c
            // -> override C:/1/2 -> C:2/3
            //
            // C:/foo/bar/baz.c
            // D:/1/2/3.c
            // -> override C:/foo/bar/baz.c -> D:/1/2/3.c
            
            //- rjf: unpack
            String8 src_path = rd_regs()->string;
            String8 dst_path = rd_regs()->file_path;
            PathStyle src_style = path_style_from_str8(src_path);
            PathStyle dst_style = path_style_from_str8(dst_path);
            String8List src_path_parts = str8_split_path(scratch.arena, src_path);
            String8List dst_path_parts = str8_split_path(scratch.arena, dst_path);
            
            //- rjf: reverse path parts
            String8List src_path_parts__reversed = {0};
            String8List dst_path_parts__reversed = {0};
            for(String8Node *n = src_path_parts.first; n != 0; n = n->next)
            {
              str8_list_push_front(scratch.arena, &src_path_parts__reversed, n->string);
            }
            for(String8Node *n = dst_path_parts.first; n != 0; n = n->next)
            {
              str8_list_push_front(scratch.arena, &dst_path_parts__reversed, n->string);
            }
            
            //- rjf: trace from each path upwards, in lock-step, to find the first difference
            // between the paths
            String8Node *first_diff_src = src_path_parts__reversed.first;
            String8Node *first_diff_dst = dst_path_parts__reversed.first;
            for(;first_diff_src != 0 && first_diff_dst != 0;)
            {
              if(!str8_match(first_diff_src->string, first_diff_dst->string, StringMatchFlag_CaseInsensitive) ||
                 first_diff_src->next == 0 ||
                 first_diff_dst->next == 0)
              {
                break;
              }
              first_diff_src = first_diff_src->next;
              first_diff_dst = first_diff_dst->next;
            }
            
            //- rjf: form final map paths
            String8List map_src_parts = {0};
            String8List map_dst_parts = {0};
            for(String8Node *n = first_diff_src; n != 0; n = n->next)
            {
              str8_list_push_front(scratch.arena, &map_src_parts, n->string);
            }
            for(String8Node *n = first_diff_dst; n != 0; n = n->next)
            {
              str8_list_push_front(scratch.arena, &map_dst_parts, n->string);
            }
            String8 map_src = str8_path_list_join_by_style(scratch.arena, &map_src_parts, src_style);
            String8 map_dst = str8_path_list_join_by_style(scratch.arena, &map_dst_parts, dst_style);
            
            //- rjf: store as file path map cfg
            CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            {
              CFG_NodePtrList cfgs = cfg_node_child_list_from_string(scratch.arena, user, str8_lit("file_path_map"));
              CFG_Node *map = &cfg_nil_node;
              for(CFG_NodePtrNode *n = cfgs.first; n != 0; n = n->next)
              {
                CFG_Node *src = cfg_node_child_from_string(n->v, str8_lit("source"));
                if(path_match_normalized(src->first->string, map_src))
                {
                  map = n->v;
                  break;
                }
              }
              if(map == &cfg_nil_node)
              {
                map = cfg_node_new(rd_state->cfg, user, str8_lit("file_path_map"));
              }
              CFG_Node *src = cfg_node_child_from_string_or_alloc(rd_state->cfg, map, str8_lit("source"));
              CFG_Node *dst = cfg_node_child_from_string_or_alloc(rd_state->cfg, map, str8_lit("dest"));
              cfg_node_new_replace(rd_state->cfg, src, map_src);
              cfg_node_new_replace(rd_state->cfg, dst, map_dst);
            }
          }break;
          
          //- rjf: panel removal
          case RD_CmdKind_ClosePanel:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            CFG_PanelNode *panel = cfg_panel_node_from_tree_cfg(panel_tree.root, cfg_node_from_id(rd_regs()->panel));
            CFG_PanelNode *parent = panel->parent;
            if(parent != &cfg_nil_panel_node)
            {
              Axis2 split_axis = parent->split_axis;
              
              // NOTE(rjf): If we're removing all but the last child of this parent,
              // we should just remove both children.
              if(parent->child_count == 2)
              {
                CFG_PanelNode *discard_child = panel;
                CFG_PanelNode *keep_child = (panel == parent->first ? parent->last : parent->first);
                CFG_PanelNode *grandparent = parent->parent;
                CFG_PanelNode *parent_prev = parent->prev;
                F32 pct_of_parent = parent->pct_of_parent;
                
                // rjf: unhook kept child
                cfg_node_unhook(rd_state->cfg, parent->cfg, keep_child->cfg);
                
                // rjf: unhook this subtree
                if(grandparent != &cfg_nil_panel_node)
                {
                  cfg_node_unhook(rd_state->cfg, grandparent->cfg, parent->cfg);
                }
                
                // rjf: release the containing tree
                {
                  cfg_node_release(rd_state->cfg, parent->cfg);
                }
                
                // rjf: re-hook our kept child into the overall tree
                if(grandparent == &cfg_nil_panel_node)
                {
                  if(keep_child->split_axis == Axis2_X)
                  {
                    cfg_node_child_from_string_or_alloc(rd_state->cfg, window, str8_lit("split_x"));
                  }
                  else
                  {
                    cfg_node_release(rd_state->cfg, cfg_node_child_from_string(window, str8_lit("split_x")));
                  }
                  cfg_node_equip_string(rd_state->cfg, keep_child->cfg, str8_lit("panels"));
                  cfg_node_insert_child(rd_state->cfg, window, window->last, keep_child->cfg);
                }
                else
                {
                  cfg_node_insert_child(rd_state->cfg, grandparent->cfg, parent_prev->cfg, keep_child->cfg);
                  cfg_node_equip_stringf(rd_state->cfg, keep_child->cfg, "%f", pct_of_parent);
                }
                
                // rjf: keep-child split-axis == grandparent split-axis? bubble keep-child up into grandparent's children
                if(grandparent != &cfg_nil_panel_node && grandparent->split_axis == keep_child->split_axis && keep_child->first != &cfg_nil_panel_node)
                {
                  cfg_node_unhook(rd_state->cfg, grandparent->cfg, keep_child->cfg);
                  CFG_Node *prev = parent_prev->cfg;
                  for(CFG_PanelNode *child = keep_child->first, *next = &cfg_nil_panel_node; child != &cfg_nil_panel_node; child = next)
                  {
                    next = child->next;
                    cfg_node_unhook(rd_state->cfg, keep_child->cfg, child->cfg);
                    cfg_node_insert_child(rd_state->cfg, grandparent->cfg, prev, child->cfg);
                    prev = child->cfg;
                    F32 old_pct = child->pct_of_parent;
                    F32 new_pct = old_pct * pct_of_parent;
                    cfg_node_equip_stringf(rd_state->cfg, child->cfg, "%f", new_pct);
                  }
                  cfg_node_release(rd_state->cfg, keep_child->cfg);
                }
                
                // rjf: reset focus, if needed
                if(panel_tree.focused == discard_child)
                {
                  CFG_PanelTree new_panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
                  CFG_PanelNode *new_focused = cfg_panel_node_from_tree_cfg(panel_tree.root, keep_child->cfg);
                  for(CFG_PanelNode *grandchild = new_focused; grandchild != &cfg_nil_panel_node; grandchild = grandchild->first)
                  {
                    new_focused = grandchild;
                  }
                  rd_cmd(RD_CmdKind_FocusPanel, .panel = new_focused->cfg->id);
                }
              }
              // NOTE(rjf): Otherwise we can just remove this child.
              else
              {
                // rjf: remove
                CFG_PanelNode *next = &cfg_nil_panel_node;
                F32 removed_size_pct = panel->pct_of_parent;
                if(next == &cfg_nil_panel_node) { next = panel->prev; }
                if(next == &cfg_nil_panel_node) { next = panel->next; }
                cfg_node_unhook(rd_state->cfg, parent->cfg, panel->cfg);
                cfg_node_release(rd_state->cfg, panel->cfg);
                
                // rjf: resize siblings to this node
                {
                  CFG_PanelTree new_panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
                  CFG_PanelNode *new_parent = cfg_panel_node_from_tree_cfg(new_panel_tree.root, parent->cfg);
                  for(CFG_PanelNode *child = new_parent->first; child != &cfg_nil_panel_node; child = child->next)
                  {
                    CFG_Node *cfg = child->cfg;
                    F32 old_pct = child->pct_of_parent;
                    F32 new_pct = old_pct / (1.f-removed_size_pct);
                    cfg_node_equip_stringf(rd_state->cfg, cfg, "%f", new_pct);
                  }
                }
                
                // rjf: reset focus, if needed
                if(panel_tree.focused == panel)
                {
                  CFG_PanelTree new_panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
                  CFG_PanelNode *new_focused = cfg_panel_node_from_tree_cfg(panel_tree.root, next->cfg);
                  for(CFG_PanelNode *grandchild = new_focused; grandchild != &cfg_nil_panel_node; grandchild = grandchild->first)
                  {
                    new_focused = grandchild;
                  }
                  rd_cmd(RD_CmdKind_FocusPanel, .panel = new_focused->cfg->id);
                }
              }
            }
          }break;
          
          //- rjf: panel tab controls
          case RD_CmdKind_FocusTab:
          {
            CFG_Node *tab = cfg_node_from_id(rd_regs()->tab);
            CFG_Node *panel = tab->parent;
            if(panel == &cfg_nil_node)
            {
              panel = cfg_node_from_id(rd_regs()->panel);
            }
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, panel);
            CFG_PanelNode *panel_node = cfg_panel_node_from_tree_cfg(panel_tree.root, panel);
            CFG_Node *selection_cfg = &cfg_nil_node;
            for(CFG_NodePtrNode *n = panel_node->tabs.first; n != 0; n = n->next)
            {
              CFG_Node *tab_selection_cfg = cfg_node_child_from_string(n->v, str8_lit("selected"));
              if(selection_cfg == &cfg_nil_node)
              {
                selection_cfg = tab_selection_cfg;
                cfg_node_unhook(rd_state->cfg, n->v, selection_cfg);
              }
              else for(CFG_Node *s = tab_selection_cfg; s != &cfg_nil_node; s = cfg_node_child_from_string(n->v, str8_lit("selected")))
              {
                cfg_node_release(rd_state->cfg, s);
              }
            }
            if(selection_cfg == &cfg_nil_node)
            {
              selection_cfg = cfg_node_alloc(rd_state->cfg);
              cfg_node_equip_string(rd_state->cfg, selection_cfg, str8_lit("selected"));
            }
            if(tab != &cfg_nil_node)
            {
              cfg_node_insert_child(rd_state->cfg, tab, &cfg_nil_node, selection_cfg);
            }
            else
            {
              cfg_node_release(rd_state->cfg, selection_cfg);
            }
          }break;
          case RD_CmdKind_NextTab:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            CFG_PanelNode *focused = panel_tree.focused;
            CFG_NodePtrNode *selected_tab_n = 0;
            for(CFG_NodePtrNode *n = focused->tabs.first; n != 0; n = n->next)
            {
              if(n->v == focused->selected_tab)
              {
                selected_tab_n = n;
                break;
              }
            }
            CFG_Node *next_selected_tab = &cfg_nil_node;
            U64 idx = 0;
            for(CFG_NodePtrNode *tab_n = selected_tab_n;
                tab_n != 0 && (tab_n != selected_tab_n || idx == 0);
                ((tab_n->next == 0) ? (tab_n = focused->tabs.first) : (tab_n = tab_n->next)), idx += 1)
            {
              if(!rd_cfg_is_project_filtered(tab_n->v) && tab_n != selected_tab_n)
              {
                next_selected_tab = tab_n->v;
                break;
              }
            }
            if(next_selected_tab != &cfg_nil_node)
            {
              rd_cmd(RD_CmdKind_FocusTab, .tab = next_selected_tab->id);
            }
          }break;
          case RD_CmdKind_PrevTab:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            CFG_PanelNode *focused = panel_tree.focused;
            CFG_NodePtrNode *selected_tab_n = 0;
            for(CFG_NodePtrNode *n = focused->tabs.last; n != 0; n = n->prev)
            {
              if(n->v == focused->selected_tab)
              {
                selected_tab_n = n;
                break;
              }
            }
            CFG_Node *next_selected_tab = &cfg_nil_node;
            U64 idx = 0;
            for(CFG_NodePtrNode *tab_n = selected_tab_n;
                tab_n != 0 && (tab_n != selected_tab_n || idx == 0);
                ((tab_n->prev == 0) ? (tab_n = focused->tabs.last) : (tab_n = tab_n->prev)), idx += 1)
            {
              if(!rd_cfg_is_project_filtered(tab_n->v) && tab_n != selected_tab_n)
              {
                next_selected_tab = tab_n->v;
                break;
              }
            }
            if(next_selected_tab != &cfg_nil_node)
            {
              rd_cmd(RD_CmdKind_FocusTab, .tab = next_selected_tab->id);
            }
          }break;
          case RD_CmdKind_MoveTabRight:
          case RD_CmdKind_MoveTabLeft:
          {
            CFG_Node *tab = cfg_node_from_id(rd_regs()->tab);
            CFG_Node *window = rd_window_from_cfg(tab);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            CFG_PanelNode *panel = cfg_panel_node_from_tree_cfg(panel_tree.root, tab->parent);
            CFG_NodePtrList filtered_tabs = {0};
            for(CFG_NodePtrNode *n = panel->tabs.first; n != 0; n = n->next)
            {
              if(rd_cfg_is_project_filtered(n->v))
              {
                continue;
              }
              cfg_node_ptr_list_push(scratch.arena, &filtered_tabs, n->v);
            }
            CFG_Node *tab_prev2 = &cfg_nil_node;
            CFG_Node *tab_prev = &cfg_nil_node;
            CFG_Node *tab_next = &cfg_nil_node;
            {
              CFG_Node *prev2 = &cfg_nil_node;
              CFG_Node *prev = &cfg_nil_node;
              CFG_Node *next = &cfg_nil_node;
              for(CFG_NodePtrNode *n = filtered_tabs.first; n != 0; (prev2 = prev, prev = n->v, n = n->next))
              {
                next = n->next ? n->next->v : &cfg_nil_node;
                if(n->v == tab)
                {
                  tab_prev2 = prev2;
                  tab_prev = prev;
                  tab_next = next;
                  break;
                }
              }
            }
            CFG_Node *new_prev = (kind == RD_CmdKind_MoveTabRight ? tab_next : tab_prev2);
            if(new_prev == tab_prev && filtered_tabs.last)
            {
              new_prev = filtered_tabs.last->v;
            }
            rd_cmd(RD_CmdKind_MoveView,
                   .dst_panel = panel->cfg->id,
                   .view     = tab->id,
                   .prev_tab  = new_prev->id);
          }break;
          case RD_CmdKind_BuildTab:
          {
            String8 expr_file_path = rd_file_path_from_eval_string(scratch.arena, rd_regs()->expr);
            CFG_Node *panel = cfg_node_from_id(rd_regs()->panel);
            CFG_Node *tab = cfg_node_new(rd_state->cfg, panel, rd_regs()->string);
            CFG_Node *expr = cfg_node_new(rd_state->cfg, tab, str8_lit("expression"));
            cfg_node_new(rd_state->cfg, expr, rd_regs()->expr);
            if(expr_file_path.size != 0)
            {
              CFG_Node *project = cfg_node_new(rd_state->cfg, tab, str8_lit("project"));
              cfg_node_new(rd_state->cfg, project, rd_state->project_path);
            }
            rd_cmd(RD_CmdKind_FocusTab, .tab = tab->id);
          }break;
          case RD_CmdKind_DuplicateTab:
          {
            CFG_Node *src = cfg_node_from_id(rd_regs()->tab);
            CFG_Node *dst = cfg_node_deep_copy(rd_state->cfg, src);
            cfg_node_insert_child(rd_state->cfg, src->parent, src, dst);
            rd_cmd(RD_CmdKind_FocusTab, .tab = dst->id);
          }break;
          case RD_CmdKind_CopyTabFullPath:
          {
            CFG_Node *tab = cfg_node_from_id(rd_regs()->tab);
            String8 expr = rd_expr_from_cfg(tab);
            String8 full_path = rd_file_path_from_eval_string(scratch.arena, expr);
            wm_set_clipboard_text(full_path);
          }break;
          case RD_CmdKind_CloseTab:
          {
            CFG_Node *tab = cfg_node_from_id(rd_regs()->tab);
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, tab);
            CFG_PanelNode *panel = cfg_panel_node_from_tree_cfg(panel_tree.root, tab->parent);
            if(panel->selected_tab == tab)
            {
              B32 found_selected = 0;
              CFG_Node *next_selected_tab = &cfg_nil_node;
              for(CFG_NodePtrNode *n = panel->tabs.first; n != 0; n = n->next)
              {
                if(n->v == panel->selected_tab)
                {
                  found_selected = 1;
                }
                else if(!rd_cfg_is_project_filtered(n->v))
                {
                  next_selected_tab = n->v;
                  if(found_selected)
                  {
                    break;
                  }
                }
              }
              rd_cmd(RD_CmdKind_FocusTab, .tab = next_selected_tab->id);
            }
            cfg_node_release(rd_state->cfg, tab);
          }break;
          case RD_CmdKind_MoveView:
          {
            CFG_Node *view = cfg_node_from_id(rd_regs()->view);
            CFG_Node *prev_tab = cfg_node_from_id(rd_regs()->prev_tab);
            CFG_Node *src_panel = view->parent;
            CFG_Node *dst_panel = cfg_node_from_id(rd_regs()->dst_panel);
            if(dst_panel != &cfg_nil_node && prev_tab != view)
            {
              cfg_node_unhook(rd_state->cfg, src_panel, view);
              cfg_node_insert_child(rd_state->cfg, dst_panel, prev_tab, view);
              rd_cmd(RD_CmdKind_FocusTab, .panel = dst_panel->id, .tab = view->id);
              rd_cmd(RD_CmdKind_FocusPanel, .panel = dst_panel->id);
              CFG_PanelTree src_panel_tree = cfg_panel_tree_from_cfg(scratch.arena, src_panel);
              CFG_PanelNode *src_panel_node = cfg_panel_node_from_tree_cfg(src_panel_tree.root, src_panel);
              B32 src_panel_is_empty = 0;
              if(src_panel != dst_panel)
              {
                src_panel_is_empty = 1;
                for(CFG_NodePtrNode *n = src_panel_node->tabs.first; n != 0; n = n->next)
                {
                  if(!rd_cfg_is_project_filtered(n->v))
                  {
                    rd_cmd(RD_CmdKind_FocusTab, .panel = src_panel->id, .tab = n->v->id);
                    src_panel_is_empty = 0;
                    break;
                  }
                }
              }
              if(src_panel_is_empty)
              {
                rd_cmd(RD_CmdKind_ClosePanel, .panel = src_panel->id);
              }
            }
          }break;
          case RD_CmdKind_TabBarTop:
          {
            CFG_Node *panel = cfg_node_from_id(rd_regs()->panel);
            cfg_node_release(rd_state->cfg, cfg_node_child_from_string(panel, s("tabs_on_bottom")));
          }break;
          case RD_CmdKind_TabBarBottom:
          {
            CFG_Node *panel = cfg_node_from_id(rd_regs()->panel);
            cfg_node_child_from_string_or_alloc(rd_state->cfg, panel, s("tabs_on_bottom"));
          }break;
          case RD_CmdKind_TabSettings:
          {
            String8 expr = str8f(scratch.arena, "query:config.$%I64x", rd_regs()->tab);
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = expr, .do_implicit_root = 1, .do_big_rows = 1, .do_lister = 1);
          }break;
          
          //- rjf: files
          case RD_CmdKind_Open:
          {
            String8 path = path_absolute_dst_from_relative_dst_src(scratch.arena, rd_regs()->file_path, get_current_path(scratch.arena));
            FileProperties props = properties_from_file_path(path);
            if(props.created != 0)
            {
              rd_cmd(RD_CmdKind_BuildTab, .string = s("pending"), .expr = rd_eval_string_from_file_path(scratch.arena, path));
            }
            else
            {
              log_user_errorf("Couldn't open file at \"%S\".", path);
            }
          }break;
          case RD_CmdKind_OpenSourceFileFromDebugInfo:
          {
            String8 path = rd_regs()->file_path;
            rd_cmd(RD_CmdKind_FindCodeLocation, .file_path = path, .line_num = 0, .vaddr = 0, .force_focus = 1, .prefer_new_tab = 1);
          }break;
          case RD_CmdKind_SwitchToPartnerFile:
          {
            String8 file_path      = rd_regs()->file_path;
            String8 file_folder    = str8_chop_last_slash(file_path);
            String8 file_name      = str8_skip_last_slash(str8_chop_last_dot(file_path));
            String8 file_ext       = str8_skip_last_dot(file_path);
            String8 partner_ext_candidates[] =
            {
              str8_lit_comp("h"),
              str8_lit_comp("hpp"),
              str8_lit_comp("hxx"),
              str8_lit_comp("c"),
              str8_lit_comp("cc"),
              str8_lit_comp("cxx"),
              str8_lit_comp("cpp"),
            };
            for(U64 idx = 0; idx < ArrayCount(partner_ext_candidates); idx += 1)
            {
              if(!str8_match(partner_ext_candidates[idx], file_ext, StringMatchFlag_CaseInsensitive))
              {
                String8 candidate = str8f(scratch.arena, "%S.%S", file_name, partner_ext_candidates[idx]);
                String8 candidate_path = str8f(scratch.arena, "%S/%S", file_folder, candidate);
                FileProperties candidate_props = properties_from_file_path(candidate_path);
                if(candidate_props.modified != 0)
                {
                  rd_cmd(RD_CmdKind_FindCodeLocation, .file_path = candidate_path, .line_num = 0, .vaddr = 0, .prefer_new_tab = 1);
                  break;
                }
              }
            }
          }break;
          case RD_CmdKind_ShowFileInExplorer:
          if(rd_regs()->file_path.size != 0)
          {
            String8 full_path = rd_regs()->file_path;
            sh_show_in_file_browser(full_path);
          }break;
          
          //- rjf: source <-> disasm
          case RD_CmdKind_GoToDisassembly:
          {
            D_Entity *thread = d_entity_from_handle(rd_regs()->thread);
            U64 vaddr = 0;
            for(D_LineNode *n = rd_regs()->lines.first; n != 0; n = n->next)
            {
              D_EntityList modules = d_modules_from_dbgi_key(scratch.arena, n->v.dbgi_key);
              D_Entity *module = d_module_from_thread_candidates(thread, &modules);
              if(module != &d_entity_nil)
              {
                vaddr = d_vaddr_from_voff(module, n->v.voff_range.min);
                break;
              }
            }
            if(vaddr == 0)
            {
              vaddr = d_cached_ip_from_thread_unwind(thread, rd_regs()->unwind_count);
            }
            rd_cmd(RD_CmdKind_FindCodeLocation, .process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process)->handle, .vaddr = vaddr, .prefer_disasm = 1);
          }break;
          case RD_CmdKind_GoToSource:
          {
            if(rd_regs()->lines.first != 0)
            {
              rd_cmd(RD_CmdKind_FindCodeLocation,
                     .file_path = rd_regs()->lines.first->v.file_path,
                     .line_num  = (U64)rd_regs()->lines.first->v.pt.line,
                     .column_num= (U64)rd_regs()->lines.first->v.pt.column,
                     .vaddr     = 0,
                     .process   = d_handle_zero(),
                     .prefer_disasm = 0);
            }
          }break;
          
          //- rjf: panel built-in layout builds
          case RD_CmdKind_ResetToDefaultPanels:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            CFG_Node *panels = cfg_node_child_from_string(window, str8_lit("panels"));
            CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
            
            //- rjf: define all of the "fixed" tabs we care about
#define X(name) CFG_Node *name = &cfg_nil_node;
#define Y(name, rule, expr) CFG_Node *name = &cfg_nil_node;
#define Z(name) CFG_Node *name = &cfg_nil_node;
            RD_FixedTabXList
#undef X
#undef Y
#undef Z
            
            //- rjf: find all the fixed tabs, and all text viewers
            B32 any_fixed_tabs_found = 0;
            CFG_NodePtrList texts = {0};
            for(CFG_PanelNode *panel = panel_tree.root;
                panel != &cfg_nil_panel_node;
                panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
            {
              for(CFG_NodePtrNode *n = panel->tabs.first; n != 0; n = n->next)
              {
                CFG_Node *tab = n->v;
                B32 need_unhook = 1;
                if(0){}
#define X(name) else if(str8_match(tab->string, str8_lit("watch"), 0) && str8_match(rd_expr_from_cfg(tab), str8_lit("query:" #name), 0)) {name = tab;}
#define Y(name, rule, expr) else if(str8_match(tab->string, str8_lit(#rule), 0) && str8_match(rd_expr_from_cfg(tab), str8_lit(expr), 0)) {name = tab;}
#define Z(name) else if(str8_match(tab->string, str8_lit(#name), 0)) {name = tab;}
                RD_FixedTabXList
#undef X
#undef Y
#undef Z
                else if(str8_match(tab->string, str8_lit("text"), 0)) {cfg_node_ptr_list_push(scratch.arena, &texts, tab);}
                else
                {
                  need_unhook = 0;
                }
                if(need_unhook)
                {
                  cfg_node_unhook(rd_state->cfg, panel->cfg, tab);
                  any_fixed_tabs_found = 1;
                }
              }
            }
            
            //- rjf: release the old panel tree
            cfg_node_release(rd_state->cfg, panels);
            
            //- rjf: allocate any missing tabs
#define X(name) if(name == &cfg_nil_node) {name = cfg_node_alloc(rd_state->cfg); cfg_node_equip_string(rd_state->cfg, name, str8_lit("watch")); CFG_Node *expr_cfg = cfg_node_new(rd_state->cfg, name, str8_lit("expression")); cfg_node_new(rd_state->cfg, expr_cfg, str8_lit("query:" #name));}
#define Y(name, rule, expr) if(name == &cfg_nil_node) {name = cfg_node_alloc(rd_state->cfg); cfg_node_equip_string(rd_state->cfg, name, str8_lit(#rule)); CFG_Node *expr_cfg = cfg_node_new(rd_state->cfg, name, str8_lit("expression")); cfg_node_new(rd_state->cfg, expr_cfg, str8_lit(expr));}
#define Z(name) if(name == &cfg_nil_node && !any_fixed_tabs_found) {name = cfg_node_alloc(rd_state->cfg); cfg_node_equip_string(rd_state->cfg, name, str8_lit(#name));}
            RD_FixedTabXList
#undef X
#undef Y
#undef Z
            
            //- rjf: eliminate all tab selections
#define X(name) if(name != &cfg_nil_node) {cfg_node_release(rd_state->cfg, cfg_node_child_from_string(name, str8_lit("selected")));}
#define Y(name, rule, expr) if(name != &cfg_nil_node) {cfg_node_release(rd_state->cfg, cfg_node_child_from_string(name, str8_lit("selected")));}
#define Z(name) if(name != &cfg_nil_node) {cfg_node_release(rd_state->cfg, cfg_node_child_from_string(name, str8_lit("selected")));}
            RD_FixedTabXList
#undef X
#undef Y
#undef Z
            for(CFG_NodePtrNode *n = texts.first; n != 0; n = n->next)
            {
              cfg_node_release(rd_state->cfg, cfg_node_child_from_string(n->v, str8_lit("selected")));
            }
            
            //- rjf: create the panel root
            panels = cfg_node_new(rd_state->cfg, window, str8_lit("panels"));
            
            //- rjf: rebuild the new panel tree
            switch(kind)
            {
              default:{}break;
              
              //- rjf: (default layout)
              case RD_CmdKind_ResetToDefaultPanels:
              {
                // rjf: root split
                cfg_node_child_from_string_or_alloc(rd_state->cfg, window, s("split_x"));
                CFG_Node *root_0 = cfg_node_new(rd_state->cfg, panels, s("0.70"));
                CFG_Node *root_1 = cfg_node_new(rd_state->cfg, panels, s("0.30"));
                
                // rjf: root 0 gets 'getting started' and source
                if(getting_started != &cfg_nil_node)
                {
                  cfg_node_insert_child(rd_state->cfg, root_0, root_0->last, getting_started);
                  cfg_node_new(rd_state->cfg, getting_started, s("selected"));
                }
                else if(texts.first)
                {
                  cfg_node_new(rd_state->cfg, texts.first->v, s("selected"));
                }
                for(CFG_NodePtrNode *n = texts.first; n != 0; n = n->next)
                {
                  cfg_node_insert_child(rd_state->cfg, root_0, root_0->last, n->v);
                }
                cfg_node_new(rd_state->cfg, root_0, s("selected"));
                
                // rjf: root 1 split
                CFG_Node *root_1_0 = cfg_node_new(rd_state->cfg, root_1, s("0.25"));
                CFG_Node *root_1_1 = cfg_node_new(rd_state->cfg, root_1, s("0.50"));
                CFG_Node *root_1_2 = cfg_node_new(rd_state->cfg, root_1, s("0.25"));
                cfg_node_insert_child(rd_state->cfg, root_1_0, root_1_0->last, targets);
                cfg_node_insert_child(rd_state->cfg, root_1_1, root_1_1->last, watches);
                cfg_node_insert_child(rd_state->cfg, root_1_1, root_1_1->last, output);
                cfg_node_insert_child(rd_state->cfg, root_1_1, root_1_1->last, breakpoints);
                cfg_node_insert_child(rd_state->cfg, root_1_2, root_1_2->last, call_stack);
                cfg_node_insert_child(rd_state->cfg, root_1_2, root_1_2->last, threads);
                cfg_node_new(rd_state->cfg, targets, s("selected"));
                cfg_node_new(rd_state->cfg, watches, s("selected"));
                cfg_node_new(rd_state->cfg, call_stack, s("selected"));
              }break;
            }
            
            //- rjf: release any unused views from the previous layout
#define X(name) if(name->parent == &cfg_nil_node) {cfg_node_release(rd_state->cfg, name);}
#define Y(name, rule, expr) if(name->parent == &cfg_nil_node) {cfg_node_release(rd_state->cfg, name);}
#define Z(name) if(name->parent == &cfg_nil_node) {cfg_node_release(rd_state->cfg, name);}
            RD_FixedTabXList
#undef X
#undef Y
#undef Z
            
            //- rjf: remember that we reset the panel layouts
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            if(ws != &rd_nil_window_state)
            {
              ws->window_layout_reset = 1;
            }
          }break;
          
          //- rjf: thread finding
          case RD_CmdKind_FindThread:
          {
            Access *access = access_open();
            
            //- rjf: unpack thread info
            D_Entity *thread = d_entity_from_handle(rd_regs()->thread);
            D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
            U64 unwind_index = rd_regs()->unwind_count;
            U64 inline_depth = rd_regs()->inline_depth;
            U64 rip_vaddr = d_cached_ip_from_thread_unwind(thread, unwind_index);
            
            //- rjf: determine if any disassembly is open
            B32 any_disasm_is_open = 0;
            if(rd_regs()->auto_unwind)
            {
              for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
              {
                Temp scratch = scratch_begin(0, 0);
                CFG_Node *window = cfg_node_from_id(ws->cfg_id);
                CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
                for(CFG_PanelNode *p = panel_tree.root; p != &cfg_nil_panel_node; p = cfg_panel_node_rec__depth_first_pre(panel_tree.root, p).next)
                {
                  for EachNode(n, CFG_NodePtrNode, p->tabs.first)
                  {
                    CFG_Node *tab = n->v;
                    if(str8_match(tab->string, s("disasm"), 0))
                    {
                      any_disasm_is_open = 1;
                      goto break_find_disasm;
                    }
                  }
                }
                break_find_disasm:;
                scratch_end(scratch);
              }
            }
            
            //- rjf: if we have no disassembly open -> try to unwind to the first point where we have source code.
            B32 waiting_on_unwind = 0;
            B32 need_unwind_selection = 0;
            if(!any_disasm_is_open && rd_regs()->auto_unwind)
            {
              D_Unwind unwind = d_unwind_from_thread(scratch.arena, thread->handle, rd_state->frame_eval_memread_endt_us);
              if(unwind.flags & D_UnwindFlag_Stale)
              {
                waiting_on_unwind = 1;
              }
              else
              {
                ARCH_Info *arch_info = arch_info_from_arch(thread->arch);
                for(U64 frame_idx = 0; frame_idx < unwind.frames.count; frame_idx += 1)
                {
                  void *regs = unwind.frames.v[frame_idx].regs;
                  U64 ip_vaddr = arch_ip_from_reg_block(arch_info, regs);
                  D_Entity *module = d_module_from_process_vaddr(process, ip_vaddr);
                  U64 ip_voff = d_voff_from_vaddr(module, ip_vaddr);
                  D_Entity *debug_info_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
                  DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(debug_info_path);
                  String8 dbgi_path = debug_info_path->string;
                  D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, ip_voff);
                  if(lines.count != 0)
                  {
                    rip_vaddr = ip_vaddr;
                    unwind_index = frame_idx;
                    inline_depth = 0;
                    need_unwind_selection = 1;
                    break;
                  }
                }
              }
            }
            
            //- rjf: unpack selected unwind address
            D_Entity *module = d_module_from_process_vaddr(process, rip_vaddr);
            D_Entity *dbg_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
            String8 dbgi_path = dbg_path->string;
            DI_Key dbgi_key = d_dbgi_key_from_debug_info_path(dbg_path);
            RDI_Parsed *rdi = di_rdi_from_key(access, dbgi_key, 0, 0);
            U64 rip_voff = d_voff_from_vaddr(module, rip_vaddr);
            D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, dbgi_key, dbgi_path, rip_voff);
            D_Line line = {0};
            {
              U64 idx = 0;
              for(D_LineNode *n = lines.first; n != 0; n = n->next, idx += 1)
              {
                line = n->v;
                if(idx == inline_depth)
                {
                  break;
                }
              }
            }
            B32 missing_rip   = (rip_vaddr == 0);
            B32 dbgi_missing  = (di_key_match(di_key_zero(), dbgi_key));
            B32 dbgi_pending  = !dbgi_missing && rdi == &rdi_parsed_nil;
            B32 has_line_info = (line.voff_range.max != 0);
            B32 has_module    = (module != &d_entity_nil);
            B32 has_dbg_info  = has_module && !dbgi_missing;
            
            //- rjf: auto unwind
            if(need_unwind_selection)
            {
              rd_state->base_regs.v.unwind_count = unwind_index;
              rd_state->base_regs.v.inline_depth = 0;
            }
            
            //- rjf: find-code-location on each affected window
            if(!waiting_on_unwind)
            {
              if(!dbgi_pending && (has_line_info || has_module))
              {
                rd_cmd(RD_CmdKind_FindCodeLocation,
                       .file_path    = line.file_path,
                       .line_num     = (U64)line.pt.line,
                       .column_num   = (U64)line.pt.column,
                       .process      = process->handle,
                       .voff         = rip_voff,
                       .vaddr        = rip_vaddr,
                       .unwind_count = unwind_index,
                       .inline_depth = inline_depth,
                       .all_windows  = 1);
              }
              if(!missing_rip && !dbgi_pending && !has_line_info && !has_module)
              {
                rd_cmd(RD_CmdKind_FindCodeLocation,
                       .file_path    = str8_zero(),
                       .process      = process->handle,
                       .module       = module->handle,
                       .voff         = rip_voff,
                       .vaddr        = rip_vaddr,
                       .unwind_count = unwind_index,
                       .inline_depth = inline_depth,
                       .all_windows  = 1);
              }
            }
            
            // rjf: retry on stopped, pending debug info
            if(!d_ctrl_targets_running() && (dbgi_pending || missing_rip || waiting_on_unwind))
            {
              find_thread_retry = thread->handle;
            }
            access_close(access);
          }break;
          case RD_CmdKind_FindSelectedThread:
          {
            D_Entity *selected_thread = d_entity_from_handle(rd_base_regs()->thread);
            rd_cmd(RD_CmdKind_FindThread,
                   .thread       = selected_thread->handle,
                   .unwind_count = rd_base_regs()->unwind_count,
                   .inline_depth = rd_base_regs()->inline_depth);
          }break;
          
          //- rjf: name finding
          case RD_CmdKind_GoToName:
          {
            String8 name = rd_regs()->string;
            if(name.size != 0)
            {
              B32 name_resolved = 0;
              
              // rjf: strip `s
              if(name.size >= 2 && name.str[0] == '`' && name.str[name.size-1] == '`')
              {
                name = str8_skip(str8_chop(name, 1), 1);
              }
              
              // rjf: try to resolve name as a symbol
              U64 voff = 0;
              DI_Key voff_dbgi_key = {0};
              String8 voff_dbgi_path = {0};
              if(!name_resolved)
              {
                DI_Match match = {0};
                if(match.idx == 0)
                {
                  match = di_match_from_string(name, 0, 0, DI_MatchFlag_AllowOtherDebugInfos|DI_MatchFlag_AllSymbols, e_base_ctx->primary_dbg_info->dbgi_key, rd_state->frame_eval_memread_endt_us);
                }
                if(match.idx == 0)
                {
                  match = di_match_from_string(name, 0, 0, DI_MatchFlag_AllowOtherDebugInfos|DI_MatchFlag_AllSymbols, di_key_zero(), rd_state->frame_eval_memread_endt_us);
                }
                if(match.section_kind == RDI_SectionKind_Procedures)
                {
                  Access *access = access_open();
                  {
                    name_resolved = 1;
                    RDI_Parsed *rdi = di_rdi_from_key(access, match.key, 0, 0);
                    RDI_Symbol *procedure = rdi_element_from_name_idx(rdi, Procedures, match.idx);
                    voff = rdi_first_voff_from_procedure(rdi, procedure);
                    voff_dbgi_key = match.key;
                    for EachIndex(idx, e_base_ctx->dbg_infos_count)
                    {
                      if(di_key_match(e_base_ctx->dbg_infos[idx].dbgi_key, voff_dbgi_key))
                      {
                        voff_dbgi_path = e_base_ctx->dbg_infos[idx].name;
                        break;
                      }
                    }
                  }
                  access_close(access);
                }
              }
              
              // rjf: try to resolve name as a file
              String8 file_path = {0};
              if(!name_resolved)
              {
                // rjf: unpack quoted portion of string
                String8 file_part_of_name = name;
                U64 quote_pos = str8_find_needle(name, 0, str8_lit("\""), 0);
                if(quote_pos < name.size)
                {
                  file_part_of_name = str8_skip(name, quote_pos+1);
                  U64 ender_quote_pos = str8_find_needle(file_part_of_name, 0, str8_lit("\""), 0);
                  file_part_of_name = str8_prefix(file_part_of_name, ender_quote_pos);
                }
                String8List search_parts = str8_split_path(scratch.arena, file_part_of_name);
                
                // rjf: get source path
                CFG_Node *src_view = cfg_node_from_id(rd_regs()->view);
                String8 src_view_expr = rd_expr_from_cfg(src_view);
                String8 src_file_path = rd_file_path_from_eval_string(scratch.arena, src_view_expr);
                String8List src_file_parts = str8_split_path(scratch.arena, src_file_path);
                
                // rjf: search for actual file
                Temp temp = temp_begin(scratch.arena);
                for(String8Node *n = src_file_parts.first; n != 0; n = n->next)
                {
                  temp_end(temp);
                  String8List try_path_parts = {0};
                  for(String8Node *src_n = src_file_parts.first; src_n != n && src_n != 0; src_n = src_n->next)
                  {
                    str8_list_push(temp.arena, &try_path_parts, src_n->string);
                  }
                  for(String8Node *try_n = search_parts.first; try_n != 0; try_n = try_n->next)
                  {
                    str8_list_push(temp.arena, &try_path_parts, try_n->string);
                  }
                  String8 try_path = str8_list_join(temp.arena, &try_path_parts, &(StringJoin){.sep = str8_lit("/")});
                  FileProperties try_props = properties_from_file_path(try_path);
                  if(try_props.modified != 0)
                  {
                    name_resolved = 1;
                    file_path = try_path;
                    break;
                  }
                }
              }
              
              // rjf: process resolved info
              if(!name_resolved)
              {
                log_user_errorf("`%S` could not be found.", name);
              }
              
              // rjf: name resolved to voff * dbg info
              if(name_resolved && voff != 0)
              {
                D_LineList lines = d_lines_from_dbgi_key_path_voff(scratch.arena, voff_dbgi_key, voff_dbgi_path, voff);
                if(lines.first != 0)
                {
                  D_Entity *process = &d_entity_nil;
                  U64 vaddr = 0;
                  D_EntityList modules = d_modules_from_dbgi_key(scratch.arena, voff_dbgi_key);
                  D_Entity *module = d_entity_list_first(&modules);
                  process = d_entity_ancestor_from_kind(module, D_EntityKind_Process);
                  if(process != &d_entity_nil)
                  {
                    vaddr = module->vaddr_range.min + lines.first->v.voff_range.min;
                  }
                  rd_cmd(RD_CmdKind_FindCodeLocation,
                         .file_path = lines.first->v.file_path,
                         .line_num  = (U64)lines.first->v.pt.line,
                         .column_num= (U64)lines.first->v.pt.column,
                         .process   = process->handle,
                         .module    = module->handle,
                         .vaddr     = module->vaddr_range.min + lines.first->v.voff_range.min);
                }
              }
              
              // rjf: name resolved to a file path
              if(name_resolved && file_path.size != 0)
              {
                rd_cmd(RD_CmdKind_FindCodeLocation, .file_path = file_path, .line_num = 0, .vaddr = 0);
              }
            }
          }break;
          
          //- rjf: snap-to-code-location
          case RD_CmdKind_FindCodeLocation:
          {
            // NOTE(rjf): This command is where a lot of high-level flow things
            // in the debugger come together. It's that codepath that runs any
            // time a source code location is clicked in the UI, when a thread
            // is selected, or when a thread causes a halt (hitting a breakpoint
            // or exception or something). This is the logic that manages the
            // flow of how views and panels are changed, opened, etc. when
            // something like that happens.
            //
            // The gist of the intended rule for textual source code locations
            // is the following:
            //
            // 1. Try to find a panel that's viewing the file (has it open in a
            //    tab, *and* that tab is selected).
            // 2. Try to find a panel that has the file open in a tab, but does not
            //    currently have that tab selected.
            // 3. Try to find a panel that has ANY source code open in any tab.
            // 4. If the above things fail, try to pick the biggest panel, which
            //    is generally a decent rule (because it matches the popular
            //    debugger usage UI paradigm).
            //
            // The reason why this is a little more complicated than you might
            // imagine is because this debugger frontend does not have any special
            // "code panels" or anything like that, unlike e.g. VS or Remedy. All
            // panels are identical in nature to allow for the user to organize
            // the interface how they want, but in cases like this, we have to
            // "fish out" the best option given the user's configuration. This
            // can't be what the user wants in 100% of cases (this program cannot
            // read anyone's mind), but it does provide expected behavior in
            // common cases.
            //
            // The gist of the intended rule for finding disassembly locations is
            // the following:
            //
            // 1. Try to find a panel that's viewing disassembly already - if so,
            //    snap it to the right address.
            // 2. If there is no disassembly tab open, then we need to open one
            //    ONLY if source code was not found.
            // 3. If we need to open a disassembly tab, we will first try to pick
            //    the biggest empty panel.
            // 4. If there is no empty panel, then we will pick the biggest
            //    panel.
            
            //- rjf: grab things to find. path * point, process * address, etc.
            String8 file_path = {0};
            U64 line_num = 0;
            U64 column_num = 0;
            D_Entity *thread = &d_entity_nil;
            D_Entity *process = &d_entity_nil;
            U64 vaddr = 0;
            B32 require_disasm_snap = 0;
            B32 prefer_new_tab = 0;
            {
              file_path      = rd_mapped_from_file_path(scratch.arena, rd_regs()->file_path);
              line_num       = rd_regs()->line_num;
              column_num     = rd_regs()->column_num;
              thread         = d_entity_from_handle(rd_regs()->thread);
              process        = d_entity_from_handle(rd_regs()->process);
              vaddr          = rd_regs()->vaddr;
              prefer_new_tab = rd_regs()->prefer_new_tab;
              if(file_path.size == 0)
              {
                require_disasm_snap = 1;
              }
            }
            
            //- rjf: if transient tabs are turned off, always prefer new tab
            if(!rd_setting_b32_from_name(str8_lit("transient_tabs")))
            {
              prefer_new_tab = 1;
            }
            
            //- rjf: given a src code location, if no vaddr is specified,
            // try to map the src coordinates to a vaddr via line info
            if(vaddr == 0 && file_path.size != 0)
            {
              D_LineList lines = d_lines_from_file_path_line_num(scratch.arena, file_path, (S64)line_num, max_U64);
              for(D_LineNode *n = lines.first; n != 0; n = n->next)
              {
                D_EntityList modules = d_modules_from_dbgi_key(scratch.arena, n->v.dbgi_key);
                D_Entity *module = d_module_from_thread_candidates(thread, &modules);
                vaddr = d_vaddr_from_voff(module, n->v.voff_range.min);
                break;
              }
            }
            
            //- rjf: build task list for all windows we want to apply to
            typedef struct WindowTask WindowTask;
            struct WindowTask
            {
              WindowTask *next;
              CFG_Node *window;
            };
            WindowTask start_window_task = {0, cfg_node_from_id(rd_regs()->window)};
            WindowTask *first_window_task = &start_window_task;
            WindowTask *last_window_task = first_window_task;
            if(rd_regs()->all_windows)
            {
              for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
              {
                if(ws->cfg_id == rd_regs()->window)
                {
                  continue;
                }
                WindowTask *t = push_array(scratch.arena, WindowTask, 1);
                SLLQueuePush(first_window_task, last_window_task, t);
                t->window = cfg_node_from_id(ws->cfg_id);
              }
            }
            
            //- rjf: for each window, determine how what it's viewing corresponds to the
            // location we need to be finding.
            typedef struct WindowInfo WindowInfo;
            struct WindowInfo
            {
              WindowInfo *next;
              CFG_Node *window;
              CFG_PanelTree panel_tree;
              CFG_PanelNode *panel_w_this_src_code;
              CFG_Node *view_w_this_src_code;
              CFG_PanelNode *panel_w_auto;
              CFG_Node *view_w_auto;
              CFG_PanelNode *panel_w_any_src_code;
              CFG_PanelNode *panel_w_disasm;
              CFG_Node *view_w_disasm;
              CFG_PanelNode *biggest_panel;
              CFG_PanelNode *biggest_empty_panel;
            };
            WindowInfo *first_window_info = 0;
            WindowInfo *last_window_info = 0;
            for(WindowTask *t = first_window_task; t != 0; t = t->next)
            {
              CFG_Node *window = t->window;
              CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
              WindowInfo *info = push_array(scratch.arena, WindowInfo, 1);
              SLLQueuePush(first_window_info, last_window_info, info);
              info->window = window;
              info->panel_tree = panel_tree;
              
              // rjf: first, try to find panel/view pair that already has the src file open
              info->panel_w_this_src_code = &cfg_nil_panel_node;
              info->view_w_this_src_code = &cfg_nil_node;
              for(CFG_PanelNode *panel = panel_tree.root;
                  panel != &cfg_nil_panel_node;
                  panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
              {
                if(panel->first != &cfg_nil_panel_node)
                {
                  continue;
                }
                for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                {
                  CFG_Node *tab = tab_n->v;
                  if(rd_cfg_is_project_filtered(tab)) { continue; }
                  String8 tab_expr = rd_expr_from_cfg(tab);
                  String8 tab_file_path = rd_file_path_from_eval_string(scratch.arena, tab_expr);
                  if((str8_match(tab->string, str8_lit("text"), 0) || str8_match(tab->string, str8_lit("pending"), 0)) && 
                     path_match_normalized(tab_file_path, file_path))
                  {
                    info->panel_w_this_src_code = panel;
                    info->view_w_this_src_code = tab;
                    if(tab == panel->selected_tab)
                    {
                      break;
                    }
                  }
                }
              }
              
              // rjf: try to find panel/view pair that has any *auto* source code tab open
              info->panel_w_auto = &cfg_nil_panel_node;
              info->view_w_auto = &cfg_nil_node;
              if(!prefer_new_tab)
              {
                for(CFG_PanelNode *panel = panel_tree.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
                {
                  if(panel->first != &cfg_nil_panel_node)
                  {
                    continue;
                  }
                  for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                  {
                    CFG_Node *tab = tab_n->v;
                    if(rd_cfg_is_project_filtered(tab)) { continue; }
                    RD_RegsScope(.tab = tab->id, .view = tab->id)
                    {
                      if(str8_match(tab->string, str8_lit("text"), 0) &&
                         rd_view_setting_b32_from_name(str8_lit("auto")))
                      {
                        info->panel_w_auto = panel;
                        info->view_w_auto = tab;
                      }
                    }
                  }
                }
              }
              
              // rjf: find a panel that already has *any* code open (prioritize largest)
              info->panel_w_any_src_code = &cfg_nil_panel_node;
              {
                Rng2F32 root_rect = r2f32(v2f32(0, 0), v2f32(1000, 1000));
                F32 best_panel_area = 0;
                for(CFG_PanelNode *panel = panel_tree.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
                {
                  if(panel->first != &cfg_nil_panel_node)
                  {
                    continue;
                  }
                  Rng2F32 panel_rect = cfg_target_rect_from_panel_node(root_rect, panel_tree.root, panel);
                  Vec2F32 panel_rect_dim = dim_2f32(panel_rect);
                  F32 panel_area = panel_rect_dim.x*panel_rect_dim.y;
                  for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                  {
                    CFG_Node *tab = tab_n->v;
                    if(rd_cfg_is_project_filtered(tab)) { continue; }
                    String8 view_expr = rd_expr_from_cfg(tab);
                    String8 file_path = rd_file_path_from_eval_string(scratch.arena, view_expr);
                    if(str8_match(tab->string, str8_lit("text"), 0) && file_path.size != 0 && panel_area > best_panel_area)
                    {
                      info->panel_w_any_src_code = panel;
                      best_panel_area = panel_area;
                      break;
                    }
                  }
                }
              }
              
              // rjf: try to find panel/view pair that has disassembly open (prioritize largest)
              info->panel_w_disasm = &cfg_nil_panel_node;
              info->view_w_disasm = &cfg_nil_node;
              {
                Rng2F32 root_rect = r2f32(v2f32(0, 0), v2f32(1000, 1000));
                F32 best_panel_area = 0;
                for(CFG_PanelNode *panel = panel_tree.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
                {
                  if(panel->first != &cfg_nil_panel_node)
                  {
                    continue;
                  }
                  Rng2F32 panel_rect = cfg_target_rect_from_panel_node(root_rect, panel_tree.root, panel);
                  Vec2F32 panel_rect_dim = dim_2f32(panel_rect);
                  F32 panel_area = panel_rect_dim.x*panel_rect_dim.y;
                  for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                  {
                    CFG_Node *tab = tab_n->v;
                    if(rd_cfg_is_project_filtered(tab)) { continue; }
                    RD_RegsScope(.view = tab->id, .tab = tab->id)
                    {
                      B32 tab_is_selected = (tab == panel->selected_tab);
                      String8 expr_string = rd_expr_from_cfg(tab);
                      if(str8_match(tab->string, str8_lit("disasm"), 0) && expr_string.size == 0 && panel_area > best_panel_area)
                      {
                        info->panel_w_disasm = panel;
                        info->view_w_disasm = tab;
                        best_panel_area = panel_area;
                        if(tab_is_selected)
                        {
                          break;
                        }
                      }
                    }
                  }
                }
              }
              
              // rjf: find the biggest panel
              info->biggest_panel = &cfg_nil_panel_node;
              {
                Rng2F32 root_rect = r2f32(v2f32(0, 0), v2f32(1000, 1000));
                F32 best_panel_area = 0;
                for(CFG_PanelNode *panel = panel_tree.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
                {
                  if(panel->first != &cfg_nil_panel_node)
                  {
                    continue;
                  }
                  Rng2F32 panel_rect = cfg_target_rect_from_panel_node(root_rect, panel_tree.root, panel);
                  Vec2F32 panel_rect_dim = dim_2f32(panel_rect);
                  F32 panel_area = panel_rect_dim.x*panel_rect_dim.y;
                  if((best_panel_area == 0 || panel_area > best_panel_area))
                  {
                    best_panel_area = panel_area;
                    info->biggest_panel = panel;
                  }
                }
              }
              
              // rjf: find the biggest empty panel
              info->biggest_empty_panel = &cfg_nil_panel_node;
              {
                Rng2F32 root_rect = r2f32(v2f32(0, 0), v2f32(1000, 1000));
                F32 best_panel_area = 0;
                for(CFG_PanelNode *panel = panel_tree.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
                {
                  if(panel->first != &cfg_nil_panel_node)
                  {
                    continue;
                  }
                  Rng2F32 panel_rect = cfg_target_rect_from_panel_node(root_rect, panel_tree.root, panel);
                  Vec2F32 panel_rect_dim = dim_2f32(panel_rect);
                  F32 panel_area = panel_rect_dim.x*panel_rect_dim.y;
                  B32 panel_is_empty = 1;
                  for(CFG_NodePtrNode *n = panel->tabs.first; n != 0; n = n->next)
                  {
                    CFG_Node *tab = n->v;
                    if(!rd_cfg_is_project_filtered(tab))
                    {
                      panel_is_empty = 0;
                      break;
                    }
                  }
                  if(panel_is_empty && (best_panel_area == 0 || panel_area > best_panel_area))
                  {
                    best_panel_area = panel_area;
                    info->biggest_empty_panel = panel;
                  }
                }
              }
            }
            
            //- rjf: build find-code-location tasks for windows which we *definitely* want
            // to snap - in other words, windows with the destination things focused.
            typedef struct FindCodeLocTask FindCodeLocTask;
            struct FindCodeLocTask
            {
              FindCodeLocTask *next;
              CFG_Node *window;
              CFG_PanelNode *src_code_dst_panel;
              CFG_PanelNode *disasm_dst_panel;
              CFG_PanelNode *panel_w_this_src_code;
              CFG_Node *view_w_this_src_code;
              CFG_PanelNode *panel_w_auto;
              CFG_Node *view_w_auto;
              CFG_PanelNode *panel_w_disasm;
              CFG_Node *view_w_disasm;
            };
            FindCodeLocTask *first_task = 0;
            FindCodeLocTask *last_task = 0;
            CFG_PanelNode *did_src_code_panel = &cfg_nil_panel_node;
            CFG_PanelNode *did_disasm_panel = &cfg_nil_panel_node;
            B32 did_src_code_snap = 0;
            B32 did_disasm_snap = 0;
            for(WindowInfo *info = first_window_info; info != 0; info = info->next)
            {
              // rjf: choose panel for source code
              CFG_PanelNode *src_code_dst_panel = &cfg_nil_panel_node;
              if(file_path.size != 0 && info->panel_w_this_src_code->selected_tab == info->view_w_this_src_code)
              {
                src_code_dst_panel = info->panel_w_this_src_code;
              }
              
              // rjf: choose panel for disassembly
              CFG_PanelNode *disasm_dst_panel = &cfg_nil_panel_node;
              if(vaddr != 0 && info->panel_w_disasm->selected_tab == info->view_w_disasm)
              {
                disasm_dst_panel = info->panel_w_disasm;
              }
              
              // rjf: push task
              if(src_code_dst_panel != &cfg_nil_panel_node || disasm_dst_panel != &cfg_nil_panel_node)
              {
                FindCodeLocTask *t = push_array(scratch.arena, FindCodeLocTask, 1);
                SLLQueuePush(first_task, last_task, t);
                t->window               = info->window;
                t->src_code_dst_panel   = src_code_dst_panel;
                t->disasm_dst_panel     = disasm_dst_panel;
                t->panel_w_this_src_code= info->panel_w_this_src_code;
                t->view_w_this_src_code = info->view_w_this_src_code;
                t->panel_w_auto         = info->panel_w_auto;
                t->view_w_auto          = info->view_w_auto;
                t->panel_w_disasm       = info->panel_w_disasm;
                t->view_w_disasm        = info->view_w_disasm;
                if(src_code_dst_panel != &cfg_nil_panel_node) { did_src_code_snap = 1; did_src_code_panel = src_code_dst_panel; }
                if(disasm_dst_panel != &cfg_nil_panel_node) { did_disasm_snap = 1; did_disasm_panel = disasm_dst_panel; }
              }
            }
            
            //- rjf: fallback: build find-code-location tasks for windows which have the
            // right things, but they're not focused.
            for(WindowInfo *info = first_window_info; info != 0; info = info->next)
            {
              // rjf: choose panel for source code
              CFG_PanelNode *src_code_dst_panel = &cfg_nil_panel_node;
              if(!did_src_code_snap && file_path.size != 0)
              {
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->panel_w_this_src_code; }
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->panel_w_auto; }
              }
              
              // rjf: choose panel for disassembly
              CFG_PanelNode *disasm_dst_panel = &cfg_nil_panel_node;
              if(!did_disasm_snap && vaddr != 0)
              {
                if(disasm_dst_panel == &cfg_nil_panel_node) { disasm_dst_panel = info->panel_w_disasm; }
              }
              
              // rjf: push task
              if(src_code_dst_panel != &cfg_nil_panel_node || disasm_dst_panel != &cfg_nil_panel_node)
              {
                FindCodeLocTask *t = push_array(scratch.arena, FindCodeLocTask, 1);
                SLLQueuePush(first_task, last_task, t);
                t->window               = info->window;
                t->src_code_dst_panel   = src_code_dst_panel;
                t->disasm_dst_panel     = disasm_dst_panel;
                t->panel_w_this_src_code= info->panel_w_this_src_code;
                t->view_w_this_src_code = info->view_w_this_src_code;
                t->panel_w_auto         = info->panel_w_auto;
                t->view_w_auto          = info->view_w_auto;
                t->panel_w_disasm       = info->panel_w_disasm;
                t->view_w_disasm        = info->view_w_disasm;
                if(src_code_dst_panel != &cfg_nil_panel_node) { did_src_code_snap = 1; did_src_code_panel = src_code_dst_panel; }
                if(disasm_dst_panel != &cfg_nil_panel_node) { did_disasm_snap = 1; did_disasm_panel = disasm_dst_panel; }
              }
            }
            
            //- rjf: fallback: build find-code-location tasks for windows w/ auto tabs
            for(WindowInfo *info = first_window_info; info != 0; info = info->next)
            {
              // rjf: choose panel for source code
              CFG_PanelNode *src_code_dst_panel = &cfg_nil_panel_node;
              if(!did_src_code_snap && file_path.size != 0)
              {
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->panel_w_auto; }
              }
              
              // rjf: push task
              if(src_code_dst_panel != &cfg_nil_panel_node)
              {
                FindCodeLocTask *t = push_array(scratch.arena, FindCodeLocTask, 1);
                SLLQueuePush(first_task, last_task, t);
                t->window               = info->window;
                t->src_code_dst_panel   = src_code_dst_panel;
                t->disasm_dst_panel     = &cfg_nil_panel_node;
                t->panel_w_this_src_code= info->panel_w_this_src_code;
                t->view_w_this_src_code = info->view_w_this_src_code;
                t->panel_w_auto         = info->panel_w_auto;
                t->view_w_auto          = info->view_w_auto;
                t->panel_w_disasm       = info->panel_w_disasm;
                t->view_w_disasm        = info->view_w_disasm;
                if(src_code_dst_panel != &cfg_nil_panel_node) { did_src_code_snap = 1; did_src_code_panel = src_code_dst_panel; }
              }
            }
            
            //- rjf: fallback: build find-code-location tasks for windows which did not
            // have the right things at all, but have reasonable candidate panels for
            // snapping.
            for(WindowInfo *info = first_window_info; info != 0; info = info->next)
            {
              // rjf: choose panel for source code
              CFG_PanelNode *src_code_dst_panel = &cfg_nil_panel_node;
              if(!did_src_code_snap && file_path.size != 0)
              {
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->panel_w_this_src_code; }
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->panel_w_auto; }
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->panel_w_any_src_code; }
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->biggest_empty_panel; }
                if(src_code_dst_panel == &cfg_nil_panel_node) { src_code_dst_panel = info->biggest_panel; }
              }
              
              // rjf: choose panel for disassembly
              CFG_PanelNode *disasm_dst_panel = &cfg_nil_panel_node;
              if(!did_disasm_snap && vaddr != 0)
              {
                if(disasm_dst_panel == &cfg_nil_panel_node) { disasm_dst_panel = info->panel_w_disasm; }
                if(disasm_dst_panel == &cfg_nil_panel_node) { disasm_dst_panel = info->biggest_empty_panel; }
                if(disasm_dst_panel == &cfg_nil_panel_node) { disasm_dst_panel = info->biggest_panel; }
              }
              
              // rjf: push task
              if(src_code_dst_panel != &cfg_nil_panel_node || disasm_dst_panel != &cfg_nil_panel_node)
              {
                FindCodeLocTask *t = push_array(scratch.arena, FindCodeLocTask, 1);
                SLLQueuePush(first_task, last_task, t);
                t->window               = info->window;
                t->src_code_dst_panel   = src_code_dst_panel;
                t->disasm_dst_panel     = disasm_dst_panel;
                t->panel_w_this_src_code= info->panel_w_this_src_code;
                t->view_w_this_src_code = info->view_w_this_src_code;
                t->panel_w_auto         = info->panel_w_auto;
                t->view_w_auto          = info->view_w_auto;
                t->panel_w_disasm       = info->panel_w_disasm;
                t->view_w_disasm        = info->view_w_disasm;
                if(src_code_dst_panel != &cfg_nil_panel_node) { did_src_code_snap = 1; did_src_code_panel = src_code_dst_panel; }
                if(disasm_dst_panel != &cfg_nil_panel_node) { did_disasm_snap = 1; did_disasm_panel = disasm_dst_panel; }
              }
            }
            
            //- rjf: perform the find-code-location for each task
            for(FindCodeLocTask *t = first_task; t != 0; t = t->next)
            {
              CFG_PanelNode *src_code_dst_panel = t->src_code_dst_panel;
              CFG_PanelNode *disasm_dst_panel = t->disasm_dst_panel;
              
              // rjf: if disasm and source code match:
              //        if disasm preferred, cancel source
              //        if source preferred, cancel disasm
              if(disasm_dst_panel == did_src_code_panel && !rd_regs()->prefer_disasm)
              {
                disasm_dst_panel = &cfg_nil_panel_node;
              }
              if(src_code_dst_panel == did_disasm_panel && rd_regs()->prefer_disasm)
              {
                src_code_dst_panel = &cfg_nil_panel_node;
              }
              
              // rjf: if disasm is not preferred, and we have no disassembly view
              // open at all, cancel disasm, so that it doesn't open if the user
              // doesn't want it.
              if(!rd_regs()->prefer_disasm && t->panel_w_disasm == &cfg_nil_panel_node && file_path.size != 0)
              {
                disasm_dst_panel = &cfg_nil_panel_node;
              }
              
              // rjf: if disasm is not preferred, and we have no disassembly view
              // *selected* at all, cancel disasm, so that it doesn't open if the user
              // doesn't want it.
              if(!rd_regs()->prefer_disasm && t->view_w_disasm != &cfg_nil_node && cfg_node_child_from_string(t->view_w_disasm, str8_lit("selected")) == &cfg_nil_node &&
                 file_path.size != 0)
              {
                disasm_dst_panel = &cfg_nil_panel_node;
              }
              
              // rjf: snap to source code
              if(file_path.size != 0 && src_code_dst_panel != &cfg_nil_panel_node)
              {
                CFG_PanelNode *dst_panel = src_code_dst_panel;
                
                // rjf: construct new view if needed
                CFG_Node *dst_tab = t->view_w_this_src_code;
                if(dst_tab == &cfg_nil_node && dst_panel == t->panel_w_auto && t->view_w_auto != &cfg_nil_node)
                {
                  dst_tab = t->view_w_auto;
                  RD_ViewState *vs = rd_view_state_from_cfg(dst_tab);
                  vs->last_frame_index_built = 0;
                  CFG_Node *expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("expression"));
                  cfg_node_new_replace(rd_state->cfg, expr, rd_eval_string_from_file_path(scratch.arena, file_path));
                  cfg_node_new_replace(rd_state->cfg, cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("cursor_line")), str8_lit("1"));
                  cfg_node_new_replace(rd_state->cfg, cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("cursor_column")), str8_lit("1"));
                  cfg_node_new_replace(rd_state->cfg, cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("mark_line")), str8_lit("1"));
                  cfg_node_new_replace(rd_state->cfg, cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("mark_column")), str8_lit("1"));
                  cfg_node_new_replace(rd_state->cfg, cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("project")), rd_state->project_path);
                }
                else if(dst_panel != &cfg_nil_panel_node && dst_tab == &cfg_nil_node)
                {
                  dst_tab = cfg_node_new(rd_state->cfg, dst_panel->cfg, str8_lit("text"));
                  CFG_Node *expr = cfg_node_new(rd_state->cfg, dst_tab, str8_lit("expression"));
                  cfg_node_new(rd_state->cfg, expr, rd_eval_string_from_file_path(scratch.arena, file_path));
                  if(!prefer_new_tab)
                  {
                    CFG_Node *auto_root = cfg_node_new(rd_state->cfg, dst_tab, str8_lit("auto"));
                    cfg_node_new(rd_state->cfg, auto_root, str8_lit("1"));
                  }
                  cfg_node_new_replace(rd_state->cfg, cfg_node_child_from_string_or_alloc(rd_state->cfg, dst_tab, str8_lit("project")), rd_state->project_path);
                }
                
                // rjf: determine if we need a contain or center
                RD_CmdKind cursor_snap_kind = RD_CmdKind_CenterCursor;
                if(dst_panel != &cfg_nil_panel_node && dst_tab == t->view_w_this_src_code && dst_panel->selected_tab == dst_tab)
                {
                  cursor_snap_kind = RD_CmdKind_ContainCursor;
                }
                
                // rjf: move cursor & snap-to-cursor
                if(dst_panel != &cfg_nil_panel_node) RD_RegsScope(.window = t->window->id,
                                                                  .panel = dst_panel->cfg->id,
                                                                  .view = dst_tab->id,
                                                                  .tab = dst_tab->id)
                {
                  if(rd_regs()->force_focus)
                  {
                    rd_cmd(RD_CmdKind_FocusPanel);
                  }
                  rd_cmd(RD_CmdKind_FocusTab);
                  if(line_num != 0)
                  {
                    rd_cmd(RD_CmdKind_GoToLine, .line_num = line_num);
                  }
                  rd_cmd(cursor_snap_kind);
                }
              }
              
              // rjf: snap to disasm
              if(process != &d_entity_nil && vaddr != 0 && disasm_dst_panel != &cfg_nil_panel_node)
              {
                CFG_PanelNode *dst_panel = disasm_dst_panel;
                
                // rjf: construct new tab if needed
                CFG_Node *dst_tab = t->view_w_disasm;
                if(dst_panel != &cfg_nil_panel_node && t->view_w_disasm == &cfg_nil_node)
                {
                  dst_tab = cfg_node_new(rd_state->cfg, dst_panel->cfg, str8_lit("disasm"));
                }
                
                // rjf: determine if we need a contain or center
                RD_CmdKind cursor_snap_kind = RD_CmdKind_CenterCursor;
                if(dst_tab == t->view_w_disasm && dst_panel->selected_tab == dst_tab)
                {
                  cursor_snap_kind = RD_CmdKind_ContainCursor;
                }
                
                // rjf: move cursor & snap-to-cursor
                if(dst_panel != &cfg_nil_panel_node) RD_RegsScope(.window = t->window->id,
                                                                  .panel = dst_panel->cfg->id,
                                                                  .tab = dst_tab->id,
                                                                  .view  = dst_tab->id)
                {
                  rd_cmd(RD_CmdKind_FocusTab);
                  rd_cmd(RD_CmdKind_GoToAddress, .process = process->handle, .vaddr = vaddr);
                  rd_cmd(cursor_snap_kind);
                }
              }
            }
          }break;
          
          //- rjf: snap-to-memory-location
          case RD_CmdKind_GoToMemory:
          {
            // rjf: unpack expr
            String8 expr = rd_regs()->expr;
            E_Eval eval = e_eval_from_string(expr);
            String8 memory_view_expr = {0}; // TODO(rjf): qualify by process when possible
            String8 memory_view_cursor_expr = expr;
            
            // rjf: find existing memory view
            CFG_Node *memory_view = &cfg_nil_node;
            for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
            {
              CFG_Node *window = cfg_node_from_id(ws->cfg_id);
              CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
              for(CFG_PanelNode *panel = panel_tree.root;
                  panel != &cfg_nil_panel_node;
                  panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
              {
                if(panel->first != &cfg_nil_panel_node) { continue; }
                for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                {
                  CFG_Node *tab = tab_n->v;
                  if(str8_match(tab->string, s("memory"), 0))
                  {
                    memory_view = tab;
                  }
                }
              }
              if(memory_view != &cfg_nil_node && window->id == rd_regs()->window)
              {
                break;
              }
            }
            
            // rjf: create memory view if it didn't exist
            if(memory_view == &cfg_nil_node)
            {
              // rjf: find biggest panel in active window
              CFG_Node *window = cfg_node_from_id(rd_regs()->window);
              CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
              CFG_PanelNode *biggest_panel = &cfg_nil_panel_node;
              {
                Rng2F32 root_rect = r2f32(v2f32(0, 0), v2f32(1000, 1000));
                F32 best_panel_area = 0;
                for(CFG_PanelNode *panel = panel_tree.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panel_tree.root, panel).next)
                {
                  if(panel->first != &cfg_nil_panel_node)
                  {
                    continue;
                  }
                  Rng2F32 panel_rect = cfg_target_rect_from_panel_node(root_rect, panel_tree.root, panel);
                  Vec2F32 panel_rect_dim = dim_2f32(panel_rect);
                  F32 panel_area = panel_rect_dim.x*panel_rect_dim.y;
                  if((best_panel_area == 0 || panel_area > best_panel_area))
                  {
                    best_panel_area = panel_area;
                    biggest_panel = panel;
                  }
                }
              }
              
              // rjf: open new tab on that panel
              if(biggest_panel != &cfg_nil_panel_node)
              {
                memory_view = cfg_node_new(rd_state->cfg, biggest_panel->cfg, s("memory"));
              }
            }
            
            // rjf: parameterize memory view, select memory view, snap to cursor
            if(memory_view != &cfg_nil_node)
            {
              CFG_Node *expr_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, memory_view, s("expression"));
              cfg_node_new_replace(rd_state->cfg, expr_root, memory_view_expr);
              CFG_Node *cursor_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, memory_view, s("cursor"));
              cfg_node_new_replace(rd_state->cfg, cursor_root, memory_view_cursor_expr);
              CFG_Node *mark_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, memory_view, s("mark"));
              cfg_node_new_replace(rd_state->cfg, mark_root, memory_view_cursor_expr);
              rd_cmd(RD_CmdKind_FocusPanel, .panel = memory_view->parent->id);
              rd_cmd(RD_CmdKind_FocusTab, .tab = memory_view->id);
              rd_cmd(RD_CmdKind_CenterCursor, .view = memory_view->id);
            }
          }break;
          
          //- rjf: break-when-value-changes
          case RD_CmdKind_BreakWhenValueChanges:
          {
            E_Eval eval = e_eval_from_string(rd_regs()->expr);
            U64 size = e_type_byte_size_from_key(eval.irtree.type_key);
            U64 bp_range_size = 1;
            if(size > bp_range_size) {bp_range_size = 2;}
            if(size > bp_range_size) {bp_range_size = 4;}
            if(size > bp_range_size) {bp_range_size = 8;}
            CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), s("user"));
            CFG_Node *bp = cfg_node_new(rd_state->cfg, user, s("breakpoint"));
            CFG_Node *project = cfg_node_new(rd_state->cfg, bp, s("project"));
            cfg_node_new(rd_state->cfg, project, rd_state->project_path);
            CFG_Node *addr_loc = cfg_node_new(rd_state->cfg, bp, s("address_location"));
            cfg_node_new(rd_state->cfg, addr_loc, rd_regs()->expr);
            CFG_Node *rng = cfg_node_new(rd_state->cfg, bp, s("address_range_size"));
            cfg_node_newf(rd_state->cfg, rng, "%I64u", bp_range_size);
            CFG_Node *brk = cfg_node_new(rd_state->cfg, bp, s("break_on_write"));
            cfg_node_new(rd_state->cfg, brk, s("1"));
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "$%I64x", bp->id);
          }break;
          
          //- rjf: pick file paths
          case RD_CmdKind_PickFilePath:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            {
              UI_Event evt = zero_struct;
              evt.kind   = UI_EventKind_Text;
              evt.string = rd_regs()->file_path;
              ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
            }
            {
              UI_Event evt = zero_struct;
              evt.kind       = UI_EventKind_Press;
              evt.slot       = UI_EventActionSlot_Accept;
              ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
            }
          }break;
          
          //- rjf: queries
          case RD_CmdKind_PushQuery:
          {
            String8 cmd_name = rd_regs()->cmd_name;
            RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
            
            // rjf: close existing context menus
            {
              CFG_Node *window = cfg_node_from_id(rd_regs()->window);
              RD_WindowState *ws = rd_window_state_from_cfg(window);
              ui_ctx_menu_close();
              ws->menu_bar_focused = 0;
            }
            
            // rjf: floating queries -> set up window to build immediate-mode top-level query
            CFG_Node *view = &cfg_nil_node;
            B32 is_floating = (cmd_name.size == 0 || cmd_kind_info->query.flags & RD_QueryFlag_Floating);
            if(is_floating)
            {
              CFG_Node *window = cfg_node_from_id(rd_regs()->window);
              RD_WindowState *ws = rd_window_state_from_cfg(window);
              if(ws != &rd_nil_window_state)
              {
                // rjf: push onto window's query stack
                U64 pre_query_arena_pos = arena_pos(ws->query_arena);
                RD_QueryView *query_view = push_array(ws->query_arena, RD_QueryView, 1);
                SLLStackPush(ws->query_top, query_view);
                query_view->q_arena_pos = pre_query_arena_pos;
                query_view->regs = rd_regs_copy(ws->query_arena, rd_regs());
                
                // rjf: initialize cfg tree for query view
                CFG_Node *window_query = rd_immediate_cfg_from_keyf("window_query_%p_%I64u", window, query_view->q_arena_pos);
                cfg_node_release_all_children(rd_state->cfg, window_query);
                view = cfg_node_child_from_string_or_alloc(rd_state->cfg, window_query, s("watch"));
                CFG_Node *expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, s("expression"));
                cfg_node_new_replace(rd_state->cfg, expr, rd_regs()->expr);
                CFG_Node *ctx_expr = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, s("context_expression"));
                cfg_node_new_replace(rd_state->cfg, ctx_expr, rd_regs()->ctx_expr);
              }
            }
            
            // rjf: non-floating -> embed in view
            else
            {
              view = cfg_node_from_id(rd_regs()->view);
            }
            
            // rjf: determine if the target view is a lister (and thus already has a command)
            B32 view_is_lister = (cfg_node_child_from_string(view, s("lister")) != &cfg_nil_node);
            
            // rjf: target view is a lister -> do not do anything - cannot replace the command
            if(!view_is_lister)
            {
              // rjf: unpack view's query info
              CFG_Node *query = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, s("query"));
              CFG_Node *cmd = cfg_node_child_from_string_or_alloc(rd_state->cfg, query, s("cmd"));
              CFG_Node *input = cfg_node_child_from_string_or_alloc(rd_state->cfg, query, s("input"));
              if(is_floating)
              {
#define Opt(cnd, key) if(!(cnd)) { cfg_node_release(rd_state->cfg, cfg_node_child_from_string(view, s(key))); } else { cfg_node_child_from_string_or_alloc(rd_state->cfg, view, s(key)); }
                Opt(!rd_regs()->do_implicit_root, "explicit_root");
                Opt(rd_regs()->do_lister, "lister");
                Opt(rd_regs()->small_size, "small");
                Opt(rd_regs()->activate_with_single_click, "activate_with_single_click");
                Opt(rd_regs()->prefer_new_tab, "prefer_new_tab");
                Opt(rd_regs()->create_new, "create_new");
#undef Opt
              }
              
              // rjf: choose initial input string
              String8 initial_input = {0};
              if(cmd_name.size != 0)
              {
                if(cmd_kind_info->query.slot == RD_RegSlot_FilePath)
                {
                  CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
                  CFG_Node *current_path = cfg_node_child_from_string(user, str8_lit("current_path"));
                  String8 current_path_string = current_path->first->string;
                  if(current_path_string.size == 0)
                  {
                    current_path_string = path_normalized_from_string(scratch.arena, get_current_path(scratch.arena));
                  }
                  initial_input = current_path_string;
                  initial_input = push_str8f(scratch.arena, "%S/", initial_input);
                }
                else if(cmd_kind_info->query.flags & RD_QueryFlag_KeepOldInput)
                {
                  initial_input = input->first->string;
                }
              }
              
              // rjf: build query state
              String8 current_query_cmd_name = cmd->first->string;
              cfg_node_new_replace(rd_state->cfg, input, initial_input);
              cfg_node_new_replace(rd_state->cfg, cmd, cmd_name);
              RD_ViewState *vs = rd_view_state_from_cfg(view);
              if(cmd_name.size != 0)
              {
                if(!vs->query_is_open && cmd_kind_info->query.flags & RD_QueryFlag_SelectOldInput)
                {
                  vs->query_cursor = input->first->string.size;
                  vs->query_mark = 0;
                }
                else
                {
                  vs->query_cursor = input->first->string.size;
                  vs->query_mark = vs->query_cursor;
                }
                if(!str8_match(current_query_cmd_name, cmd_name, 0))
                {
                  vs->query_is_open = 1;
                }
                else
                {
                  vs->query_is_open ^= 1;
                }
              }
              if(rd_regs()->do_lister)
              {
                vs->query_is_open = 1;
              }
              vs->contents_are_focused = 0;
            }
          }break;
          case RD_CmdKind_CompleteQuery:
          {
            // rjf: unpack params
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            CFG_Node *view = cfg_node_from_id(rd_regs()->view);
            String8 cmd_name = rd_view_query_cmd();
            RD_QueryView *qv = ws->query_top;
            
            // rjf: find out if this view is a lister
            B32 is_lister = (cfg_node_child_from_string(view, s("lister")) != &cfg_nil_node);
            
            // rjf: push command
            if(cmd_name.size != 0) RD_RegsScope()
            {
              if(is_lister && qv)
              {
                rd_regs()->view = qv->regs->view;
              }
              rd_push_cmd(cmd_name, rd_regs());
            }
            
            // rjf: complete query, either by closing the query popup, or closing the
            // tab-embedded query edit
            RD_CmdKindInfo *cmd_kind_info = rd_cmd_kind_info_from_string(cmd_name);
            if(is_lister && qv && ws != &rd_nil_window_state)
            {
              U64 pop_pos = ws->query_top->q_arena_pos;
              SLLStackPop(ws->query_top);
              arena_pop_to(ws->query_arena, pop_pos);
            }
            else if(!(cmd_kind_info->query.flags & RD_QueryFlag_KeepOldInput))
            {
              RD_ViewState *vs = rd_view_state_from_cfg(view);
              vs->query_is_open = 0;
              vs->query_string_size = 0;
            }
          }break;
          case RD_CmdKind_CancelQuery:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            if(ws != &rd_nil_window_state && ws->query_top != 0)
            {
              U64 pop_pos = ws->query_top->q_arena_pos;
              SLLStackPop(ws->query_top);
              arena_pop_to(ws->query_arena, pop_pos);
            }
          }break;
          case RD_CmdKind_CancelAllQueries:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            if(ws != &rd_nil_window_state)
            {
              arena_clear(ws->query_arena);
              ws->query_top = 0;
            }
          }break;
          case RD_CmdKind_UpdateQuery:
          {
            CFG_Node *view = cfg_node_from_id(rd_regs()->view);
            CFG_Node *query = cfg_node_child_from_string_or_alloc(rd_state->cfg, view, str8_lit("query"));
            CFG_Node *input = cfg_node_child_from_string_or_alloc(rd_state->cfg, query, str8_lit("input"));
            cfg_node_new_replace(rd_state->cfg, input, rd_regs()->string);
            RD_ViewState *vs = rd_view_state_from_cfg(view);
            vs->query_string_size = Min(sizeof(vs->query_buffer), rd_regs()->string.size);
            vs->query_cursor = vs->query_mark = vs->query_string_size;
            MemoryCopy(vs->query_buffer, rd_regs()->string.str, vs->query_string_size);
          }break;
          
          //- rjf: event buffers
          case RD_CmdKind_OpenEventBuffer:
          {
            CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), str8_lit("transient"));
            CFG_Node *buffer = cfg_node_new(rd_state->cfg, transient, str8_lit("event_buffer"));
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "$%I64x", buffer->id);
          }break;
          
          //- rjf: developer commands
          case RD_CmdKind_ToggleDevMenu:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            ws->dev_menu_is_open ^= 1;
          }break;
          
          //- rjf: general entity operations
          case RD_CmdKind_SelectCfg:
          case RD_CmdKind_SelectTarget:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            CFG_NodePtrList all_of_the_same_kind = cfg_node_top_level_list_from_string(scratch.arena, cfg->string);
            B32 is_selected = !rd_disabled_from_cfg(cfg);
            for(CFG_NodePtrNode *n = all_of_the_same_kind.first; n != 0; n = n->next)
            {
              CFG_Node *c = n->v;
              cfg_node_release(rd_state->cfg, cfg_node_child_from_string(c, str8_lit("enabled")));
            }
            CFG_Node *enabled_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("enabled"));
            cfg_node_new_replace(rd_state->cfg, enabled_root, str8_lit("1"));
          }break;
          case RD_CmdKind_EnableCfg:
          case RD_CmdKind_EnableBreakpoint:
          case RD_CmdKind_EnableTarget:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            CFG_Node *enabled_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("enabled"));
            cfg_node_new_replacef(rd_state->cfg, enabled_root, "1");
          }break;
          case RD_CmdKind_DisableCfg:
          case RD_CmdKind_DisableBreakpoint:
          case RD_CmdKind_DisableTarget:
          case RD_CmdKind_DeselectCfg:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            CFG_Node *enabled_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("enabled"));
            cfg_node_new_replacef(rd_state->cfg, enabled_root, "0");
          }break;
          case RD_CmdKind_RemoveCfg:
          case RD_CmdKind_RemoveBreakpoint:
          case RD_CmdKind_RemoveTarget:
          case RD_CmdKind_CloseEventBuffer:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            cfg_node_release(rd_state->cfg, cfg);
          }break;
          case RD_CmdKind_NameCfg:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            if(rd_regs()->string.size != 0)
            {
              CFG_Node *label = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("label"));
              cfg_node_new(rd_state->cfg, label, rd_regs()->string);
            }
            else
            {
              cfg_node_release(rd_state->cfg, cfg_node_child_from_string(cfg, str8_lit("label")));
            }
          }break;
          case RD_CmdKind_ConditionCfg:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            if(rd_regs()->string.size != 0)
            {
              CFG_Node *cnd = cfg_node_child_from_string_or_alloc(rd_state->cfg, cfg, str8_lit("condition"));
              cfg_node_new(rd_state->cfg, cnd, rd_regs()->string);
            }
            else
            {
              cfg_node_release(rd_state->cfg, cfg_node_child_from_string(cfg, str8_lit("condition")));
            }
          }break;
          case RD_CmdKind_DuplicateCfg:
          {
            CFG_Node *src = cfg_node_from_id(rd_regs()->cfg);
            CFG_Node *dst = cfg_node_deep_copy(rd_state->cfg, src);
            cfg_node_insert_child(rd_state->cfg, src->parent, src, dst);
          }break;
          case RD_CmdKind_RelocateCfg:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            
            // rjf: release old location info
            {
              CFG_Node *src_loc = cfg_node_child_from_string(cfg, str8_lit("source_location"));
              CFG_Node *addr_loc = cfg_node_child_from_string(cfg, str8_lit("address_location"));
              cfg_node_release(rd_state->cfg, src_loc);
              cfg_node_release(rd_state->cfg, addr_loc);
            }
            
            // rjf: attach new location info
            {
              String8 file_path = rd_regs()->file_path;
              U64 line_num = rd_regs()->line_num;
              U64 column_num = rd_regs()->column_num;
              String8 expr_string = rd_regs()->expr;
              U64 vaddr = rd_regs()->vaddr;
              if(expr_string.size == 0 && vaddr != 0)
              {
                expr_string = push_str8f(scratch.arena, "0x%I64x", vaddr);
              }
              if(file_path.size != 0 && line_num != 0)
              {
                CFG_Node *src_loc = cfg_node_new(rd_state->cfg, cfg, str8_lit("source_location"));
                cfg_node_newf(rd_state->cfg, src_loc, "%S:%I64u:%I64u", file_path, line_num, column_num);
              }
              else if(expr_string.size != 0)
              {
                CFG_Node *vaddr_loc = cfg_node_new(rd_state->cfg, cfg, str8_lit("address_location"));
                cfg_node_new(rd_state->cfg, vaddr_loc, expr_string);
              }
            }
          }break;
          case RD_CmdKind_SaveToProject:
          {
            CFG_Node *cfg = cfg_node_from_id(rd_regs()->cfg);
            cfg_node_unhook(rd_state->cfg, cfg->parent, cfg);
            CFG_Node *project = cfg_node_child_from_string(cfg_node_root(), str8_lit("project"));
            cfg_node_insert_child(rd_state->cfg, project, project->last, cfg);
          }break;
          
          //- rjf: breakpoints
          case RD_CmdKind_AddBreakpoint:
          case RD_CmdKind_ToggleBreakpoint:
          {
            String8 file_path = rd_regs()->file_path;
            U64 line_num = rd_regs()->line_num;
            U64 column_num = rd_regs()->column_num;
            U64 vaddr = rd_regs()->vaddr;
            String8 expr = rd_regs()->expr;
            if(expr.size == 0 && vaddr != 0)
            {
              expr = str8f(scratch.arena, "0x%I64x", vaddr);
            }
            if(file_path.size != 0 || expr.size != 0)
            {
              B32 already_exists = 0;
              CFG_NodePtrList bps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("breakpoint"));
              for(CFG_NodePtrNode *n = bps.first; n != 0; n = n->next)
              {
                if(rd_cfg_is_project_filtered(n->v)){ continue; }
                CFG_Node *bp = n->v;
                CFG_Node *cnd = cfg_node_child_from_string(bp, str8_lit("condition"));
                RD_Location loc = rd_location_from_cfg(bp);
                B32 loc_matches_file_pt = (file_path.size != 0 && path_match_normalized(loc.file_path, file_path) && loc.pt.line == line_num);
                B32 loc_matches_expr    = (expr.size != 0 && str8_match(expr, loc.expr, 0));
                if((loc_matches_file_pt || loc_matches_expr) && cnd->first->string.size == 0)
                {
                  if(kind == RD_CmdKind_ToggleBreakpoint)
                  {
                    cfg_node_release(rd_state->cfg, bp);
                  }
                  already_exists = 1;
                  break;
                }
              }
              if(!already_exists)
              {
                CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
                CFG_Node *bp = cfg_node_new(rd_state->cfg, user, str8_lit("breakpoint"));
                CFG_Node *project = cfg_node_new(rd_state->cfg, bp, str8_lit("project"));
                cfg_node_new(rd_state->cfg, project, rd_state->project_path);
                rd_cmd(RD_CmdKind_RelocateCfg, .cfg = bp->id);
                if(rd_regs()->do_lister && !rd_regs()->non_graphical)
                {
                  rd_cmd(RD_CmdKind_PushQuery, .expr = push_str8f(scratch.arena, "query:config.$%I64x", bp->id), .do_lister = 0);
                }
                str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "$%I64x", bp->id);
                if(rd_setting_b32_from_name(s("lock_new_breakpoints_to_selected_thread")))
                {
                  CFG_Node *filter = cfg_node_new(rd_state->cfg, bp, s("break_selected_thread_only"));
                  cfg_node_new(rd_state->cfg, filter, s("1"));
                }
              }
            }
          }break;
          case RD_CmdKind_AddAddressBreakpoint:
          {
            rd_cmd(RD_CmdKind_AddBreakpoint, .file_path = str8_zero(), .do_lister = 1);
          }break;
          case RD_CmdKind_AddFunctionBreakpoint:
          {
            rd_cmd(RD_CmdKind_AddBreakpoint, .file_path = str8_zero(), .expr = rd_regs()->string);
          }break;
          case RD_CmdKind_ClearBreakpoints:
          {
            CFG_NodePtrList bps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("breakpoint"));
            for(CFG_NodePtrNode *n = bps.first; n != 0; n = n->next)
            {
              if(rd_cfg_is_project_filtered(n->v)){ continue; }
              cfg_node_release(rd_state->cfg, n->v);
            }
          }break;
          
          //- rjf: output
          case RD_CmdKind_ClearOutput:
          {
            // rjf: get output label
            String8 output_label = rd_regs()->string;
            
            // rjf: output label -> key
            C_ID id = {u128_hash_from_str8(output_label)};
            C_Key key = c_key_make(d_user_state->output_log_root, id);
            
            // rjf: clear
            MTX_Op op = {r1u64(0, 0xffffffffffffffffull), str8_lit("")};
            mtx_push_op(key, op);
          }break;
          
          //- rjf: watch pins
          case RD_CmdKind_AddWatchPin:
          case RD_CmdKind_ToggleWatchPin:
          {
            String8 file_path = rd_regs()->file_path;
            U64 line_num = rd_regs()->line_num;
            U64 column_num = rd_regs()->column_num;
            String8 expr_string = rd_regs()->expr;
            U64 vaddr = rd_regs()->vaddr;
            B32 removed_already_existing = 0;
            if(kind == RD_CmdKind_ToggleWatchPin)
            {
              CFG_NodePtrList wps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("watch_pin"));
              for(CFG_NodePtrNode *n = wps.first; n != 0; n = n->next)
              {
                CFG_Node *wp = n->v;
                CFG_Node *expr = cfg_node_child_from_string(wp, str8_lit("expression"));
                RD_Location loc = rd_location_from_cfg(wp);
                B32 loc_matches_file_pt = (file_path.size != 0 && path_match_normalized(loc.file_path, file_path) && loc.pt.line == (S64)line_num);
                B32 loc_matches_expr    = (expr_string.size != 0 && str8_match(expr_string, loc.expr, 0));
                if((loc_matches_file_pt || loc_matches_expr) && str8_match(expr->first->string, expr_string, 0))
                {
                  cfg_node_release(rd_state->cfg, wp);
                  removed_already_existing = 1;
                }
              }
            }
            if(!removed_already_existing)
            {
              CFG_Node *project = cfg_node_child_from_string(cfg_node_root(), str8_lit("project"));
              CFG_Node *wp = cfg_node_new(rd_state->cfg, project, str8_lit("watch_pin"));
              CFG_Node *expr = cfg_node_new(rd_state->cfg, wp, str8_lit("expression"));
              cfg_node_new(rd_state->cfg, expr, expr_string);
              rd_cmd(RD_CmdKind_RelocateCfg, .cfg = wp->id, .expr = str8_zero());
            }
          }break;
          
          //- rjf: debug infos
          case RD_CmdKind_LoadDebugInfo:
          {
            CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            CFG_Node *di = cfg_node_new(rd_state->cfg, user, str8_lit("debug_info"));
            CFG_Node *path = cfg_node_new(rd_state->cfg, di, str8_lit("path"));
            cfg_node_new(rd_state->cfg, path, rd_regs()->file_path);
            CFG_Node *project = cfg_node_new(rd_state->cfg, di, str8_lit("project"));
            cfg_node_new(rd_state->cfg, project, rd_state->project_path);
          }break;
          case RD_CmdKind_UnloadDebugInfo:
          {
            CFG_Node *di = cfg_node_from_id(rd_regs()->cfg);
            CFG_Node *path = cfg_node_child_from_string(di, str8_lit("path"));
            cfg_node_release(rd_state->cfg, di);
          }break;
          
          //- rjf: type views
          case RD_CmdKind_AddTypeView:
          {
            CFG_Node *project = cfg_node_child_from_string(cfg_node_root(), str8_lit("project"));
            cfg_node_new(rd_state->cfg, project, str8_lit("type_view"));
          }break;
          
          //- rjf: file path maps
          case RD_CmdKind_AddFilePathMap:
          {
            CFG_Node *project = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            cfg_node_new(rd_state->cfg, project, str8_lit("file_path_map"));
          }break;
          
          //- rjf: themes
          case RD_CmdKind_EditUserTheme:
          {
            CFG_Node *parent = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = push_str8f(scratch.arena, "query:config.$%I64x.theme_colors", parent->id));
          }break;
          case RD_CmdKind_EditProjectTheme:
          {
            CFG_Node *parent = cfg_node_child_from_string(cfg_node_root(), str8_lit("project"));
            rd_cmd(RD_CmdKind_CancelAllQueries);
            rd_cmd(RD_CmdKind_PushQuery, .expr = push_str8f(scratch.arena, "query:config.$%I64x.theme_colors", parent->id));
          }break;
          case RD_CmdKind_AddThemeColor:
          {
            Access *access = access_open();
            CFG_Node *parent = cfg_node_from_id(rd_regs()->cfg);
            CFG_Node *theme = cfg_node_child_from_string_or_alloc(rd_state->cfg, parent, str8_lit("theme"));
            MD_Node *theme_tree = rd_theme_tree_from_name(scratch.arena, access, theme->first->string);
            if(theme_tree == &md_nil_node)
            {
              cfg_node_new_replace(rd_state->cfg, theme, rd_theme_preset_display_string_table[RD_ThemePreset_DefaultDark]);
            }
            CFG_Node *color = cfg_node_new(rd_state->cfg, parent, str8_lit("theme_color"));
            cfg_node_new(rd_state->cfg, color, str8_lit("tags"));
            CFG_Node *value = cfg_node_new(rd_state->cfg, color, str8_lit("value"));
            cfg_node_new(rd_state->cfg, value, str8_lit("0xffffffff"));
            access_close(access);
          }break;
          case RD_CmdKind_ForkTheme:
          {
            Access *access = access_open();
            CFG_Node *parent = cfg_node_from_id(rd_regs()->cfg);
            CFG_NodePtrList colors = cfg_node_child_list_from_string(scratch.arena, parent, str8_lit("theme_color"));
            for(CFG_NodePtrNode *n = colors.first; n != 0; n = n->next)
            {
              cfg_node_release(rd_state->cfg, n->v);
            }
            CFG_Node *theme_cfg = cfg_node_child_from_string(parent, str8_lit("theme"));
            String8 theme_name = theme_cfg->first->string;
            MD_Node *theme_tree = rd_theme_tree_from_name(scratch.arena, access, theme_name);
            if(theme_tree == &md_nil_node)
            {
              theme_tree = rd_state->theme_preset_trees[RD_ThemePreset_DefaultDark];
            }
            for(MD_Node *n = theme_tree; !md_node_is_nil(n); n = md_node_rec_depth_first_pre(n, theme_tree).next)
            {
              if(str8_match(n->string, str8_lit("theme_color"), 0))
              {
                CFG_Node *color = cfg_node_new(rd_state->cfg, parent, str8_lit("theme_color"));
                CFG_Node *tags = cfg_node_new(rd_state->cfg, color, str8_lit("tags"));
                CFG_Node *value = cfg_node_new(rd_state->cfg, color, str8_lit("value"));
                cfg_node_new(rd_state->cfg, tags, md_child_from_string(n, str8_lit("tags"), 0)->first->string);
                cfg_node_new(rd_state->cfg, value, md_child_from_string(n, str8_lit("value"), 0)->first->string);
              }
            }
            cfg_node_release(rd_state->cfg, theme_cfg);
            access_close(access);
          }break;
          case RD_CmdKind_SaveTheme:
          case RD_CmdKind_SaveAndSetTheme:
          {
            String8 name = rd_regs()->string;
            if(name.size != 0)
            {
              String8 themes_folder = str8f(scratch.arena, "%S/raddbg/themes", get_process_info()->user_program_config_data_path);
              if(make_directory(themes_folder))
              {
                String8 dst_path = push_str8f(scratch.arena, "%S/%S", themes_folder, name);
                CFG_Node *parent = cfg_node_from_id(rd_regs()->cfg);
                CFG_NodePtrList colors = cfg_node_child_list_from_string(scratch.arena, parent, str8_lit("theme_color"));
                String8List strings = {0};
                for(CFG_NodePtrNode *n = colors.first; n != 0; n = n->next)
                {
                  str8_list_push(scratch.arena, &strings, cfg_string_from_tree(scratch.arena, rd_state->cfg_schema_table, str8_chop_last_slash(dst_path), n->v));
                }
                String8 data = str8_list_join(scratch.arena, &strings, 0);
                if(write_data_to_file_path(dst_path, data))
                {
                  if(kind == RD_CmdKind_SaveAndSetTheme)
                  {
                    for(CFG_NodePtrNode *n = colors.first; n != 0; n = n->next)
                    {
                      cfg_node_release(rd_state->cfg, n->v);
                    }
                    CFG_Node *theme = cfg_node_child_from_string_or_alloc(rd_state->cfg, parent, str8_lit("theme"));
                    cfg_node_new_replace(rd_state->cfg, theme, name);
                  }
                }
                else
                {
                  log_user_errorf("Could not successfully write to '%S'.", dst_path);
                }
              }
            }
          }break;
          
          //- rjf: watches
          case RD_CmdKind_ToggleWatchExpression:
          if(rd_regs()->string.size != 0)
          {
            // rjf: pick a watch tab from all the windows to toggle this expression within
            CFG_Node *watch_tab = &cfg_nil_node;
            {
              B32 watch_tab_has_no_label = 0;
              B32 watch_tab_matches_src_window = 0;
              CFG_NodePtrList windows = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("window"));
              for(CFG_NodePtrNode *n = windows.first; n != 0; n = n->next)
              {
                CFG_Node *window = n->v;
                CFG_PanelTree panels = cfg_panel_tree_from_cfg(scratch.arena, window);
                for(CFG_PanelNode *panel = panels.root;
                    panel != &cfg_nil_panel_node;
                    panel = cfg_panel_node_rec__depth_first_pre(panels.root, panel).next)
                {
                  for(CFG_NodePtrNode *tab_n = panel->tabs.first; tab_n != 0; tab_n = tab_n->next)
                  {
                    CFG_Node *tab = tab_n->v;
                    CFG_Node *label = cfg_node_child_from_string(tab, str8_lit("label"));
                    if(str8_match(tab->string, str8_lit("watch"), 0) &&
                       rd_expr_from_cfg(tab).size == 0)
                    {
                      B32 tab_has_no_label = (label->first->string.size == 0);
                      B32 tab_matches_src_window = (window->id == rd_regs()->window);
                      if(tab_has_no_label > watch_tab_has_no_label ||
                         tab_matches_src_window > watch_tab_matches_src_window ||
                         watch_tab == &cfg_nil_node)
                      {
                        watch_tab = tab;
                        if(tab_has_no_label && tab_matches_src_window)
                        {
                          goto end_watch_tab_search;
                        }
                      }
                    }
                  }
                }
              }
              end_watch_tab_search:;
            }
            
            // rjf: find the existing watch in the selected tab, if it exists
            CFG_Node *existing_watch = &cfg_nil_node;
            for(CFG_Node *child = watch_tab->first; child != &cfg_nil_node; child = child->next)
            {
              if(rd_cfg_is_project_filtered(child))
              {
                continue;
              }
              if(str8_match(child->string, str8_lit("watch_expression"), 0) && str8_match(child->first->string, rd_regs()->string, 0))
              {
                existing_watch = child;
                break;
              }
            }
            
            // rjf: if this watch exists -> delete it
            if(existing_watch != &cfg_nil_node)
            {
              cfg_node_release(rd_state->cfg, existing_watch);
            }
            
            // rjf: otherwise, create it
            else if(watch_tab != &cfg_nil_node)
            {
              CFG_Node *watch = cfg_node_new(rd_state->cfg, watch_tab, s("watch_expression"));
              CFG_Node *expr = cfg_node_new(rd_state->cfg, watch, s("expression"));
              cfg_node_new(rd_state->cfg, expr, rd_regs()->string);
              CFG_Node *project = cfg_node_new(rd_state->cfg, watch, s("project"));
              cfg_node_new(rd_state->cfg, project, rd_state->project_path);
            }
          }break;
          
          //- rjf: cursor operations
          case RD_CmdKind_GoToNameAtCursor:
          case RD_CmdKind_ToggleWatchExpressionAtCursor:
          {
            Access *access = access_open();
            RD_Regs *regs = rd_regs();
            C_Key text_key = regs->text_key;
            TXT_LangKind lang_kind = regs->lang_kind;
            Rng1U64 range = r1u64(regs->cursor, regs->mark);
            U128 hash = {0};
            TXT_TextInfo info = txt_text_info_from_key_lang(access, text_key, lang_kind, &hash);
            String8 data = c_data_from_hash(access, hash);
            String8 expr = str8_substr(data, range);
            rd_cmd((kind == RD_CmdKind_GoToNameAtCursor ? RD_CmdKind_GoToName :
                    kind == RD_CmdKind_ToggleWatchExpressionAtCursor ? RD_CmdKind_ToggleWatchExpression :
                    RD_CmdKind_GoToName),
                   .string = expr);
            access_close(access);
          }break;
          case RD_CmdKind_SetNextStatement:
          {
            D_Entity *thread = d_entity_from_handle(rd_regs()->thread);
            String8 file_path = rd_regs()->file_path;
            U64 new_rip_vaddr = rd_regs()->vaddr_range.min;
            if(file_path.size != 0)
            {
              D_LineList *lines = &rd_regs()->lines;
              for(D_LineNode *n = lines->first; n != 0; n = n->next)
              {
                D_EntityList modules = d_modules_from_dbgi_key(scratch.arena, n->v.dbgi_key);
                D_Entity *module = d_module_from_thread_candidates(thread, &modules);
                if(module != &d_entity_nil)
                {
                  new_rip_vaddr = d_vaddr_from_voff(module, n->v.voff_range.min);
                  break;
                }
              }
            }
            rd_cmd(RD_CmdKind_SetThreadIP, .vaddr = new_rip_vaddr);
          }break;
          
          //- rjf: targets
          case RD_CmdKind_AddTarget:
          {
            String8 file_path = rd_regs()->file_path;
            CFG_Node *project = cfg_node_child_from_string(cfg_node_root(), str8_lit("project"));
            CFG_Node *target = cfg_node_new(rd_state->cfg, project, str8_lit("target"));
            CFG_Node *exe = cfg_node_new(rd_state->cfg, target, str8_lit("executable"));
            cfg_node_new(rd_state->cfg, exe, file_path);
            String8 working_directory = str8_chop_last_slash(file_path);
            if(working_directory.size != 0)
            {
              CFG_Node *wdir = cfg_node_new(rd_state->cfg, target, str8_lit("working_directory"));
              cfg_node_newf(rd_state->cfg, wdir, "%S/", working_directory);
            }
            rd_cmd(RD_CmdKind_SelectTarget, .cfg = target->id);
            if(!rd_regs()->non_graphical)
            {
              rd_cmd(RD_CmdKind_CancelAllQueries);
              rd_cmd(RD_CmdKind_PushQuery, .expr = push_str8f(scratch.arena, "query:config.$%I64x", target->id));
            }
            str8_list_pushf(rd_state->cmd_output_arena, &rd_state->cmd_outputs, "$%I64x", target->id);
          }break;
          
          //- rjf: jit-debugger registration
          case RD_CmdKind_RegisterAsJITDebugger:
          {
#if OS_WINDOWS
            char filename_cstr[MAX_PATH] = {0};
            GetModuleFileName(0, filename_cstr, sizeof(filename_cstr));
            String8 debugger_binary_path = str8_cstring(filename_cstr);
            String8 name8 = str8_lit("Debugger");
            String8 data8 = push_str8f(scratch.arena, "%S --jit_pid:%%ld --jit_code:%%ld --jit_addr:0x%%p", debugger_binary_path);
            String16 name16 = str16_from_8(scratch.arena, name8);
            String16 data16 = str16_from_8(scratch.arena, data8);
            B32 likely_not_in_admin_mode = 0;
            {
              HKEY reg_key = 0;
              LSTATUS status = 0;
              status = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug\\", 0, KEY_SET_VALUE, &reg_key);
              likely_not_in_admin_mode = (status == ERROR_ACCESS_DENIED);
              status = RegSetValueExW(reg_key, (LPCWSTR)name16.str, 0, REG_SZ, (BYTE *)data16.str, data16.size*sizeof(U16)+2);
              RegCloseKey(reg_key);
            }
            {
              HKEY reg_key = 0;
              LSTATUS status = 0;
              status = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug\\", 0, KEY_SET_VALUE, &reg_key);
              likely_not_in_admin_mode = (status == ERROR_ACCESS_DENIED);
              status = RegSetValueExW(reg_key, (LPCWSTR)name16.str, 0, REG_SZ, (BYTE *)data16.str, data16.size*sizeof(U16)+2);
              RegCloseKey(reg_key);
            }
            if(likely_not_in_admin_mode)
            {
              log_user_error(str8_lit("Could not register as the just-in-time debugger, access was denied; try running the debugger as administrator."));
            }
#else
            log_user_error(str8_lit("Registering as the just-in-time debugger is currently not supported on this system."));
#endif
          }break;
          
          //- rjf: developer commands
          case RD_CmdKind_LogMarker:
          {
            log_infof("\"#MARKER\"");
          }break;
          
          //- rjf: os event passthrough
          case RD_CmdKind_WMEvent:
          {
            WM_Event *wm_event = rd_regs()->wm_event;
            RD_WindowState *ws = rd_window_state_from_os_handle(wm_event->window);
            if(wm_event != 0 && ws != &rd_nil_window_state)
            {
              UI_Event ui_event = zero_struct;
              UI_EventKind kind = UI_EventKind_Null;
              {
                switch(wm_event->kind)
                {
                  default:{}break;
                  case WM_EventKind_Press:     {kind = UI_EventKind_Press;}break;
                  case WM_EventKind_Release:   {kind = UI_EventKind_Release;}break;
                  case WM_EventKind_MouseMove: {kind = UI_EventKind_MouseMove;}break;
                  case WM_EventKind_Text:      {kind = UI_EventKind_Text;}break;
                  case WM_EventKind_Scroll:    {kind = UI_EventKind_Scroll;}break;
                  case WM_EventKind_FileDrop:  {kind = UI_EventKind_FileDrop;}break;
                }
              }
              ui_event.kind         = kind;
              ui_event.key          = wm_event->key;
              ui_event.modifiers    = wm_event->modifiers;
              ui_event.string       = wm_event->character ? str8_from_32(ui_build_arena(), str32(&wm_event->character, 1)) : str8_zero();
              ui_event.paths        = str8_list_copy(ui_build_arena(), &wm_event->strings);
              ui_event.pos          = wm_event->pos;
              ui_event.delta_2f32   = wm_event->delta;
              ui_event.timestamp_us = wm_event->timestamp_us;
              ui_event_list_push(scratch.arena, &ws->ui_events, &ui_event);
            }
          }break;
          
          //- rjf: debug control context management operations
          case RD_CmdKind_SelectEntity:
          {
            rd_cmd(RD_CmdKind_SelectThread, .thread = rd_regs()->ctrl_entity);
          }break;
          case RD_CmdKind_SelectThread:
          {
            D_Entity *thread = d_entity_from_handle(rd_regs()->thread);
            D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
            D_Entity *module = d_module_from_process_vaddr(process, d_cached_ip_from_thread(thread->handle));
            D_Entity *server = d_entity_ancestor_from_kind(process, D_EntityKind_Server);
            rd_state->base_regs.v.unwind_count = 0;
            rd_state->base_regs.v.inline_depth = 0;
            rd_state->base_regs.v.thread  = thread->handle;
            rd_state->base_regs.v.module  = module->handle;
            rd_state->base_regs.v.process = process->handle;
            rd_state->base_regs.v.server  = server->handle;
            rd_cmd(RD_CmdKind_FindThread, .thread = thread->handle, .unwind_count = 0, .inline_depth = 0);
          }break;
          case RD_CmdKind_SelectUnwind:
          {
            Access *access = access_open();
            D_Entity *thread = d_entity_from_handle(rd_base_regs()->thread);
            D_CallStack call_stack = d_call_stack_from_thread(access, thread->handle, 1, now_time_us()+10000);
            D_CallStackFrame *frame = d_call_stack_frame_from_unwind_and_inline_depth(&call_stack, rd_regs()->unwind_count, rd_regs()->inline_depth);
            if(frame == 0)
            {
              frame = d_call_stack_frame_from_unwind_and_inline_depth(&call_stack, rd_regs()->unwind_count, 0);
            }
            if(frame)
            {
              rd_state->base_regs.v.unwind_count = rd_regs()->unwind_count;
              rd_state->base_regs.v.inline_depth = rd_regs()->inline_depth;
            }
            rd_cmd(RD_CmdKind_FindThread, .thread = thread->handle, .unwind_count = rd_state->base_regs.v.unwind_count, .inline_depth = rd_state->base_regs.v.inline_depth);
            access_close(access);
          }break;
          case RD_CmdKind_UpOneFrame:
          case RD_CmdKind_DownOneFrame:
          {
            Access *access = access_open();
            D_Entity *thread = d_entity_from_handle(rd_base_regs()->thread);
            D_CallStack call_stack = d_call_stack_from_thread(access, thread->handle, 1, now_time_us()+10000);
            D_CallStackFrame *current_frame = d_call_stack_frame_from_unwind_and_inline_depth(&call_stack, rd_regs()->unwind_count, rd_regs()->inline_depth);
            D_CallStackFrame *next_frame = current_frame;
            if(current_frame != 0) switch(kind)
            {
              default:{}break;
              case RD_CmdKind_UpOneFrame:
              if(current_frame > call_stack.frames)
              {
                next_frame = current_frame-1;
              }break;
              case RD_CmdKind_DownOneFrame:
              if(current_frame+1 < call_stack.frames + call_stack.frames_count)
              {
                next_frame = current_frame+1;
              }break;
            }
            if(next_frame != 0)
            {
              D_CallStackFrame *next_base_frame = next_frame + next_frame->inline_depth;
              rd_cmd(RD_CmdKind_SelectUnwind,
                     .unwind_count = next_frame->unwind_count,
                     .inline_depth = next_frame->inline_depth);
            }
            access_close(access);
          }break;
          
          //- rjf: meta controls
          case RD_CmdKind_Edit:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_Edit;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Accept:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_Accept;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Cancel:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_Cancel;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_FocusMenu:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_FocusMenu;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Lock:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_Lock;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Unlock:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_Unlock;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_ToggleLock:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Press;
            evt.slot       = UI_EventActionSlot_ToggleLock;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          
          //- rjf: directional movement & text controls
          //
          // NOTE(rjf): These all get funneled into a separate intermediate that
          // can be used by the UI build phase for navigation and stuff, as well
          // as builder codepaths that want to use these controls to modify text.
          //
          case RD_CmdKind_MoveLeft:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_PickSelectSide|UI_EventFlag_ZeroDeltaOnSelect|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveRight:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_PickSelectSide|UI_EventFlag_ZeroDeltaOnSelect|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUp:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_ExplicitDirectional|UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDown:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_ExplicitDirectional|UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveLeftSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveRightSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional|UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional|UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveLeftChunk:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveRightChunk:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpChunk:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_ExplicitDirectional|UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownChunk:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_ExplicitDirectional|UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpPage:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Page;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownPage:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Page;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpWhole:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Whole;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownWhole:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Whole;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveLeftChunkSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveRightChunkSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpChunkSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownChunkSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark|UI_EventFlag_ExplicitDirectional;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpPageSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark;
            evt.delta_unit = UI_EventDeltaUnit_Page;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownPageSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark;
            evt.delta_unit = UI_EventDeltaUnit_Page;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpWholeSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark;
            evt.delta_unit = UI_EventDeltaUnit_Whole;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownWholeSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark;
            evt.delta_unit = UI_EventDeltaUnit_Whole;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveUpReorder:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Reorder;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveDownReorder:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Reorder;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveHome:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.delta_unit = UI_EventDeltaUnit_Line;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveEnd:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.delta_unit = UI_EventDeltaUnit_Line;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveHomeSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark;
            evt.delta_unit = UI_EventDeltaUnit_Line;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MoveEndSelect:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_KeepMark;
            evt.delta_unit = UI_EventDeltaUnit_Line;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_SelectAll:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt1 = zero_struct;
            evt1.kind       = UI_EventKind_Navigate;
            evt1.delta_unit = UI_EventDeltaUnit_Whole;
            evt1.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt1);
            UI_Event evt2 = zero_struct;
            evt2.kind       = UI_EventKind_Navigate;
            evt2.flags      = UI_EventFlag_KeepMark;
            evt2.delta_unit = UI_EventDeltaUnit_Whole;
            evt2.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt2);
          }break;
          case RD_CmdKind_DeleteSingle:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Edit;
            evt.flags      = UI_EventFlag_Delete|UI_EventFlag_ZeroDeltaOnSelect;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_DeleteChunk:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Edit;
            evt.flags      = UI_EventFlag_Delete|UI_EventFlag_ZeroDeltaOnSelect;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(+1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_BackspaceSingle:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Edit;
            evt.flags      = UI_EventFlag_Delete|UI_EventFlag_ZeroDeltaOnSelect;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_BackspaceChunk:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Edit;
            evt.flags      = UI_EventFlag_Delete|UI_EventFlag_ZeroDeltaOnSelect;
            evt.delta_unit = UI_EventDeltaUnit_Word;
            evt.delta_2s32 = v2s32(-1, +0);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Copy:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind  = UI_EventKind_Edit;
            evt.flags = UI_EventFlag_Copy|UI_EventFlag_KeepMark;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Cut:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind  = UI_EventKind_Edit;
            evt.flags = UI_EventFlag_Copy|UI_EventFlag_Delete;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_Paste:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind   = UI_EventKind_Text;
            evt.flags  = UI_EventFlag_Paste;
            evt.string = wm_get_clipboard_text(scratch.arena);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_InsertText:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind   = UI_EventKind_Text;
            evt.string = rd_regs()->string;
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          
          //- rjf: directionless navigation
          case RD_CmdKind_MoveNext:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, +1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
          case RD_CmdKind_MovePrev:
          {
            CFG_Node *window = cfg_node_from_id(rd_regs()->window);
            RD_WindowState *ws = rd_window_state_from_cfg(window);
            UI_Event evt = zero_struct;
            evt.kind       = UI_EventKind_Navigate;
            evt.flags      = UI_EventFlag_Secondary;
            evt.delta_unit = UI_EventDeltaUnit_Char;
            evt.delta_2s32 = v2s32(+0, -1);
            ui_event_list_push(scratch.arena, &ws->ui_events, &evt);
          }break;
        }
      }
    }
    
    ////////////////////////////
    //- rjf: gather targets
    //
    D_TargetArray targets = {0};
    ProfScope("gather targets")
    {
      CFG_NodePtrList target_cfgs = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("target"));
      targets.count = target_cfgs.count;
      targets.v = push_array(scratch.arena, D_Target, targets.count);
      U64 idx = 0;
      for(CFG_NodePtrNode *n = target_cfgs.first; n != 0; n = n->next)
      {
        CFG_Node *src = n->v;
        B32 src_is_disabled = rd_disabled_from_cfg(src);
        if(src_is_disabled)
        {
          targets.count -= 1;
          continue;
        }
        targets.v[idx] = rd_target_from_cfg(scratch.arena, src);
        idx += 1;
      }
    }
    
    ////////////////////////////
    //- rjf: gather breakpoints & meta-evals (for the engine, meta-evals can only be referenced by breakpoints)
    //
    D_BreakpointArray breakpoints = {0};
    ProfScope("gather breakpoints & meta-evals")
    {
      CFG_NodePtrList bp_cfgs = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("breakpoint"));
      breakpoints.count = bp_cfgs.count;
      breakpoints.v = push_array(scratch.arena, D_Breakpoint, breakpoints.count);
      U64 idx = 0;
      for(CFG_NodePtrNode *n = bp_cfgs.first; n != 0; n = n->next)
      {
        if(rd_cfg_is_project_filtered(n->v)){ continue; }
        CFG_Node *src_bp = n->v;
        B32 src_bp_is_disabled = rd_disabled_from_cfg(src_bp);
        if(src_bp_is_disabled)
        {
          breakpoints.count -= 1;
          continue;
        }
        RD_Location src_bp_loc = rd_location_from_cfg(src_bp);
        String8 src_bp_cnd = cfg_node_child_from_string(src_bp, str8_lit("condition"))->first->string;
        
        //- rjf: walk conditional breakpoint expression tree - for each leaf identifier,
        // determine if it resolves to a meta-evaluation. if it does, compute the meta
        // evaluation data & store.
        //
        // for many conditions, we can statically-disqualify the breakpoint, if it only
        // references frontend-controlled meta-evaluation state. in such cases, we just
        // want to never send the user breakpoint to the control thread, since it cannot
        // be hit anyways. so in this pass, we can also gather information about whether
        // or not it is 'static', w.r.t. the control thread.
        //
        B32 is_static_for_ctrl_thread = 0;
        if(src_bp_cnd.size != 0)
        {
          typedef struct ExprWalkTask ExprWalkTask;
          struct ExprWalkTask
          {
            ExprWalkTask *next;
            E_Expr *expr;
          };
          E_Expr *expr = e_parse_from_string(src_bp_cnd).expr;
          ExprWalkTask start_task = {0, expr};
          ExprWalkTask *first_task = &start_task;
          for(ExprWalkTask *t = first_task; t != 0; t = t->next)
          {
            if(t->expr->kind == E_ExprKind_LeafIdentifier)
            {
              E_Expr *macro_expr = e_string2expr_map_lookup(e_ir_ctx->macro_map, t->expr->string);
              E_Eval eval = e_eval_from_string(t->expr->string);
              if(eval.msgs.max_kind == E_MsgKind_Null)
              {
                switch(eval.space.kind)
                {
                  default:{is_static_for_ctrl_thread = 0;}break;
                  case E_SpaceKind_Null:
                  case RD_EvalSpaceKind_MetaCfg:
                  {
                    is_static_for_ctrl_thread = 1;
                  }break;
                }
              }
            }
            for(E_Expr *child = t->expr->first; child != &e_expr_nil; child = child->next)
            {
              ExprWalkTask *task = push_array(scratch.arena, ExprWalkTask, 1);
              task->expr = child;
              task->next = t->next;
              t->next = task;
            }
          }
        }
        
        //- rjf: if this breakpoint is conditioned & static for the control thread, then
        // we can evaluate this condition early, and decide whether or not to send this
        // breakpoint.
        B32 is_statically_disqualified = 0;
        String8 non_ctrl_thread_static_condition = src_bp_cnd;
        if(is_static_for_ctrl_thread)
        {
          E_Eval eval = e_eval_from_string(src_bp_cnd);
          E_Eval value_eval = e_value_eval_from_eval(eval);
          if(value_eval.value.u64 == 0)
          {
            is_statically_disqualified = 1;
          }
          MemoryZeroStruct(&non_ctrl_thread_static_condition);
        }
        
        //- rjf: statically disqualified? -> skip
        if(is_statically_disqualified)
        {
          breakpoints.count -= 1;
          continue;
        }
        
        //- rjf: compute breakpoint flags
        D_BreakpointFlags flags = 0;
        if(str8_match(cfg_node_child_from_string(src_bp, s("break_on_write"))->first->string, s("1"), 0))
        {
          flags |= D_BreakpointFlag_BreakOnWrite;
        }
        if(str8_match(cfg_node_child_from_string(src_bp, s("break_on_read"))->first->string, s("1"), 0))
        {
          flags |= D_BreakpointFlag_BreakOnRead;
        }
        if(str8_match(cfg_node_child_from_string(src_bp, s("break_on_execute"))->first->string, s("1"), 0))
        {
          flags |= D_BreakpointFlag_BreakOnExecute;
        }
        if(str8_match(cfg_node_child_from_string(src_bp, s("break_selected_thread_only"))->first->string, s("1"), 0))
        {
          flags |= D_BreakpointFlag_BreakSelectedThreadOnly;
        }
        
        //- rjf: compute address range size
        U64 addr_range_size = 0;
        {
          CFG_Node *address_range_size_cfg = cfg_node_child_from_string(src_bp, str8_lit("address_range_size"));
          try_u64_from_str8_c_rules(address_range_size_cfg->first->string, &addr_range_size);
        }
        
        //- rjf: fill breakpoint
        D_Breakpoint *dst_bp = &breakpoints.v[idx];
        dst_bp->flags       = flags;
        dst_bp->id          = src_bp->id;
        dst_bp->file_path   = src_bp_loc.file_path;
        dst_bp->pt          = src_bp_loc.pt;
        dst_bp->vaddr_expr  = src_bp_loc.expr;
        dst_bp->condition   = non_ctrl_thread_static_condition;
        dst_bp->size        = addr_range_size;
        idx += 1;
      }
    }
    
    ////////////////////////////
    //- rjf: gather path maps
    //
    D_PathMapArray path_maps = {0};
    {
      CFG_NodePtrList maps = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("file_path_map"));
      path_maps.count = maps.count;
      path_maps.v = push_array(scratch.arena, D_PathMap, path_maps.count);
      U64 idx = 0;
      for(CFG_NodePtrNode *n = maps.first; n != 0; n = n->next, idx += 1)
      {
        CFG_Node *map = n->v;
        path_maps.v[idx].src = cfg_node_child_from_string(map, str8_lit("source"))->first->string;
        path_maps.v[idx].dst = cfg_node_child_from_string(map, str8_lit("dest"))->first->string;
      }
    }
    
    ////////////////////////////
    //- rjf: gather debug engine settings
    //
    U64 exception_code_filters[(D_ExceptionCodeKind_COUNT+63)/64] = {0};
    {
      for EachNonZeroEnumVal(D_ExceptionCodeKind, k)
      {
        String8 name = d_exception_code_kind_lowercase_code_string_table[k];
        B32 setting = rd_setting_b32_from_name(name);
        if(setting)
        {
          exception_code_filters[k/64] |= 1ull<<(k%64);
        }
      }
    }
    
    ////////////////////////////
    //- rjf: tick debug engine
    //
    U64 process_count_pre_tick = 0;
    {
      D_EntityArray all_processes = d_entity_array_from_kind(D_EntityKind_Process);
      process_count_pre_tick = all_processes.count;
    }
    U64 cmd_count_pre_tick = rd_state->cmds[0].count;
    B32 soft_halt_issued = d_user_state->ctrl_soft_halt_issued;
    D_EventList engine_events = d_tick(scratch.arena, &targets, &breakpoints, &path_maps, rd_base_regs()->thread, exception_code_filters, rd_state->auto_download_debug_info);
    
    ////////////////////////////
    //- rjf: process debug engine events
    //
    B32 did_session_start = 0;
    for(D_EventNode *n = engine_events.first; n != 0; n = n->next)
    {
      D_Event *evt = &n->v;
      switch(evt->kind)
      {
        default:{}break;
        case D_EventKind_NewProc:
        {
          D_EntityArray all_processes = d_entity_array_from_kind(D_EntityKind_Process);
          
          // rjf: no processes before this one -> new session
          if(process_count_pre_tick == 0 && all_processes.count != 0 && !did_session_start)
          {
            did_session_start = 1;
            D_Entity *process = all_processes.v[0];
            CFG_Node *target = cfg_node_from_id(process->src_msg_id);
            
            // rjf: target -> output label
            String8 output_label = cfg_node_child_from_string(target, s("output_label"))->first->string;
            if(output_label.size == 0)
            {
              output_label = rd_default_setting_from_names(s("target"), s("output_label"));
            }
            
            // rjf: output label -> key
            C_ID id = {u128_hash_from_str8(output_label)};
            C_Key key = c_key_make(d_user_state->output_log_root, id);
            
            // rjf: reset output log for associated target
            {
              MTX_Op op = {r1u64(0, 0xffffffffffffffffull), str8_lit("[new session]\n")};
              mtx_push_op(key, op);
            }
            
            // rjf: reset external window
            MemoryZeroStruct(&rd_state->prestop_focused_window);
            
            // rjf: eliminate all previously loaded debug infos
            CFG_NodePtrList dbg_infos = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("debug_info"));
            for EachNode(n, CFG_NodePtrNode, dbg_infos.first)
            {
              if(rd_cfg_is_project_filtered(n->v))
              {
                continue;
              }
              cfg_node_release(rd_state->cfg, n->v);
            }
          }
        }break;
        case D_EventKind_ModuleDebugInfoPathChange:
        {
          D_Entity *module = d_entity_from_handle(evt->entity);
          D_Entity *debug_info_path = d_entity_child_from_kind(module, D_EntityKind_DebugInfoPath);
          String8 new_path = debug_info_path->string;
          B32 file_exists = 1; // file_path_exists(new_path);
          if(new_path.size != 0 && file_exists)
          {
            CFG_NodePtrList dbg_infos = cfg_node_top_level_list_from_string(scratch.arena, str8_lit("debug_info"));
            B32 path_found = 0;
            CFG_Node *found_di = &cfg_nil_node;
            for EachNode(n, CFG_NodePtrNode, dbg_infos.first)
            {
              CFG_Node *di = n->v;
              if(rd_cfg_is_project_filtered(di))
              {
                continue;
              }
              String8 path = rd_path_from_cfg(di);
              if(str8_match(path, new_path, 0))
              {
                path_found = 1;
                found_di = di;
                break;
              }
            }
            if(!path_found)
            {
              CFG_Node *user = cfg_node_child_from_string(cfg_node_root(), str8_lit("user"));
              CFG_Node *di = cfg_node_new(rd_state->cfg, user, str8_lit("debug_info"));
              CFG_Node *path_root = cfg_node_new(rd_state->cfg, di, str8_lit("path"));
              CFG_Node *timestamp_root = cfg_node_new(rd_state->cfg, di, str8_lit("timestamp"));
              CFG_Node *project_root = cfg_node_new(rd_state->cfg, di, str8_lit("project"));
              cfg_node_new(rd_state->cfg, path_root, new_path);
              cfg_node_newf(rd_state->cfg, timestamp_root, "%I64u", debug_info_path->timestamp);
              cfg_node_new(rd_state->cfg, project_root, rd_state->project_path);
            }
            else
            {
              CFG_Node *timestamp_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, found_di, str8_lit("timestamp"));
              cfg_node_new_replacef(rd_state->cfg, timestamp_root, "%I64u", debug_info_path->timestamp);
            }
          }
        }break;
        case D_EventKind_EndProc:
        if(rd_state->quit_after_success)
        {
          D_EntityArray processes = d_entity_array_from_kind(D_EntityKind_Process);
          if(evt->u64_code == 0 && processes.count == 0)
          {
            rd_cmd(RD_CmdKind_Exit);
          }
          else if(evt->u64_code != 0)
          {
            rd_state->quit_after_success = 0;
          }
        }break;
        case D_EventKind_Stopped:
        {
          B32 need_refocus = (evt->cause != D_EventCause_InterruptedByHalt || !soft_halt_issued);
          D_Entity *thread = d_entity_from_handle(evt->entity);
          U64 vaddr = evt->rip_vaddr;
          D_Entity *process = d_entity_ancestor_from_kind(thread, D_EntityKind_Process);
          D_Entity *module = d_module_from_process_vaddr(process, vaddr);
          U64 voff = d_voff_from_vaddr(module, vaddr);
          U64 test_cached_vaddr = d_cached_ip_from_thread(thread->handle);
          B32 auto_unwind = (d_ctrl_last_run_kind() == D_RunKind_Run);
          
          // rjf: valid stop thread? -> select & snap
          if(need_refocus && thread->kind == D_EntityKind_Thread && evt->cause != D_EventCause_InterruptedByHalt)
          {
            rd_cmd(RD_CmdKind_SelectThread, .thread = thread->handle, .auto_unwind = auto_unwind);
          }
          
          // rjf: no stop-causing thread, but have selected thread? -> snap to selected
          D_Entity *selected_thread = d_entity_from_handle(rd_base_regs()->thread);
          if(need_refocus && (evt->cause == D_EventCause_InterruptedByHalt || thread->kind != D_EntityKind_Thread) && selected_thread != &d_entity_nil)
          {
            rd_cmd(RD_CmdKind_SelectThread, .thread = selected_thread->handle, .auto_unwind = auto_unwind);
          }
          
          // rjf: no stop-causing thread, but don't have selected thread? -> snap to first available thread
          if(need_refocus && thread->kind != D_EntityKind_Thread && selected_thread == &d_entity_nil)
          {
            D_EntityArray threads = d_entity_array_from_kind(D_EntityKind_Thread);
            D_Entity *first_available_thread = d_entity_array_first(&threads);
            rd_cmd(RD_CmdKind_SelectThread, .thread = first_available_thread->handle, .auto_unwind = auto_unwind);
          }
          
          // rjf: increment breakpoint hit counts
          if(evt->cause == D_EventCause_UserBreakpoint)
          {
            CFG_Node *bp = cfg_node_from_id(evt->u64_code);
            if(bp != &cfg_nil_node)
            {
              CFG_Node *hit_count_root = cfg_node_child_from_string_or_alloc(rd_state->cfg, bp, str8_lit("hit_count"));
              U64 hit_count = 0;
              try_u64_from_str8_c_rules(hit_count_root->first->string, &hit_count);
              hit_count += 1;
              cfg_node_new_replacef(rd_state->cfg, hit_count_root, "%I64u", hit_count);
            }
          }
          
          // rjf: focus window if none focused, and if we have a thread to snap to
          if(!rd_state->override_focus_on_stop && need_refocus && (selected_thread != &d_entity_nil || thread != &d_entity_nil))
          {
            B32 any_window_is_focused = 0;
            for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
            {
              if(wm_window_is_focused(ws->os))
              {
                any_window_is_focused = 1;
                break;
              }
            }
            if(!any_window_is_focused)
            {
              CFG_Node *last_focused_window = cfg_node_from_id(rd_state->last_focused_window);
              RD_WindowState *ws = rd_window_state_from_cfg(last_focused_window);
              if(ws == &rd_nil_window_state)
              {
                ws = rd_state->first_window_state;
              }
              if(ws != &rd_nil_window_state)
              {
                rd_state->prestop_focused_window = wm_focused_external_window();
                wm_window_set_minimized(ws->os, 0);
                wm_window_bring_to_front(ws->os);
                wm_window_focus(ws->os);
              }
            }
          }
          
          // rjf: update the autos-determining code range
          {
            D_Handle new_thread_handle = thread->handle;
            U64 new_sp = d_cached_sp_from_thread(new_thread_handle);
            if(thread == &d_entity_nil)
            {
              new_thread_handle = selected_thread->handle;
            }
            if(d_handle_match(new_thread_handle, rd_state->last_stop_selected_thread) &&
               new_sp == rd_state->last_stop_selected_thread_sp)
            {
              rd_state->autos_determining_vaddr_range = r1u64(rd_state->last_stop_selected_thread_ip, vaddr);
            }
            else
            {
              MemoryZeroStruct(&rd_state->autos_determining_vaddr_range);
            }
            rd_state->last_stop_selected_thread = new_thread_handle;
            rd_state->last_stop_selected_thread_ip = vaddr;
            rd_state->last_stop_selected_thread_sp = new_sp;
          }
        }break;
        case D_EventKind_DebugString:
        {
          // rjf: process -> src target's output label
          D_Entity *process = d_entity_from_handle(evt->parent);
          D_MsgID src_msg_id = process->src_msg_id;
          CFG_Node *target = cfg_node_from_id(src_msg_id);
          String8 output_label = cfg_node_child_from_string(target, s("output_label"))->first->string;
          if(output_label.size == 0)
          {
            output_label = rd_default_setting_from_names(s("target"), s("output_label"));
          }
          
          // rjf: output label -> key
          C_ID id = {u128_hash_from_str8(output_label)};
          C_Key key = c_key_make(d_user_state->output_log_root, id);
          
          // rjf: push to keyed output
          MTX_Op op = {r1u64(max_U64, max_U64), evt->string};
          mtx_push_op(key, op);
        }break;
        case D_EventKind_RemoteControllerConnect:
        {
          CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), s("transient"));
          CFG_Node *ctrlr = cfg_node_new(rd_state->cfg, transient, s("remote_controller"));
          cfg_node_new(rd_state->cfg, ctrlr, sock_string_from_endpoint(scratch.arena, rd_state->ipc_sock_endpoint));
        }break;
        case D_EventKind_RemoteControllerDisconnect:
        {
          CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), s("transient"));
          for(CFG_Node *child = transient; child != &cfg_nil_node; child = child->next)
          {
            if(str8_match(child->string, s("remote_controller"), 0) && str8_match(child->first->string, rd_regs()->string, 0))
            {
              cfg_node_release(rd_state->cfg, child);
              break;
            }
          }
        }break;
      }
    }
    
    ////////////////////////////
    //- rjf: early-out if no new commands
    //
    if(rd_state->cmds[0].count == cmd_count_pre_tick)
    {
      break;
    }
  }
  
  //////////////////////////////
  //- rjf: get fonts from config
  //
  ProfScope("get fonts from config")
  {
    B32 use_alternative_font_for_ui = rd_setting_b32_from_name(s("use_alternative_font_for_ui"));
    if(use_alternative_font_for_ui)
    {
      String8 main_font_name = rd_setting_from_name(s("main_font"));
      String8 code_font_name = rd_setting_from_name(s("code_font"));
      rd_state->font_slot_table[RD_FontSlot_Main]  = fnt_tag_from_path(main_font_name);
      rd_state->font_slot_table[RD_FontSlot_Code]  = fnt_tag_from_path(code_font_name);
      if(fnt_tag_match(rd_state->font_slot_table[RD_FontSlot_Main], fnt_tag_zero()))
      {
        rd_state->font_slot_table[RD_FontSlot_Main] = fnt_tag_from_static_data_string(&rd_default_main_font_bytes);
      }
    }
    else
    {
      String8 font_name = rd_setting_from_name(s("font"));
      rd_state->font_slot_table[RD_FontSlot_Code] = fnt_tag_from_path(font_name);
      rd_state->font_slot_table[RD_FontSlot_Main] = rd_state->font_slot_table[RD_FontSlot_Code];
      if(fnt_tag_match(rd_state->font_slot_table[RD_FontSlot_Main], fnt_tag_zero()))
      {
        rd_state->font_slot_table[RD_FontSlot_Main] = fnt_tag_from_static_data_string(&rd_default_code_font_bytes);
      }
    }
    if(fnt_tag_match(rd_state->font_slot_table[RD_FontSlot_Code], fnt_tag_zero()))
    {
      rd_state->font_slot_table[RD_FontSlot_Code] = fnt_tag_from_static_data_string(&rd_default_code_font_bytes);
    }
    rd_state->font_slot_table[RD_FontSlot_Icons] = fnt_tag_from_static_data_string(&rd_icon_font_bytes);
  }
  
  ////////////////////////////
  //- rjf: remove run-to-line info
  //
  if(!d_ctrl_targets_running())
  {
    CFG_Node *transient = cfg_node_child_from_string(cfg_node_root(), s("transient"));
    cfg_node_release(rd_state->cfg, cfg_node_child_from_string(transient, s("run_to_line")));
  }
  
  //////////////////////////////
  //- rjf: retry find-thread
  //
  if(!d_handle_match(d_handle_zero(), find_thread_retry))
  {
    rd_cmd(RD_CmdKind_FindThread, .thread = find_thread_retry);
  }
  
  //////////////////////////////
  //- rjf: update window titles
  //
  if(rd_state->frame_depth == 1)
  {
    Temp scratch = scratch_begin(0, 0);
    String8 window_title = rd_push_window_title(scratch.arena);
    if(!str8_match(window_title, rd_state->last_window_title, 0))
    {
      for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
      {
        wm_window_set_title(ws->os, window_title);
      }
    }
    rd_state->last_window_title = str8_copy(rd_frame_arena(), window_title);
    scratch_end(scratch);
  }
  
  ////////////////////////////
  //- rjf: rotate command slots, bump command gen counter
  //
  // in this step, we rotate the ring buffer of command batches (command
  // arenas & lists). when the cmds_gen (the position of the ring buffer)
  // is even, the command queue is in a "read/write" mode, and this is uniquely
  // usable by the core - this is done so that commands in the core can push
  // other commands, and have those other commands processed on the same frame.
  //
  // in view code, however, they can only use the current command queue in a
  // "read only" mode, because new commands pushed by those views must be
  // processed first by the core. so, before calling into view code, the
  // cmds_gen is incremented to be *odd*. this way, the views will *write*
  // commands into the 0 slot, but *read* from the 1 slot (which will contain
  // this frame's commands).
  //
  // after view code runs, the generation number is incremented back to even.
  // the commands pushed by the view will be in the queue, and the core can
  // treat that queue as r/w again.
  //
  if(rd_state->frame_depth == 1)
  {
    // rjf: rotate
    {
      Arena *first_arena = rd_state->cmds_arenas[0];
      RD_CmdList first_cmds = rd_state->cmds[0];
      MemoryCopy(rd_state->cmds_arenas,
                 rd_state->cmds_arenas+1,
                 sizeof(rd_state->cmds_arenas[0])*(ArrayCount(rd_state->cmds_arenas)-1));
      MemoryCopy(rd_state->cmds,
                 rd_state->cmds+1,
                 sizeof(rd_state->cmds[0])*(ArrayCount(rd_state->cmds)-1));
      rd_state->cmds_arenas[ArrayCount(rd_state->cmds_arenas)-1] = first_arena;
      rd_state->cmds[ArrayCount(rd_state->cmds_arenas)-1] = first_cmds;
    }
    
    // rjf: clear next batch
    {
      arena_clear(rd_state->cmds_arenas[0]);
      MemoryZeroStruct(&rd_state->cmds[0]);
    }
    
    // rjf: bump
    {
      rd_state->cmds_gen += 1;
    }
  }
  
  //////////////////////////////
  //- rjf: compute all ambiguous paths from view titles
  //
  ProfScope("compute all ambiguous paths from view titles")
  {
    Temp scratch = scratch_begin(0, 0);
    rd_state->ambiguous_path_slots_count = 512;
    rd_state->ambiguous_path_slots = push_array(rd_frame_arena(), RD_AmbiguousPathNode *, rd_state->ambiguous_path_slots_count);
    for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
    {
      CFG_Node *window = cfg_node_from_id(ws->cfg_id);
      CFG_PanelTree panel_tree = cfg_panel_tree_from_cfg(scratch.arena, window);
      for(CFG_PanelNode *p = panel_tree.root; p != &cfg_nil_panel_node; p = cfg_panel_node_rec__depth_first_pre(panel_tree.root, p).next)
      {
        for(CFG_NodePtrNode *tab_n = p->tabs.first; tab_n != 0; tab_n = tab_n->next)
        {
          CFG_Node *tab = tab_n->v;
          if(rd_cfg_is_project_filtered(tab))
          {
            continue;
          }
          RD_RegsScope(.tab = tab->id, .view = tab->id)
          {
            String8 eval_string = rd_expr_from_cfg(tab);
            String8 file_path = rd_file_path_from_eval_string(scratch.arena, eval_string);
            if(file_path.size != 0)
            {
              String8 name = str8_skip_last_slash(file_path);
              U64 hash = d_hash_from_string__case_insensitive(name);
              U64 slot_idx = hash%rd_state->ambiguous_path_slots_count;
              RD_AmbiguousPathNode *node = 0;
              for(RD_AmbiguousPathNode *n = rd_state->ambiguous_path_slots[slot_idx];
                  n != 0;
                  n = n->next)
              {
                if(str8_match(n->name, name, StringMatchFlag_CaseInsensitive))
                {
                  node = n;
                  break;
                }
              }
              if(node == 0)
              {
                node = push_array(rd_frame_arena(), RD_AmbiguousPathNode, 1);
                SLLStackPush(rd_state->ambiguous_path_slots[slot_idx], node);
                node->name = push_str8_copy(rd_frame_arena(), name);
              }
              str8_list_push(rd_frame_arena(), &node->paths, push_str8_copy(rd_frame_arena(), file_path));
            }
          }
        }
      }
    }
    scratch_end(scratch);
  }
  
  //////////////////////////////
  //- rjf: compute animation rates, given config
  //
  {
    F32 master_animations_f    = (F32)!!rd_setting_b32_from_name(str8_lit("animations"));
    F32 scrolling_animations_f = (F32)!!rd_setting_b32_from_name(str8_lit("scrolling_animations"));
    F32 tooltip_animations_f   = (F32)!!rd_setting_b32_from_name(str8_lit("tooltip_animations"));
    F32 menu_animations_f      = (F32)!!rd_setting_b32_from_name(str8_lit("menu_animations"));
    rd_state->catchall_animation_rate        = 1 - master_animations_f*pow_f32(2, (-60.f * rd_state->frame_dt));
    rd_state->menu_animation_rate            = 1 - master_animations_f*menu_animations_f*pow_f32(2, (-70.f * rd_state->frame_dt));
    rd_state->menu_animation_rate__slow      = 1 - master_animations_f*menu_animations_f*pow_f32(2, (-50.f * rd_state->frame_dt));
    rd_state->menu_animation_rate__very_slow = 1 - master_animations_f*menu_animations_f*pow_f32(2, (-20.f * rd_state->frame_dt));
    rd_state->entity_alive_animation_rate    = 1 - master_animations_f*menu_animations_f*pow_f32(2, (-30.f * rd_state->frame_dt));
    rd_state->rich_hover_animation_rate      = 1 - master_animations_f*menu_animations_f*pow_f32(2, (-50.f * rd_state->frame_dt));
    rd_state->scrolling_animation_rate       = 1 - master_animations_f*scrolling_animations_f*pow_f32(2, (-60.f * rd_state->frame_dt));
    rd_state->tooltip_animation_rate         = 1 - master_animations_f*tooltip_animations_f*pow_f32(2, (-60.f * rd_state->frame_dt));
  }
  
  //////////////////////////////
  //- rjf: animate confirmation
  //
  {
    F32 rate = rd_setting_b32_from_name(str8_lit("menu_animations")) ? 1 - pow_f32(2, (-30.f * rd_state->frame_dt)) : 1.f;
    B32 popup_open = rd_state->popup_active;
    rd_state->popup_t += rate * ((F32)!!popup_open-rd_state->popup_t);
    if(abs_f32(rd_state->popup_t - (F32)!!popup_open) > 0.005f)
    {
      rd_request_frame();
    }
  }
  
  //////////////////////////////
  //- rjf: update/render all windows
  //
  if(rd_state->hidden_mode)
  {
    CFG_NodePtrList windows = cfg_node_top_level_list_from_string(scratch.arena, s("window"));
    for(CFG_NodePtrNode *n = windows.first; n != 0; n = n->next)
    {
      CFG_Node *window = n->v;
      rd_window_state_from_cfg(window);
    }
  }
  else
  {
    dr_begin_frame(rd_font_from_slot(RD_FontSlot_Icons));
    CFG_NodePtrList windows = cfg_node_top_level_list_from_string(scratch.arena, s("window"));
    for(CFG_NodePtrNode *n = windows.first; n != 0; n = n->next)
    {
      CFG_Node *window = n->v;
      RD_WindowState *w = rd_window_state_from_cfg(window);
      B32 window_is_focused = wm_window_is_focused(w->os);
      if(window_is_focused)
      {
        rd_state->last_focused_window = w->cfg_id;
      }
      rd_push_regs();
      rd_regs()->window = w->cfg_id;
      rd_window_frame();
      MemoryZeroStruct(&w->ui_events);
      RD_Regs *window_regs = rd_pop_regs();
      if(rd_state->last_focused_window == w->cfg_id)
      {
        MemoryCopyStruct(rd_regs(), window_regs);
      }
    }
  }
  
  //////////////////////////////
  //- rjf: garbage collect untouched window states
  //
  {
    for EachIndex(slot_idx, rd_state->window_state_slots_count)
    {
      for(RD_WindowState *ws = rd_state->window_state_slots[slot_idx].first, *next; ws != 0; ws = next)
      {
        next = ws->hash_next;
        CFG_Node *cfg = cfg_node_from_id(ws->cfg_id);
        if(cfg == &cfg_nil_node || ws->last_frame_index_touched < rd_state->frame_index || rd_state->quit)
        {
          ui_state_release(ws->ui);
          r_window_unequip(ws->os, ws->r);
          wm_window_close(ws->os);
          arena_release(ws->drop_completion_arena);
          arena_release(ws->query_arena);
          arena_release(ws->hover_eval_arena);
          arena_release(ws->autocomp_arena);
          arena_release(ws->arena);
          DLLRemove_NPZ(&rd_nil_window_state, rd_state->first_window_state, rd_state->last_window_state, ws, order_next, order_prev);
          DLLRemove_NP(rd_state->window_state_slots[slot_idx].first, rd_state->window_state_slots[slot_idx].last, ws, hash_next, hash_prev);
          SLLStackPush_N(rd_state->free_window_state, ws, order_next);
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: garbage collect untouched bitmaps
  //
  {
    for EachIndex(slot_idx, rd_state->bitmap_cache_slots_count)
    {
      RD_BitmapCacheSlot *slot = &rd_state->bitmap_cache_slots[slot_idx];
      for(RD_BitmapCacheNode *n = rd_state->bitmap_cache_slots[slot_idx].first, *next = 0; n != 0; n = next)
      {
        next = n->next;
        if(n->last_touched_frame_idx + 100 < rd_state->frame_index)
        {
          r_tex2d_release(n->texture);
          DLLRemove(slot->first, slot->last, n);
          SLLStackPush(rd_state->bitmap_cache_free_node, n);
        }
      }
    }
  }
  
  //////////////////////////////
  //- rjf: simulate lag
  //
  if(DEV_simulate_lag)
  {
    sleep_ms(300);
  }
  
  //////////////////////////////
  //- rjf: end drag/drop if needed
  //
  if(rd_state->drag_drop_state == RD_DragDropState_Dropping)
  {
    rd_state->drag_drop_state = RD_DragDropState_Null;
  }
  
  //////////////////////////////
  //- rjf: clear frame request state
  //
  if(rd_state->num_frames_requested > 0)
  {
    rd_state->num_frames_requested -= 1;
  }
  
  //////////////////////////////
  //- rjf: close frame scopes
  //
  // NOTE(rjf): this always must happen before the refresh, since that
  // will sleep for vsync, and we do not want to hold handles for long,
  // since eviction threads may be waiting to get rid of stuff.
  //
  access_close(rd_state->frame_access);
  rd_state->frame_access = frame_access_restore;
  
  //////////////////////////////
  //- rjf: submit rendering to all windows
  //
  ProfScope("submit rendering to all windows") if(!rd_state->hidden_mode)
  {
    r_begin_frame();
    for(RD_WindowState *w = rd_state->first_window_state; w != &rd_nil_window_state; w = w->order_next)
    {
      r_window_begin_frame(w->os, w->r);
      dr_submit_bucket(w->os, w->r, w->draw_bucket);
      r_window_end_frame(w->os, w->r);
    }
    r_end_frame();
  }
  
  //////////////////////////////
  //- rjf: show windows after first frame
  //
  if(rd_state->frame_depth == 1)
  {
    CFG_IDList windows_to_show = {0};
    for(RD_WindowState *w = rd_state->first_window_state; w != &rd_nil_window_state; w = w->order_next)
    {
      if(w->frames_alive == 1)
      {
        cfg_id_list_push(scratch.arena, &windows_to_show, w->cfg_id);
      }
    }
    for(CFG_IDNode *n = windows_to_show.first; n != 0; n = n->next)
    {
      CFG_Node *window = cfg_node_from_id(n->v);
      RD_WindowState *ws = rd_window_state_from_cfg(window);
      wm_window_first_paint(ws->os);
    }
  }
  
  //////////////////////////////
  //- rjf: determine frame time, record into history
  //
  U64 end_time_us = now_time_us();
  U64 frame_time_us = end_time_us-begin_time_us;
  rd_state->frame_time_us_history[rd_state->frame_index%ArrayCount(rd_state->frame_time_us_history)] = frame_time_us;
  
  //////////////////////////////
  //- rjf: [windows] clear pages from working set shortly after startup, many of which will not be needed
  //
#if OS_WINDOWS
  if(di_load_count() < 50)
  {
    if(rd_state->frame_index == 15) ProfScope("SetProcessWorkingSetSize")
    {
      SetProcessWorkingSetSize(GetCurrentProcess(), max_U64, max_U64);
    }
  }
#endif
  
  //////////////////////////////
  //- rjf: bump frame time counters
  //
  rd_state->frame_index += 1;
  rd_state->time_in_seconds += rd_state->frame_dt;
  rd_state->time_in_us += frame_time_us;
  
  //////////////////////////////
  //- rjf: bump command batch ring buffer generation
  //
  if(rd_state->frame_depth == 1)
  {
    rd_state->cmds_gen += 1;
  }
  
  //////////////////////////////
  //- rjf: collect logs
  //
  ProfScope("collect logs")
  {
    LogScopeResult log = log_scope_end(scratch.arena);
    append_data_to_file_path(rd_state->log_path, log.strings[LogMsgKind_Info]);
    if(log.strings[LogMsgKind_UserError].size != 0)
    {
      String8 error_log = log.strings[LogMsgKind_UserError];
      String8List error_log_lines = str8_split(scratch.arena, error_log, (U8 *)"\n", 1, 0);
      String8 error_log_string = str8_list_join(scratch.arena, &error_log_lines, &(StringJoin){.sep = str8_lit(" ")});
      for(RD_WindowState *ws = rd_state->first_window_state; ws != &rd_nil_window_state; ws = ws->order_next)
      {
        ws->error_string_size = Min(sizeof(ws->error_buffer), error_log_string.size);
        MemoryCopy(ws->error_buffer, error_log_string.str, ws->error_string_size);
        ws->error_t = 1.f;
      }
    }
  }
  
  rd_state->frame_depth -= 1;
  scratch_end(scratch);
  ProfEnd();
}
