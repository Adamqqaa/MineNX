#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
root=$PWD
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
# Simulate an earlier installation without relying on an external release.
python3 - "$d/old.nro" <<'PYTHON'
import struct, sys
from pathlib import Path
data = bytearray(Path('MineNX-Toggle.nro').read_bytes())
aset = struct.unpack_from('<I', data, 24)[0]
nacp = aset + struct.unpack_from('<Q', data, aset + 24)[0]
start = nacp + 0x3060
data[start:start+16] = b'0.0.1'.ljust(16, bytes(1))
Path(sys.argv[1]).write_bytes(data)
PYTHON
cc -O2 -I/opt/homebrew/opt/openssl/include toggle/test-self.c -L/opt/homebrew/opt/openssl/lib -lcrypto -lz -o "$d/test"
cd "$d"
./test old.nro "$root/MineNX-Toggle.nro" "$root/updates/toggle.txt"
