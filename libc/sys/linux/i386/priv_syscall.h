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
  if((unsigned long) (res) > (unsigned long) (-1024L)) {                \
    (errnum) = -(res);                                                  \
    (res) = -1;                                                         \
  }                                                                     \
} while(0)

#define SYSCALL0_NO_ERRNO(nr, res)                                      \
do {                                                                    \
  asm volatile (                                                        \
    "int $0x80"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr)  /* %1 */                                                \
    : "memory", "cc");                                                  \
} while(0)

#define SYSCALL1_NO_ERRNO(nr, res, arg1)                                \
do {                                                                    \
  asm volatile (                                                        \
    "push %%ebx\n\t"                                                    \
    "movl %2, %%ebx\n\t"                                                \
    "int $0x80\n\t"                                                     \
    "pop %%ebx"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "ri" ((long) (arg1))  /* %2 */                                    \
    : "memory", "cc");                                                  \
} while(0)

#define SYSCALL2_NO_ERRNO(nr, res, arg1, arg2)                          \
do {                                                                    \
  asm volatile (                                                        \
    "push %%ebx\n\t"                                                    \
    "movl %2, %%ebx\n\t"                                                \
    "int $0x80\n\t"                                                     \
    "pop %%ebx"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "ri" ((long) (arg1)), /* %2 */                                    \
      "c" ((long) (arg2))  /* %3 */                                     \
    : "memory", "cc");                                                  \
} while(0)

#define SYSCALL3_NO_ERRNO(nr, res, arg1, arg2, arg3)                    \
do {                                                                    \
  asm volatile (                                                        \
    "push %%ebx\n\t"                                                    \
    "movl %2, %%ebx\n\t"                                                \
    "int $0x80\n\t"                                                     \
    "pop %%ebx"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "ri" ((long) (arg1)), /* %2 */                                    \
      "c" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3))  /* %4 */                                     \
    : "memory", "cc");                                                  \
} while(0)

#define SYSCALL4_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4)              \
do {                                                                    \
  asm volatile (                                                        \
    "push %%ebx\n\t"                                                    \
    "movl %2, %%ebx\n\t"                                                \
    "int $0x80\n\t"                                                     \
    "pop %%ebx"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "0" (nr), /* %1 */                                                \
      "ri" ((long) (arg1)), /* %2 */                                    \
      "c" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3)), /* %4 */                                     \
      "S" ((long) (arg4))  /* %5 */                                     \
    : "memory", "cc");                                                  \
} while(0)

#define SYSCALL5_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5)        \
do {                                                                    \
  asm volatile (                                                        \
    "push %%ebx\n\t"                                                    \
    "movl %2, %%ebx\n\t"                                                \
    "movl %1, %%eax\n\t"                                                \
    "int $0x80\n\t"                                                     \
    "pop %%ebx"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "i" (nr), /* %1 */                                                \
      "0" ((long) (arg1)), /* %2 */                                     \
      "c" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3)), /* %4 */                                     \
      "S" ((long) (arg4)), /* %5 */                                     \
      "D" ((long) (arg5))  /* %6 */                                     \
    : "memory", "cc");                                                  \
} while(0)

#define SYSCALL6_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5, arg6)  \
do {                                                                    \
  long __tmp[2];                                                        \
  __tmp[0] = (long) (arg1);                                             \
  __tmp[1] = (long) (arg6);                                             \
  asm volatile (                                                        \
    "push %%ebx\n\t"                                                    \
    "push %%ebp\n\t"                                                    \
    "movl 0(%2), %%ebx\n\t"                                             \
    "movl 4(%2), %%ebp\n\t"                                             \
    "movl %1, %%eax\n\t"                                                \
    "int $0x80\n\t"                                                     \
    "pop %%ebp\n\t"                                                     \
    "pop %%ebx"                                                         \
    : "=a" (res) /* %0 */                                               \
    : "i" (nr), /* %1 */                                                \
      "0" (__tmp), /* %2 */                                             \
      "c" ((long) (arg2)), /* %3 */                                     \
      "d" ((long) (arg3)), /* %4 */                                     \
      "S" ((long) (arg4)), /* %5 */                                     \
      "D" ((long) (arg5))  /* %6 */                                     \
    : "memory", "cc");                                                  \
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

#define SYSCALL_LL1(hi, lo)     (lo)
#define SYSCALL_LL2(hi, lo)     (hi)

#endif
