/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_GEN_STAT_TIME64_H
#define _BITS_GEN_STAT_TIME64_H

#include <bits/config.h>

#if defined(__USE_FILE64) && defined(__USE_TIME64)

struct stat
{
  unsigned long long st_dev;
  unsigned long long st_ino;
  unsigned st_nlink;
  unsigned st_mode;
  unsigned st_uid;
  unsigned st_gid;
  unsigned long long st_rdev;
  long long st_size;
  long st_blksize;
  unsigned long __pad0;
  long long st_blocks;
  long long st_atime;
  unsigned long st_atimensec;
  unsigned long __pad1;
  long long st_mtime;
  unsigned long st_mtimensec;
  unsigned long __pad2;
  long long st_ctime;
  unsigned long st_ctimensec;
  unsigned long __pad3;
};

#endif

#endif
