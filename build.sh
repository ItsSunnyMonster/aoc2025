#!/bin/sh

mkdir -p build
cd "$1"
gcc -O3 -Wall -Wextra *.c ../common/*.c -o "../build/$1"
time ../build/$1
