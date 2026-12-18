/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_RESOURCE_H
#define _RETROLIBC_RESOURCE_H

#include <limits.h>
#include "retrolibc_config.h"
#include "retrolibc_rusage.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#if LONG_BIT != 64 && defined(RETROLIBC_USE_FILE64)
#define RETROLIBC_RLIM_INFINITY (~0ULL)
#else
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 4, 0)
#define RETROLIBC_RLIM_INFINITY (~0UL)
#else
#if LONG_BIT == 64
#define RETROLIBC_RLIM_INFINITY 0x7fffffffffffffffL
#else
#define RETROLIBC_RLIM_INFINITY 0x7fffffffL
#endif
#endif
#endif

#if LONG_BIT != 64 && defined(RETROLIBC_USE_FILE64)

typedef unsigned long long retrolibc_rlim_t;

struct retrolibc_rlimit
{
  unsigned long long rlim_cur;
  unsigned long long rlim_max;
};

#else

#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 4, 0)

typedef unsigned long retrolibc_rlim_t;

struct retrolibc_rlimit
{
  unsigned long rlim_cur;
  unsigned long rlim_max;
};

#else

typedef long rlim_t;

struct rlimit
{
  long rlim_cur;
  long rlim_max;
};

#endif

#endif

#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 4, 0)

#define RETROLIBC_OLD_RLIM_INFINITY (~0UL)

struct retrolibc_old_rlimit
{
  unsigned long rlim_cur;
  unsigned long rlim_max;
};

#else

#if LONG_BIT == 64
#define RETROLIBC_OLD_RLIM_INFINITY 0x7fffffffffffffffL
#else
#define RETROLIBC_OLD_RLIM_INFINITY 0x7fffffffL
#endif

struct retrolibc_old_rlimit
{
  long rlim_cur;
  long rlim_max;
};

#endif

#ifdef RETROLIBC_SYSCALL
#define __OLD_RLIM_INFINITY RETROLIBC_OLD_RLIM_INFINITY
#define __old_rlimit retrolibc_old_rlimit
#endif

#endif
