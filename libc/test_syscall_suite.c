/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/mman.h>
#include <sys/stat.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <CUnit/Basic.h>
#include "retrolibc_syscall.h"
#include "test_file_helpers.h"

static int initialize_syscall(void)
{ return 0; }

static int cleanup_syscall(void)
{
  clean_current_dir();
  return 0;
}

/* sys/mman.h */

static void test_mmap_maps_file_to_memory_and_munmap_unmaps(void)
{
  char *s;
  char *t;
  const char *s2 = "abc";
  const char *s3 = "def";
  char *p;
  size_t i, n, page_size = PAGE_SIZE;
  int fd;
  clean_current_dir();
  s = malloc(PAGE_SIZE * 3 + 1);
  CU_ASSERT_PTR_NOT_NULL_FATAL(s);
  memset(s, 'X', PAGE_SIZE * 3);
  n = PAGE_SIZE * 2;
  for(i = 0; i < n; i++) s[page_size + i] = s2[i % 3];
  s[PAGE_SIZE * 3] = '\0';
  CU_ASSERT_FATAL(write_to_file("test.txt", s));
  fd = retrolibc_open("test.txt", O_RDWR);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  p = retrolibc_mmap(NULL, PAGE_SIZE * 2, PROT_READ | PROT_WRITE, MAP_SHARED, fd, PAGE_SIZE);
  CU_ASSERT_PTR_NOT_EQUAL_FATAL(p, MAP_FAILED);
  CU_ASSERT_EQUAL(memcmp(p, s + PAGE_SIZE, PAGE_SIZE), 0);
  for(i = 0; i < n; i++) p[i] = s3[i % 3];
  CU_ASSERT_EQUAL(retrolibc_munmap(p, PAGE_SIZE * 2), 0)
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
  t = malloc(PAGE_SIZE * 3 + 1);
  CU_ASSERT_PTR_NOT_NULL_FATAL(t);
  memset(t, 'X', PAGE_SIZE * 2);
  for(i = 0; i < n; i++) t[page_size + i] = s3[i % 3];
  t[PAGE_SIZE * 3] = '\0';
  CU_ASSERT_FATAL(read_from_file("test.txt", s, PAGE_SIZE * 3 + 1));
  CU_ASSERT_STRING_EQUAL(s, t);
}

static void test_mmap_maps_memory_and_munmap_unmaps(void)
{
  char *p;
  p = retrolibc_mmap(NULL, PAGE_SIZE * 2, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  CU_ASSERT_PTR_NOT_EQUAL_FATAL(p, MAP_FAILED);
  memset(p, 'X', PAGE_SIZE * 2);
  CU_ASSERT_EQUAL(retrolibc_munmap(p, PAGE_SIZE * 2), 0)
}

/* sys/stat.h */

static void test_chmod_changes_permissions(void)
{
  static struct stat buf;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_chmod("test.txt", S_IRUSR | S_IWUSR), 0);
  stat("test.txt", &buf);
  CU_ASSERT_EQUAL(buf.st_mode & ~S_IFMT, S_IRUSR | S_IWUSR);
}

static void test_fchmod_changes_permissions(void)
{
  static struct stat buf;
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = retrolibc_open("test.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_fchmod(fd, S_IRUSR | S_IWUSR), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
  stat("test.txt", &buf);
  CU_ASSERT_EQUAL(buf.st_mode & ~S_IFMT, S_IRUSR | S_IWUSR);
}

static void test_fstat_returns_status_file(void)
{
  static struct stat expected_buf;
  static struct retrolibc_stat buf;
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = open("test.txt", O_RDONLY);
  fstat(fd, &expected_buf);
  close(fd);
  fd = retrolibc_open("test.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_fstat(fd, &buf), 0);
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_dev), (retrolibc_dev_t) (expected_buf.st_dev));
  CU_ASSERT_EQUAL((retrolibc_ino_t) (buf.st_ino), (retrolibc_ino_t) (expected_buf.st_ino));
  CU_ASSERT_EQUAL((retrolibc_mode_t) (buf.st_mode), (retrolibc_mode_t) (expected_buf.st_mode));
  CU_ASSERT_EQUAL((retrolibc_nlink_t) (buf.st_nlink), (retrolibc_nlink_t) (expected_buf.st_nlink));
  CU_ASSERT_EQUAL((retrolibc_uid_t) (buf.st_uid), (retrolibc_uid_t) (expected_buf.st_uid));
  CU_ASSERT_EQUAL((retrolibc_gid_t) (buf.st_gid), (retrolibc_gid_t) (expected_buf.st_gid));
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_rdev), (retrolibc_dev_t) (expected_buf.st_rdev));
  CU_ASSERT_EQUAL((retrolibc_off_t) (buf.st_size), (retrolibc_off_t) (expected_buf.st_size));
  CU_ASSERT_EQUAL((retrolibc_blksize_t) (buf.st_blksize), (retrolibc_blksize_t) (expected_buf.st_blksize));
  CU_ASSERT_EQUAL((retrolibc_blkcnt_t) (buf.st_blocks), (retrolibc_blkcnt_t) (expected_buf.st_blocks));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_mtime1), (retrolibc_time_t) (expected_buf.st_mtime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_ctime1), (retrolibc_time_t) (expected_buf.st_ctime));
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
}

static void test_lstat_returns_status_file(void)
{
  static struct stat expected_buf;
  static struct retrolibc_stat buf;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  lstat("test.txt", &expected_buf);
  CU_ASSERT_EQUAL(retrolibc_lstat("test.txt", &buf), 0);
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_dev), (retrolibc_dev_t) (expected_buf.st_dev));
  CU_ASSERT_EQUAL((retrolibc_ino_t) (buf.st_ino), (retrolibc_ino_t) (expected_buf.st_ino));
  CU_ASSERT_EQUAL((retrolibc_mode_t) (buf.st_mode), (retrolibc_mode_t) (expected_buf.st_mode));
  CU_ASSERT_EQUAL((retrolibc_nlink_t) (buf.st_nlink), (retrolibc_nlink_t) (expected_buf.st_nlink));
  CU_ASSERT_EQUAL((retrolibc_uid_t) (buf.st_uid), (retrolibc_uid_t) (expected_buf.st_uid));
  CU_ASSERT_EQUAL((retrolibc_gid_t) (buf.st_gid), (retrolibc_gid_t) (expected_buf.st_gid));
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_rdev), (retrolibc_dev_t) (expected_buf.st_rdev));
  CU_ASSERT_EQUAL((retrolibc_off_t) (buf.st_size), (retrolibc_off_t) (expected_buf.st_size));
  CU_ASSERT_EQUAL((retrolibc_blksize_t) (buf.st_blksize), (retrolibc_blksize_t) (expected_buf.st_blksize));
  CU_ASSERT_EQUAL((retrolibc_blkcnt_t) (buf.st_blocks), (retrolibc_blkcnt_t) (expected_buf.st_blocks));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_atime1), (retrolibc_time_t) (expected_buf.st_atime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_mtime1), (retrolibc_time_t) (expected_buf.st_mtime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_ctime1), (retrolibc_time_t) (expected_buf.st_ctime));
}

static void test_lstat_returns_status_file_for_symbolic_link(void)
{
  static struct stat expected_buf;
  static struct retrolibc_stat buf;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  symlink("test.txt", "link.txt");
  lstat("link.txt", &expected_buf);
  CU_ASSERT_EQUAL(retrolibc_lstat("link.txt", &buf), 0);
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_dev), (retrolibc_dev_t) (expected_buf.st_dev));
  CU_ASSERT_EQUAL((retrolibc_ino_t) (buf.st_ino), (retrolibc_ino_t) (expected_buf.st_ino));
  CU_ASSERT_EQUAL((retrolibc_mode_t) (buf.st_mode), (retrolibc_mode_t) (expected_buf.st_mode));
  CU_ASSERT_EQUAL((retrolibc_nlink_t) (buf.st_nlink), (retrolibc_nlink_t) (expected_buf.st_nlink));
  CU_ASSERT_EQUAL((retrolibc_uid_t) (buf.st_uid), (retrolibc_uid_t) (expected_buf.st_uid));
  CU_ASSERT_EQUAL((retrolibc_gid_t) (buf.st_gid), (retrolibc_gid_t) (expected_buf.st_gid));
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_rdev), (retrolibc_dev_t) (expected_buf.st_rdev));
  CU_ASSERT_EQUAL((retrolibc_off_t) (buf.st_size), (retrolibc_off_t) (expected_buf.st_size));
  CU_ASSERT_EQUAL((retrolibc_blksize_t) (buf.st_blksize), (retrolibc_blksize_t) (expected_buf.st_blksize));
  CU_ASSERT_EQUAL((retrolibc_blkcnt_t) (buf.st_blocks), (retrolibc_blkcnt_t) (expected_buf.st_blocks));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_atime1), (retrolibc_time_t) (expected_buf.st_atime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_mtime1), (retrolibc_time_t) (expected_buf.st_mtime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_ctime1), (retrolibc_time_t) (expected_buf.st_ctime));
}

static void test_mkdir_creates_directory(void)
{
  static struct stat buf;
  clean_current_dir();
  CU_ASSERT_EQUAL(retrolibc_mkdir("test", S_IRWXU | S_IRWXG | S_IRWXO), 0);
  stat("test", &buf);
  CU_ASSERT_NOT_EQUAL(S_ISDIR(buf.st_mode), 0);
}

static void test_mkfifo_creates_fifo_file(void)
{
  static struct stat buf;
  clean_current_dir();
  CU_ASSERT_EQUAL(retrolibc_mkfifo("test", S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH), 0);
  stat("test", &buf);
  CU_ASSERT_NOT_EQUAL(S_ISFIFO(buf.st_mode), 0);
}

static void test_stat_returns_status_file(void)
{
  static struct stat expected_buf;
  static struct retrolibc_stat buf;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  stat("test.txt", &expected_buf);
  CU_ASSERT_EQUAL(retrolibc_stat("test.txt", &buf), 0);
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_dev), (retrolibc_dev_t) (expected_buf.st_dev));
  CU_ASSERT_EQUAL((retrolibc_ino_t) (buf.st_ino), (retrolibc_ino_t) (expected_buf.st_ino));
  CU_ASSERT_EQUAL((retrolibc_mode_t) (buf.st_mode), (retrolibc_mode_t) (expected_buf.st_mode));
  CU_ASSERT_EQUAL((retrolibc_nlink_t) (buf.st_nlink), (retrolibc_nlink_t) (expected_buf.st_nlink));
  CU_ASSERT_EQUAL((retrolibc_uid_t) (buf.st_uid), (retrolibc_uid_t) (expected_buf.st_uid));
  CU_ASSERT_EQUAL((retrolibc_gid_t) (buf.st_gid), (retrolibc_gid_t) (expected_buf.st_gid));
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_rdev), (retrolibc_dev_t) (expected_buf.st_rdev));
  CU_ASSERT_EQUAL((retrolibc_off_t) (buf.st_size), (retrolibc_off_t) (expected_buf.st_size));
  CU_ASSERT_EQUAL((retrolibc_blksize_t) (buf.st_blksize), (retrolibc_blksize_t) (expected_buf.st_blksize));
  CU_ASSERT_EQUAL((retrolibc_blkcnt_t) (buf.st_blocks), (retrolibc_blkcnt_t) (expected_buf.st_blocks));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_atime1), (retrolibc_time_t) (expected_buf.st_atime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_mtime1), (retrolibc_time_t) (expected_buf.st_mtime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_ctime1), (retrolibc_time_t) (expected_buf.st_ctime));
}

static void test_stat_returns_status_file_for_symbolic_link(void)
{
  static struct stat expected_buf;
  static struct retrolibc_stat buf;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  symlink("test.txt", "link.txt");
  stat("link.txt", &expected_buf);
  CU_ASSERT_EQUAL(retrolibc_stat("link.txt", &buf), 0);
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_dev), (retrolibc_dev_t) (expected_buf.st_dev));
  CU_ASSERT_EQUAL((retrolibc_ino_t) (buf.st_ino), (retrolibc_ino_t) (expected_buf.st_ino));
  CU_ASSERT_EQUAL((retrolibc_mode_t) (buf.st_mode), (retrolibc_mode_t) (expected_buf.st_mode));
  CU_ASSERT_EQUAL((retrolibc_nlink_t) (buf.st_nlink), (retrolibc_nlink_t) (expected_buf.st_nlink));
  CU_ASSERT_EQUAL((retrolibc_uid_t) (buf.st_uid), (retrolibc_uid_t) (expected_buf.st_uid));
  CU_ASSERT_EQUAL((retrolibc_gid_t) (buf.st_gid), (retrolibc_gid_t) (expected_buf.st_gid));
  CU_ASSERT_EQUAL((retrolibc_dev_t) (buf.st_rdev), (retrolibc_dev_t) (expected_buf.st_rdev));
  CU_ASSERT_EQUAL((retrolibc_off_t) (buf.st_size), (retrolibc_off_t) (expected_buf.st_size));
  CU_ASSERT_EQUAL((retrolibc_blksize_t) (buf.st_blksize), (retrolibc_blksize_t) (expected_buf.st_blksize));
  CU_ASSERT_EQUAL((retrolibc_blkcnt_t) (buf.st_blocks), (retrolibc_blkcnt_t) (expected_buf.st_blocks));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_atime1), (retrolibc_time_t) (expected_buf.st_atime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_mtime1), (retrolibc_time_t) (expected_buf.st_mtime));
  CU_ASSERT_EQUAL((retrolibc_time_t) (buf.st_ctime1), (retrolibc_time_t) (expected_buf.st_ctime));
}

/* fcntl.h */

static void test_creat_creates_file_and_write_writes_and_close_closes(void)
{
  static char s[100];
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = retrolibc_creat("test.txt", S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_write(fd, "abcdef", 6), 6);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
  CU_ASSERT_FATAL(read_from_file("test.txt", s, 100));
  CU_ASSERT_STRING_EQUAL(s, "abcdef");  
}

static void test_open_opens_file_and_read_reads_and_close_closes(void)
{
  static char buf[6];
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = retrolibc_open("test.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_read(fd, buf, 6), 6);
  CU_ASSERT_EQUAL(memcmp(buf, "abcdef", 6), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
}

static void test_open_opens_file_and_write_writes_and_close_closes(void)
{
  static char s[100];
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = retrolibc_open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_write(fd, "abcdef", 6), 6);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
  CU_ASSERT_FATAL(read_from_file("test.txt", s, 100));
  CU_ASSERT_STRING_EQUAL(s, "abcdef");  
}

/* unistd.h */

static void test_access_checks_access_to_file(void)
{
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_access("test.txt", F_OK), 0);
  CU_ASSERT_EQUAL(retrolibc_access("test.txt", R_OK), 0);
  CU_ASSERT_EQUAL(retrolibc_access("test.txt", W_OK), 0);
  errno = 0;
  CU_ASSERT_EQUAL(retrolibc_access("test.txt", X_OK), -1);
  CU_ASSERT_EQUAL(errno, EACCES);
}

static void test_dup_duplicates_fd(void)
{
  static char buf[6];
  int fd, fd2;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = retrolibc_open("test.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  fd2 = retrolibc_dup(fd);
  CU_ASSERT_NOT_EQUAL(fd2, -1);
  CU_ASSERT_EQUAL(retrolibc_read(fd2, buf, 6), 6);
  CU_ASSERT_EQUAL(memcmp(buf, "abcdef", 6), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd2), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
}

static void test_dup2_duplicates_fd_as_other_fd(void)
{
  static char buf[6];
  int fd, fd2;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.txt", "ghijkl"));
  fd = retrolibc_open("test.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  fd2 = retrolibc_open("test2.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd2, -1);
  CU_ASSERT_NOT_EQUAL(retrolibc_dup2(fd, fd2), -1);
  CU_ASSERT_EQUAL(retrolibc_read(fd2, buf, 6), 6);
  CU_ASSERT_EQUAL(memcmp(buf, "abcdef", 6), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd2), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
}

static void test_ftruncate_truncates_file(void)
{
  static char s[100];
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  fd = retrolibc_open("test.txt", O_RDWR);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_ftruncate(fd, 3), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
  CU_ASSERT_FATAL(read_from_file("test.txt", s, 100));
  CU_ASSERT_STRING_EQUAL(s, "abc");  
}

static void test_getcwd_returns_current_work_directory(void)
{
  static char expected_buf[PATH_MAX];
  static char buf[PATH_MAX];
  getcwd(expected_buf, PATH_MAX);
  CU_ASSERT_PTR_EQUAL(retrolibc_getcwd(buf, PATH_MAX), buf);
  CU_ASSERT_STRING_EQUAL(buf, expected_buf);
}

static void test_getegid_returns_effective_group_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_getegid(), (retrolibc_gid_t) getegid()); }

static void test_geteuid_returns_effective_user_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_geteuid(), (retrolibc_uid_t) geteuid()); }

static void test_getgroups_returns_group_identifiers(void)
{
  static gid_t expected_list[100];
  static retrolibc_gid_t list[100];
  int i, is_eq;
  int size = getgroups(100, expected_list);
  CU_ASSERT_EQUAL(retrolibc_getgroups(100, list), size);
  is_eq = 1;
  for(i = 0; i < 100; i++) is_eq &= (list[i] == (retrolibc_gid_t) expected_list[i]);
  CU_ASSERT_NOT_EQUAL(is_eq, 0);
}

static void test_getpgid_returns_process_group_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_getpgid(getppid()), (retrolibc_pid_t) getpgid(getppid())); }

static void test_getpgrp_returns_process_group_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_getpgrp(), (retrolibc_pid_t) getpgrp()); }

static void test_getsid_returns_process_group_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_getsid(getppid()), (retrolibc_pid_t) getsid(getppid())); }

static void test_getpid_returns_process_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_getpid(), (retrolibc_pid_t) getpid()); }

static void test_getppid_returns_process_identifier(void)
{ CU_ASSERT_EQUAL(retrolibc_getppid(), (retrolibc_pid_t) getppid()); }

static void test_link_creates_hard_link_to_file(void)
{
  static struct stat buf;
  static struct stat buf2;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_link("test.txt", "test2.txt"), 0);
  stat("test.txt", &buf);
  CU_ASSERT_EQUAL(buf.st_nlink, 2);
  stat("test2.txt", &buf2);
  CU_ASSERT_EQUAL(buf2.st_nlink, 2);
}

static void test_lseek_sets_file_position_offset(void)
{
  static char buf[6];
  int fd;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdefghijkl"));
  fd = retrolibc_open("test.txt", O_RDONLY);
  CU_ASSERT_NOT_EQUAL(fd, -1);
  CU_ASSERT_EQUAL(retrolibc_lseek(fd, 6, SEEK_SET), 6);
  CU_ASSERT_EQUAL(retrolibc_read(fd, buf, 6), 6);
  CU_ASSERT_EQUAL(memcmp(buf, "ghijkl", 6), 0);
  CU_ASSERT_EQUAL(retrolibc_close(fd), 0);
}

static void test_pipe_creates_pipe(void)
{
  static char buf[6];
  int fds[2];
  CU_ASSERT_EQUAL(retrolibc_pipe(fds), 0);
  CU_ASSERT_EQUAL(retrolibc_write(fds[1], "abcdef", 6), 6);
  CU_ASSERT_EQUAL(retrolibc_read(fds[0], buf, 6), 6);
  CU_ASSERT_EQUAL(memcmp(buf, "abcdef", 6), 0);
  CU_ASSERT_EQUAL(close(fds[0]), 0);
  CU_ASSERT_EQUAL(close(fds[1]), 0);
}

static void test_readlink_reads_content_of_symbolic_link(void)
{
  static char buf[100];
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  symlink("test.txt", "test2.txt");
  CU_ASSERT_EQUAL(retrolibc_readlink("test2.txt", buf, 100), 8);
  CU_ASSERT_STRING_EQUAL(buf, "test.txt");
}

static void test_rmdir_removes_directory(void)
{
  static struct stat buf;
  clean_current_dir();
  system("mkdir -p test/test2");
  CU_ASSERT_EQUAL(retrolibc_rmdir("test/test2"), 0);
  errno = 0;
  CU_ASSERT_EQUAL(stat("test/test2", &buf), -1);
  CU_ASSERT_EQUAL(errno, ENOENT);
  CU_ASSERT_EQUAL(retrolibc_rmdir("test"), 0);
  errno = 0;
  CU_ASSERT_EQUAL(stat("test", &buf), -1);
  CU_ASSERT_EQUAL(errno, ENOENT);
}

static void test_symlink_creates_symbolic_link_to_file(void)
{
  static char buf[100];
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_symlink("test.txt", "test2.txt"), 0);
  CU_ASSERT_EQUAL(readlink("test2.txt", buf, 100), 8);
  CU_ASSERT_STRING_EQUAL(buf, "test.txt");
}

static void test_truncate_truncates_file(void)
{
  static char s[100];
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_truncate("test.txt", 3), 0);
  CU_ASSERT_FATAL(read_from_file("test.txt", s, 100));
  CU_ASSERT_STRING_EQUAL(s, "abc");  
}


static void test_unlink_removes_file(void)
{
  static struct stat buf;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_unlink("test.txt"), 0);
  errno = 0;
  CU_ASSERT_EQUAL(stat("test.txt", &buf), -1);
  CU_ASSERT_EQUAL(errno, ENOENT);
}

static void test_unlink_removes_hard_link(void)
{
  static struct stat buf;
  static struct stat buf2;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  link("test.txt", "test2.txt");
  CU_ASSERT_EQUAL(retrolibc_unlink("test.txt"), 0);
  errno = 0;
  stat("test.txt", &buf);
  CU_ASSERT_EQUAL(errno, ENOENT);
  stat("test2.txt", &buf2);
  CU_ASSERT_EQUAL(buf2.st_nlink, 1);
}

int add_syscall_suite(void)
{
  CU_pSuite suite;
  if((suite = CU_add_suite("syscall suite", initialize_syscall, cleanup_syscall)) == NULL) return -1;
  /* sys/mman.h */
  if(CU_add_test(suite, "mmap maps file to memory and munmap unmaps", test_mmap_maps_file_to_memory_and_munmap_unmaps) == NULL) return -1;
  if(CU_add_test(suite, "mmap maps memory and munmap unmaps", test_mmap_maps_memory_and_munmap_unmaps) == NULL) return -1;
  /* sys/stat.h */
  if(CU_add_test(suite, "chmod changes permissions",   test_chmod_changes_permissions) == NULL) return -1;
  if(CU_add_test(suite, "fchmod changes permissions",   test_fchmod_changes_permissions) == NULL) return -1;
  if(CU_add_test(suite, "fstat returns status file", test_fstat_returns_status_file) == NULL) return -1;
  if(CU_add_test(suite, "lstat returns status file", test_lstat_returns_status_file) == NULL) return -1;
  if(CU_add_test(suite, "lstat returns status file for symbolic link", test_lstat_returns_status_file_for_symbolic_link) == NULL) return -1;
  if(CU_add_test(suite, "mkdir creates directory", test_mkdir_creates_directory) == NULL) return -1;
  if(CU_add_test(suite, "mkfifo creates FIFO file", test_mkfifo_creates_fifo_file) == NULL) return -1;
  if(CU_add_test(suite, "stat returns status file", test_stat_returns_status_file) == NULL) return -1;
  if(CU_add_test(suite, "stat returns status file for symbolic link", test_stat_returns_status_file_for_symbolic_link) == NULL) return -1;
  /* fcntl.h */
  if(CU_add_test(suite, "creat creates file and write writes and close closes", test_creat_creates_file_and_write_writes_and_close_closes) == NULL) return -1;
  if(CU_add_test(suite, "open opens file and read reads and close closes", test_open_opens_file_and_read_reads_and_close_closes) == NULL) return -1;
  if(CU_add_test(suite, "open opens file and write writes and close closes", test_open_opens_file_and_write_writes_and_close_closes) == NULL) return -1;
  /* unistd.h */
  if(CU_add_test(suite, "access checks access file", test_access_checks_access_to_file) == NULL) return -1;
  if(CU_add_test(suite, "dup duplicates fd", test_dup_duplicates_fd) == NULL) return -1;
  if(CU_add_test(suite, "dup2 duplicates fd as other fd", test_dup2_duplicates_fd_as_other_fd) == NULL) return -1;
  if(CU_add_test(suite, "ftruncate truncates file", test_ftruncate_truncates_file) == NULL) return -1;
  if(CU_add_test(suite, "getcwd returns current work directory", test_getcwd_returns_current_work_directory) == NULL) return -1;
  if(CU_add_test(suite, "getegid returns effective group identifier", test_getegid_returns_effective_group_identifier) == NULL) return -1;
  if(CU_add_test(suite, "getegid returns effective user identifier", test_geteuid_returns_effective_user_identifier) == NULL) return -1;
  if(CU_add_test(suite, "getgroups returns group identifiers", test_getgroups_returns_group_identifiers) == NULL) return -1;
  if(CU_add_test(suite, "getpgid return process group identifier", test_getpgid_returns_process_group_identifier) == NULL) return -1;
  if(CU_add_test(suite, "getpgrp return process group identifier", test_getpgrp_returns_process_group_identifier) == NULL) return -1;
  if(CU_add_test(suite, "getsid return process group identifier", test_getsid_returns_process_group_identifier) == NULL) return -1;
  if(CU_add_test(suite, "getpid return process identifier", test_getpid_returns_process_identifier) == NULL) return -1;
  if(CU_add_test(suite, "getppid return process identifier", test_getppid_returns_process_identifier) == NULL) return -1;
  if(CU_add_test(suite, "link creates hard link to file", test_link_creates_hard_link_to_file) == NULL) return -1;
  if(CU_add_test(suite, "lseek sets file position offset", test_lseek_sets_file_position_offset) == NULL) return -1;
  if(CU_add_test(suite, "pipe creates pipe", test_pipe_creates_pipe) == NULL) return -1;
  if(CU_add_test(suite, "readlink reads content of symbolic link", test_readlink_reads_content_of_symbolic_link) == NULL) return -1;
  if(CU_add_test(suite, "rmdir removes directory", test_rmdir_removes_directory) == NULL) return -1;
  if(CU_add_test(suite, "symlink creates symbolic link to file", test_symlink_creates_symbolic_link_to_file) == NULL) return -1;
  if(CU_add_test(suite, "truncate truncates file", test_truncate_truncates_file) == NULL) return -1;
  if(CU_add_test(suite, "unlink removes file", test_unlink_removes_file) == NULL) return -1;
  if(CU_add_test(suite, "unlink removes hard link", test_unlink_removes_hard_link) == NULL) return -1;
  return 0;
}
