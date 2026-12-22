enum {BOOKIMG=NIMG+294,TOASTIMG,FACEIMG,DISCIMG};
static const char*colors[]={"Красный","Оранжевый","Жёлтый","Лаймовый","Зелёный","Бирюзовый","Голубой","Синий","Фиолетовый","Пурпурный","Розовый","Белый","Светло-серый","Серый","Чёрный","Коричневый"};
static const char*cats[]={"Рыжий","Чёрный","Смокинг","Британский","Трёхцветный","Джелли","Персидский","Рэгдолл","Сиамский","Полосатый","Белый"};
static const char*woods[]={"Вишня","Дуб","Берёза","Ель","Тёмный дуб","Мангровое"};
static const char*artNames[]={"Пейзаж","Ацтек","Албан"};

static const char*settingTabs[]={"Графика","Интерфейс","Звук","Комната","Мир","Консоль","MineNX"};
// IDs index the persisted options array. Only their display order changes here.
enum { GRAPHICS_TAB, INTERFACE_TAB, SOUND_TAB, ROOM_TAB, WORLD_TAB, CONSOLE_TAB, MINENX_TAB, VISIBLE_ROWS=6 };
static const int tabKeys[7][10]={
 [GRAPHICS_TAB]={2,28,4,33,-1},
 [INTERFACE_TAB]={27,3,11,24,25,-1},
 [SOUND_TAB]={6,7,8,10,22,18,34,-1},
 [ROOM_TAB]={16,13,14,17,20,15,26,21,23,-1},
 [WORLD_TAB]={19,0,9,1,-1},
 [CONSOLE_TAB]={-1},
 [MINENX_TAB]={30,12,29,35,-1}
};
static int settingsPage,settingsRow,bookPage;
static int rowCount(void){
 if(settingsPage==CONSOLE_TAB)return 6;
 int n=0;while(tabKeys[settingsPage][n]>=0)n++;
 return n;
}
static int firstSettingRow(void){
 int last=rowCount()-VISIBLE_ROWS;
 return last>0?(int)clamp(settingsRow-3,0,last):0;
}
static int canPreview(void){return settingsPage==WORLD_TAB||settingsPage==ROOM_TAB;}
static int rowOption(void){return settingsPage==CONSOLE_TAB?-1:tabKeys[settingsPage][settingsRow];}
static const char *timesOfDay[]={"День","Ночь","Часы Switch"};
static const char *skies[]={"Ясно","Дождь","Переменная","Гроза"};
static float pageTurn,toastAge,launchAge;
static Entry*launchEntry;
static int launchHB,toastIcon,avatar;
static char nickname[40]="Профиль недоступен",toastText[96];
static void toast(const char*s,int icon){
 snprintf(toastText,sizeof toastText,"%s",s);toastIcon=icon;toastAge=3.1f;
}
static void toastDraw(bool quickMenu){
 if(toastAge<=0)return;
 float f=clamp(fminf(3.1f-toastAge,toastAge)*5,0,1);
 f=f*f*(3-2*f);
 int textSize=textWidth(toastText),width=clamp(textSize+110,310,600);
 int x=quickMenu?-width-6+(width+26)*f:1286-(width+26)*f;
 enderFrame(x,14,width,82,2,false);
 enderSlot(x+19,31,48,true);
 sprite(toastIcon,x+19,31,48,48);
 textAt("MineNX",x+86,23,menuAccent());
 const char *s=toastText;
 int pos=x+86;
 while(*s){
  int i=letter(&s);
  if(textSize>width-100&&pos+glyphWidth(i)+textWidth("...")>x+width-14){textAt("...",pos,55,~0u);break;}
  sprite(glyphImage(i),pos,55,FONT,FONT);pos+=glyphWidth(i);
 }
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

 for(int i=0;i<4;i++)putImage(DISCIMG+i,324+16*i,770,16,16,DISCS+1024*i);
 for(int i=0;i<2;i++)glTexSubImage2D(GL_TEXTURE_2D,0,16+200*i,984,200,20,GL_RGBA,GL_UNSIGNED_BYTE,BUTTONS+i*16000);
 itemInit();styleRoom(0);
}
static void loadProfile(void){
#ifdef __SWITCH__
 if(!accountStarted)return;
 avatar=0;snprintf(nickname,sizeof nickname,"%s",tr("Профиль недоступен"));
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
 // Negative V selects the ink-only glyph mask on parchment.
 int first=used;
 textAt(str,640-textWidth(str)/2,y,rgb(48,30,25));
 for(int j=first;j<used;j++)ui[j].v=-ui[j].v;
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
 bookLine((const char*[]){tr("Профиль"),tr("Консоль"),tr("Статистика игр"),tr("О MineNX")}[bookPage],124);
 if(!bookPage){
  sprite(avatar?FACEIMG:PLAYER_ITEM,576,211,128,128);bookLine(nickname,378);
  bookLine("Nintendo Switch",437);
 }else if(bookPage==1){
  bookLine(sysStatus.clock,210);
  if(sysStatus.batteryOk)snprintf(b,sizeof b,tr("Заряд   %d%%"),sysStatus.battery);else strcpy(b,tr("Заряд неизвестен"));
  bookLine(b,274);bookLine(sysStatus.charging?tr("Подключено питание"):"",325);
  bookLine("Nintendo Switch",380);
  bookLine(appMode()?tr("Полный режим"):tr("Режим апплета"),442);
 }else if(bookPage==2){
  int liked=0,played=0;uint64_t mins=0;
  for(int j=0;j<ng;j++){liked+=entries[j].liked;played+=entries[j].minutes>0;mins+=entries[j].minutes;}
  snprintf(b,sizeof b,tr("Установлено   %d"),ng);bookLine(b,202);
  snprintf(b,sizeof b,tr("Избранное   %d"),liked);bookLine(b,256);
  if(!doneGames||metadataCount<ng)snprintf(b,sizeof b,tr("Загрузка   %d / %d"),metadataCount,ng);
  else if(!hasHistory)strcpy(b,tr("Нет данных о времени"));
  else snprintf(b,sizeof b,tr("%llu ч %llu мин"),(unsigned long long)(mins/60),(unsigned long long)(mins%60));
  bookLine(b,330);if(hasHistory){snprintf(b,sizeof b,tr("Играли в   %d"),played);bookLine(b,394);}
  bookLine(tr("Все пользователи"),456);
 }else{
  bookLine("MineNX " MINENX_VERSION,222);bookLine("Homebrew",285);bookLine("1280 x 720",346);bookLine("Java Edition",410);
 }
 snprintf(b,sizeof b,"%d / 4",bookPage+1);bookLine(b,525);
 }
 keyHints(tr("L / R  Листать     B  Назад"),660);
}
static void changeSetting(int step){
 if(setting<0)return;
 int i=setting,*v=options[i];if(i==23||i==26||i>=34)return;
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
 case 34:case 35:return tr("Открыть  >");
 case 27:return v?languageNames[v-1]:tr("Системный");
 case 19:return tr(places[v]);case 20:return tr(plants[v]);case 21:return v==2?tr("Свой скин"):v?tr("Стив"):tr("Нет");case 23:return skinBusy?tr("Загрузка"): tr("A  Ввести");
 case 0:return tr(timesOfDay[v]);case 9:return tr(skies[v]);
 case 11:return v?tr("Сетка"):tr("Карусель");
 case 13:case 14:return tr(colors[v]);case 15:return tr(cats[v]);case 16:return tr(woods[v]);
 case 17:return tr(artNames[v]);case 18:return v>=BUILTINS?"SD":tracks[v];
 case 26:return *catName?catName:tr("A  Ввести");
 case 24:case 25:case 8:case 10:case 12:snprintf(b,24,"%d%%",v);return b;
 default:return v?tr("Вкл."):tr("Выкл.");
 }
}
#ifdef MINENX_HOME
#define TAB_COUNT 7
static void drawConsole(void);
#else
#define TAB_COUNT 5
#endif
static void drawSettings(void){
 menuTitle(tr("Настройки"),TABLE_ITEM,42);
 const int icons[]={CLOCK_ICON,TABLE_ITEM,DISCIMG+track%4,BED_ITEM,WOOD_ITEM,BOX_ITEM,CHEST_ITEM};
 int tabWidth=TAB_COUNT==7?174:220,left=640-tabWidth*TAB_COUNT/2;
 enderFrame(left,105,tabWidth*TAB_COUNT,68,2,false);
 for(int k=0;k<TAB_COUNT;k++){
  int x=left+tabWidth*k;int active=k==settingsPage;
  int start=x+(tabWidth-clamp(textWidth(tr(settingTabs[k])),0,tabWidth-65)-47)/2;
  if(active){
   rectangle(x+6,111,tabWidth-12,56,rgb(42,28,57));
   rectangle(x+6,163,tabWidth-12,4,rgb(177,103,229));
  }
  sprite(icons[k],start,120,36,36);
  fitText(tr(settingTabs[k]),start+47,124,tabWidth-65,false,active?menuInk(true):menuAccent());
 }
#ifdef MINENX_HOME
 if(settingsPage==5){drawConsole();return;}
#endif
 int count=rowCount(),first=firstSettingRow();
 int shownRows=count>VISIBLE_ROWS?VISIBLE_ROWS:count;
 int step=shownRows==6?66:76;
 if(count>shownRows){
  int height=390*shownRows/count;
  rectangle(1042,196,6,390,rgb(31,63,61));
  rectangle(1042,196+first*(390-height)/(count-shownRows),6,height,menuAccent());
 }
 for(int r=first;r<first+shownRows;r++){
  int i=tabKeys[settingsPage][r],y=196+(390-60-(shownRows-1)*step)/2+(r-first)*step;
  int on=i==setting,slider=i==8||i==10||i==12||i==24||i==25;
  char b[24];const char*val=choice(i,b);
  enderFrame(250,y,780,60,2,on);
  if(slider){
   int low=i==12?25:i==24?50:i==25?30:0;
   int x=654+248*(*options[i]-low)/(limits[i]-low);
   rectangle(652,y+24,276,12,rgb(31,63,61));
   rectangle(654,y+27,x-642,6,menuAccent());
   rectangle(x,y+16,24,28,rgb(8,10,18));
   rectangle(x+3,y+19,18,22,on?rgb(255,206,71):rgb(88,153,141));
   rectangle(x+3,y+19,18,4,on?rgb(255,246,170):menuAccent());
  }
  if(settingsPage==ROOM_TAB){
   int icon=i==13?BED_ITEM:i==14?BOX_ITEM:(i==15||i==26)?CAT_ITEM:i==16?WOOD_ITEM:i==17?PAINTING_ITEM:i==20?WOOD_ITEM:PLAYER_ITEM;

   sprite(icon,270,y+12,36,36);
  }
  fitText(tr(keys[i]),settingsPage==ROOM_TAB?324:279,y+15,slider?355:390,false,menuInk(on));
  if(slider)textAt(val,1010-textWidth(val),y+15,menuAccent());
  else{
   fitText(val,754,y+15,220,true,menuAccent());
   if(on&&i!=23&&i!=26&&i<34){textAt("<",731,y+15,rgb(255,255,160));textAt(">",984,y+15,rgb(255,255,160));}
  }
 }
 keyHints(saveError?tr("Ошибка записи на SD"):canPreview()?tr("Y  Удерживать для просмотра     A  Выбрать     B  Сохранить"):(setting==34||setting==35)?tr("L / R  Раздел     A  Открыть     B  Назад"):tr("L / R  Раздел      Вверх / вниз  Выбор      Влево / вправо  Изменить      B  Сохранить"),652);
}
// Use the position from the last rendered frame, including mid-scroll selections.
typedef struct {Entry *entry;int x,y,size;} LaunchOrigin;
static LaunchOrigin visibleCover,launchOrigin;
static void beginLaunch(Entry *e,int hb){
 launchOrigin=visibleCover.entry==e?visibleCover:(LaunchOrigin){e,640,310,160};
 launchEntry=e;launchAge=0;launchHB=hb;
}
static float launchCurve(float n){
 n=clamp(n,0,1);return n*n*(3-2*n);
}
static void drawLaunch(void){
 if(!launchEntry)return;
 float t=clamp(launchAge/.48f,0,1),move=launchCurve(t/.68f);
 // Let the cover lift clear of its old slot, then collapse into a single spark.
 float shrink=launchCurve((t-.53f)/.37f);
 int side=(launchOrigin.size+(208-launchOrigin.size)*move)*(1-shrink);
 int x=launchOrigin.x+(640-launchOrigin.x)*move;
 int y=launchOrigin.y+(360-launchOrigin.y)*move-52*4*move*(1-move);
 rectangle(0,0,1280,720,rgba(255*launchCurve(t/.78f),7,9,16));
 // Stagger the pixel columns at the edges of the closing iris.
 for(int i=0;i<40;i++){
  float dx=fabsf(i-19.5f)/20.f;
  int h=24*(int)(15*launchCurve((t+.17f*dx-.17f+.018f*(i*17%5))/.8f));
  rectangle(i*32,0,32,h,rgb(5,6,11));
  rectangle(i*32,720-h,32,h,rgb(5,6,11));
 }
 for(int i=0;i<22;i++){
  float phase=clamp((t-.1f-.014f*(i%8))/.75f,0,1);
  int r=5*sinf(phase*PI);
  if(!r)continue;
  float angle=i*2.4f,dist=(85+phase*(90+i%5*23))*(1-shrink);
  int px=x+dist*cosf(angle),py=y+dist*sinf(angle);
  U c=i%3==0?rgb(255,218,112):launchHB?rgb(189,108,245):menuAccent();
  rectangle(px-r,py-r,2*r,2*r,c);
 }
 if(side>2){
  int slot=slotOf(launchEntry);
  rectangle(x-side/2-3,y-side/2-3,side+6,side+6,rgb(13,22,28));
  sprite(slot<0?hotItem(launchHB?8:0):NIMG+256+slot,x-side/2,y-side/2,side,side);
 }
 float spark=launchCurve((t-.72f)/.14f)*(1-launchCurve((t-.86f)/.14f));
 int r=36*spark;
 if(r){
  rectangle(640-r,356,2*r,8,menuAccent());
  rectangle(636,360-r,8,2*r,menuAccent());
  rectangle(640-r/3,360-r/3,2*(r/3),2*(r/3),~0u);
 }
}
