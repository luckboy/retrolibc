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

#ifdef __thumb__

#define SYSCALL0_NO_ERRNO(nr, res)                                      \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL1_NO_ERRNO(nr, res, arg1)                                \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6),                                                       \
      "r" (__r0)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL2_NO_ERRNO(nr, res, arg1, arg2)                          \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL3_NO_ERRNO(nr, res, arg1, arg2, arg3)                    \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL4_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4)              \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL5_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5)        \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __r4 asm("r4") = (long) (arg5);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3),                                                       \
      "r" (__r4)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL6_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5, arg6)  \
do {                                                                    \
  register long __r6 asm("r6") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __r4 asm("r4") = (long) (arg5);                         \
  register long __r5 asm("r5") = (long) (arg6);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "push {r6, r7}\n\t"                                                 \
    "mov r7, r6\n\t"                                                    \
    "swi 0x0\n\t"                                                       \
    "pop {r6, r7}"                                                      \
    : "=r" (__res_r0)                                                   \
    : "r" (__r6),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3),                                                       \
      "r" (__r4),                                                       \
      "r" (__r5)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#else

#ifdef __ARM_EABI__

#define SYSCALL0_NO_ERRNO(nr, res)                                      \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL1_NO_ERRNO(nr, res, arg1)                                \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7),                                                       \
      "r" (__r0)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL2_NO_ERRNO(nr, res, arg1, arg2)                          \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL3_NO_ERRNO(nr, res, arg1, arg2, arg3)                    \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL4_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4)              \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL5_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5)        \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __r4 asm("r4") = (long) (arg5);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3),                                                       \
      "r" (__r4)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL6_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5, arg6)  \
do {                                                                    \
  register long __r7 asm("r7") = (long) (nr);                           \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __r4 asm("r4") = (long) (arg5);                         \
  register long __r5 asm("r5") = (long) (arg6);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi 0x0"                                                           \
    : "=r" (__res_r0)                                                   \
    : "r" (__r7),                                                       \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3),                                                       \
      "r" (__r4),                                                       \
      "r" (__r5)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#else

#define SYSCALL0_NO_ERRNO(nr, res)                                      \
do {                                                                    \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr)                                                          \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL1_NO_ERRNO(nr, res, arg1)                                \
do {                                                                    \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr),                                                         \
      "r" (__r0)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL2_NO_ERRNO(nr, res, arg1, arg2)                          \
do {                                                                    \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr),                                                         \
      "r" (__r0),                                                       \
      "r" (__r1)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL3_NO_ERRNO(nr, res, arg1, arg2, arg3)                    \
do {                                                                    \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr),                                                         \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL4_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4)              \
do {                                                                    \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr),                                                         \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL5_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5)        \
do {                                                                    \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __r4 asm("r4") = (long) (arg5);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr),                                                         \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3),                                                       \
      "r" (__r4)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#define SYSCALL6_NO_ERRNO(nr, res, arg1, arg2, arg3, arg4, arg5, arg6)  \
do {                                                                    \
  register long __r0 asm("r0") = (long) (arg1);                         \
  register long __r1 asm("r1") = (long) (arg2);                         \
  register long __r2 asm("r2") = (long) (arg3);                         \
  register long __r3 asm("r3") = (long) (arg4);                         \
  register long __r4 asm("r4") = (long) (arg5);                         \
  register long __r5 asm("r5") = (long) (arg6);                         \
  register long __res_r0 asm("r0");                                     \
  asm volatile (                                                        \
    "swi %1"                                                            \
    : "=r" (__res_r0)                                                   \
    : "i" (nr),                                                         \
      "r" (__r0),                                                       \
      "r" (__r1),                                                       \
      "r" (__r2),                                                       \
      "r" (__r3),                                                       \
      "r" (__r4),                                                       \
      "r" (__r5)                                                        \
    : "memory", "lr");                                                  \
  (res) = __res_r0;                                                     \
} while(0)

#endif

#endif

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

#ifdef __ARMEB__
#define SYSCALL_LL1(hi, lo)     (hi)
#define SYSCALL_LL2(hi, lo)     (lo)
#else
#define SYSCALL_LL1(hi, lo)     (lo)
#define SYSCALL_LL2(hi, lo)     (hi)
#endif

#endif
