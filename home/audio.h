#ifndef MINENX_AUDIO_H
#define MINENX_AUDIO_H
#include "records.h"
enum {SFX_CLICK=0,SFX_TOGGLE,SFX_CHEST_OPEN,SFX_CHEST_CLOSE,SFX_ORB,SFX_LEVELUP,SFX_ERROR,SFX_SLEEP,SFX_PAGE,SFX_MUSIC,SFX_COUNT};
static int rainVolume=60;
static int soundOn=1,musicOn=1,soundVolume=60;
#ifdef __SWITCH__
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "sound_defs.h"
extern const unsigned char soundData[];
static Mix_Chunk *chunks[SFX_MUSIC];
static Mix_Music *music;
asm(".pushsection .rodata.rain,\"a\"\n.balign 16\nrainStart:\n.incbin \"rain.wav\"\nrainEnd:\n.popsection\n");
extern const unsigned char rainStart[],rainEnd[];
static Mix_Chunk *rainLoop;
static int rainGain;

static int audioReady,sdlAudio,mixOpened,mixInited,audioPaused;
static void rainAudio(void){
 if(!audioReady||audioPaused||!rainLoop)return;
 int gain=(int)(rain*rainVolume*.65f+.5f);
 if(gain==rainGain)return;
 if(gain==0)Mix_HaltChannel(0);
 else{
  Mix_VolumeChunk(rainLoop,gain);
  if(!rainGain)Mix_PlayChannel(0,rainLoop,-1);
 }
 rainGain=gain;
}
static void audioApply(void){
 if(!audioReady)return;
 int volume=soundVolume<0?0:soundVolume>100?100:soundVolume;
 rainAudio();
 Mix_VolumeMusic(volume*MIX_MAX_VOLUME/100);
 Mix_Volume(-1,volume*MIX_MAX_VOLUME/100);
 if(!music)return;
 if(!musicOn){if(Mix_PlayingMusic())Mix_PauseMusic();return;}
 if(audioPaused){if(Mix_PlayingMusic())Mix_PauseMusic();return;}
 if(!Mix_PlayingMusic())Mix_FadeInMusic(music,0,320);
 else Mix_ResumeMusic();
}
asm(".pushsection .rodata.playlist,\"a\"\n.balign 16\nplaylistData:\n.incbin \"playlist.bin\"\n.popsection\n");
extern const unsigned char playlistData[];
static void selectMusic(void){
 if(!mixOpened||!mixInited)return;
 const unsigned char*p[]={soundData+soundOff[8],TRACK_cat,TRACK_chirp,TRACK_stal};
 int len[]={soundLen[8],LEN_TRACK_cat,LEN_TRACK_chirp,LEN_TRACK_stal};
 static const int bytes[]={EXTRA_BYTES};
 _Static_assert(sizeof(bytes)/sizeof(*bytes)==BUILTINS-4,"playlist sizes");
 Mix_Music *next;
 if(track>=BUILTINS)next=Mix_LoadMUS(files[track]);
 else{
  const unsigned char *src=playlistData;
  int size;
  if(track<4){src=p[track];size=len[track];}
  else{for(int i=0;i<track-4;i++)src+=bytes[i];size=bytes[track-4];}
  next=Mix_LoadMUS_RW(SDL_RWFromConstMem(src,size),1);
 }
 if(!next){track=playingIndex<0?0:playingIndex;showNotice(tr("Не удалось загрузить музыку"));return;}
 if(music){Mix_HaltMusic();Mix_FreeMusic(music);}
 music=next;playingIndex=track;songLength=duration(track);songTime=0;
}
static void environmentInit(void);
static Mix_Chunk*environment[3];
static void audioInit(void){
 if(audioReady)return;
 SDL_SetMainReady();
 if(SDL_InitSubSystem(SDL_INIT_AUDIO)<0)return;
 sdlAudio=1;
 int codecs=Mix_Init(MIX_INIT_OGG|MIX_INIT_MP3);mixInited=1;
 if(Mix_OpenAudio(48000,AUDIO_S16SYS,2,2048)!=0){Mix_Quit();mixInited=0;return;}
 mixOpened=1;Mix_AllocateChannels(12);Mix_ReserveChannels(4);environmentInit();
 rainLoop=Mix_LoadWAV_RW(SDL_RWFromConstMem(rainStart,(int)((uintptr_t)rainEnd-(uintptr_t)rainStart)),1);
 for(int i=0;i<8;i++)
  if(soundLen[i])chunks[i]=Mix_LoadWAV_RW(SDL_RWFromConstMem(soundData+soundOff[i],soundLen[i]),1);
 chunks[SFX_PAGE]=Mix_LoadWAV_RW(SDL_RWFromConstMem(FLIP,LEN_FLIP),1);

 if(codecs&MIX_INIT_OGG)selectMusic();
 audioReady=1;
 audioApply();
}
static void audioStop(void){
 audioReady=0;
 if(mixOpened)Mix_HaltChannel(-1);
 for(int i=0;i<3;i++)if(environment[i]){Mix_FreeChunk(environment[i]);environment[i]=NULL;}
 if(rainLoop){Mix_FreeChunk(rainLoop);rainLoop=NULL;}rainGain=0;
 if(music){Mix_HaltMusic();Mix_FreeMusic(music);music=NULL;}
 for(int i=0;i<SFX_MUSIC;i++){if(chunks[i]){Mix_FreeChunk(chunks[i]);chunks[i]=NULL;}}
 if(mixOpened){Mix_CloseAudio();mixOpened=0;}
 if(mixInited){Mix_Quit();mixInited=0;}
 if(sdlAudio){SDL_QuitSubSystem(SDL_INIT_AUDIO);sdlAudio=0;}
}
static void audioPause(void){
 if(!audioReady)return;
 audioPaused=1;Mix_PauseMusic();Mix_Pause(-1);
}
static void audioResume(void){
 if(!audioReady)return;
 audioPaused=0;Mix_Resume(-1);audioApply();
}
static void audioSfx(int id){
 if(!audioReady||audioPaused||!soundOn||soundVolume<=0||id<0||id>=SFX_MUSIC||!chunks[id])return;
 Mix_Volume(-1,(soundVolume>100?100:soundVolume)*MIX_MAX_VOLUME/100);
 Mix_PlayChannel(-1,chunks[id],0);
}
#else
static void rainAudio(void){}
static void selectMusic(void){playingIndex=track;songTime=0;songLength=duration(track);}
static int audioReady;
static void audioInit(void){audioReady=0;}
static void audioStop(void){}
static void audioApply(void){}
static void audioPause(void){}
static void audioResume(void){}
static void audioSfx(int id){(void)id;}
#endif
#endif
