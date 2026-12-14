/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_TIMEVAL_H
#define _BITS_TIMEVAL_H

#include <bits/config.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#if __LONG_BIT != 64 && defined(__USE_TIME64)

struct timeval
{
  __time_t tv_sec;
  long long tv_usec;
};

#else

struct timeval
{
  __time_t tv_sec;
  long tv_usec;
};

#endif

struct __old_timeval
{
  __old_time_t tv_sec;
  __suseconds_t tv_usec;
};

#endif
