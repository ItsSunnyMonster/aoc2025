#!/bin/sh

mkdir -p build
cd "$1"
gcc -O0 -Wall -Wextra -o "../build/$1" "main.c"
time ../build/$1
