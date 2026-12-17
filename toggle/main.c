// SPDX-License-Identifier: GPL-3.0-only
#include "releases.h"
static char selfPath[512];
#define SELF_URL "https://raw.githubusercontent.com/Adamqqaa/MineNX/main/updates/toggle.txt"
#include <curl/curl.h>
#define URL "https://raw.githubusercontent.com/Adamqqaa/MineNX/main/updates/home.txt"
static PadState pad;
#include "ui.h"
static Framebuffer fb;
static bool closing;
static void present(void){
 render();
 u32 stride=0;
 u8 *dst=framebufferBegin(&fb,&stride);
 for(int y=0;y<H;y++)memcpy(dst+stride*y,pixels[y],W*4);
 framebufferEnd(&fb);
}
static void screen(Page page){
 ui.page=page;
 ui.selection=(page==RESTORE||page==DONE);
 if(page==DOWNLOAD)ui.percent=0;
 present();
}
static u64 waitKey(u64 mask){
 bool touching=true;
 for(;;){
  if(!appletMainLoop()){closing=true;return HidNpadButton_Plus;}
  padUpdate(&pad);
  u64 k=padGetButtonsDown(&pad);
  HidTouchScreenState ts={0};
  bool touch=hidGetTouchScreenStates(&ts,1)&&ts.count;
  bool tap=touch&&!touching;touching=touch;
  bool start=ui.page==START;
  bool second=ui.page!=CURRENT&&(!start||(ui.version[0]&&ui.backup));
  if(tap){
   if(ui.page==CURRENT&&ts.touches[0].x>=740&&ts.touches[0].y>=506&&ts.touches[0].y<=572)return HidNpadButton_B;
   int x=ts.touches[0].x,y=ts.touches[0].y;
   if(x>=740&&x<1184){
    if(y>=418&&y<=484&&ui.page!=ERROR_PAGE){ui.selection=0;k=HidNpadButton_A;}
    if(y>=506&&y<=572&&second){ui.selection=1;k=HidNpadButton_A;}
   }
   if(start&&x>=875&&x<1220&&y>=34&&y<97)k=HidNpadButton_X;
   if(start&&x>=60&&x<678&&y>=144&&y<614)k=HidNpadButton_R;
   if(start&&x>=1060&&y>645)k=HidNpadButton_Plus;
  }
  if(start&&(k&(HidNpadButton_L|HidNpadButton_R|HidNpadButton_AnyLeft|HidNpadButton_AnyRight))){
   changeScene(ui.scene+((k&(HidNpadButton_L|HidNpadButton_AnyLeft))?-1:1));present();
  }else if(second&&ui.page!=ERROR_PAGE&&(k&(HidNpadButton_AnyUp|HidNpadButton_AnyDown))){
   ui.selection^=1;present();
  }else if(k&HidNpadButton_A){
   if(ui.page==ERROR_PAGE||ui.page==CURRENT)return HidNpadButton_B;
   if(start)return ui.selection?HidNpadButton_Y:HidNpadButton_A;
   if(ui.page==DONE)return ui.selection?HidNpadButton_Plus:HidNpadButton_X;
   if(ui.selection)return HidNpadButton_B;
   return ui.page==RESTORE?HidNpadButton_Y:HidNpadButton_A;
  }else if((k&HidNpadButton_B)&&(start||ui.page==DONE))return HidNpadButton_Plus;
  else if(k&mask){
   if(!start||second||!(k&HidNpadButton_Y))return k&mask;
  }
  svcSleepThread(16000000);
 }
}
typedef struct{unsigned char *data;size_t len,cap;} Buffer;
static size_t receive(char *p,size_t size,size_t count,void *user){
 Buffer *b=user;size_t n=size*count;
 if(n>b->cap-b->len)return 0;
 unsigned prev=b->len*100/b->cap;
 memcpy(b->data+b->len,p,n);b->len+=n;
 if(ui.page==DOWNLOAD&&prev!=b->len*100/b->cap){
  ui.percent=(int)(b->len*100/b->cap);
  present();
 }
 return n;
}
static bool download(const char *url,Buffer *buf){
 CURL *c=curl_easy_init();if(!c)return fail("Could not connect to the network.");
 curl_easy_setopt(c,CURLOPT_URL,url);
 curl_easy_setopt(c,CURLOPT_FOLLOWLOCATION,1L);
 curl_easy_setopt(c,CURLOPT_MAXREDIRS,5L);
 curl_easy_setopt(c,CURLOPT_PROTOCOLS,(long)CURLPROTO_HTTPS);
 curl_easy_setopt(c,CURLOPT_REDIR_PROTOCOLS,(long)CURLPROTO_HTTPS);
 curl_easy_setopt(c,CURLOPT_IPRESOLVE,CURL_IPRESOLVE_V4);
 curl_easy_setopt(c,CURLOPT_USERAGENT,"MineNX-Toggle/" TOGGLE_VERSION);
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYPEER,1L);
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYHOST,2L);
 curl_easy_setopt(c,CURLOPT_CONNECTTIMEOUT,ui.page==CHECK?6L:20L);
 curl_easy_setopt(c,CURLOPT_TIMEOUT,ui.page==CHECK?12L:240L);
 curl_easy_setopt(c,CURLOPT_NOSIGNAL,1L);
 curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,receive);
 curl_easy_setopt(c,CURLOPT_WRITEDATA,buf);
 CURLcode res=curl_easy_perform(c);long status=0;
 curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&status);curl_easy_cleanup(c);
 if(res!=CURLE_OK||status!=200){
  snprintf(error,sizeof error,"Check your connection to GitHub. HTTP %ld / %s",status,curl_easy_strerror(res));return false;
 }
 return true;
}
static bool lookup(bool self,Release *out){
 screen(CHECK);
 char url[224];
 unsigned long long nonce=armGetSystemTick();
 unsigned char meta[256]={0};
 Buffer info={meta,0,sizeof meta-1};
 snprintf(url,sizeof url,"%s?check=%llu",self?SELF_URL:URL,nonce);
 Release index={0},best={0};
 if(download(url,&info)&&parseRelease((char*)meta,&index))best=index;
 Buffer list={calloc(1,1024*1024+1),0,1024*1024};
 if(list.data){
  snprintf(url,sizeof url,"https://api.github.com/repos/Adamqqaa/MineNX/releases?per_page=50&check=%llu",nonce);
  if(download(url,&list))scanReleases((char*)list.data,self,&best);
  free(list.data);
 }
 if(!best.version[0]){
  if(error[0])return false;
  return fail("Could not check GitHub releases. Try again later.");
 }
 error[0]=0;
 if(!self&&(newer("0.23.3",best.version)||(ui.version[0]&&newer(ui.version,best.version))))
  return fail("GitHub returned an older HOME version. Try again later.");
 if(self&&(strlen(best.version)>=16||newer(TOGGLE_VERSION,best.version)))
  return fail("Check the Toggle version on GitHub.");
 *out=best;
 return true;
}
static bool install(void){
 Release rel={0};
 if(!lookup(false,&rel))return false;
 snprintf(ui.remote,sizeof ui.remote,"%s",rel.version);
 snprintf(ui.size,sizeof ui.size,"%.1f MiB",rel.size/1048576.);
 screen(CONFIRM);
 if(waitKey(HidNpadButton_A|HidNpadButton_B)!=HidNpadButton_A)return false;
 char url[192];snprintf(url,sizeof url,"https://github.com/Adamqqaa/MineNX/releases/download/v%s-home/MineNX-HOME.zip",rel.version);
 Buffer zip={malloc(rel.size),0,rel.size};if(!zip.data)return fail("Low memory. Hold R while starting a game to open hbmenu.");
 Part files[NFILES]={{0}},prior[NFILES]={{0}};
 screen(DOWNLOAD);
 bool ok=download(url,&zip);
 if(ok){screen(VERIFY);ok=unpack(zip.data,zip.len,&rel,files);}
 if(ok){
  screen(SAVE);
  ok=folders()&&backup();
  if(ok&&!originals(prior))ok=fail("Could not verify the backup.");
  if(ok&&!exists(VERSION_FILE))ok=checkOriginals(prior);
  releaseParts(prior);
  if(ok){screen(WRITE);ok=apply(files,rel.version);}
 }
 free(zip.data);return ok;
}
static bool updateToggle(void){
 Release r={0};
 if(!lookup(true,&r))return false;
 if(!newer(r.version,TOGGLE_VERSION)){
  screen(CURRENT);waitKey(HidNpadButton_B);return false;
 }
 if(!selfPath[0])return fail("Use hbmenu to launch Toggle from the switch folder.");
 snprintf(ui.remote,sizeof ui.remote,"%s",r.version);
 snprintf(ui.size,sizeof ui.size,"%.1f MiB",r.size/1048576.);
 screen(CONFIRM);
 if(waitKey(HidNpadButton_A|HidNpadButton_B)!=HidNpadButton_A)return false;
 char url[192];
 snprintf(url,sizeof url,"https://github.com/Adamqqaa/MineNX/releases/download/toggle-v%s/MineNX-Toggle.nro",r.version);
 Buffer nro={malloc(r.size),0,r.size};
 if(!nro.data)return fail("Low memory. Hold R while starting a game to open hbmenu.");
 screen(DOWNLOAD);
 bool ok=download(url,&nro);
 if(ok){
  screen(VERIFY);
  ok=replaceToggle(selfPath,(Part){nro.data,nro.len},&r,TOGGLE_VERSION);
 }
 free(nro.data);
 return ok;
}
static bool online(void){
 if(R_FAILED(nifmInitialize(NifmServiceType_User)))return fail("Network service unavailable.");
 bool ok=false;
 if(R_FAILED(socketInitializeDefault()))fail("Could not open a network connection.");
 else{
  if(curl_global_init(CURL_GLOBAL_DEFAULT)!=CURLE_OK)fail("Could not start HTTPS.");
  else{ok=ui.self?updateToggle():install();curl_global_cleanup();}
  socketExit();
 }
 nifmExit();return ok;
}
static bool restore(void){
 if(!exists(VERSION_FILE)||!exists(BACKUP))return fail("No HOME installation found for MineNX Toggle.");
 screen(RESTORE);
 if(waitKey(HidNpadButton_Y|HidNpadButton_B)!=HidNpadButton_Y)return false;
 screen(RESTORING);
 Part files[NFILES]={{0}};
 bool ok=originals(files)?apply(files,NULL):fail("Backup corrupted. No files were changed.");
 releaseParts(files);return ok;
}
static void startup(const char *stage,unsigned code){
 FILE *log=fopen(ROOT "switch/MineNX-Toggle.log","w");
 if(!log)return;
 fprintf(log,"Toggle %s | %s | 0x%08x\n",TOGGLE_VERSION,stage,code);
 fclose(log);
}
int main(int argc,char **argv){
 startup("launch",0);
 if(argc>0&&argv)togglePath(argv[0],selfPath);
 startup("font and JPEG",0);
 if(!initArt()){startup("font failed",1);return 1;}
 startup("framebuffer",0);
 Result rc=framebufferCreate(&fb,nwindowGetDefault(),W,H,PIXEL_FORMAT_RGBA_8888,2);
 if(R_FAILED(rc)){startup("framebuffer failed",rc);return 1;}
 rc=framebufferMakeLinear(&fb);
 if(R_FAILED(rc)){startup("linear failed",rc);framebufferClose(&fb);return 1;}
 startup("input",0);
 padConfigureInput(1,HidNpadStyleSet_NpadStandard);padInitializeDefault(&pad);
 hidInitializeTouchScreen();
 startup("first frame",0);
 bool first=true;
 while(!closing){
  error[0]=0;memset(ui.version,0,sizeof ui.version);
  FILE*f=fopen(VERSION_FILE,"rb");
  if(f){fread(ui.version,1,20,f);fclose(f);}
  ui.backup=exists(BACKUP);
  ui.self=false;screen(START);
  if(first){startup("ready",0);first=false;}
  u64 k=waitKey(HidNpadButton_A|HidNpadButton_Y|HidNpadButton_X|HidNpadButton_Plus);
  if(k&HidNpadButton_Plus)break;
  ui.self=(k==HidNpadButton_X);
  bool ok=ui.self?online():(k&HidNpadButton_Y)?restore():online();
  if(ok){
   ui.restored=!!(k&HidNpadButton_Y);
   screen(DONE);
   if(waitKey(HidNpadButton_X|HidNpadButton_Plus)==HidNpadButton_X){
    if(ui.self){
     char args[520];snprintf(args,sizeof args,"\"%s\"",selfPath);
     if(!envHasNextLoad()||R_FAILED(envSetNextLoad(selfPath,args))){
      strcpy(ui.issue,"Update installed. Reopen Toggle from hbmenu.");
      screen(ERROR_PAGE);waitKey(HidNpadButton_B);
     }
     break;
    }
    if(R_SUCCEEDED(spsmInitialize())){Result rc=spsmShutdown(true);spsmExit();if(R_SUCCEEDED(rc))break;}
    if(R_FAILED(appletStartRebootSequence())){
     strcpy(ui.issue,"Restart your Switch manually using the POWER button.");
     screen(ERROR_PAGE);waitKey(HidNpadButton_B);
    }
   }
   break;
  }
  if(!closing&&error[0]){
   snprintf(ui.issue,sizeof ui.issue,"%s",error);
   screen(ERROR_PAGE);waitKey(HidNpadButton_B);
  }
 }
 framebufferClose(&fb);stbi_image_free(photo);FT_Done_Face(font);FT_Done_FreeType(library);
 return 0;
}
