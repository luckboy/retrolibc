/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_SEM_H
#define _BITS_SEM_H

#include <bits/ipc.h>
#include <bits/long_bit.h>
#include <bits/types.h>

#define SEM_UNDO        0x1000

#define GETPID          11
#define GETVAL          12
#define GETALL          13
#define GETNCNT         14
#define GETZCNT         15
#define SETVAL          16
#define SETALL          17

#define SEM_STAT        18
#define SEM_INFO        19
#define SEM_STAT_ANY    20

#if __LONG_BIT == 64 || defined(__USE_IPC64)
#include <bits/arch_sembuf.h>
#else

struct semid_ds
{
  struct ipc_perm sem_perm;
  __old_time_t sem_otime;
  __old_time_t sem_ctime;
  struct sem *__sem_base;
  struct sem_queue *__sem_pending;
  struct sem_queue **__sem_pending_last;
  struct sem_undo *__undo;
  unsigned short sem_nsems;
};

#endif

struct sembuf
{
  unsigned short sem_num;
  short sem_op;
  short sem_flg;
};

struct seminfo
{
  int semmap;
  int semmni;
  int semmns;
  int semmnu;
  int semmsl;
  int semopm;
  int semume;
  int semusz;
  int semvmx;
  int semaem;
};

#endif
