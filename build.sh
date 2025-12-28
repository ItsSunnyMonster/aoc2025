#!/bin/sh

# SPDX-FileCopyrightText: 2025 SunnyMonster
#
# SPDX-License-Identifier: CC0-1.0

mkdir -p build
cd "$1"
gcc -O3 -Wall -Wextra *.c ../common/*.c -o "../build/$1"
time ../build/$1
