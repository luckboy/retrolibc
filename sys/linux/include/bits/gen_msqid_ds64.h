/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_GEN_MSQID_DS64_H
#define _BITS_GEN_MSQID_DS64_H

#include <bits/long_bit.h>
#include <bits/ipc.h>
#include <bits/types.h>

struct msqid_ds
{
  struct ipc_perm msg_perm;
#if __LONG_BIT == 64
  __time_t msg_stime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  long long msg_stime;
#else
  __time_t msg_stime;
  unsigned long __unused1;
#endif
#endif
#if __LONG_BIT == 64
  __time_t msg_rtime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  long long msg_rtime;
#else
  __time_t msg_rtime;
  unsigned long __unused2;
#endif
#endif
#if __LONG_BIT == 64
  __time_t msg_ctime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  long long msg_ctime;
#else
  __time_t msg_ctime;
  unsigned long __unused3;
#endif
#endif
  unsigned long msg_cbytes;
  unsigned long msg_qnum;
  unsigned long msg_qbytes;
  __pid_t msg_lspid;
  __pid_t msg_lrpid;
  unsigned long __unused4;
  unsigned long __unused6;
};

#endif
