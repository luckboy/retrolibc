/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <bits/config.h>
#include <sys/syscall.h>

        .text

        .globl __restorer
        .type __restorer, @function
__restorer:
        movl $SYS_sigreturn, %eax
        int $0x80
        .size __restorer, . - __restorer

#ifdef __USE_RT_SIGNAL
        .globl __rt_restorer
        .type __rt_restorer, @function
__rt_restorer:
        movl $SYS_rt_sigreturn, %eax
        int $0x80
        .size __rt_restorer, . - __rt_restorer
#endif
