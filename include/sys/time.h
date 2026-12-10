/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _SYS_TIME_H
#define _SYS_TIME_H

#include <bits/time.h>
#include <bits/types.h>

#ifndef _SUSECONDS_T
#define _SUSECONDS_T
typedef __suseconds_t suseconds_t;
#endif

#ifndef _TIME_T
#define _TIME_T
typedef __time_t time_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

void FD_CLR(int fd, fd_set *fds);
int FD_ISSET(int fd, fd_set *fds);
void FD_SET(int fd, fd_set *fds);
void FD_ZERO(fd_set *fds);

int getitimer(int which, struct itimerval *value);
int setitimer(int which, const struct itimerval *new_value, struct itimerval *old_value);
int gettimeofday(struct timeval *tv, void *tz);
int select(int nfds, fd_set *rfds, fd_set *wfds, fd_set *efds, struct timeval *timeout);
int utimes(const char *path, const struct timeval times[2]);

#ifdef __cplusplus
}
#endif

#endif
