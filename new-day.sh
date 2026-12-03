#!/bin/sh

set -e
dir=$(printf "day%02d" "$1")
[ -e "$dir" ] && { echo "$dir already exists"; exit 1; }
cp -r template "$dir"
touch "$dir/input.txt"
echo "created $dir"
