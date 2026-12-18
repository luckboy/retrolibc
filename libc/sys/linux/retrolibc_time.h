/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_TIME_H
#define _RETROLIBC_TIME_H

#include <sys/time.h>
#include <limits.h>
#include "retrolibc_timeval.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

struct retrolibc_itimerval
{
  struct retrolibc_old_timeval it_interval;
  struct retrolibc_old_timeval it_value;
};

typedef struct
{
  unsigned long fds_bits[FD_SETSIZE / LONG_BIT];
} retrolibc_fd_set;

#endif
