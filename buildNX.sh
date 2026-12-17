#!/bin/bash
set -eu
export PATH=/opt/homebrew/opt/llvm@22/bin:/opt/homebrew/opt/lld@22/bin:$PATH
d=${NX_DKP:-$PWD/../opt/devkitpro}; n=$d/libnx; a=$d/devkitA64/aarch64-none-elf; g=$d/devkitA64/lib/gcc/aarch64-none-elf/15.2.0
c=$a/include/c++/15.2.0
if [ $# -gt 0 ];then
 f=$1
 clang++ -Wno-invalid-constexpr -nostdinc++ --target=aarch64-none-elf -mcpu=cortex-a57 -fPIE -ffunction-sections -fdata-sections -O2 -std=gnu++20 -frtti -fexceptions -D__SWITCH__ -DNXUI_BACKEND_SDL2 -DSWITCHU_VERSION='"2.2"' -I. -Ifork/lib/nxui/include -Ifork/lib/nxui/include/nxui/third_party/stb -Ifork/projects/common/include -Ifork/projects/menu/src -Ifork/projects/manager/src -I$n/include -I$d/portlibs/switch/include -isystem $c -isystem $c/aarch64-none-elf -isystem $a/include -c "$f" -o "obj/$(basename "$f").o"
 exit
fi
mkdir -p obj
printf '%s\n' fork/lib/nxui/src/core/{Application,Animation,I18n,Input,Theme,Font,GpuDevice_sdl2,Renderer_sdl2,Texture_sdl2}.cpp fork/lib/nxui/src/{widgets,focus}/*.cpp fork/projects/menu/src/widgets/{ActionButton,OverlayDialog,SelectionCursor}.cpp fork/projects/manager/src/*.cpp | xargs -P 6 -n1 bash buildNX.sh
