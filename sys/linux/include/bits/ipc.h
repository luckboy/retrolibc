/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_IPC_H
#define _BITS_IPC_H

#include <bits/config.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#define IPC_CREAT       01000
#define IPC_EXCL        02000
#define IPC_NOWAIT      04000

#define IPC_RMID        0
#define IPC_SET         1
#define IPC_STAT        2
#define IPC_INFO        3

#define IPC_PRIVATE     ((key_t) 0)

#define __IPC_OLD       0
#define __IPC_64        0x100

#define __SEMOP         1
#define __SEMGET        2
#define __SEMCTL        3
#define __SEMTIMEDOP    4
#define __MSGSND        11
#define __MSGRCV        12
#define __MSGGET        13
#define __MSGCTL        14
#define __SHMAT         21
#define __SHMDT         22
#define __SHMGET        23
#define __SHMCTL        24

#if __LONG_BIT == 64 || defined(__USE_IPC64)

struct ipc_perm
{
  __key_t __key;
  __uid32_t uid;
  __gid32_t gid;
  __uid32_t cuid;
  __gid32_t cgid;
  __mode_t mode;
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 6, 31)
#ifndef __x86_64__
  unsigned short __pad1;
#endif
#else
  unsigned short __pad1;
#endif
  unsigned short __seq;
  unsigned short __pad2;
  unsigned long __unused1;
  unsigned long __unused2;
};

#else

struct ipc_perm
{
  __key_t __key;
  __old_uid_t uid;
  __old_gid_t gid;
  __old_uid_t cuid;
  __old_gid_t cgid;
  __mode_t mode;
  unsigned short __seq;
};

#endif

#endif
