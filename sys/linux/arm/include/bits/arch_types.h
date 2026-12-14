/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_ARCH_TYPES_H
#define _BITS_ARCH_TYPES_H

#include <bits/config.h>

#if defined(__USE_FILE64) && __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 6, 0)
typedef unsigned long long __dev_t;
#else
typedef unsigned short __dev_t;
#endif

#ifdef __USE_FS64
typedef long long __blkcnt_t;
typedef unsigned long long __fsblkcnt_t;
typedef unsigned long long __fsfilcnt_t;
#else
typedef long __blkcnt_t;
typedef unsigned long __fsblkcnt_t;
typedef unsigned long __fsfilcnt_t;
#endif

typedef unsigned short __mode_t;

#ifdef __USE_FILE64
typedef unsigned __gid_t;
typedef unsigned __uid_t;
typedef unsigned __id_t;
typedef unsigned __nlink_t;
typedef long long __off_t;
typedef unsigned long long __ino_t;
#else
typedef unsigned short __gid_t;
typedef unsigned short __uid_t;
typedef unsigned __id_t;
typedef short __nlink_t;
typedef long __off_t;
typedef unsigned long __ino_t;
#endif

typedef unsigned __gid32_t;
typedef unsigned __uid32_t;
typedef unsigned short __old_gid_t;
typedef unsigned short __old_uid_t;

typedef short __ipc_pid_t;

#ifdef __USE_TIME64
typedef long long __time_t;
#else
typedef long __time_t;
#endif

typedef long long __time64_t;

#endif
