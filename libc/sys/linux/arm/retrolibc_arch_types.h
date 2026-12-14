/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_ARCH_TYPES_H
#define _RETROLIBC_ARCH_TYPES_H

#include "retrolibc_config.h"

#if defined(RETROLIBC_USE_FILE64) && RETROLIBC_LINUX_VERSION_CODE >= RETROLIBC_KERNEL_VERSION(2, 6, 0)
typedef unsigned long long retrolibc_dev_t;
#else
typedef unsigned short retrolibc_dev_t;
#endif

#ifdef RETROLIBC_USE_FS64
typedef long long retrolibc_blkcnt_t;
typedef unsigned long long retrolibc_fsblkcnt_t;
typedef unsigned long long retrolibc_fsfilcnt_t;
#else
typedef long retrolibc_blkcnt_t;
typedef unsigned long retrolibc_fsblkcnt_t;
typedef unsigned long retrolibc_fsfilcnt_t;
#endif

typedef unsigned short retrolibc_mode_t;

#ifdef RETROLIBC_USE_FILE64
typedef unsigned retrolibc_gid_t;
typedef unsigned retrolibc_uid_t;
typedef unsigned retrolibc_id_t;
typedef unsigned retrolibc_nlink_t;
typedef long long retrolibc_off_t;
typedef unsigned long long retrolibc_ino_t;
#else
typedef unsigned short retrolibc_gid_t;
typedef unsigned short retrolibc_uid_t;
typedef unsigned retrolibc_id_t;
typedef short retrolibc_nlink_t;
typedef long retrolibc_off_t;
typedef unsigned long retrolibc_ino_t;
#endif

typedef unsigned retrolibc_gid32_t;
typedef unsigned retrolibc_uid32_t;
typedef unsigned short retrolibc_old_gid_t;
typedef unsigned short retrolibc_old_uid_t;

typedef short retrolibc_ipc_pid_t;

#ifdef RETROLIBC_USE_TIME64
typedef long long retrolibc_time_t;
#else
typedef long retrolibc_time_t;
#endif

typedef long long retrolibc_time64_t;

#endif
