#define MINENX_HOME 1
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#ifdef __SWITCH__
#include <switch.h>
#include "boot.h"
#endif
typedef uint32_t U;
typedef struct {int offset,w,h,frames;} Tex;
typedef struct {float x,y,z;} Vec;
typedef struct {float x,y,z,u,v;} P;
typedef struct {int id,tag,both; Vec n;float brightness,glow;P pts[4];} Face;
#include "data.h"
#include "cloudmesh.h"
_Static_assert(sizeof(Face)==112,"bad geometry");
#ifdef __SWITCH__
asm(".pushsection .rodata.assets,\"a\"\n.balign 16\nworld:\n.incbin \"scene.bin\"\nraw:\n.incbin \"pixels.bin\"\nsoundData:\n.incbin \"sounds.bin\"\n.balign 16\ncloudMeshData:\n.incbin \"cloudmesh.bin\"\n.popsection\n");
extern const Face world[];
extern const U raw[];
extern const unsigned char soundData[];
extern const unsigned char cloudMeshData[];
#else
static Face world[COUNT];
static U raw[1000000];
#endif
#define W 640
#define H 360
#define PI 3.14159265f
#define MINENX_VERSION "1.0.0"
static float yaw,pitch=-.202f,goalY,goalP=-.202f,zoom,slide,seconds,dark;

static int sel=0,focus,indexGame,list[2048],count,album,shown=1,night=2,weather=2,flakes=1;
static bool opened,autoAim=true;
static float msg;
static char notice[192];
static float noticeTime;
static int quitRequested;
#ifdef __SWITCH__
static bool trace;
#endif
static void showNotice(const char*s){snprintf(notice,sizeof notice,"%s",s);noticeTime=5.0f;}
static void clearNotice(void){noticeTime=0;}
static Vec cam;
static float cy,sy,cp,sp;
static float clamp(float x,float a,float b){return x<a?a:x>b?b:x;}
static int mod(int a,int n){return (a%n+n)%n;}
static float wrap(float x){return x-2*PI*floorf((x+PI)/(2*PI));}
static U rgb(int a,int b,int c){return 0xff000000u|(a>255?255:a)|((b>255?255:b)<<8)|((c>255?255:c)<<16);}
static U rgba(int a,int r,int g,int b){return ((U)(a>255?255:a<0?0:a)<<24)|(r>255?255:r)|((g>255?255:g)<<8)|((b>255?255:b)<<16);}
static float yAngle(int i){if(i==7)return atan2f(2.92f,.65f);return atan2f(-target[i].x,.65f-target[i].z);}
static float pAngle(int i){if(i==7)return .135f;Vec p=target[i];return i?atan2f(p.y-1.62f,hypotf(p.x,.65f-p.z)):-.202f;}
static const int roomOrder[9]={0,2,3,1,4,5,8,6,7};
static int roomSlot(int object){
 for(int i=0;i<9;i++)if(roomOrder[i]==object)return i;
 return 0;
}
static void aim(int i){sel=mod(i,9);autoAim=true;goalY=yAngle(sel);goalP=pAngle(sel);}
#include "locale_ui.h"
#include "gpu.h"

static float rain,clockDark;
static int calendarMonth=4;
static int shower,stormChance,skinAction;
static void climate(int hour,int minute,uint64_t epoch){
 float h=hour+minute/60.f;
 localHour=h+(epoch%60)/3600.f;moonIndex=mod((int)floor(((double)epoch-947182440.)*8/(86400.*29.53058885)+.5),8);stormChance=(epoch/600)%3==1;
 clockDark=clamp(fmaxf((7.5f-h)/2,(h-18.5f)/2),0,1);
 clockDark=clockDark*clockDark*(3-2*clockDark);
 // Stable across restarts. A shower lasts 90 to 179 seconds per ten minutes.
 U seed=(U)(epoch/600)*1664525u+1013904223u;
 int phase=epoch%600,start=60+(seed>>8)%300;
 shower=phase>=start&&phase<start+90+(int)(seed%90);
}
static int filtered,preview;
#include "pack.h"
static int defaultGrid,sensitivity=100,bedColor,boxColor=8,catStyle,wood,track;
static int locked,wakeRequest;static char today[64]="";
static void lockDate(int day,int month,int year){
 calendarMonth=month;
 static const char *months[]={"января","февраля","марта","апреля","мая","июня","июля","августа","сентября","октября","ноября","декабря"};
 if(month>=1&&month<=12)snprintf(today,sizeof today,"%d %s %d",day,tr(months[month-1]),year);
}
#include "audio.h"
#include "library.h"
#include "wardrobe.h"
#include "sounds21.h"
static P view(P p){
 float x=p.x-cam.x,y=p.y-cam.y,z=p.z-cam.z,d=-sy*x-cy*z;
 return (P){cy*x-sy*z,cp*y-sp*d,sp*y+cp*d,p.u,p.v};
}
static P proj(P v){float d=1/v.z;return (P){320+318*v.x*d,180-318*v.y*d,d,v.u*d,v.v*d};}

#ifdef __SWITCH__
static int accountStarted;
static AccountUid selectedAccount;
#include "home.h"
static int appMode(void){return appletGetAppletType()==AppletType_Application;}
static AppletHookCookie appletCookie;
static HidVibrationDeviceHandle motors[2];
static u64 pulseEnd;
static bool away;
static void stopPulse(void){
 if(!pulseEnd)return;
 HidVibrationValue off={0,160,0,320};
 for(int i=0;i<2;i++)hidSendVibrationValue(motors[i],&off);
 pulseEnd=0;
}
static void tapFeedback(PadState *pad){
 if(!haptic)return;
 bool allowed=false;
 if(R_FAILED(hidIsVibrationPermitted(&allowed))||!allowed)return;
 HidNpadIdType id=pad->active_handheld?HidNpadIdType_Handheld:HidNpadIdType_No1;
 unsigned styles=hidGetNpadStyleSet(id);
 unsigned supported=styles&(HidNpadStyleTag_NpadHandheld|HidNpadStyleTag_NpadFullKey|HidNpadStyleTag_NpadJoyDual);
 if(!supported)return;
 stopPulse();
 if(R_FAILED(hidInitializeVibrationDevices(motors,2,id,supported&-supported)))return;
 HidVibrationValue tap={.065f,165,.10f,315};
 for(int i=0;i<2;i++)hidSendVibrationValue(motors[i],&tap);
 pulseEnd=armGetSystemTick()+armGetSystemTickFreq()/24;
}
static void appletHookCb(AppletHookType type,void*param){
 (void)param;
 if(type==AppletHookType_OnFocusState){
  stopPulse();
  away=appletGetFocusState()==AppletFocusState_Background;
  if(appletGetFocusState()==AppletFocusState_InFocus&&!locked)audioResume();else audioPause();
 }
 else if(type==AppletHookType_OnResume)wakeRequest=1;
}
static void accountsStart(void){
 if(accountStarted)return;
 if(R_SUCCEEDED(accountInitialize(AccountServiceType_System))){
  accountStarted=1;
  if(!accountUidIsValid(&selectedAccount)){AccountUid list[8];s32 count=0;if(R_SUCCEEDED(accountListAllUsers(list,8,&count))&&count)selectedAccount=list[0];}
 }
}
static void accountsStop(void){if(accountStarted){accountExit();accountStarted=0;}}
static void launchError(const char*prefix,Result rc){
 char text[160];snprintf(text,sizeof text,"%s (0x%08X)",prefix,rc);showNotice(text);
}
static void launchGameId(uint64_t id){
 if(suspended==id&&id){homeCommand(2,0);return;}
 NsApplicationView view;
 if(nsOK&&R_SUCCEEDED(nsGetApplicationView(&view,&id,1))&&view.application_id==id&&(view.flags&64)&&!(view.flags&128)&&!(view.flags&256)){
  showNotice(tr("Вставьте картридж с игрой"));return;
 }
 if(!id){showNotice(tr("У этой игры нет идентификатора"));return;}
 if(suspended){promptClose(id);return;}
 if(askPlayer){
  PselUserSelectionSettings settings={0};AccountUid uid={0};
  audioPause();Result rc=pselShowUserSelector(&uid,&settings);audioResume();
  if(R_FAILED(rc)||!accountUidIsValid(&uid))return;
  selectedAccount=uid;
 }
 uint64_t previous=lastTitle;
 lastTitle=id;dirty=1;
 if(!homeCommand(1,id))lastTitle=previous;
}
extern bool prepareHomebrew(void);
static void launchNro(const char*path){
 (void)path;
 if(suspended){showNotice(tr("Сначала завершите текущую игру"));return;}
 if(!prepareHomebrew()){showNotice(tr("Проверьте hbmenu.nro и atmosphere/hbl.nsp"));return;}
 // PersonaNX consumes this marker if no host starts. Never fall back to Album.
 const char *flag="sdmc:/config/CardsNX/homebrew_application_only";
 FILE *f=fopen(flag,"wb");
 if(!f){showNotice(tr("Не удалось включить режим приложения"));return;}
 if(fclose(f)!=0){
  remove(flag);
  showNotice(tr("Ошибка записи на microSD"));return;
 }
 if(!homeCommand(19,0))remove(flag);
}
static AccountUid pickAccount(void){
 AccountUid uid={0};
 if(accountStarted&&R_SUCCEEDED(accountGetPreselectedUser(&uid))&&accountUidIsValid(&uid))return uid;
 PselUserSelectionSettings settings={0};
 if(R_SUCCEEDED(pselShowUserSelector(&uid,&settings))&&accountUidIsValid(&uid))return uid;
 memset(&uid,0,sizeof uid);return uid;
}
static Result openShop(AccountUid uid){
 WebCommonConfig cfg;
 Result rc=webPageCreate(&cfg,"https://bugyo.hac.lp1.eshop.nintendo.net/ashigaru/");
 if(R_FAILED(rc))return rc;
 if(accountUidIsValid(&uid))webConfigSetUid(&cfg,uid);
 ((WebArgHeader*)cfg.arg.data)->shimKind=WebShimKind_Shop;
 cfg.appletid=AppletId_LibraryAppletShop;
 rc=webConfigShow(&cfg,NULL);
 if(R_SUCCEEDED(rc))return rc;
 if(R_SUCCEEDED(webPageCreate(&cfg,"https://www.nintendo.com/store/"))){
  if(accountUidIsValid(&uid))webConfigSetUid(&cfg,uid);
  return webConfigShow(&cfg,NULL);
 }
 return rc;
}
static void launchSystemApp(int idx){
 switch(idx){
 case 1:case 7:case 8:
  if(!accountUidIsValid(&selectedAccount))selectedAccount=pickAccount();
  if(accountUidIsValid(&selectedAccount))homeCommand(idx==1?17:idx==7?18:14,idx==7?FriendsLaArgType_ShowFriendList:0);
  else showNotice(tr("Сначала выберите пользователя"));
  break;
 case 9:homeCommand(13,0);break;
 case 10:homeCommand(15,0);break;
 case 11:homeCommand(11,0);break;
 case 12:homeCommand(16,0);break;
 case 2:homeCommand(10,0);break;
 case 3:homeCommand(12,0);break;
 case 5:homeCommand(20,0);break;
 case 6:{
  PselUserSelectionSettings settings={0};AccountUid uid={0};
  Result rc=pselShowUserSelector(&uid,&settings);
  if(R_SUCCEEDED(rc)&&accountUidIsValid(&uid)){selectedAccount=uid;showNotice(tr("Пользователь выбран"));}
  else if(R_FAILED(rc))launchError(tr("Выбор пользователя"),rc);
  break;
 }
 default:showNotice(tr("Раздел недоступен в MineNX HOME"));break;
 }
}
static void launchPower(int idx){homeCommand(idx==0?20:idx==1?22:21,0);}

#else
static int appMode(void){return 0;}
static void accountsStart(void){}
static void accountsStop(void){}
static void launchGameId(uint64_t id){(void)id;showNotice(tr("Запуск игр доступен только на Switch"));}
static void launchNro(const char*path){(void)path;showNotice(tr("Запуск NRO доступен только на Switch"));}
static void launchSystemApp(int idx){(void)idx;showNotice(tr("Системные приложения доступны только на Switch"));}
static void launchPower(int idx){(void)idx;showNotice(tr("Питание доступно только на Switch"));}
#endif

typedef struct {int batteryOk,battery,charging;char clock[8];} SystemStatus;
static void applyCard(CardState c);
static SystemStatus sysStatus={0,0,0,"--:--"};
#ifdef __SWITCH__
static int psmStarted;
static void systemStart(void){
 if(R_SUCCEEDED(psmInitialize()))psmStarted=1;

}
static void systemPoll(void){
 u64 ts=0;
 if(homeTimeReady&&R_SUCCEEDED(timeGetCurrentTime(TimeType_UserSystemClock,&ts))){
  TimeCalendarTime ct;TimeCalendarAdditionalInfo info;
  if(R_SUCCEEDED(timeToCalendarTimeWithMyRule(ts,&ct,&info))){
   lockDate(ct.day,ct.month,ct.year);
   climate(ct.hour,ct.minute,ts);
   snprintf(sysStatus.clock,sizeof sysStatus.clock,"%02d:%02d",ct.hour,ct.minute); }
 }
}
static void readServices(SystemStatus *out){
 SystemStatus next={0};
 if(psmStarted){
  u32 pct=0;PsmChargerType charger=PsmChargerType_Unconnected;
  if(R_SUCCEEDED(psmGetBatteryChargePercentage(&pct))){next.batteryOk=1;next.battery=(int)(pct>100?100:pct);}
  if(R_SUCCEEDED(psmGetChargerType(&charger)))next.charging=charger!=PsmChargerType_Unconnected;
 }
 *out=next;
}
static pthread_t statusThread;
static pthread_mutex_t statusLock=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t statusWake=PTHREAD_COND_INITIALIZER;
static int statusRun,statusQuit,statusJob,statusReady;
static SystemStatus sample;static CardState pendingCard;
static void *pollServices(void *unused){
 pthread_mutex_lock(&statusLock);
 while(!statusQuit){
  while(!statusQuit&&!statusJob)pthread_cond_wait(&statusWake,&statusLock);
  if(statusQuit)break;
  statusJob=0;pthread_mutex_unlock(&statusLock);
  SystemStatus next;readServices(&next);CardState c=readCard();
  pthread_mutex_lock(&statusLock);sample=next;pendingCard=c;statusReady=1;
 }
 pthread_mutex_unlock(&statusLock);return NULL;
}
static void updateServices(int request){
 if(!statusRun)return;
 if(pthread_mutex_trylock(&statusLock))return;
 CardState c={0};if(statusReady){
  c=pendingCard;
  memcpy(&sysStatus,&sample,offsetof(SystemStatus,clock));statusReady=0;
 }
 if(request){statusJob=1;pthread_cond_signal(&statusWake);}
 pthread_mutex_unlock(&statusLock);applyCard(c);
}
static void beginServices(void){
 if(!psmStarted&&!accountStarted)return;
 statusRun=!pthread_create(&statusThread,NULL,pollServices,NULL);
 if(statusRun)updateServices(1);
 else {readServices(&sample);memcpy(&sysStatus,&sample,offsetof(SystemStatus,clock));}
}
static void endServices(void){
 if(!statusRun)return;
 pthread_mutex_lock(&statusLock);statusQuit=1;pthread_cond_signal(&statusWake);pthread_mutex_unlock(&statusLock);
 pthread_join(statusThread,NULL);
}
static int lightService;
static void systemStop(void){if(lightService==1)lblExit();if(psmStarted){psmExit();psmStarted=0;}}
#else
static void systemPoll(void);
static void systemStart(void){
 sysStatus.batteryOk=1;sysStatus.battery=86;sysStatus.charging=0;
 systemPoll();
}
static void systemPoll(void){
 time_t now=time(NULL);struct tm *tm=localtime(&now);
 if(tm)lockDate(tm->tm_mday,tm->tm_mon+1,tm->tm_year+1900);
 if(tm)climate(tm->tm_hour,tm->tm_min,now);
 if(tm)snprintf(sysStatus.clock,sizeof sysStatus.clock,"%02d:%02d",tm->tm_hour,tm->tm_min);
}
static void systemStop(void){}
#endif

static const char *systemNames[]={"Новости","Nintendo eShop","Альбом","Контроллеры","Системные настройки","Спящий режим","Пользователи","Друзья"};
static const char *descriptions[]={"Сохранённые на консоли статьи","Магазин Nintendo","Снимки и видеозаписи","Подключение и порядок контроллеров","Яркость, интернет, кнопки, профили и Mii","Переход консоли в режим сна","Профили игроков","Системный список друзей"};
static const char *targetNames[]={"Библиотека игр","Системные приложения","Настройки","Альбом","Информация","Питание","Музыка","Часы","Homebrew"};
static const char *targetDescriptions[]={"Установленные игры и избранное","eShop, альбом, контроллеры и другие разделы","Оформление, управление и звук MineNX","Скриншоты и видеозаписи Nintendo Switch","MineNX и состояние консоли","Сон, перезагрузка и выключение","Фоновая музыка","Время Switch","Приложения из папки /switch"};
#include "ender_ui.h"
#include "controls.h"
#include "features.h"
static void settingsMove(int step){settingsRow=mod(settingsRow+step,rowCount());setting=rowOption();clearNotice();audioSfx(SFX_CLICK);}
#include "devices.h"
#include "extras.h"
#include "console.h"
#include "news.h"
static void gamesList(void){
 detail=0;rebuild(0);
}
static float ease(float v){
 v=clamp(v,0,1);return v*v*(3-2*v);
}
static void spark(P pos,float radius,float strength,int ender){
 P pt=view(pos);if(pt.z<.3f||strength<.04f)return;
 P q=proj(pt);int x=q.x*2,y=q.y*2;
 if(x<0||x>=1280||y<0||y>=720)return;
 float z=1.001877f-.120113f*q.z;
 int r=(int)clamp(radius*q.z,1,6);
 for(int i=2;i>=0;i--){
  int d=r*(1+2*i),alpha=(int)(strength*(i==2?22:i?65:255));
  U c=ender?rgba(alpha,207,i?54:128,255):rgba(alpha,255,242,i?50:136);
  quad(-1,x-d,y-d,2*d,2*d,z,c);
 }
}
#include "nature.h"
#include "cat.h"
static void motes(float a,int visible){
 if(sceneEffects&&visible&&!locked&&dark<.7f&&rain<.6f){
  float angle=clamp(((night==2?localHour:12)-6)/12.f,0,1)*PI;
  // Tapered translucent shafts stop at the room depth buffer.
  for(int k=0;k<3;k++){
   Ui corner[4];int ok=1;
   for(int i=0;i<4;i++){
    float reach=(i&2)?2.4f:.06f;
    float x=(k-1)*1.26f+(i&1?.21f:-.21f)-reach*.82f*cosf(angle);
    P pt=view((P){x,3.75f-reach*(.22f+.63f*sinf(angle)),-4.5f+reach,0,0});
    if(pt.z<.3f){ok=0;break;}
    P p=proj(pt);
    corner[i]=(Ui){2*p.x,2*p.y,1.001877f-.120113f*p.z,.5f,.5f,rgba(i&2?0:20*(1-dark)*(1-rain),255,224,153)};
   }
   if(ok&&used+6<=8192)for(int i=0;i<6;i++)ui[used++]=corner[(int[]){0,1,2,2,1,3}[i]];
  }
  for(int j=0;j<20;j++){
   float t=seconds*.36f+j*2.39f;
   spark((P){(j%7-3)*.51f+.12f*sinf(t),1.85f+.69f*cosf(.8f*t),-3.1f-.23f*(j%5),0,0},
         3,(.18f+.13f*sinf(1.7f*t))*(1-dark)*(1-rain),0);
  }
 }
 if(sceneEffects&&visible&&dark>.02f&&cy>0)for(int j=0;j<28;j++){
  float t=seconds*(.68f+.08f*(j%5))+j*23.f;
  float pulse=ease((sinf(t*1.7f)+.3f)*.8f);
  spark((P){(j%7-3)*.84f+.42f*cosf(t),1.85f+.85f*sinf(t*.75f),-6-j%4+.32f*sinf(t),0,0},17,dark*pulse*(1-rain),0);
 }
 if(cy<.25f)for(int j=0;j<16;j++){
  float t=fmodf(seconds*(.47f+.06f*(j%4))+j*.619f,1);
  float angle=j*2.4f+seconds*.32f,r=.48f+t*.24f;
  float lift=focus==8?a:0;
  spark((P){-.5f+r*cosf(angle),.36f+t*(.92f+lift),3.5f+r*sinf(angle),0,0},
        9,(.64f+.36f*lift)*4*t*(1-t),1);
 }
}
static float helpTime=4;
static int uiStart,bookStart,bookEnd;
#include "travel.h"
#include "nav.h"
#include "carousel.h"
static bool selectedGameRunning(void){
#ifdef __SWITCH__
 return opened && focus==0 && suspended && count>0 &&
        entries[list[mod(indexGame,count)]].id==suspended;
#else
 return false;
#endif
}
static const char *gameHints(void){
 if(selectedGameRunning())
  return tr("A Продолжить   X Закрыть игру   Y Библиотека   ZL Игра   B Назад");
 return tr("A Запуск   ZL Игра   X Библиотека   B Назад");
}
#include "inventory.h"
#include "library_menu.h"
#include "music.h"
// Reuse the last opaque menu during a short close transition. No framebuffer copy.
static Ui closingMenu[3072];
static int closingCount,menuKind;
static float transition;
static void transitionUI(void){
 int kind=guide?100+guide:devices?99:quick?98:contextEntry?97:libraryMenu?96:musicOpen?95:travelling?94:opened?focus+1:0;
 if(locked||launchEntry||preview||unlockFade>0){closingCount=menuKind=0;return;}
 if(kind!=menuKind){transition=.15f;menuKind=kind;}
 if(kind){
  int n=used-uiStart;
  if(n>0&&n<=3072){
   if(n!=closingCount||transition<1||kind<=99)
    memcpy(closingMenu,ui+uiStart,n*sizeof *ui);
   closingCount=n;
  }
  else closingCount=0;
 }else if(closingCount&&transition<1&&uiStart+closingCount<8192){
  memcpy(ui+uiStart,closingMenu,closingCount*sizeof *ui);used=uiStart+closingCount;
 }else{closingCount=0;return;}
 float a=kind?ease(transition):1-ease(transition);
 if(a<1)for(int j=uiStart;j<used;j++){
  ui[j].y+=12*(1-a);
  ui[j].color=(ui[j].color&0xffffff)|((U)((ui[j].color>>24)*a)<<24);
 }
}

static void hud(float a,int visible){
 motes(a,visible);
 if(visible){
 if(menusReady&&!region&&(!seasons||(calendarMonth>=3&&calendarMonth<=11)))gardenBee();

 int winter=seasons&&!region&&(calendarMonth==12||calendarMonth<3);
 if((region==1||winter)&&cy>0)for(int j=0;j<180;j++){float y=5-fmodf(seconds*(.8f+.12f*(j%5))+j*.731f,5);P pt=view((P){(j*97%317-158)*.04f+.24f*sinf(seconds+j),y,-5.4f-j%13});if(pt.z<.3f||fabsf(pt.x)>pt.z*1.03f||fabsf(pt.y)>pt.z*.59f)continue;P q=proj(pt);quad(-1,q.x*2,q.y*2,4,4,1.001877f-.120113f*q.z,rgba(185,234,248,255));}
 if(!winter&&rain>.015f&&cy>0&&region!=1)for(int j=0;j<320;j++){
  float z=-5.3f-(j*73%137)*.043f;
  float y=5-fmodf(seconds*(8+j%4)+j*.731f,5);
  P pt=view((P){(j*97%317-158)*.032f+.048f*y,y,z,0,0});
  if(pt.z<.3f)continue;
  P q=proj(pt);int x=q.x*2,y0=q.y*2;
  if(x<0||x>=1280||y0<0||y0>=720)continue;
  quad(-1,x,y0,2,clamp(130*q.z,6,36),1.001877f-.120113f*q.z,
       rgba((int)(rain*(90+j%55)*(1-.42f*dark)),148,191,255));
 }
 if(flakes&&!winter&&!region)for(int j=0;j<52-40*rain;j++){
 P pt=view((P){6*sinf(31*j+.13f*seconds),5-fmodf(seconds*.38f+.723f*j,5),-7+1.6f*cosf(73*j),0,0});
 if(pt.z<.1f)continue;P q=proj(pt);int x=q.x,y=q.y;
 if(x>=0&&x<W&&y>=0&&y<H)quad(PETAL+j%12,x*2,y*2,12,12,1.001877f-.120113f*q.z,~0u);
 }

 }
 uiStart=used;bookStart=bookEnd=0;
 if(!menusReady||locked||quick||contextEntry||libraryMenu||devices||guide)return;
 if(travelling){travelMenu();return;}
 petLabel();
 if(lookingAtMap()&&shown)label(tr("A  Карта мира"),418,1,~0u);
 if(preview){label(tr("Отпустите Y для возврата"),654,1,~0u);return;}
 if(visible&&sceneEffects&&region!=1&&!(seasons&&!region&&(calendarMonth==12||calendarMonth<3)))droplets();
 if(opened||a>0){
  if(focus!=7)rectangle(0,0,1280,720,rgba((int)((focus==2||focus==5?185:148)*a),0,0,0));
  if(focus==0&&(grid||(!opened&&defaultGrid))){if(opened)inventory();return;}
  if(newsOpen){drawNews();return;}
  if(focus==6){if(musicOpen)musicDraw();else player();return;}
  if((focus<2||focus==3||focus==8)&&count){
   if(a<=.04f)return;
   carousel(0,count,slide);
   if(zoom<.81f)return;
  }
  if(!opened)return;
  if(focus<2||focus==8){
   int j=count?mod(indexGame,count):0;
   bool fav=focus==0&&filtered;
   carouselHeader(fav?tr("Избранное"):tr(targetNames[focus]),fav?STAR:focus==8?PEARL_ITEM:hotItem(focus),j,count);
   if(focus==1){
    label(tr(systemNames[j]),452,1,rgb(255,255,155));
    if(detail)label(tr(descriptions[j]),518,0,rgb(205,205,205));
    keyHints(tr("L / R  Листать     A  Открыть     X Сведения     B  Назад"),674);
    return;
   }
   if(!count&&!(focus==8?doneHB:doneGames))label(tr("Загрузка..."),340,0,rgb(190,190,190));
   else if(!count)label(focus==8?(fail&1?tr("Нет доступа к /switch"):tr("NRO не найдены")):filtered?tr("В избранном пока пусто"):(!nsOK||fail&2?tr("Нет доступа к библиотеке NS"):tr("Игр не найдено")),340,0,rgb(190,190,190));
   else{Entry*e=&entries[list[j]];char title[640];
    label(e->name,452,1,rgb(255,255,155));
    if(detail){if(*e->author)label(e->author,514,0,rgb(205,205,205));
     if(e->id)snprintf(title,sizeof title,"ID   %016llX",(unsigned long long)e->id);else snprintf(title,sizeof title,"%s",e->path);label(title,554,0,rgb(170,170,170));}
   }
   keyHints(focus==0?gameHints():tr("L / R  Листать     A  Запустить     X Сведения     B  Назад"),674);
  }else if(focus==2){
   if(zoom<.8f&&settingsPage==0&&!settingsRow){
    // Assemble the settings icons above the workbench, then slide them to the tab bar.
    int icons[]={CLOCK_ICON,TABLE_ITEM,DISCIMG+track%4,BED_ITEM,WOOD_ITEM,BOX_ITEM,CHEST_ITEM};
    float start=ease(zoom*3),spread=ease((zoom-.37f)/.43f);
    P p=view((P){target[2].x,1.05f,target[2].z});
    P q=p.z>.2f?proj(p):(P){320,230,0};
    for(int k=0;k<9;k++){
     int x=2*q.x+(640+(k%3-1)*74-2*q.x)*start;
     int y=2*q.y+(345+(k/3-1)*74-2*q.y)*start;
     int side=64*start*(1-spread);
     if(side>4)enderSlot(x-side/2,y-side/2,side,0);
     if(k<7)sprite(icons[k],x+(118+174*k-x)*spread-18,y+(138-y)*spread-18,36*start,36*start);
    }
   }else drawSettings();
  }else if(focus==3){
   int j=mod(indexGame,count);
   carouselHeader(tr("Альбом и картины"),hotItem(focus),j,count);
   label(j?tr(artNames[j-1]):tr("Альбом Nintendo Switch"),452,1,menuInk(true));
   if(j&&j-1==album)label(tr("На стене"),526,0,menuAccent());
   keyHints(j?tr("L / R  Выбор     A  Повесить     B  Назад"):tr("L / R  Выбор     A  Открыть     B  Назад"),674);
  }else if(focus==4){
   bookStart=used;showBook();bookEnd=used;
  }else if(focus==5){
   const char *opts[]={tr("Спящий режим"),tr("Перезагрузка"),tr("Выключение")};int current=mod(indexGame,3);
   menuTitle(tr(targetNames[focus]),BED_ITEM,149);
   for(int i=0;i<3;i++)menuButton(350,235+i*78,580,60,opts[i],i==current);
   keyHints(tr("Вверх / вниз  Выбор     A  Подтвердить     B  Назад"),674);
  }else if(focus==7){
   if(helpTime>0)keyHints(tr("B  Назад"),665);
  }
 }else if(shown&&a<.05f){
 if(!autoAim){rectangle(631,359,18,2,~0u);rectangle(639,351,2,18,~0u);}
 if(sel>=0&&sel!=5&&helpTime>0){
  int w=textWidth(tr(targetNames[sel]));
  rectangle(630-w/2,469,w+20,34,rgba(132,12,10,14));
  label(tr(targetNames[sel]),472,0,~0u);
 }
 char level[16];int pct=sysStatus.batteryOk?sysStatus.battery:0;
 if(sysStatus.batteryOk)snprintf(level,sizeof level,"%d%%",pct);else snprintf(level,sizeof level,"--");
 int lw=textWidth(level);
 U lc=sysStatus.charging?rgb(255,218,90):pct<=15?rgb(255,85,85):rgb(130,255,90);
 int levelX=640-(lw+(sysStatus.charging?20:0))/2;
 if(sysStatus.charging){
  const unsigned char bolt[]={6,6,12,15,3,6,4};
  for(int pass=0;pass<2;pass++){
   int offset=pass?0:2;
   for(int y=0;y<7;y++)for(int x=0;x<4;x++)
    if(bolt[y]&(8>>x))rectangle(levelX+3*x+offset,519+3*y+offset,3,3,pass?lc:rgb(54,45,30));
  }
  levelX+=20;
 }
 textAt(level,levelX,516,lc);
 // Native 182x22 hotbar, 3.5x scale (637x77).
 const int bx=322,by=576;
 sprite(BAR+2,bx,551,637,18);
 if(sysStatus.batteryOk)quadPart(BAR+3,bx,551,637,18,pct/100.f);
 sprite(BAR,bx,by,637,77);
 for(int i=0;i<9;i++)sprite(hotItem(roomOrder[i]),bx+10+70*i,by+10,56,56);
 if(sel>=0)sprite(BAR+1,bx-4+70*roomSlot(sel),by-4,84,84);
 if(helpTime>0){
  const char*hint=sel==7?tr("A  Приблизить    L / R  Блоки"):tr("A  Открыть    ZL  Меню    L / R  Блоки");
  if(sel==5)hint=tr("A  Питание    Y  Карта мира    L / R  Блоки");else if(sel==3)hint=tr("A  Альбом    Y  Сменить картину    L / R  Блоки");else if(sel==0)hint=tr("A  Игры    Y  Цветы    ZL  Меню    L / R  Блоки");
  if(catHit&&sel<0)hint=tr("L / R  Блоки");
#ifdef __SWITCH__
  if(suspended)hint=tr("A  Открыть    X  Закрыть игру");
#endif
  hintStrip(hint,674);
 }
 }
}
static void navigate(int step){
 helpTime=3;

 if(opened){
  if(focus==5)indexGame=mod(indexGame+step,3);
  if((focus<2||focus==3||focus==8)&&count){indexGame+=step;if(abs(indexGame)>1000){int delta=indexGame-mod(indexGame,count);indexGame-=delta;slide-=delta;}}
  if(focus==4){bookPage=mod(bookPage+step,4);pageTurn=1;audioSfx(SFX_PAGE);return;}
  if(focus==6)songChange(step,0);
  if(focus==2){settingsPage=mod(settingsPage+step,TAB_COUNT);if(settingsPage==5)readBrightness();if(settingsRow>=rowCount())settingsRow=0;setting=rowOption();}
  detail=0;
  msg=0;
 }else aim(sel<0?0:roomOrder[mod(roomSlot(sel)+step,9)]);
 clearNotice();
 audioSfx(SFX_CLICK);
}
static int rememberedEntry[9],rememberedSlot[9];
static void rememberCarousel(void){
 if(!opened||focus<0||focus>=9||!count)return;
 int i=mod(indexGame,count);
 if(focus==0||focus==8)rememberedEntry[focus]=list[i]+1;
 else if(focus==1||focus==3)rememberedSlot[focus]=i;
}
static void action(void){
 helpTime=3;
 if(!opened){
  if(sel<0||zoom>.02f)return;
  focus=sel;aim(sel);opened=true;count=0;slide=indexGame=0;msg=0;
  collection=grid=order=0;query[0]=0;detail=0;filtered=0;if(focus==1)count=8;else if(focus==3)count=4;else if(focus==5)count=3;else if(focus==0){gamesList();grid=defaultGrid;}else if(focus==8)for(int j=1536;j<total;j++)list[count++]=j;
  if(focus==0||focus==8){
   for(int i=0;i<count;i++)if(list[i]+1==rememberedEntry[focus]){slide=indexGame=i;break;}
  }else if(focus==1||focus==3)slide=indexGame=rememberedSlot[focus];
  if(focus==6)scanMusic();
  if(focus==4){bookPage=0;pageTurn=0;audioSfx(SFX_PAGE);}
  if(focus==2){fromShulker=0;settingsPage=0;settingsRow=0;setting=0;}
  clearNotice();
  if(focus==0||focus==1||focus==8)audioSfx(SFX_CHEST_OPEN);
  else if(focus==2)audioSfx(SFX_CLICK);
  else audioSfx(SFX_CLICK);
 }else if(focus==0&&count){
  Entry*e=&entries[list[mod(indexGame,count)]];audioSfx(SFX_CLICK);beginLaunch(e,0);
 }else if(focus==8&&count){
  Entry*e=&entries[list[mod(indexGame,count)]];audioSfx(SFX_CLICK);beginLaunch(e,1);
 }else if(focus==1){
  int app=mod(indexGame,8);detail=0;
  if(app==4){
   fromShulker=1;focus=2;aim(2);settingsPage=5;settingsRow=0;setting=rowOption();readBrightness();
  }else if(app==0)openNews();
  else{launchSystemApp(app);if(app==6)loadProfile();}
 }
 else if(focus==2){
  audioSfx(SFX_CLICK);
  if(settingsPage==5){consoleChoose();return;}
  if(setting==34){openDevices();return;}
  if(setting==35){guide=1;return;}
  if(setting==26){renameCat();return;}if(setting==23){pickSkin();return;}changeSetting(1);
  if(setting==6&&soundOn)audioSfx(SFX_CLICK);
 }
 else if(focus==4)navigate(1);
 else if(focus==3){
  int j=mod(indexGame,4);
  if(!j)launchSystemApp(2);
  else{album=j-1;dirty=1;audioSfx(SFX_TOGGLE);}
 }
 else if(focus==5)launchPower(mod(indexGame,3));
 else if(focus==6){audioSfx(SFX_CLICK);musicOn^=1;audioApply();dirty=1;}
}
static bool freeLookAtCat(void){
 return !autoAim&&!opened&&zoom<.02f&&!quick&&!locked&&!travelling&&!contextEntry&&!preview;
}
static void tick(float dt,float rx,float ry){
 if(!opened&&!guide&&(rx||ry)){autoAim=false;goalY=wrap(goalY-(sensitivity*.022f)*rx*dt);goalP=clamp(goalP+ry*sensitivity*.0165f*dt,-1.45f,1.45f);}
 if(helpTime>0)helpTime-=dt;
 if(!opened&&(rx||ry))helpTime=2;
 if(launchEntry)launchAge+=dt;
 if(unlockFade>0)unlockFade=fmaxf(0,unlockFade-dt*animationPct/110.f);
 atmosphere(dt);playerTick(dt);
 if(toastAge>0)toastAge-=dt;
 float motion=dt*animationPct*.01f;
 transition=fminf(1,transition+motion*9);
 if(travelling)mapAge+=motion;
 if(travelling)pinX+=(destination-pinX)*(1-expf(-motion*18));
 if(pageTurn>0)pageTurn=fmaxf(0,pageTurn-motion*4);
 seconds+=dt;msg-=dt;if(noticeTime>0)noticeTime-=dt;float f=1-expf(-(autoAim?motion*14:dt*28));
 yaw=wrap(yaw+wrap(goalY-yaw)*f);pitch+=(goalP-pitch)*f;
 if(!autoAim&&!opened){
  sel=-1;
  if(lookingAtBed())sel=5;
  else{
   float best=1;
   for(int j=0;j<9;j++){
    if(j==5)continue;
    float x=wrap(yaw-yAngle(j))/(j==0?.24f:.107f),y=(pitch-pAngle(j))/.14f;
    float d=x*x+y*y;
    if(d<best){best=d;sel=j;}
   }
  }
 }
 updateAttention(dt,freeLookAtCat());
 zoom=clamp(zoom+(opened?1.7f:-2)*motion,0,1);dark+=((night==2?clockDark:night)-dark)*(1-expf(-dt*1.6f));
 rain+=((weather==2?shower:weather!=0)-rain)*(1-expf(-dt*(weather==2?.4f:1.6f)));slide+=(indexGame-slide)*f;
 discOffset*=1-f;
}
// The opaque wall surrounds a 4x3 opening. Bound exterior fragments in screen space.
static int windowClip(void){
 float x0=1280,x1=0,y0=720,y1=0;
 // Reject a window completely behind the near plane, including oblique views.
 if(view((P){0,2.5f,-4,0,0}).z+2.02f*fabsf(sy*cp)+1.52f*fabsf(sp)<.06f)return 0;
 for(int i=0;i<4;i++){
  P pt=view((P){i&1?2.02f:-2.02f,i&2?4.02f:.98f,-4,0,0});
  if(pt.z<.1f){glScissor(0,0,1280,720);return 1;}
  P q=proj(pt);x0=fminf(x0,2*q.x);x1=fmaxf(x1,2*q.x);
  y0=fminf(y0,2*q.y);y1=fmaxf(y1,2*q.y);
 }
 int l=clamp(x0-2,0,1280),r=clamp(x1+3,0,1280);
 int t=clamp(y0-2,0,720),b=clamp(y1+3,0,720);
 if(r<=l||b<=t)return 0;
 glScissor(l,720-b,r-l,b-t);return 1;
}
static Vec mixColor(Vec a,Vec b,float t){return (Vec){a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.z+(b.z-a.z)*t};}
static void drawClouds(float dusk){

 Vec color=mixColor((Vec){1,1,1},(Vec){.23f,.27f,.43f},dark);
 color=mixColor(color,(Vec){1,.77f,.65f},dusk*.86f);
 color=mixColor(color,mixColor((Vec){.61f,.66f,.73f},(Vec){.17f,.19f,.28f},dark),rain*.92f);
 float shift=fmodf(seconds*.45f,CLOUD_PERIOD);
 glUniform1f(uCloudPass,1.f);
 glUniform2f(uCloudAnim,shift,CLOUD_BASE_Y);
 glUniform4f(uCloudTint,color.x,color.y,color.z,1.f);
 // The window restricts the visible span to less than 80 blocks on either side.
 int first=mod((int)floorf(-shift/16)-5,32);
 for(int left=11;left;first=0){
  int n=left<32-first?left:32-first;
  glDrawArrays(GL_TRIANGLES,COUNT*4+30+cloudOffsets[first],cloudOffsets[first+n]-cloudOffsets[first]);
  left-=n;
 }
 glUniform1f(uCloudPass,0.f);
}
static void draw(void){
 rainAudio();clockTexture(sysStatus.clock);
 if(opened&&zoom>=1&&!launchEntry&&(focus!=4||bookPage==2)){if((focus==0||focus==4)&&!doneGames)gamePage();else if(focus==8&&!doneHB)scanPage();prefetch();}
 float a=zoom*zoom*(3-2*zoom),p=pitch+a*(focus==0?.16f:focus==1?.365f:focus==8?.25f:.06f);
 cam=(Vec){target[focus].x*.31f*a,1.62f,.65f+(target[focus].z-.65f)*.31f*a};
 if(focus==7){cam.x=-1.24f*a;cam.y+=.74f*a;cam.z=.65f*(1-.425f*a);p=pitch-.055f*a;}
 float direction=yaw;
 if(preview){
  int room=setting==21||setting==23;
  cam=room?(Vec){.53f,1.28f,.53f}:(Vec){0,1.62f,.65f};
  direction=room?-2.35619449f:0;p=room?-.048f:.11f;
  if(setting==26){cam=(Vec){1,1.55f,1.35f};direction=-PI;p=-.24f;}
 }
 if(locked||unlockFade>0){
  float blend=locked?1.f:ease(unlockFade);
  cam.x*=1-blend;
  cam.y+=(2.19f-cam.y)*blend;
  cam.z+=(-3.22f-cam.z)*blend;
  direction=wrap(direction)*(1-blend);
  p+=(.045f-p)*blend;
 }
 cy=cosf(direction);sy=sinf(direction);cp=cosf(p);sp=sinf(p);

 float dusk=4*dark*(1-dark)*(1-rain);


 glClearColor((132-112*dark+144*dusk-26*rain*(1-dark))/255,
  (198-164*dark+16*dusk-66*rain*(1-dark))/255,
  (250-177*dark-46*dusk-96*rain*(1-dark))/255,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);glUseProgram(program);glUniform2f(uStorm,flash,sceneEffects?1.f+fmodf(seconds,256.f):0.f);sceneLighting(dark,rain,dusk);
 float sunAngle=clamp(((night==2?localHour:12)-6)/12.f,0,1)*PI;
 int season=seasons?((calendarMonth%12)/3+3)%4:0;
 glUniform4f(dayBeam,.82f*cosf(sunAngle),.22f+.63f*sinf(sunAngle),
             sceneEffects?(1-dark)*(1-rain):0,season);
 glUniform3f(uCam,cam.x,cam.y,cam.z);glUniform4f(uAngle,cy,sy,cp,sp);
 float lid=locked?0:ease(zoom*1.75f);
 glUniform4f(uFx,focus==0?1:focus==8?2:0,cosf(lid*PI*.5f),sinf(lid*PI*.5f),focus==1?lid:0);
 glUniform4f(uAnim,(int)(seconds*10)%8,(int)(seconds*2)%4,(int)(seconds*2)%3,.95f+.07f*sinf(seconds*6)+.04f*sinf(seconds*13));
 Rect t=uv[ART+album];glUniform4f(uArt,t.x,t.y,t.w,t.h);glUniform1f(uLight,dark);glUniform1f(uFilter,smoothing);
 glBindBuffer(GL_ARRAY_BUFFER,mesh);glEnableVertexAttribArray(3);
 glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Compact),0);
 glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(Compact),(void*)12);
 glVertexAttribPointer(2,4,GL_UNSIGNED_SHORT,GL_FALSE,sizeof(Compact),(void*)20);
 glVertexAttribPointer(3,4,GL_UNSIGNED_BYTE,GL_FALSE,sizeof(Compact),(void*)28);
 glEnableVertexAttribArray(4);glVertexAttribPointer(4,4,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(Compact),(void*)32);
 // Use the full mesh for steep views or a camera still turning during zoom.
 int sector=mod((int)floorf(yaw*(8/PI)+.5f),16);
 if((focus==7&&a>0)||fabsf(p)>.6f||(a>0&&fabsf(wrap(yaw-yAngle(focus)))>.55f))sector=16;
 int k=zoom==0?sel:focus;
 if((zoom==0||zoom==1)&&k!=7&&k!=5&&k>=0&&k<9&&fabsf(wrap(yaw-yAngle(k)))<.00001f&&fabsf(pitch-pAngle(k))<.00001f)
  sector=17+k+(zoom==1?9:0);
 if(preview||locked||unlockFade>0)sector=16;
 unsigned offset=ranges[sector][0],inside=ranges[sector][2],outside=ranges[sector][1]-inside;
 P frame=view((P){-2.96f,2.5f,0,0,0});
 if(frame.z>-.73f&&fabsf(frame.x)<frame.z*1.01f+1.1f&&fabsf(frame.y)<frame.z*.57f+.92f)glDrawArrays(GL_TRIANGLES,COUNT*4,30);
 glDrawElements(GL_TRIANGLES,inside,GL_UNSIGNED_SHORT,(void*)(uintptr_t)offset);
 drawWild(RUNNER);
 if(standMode&&cosf(direction+2.21f)>.18f)drawWild(STAND);
 // The lit torch outline uses inward-facing quads.
 glEnable(GL_CULL_FACE);
 if(joyL)drawWild(LEFT1);else drawWild(LEFT0);
 if(joyR)drawWild(RIGHT1);else drawWild(RIGHT0);
 glDisable(GL_CULL_FACE);
 int clip=windowClip();
 if(clip){
  glEnable(GL_SCISSOR_TEST);

  if(region==1)drawWild(TAIGA);else if(region==2)drawWild(DESERT);
  else{
   if(outside)glDrawElements(GL_TRIANGLES,outside,GL_UNSIGNED_SHORT,(void*)(uintptr_t)(offset+2*inside));
   drawWild(GROVE);
  }
  drawClouds(dusk);
  glUseProgram(skyProgram);
  glUniform4f(skyAngle,cy,sy,cp,sp);glUniform1f(skyNight,dark);glUniform2f(skyWeather,rain,dusk);
  skyUniforms();
  glDepthMask(GL_FALSE);glDrawArrays(GL_TRIANGLES,COUNT*4+30,3);glDepthMask(GL_TRUE);
  glUseProgram(program);
  glDisable(GL_SCISSOR_TEST);
 }
 {
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
 if(!locked)glDrawElements(GL_TRIANGLES,72,GL_UNSIGNED_SHORT,(void*)(SECTOR_BYTES-144));
 glDepthMask(GL_TRUE);glDisable(GL_BLEND);}
 bedCat(freeLookAtCat());
 hud(a,clip);
 if(libraryMenu&&!locked)drawLibraryMenu();
 if(quick)drawQuick();
 else if(!opened&&!locked&&noticeTime>0)label(notice,445,1,rgb(255,215,120));
 if(contextEntry)drawContext();
 if(!locked&&unlockFade<=0){if(guide)drawGuide();else if(devices)drawDevices();}
 transitionUI();
 if(!locked&&!travelling&&!launchEntry&&!guide&&!devices)toastDraw(quick);
 if((opacityPct<100||launchEntry)&&!locked&&!guide&&!devices){
  float fade=launchEntry?1-ease(launchAge/.22f):1;
  for(int j=uiStart;j<used;j++){
   U c=ui[j].color;
   int pct=(j>=bookStart&&j<bookEnd)?100:(ui[j].v>=512&&ui[j].v<=736&&opacityPct<75)?75:opacityPct;
   ui[j].color=(c&0xffffff)|(((U)((c>>24)*pct*fade/100))<<24);
  }
 }
 if(launchEntry&&!locked)drawLaunch();
 if(menusReady&&(locked||unlockFade>0))drawLock();
#ifdef __SWITCH__
 if(closeState&&!locked){
  rectangle(0,0,1280,720,rgba(200,0,0,0));
  enderFrame(230,212,820,280,4,true);
  label(closeState==CloseWaiting?tr("Закрытие игры..."):tr("Закрыть текущую игру?"),262,0,menuInk(true));
  if(closeState==ClosePrompt){
   label(tr("Несохранённый прогресс будет потерян"),320,0,~0u);
   hintStrip(nextTitle?tr("A  Закрыть и запустить выбранную игру     B  Отмена"):tr("A  Закрыть игру     B  Отмена"),408);
  }
 }
#endif
 if(stats&&!locked){
 static const unsigned short digits[]={31599,11415,29671,29647,23497,31183,31215,29257,31727,31695};
 rectangle(14,12,98,36,rgb(20,20,28));
 int values[]={fps/10%10,fps%10};
 rectangle(14,48,98,3,smoothing?rgb(92,202,255):rgb(200,165,90));
 for(int i=0;i<5;i++){int bits=i<2?digits[values[i]]:(int[]){0b111100110100100,0b111101111100100,31183}[i-2];
 for(int j=0;j<15;j++)if(bits&(1<<(14-j)))rectangle(21+i*17+(i>1?5:0)+j%3*4,20+j/3*4,4,4,i<2?rgb(140,255,90):~0u);}
 }
 flushUI();
}
#ifdef __SWITCH__
static void stage(const char*s){
 static int checked;
 if(!checked){
  struct stat st;checked=1;
  if(!stat("sdmc:/MineNX-boot.log",&st)&&st.st_size>262144){
   remove("sdmc:/MineNX-boot.old.log");
   rename("sdmc:/MineNX-boot.log","sdmc:/MineNX-boot.old.log");
  }
 }
 FILE*f=fopen("sdmc:/MineNX-boot.log","a");if(f){fprintf(f,"%s\n",s);fclose(f);}}
#include <malloc.h>
static void memorySample(void){
 if(!trace)return;
 struct mallinfo m=mallinfo();
 char line[160];snprintf(line,sizeof line,"allocator active %zu KiB, arena %zu KiB, loader override %llu KiB",
 m.uordblks/1024,m.arena/1024,(unsigned long long)(envHasHeapOverride()?envGetHeapOverrideSize()/1024:0));
 stage(line);
}
static float stick(int v){float n=v/32768.f;return fabsf(n)<.18f?0:copysignf((fabsf(n)-.18f)/.82f,n);}
int main(void){
 readStartup();locked=startLocked;
 readSystemLocale();
 padConfigureInput(8,HidNpadStyleSet_NpadStandard);
 PadState pad;padInitializeDefault(&pad);
 padUpdate(&pad);trace=!!(padGetButtons(&pad)&HidNpadButton_Y);
 stage("1.0.0 main");
 if(!initDisplay()){bootLog("EGL failed",eglGetError(),false);finishDisplay();return 1;}
 stage("EGL ready");
 if(!initGL()){
 stage("GPU init failed");stage(error);finishDisplay();
 return 1;}
 stage("GPU ready");
 draw();if(!eglSwapBuffers(display,surface)){bootLog("Swap failed",eglGetError(),false);finishDisplay();return 1;}
 stage("First frame");library();natureInit();catInit();accountsStart();systemStart();systemPoll();beginServices();stage("Font loaded");
 stage(accountStarted?"Account ready":"Account unavailable");
 stage((psmStarted)?"Status services ready":"Status services partial");
 if(!trace){cleanupPending();optionsLoad();}
 if(!trace&&!tourSeen)guide=1;
 if(recoveringSettings)stage("Recovered settings from backup");
 if(suspended)lastTitle=suspended;
 systemPoll();
 featuresInit();wardrobeInit();loadProfile();
 if(startLocked){lockScreen();audioPaused=1;}
 audioInit();
 stage(audioReady?"Audio ready":"Audio unavailable");
 appletHook(&appletCookie,appletHookCb,NULL);
 stage("Menu ready");memorySample();int frames=0;float elapsed=0;
 u64 prev=armGetSystemTick();float servicesAt=0,statusAt=0;NavState nav={0};
 while(appletMainLoop()){
  u64 now=armGetSystemTick();float real=(float)(now-prev)/armGetSystemTickFreq();float dt=clamp(real,.001f,.1f);prev=now;
  if(trace){
   static int sample,late;static float worst;
   if(real>.020f)late++;
   if(real>worst)worst=real;
   if(++sample==3600){
    char timing[100];snprintf(timing,sizeof timing,"3600 frames, over 20 ms %d, max %.2f ms",late,1000*worst);
    stage(timing);memorySample();sample=late=0;worst=0;
   }
  }
  elapsed+=real;frames++;if(elapsed>=.6f){fps=(int)clamp(frames/elapsed+.5f,0,99);elapsed=0;frames=0;}
  if(pulseEnd&&now>=pulseEnd)stopPulse();
  rememberCarousel();
  pollHome();if(quitRequested)break;
  if(away&&!wakeRequest){
   svcSleepThread(33000000);continue;
  }
  pollSkin(0);musicPoll();padUpdate(&pad);u64 down=padGetButtonsDown(&pad),held=padGetButtons(&pad);
  bool hadInput=held||down;
  if(wakeRequest){closeDevices();away=false;musicOpen=0;quick=0;contextEntry=NULL;libraryMenu=0;travelling=0;wakeRequest=0;lockScreen();systemPoll();}
  if(locked){
   if(!held)readyUnlock=1;
   if(readyUnlock&&down){opened=false;grid=0;preview=0;newsOpen=0;libraryMenu=0;zoom=0;aim(0);locked=0;unlockFade=1;audioResume();audioSfx(SFX_ORB);helpTime=3;}
   down=held=0;
  }
  if(!locked&&unlockFade<=0&&guide){
   if(down&HidNpadButton_B)guide=0;
   else if(down&HidNpadButton_L)guide=guide>1?guide-1:1;
   else if(down&(HidNpadButton_A|HidNpadButton_R))guide=guide==3?0:guide+1;
   if(!opened&&guide)aim((int[]){0,0,2,6}[guide]);
   if(!guide){if(!opened)aim(0);tourSeen=dirty=1;if(!trace)save();}
   down=held=0;
  }
  if(down)helpTime=3;
  if(closeState==CloseDone&&!locked){
   closeState=CloseIdle;
   if(nextTitle&&!suspended)launchGameId(nextTitle);
   else showNotice(tr("Игра закрыта"));
   if(quitRequested)break;
   down=held=0;
  }
  if(closeState&&!locked){
   if(closeState==ClosePrompt){
    if(down&HidNpadButton_B)closeState=CloseIdle;
    else if(down&HidNpadButton_A){
     if(suspended==closeTarget&&homeCommand(3,0)){
      closeState=CloseWaiting;closeDeadline=now+armGetSystemTickFreq()*15;
     }else closeState=CloseIdle;
    }
   }else if(closeState==CloseWaiting&&now>=closeDeadline){
    closeState=CloseIdle;showNotice(tr("Нет подтверждения закрытия от CardsNX"));
   }
   down=held=0;
  }else if(suspended && (!opened || selectedGameRunning()) &&
           !locked && !quick && !travelling && !launchEntry && !contextEntry &&
           !libraryMenu && unlockFade<=0 && (down&HidNpadButton_X)){
   promptClose(0);down=held=0;
  }
  if(launchEntry){
   if(down&HidNpadButton_B)launchEntry=NULL;
   else if(launchAge>=.5f){
    Entry*e=launchEntry;launchEntry=NULL;
    if(launchHB)launchNro(e->path);else launchGameId(e->id);
   }
   down=held=0;
  }
  static int wasConnected=-1;static float pollPad=-1;
  if(seconds>=pollPad){pollPad=seconds+.5f;
  u32 bits=hidGetNpadDeviceType(HidNpadIdType_Handheld);
  for(int j=0;j<8;j++)bits|=hidGetNpadDeviceType((HidNpadIdType)j);
  joyL=!!(bits&(HidDeviceTypeBits_HandheldLeft|HidDeviceTypeBits_JoyLeft));
  joyR=!!(bits&(HidDeviceTypeBits_HandheldRight|HidDeviceTypeBits_JoyRight));
  int connected=pad.active_id_mask|(pad.active_handheld?256:0);
  for(int n=1;n<8;n++)if(hidGetNpadStyleSet((HidNpadIdType)n))connected|=1<<n;
  if(wasConnected>=0&&(connected&~wasConnected))toast(tr("Контроллер подключён"),SWORD_ITEM);
  wasConnected=connected;pollDevices(pad.active_handheld);}
  int mapModal=travelling;
  HidAnalogStickState left=padGetStickPos(&pad,0),right=padGetStickPos(&pad,1);
  int context=locked||unlockFade>0||launchEntry?50:travelling?40:musicOpen?60+musicTab:libraryMenu?32:quick?30:contextEntry?31:grid?20:opened?1+focus:0;
  int dx=!!(held&HidNpadButton_Right)-!!(held&HidNpadButton_Left);
  int dy=!!(held&HidNpadButton_Down)-!!(held&HidNpadButton_Up);
  int shoulder=!!(down&HidNpadButton_R)-!!(down&HidNpadButton_L);
  if(context==0||context==1||context==2||context==4||context==6||context==5||context==7||context==9||context==40){
   int side=!!(held&HidNpadButton_R)-!!(held&HidNpadButton_L);
   if(side){dx=side;dy=0;}
  }
  int slider=opened&&focus==2&&(setting==8||setting==10||setting==12||setting==24||setting==25);
  NavPulse pulse=menuPulse(&nav,context,dx,dy,left.x,left.y,dt,slider||(quick&&row<2));
  if(devices||guide){
   if(devices&&!locked)deviceInput(down,pulse.y);
   down=held=0;shoulder=0;pulse=(NavPulse){0};right=(HidAnalogStickState){0};
  }
  if(newsOpen&&!locked&&!launchEntry){
   if(down&HidNpadButton_B)newsOpen=0;
   else if(pulse.x)newsStep(pulse.x);
   else if(pulse.y)newsScroll=clamp(newsScroll+pulse.y,0,newsLines>9?newsLines-9:0);
   pulse=(NavPulse){0};down=held=0;shoulder=0;
  }
  if(travelling){
   int dir=pulse.x;
   if(down&HidNpadButton_B)closeMap(0);
   else if(down&HidNpadButton_A)closeMap(1);
   else if(dir)mapStep(dir);
  }else if(!opened&&!locked&&!quick&&!launchEntry&&zoom<.02f&&unlockFade<.1f&&
    (((down&HidNpadButton_Y)&&sel==5)||((down&HidNpadButton_A)&&lookingAtMap()))){
   openMap();mapModal=1;
  }
  if(mapModal)down=held=0;
  if(!opened&&!locked&&!quick&&!launchEntry&&zoom<.02f&&unlockFade<.1f&&(down&HidNpadButton_Y)){
   if(sel==3){album=mod(album+1,3);toast(tr(artNames[album]),PAINTING_ITEM);}
   else if(sel==0){plant=mod(plant+1,9);applyPlants();toast(tr(plants[plant]),WOOD_ITEM);}
   if(sel==3||sel==0){audioSfx(SFX_TOGGLE);dirty=1;down&=~HidNpadButton_Y;}
  }
  if(libraryMenu&&!locked){
   if(down&(HidNpadButton_B|HidNpadButton_X))libraryMenu=0;
   else if(pulse.y)libraryRow=mod(libraryRow+pulse.y,6);
   else if(libraryRow==5&&pulse.x)folderChoice=mod(folderChoice+pulse.x,5);
   else if(libraryRow==5&&folderChoice&&count&&(down&HidNpadButton_Y)){
    unsigned *bits=membership(entries[list[mod(indexGame,count)]].id,1);
    if(bits){*bits^=1u<<(folderChoice-1);dirty=1;rebuild(1);audioSfx(SFX_CLICK);}
   }
   else if(down&HidNpadButton_A)applyLibraryOption();
   down=held=0;pulse=(NavPulse){0};shoulder=0;
  }else if(opened&&focus==0&&!launchEntry&&!contextEntry&&!locked&&(down&(HidNpadButton_X|HidNpadButton_Y))){
   libraryMenu=1;folderChoice=collection;libraryRow=0;detail=0;clearNotice();
   down=held=0;pulse=(NavPulse){0};shoulder=0;
  }
  if((down&HidNpadButton_ZL)&&!launchEntry){
   clearNotice();row=0;
   if(contextEntry)contextEntry=NULL;
   else if(opened&&focus==0&&count)contextEntry=&entries[list[mod(indexGame,count)]];
   else if(opened&&focus==6&&!musicOpen&&!locked){musicOpenMenu();down&=~HidNpadButton_ZL;}
   else if(!opened&&zoom<.02f){
    quick=!quick;
    if(quick)readBrightness();
   }
   audioSfx(SFX_CLICK);
  }
  preview=opened&&focus==2&&settingsPage==4&&!locked&&(held&HidNpadButton_Y);
  int modal=guide||devices||libraryMenu||closeState||mapModal||preview||quick||contextEntry||musicOpen||locked||unlockFade>0;
  if(musicOpen&&!locked&&unlockFade<=0){
   musicInput(down,pulse.y,shoulder);
  }else if(quick||contextEntry){
   int v=pulse.y;
   int h=pulse.x;
   if(v||h){clearNotice();audioSfx(SFX_CLICK);}
   if(down&HidNpadButton_B){quick=0;contextEntry=NULL;clearNotice();if(!trace)save();}
   else if(quick){
    row=mod(row+v,8);if(h)quickAdjust(h);
    if(down&HidNpadButton_A)quickChoose();
   }else{
    row=mod(row+(h?h:v),4);if(down&HidNpadButton_A)chooseContext();
   }
  }
  if(modal)down=held=0;
  if(!modal&&opened&&focus==6&&pulse.y){
   float next=clamp(songTime-pulse.y*10,0,songLength>1?songLength-1:songTime+10);
   if(music&&Mix_SetMusicPosition(next)==0)songTime=next;
   else showNotice(tr("Недоступно"));
   pulse.y=0;
  }
  if(opened&&focus==6&&(down&HidNpadButton_X)){
   if(folderCount>1)songChange(1,1);else showNotice(tr("Музыка на SD: /switch/MineNX/music"));
   down&=~HidNpadButton_X;
  }
  if(opened&&focus==6&&(down&HidNpadButton_Y)){playMode=(playMode+1)%3;audioSfx(SFX_CLICK);dirty=1;}
  if(modal){right=(HidAnalogStickState){0};pulse=(NavPulse){0};shoulder=0;}
  if(opened&&focus==2){
   if(shoulder)navigate(shoulder);
   else if(pulse.y)settingsMove(pulse.y);
   else if(pulse.x&&settingsPage==5){if(!settingsRow)consoleBrightness(pulse.x);}
   else if(pulse.x){changeSetting(pulse.x);if(pulse.first)audioSfx(SFX_TOGGLE);}
  }else if(grid){
   if(shoulder)moveGrid(0,0,shoulder);
   else if(pulse.x||pulse.y)moveGrid(pulse.x,pulse.y,0);
  }else if(opened&&(focus==5||focus==3||focus==0||focus==8||focus==1||focus==6)){
   if(pulse.x||pulse.y)navigate(pulse.x?pulse.x:pulse.y);
  }else if(pulse.x)navigate(pulse.x);
  if(down&HidNpadButton_B){
   if(detail){detail=0;audioSfx(SFX_CLICK);}
   else if(grid&&query[0]){query[0]=0;rebuild(1);}

   else if(opened&&focus==2&&fromShulker){
    if(!trace)save();
    if(!saveError||msg>0){focus=1;aim(1);fromShulker=0;slide=indexGame=4;count=8;clearNotice();}
    else{showNotice(tr("Ошибка записи на SD"));msg=3;}
   }
   else if(opened){int changed=dirty;if(!trace)save();if(!trace&&changed&&!saveError&&focus==2)toast(tr("Настройки сохранены"),TABLE_ITEM);if(!saveError||focus!=2||msg>0){audioSfx((focus==0||focus==1||focus==8)?SFX_CHEST_CLOSE:SFX_CLICK);opened=false;grid=0;}else msg=3;}
   else {audioSfx(SFX_CLICK);aim(0);}
  }
  else if(down&HidNpadButton_A){int wasOpen=opened;action();if(!wasOpen&&opened)tapFeedback(&pad);}
  if(opened&&(focus==1||focus==8)&&(down&HidNpadButton_X)){detail=!detail;audioSfx(SFX_CLICK);}

  if(quitRequested)break;
  tick(dt,stick(right.x),stick(right.y));
  int refresh=seconds-servicesAt>=2;updateServices(refresh);if(refresh)servicesAt=seconds;
  static int oldCharge=-1,oldBattery=-1;
  if(sysStatus.batteryOk){
   if(oldCharge==0&&sysStatus.charging)toast(tr("Зарядка подключена"),TABLE_ITEM);
   if(!sysStatus.charging&&sysStatus.battery<=15&&(oldBattery<0||oldBattery>15||oldCharge==1))toast(tr("Низкий заряд батареи"),BED_ITEM);
   oldCharge=sysStatus.charging;oldBattery=sysStatus.battery;
  }
  if(seconds-statusAt>=1.0f){systemPoll();statusAt=seconds;}
  static float idle;
  if(!eco||opened||quick||locked||guide||travelling||launchEntry||hadInput||abs(right.x)>9000||abs(right.y)>9000||abs(left.x)>9000||abs(left.y)>9000)idle=0;
  else idle+=dt;
  static int interval=1;
  int wanted=idle>60?2:1;
  if(wanted!=interval&&eglSwapInterval(display,wanted))interval=wanted;
  draw();if(!eglSwapBuffers(display,surface))break;
 }
 closeDevices();if(audioControl==1)audctlExit();
 stopPulse();
 if(musicNetAlive){atomic_store(&musicCancel,1);pthread_join(musicNetThread,NULL);musicNetAlive=0;}
 memorySample();pollSkin(1);stopIcons();if(pdmState==1)pdmqryExit();endScan();if(!trace)save();appletUnhook(&appletCookie);audioStop();endServices();systemStop();accountsStop();if(nsOK)nsExit();glDeleteBuffers(1,&catBuffer);glDeleteProgram(skyProgram);glDeleteProgram(program);glDeleteProgram(overlay);glDeleteTextures(1,&image);
 GLuint buffers[]={mesh,indices,stream};glDeleteBuffers(3,buffers);finishDisplay();return 0;
}
#else
static U buf[1280*720];
static void snapshot(char *name){
 draw();glReadPixels(0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,buf);if(glGetError())abort();FILE *out=fopen(name,"wb");fwrite(buf,sizeof buf,1,out);fclose(out);}
static void capture(char *name){for(int i=0;i<60;i++)tick(1.f/60,0,0);snapshot(name);}
int main(void){
 FILE *in=fopen("scene.bin","rb");fread(world,sizeof world,1,in);fclose(in);
 in=fopen("pixels.bin","rb");fread(raw,1,sizeof raw,in);fclose(in);
 if(!initDisplay()){fprintf(stderr,"Display error %x\n",eglGetError());return 1;}
 if(!initGL()){fprintf(stderr,"GL init error %x %s\n",glGetError(),error);return 1;}
 fprintf(stderr,"%s\n",glGetString(GL_RENDERER));library();natureInit();catInit();featuresInit();wardrobeInit();audioInit();systemStart();
 if(getenv("MUSIC")){
  if(getenv("MUSIC_RU"))languageChoice=1;
  FILE*f=fopen(getenv("MUSIC"),"rb");
  if(f){
   static char json[131072];size_t n=fread(json,1,sizeof json-1,f);fclose(f);json[n]=0;
   onlineCount=musicParseTracks(json,onlineResults,MUSIC_SEARCH_LIMIT);
  }
  if(!onlineCount){
   strcpy(onlineResults[0].title,"Последний герой Кино микс (Last hero)");
   strcpy(onlineResults[0].artist,"UletarnO");strcpy(onlineResults[0].license,"by-nc-nd");
   onlineResults[0].durationMs=211000;onlineCount=1;
  }
  night=weather=0;rain=dark=0;opened=0;zoom=0;helpTime=0;
  aim(6);action();musicOpen=1;musicTab=0;musicRow=1;
  capture("music_search.raw");
  musicSearchBusy=1;onlineCount=0;musicRow=0;capture("music_loading.raw");
  musicSearchBusy=0;onlineCount=3;onlineResults[1]=onlineResults[0];strcpy(onlineResults[1].title,"Перемен Кино микс (Change)");
  onlineResults[2]=onlineResults[0];strcpy(onlineResults[2].title,"Мама (Кино Instr.)");
  strcpy(musicPlaylistDirs[0],"Downloads");strcpy(musicPlaylistDirs[1],"Рок");strcpy(musicPlaylistDirs[2],"Для машины");
  musicPlaylistDirCount=3;musicTab=1;musicRow=1;capture("music_playlists.raw");
  musicDownloadBusy=1;atomic_store(&musicProgressBytes,1900000);atomic_store(&musicProgressTotal,3959609);
  musicTab=0;musicRow=1;capture("music_progress.raw");musicDownloadBusy=0;
  finishDisplay();return 0;
 }
 aim(0);night=weather=0;capture("home.raw");helpTime=0;snapshot("hotbar.raw");
 aim(7);helpTime=0;capture("fireplace.raw");action();capture("watch.raw");opened=false;zoom=0;aim(0);
 climate(19,30,0);night=2;dark=clockDark;capture("sunset.raw");
 night=0;weather=1;rain=1;dark=0;capture("rain.raw");
 night=weather=2;aim(2);action();settingsMove(-1);capture("climate.raw");
 navigate(1);if(setting!=11)abort();
 opened=false;zoom=0;night=weather=0;rain=dark=0;
 aim(2);action();settingsPage=2;settingsRow=2;setting=8;settingsMove(1);if(setting!=10)abort();capture("settings_audio.raw");opened=false;zoom=0;
 aim(3);action();capture("album.raw");opened=false;zoom=0;
 aim(4);action();navigate(-1);capture("info.raw");opened=false;zoom=0;
 aim(5);capture("awake.raw");capture("awake.raw");attention=0;snapshot("asleep.raw");action();capture("power.raw");opened=false;zoom=0;
 aim(1);capture("ready.raw");action();navigate(2);
 for(int i=0;i<17;i++)tick(1.f/60,0,0);
 snapshot("flight.raw");capture("system.raw");detail=1;capture("system_detail.raw");
 opened=false;detail=0;night=1;aim(0);capture("grove.raw");capture("grove.raw");
 if(getenv("PREVIEW")){
  night=0;opened=false;aim(1);capture("ready.raw");capture("ready.raw");
 for(int i=0;i<56;i++){
  if(i==5)action();
  if(i==23)navigate(1);
  if(i==37)opened=false;
  for(int k=0;k<3;k++)tick(1.f/60,0,0);
  char file[32];snprintf(file,sizeof file,"frames/%02d.raw",i);snapshot(file);
  }
 }
 if(getenv("SKY")){
  shown=0;opened=0;detail=0;menusReady=0;focus=0;zoom=0;night=weather=0;rain=dark=0;
  yaw=goalY=0;pitch=goalP=.18f;
  snapshot("sky_a.raw");
  for(int i=0;i<120;i++)tick(1.f/60,0,0);
  snapshot("sky_b.raw");
 }
 finishDisplay();return 0;
}
#endif
