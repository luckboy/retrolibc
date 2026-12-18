/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_TIME_H
#define _BITS_TIME_H

#include <bits/long_bit.h>
#include <bits/timeval.h>

#define ITIMER_REAL     0
#define ITIMER_VIRTUAL  1
#define ITIMER_PROF     2

struct itimerval
{
  struct __old_timeval it_interval;
  struct __old_timeval it_value;
};

#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 2, 0)
#define FD_SETSIZE      1024
#else
#define FD_SETSIZE      256
#endif

typedef struct
{
  unsigned long fds_bits[FD_SETSIZE / __LONG_BIT];
} fd_set;

#endif
