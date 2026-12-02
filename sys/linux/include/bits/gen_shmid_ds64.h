/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_GEN_SHMID_DS64_H
#define _BITS_GEN_SHMID_DS64_H

#include <bits/ipc.h>
#include <bits/long_bit.h>
#include <bits/types.h>

struct shmid_ds
{
  struct ipc_perm shm_perm;
  size_t shm_segsz;
#if __LONG_BIT == 64
  __time_t shm_atime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  long long shm_atime;
#else
  __time_t shm_atime;
  unsigned long __unused1;
#endif
#endif
#if __LONG_BIT == 64
  __time_t shm_dtime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  long long shm_dtime;
#else
  __time_t shm_dtime;
  unsigned long __unused2;
#endif
#endif
#if __LONG_BIT == 64
  __time_t shm_ctime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  long long shm_ctime;
#else
  __time_t shm_ctime;
  unsigned long __unused3;
#endif
#endif
  __pid_t shm_cpid;
  __pid_t shm_lpid;
  unsigned long shm_attch;
  unsigned long __unused4;
  unsigned long __unused5;
};

#endif
