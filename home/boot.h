// MineNX HOME 0.23.1, 2026-12-18. Based on PersonaNX v2.0 menu startup
// and time_budget.hpp (GPL-3.0). This is a LibraryApplet, not an NRO.
#pragma once
u32 __nx_applet_type = AppletType_LibraryApplet;
u32 __nx_fs_num_sessions = 1;
TimeServiceType __nx_time_service_type = TimeServiceType_Menu;
extern void __libnx_init_time(void);
static ViDisplay homeDisplay;
static ViLayer homeLayer;
static NWindow homeWindow;
static size_t homeHeap;
static bool homeTimeReady;
static bool homeMounted;

void __libnx_initheap(void){
 extern char *fake_heap_start, *fake_heap_end;
 void *ptr=NULL;
 u64 total=0,used=0;
 bool measured=R_SUCCEEDED(svcGetInfo(&total,InfoType_TotalMemorySize,CUR_PROCESS_HANDLE,0)) &&
               R_SUCCEEDED(svcGetInfo(&used,InfoType_UsedMemorySize,CUR_PROCESS_HANDLE,0));
 const unsigned sizes[]={224,192,160,144,128,112,96,80,64};
 for(unsigned i=0;i<sizeof(sizes)/sizeof(*sizes);i++){
  size_t bytes=(size_t)sizes[i]<<20;
  if(measured && total<used+bytes+(64u<<20) && sizes[i]>64)continue;
  if(R_SUCCEEDED(svcSetHeapSize(&ptr,bytes))){
   fake_heap_start=ptr;fake_heap_end=fake_heap_start+bytes;homeHeap=bytes;return;
  }
 }
 diagAbortWithResult(KERNELRESULT(OutOfMemory));
}

static void bootLog(const char *msg,Result rc,bool first){
 if(!homeMounted)return;
 FILE*f=fopen("sdmc:/MineNX-boot.log",first?"w":"a");
 if(f){fprintf(f,"%s rc=%08X\n",msg,(unsigned)rc);fclose(f);}
}
static void requireBoot(const char *what,Result rc){
 bootLog(what,rc,false);
 if(R_FAILED(rc))diagAbortWithResult(rc);
}
static void initHomeClock(void){
 Service srv={0};
 Service *clock=timeGetServiceSession_SystemClock(TimeType_UserSystemClock);
 Service *zone=timeGetServiceSession_TimeZoneService();
 if(R_FAILED(smGetService(&srv,"time:a")))return;
 if(!serviceIsActive(clock))serviceDispatch(&srv,0,.out_num_objects=1,.out_objects=clock);
 if(!serviceIsActive(zone))serviceDispatch(&srv,3,.out_num_objects=1,.out_objects=zone);
 serviceClose(&srv);
 homeTimeReady=serviceIsActive(clock)&&serviceIsActive(zone);
 if(homeTimeReady)__libnx_init_time();
}
void __appInit(void){
 requireBoot("sm",smInitialize());
 requireBoot("fs",fsInitialize());
 requireBoot("applet",appletInitialize());
 requireBoot("hid",hidInitialize());
 setsysInitialize();setInitialize();
 SetSysFirmwareVersion fw={0};
 if(R_SUCCEEDED(setsysGetFirmwareVersion(&fw)))
  hosversionSet(MAKEHOSVERSION(fw.major,fw.minor,fw.micro)|BIT(31));
 Result rc=fsdevMountSdmc();
 if(R_FAILED(rc)){svcSleepThread(100000000);rc=fsdevMountSdmc();}
 homeMounted=R_SUCCEEDED(rc);
 bootLog("MineNX HOME 0.23.1",rc,true);
 char s[48];snprintf(s,sizeof s,"Heap %zu MiB",homeHeap>>20);bootLog(s,0,false);
 initHomeClock();
 requireBoot("viInitialize",viInitialize(ViServiceType_Default));
 requireBoot("viOpenDefaultDisplay",viOpenDefaultDisplay(&homeDisplay));
 requireBoot("viCreateLayer",viCreateLayer(&homeDisplay,&homeLayer));
 if(R_FAILED(viSetLayerScalingMode(&homeLayer,ViScalingMode_PreserveAspectRatio)))
  viSetLayerScalingMode(&homeLayer,ViScalingMode_FitToLayer);
 requireBoot("nwindowCreateFromLayer",nwindowCreateFromLayer(&homeWindow,&homeLayer));
}
void __appExit(void){
 nwindowClose(&homeWindow);viCloseLayer(&homeLayer);viCloseDisplay(&homeDisplay);viExit();
 serviceClose(timeGetServiceSession_SystemClock(TimeType_UserSystemClock));
 serviceClose(timeGetServiceSession_TimeZoneService());
 hidExit();appletExit();setExit();setsysExit();fsdevUnmountAll();fsExit();smExit();
}
