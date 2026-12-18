#include <ctype.h>
static const char *places[]={"Сакура","Тайга","Пустыня"};
static const char *plants[]={"Исходные","Мак","Орхидея","Одуванчик","Хаустония","Лук","Тюльпан","Василёк","Саженец"};
static int skinBusy,skinReady;
static char playerName[17];
static unsigned char cachedSkin[64*64*4];
static void applyPlants(void){
 for(int i=0;i<3;i++){
  int id=(int[]){95,99,100}[i];Rect r=uv[id];
  const void *p=plant?(const void*)(wildTex+4*(368+16*(plant-1))):NULL;
  if(!p)glTexSubImage2D(GL_TEXTURE_2D,0,r.x,r.y,16,16,GL_RGBA,GL_UNSIGNED_BYTE,raw+tex[id].offset);
  else{
   U tile[256];for(int j=0;j<16;j++)memcpy(tile+16*j,(const unsigned char*)p+j*4096,64);
   glTexSubImage2D(GL_TEXTURE_2D,0,r.x,r.y,16,16,GL_RGBA,GL_UNSIGNED_BYTE,tile);
  }
 }
}
static void applySkin(void){
 if(standMode==2&&skinReady)glTexSubImage2D(GL_TEXTURE_2D,0,0,1984,64,64,GL_RGBA,GL_UNSIGNED_BYTE,cachedSkin);
 else{
  static unsigned char original[16384];
  for(int i=0;i<64;i++)memcpy(original+i*256,wildTex+4096*i,256);
  glTexSubImage2D(GL_TEXTURE_2D,0,0,1984,64,64,GL_RGBA,GL_UNSIGNED_BYTE,original);
 }
}
static int parseSkin(unsigned char *png,size_t size,unsigned char *out){
 int w,h,c;
 if(size<32||size>131072||memcmp(png,"\x89PNG\r\n\x1a\n",8)||!stbi_info_from_memory(png,size,&w,&h,&c)||w!=64||(h!=32&&h!=64))return 0;
 unsigned char*p=stbi_load_from_memory(png,size,&w,&h,&c,4);if(!p)return 0;
 memset(out,0,16384);memcpy(out,p,h*256);
 if(h==32){
  for(int j=0;j<2;j++)for(int y=0;y<16;y++)for(int x=0;x<16;x++){
   int sx=(y>=4?(11-x+16)%16:x/4*4+3-x%4);
   memcpy(out+4*((48+y)*64+16+j*16+x),p+4*((16+y)*64+40*j+sx),4);
  }
 }
 stbi_image_free(p);return 1;
}
static unsigned char skinFile[131073];
static void wardrobeInit(void){
 applyPlants();
 FILE *f=fopen(CONFIG "/skin.png","rb");
 if(f){size_t n=fread(skinFile,1,sizeof skinFile,f);fclose(f);skinReady=parseSkin(skinFile,n,cachedSkin);}
 if(skinReady){if(standMode==2)applySkin();}
 else if(standMode==2)standMode=1;
}
#if defined(__SWITCH__) || defined(SKIN_TEST)
#include <curl/curl.h>
static int profileName(const char*input,char out[17]){
 const char*s=input;
 if(!strncmp(s,"https://",8))s+=8;
 const char*mark=strstr(s,"namemc.com/profile/");
 if(mark){
  if(mark!=s&&(mark[-1]!='.'||mark-s>6))return 0;
  s=mark+strlen("namemc.com/profile/");
 }
 size_t n=strspn(s,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_");
 if(n<1||n>16)return 0;
 const char*end=s+n;
 if(*end=='.'){end++;size_t d=strspn(end,"0123456789");if(!d)return 0;end+=d;}
 if(*end&&strcmp(end,"/"))return 0;
 memcpy(out,s,n);out[n]=0;return 1;
}
static size_t downloaded;
static size_t gather(char*p,size_t a,size_t b,void*unused){
 if(a&&b>(sizeof skinFile-1-downloaded)/a)return 0;
 memcpy(skinFile+downloaded,p,a*b);downloaded+=a*b;skinFile[downloaded]=0;return a*b;
}
static int requestSkin(const char*url){
 CURL*c=curl_easy_init();if(!c)return 0;
 downloaded=0;long status=0;
 curl_easy_setopt(c,CURLOPT_URL,url);
 curl_easy_setopt(c,CURLOPT_NOSIGNAL,1L);
 curl_easy_setopt(c,CURLOPT_CONNECTTIMEOUT,5L);
 curl_easy_setopt(c,CURLOPT_TIMEOUT,9L);
 curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,gather);
 curl_easy_setopt(c,CURLOPT_USERAGENT,"MineNX/0.21");
 CURLcode r=curl_easy_perform(c);curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&status);curl_easy_cleanup(c);
 return r==CURLE_OK&&status==200&&downloaded;
}
static char* field(char*text,const char*k){
 char*p=strstr(text,k);if(!p||!(p=strchr(p,':'))||!(p=strchr(p,'"')))return NULL;
 return p+1;
}
static int fetchSkin(const char*name){
 char url[256],plain[8192];const char*b64="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
 if(!*name||strlen(name)>16||strspn(name,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=strlen(name))return 0;
 snprintf(url,sizeof url,"https://api.mojang.com/users/profiles/minecraft/%s",name);
 if(!requestSkin(url))return 0;
 char*p=field((char*)skinFile,"\"id\"");if(!p||strspn(p,"0123456789abcdefABCDEF")!=32)return 0;
 snprintf(url,sizeof url,"https://sessionserver.mojang.com/session/minecraft/profile/%.32s",p);
 if(!requestSkin(url))return 0;
 p=field((char*)skinFile,"\"value\"");if(!p)return 0;
 unsigned bits=0,acc=0;size_t n=0;
 while(*p&&*p!='"'&&*p!='='&&n<sizeof plain-1){
  const char*d=strchr(b64,*p++);if(!d)return 0;acc=acc*64+(d-b64);bits+=6;
  if(bits>=8){bits-=8;plain[n++]=acc>>bits;}
 }
 plain[n]=0;p=strstr(plain,"\"SKIN\"");if(!p||!(p=field(p,"\"url\"")))return 0;
 const char*prefix="textures.minecraft.net/texture/";
 if(!strncmp(p,"http://",7))p+=7;else if(!strncmp(p,"https://",8))p+=8;else return 0;
 if(strncmp(p,prefix,strlen(prefix)))return 0;p+=strlen(prefix);
 n=strspn(p,"0123456789abcdefABCDEF");if(n<56||n>64||p[n]!='"')return 0;
 snprintf(url,sizeof url,"https://%s%.*s",prefix,(int)n,p);return requestSkin(url);
}
#endif
#ifdef __SWITCH__
static pthread_t skinThread;
static atomic_int skinResult;
static unsigned char incoming[16384];
static void *downloadSkin(void*unused){
 int result=-1;
 if(R_SUCCEEDED(socketInitializeDefault())){
  if(!curl_global_init(CURL_GLOBAL_DEFAULT)){
   if(fetchSkin(playerName)&&parseSkin(skinFile,downloaded,incoming)){
    mkdir("sdmc:/config",0777);mkdir(CONFIG,0777);
    FILE*f=fopen(CONFIG "/skin.tmp","wb");
    if(f){
     int ok=fwrite(skinFile,1,downloaded,f)==downloaded;if(fclose(f))ok=0;
     if(ok){
      remove(CONFIG "/skin.bak");
      int old=!rename(CONFIG "/skin.png",CONFIG "/skin.bak");
      if(!rename(CONFIG "/skin.tmp",CONFIG "/skin.png"))result=1;
      else if(old)rename(CONFIG "/skin.bak",CONFIG "/skin.png");
     }
    }
    if(result!=1)result=-2;
   }
   curl_global_cleanup();
  }
  socketExit();
 }
 atomic_store(&skinResult,result);return NULL;
}
static void pickSkin(void){
 if(skinBusy)return;
 SwkbdConfig cfg;
 if(R_FAILED(swkbdCreate(&cfg,0))){showNotice(tr("Клавиатура недоступна"));return;}
 swkbdConfigMakePresetDefault(&cfg);swkbdConfigSetGuideText(&cfg,tr("Ник или профиль NameMC • скин с Mojang"));
 swkbdConfigSetStringLenMax(&cfg,72);swkbdConfigSetInitialText(&cfg,playerName);
 char name[300]={0};audioPause();Result rc=swkbdShow(&cfg,name,sizeof name);swkbdClose(&cfg);audioResume();
 if(R_FAILED(rc)||!*name)return;
 if(!profileName(name,playerName)){showNotice(tr("Введите ник или ссылку на профиль NameMC"));return;}
 atomic_store(&skinResult,0);
 skinBusy=pthread_create(&skinThread,NULL,downloadSkin,NULL)==0;
 showNotice(skinBusy?tr("Загружаю скин Java..."):tr("Не удалось начать загрузку"));
}
static void pollSkin(int exiting){
 if(!skinBusy||(!exiting&&!atomic_load(&skinResult)))return;
 pthread_join(skinThread,NULL);skinBusy=0;
 if(atomic_load(&skinResult)==1){
  memcpy(cachedSkin,incoming,sizeof incoming);skinReady=1;standMode=2;dirty=1;applySkin();showNotice(tr("Скин установлен на стойку"));
 }else showNotice(atomic_load(&skinResult)==-2?tr("Ошибка записи на SD"):tr("Проверьте ник, интернет и наличие скина"));
}
#else
static void pickSkin(void){}
#endif
