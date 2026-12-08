/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/stat.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <CUnit/Basic.h>
#include "retrolibc.h"
#include "test_file_helpers.h"

static unsigned static_test_seed;

unsigned test_seed(void)
{ return static_test_seed; }

int add_ctype_suite(void);
int add_glob_suite(void);
int add_regex_suite(void);
int add_stdio_suite(void);
int add_stdlib_suite(void);
int add_string_suite(void);
int add_strings_suite(void);
int add_syscall_suite(void);
int add_time_suite(void);
int add_bsearch_suite(void);
int add_efcvt_suite(void);
int add_file_suite(void);
int add_fprintf_suite(void);
int add_fscanf_suite(void);
int add_getdate_suite(void);
int add_getopt_suite(void);
int add_glob_fnmatch_suite(void);
int add_gmtime_r_suite(void);
int add_localtime_r_suite(void);
int add_malloc_suite(void);
int add_nosys_getcwd_suite(void);
int add_qsort_suite(void);
int add_strerror_suite(void);
int add_strftime_suite(void);
int add_strptime_suite(void);
int add_strtod_suite(void);
int add_strtol_suite(void);
int add_tzset_suite(void);
int add_ulltostr_suite(void);
int add_valloc_suite(void);

int main(int argc, char **argv)
{
  if(mkdir("testdir", S_IRWXU | S_IRWXG | S_IRWXO) == -1 && errno != EEXIST) {
    fprintf(stderr, "%s\n", strerror(errno));
    return 1;
  }
  if(chdir("testdir") == -1) {
    fprintf(stderr, "%s\n", strerror(errno));
    return 1;
  }
  static_test_seed = (argc >= 2 ? strtoul(argv[1], NULL, 16) : time(NULL));
  printf("test seed: %x\n", static_test_seed);
  if(CU_initialize_registry() != CUE_SUCCESS) return CU_get_error();
  if(add_ctype_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_glob_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_regex_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_stdio_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_stdlib_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_string_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_strings_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_syscall_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_time_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_bsearch_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_efcvt_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_file_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_fprintf_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_fscanf_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_getdate_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_getopt_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_glob_fnmatch_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_gmtime_r_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_localtime_r_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_malloc_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_nosys_getcwd_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_qsort_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_strerror_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_strftime_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_strptime_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_strtod_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_strtol_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_tzset_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_ulltostr_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  if(add_valloc_suite() == -1) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  CU_basic_run_tests();
  CU_cleanup_registry();
  printf("test seed: %x\n", static_test_seed);
  return CU_get_error();
}
