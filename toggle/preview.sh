#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
root=$PWD
out=$(mktemp -d)
cc -O2 -Wall toggle/preview.c $(pkg-config --cflags --libs freetype2) -lm -o "$out/preview"
cd "$out"
ln -s "$root/romfs" .
ln -s "$root/docs" .
./preview
for f in *.ppm; do sips -s format png "$f" --out "${f%.ppm}.png" >/dev/null; done
echo "$out"
