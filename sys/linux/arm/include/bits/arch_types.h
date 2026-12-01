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

#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 6, 0) && !defined(__ARMEB__)
#ifdef __USE_FILE64
typedef unsigned long long __dev_t;
#else
typedef unsigned long __dev_t;
#endif
#else
typedef short __dev_t;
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

#endif
