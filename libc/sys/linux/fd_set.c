/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <limits.h>
#include <stddef.h>
#ifndef TEST
#include <sys/time.h>
#else
#define RETROLIBC_FD_SET
#include "retrolibc_syscall.h"
#endif

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#ifdef L_fd_clr
void FD_CLR(int fd, fd_set *fds)
{ fds->fds_bits[fd / LONG_BIT] &= ~(1UL << (fd % LONG_BIT)); }
#endif

#ifdef L_fd_isset
int FD_ISSET(int fd, fd_set *fds)
{ return (fds->fds_bits[fd / LONG_BIT] & (1UL << (fd % LONG_BIT))) != 0; }
#endif

#ifdef L_fd_set
void FD_SET(int fd, fd_set *fds)
{ fds->fds_bits[fd / LONG_BIT] |= 1UL << (fd % LONG_BIT); }
#endif

#ifdef L_fd_zero
void FD_ZERO(fd_set *fds)
{
  size_t i;
  for(i = 0; i < FD_SETSIZE / LONG_BIT; i++) fds->fds_bits[i] = 0UL;
}
#endif
