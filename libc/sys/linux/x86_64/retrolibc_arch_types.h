/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_ARCH_TYPES_H
#define _RETROLIBC_ARCH_TYPES_H

typedef unsigned long retrolibc_dev_t;

typedef long retrolibc_blkcnt_t;
typedef unsigned long retrolibc_fsblkcnt_t;
typedef unsigned long retrolibc_fsfilcnt_t;

typedef unsigned retrolibc_mode_t;

typedef unsigned retrolibc_gid_t;
typedef unsigned retrolibc_uid_t;
typedef unsigned retrolibc_id_t;
typedef unsigned long retrolibc_nlink_t;
typedef long retrolibc_off_t;
typedef unsigned long retrolibc_ino_t;

typedef unsigned retrolibc_gid32_t;
typedef unsigned retrolibc_uid32_t;
typedef unsigned retrolibc_old_gid_t;
typedef unsigned retrolibc_old_uid_t;

typedef int retrolibc_ipc_pid_t;

typedef long retrolibc_time_t;
typedef long retrolibc_time64_t;

#endif
