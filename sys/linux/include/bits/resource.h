/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_RESOURCE_H
#define _BITS_RESOURCE_H

#include <bits/config.h>
#include <bits/long_bit.h>
#include <bits/rusage.h>

#define PRIO_PROCESS    0
#define PRIO_PGRP       1
#define PRIO_USER       2

#if __LONG_BIT != 64 && defined(__USE_FILE64)
#define RLIM_INFINITY   (~0ULL)
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0)
#define RLIM_INFINITY   (~0UL)
#else
#if __LONG_BIT == 64
#define RLIM_INFINITY   0x7fffffffffffffffL
#else
#define RLIM_INFINITY   0x7fffffffL
#endif
#endif
#endif

#define RLIM_SAVED_MAX  RLIM_INFINITY
#define RLIM_SAVED_CUR  RLIM_INFINITY

#if __LONG_BIT != 64 && defined(__USE_FILE64)

typedef unsigned long long rlim_t;

struct rlimit
{
  unsigned long long rlim_cur;
  unsigned long long rlim_max;
};

#else

#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0)

typedef unsigned long rlim_t;

struct rlimit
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

#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0)

#define __OLD_RLIM_INFINITY (~0UL)

struct __old_rlimit
{
  unsigned long rlim_cur;
  unsigned long rlim_max;
};

#else

#if __LONG_BIT == 64
#define __OLD_RLIM_INFINITY 0x7fffffffffffffffL
#else
#define __OLD_RLIM_INFINITY 0x7fffffffL
#endif

struct __old_rlimit
{
  long rlim_cur;
  long rlim_max;
};

#endif

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)
#define RUSAGE_BOTH     (-2)
#define RUSAGE_THREAD   1

#define RLIMIT_CPU      0
#define RLIMIT_FSIZE    1
#define RLIMIT_DATA     2
#define RLIMIT_STACK    3
#define RLIMIT_CORE     4
#define RLIMIT_RSS      5
#define RLIMIT_NPROC    6
#define RLIMIT_NOFILE   7
#define RLIMIT_MEMLOCK  8
#define RLIMIT_AS       9
#define RLIMIT_LOCKS    10
#define RLIMIT_SIGPENDING 11
#define RLIMIT_MSGQUEUE 12
#define RLIMIT_NICE     13
#define RLIMIT_RTPRIO   14
#define RLIMIT_RTTIME   15

#endif
