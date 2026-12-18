/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_TYPES_H
#define _RETROLIBC_TYPES_H

#include "retrolibc_arch_types.h"

typedef long retrolibc_blksize_t;
typedef long retrolibc_clock_t;
typedef int retrolibc_clockid_t;
typedef int retrolibc_key_t;
typedef int retrolibc_pid_t;
typedef long retrolibc_suseconds_t;
typedef long retrolibc_old_time_t;
typedef unsigned long retrolibc_useconds_t;

#ifdef RETROLIBC_SYSCALL
#define __old_time_t retrolibc_old_time_t
#endif

#endif
