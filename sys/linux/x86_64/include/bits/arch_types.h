/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_ARCH_TYPES_H
#define _BITS_ARCH_TYPES_H

typedef unsigned long __dev_t;

typedef long __blkcnt_t;
typedef unsigned long __fsblkcnt_t;
typedef unsigned long __fsfilcnt_t;

typedef unsigned __mode_t;

typedef unsigned __gid_t;
typedef unsigned __uid_t;
typedef unsigned __id_t;
typedef unsigned long __nlink_t;
typedef long __off_t;
typedef unsigned long __ino_t;

typedef unsigned __gid32_t;
typedef unsigned __uid32_t;
typedef unsigned __old_gid_t;
typedef unsigned __old_uid_t;

typedef int __ipc_pid_t;

typedef long __time_t;
typedef long __time64_t;

#endif
