/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_GEN_FCNTL_H
#define _BITS_GEN_FCNTL_H

#include <bits/config.h>

#ifndef O_CREAT
#define O_CREAT         000000100
#endif
#ifndef O_EXCL
#define O_EXCL          000000200
#endif
#ifndef O_NOCTTY
#define O_NOCTTY        000000400
#endif
#ifndef O_TRUNC
#define O_TRUNC         000001000
#endif
#ifndef O_APPEND
#define O_APPEND        000002000
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK      000004000
#endif
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 6, 33)
#ifndef O_DSYNC
#define O_DSYNC         000010000
#endif
#else
#ifndef O_SYNC
#define O_SYNC          000010000
#endif
#endif
#ifndef O_ASYNC
#define O_ASYNC         000020000
#endif
#ifndef O_DIRECT
#define O_DIRECT        000040000
#endif
#ifndef O_LARGEFILE
#define O_LARGEFILE     000100000
#endif
#ifndef O_DIRECTORY
#define O_DIRECTORY     000200000
#endif
#ifndef O_NOFOLLOW
#define O_NOFOLLOW      000400000
#endif
#ifndef O_NOATIME
#define O_NOATIME       001000000
#endif
#ifndef O_CLOEXEC
#define O_CLOEXEC       002000000
#endif
#ifndef __O_SYNC
#define __O_SYNC        004000000
#endif
#ifndef O_PATH
#define O_PATH          010000000
#endif
#ifndef __O_TMPFILE
#define __O_TMPFILE     020000000
#endif

#endif
