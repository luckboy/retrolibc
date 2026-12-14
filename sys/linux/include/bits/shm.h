/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_SHM_H
#define _BITS_SHM_H

#include <bits/ipc.h>
#include <bits/long_bit.h>
#include <bits/page_size.h>
#include <bits/types.h>

#define SHM_R           000400
#define SHM_W           000200

#define SHM_HUGETLB     004000
#define SHM_NORESERVE   010000

#define SHM_HUGE_SHIFT  26
#define SHM_HUGE_MASK   0x3f

#define SHM_HUGE_64KB   (16 << SHM_HUGE_SHIFT)
#define SHM_HUGE_512KB  (19 << SHM_HUGE_SHIFT)
#define SHM_HUGE_1MB    (20 << SHM_HUGE_SHIFT)
#define SHM_HUGE_2MB    (21 << SHM_HUGE_SHIFT)
#define SHM_HUGE_8MB    (23 << SHM_HUGE_SHIFT)
#define SHM_HUGE_16MB   (24 << SHM_HUGE_SHIFT)
#define SHM_HUGE_32MB   (25 << SHM_HUGE_SHIFT)
#define SHM_HUGE_256MB  (28 << SHM_HUGE_SHIFT)
#define SHM_HUGE_512MB  (29 << SHM_HUGE_SHIFT)
#define SHM_HUGE_1GB    (30 << SHM_HUGE_SHIFT)
#define SHM_HUGE_2GB    (31 << SHM_HUGE_SHIFT)
#define SHM_HUGE_16GB   (34 << SHM_HUGE_SHIFT)

#define SHM_RDONLY      0010000
#define SHM_RND         0020000
#define SHM_REMAP       0040000
#define SHM_EXEC        0100000

#define SHM_LOCK        11
#define SHM_UNLOCK      12

#define SHM_STAT        13
#define SHM_INFO        14
#define SHM_STAT_ANY    15

#define SHMLBA          __PAGE_SIZE

#ifndef _SIZE_T
#define _SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif

#if __LONG_BIT == 64 || defined(__USE_IPC4)
typedef unsigned long shmatt_t;
#else
typedef unsigned short shmatt_t;
#endif

#if __LONG_BIT == 64 || defined(__USE_IPC64)

struct shmid_ds
{
  struct ipc_perm shm_perm;
  size_t shm_segsz;
#if __LONG_BIT == 64
  __time_t shm_atime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t shm_atime;
#else
  __old_time_t shm_atime;
  unsigned long __unused1;
#endif
#endif
#if __LONG_BIT == 64
  __time_t shm_dtime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t shm_dtime;
#else
  __old_time_t shm_dtime;
  unsigned long __unused2;
#endif
#endif
#if __LONG_BIT == 64
  __time_t shm_ctime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t shm_ctime;
#else
  __old_time_t shm_ctime;
  unsigned long __unused3;
#endif
#endif
  __pid_t shm_cpid;
  __pid_t shm_lpid;
  unsigned long shm_attch;
  unsigned long __unused4;
  unsigned long __unused5;
};

#else

struct shmid_ds
{
  struct ipc_perm shm_perm;
  unsigned sem_segsz;
  __old_time_t shm_atime;
  __old_time_t shm_dtime;
  __old_time_t shm_ctime;
  __ipc_pid_t shm_cpid;
  __ipc_pid_t shm_lpid;
  unsigned short shm_nattch;
  unsigned short __shm_unused;
  void *__shm_unused2;
  void *__shm_unused3;
};

#endif

#if __LONG_BIT == 64 || defined(__USE_IPC64)

struct shminfo
{
  unsigned long shmmax;
  unsigned long shmmin;
  unsigned long shmmni;
  unsigned long shmseg;
  unsigned long shmall;
  unsigned long __unused1;
  unsigned long __unused2;
  unsigned long __unused3;
  unsigned long __unused4;
};

#else

struct shminfo
{
  int shmmax;
  int shmmin;
  int shmmni;
  int shmseg;
  int shmall;
};

#endif

struct shm_info
{
  int used_id;
  unsigned long shm_tot;
  unsigned long shm_rss;
  unsigned long shm_swp;
  unsigned long shm_attempts;
  unsigned long shm_successes;
};

#endif
