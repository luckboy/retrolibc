/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <stdlib.h>
#include <CUnit/Basic.h>
#include "retrolibc.h"
#include "test_file_helpers.h"

static int initialize_glob(void)
{ return 0; }

static int cleanup_glob(void)
{
  clean_current_dir();
  return 0;
}

static int errfun(const char *epath, int errnum)
{ return 0; }

static void test_glob_matches_pathnames(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_files_in_directory(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test");
  CU_ASSERT_FATAL(write_to_file("test/test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test33.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test/test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test/test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test/test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test/test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_files_in_directory_that_is_in_other_directory(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test/test2");
  CU_ASSERT_FATAL(write_to_file("test/test2/test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test2/test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test2/test33.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test/test2/test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test/test2/test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test/test2/test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test/test2/test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_files_in_directories(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test");
  system("mkdir -p testb");
  system("mkdir -p testc");
  CU_ASSERT_FATAL(write_to_file("test/test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testb/test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testb/test444.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testc/test5555.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*/test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 5);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test/test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test/test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "testb/test33.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "testb/test444.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "testc/test5555.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[5]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_files_in_directories_which_are_in_other_directory(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test/testa");
  system("mkdir -p test/testb");
  system("mkdir -p test/testc");
  CU_ASSERT_FATAL(write_to_file("test/testa/test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/testa/test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/testb/test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/testb/test444.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/testc/test5555.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test/test*/test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 5);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test/testa/test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test/testa/test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test/testb/test33.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "test/testb/test444.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "test/testc/test5555.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[5]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_files_in_directories_which_are_in_other_directories(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p testa/test");
  system("mkdir -p testb/test");
  system("mkdir -p testc/test");
  CU_ASSERT_FATAL(write_to_file("testa/test/test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testa/test/test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testb/test/test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testb/test/test444.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testc/test/test5555.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*/test/test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 5);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "testa/test/test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "testa/test/test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "testb/test/test33.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "testb/test/test444.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "testc/test/test5555.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[5]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_last_slash(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test");
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*/", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 1);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test/");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[1]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_question(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test1.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test3.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test?.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test1.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test3.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_bracket(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("testa.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testb.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testc.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("testd.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test[a-c].txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "testa.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "testb.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "testc.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_escapes(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test");
  CU_ASSERT_FATAL(write_to_file("test/test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test/test33.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("\\te\\st\\/test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test/test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test/test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test/test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_does_not_match_pathnames(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.a", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.b", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*.txt", 0, errfun, &gl), RETROLIBC_GLOB_NOMATCH);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 0);
  CU_ASSERT_PTR_NULL(gl.gl_pathv);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_does_not_match_1_pathname(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_EQUAL(retrolibc_glob("test.txt", 0, errfun, &gl), RETROLIBC_GLOB_NOMATCH);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 0);
  CU_ASSERT_PTR_NULL(gl.gl_pathv);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_appends_matched_pathnames_for_glob_append(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*.txt", 0, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  CU_ASSERT_EQUAL(retrolibc_glob("test*.c", RETROLIBC_GLOB_APPEND, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 6);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test.c");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test2.c");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "test33.c");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[5], "test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[6]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_glob_dooffs(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  gl.gl_offs = 2;
  CU_ASSERT_EQUAL(retrolibc_glob("test*.txt", RETROLIBC_GLOB_DOOFFS, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_PTR_NULL(gl.gl_pathv[0]);
  CU_ASSERT_PTR_NULL(gl.gl_pathv[1]);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[5]);
  CU_ASSERT_EQUAL(gl.gl_offs, 2);
  retrolibc_globfree(&gl);
}

static void test_glob_appends_matched_pathnames_for_glob_append_and_glob_dooffs(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.c", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  gl.gl_offs = 2;
  CU_ASSERT_EQUAL(retrolibc_glob("test*.txt", RETROLIBC_GLOB_DOOFFS, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_PTR_NULL(gl.gl_pathv[0]);
  CU_ASSERT_PTR_NULL(gl.gl_pathv[1]);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[5]);
  CU_ASSERT_EQUAL(gl.gl_offs, 2);
  CU_ASSERT_EQUAL(retrolibc_glob("test*.c", RETROLIBC_GLOB_APPEND | RETROLIBC_GLOB_DOOFFS, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 6);
  CU_ASSERT_PTR_NULL(gl.gl_pathv[0]);
  CU_ASSERT_PTR_NULL(gl.gl_pathv[1]);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test.c");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[3], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[4], "test2.c");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[5], "test2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[6], "test33.c");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[7], "test33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[8]);
  CU_ASSERT_EQUAL(gl.gl_offs, 2);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_glob_mark(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  system("mkdir -p test");
  CU_ASSERT_FATAL(write_to_file("test.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*", RETROLIBC_GLOB_MARK, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 2);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test/");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[2]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_does_not_match_pathnames_for_glob_nocheck(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.a", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.b", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test*.txt", RETROLIBC_GLOB_NOCHECK, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 1);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test*.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[1]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_does_not_match_pathnames_for_glob_nocheck_and_escapes(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test.a", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test2.b", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test33.c", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("\\te\\st*.txt", RETROLIBC_GLOB_NOCHECK, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 1);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test*.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[1]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

static void test_glob_matches_pathnames_for_glob_noescape(void)
{
  retrolibc_glob_t gl;
  clean_current_dir();
  CU_ASSERT_FATAL(write_to_file("test\\.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test\\2.txt", "abcdef"));
  CU_ASSERT_FATAL(write_to_file("test\\33.txt", "abcdef"));
  CU_ASSERT_EQUAL(retrolibc_glob("test\\*.txt", RETROLIBC_GLOB_NOESCAPE, errfun, &gl), 0);
  CU_ASSERT_EQUAL_FATAL(gl.gl_pathc, 3);
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[0], "test\\.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[1], "test\\2.txt");
  CU_ASSERT_STRING_EQUAL(gl.gl_pathv[2], "test\\33.txt");
  CU_ASSERT_PTR_NULL(gl.gl_pathv[3]);
  CU_ASSERT_EQUAL(gl.gl_offs, 0);
  retrolibc_globfree(&gl);
}

int add_glob_suite(void)
{
  CU_pSuite suite;
  if((suite = CU_add_suite("glob suite", initialize_glob, cleanup_glob)) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames", test_glob_matches_pathnames) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for files in directory", test_glob_matches_pathnames_for_files_in_directory) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for files in directory that is in other directory", test_glob_matches_pathnames_for_files_in_directory_that_is_in_other_directory) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for files in directories", test_glob_matches_pathnames_for_files_in_directories) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for files in directories which are in other directory", test_glob_matches_pathnames_for_files_in_directories_which_are_in_other_directory) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for files in directories which are in other directories", test_glob_matches_pathnames_for_files_in_directories_which_are_in_other_directories) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for last /", test_glob_matches_pathnames_for_last_slash) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for ?", test_glob_matches_pathnames_for_question) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for [", test_glob_matches_pathnames_for_bracket) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for escapes", test_glob_matches_pathnames_for_escapes) == NULL) return -1;
  if(CU_add_test(suite, "glob doesn't match pathnames", test_glob_does_not_match_pathnames) == NULL) return -1;
  if(CU_add_test(suite, "glob doesn't match 1 pathname", test_glob_does_not_match_1_pathname) == NULL) return -1;
  if(CU_add_test(suite, "glob appends matched pathnames for GLOB_APPEND", test_glob_appends_matched_pathnames_for_glob_append) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for GLOB_DOOFFS", test_glob_matches_pathnames_for_glob_dooffs) == NULL) return -1;
  if(CU_add_test(suite, "glob appends matched pathnames for GLOB_APPEND and GLOB_DOOFFS", test_glob_appends_matched_pathnames_for_glob_append_and_glob_dooffs) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for GLOB_MARK", test_glob_matches_pathnames_for_glob_mark) == NULL) return -1;
  if(CU_add_test(suite, "glob doesn't match pathnames for GLOB_NOCHECK", test_glob_does_not_match_pathnames_for_glob_nocheck) == NULL) return -1;
  if(CU_add_test(suite, "glob doesn't match pathnames for GLOB_NOCHECK and escapes", test_glob_does_not_match_pathnames_for_glob_nocheck_and_escapes) == NULL) return -1;
  if(CU_add_test(suite, "glob matches pathnames for GLOB_NOESCAPE", test_glob_matches_pathnames_for_glob_noescape) == NULL) return -1;
  return 0;
}
