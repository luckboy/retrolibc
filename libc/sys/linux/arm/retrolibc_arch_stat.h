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

#ifdef RETROLIBC_USE_FILE64

#ifdef RETROLIBC_USE_TIME64
#include "retrolibc_gen_stat_time64.h"
#else

struct retrolibc_stat
{
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long long st_dev;
  unsigned char __pad0[4];
#else
  unsigned short st_dev;
  unsigned char __pad0[10];
#endif
  unsigned long __st_ino;
  unsigned st_mode;
  unsigned st_nlink;
  unsigned st_uid;
  unsigned st_gid;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long long st_rdev;
  unsigned char __pad3[4];
#else
  unsigned short st_rdev;
  unsigned char __pad3[10];
#endif
  long long st_size;
  long st_blksize;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 16)
  long long st_blocks;
#else
#ifdef __ARMEB__
  unsigned long __pad4;
  long st_blocks;
#else
  long st_blocks;
  unsigned long __pad4;
#endif
#endif
  unsigned long st_atime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_atimensec;
#else
  unsigned long __pad5;
#endif
  unsigned long st_mtime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_mtimensec;
#else
  unsigned long __pad6;
#endif
  unsigned long st_ctime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_ctimensec;
#else
  unsigned long __pad7;
#endif
  unsigned long long st_ino;
};

#endif

#else

struct retrolibc_stat
{
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0) && !defined(__ARMEB__)
  unsigned long st_dev;
#else
  unsigned short st_dev;
  unsigned short __pad1;
#endif
  unsigned long st_ino;
  unsigned short st_mode;
  unsigned short st_nlink;
  unsigned short st_uid;
  unsigned short st_gid;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0) && !defined(__ARMEB__)
  unsigned long st_rdev;
#else
  unsigned short st_rdev;
  unsigned short __pad2;
#endif
  long st_size;
  long st_blksize;
  long st_blocks;
  unsigned long st_atime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_atimensec;
#else
  unsigned long __unused1;
#endif
  unsigned long st_mtime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_mtimensec;
#else
  unsigned long __unused2;
#endif
  unsigned long st_ctime1;
#if RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
  unsigned long st_ctimensec;
#else
  unsigned long __unused3;
#endif
  unsigned long __unused4;
  unsigned long __unused5;
};

#endif

#endif
