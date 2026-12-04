/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_SYSCALL_H
#define _BITS_SYSCALL_H

#if defined(__thumb__) || defined(__ARM_EABI__)
#define __SYS_BASE              0
#include <bits/syscall_eabi.h>
#else
#define __SYS_BASE              0x900000
#include <bits/syscall_oabi.h>
#endif

#define SYS_sync_file_range2    SYS_arm_sync_file_range

#define __ARM_SYS_BASE          (__SYS_BASE + 0x0f0000)

#define __ARM_SYS_breakpoint    (__ARM_SYS_BASE + 1)
#define __ARM_SYS_cacheflush    (__ARM_SYS_BASE + 2)
#define __ARM_SYS_usr26         (__ARM_SYS_BASE + 3)
#define __ARM_SYS_usr32         (__ARM_SYS_BASE + 4)
#define __ARM_SYS_set_tls       (__ARM_SYS_BASE + 5)
#define __ARM_SYS_get_tls       (__ARM_SYS_BASE + 6)

#endif
