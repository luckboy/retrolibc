/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _SIGNAL_H
#define _SIGNAL_H

#include <bits/signal.h>
#include <bits/types.h>

#define SIGCLD          SIGCHLD

#ifndef _PID_T
#define _PID_T
typedef __pid_t pid_t;
#endif

typedef int sig_atomic_t;

#ifdef __cplusplus
extern "C" {
#endif

int sigaddset(sigset_t *set, int signum);
int sigdelset(sigset_t *set, int signum);
int sigemptyset(sigset_t *set);
int sigfillset(sigset_t *set);
int sigismember(const sigset_t *set, int signum);

int kill(pid_t pid, int sig);
int sigaction(int sig, const struct sigaction *new_act, struct sigaction *old_act);
int sigaltstack(const stack_t *new_ss, stack_t *old_ss);
int sigpending(sigset_t *set);
int sigprocmask(int how, const sigset_t *new_set, sigset_t *old_set);
int sigsuspend(const sigset_t *sigmask);

#ifdef __cplusplus
}
#endif

#endif
