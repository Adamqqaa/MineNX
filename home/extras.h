static int quick,row,readyUnlock,brightness=-1;
static float unlockFade;
static void action(void);
static void cardBadge(Entry*e,int x,int y,int size){
 if(size<40)return;
 int inserted=cardContains(&gameCard,e->id);
 if(inserted||e->card){
  U color=inserted?rgb(255,215,70):rgb(184,184,184);
  rectangle(x+1,y+1,26,30,rgb(26,23,26));rectangle(x+4,y+4,20,23,color);
  rectangle(x+7,y+6,14,10,rgb(47,43,48));
  for(int j=0;j<3;j++)rectangle(x+7+j*5,y+20,3,7,rgb(47,43,48));
 }
 if(e->pinned)sprite(PEARL_ITEM,x+2,y+size-25,24,24);
}
static void applyCard(CardState c){
 if(!c.valid)return;
 if(gameCard.valid&&gameCard.present!=c.present)toast(c.present?"Картридж вставлен":"Картридж извлечён",CHEST_ITEM);
 if(c.present&&!c.n&&gameCard.present&&gameCard.n)return;
 int changed=gameCard.n!=c.n||memcmp(c.ids,gameCard.ids,sizeof c.ids);
 gameCard=c;
 if(!changed)return;
 if(doneGames&&nsOK)for(int j=0;j<c.n&&ng<1536;j++){
  int i=0;while(i<ng&&entries[i].id!=c.ids[j])i++;
  if(i==ng){
   Entry*e=&entries[ng++];e->id=c.ids[j];e->card=1;e->pinned=hasId(pins,npin,e->id);e->custom=hasId(covers,ncover,e->id);
   for(int m=0;m<nmissing;m++)if(missing[m]==e->id){e->liked=1;missing[m]=missing[--nmissing];break;}
   snprintf(e->name,sizeof e->name,"%016llX",(unsigned long long)e->id);
  }
 }
 if(opened&&focus==0)rebuild(1);
}
static void lockScreen(void){
 locked=1;readyUnlock=0;quick=0;contextEntry=NULL;launchEntry=NULL;toastAge=0;unlockFade=0;
 clearNotice();audioPause();
}
static void drawLock(void){
 float a=locked?1:unlockFade;
 rectangle(0,0,1280,720,rgba(168*a,9,10,19));
 if(!locked)return;
 char b[48];int w=textWidth(sysStatus.clock)*4,x=640-w/2;const char*s=sysStatus.clock;
 while(*s){int i=letter(&s);sprite(NIMG+i,x,210,112,112);x+=4*widths[i];}
 label(today,352,0,rgb(238,221,188));
 if(sysStatus.batteryOk){snprintf(b,sizeof b,"%d%%",sysStatus.battery);label(b,442,0,rgb(160,255,109));
 sprite(BAR+2,458,479,364,10);quadPart(BAR+3,458,479,364,10,sysStatus.battery/100.f);}
 label("Нажмите любую кнопку",601,0,rgba(202+50*sinf(seconds*3),255,255,255));
}
static void songChange(int dir,int playlist){
 int previous=track;
 track=songNext(dir,playlist);selectMusic();audioApply();dirty=1;
 if(previous!=track||!dir){
  char name[96];snprintf(name,sizeof name,"%.38s",tracks[track]);
  while(textWidth(name)>367){int k=strlen(name)-1;while(k>0&&(name[k]&192)==128)k--;name[k]=0;}
  toast(name,DISCIMG+track%4);
 }
}
static void playerTick(float dt){
 if(locked||!musicOn||!audioReady||playingIndex<0)return;
#ifdef __SWITCH__
 if(audioPaused||!music)return;
 if(!Mix_PlayingMusic()){
  if(songTime<.12f){musicOn=0;showNotice("Ошибка воспроизведения");return;}
  songChange(0,0);return;
 }
#endif
 songTime+=dt;
}
static void player(void){
 char b[256];int g=groupOf[track];
 label(folders[g],62,1,rgb(255,240,147));
 int start=track;while(start>0&&groupOf[start-1]==g)start--;
 int end=track+1;while(end<totalTracks&&groupOf[end]==g)end++;
 int n=end-start;
 for(int j=-2;j<=2;j++){
  if(j<-(n/2)||j>(n-1)/2)continue;
  int i=start+mod(track-start+j,n),size=j?92:164;
  int base=used;
  sprite(DISCIMG+i%4,640+154*j-size/2,268-size/2,size,size);
  if(!j){
   float c=cosf(songTime*.75f),s=sinf(songTime*.75f);
   for(int k=base;k<used;k++){float x=ui[k].x-640,y=ui[k].y-268;ui[k].x=640+x*c-y*s;ui[k].y=268+x*s+y*c;}
  }
 }
 if(musicOn)for(int i=0;i<3;i++){
  float t=fmodf(seconds*.65f+i*.33f,1);
  int x=677+i*28+6*sinf(t*5),y=208-t*100;U c=rgba(255*(1-t),255,205,88);
  rectangle(x,y,4,16,c);rectangle(x-7,y+13,11,7,c);rectangle(x,y,9,4,c);
 }
 label(tracks[track],381,0,~0u);
 int t=songTime,len=songLength;
 sprite(BAR+2,367,441,546,15);
 if(len>0)quadPart(BAR+3,367,441,546,15,clamp(songTime/songLength,0,1));
 if(len)snprintf(b,sizeof b,"%d:%02d / %d:%02d",t/60,t%60,len/60,len%60);else snprintf(b,sizeof b,"%d:%02d",t/60,t%60);
 label(b,467,0,~0u);
 snprintf(b,sizeof b,"%s     %s",musicOn?"Играет":"Пауза",(const char*[]){"По кругу","Повтор трека","Вразброс"}[playMode]);
 label(b,527,0,rgb(255,234,138));
 hintLine("L / R  Трек    X  Плейлист    Y  Режим    A  Пауза / играть    B  Назад",656);
}
static void drawQuick(void){
 rectangle(0,0,1280,720,rgba(105,0,0,0));
 rectangle(736,42,509,636,rgba(241,19,15,23));
 rectangle(742,48,497,624,rgba(170,38,33,45));
 textAt("Быстрое меню",776,74,rgb(255,229,125));
 if(sysStatus.batteryOk){char pct[16];snprintf(pct,sizeof pct,"%d%%",sysStatus.battery);textAt(pct,1204-textWidth(pct),74,rgb(160,255,109));}
 const char*names[]={"Яркость","Звук MineNX","Музыка","Контроллеры","Альбом","Настройки","Спящий режим","Блокировка"};
 int icons[]={CLOCK_ICON,DISCIMG+1,DISCIMG+track%4,SWORD_ITEM,PAINTING_ITEM,TABLE_ITEM,BED_ITEM,ENDER_ITEM};
 for(int i=0;i<8;i++){
  int y=125+60*i;if(row==i)panel(200,200,20,3,2,758,y,466,54);
  sprite(icons[i],772,y+7,40,40);textAt(names[i],832,y+12,~0u);
  char b[20]="";if(i==1||(!i&&brightness>=0))snprintf(b,sizeof b,"%d%%",i?soundVolume:brightness);
  if(!i&&brightness<0)strcpy(b,"--");
  if(i==2)strcpy(b,musicOn?"Вкл.":"Выкл.");
  textAt(b,1204-textWidth(b),y+12,rgb(255,239,153));
 }
 textAt("A  Выбрать     B  Назад",780,620,~0u);
 if(noticeTime>0)label(notice,680,1,~0u);
}
static void drawContext(void){
 Entry*e=contextEntry;char b[256];
 rectangle(0,0,1280,720,rgba(235,16,12,23));
 label(e->name,49,1,rgb(255,234,121));
 if(*e->author)label(e->author,111,0,~0u);
 int slot=slotOf(e);sprite(slot<0?CHEST_ITEM:(int)NIMG+256+slot,144,191,192,192);
 const char*src=cardContains(&gameCard,e->id)?"Карта вставлена":e->card?"Игра с картриджа":e->storage==5?"microSD":e->storage==4?"Память консоли":e->storage==2?"Картридж":"Источник неизвестен";
 textAt(src,380,183,rgb(231,217,180));
 snprintf(b,sizeof b,"Версия   %s",*e->version?e->version:"--");textAt(b,380,234,~0u);
 if(e->bytes)snprintf(b,sizeof b,"Данные   %.2f ГиБ",(double)e->bytes/1073741824.);else strcpy(b,"Данные   --");
 textAt(b,380,286,~0u);
 if(e->history)snprintf(b,sizeof b,"%llu ч %02llu мин",(unsigned long long)(e->minutes/60),(unsigned long long)(e->minutes%60));else strcpy(b,"Время игры   --");
 textAt(b,380,338,~0u);
 snprintf(b,sizeof b,"Последний запуск   %s",*e->lastDate?e->lastDate:"--");textAt(b,380,392,~0u);
 snprintf(b,sizeof b,"%016llX",(unsigned long long)e->id);textAt(b,145,440,rgb(183,182,193));
 const char*opts[]={"Запустить",e->liked?"Из избранного":"В избранное",e->pinned?"Открепить":"Закрепить",e->custom?"Снять обложку":"Обложка SD"};
 for(int i=0;i<4;i++){int x=68+i*287;panel(row==i?200:0,200,20,3,2,x,514,280,58);textAt(opts[i],x+140-textWidth(opts[i])/2,529,row==i?rgb(255,255,145):~0u);}
 hintLine("Влево / вправо  Выбор    A  Подтвердить    B  Назад",643);
}
static void quickAdjust(int step){
 if(row==1){soundVolume=clamp(soundVolume+5*step,0,100);dirty=1;audioApply();}
#ifdef __SWITCH__
 if(row==0){
  if(brightness<0){showNotice("Яркость недоступна");return;}
  int next=clamp(brightness+step*5,5,100);
  if(R_SUCCEEDED(lblSetCurrentBrightnessSetting(next*.01f))&&R_SUCCEEDED(lblApplyCurrentBrightnessSettingToBacklight()))brightness=next;
  else showNotice("Не удалось изменить яркость");
 }
#endif
 if(row==2)songChange(step,0);
}
static void quickChoose(void){
 if(row<2){quickAdjust(1);return;}
 if(row==2){musicOn^=1;dirty=1;audioApply();return;}
 quick=0;
 if(row==3||row==4||row==6)launchSystemApp(row==3?3:row==4?2:5);
 if(row==5){aim(2);action();}
 if(row==7)lockScreen();
}
static void chooseContext(void){
 Entry*e=contextEntry;
 if(!row){contextEntry=NULL;launchEntry=e;launchAge=0;launchHB=0;return;}
 if(row==1){e->liked^=1;dirty=1;rebuild(1);if(filtered)contextEntry=NULL;}
 if(row==2){flipId(pins,&npin,e->id);e->pinned=hasId(pins,npin,e->id);dirty=1;rebuild(1);}
 if(row==3){
  if(pendingIcon==e){showNotice("Дождитесь загрузки обложки");return;}
  if(!e->custom){
   char path[128];snprintf(path,sizeof path,CONFIG "/covers/%016llX.jpg",(unsigned long long)e->id);
   FILE*f=fopen(path,"rb");if(!f){showNotice(path);return;}int a=fgetc(f),b=fgetc(f);fseek(f,0,SEEK_END);long size=ftell(f);fclose(f);
   if(size>sizeof jpeg){showNotice("JPEG до 512 КиБ");return;}
   if(a!=255||b!=216){showNotice("Нужен файл JPEG");return;}
  }
  flipId(covers,&ncover,e->id);e->custom=hasId(covers,ncover,e->id);dirty=1;
  int slot=slotOf(e);if(slot>=0)slots[slot]=NULL;e->loaded=false;
 }
}
