set -eu

d=${NX_DKP:-$DEVKITPRO}; n=$d/libnx; a=$d/devkitA64/aarch64-none-elf; g=$d/devkitA64/lib/gcc/aarch64-none-elf/15.2.0
export PATH=/opt/homebrew/opt/llvm@22/bin:/opt/homebrew/opt/lld@22/bin:$PATH
clang --target=aarch64-none-elf -mcpu=cortex-a57 -fPIE -ffunction-sections -fdata-sections -O2 -fno-unroll-loops -D__SWITCH__ -I$n/include -I$d/portlibs/switch/include -isystem $a/include -c main.c -o main.o
c=$a/include/c++/15.2.0
 clang++ -Wno-invalid-constexpr -nostdinc++ --target=aarch64-none-elf -mcpu=cortex-a57 -fPIE -ffunction-sections -fdata-sections -O2 -std=gnu++20 -frtti -fexceptions -D__SWITCH__ -I$n/include -I$d/portlibs/switch/include -isystem $c -isystem $c/aarch64-none-elf -isystem $a/include -c hbl.cpp -o hbl.o
ld.lld -T nx.ld --no-relax -pie --no-dynamic-linker --gc-sections -z max-page-size=4096 -z text -z now --build-id=sha1 --eh-frame-hdr -u _start $g/crti.o $g/crtbegin.o main.o hbl.o -L$n/lib -L$a/lib/pic -L$g/pic -L$g -L$d/portlibs/switch/lib --start-group -lcurl -lz -lEGL -lGLESv2 -lglapi -ldrm_nouveau -lSDL2_mixer -lSDL2 -lmodplug -lvorbisidec -lvorbis -lmpg123 -lopusfile -lopus -logg -lstdc++ -lnx -lm -lc -lsysbase -lgcc --end-group $g/crtend.o $g/crtn.o -o MineNX.elf
elf2nso MineNX.elf main
