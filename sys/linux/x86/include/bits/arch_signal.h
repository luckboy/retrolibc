/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_ARCH_SIGNAL_H
#define _BITS_ARCH_SIGNAL_H

#include <bits/config.h>
#include <bits/long_bit.h>

#define SA_RESTORER     0x04000000

#include <bits/gen_signal.h>

#define SIGHUP          1
#define SIGINT          2
#define SIGQUIT         3
#define SIGILL          4
#define SIGTRAP         5
#define SIGABRT         6
#define SIGIOT          6
#define SIGBUS          7
#define SIGFPE          8
#define SIGKILL         9
#define SIGUSR1         10
#define SIGSEGV         11
#define SIGUSR2         12
#define SIGPIPE         13
#define SIGALRM         14
#define SIGTERM         15
#define SIGSTKFLT       16
#define SIGCHLD         17
#define SIGCONT         18
#define SIGSTOP         19
#define SIGTSTP         20
#define SIGTTIN         21
#define SIGTTOU         22
#define SIGURG          23
#define SIGXCPU         24
#define SIGXFSZ         25
#define SIGVTALRM       26
#define SIGPROF         27
#define SIGWINCH        28
#define SIGIO           29
#define SIGPWR          30
#define SIGSYS          31
#define	SIGUNUSED       31

#define SIGCLD          SIGCHLD
#define SIGPOLL         SIGIO

#if defined(__x86_64__) || defined(__USE_RT_SIGNAL)

#define SIGRTMIN        32
#define SIGRTMAX        64

#define _NSIG           65

typedef struct
{
  unsigned long __bits[64 / __LONG_BIT];
} sigset_t;

struct sigaction
{
  union
  {
    void (*__sa_handler)(int);
    void (*__sa_sigaction)(int, siginfo_t *, void *);
  } __sa_union;
  unsigned long sa_flags;
  void (*sa_restorer)(void);
  sigset_t sa_mask;
};

#else

#define _NSIG           32

typedef struct
{
  unsigned long __bits[32 / __LONG_BIT];
} sigset_t;

struct sigaction
{
  union
  {
    void (*__sa_handler)(int);
    void (*__sa_sigaction)(int, siginfo_t *, void *);
  } __sa_union;
  unsigned long sa_flags;
  sigset_t sa_mask;
  void (*sa_restorer)(void);
};

#endif

#define sa_handler      __sa_union.__sa_handler
#define sa_sigaction    __sa_union.__sa_sigaction

#define MINSIGSTKSZ     2048
#define SIGSTKSZ        8192

#ifndef _SIZE_T
#define _SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif

typedef struct
{
  void *ss_sp;
  int ss_flags;
  size_t ss_size;
} stack_t;

#ifdef __x86_64__
#define __ADDR_BND_PKEY_PAD 8
#else
#define __ADDR_BND_PKEY_PAD 4
#endif

#endif
