// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#pragma once

struct TP_Context;
#define THREAD_POOL_TASK_FUNC_(name) void name(Arena *arena, U64 worker_id, U64 task_id, void *raw_task, struct TP_Context *tp)
#define THREAD_POOL_TASK_FUNC(name) internal THREAD_POOL_TASK_FUNC_(name)
typedef THREAD_POOL_TASK_FUNC_(TP_TaskFunc);

typedef struct TP_Arena
{
  U64     count;
  Arena **v;
} TP_Arena;

typedef struct TP_Temp
{
  U64   count;
  Temp *v;
} TP_Temp;

typedef struct TP_Worker
{
  U64                id;
  struct TP_Context *pool;
  Thread             handle;
} TP_Worker;

internal Rng1U64 tp_work_range(U64 item_count, U32 range_count, U64 task_id);

typedef struct TP_Context
{
  B32          is_live;
  Semaphore    exec_semaphore;
  Semaphore    task_semaphore;
  Semaphore    main_semaphore;
  Barrier      run_barrier;
  Barrier      barrier;
  void        *broadcast;
  void       **broadcast_many;
  U32          worker_count;
  TP_Worker   *worker_arr;
  TP_Arena    *task_arena;
  TP_TaskFunc *task_func;
  void        *task_data;
  U64          task_count;
  U64          task_done;
  S64          task_left;
} TP_Context;

internal TP_Context * tp_alloc(Arena *arena, U32 worker_count, U32 max_worker_count, String8 name);
internal void         tp_release(TP_Context *pool);
internal TP_Arena *   tp_arena_alloc(TP_Context *pool);
internal void         tp_arena_release(TP_Arena **arena_ptr);
internal void         tp_release_scratch_free_blocks(TP_Context *pool);
internal TP_Temp      tp_temp_begin(TP_Arena *arena);
internal void         tp_temp_end(TP_Temp temp);
#define tp_for_parallel_prof(pool, arena, task_count, task_func, task_data, zone_name) ProfBegin(zone_name); tp_for_parallel(pool, arena, task_count, task_func, task_data); ProfEnd();
internal void         tp_for_parallel(TP_Context *pool, TP_Arena *arena, U64 task_count, TP_TaskFunc *task_func, void *task_data);

#define TP_ADDR(X)   &(X),
#define TP_SIZEOF(X) sizeof(X),
#define tp_broadcast_many(...) tp_broadcast_many_(tp, task_id, (void*[]){VA_FOREACH(TP_ADDR, __VA_ARGS__) 0}, (U64[]){VA_FOREACH(TP_SIZEOF, __VA_ARGS__)})
#define tp_broadcast(p) tp_broadcast_many(*(p))
