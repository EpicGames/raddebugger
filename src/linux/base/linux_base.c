// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ rjf: Helpers

internal void
lnx_safe_call_sig_handler(int sig, siginfo_t *info, void *context)
{
  if(lnx_dispatch_memory_read_fault(sig, info, context)) { return; }

  LNX_SafeCallChain *chain = lnx_safe_call_chain;
  if(chain != 0 && chain->fail_handler != 0)
  {
    chain->fail_handler(chain->ptr);
  }
  abort();
}

////////////////////////////////
//~ rjf: @per_os_impl Debugger Attachment Checking

internal B32
debugger_is_attached(void)
{
  B32 result = 0;
  // TODO(rjf)
  return result;
}

////////////////////////////////
//~ rjf: @per_os_impl Platform GUID Functions

internal Guid
make_guid(void)
{
  Guid guid = {0};
  getrandom(guid.v, sizeof(guid.v), 0);
  guid.data3 &= 0x0fff;
  guid.data3 |= (4 << 12);
  guid.data4[0] &= 0x3f;
  guid.data4[0] |= 0x80;
  return guid;
}

////////////////////////////////
//~ rjf: @per_os_impl Platform Memory Allocation

//- rjf: basic

internal void
decommit_memory(void *ptr, U64 size)
{
  madvise(ptr, size, MADV_DONTNEED);
  mprotect(ptr, size, PROT_NONE);
}

//- rjf: large pages

internal void *
reserve_memory_large(U64 size)
{
  void *result = mmap(0, size, PROT_NONE, MAP_PRIVATE|MAP_ANONYMOUS|MAP_HUGETLB, -1, 0);
  if(result == MAP_FAILED)
  {
    result = 0;
  }
  return result;
}

internal B32
commit_memory_large(void *ptr, U64 size)
{
  mprotect(ptr, size, PROT_READ|PROT_WRITE);
  return 1;
}

////////////////////////////////
//~ rjf: @per_os_impl Shared Memory

internal SharedMemory
shared_memory_alloc(U64 size, String8 name)
{
  SharedMemory result = { max_U64 };

  if(size == 0 || size > max_S64) { return result; }

  int id;
  if(name.size == 0)
  {
    id = memfd_create("rad-shared-memory", MFD_CLOEXEC);
  }
  else
  {
    Temp scratch = scratch_begin(0, 0);
    String8 name_copy = push_str8_copy(scratch.arena, name);
    id = shm_open((char *)name_copy.str, O_RDWR|O_CREAT|O_CLOEXEC, 0666);
    scratch_end(scratch);
  }

  if(id >= 0)
  {
    if(ftruncate(id, size) == 0) { result.u64[0] = (U64)id; }
    else                         { close(id); }
  }

  return result;
}

internal SharedMemory
shared_memory_open(String8 name)
{
  Temp scratch = scratch_begin(0, 0);
  char        *name_cstr = (char *)push_str8_copy(scratch.arena, name).str;
  int          id        = shm_open(name_cstr, O_RDWR|O_CLOEXEC, 0);
  SharedMemory result    = {id >= 0 ? (U64)id : max_U64};
  scratch_end(scratch);
  return result;
}

internal void
shared_memory_close(SharedMemory handle)
{
  close((int)handle.u64[0]);
}

internal void *
shared_memory_view_open(SharedMemory handle, Rng1U64 range)
{
  int id = (int)handle.u64[0];
  void *base = mmap(0, dim_1u64(range), PROT_READ|PROT_WRITE, MAP_SHARED, id, range.min);
  if(base == MAP_FAILED)
  {
    base = 0;
  }
  return base;
}

internal void
shared_memory_view_close(SharedMemory handle, void *ptr, Rng1U64 range)
{
  munmap(ptr, dim_1u64(range));
}

////////////////////////////////
//~ rjf: @per_os_impl System Info

internal SystemInfo *
get_system_info(void)
{
  return &lnx_state.system_info;
}

////////////////////////////////
//~ rjf: @per_os_impl Current Thread Info

internal U32
tid(void)
{
  U32 result = gettid();
  return result;
}

internal void
set_platform_thread_name(String8 name)
{
  Temp scratch = scratch_begin(0, 0);
  String8 name_copy = str8_copy(scratch.arena, name);
  prctl(PR_SET_NAME, (char *)name_copy.str);
  scratch_end(scratch);
}

////////////////////////////////
//~ rjf: @per_os_impl Cross-Process Semaphores

internal Semaphore
semaphore_alloc(U32 initial_count, U32 max_count, String8 name)
{
  Temp scratch = scratch_begin(0, 0);
  Semaphore result = {0};
  if(name.size > 0)
  {
    for EachIndex(attempt_idx, 64)
    {
      String8 name_copy = str8_copy(scratch.arena, name);
      sem_t *s = sem_open((char *)name_copy.str, O_CREAT | O_EXCL, 0666, initial_count);
      if(s == SEM_FAILED)
      {
        s = sem_open((char *)name_copy.str, 0);
      }
      if(s != SEM_FAILED)
      {
        result.u64[0] = (U64)s;
        break;
      }
    }
  }
  else
  {
    sem_t *s = mmap(0, sizeof(*s), PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
    AssertAlways(s != MAP_FAILED);
    int err = sem_init(s, 0, initial_count);
    if(err == 0)
    {
      result.u64[0] = (U64)s;
    }
  }
  scratch_end(scratch);
  return result;
}

internal void
semaphore_release(Semaphore semaphore)
{
  int err = munmap((void*)semaphore.u64[0], sizeof(sem_t));
  AssertAlways(err == 0);
}

internal Semaphore
semaphore_open(String8 name)
{
  Semaphore result = {0};
  {
    Temp scratch = scratch_begin(0, 0);
    String8 name_copy = str8_copy(scratch.arena, name);
    sem_t *s = sem_open((char *)name_copy.str, 0);
    if(s != SEM_FAILED)
    {
      result.u64[0] = (U64)s;
    }
    scratch_end(scratch);
  }
  return result;
}

internal void
semaphore_close(Semaphore semaphore)
{
  if(semaphore.u64[0] != 0)
  {
    sem_t *s = (sem_t *)semaphore.u64[0];
    sem_close(s);
  }
}

internal B32
semaphore_take(Semaphore semaphore, U64 endt_us)
{
  int err = -1;
  if(semaphore.u64[0] != 0)
  {
    sem_t *s = (sem_t *)semaphore.u64[0];
    if(endt_us == max_U64)
    {
      err = LNX_RETRY_ON_EINTR(sem_wait(s));
    }
    else
    {
#if defined(__GLIBC__) && !__GLIBC_PREREQ(2, 30)
      U64 now = now_time_us();
      if(endt_us <= now)
      {
        err = LNX_RETRY_ON_EINTR(sem_trywait(s));
      }
      else
      {
        U64 delta_us = endt_us - now;
        struct timespec t = {0};
        clock_gettime(CLOCK_REALTIME, &t);
        U64 total_ns = (U64)t.tv_nsec + (delta_us % 1000000) * 1000;
        t.tv_sec  += (time_t)(delta_us / 1000000 + total_ns / 1000000000);
        t.tv_nsec  = (long)(total_ns % 1000000000);
        err = LNX_RETRY_ON_EINTR(sem_timedwait(s, &t));
      }
#else
      struct timespec t = { .tv_sec = endt_us / 1000000, .tv_nsec = (endt_us % 1000000) * 1000 };
      err = LNX_RETRY_ON_EINTR(sem_clockwait(s, CLOCK_MONOTONIC, &t));
#endif
    }
  }
  return err == 0;
}

internal void
semaphore_drop_count(Semaphore semaphore, U64 count)
{
  for EachIndex(i, count) {
    int err = -1;
    if(semaphore.u64[0] != 0)
    {
      err = LNX_RETRY_ON_EINTR(sem_post((sem_t*)*semaphore.u64));
      Assert(err == 0);
    }
  }
}

////////////////////////////////
//~ rjf: @per_os_impl Safe Calls

internal void
safe_call(ThreadEntryPointFunctionType *func, ThreadEntryPointFunctionType *fail_handler, void *ptr)
{
  // rjf: push handler to chain
  LNX_SafeCallChain chain = {0};
  SLLStackPush(lnx_safe_call_chain, &chain);
  chain.fail_handler = fail_handler;
  chain.ptr = ptr;

  // rjf: set up sig handler info
  struct sigaction new_act = {0};
  new_act.sa_sigaction = lnx_safe_call_sig_handler;
  new_act.sa_flags = SA_SIGINFO;
  int signals_to_handle[] =
  {
    SIGILL, SIGFPE, SIGSEGV, SIGBUS, SIGTRAP,
  };
  struct sigaction og_act[ArrayCount(signals_to_handle)] = {0};

  // rjf: attach handler info for all signals
  for(U32 i = 0; i < ArrayCount(signals_to_handle); i += 1)
  {
    sigaction(signals_to_handle[i], &new_act, &og_act[i]);
  }

  // rjf: call function
  func(ptr);

  // rjf: reset handler info for all signals
  for(U32 i = 0; i < ArrayCount(signals_to_handle); i += 1)
  {
    sigaction(signals_to_handle[i], &og_act[i], 0);
  }
  lnx_safe_call_chain = chain.next;
}

////////////////////////////////
//~ rjf: @per_os_impl Linux File / Memory Extensions

internal FilePair
file_pipe_make(B32 read_inherited, B32 write_inherited)
{
  FilePair result = {0};
  int fds[2] = {0};
  if(pipe2(fds, O_CLOEXEC) == 0)
  {
    if(read_inherited)  { fcntl(fds[0], F_SETFD, 0); }
    if(write_inherited) { fcntl(fds[1], F_SETFD, 0); }
    result.read  = posix_file_from_fd(fds[0]);
    result.write = posix_file_from_fd(fds[1]);
  }
  return result;
}

internal B32
memory_placeholders_supported(void)
{
#if ARCH_X64 || ARCH_X86
  return 1;
#else
  NotImplemented;
  return 0;
#endif
}

internal void *
reserve_memory_placeholders(U64 size, U64 block_size)
{
  Assert(size > 0);
  Assert(size == (size_t)size);
  Assert(block_size > 0);
  Assert((size % block_size) == 0);
  Assert((block_size % get_system_info()->page_size) == 0);
  return reserve_memory(size);
}

internal B32
release_memory_placeholders(void *ptr, U64 size, U64 block_size)
{
  return size && block_size && munmap(ptr, size) == 0;
}

internal B32
unmap_memory_preserve_placeholder(void *ptr, U64 size)
{
  Assert(ptr != 0);
  Assert(size > 0);
  Assert(size == (size_t)size);
  Assert((IntFromPtr(ptr) % get_system_info()->page_size) == 0);
  Assert((size % get_system_info()->page_size) == 0);
  return mmap(ptr, size, PROT_NONE, MAP_FIXED|MAP_PRIVATE|MAP_ANONYMOUS, -1, 0) == ptr;
}

internal void *
shared_memory_view_replace_placeholder(SharedMemory handle, void *ptr, Rng1U64 range, AccessFlags flags)
{
  Assert(range.max > range.min);
  Assert(range.max < max_S64);
  Assert(dim_1u64(range) == (size_t)dim_1u64(range));
  Assert((range.min % get_system_info()->page_size) == 0);
  Assert((range.max % get_system_info()->page_size) == 0);
  Assert((IntFromPtr(ptr) % get_system_info()->page_size) == 0);
  Assert((flags == AccessFlag_Read) || (flags == (AccessFlag_Read|AccessFlag_Write)));
  int   protection = flags == AccessFlag_Read ? PROT_READ : PROT_READ|PROT_WRITE;
  void *result     = mmap(ptr, dim_1u64(range), protection, MAP_FIXED|MAP_SHARED, (int)handle.u64[0], range.min);
  return result == MAP_FAILED ? 0 : result;
}

internal U64
get_available_commit_memory(void)
{
  long pages = sysconf(_SC_AVPHYS_PAGES);
  return pages > 0 ? (U64)pages*get_system_info()->page_size : get_system_info()->physical_memory_size;
}

internal B32
split_memory_placeholder(void *ptr, U64 size, U64 first_size)
{
  return first_size > 0 && first_size <= size;
}

internal B32
carve_memory_placeholder(void *ptr, U64 size)
{
  // MAP_FIXED replaces any sub-range of a reservation; nothing to carve
  return ptr != 0 && size > 0;
}

internal B32
coalesce_memory_placeholders(void *ptr, U64 size)
{
  return 1;
}

internal void *
file_map_view_replace_placeholder(FileMap map, void *ptr, Rng1U64 range)
{
  void *result = mmap(ptr, dim_1u64(range), PROT_READ, MAP_FIXED|MAP_PRIVATE, (int)map.u64[0], range.min);
  return result == MAP_FAILED ? 0 : result;
}

internal void
lnx_memory_fault_thread(void *unused)
{
  ThreadNameF("Memory Pager %u", (U32)IntFromPtr(unused));
  for(;;)
  {
    LNX_MemoryFaultRequest *request = 0;
    ssize_t count = LNX_RETRY_ON_EINTR(read(lnx_state.demand_memory.requests[0], &request, sizeof(request)));

    if(count == 0)               { break;    }
    if(count != sizeof(request)) { _exit(1); }
    if(request == 0)             { break;    }

    lnx_in_memory_fault_callback = 1;
    B32 handled = lnx_state.demand_memory.fault(request->address, lnx_state.demand_memory.user_data);
    lnx_in_memory_fault_callback = 0;

    U32 *completion = &request->result;
    ins_atomic_u32_eval_assign(completion, handled ? 2 : 1);
    syscall(SYS_futex, completion, FUTEX_WAKE_PRIVATE, 1, 0, 0, 0);
  }
}

internal B32
lnx_memory_fault_workers_stop(LNX_DemandMemory *memory)
{
  // Explicit stop records work even if a forked child still owns an inherited
  // pipe descriptor. EOF-based shutdown could otherwise wait for that child.
  LNX_MemoryFaultRequest *stop = 0;
  while(memory->stops_sent < memory->worker_count)
  {
    if(LNX_RETRY_ON_EINTR(write(memory->requests[1], &stop, sizeof(stop))) != sizeof(stop)) { return 0; }
    memory->stops_sent += 1;
  }
  while(memory->workers_joined < memory->worker_count)
  {
    if(!thread_join(memory->workers[memory->workers_joined], max_U64)) { return 0; }
    memory->workers_joined += 1;
  }
  close(memory->requests[0]);
  close(memory->requests[1]);
  MemoryZeroStruct(memory);
  return 1;
}

internal B32
lnx_dispatch_memory_read_fault(int sig, siginfo_t *info, void *context)
{
  LNX_DemandMemory *memory = &lnx_state.demand_memory;

#if ARCH_X64 || ARCH_X86
  if(sig != SIGSEGV || info == 0 || context == 0                   ||
     (info->si_code != SEGV_ACCERR && info->si_code != SEGV_MAPERR) ||
     lnx_in_memory_fault_callback                                   ||
     ins_atomic_u32_eval(&memory->active) == 0)
  {
    return 0;
  }

  ucontext_t *state = context;
  if((state->uc_mcontext.gregs[REG_TRAPNO] != X64_ExceptionCode_PF) ||
     (state->uc_mcontext.gregs[REG_ERR] & X64_PageFaultError_Write) ||
     (state->uc_mcontext.gregs[REG_ERR] & X64_PageFaultError_InstructionFetch) ||
     memory->owner_pid != getpid())
  {
    return 0;
  }

  int                     saved_errno = errno;
  LNX_MemoryFaultRequest  request     = { .address = info->si_addr };
  LNX_MemoryFaultRequest *ptr         = &request;
  ssize_t                 count       = LNX_RETRY_ON_EINTR(write(memory->requests[1], &ptr, sizeof(ptr)));
  if(count != sizeof(ptr))
  {
    errno = saved_errno;
    return 0;
  }

  // wait for the page fault handler to complete
  while(!ins_atomic_u32_eval(&request.result))
  {
    if(LNX_RETRY_ON_EINTR(syscall(SYS_futex, &request.result, FUTEX_WAIT_PRIVATE, 0, 0, 0, 0)) < 0 && errno != EAGAIN)
    {
      _exit(1);
    }
  }

  B32 handled = request.result == 2;
  errno = saved_errno;

  return handled;
#else
  NotImplemented;
  return 0;
#endif
}

internal B32
memory_read_fault_handler_set(MemoryReadFaultFunction *func, void *user_data)
{
  LNX_DemandMemory *memory = &lnx_state.demand_memory;
  if(func)
  {
    if(memory_placeholders_supported() == 0 || memory->worker_count || ins_atomic_u32_eval(&memory->active))
    {
      return 0;
    }
    if(pipe2(memory->requests, O_CLOEXEC) != 0)
    {
      return 0;
    }

    memory->fault     = func;
    memory->user_data = user_data;
    memory->owner_pid = getpid();
    // Independent pager workers must remain runnable when all application
    // workers are asleep in their SIGSEGV handlers. Fixed-size pointer writes
    // fit PIPE_BUF; workers each consume one complete request from the pipe.
    U32 worker_count = (U32)Clamp(2, get_system_info()->logical_processor_count, LNX_MEMORY_FAULT_WORKER_LIMIT);
    for(U32 i = 0; i < worker_count; i += 1)
    {
      Thread worker = thread_launch(lnx_memory_fault_thread, PtrFromInt((U64)i));
      if(MemoryIsZeroStruct(&worker))
      {
        // Drain and join already-launched workers on partial startup failure.
        lnx_memory_fault_workers_stop(memory);
        return 0;
      }
      memory->workers[memory->worker_count++] = worker;
    }

    ins_atomic_u32_eval_assign(&memory->active, 1);
  }
  else if(memory->worker_count)
  {
    if(memory->owner_pid != getpid() || lnx_in_memory_fault_callback)
    {
      return 0;
    }

    ins_atomic_u32_eval_assign(&memory->active, 0);
    return lnx_memory_fault_workers_stop(memory);
  }
  return 1;
}

internal B32
file_reserve_size(File file, U64 size)
{
  int status = fallocate(posix_fd_from_file(file), FALLOC_FL_KEEP_SIZE, 0, size);
  return status == 0;
}

internal B32
copy_file_path(String8 dst, String8 src)
{
  B32 result = 0;
  File src_h = file_open(AccessFlag_Read, src);
  File dst_h = file_open(AccessFlag_Write, dst);
  if(!file_match(src_h, file_zero()) &&
     !file_match(dst_h, file_zero()))
  {
    int src_fd = posix_fd_from_file(src_h);
    int dst_fd = posix_fd_from_file(dst_h);
    FileProperties src_props = properties_from_file(src_h);
    U64 size = src_props.size;
    U64 total_bytes_copied = 0;
    U64 bytes_left_to_copy = size;
    for(;bytes_left_to_copy > 0;)
    {
      off_t sendfile_off = total_bytes_copied;
      int send_result = sendfile(dst_fd, src_fd, &sendfile_off, bytes_left_to_copy);
      if(send_result <= 0)
      {
        break;
      }
      U64 bytes_copied = (U64)send_result;
      bytes_left_to_copy -= bytes_copied;
      total_bytes_copied += bytes_copied;
    }
    result = (total_bytes_copied == size);
  }
  file_close(src_h);
  file_close(dst_h);
  return result;
}

//- rjf: file maps

internal FileMap
file_map_open(AccessFlags flags, File file)
{
  FileMap map = {file.u64[0]};
  return map;
}

internal void
file_map_close(FileMap map)
{
  // NOTE(rjf): nothing to do; `map` handles are the same as `file` handles in
  // the linux implementation (on Windows they require separate handles)
}

internal void *
file_map_view_open(FileMap map, AccessFlags flags, Rng1U64 range)
{
  if(MemoryIsZeroStruct(&map)) { return 0; }
  int fd = (int)map.u64[0];
  int prot_flags = posix_prot_from_access_flags(flags);
  int map_flags = MAP_PRIVATE;
  void *base = mmap(0, dim_1u64(range), prot_flags, map_flags, fd, range.min);
  if(base == MAP_FAILED)
  {
    base = 0;
  }
  return base;
}

internal void
file_map_view_close(FileMap map, void *ptr, Rng1U64 range)
{
  munmap(ptr, dim_1u64(range));
}

////////////////////////////////
//~ rjf: @per_os_impl Process Info

internal ProcessInfo *
get_process_info(void)
{
  return &lnx_state.process_info;
}

internal U32
get_process_start_time_unix(void)
{
  Temp scratch = scratch_begin(0,0);
  U64 start_time = 0;
  pid_t pid = getpid();
  String8 path = str8f(scratch.arena, "/proc/%u", pid);
  struct stat st;
  int err = stat((char *)path.str, &st);
  if(err == 0)
  {
    start_time = st.st_mtime;
  }
  scratch_end(scratch);
  return (U32)start_time;
}

////////////////////////////////
//~ rjf: @per_os_impl Child Processes

internal Process
process_launch(ProcessLaunchParams *params)
{
  Process handle = {0};
  posix_spawn_file_actions_t file_actions = {0};
  int file_actions_init_code = posix_spawn_file_actions_init(&file_actions);
  if(file_actions_init_code == 0)
  {
    Temp scratch = scratch_begin(0, 0);
#if !defined(__GLIBC__) || __GLIBC_PREREQ(2, 29)
    if(params->path.size != 0)
    {
      int chdir_code = posix_spawn_file_actions_addchdir_np(&file_actions, (char *)push_cstr(scratch.arena, params->path).str);
      Assert(chdir_code == 0);
    }
#endif
    if(!file_match(params->stdout_file, file_zero()))
    {
      int stdout_code = posix_spawn_file_actions_adddup2(&file_actions, posix_fd_from_file(params->stdout_file), STDOUT_FILENO);
      Assert(stdout_code == 0);
    }
    if(!file_match(params->stderr_file, file_zero()))
    {
      int stderr_code = posix_spawn_file_actions_adddup2(&file_actions, posix_fd_from_file(params->stderr_file), STDERR_FILENO);
      Assert(stderr_code == 0);
    }
    if(!file_match(params->stdin_file, file_zero()))
    {
      int stdin_code = posix_spawn_file_actions_adddup2(&file_actions, posix_fd_from_file(params->stdin_file), STDIN_FILENO);
      Assert(stdin_code == 0);
    }
    File std_files[] = { params->stdout_file, params->stderr_file, params->stdin_file };
    for EachIndex(i, ArrayCount(std_files))
    {
      int fd = posix_fd_from_file(std_files[i]);
      B32 is_unique = !file_match(std_files[i], file_zero());
      for EachIndex(j, i) { is_unique &= !file_match(std_files[i], std_files[j]); }
      if(is_unique && fd > STDERR_FILENO)
      {
        int close_code = posix_spawn_file_actions_addclose(&file_actions, fd);
        Assert(close_code == 0);
      }
    }
    posix_spawnattr_t attr = {0};
    int attr_init_code = posix_spawnattr_init(&attr);
    if(attr_init_code == 0)
    {
      if(params->new_console || params->process_group.u64[0] != 0)
      {
        posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETPGROUP);
        posix_spawnattr_setpgroup(&attr, 0);
      }

      // package argv
      char **argv = push_array(scratch.arena, char *, params->cmd_line.node_count + 1);
      {
        argv[0] = (char *)push_cstr(scratch.arena, params->cmd_line.first->string).str;
        U64 arg_idx = 1;
        for EachNode(n, String8Node, params->cmd_line.first->next)
        {
          argv[arg_idx] = (char *)push_cstr(scratch.arena, n->string).str;
          arg_idx += 1;
        }
      }

      // package envp
      char **envp = 0;
      if(params->inherit_env)
      {
        envp = lnx_state.default_env;
      }
      else
      {
        envp = push_array(scratch.arena, char *, params->env.node_count + 2);
        U64 env_idx = 0;
        for EachNode(n, String8Node, params->cmd_line.first)
        {
          envp[env_idx] = (char *)n->string.str;
          env_idx += 1;
        }
      }

      // spawn process
      pid_t pid = 0;
#if defined(__GLIBC__) && !__GLIBC_PREREQ(2, 29)
      int saved_cwd_fd = -1;
      B32 chdir_ok = 1;
      if(params->path.size != 0)
      {
        saved_cwd_fd = open(".", O_RDONLY|O_DIRECTORY|O_CLOEXEC);
        if(saved_cwd_fd < 0 || chdir((char *)push_cstr(scratch.arena, params->path).str) != 0)
        {
          chdir_ok = 0;
        }
      }
      int spawn_code = chdir_ok ? posix_spawnp(&pid, argv[0], &file_actions, &attr, argv, envp) : -1;
      if(saved_cwd_fd >= 0)
      {
        int restore_err = fchdir(saved_cwd_fd);
        (void)restore_err;
        close(saved_cwd_fd);
      }
#else
      int spawn_code = posix_spawnp(&pid, argv[0], &file_actions, &attr, argv, envp);
#endif
      if(spawn_code == 0)
      {
        handle.u64[0] = (U64)pid;
        if(params->process_group.u64[0] != 0 && !process_group_add(params->process_group, handle))
        {
          kill(pid, SIGKILL);
          waitpid(pid, 0, 0);
          MemoryZeroStruct(&handle);
        }
      }

      // clean up attributes
      int attr_destroy_code = posix_spawnattr_destroy(&attr);
    }
    scratch_end(scratch);

    // clean up file actions
    int file_actions_destroy_code = posix_spawn_file_actions_destroy(&file_actions);
  }
  return handle;
}

internal U64
pid_from_process(Process process)
{
  U64 result = process.u64[0];
  return result;
}

internal B32
process_poll(Process process, U64 *exit_code_out)
{
  if(process_match(process, process_zero())) { return 0; }
  siginfo_t info = {0};
  B32 result = waitid(P_PID, (pid_t)process.u64[0], &info, WEXITED|WNOHANG|WNOWAIT) == 0 && info.si_pid != 0;
  if(result && exit_code_out != 0)
  {
    *exit_code_out = info.si_code == CLD_EXITED ? (U64)info.si_status : (U64)info.si_status + 128;
  }
  return result;
}

internal B32
process_is_active(Process process)
{
  B32 result = !process_match(process, process_zero()) &&
    !process_poll(process, 0) && kill((pid_t)process.u64[0], 0) == 0;
  return result;
}

internal B32
process_join(Process process, U64 endt_us, U64 *exit_code_out)
{
  B32 result = 0;

  pid_t pid = (pid_t)process.u64[0];
  for(;;)
  {
    int status = 0;
    pid_t wait_result = LNX_RETRY_ON_EINTR(waitpid(pid, &status, (endt_us == max_U64) ? 0 : WNOHANG));

    if((wait_result == pid) && (WIFEXITED(status) || WIFSIGNALED(status)))
    {
      result = 1;
      if(exit_code_out != 0)
      {
        if     (WIFEXITED(status))   { *exit_code_out = WEXITSTATUS(status); }
        else if(WIFSIGNALED(status)) { *exit_code_out = WTERMSIG(status) + 128; }
      }
      break;
    }

    if(wait_result == -1) { break; }
    if(endt_us == 0)      { break; }

    U64 now_us = now_time_us();
    if(now_us >= endt_us) { break; }

    U64 left_us  = endt_us - now_us;
    U64 sleep_us = Min(left_us, Thousand(1));
    usleep((useconds_t)sleep_us);
  }
  return result;
}

internal void
process_detach(Process process)
{
  // no need to close pid
}

internal B32
process_kill(Process process)
{
  int error_code = kill((pid_t)process.u64[0], SIGKILL);
  B32 is_killed = error_code == 0;
  return is_killed;
}

internal B32
process_send_ctrl_c(Process process)
{
  B32 result = !process_match(process, process_zero()) && kill((pid_t)process.u64[0], SIGINT) == 0;
  return result;
}

typedef struct LNX_ProcessGroup LNX_ProcessGroup;
struct LNX_ProcessGroup
{
  pid_t pid;
  B32 kill_on_close;
};

internal ProcessGroup
process_group_make(B32 kill_on_close)
{
  LNX_ProcessGroup *group = malloc(sizeof(*group));
  if(group != 0) { *group = (LNX_ProcessGroup){ .kill_on_close = kill_on_close }; }
  return (ProcessGroup){ .u64[0] = (U64)group };
}

internal B32
process_group_add(ProcessGroup group, Process process)
{
  LNX_ProcessGroup *lnx_group = (LNX_ProcessGroup *)group.u64[0];
  if(lnx_group == 0 || lnx_group->pid != 0 || process_match(process, process_zero())) { return 0; }
  lnx_group->pid = (pid_t)process.u64[0];
  return 1;
}

internal void
process_group_close(ProcessGroup group)
{
  LNX_ProcessGroup *lnx_group = (LNX_ProcessGroup *)group.u64[0];
  if(lnx_group != 0)
  {
    if(lnx_group->kill_on_close && lnx_group->pid != 0)
    {
      kill(-lnx_group->pid, SIGKILL);
    }
    free(lnx_group);
  }
}

////////////////////////////////
//~ rjf: Entry Point

internal void
lnx_signal_handler(int sig, siginfo_t *info, void *arg)
{
  // page fault handler
  if(lnx_dispatch_memory_read_fault(sig, info, arg)) { return; }

  // crash handler
  {
    local_persist volatile U32 first = 0;
    if (ins_atomic_u32_eval_cond_assign(&first, 1, 0) != 0)
    {
      for(;;)
      {
        sleep(UINT32_MAX);
      }
    }

    local_persist void *ips[4096];
    int ips_count = backtrace(ips, ArrayCount(ips));

    fprintf(stderr, "A fatal signal was received: %s (%d). The process is terminating.\n", strsignal(sig), sig);
    fprintf(stderr, "Create a new issue with this report at %s.\n\n", BUILD_ISSUES_LINK_STRING_LITERAL);
    fprintf(stderr, "Callstack:\n");
    for EachIndex(i, ips_count)
    {
      Dl_info info = {0};
      dladdr(ips[i], &info);

      char cmd[2048];
      snprintf(cmd, sizeof(cmd), "llvm-symbolizer --relative-address -f -e %s %lu", info.dli_fname, (unsigned long)ips[i] - (unsigned long)info.dli_fbase);
      FILE *f = popen(cmd, "r");
      if(f)
      {
        char func_name[256], file_name[256];
        if(fgets(func_name, sizeof(func_name), f) && fgets(file_name, sizeof(file_name), f))
        {
          String8 func = str8_cstring(func_name);
          if(func.size > 0) func.size -= 1;
          String8 module = str8_skip_last_slash(str8_cstring(info.dli_fname));
          String8 file   = str8_skip_last_slash(str8_cstring_capped(file_name, file_name + sizeof(file_name)));
          if(file.size > 0) file.size -= 1;

          B32 no_func = str8_match(func, str8_lit("??"), StringMatchFlag_RightSideSloppy);
          B32 no_file = str8_match(file, str8_lit("??"), StringMatchFlag_RightSideSloppy);
          if(no_func) { func = str8_zero(); }
          if(no_file) { file = str8_zero(); }

          fprintf(stderr, "%ld. [0x%016lx] %.*s%s%.*s %.*s\n", i+1, (unsigned long)ips[i], (int)module.size, module.str, (!no_func || !no_file) ? ", " : "", (int)func.size, func.str, (int)file.size, file.str);
        }
        pclose(f);
      }
      else
      {
        fprintf(stderr, "%ld. [0x%016lx] %s\n", i+1, (unsigned long)ips[i], info.dli_fname);
      }
    }
    fprintf(stderr, "\nVersion: %s%s\n\n", BUILD_VERSION_STRING_LITERAL, BUILD_GIT_HASH_STRING_LITERAL_APPEND);

    _exit(1);
  }
}

#if !BASE_NOENTRY
int
main(int argc, char **argv)
{
  // install signal handler for the crash call stacks
  {
    struct sigaction handler = { .sa_sigaction = lnx_signal_handler, .sa_flags = SA_SIGINFO, };
    sigfillset(&handler.sa_mask);
    sigaction(SIGILL, &handler, NULL);
    sigaction(SIGTRAP, &handler, NULL);
    sigaction(SIGABRT, &handler, NULL);
    sigaction(SIGFPE, &handler, NULL);
    sigaction(SIGBUS, &handler, NULL);
    sigaction(SIGSEGV, &handler, NULL);
    sigaction(SIGQUIT, &handler, NULL);
  }

  //- rjf: set up OS layer
  {
    //- rjf: get statically-allocated system/process info
    {
      U64 pages       = (U64)sysconf(_SC_PHYS_PAGES);
      U64 page_size   = (U64)sysconf(_SC_PAGESIZE);

      SystemInfo *info = &lnx_state.system_info;
      info->logical_processor_count = (U32)get_nprocs();
      info->page_size               = (U64)getpagesize();
      info->large_page_size         = MB(2);
      info->allocation_granularity  = info->page_size;
      info->physical_memory_size    = pages * page_size;
    }
    {
      ProcessInfo *info = &lnx_state.process_info;
      info->pid = (U32)getpid();
    }

    //- rjf: set up thread context
    TCTX *tctx = tctx_alloc();
    tctx_select(tctx);

    //- rjf: set up dynamically allocated state
    lnx_state.arena = arena_alloc();

    // cache default environment
    {
      U64 env_count = 0;
      for(; __environ[env_count] != 0; env_count += 1) {}

      char **default_env = push_array(lnx_state.arena, char *, env_count+1);
      for EachIndex(idx, env_count)
      {
        String8 entry = str8_copy(lnx_state.arena, str8_cstring(__environ[idx]));
        default_env[idx] = (char *)entry.str;
        str8_list_push(lnx_state.arena, &lnx_state.process_info.environment, entry);
      }
      default_env[env_count] = 0;

      lnx_state.default_env_count = env_count;
      lnx_state.default_env       = default_env;
    }

    //- rjf: grab dynamically allocated system info
    {
      Temp scratch = scratch_begin(0, 0);
      SystemInfo *info = &lnx_state.system_info;

      // rjf: get machine name
      B32 got_final_result = 0;
      U8 *buffer = 0;
      int size = 0;
      for(S64 cap = 4096, r = 0; r < 4; cap *= 2, r += 1)
      {
        scratch_end(scratch);
        buffer = push_array(scratch.arena, U8, cap);
        int gethostname_result = gethostname((char*)buffer, cap);
        size = cstring8_length(buffer);
        if(gethostname_result == 0 && size < cap)
        {
          got_final_result = 1;
          break;
        }
      }

      // rjf: save name to info
      if(got_final_result && size > 0)
      {
        info->machine_name.size = size;
        info->machine_name.str = push_array_no_zero(lnx_state.arena, U8, info->machine_name.size + 1);
        MemoryCopy(info->machine_name.str, buffer, info->machine_name.size);
        info->machine_name.str[info->machine_name.size] = 0;
      }

      scratch_end(scratch);
    }

    //- rjf: grab dynamically allocated process info
    {
      Temp scratch = scratch_begin(0, 0);
      ProcessInfo *info = &lnx_state.process_info;

      // rjf: grab binary path
      {
        // rjf: get self string
        B32 got_final_result = 0;
        U8 *buffer = 0;
        int size = 0;
        for(S64 cap = PATH_MAX, r = 0; r < 4; cap *= 2, r += 1)
        {
          scratch_end(scratch);
          buffer = push_array_no_zero(scratch.arena, U8, cap);
          size = readlink("/proc/self/exe", (char*)buffer, cap);
          if(size < cap)
          {
            got_final_result = 1;
            break;
          }
        }

        // rjf: save
        if(got_final_result && size > 0)
        {
          String8 full_name = str8(buffer, size);
          info->binary_file_path = push_str8_copy(lnx_state.arena, full_name);
          info->binary_path = str8_chop_last_slash(info->binary_file_path);
        }
      }

      // rjf: grab initial directory
      {
        info->initial_path = get_current_path(lnx_state.arena);
      }

      // rjf: grab program/user data paths
      {
        char *home = getenv("HOME");
        char *xdg_config_home = getenv("XDG_CONFIG_HOME");
        char *xdg_cache_home = getenv("XDG_CACHE_HOME");
        char *xdg_state_home = getenv("XDG_STATE_HOME");
        if(xdg_config_home != 0)
        {
          info->user_program_config_data_path = str8_cstring(xdg_config_home);
        }
        else
        {
          info->user_program_config_data_path = str8f(lnx_state.arena, "%s/.config", home);
        }
        if(xdg_cache_home != 0)
        {
          info->user_program_cache_data_path = str8_cstring(xdg_cache_home);
        }
        else
        {
          info->user_program_cache_data_path = str8f(lnx_state.arena, "%s/.cache", home);
        }
        if(xdg_state_home != 0)
        {
          info->user_program_logs_data_path = str8_cstring(xdg_state_home);
        }
        else
        {
          info->user_program_logs_data_path = str8f(lnx_state.arena, "%s/.local/state", home);
        }
      }

      scratch_end(scratch);
    }
  }

  //- rjf: call into "real" entry point
  main_thread_base_entry_point(argc, argv);
}
#endif // !BASE_NOENTRY
