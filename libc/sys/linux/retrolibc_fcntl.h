/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_FCNTL_H
#define _RETROLIBC_FCNTL_H

#include "retrolibc_config.h"
#include "retrolibc_types.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#if LONG_BIT != 64 && defined(RETROLIBC_USE_FILE64)
#define RETROLIBC_F_GETLK       12
#define RETROLIBC_F_SETLK       13
#define RETROLIBC_F_SETLKW      14
#else
#define RETROLIBC_F_GETLK       5
#define RETROLIBC_F_SETLK       6
#define RETROLIBC_F_SETLKW      7
#endif

struct retrolibc_flock
{
  short l_type;
  short l_whence;
  retrolibc_off_t l_start;
  retrolibc_off_t l_len;
  retrolibc_pid_t l_pid;
};

struct retrolibc_f_owner_ex
{
  int type;
  retrolibc_pid_t pid;
};

#endif
