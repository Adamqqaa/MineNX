// MineNX HOME, 2026-12-17. CardsNX 2.2 SMI layout, see switchu/smi_protocol.hpp.
u32 __nx_applet_type=AppletType_LibraryApplet;
size_t __nx_heap_size=0x09000000;
TimeServiceType __nx_time_service_type=TimeServiceType_Menu;
static u64 suspended;
static void readStartup(void){
 AppletStorage s;
 if(R_SUCCEEDED(appletPopInData(&s)))appletStorageClose(&s);
 if(R_SUCCEEDED(appletPopInData(&s))){
  unsigned char buf[25]={0};
  if(R_SUCCEEDED(appletStorageRead(&s,0,buf,sizeof buf))){
   if(buf[24])memcpy(&suspended,buf,8);
   memcpy(&selectedAccount,buf+8,16);
  }
  appletStorageClose(&s);
 }
}
static void homeCommand(u32 command,u64 title){
 static u64 seq;
 struct {u32 magic,command;u64 seq,title;AccountUid uid;} msg={0x53575543,command,++seq,title,selectedAccount};
 if(command==17)memcpy((char*)&msg+16,&selectedAccount,16);
 size_t len=command==1?40:command==17?32:16;
 AppletStorage s;
 Result rc=appletCreateStorage(&s,len);
 if(R_SUCCEEDED(rc)){
  rc=appletStorageWrite(&s,0,&msg,len);
  if(R_SUCCEEDED(rc))rc=appletPushInteractiveOutData(&s);
  appletStorageClose(&s);
 }
 if(R_FAILED(rc)){showNotice("Нет связи с CardsNX");return;}
 if(!trace)save();
 if(command!=20&&command!=3)quitRequested=1;
}
static void pollHome(void){
 AppletStorage s;
 for(int i=0;i<4&&R_SUCCEEDED(appletPopInteractiveInData(&s));i++){
  struct {u32 magic,type;u64 id;} n={0};
  Result rc=appletStorageRead(&s,0,&n,sizeof n);
  appletStorageClose(&s);
  if(R_FAILED(rc)||n.magic!=0x53574E54)continue;
  if(n.type==2)suspended=0;
  if(n.type==3&&n.id)suspended=n.id;
  if(n.type==11)showNotice("CardsNX не выполнил команду");
  if(n.type==1&&suspended){homeCommand(2,0);break;}
 }
}
