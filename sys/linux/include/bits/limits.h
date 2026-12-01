/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _BITS_LIMITS_H
#define _BITS_LIMITS_H

#include <bits/config.h>

#if __LINUX_VERSION_CODE >= __KERNEL_VERSION(2, 6, 3)
#define NGROUPS_MAX     65536
#else
#define NGROUPS_MAX     32
#endif
#define ARG_MAX         131072
#define MAX_LINK        127
#define MAX_CANON       255
#define MAX_INPUT       255
#define NAME_MAX        255
#define PATH_MAX        4096
#define PIPE_BUF        4096

#endif
