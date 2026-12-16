/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_ARCH_SEMBUF_H
#define _BITS_ARCH_SEMBUF_H

#include <bits/ipc.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#if __LONG_BIT == 64 || defined(__USE_IPC64)

struct semid_ds
{
  struct ipc_perm sem_perm;
#ifdef __i386__
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t sem_otime;
#else
  __old_time_t sem_otime;
  unsigned long __unused1;
#endif
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t sem_ctime;
#else
  __old_time_t sem_ctime;
  unsigned long __unused2;
#endif
#else
  __time_t sem_otime;
  unsigned long __unused1;
  __time_t sem_ctime;
  unsigned long __unused2;
#endif
  unsigned long sem_nsems;
  unsigned long __unused3;
  unsigned long __unused4;
};

#endif

#endif
