#!/bin/bash
set -eu
export PATH=/opt/homebrew/opt/llvm@22/bin:/opt/homebrew/opt/lld@22/bin:$PATH
d=${NX_DKP:-$PWD/../opt/devkitpro}; n=$d/libnx; a=$d/devkitA64/aarch64-none-elf; g=$d/devkitA64/lib/gcc/aarch64-none-elf/15.2.0
ld.lld -T home/nx.ld --no-relax -pie --no-dynamic-linker --gc-sections -z max-page-size=4096 -z text -z now --build-id=sha1 --eh-frame-hdr -u _start $g/crti.o $g/crtbegin.o obj/*.o -L$n/lib -L$a/lib/pic -L$g/pic -L$g -L$d/portlibs/switch/lib --start-group -lminizip -lcurl -lSDL2_ttf -lharfbuzz-subset -lharfbuzz -lfreetype -lpng16 -lbz2 -lwebp -lz -lEGL -lGLESv2 -lglapi -ldrm_nouveau -lSDL2_mixer -lSDL2 -lmodplug -lvorbisidec -lvorbis -lmpg123 -lopusfile -lopus -logg -lstdc++ -lnx -lm -lc -lsysbase -lgcc --end-group $g/crtend.o $g/crtn.o -o NXToggle-MineNX.elf
