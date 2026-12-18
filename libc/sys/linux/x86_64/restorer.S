/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/syscall.h>
#ifdef TEST
#define __rt_restorer retrolibc___rt_restorer
#endif

        .text

        .globl __rt_restorer
        .type __rt_restorer, @function
__rt_restorer:
        movq $SYS_rt_sigreturn, %rax
        syscall
        .size __rt_restorer, . - __rt_restorer
        
        .section .note.GNU-stack, "", @progbits