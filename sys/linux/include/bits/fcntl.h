/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_FCNTL_H
#define _BITS_FCNTL_H

#include <bits/arch_fcntl.h>
#include <bits/config.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#define O_ACCMODE       3
#define O_RDONLY        0
#define O_WRONLY        1
#define O_RDWR          2

#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 6, 33)
#define O_SYNC          (__O_SYNC | O_DSYNC)
#define O_RSYNC         O_SYNC
#else
#define O_RSYNC         O_SYNC
#define O_DSYNC         O_SYNC
#endif
#define O_TMPFILE       (__O_TMPFILE | O_DIRECTORY)
#define O_NDELAY        O_NONBLOCK

#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#if __LONG_BIT != 64 && defined(__USE_FILE64)
#define F_GETLK         12
#define F_SETLK         13
#define F_SETLKW        14
#else
#define F_GETLK         5
#define F_SETLK         6
#define F_SETLKW        7
#endif
#define F_GETOWN        8
#define F_SETOWN        9
#define F_GETSIG        10
#define F_SETSIG        11
#define F_GETOWN_EX     15
#define F_SETOWN_EX     16
#define F_GETOWNER_UIDS 17
#define F_OFD_GETLK     36
#define F_OFD_SETLK     37
#define F_OFD_SETLKW    38
#define F_SETLEASE      (1024 + 0)
#define F_GETLEASE      (1024 + 1)
#define F_NOTIFY        (1024 + 2)
#define F_CANCELLK      (1024 + 5)
#define F_DUPFD_CLOEXEC (1024 + 6)
#define F_SETPIPE_SZ    (1024 + 7)
#define F_GETPIPE_SZ    (1024 + 8)
#define F_ADD_SEALS     (1024 + 9)
#define F_GET_SEALS     (1024 + 10)
#define F_GET_RW_HINT   (1024 + 11)
#define F_SET_RW_HINT   (1024 + 12)
#define F_GET_FILE_RW_HINT (1024 + 13)
#define F_SET_FILE_RW_HINT (1024 + 14)

struct flock
{
  short l_type;
  short l_whence;
  __off_t l_start;
  __off_t l_len;
  __pid_t l_pid;
};

#define F_OWNER_TID     0
#define F_OWNER_PID     1
#define F_OWNER_PGRP    2

struct f_owner_ex
{
  int type;
  __pid_t pid;
};

#define F_RDLCK         0
#define F_WRLCK         1
#define F_UNLCK         2

#define FD_CLOEXEC      1

#define F_SEAL_SEAL     0x0001
#define F_SEAL_SHRINK   0x0002
#define F_SEAL_GROW     0x0004
#define F_SEAL_WRITE    0x0008
#define F_SEAL_FUTURE_WRITE 0x0010
#define F_SEAL_EXEC     0x0020

#define RWH_WRITE_LIFE_NOT_SET  0
#define RWH_WRITE_LIFE_NONE     1
#define RWH_WRITE_LIFE_SHORT    2
#define RWH_WRITE_LIFE_MEDIUM   3
#define RWH_WRITE_LIFE_LONG     4
#define RWH_WRITE_LIFE_EXTREME  5

#define DN_ACCESS       0x00000001
#define DN_MODIFY       0x00000002
#define DN_CREATE       0x00000004
#define DN_DELETE       0x00000008
#define DN_RENAME       0x00000010
#define DN_ATTRIB       0x00000020
#define DN_MULTISHOT    0x80000000

#endif
