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
 if(gameCard.valid&&gameCard.present!=c.present)toast(c.present?tr("Картридж вставлен"):tr("Картридж извлечён"),CHEST_ITEM);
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
// Only the bottom of the vista needs contrast. Interpolate across a single quad.
static void drawLock(void){
 float a=locked?1:unlockFade;
 int first=used;
 rectangle(0,202,1280,518,rgba(246*a,7,10,21));
 for(int i=first;i<used;i++)if(ui[i].y==202)ui[i].color=rgba(0,7,10,21);
 if(!locked)return;

 int x=62;
 const char *s=sysStatus.clock;
 while(*s){
  int i=letter(&s);
  sprite(NIMG+i,x,421,168,168);
  x+=6*widths[i];
 }
 textAt(today,66,568,menuAccent());
 textAt(tr("Нажмите любую кнопку"),66,643,rgba(226+28*sinf(seconds*3),255,255,255));
 if(sysStatus.batteryOk){
  char b[40];int pct=clamp(sysStatus.battery,0,100);
  snprintf(b,sizeof b,sysStatus.charging?tr("Зарядка  %d%%"):"%d%%",pct);
  textAt(b,1214-textWidth(b),617,pct<=15&&!sysStatus.charging?rgb(255,114,100):~0u);
  sprite(BAR+2,1032,656,182,6);
  if(pct)quadPart(BAR+3,1032,656,182,6,pct/100.f);
 }
}
static float discOffset;
static void songChange(int dir,int playlist){
 int previous=track;
 track=songNext(dir,playlist);selectMusic();audioApply();dirty=1;
 if(previous!=track){
  discOffset=groupOf[previous]==groupOf[track]&&opened&&focus==6&&!playlist&&(dir||playMode==0)?discOffset-(dir?dir:1):0;
 }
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
  if(songTime<.12f){musicOn=0;showNotice(tr("Ошибка воспроизведения"));return;}
  songChange(0,0);return;
 }
#endif
 songTime+=dt;
}
static void drawQuick(void){
 rectangle(0,0,1280,720,rgba(105,0,0,0));
 enderFrame(736,42,509,636,4,false);
 sprite(PEARL_ITEM,759,72,32,32);
 textAt(tr("Быстрое меню"),804,74,~0u);
 if(sysStatus.batteryOk){char pct[16];snprintf(pct,sizeof pct,"%d%%",sysStatus.battery);textAt(pct,1204-textWidth(pct),74,rgb(160,255,109));}
 const char*names[]={tr("Яркость"),tr("Звук MineNX"),tr("Музыка"),tr("Контроллеры"),tr("Альбом"),tr("Настройки"),tr("Спящий режим"),tr("Блокировка")};
 int icons[]={CLOCK_ICON,DISCIMG+1,DISCIMG+2,SWORD_ITEM,PAINTING_ITEM,TABLE_ITEM,BED_ITEM,ENDER_ITEM};
 for(int i=0;i<8;i++){
  int y=125+60*i;enderFrame(758,y,466,54,2,row==i);
  sprite(icons[i],772,y+7,40,40);fitText(names[i],832,y+12,i<3?262:360,false,menuInk(row==i));
  char b[20]="";if(i==1||(!i&&brightness>=0))snprintf(b,sizeof b,"%d%%",i?soundVolume:brightness);
  if(!i&&brightness<0)strcpy(b,"--");
  if(i==2)strcpy(b,musicOn?tr("Вкл."):tr("Выкл."));
  textAt(b,1204-textWidth(b),y+12,menuAccent());
 }
 layoutHints(tr("A  Выбрать     B  Назад"),780,620,true);
#ifdef MINENX_HOME
 drawNowPlaying();
#endif
 if(noticeTime>0)label(notice,680,1,~0u);
}
static void contextField(int line,const char *key,const char *value){
 int y=183+line*56;
 if(line)rectangle(400,y-15,764,2,rgb(31,63,61));
 textAt(key,400,y,~0u);
 textAt(value,1164-textWidth(value),y,menuAccent());
}
static void drawContext(void){
 Entry*e=contextEntry;char b[256];
 rectangle(0,0,1280,720,rgba(219,10,8,18));
 enderFrame(68,146,1141,339,3,false);
 label(e->name,49,1,menuInk(true));
 if(*e->author)label(e->author,111,0,~0u);
 visibleCover=(LaunchOrigin){e,240,287,192};
 enderSlot(144,191,192,true);
 int slot=slotOf(e);sprite(slot<0?CHEST_ITEM:(int)NIMG+256+slot,144,191,192,192);
 const char*src=cardContains(&gameCard,e->id)?tr("Карта вставлена"):e->card?tr("Игра с картриджа"):e->storage==5?"microSD":e->storage==4?tr("Память консоли"):e->storage==2?tr("Картридж"):tr("Источник неизвестен");
 contextField(0,tr("Источник"),src);
 contextField(1,tr("Версия"),*e->version?e->version:"--");
 if(e->bytes)snprintf(b,sizeof b,tr("%.2f ГиБ"),(double)e->bytes/1073741824.);
 contextField(2,tr("Данные"),e->bytes?b:"--");
 if(e->history)snprintf(b,sizeof b,tr("%llu ч %02llu мин"),(unsigned long long)(e->minutes/60),(unsigned long long)(e->minutes%60));
 contextField(3,tr("Время игры"),e->history?b:"--");
 contextField(4,tr("Последний запуск"),*e->lastDate?e->lastDate:"--");
 snprintf(b,sizeof b,"%016llX",(unsigned long long)e->id);
 textAt(b,240-textWidth(b)/2,433,menuAccent());
 const char*opts[]={tr("Запустить"),e->liked?tr("Из избранного"):tr("В избранное"),e->pinned?tr("Открепить"):tr("Закрепить"),e->custom?tr("Снять обложку"):tr("Обложка SD")};
 for(int i=0;i<4;i++)menuButton(68+i*287,514,280,58,opts[i],row==i);
 keyHints(tr("Влево / вправо  Выбор    A  Подтвердить    B  Назад"),643);
}
static void quickAdjust(int step){
 if(row==1){soundVolume=clamp(soundVolume+5*step,0,100);dirty=1;audioApply();}
#ifdef __SWITCH__
 if(row==0){
  if(brightness<0){showNotice(tr("Яркость недоступна"));return;}
  int next=clamp(brightness+step*5,5,100);
  if(R_SUCCEEDED(lblSetCurrentBrightnessSetting(next*.01f))&&R_SUCCEEDED(lblApplyCurrentBrightnessSettingToBacklight()))brightness=next;
  else showNotice(tr("Не удалось изменить яркость"));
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
 if(!row){contextEntry=NULL;beginLaunch(e,0);return;}
 if(row==1){e->liked^=1;dirty=1;rebuild(1);if(filtered)contextEntry=NULL;}
 if(row==2){flipId(pins,&npin,e->id);e->pinned=hasId(pins,npin,e->id);dirty=1;rebuild(1);}
 if(row==3){
  if(pendingIcon==e){showNotice(tr("Дождитесь загрузки обложки"));return;}
  if(!e->custom){
   char path[128];snprintf(path,sizeof path,CONFIG "/covers/%016llX.jpg",(unsigned long long)e->id);
   FILE*f=fopen(path,"rb");if(!f){showNotice(path);return;}int a=fgetc(f),b=fgetc(f);fseek(f,0,SEEK_END);long size=ftell(f);fclose(f);
   if(size>sizeof jpeg){showNotice(tr("JPEG до 512 КиБ"));return;}
   if(a!=255||b!=216){showNotice(tr("Нужен файл JPEG"));return;}
  }
  flipId(covers,&ncover,e->id);e->custom=hasId(covers,ncover,e->id);dirty=1;
  int slot=slotOf(e);if(slot>=0)slots[slot]=NULL;e->loaded=false;
 }
}
