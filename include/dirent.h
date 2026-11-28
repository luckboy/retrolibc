/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _DIRENT_H
#define _DIRENT_H

#include <bits/dirent.h>

struct __DIR;

typedef struct __DIR DIR;

#ifdef __cplusplus
extern "C" {
#endif

int closedir(DIR *d);
DIR *opendir(const char *dirname);
struct dirent *readdir(DIR *d);
int readdir_r(DIR *d, struct dirent *entry, struct dirent **result);
void rewinddir(DIR *d);
void seekdir(DIR *d, long loc);
long telldir(DIR *d);

#ifdef __cplusplus
}
#endif

#endif
