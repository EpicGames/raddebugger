// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ Entities

internal POSIX_Entity *
posix_entity_alloc(POSIX_EntityKind kind)
{
  POSIX_Entity *entity = 0;
  pthread_mutex_lock(&posix_state.entity_mutex);
  if (posix_state.entity_arena == 0) {
    posix_state.entity_arena = arena_alloc();
  }
  entity = posix_state.entity_free;
  if (entity) {
    SLLStackPop(posix_state.entity_free);
  } else {
    entity = push_array_no_zero(posix_state.entity_arena, POSIX_Entity, 1);
  }
  MemoryZeroStruct(entity);
  entity->kind = kind;
  pthread_mutex_unlock(&posix_state.entity_mutex);
  return entity;
}

internal void
posix_entity_release(POSIX_Entity *entity)
{
  if (entity) {
    entity->kind = POSIX_EntityKind_Null;
    pthread_mutex_lock(&posix_state.entity_mutex);
    SLLStackPush(posix_state.entity_free, entity);
    pthread_mutex_unlock(&posix_state.entity_mutex);
  }
}

////////////////////////////////
//~ File Descriptor Encoding

internal int
posix_fd_from_file(File file)
{
#if OS_MAC
  return file.u64[0] ? (int)(file.u64[0] - 1) : -1;
#else
  return file.u64[0] ? (int)file.u64[0] : -1;
#endif
}

internal File
posix_file_from_fd(int fd)
{
  File result = {0};
  if (fd >= 0) {
#if OS_MAC
    result.u64[0] = (U64)fd + 1;
#else
    result.u64[0] = (U64)fd;
#endif
  }
  return result;
}

////////////////////////////////
//~ Time & Stat Helpers

internal DateTime
posix_date_time_from_tm(tm value, long nsec)
{
  DateTime result  = {0};
  result.year      = value.tm_year + 1900;
  result.mon       = value.tm_mon;
  result.day       = value.tm_mday - 1;
  result.wday      = value.tm_wday;
  result.hour      = value.tm_hour;
  result.min       = value.tm_min;
  result.sec       = value.tm_sec;
  result.msec      = nsec / 1000000;
  result.micro_sec = (nsec / 1000) % 1000;
  return result;
}

internal tm
posix_tm_from_date_time(DateTime value)
{
  tm result      = {0};
  result.tm_year = (int)value.year - 1900;
  result.tm_mon  = value.mon;
  result.tm_mday = value.day + 1;
  result.tm_hour = value.hour;
  result.tm_min  = value.min;
  result.tm_sec  = value.sec;
  result.tm_isdst = -1;
  return result;
}

internal timespec
posix_timespec_from_date_time(DateTime value)
{
  tm       parts  = posix_tm_from_date_time(value);
  timespec result = {0};
  result.tv_sec   = timegm(&parts);
  result.tv_nsec  = value.msec * 1000000L + value.micro_sec * 1000L;
  return result;
}

internal DenseTime
posix_dense_time_from_timespec(timespec value)
{
  tm parts = {0};
  gmtime_r(&value.tv_sec, &parts);
  return dense_time_from_date_time(posix_date_time_from_tm(parts, value.tv_nsec));
}

internal FileProperties
posix_file_properties_from_stat(struct stat *st)
{
  FileProperties result = {0};
  result.size = st->st_size;
#if OS_MAC
  result.created  = posix_dense_time_from_timespec(st->st_birthtimespec);
  result.modified = posix_dense_time_from_timespec(st->st_mtimespec);
#else
  result.created  = posix_dense_time_from_timespec(st->st_ctim);
  result.modified = posix_dense_time_from_timespec(st->st_mtim);
#endif
  if (S_ISDIR(st->st_mode)) {
    result.flags |= FilePropertyFlag_IsFolder;
  }
  return result;
}

internal B32
posix_stat_path(String8 path, struct stat *st)
{
  Temp scratch = scratch_begin(0, 0);
  String8 path_copy = str8_copy(scratch.arena, path);
  B32     result    = stat((char *)path_copy.str, st) == 0;
  scratch_end(scratch);
  return result;
}

internal int
posix_prot_from_access_flags(AccessFlags flags)
{
  int result = 0;
  if (flags & AccessFlag_Read)    { result |= PROT_READ;  }
  if (flags & AccessFlag_Write)   { result |= PROT_WRITE; }
  if (flags & AccessFlag_Execute) { result |= PROT_EXEC;  }
  return result;
}

////////////////////////////////
//~ Synchronization Helpers

internal int
posix_cond_wait(pthread_cond_t *cv, pthread_mutex_t *mutex, U64 endt_us)
{
  int result = 0;
  if (endt_us == max_U64) {
    result = pthread_cond_wait(cv, mutex);
  } else {
#if OS_MAC
    U64 now = now_time_us();
    if (now >= endt_us) {
      result = ETIMEDOUT;
    } else {
      U64      left     = endt_us - now;
      timespec relative = {(time_t)(left / 1000000), (long)(left % 1000000) * 1000};
      result = pthread_cond_timedwait_relative_np(cv, mutex, &relative);
    }
#else
    timespec deadline = {(time_t)(endt_us / 1000000), (long)(endt_us % 1000000) * 1000};
    result = pthread_cond_timedwait(cv, mutex, &deadline);
#endif
  }
  return result;
}

internal B32
posix_mutex_cond_init(pthread_mutex_t *mutex, pthread_cond_t *cv)
{
  B32 result = pthread_mutex_init(mutex, 0) == 0;
  if (result) {
#if OS_MAC
    if (pthread_cond_init(cv, 0) != 0) {
      pthread_mutex_destroy(mutex);
      result = 0;
    }
#else
    pthread_condattr_t attr;
    B32 cond_ok = 0;
    if (pthread_condattr_init(&attr) == 0) {
      cond_ok = (pthread_condattr_setclock(&attr, CLOCK_MONOTONIC) == 0 &&
                 pthread_cond_init(cv, &attr) == 0);
      pthread_condattr_destroy(&attr);
    }
    if ( ! cond_ok) {
      pthread_mutex_destroy(mutex);
      result = 0;
    }
#endif
  }
  return result;
}

internal B32
posix_completion_init(POSIX_Completion *completion)
{
  B32 result = posix_mutex_cond_init(&completion->mutex, &completion->cv);
  completion->refs = 2; // caller and worker
  return result;
}

internal B32
posix_completion_release(POSIX_Completion *completion)
{
  pthread_mutex_lock(&completion->mutex);
  B32 destroy = (--completion->refs == 0);
  pthread_mutex_unlock(&completion->mutex);
  if (destroy) {
    pthread_cond_destroy(&completion->cv);
    pthread_mutex_destroy(&completion->mutex);
  }
  return destroy;
}

internal B32
posix_completion_wait(POSIX_Completion *completion, U64 endt_us)
{
  pthread_mutex_lock(&completion->mutex);
  while ( ! completion->done) {
    if (posix_cond_wait(&completion->cv, &completion->mutex, endt_us) != 0) {
      break;
    }
  }
  B32 result = completion->done;
  pthread_mutex_unlock(&completion->mutex);
  return result;
}

internal B32
posix_detached_launch(void *(*entry)(void *), void *ptr)
{
  pthread_attr_t attr;
  B32            result = 0;
  if (pthread_attr_init(&attr) == 0) {
    pthread_t thread;
    result = (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED) == 0 &&
              pthread_create(&thread, &attr, entry, ptr) == 0);
    pthread_attr_destroy(&attr);
  }
  return result;
}

////////////////////////////////
//~ Time

internal U64
now_time_us(void)
{
  timespec value = {0};
  clock_gettime(CLOCK_MONOTONIC, &value);
  return (U64)value.tv_sec * 1000000 + value.tv_nsec / 1000;
}

internal U32
now_time_unix(void)
{
  return (U32)time(0);
}

internal DateTime
now_time_universal(void)
{
  timespec value = {0};
  tm       parts = {0};
  clock_gettime(CLOCK_REALTIME, &value);
  gmtime_r(&value.tv_sec, &parts);
  return posix_date_time_from_tm(parts, value.tv_nsec);
}

internal DateTime
universal_from_local_time(DateTime *dt)
{
  tm     parts = posix_tm_from_date_time(*dt);
  time_t value = mktime(&parts);
  gmtime_r(&value, &parts);
  return posix_date_time_from_tm(parts, dt->msec * 1000000L + dt->micro_sec * 1000L);
}

internal DateTime
local_from_universal_time(DateTime *dt)
{
  tm     parts = posix_tm_from_date_time(*dt);
  time_t value = timegm(&parts);
  localtime_r(&value, &parts);
  return posix_date_time_from_tm(parts, dt->msec * 1000000L + dt->micro_sec * 1000L);
}

internal void
sleep_ms(U32 ms)
{
  timespec left = {ms / 1000, (long)(ms % 1000) * 1000000};
  while (nanosleep(&left, &left) != 0 && errno == EINTR) {}
}

////////////////////////////////
//~ Memory

internal void *
reserve_memory(U64 size)
{
  void *result = mmap(0, size, PROT_NONE, MAP_PRIVATE|MAP_ANON, -1, 0);
  if (result == MAP_FAILED) {
    result = 0;
  }
  return result;
}

internal B32
commit_memory(void *ptr, U64 size)
{
  return mprotect(ptr, size, PROT_READ|PROT_WRITE) == 0;
}

internal void
release_memory(void *ptr, U64 size)
{
  munmap(ptr, size);
}

internal void
prefetch_memory_ranges(U64 count, Rng1U64 *ranges)
{
  U64 page = get_system_info()->page_size;
  for EachIndex(i, count) {
    U64 min = AlignDownPow2(ranges[i].min, page);
    U64 max = AlignPow2(ranges[i].max, page);
    if (max > min) {
      madvise(PtrFromInt(min), max - min, MADV_WILLNEED);
    }
  }
}

////////////////////////////////
//~ Threads & Synchronization

internal void
posix_thread_release(POSIX_Entity *entity)
{
  if (posix_completion_release(&entity->thread.completion)) {
    posix_entity_release(entity);
  }
}

internal void
posix_thread_complete(void *ptr)
{
  POSIX_Entity *entity = ptr;
  pthread_mutex_lock(&entity->thread.completion.mutex);
  entity->thread.completion.done = 1;
  pthread_cond_broadcast(&entity->thread.completion.cv);
  pthread_mutex_unlock(&entity->thread.completion.mutex);
  posix_thread_release(entity);
}

internal void *
posix_thread_entry(void *ptr)
{
  POSIX_Entity *entity = ptr;
  pthread_cleanup_push(posix_thread_complete, entity);
  supplement_thread_base_entry_point(entity->thread.func, entity->thread.ptr);
  pthread_cleanup_pop(1);
  return 0;
}

internal Thread
thread_launch(ThreadEntryPointFunctionType *f, void *p)
{
  POSIX_Entity *entity = posix_entity_alloc(POSIX_EntityKind_Thread);
  if ( ! posix_completion_init(&entity->thread.completion)) {
    posix_entity_release(entity);
    entity = 0;
  } else {
    entity->thread.func = f;
    entity->thread.ptr  = p;
    if ( ! posix_detached_launch(posix_thread_entry, entity)) {
      posix_thread_release(entity);
      posix_thread_release(entity);
      entity = 0;
    }
  }
  Thread result = {(U64)entity};
  return result;
}

internal B32
thread_join(Thread thread, U64 endt_us)
{
  POSIX_Entity *entity = (POSIX_Entity *)thread.u64[0];
  B32           result = entity && posix_completion_wait(&entity->thread.completion, endt_us);
  if (result) {
    posix_thread_release(entity);
  }
  return result;
}

internal void
thread_detach(Thread thread)
{
  POSIX_Entity *entity = (POSIX_Entity *)thread.u64[0];
  if (entity) {
    posix_thread_release(entity);
  }
}

internal Mutex
mutex_alloc(void)
{
  POSIX_Entity       *entity = posix_entity_alloc(POSIX_EntityKind_Mutex);
  pthread_mutexattr_t attr;
  B32 ok = 0;
  if (pthread_mutexattr_init(&attr) == 0) {
    ok = (pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE) == 0 &&
          pthread_mutex_init(&entity->mutex, &attr) == 0);
    pthread_mutexattr_destroy(&attr);
  }
  if ( ! ok) {
    posix_entity_release(entity);
    entity = 0;
  }
  Mutex result = {(U64)entity};
  return result;
}

internal void
mutex_release(Mutex mutex)
{
  POSIX_Entity *entity = (POSIX_Entity *)mutex.u64[0];
  if (entity) {
    pthread_mutex_destroy(&entity->mutex);
    posix_entity_release(entity);
  }
}

internal void
mutex_take(Mutex mutex)
{
  POSIX_Entity *entity = (POSIX_Entity *)mutex.u64[0];
  if (entity) {
    pthread_mutex_lock(&entity->mutex);
  }
}

internal void
mutex_drop(Mutex mutex)
{
  POSIX_Entity *entity = (POSIX_Entity *)mutex.u64[0];
  if (entity) {
    pthread_mutex_unlock(&entity->mutex);
  }
}

internal RWMutex
rw_mutex_alloc(void)
{
  POSIX_Entity *entity = posix_entity_alloc(POSIX_EntityKind_RWMutex);
  if (pthread_rwlock_init(&entity->rwmutex, 0) != 0) {
    posix_entity_release(entity);
    entity = 0;
  }
  RWMutex result = {(U64)entity};
  return result;
}

internal void
rw_mutex_release(RWMutex mutex)
{
  POSIX_Entity *entity = (POSIX_Entity *)mutex.u64[0];
  if (entity) {
    pthread_rwlock_destroy(&entity->rwmutex);
    posix_entity_release(entity);
  }
}

internal void
rw_mutex_take(RWMutex mutex, B32 write_mode)
{
  POSIX_Entity *entity = (POSIX_Entity *)mutex.u64[0];
  if (entity) {
    if (write_mode) { pthread_rwlock_wrlock(&entity->rwmutex); }
    else            { pthread_rwlock_rdlock(&entity->rwmutex); }
  }
}

internal void
rw_mutex_drop(RWMutex mutex, B32 write_mode)
{
  POSIX_Entity *entity = (POSIX_Entity *)mutex.u64[0];
  if (entity) {
    pthread_rwlock_unlock(&entity->rwmutex);
  }
}

internal CondVar
cond_var_alloc(void)
{
  POSIX_Entity *entity = posix_entity_alloc(POSIX_EntityKind_CondVar);
  if ( ! posix_mutex_cond_init(&entity->cv.mutex, &entity->cv.cv)) {
    posix_entity_release(entity);
    entity = 0;
  }
  CondVar result = {(U64)entity};
  return result;
}

internal void
cond_var_release(CondVar cv)
{
  POSIX_Entity *entity = (POSIX_Entity *)cv.u64[0];
  if (entity) {
    pthread_cond_destroy(&entity->cv.cv);
    pthread_mutex_destroy(&entity->cv.mutex);
    posix_entity_release(entity);
  }
}

internal B32
cond_var_wait(CondVar cv, Mutex mutex, U64 endt_us)
{
  POSIX_Entity *entity = (POSIX_Entity *)cv.u64[0];
  B32           result = 0;
  if (entity && mutex.u64[0]) {
    pthread_mutex_lock(&entity->cv.mutex);
    mutex_drop(mutex);
    result = posix_cond_wait(&entity->cv.cv, &entity->cv.mutex, endt_us) == 0;
    pthread_mutex_unlock(&entity->cv.mutex);
    mutex_take(mutex);
  }
  return result;
}

internal B32
cond_var_wait_rw(CondVar cv, RWMutex mutex_rw, B32 write_mode, U64 endt_us)
{
  POSIX_Entity *entity = (POSIX_Entity *)cv.u64[0];
  B32           result = 0;
  if (entity && mutex_rw.u64[0]) {
    pthread_mutex_lock(&entity->cv.mutex);
    rw_mutex_drop(mutex_rw, write_mode);
    result = posix_cond_wait(&entity->cv.cv, &entity->cv.mutex, endt_us) == 0;
    pthread_mutex_unlock(&entity->cv.mutex);
    rw_mutex_take(mutex_rw, write_mode);
  }
  return result;
}

internal void
cond_var_signal(CondVar cv)
{
  POSIX_Entity *entity = (POSIX_Entity *)cv.u64[0];
  if (entity) {
    pthread_mutex_lock(&entity->cv.mutex);
    pthread_cond_signal(&entity->cv.cv);
    pthread_mutex_unlock(&entity->cv.mutex);
  }
}

internal void
cond_var_broadcast(CondVar cv)
{
  POSIX_Entity *entity = (POSIX_Entity *)cv.u64[0];
  if (entity) {
    pthread_mutex_lock(&entity->cv.mutex);
    pthread_cond_broadcast(&entity->cv.cv);
    pthread_mutex_unlock(&entity->cv.mutex);
  }
}

internal Barrier
barrier_alloc(U64 count)
{
  POSIX_Entity *entity = count ? posix_entity_alloc(POSIX_EntityKind_Barrier) : 0;
  if (entity && !posix_mutex_cond_init(&entity->barrier.mutex, &entity->barrier.cv)) {
    posix_entity_release(entity);
    entity = 0;
  }
  if (entity) {
    entity->barrier.count = count;
  }
  Barrier result = {(U64)entity};
  return result;
}

internal void
barrier_release(Barrier barrier)
{
  POSIX_Entity *entity = (POSIX_Entity *)barrier.u64[0];
  if (entity) {
    pthread_cond_destroy(&entity->barrier.cv);
    pthread_mutex_destroy(&entity->barrier.mutex);
    posix_entity_release(entity);
  }
}

internal void
barrier_wait(Barrier barrier)
{
  POSIX_Entity *entity = (POSIX_Entity *)barrier.u64[0];
  if (entity) {
    pthread_mutex_lock(&entity->barrier.mutex);
    U64 generation = entity->barrier.generation;
    entity->barrier.arrived += 1;
    if (entity->barrier.arrived == entity->barrier.count) {
      entity->barrier.arrived = 0;
      entity->barrier.generation += 1;
      pthread_cond_broadcast(&entity->barrier.cv);
    } else {
      while (generation == entity->barrier.generation) {
        pthread_cond_wait(&entity->barrier.cv, &entity->barrier.mutex);
      }
    }
    pthread_mutex_unlock(&entity->barrier.mutex);
  }
}

////////////////////////////////
//~ Files & Paths

internal File
file_open(AccessFlags flags, String8 path)
{
  Temp scratch = scratch_begin(0, 0);

  String8 path_copy = str8_copy(scratch.arena, path);
  B32     write     = (flags & (AccessFlag_Write|AccessFlag_Append)) != 0;
  int     mode      = write ? ((flags & AccessFlag_Read) ? O_RDWR : O_WRONLY) : O_RDONLY;

  if ( ! (flags & AccessFlag_Inherited)) { mode |= O_CLOEXEC; }
  if (write)                             { mode |= O_CREAT;   }

  if      (flags & AccessFlag_CreateNew)               { mode |= O_CREAT|O_EXCL; }
  else if (write && ! (flags & AccessFlag_Append))     { mode |= O_TRUNC;        }

  if (flags & AccessFlag_Append) { mode |= O_APPEND; }

  int  fd     = POSIX_RETRY_ON_EINTR(open((char *)path_copy.str, mode, 0666));
  File result = posix_file_from_fd(fd);

  scratch_end(scratch);
  return result;
}

internal void
file_close(File file)
{
  int fd = posix_fd_from_file(file);
  if (fd >= 0) {
    close(fd);
  }
}

internal U64
file_pipe_read(File file, void *out_data, U64 size)
{
  int     fd    = posix_fd_from_file(file);
  ssize_t count = fd >= 0 ? POSIX_RETRY_ON_EINTR(read(fd, out_data, Min(size, (U64)INT_MAX))) : -1;
  return count > 0 ? (U64)count : 0;
}

internal U64
file_pipe_write(File file, void *data, U64 size)
{
  int fd     = posix_fd_from_file(file);
  U64 result = 0;
  if (fd >= 0) {
    while (result < size) {
      ssize_t count = write(fd, (U8 *)data + result, Min(size - result, (U64)INT_MAX));
      if      (count > 0)                    { result += count; }
      else if (count == 0 || errno != EINTR) { break;           }
    }
  }
  return result;
}

internal U64
file_pipe_bytes_available(File file)
{
  int fd    = posix_fd_from_file(file);
  int count = 0;
  B32 ok    = fd >= 0 && ioctl(fd, FIONREAD, &count) == 0;
  return ok && count > 0 ? (U64)count : 0;
}

internal B32
file_pipe_is_end(File file)
{
  int           fd         = posix_fd_from_file(file);
  struct pollfd descriptor = {fd, POLLIN|POLLHUP, 0};
  int           code       = fd >= 0 ? POSIX_RETRY_ON_EINTR(poll(&descriptor, 1, 0)) : -1;
  return code > 0 && (descriptor.revents & (POLLHUP|POLLERR|POLLNVAL)) != 0;
}

internal U64
posix_file_io(File file, Rng1U64 range, void *data, B32 write_mode)
{
  int fd     = posix_fd_from_file(file);
  U64 result = 0;
  if (fd >= 0 && range.max >= range.min && range.max <= max_S64) {
    U64 size = range.max - range.min;
    while (result < size) {
      size_t  chunk  = (size_t)Min(size - result, (U64)INT_MAX);
      off_t   offset = (off_t)(range.min + result);
      ssize_t count  = write_mode ? pwrite(fd, (U8 *)data + result, chunk, offset)
                                  : pread(fd, (U8 *)data + result, chunk, offset);
      if      (count > 0)                    { result += count; }
      else if (count == 0 || errno != EINTR) { break;           }
    }
  }
  return result;
}

internal U64
file_read(File file, Rng1U64 rng, void *out_data)
{
  return posix_file_io(file, rng, out_data, 0);
}

internal U64
file_write(File file, Rng1U64 rng, void *data)
{
  return posix_file_io(file, rng, data, 1);
}

internal B32
file_set_times(File file, DateTime time)
{
  int      fd       = posix_fd_from_file(file);
  timespec value    = posix_timespec_from_date_time(time);
  timespec times[2] = {value, value};
  return fd >= 0 && futimens(fd, times) == 0;
}

internal FileProperties
properties_from_file(File file)
{
  int            fd     = posix_fd_from_file(file);
  struct stat    st     = {0};
  FileProperties result = {0};
  if (fd >= 0 && fstat(fd, &st) == 0) {
    result = posix_file_properties_from_stat(&st);
  }
  return result;
}

internal FileID
id_from_file(File file)
{
  int         fd     = posix_fd_from_file(file);
  struct stat st     = {0};
  FileID      result = {0};
  if (fd >= 0 && fstat(fd, &st) == 0) {
    result.v[0] = (U64)st.st_dev;
    result.v[1] = (U64)st.st_ino;
  }
  return result;
}

internal B32
file_set_size(File file, U64 size)
{
  int fd = posix_fd_from_file(file);
  return fd >= 0 && size <= max_S64 && ftruncate(fd, (off_t)size) == 0;
}

internal B32
file_flush(File file)
{
  int fd   = posix_fd_from_file(file);
  int code = fd >= 0 ? POSIX_RETRY_ON_EINTR(fsync(fd)) : -1;
  return code == 0;
}

internal B32
delete_file_at_path(String8 path)
{
  Temp scratch = scratch_begin(0, 0);
  String8 path_copy = str8_copy(scratch.arena, path);
  B32     result    = remove((char *)path_copy.str) == 0;
  scratch_end(scratch);
  return result;
}

internal B32
replace_file_path(String8 dst, String8 src)
{
  Temp scratch = scratch_begin(0, 0);
  String8 to     = str8_copy(scratch.arena, dst);
  String8 from   = str8_copy(scratch.arena, src);
  B32     result = rename((char *)from.str, (char *)to.str) == 0;
  scratch_end(scratch);
  return result;
}

internal B32
move_file_path(String8 dst, String8 src)
{
  return replace_file_path(dst, src);
}

internal String8
get_current_path(Arena *arena)
{
  char   *path   = getcwd(0, 0);
  String8 result = {0};
  if (path) {
    result = str8_copy(arena, str8_cstring(path));
  }
  free(path);
  return result;
}

internal String8
full_path_from_path(Arena *arena, String8 path)
{
  Temp scratch = scratch_begin(&arena, 1);

  String8  path_copy = str8_copy(scratch.arena, path);
  char    *resolved  = realpath((char *)path_copy.str, 0);
  String8  result    = {0};
  if (resolved) {
    result = str8_copy(arena, str8_cstring(resolved));
  } else {
    // Resolve the longest existing prefix, then normalize the missing suffix.
    // This also works for new output files and respects existing symlink dirs.
    String8 absolute = path;
    if (path.size == 0 || path.str[0] != '/') {
      String8 cwd = get_current_path(scratch.arena);
      if (cwd.size) {
        absolute = str8f(scratch.arena, "%S/%S", cwd, path);
      }
    }

    String8  prefix_copy = str8_copy(scratch.arena, absolute);
    char    *prefix      = (char *)prefix_copy.str;
    U64      cut         = absolute.size;
    if (absolute.size && absolute.str[0] == '/') {
      while (cut > 0 && resolved == 0) {
        prefix[cut] = 0;
        resolved = realpath(prefix, 0);
        if ( ! resolved) {
          while (cut > 0 && absolute.str[cut - 1] != '/') {
            cut -= 1;
          }
          if (cut > 1) {
            cut -= 1;
          } else if (cut == 1) {
            prefix[1] = 0;
            resolved  = realpath(prefix, 0);
            cut       = 1;
            break;
          }
        }
      }

      String8  joined = resolved ? str8f(scratch.arena, "%s/%S", resolved, str8(absolute.str + cut, absolute.size - cut)) : absolute;
      U8      *out    = push_array(arena, U8, joined.size + 2);
      U64      used   = 1;
      out[0] = '/';
      for (U64 i = 0; i < joined.size;) {
        while (i < joined.size && joined.str[i] == '/') {
          i += 1;
        }

        U64 start = i;
        while (i < joined.size && joined.str[i] != '/') {
          i += 1;
        }

        U64 length = i - start;
        if (length == 0 || (length == 1 && joined.str[start] == '.')) {
          continue;
        }

        if (length == 2 && joined.str[start] == '.' && joined.str[start + 1] == '.') {
          while (used > 1 && out[used - 1] != '/') {
            used -= 1;
          }
          if (used > 1) {
            used -= 1;
          }
        } else {
          if (used > 1) {
            out[used++] = '/';
          }
          memcpy(out + used, joined.str + start, length);
          used += length;
        }
      }

      out[used] = 0;
      result = str8(out, used);
    }
  }
  free(resolved);

  scratch_end(scratch);
  return result;
}

internal B32
file_path_exists(String8 path)
{
  struct stat st;
  return posix_stat_path(path, &st);
}

internal B32
folder_path_exists(String8 path)
{
  struct stat st;
  return posix_stat_path(path, &st) && S_ISDIR(st.st_mode);
}

internal FileProperties
properties_from_file_path(String8 path)
{
  struct stat    st;
  FileProperties result = {0};
  if (posix_stat_path(path, &st)) {
    result = posix_file_properties_from_stat(&st);
  }
  return result;
}

internal B32
make_directory(String8 path)
{
  Temp scratch = scratch_begin(0, 0);
  String8 path_copy = str8_copy(scratch.arena, path);
  B32     result    = mkdir((char *)path_copy.str, 0777) == 0;
  if ( ! result && errno == EEXIST) {
    result = folder_path_exists(path);
  }
  scratch_end(scratch);
  return result;
}

internal FileIter *
file_iter_begin(Arena *arena, String8 path, FileIterFlags flags)
{
  Temp scratch = scratch_begin(&arena, 1);

  FileIter *result = push_array(arena, FileIter, 1);
  result->flags = flags;

  String8  path_copy = str8_copy(scratch.arena, path);
  DIR     *dir       = opendir((char *)path_copy.str);
  if (dir == 0) {
    result->flags |= FileIterFlag_Done;
  }

  memcpy(result->memory, &dir, sizeof(dir));

  scratch_end(scratch);
  return result;
}

internal B32
file_iter_next(Arena *arena, FileIter *iter, FileInfo *info_out)
{
  DIR *dir;
  memcpy(&dir, iter->memory, sizeof(dir));

  B32 result = 0;
  while (dir && !(iter->flags & FileIterFlag_Done)) {
    struct dirent *entry = readdir(dir);
    if ( ! entry) {
      iter->flags |= FileIterFlag_Done;
      break;
    }

    char *name = entry->d_name;
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
      continue;
    }
    if ((iter->flags & FileIterFlag_SkipHiddenFiles) && name[0] == '.') {
      continue;
    }

    struct stat st;
    if (fstatat(dirfd(dir), name, &st, 0) != 0) {
      continue;
    }

    B32 folder = S_ISDIR(st.st_mode);
    if (folder && (iter->flags & FileIterFlag_SkipFolders)) {
      continue;
    }
    if ( ! folder && (iter->flags & FileIterFlag_SkipFiles)) {
      continue;
    }

    info_out->name  = str8_copy(arena, str8_cstring(name));
    info_out->props = posix_file_properties_from_stat(&st);
    result = 1;
    break;
  }

  return result;
}

internal void
file_iter_end(FileIter *iter)
{
  DIR *dir;
  memcpy(&dir, iter->memory, sizeof(dir));

  if (dir) {
    closedir(dir);
  }
  dir = 0;
  memcpy(iter->memory, &dir, sizeof(dir));
  iter->flags |= FileIterFlag_Done;
}

////////////////////////////////
//~ Aborting

internal void
abort_self(U64 exit_code)
{
  exit((int)exit_code);
}

////////////////////////////////
//~ Dynamic Libraries

internal Library
library_open(String8 path)
{
  Temp scratch = scratch_begin(0, 0);
  String8 path_copy = str8_copy(scratch.arena, path);
  void   *handle    = dlopen((char *)path_copy.str, RTLD_NOW|RTLD_LOCAL);
  scratch_end(scratch);
  Library result = {(U64)handle};
  return result;
}

internal void
library_close(Library lib)
{
  void *handle = (void *)lib.u64[0];
  if (handle) {
    dlclose(handle);
  }
}

internal VoidProc *
library_load_proc(Library lib, String8 name)
{
  Temp scratch = scratch_begin(0, 0);
  void     *handle      = (void *)lib.u64[0];
  String8   symbol_copy = str8_copy(scratch.arena, name);
  VoidProc *result      = handle ? (VoidProc *)dlsym(handle, (char *)symbol_copy.str) : 0;
  scratch_end(scratch);
  return result;
}
