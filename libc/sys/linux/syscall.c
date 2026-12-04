/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/syscall.h>
#include <errno.h>
#include <stdarg.h>
#include <stddef.h>
#include <bits/config.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <limits.h>
#include "priv_syscall.h"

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
#if LONG_BIT != 64 && defined(__USE_FILE64)
  if(offset % PAGE_SIZE != 0) {
    errno = EINVAL;
    return MAP_FAILED;
  }
  if(offset / PAGE_SIZE > (off_t) ULONG_MAX) {
    errno = EOVERFLOW;
    return MAP_FAILED;
  }
  SYSCALL6(SYS_mmap2, r, errno, addr, len, prot, flags, fd, offset / PAGE_SIZE);
#else
  SYSCALL6(SYS_mmap, r, errno, addr, len, prot, flags, fd, offset);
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
int fstat(int fd, struct stat *buf)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_FILE64)
  SYSCALL2(SYS_fstat64, r, errno, fd, buf);
#else
  SYSCALL2(SYS_fstat, r, errno, fd, buf);
#endif
  return (int) r;
}
#endif

#ifdef L_lstat
int lstat(const char *path, struct stat *buf)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_FILE64)
  SYSCALL2(SYS_lstat64, r, errno, path, buf);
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
int stat(const char *path, struct stat *buf)
{
  long r;
#if LONG_BIT != 64 && defined(__USE_FILE64)
  SYSCALL2(SYS_stat64, r, errno, path, buf);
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
  return r;
}
#endif
