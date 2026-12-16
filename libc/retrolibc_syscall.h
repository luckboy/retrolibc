/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_SYSCALL_H
#define _RETROLIBC_SYSCALL_H

#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/types.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>
#include "retrolibc_config.h"
#include "retrolibc_fcntl.h"
#include "retrolibc_stat.h"
#include "retrolibc_types.h"

#ifndef PAGE_SIZE
#define PAGE_SIZE       (sysconf(_SC_PAGE_SIZE))
#endif

/* sys/types.h */

#ifdef RETROLIBC_SYSCALL
#define blkcnt_t retrolibc_blkcnt_t
#define blksize_t retrolibc_blksize_t
#define dev_t retrolibc_dev_t
#define fsblkcnt_t retrolibc_fsblkcnt_t
#define fsfilcnt_t retrolibc_fsfilcnt_t
#define gid_t retrolibc_gid_t
#define id_t retrolibc_id_t
#define ino_t retrolibc_ino_t
#define key_t retrolibc_key_t
#define mode_t retrolibc_mode_t
#define nlink_t retrolibc_nlink_t
#define off_t retrolibc_off_t
#define pid_t retrolibc_pid_t
#define suseconds_t retrolibc_suseconds_t
#define time_t retrolibc_time_t
#define uid_t retrolibc_uid_t
#define useconds_t retrolibc_useconds_t
#endif

/* sys/mman.h */

int retrolibc_mlock(const void *addr, size_t len);
int retrolibc_mlockall(int flags);
void *retrolibc_mmap(void *addr, size_t len, int prot, int flags, int fd, retrolibc_off_t offset);
int retrolibc_mprotect(void *addr, size_t len, int prot);
void *retrolibc_mremap(void *old_addr, size_t old_len, size_t new_len, int flags, ...);
int retrolibc_msync(void *addr, size_t len, int flags);
int retrolibc_munlock(const void *addr, size_t len);
int retrolibc_munmap(void *addr, size_t len);

#ifdef RETROLIBC_SYSCALL
#define mlock retrolibc_mlock
#define mlockall retrolibc_mlockall
#define mmap retrolibc_mmap
#define mprotect retrolibc_mprotect
#define mremap retrolibc_mremap
#define msync retrolibc_msync
#define munlock retrolibc_munlock
#define munmap retrolibc_munmap
#endif

/* sys/stat.h */

int retrolibc_chmod(const char *path, retrolibc_mode_t mode);
int retrolibc_fchmod(int fd, retrolibc_mode_t mode);
int retrolibc_fstat(int fd, struct retrolibc_stat *buf);
int retrolibc_lstat(const char *path, struct retrolibc_stat *buf);
int retrolibc_mkdir(const char *path, retrolibc_mode_t mode);
int retrolibc_mkfifo(const char *path, retrolibc_mode_t mode);
int retrolibc_mknod(const char *path, retrolibc_mode_t mode, retrolibc_dev_t dev);
int retrolibc_stat(const char *path, struct retrolibc_stat *buf);
retrolibc_mode_t retrolibc_umask(retrolibc_mode_t cmask);

#ifdef RETROLIBC_SYSCALL
#define chmod retrolibc_chmod
#define fchmod retrolibc_fchmod
#define fstat retrolibc_fstat
#define lstat retrolibc_lstat
#define mkdir retrolibc_mkdir
#define mkfifo retrolibc_mkfifo
#define mknod retrolibc_mknod
#define stat retrolibc_stat
#define umask retrolibc_umask
#define statx retrolibc_statx
#define statx_timestamp retrolibc_statx_timestamp
#define __statx_to_stat retrolibc___statx_to_stat
#endif

/* fcntl.h */

int retrolibc_creat(const char *path, retrolibc_mode_t mode);
int retrolibc_fcntl(int fd, int cmd, ...);
int retrolibc_open(const char *path, int oflags, ...);

#ifdef RETROLIBC_SYSCALL
#define flock retrolibc_flock
#define f_owner_ex retrolibc_f_owner_ex
#define creat retrolibc_creat
#define fcntl retrolibc_fcntl
#define open retrolibc_open
#endif

/* unistd.h */

void retrolibc__exit(int status);
int retrolibc_access(const char *path, int amode);
int retrolibc_brk(void *addr);
int retrolibc_chdir(const char *path);
int retrolibc_chown(const char *path, retrolibc_uid_t owner, retrolibc_gid_t group);
int retrolibc_close(int fd);
int retrolibc_dup(int fd);
int retrolibc_dup2(int fd, int fd2);
int retrolibc_execve(const char *path, char *const argv[], char *const envp[]);
int retrolibc_fchown(int fd, retrolibc_uid_t owner, retrolibc_gid_t group);
int retrolibc_fchdir(int fd);
int retrolibc_fdatasync(int fd);
retrolibc_pid_t retrolibc_fork(void);
int retrolibc_fsync(int fd);
int retrolibc_ftruncate(int fd, retrolibc_off_t length);
char *retrolibc_getcwd(char *buf, size_t size);
retrolibc_gid_t retrolibc_getegid(void);
retrolibc_uid_t retrolibc_geteuid(void);
retrolibc_gid_t retrolibc_getgid(void);
int retrolibc_getgroups(int size, retrolibc_gid_t list[]);
retrolibc_pid_t retrolibc_getpgid(retrolibc_pid_t pid);
retrolibc_pid_t retrolibc_getpgrp(void);
retrolibc_pid_t retrolibc_getpid(void);
retrolibc_pid_t retrolibc_getppid(void);
retrolibc_pid_t retrolibc_getsid(retrolibc_pid_t pid);
retrolibc_uid_t retrolibc_getuid(void);
int retrolibc_lchown(const char *path, retrolibc_uid_t owner, retrolibc_gid_t group);
int retrolibc_link(const char *path, const char *path2);
retrolibc_off_t retrolibc_lseek(int fd, retrolibc_off_t offset, int whence);
int retrolibc_nice(int inc);
int retrolibc_pause(void);
int retrolibc_pipe(int fds[2]);
ssize_t retrolibc_read(int fd, void *buf, size_t size);
int retrolibc_readlink(const char *path, char *buf, size_t size);
int retrolibc_rmdir(const char *path);
void *retrolibc_sbrk(intptr_t inc);
int retrolibc_setgid(retrolibc_gid_t gid);
int retrolibc_setpgid(retrolibc_pid_t pid, retrolibc_pid_t pgid);
pid_t retrolibc_setpgrp(void);
int retrolibc_setregid(retrolibc_gid_t rgid, retrolibc_gid_t egid);
int retrolibc_setreuid(retrolibc_uid_t ruid, retrolibc_uid_t euid);
pid_t retrolibc_setsid(void);
int retrolibc_setuid(retrolibc_uid_t uid);
unsigned int retrolibc_sleep(unsigned int seconds);
int retrolibc_symlink(const char *path, const char *path2);
void retrolibc_sync(void);
int retrolibc_truncate(const char *path, retrolibc_off_t length);
int retrolibc_unlink(const char *path);
int retrolibc_usleep(retrolibc_useconds_t useconds);
retrolibc_pid_t retrolibc_vfork(void);
ssize_t retrolibc_write(int fd, const void *buf, size_t size);

#ifdef RETROLIBC_SYSCALL
#define _exit retrolibc__exit
#define access retrolibc_access
#define brk retrolibc_brk
#define chdir retrolibc_chdir
#define chown retrolibc_chown
#define close retrolibc_close
#define dup retrolibc_dup
#define dup2 retrolibc_dup2
#define execve retrolibc_execve
#define fchown retrolibc_fchown
#define fchdir retrolibc_fchdir
#define fdatasync retrolibc_fdatasync
#define fork retrolibc_fork
#define fsync retrolibc_fsync
#define ftruncate retrolibc_ftruncate
#define getcwd retrolibc_getcwd
#define getegid retrolibc_getegid
#define geteuid retrolibc_geteuid
#define getgid retrolibc_getgid
#define getgroups retrolibc_getgroups
#define getpgid retrolibc_getpgid
#define getpgrp retrolibc_getpgrp
#define getpid retrolibc_getpid
#define getppid retrolibc_getppid
#define getsid retrolibc_getsid
#define getuid retrolibc_getuid
#define lchown retrolibc_lchown
#define link retrolibc_link
#define lseek retrolibc_lseek
#define nice retrolibc_nice
#define pause retrolibc_pause
#define pipe retrolibc_pipe
#define read retrolibc_read
#define readlink retrolibc_readlink
#define rmdir retrolibc_rmdir
#define sbrk retrolibc_sbrk
#define setgid retrolibc_setgid
#define setpgid retrolibc_setpgid
#define setpgrp retrolibc_setpgrp
#define setregid retrolibc_setregid
#define setreuid retrolibc_setreuid
#define setsid retrolibc_setsid
#define setuid retrolibc_setuid
#define sleep retrolibc_sleep
#define symlink retrolibc_symlink
#define sync retrolibc_sync
#define truncate retrolibc_truncate
#define unlink retrolibc_unlink
#define usleep retrolibc_usleep
#define vfork retrolibc_vfork
#define write retrolibc_write
#endif

/* nosys_getcwd.c */

char *retrolibc___nosys_getcwd(char *buf, size_t size);

#ifdef RETROLIBC_SYSCALL
#define __nosys_getcwd retrolibc___nosys_getcwd
#endif

#endif
