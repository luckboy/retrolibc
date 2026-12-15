/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_STAT_H
#define _RETROLIBC_STAT_H

#include <limits.h>
#include "retrolibc_arch_stat.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#if LONG_BIT != 64 && defined(RETROLIBC_USE_FILE64) && defined(RETROLIBC_USE_TIME64)

struct retrolibc_statx_timestamp
{
  long long tv_sec;
  unsigned tv_nsec;
  int __reserved;
};

struct retrolibc_statx
{
  unsigned stx_mask;
  unsigned stx_blksize;
  unsigned long long stx_attributes;
  
  unsigned stx_nlink;
  unsigned stx_uid;
  unsigned stx_gid;
  unsigned short stx_mode;
  unsigned short __spare0[1];

  unsigned long long stx_ino;
  unsigned long long stx_size;
  unsigned long long stx_blocks;
  unsigned long long stx_attributes_mask;

  struct statx_timestamp stx_atime;
  struct statx_timestamp stx_btime;
  struct statx_timestamp stx_ctime;
  struct statx_timestamp stx_mtime;
  
  unsigned stx_rdev_major;
  unsigned stx_rdev_minor;
  unsigned stx_dev_major;
  unsigned stx_dev_minor;

  unsigned long long stx_mnt_id;
  unsigned stx_dio_mem_align;
  unsigned stx_dio_offset_align;
  
  unsigned long long __spare3[12];
};

#endif

#endif
