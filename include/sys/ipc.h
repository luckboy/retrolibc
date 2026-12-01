/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _SYS_IPC_H
#define _SYS_IPC_H

#include <bits/ipc.h>
#include <bits/types.h>

#ifndef _UID_T
#define _UID_T
typedef __uid_t uid_t;
#endif

#ifndef _GID_T
#define _GID_T
typedef __gid_t gid_t;
#endif

#ifndef _MODE_T
#define _MODE_T
typedef __mode_t mode_t;
#endif

#ifndef _KEY_T
#define _KEY_T
typedef __key_t key_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

key_t ftok(const char *path, int id);

#ifdef __cplusplus
}
#endif

#endif
