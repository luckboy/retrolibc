#!/bin/sh
#
# Copyright (c) 2026 Łukasz Szpakowski
#
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.
#
TYPE="$1"
USE_FILE64="$2"
USE_FS64="$3"
USE_IPC64="$4"
USE_RT_SIGNAL="$5"
USE_TIME64="$6"
KERNEL_VERSION="$7"

if [ x"$KERNEL_VERSION" = x"" ]; then
    KERNEL_VERSION="`uname -r | cut -d - -f 1`"
fi

KERNEL_VERSION_MAJOR="`echo "$KERNEL_VERSION" | cut -d . -f 1`"
KERNEL_VERSION_PATCHLEVEL="`echo "$KERNEL_VERSION" | cut -d . -f 2`"
KERNEL_VERSION_SUBLEVEL="`echo "$KERNEL_VERSION" | cut -d . -f 3`"
if [ "$KERNEL_VERSION_SUBLEVEL" -gt 255 ]; then
    KERNEL_VERSION_SUBLEVEL=255
fi

if [ x"$TYPE" = xtarget ]; then
    HEADER_MACRO="_BITS_CONFIG_H"
    PREFIX="__"
else
    HEADER_MACRO="_RETROLIBC_CONFIG_H"
    PREFIX="RETROLIBC_"
fi

KERNEL_VERSION_CODE="`expr $KERNEL_VERSION_MAJOR \* 65536 + $KERNEL_VERSION_PATCHLEVEL \* 256 + $KERNEL_VERSION_SUBLEVEL`"

KERNEL_VERSION_CODE_2_2="`expr 2 \* 65536 + 2 \* 256`"
KERNEL_VERSION_CODE_2_4="`expr 2 \* 65536 + 4 \* 256`"
KERNEL_VERSION_CODE_2_6="`expr 2 \* 65536 + 6 \* 256`"
KERNEL_VERSION_CODE_5_1="`expr 5 \* 65536 + 1 \* 256`"

echo "#ifndef $HEADER_MACRO"
echo "#define $HEADER_MACRO"
echo
echo "#define $PREFIX""LINUX_VERSION_CODE $KERNEL_VERSION_CODE"
echo "#define $PREFIX""KERNEL_VERSION(a, b, c) (((a) << 16) + ((b) << 8) + ((c) > 255 ? 255 : (c)))"
echo
if [ x"$USE_FILE64" != x"0" -a "$KERNEL_VERSION_CODE" -ge "$KERNEL_VERSION_CODE_2_4" ]; then
    echo "#define $PREFIX""USE_FILE64 1"
fi
if [ x"$USE_FS64" != x"0" -a "$KERNEL_VERSION_CODE" -ge "$KERNEL_VERSION_CODE_2_6" ]; then
    echo "#define $PREFIX""USE_FS64 1"
fi
if [ x"$USE_IPC64" != x"0" -a "$KERNEL_VERSION_CODE" -ge "$KERNEL_VERSION_CODE_2_4" ]; then
    echo "#define $PREFIX""USE_IPC64 1"
fi
if [ x"$USE_RT_SIGNAL" != x"0" -a "$KERNEL_VERSION_CODE" -ge "$KERNEL_VERSION_CODE_2_2" ]; then
    echo "#define $PREFIX""USE_RT_SIGNAL 1"
fi
if [ x"$USE_TIME64" != x"0" -a "$KERNEL_VERSION_CODE" -ge "$KERNEL_VERSION_CODE_5_1" ]; then
    echo "#define $PREFIX""USE_TIME64 1"
fi
echo
echo "#endif"
