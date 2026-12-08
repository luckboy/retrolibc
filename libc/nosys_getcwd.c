/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#ifndef TEST
#include "priv_nosys.h"
#else
#define RETROLIBC_NOSYS_GETCWD
#include "retrolibc.h"
#endif

char *__nosys_getcwd(char *buf, size_t size)
{
  struct stat stat_buf;
  dev_t root_dev;
  ino_t root_ino;
  char *dot_dot;
  size_t i, dot_dot_len;
  if(lstat("/", &stat_buf) == -1) return NULL;
  root_dev = stat_buf.st_dev;
  root_ino = stat_buf.st_ino;
  i = size;
  if(1 > i) {
    errno = ERANGE;
    return NULL;
  }
  i--;
  buf[i] = '\0';
  dot_dot = strdup("..");
  if(dot_dot == NULL) return NULL;
  dot_dot_len = 2;
  if(lstat(".", &stat_buf) == -1) return NULL;
  while(stat_buf.st_dev != root_dev || stat_buf.st_ino != root_ino) {
    DIR *d;
    struct dirent *entry;
    dev_t dot_dot_dev = stat_buf.st_dev;
    ino_t dot_dot_ino = stat_buf.st_ino;
    size_t name_len = 0;
    d = opendir(dot_dot);
    if(d == NULL) {
      free(dot_dot);
      return NULL;
    }
    while((entry = readdir(d)) != NULL) {
      char *path;
      if(*(entry->d_name) == '.' && (entry->d_name[1] == '\0' || (entry->d_name[1] == '.' && entry->d_name[2] == '\0'))) continue;
      name_len = strlen(entry->d_name);
      path = malloc(dot_dot_len + 1 + name_len + 1);
      if(path == NULL) {
        closedir(d);
        free(dot_dot);
        return NULL;
      }
      strcpy(path, dot_dot);
      path[dot_dot_len] = '/';
      strcpy(path + dot_dot_len + 1, entry->d_name);
      if(lstat(path, &stat_buf) != -1 && stat_buf.st_dev == dot_dot_dev && stat_buf.st_ino == dot_dot_ino) break;
      free(path);
    }
    if(entry == NULL) {
      closedir(d);
      free(dot_dot);
      errno = ENOENT;
      return NULL;
    }
    if(name_len + 1 > i) {
      closedir(d);
      free(dot_dot);
      errno = ERANGE;
      return NULL;
    }
    i -= name_len + 1;
    buf[i] = '/';
    memcpy(buf + i + 1, entry->d_name, name_len);
    closedir(d);
    if(lstat(dot_dot, &stat_buf) == -1) {
      free(dot_dot);
      return NULL;
    }
    dot_dot = realloc(dot_dot, dot_dot_len + 4);
    if(dot_dot == NULL) return NULL;
    strcpy(dot_dot + dot_dot_len, "/..");
    dot_dot_len += 3;
  }
  free(dot_dot);
  if(buf[i] == '\0') {
    if(1 > i) {
      errno = ERANGE;
      return NULL;
    }
    i--;
    buf[i] = '/';
  }
  memmove(buf, buf + i, size - i);
  return buf;
}
