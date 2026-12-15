/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_SIGNAL_H
#define _BITS_SIGNAL_H

#include <bits/long_bit.h>
#include <bits/types.h>

#define SS_ONSTACK      1
#define SS_DISABLE      2

#define SI_USER         0
#define SI_KERNEL       128
#define SI_QUEUE        (-1)
#define SI_TIMER        (-2)
#define SI_MESGQ        (-3)
#define SI_ASYNCIO      (-4)
#define SI_SIGIO        (-5)
#define SI_TKILL        (-6)
#define SI_DETHREAD     (-7)
#define SI_ASYNCNL      (-60)

#define ILL_ILLOPC      1
#define ILL_ILLOPN      2
#define ILL_ILLADR      3
#define ILL_ILLTRP      4
#define ILL_PRVOPC      5
#define ILL_PRVREG      6
#define ILL_COPROC      7
#define ILL_BADSTK      8
#define ILL_BADIADDR    9
#define __ILL_BREAK     10
#define __ILL_BNDMOD    11

#define FPE_INTDIV      1
#define FPE_INTOVF      2
#define FPE_FLTDIV      3
#define FPE_FLTOVF      4
#define FPE_FLTUND      5
#define FPE_FLTRES      6
#define FPE_FLTINV      7
#define FPE_FLTSUB      8
#define __FPE_DECOVF    9
#define __FPE_DECDIV    10
#define __FPE_DECERR    11
#define __FPE_INVASC    12
#define __FPE_INVDEC    13
#define FPE_FLTUNK      14
#define FPE_CONDTRAP    15

#define SEGV_MAPERR     1
#define SEGV_ACCERR     2
#define SEGV_BNDERR     3
#define SEGV_PKUERR     4
#define SEGV_ACCADI     5
#define SEGV_ADIDERR    6
#define SEGV_ADIPERR    7
#define SEGV_MTEAERR    8
#define SEGV_MTESERR    9
#define SEGV_CPERR      10

#define BUS_ADRALN      1
#define BUS_ADRERR      2
#define BUS_OBJERR      3
#define BUS_MCEERR_AR   4
#define BUS_MCEERR_AO   5

#define TRAP_BRKPT      1
#define TRAP_TRACE      2
#define TRAP_BRANCH     3
#define TRAP_HWBKPT     4
#define TRAP_UNK        5
#define TRAP_PERF       6

#define CLD_EXITED      1
#define CLD_KILLED      2
#define CLD_DUMPED      3
#define CLD_TRAPPED     4
#define CLD_STOPPED     5
#define CLD_CONTINUED   6

#define POLL_IN         1
#define POLL_OUT        2
#define POLL_MSG        3
#define POLL_ERR        4
#define POLL_PRI        5
#define POLL_HUP        6

#define SYS_SECCOMP     1
#define SYS_USER_DISPATCH 2

#define EMT_TAGOVF      1

#ifdef __x86_64__
#define __ADDR_BND_PKEY_PAD 8
#else
#define __ADDR_BND_PKEY_PAD 4
#endif

union sigval
{
  int sival_int;
  void *sival_ptr;
};

typedef struct
{
  int si_signo;
  int si_code;
  int si_errno;
  union
  {
#if __LONG_BIT == 64
    int __pad[128 / sizeof(int) - 4];
#else
    int __pad[128 / sizeof(int) - 3];
#endif
    struct
    {
      __pid_t __si_pid;
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0)
      __uid32_t __si_uid;
#else
      __old_uid_t __si_uid;
#endif
    } __kill;
    struct
    {
      __timer_t __si_tid;
      int __si_overrun;
      union sigval __si_sigval;
      int __si_sys_private;
    } __timer;
    struct
    {
      __pid_t __si_pid;
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0)
      __uid32_t __si_uid;
#else
      __old_uid_t __si_uid;
#endif
      union sigval __si_sigval;
    } __rt;
    struct
    {
       __pid_t __si_pid;
#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0)
       __uid32_t __si_uid;
#else
      __old_uid_t __si_uid;
#endif
       int __si_status;
       __clock_t __si_utime;
       __clock_t __si_stime;
    } __sigchld;
    struct
    {
      void *__si_addr;
      union
      {
        int __si_trapno;
        short __si_addr_lsb;
        struct
        {
          char __dummy_bnd[__ADDR_BND_PKEY_PAD];
          void *__si_lower;
          void *__si_upper;
        } __addr_bnd;
        struct
        {
          char __dummy_pkey[__ADDR_BND_PKEY_PAD];
          unsigned __si_pkey;
        } __addr_pkey;
        struct
        {
          unsigned long __si_data;
          unsigned __si_type;
          unsigned __si_flags;
        } __perf;
      };
    } __sigfault;
    struct
    {
      long __si_band;
      int __si_fd;
    } __sigpoll;
    struct
    {
      void *__si_call_addr;
      int __si_syscall;
      unsigned int __si_arch;
    } __sigsys;
  } __si_fields;
} siginfo_t;

#define si_pid          __si_fields.__kill.__si_pid
#define si_uid          __si_fields.__kill.__si_uid
#define si_tid          __si_fields.__timer._si_tid
#define si_overrun      __si_fields.__timer.__si_overrun
#define si_sys_private  __si_fields.__timer.__si_sys_private
#define si_value        __si_fields.__rt.__si_sigval
#define si_int          __si_fields.__rt.__si_sigval.sival_int
#define si_ptr          __si_fields.__rt.__si_sigval.sival_ptr
#define si_status       __si_fields.__sigchld.__si_status
#define si_utime        __si_fields.__sigchld.__si_utime
#define si_stime        __si_fields.__sigchld.__si_stime
#define si_addr         __si_fields.__sigfault.__si_addr
#define si_trapno       __si_fields.__sigfault.__si_trapno
#define si_addr_lsb     __si_fields.__sigfault.__si_addr_lsb
#define si_lower        __si_fields.__sigfault.__addr_bnd.__si_lower
#define si_upper        __si_fields.__sigfault.__addr_bnd.__si_upper
#define si_pkey         __si_fields.__sigfault.__addr_pkey.__si_pkey
#define si_perf_data    __si_fields.__sigfault.__perf.__si_data
#define si_perf_type    __si_fields.__sigfault.__perf.__si_type
#define si_perf_flags   __si_fields.__sigfault.__perf.__si_flags
#define si_band         __si_fields.__sigpoll.__si_band
#define si_fd           __si_fields.__sigpoll.__si_fd
#define si_call_addr    __si_fields.__sigsys.__si_call_addr
#define si_syscall      __si_fields.__sigsys.__si_syscall
#define si_arch         __si_fields.__sigsys.__si_arch

#include <bits/arch_signal.h>

#define SIGEV_SIGNAL    0
#define SIGEV_NONE      1
#define SIGEV_THREAD    2
#define SIGEV_THREAD_ID 4

struct sigevent
{
  union sigval sigev_value;
  int sigev_signo;
  int sigev_notify;
  union
  {
    int __pad[(64 - sizeof(union sigval) - sizeof(int) * 2) / sizeof(int)];
    int __sigev_tid;
    struct 
    {
      void (*__sigev_function)(union sigval);
      void *__sigev_attributes;
    } __sigev_thread;
  } __sigev_union;
};

#define sigev_notify_thread_id __sigev_union.__sigev_tid
#define sigev_notify_function __sigev_union.__sigev_thread.__sigev_function
#define sigev_notify_attributes __sigev_union.__sigev_thread.__sigev_attributes

#endif
