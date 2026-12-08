// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef MAC_BASE_H
#define MAC_BASE_H

#include <copyfile.h>
#include <crt_externs.h>
#include <mach-o/dyld.h>
#include <pwd.h>
#include <sys/proc.h>
#include <sys/sysctl.h>

////////////////////////////////
//~ Entities

typedef enum MAC_EntityKind
{
  MAC_EntityKind_Null,
  MAC_EntityKind_Semaphore,
  MAC_EntityKind_FileMap,
  MAC_EntityKind_SharedMemory,
  MAC_EntityKind_Process,
  MAC_EntityKind_ProcessGroup,
  MAC_EntityKind_ProcessGroupNode,
} MAC_EntityKind;

typedef struct MAC_Entity MAC_Entity;
struct MAC_Entity
{
  MAC_Entity    *next;
  MAC_EntityKind kind;
  union
  {
    struct
    {
      sem_t          *named;
      char            name[32];
      B32             owner;
      pthread_mutex_t mutex;
      pthread_cond_t  cv;
      U64             count;
      U64             max_count;
    } semaphore;
    struct
    {
      int         fd;
      AccessFlags flags;
    } file_map;
    struct
    {
      int  fd;
      B32  owner;
      char name[32];
    } shared_memory;
    struct
    {
      POSIX_Completion completion;
      pid_t            pid;
      U64              exit_code;
      B32              owns_group;
      U64              group_refs;
      B32              reaped;
    } process;
    struct
    {
      pthread_mutex_t mutex;
      MAC_Entity     *first;
      B32             kill_on_close;
    } process_group;
    struct
    {
      MAC_Entity *next;
      MAC_Entity *process;
    } process_group_node;
  };
};

////////////////////////////////
//~ State

typedef struct MAC_State
{
  Arena          *arena;
  SystemInfo      system_info;
  ProcessInfo     process_info;
  U32             start_time_unix;
  char            machine_name[256];
  pthread_mutex_t entity_mutex;
  Arena          *entity_arena;
  MAC_Entity     *entity_free;
} MAC_State;

////////////////////////////////

global MAC_State        mac_state         = {.entity_mutex = PTHREAD_MUTEX_INITIALIZER};
global pthread_once_t   mac_system_once   = PTHREAD_ONCE_INIT;
global pthread_once_t   mac_process_once  = PTHREAD_ONCE_INIT;
global pthread_rwlock_t mac_fd_spawn_lock = PTHREAD_RWLOCK_INITIALIZER;

////////////////////////////////

internal MAC_Entity *mac_entity_alloc(MAC_EntityKind kind);
internal void        mac_entity_release(MAC_Entity *entity);
internal void        mac_base_init(void);

#endif // MAC_BASE_H
