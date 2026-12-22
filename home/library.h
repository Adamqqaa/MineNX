#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include <strings.h>
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_NO_THREAD_LOCALS
#define STBI_MAX_DIMENSIONS 512
#include "stb_image.h"
#include "width.h"
#ifdef __SWITCH__
asm(".pushsection .rodata.glyphs,\"a\"\n.balign 16\nglyphs:\n.incbin \"glyph.bin\"\n.popsection\n");
extern const U glyphs[];
#define ROOT "sdmc:/switch"
#define CONFIG "sdmc:/config/MineNX"
#else
static U glyphs[1008*224+1008*40];
#define ROOT "switch"
#define CONFIG "config/MineNX"
#endif
#define FONT 28
#define MAXENT 2048
typedef struct {uint64_t id;char name[513],author[257],path[512];bool liked,loaded,known,history;uint64_t last,minutes;char lastDate[20],version[17];bool pinned,custom,card,inspected;int storage;uint64_t bytes;} Entry;
static Entry entries[MAXENT],*slots[36];
static int total=1536,ng,setting,detail,scroll,dirty,nsOK,fail,saveError;
static uint64_t missing[1536];static int nmissing,fast;
static int animationPct=100,opacityPct=100,catAction;
static char catName[65];
static int setCatName(const char*s){
 size_t size=strlen(s);if(size>=sizeof catName)return 0;
 const unsigned char*p=(const unsigned char*)s;int n=0;
 while(*p){
  if(++n>16)return 0;
  if(*p>=32&&*p<=126)p++;
  else if((*p==208||*p==209)&&p[1]>=128&&p[1]<192)p+=2;
  else return 0;
 }
 strcpy(catName,s);return 1;
}
static uint64_t lastTitle;
static uint64_t stars[RECORDS];
static int nStars;
// Stable across re-indexing and playlist aliases.
static uint64_t songKey(int i){
 const unsigned char *s=(const unsigned char*)(i<BUILTINS?tracks[i]:files[i]);
 uint64_t key=14695981039346656037ULL;
 while(*s)key=(key^*s++)*1099511628211ULL;
 return key;
}
static int favoriteIndex(int i){
 uint64_t key=songKey(i);
 for(int j=0;j<nStars;j++)if(stars[j]==key)return j;
 return -1;
}
static void favoriteSong(int i){
 int j=favoriteIndex(i);
 if(j>=0)stars[j]=stars[--nStars];
 else if(nStars<RECORDS)stars[nStars++]=songKey(i);
 dirty=1;
}
static int sceneEffects=1,haptic;
// Slots 31 and 32 remain reserved so 1.0.0 saves retain the correct option indices.
static int askPlayer,reserved31,reserved32,eco,btAction,tourAction,tourSeen;
#define NSETTINGS 36
static const int limits[]={2,1,1,1,1,1,1,1,100,3,100,1,200,15,15,10,5,2,BUILTINS-1,2,8,2,1,0,200,100,0,13,1,1,1,1,1,1,0,0};
static int *options[]={&night,&flakes,&smoothing,&shown,&stats,&fast,&soundOn,&musicOn,&soundVolume,&weather,&rainVolume,&defaultGrid,&sensitivity,&bedColor,&boxColor,&catStyle,&wood,&album,&track,&region,&plant,&standMode,&ambience,&skinAction,&animationPct,&opacityPct,&catAction,&languageChoice,&sceneEffects,&haptic,&askPlayer,&reserved31,&reserved32,&eco,&btAction,&tourAction};
static const char *keys[]={"Время суток","Лепестки сакуры","Сглаживание текстур","Хотбар и подсказки","Счётчик FPS","Быстрый обзор","Звуки интерфейса","Фоновая музыка","Громкость звука","Погода","Громкость дождя","Вид библиотеки","Чувствительность","Кровать","Шалкер","Кот","Дерево стен","Картина","Пластинка","Локация","Цветы в горшках","Бронестойка","Звуки мира","Скин по нику","Скорость анимаций","Непрозрачность GUI","Имя кота","Язык","Эффекты мира","HD Rumble","Спрашивать перед запуском","","","Экономия в простое","Bluetooth Audio","Обучение"};
#include "cardstate.h"
static Entry*contextEntry;
static int collection,collectionCount;
static struct {uint64_t id;unsigned mask;} memberships[1536];
static unsigned *membership(uint64_t id,int create){
 for(int i=0;i<collectionCount;i++)if(memberships[i].id==id)return &memberships[i].mask;
 if(!create||!id||collectionCount>=1536)return NULL;
 memberships[collectionCount].id=id;
 return &memberships[collectionCount++].mask;
}
static int inCollection(uint64_t id){
 if(!collection)return 1;
 unsigned *bits=membership(id,0);return bits&&(*bits&(1u<<(collection-1)));
}
#include "gridlogic.h"
static unsigned char jpeg[524288];
static U scaled[160*160];
static int letter(const char **s){
 const unsigned char *p=(const unsigned char*)*s;int c=*p++;
 if(c>=192){int n=c<224?1:c<240?2:3;c&=127>>(n+1);while(n--&&(*p&192)==128)c=c*64+(*p++&63);}
 *s=(const char*)p;return c>=32&&c<127?c-32:c>=1024&&c<=1151?95+c-1024:unicodeLetter(c);
}
static int glyphWidth(int i){return i<256?widths[i]:extraFont[i-256].width+2;}
static int glyphImage(int i){return i<256?NIMG+i:NIMG+4096+i-256;}
static void uploadExtraFont(void){
 _Static_assert(EXTRA_COUNT<=EXTRA_COLS*25,"font atlas capacity");
 static U strip[1024*20];
 for(int base=0;base<EXTRA_COUNT;base+=EXTRA_COLS){
  memset(strip,0,sizeof strip);
  for(int i=base;i<base+EXTRA_COLS&&i<EXTRA_COUNT;i++){
   unsigned width=extraFont[i].width;
   for(int y=0;y<16;y++)for(unsigned x=0;x<width;x++){
    if(!(extraFont[i].rows[y]&(1u<<(width-1-x))))continue;
    int pos=(y+2)*1024+(i-base)*20+x;
    strip[pos]=~0u;strip[pos+1025]=0xff352b32;
   }
  }
  glTexSubImage2D(GL_TEXTURE_2D,0,0,2048+base/EXTRA_COLS*20,1024,20,GL_RGBA,GL_UNSIGNED_BYTE,strip);
 }
}
static int menusReady;
static void panel(int u,int sw,int sh,int b,int scale,int x,int y,int w,int h){
 int r=b*scale,xx[]={0,r,w-r,w},yy[]={0,r,h-r,h};
 int us[]={0,b,sw-b,sw},vs[]={0,b,sh-b,sh};
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){
  uv[NIMG+292]=(Rect){16+u+us[i],984+vs[j],us[i+1]-us[i],vs[j+1]-vs[j]};
  sprite(NIMG+292,x+xx[i],y+yy[j],xx[i+1]-xx[i],yy[j+1]-yy[j]);
 }
}
static void tipAt(int x,int y,int w,int h){
 for(int i=0;i<2;i++)panel(400+48*i,21,21,10,2,x-24,y-18,w+48,h+36);
}
static void tip(int w,int y,int h){tipAt(640-w/2,y,w,h);}
static int textWidth(const char*s){
 int w=0;while(*s){int i=letter(&s);w+=glyphWidth(i);}
 return w;
}
static void textAt(const char*s,int x,int y,U color){
 while(*s){int i=letter(&s);quad(glyphImage(i),x,y,FONT,FONT,-1,color);x+=glyphWidth(i);}
}
// Keep localized labels inside their column without breaking UTF-8 sequences.
static void fitText(const char *s,int left,int y,int width,bool center,U color){
 int length=textWidth(s);
 float scale=length>width?(float)width/length:1.f;
 int x=left+(center?(width-(int)(length*scale))/2:0);
 int first=used;
 textAt(s,x,y,color);
 if(scale<1)for(int i=first;i<used;i++)ui[i].x=x+(ui[i].x-x)*scale;
}
static void label(const char*s,int y,int box,U color){
 int ids[106],n=0,w=0;while(*s&&n<100&&w<1080){int i=letter(&s);ids[n++]=i;w+=glyphWidth(i);}
 if(*s)for(int j=0;j<3;j++){ids[n++]=14;w+=widths[14];}
 int x=640-w/2;if(box)tip(w,y,FONT);for(int j=0;j<n;j++){quad(glyphImage(ids[j]),x,y,FONT,FONT,-1,color);x+=glyphWidth(ids[j]);}
}
static void line(const char*s,int y){label(s,y,1,~0u);}
static int level=-1,doneHB,doneGames;
static DIR*dirs[6];static char paths[6][512];
static void endScan(void){while(level>=0)closedir(dirs[level--]);}
static void scanPage(void){
 if(level<0){strcpy(paths[0],ROOT);dirs[0]=opendir(ROOT);if(!dirs[0]){fail|=1;doneHB=1;return;}level=0;}
 for(int step=0;step<2&&level>=0&&total<MAXENT;step++){
 struct dirent*de=readdir(dirs[level]);if(!de){closedir(dirs[level--]);continue;}
 if(de->d_name[0]=='.')continue;
 char path[512];if(snprintf(path,sizeof path,"%s/%s",paths[level],de->d_name)>=512)continue;
 struct stat st;if(stat(path,&st))continue;
 if(S_ISDIR(st.st_mode)){if(level<5&&(dirs[level+1]=opendir(path)))strcpy(paths[++level],path);continue;}
 char *ext=strrchr(de->d_name,'.');if(!ext||strcasecmp(ext,".nro")||!strcasecmp(de->d_name,"MineNX.nro"))continue;
 FILE *f=fopen(path,"rb");unsigned char hdr[32];if(!f)continue;
 int valid=fread(hdr,1,32,f)==32&&!memcmp(hdr+16,"NRO0",4);fclose(f);if(!valid)continue;
 Entry *e=&entries[total];list[count++]=total++;strcpy(e->path,path);snprintf(e->name,sizeof e->name,"%.*s",(int)(ext-de->d_name),de->d_name);
 }
 if(level<0||total==MAXENT){doneHB=1;endScan();}
}
static size_t readNro(Entry *e){
 FILE*f=fopen(e->path,"rb");if(!f)return 0;uint32_t off=0;uint64_t a[7];size_t len=0;
 fseek(f,0,SEEK_END);long end=ftell(f);
 if(end>56&&!fseek(f,24,SEEK_SET)&&fread(&off,4,1,f)&&off<=end-56&&!fseek(f,off,SEEK_SET)&&fread(a,56,1,f)&&!memcmp(a,"ASET",4)){
 uint64_t avail=end-off;
 if(a[4]>=768&&a[3]<=avail-((avail>=768)?768:avail)&&avail>=768&&!fseek(f,off+a[3],SEEK_SET)){
 char s[768];if(fread(s,1,768,f)==768&&s[0]){memcpy(e->name,s,512);e->name[512]=0;memcpy(e->author,s+512,256);e->author[256]=0;}}
 if(a[2]&&a[2]<=sizeof jpeg&&a[1]<=avail&&a[2]<=avail-a[1]&&!fseek(f,off+a[1],SEEK_SET))len=fread(jpeg,1,a[2],f);
 }fclose(f);return len;
}
static size_t fetch(Entry*e){
 if(!e->id)return readNro(e);
#ifdef __SWITCH__
 static NsApplicationControlData data;u64 sz=0;
 if(R_SUCCEEDED(nsGetApplicationControlData(NsApplicationControlSource_Storage,e->id,&data,sizeof data,&sz))&&sz>=sizeof data.nacp&&sz<=sizeof data){
 memcpy(e->version,data.nacp.display_version,16);
 NacpLanguageEntry*l=NULL;nacpGetLanguageEntry(&data.nacp,&l);
 if(!l||!l->name[0])for(int j=0;j<16;j++)if(data.nacp.lang[j].name[0]){l=data.nacp.lang+j;break;}
 if(l&&l->name[0]){memcpy(e->name,l->name,512);memcpy(e->author,l->author,256);}
 size_t len=sz-sizeof data.nacp;memcpy(jpeg,data.icon,len);return len;}
#endif
 return 0;
}
// One outstanding job. Only the render thread touches entries, slots and GLES.
#include <pthread.h>
#include <stdatomic.h>
static pthread_t iconThread;
static pthread_mutex_t iconLock=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t iconWake=PTHREAD_COND_INITIALIZER;
static int workerState,stopping,queued,decodedOK,jobSlot;
static atomic_int complete;
static Entry job,*pendingIcon;
static int pdmState;
static Entry artRequest;
static int sleeveReady;
static void decodeJob(void){
 if(jobSlot==-3){
  decodedOK=0;
  char path[544];snprintf(path,sizeof path,"%s",job.path);
  char *ext=strrchr(path,'.');if(!ext)return;
  strcpy(ext,".jpg");
  FILE *f=fopen(path,"rb");
  if(!f){
   char *base=strrchr(path,'/');if(!base)return;
   strcpy(base+1,"cover.jpg");f=fopen(path,"rb");
  }
  if(!f)return;
  size_t len=fread(jpeg,1,sizeof jpeg,f);fclose(f);
  int w,h,c;U *pixels=(U*)stbi_load_from_memory(jpeg,len,&w,&h,&c,4);
  if(!pixels)return;
  int side=w<h?w:h;
  for(int y=0;y<64;y++)for(int x=0;x<64;x++)
   scaled[y*64+x]=pixels[((h-side)/2+y*side/64)*w+(w-side)/2+x*side/64];
  stbi_image_free(pixels);decodedOK=1;return;
 }
#ifdef __SWITCH__
 if(jobSlot==-2){storageInfo(&job);job.inspected=true;}
 if(job.id&&!job.known){
  if(!pdmState)pdmState=R_SUCCEEDED(pdmqryInitialize())?1:-1;
  PdmPlayStatistics ps={0};
  if(pdmState==1&&R_SUCCEEDED(pdmqryQueryPlayStatisticsByApplicationId(job.id,false,&ps))){
   job.history=true;job.last=ps.last_timestamp_user;job.minutes=ps.playtime/60000000000ULL;
   TimeCalendarTime date;TimeCalendarAdditionalInfo extra;
   if(job.last&&R_SUCCEEDED(timeToCalendarTimeWithMyRule(job.last,&date,&extra)))
    snprintf(job.lastDate,sizeof job.lastDate,"%02d.%02d.%04d",date.day,date.month,date.year);
  }
 }
#endif
 size_t len=fetch(&job);decodedOK=0;if(jobSlot==-2)job.inspected=true;if(jobSlot<0)return;
 if(job.custom&&job.id){
  char path[128];snprintf(path,sizeof path,CONFIG "/covers/%016llX.jpg",(unsigned long long)job.id);
  FILE*f=fopen(path,"rb");if(f){len=fread(jpeg,1,sizeof jpeg,f);fclose(f);}
 }
 int w,h,c;U *pixels=len?(U*)stbi_load_from_memory(jpeg,len,&w,&h,&c,4):NULL;
 if(!pixels&&job.custom&&job.id){
  len=fetch(&job);if(len)pixels=(U*)stbi_load_from_memory(jpeg,len,&w,&h,&c,4);
 }
 if(!pixels)return;
 for(int y=0;y<160;y++)for(int x=0;x<160;x++)scaled[y*160+x]=pixels[(y*h/160)*w+x*w/160];
 stbi_image_free(pixels);decodedOK=1;
}
static void *iconLoop(void *unused){
 for(;;){
  pthread_mutex_lock(&iconLock);
  while(!queued&&!stopping)pthread_cond_wait(&iconWake,&iconLock);
  int quit=stopping;queued=0;pthread_mutex_unlock(&iconLock);
  if(quit)return NULL;
  decodeJob();atomic_store(&complete,1);
 }
}
static void stopIcons(void){
 if(workerState!=1)return;
 pthread_mutex_lock(&iconLock);stopping=1;pthread_cond_signal(&iconWake);pthread_mutex_unlock(&iconLock);
 pthread_join(iconThread,NULL);
}
static void finishIcon(void){
 Entry*e=pendingIcon;if(!e||!atomic_load(&complete))return;
 if(jobSlot==-3){
  sleeveReady=decodedOK;
  if(decodedOK){
   uv[SLEEVE]=(Rect){960,1280,64,64};
   glTexSubImage2D(GL_TEXTURE_2D,0,960,1280,64,64,GL_RGBA,GL_UNSIGNED_BYTE,scaled);
  }
  pendingIcon=NULL;return;
 }
 memcpy(e->version,job.version,sizeof e->version);
 if(job.inspected){e->storage=job.storage;e->bytes=job.bytes;e->inspected=true;}
 memcpy(e->name,job.name,sizeof e->name);memcpy(e->author,job.author,sizeof e->author);
 if(e->id&&!e->known){
  e->known=true;metadataCount++;e->history=job.history;e->last=job.last;e->minutes=job.minutes;
  memcpy(e->lastDate,job.lastDate,sizeof e->lastDate);
  if(e->history)hasHistory=1;
  if(grid&&focus==0&&(query[0]||order))updateResult((int)(e-entries));
 }
 if(jobSlot>=0&&e->custom!=job.custom){pendingIcon=NULL;return;}
 if(jobSlot>=0)e->loaded=true;
 if(decodedOK){
  Rect r=uv[NIMG+256+jobSlot];
  glTexSubImage2D(GL_TEXTURE_2D,0,r.x,r.y,160,160,GL_RGBA,GL_UNSIGNED_BYTE,scaled);
  slots[jobSlot]=e;
 }
 pendingIcon=NULL;
}
static void loadIcon(Entry*e,int slot){
 if(!workerState){
  pthread_attr_t attr;pthread_attr_init(&attr);pthread_attr_setstacksize(&attr,256*1024);
  workerState=pthread_create(&iconThread,&attr,iconLoop,NULL)?-1:1;
  pthread_attr_destroy(&attr);
 }
 pendingIcon=e;job=*e;jobSlot=slot;atomic_store(&complete,0);
 if(workerState<0){decodeJob();atomic_store(&complete,1);finishIcon();return;}
 pthread_mutex_lock(&iconLock);queued=1;pthread_cond_signal(&iconWake);pthread_mutex_unlock(&iconLock);
}
static int sleeveIcon(int fallback){
 if(track<BUILTINS)return fallback;
 finishIcon();
 if(!pendingIcon&&strcmp(artRequest.path,files[track])){
  strcpy(artRequest.path,files[track]);sleeveReady=0;loadIcon(&artRequest,-3);
 }
 return sleeveReady&&!strcmp(artRequest.path,files[track])?SLEEVE:fallback;
}
static int slotOf(Entry*e){for(int i=0;i<CACHE_SIZE;i++)if(slots[i]==e)return i;return -1;}
static void prefetch(void){
 finishIcon();if(pendingIcon)return;
 if(contextEntry&&!contextEntry->inspected&&contextEntry->loaded){loadIcon(contextEntry,-2);return;}
 if(focus==4){
  while(scanIndex<ng&&entries[scanIndex].known)scanIndex++;
  if(scanIndex<ng)loadIcon(entries+scanIndex,-1);
  return;
 }
 if(!opened||!(focus==0||focus==8))return;
 int start=grid?indexGame/PAGE_SIZE*PAGE_SIZE:0;
 int end=grid?(count-start<PAGE_SIZE?count-start:PAGE_SIZE):(count<7?count:7);
 for(int k=0;k<end&&count;k++){
  int pos=grid?start+mod(indexGame-start+k,end):mod(indexGame+(int[]){0,1,-1,2,-2,3,-3}[k],count);
  Entry*e=entries+list[pos];if(e->loaded)continue;
  for(int a=0;a<CACHE_SIZE;a++){
   int slot=scroll;scroll=(scroll+1)%CACHE_SIZE;
   if(slots[slot]){
    int near=0;
    for(int b=0;b<end;b++)if(slots[slot]==entries+list[grid?start+b:mod(indexGame+(int[]){0,1,-1,2,-2,3,-3}[b],count)])near=1;
    if(near)continue;
    slots[slot]->loaded=false;slots[slot]=NULL;
   }
   loadIcon(e,slot);return;
  }
 }
 if(grid){
  while(scanIndex<ng&&entries[scanIndex].known)scanIndex++;
  if(scanIndex<ng)loadIcon(entries+scanIndex,-1);
 }
}
static int recoveringSettings;
static FILE *settingsFile(const char *path){
 FILE *f=fopen(path,"r");if(!f)return NULL;
 char line[530];int valid=0;
 if(fgets(line,sizeof line,f)&&strchr(line,'\n')){
  char *p=line,*end;
  for(int i=0;i<NSETTINGS;i++){
   long v=strtol(p,&end,10);
   if(p==end)break;
   if(v<0||v>limits[i]){valid=0;break;}
   valid++;p=end;
  }
 }
 if(valid<10){fclose(f);return NULL;}
 if(valid>=30){
  // Current settings always end with a complete playback-mode record.
  if(fseek(f,-3,SEEK_END)||fgetc(f)!='M'){fclose(f);return NULL;}
  int mode=fgetc(f);
  if(mode<'0'||mode>'2'||fgetc(f)!='\n'){fclose(f);return NULL;}
 }
 rewind(f);return f;
}
static void save(void){
 if(!dirty)return;
#ifdef __SWITCH__
 mkdir("sdmc:/config",0777);
#else
 mkdir("config",0777);
#endif
 mkdir(CONFIG,0777);FILE*f=fopen(CONFIG "/settings.tmp","w");saveError=1;if(!f)return;
 for(int i=0;i<NSETTINGS;i++)fprintf(f,"%d ",i==18&&track>=BUILTINS?0:*options[i]);fprintf(f,"\n");
 for(int i=0;i<nStars;i++)fprintf(f,"S%016llx\n",(unsigned long long)stars[i]);
 if(tourSeen)fprintf(f,"U1\n");
 if(lastTitle)fprintf(f,"L%016llx\n",(unsigned long long)lastTitle);
 fprintf(f,"N%s\n",catName);
 if(track>=BUILTINS)fprintf(f,"T%s\n",files[track]);
 for(int i=0;i<ng;i++)if(entries[i].liked)fprintf(f,"%016llx\n",(unsigned long long)entries[i].id);
 for(int i=0;i<nmissing;i++)fprintf(f,"%016llx\n",(unsigned long long)missing[i]);
 for(int i=0;i<npin;i++)fprintf(f,"P%016llx\n",(unsigned long long)pins[i]);
 for(int i=0;i<ncover;i++)fprintf(f,"J%016llx\n",(unsigned long long)covers[i]);
 for(int i=0;i<collectionCount;i++)if(memberships[i].mask)
  fprintf(f,"G%016llx %u\n",(unsigned long long)memberships[i].id,memberships[i].mask);
 fprintf(f,"M%d\n",playMode);
 int err=ferror(f);if(fclose(f)||err)return;
 if(recoveringSettings)remove(CONFIG "/settings.txt");
 else{
  remove(CONFIG "/settings.bak");
  if(rename(CONFIG "/settings.txt",CONFIG "/settings.bak")&&errno!=ENOENT)return;
 }
 if(rename(CONFIG "/settings.tmp",CONFIG "/settings.txt")){rename(CONFIG "/settings.bak",CONFIG "/settings.txt");return;}
 recoveringSettings=dirty=saveError=0;
}
__attribute__((noinline)) static void library(void){
#ifndef __SWITCH__
 FILE*g=fopen("glyph.bin","rb");fread(glyphs,1,sizeof glyphs,g);fclose(g);
#endif
 glTexSubImage2D(GL_TEXTURE_2D,0,0,512,1008,224,GL_RGBA,GL_UNSIGNED_BYTE,glyphs);
 glTexSubImage2D(GL_TEXTURE_2D,0,16,984,1008,40,GL_RGBA,GL_UNSIGNED_BYTE,glyphs+1008*224);
 uploadExtraFont();
 menusReady=1;
 for(int i=0;i<256;i++)uv[NIMG+i]=(Rect){i%36*28,512+i/36*28,28,28};
 for(int i=0;i<CACHE_SIZE;i++)uv[NIMG+256+i]=(Rect){i%6*160,1024+i/6*160,160,160};
}
static void gamePage(void){
#ifdef __SWITCH__
 if(!nsOK)nsOK=R_SUCCEEDED(nsInitialize());
 if(!nsOK){doneGames=1;return;}
 NsApplicationRecord rec[32];s32 n=0;if(R_FAILED(nsListApplicationRecord(rec,32,ng,&n))||n<0||n>32){fail|=2;doneGames=1;return;}
 NsApplicationView views[32];u64 ids[32];for(int i=0;i<n;i++)ids[i]=rec[i].application_id;
 int valid=n&&R_SUCCEEDED(nsGetApplicationView(views,ids,n));
 for(int j=0;j<n&&ng<1536;j++){Entry*e=&entries[ng];e->id=rec[j].application_id;snprintf(e->name,sizeof e->name,"%016llX",(unsigned long long)e->id);
 e->card=valid&&views[j].application_id==e->id&&(views[j].flags&64);
 e->pinned=hasId(pins,npin,e->id);e->custom=hasId(covers,ncover,e->id);
 for(int i=0;i<nmissing;i++)if(missing[i]==e->id){e->liked=true;missing[i]=missing[--nmissing];break;}
 if(inCollection(e->id)&&(!filtered||e->liked)&&!query[0])list[count++]=ng;
 if(focus==0&&lastTitle==e->id&&!indexGame&&!filtered&&!collection&&!query[0]&&count)slide=indexGame=count-1;
 ng++;}
 if(n&&focus==0&&(order||npin||gameCard.n))rebuild(1);
 if(n<32||ng>=1536)doneGames=1;
#else
 doneGames=1;
#endif
}
static void optionsLoad(void){
 FILE*f=settingsFile(CONFIG "/settings.txt");
 if(!f){
  f=settingsFile(CONFIG "/settings.bak");if(!f)return;
  recoveringSettings=dirty=1;
 }
 char line[530];
 if(fgets(line,sizeof line,f)){
  char *p=line;
  for(int i=0;i<NSETTINGS;i++){int v=0,n=0;if(sscanf(p,"%d%n",&v,&n)!=1)break;if(v>=0&&v<=limits[i]&&(i!=12||v>=25)&&(i!=24||v>=50)&&(i!=25||v>=30))*options[i]=v;if(i==5&&fast)sensitivity=155;p+=n;}

  if(rainVolume<0||rainVolume>100)rainVolume=60;
  if(soundVolume<0)soundVolume=0;if(soundVolume>100)soundVolume=100;
 }
 unsigned long long id;
 while(fgets(line,sizeof line,f)){
  if(line[0]=='N'){line[strcspn(line,"\r\n")]=0;setCatName(line+1);}
  else if(line[0]=='P'){if(npin<1536&&sscanf(line+1,"%llx",&id)==1)pins[npin++]=id;}
  else if(line[0]=='J'){if(ncover<1536&&sscanf(line+1,"%llx",&id)==1)covers[ncover++]=id;}
  else if(line[0]=='T'){
   line[strcspn(line,"\r\n")]=0;scanMusic();
   for(int j=BUILTINS;j<totalTracks;j++)if(!strcmp(files[j],line+1)){track=j;break;}
  }
  else if(line[0]=='S'){if(nStars<RECORDS&&sscanf(line+1,"%llx",&id)==1)stars[nStars++]=id;}
  else if(line[0]=='U')tourSeen=line[1]=='1';
  else if(line[0]=='L'){if(sscanf(line+1,"%llx",&id)==1)lastTitle=id;}
  else if(line[0]=='G'){
   unsigned mask;
   if(sscanf(line+1,"%llx %u",&id,&mask)==2&&mask<=15){
    unsigned *bits=membership(id,1);if(bits)*bits=mask;
   }
  }
  else if(line[0]=='M'){if(line[1]>='0'&&line[1]<='2')playMode=line[1]-'0';}
  else if(sscanf(line,"%llx",&id)==1){int i=0;while(i<ng&&entries[i].id!=id)i++;if(i<ng)entries[i].liked=true;else if(nmissing<1536)missing[nmissing++]=id;}
 }
 fclose(f);
}
