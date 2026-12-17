#pragma once
#ifdef __SWITCH__
asm(".pushsection .rodata.pack,\"a\"\n.balign 16\npack:\n.incbin \"pack.bin\"\n.popsection\n");
extern const unsigned char pack[];
#else
static unsigned char pack[4761386];
#endif
#define SKIN59 (pack+0)
#define LEN_SKIN59 6144
#define SKIN60 (pack+6144)
#define LEN_SKIN60 6144
#define SKIN61 (pack+12288)
#define LEN_SKIN61 16384
#define SKIN62 (pack+28672)
#define LEN_SKIN62 16384
#define SKIN63 (pack+45056)
#define LEN_SKIN63 6144
#define SKIN64 (pack+51200)
#define LEN_SKIN64 6144
#define SKIN66 (pack+57344)
#define LEN_SKIN66 16384
#define SKIN67 (pack+73728)
#define LEN_SKIN67 16384
#define SKIN68 (pack+90112)
#define LEN_SKIN68 6144
#define SKIN69 (pack+96256)
#define LEN_SKIN69 6144
#define SKIN47 (pack+102400)
#define LEN_SKIN47 8192
#define SKIN48 (pack+110592)
#define LEN_SKIN48 16384
#define SKIN50 (pack+126976)
#define LEN_SKIN50 12288
#define SKIN51 (pack+139264)
#define LEN_SKIN51 16384
#define BEDICON (pack+155648)
#define LEN_BEDICON 16384
#define CATS (pack+172032)
#define LEN_CATS 90112
#define WOODS (pack+262144)
#define LEN_WOODS 6144
#define PAGE (pack+268288)
#define LEN_PAGE 106288
#define TOAST (pack+374576)
#define LEN_TOAST 20480
#define DISCS (pack+395056)
#define LEN_DISCS 4096
#define BUTTONS (pack+399152)
#define LEN_BUTTONS 32000
#define FLIP (pack+431152)
#define LEN_FLIP 37138
#define ACHIEVE (pack+468292)
#define LEN_ACHIEVE 326022
#define TRACK_cat (pack+794316)
#define LEN_TRACK_cat 1400008
#define TRACK_chirp (pack+2194324)
#define LEN_TRACK_chirp 1370338
#define TRACK_stal (pack+3564664)
#define LEN_TRACK_stal 1196722
