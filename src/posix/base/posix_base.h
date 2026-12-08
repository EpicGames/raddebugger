// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef POSIX_BASE_H
#define POSIX_BASE_H

////////////////////////////////
//~ Includes

#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <spawn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

typedef struct tm tm;
typedef struct timespec timespec;

////////////////////////////////
//~ EINTR Retry Helper

#define POSIX_RETRY_ON_EINTR(expr)           \
(__extension__({                             \
__typeof__(expr) __ret;                      \
do {                                         \
  __ret = (expr);                            \
} while ((__ret == -1) && errno == EINTR);   \
__ret;                                       \
}))

////////////////////////////////
//~ Entities

typedef struct POSIX_Completion
{
  pthread_mutex_t mutex;
  pthread_cond_t  cv;
  U64             refs;
  B32             done;
} POSIX_Completion;

typedef enum POSIX_EntityKind
{
  POSIX_EntityKind_Null,
  POSIX_EntityKind_Thread,
  POSIX_EntityKind_Mutex,
  POSIX_EntityKind_RWMutex,
  POSIX_EntityKind_CondVar,
  POSIX_EntityKind_Barrier,
} POSIX_EntityKind;

typedef struct POSIX_Entity POSIX_Entity;
struct POSIX_Entity
{
  POSIX_Entity    *next;
  POSIX_EntityKind kind;
  union {
    struct {
      POSIX_Completion              completion;
      ThreadEntryPointFunctionType *func;
      void                         *ptr;
    } thread;
    pthread_mutex_t  mutex;
    pthread_rwlock_t rwmutex;
    struct {
      pthread_mutex_t mutex;
      pthread_cond_t  cv;
    } cv;
    struct {
      pthread_mutex_t mutex;
      pthread_cond_t  cv;
      U64             count;
      U64             arrived;
      U64             generation;
    } barrier;
  };
};

StaticAssert(sizeof(Member(FileIter, memory)) >= sizeof(DIR *), posix_file_iter_size_check);

////////////////////////////////
//~ State

typedef struct POSIX_State
{
  pthread_mutex_t entity_mutex;
  Arena          *entity_arena;
  POSIX_Entity   *entity_free;
} POSIX_State;

global POSIX_State posix_state = {.entity_mutex = PTHREAD_MUTEX_INITIALIZER};

////////////////////////////////
//~ Helpers

internal POSIX_Entity  *posix_entity_alloc(POSIX_EntityKind kind);
internal void           posix_entity_release(POSIX_Entity *entity);
internal int            posix_fd_from_file(File file);
internal File           posix_file_from_fd(int fd);
internal DateTime       posix_date_time_from_tm(tm value, long nsec);
internal tm             posix_tm_from_date_time(DateTime value);
internal timespec       posix_timespec_from_date_time(DateTime value);
internal DenseTime      posix_dense_time_from_timespec(timespec value);
internal FileProperties posix_file_properties_from_stat(struct stat *st);
internal B32            posix_stat_path(String8 path, struct stat *st);
internal int            posix_prot_from_access_flags(AccessFlags flags);
internal int            posix_cond_wait(pthread_cond_t *cv, pthread_mutex_t *mutex, U64 endt_us);
internal B32            posix_mutex_cond_init(pthread_mutex_t *mutex, pthread_cond_t *cv);
internal B32            posix_completion_init(POSIX_Completion *completion);
internal B32            posix_completion_release(POSIX_Completion *completion);
internal B32            posix_completion_wait(POSIX_Completion *completion, U64 endt_us);
internal B32            posix_detached_launch(void *(*entry)(void *), void *ptr);

#endif // POSIX_BASE_H
