/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/syscall.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stddef.h>
#ifndef TEST
#include <bits/config.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include "priv_nosys.h"
#else
#define RETROLIBC_SYSCALL
#include "retrolibc_syscall.h"
#endif
#include "priv_syscall.h"

#ifndef LONG_BIT
#define LONG_BIT        __WORDSIZE
#endif

#ifdef TEST
#undef __LINUX_VERSION_CODE
#undef __KERNEL_VERSION
#undef __USE_FILE64
#undef __USE_FS64
#undef __USE_IPC64
#undef __USE_RT_SIGNAL
#undef __USE_TIME64
#define __LINUX_VERSION_CODE RETROLIBC_LINUX_VERSION_CODE
#define __KERNEL_VERSION(a, b, c) RETROLIBC_KERNEL_VERSION((a), (b), (c))
#ifdef RETROLIBC_USE_FILE64
#define __USE_FILE64 1
#endif
#ifdef RETROLIBC_USE_FS64
#define __USE_FS64 1
#endif
#ifdef RETROLIBC_USE_IPC64
#define __USE_IPC64 1
#endif
#ifdef RETROLIBC_USE_RT_SIGNAL
#define __USE_RT_SIGNAL 1
#endif
#ifdef RETROLIBC_USE_TIME64
#define __USE_TIME64 1
#endif
#endif

#ifndef AT_FDCWD
#define AT_FDCWD        (-100)
#endif

#ifndef AT_SYMLINK_NOFOLLOW
#define AT_SYMLINK_NOFOLLOW 0x100
#endif

#ifndef AT_EMPTY_PATH
#define AT_EMPTY_PATH   0x1000
#endif

#ifndef SA_RESTORER
#define SA_RESTORER     0x04000000
#endif

#ifdef TEST
#undef st_atime
#undef st_mtime
#undef st_ctime
#define st_atime st_atime1
#define st_mtime st_mtime1
#define st_ctime st_ctime1
#endif

/* sys/mman.h */

#ifdef L_mlock
int mlock(const void *addr, size_t len)
{
  long r;
  SYSCALL2(SYS_mlock, r, errno, addr, len);
  return (int) r;
}
#endif

#ifdef L_mlockall
int mlockall(int flags)
{
  long r;
  SYSCALL1(SYS_mlock, r, errno, flags);
  return (int) r;
}
#endif

#ifdef L_mmap
void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset)
{
  long r;
#if (LONG_BIT != 64 && defined(__USE_FILE64)) || !defined(SYS_mmap)
  unsigned long pgoffset;
  if(offset % PAGE_SIZE != 0) {
    errno = EINVAL;
    return MAP_FAILED;
  }
#ifdef __USE_FILE64
  if(offset / PAGE_SIZE > (off_t) ULONG_MAX) {
    errno = EOVERFLOW;
    return MAP_FAILED;
  }
#endif
  pgoffset = offset / PAGE_SIZE;
  SYSCALL6(SYS_mmap2, r, errno, addr, len, prot, flags, fd, pgoffset);
#else
#if defined(__i386__) || defined(__arm__)
  long args[6];
  args[0] = (long) addr;
  args[1] = (long) len;
  args[2] = (long) prot;
  args[3] = (long) flags;
  args[4] = (long) fd;
  args[5] = (long) offset;
  SYSCALL1(SYS_mmap, r, errno, args);
#else
  SYSCALL6(SYS_mmap, r, errno, addr, len, prot, flags, fd, offset);
#endif
#endif
  return (void *) r;
}
#endif

#ifdef L_mprotect
int mprotect(void *addr, size_t len, int prot)
{
  long r;
  SYSCALL3(SYS_mprotect, r, errno, addr, len, prot);
  return (int) r;
}
#endif

#ifdef L_mremap
void *mremap(void *old_addr, size_t old_len, size_t new_len, int flags, ...)
{
  void *new_addr = NULL;
  long r;
  if((flags & MREMAP_FIXED) != 0) {
    va_list ap;
    va_start(ap, flags);
    new_addr = va_arg(ap, void *);
    va_end(ap);
  }
  SYSCALL5(SYS_mremap, r, errno, old_addr, old_len, new_len, flags, new_addr);
  return (void *) r;
}
#endif

#ifdef L_msync
int msync(void *addr, size_t len, int flags)
{
  long r;
  SYSCALL3(SYS_msync, r, errno, addr, len, flags);
  return (int) r;
}
#endif

#ifdef L_munlock
int munlock(const void *addr, size_t len)
{
  long r;
  SYSCALL2(SYS_munlock, r, errno, addr, len);
  return (int) r;
}
#endif

#ifdef L_munmap
int munmap(void *addr, size_t len)
{
  long r;
  SYSCALL2(SYS_munmap, r, errno, addr, len);
  return (int) r;
}
#endif

/* sys/resource.h */

#ifdef L_getpriority
int getpriority(int which, id_t who)
{
  long r;
  SYSCALL2(SYS_getpriority, r, errno, which, who);
  return (int) r;
}
#endif

#ifdef L_getrlimit
int getrlimit(int resource, struct rlimit *rlim)
{
  long r;
#if __LONG_BIT == 64 || defined(__USE_FILE64)
  int saved_errno = errno;
  SYSCALL4(SYS_prlimit64, r, errno, 0, resource, NULL, rlim);
  if(r == -1 && errno == ENOSYS) {
    struct __old_rlimit ok_rlim;
    errno = saved_errno;
#if (__LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0) && defined(SYS_ugetrlimit)) || !defined(SYS_getrlimit)
    SYSCALL2(SYS_ugetrlimit, r, errno, resource, &ok_rlim);
#else
    SYSCALL2(SYS_getrlimit, r, errno, resource, &ok_rlim);
#endif
    if(r != -1) {
      rlim->rlim_cur = (ok_rlim.rlim_cur == __OLD_RLIM_INFINITY ? RLIM_INFINITY : ok_rlim.rlim_cur);
      rlim->rlim_max = (ok_rlim.rlim_max == __OLD_RLIM_INFINITY ? RLIM_INFINITY : ok_rlim.rlim_max);
    }
  }
#else
#if (__LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 4, 0) && defined(SYS_ugetrlimit)) || !defined(SYS_getrlimit)
  SYSCALL2(SYS_ugetrlimit, r, errno, resource, rlim);
#else
  SYSCALL2(SYS_getrlimit, r, errno, resource, rlim);
#endif
#endif
  return (int) r;
}
#endif

#ifdef L_getpriority
int getrusage(int who, struct rusage *usage)
{
  long r;
  SYSCALL2(SYS_getrusage, r, errno, who, usage);
  return (int) r;
}
#endif

#ifdef L_setpriority
int setpriority(int which, id_t who, int nice)
{
  long r;
  SYSCALL3(SYS_setpriority, r, errno, which, who, nice);
  return (int) r;
}
#endif

#ifdef L_setrlimit
int setrlimit(int resource, const struct rlimit *rlim)
{
  long r;
#if __LONG_BIT == 64 || defined(__USE_FILE64)
  int saved_errno = errno;
  SYSCALL4(SYS_prlimit64, r, errno, 0, resource, rlim, NULL);
  if(r == -1 && errno == ENOSYS) {
    struct __old_rlimit ok_rlim;
    errno = saved_errno;
    ok_rlim.rlim_cur = (rlim->rlim_cur > __OLD_RLIM_INFINITY ? __OLD_RLIM_INFINITY : rlim->rlim_cur);
    ok_rlim.rlim_max = (rlim->rlim_max > __OLD_RLIM_INFINITY ? __OLD_RLIM_INFINITY : rlim->rlim_max);
    SYSCALL2(SYS_setrlimit, r, errno, resource, &ok_rlim);
  }
#else
  SYSCALL2(SYS_setrlimit, r, errno, resource, rlim);
#endif
  return (int) r;
}
#endif

/* sys/stat.h */

#ifdef L_chmod
int chmod(const char *path, mode_t mode)
{
  long r;
  SYSCALL2(SYS_chmod, r, errno, path, mode);
  return (int) r;
}
#endif

#ifdef L_fchmod
int fchmod(int fd, mode_t mode)
{
  long r;
  SYSCALL2(SYS_fchmod, r, errno, fd, mode);
  return (int) r;
}
#endif

#ifdef L_fstat

#if LONG_BIT != 64 && defined(__USE_FILE64) && defined(__USE_TIME64)
void __statx_to_stat(const struct statx *stx_buf, struct stat *buf);
#endif

int fstat(int fd, struct stat *buf)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_FILE64)
#ifdef __USE_TIME64
  struct statx stx_buf;
  const char *path = "";
  SYSCALL5(SYS_statx, r, errno, fd, path, AT_EMPTY_PATH, STATX_BASIC_STATS, &stx_buf);
  if(r != -1) __statx_to_stat(&stx_buf, buf);
#else
  SYSCALL2(SYS_fstat64, r, errno, fd, buf);
#endif
#else
  SYSCALL2(SYS_fstat, r, errno, fd, buf);
#endif
  return (int) r;
}

#endif

#ifdef L_lstat

#if LONG_BIT != 64 && defined(__USE_FILE64) && defined(__USE_TIME64)
void __statx_to_stat(const struct statx *stx_buf, struct stat *buf);
#endif

int lstat(const char *path, struct stat *buf)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_FILE64)
#ifdef __USE_TIME64
  struct statx stx_buf;
  SYSCALL5(SYS_statx, r, errno, AT_FDCWD, path, AT_SYMLINK_NOFOLLOW, STATX_BASIC_STATS, &stx_buf);
  if(r != -1) __statx_to_stat(&stx_buf, buf);
#else
  SYSCALL2(SYS_lstat64, r, errno, path, buf);
#endif
#else
  SYSCALL2(SYS_lstat, r, errno, path, buf);
#endif
  return (int) r;
}

#endif

#ifdef L_mkdir
int mkdir(const char *path, mode_t mode)
{
  long r;
  SYSCALL2(SYS_mkdir, r, errno, path, mode);
  return (int) r;
}
#endif

#ifdef L_mkfifo
int mkfifo(const char *path, mode_t mode)
{ return mknod(path, mode | S_IFIFO, 0); }
#endif

#ifdef L_mknod
int mknod(const char *path, mode_t mode, dev_t dev)
{
  long r;
  SYSCALL3(SYS_mknod, r, errno, path, mode, dev);
  return (int) r;
}
#endif

#ifdef L_stat

#if LONG_BIT != 64 && defined(__USE_FILE64) && defined(__USE_TIME64)
void __statx_to_stat(const struct statx *stx_buf, struct stat *buf)
{
  buf->st_dev = makedev(stx_buf->stx_dev_major, stx_buf->stx_dev_minor);
  buf->st_ino = stx_buf->stx_ino;
  buf->st_nlink = stx_buf->stx_nlink;
  buf->st_mode = stx_buf->stx_mode;
  buf->st_uid = stx_buf->stx_uid;
  buf->st_gid = stx_buf->stx_gid;
  buf->st_rdev = makedev(stx_buf->stx_rdev_major, stx_buf->stx_rdev_minor);
  buf->st_size = stx_buf->stx_size;
  buf->st_blksize = stx_buf->stx_blksize;
  buf->st_blocks = stx_buf->stx_blocks;
  buf->st_atime = stx_buf->stx_atime.tv_sec;
  buf->st_atimensec = stx_buf->stx_atime.tv_nsec;
  buf->st_mtime = stx_buf->stx_mtime.tv_sec;
  buf->st_mtimensec = stx_buf->stx_mtime.tv_nsec;
  buf->st_ctime = stx_buf->stx_ctime.tv_sec;
  buf->st_ctimensec = stx_buf->stx_ctime.tv_nsec;
}
#endif

int stat(const char *path, struct stat *buf)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_FILE64)
#ifdef __USE_TIME64
  struct statx stx_buf;
  SYSCALL5(SYS_statx, r, errno, AT_FDCWD, path, 0, STATX_BASIC_STATS, &stx_buf);
  if(r != -1) __statx_to_stat(&stx_buf, buf);
#else
  SYSCALL2(SYS_stat64, r, errno, path, buf);
#endif
#else
  SYSCALL2(SYS_stat, r, errno, path, buf);
#endif
  return (int) r;
}

#endif

#ifdef L_umask
mode_t umask(mode_t cmask)
{
  long r;
  SYSCALL1_NO_ERRNO(SYS_umask, r, cmask);
  return (mode_t) r;
}
#endif

/* sys/time.h */

#ifdef L_getitimer
int getitimer(int which, struct itimerval *value)
{
  long r;
  SYSCALL2(SYS_getitimer, r, errno, which, value);
  return r;
}
#endif

#ifdef L_setitimer
int setitimer(int which, const struct itimerval *new_value, struct itimerval *old_value)
{
  long r;
  SYSCALL3(SYS_setitimer, r, errno, which, new_value, old_value);
  return r;
}
#endif

#ifdef L_gettimeofday
int gettimeofday(struct timeval *tv, void *tz)
{
  struct timespec ts;
  if(tv == NULL) return 0;
  if(clock_gettime(CLOCK_REALTIME, &ts) == -1) return -1;
  tv->tv_sec = ts.tv_sec;
  tv->tv_usec = ts.tv_nsec / 1000;
  return 0;
}
#endif

#ifdef L_select
int select(int nfds, fd_set *rfds, fd_set *wfds, fd_set *efds, struct timeval *timeout)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_TIME64)
  struct __old_timeval ok_timeout;
  struct __old_timeval *ok_p = NULL;
#if (__LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 0, 0) && defined(SYS__newselect)) || !defined(SYS_select)
  if(timeout != NULL) {
    if(timeout->tv_sec > LONG_MAX || timeout->tv_sec < LONG_MIN) {
      errno = EOVERFLOW;
      return -1;
    }
    ok_timeout.tv_sec = (__old_time_t) (timeout->tv_sec);
    ok_timeout.tv_usec = (long) (timeout->tv_usec);
    ok_p = &ok_timeout;
  }
  SYSCALL5(SYS__newselect, r, errno, nfds, rfds, wfds, efds, ok_p);
#else
#if defined(__i386__) || defined(__arm__)
  long args[5];
  if(timeout != NULL) {
    if(timeout->tv_sec > LONG_MAX || timeout->tv_sec < LONG_MIN) {
      errno = EOVERFLOW;
      return -1;
    }
    ok_timeout.tv_sec = (__old_time_t) (timeout->tv_sec);
    ok_timeout.tv_usec = (long) (timeout->tv_usec);
    ok_p = &ok_timeout;
  }
  args[0] = (long) nfds;
  args[1] = (long) rfds;
  args[2] = (long) wfds;
  args[3] = (long) efds;
  args[4] = (long) ok_p;
  SYSCALL1(SYS_select, r, errno, args);
#else
  if(timeout != NULL) {
    if(timeout->tv_sec > LONG_MAX || timeout->tv_sec < LONG_MIN) {
      errno = EOVERFLOW;
      return -1;
    }
    ok_timeout.tv_sec = (__old_time_t) (timeout->tv_sec);
    ok_timeout.tv_usec = (long) (timeout->tv_usec);
    ok_p = &ok_timeout;
  }
  SYSCALL5(SYS_select, r, errno, nfds, rfds, wfds, efds, ok_p);
#endif
#endif
  if(timeout != NULL) {
    timeout->tv_sec = ok_timeout.tv_sec;
    timeout->tv_usec = ok_timeout.tv_usec;
  }
#else
#if (__LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 0, 0) && defined(SYS__newselect)) || !defined(SYS_select)
  SYSCALL5(SYS__newselect, r, errno, nfds, rfds, wfds, efds, timeout);
#else
#if defined(__i386__) || defined(__arm__)
  long args[5];
  args[0] = (long) nfds;
  args[1] = (long) rfds;
  args[2] = (long) wfds;
  args[3] = (long) efds;
  args[4] = (long) timeout;
  SYSCALL1(SYS_select, r, errno, args);
#else
  SYSCALL5(SYS_select, r, errno, nfds, rfds, wfds, efds, timeout);
#endif
#endif
#endif
  return (int) r;
}
#endif

#ifdef L_utimes
int utimes(const char *path, const struct timeval times[2])
{
  long r;
#if LONG_BIT != 64 && defined(__USE_TIME64)
  struct timespec k_times[2];
  struct timespec *k_p = NULL;
  int saved_errno = errno;
  if(times != NULL) {
    k_times[0].tv_sec = times[0].tv_sec;
    k_times[0].tv_nsec = times[0].tv_usec * 1000;
    k_times[1].tv_sec = times[1].tv_sec;
    k_times[1].tv_nsec = times[1].tv_usec * 1000;
    k_p = k_times;
  }
  SYSCALL4(SYS_utimensat_time64, r, errno, AT_FDCWD, path, k_p, 0);
  if(r == -1 && errno == ENOSYS) {
    struct __old_timeval ok_times[2];
    struct __old_timeval *ok_p = NULL;
    errno = saved_errno;
    if(times != NULL) {
      ok_times[0].tv_sec = times[0].tv_sec;
      ok_times[0].tv_usec = times[0].tv_usec;
      ok_times[1].tv_sec = times[1].tv_sec;
      ok_times[1].tv_usec = times[1].tv_usec;
      ok_p = ok_times;
    }
    SYSCALL2(SYS_utimes, r, errno, path, ok_p);
  }
#else
  SYSCALL2(SYS_utimes, r, errno, path, times);
#endif
  return (int) r;
}
#endif

/* sys/wait.h */

#ifdef L_wait
pid_t wait(int *wstatus)
{ return waitpid(-1, wstatus, 0); }
#endif

#ifdef L_wait3
pid_t wait3(int *wstatus, int options, struct rusage *usage)
{
  long r;
  SYSCALL4(SYS_wait4, r, errno, -1, wstatus, options, usage);
  return (pid_t) r;
}
#endif

#ifdef L_waitpid
pid_t waitpid(pid_t pid, int *wstatus, int options)
{
  long r;
  SYSCALL4(SYS_wait4, r, errno, pid, wstatus, options, NULL);
  return r;
}
#endif

/* fcntl.h */

#ifdef L_creat
int creat(const char *path, mode_t mode)
{ return open(path, O_WRONLY | O_CREAT | O_TRUNC, mode); }
#endif

#ifdef L_fcntl
int fcntl(int fd, int cmd, ...)
{
  va_list ap;
  long arg, r;
  va_start(ap, cmd);
  arg = va_arg(ap, long);
  va_end(ap);
#if LONG_BIT != 64 && __USE_FILE64
  if(cmd == F_SETFL) arg |= O_LARGEFILE;
#endif
  SYSCALL3(SYS_fcntl, r, errno, fd, cmd, arg);
  return (int) r;
}
#endif

#ifdef L_open
int open(const char *path, int oflags, ...)
{
  mode_t mode = 0;
  long r;
  if((oflags & O_CREAT) != 0 || (oflags & O_TMPFILE) == O_TMPFILE) {
    va_list ap;
    va_start(ap, oflags);
    mode = (mode_t) va_arg(ap, unsigned);
    va_end(ap);
  }
#if LONG_BIT != 64 && __USE_FILE64
  oflags |= O_LARGEFILE;
#endif
  SYSCALL3(SYS_open, r, errno, path, oflags, mode);
  return (int) r;
}
#endif

/* signal.h */

#ifdef L_kill
int kill(pid_t pid, int sig)
{
  long r;
  SYSCALL2(SYS_kill, r, errno, pid, sig);
  return (int) r;
}
#endif

#ifdef L_sigaction

#if defined(__x86_64__) || defined(__USE_RT_SIGNAL)
void __rt_restorer(void);
#ifdef SYS_sigreturn
void __restorer(void);
#endif
#else
void __restorer(void);
#endif

int sigaction(int sig, const struct sigaction *new_act, struct sigaction *old_act)
{
  long r;
  struct sigaction k_new_act;
#if defined(__x86_64__) || defined(__USE_RT_SIGNAL)
   if(new_act != NULL) {
     k_new_act = *new_act;
     k_new_act.sa_flags |= SA_RESTORER;
#ifdef SYS_sigreturn
     k_new_act.sa_restorer = ((k_new_act.sa_flags & SA_SIGINFO) != 0 ? &__rt_restorer : &__restorer);
#else
     k_new_act.sa_restorer = &__rt_restorer;
#endif
     new_act = &k_new_act;
   }
   SYSCALL4(SYS_rt_sigaction, r, errno, sig, new_act, old_act, sizeof(sigset_t));
#else
   if(new_act != NULL) {
     k_new_act = *new_act;
     k_new_act.sa_flags |= SA_RESTORER;
     k_new_act.sa_restorer = &__restorer;
     new_act = &k_new_act;
   }
   SYSCALL3(SYS_sigaction, r, errno, sig, new_act, old_act);
#endif
  return (int) r;
}

#endif

#ifdef L_sigaltstack
int sigaltstack(const stack_t *new_ss, stack_t *old_ss)
{
  long r;
  SYSCALL2(SYS_sigaltstack, r, errno, new_ss, old_ss);
  return (int) r;
}
#endif

#ifdef L_sigpending
int sigpending(sigset_t *set)
{
  long r;
#if defined(__x86_64__) || defined(__USE_RT_SIGNAL)
  SYSCALL2(SYS_rt_sigpending, r, errno, set, sizeof(sigset_t));
#else
  SYSCALL1(SYS_sigpending, r, errno, set);
#endif
  return (int) r;
}
#endif

#ifdef L_sigprocmask
int sigprocmask(int how, const sigset_t *new_set, sigset_t *old_set)
{
  long r;
#if defined(__x86_64__) || defined(__USE_RT_SIGNAL)
  SYSCALL4(SYS_rt_sigprocmask, r, errno, how, new_set, old_set, sizeof(sigset_t));
#else
  SYSCALL3(SYS_sigprocmask, r, errno, how, new_set, old_set);
#endif
  return (int) r;
}
#endif

#ifdef L_sigsuspend
int sigsuspend(const sigset_t *sigmask)
{
  long r;
#if defined(__x86_64__) || defined(__USE_RT_SIGNAL)
  SYSCALL2(SYS_rt_sigsuspend, r, errno, sigmask, sizeof(sigset_t));
#else
  SYSCALL1(SYS_sigsuspend, r, errno, sigmask);
#endif
  return (int) r;
}
#endif

/* time.h */

#ifdef L_clock_getres
int clock_getres(clockid_t clock_id, struct timespec *res)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_TIME64)
  SYSCALL2(SYS_clock_getres_time64, r, errno, clock_id, res);
#else
  SYSCALL2(SYS_clock_getres, r, errno, clock_id, res);
#endif
  return (int) r;
}
#endif

#ifdef L_clock_gettime
int clock_gettime(clockid_t clock_id, struct timespec *ts)
{
  long r;
  int saved_errno = errno;
#if LONG_BIT != 64 && defined(__USE_TIME64)
  SYSCALL2(SYS_clock_gettime64, r, errno, clock_id, ts);
#else
  SYSCALL2(SYS_clock_gettime, r, errno, clock_id, ts);
#endif
  if(r == -1 && errno == ENOSYS) {
    struct __old_timeval ok_tv;
    errno = saved_errno;
    if(clock_id != CLOCK_REALTIME) {
      errno = EINVAL;
      return -1;
    }
    SYSCALL2(SYS_gettimeofday, r, errno, &ok_tv, NULL);
    if(r != -1) {
      ts->tv_sec = ok_tv.tv_sec;
      ts->tv_nsec = ok_tv.tv_usec * 1000;
    }
  }
  return (int) r;
}
#endif

#ifdef L_clock_settime
int clock_settime(clockid_t clock_id, const struct timespec *ts)
{
  long r;
  int saved_errno = errno;
#if LONG_BIT != 64 && defined(__USE_TIME64)
  SYSCALL2(SYS_clock_settime64, r, errno, clock_id, ts);
#else
  SYSCALL2(SYS_clock_settime, r, errno, clock_id, ts);
#endif
  if(r == -1 && errno == ENOSYS) {
    struct __old_timeval ok_tv;
    errno = saved_errno;
    if(clock_id != CLOCK_REALTIME) {
      errno = EINVAL;
      return -1;
    }
    ok_tv.tv_sec = ts->tv_sec;
    ok_tv.tv_usec = ts->tv_nsec / 1000;
    SYSCALL2(SYS_settimeofday, r, errno, &ok_tv, NULL);
  }
  return (int) r;
}
#endif

#ifdef L_nanosleep
int nanosleep(const struct timespec *rqts, struct timespec *rmts)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_TIME64)
  struct __old_timespec ok_rqts;
  struct __old_timespec ok_rmts;
  struct __old_timespec *ok_p = NULL;
  if(rqts->tv_sec > LONG_MAX || rqts->tv_sec < LONG_MIN) {
    errno = EOVERFLOW;
    return -1;
  }
  ok_rqts.tv_sec = rqts->tv_sec;
  ok_rqts.tv_nsec = rqts->tv_nsec;
  if(rmts != NULL) ok_p = &ok_rmts;
  SYSCALL2(SYS_nanosleep, r, errno, &ok_rqts, ok_p);
  if(r != -1 && rmts != NULL) {
    rmts->tv_sec = ok_rmts.tv_sec;
    rmts->tv_nsec = ok_rmts.tv_nsec;
  }
#else
  SYSCALL2(SYS_nanosleep, r, errno, rqts, rmts);
#endif
  return (int) r;
}
#endif

/* unistd.h */

#ifdef L_exit
void _exit(int status)
{
  long r;
  SYSCALL1_NO_ERRNO(SYS_exit, r, status);
}
#endif

#ifdef L_access
int access(const char *path, int amode)
{
  long r;
  SYSCALL2(SYS_access, r, errno, path, amode);
  return (int) r;
}
#endif

#ifdef L_brk
int brk(void *addr)
{
  /* TODO */
  errno = ENOSYS;
  return -1;
}
#endif

#ifdef L_chdir
int chdir(const char *path)
{
  long r;
  SYSCALL1(SYS_chdir, r, errno, path);
  return (int) r;
}
#endif

#ifdef L_chown 
int chown(const char *path, uid_t owner, gid_t group)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL3(SYS_chown32, r, errno, path, owner, group);
#else
  SYSCALL3(SYS_chown, r, errno, path, owner, group);
#endif
  return (int) r;
}
#endif

#ifdef L_close
int close(int fd)
{
  long r;
  SYSCALL1(SYS_close, r, errno, fd);
  return (int) r;
}
#endif

#ifdef L_dup
int dup(int fd)
{
  long r;
  SYSCALL1(SYS_dup, r, errno, fd);
  return (int) r;
}
#endif

#ifdef L_dup2
int dup2(int fd, int fd2)
{
  long r;
  SYSCALL2(SYS_dup2, r, errno, fd, fd2);
  return (int) r;
}
#endif

#ifdef L_execve
int execve(const char *path, char *const argv[], char *const envp[])
{
  long r;
  SYSCALL3(SYS_execve, r, errno, path, argv, envp);
  return (int) r;
}
#endif

#ifdef L_fchown
int fchown(int fd, uid_t owner, gid_t group)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL3(SYS_fchown32, r, errno, fd, owner, group);
#else
  SYSCALL3(SYS_fchown, r, errno, fd, owner, group);
#endif
  return (int) r;
}
#endif

#ifdef L_fchdir
int fchdir(int fd)
{
  long r;
  SYSCALL1(SYS_fchdir, r, errno, fd);
  return (int) r;
}
#endif

#ifdef L_fdatasync
int fdatasync(int fd)
{
  long r;
  SYSCALL1(SYS_fdatasync, r, errno, fd);
  return (int) r;
}
#endif

#ifdef L_fork
pid_t fork(void)
{
  long r;
  SYSCALL0(SYS_fork, r, errno);
  return (pid_t) r;
}
#endif

#ifdef L_fsync
int fsync(int fd)
{
  long r;
  SYSCALL1(SYS_fsync, r, errno, fd);
  return (int) r;
}
#endif

#ifdef L_ftruncate
int ftruncate(int fd, off_t length)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  unsigned hi = length >> 32;
  unsigned lo = length & 0xffffffffU;
#if defined(__arm__) && defined(__ARM_EABI__)
  SYSCALL4(SYS_ftruncate64, r, errno, fd, 0, SYSCALL_LL1(hi, lo), SYSCALL_LL2(hi, lo));
#else
  SYSCALL3(SYS_ftruncate64, r, errno, fd, SYSCALL_LL1(hi, lo), SYSCALL_LL2(hi, lo));
#endif
#else
  SYSCALL2(SYS_ftruncate, r, errno, fd, length);
#endif
  return (int) r;
}
#endif

#ifdef L_getcwd
char *getcwd(char *buf, size_t size)
{
  long r;
  int saved_errno = errno;
  SYSCALL2(SYS_getcwd, r, errno, buf, size);
  if(r == -1 && errno == ENOSYS) {
    errno = saved_errno;
    return __nosys_getcwd(buf, size);
  }
  return r != -1 ? buf : NULL;
}
#endif

#ifdef L_getegid
gid_t getegid(void)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL0_NO_ERRNO(SYS_getegid32, r);
#else
  SYSCALL0_NO_ERRNO(SYS_getegid, r);
#endif
  return (gid_t) r;
}
#endif

#ifdef L_geteuid
uid_t geteuid(void)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL0_NO_ERRNO(SYS_getegid32, r);
#else
  SYSCALL0_NO_ERRNO(SYS_getegid, r);
#endif
  return (uid_t) r;
}
#endif

#ifdef L_getgid
gid_t getgid(void)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL0_NO_ERRNO(SYS_getgid32, r);
#else
  SYSCALL0_NO_ERRNO(SYS_getgid, r);
#endif
  return (gid_t) r;
}
#endif

#ifdef L_getgroups
int getgroups(int size, gid_t list[])
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL2(SYS_getgroups32, r, errno, size, list);
#else
  SYSCALL2(SYS_getgroups, r, errno, size, list);
#endif
  return (int) r;
}
#endif

#ifdef L_getpgid
pid_t getpgid(pid_t pid)
{
  long r;
  SYSCALL1(SYS_getpgid, r, errno, pid);
  return (pid_t) r;
}
#endif

#ifdef L_getpgrp
pid_t getpgrp(void)
{
  long r;
  SYSCALL0_NO_ERRNO(SYS_getpgrp, r);
  return (pid_t) r;
}
#endif

#ifdef L_getpid
pid_t getpid(void)
{
  long r;
  SYSCALL0_NO_ERRNO(SYS_getpid, r);
  return (pid_t) r;
}
#endif

#ifdef L_getppid
pid_t getppid(void)
{
  long r;
  SYSCALL0_NO_ERRNO(SYS_getppid, r);
  return (pid_t) r;
}
#endif

#ifdef L_getsid
pid_t getsid(pid_t pid)
{
  long r;
  SYSCALL1(SYS_getsid, r, errno, pid);
  return (pid_t) r;
}
#endif

#ifdef L_getuid
uid_t getuid(void)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL0_NO_ERRNO(SYS_getuid32, r);
#else
  SYSCALL0_NO_ERRNO(SYS_getuid, r);
#endif
  return (uid_t) r;
}
#endif

#ifdef L_lchown
int lchown(const char *path, uid_t owner, gid_t group)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL3(SYS_lchown32, r, errno, path, owner, group);
#else
  SYSCALL3(SYS_lchown, r, errno, path, owner, group);
#endif
  return (int) r;
}
#endif

#ifdef L_link
int link(const char *path, const char *path2)
{
  long r;
  SYSCALL2(SYS_link, r, errno, path, path2);
  return (int) r;
}
#endif

#ifdef L_lseek
off_t lseek(int fd, off_t offset, int whence)
{
#if LONG_BIT != 64 && __USE_FILE64
  long r;
  off_t ret_offset;
  unsigned hi = offset >> 32;
  unsigned lo = offset & 0xffffffffU;
  SYSCALL5(SYS__llseek, r, errno, fd, hi, lo, &ret_offset, whence);
  return r != -1 ? ret_offset : (off_t) -1;
#else
  long r;
  SYSCALL3(SYS_lseek, r, errno, fd, offset, whence);
  return (off_t) r;
#endif
}
#endif

#ifdef L_nice
int nice(int inc)
{
  /* TODO */
  errno = ENOSYS;
  return -1;
}
#endif

#ifdef L_pause
int pause(void)
{
  long r;
  SYSCALL0(SYS_pause, r, errno);
  return (int) r;
}
#endif

#ifdef L_pipe
int pipe(int fds[2])
{
  long r;
  SYSCALL1(SYS_pipe, r, errno, fds);
  return (int) r;
}
#endif

#ifdef L_read
ssize_t read(int fd, void *buf, size_t size)
{
  long r;
  SYSCALL3(SYS_read, r, errno, fd, buf, size);
  return (ssize_t) r;
}
#endif

#ifdef L_readlink
int readlink(const char *path, char *buf, size_t size)
{
  long r;
  SYSCALL3(SYS_readlink, r, errno, path, buf, size);
  return (int) r;
}
#endif

#ifdef L_rmdir
int rmdir(const char *path)
{
  long r;
  SYSCALL1(SYS_rmdir, r, errno, path);
  return (int) r;
}
#endif

#ifdef L_sbrk
void *sbrk(intptr_t inc)
{
  /* TODO */
  errno = ENOSYS;
  return (void *) (-1);
}
#endif

#ifdef L_setgid
int setgid(gid_t gid)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL1(SYS_setgid32, r, errno, gid);
#else
  SYSCALL1(SYS_setgid, r, errno, gid);
#endif
  return (int) r;
}
#endif

#ifdef L_setpgid
int setpgid(pid_t pid, pid_t pgid)
{
  long r;
  SYSCALL2(SYS_setpgid, r, errno, pid, pgid);
  return (int) r;
}
#endif

#ifdef L_setpgrp
pid_t setpgrp(void)
{ return setpgid(0, 0); }
#endif

#ifdef L_setregid
int setregid(gid_t rgid, gid_t egid)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL2(SYS_setregid32, r, errno, rgid, egid);
#else
  SYSCALL2(SYS_setregid, r, errno, rgid, egid);
#endif
  return (int) r;
}
#endif

#ifdef L_setreuid
int setreuid(uid_t ruid, uid_t euid)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL2(SYS_setreuid32, r, errno, ruid, euid);
#else
  SYSCALL2(SYS_setreuid, r, errno, ruid, euid);
#endif
  return (int) r;
}
#endif

#ifdef L_setsid
pid_t setsid(void)
{
  long r;
  SYSCALL0(SYS_setsid, r, errno);
  return (int) r;
}
#endif

#ifdef L_setuid
int setuid(uid_t uid)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  SYSCALL1(SYS_setuid32, r, errno, uid);
#else
  SYSCALL1(SYS_setuid, r, errno, uid);
#endif
  return (int) r;
}
#endif

#ifdef L_sleep
unsigned int sleep(unsigned int seconds)
{
  /* TODO */
  errno = ENOSYS;
  return 0;
}
#endif

#ifdef L_symlink
int symlink(const char *path, const char *path2)
{
  long r;
  SYSCALL2(SYS_symlink, r, errno, path, path2);
  return (int) r;
}
#endif

#ifdef L_sync
void sync(void)
{
  long r;
  SYSCALL0_NO_ERRNO(SYS_sync, r);
}
#endif

#ifdef L_truncate
int truncate(const char *path, off_t length)
{
  long r;
#if LONG_BIT != 64 && __USE_FILE64
  unsigned hi = length >> 32;
  unsigned lo = length & 0xffffffffU;
#if defined(__arm__) && defined(__ARM_EABI__)
  SYSCALL4(SYS_truncate64, r, errno, path, 0, SYSCALL_LL1(hi, lo), SYSCALL_LL2(hi, lo));
#else
  SYSCALL3(SYS_truncate64, r, errno, path, SYSCALL_LL1(hi, lo), SYSCALL_LL2(hi, lo));
#endif
#else
  SYSCALL2(SYS_truncate, r, errno, path, length);
#endif
  return (int) r;
}
#endif

#ifdef L_unlink
int unlink(const char *path)
{
  long r;
  SYSCALL1(SYS_unlink, r, errno, path);
  return (int) r;
}
#endif

#ifdef L_usleep
int usleep(useconds_t useconds)
{
  /* TODO */
  errno = ENOSYS;
  return -1;
}
#endif

#ifdef L_vfork
pid_t vfork(void)
{ return fork(); }
#endif

#ifdef L_write
ssize_t write(int fd, const void *buf, size_t size)
{
  long r;
  SYSCALL3(SYS_write, r, errno, fd, buf, size);
  return (ssize_t) r;
}
#endif
