/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _SYS_MSG_H
#define _SYS_MSG_H

#include <bits/long_bit.h>
#include <bits/msg.h>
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

#ifndef _SSIZE_T
#define _SSIZE_T
#if __LONG_BIT == 64
typedef long ssize_t;
#else
typedef int ssize_t;
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

int msgctl(int msqid, int cmd, struct msqid_ds *buf);
int msgget(key_t key, int msgflg);
ssize_t msgrcv(int msqid, void *msg, size_t msgsz, long msgtyp, int msgflg);
int msgsnd(int msqid, const void *msg, size_t msgsz, int msgflg);

#ifdef __cplusplus
}
#endif

#endif
