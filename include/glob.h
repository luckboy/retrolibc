/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _GLOB_H
#define _GLOB_H

#include <stddef.h>

#define GLOB_APPEND     (1 << 0)
#define GLOB_DOOFFS     (1 << 1)
#define GLOB_ERR        (1 << 2)
#define GLOB_MARK       (1 << 3)
#define GLOB_NOCHECK    (1 << 4)
#define GLOB_NOESCAPE   (1 << 5)
#define GLOB_NOSORT     (1 << 6)

#define GLOB_ABORTED    1
#define GLOB_NOMATCH    2
#define GLOB_NOSPACE    3
#define GLOB_NOSYS      4

typedef struct
{
  size_t gl_pathc;
  char **gl_pathv;
  size_t gl_offs;
  size_t __gl_pathv_capacity;
} glob_t;

#ifdef __cplusplus
extern "C" {
#endif

int glob(const char *pattern, int flags, int(*errfun)(const char *, int), glob_t *glob);
void globfree(glob_t *glob);

#ifdef __cplusplus
}
#endif

#endif
