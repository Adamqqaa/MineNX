#pragma once
// Music library. Local files and folders are still the source of truth; the
// console adds keyless catalogue search and a download folder. Muzofond is
// queried first; Openverse is the fallback.
#include "musicjson.h"
#include "musicmuzofond.h"
#include <pthread.h>
#include <stdatomic.h>
#ifdef __SWITCH__
#include <curl/curl.h>
#endif

#define MUSIC_PLAYLISTS 29

enum {
 MUSIC_PL_OK=0,
 MUSIC_PL_EXISTS=-1,
 MUSIC_PL_BAD=-2,
 MUSIC_PL_FULL=-3,
 MUSIC_PL_FAIL=-4,
 MUSIC_PL_EMPTY=-5,
 MUSIC_PL_TAKEN=-6,
 MUSIC_PL_BUILTIN=-7
};

static int musicTab,musicRow;
static char musicQuery[256];
static OnlineTrack onlineResults[MUSIC_SEARCH_LIMIT];
static int onlineCount;
static int musicSearchBusy,musicSearchErr;
static int musicDownloadBusy,musicDownloadErr,musicPlayAfter;
static OnlineTrack musicDownloadTrack;
static char musicDownloadFinal[512],musicDownloadPart[512];
static char musicPlaylistDirs[MUSIC_PLAYLISTS][160];
static int musicPlaylistDirCount;
static atomic_int musicNetDone,musicNetResult,musicProgressBytes,musicProgressTotal;
static int musicNetAlive,musicNetJob;
static char musicSearchUrl[1536];
static char musicFallbackUrl[1536];
#ifdef __SWITCH__
static pthread_t musicNetThread;
static char musicJson[2097153];
static size_t musicJsonLength;
#endif

static int musicNetBusy(void){return musicSearchBusy||musicDownloadBusy||musicNetAlive;}

static void musicTrim(char *s){
 char *start=s;while(*start&&isspace((unsigned char)*start))start++;
 if(start!=s)memmove(s,start,strlen(start)+1);
 size_t n=strlen(s);while(n&&isspace((unsigned char)s[n-1]))s[--n]=0;
}

static int musicFolderNameValid(const char *name){
 size_t n=strlen(name);
 if(!n||n>120||!strcmp(name,".")||!strcmp(name,"..")||name[0]=='.')return 0;
 if(name[n-1]==' '||name[n-1]=='.')return 0;
 for(size_t i=0;i<n;i++){
  unsigned char c=(unsigned char)name[i];
  if(c<32||c=='/'||c=='\\'||c==':'||c=='*'||c=='?'||c=='"'||c=='<'||c=='>'||c=='|')return 0;
 }
 return 1;
}

static void musicMakeDirs(void){
#ifdef __SWITCH__
 mkdir("sdmc:/switch",0777);
 mkdir("sdmc:/switch/MineNX",0777);
#else
 mkdir("switch",0777);
 mkdir("switch/MineNX",0777);
#endif
 mkdir(MUSIC_DIR,0777);
}

static void musicPlaylistsScan(void){
 musicPlaylistDirCount=0;
 DIR *d=opendir(MUSIC_DIR);if(!d)return;
 struct dirent *entry;
 while((entry=readdir(d))&&musicPlaylistDirCount<MUSIC_PLAYLISTS){
  if(entry->d_name[0]=='.')continue;
  char path[512];struct stat st;
  if(snprintf(path,sizeof path,"%s/%s",MUSIC_DIR,entry->d_name)>=sizeof path||stat(path,&st)||!S_ISDIR(st.st_mode))continue;
  if(strlen(entry->d_name)>=sizeof musicPlaylistDirs[0])continue;
  strcpy(musicPlaylistDirs[musicPlaylistDirCount++],entry->d_name);
 }
 closedir(d);
 qsort(musicPlaylistDirs,musicPlaylistDirCount,sizeof musicPlaylistDirs[0],byName);
}

static const char *musicFolderLabel(const char *name){
 return !strcmp(name,MUSIC_DOWNLOADS)?tr("Загрузки"):name;
}

static int musicPlaylistFind(const char *name){
 for(int i=0;i<musicPlaylistDirCount;i++)if(!strcmp(musicPlaylistDirs[i],name))return i;
 return -1;
}

static int musicPlaylistCreate(const char *name){
 musicPlaylistsScan();
 if(musicPlaylistDirCount>=MUSIC_PLAYLISTS)return MUSIC_PL_FULL;
 if(!musicFolderNameValid(name))return MUSIC_PL_BAD;
 char path[512];
 if(snprintf(path,sizeof path,"%s/%s",MUSIC_DIR,name)>=sizeof path)return MUSIC_PL_BAD;
 struct stat st;
 if(!stat(path,&st))return MUSIC_PL_EXISTS;
 musicMakeDirs();
 if(mkdir(path,0777))return MUSIC_PL_FAIL;
 musicPlaylistsScan();
 return MUSIC_PL_OK;
}

static int musicPlaylistGroup(const char *name){
 for(int g=1;g<folderCount;g++)if(!strcmp(folders[g],name))return g;
 return -1;
}

static int musicOpenPlaylist(const char *name){
 int g=musicPlaylistGroup(name);
 if(g<0)return MUSIC_PL_EMPTY;
 int first=-1;
 for(int i=0;i<totalTracks;i++)if(groupOf[i]==g){first=i;break;}
 if(first<0)return MUSIC_PL_EMPTY;
 track=first;discOffset=0;selectMusic();audioApply();dirty=1;musicOpen=0;
 return MUSIC_PL_OK;
}

static int musicPlaylistAdd(const char *name){
 if(track<0||track>=totalTracks)return MUSIC_PL_FAIL;
 if(track<BUILTINS)return MUSIC_PL_BUILTIN;
 char dir[512];struct stat st;
 if(snprintf(dir,sizeof dir,"%s/%s",MUSIC_DIR,name)>=sizeof dir||stat(dir,&st)||!S_ISDIR(st.st_mode))return MUSIC_PL_EMPTY;
 const char *source=files[track];
 const char *base=strrchr(source,'/');base=base?base+1:source;
 char target[512],part[516];
 if(snprintf(target,sizeof target,"%s/%s",dir,base)>=sizeof target)return MUSIC_PL_FAIL;
 if(!stat(target,&st))return MUSIC_PL_TAKEN;
 if(snprintf(part,sizeof part,"%s.part",target)>=sizeof part)return MUSIC_PL_FAIL;
 FILE *in=fopen(source,"rb");if(!in)return MUSIC_PL_FAIL;
 FILE *out=fopen(part,"wb");if(!out){fclose(in);return MUSIC_PL_FAIL;}
 static unsigned char buffer[32768];
 size_t n;
 while((n=fread(buffer,1,sizeof buffer,in))>0)if(fwrite(buffer,1,n,out)!=n)break;
 int ok=!ferror(in)&&n==0;
 if(fclose(in))ok=0;
 if(fclose(out))ok=0;
 if(!ok){remove(part);return MUSIC_PL_FAIL;}
 if(rename(part,target)){remove(part);return MUSIC_PL_FAIL;}
 musicReload();
 return MUSIC_PL_OK;
}

#ifdef __SWITCH__
static int musicProgressCallback(void *data,curl_off_t total,curl_off_t now,curl_off_t uploadTotal,curl_off_t uploadNow){
 (void)data;(void)uploadTotal;(void)uploadNow;
 atomic_store(&musicProgressTotal,total>2000000000?(int)2000000000:(int)(total>0?total:0));
 atomic_store(&musicProgressBytes,now>2000000000?(int)2000000000:(int)(now>0?now:0));
 return 0;
}

static CURL *musicCurl(const char *url,long timeout){
 CURL *c=curl_easy_init();if(!c)return NULL;
 curl_easy_setopt(c,CURLOPT_URL,url);
 curl_easy_setopt(c,CURLOPT_NOSIGNAL,1L);
 curl_easy_setopt(c,CURLOPT_FOLLOWLOCATION,1L);
 curl_easy_setopt(c,CURLOPT_MAXREDIRS,5L);
 curl_easy_setopt(c,CURLOPT_CONNECTTIMEOUT,8L);
 curl_easy_setopt(c,CURLOPT_TIMEOUT,timeout);
 curl_easy_setopt(c,CURLOPT_IPRESOLVE,CURL_IPRESOLVE_V4);
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYPEER,1L);
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYHOST,2L);
 curl_easy_setopt(c,CURLOPT_PROTOCOLS,(long)CURLPROTO_HTTPS);
 curl_easy_setopt(c,CURLOPT_REDIR_PROTOCOLS,(long)CURLPROTO_HTTPS);
 curl_easy_setopt(c,CURLOPT_USERAGENT,"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0 Safari/537.36");
 return c;
}

static size_t musicJsonWrite(char *data,size_t size,size_t count,void *unused){
 (void)unused;
 size_t bytes=size*count;
 if(musicJsonLength+bytes>=sizeof musicJson)return 0;
 memcpy(musicJson+musicJsonLength,data,bytes);
 musicJsonLength+=bytes;musicJson[musicJsonLength]=0;
 return bytes;
}

static size_t musicFileWrite(char *data,size_t size,size_t count,void *file){
 return fwrite(data,size,count,(FILE*)file);
}

static int musicAudioValid(const char *path,const char *extension){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 unsigned char head[4];size_t n=fread(head,1,sizeof head,f);
 fseek(f,0,SEEK_END);long size=ftell(f);fclose(f);
 if(n<4||size<1024)return 0;
 if(!strcmp(extension,"mp3"))return !memcmp(head,"ID3",3)||(head[0]==0xff&&(head[1]&0xe0)==0xe0);
 if(!strcmp(extension,"ogg"))return !memcmp(head,"OggS",4);
 if(!strcmp(extension,"wav"))return !memcmp(head,"RIFF",4);
 return 0;
}

static int musicSearchFetch(const char *url,int muzofond){
 musicJsonLength=0;musicJson[0]=0;
 CURL *c=musicCurl(url,25L);
 if(!c)return 1;
 curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,musicJsonWrite);
 CURLcode code=curl_easy_perform(c);
 long status=0;curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&status);
 curl_easy_cleanup(c);
 if(code!=CURLE_OK)return 1;
 if(status!=200)return 2;
 if(muzofond)onlineCount=musicParseMuzofond(musicJson,onlineResults,MUSIC_SEARCH_LIMIT);
 else onlineCount=musicParseTracks(musicJson,onlineResults,MUSIC_SEARCH_LIMIT);
 return 0;
}

static void *musicSearchWorker(void *unused){
 (void)unused;
 int result=1;
 if(R_SUCCEEDED(socketInitializeDefault())){
  if(!curl_global_init(CURL_GLOBAL_DEFAULT)){
   int primary=musicSearchFetch(musicSearchUrl,1);
   if(primary==0&&onlineCount>0)result=0;
   else{
    int fallback=musicSearchFetch(musicFallbackUrl,0);
    if(primary==0)result=0;
    else if(fallback==0&&onlineCount>0)result=0;
    else result=primary;
   }
   curl_global_cleanup();
  }
  socketExit();
 }
 atomic_store(&musicNetResult,result);
 atomic_store(&musicNetDone,1);
 return NULL;
}

static void *musicDownloadWorker(void *unused){
 (void)unused;
 int result=1;
 if(R_SUCCEEDED(socketInitializeDefault())){
  if(!curl_global_init(CURL_GLOBAL_DEFAULT)){
   FILE *out=fopen(musicDownloadPart,"wb");
   if(out){
    CURL *c=musicCurl(musicDownloadTrack.url,300L);
    if(c){
     if(!strcmp(musicDownloadTrack.source,"Muzofond"))
      curl_easy_setopt(c,CURLOPT_REFERER,"https://muzofond.fm/");
     curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,musicFileWrite);
     curl_easy_setopt(c,CURLOPT_WRITEDATA,out);
     curl_easy_setopt(c,CURLOPT_NOPROGRESS,0L);
     curl_easy_setopt(c,CURLOPT_XFERINFOFUNCTION,musicProgressCallback);
     CURLcode code=curl_easy_perform(c);
     long status=0;curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&status);
     curl_easy_cleanup(c);
     int broken=ferror(out);if(fclose(out)||broken)code=CURLE_WRITE_ERROR;
     if(code==CURLE_OK&&status==200&&musicAudioValid(musicDownloadPart,musicDownloadTrack.ext)){
      if(!rename(musicDownloadPart,musicDownloadFinal))result=0;
      else result=3;
     }else result=code==CURLE_OK?2:1;
    }else fclose(out);
   }else result=3;
   curl_global_cleanup();
  }
  socketExit();
 }
 if(result)remove(musicDownloadPart);
 atomic_store(&musicNetResult,result);
 atomic_store(&musicNetDone,1);
 return NULL;
}

static int musicStartThread(void *(*entry)(void*),int job){
 if(musicNetAlive)return 0;
 musicNetJob=job;
 atomic_store(&musicNetDone,0);
 atomic_store(&musicNetResult,0);
 atomic_store(&musicProgressBytes,0);
 atomic_store(&musicProgressTotal,0);
 pthread_attr_t attr;pthread_attr_init(&attr);
 pthread_attr_setstacksize(&attr,256*1024);
 int created=pthread_create(&musicNetThread,&attr,entry,NULL)==0;
 pthread_attr_destroy(&attr);
 if(!created)return 0;
 musicNetAlive=1;
 return 1;
}
#else
static void *musicSearchWorker(void *unused){(void)unused;return NULL;}
static void *musicDownloadWorker(void *unused){(void)unused;return NULL;}
static int musicStartThread(void *(*entry)(void*),int job){(void)entry;(void)job;return 0;}
#endif

static void musicWriteAttribution(void){
 char path[528];
 if(snprintf(path,sizeof path,"%s.txt",musicDownloadFinal)>=sizeof path)return;
 FILE *f=fopen(path,"wb");if(!f)return;
 fprintf(f,"%s\n%s\n",musicDownloadTrack.title,musicDownloadTrack.artist);
 if(musicDownloadTrack.license[0])
  fprintf(f,"CC %s %s\n",musicDownloadTrack.license,musicDownloadTrack.licenseVersion);
 else
  fprintf(f,"Source: %s\n",musicDownloadTrack.source);
 fprintf(f,"%s\n",musicDownloadTrack.landing[0]?musicDownloadTrack.landing:musicDownloadTrack.url);
 fclose(f);
}

static void musicStartSearch(void){
 if(!musicQuery[0])return;
 if(musicNetBusy()){showNotice(tr("Дождитесь завершения"));return;}
 char encoded[1024];
 if(!musicEncodeQuery(musicQuery,encoded,sizeof encoded)){
  showNotice(tr("Сервис недоступен. Попробуйте позже"));return;
 }
 snprintf(musicSearchUrl,sizeof musicSearchUrl,
  "https://muzofond.fm/music?q=%s",encoded);
 snprintf(musicFallbackUrl,sizeof musicFallbackUrl,
  "https://api.openverse.org/v1/audio/?q=%s&page_size=%d&source=jamendo",encoded,MUSIC_SEARCH_LIMIT);
 onlineCount=0;musicSearchErr=0;musicSearchBusy=1;musicRow=0;
 if(!musicStartThread(musicSearchWorker,1)){
  musicSearchBusy=0;musicSearchErr=1;
  showNotice(tr("Сервис недоступен. Попробуйте позже"));
 }
}

static const char *musicErrorText(int error){
 return error==1?tr("Нет подключения к интернету"):tr("Сервис недоступен. Попробуйте позже");
}

static void musicPoll(void){
#ifdef __SWITCH__
 if(!musicNetAlive||!atomic_load(&musicNetDone))return;
 pthread_join(musicNetThread,NULL);
 musicNetAlive=0;
 int job=musicNetJob;
 int result=atomic_load(&musicNetResult);
 if(job==1){
  musicSearchBusy=0;musicSearchErr=result;
  if(result)onlineCount=0;
  if(musicTab==0){int rows=onlineCount>0?onlineCount+1:1;if(musicRow>=rows)musicRow=rows-1;}
  if(!musicOpen&&result)showNotice(musicErrorText(result));
 }else if(job==2){
  musicDownloadBusy=0;musicDownloadErr=result;
  if(!result){
   musicReload();
   int found=-1;
   for(int i=BUILTINS;i<totalTracks;i++)if(!strcmp(files[i],musicDownloadFinal)){found=i;break;}
   if(found>=0){
    if(musicPlayAfter&&opened&&focus==6&&!locked){
     track=found;discOffset=0;selectMusic();audioApply();dirty=1;musicOpen=0;
    }
    showNotice(tr("Песня сохранена"));
   }else showNotice(tr("Ошибка загрузки"));
   musicWriteAttribution();
  }else showNotice(tr("Ошибка загрузки"));
  musicPlayAfter=0;
 }
#endif
}

static void musicSafeBase(const OnlineTrack *track,char *out,size_t cap){
 char raw[512];
 if(track->artist[0]&&track->title[0])snprintf(raw,sizeof raw,"%s - %s",track->artist,track->title);
 else snprintf(raw,sizeof raw,"%s",track->title[0]?track->title:track->artist);
 size_t limit=cap>16?cap-16:cap/2,n=0;
 for(const unsigned char *p=(const unsigned char*)raw;*p&&n<limit;p++){
  unsigned char c=*p;
  if(c<32||c=='/'||c=='\\'||c==':'||c=='*'||c=='?'||c=='"'||c=='<'||c=='>'||c=='|')c='_';
  out[n++]=(char)c;
 }
 out[n]=0;
 size_t k=n;
 while(k>0&&(out[k-1]&0xc0)==0x80)k--;
 if(k>0){
  unsigned char lead=(unsigned char)out[k-1];
  int need=lead<0x80?1:(lead&0xe0)==0xc0?2:(lead&0xf0)==0xe0?3:(lead&0xf8)==0xf0?4:1;
  if(k-1+need>n)n=k-1;
 }
 while(n>0&&(out[n-1]==' '||out[n-1]=='.'))n--;
 if(!n)snprintf(out,cap,"track");
 else out[n]=0;
}

static void musicStartDownload(int resultIndex,int play){
 if(resultIndex<0||resultIndex>=onlineCount)return;
 if(musicNetBusy()){showNotice(tr("Дождитесь завершения"));return;}
 musicMakeDirs();
 char downloads[512];
 snprintf(downloads,sizeof downloads,"%s/%s",MUSIC_DIR,MUSIC_DOWNLOADS);
 mkdir(downloads,0777);
 OnlineTrack *item=&onlineResults[resultIndex];
 char base[160],final[512],part[516];
 musicSafeBase(item,base,sizeof base);
 int suffix=0;
 for(;;){
  if(!suffix)snprintf(final,sizeof final,"%s/%s.%s",downloads,base,item->ext);
  else snprintf(final,sizeof final,"%s/%s (%d).%s",downloads,base,suffix,item->ext);
  struct stat st;
  if(stat(final,&st))break;
  if(++suffix>999){showNotice(tr("Ошибка загрузки"));return;}
 }
 if(snprintf(part,sizeof part,"%s.part",final)>=sizeof part){showNotice(tr("Ошибка загрузки"));return;}
 musicDownloadTrack=*item;
 snprintf(musicDownloadFinal,sizeof musicDownloadFinal,"%s",final);
 snprintf(musicDownloadPart,sizeof musicDownloadPart,"%s",part);
 musicDownloadErr=0;musicDownloadBusy=1;musicPlayAfter=play;
 if(!musicStartThread(musicDownloadWorker,2)){
  musicDownloadBusy=0;musicDownloadErr=1;musicPlayAfter=0;
  showNotice(tr("Ошибка загрузки"));
 }
}

static void musicPromptSearch(void){
#ifdef __SWITCH__
 if(musicNetBusy()){showNotice(tr("Дождитесь завершения"));return;}
 SwkbdConfig config;
 if(R_FAILED(swkbdCreate(&config,0))){showNotice(tr("Клавиатура недоступна"));return;}
 swkbdConfigMakePresetDefault(&config);
 swkbdConfigSetGuideText(&config,tr("Название песни или исполнитель"));
 swkbdConfigSetStringLenMax(&config,48);
 swkbdConfigSetInitialText(&config,musicQuery);
 char text[256]={0};
 audioPause();Result rc=swkbdShow(&config,text,sizeof text);swkbdClose(&config);audioResume();
 if(R_FAILED(rc))return;
 musicTrim(text);
 if(!text[0])return;
 snprintf(musicQuery,sizeof musicQuery,"%s",text);
 musicStartSearch();
#endif
}

static void musicPromptNewPlaylist(void){
#ifdef __SWITCH__
 SwkbdConfig config;
 if(R_FAILED(swkbdCreate(&config,0))){showNotice(tr("Клавиатура недоступна"));return;}
 swkbdConfigMakePresetDefault(&config);
 swkbdConfigSetGuideText(&config,tr("Имя плейлиста"));
 swkbdConfigSetStringLenMax(&config,32);
 char text[256]={0};
 audioPause();Result rc=swkbdShow(&config,text,sizeof text);swkbdClose(&config);audioResume();
 if(R_FAILED(rc))return;
 musicTrim(text);
 if(!text[0])return;
 int result=musicPlaylistCreate(text);
 if(!result){
  musicPlaylistsScan();
  int index=musicPlaylistFind(text);
  musicRow=index>=0?index+1:0;
  showNotice(tr("Плейлист создан"));
 }else if(result==MUSIC_PL_EXISTS)showNotice(tr("Плейлист уже существует"));
 else if(result==MUSIC_PL_FULL)showNotice(tr("Слишком много плейлистов"));
 else if(result==MUSIC_PL_BAD)showNotice(tr("Недопустимое имя"));
 else showNotice(tr("Ошибка записи на SD"));
#endif
}

static void musicPlaylistAction(const char *name,int add){
 if(!name)return;
 int result=add?musicPlaylistAdd(name):musicOpenPlaylist(name);
 if(!result){
  if(add){
   musicPlaylistsScan();
   showNotice(tr("Добавлено в плейлист"));
  }
 }else if(result==MUSIC_PL_EMPTY)showNotice(tr("Плейлист пуст"));
 else if(result==MUSIC_PL_TAKEN)showNotice(tr("Уже в плейлисте"));
 else if(result==MUSIC_PL_BUILTIN)showNotice(tr("Встроенный трек нельзя добавить"));
 else showNotice(tr("Ошибка записи на SD"));
}

static int musicRows(void){
 if(musicTab==0)return musicSearchBusy?1:(onlineCount>0?onlineCount+1:1);
 return musicPlaylistDirCount+1;
}

static void musicOpenMenu(void){
 musicOpen=1;musicPlaylistsScan();musicReload();
 int rows=musicRows();if(musicRow>=rows)musicRow=rows-1;
 clearNotice();
}

static int musicFirstResult(void){
 if(onlineCount<1)return 1;
 int first=musicRow>6?musicRow-6:1;
 if(first+5>onlineCount)first=onlineCount-5;
 if(first<1)first=1;
 return first;
}

static int musicFirstPlaylist(void){
 if(musicPlaylistDirCount<1)return 0;
 int first=musicRow>5?musicRow-5:0;
 if(first+5>=musicRows())first=musicRows()-6;
 if(first<0)first=0;
 return first;
}

static void musicLicenseText(const OnlineTrack *track,char *out,size_t cap){
 if(track->license[0]){
  snprintf(out,cap,"CC %s",track->license);
  for(char *p=out;*p;p++)*p=(char)toupper((unsigned char)*p);
 }else if(track->source[0])snprintf(out,cap,"%s",track->source);
 else out[0]=0;
}

static void musicDrawTabs(void){
 enderFrame(170,94,940,62,2,false);
 const char *names[]={tr("Поиск"),tr("Плейлисты")};
 int icons[]={DISCIMG+track%4,CHEST_ITEM};
 for(int k=0;k<2;k++){
  int x=170+470*k,active=k==musicTab;
  if(active){
   rectangle(x+6,100,458,50,rgb(42,28,57));
   rectangle(x+6,148,458,4,rgb(177,103,229));
  }
  int start=x+(470-clamp(textWidth(names[k]),0,380)-47)/2;
  sprite(icons[k],start,111,36,36);
  fitText(names[k],start+47,116,380,false,active?menuInk(true):menuAccent());
 }
}

static void musicDrawSearch(void){
 int active=musicRow==0;
 enderFrame(170,174,940,60,2,active);
 sprite(DISCIMG+track%4,186,186,36,36);
 const char *placeholder=tr("Название песни или исполнитель");
 fitText(musicQuery[0]?musicQuery:placeholder,238,190,850,false,musicQuery[0]?menuInk(active):rgb(140,158,158));
 if(musicSearchBusy){label(tr("Загрузка..."),400,1,menuAccent());return;}
 if(musicSearchErr){
  label(musicErrorText(musicSearchErr),400,1,rgb(255,184,150));
  return;
 }
 if(!onlineCount){
  if(musicQuery[0])label(tr("Ничего не найдено"),400,1,~0u);
  return;
 }
 int first=musicFirstResult();
 for(int i=0;i<6;i++){
  int index=first+i;if(index>onlineCount)break;
  OnlineTrack *entry=&onlineResults[index-1];
  int y=244+i*64,on=musicRow==index;
  enderFrame(170,y,940,60,2,on);
  sprite(DISCIMG+(index-1)%4,186,y+12,36,36);
  fitText(entry->title,238,y+3,850,false,menuInk(on));
  fitText(entry->artist,238,y+32,550,false,on?rgb(255,246,170):rgb(180,200,195));
  char license[64];musicLicenseText(entry,license,sizeof license);
  if(license[0])fitText(license,800,y+32,190,false,on?rgb(255,246,170):rgb(150,170,165));
  int seconds=entry->durationMs/1000;char duration[20];
  snprintf(duration,sizeof duration,"%d:%02d",seconds/60,seconds%60);
  textAt(duration,1098-textWidth(duration),y+32,menuAccent());
 }
}

static void musicDrawPlaylists(void){
 int first=musicFirstPlaylist();
 for(int i=0;i<6;i++){
  int index=first+i;if(index>musicPlaylistDirCount)break;
  int y=244+i*64,on=musicRow==index;
  enderFrame(170,y,940,60,2,on);
  sprite(index?CHEST_ITEM:ENDER_ITEM,186,y+12,36,36);
  const char *name=index?musicFolderLabel(musicPlaylistDirs[index-1]):tr("Новый плейлист");
  fitText(name,238,y+14,820,false,menuInk(on));
 }
}

static void musicDraw(void){
 if(!musicOpen)return;
 rectangle(0,0,1280,720,rgba(214,7,9,16));
 menuTitle(tr("Музыка"),DISCIMG+track%4,42);
 musicDrawTabs();
 if(musicTab==0)musicDrawSearch();else musicDrawPlaylists();
 char hint[160];
 if(musicDownloadBusy){
  int total=atomic_load(&musicProgressTotal),now=atomic_load(&musicProgressBytes);
  if(total>0){
   int percent=(int)((long long)now*100/total);
   if(percent<0)percent=0;if(percent>100)percent=100;
   snprintf(hint,sizeof hint,tr("Загрузка... %d%%"),percent);
  }else snprintf(hint,sizeof hint,"%s",tr("Загрузка..."));
  keyHints(hint,666);
 }else if(musicTab==0){
  keyHints(musicRow==0?tr("A  Ввести запрос    X  Искать    L / R  Раздел    B  Назад"):
   tr("A  Скачать и включить    X  Скачать    L / R  Раздел    B  Назад"),666);
 }else{
  keyHints(tr("A  Открыть    X  Добавить трек    L / R  Раздел    B  Назад"),666);
 }
}

#ifdef __SWITCH__
static void musicInput(uint64_t down,int dy,int shoulder){
 if(!musicOpen)return;
 if((down&HidNpadButton_ZL)||(down&HidNpadButton_B)){
  musicOpen=0;audioSfx(SFX_CLICK);return;
 }
 if(shoulder){
  musicTab=mod(musicTab+shoulder,2);musicRow=0;
  audioSfx(SFX_CLICK);return;
 }
 if(dy){
  musicRow=mod(musicRow+dy,musicRows());
  audioSfx(SFX_CLICK);return;
 }
 if(musicTab==0){
  if(down&HidNpadButton_A){
   if(musicRow==0)musicPromptSearch();
   else musicStartDownload(musicRow-1,1);
  }else if(down&HidNpadButton_X){
   if(musicRow==0){if(musicQuery[0])musicStartSearch();else musicPromptSearch();}
   else musicStartDownload(musicRow-1,0);
  }
 }else{
  if(down&HidNpadButton_A){
   if(musicRow==0)musicPromptNewPlaylist();
   else musicPlaylistAction(musicPlaylistDirs[musicRow-1],0);
  }else if((down&HidNpadButton_X)&&musicRow>0){
   musicPlaylistAction(musicPlaylistDirs[musicRow-1],1);
  }
 }
}
#else
static void musicInput(uint64_t down,int dy,int shoulder){(void)down;(void)dy;(void)shoulder;}
#endif
