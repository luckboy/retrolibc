/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_TYPES_H
#define _BITS_TYPES_H

#include <bits/arch_types.h>
#include <bits/config.h>
#include <bits/long_bit.h>

#if __LONG_BIT == 64 || defined(__USE_TIME64)
#define _HAVE_TIME64    1
#endif

typedef long __blksize_t;
typedef long __clock_t;
typedef int __clockid_t;
typedef int __key_t;
typedef int __pid_t;
typedef long __suseconds_t;
typedef long __old_time_t;
typedef int __timer_t;
typedef unsigned long __useconds_t;

#endif
