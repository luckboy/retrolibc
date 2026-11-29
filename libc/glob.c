/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/stat.h> 
#include <errno.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#ifndef TEST
#include <fnmatch.h>
#include <glob.h>
#include "priv_fnmatch.h"
#else
#define RETROLIBC_GLOB
#include "retrolibc.h"
#endif

#define PATHV_STEP      ((1024 + sizeof(char *) - 1) / sizeof(char *))

struct data
{
  struct stat stat;
  char *path;
  size_t path_len;
  size_t max_path_len;
  int fnmatch_flags;
};

static const char *one_path(const char *pattern, size_t *n, int flags)
{
  const char *new_pattern;
  size_t i;
  for(new_pattern = pattern, i = *n = 0; *pattern != '\0' && *pattern != '?' && *pattern != '*' && *pattern != '['; pattern++, i++) {
    const char *tmp_pattern = pattern;
    size_t tmp = i;
    if((flags & GLOB_NOESCAPE) == 0 && *pattern == '\\') pattern++;
    if(*pattern == '/') {
      new_pattern = tmp_pattern;
      *n = tmp;
    }
    if(*pattern == '\0') break;
  }
  if(*pattern == '\0') {
    new_pattern = pattern;
    *n = i;
  }
  return new_pattern;
}

static size_t pattern_len(const char *pattern, int flags)
{
  size_t n;
  for(n = 0; *pattern != '\0'; pattern++, n++) {
    if((flags & GLOB_NOESCAPE) == 0 && *pattern == '\\') pattern++;
    if(*pattern == '\0') break;
  }
  return n;
}

static void copy_pattern(char *d, const char *pattern, size_t n, int flags)
{
  for(; n > 0; pattern++, d++, n--) {
    if((flags & GLOB_NOESCAPE) == 0 && *pattern == '\\') pattern++;
    *d = *pattern;
  }
  *d = '\0';
}

static const char *skip_slashes(const char *pattern, size_t *n, int flags)
{
  for(*n = 0; *pattern != '\0'; pattern++, (*n)++) {
    if((flags & GLOB_NOESCAPE) == 0 && *pattern == '\\' && pattern[1] == '/') {
      pattern++;
    } else if(*pattern != '/') {
      break;
    }
  }
  return pattern;
}

static void copy_slashes(char *d, size_t n)
{
  memset(d, '/', n);
  d[n] = '\0';
}

static int add_path(const char *path, int flags, glob_t *glob, size_t slash_count, int is_dir, int is_original)
{
  char *new_path = NULL;
  if(path != NULL) {
    if(!is_original) {
      size_t len = strlen(path);
      if((flags & GLOB_MARK) != 0 && slash_count == 0 && is_dir) slash_count++;
      new_path = malloc(len + slash_count + 1);
      if(new_path == NULL) return GLOB_NOSPACE;
      strcpy(new_path, path);
      copy_slashes(new_path + len, slash_count);
    } else {
      new_path = (char *) path;
    }
  }
  if(glob->gl_offs + glob->gl_pathc + 2 > glob->__gl_pathv_capacity) {
    char **new_pathv;
    glob->__gl_pathv_capacity = ((glob->gl_offs + glob->gl_pathc + 2 + PATHV_STEP - 1) / PATHV_STEP) * PATHV_STEP;
    new_pathv = realloc(glob->gl_pathv, glob->__gl_pathv_capacity);
    if(new_pathv == NULL) {
      if(new_path != NULL && !is_original) free(new_path);
      return GLOB_NOSPACE;
    }
    glob->gl_pathv = new_pathv;
  }
  glob->gl_pathv[glob->gl_offs + glob->gl_pathc] = new_path;
  glob->gl_pathv[glob->gl_offs + glob->gl_pathc + 1] = NULL;
  if(path != NULL) {
    glob->gl_pathc++;
  } else {
    glob->gl_offs++;
  }
  return 0;
}

static int glob_with_data(struct data *data, const char *pattern, int flags, int(*errfun)(const char *, int), glob_t *glob)
{
  DIR *d;
  const char *old_pattern = pattern;
  size_t len, slash_count;
  pattern = one_path(pattern, &len, flags);
  pattern = skip_slashes(pattern, &slash_count, flags);
  if(data->path == NULL || data->path_len + len + slash_count > data->max_path_len) {
    char *new_path = realloc(data->path, data->path_len + len + slash_count + 1);
    if(new_path == NULL) return GLOB_NOSPACE;
    data->path = new_path;
    data->max_path_len = data->path_len + len + slash_count;
  }
  copy_pattern(data->path + data->path_len, old_pattern, len, flags);
  data->path_len += len;
  if(*pattern == '\0') {
    if(data->path_len == 0) return 0;
    if(stat(data->path, &(data->stat)) == -1) {
      if(errno != ENOENT && errfun(data->path, errno) != 0) return GLOB_ABORTED;
      return 0;
    }
    if(slash_count == 0 || S_ISDIR(data->stat.st_mode)) {
      add_path(data->path, flags, glob, slash_count, S_ISDIR(data->stat.st_mode), 0);
    }
    return 0;
  }
  d = opendir(data->path_len > 0 ? data->path : ".");
  if(d == NULL) {
    if(errno == ENOMEM) return GLOB_NOSPACE;
    if(errno != ENOENT && (errfun(data->path, errno) != 0 || (flags & GLOB_ERR) != 0)) return GLOB_ABORTED;
    return 0;
  }
  copy_slashes(data->path + data->path_len, slash_count);
  data->path_len += slash_count;
  while(1) {
    struct dirent *entry;
    const char *new_pattern;
    size_t old_path_len = data->path_len;
    int saved_errno = errno;
    errno = 0;
    entry = readdir(d);
    if(entry == NULL && errno != 0) {
      if(errfun(data->path, errno) != 0 || (flags & GLOB_ERR) != 0) return GLOB_ABORTED;
      return 0;
    }
    errno = saved_errno;
    if(entry == NULL) break;
    if(*(entry->d_name) == '.' && (entry->d_name[1] == '\0' || (entry->d_name[1] == '.' && entry->d_name[2] == '\0'))) continue;
    len = strlen(entry->d_name);
    if(data->path == NULL || data->path_len + len > data->max_path_len) {
      char *new_path = realloc(data->path, data->path_len + len + 1);
      if(new_path == NULL) return GLOB_NOSPACE;
      data->path = new_path;
      data->max_path_len = data->path_len + len;
    }
    strcpy(data->path + data->path_len, entry->d_name);
    data->path_len += len;
    new_pattern = __glob_fnmatch(pattern, data->path + old_path_len, data->fnmatch_flags, 1);
    if(new_pattern != NULL) {
      int r = glob_with_data(data, new_pattern, flags, errfun, glob);
      if(r != 0) return r;
    }
    data->path[old_path_len] = '\0';
    data->path_len = old_path_len;
  }
  closedir(d);
  return 0;
}

static int cmp(const void *s, const void *s2)
{ return strcmp(*((const char **) s), *((const char **) s2)); }

int glob(const char *pattern, int flags, int(*errfun)(const char *, int), glob_t *glob)
{
  struct data data;
  size_t old_pathc;
  size_t slash_count;
  int r;
  data.fnmatch_flags = FNM_PATHNAME | FNM_PERIOD;
  if((flags & GLOB_NOESCAPE) != 0) data.fnmatch_flags |= FNM_NOESCAPE;
  if((flags & GLOB_APPEND) == 0) {
    glob->gl_pathc = 0;
    glob->gl_pathv = NULL;
    glob->__gl_pathv_capacity = 0;
  }
  if((flags & GLOB_DOOFFS) != 0 && (flags & GLOB_APPEND) == 0) {
    size_t n = glob->gl_offs;
    glob->gl_offs = 0;
    for(; n > 0; n--) {
      int r = add_path(NULL, flags, glob, 0, 0, 0);
      if(r != 0) return r;
    }
  } else if((flags & GLOB_APPEND) == 0) {
    glob->gl_offs = 0;
  }
  pattern = skip_slashes(pattern, &slash_count, flags);
  if(slash_count > 0) {
    data.path = malloc(slash_count + 1);
    if(data.path == NULL) return GLOB_NOSPACE;
    copy_slashes(data.path, slash_count);
    data.path_len = data.max_path_len = slash_count;
  } else {
    data.path = NULL;
    data.path_len = data.max_path_len = 0;
  }
  old_pathc = glob->gl_pathc;
  r = glob_with_data(&data, pattern, flags, errfun, glob);
  if(data.path != NULL) free(data.path);
  if(r != 0) return r;
  if(old_pathc == glob->gl_pathc) {
    if((flags & GLOB_NOCHECK) != 0) {
      size_t len = pattern_len(pattern, flags);
      char *path = malloc(len + 1);
      copy_pattern(path, pattern, len, flags);
      r = add_path(path, flags, glob, 0, 0, 1);
      if(r != 0) return r;
    } else {
      return GLOB_NOMATCH;
    }
  }
  if((flags & GLOB_NOSORT) == 0) qsort(glob->gl_pathv + glob->gl_offs, glob->gl_pathc, sizeof(char *), cmp);
  return 0;
}

void globfree(glob_t *glob)
{
  if(glob->gl_pathv != NULL) {
    size_t i;
    for(i = 0; i < glob->gl_pathc; i++) free(glob->gl_pathv[i + glob->gl_offs]);
    free(glob->gl_pathv);
  }
}
