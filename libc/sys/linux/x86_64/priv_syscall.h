/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _PRIV_SYSCALL_H
#define _PRIV_SYSCALL_H

#define SYSCALL_SET_ERRNO(res, errnum)                                  \
do {                                                                    \
  if((unsigned long) (res) > (unsigned long) (-1024)) {                 \
    (errnum) = -(res);                                                  \
    (res) = -1;                                                         \
  }                                                                     \
} while(0)

#define SYSCALL0_NO_ERRNO(nr, res)                                      \
do {                                                                    \
  asm volatile (                                                        \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr)  /* %1 */                                                \
    : "memory", "cc", "rcx", "r11");                                    \
} while(0)

#define SYSCALL1_NO_ERRNO(nr, res, arg1)                                \
do {                                                                    \
  asm volatile (                                                        \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "D" ((long) (arg1))  /* %2 */                                     \
    : "memory", "cc", "rcx", "r11");                                    \
} while(0)

#define SYSCALL2_NO_ERRNO(nr, res, arg1, arg2)                          \
do {                                                                    \
  asm volatile (                                                        \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "D" ((long) (arg1)), /* %2 */                                     \
      "S" ((long) (arg2))  /* %3 */                                     \
    : "memory", "cc", "rcx", "r11");                                    \
} while(0)

#define SYSCALL3_NO_ERRNO(nr, res, arg1, arg2, arg3)                    \
do {                                                                    \
  asm volatile (                                                        \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "D" ((long) (arg1)), /* %2 */                                     \
      "S" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3))  /* %4 */                                     \
    : "memory", "cc", "rcx", "r11");                                    \
} while(0)

#define SYSCALL4_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4)              \
do {                                                                    \
  asm volatile (                                                        \
    "movq %5, %%r10\n\t"                                                \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "D" ((long) (arg1)), /* %2 */                                     \
      "S" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3)), /* %4 */                                     \
      "g" ((long) (arg4))  /* %5 */                                     \
    : "memory", "cc", "rcx", "r11", "r10");                             \
} while(0)

#define SYSCALL5_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5)        \
do {                                                                    \
  asm volatile (                                                        \
    "movq %5, %%r10\n\t"                                                \
    "movq %6, %%r8\n\t"                                                 \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "D" ((long) (arg1)), /* %2 */                                     \
      "S" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3)), /* %4 */                                     \
      "g" ((long) (arg4)), /* %5 */                                     \
      "g" ((long) (arg5))  /* %6 */                                     \
    : "memory", "cc", "rcx", "r11", "r10", "r8");                       \
} while(0)

#define SYSCALL6_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5, arg6)  \
do {                                                                    \
  asm volatile (                                                        \
    "movq %5, %%r10\n\t"                                                \
    "movq %6, %%r8\n\t"                                                 \
    "movq %7, %%r9\n\t"                                                 \
    "syscall"                                                           \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "D" ((long) (arg1)), /* %2 */                                     \
      "S" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3)), /* %4 */                                     \
      "g" ((long) (arg4)), /* %5 */                                     \
      "g" ((long) (arg5)), /* %6 */                                     \
      "g" ((long) (arg5))  /* %7 */                                     \
    : "memory", "cc", "rcx", "r11", "r10", "r8", "r9");                 \
} while(0)

#define SYSCALL0(nr, res, errnum)                                       \
do {                                                                    \
  SYSCALL0_NO_ERRNO((nr), (res));                                       \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#define SYSCALL1(nr, res, errnum, arg1)                                 \
do {                                                                    \
  SYSCALL1_NO_ERRNO((nr), (res), (arg1));                               \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#define SYSCALL2(nr, res, errnum, arg1, arg2)                           \
do {                                                                    \
  SYSCALL2_NO_ERRNO((nr), (res), (arg1), (arg2));                       \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#define SYSCALL3(nr, res, errnum, arg1, arg2, arg3)                     \
do {                                                                    \
  SYSCALL3_NO_ERRNO((nr), (res), (arg1), (arg2), (arg3));               \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#define SYSCALL4(nr, res, errnum, arg1, arg2, arg3, arg4)               \
do {                                                                    \
  SYSCALL4_NO_ERRNO((nr), (res), (arg1), (arg2), (arg3), (arg4));       \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#define SYSCALL5(nr, res, errnum, arg1, arg2, arg3, arg4, arg5)         \
do {                                                                    \
  SYSCALL5_NO_ERRNO((nr), (res), (arg1), (arg2), (arg3), (arg4),        \
                                 (arg5));                               \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#define SYSCALL6(nr, res, errnum, arg1, arg2, arg3, arg4, arg5, arg6)   \
do {                                                                    \
  SYSCALL6_NO_ERRNO((nr), (res), (arg1), (arg2), (arg3), (arg4),        \
                                 (arg5), (arg6));                       \
  SYSCALL_SET_ERRNO((res), (errnum));                                   \
} while(0)

#endif
