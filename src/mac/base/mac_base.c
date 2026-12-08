// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ Entities

internal MAC_Entity *
mac_entity_alloc(MAC_EntityKind kind)
{
  MAC_Entity *entity = 0;
  pthread_mutex_lock(&mac_state.entity_mutex);
  if (mac_state.entity_arena == 0) {
    mac_state.entity_arena = arena_alloc();
  }
  entity = mac_state.entity_free;
  if (entity) {
    SLLStackPop(mac_state.entity_free);
  } else {
    entity = push_array_no_zero(mac_state.entity_arena, MAC_Entity, 1);
  }
  MemoryZeroStruct(entity);
  entity->kind = kind;
  pthread_mutex_unlock(&mac_state.entity_mutex);
  return entity;
}

internal void
mac_entity_release(MAC_Entity *entity)
{
  if (entity) {
    pthread_mutex_lock(&mac_state.entity_mutex);
    entity->kind = MAC_EntityKind_Null;
    SLLStackPush(mac_state.entity_free, entity);
    pthread_mutex_unlock(&mac_state.entity_mutex);
  }
}

////////////////////////////////
//~ Helpers

internal void
mac_ipc_name(char out[32], char kind, String8 name)
{
  U64 hash = u64_hash_from_str8(name);
  raddbg_snprintf(out, 32, "/rad%c_%016llx", kind, hash);
}

////////////////////////////////
//~ Debugger, Identifiers, and Memory

internal B32
debugger_is_attached(void)
{
  struct kinfo_proc info   = {0};
  size_t            size   = sizeof(info);
  int               mib[]  = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};
  B32               result = sysctl(mib, 4, &info, &size, 0, 0) == 0 && (info.kp_proc.p_flag & P_TRACED) != 0;
  return result;
}

internal Guid
make_guid(void)
{
  Guid result;
  arc4random_buf(&result, sizeof(result));
  result.data3    = (result.data3 & 0x0fff) | 0x4000;
  result.data4[0] = (result.data4[0] & 0x3f) | 0x80;
  return result;
}

internal void
decommit_memory(void *ptr, U64 size)
{
  mmap(ptr, size, PROT_NONE, MAP_FIXED|MAP_PRIVATE|MAP_ANON, -1, 0);
}

internal B32   memory_placeholders_supported(void)                                           { return 0; }
internal void *reserve_memory_placeholders(U64 size, U64 block_size)                         { InvalidPath; return 0; }
internal B32   release_memory_placeholders(void *ptr, U64 size, U64 block_size)              { InvalidPath; return 0; }
internal B32   unmap_memory_preserve_placeholder(void *ptr, U64 size)                        { InvalidPath; return 0; }
internal B32   split_memory_placeholder(void *ptr, U64 size, U64 first_size)                 { InvalidPath; return 0; }
internal B32   carve_memory_placeholder(void *ptr, U64 size)                                 { InvalidPath; return 0; }
internal B32   coalesce_memory_placeholders(void *ptr, U64 size)                             { InvalidPath; return 0; }
internal B32   memory_read_fault_handler_set(MemoryReadFaultFunction *func, void *user_data) { InvalidPath; return 0; }
internal void *reserve_memory_large(U64 size)                                                { InvalidPath; return 0; }
internal B32   commit_memory_large(void *ptr, U64 size)                                      { InvalidPath; return 0; }
internal void *file_map_view_replace_placeholder(FileMap map, void *ptr, Rng1U64 range)      { InvalidPath; return 0; }
internal void *shared_memory_view_replace_placeholder(SharedMemory handle, void *ptr, Rng1U64 range, AccessFlags flags) { InvalidPath; return 0; }

internal void
safe_call(ThreadEntryPointFunctionType *func, ThreadEntryPointFunctionType *fail_handler, void *ptr)
{
  // deliberately no exception catching: this is not debugger-grade recovery;
  // in particular, no async-unsafe callbacks are installed as signal handlers
  func(ptr);
}

////////////////////////////////
//~ Thread Info & Semaphores

internal U32
tid(void)
{
  uint64_t value = 0;
  pthread_threadid_np(0, &value);
  return (U32)value;
}

internal void
set_platform_thread_name(String8 name)
{
  char buffer[64];
  U64  size = Min(name.size, sizeof(buffer) - 1);
  memcpy(buffer, name.str, size);
  buffer[size] = 0;
  pthread_setname_np(buffer);
}

internal Semaphore
semaphore_alloc(U32 initial_count, U32 max_count, String8 name)
{
  MAC_Entity *entity = 0;
  if (initial_count <= max_count && max_count != 0) {
    entity = mac_entity_alloc(MAC_EntityKind_Semaphore);
  }

  if (entity) {
    if (name.size) {
      mac_ipc_name(entity->semaphore.name, 's', name);
      entity->semaphore.named = sem_open(entity->semaphore.name, O_CREAT|O_EXCL, 0600, initial_count);
      entity->semaphore.owner = entity->semaphore.named != SEM_FAILED;
      if (entity->semaphore.named == SEM_FAILED && errno == EEXIST) {
        entity->semaphore.named = sem_open(entity->semaphore.name, 0);
      }
      if (entity->semaphore.named == SEM_FAILED) {
        mac_entity_release(entity);
        entity = 0;
      }
    } else {
      if (posix_mutex_cond_init(&entity->semaphore.mutex, &entity->semaphore.cv)) {
        entity->semaphore.count     = initial_count;
        entity->semaphore.max_count = max_count;
      } else {
        mac_entity_release(entity);
        entity = 0;
      }
    }
  }

  Semaphore result = {(U64)entity};
  return result;
}

internal Semaphore
semaphore_open(String8 name)
{
  MAC_Entity *entity = 0;
  if (name.size) {
    entity = mac_entity_alloc(MAC_EntityKind_Semaphore);
  }
  if (entity) {
    mac_ipc_name(entity->semaphore.name, 's', name);
    entity->semaphore.named = sem_open(entity->semaphore.name, 0);
    if (entity->semaphore.named == SEM_FAILED) {
      mac_entity_release(entity);
      entity = 0;
    }
  }

  Semaphore result = {(U64)entity};
  return result;
}

internal void
semaphore_close(Semaphore semaphore)
{
  MAC_Entity *entity = (MAC_Entity *)semaphore.u64[0];
  if (entity) {
    if (entity->semaphore.named) {
      sem_close(entity->semaphore.named);
    } else {
      pthread_cond_destroy(&entity->semaphore.cv);
      pthread_mutex_destroy(&entity->semaphore.mutex);
    }
    mac_entity_release(entity);
  }
}

internal void
semaphore_release(Semaphore semaphore)
{
  MAC_Entity *entity = (MAC_Entity *)semaphore.u64[0];
  if (entity && entity->semaphore.owner) {
    sem_unlink(entity->semaphore.name);
  }
  semaphore_close(semaphore);
}

internal B32
semaphore_take(Semaphore semaphore, U64 endt_us)
{
  MAC_Entity *entity = (MAC_Entity *)semaphore.u64[0];
  B32         result = 0;
  if (entity && entity->semaphore.named) {
    for (;;) {
      int code = endt_us == max_U64 ? sem_wait(entity->semaphore.named) : sem_trywait(entity->semaphore.named);
      if (code == 0) {
        result = 1;
        break;
      }
      if (errno == EINTR && endt_us == max_U64) {
        continue;
      }
      if (errno != EAGAIN && errno != EINTR) {
        break;
      }

      U64 now = now_time_us();
      if (now >= endt_us) {
        break;
      }

      U64      left  = Min(endt_us - now, 1000);
      timespec delay = {0, (long)left * 1000};
      nanosleep(&delay, 0);
    }
  } else if (entity) {
    pthread_mutex_lock(&entity->semaphore.mutex);
    while (entity->semaphore.count == 0) {
      if (posix_cond_wait(&entity->semaphore.cv, &entity->semaphore.mutex, endt_us) != 0) {
        break;
      }
    }
    if (entity->semaphore.count) {
      entity->semaphore.count -= 1;
      result = 1;
    }
    pthread_mutex_unlock(&entity->semaphore.mutex);
  }
  return result;
}

internal void
semaphore_drop_count(Semaphore semaphore, U64 drop_count)
{
  MAC_Entity *entity = (MAC_Entity *)semaphore.u64[0];
  if (entity && entity->semaphore.named) {
    for EachIndex(i, drop_count) {
      if (sem_post(entity->semaphore.named) != 0) {
        break;
      }
    }
  } else if (entity) {
    pthread_mutex_lock(&entity->semaphore.mutex);
    entity->semaphore.count += Min(drop_count, entity->semaphore.max_count - entity->semaphore.count);
    if (drop_count) {
      pthread_cond_broadcast(&entity->semaphore.cv);
    }
    pthread_mutex_unlock(&entity->semaphore.mutex);
  }
}

////////////////////////////////
//~ Files, Mappings, and Shared Memory

internal FilePair
file_pipe_make(B32 read_inherited, B32 write_inherited)
{
  FilePair result = {0};
  int      fds[2];
  pthread_rwlock_wrlock(&mac_fd_spawn_lock);
  if (pipe(fds) == 0) {
    B32 ok = (read_inherited || fcntl(fds[0], F_SETFD, FD_CLOEXEC) == 0);
    ok = ok && (write_inherited || fcntl(fds[1], F_SETFD, FD_CLOEXEC) == 0);
    ok = ok && fcntl(fds[1], F_SETNOSIGPIPE, 1) == 0;
    if (ok) {
      result.read  = posix_file_from_fd(fds[0]);
      result.write = posix_file_from_fd(fds[1]);
    } else {
      close(fds[0]);
      close(fds[1]);
    }
  }
  pthread_rwlock_unlock(&mac_fd_spawn_lock);
  return result;
}

internal B32
file_reserve_size(File file, U64 size)
{
  B32 result = 0;
  if (size <= max_S64) {
    fstore_t store    = {0};
    store.fst_flags   = F_ALLOCATECONTIG|F_ALLOCATEALL;
    store.fst_posmode = F_PEOFPOSMODE;
    store.fst_length  = (off_t)size;
    result = fcntl(posix_fd_from_file(file), F_PREALLOCATE, &store) == 0;
    if ( ! result) {
      store.fst_flags = F_ALLOCATEALL;
      result = fcntl(posix_fd_from_file(file), F_PREALLOCATE, &store) == 0;
    }
  }
  return result;
}

internal B32
copy_file_path(String8 dst, String8 src)
{
  Temp scratch = scratch_begin(0, 0);

  String8 dst_copy = str8_copy(scratch.arena, dst);
  File    source   = file_open(AccessFlag_Read, src);
  int     src_fd   = posix_fd_from_file(source);
  int     dest     = src_fd >= 0 ? open((char *)dst_copy.str, O_WRONLY|O_CREAT|O_CLOEXEC, 0666) : -1;
  B32     result   = 0;
  if (dest >= 0) {
    struct stat a, b;
    if (fstat(src_fd, &a) == 0                          &&
        fstat(dest, &b) == 0                            &&
        !(a.st_dev == b.st_dev && a.st_ino == b.st_ino) &&
        ftruncate(dest, 0) == 0) {
      result = fcopyfile(src_fd, dest, 0, COPYFILE_DATA|COPYFILE_STAT) == 0;
    }
    if (close(dest) != 0) {
      result = 0;
    }
  }
  file_close(source);

  scratch_end(scratch);
  return result;
}

internal void *
mac_map_view(int fd, AccessFlags flags, Rng1U64 range)
{
  void *result = 0;
  if (range.max > range.min && range.max <= max_S64) {
    U64   page        = get_system_info()->page_size;
    U64   offset      = range.min % page;
    U64   base_offset = range.min - offset;
    void *base        = mmap(0, range.max - base_offset, posix_prot_from_access_flags(flags), MAP_SHARED, fd, (off_t)base_offset);
    if (base != MAP_FAILED) {
      result = (U8 *)base + offset;
    }
  }
  return result;
}

internal void
mac_unmap_view(void *ptr, Rng1U64 range)
{
  if (ptr && range.max > range.min) {
    U64 offset = range.min % get_system_info()->page_size;
    munmap((U8 *)ptr - offset, range.max - range.min + offset);
  }
}

internal FileMap
file_map_open(AccessFlags flags, File file)
{
  MAC_Entity *entity = 0;
  int         fd     = posix_fd_from_file(file);
  if (fd >= 0) {
    int dup_fd = fcntl(fd, F_DUPFD_CLOEXEC, 0);
    if (dup_fd >= 0) {
      entity                 = mac_entity_alloc(MAC_EntityKind_FileMap);
      entity->file_map.fd    = dup_fd;
      entity->file_map.flags = flags;
    }
  }
  FileMap result = {(U64)entity};
  return result;
}

internal void
file_map_close(FileMap map)
{
  MAC_Entity *entity = (MAC_Entity *)map.u64[0];
  if (entity) {
    close(entity->file_map.fd);
    mac_entity_release(entity);
  }
}

internal void *
file_map_view_open(FileMap map, AccessFlags flags, Rng1U64 range)
{
  MAC_Entity  *entity = (MAC_Entity *)map.u64[0];
  AccessFlags  access = flags & (AccessFlag_Read|AccessFlag_Write|AccessFlag_Execute);
  void        *result = entity && !(access & ~entity->file_map.flags) ? mac_map_view(entity->file_map.fd, access, range) : 0;
  return result;
}

internal void
file_map_view_close(FileMap map, void *ptr, Rng1U64 range)
{
  mac_unmap_view(ptr, range);
}

internal SharedMemory
shared_memory_alloc(U64 size, String8 name)
{
  MAC_Entity *entity = size && size <= max_S64 ? mac_entity_alloc(MAC_EntityKind_SharedMemory) : 0;
  if (entity) {
    Guid unique = make_guid();
    mac_ipc_name(entity->shared_memory.name, 'm', name.size ? name : str8((U8 *)&unique, sizeof(unique)));

    entity->shared_memory.fd    = shm_open(entity->shared_memory.name, O_RDWR|O_CREAT|O_EXCL, 0600);
    entity->shared_memory.owner = entity->shared_memory.fd >= 0;
    if (entity->shared_memory.fd < 0 && name.size && errno == EEXIST) {
      entity->shared_memory.fd = shm_open(entity->shared_memory.name, O_RDWR, 0600);
    }

    B32 ok = entity->shared_memory.fd >= 0;
    if (ok) {
      ok = fcntl(entity->shared_memory.fd, F_SETFD, FD_CLOEXEC) == 0;
    }
    if (ok && entity->shared_memory.owner) {
      ok = ftruncate(entity->shared_memory.fd, (off_t)size) == 0;
    }
    if (ok && !entity->shared_memory.owner) {
      struct stat st;
      ok = fstat(entity->shared_memory.fd, &st) == 0 && st.st_size >= (off_t)size;
    }
    if (entity->shared_memory.owner && (!name.size || !ok)) {
      shm_unlink(entity->shared_memory.name);
      entity->shared_memory.owner = 0;
    }
    if ( ! ok) {
      if (entity->shared_memory.fd >= 0) {
        close(entity->shared_memory.fd);
      }
      mac_entity_release(entity);
      entity = 0;
    }
  }
  SharedMemory result = {(U64)entity};
  return result;
}

internal SharedMemory
shared_memory_open(String8 name)
{
  MAC_Entity *entity = name.size ? mac_entity_alloc(MAC_EntityKind_SharedMemory) : 0;
  if (entity) {
    mac_ipc_name(entity->shared_memory.name, 'm', name);
    entity->shared_memory.fd = shm_open(entity->shared_memory.name, O_RDWR, 0600);
    if (entity->shared_memory.fd < 0 || fcntl(entity->shared_memory.fd, F_SETFD, FD_CLOEXEC) != 0) {
      if (entity->shared_memory.fd >= 0) {
        close(entity->shared_memory.fd);
      }
      mac_entity_release(entity);
      entity = 0;
    }
  }
  SharedMemory result = {(U64)entity};
  return result;
}

internal void
shared_memory_close(SharedMemory handle)
{
  MAC_Entity *entity = (MAC_Entity *)handle.u64[0];
  if (entity) {
    if (entity->shared_memory.owner) {
      shm_unlink(entity->shared_memory.name);
    }
    close(entity->shared_memory.fd);
    mac_entity_release(entity);
  }
}

internal void *
shared_memory_view_open(SharedMemory handle, Rng1U64 range)
{
  MAC_Entity *entity = (MAC_Entity *)handle.u64[0];
  return entity ? mac_map_view(entity->shared_memory.fd, AccessFlag_Read|AccessFlag_Write, range) : 0;
}

internal void
shared_memory_view_close(SharedMemory handle, void *ptr, Rng1U64 range)
{
  mac_unmap_view(ptr, range);
}

////////////////////////////////
//~ Processes

internal void
mac_process_release(MAC_Entity *entity)
{
  if (posix_completion_release(&entity->process.completion)) {
    mac_entity_release(entity);
  }
}

internal void *
mac_process_reaper(void *ptr)
{
  MAC_Entity *entity = ptr;
  siginfo_t   info   = {0};
  int         code   = POSIX_RETRY_ON_EINTR(waitid(P_PID, (id_t)entity->process.pid, &info, WEXITED|WNOWAIT));

  pthread_mutex_lock(&entity->process.completion.mutex);
  entity->process.exit_code = max_U64;
  if (code == 0 && info.si_pid == entity->process.pid) {
    if (info.si_code == CLD_EXITED) {
      entity->process.exit_code = info.si_status;
    } else if (info.si_code == CLD_KILLED || info.si_code == CLD_DUMPED) {
      entity->process.exit_code = 128 + info.si_status;
    }
    entity->process.completion.done = 1;
    pthread_cond_broadcast(&entity->process.completion.cv);
    // reap immediately unless a group still pins the PID/PGID; otherwise the
    // last mac_process_group_ref_drop performs the non-blocking reap
    if (entity->process.group_refs == 0 && !entity->process.reaped) {
      while (waitpid(entity->process.pid, 0, 0) < 0 && errno == EINTR) {}
      entity->process.reaped = 1;
    }
  } else {
    // a host must not independently reap our children or ignore SIGCHLD;
    // on observation failure, disable identity-based operations before a
    // fallback waitpid, and do not hold the mutex across a possible long wait
    entity->process.reaped = 1;
    pthread_mutex_unlock(&entity->process.completion.mutex);

    int   status = 0;
    pid_t waited = POSIX_RETRY_ON_EINTR(waitpid(entity->process.pid, &status, 0));
    pthread_mutex_lock(&entity->process.completion.mutex);
    if (waited == entity->process.pid) {
      if (WIFEXITED(status)) {
        entity->process.exit_code = WEXITSTATUS(status);
      } else if (WIFSIGNALED(status)) {
        entity->process.exit_code = 128 + WTERMSIG(status);
      }
    }
    entity->process.completion.done = 1;
    pthread_cond_broadcast(&entity->process.completion.cv);
  }
  pthread_mutex_unlock(&entity->process.completion.mutex);
  mac_process_release(entity);
  return 0;
}

internal void
mac_process_group_ref_drop(MAC_Entity *entity)
{
  pthread_mutex_lock(&entity->process.completion.mutex);
  entity->process.group_refs -= 1;
  if (entity->process.group_refs == 0 && entity->process.completion.done && !entity->process.reaped) {
    while (waitpid(entity->process.pid, 0, 0) < 0 && errno == EINTR) {}
    entity->process.reaped = 1;
  }
  pthread_mutex_unlock(&entity->process.completion.mutex);
  mac_process_release(entity);
}

internal B32
mac_process_signal(MAC_Entity *entity, int signal, B32 whole_group)
{
  B32 result = 0;
  if (entity) {
    pthread_mutex_lock(&entity->process.completion.mutex);
    B32 signal_group = whole_group && entity->process.owns_group;
    if ( ! entity->process.reaped && (signal_group || !entity->process.completion.done)) {
      result = kill(signal_group ? -entity->process.pid : entity->process.pid, signal) == 0;
    }
    pthread_mutex_unlock(&entity->process.completion.mutex);
  }
  return result;
}

internal U64
mac_env_key_size(char *entry)
{
  char *equal = strchr(entry, '=');
  return equal ? (U64)(equal - entry) : strlen(entry);
}

internal Process
process_launch(ProcessLaunchParams *params)
{
  Process result = {0};

  // native console tools only: no debugger attachment or new terminal UI
  if (params->cmd_line.first && !params->debug_subprocesses) {
    Temp scratch = scratch_begin(0, 0);

    // make argv
    char **argv      = push_array(scratch.arena, char *, params->cmd_line.node_count + 1);
    U64    arg_count = 0;
    for EachNode(node, String8Node, params->cmd_line.first) {
      argv[arg_count++] = (char *)str8_copy(scratch.arena, node->string).str;
    }

    // count inherited environments
    char **inherited       = *_NSGetEnviron();
    U64    inherited_count = 0;
    if (params->inherit_env) {
      while (inherited && inherited[inherited_count]) {
        inherited_count += 1;
      }
    }

    // make environments
    char **env       = push_array(scratch.arena, char *, inherited_count + params->env.node_count + 1);
    U64    env_count = inherited_count;
    for EachIndex(i, inherited_count) {
      env[i] = (char *)str8_copy(scratch.arena, str8_cstring(inherited[i])).str;
    }
    for EachNode(node, String8Node, params->env.first) {
      char *entry    = (char *)str8_copy(scratch.arena, node->string).str;
      U64   key_size = mac_env_key_size(entry);
      if (key_size == 0 || entry[key_size] != '=') {
        continue;
      }
      U64 slot = 0;
      while (slot < env_count) {
        if (mac_env_key_size(env[slot]) == key_size && memcmp(env[slot], entry, key_size) == 0) {
          break;
        }
        slot += 1;
      }
      env[slot] = entry;
      if (slot == env_count) {
        env_count += 1;
      }
    }

    posix_spawn_file_actions_t actions;
    posix_spawnattr_t          attr;
    B32 actions_ok = posix_spawn_file_actions_init(&actions) == 0;
    B32 attr_ok    = posix_spawnattr_init(&attr) == 0;
    B32 ok         = actions_ok && attr_ok;
    if (ok && params->path.size) {
      char *path = (char *)str8_copy(scratch.arena, params->path).str;
      ok = posix_spawn_file_actions_addchdir_np(&actions, path) == 0;
    }

    // duplicate first, outside 0..2, so crossed standard streams cannot clobber
    // each other's sources and CLOEXEC originals work even when already 0..2
    File files[3]  = {params->stdin_file, params->stdout_file, params->stderr_file};
    int  copies[3] = {-1, -1, -1};
    for (int i = 0; ok && i < 3; i += 1) {
      int fd = posix_fd_from_file(files[i]);
      if (fd >= 0) {
        copies[i] = fcntl(fd, F_DUPFD_CLOEXEC, 3);
        ok = copies[i] >= 0 && posix_spawn_file_actions_adddup2(&actions, copies[i], i) == 0;
        if (ok) {
          ok = posix_spawn_file_actions_addclose(&actions, copies[i]) == 0;
        }
      }
    }
    for (int i = 0; ok && i < 3; i += 1) {
      int fd     = posix_fd_from_file(files[i]);
      B32 unique = fd > STDERR_FILENO;
      for EachIndex(j, i) {
        if (fd == posix_fd_from_file(files[j])) {
          unique = 0;
        }
      }
      if (unique) {
        ok = posix_spawn_file_actions_addclose(&actions, fd) == 0;
      }
    }

    B32 owns_group = params->process_group.u64[0] != 0 || params->new_console;
    if (ok) {
      // ordinary children inherit the terminal's process group, moving them
      // to a background group could stop terminal reads with SIGTTIN
      short flags = POSIX_SPAWN_SETSIGMASK|POSIX_SPAWN_SETSIGDEF;
      if (owns_group) {
        flags |= POSIX_SPAWN_SETPGROUP;
      }
      sigset_t empty, defaults;
      sigemptyset(&empty);
      sigemptyset(&defaults);
      sigaddset(&defaults, SIGPIPE);
      sigaddset(&defaults, SIGINT);
      sigaddset(&defaults, SIGQUIT);
      ok = ((!owns_group || posix_spawnattr_setpgroup(&attr, 0) == 0) &&
             posix_spawnattr_setsigmask(&attr, &empty) == 0 &&
             posix_spawnattr_setsigdefault(&attr, &defaults) == 0 &&
             posix_spawnattr_setflags(&attr, flags) == 0);
    }

    MAC_Entity *entity = ok ? mac_entity_alloc(MAC_EntityKind_Process) : 0;
    if (entity && !posix_completion_init(&entity->process.completion)) {
      mac_entity_release(entity);
      entity = 0;
    }
    if (entity) {
      entity->process.owns_group = owns_group;
      B32 reserved_group = params->process_group.u64[0] != 0;
      if (reserved_group) {
        // no worker can observe the object yet, reserve both an identity pin
        // and its lifetime ref before launching even a very short-lived child
        entity->process.group_refs       = 1;
        entity->process.completion.refs += 1;
      }
      pthread_rwlock_rdlock(&mac_fd_spawn_lock);
      ok = posix_spawnp(&entity->process.pid, argv[0], &actions, &attr, argv, env) == 0;
      pthread_rwlock_unlock(&mac_fd_spawn_lock);
      if (ok && !posix_detached_launch(mac_process_reaper, entity)) {
        if (entity->process.owns_group) {
          kill(-entity->process.pid, SIGKILL);
        }
        kill(entity->process.pid, SIGKILL);
        while (waitpid(entity->process.pid, 0, 0) < 0 && errno == EINTR) {}
        ok = 0;
      }

      if (ok) {
        result.u64[0] = (U64)entity;
        B32 attached = !reserved_group || process_group_add(params->process_group, result);
        // on attachment failure, kill descendants while the reservation still
        // pins even an already-exited leader
        if ( ! attached) {
          mac_process_signal(entity, SIGKILL, 1);
        }
        if (reserved_group) {
          mac_process_group_ref_drop(entity);
        }
        if ( ! attached) {
          process_join(result, max_U64, 0);
          result.u64[0] = 0;
        }
      } else {
        // group registration happens only after the reaper starts
        if (reserved_group) {
          mac_process_group_ref_drop(entity);
        }
        mac_process_release(entity);
        mac_process_release(entity);
      }
    }

    for EachIndex(i, 3) {
      if (copies[i] >= 0) {
        close(copies[i]);
      }
    }
    if (actions_ok) {
      posix_spawn_file_actions_destroy(&actions);
    }
    if (attr_ok) {
      posix_spawnattr_destroy(&attr);
    }
    scratch_end(scratch);
  }

  return result;
}

internal U64
pid_from_process(Process process)
{
  MAC_Entity *entity = (MAC_Entity *)process.u64[0];
  return entity ? (U64)entity->process.pid : 0;
}

internal B32
process_poll(Process process, U64 *exit_code_out)
{
  MAC_Entity *entity = (MAC_Entity *)process.u64[0];
  B32         result = 0;
  if (entity) {
    pthread_mutex_lock(&entity->process.completion.mutex);
    result = entity->process.completion.done;
    if (result && exit_code_out) {
      *exit_code_out = entity->process.exit_code;
    }
    pthread_mutex_unlock(&entity->process.completion.mutex);
  }
  return result;
}

internal B32
process_is_active(Process process)
{
  return process.u64[0] && !process_poll(process, 0);
}

internal B32
process_join(Process process, U64 endt_us, U64 *exit_code_out)
{
  MAC_Entity *entity = (MAC_Entity *)process.u64[0];
  B32         result = entity && posix_completion_wait(&entity->process.completion, endt_us);
  if (result) {
    if (exit_code_out) {
      *exit_code_out = entity->process.exit_code;
    }
    mac_process_release(entity);
  }
  return result;
}

internal void
process_detach(Process process)
{
  MAC_Entity *entity = (MAC_Entity *)process.u64[0];
  if (entity) {
    mac_process_release(entity);
  }
}

internal B32
process_kill(Process process)
{
  return mac_process_signal((MAC_Entity *)process.u64[0], SIGKILL, 0);
}

internal B32
process_send_ctrl_c(Process process)
{
  return mac_process_signal((MAC_Entity *)process.u64[0], SIGINT, 1);
}

internal ProcessGroup
process_group_make(B32 kill_on_close)
{
  MAC_Entity *entity = mac_entity_alloc(MAC_EntityKind_ProcessGroup);
  if (pthread_mutex_init(&entity->process_group.mutex, 0) != 0) {
    mac_entity_release(entity);
    entity = 0;
  }
  if (entity) {
    entity->process_group.kill_on_close = kill_on_close;
  }
  ProcessGroup result = {(U64)entity};
  return result;
}

internal B32
process_group_add(ProcessGroup group, Process process)
{
  MAC_Entity *group_entity = (MAC_Entity *)group.u64[0];
  MAC_Entity *child_entity = (MAC_Entity *)process.u64[0];
  MAC_Entity *node         = group_entity && child_entity ? mac_entity_alloc(MAC_EntityKind_ProcessGroupNode) : 0;
  B32         result       = 0;
  if (node) {
    pthread_mutex_lock(&group_entity->process_group.mutex);
    pthread_mutex_lock(&child_entity->process.completion.mutex);
    // an ordinary inherited-group child cannot safely be regrouped after
    // exec. Nor can an already-reaped leader provide a stable PGID identity
    if (child_entity->process.owns_group && !child_entity->process.reaped) {
      child_entity->process.group_refs      += 1;
      child_entity->process.completion.refs += 1;
      node->process_group_node.process       = child_entity;
      node->process_group_node.next          = group_entity->process_group.first;
      group_entity->process_group.first      = node;
      result                                 = 1;
    }
    pthread_mutex_unlock(&child_entity->process.completion.mutex);
    pthread_mutex_unlock(&group_entity->process_group.mutex);
    if ( ! result) {
      mac_entity_release(node);
    }
  }
  return result;
}

internal void
process_group_close(ProcessGroup group)
{
  MAC_Entity *group_entity = (MAC_Entity *)group.u64[0];
  if (group_entity) {
    // signal before releasing any pins: completed leaders still identify the
    // groups containing their descendants; escaped setsid/setpgid descendants
    // remain outside this best-effort logical group implementation
    if (group_entity->process_group.kill_on_close) {
      for (MAC_Entity *node = group_entity->process_group.first; node != 0; node = node->process_group_node.next) {
        mac_process_signal(node->process_group_node.process, SIGKILL, 1);
      }
    }
    MAC_Entity *node = group_entity->process_group.first;
    while (node) {
      MAC_Entity *next = node->process_group_node.next;
      mac_process_group_ref_drop(node->process_group_node.process);
      mac_entity_release(node);
      node = next;
    }
    pthread_mutex_destroy(&group_entity->process_group.mutex);
    mac_entity_release(group_entity);
  }
}

////////////////////////////////
//~ System/Process Information and Entry Point

internal void
mac_system_init(void)
{
  SystemInfo *info = &mac_state.system_info;
  info->page_size              = (U64)getpagesize();
  info->allocation_granularity = info->page_size;

  int    cpus = 0;
  size_t size = sizeof(cpus);
  if (sysctlbyname("hw.logicalcpu", &cpus, &size, 0, 0) != 0 || cpus < 1) {
    cpus = 1;
  }
  info->logical_processor_count = (U32)cpus;

  size = sizeof(info->physical_memory_size);
  if (sysctlbyname("hw.memsize", &info->physical_memory_size, &size, 0, 0) != 0) {
    info->physical_memory_size = 0;
  }

  // there is no large-page allocation implementation in this backend
  info->large_page_size = 0;
  if (gethostname(mac_state.machine_name, sizeof(mac_state.machine_name) - 1) == 0) {
    info->machine_name = str8_cstring(mac_state.machine_name);
  }
}

internal SystemInfo *
get_system_info(void)
{
  pthread_once(&mac_system_once, mac_system_init);
  return &mac_state.system_info;
}

internal void
mac_process_init(void)
{
  get_system_info();

  Arena       *arena = mac_state.arena = arena_alloc();
  ProcessInfo *info  = &mac_state.process_info;
  info->pid                 = (U32)getpid();
  info->large_pages_allowed = 0;

  // query process start time
  mac_state.start_time_unix = now_time_unix();
  struct kinfo_proc proc      = {0};
  size_t            proc_size = sizeof(proc);
  int               mib[]     = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};
  if (sysctl(mib, 4, &proc, &proc_size, 0, 0) == 0 && proc_size == sizeof(proc)) {
    mac_state.start_time_unix = (U32)proc.kp_proc.p_starttime.tv_sec;
  }

  info->initial_path = get_current_path(arena);

  // find binary path
  {
    Temp scratch = scratch_begin(&arena, 1);

    uint32_t capacity = 0;
    _NSGetExecutablePath(0, &capacity);
    char *executable = push_array(scratch.arena, char, capacity);
    if (_NSGetExecutablePath(executable, &capacity) == 0) {
      info->binary_file_path = full_path_from_path(arena, str8_cstring(executable));
      info->binary_path      = str8_chop_last_slash(info->binary_file_path);
    }

    scratch_end(scratch);
  }

  // set up user paths to user folders
  {
    Temp scratch = scratch_begin(&arena, 1);

    char          *home            = getenv("HOME");
    struct passwd  user, *found    = 0;
    U64            user_buffer_max = 16384;
    char          *user_buffer     = push_array(scratch.arena, char, user_buffer_max);
    if ((home == 0 || home[0] == 0) && getpwuid_r(getuid(), &user, user_buffer, user_buffer_max, &found) == 0 && found) {
      home = found->pw_dir;
    }
    if (home && home[0]) {
      info->user_program_config_data_path = str8f(arena, "%s/Library/Application Support", home);
      info->user_program_cache_data_path  = str8f(arena, "%s/Library/Caches", home);
      info->user_program_logs_data_path   = str8f(arena, "%s/Library/Logs", home);
    }

    scratch_end(scratch);
  }

  // gather paths where possible load modules could be stored
  if (info->binary_path.size) {
    str8_list_push(arena, &info->module_load_paths, info->binary_path);
  }
  str8_list_push(arena, &info->module_load_paths, str8_lit("/usr/local/lib"));
  str8_list_push(arena, &info->module_load_paths, str8_lit("/usr/lib"));

  // copy environment
  char **environment = *_NSGetEnviron();
  for (U64 i = 0; environment && environment[i]; i += 1) {
    str8_list_push(arena, &info->environment, str8_copy(arena, str8_cstring(environment[i])));
  }
}

internal ProcessInfo *
get_process_info(void)
{
  pthread_once(&mac_process_once, mac_process_init);
  return &mac_state.process_info;
}

internal U32
get_process_start_time_unix(void)
{
  get_process_info();
  return mac_state.start_time_unix;
}

internal void
mac_base_init(void)
{
  get_system_info();
  get_process_info();
}

#if !BASE_NOENTRY
int
main(int argc, char **argv)
{
  TCTX *tctx = tctx_alloc();
  tctx_select(tctx);
  mac_base_init();
  main_thread_base_entry_point(argc, argv);
  tctx_release(tctx);
  return 0;
}
#endif // !BASE_NOENTRY
