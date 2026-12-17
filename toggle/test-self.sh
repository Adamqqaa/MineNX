#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
root=$PWD
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
if [ "$#" -gt 0 ]; then cp "$1" "$d/old.nro"; else
 curl -fsSL https://github.com/Adamqqaa/MineNX/releases/download/toggle-v1.1.0/MineNX-Toggle.nro -o "$d/old.nro"
fi
cc -O2 -I/opt/homebrew/opt/openssl/include toggle/test-self.c -L/opt/homebrew/opt/openssl/lib -lcrypto -lz -o "$d/test"
cd "$d"
./test old.nro "$root/MineNX-Toggle.nro" "$root/updates/toggle.txt"
