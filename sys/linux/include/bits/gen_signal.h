/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_GEN_SIGNAL_H
#define _BITS_GEN_SIGNAL_H

#define SIG_DFL         ((__sighandler_t) 0L)
#define SIG_IGN         ((__sighandler_t) 1L)
#define SIG_ERR         ((__sighandler_t) (-1L))

#ifndef SIG_BLOCK
#define SIG_BLOCK       0
#endif
#ifndef SIG_UNBLOCK
#define SIG_UNBLOCK     1
#endif
#ifndef SIG_SETMASK
#define SIG_SETMASK     2
#endif

#ifndef SA_NOCLDSTOP
#define SA_NOCLDSTOP    0x00000001
#endif
#ifndef SA_NOCLDWAIT
#define SA_NOCLDWAIT    0x00000002
#endif
#ifndef SA_SIGINFO
#define SA_SIGINFO      0x00000004
#endif
#define SA_UNSUPPORTED  0x00000400
#define SA_EXPOSE_TAGBITS 0x00000800
#ifndef SA_ONSTACK
#define SA_ONSTACK      0x08000000
#endif
#ifndef SA_RESTART
#define SA_RESTART      0x10000000
#endif
#ifndef SA_NODEFER
#define SA_NODEFER      0x40000000
#endif
#ifndef SA_RESETHAND
#define SA_RESETHAND    0x80000000
#endif

typedef void (*__sighandler_t)(int);

struct __siginfo;

typedef struct __siginfo siginfo_t;

#endif
