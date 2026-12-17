#!/bin/bash
set -eu
export NX_DKP=${NX_DKP:-$DEVKITPRO}
(cd home && bash build.sh)
mkdir -p romfs/MineNX
cp home/main romfs/MineNX/main
python3 - <<'PY'
import pathlib,zlib
data=pathlib.Path('home/main').read_bytes()
assert data.startswith(b'NSO0')
pathlib.Path('fork/projects/manager/src/MinePayload.inc').write_text('{"romfs:/MineNX/main",menu,%d,%du},\n'%(len(data),zlib.crc32(data)))
PY
bash buildNX.sh
bash finish.sh
