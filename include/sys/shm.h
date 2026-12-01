/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _SYS_SHM_H
#define _SYS_SHM_H

#include <bits/shm.h>
#include <bits/types.h>
#include <sys/ipc.h>

#ifndef _PID_T
#define _PID_T
typedef __pid_t pid_t;
#endif

#ifndef _TIME_T
#define _TIME_T
typedef __time_t time_t;
#endif

#ifndef _KEY_T
#define _KEY_T
typedef __key_t key_t;
#endif

#ifndef _SIZE_T
#define _SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

void *shmat(int shmid, const void *shmaddr, int shmflg);
int shmctl(int shmid, int cmd, struct shmid_ds *buf);
int shmdt(const void *shmaddr);
int shmget(key_t key, size_t size, int shmflg);

#ifdef __cplusplus
}
#endif

#endif
