// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef LINUX_BASE_H
#define LINUX_BASE_H

////////////////////////////////
//~ rjf: Includes

#include <execinfo.h>
#include <features.h>
#include <linux/limits.h>
#include <linux/futex.h>
#include <sys/random.h>
#include <sys/sendfile.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <sys/prctl.h>
#include <ucontext.h>

// NOTE(rjf): this is required because we need to use architecture-specific code for "base"
// OS functionality - we may want to reevaluate if such things should be in base - but for
// now just pulling in this portion ox 64, just for linux.
#if ARCH_X64 || ARCH_X86
# include "x64/x64_exceptions.h"
#endif

#if !defined(__GLIBC__) || __GLIBC_PREREQ(2, 30)
pid_t gettid(void);
#else
static inline pid_t gettid(void) { return (pid_t)syscall(SYS_gettid); }
#endif
int pthread_setname_np(pthread_t thread, const char *name);
int pthread_getname_np(pthread_t thread, char *name, size_t size);

////////////////////////////////
//~ rjf: Linux Call Interruption Retry Helper

#define LNX_RETRY_ON_EINTR(expr) POSIX_RETRY_ON_EINTR(expr)

////////////////////////////////
//~ rjf: Safe Call Handler Chain

typedef struct LNX_SafeCallChain LNX_SafeCallChain;
struct LNX_SafeCallChain
{
  LNX_SafeCallChain *next;
  ThreadEntryPointFunctionType *fail_handler;
  void *ptr;
};

////////////////////////////////
//~ On Demand Memory

#define LNX_MEMORY_FAULT_WORKER_LIMIT 32

typedef struct
{
  void *address;
  U32 result;
} LNX_MemoryFaultRequest;

typedef struct
{
  MemoryReadFaultFunction *fault;
  void *user_data;
  Thread workers[LNX_MEMORY_FAULT_WORKER_LIMIT];
  U32 worker_count;
  U32 stops_sent;
  U32 workers_joined;
  int requests[2];
  U32 active;
  pid_t owner_pid;
} LNX_DemandMemory;

////////////////////////////////
//~ rjf: State

typedef struct LNX_State LNX_State;
struct LNX_State
{
  Arena *arena;
  SystemInfo system_info;
  ProcessInfo process_info;
  U64 default_env_count;
  char **default_env;
  LNX_DemandMemory demand_memory;
};

////////////////////////////////
//~ rjf: Globals

global LNX_State lnx_state = {0};
thread_static LNX_SafeCallChain *lnx_safe_call_chain = 0;
thread_static B32 lnx_in_memory_fault_callback;

////////////////////////////////
//~ rjf: Helpers

internal B32 lnx_dispatch_memory_read_fault(int sig, siginfo_t *info, void *context);
internal void lnx_safe_call_sig_handler(int sig, siginfo_t *info, void *context);

#endif // LINUX_BASE_H
