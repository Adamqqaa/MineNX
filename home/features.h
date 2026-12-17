enum {BOOKIMG=NIMG+294,TOASTIMG,FACEIMG,DISCIMG};
static const char*colors[]={"Красный","Оранжевый","Жёлтый","Лаймовый","Зелёный","Бирюзовый","Голубой","Синий","Фиолетовый","Пурпурный","Розовый","Белый","Светло-серый","Серый","Чёрный","Коричневый"};
static const char*cats[]={"Рыжий","Чёрный","Смокинг","Британский","Трёхцветный","Джелли","Персидский","Рэгдолл","Сиамский","Полосатый","Белый"};
static const char*woods[]={"Вишня","Дуб","Берёза","Ель","Тёмный дуб","Мангровое"};
static const char*artNames[]={"Пейзаж","Ацтек","Албан"};

static const char*settingTabs[]={"Графика","Интерфейс","Звук","Комната","Мир"};
static const int tabKeys[5][6]={{0,1,2,9},{3,4,12,11,24,25},{6,7,8,10},{13,14,15,16,17,18},{19,20,21,22,23,26}};
static int settingsPage,settingsRow,bookPage;
static int rowCount(void){return (settingsPage==1||settingsPage>=3)?6:4;}
static int rowOption(void){return tabKeys[settingsPage][settingsRow];}
static const char *timesOfDay[]={"День","Ночь","Часы Switch"};
static const char *skies[]={"Ясно","Дождь","Переменная","Гроза"};
static float pageTurn,toastAge,launchAge;
static Entry*launchEntry;
static int launchHB,toastIcon,avatar;
static char nickname[40]="Профиль недоступен",toastText[96];
static void toast(const char*s,int icon){
 snprintf(toastText,sizeof toastText,"%s",s);toastIcon=icon;toastAge=3.1f;
}
static void toastDraw(void){
 if(toastAge<=0)return;
 float f=clamp(fminf(3.1f-toastAge,toastAge)*5,0,1);
 int x=1280-496*f;
 sprite(TOASTIMG,x,96,480,96);sprite(toastIcon,x+18,120,48,48);
 textAt("MineNX",x+84,112,rgb(255,230,60));textAt(toastText,x+84,147,~0u);
}
static void putImage(int id,int x,int y,int w,int h,const void*p){
 uv[id]=(Rect){x,y,w,h};glTexSubImage2D(GL_TEXTURE_2D,0,x,y,w,h,GL_RGBA,GL_UNSIGNED_BYTE,p);
}
static void skin(int i,const unsigned char*src,int choice){
 Rect r=uv[i];int w=r.w,h=r.h;
 glTexSubImage2D(GL_TEXTURE_2D,0,r.x,r.y,w,h,GL_RGBA,GL_UNSIGNED_BYTE,src+4*w*h*choice);
}
#include "itemviews.h"
static void styleRoom(int key){
 if(key==13||!key){
 #define BED(i) skin(i,SKIN##i,bedColor)
 BED(59);BED(60);BED(61);BED(62);BED(63);BED(64);BED(66);BED(67);BED(68);BED(69);
 modelIcon(BED_ITEM,10+bedColor);
 #undef BED
 }
 if(key==14||!key){
 modelIcon(BOX_ITEM,26+boxColor);
 skin(47,SKIN47,boxColor);skin(48,SKIN48,boxColor);skin(50,SKIN50,boxColor);skin(51,SKIN51,boxColor);
 }
 if(key==15||!key)glTexSubImage2D(GL_TEXTURE_2D,0,960,800,64,32,GL_RGBA,GL_UNSIGNED_BYTE,CATS+catStyle*8192);
 if(key==16||!key){skin(7,WOODS,wood);modelIcon(WOOD_ITEM,4+wood);}
}
static void featuresInit(void){
#ifndef __SWITCH__
 FILE*f=fopen("pack.bin","rb");if(!f||fread(pack,1,sizeof pack,f)!=sizeof pack)abort();fclose(f);
#endif
 // The 96x96 item icons occupy y=880, so keep the book page clear of them.
 putImage(BOOKIMG,800,736,146,182,PAGE);
 putImage(TOASTIMG,324,736,160,32,TOAST);
 for(int i=0;i<4;i++)putImage(DISCIMG+i,324+16*i,770,16,16,DISCS+1024*i);
 for(int i=0;i<2;i++)glTexSubImage2D(GL_TEXTURE_2D,0,16+200*i,984,200,20,GL_RGBA,GL_UNSIGNED_BYTE,BUTTONS+i*16000);
 itemInit();styleRoom(0);
}
static void loadProfile(void){
#ifdef __SWITCH__
 if(!accountStarted)return;
 AccountUid uid=selectedAccount;
 if(!accountUidIsValid(&uid)&&R_FAILED(accountGetLastOpenedUser(&uid)))return;
 AccountProfile profile;AccountProfileBase base;AccountUserData data;
 if(R_FAILED(accountGetProfile(&profile,uid)))return;
 if(R_SUCCEEDED(accountProfileGet(&profile,&data,&base)))snprintf(nickname,sizeof nickname,"%.32s",base.nickname);
 u32 bytes=0;
 if(R_SUCCEEDED(accountProfileGetImageSize(&profile,&bytes))&&bytes&&bytes<=262144){
  unsigned char*buf=malloc(bytes);
  if(buf&&R_SUCCEEDED(accountProfileLoadImage(&profile,buf,bytes,&bytes))){
   int w,h,n;U*pix=(U*)stbi_load_from_memory(buf,bytes,&w,&h,&n,4);
   if(pix){
    static U icon[128*128];
    for(int y=0;y<128;y++)for(int x=0;x<128;x++)icon[y*128+x]=pix[(y*h/128)*w+x*w/128];
    putImage(FACEIMG,492,736,128,128,icon);avatar=1;stbi_image_free(pix);
   }
  }
  free(buf);
 }
 accountProfileClose(&profile);
#endif
}
static void bookLine(const char*s,int y){
 char str[160];snprintf(str,sizeof str,"%s",s);
 while(*str&&textWidth(str)>344){int k=strlen(str)-1;while(k>0&&(str[k]&192)==128)k--;str[k]=0;}
 label(str,y,0,rgb(80,51,36));
}
static void showBook(void){
 char b[128];int w=438;
 sprite(BOOKIMG,640-w/2,64,w,546);
 if(pageTurn>0){
  float t=1-pageTurn;
  int edge=447+(int)(380*t);
  rectangle(edge-7,94,12,470,rgba(45,105,63,34));
  rectangle(edge-3,94,5,470,rgba(190,246,217,163));
  rectangle(edge+2,94,3,470,rgba(110,154,109,66));
 }
 if(pageTurn<.36f){
 bookLine((const char*[]){"Профиль","Консоль","Статистика игр","О MineNX"}[bookPage],124);
 if(!bookPage){
  sprite(avatar?FACEIMG:PLAYER_ITEM,576,211,128,128);bookLine(nickname,378);
  bookLine("Nintendo Switch",437);
 }else if(bookPage==1){
  bookLine(sysStatus.clock,210);
  if(sysStatus.batteryOk)snprintf(b,sizeof b,"Заряд   %d%%",sysStatus.battery);else strcpy(b,"Заряд неизвестен");
  bookLine(b,274);bookLine(sysStatus.charging?"Подключено питание":"",325);
  bookLine("Nintendo Switch",380);
  bookLine(appMode()?"Полный режим":"Режим апплета",442);
 }else if(bookPage==2){
  int liked=0,played=0;uint64_t mins=0;
  for(int j=0;j<ng;j++){liked+=entries[j].liked;played+=entries[j].minutes>0;mins+=entries[j].minutes;}
  snprintf(b,sizeof b,"Установлено   %d",ng);bookLine(b,202);
  snprintf(b,sizeof b,"Избранное   %d",liked);bookLine(b,256);
  if(!doneGames||metadataCount<ng)snprintf(b,sizeof b,"Загрузка   %d / %d",metadataCount,ng);
  else if(!hasHistory)strcpy(b,"Нет данных о времени");
  else snprintf(b,sizeof b,"%llu ч %llu мин",(unsigned long long)(mins/60),(unsigned long long)(mins%60));
  bookLine(b,330);if(hasHistory){snprintf(b,sizeof b,"Играли в   %d",played);bookLine(b,394);}
  bookLine("Все пользователи",456);
 }else{
  bookLine("MineNX " MINENX_VERSION,222);bookLine("Homebrew",285);bookLine("1280 x 720",346);bookLine("Java Edition",410);
 }
 snprintf(b,sizeof b,"%d / 4",bookPage+1);bookLine(b,525);
 }
 hintLine("L / R  Листать     B  Назад",660);
}
static void changeSetting(int step){
 int i=setting,*v=options[i];if(i==23||i==26)return;
 if(i==24||i==25)*v=clamp(*v+step*5,i==24?50:30,limits[i]);
 else if(i==8||i==10||i==12)*v=clamp(*v+step*(i==12?5:1),i==12?25:0,i==12?200:100);
 else *v=mod(*v+step,limits[i]+1);
 if(i>=13&&i<=16)styleRoom(i);
 if(i==18)selectMusic();if(i==20)applyPlants();if(i==21){if(standMode==2&&!skinReady)standMode=step>0?0:1;applySkin();}
 dirty=1;audioApply();clearNotice();
}
static const char*choice(int i,char*b){
 int v=*options[i];
 switch(i){
 case 19:return places[v];case 20:return plants[v];case 21:return v==2?"Свой скин":v?"Стив":"Нет";case 23:return skinBusy?"Загрузка": "A  Ввести";
 case 0:return timesOfDay[v];case 9:return skies[v];
 case 11:return v?"Сетка":"Карусель";
 case 13:case 14:return colors[v];case 15:return cats[v];case 16:return woods[v];
 case 17:return artNames[v];case 18:return v>=4?"SD":tracks[v];
 case 26:return *catName?catName:"A  Ввести";
 case 24:case 25:case 8:case 10:case 12:snprintf(b,24,"%d%%",v);return b;
 default:return v?"Вкл.":"Выкл.";
 }
}
static void drawSettings(void){
 label("Настройки",42,0,~0u);
 const int icons[]={CLOCK_ICON,TABLE_ITEM,DISCIMG+track%4,BED_ITEM,WOOD_ITEM};
 rectangle(90,107,1100,64,rgba(175,12,10,14));
 for(int k=0;k<5;k++){
  int x=90+220*k;int active=k==settingsPage;
  int start=x+(221-textWidth(settingTabs[k])-47)/2;
  if(active){
   rectangle(x,107,221,61,rgba(53,255,255,255));
   rectangle(x,167,221,4,rgb(255,229,118));
  }
  sprite(icons[k],start,120,36,36);
  textAt(settingTabs[k],start+47,124,active?rgb(255,236,159):rgb(204,204,204));
 }
 for(int r=0;r<rowCount();r++){
  int i=tabKeys[settingsPage][r],y=(rowCount()==6?196:230)+r*(rowCount()==6?66:76);
  int on=i==setting,slider=i==8||i==10||i==12||i==24||i==25;
  char b[24];const char*val=choice(i,b);
  panel(on?200:0,200,20,3,3,250,y,780,60);
  if(slider){
   int low=i==12?25:i==24?50:i==25?30:0;
   int x=654+248*(*options[i]-low)/(limits[i]-low);
   rectangle(652,y+25,276,10,rgb(40,40,40));
   rectangle(654,y+27,x-642,6,rgb(135,213,74));
   panel(on?200:0,200,20,3,2,x,y+14,24,32);
  }
  if(settingsPage==3){
   int icon=i==13?BED_ITEM:i==14?BOX_ITEM:i==15?CAT_ITEM:i==16?WOOD_ITEM:i==17?PAINTING_ITEM:DISCIMG+track%4;

   sprite(icon,270,y+12,36,36);
  }
  textAt(keys[i],settingsPage==3?324:279,y+15,on?rgb(255,255,160):~0u);
  if(slider)textAt(val,1010-textWidth(val),y+15,~0u);
  else{
   textAt(val,i==26?1010-textWidth(val):866-textWidth(val)/2,y+15,~0u);
   if(on&&i!=23&&i!=26){textAt("<",731,y+15,rgb(255,255,160));textAt(">",984,y+15,rgb(255,255,160));}
  }
 }
 hintLine(saveError?"Ошибка записи на SD":settingsPage==4?"Y  Удерживать для просмотра     A  Выбрать     B  Сохранить":"L / R  Раздел      Вверх / вниз  Выбор      Влево / вправо  Изменить      B  Сохранить",652);
}
static void drawLaunch(void){
 if(!launchEntry)return;
 float t=clamp(launchAge/.48f,0,1),p=t*t*(3-2*t);
 int size=158+110*p,slot=slotOf(launchEntry);
 rectangle(0,0,1280,720,rgba(244*p,10,7,15));
 sprite(slot<0?hotItem(launchHB?8:0):NIMG+256+slot,640-size/2,330-size/2,size,size);
 if(t>.55f){label(launchEntry->name,500,0,~0u);sprite(BAR+2,458,574,364,10);quadPart(BAR+3,458,574,364,10,t);}
}
