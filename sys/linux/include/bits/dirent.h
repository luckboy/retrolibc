/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_DIRENT_H
#define _BITS_DIRENT_H

#include <bits/config.h>
#include <bits/types.h>

#define DT_UNKNOWN      0
#define DT_FIFO         1
#define DT_CHR          2
#define DT_DIR          4
#define DT_BLK          6
#define DT_REG          8
#define DT_LNK          10
#define DT_SOCK         12
#define DT_WHT          14

struct dirent
{
  __ino_t d_ino;
  __off_t d_off;
  unsigned short d_reclen;
#if __LONG_BIT == 64 || defined(__USE_FILE64)
  unsigned char d_type;
#endif
  char d_name[256];
};

#endif
