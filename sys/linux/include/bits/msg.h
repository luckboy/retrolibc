/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_MSG_H
#define _BITS_MSG_H

#include <bits/ipc.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#define MSG_STAT        11
#define MSG_INFO        12
#define MSG_ANY_STAT    13

#define MSG_NOERROR     010000
#define MSG_EXCEPT      020000
#define MSG_COPY        040000

#if __LONG_BIT == 64 || defined(__USE_IPC64)
typedef unsigned long msgqnum_t;
typedef unsigned long msglen_t;
#else
typedef unsigned short msgqnum_t;
typedef unsigned short msglen_t;
#endif

#if __LONG_BIT == 64 || defined(__USE_IPC64)

struct msqid_ds
{
  struct ipc_perm msg_perm;
#if __LONG_BIT == 64
  __time_t msg_stime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t msg_stime;
#else
  __old_time_t msg_stime;
  unsigned long __unused1;
#endif
#endif
#if __LONG_BIT == 64
  __time_t msg_rtime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t msg_rtime;
#else
  __old_time_t msg_rtime;
  unsigned long __unused2;
#endif
#endif
#if __LONG_BIT == 64
  __time_t msg_ctime;
#else
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(4, 19, 0)
  __time64_t msg_ctime;
#else
  __old_time_t msg_ctime;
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

#else

struct msqid_ds
{
  struct ipc_perm msg_perm;
  struct msg *__first_msg;
  struct msg *__last_msg;
  __old_time_t msg_stime;
  __old_time_t msg_rtime;
  __old_time_t msg_ctime;
  unsigned long msg_lcbytes;
  unsigned long msg_lqbytes;
  unsigned short msg_cbytes;
  unsigned short msg_qnum;
  unsigned short msg_qbytes;
  __ipc_pid_t msg_lspid;
  __ipc_pid_t msg_lrpid;
};

#endif

struct msgbuf
{
  long mtype;
  char mtext[1];
};

struct msginfo
{
  int msgpool;
  int msgmap;
  int msgmax;
  int msgmnb;
  int msgmni;
  int msgssz;
  int msgtql;
  unsigned short msgseg;
};

#endif
