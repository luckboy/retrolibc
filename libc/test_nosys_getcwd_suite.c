/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <limits.h>
#include <unistd.h>
#include <CUnit/Basic.h>
#include "retrolibc.h"

static int initialize_nosys_getcwd(void)
{ return 0; }

static int cleanup_nosys_getcwd(void)
{ return 0; }

static void test___nosys_getcwd_returns_current_work_directory(void)
{
  static char expected_buf[PATH_MAX];
  static char buf[PATH_MAX];
  getcwd(expected_buf, PATH_MAX);
  CU_ASSERT_PTR_EQUAL(retrolibc___nosys_getcwd(buf, PATH_MAX), buf);
  CU_ASSERT_STRING_EQUAL(buf, expected_buf);
}

int add_nosys_getcwd_suite(void)
{
  CU_pSuite suite;
  if((suite = CU_add_suite("nosys_getcwd suite", initialize_nosys_getcwd, cleanup_nosys_getcwd)) == NULL) return -1;
  if(CU_add_test(suite, "__nosys_getcwd returns current work directory", test___nosys_getcwd_returns_current_work_directory) == NULL) return -1;
  return 0;
}
