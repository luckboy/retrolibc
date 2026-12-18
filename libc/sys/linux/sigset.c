/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#ifndef TEST
#include <signal.h>
#else
#define RETROLIBC_SIGSET
#include "retrolibc_syscall.h"
#endif

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#ifdef L_sigaddset
int sigaddset(sigset_t *set, int signum)
{
  if(signum < 1 || signum >= _NSIG) {
    errno = EINVAL;
    return -1;
  }
  set->__bits[(signum - 1) / LONG_BIT] |= 1UL << ((signum - 1) % LONG_BIT);
  return 0;
}
#endif

#ifdef L_sigdelset
int sigdelset(sigset_t *set, int signum)
{
  if(signum < 1 || signum >= _NSIG) {
    errno = EINVAL;
    return -1;
  }
  set->__bits[(signum - 1) / LONG_BIT] &= ~(1UL << ((signum - 1) % LONG_BIT));
  return 0;
}
#endif

#ifdef L_sigemptyset
int sigemptyset(sigset_t *set)
{
  size_t i;
  for(i = 0; i < sizeof(sigset_t) / sizeof(unsigned long); i++) set->__bits[i] = 0UL;
  return 0;
}
#endif

#ifdef L_sigfillset
int sigfillset(sigset_t *set)
{
  size_t i;
  for(i = 0; i < sizeof(sigset_t) / sizeof(unsigned long); i++) set->__bits[i] = ~0UL;
  return 0;
}
#endif

#ifdef L_sigismember
int sigismember(const sigset_t *set, int signum)
{
  if(signum < 1 || signum >= _NSIG) {
    errno = EINVAL;
    return -1;
  }
  return (set->__bits[(signum - 1) / LONG_BIT] & (1UL << ((signum - 1) % LONG_BIT))) != 0;
}
#endif
