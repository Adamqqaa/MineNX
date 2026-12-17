#!/bin/bash
set -eu
cd "$(dirname "$0")/home"
VERSION="${VERSION:-0.22.3}"
d=${NX_DKP:-$DEVKITPRO}; n=$d/libnx; a=$d/devkitA64/aarch64-none-elf; g=$d/devkitA64/lib/gcc/aarch64-none-elf/15.2.0
export PATH=/opt/homebrew/opt/llvm@22/bin:/opt/homebrew/opt/lld@22/bin:$PATH
clang --target=aarch64-none-elf -mcpu=cortex-a57 -fPIE -ffunction-sections -fdata-sections -O2 -fno-unroll-loops -D__SWITCH__ -I$n/include -I$d/portlibs/switch/include -isystem $a/include -I. -c ../standalone/main.c -o main.o
ld.lld -T nx.ld --no-relax -pie --no-dynamic-linker --gc-sections -z max-page-size=4096 -z text -z now --build-id=sha1 --eh-frame-hdr -u _start $g/crti.o $g/crtbegin.o main.o -L$n/lib -L$a/lib/pic -L$g/pic -L$g -L$d/portlibs/switch/lib --start-group -lcurl -lz -lEGL -lGLESv2 -lglapi -ldrm_nouveau -lSDL2_mixer -lSDL2 -lmodplug -lvorbisidec -lvorbis -lmpg123 -lopusfile -lopus -logg -lstdc++ -lnx -lm -lc -lsysbase -lgcc --end-group $g/crtend.o $g/crtn.o -o MineNX.elf
nacptool --create 'MineNX' 'MineNX' "$VERSION" app.nacp
elf2nro MineNX.elf ../MineNX.nro --icon=../standalone/icon.jpg --nacp=app.nacp
cd ..
python3 check.py
