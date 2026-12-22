#define main testmain
#include "../home/main.c"
#undef main
#include <assert.h>
int main(){
 FILE*f=fopen("scene.bin","rb");fread(world,sizeof world,1,f);fclose(f);
 f=fopen("pixels.bin","rb");fread(raw,sizeof raw,1,f);fclose(f);
 assert(initDisplay()&&initGL());library();natureInit();catInit();featuresInit();wardrobeInit();systemStart();
weather=night=0;helpTime=0;doneGames=doneHB=1;
catWalk=seasons=1;int maxfur=0;
for(int j=0;j<1800;j++){
 if(j%30==0){
  int i=j/30;
  locked=opened=quick=musicOpen=devices=guide=travelling=grid=0;
  region=i%3;calendarMonth=i%12+1;night=2;climate(i%24,0,0);
  weather=i%4;languageChoice=1+i%13;
  zoom=0;aim(i%9);yaw=goalY;pitch=goalP;action();
  if(focus==2){settingsPage=6;setting=30;}
  if(focus==6){musicOpen=1;musicTab=2;showQueuePage(i%3);}
  if(focus==5){opened=0;pitch=goalP=-.61f;}
  if(i%11==0){opened=0;quick=1;}
  if(i%13==0){opened=0;openMap();}
  if(i%17==0){opened=0;lockScreen();}
 }
 tick(1.f/30,0,0);draw();
 assert(glGetError()==GL_NO_ERROR&&nf<=sizeof fur/sizeof *fur);
 if(nf>maxfur)maxfur=nf;
 if(j%300==0){glFinish();printf("frames %d, max cat vertices %d\n",j,maxfur);fflush(stdout);}
}
glFinish();puts("1800 frames OK");
finishDisplay();}
