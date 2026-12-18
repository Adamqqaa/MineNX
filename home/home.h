// MineNX HOME, 2026-12-17. CardsNX 2.2 SMI layout, see switchu/smi_protocol.hpp.
static u64 suspended,closeTarget,nextTitle,closeDeadline;
enum { CloseIdle, ClosePrompt, CloseWaiting, CloseDone };
static int closeState;
static void promptClose(u64 next){
 closeTarget=suspended;nextTitle=next;closeState=ClosePrompt;
}
static bool startLocked;
static void readStartup(void){
 AppletStorage s;
 if(R_SUCCEEDED(appletPopInData(&s))){
  LibAppletArgs args={0};
  // CardsNX MenuStartMode: MainMenu=0, StartupBoot=1, AppletReturn=2, WakeUp=3.
  if(R_SUCCEEDED(appletStorageRead(&s,0,&args,sizeof args)))
   startLocked=args.LaVersion==1||args.LaVersion==3;
  appletStorageClose(&s);
 }
 if(R_SUCCEEDED(appletPopInData(&s))){
  unsigned char buf[25]={0};
  if(R_SUCCEEDED(appletStorageRead(&s,0,buf,sizeof buf))){
   if(buf[24])memcpy(&suspended,buf,8);
   memcpy(&selectedAccount,buf+8,16);
  }
  appletStorageClose(&s);
 }
}
static bool homeCommand(u32 command,u64 title){
 static u64 seq;
 // SMI uses opposite field order for LaunchApplication and LaunchHomebrewApp.
 struct {
  u32 magic,command;
  u64 seq;
  union {
   struct {u64 title;AccountUid uid;} game;
   struct {AccountUid uid;u64 host;} hbl;
  } args;
 } msg={.magic=0x53575543,.command=command,.seq=++seq};
 _Static_assert(sizeof msg==40,"SMI header and application payload");
 size_t len=16;
 if(command==1){
  msg.args.game.title=title;msg.args.game.uid=selectedAccount;len=40;
 }else if(command==14||command==17||command==18||command==19){
  msg.args.hbl.uid=selectedAccount;msg.args.hbl.host=title;len=(command==19||command==18)?40:32;
 }
 AppletStorage s;
 Result rc=appletCreateStorage(&s,len);
 if(R_SUCCEEDED(rc)){
  rc=appletStorageWrite(&s,0,&msg,len);
  if(R_SUCCEEDED(rc))rc=appletPushInteractiveOutData(&s);
  appletStorageClose(&s);
 }
 if(R_FAILED(rc)){showNotice(tr("Нет связи с CardsNX"));return false;}
 if(!trace)save();
 if(command!=20&&command!=3)quitRequested=1;
 return true;
}
static void pollHome(void){
 AppletStorage s;
 for(int i=0;i<4&&R_SUCCEEDED(appletPopInteractiveInData(&s));i++){
  struct {u32 magic,type;u64 id;} n={0};
  Result rc=appletStorageRead(&s,0,&n,sizeof n);
  appletStorageClose(&s);
  if(R_FAILED(rc)||n.magic!=0x53574E54)continue;
  if(n.type==7)wakeRequest=1;
  if(n.type==2){
   suspended=0;
   if(closeState==CloseWaiting)closeState=CloseDone;
   else closeState=CloseIdle;
  }
  if(n.type==3&&n.id){
   suspended=n.id;
   if(n.id!=closeTarget)closeState=CloseIdle;
  }
  if(n.type==11){closeState=CloseIdle;showNotice(tr("CardsNX не выполнил команду"));}
  if(n.type==1&&suspended&&!closeState&&!locked&&!wakeRequest){homeCommand(2,0);break;}
 }
}
