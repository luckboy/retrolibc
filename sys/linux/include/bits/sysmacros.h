/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_SYSMACROS_H
#define _BITS_SYSMACROS_H

#include <bits/types.h>

#define major(d)        ((unsigned)                                     \
  ((((unsigned long long) (d)) >> 8) & 0x00000fffU) |                   \
  ((((unsigned long long) (d)) >> 32) & 0xfffff000U))

#define minor(d)        ((unsigned)                                     \
  ((((unsigned long long) (d))) & 0x000000ffU) |                        \
  ((((unsigned long long) (d)) >> 12) & 0xffffff00U))

#define makedev(maj, min) ((__dev_t)                                    \
  (((unsigned long long) ((maj) & 0x00000fffU)) << 8) |                 \
  (((unsigned long long) ((min) & 0x000000ffU))) |                      \
  (((unsigned long long) ((maj) & 0xfffff000U)) << 32) |                \
  (((unsigned long long) ((min) & 0xffffff00U)) << 12))

#endif
