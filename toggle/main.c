// SPDX-License-Identifier: GPL-3.0-only
#include "install.h"
#include <curl/curl.h>
#define URL "https://raw.githubusercontent.com/Adamqqaa/MineNX/main/updates/home.txt"
static PadState pad;
static void screen(const char *title){
 consoleClear();
 printf("\x1b[2;4H\x1b[32mMineNX Toggle\x1b[0m    /    Adamqqaa/MineNX\n\n   %s\n\n",title);
 consoleUpdate(NULL);
}
static u64 waitKey(u64 mask){
 while(appletMainLoop()){
  padUpdate(&pad);u64 down=padGetButtonsDown(&pad)&mask;
  if(down)return down;
  consoleUpdate(NULL);
 }
 return HidNpadButton_Plus;
}
typedef struct{unsigned char *data;size_t len,cap;} Buffer;
static size_t receive(char *p,size_t size,size_t count,void *user){
 Buffer *b=user;size_t n=size*count;
 if(n>b->cap-b->len)return 0;
 unsigned prev=b->len*100/b->cap;
 memcpy(b->data+b->len,p,n);b->len+=n;
 if(b->cap>1024&&prev!=b->len*100/b->cap){
  printf("\r   Downloading HOME   %3u%%",(unsigned)(b->len*100/b->cap));consoleUpdate(NULL);
 }
 return n;
}
static bool download(const char *url,Buffer *buf){
 CURL *c=curl_easy_init();if(!c)return fail("Network initialization failed.");
 curl_easy_setopt(c,CURLOPT_URL,url);
 curl_easy_setopt(c,CURLOPT_FOLLOWLOCATION,1L);
 curl_easy_setopt(c,CURLOPT_MAXREDIRS,5L);
 curl_easy_setopt(c,CURLOPT_PROTOCOLS,(long)CURLPROTO_HTTPS);
 curl_easy_setopt(c,CURLOPT_REDIR_PROTOCOLS,(long)CURLPROTO_HTTPS);
 curl_easy_setopt(c,CURLOPT_IPRESOLVE,CURL_IPRESOLVE_V4);
 curl_easy_setopt(c,CURLOPT_USERAGENT,"MineNX-Toggle/1.0");
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYPEER,1L);
 curl_easy_setopt(c,CURLOPT_SSL_VERIFYHOST,2L);
 curl_easy_setopt(c,CURLOPT_CONNECTTIMEOUT,20L);
 curl_easy_setopt(c,CURLOPT_TIMEOUT,240L);
 curl_easy_setopt(c,CURLOPT_NOSIGNAL,1L);
 curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,receive);
 curl_easy_setopt(c,CURLOPT_WRITEDATA,buf);
 CURLcode res=curl_easy_perform(c);long status=0;
 curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&status);curl_easy_cleanup(c);
 if(res!=CURLE_OK||status!=200){
  snprintf(error,sizeof error,"HTTP %ld / %s",status,curl_easy_strerror(res));return false;
 }
 return true;
}
static bool install(void){
 unsigned char meta[256]={0};Buffer info={meta,0,255};Release rel={0};
 screen("Checking GitHub ...");
 if(!download(URL,&info))return false;
 if(!parseRelease((char*)meta,&rel))return fail("Invalid update index.");
 char installed[21]={0};
 FILE *f=fopen(VERSION_FILE,"rb");
 if(f){fread(installed,1,20,f);fclose(f);}
 screen(!strcmp(installed,rel.version)?"Up to date. Press A to reinstall or B to return.":"Install / update HOME");
 printf("   MineNX HOME %s    %.1f MiB\n\n",rel.version,rel.size/1048576.);
 printf("   Replaces HOME on this SD card. Experimental build!\n"
        "   Use a test emuMMC. Save and close your game first.\n"
        "   Original files: /config/MineNX/toggle/\n\n"
        "   [A] Download and install    [B] Cancel\n");
 consoleUpdate(NULL);
 if(waitKey(HidNpadButton_A|HidNpadButton_B)!=HidNpadButton_A)return false;
 char url[192];snprintf(url,sizeof url,"https://github.com/Adamqqaa/MineNX/releases/download/v%s-home/MineNX-HOME.zip",rel.version);
 Buffer zip={malloc(rel.size),0,rel.size};if(!zip.data)return fail("Not enough memory. Start hbmenu with R.");
 Part files[NFILES]={{0}},prior[NFILES]={{0}};
 screen("Keep the SD card inserted.");
 bool ok=download(url,&zip)&&unpack(zip.data,zip.len,&rel,files);
 if(ok){
  screen("Verifying files and saving original HOME ...");
  ok=folders()&&backup();
  if(ok&&!originals(prior))ok=fail("Backup verification failed.");
  if(ok&&!exists(VERSION_FILE))ok=checkOriginals(prior);
  releaseParts(prior);
  if(ok){screen("Installing HOME ...");ok=apply(files,rel.version);}
 }
 free(zip.data);return ok;
}
static bool online(void){
 if(R_FAILED(nifmInitialize(NifmServiceType_User)))return fail("Network service unavailable.");
 bool ok=false;
 if(R_FAILED(socketInitializeDefault()))fail("Socket service unavailable.");
 else{
  if(curl_global_init(CURL_GLOBAL_DEFAULT)!=CURLE_OK)fail("Could not start HTTPS.");
  else{ok=install();curl_global_cleanup();}
  socketExit();
 }
 nifmExit();return ok;
}
static bool restore(void){
 if(!exists(VERSION_FILE)||!exists(BACKUP))return fail("No installation by MineNX Toggle.");
 screen("Restore original HOME from the first backup?");
 printf("   [Y] Confirm restore    [B] Cancel\n");consoleUpdate(NULL);
 if(waitKey(HidNpadButton_Y|HidNpadButton_B)!=HidNpadButton_Y)return false;
 Part files[NFILES]={{0}};
 bool ok=originals(files)?apply(files,NULL):fail("Backup damaged. No changes made.");
 releaseParts(files);return ok;
}
int main(void){
 consoleInit(NULL);padConfigureInput(1,HidNpadStyleSet_NpadStandard);padInitializeDefault(&pad);
 for(;;){
  error[0]=0;screen("HOME manager");
  char ver[21]={0};FILE*f=fopen(VERSION_FILE,"rb");
  if(f){fread(ver,1,20,f);fclose(f);}
  printf("   Installed by Toggle: %s\n\n",ver[0]?ver:"none");
  printf("   [A] Install / check for updates\n   [Y] Restore original HOME (offline)\n   [+] Exit\n");
  consoleUpdate(NULL);
  u64 k=waitKey(HidNpadButton_A|HidNpadButton_Y|HidNpadButton_Plus);
  if(k&HidNpadButton_Plus)break;
  bool ok=(k&HidNpadButton_Y)?restore():online();
  if(ok){
   screen("Done. Restart the console to apply changes.");
   printf("   [X] Restart now    [+] Exit and restart later\n");consoleUpdate(NULL);
   if(waitKey(HidNpadButton_X|HidNpadButton_Plus)==HidNpadButton_X){
    if(R_SUCCEEDED(spsmInitialize())){Result rc=spsmShutdown(true);spsmExit();if(R_SUCCEEDED(rc))break;}
    if(R_FAILED(appletStartRebootSequence())){
     screen("Restart manually using POWER. Press + to exit.");waitKey(HidNpadButton_Plus);
    }
   }
   break;
  }
  if(error[0]){screen(error);printf("   [B] Back\n");consoleUpdate(NULL);waitKey(HidNpadButton_B);}
 }
 consoleExit(NULL);return 0;
}
