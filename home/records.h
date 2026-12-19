#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#ifdef __SWITCH__
#define MUSIC_DIR "sdmc:/switch/MineNX/music"
#else
#define MUSIC_DIR "switch/MineNX/music"
#endif
#define MUSIC_DOWNLOADS "Downloads"
#define RECORDS 256
static char files[RECORDS][512],folders[32][160]={"Minecraft"};
#include "playlist.h"
#define BUILTIN_NAMES "Beginning 2","Cat","Chirp","Stal",EXTRA_NAMES
enum { BUILTINS=sizeof((const char*[]){BUILTIN_NAMES})/sizeof(const char*) };
static const char*tracks[RECORDS]={BUILTIN_NAMES};
static int totalTracks=BUILTINS,folderCount=1,groupOf[RECORDS],playMode,scannedMusic;
static float songTime,songLength;
static int playingIndex=-1;
static int musicOpen;
static int byName(const void*a,const void*b){return strcasecmp(a,b);}
static void readFolder(const char*path,int group){
 DIR*d=opendir(path);if(!d)return;
 int first=totalTracks;struct dirent*de;
 while(totalTracks<RECORDS&&(de=readdir(d))){
  if(de->d_name[0]=='.')continue;
  const char*ext=strrchr(de->d_name,'.');
  if(!ext||(strcasecmp(ext,".ogg")&&strcasecmp(ext,".wav")&&strcasecmp(ext,".mp3")))continue;
  char*p=files[totalTracks];struct stat st;
  if(snprintf(p,512,"%s/%s",path,de->d_name)>=512||stat(p,&st)||!S_ISREG(st.st_mode))continue;
  totalTracks++;
 }
 closedir(d);qsort(files+first,totalTracks-first,512,byName);
 for(int i=first;i<totalTracks;i++){groupOf[i]=group;tracks[i]=strrchr(files[i],'/')+1;}
}
static void scanMusic(void){
 if(scannedMusic)return;
 scannedMusic=1;
 DIR*d=opendir(MUSIC_DIR);if(!d)return;
 strcpy(folders[1],"SD");readFolder(MUSIC_DIR,1);if(totalTracks>BUILTINS)folderCount++;
 struct dirent*de;
 while((de=readdir(d))&&folderCount<32&&totalTracks<RECORDS){
  if(de->d_name[0]=='.')continue;
  char path[512];struct stat st;
  if(snprintf(path,sizeof path,"%s/%s",MUSIC_DIR,de->d_name)>=sizeof path||stat(path,&st)||!S_ISDIR(st.st_mode))continue;
  int start=totalTracks;readFolder(path,folderCount);
  if(start<totalTracks)snprintf(folders[folderCount++],160,"%.159s",de->d_name);
 }
 closedir(d);
}
// Re-scan after a playlist or download is written, keeping the current song.
static void musicReload(void){
 char keep[512]={0};int wasLocal=track>=BUILTINS;
 if(track>=0&&track<totalTracks&&wasLocal)snprintf(keep,sizeof keep,"%s",files[track]);
 totalTracks=BUILTINS;folderCount=1;strcpy(folders[0],"Minecraft");scannedMusic=0;
 scanMusic();
 if(wasLocal){
  for(int i=BUILTINS;keep[0]&&i<totalTracks;i++)if(!strcmp(files[i],keep)){
   track=i;if(playingIndex>=0)playingIndex=i;return;
  }
  track=0;if(playingIndex>=0)playingIndex=0;
 }
}
static const char *folderLabel(int group){
 return !strcmp(folders[group],MUSIC_DOWNLOADS)?tr("Загрузки"):folders[group];
}
static int songNext(int dir,int playlist){
 int g=groupOf[track];
 if(playlist)g=mod(g+dir,folderCount);
 int first=0;while(first<totalTracks&&groupOf[first]!=g)first++;
 if(first==totalTracks)return 0;
 int n=1;while(first+n<totalTracks&&groupOf[first+n]==g)n++;
 if(playlist)return first;
 if(!dir&&playMode==1)return track;
 if(!dir&&playMode==2&&n>1)dir=1+rand()%(n-1);
 return first+mod(track-first+(dir?dir:1),n);
}
static unsigned le32(const unsigned char*p){return (unsigned)p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;}
static float duration(int idx){
 if(idx<BUILTINS)return (float[]){182.603f,185.343f,185.583f,150.857f,EXTRA_SECONDS}[idx];
 FILE*f=fopen(files[idx],"rb");if(!f)return 0;
 unsigned char b[4096];size_t n=fread(b,1,sizeof b,f);fseek(f,0,SEEK_END);long size=ftell(f);float result=0;
 if(n>=44&&!memcmp(b,"RIFF",4)&&le32(b+28))result=(size-44)/(float)le32(b+28);
 if(n>=48&&!memcmp(b,"OggS",4)){
  unsigned rate=0;
  for(size_t i=0;i+16<n;i++)if(!memcmp(b+i,"\1vorbis",7)){rate=le32(b+i+12);break;}
  if(rate)for(long end=size;end>0&&end>size-65536&&!result;end-=4070){
   long pos=end>4096?end-4096:0;fseek(f,pos,SEEK_SET);int len=fread(b,1,4096,f);
   for(int i=len-27;i>=0;i--)if(!memcmp(b+i,"OggS",4)&&b[i+4]==0&&le32(b+i+10)==0){result=le32(b+i+6)/(float)rate;break;}
  }
 }
 if(n>=4&&!strcasecmp(strrchr(files[idx],'.'),".mp3")){
  static const int rates[]={0,32,40,48,56,64,80,96,112,128,160,192,224,256,320,0};
  long pos=0;if(n>10&&!memcmp(b,"ID3",3))pos=10+((b[6]&127)<<21)+((b[7]&127)<<14)+((b[8]&127)<<7)+(b[9]&127);
  fseek(f,pos,SEEK_SET);n=fread(b,1,sizeof b,f);
  for(size_t i=0;i+4<n;i++)if(b[i]==255&&(b[i+1]&254)==250&&rates[b[i+2]>>4]){result=(size-pos)/(125.f*rates[b[i+2]>>4]);break;}
 }
 fclose(f);return result;
}
