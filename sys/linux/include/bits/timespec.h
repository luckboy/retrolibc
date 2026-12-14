/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_TIMESPEC_H
#define _BITS_TIMESPEC_H

#include <bits/config.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#if __LONG_BIT != 64 && defined(__USE_TIME64)

struct timespec
{
  __time_t tv_sec;
  long long tv_nsec;
};

#else

struct timespec
{
  __time_t tv_sec;
  long tv_nsec;
};

#endif

struct __old_timespec
{
  __old_time_t tv_sec;
  __suseconds_t tv_nsec;
};

#endif
