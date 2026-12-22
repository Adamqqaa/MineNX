_Static_assert((int)PEARL_ITEM<(int)MAP_FIRST,"map overlaps item slots");
static int travelling,destination;
static float pinX,mapAge;
static void openMap(void){
 mapAge=0;travelling=1;destination=region;pinX=region;clearNotice();toastAge=0;audioSfx(SFX_PAGE);
}
static void closeMap(int commit){
 travelling=0;helpTime=3;
 if(commit){
  region=destination;dirty=1;aim(0);audioSfx(SFX_ORB);
#ifdef __SWITCH__
  if(!trace)save();
#endif
  toast(tr(places[region]),WOOD_ITEM);
 }else audioSfx(SFX_PAGE);
}
static void mapStep(int d){
 destination=mod(destination+d,3);audioSfx(SFX_CLICK);
}
static void travelMenu(void){
 rectangle(0,0,1280,720,rgba(184,10,8,10));
 int paper=used;
 label(tr("Карта мира"),76,1,rgb(255,235,156));
 rectangle(118,172,1044,276,rgb(45,27,14));
 for(int i=0;i<MAP_TILES;i++){
  sprite(MAP_FIRST+i,128+i*256,182,256,256);
 }
 for(int i=0;i<3;i++){
  int x=304+336*i;
  if(i==region){rectangle(x-6,329,12,12,rgb(31,38,34));rectangle(x-4,331,8,8,rgb(132,255,115));}
  panel(i==destination?200:0,200,20,3,2,x-144,469,288,57);
  textAt(tr(places[i]),x-textWidth(tr(places[i]))/2,483,i==destination?rgb(255,248,151):~0u);
 }
 int x=304+336*pinX,y=262+4*sinf(seconds*4);
 for(int j=0;j<5;j++)rectangle(x-18+j*4,y+j*4,36-j*8,4,rgb(56,31,18));
 for(int j=0;j<3;j++)rectangle(x-10+j*4,y+4+j*4,20-j*8,4,rgb(255,227,54));
 char b[100];snprintf(b,sizeof b,tr("Вы здесь   %s"),tr(places[region]));label(b,558,0,rgb(159,242,127));
 float spread=ease(mapAge/.32f);
 if(spread<1)for(int j=paper;j<used;j++){
  ui[j].x=640+(ui[j].x-640)*(.16f+.84f*spread);
  ui[j].y=320+(ui[j].y-320)*(.62f+.38f*spread)+148*(1-spread);
 }
 keyHints(tr("L / R  Локация     A  Перейти     B  Назад"),645);
}
static int lookingAtMap(void){
 if(autoAim||opened||fabsf(yaw)<2.56f)return 0;
 float z=-cosf(yaw),y=1.62f+3.2875f*tanf(pitch)/z;
 return fabsf(3.2875f*sinf(yaw)/z)<2&&y>=2&&y<=3;
}
static void petLabel(void){
 if(!catName[0])return;
 if(preview){if(setting!=26)return;}
 else if(!shown||opened||zoom>.02f||lookingAtMap())return;
 // Use the projected pet, independent of the bed's interaction target.
 P body=view((P){catX,catBase+.21f+standing*.2f,catZ,0,0});
 if(body.z<.4f)return;
 P center=proj(body);
 if(!preview&&!catHit&&sel!=5)return;
 P p=view((P){catX,catBase+.66f+standing*.21f,catZ,0,0});if(p.z<.4f)return;
 P q=proj(p);int w=textWidth(catName),x=2*q.x-w/2,y=2*q.y-16;
 if(center.x<0||center.x>640||center.y<0||center.y>360||y<8||y>490)return;
 x=clamp(x,12,1268-w);
 rectangle(x-8,y-3,w+16,34,rgba(174,0,0,0));textAt(catName,x,y,~0u);
}
static void renameCat(void){
#ifdef __SWITCH__
 SwkbdConfig cfg;if(R_FAILED(swkbdCreate(&cfg,0))){showNotice(tr("Клавиатура недоступна"));return;}
 swkbdConfigMakePresetDefault(&cfg);swkbdConfigSetGuideText(&cfg,tr("Имя кота • пустое поле скрывает имя"));
 swkbdConfigSetInitialText(&cfg,catName);swkbdConfigSetStringLenMax(&cfg,16);
 char name[80]={0};audioPause();Result rc=swkbdShow(&cfg,name,sizeof name);swkbdClose(&cfg);audioResume();
 if(R_FAILED(rc))return;
 if(!setCatName(name)){showNotice(tr("Используйте кириллицу, латиницу или цифры"));return;}
 dirty=1;clearNotice();audioSfx(SFX_ORB);
#endif
}
