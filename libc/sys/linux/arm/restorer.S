/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/syscall.h>
#ifndef TEST
#include <bits/config.h>
#else
#include "retrolibc_config.h"
#ifdef RETROLIBC_USE_RT_SIGNAL
#define __USE_RT_SIGNAL 1
#endif
#define __restorer retrolibc___restorer
#define __rt_restorer retrolibc___rt_restorer
#endif

        .text

#ifdef __thumb__
        .align 1
#else
        .align 2
#endif
        .global __restorer
        .syntax unified
#ifdef __thumb__
        .thumb
        .thumb_func
#else
        .arm
#endif
        .type __restorer, %function
__restorer:
#if defined(__thumb__) || defined(__ARM_EABI__)
        mov r7, #SYS_sigreturn
        swi 0x0
#else
        swi #SYS_sigreturn
#endif
        .size __restorer, . - __restorer

#ifdef __USE_RT_SIGNAL
#ifdef __thumb__
        .align 1
#else
        .align 2
#endif
        .global __rt_restorer
        .syntax unified
#ifdef __thumb__
        .thumb
        .thumb_func
#else
        .arm
#endif
        .type __rt_restorer, %function
__rt_restorer:
#if defined(__thumb__) || defined(__ARM_EABI__)
        mov r7, #SYS_rt_sigreturn
        swi 0x0
#else
        swi #SYS_rt_sigreturn
#endif
        .size __rt_restorer, . - __rt_restorer
#endif

        .section	.note.GNU-stack, "", %progbits
