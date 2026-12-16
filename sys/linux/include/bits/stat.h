/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_STAT_H
#define _BITS_STAT_H

#include <bits/arch_stat.h>
#include <bits/config.h>
#include <bits/mode.h>

#define S_IFMT          0170000
#define S_IFMSOCK       0140000
#define S_IFLNK         0120000
#define S_IFREG         0100000
#define S_IFBLK         0060000
#define S_IFDIR         0040000
#define S_IFCHR         0020000
#define S_IFIFO         0010000

#if __LONG_BIT != 64 && defined(__USE_FILE64) && defined(__USE_TIME64)

#define STATX_TYPE      0x00000001U
#define STATX_MODE      0x00000002U
#define STATX_NLINK     0x00000004U
#define STATX_UID       0x00000008U
#define STATX_GID       0x00000010U
#define STATX_ATIME     0x00000020U
#define STATX_MTIME     0x00000040U
#define STATX_CTIME     0x00000080U
#define STATX_INO       0x00000100U
#define STATX_SIZE      0x00000200U
#define STATX_BLOCKS    0x00000400U
#define STATX_BASIC_STATS 0x000007ffU
#define STATX_BTIME     0x00000800U
#define STATX_MNT_ID    0x00001000U
#define STATX_DIOALIGN  0x00002000U
#define STATX_MNT_ID_UNIQUE 0x00004000U

#define STATX_ATTR_COMPRESSED   0x00000004
#define STATX_ATTR_IMMUTABLE    0x00000010
#define STATX_ATTR_APPEND       0x00000020
#define STATX_ATTR_NODUMP       0x00000040
#define STATX_ATTR_ENCRYPTED    0x00000800
#define STATX_ATTR_AUTOMOUNT    0x00001000
#define STATX_ATTR_MOUNT_ROOT   0x00002000
#define STATX_ATTR_VERITY       0x00100000
#define STATX_ATTR_DAX          0x00200000

struct statx_timestamp
{
  long long tv_sec;
  unsigned tv_nsec;
  int __reserved;
};

struct statx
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
