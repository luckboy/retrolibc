/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_ARCH_SIGNAL_H
#define _RETROLIBC_ARCH_SIGNAL_H

#include <limits.h>
#include <signal.h>
#include <stddef.h>
#include "retrolibc_config.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#if defined(__x86_64__) || defined(RETROLIBC_USE_RT_SIGNAL)

#define RETROLIBC__NSIG 65

typedef struct
{
  unsigned long __bits[64 / LONG_BIT];
} retrolibc_sigset_t;

struct retrolibc_sigaction
{
  union
  {
    void (*__sa_handler)(int);
    void (*__sa_sigaction)(int, siginfo_t *, void *);
  } __sa_union;
  unsigned long sa_flags;
  void (*sa_restorer)(void);
  retrolibc_sigset_t sa_mask;
};

#else

#define RETROLIBC__NSIG 32

typedef struct
{
  unsigned long __bits[32 / LONG_BIT];
} retrolibc_sigset_t;

struct retrolibc_sigaction
{
  union
  {
    void (*__sa_handler)(int);
    void (*__sa_sigaction)(int, siginfo_t *, void *);
  } __sa_union;
  unsigned long sa_flags;
  retrolibc_sigset_t sa_mask;
  void (*sa_restorer)(void);
};

#endif

#define retrolibc_sa_handler    __sa_union.__sa_handler
#define retrolibc_sa_sigaction  __sa_union.__sa_sigaction

typedef struct
{
  void *ss_sp;
  int ss_flags;
  size_t ss_size;
} retrolibc_stack_t;

#endif
