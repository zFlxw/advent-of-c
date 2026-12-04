#!/bin/sh

set -e
cd "$(dirname "$0")"
if [ "$1" = "debug" ]; then
    flags="-g -O0 -fsanitize=address,undefined"
else
    flags="-O2"
fi
cc -std=c11 -Wall -Wextra $flags -o main main.c
