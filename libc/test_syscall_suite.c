/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/stat.h>
#include <errno.h>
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

int add_syscall_suite(void)
{
  CU_pSuite suite;
  if((suite = CU_add_suite("syscall suite", initialize_syscall, cleanup_syscall)) == NULL) return -1;
  if(CU_add_test(suite, "stat returns status file", test_stat_returns_status_file) == NULL) return -1;
  return 0;
}
