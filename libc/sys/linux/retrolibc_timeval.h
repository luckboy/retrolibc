/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_TIMEVAL_H
#define _RETROLIBC_TIMEVAL_H

#include <limits.h>
#include "retrolibc_config.h"
#include "retrolibc_types.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#if LONG_BIT != 64 && defined(RETROLIBC_USE_TIME64)

struct retrolibc_timeval
{
  retrolibc_time_t tv_sec;
  long long tv_usec;
};

#else

struct retrolibc_timeval
{
  retrolibc_time_t tv_sec;
  long tv_usec;
};

#endif

struct retrolibc_old_timeval
{
  retrolibc_old_time_t tv_sec;
  retrolibc_suseconds_t tv_usec;
};

#ifdef RETROLIBC_SYSCALL
#define __old_timeval retrolibc_old_timeval
#endif

#endif
