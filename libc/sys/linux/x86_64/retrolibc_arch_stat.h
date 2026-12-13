/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_ARCH_STAT_H
#define _RETROLIBC_ARCH_STAT_H

#include "retrolibc_config.h"

struct retrolibc_stat
{
  unsigned long st_dev;
  unsigned long st_ino;
  unsigned long st_nlink;
  unsigned st_mode;
  unsigned st_uid;
  unsigned st_gid;
  unsigned __pad0;
  unsigned long st_rdev;
  long st_size;
  long st_blksize;
  long st_blocks;
  unsigned long st_atime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_atimensec;
#else
  unsigned long __reserved0;
#endif
  unsigned long st_mtime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_mtimensec;
#else
  unsigned long __reserved1;
#endif
  unsigned long st_ctime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_ctimensec;
#else
  unsigned long __reserved2;
#endif
  long __unused[3];
};

#endif
