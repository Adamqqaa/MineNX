set -e
bash link.sh
nacptool --create 'NXToggle + MineNX' 'MineNX fork / CardsNX' '0.23.0' manager.nacp
elf2nro NXToggle-MineNX.elf NXToggle-MineNX.nro --icon=romfs/icon.jpg --nacp=manager.nacp --romfsdir=romfs
