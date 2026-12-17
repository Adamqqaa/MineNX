#!/bin/bash
set -eu
cd "$(dirname "$0")"

d=${NX_DKP:-$DEVKITPRO}; n=$d/libnx; a=$d/devkitA64/aarch64-none-elf; g=$d/devkitA64/lib/gcc/aarch64-none-elf/15.2.0
export PATH=/opt/homebrew/opt/llvm@22/bin:/opt/homebrew/opt/lld@22/bin:$PATH
clang --target=aarch64-none-elf -mcpu=cortex-a57 -fPIE -ffunction-sections -fdata-sections -O2 -fno-unroll-loops -D__SWITCH__ -I$n/include -I$d/portlibs/switch/include/freetype2 -I$d/portlibs/switch/include -isystem $a/include -c main.c -o main.o
ld.lld -T ../home/nx.ld --no-relax -pie --no-dynamic-linker --gc-sections -z max-page-size=4096 -z text -z now --build-id=sha1 --eh-frame-hdr -u _start $g/crti.o $g/crtbegin.o main.o -L$n/lib -L$a/lib/pic -L$g/pic -L$g -L$d/portlibs/switch/lib --start-group -lcurl -ljson-c -lfreetype -lharfbuzz -lstdc++ -lpng16 -lbz2 -lz -lnx -lm -lc -lsysbase -lgcc --end-group $g/crtend.o $g/crtn.o -o Toggle.elf
nacptool --create 'MineNX Toggle' 'Adamqqaa' "$(awk '/TOGGLE_VERSION/{gsub(/"/,"",$3);print $3}' version.h)" toggle.nacp
elf2nro Toggle.elf ../MineNX-Toggle.nro --icon=../standalone/icon.jpg --nacp=toggle.nacp
