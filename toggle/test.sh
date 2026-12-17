#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
d=$(mktemp -d)
root=$PWD
cc -O2 -Wall -Wextra -I/opt/homebrew/opt/openssl/include toggle/test.c -L/opt/homebrew/opt/openssl/lib -lcrypto -lz -o "$d/test"
for mask in 0 7 15; do
 mkdir "$d/$mask"
 (cd "$d/$mask"; ../test "$root/updates/home.txt" "$root/MineNX-HOME.zip" "$mask")
done
rm -rf "$d"
