#pragma once
static int devices,guide,btRow,btCount,joyPower[2]={-1,-1};
static char btNames[10][250];
static int connectedBT[10];
#ifdef __SWITCH__
static int audioControl,discovering;
static BtdrvAddress btIds[10];
static void pollDevices(bool handheld){
 HidPowerInfo p[2]={0};
 HidNpadIdType id=handheld?HidNpadIdType_Handheld:HidNpadIdType_No1;
 unsigned style=hidGetNpadStyleSet(id);
 if(style&(HidNpadStyleTag_NpadHandheld|HidNpadStyleTag_NpadJoyDual)){
  hidGetNpadPowerInfoSplit(id,p,p+1);
  for(int j=0;j<2;j++)joyPower[j]=p[j].battery_level<=4?(int)p[j].battery_level:-1;
 }else joyPower[0]=joyPower[1]=-1;
 static int previous=-1;
 if(!audioControl)audioControl=R_SUCCEEDED(audctlInitialize())?1:-1;
 AudioTarget target;
 if(audioControl==1&&R_SUCCEEDED(audctlGetAudioOutputTargetForPlayReport(&target))){
  if(previous>=0&&previous!=(int)target&&!locked){
   if(target==AudioTarget_Bluetooth)toast("Bluetooth Audio",DISCIMG);
   else if(target==AudioTarget_Headphone)toast(tr("Наушники"),DISCIMG);
   else if(previous==AudioTarget_Headphone||previous==AudioTarget_Bluetooth)toast(tr("Наушники отключены"),DISCIMG);
  }
  previous=target;
 }
}
static void appendDevices(BtmAudioDevice *list,int count,int connected){
 for(int i=0;i<count&&i<10&&btCount<10;i++){
  int j=0;while(j<btCount&&memcmp(&list[i].addr,&btIds[j],sizeof btIds[j]))j++;
  if(j<btCount)continue;
  btIds[j]=list[i].addr;connectedBT[j]=connected;
  snprintf(btNames[j],sizeof btNames[j],"%.249s",list[i].name);btCount++;
 }
}
static void refreshDevices(void){
 BtmAudioDevice list[10];s32 count=0;btCount=0;
 if(R_SUCCEEDED(btmsysGetConnectedAudioDevices(list,10,&count)))appendDevices(list,count,1);
 if(R_SUCCEEDED(btmsysGetPairedAudioDevices(list,10,&count)))appendDevices(list,count,0);
 if(discovering&&R_SUCCEEDED(btmsysGetDiscoveredAudioDevice(list,10,&count)))appendDevices(list,count,0);
 if(btRow>btCount)btRow=0;
}
static void closeDevices(void){
 if(!devices)return;
 if(discovering)btmsysStopAudioDeviceDiscovery();
 discovering=devices=0;btmsysExit();
}
static void openDevices(void){
 if(hosversionBefore(13,0,0)||R_FAILED(btmsysInitialize())){showNotice(tr("Недоступно"));return;}
 devices=1;btRow=0;refreshDevices();
}
static void deviceInput(u64 down,int dy){
 static float nextRefresh,stopAt;
 if(down&HidNpadButton_B){closeDevices();return;}
 if(dy)btRow=mod(btRow+dy,btCount+1);
 if(down&HidNpadButton_A){
  Result rc=0;int i=btRow-1;
  if(i>=0)rc=connectedBT[i]?btmsysDisconnectAudioDevice(btIds[i]):btmsysConnectAudioDevice(btIds[i]);
  else if(!discovering){
   rc=btmsysStartAudioDeviceDiscovery();discovering=R_SUCCEEDED(rc);stopAt=seconds+15;
  }
  if(R_FAILED(rc))showNotice(tr("Недоступно"));
  nextRefresh=0;
 }
 if(discovering&&seconds>=stopAt){btmsysStopAudioDeviceDiscovery();discovering=0;}
 if(seconds>=nextRefresh){
  BtdrvAddress selected={0};int keep=btRow>0;
  if(keep)selected=btIds[btRow-1];
  refreshDevices();btRow=0;
  if(keep)for(int j=0;j<btCount;j++)if(!memcmp(&selected,btIds+j,sizeof selected))btRow=j+1;
  nextRefresh=seconds+1.5f;
 }
}
#else
static void openDevices(void){devices=1;}
#endif
static void drawDevices(void){
 rectangle(0,0,1280,720,rgba(244,8,7,18));
 menuTitle("Bluetooth Audio",DISCIMG,70);
 int start=btRow>5?btRow-5:0;
 for(int i=start;i<=btCount&&i<start+6;i++){
  int y=146+74*(i-start);
  enderFrame(210,y,860,62,2,i==btRow);
  fitText(i?btNames[i-1]:tr("Поиск"),240,y+17,620,false,menuInk(i==btRow));
  if(i)fitText(connectedBT[i-1]?tr("Отключить"):tr("Подключить"),880,y+17,150,true,menuAccent());
 }
#ifdef __SWITCH__
 if(discovering)label(tr("Загрузка..."),596,0,menuAccent());
#endif
 keyHints(tr("A  Выбрать     B  Назад"),650);
}
static void drawGuide(void){
 int icons[]={CHEST_ITEM,TABLE_ITEM,DISCIMG};
 const char *titles[]={tr("Библиотека"),tr("Настройки"),tr("Музыка")};
 const char *hints[]={tr("A Запуск   ZL Игра   X Библиотека   B Назад"),tr("L / R  Раздел      Вверх / вниз  Выбор      Влево / вправо  Изменить      B  Сохранить"),tr("L / R  Трек    X  Плейлист    Y  Режим    ZL  Меню    A  Пауза / играть    B  Назад")};
 rectangle(0,0,1280,720,rgba(156,4,8,14));
 enderFrame(105,161,1070,398,4,true);
 label("MineNX   1.0",198,0,menuAccent());
 sprite(icons[guide-1],592,246,96,96);
 label(titles[guide-1],362,0,menuInk(1));
 fitText(hints[guide-1],145,418,990,true,~0u);
 for(int j=1;j<=3;j++)rectangle(596+j*20,487,12,12,j==guide?menuAccent():rgb(48,64,69));
 keyHints(tr("A  Далее    B  Пропустить"),609);
}
static void drawNowPlaying(void){
 enderFrame(63,415,612,230,3,0);
 sprite(sleeveIcon(DISCIMG+track%4),90,443,78,78);
 fitText(tracks[track],190,449,454,false,menuInk(1));
 rectangle(191,501,444,8,rgb(53,66,73));
 if(songLength>0)rectangle(191,501,444*clamp(songTime/songLength,0,1),8,menuAccent());
 for(int j=0;j<2;j++)if(joyPower[j]>=0){
  int x=96+j*265;textAt(j?"Joy-Con R":"Joy-Con L",x,567,~0u);
  for(int i=0;i<4;i++)rectangle(x+157+i*17,569,13,22,i<joyPower[j]?menuAccent():rgb(44,57,65));
 }
}
