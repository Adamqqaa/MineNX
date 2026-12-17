#ifdef __SWITCH__
asm(".pushsection .rodata.clockart,\"a\"\n.balign 16\nclockArt:\n.incbin \"time.bin\"\n.popsection\n");
extern const U clockArt[];
#else
static U clockArt[66*256];
#endif
enum {CLOCK_ICON=NIMG+302};
static void clockMesh(Vertex*dst){
 const Vec p[8]={
 {-2.92f,3,.50f},{-2.92f,3,-.50f},{-2.92f,2,.50f},{-2.92f,2,-.50f},
 {-3,3,.50f},{-3,3,-.50f},{-3,2,.50f},{-3,2,-.50f}};
 const int faces[5][4]={{0,1,2,3},{4,0,6,2},{1,5,3,7},{4,5,0,1},{2,3,6,7}};
 for(int i=0;i<5;i++)for(int j=0;j<6;j++){
  int k=(int[]){0,2,1,1,2,3}[j];Vec a=p[faces[i][k]];
  Rect r=i?(Rect){706,736,i<3?2:16,i<3?16:2}:(Rect){640,736,64,64};
  *dst++=(Vertex){{a.x,a.y,a.z,k&1,k>>1},r,0,0,0,1,i?rgb(47,32,0)&0xffffff:rgb(88,45,6)&0xffffff};
 }
}
static void clockTexture(const char*time){
 static char last[8];static int ready;
 if(ready&&!strcmp(time,last))return;
 if(!ready){
#ifndef __SWITCH__
  FILE*f=fopen("time.bin","rb");if(!f)return;fread(clockArt,sizeof clockArt,1,f);fclose(f);
#endif
  glTexSubImage2D(GL_TEXTURE_2D,0,706,736,16,16,GL_RGBA,GL_UNSIGNED_BYTE,clockArt+65*256);
  uv[CLOCK_ICON]=(Rect){724,736,16,16};ready=1;
 }
 memcpy(last,time,6);
 int minutes=time[0]=='-'?720:((time[0]-48)*10+time[1]-48)*60+(time[3]-48)*10+time[4]-48;
 int frame=((minutes+720)*64+720)/1440%64;
 const U*icon=clockArt+256*frame;static U plate[4096];
 for(int y=0;y<64;y++)for(int x=0;x<64;x++){
  int edge=31-abs(x-31);if(x>31)edge++;
  int dy=y<32?y:63-y;if(dy<edge)edge=dy;
  U c=clockArt[64*256+16*(y/4)+x/4]|0xff000000;
  if(edge<5)c=clockArt[65*256+16*(y/4)+x/4];
  if(edge<1||edge==5)c=rgb(65,36,19);
  else if(x==1||y==1)c=rgb(252,216,142);
  else if(x==62||y==62)c=rgb(121,71,37);
  if(x>=12&&x<52&&y>=6&&y<46){
   U v=icon[((y-6)*16/40)*16+(x-12)*16/40];if(v>>24)c=v;
  }
  if(x>=8&&x<56&&y>=44&&y<58)c=rgb(50,28,21);
  plate[y*64+x]=c;
 }
 const unsigned short digits[]={31599,11415,29671,29647,23497,31183,31215,29257,31727,31695};
 for(int j=0;j<5;j++){
  int bits=time[j]==':'?1040:time[j]=='-'?448:digits[time[j]-48];
  for(int n=0;n<15;n++)if(bits&(1<<(14-n)))for(int a=0;a<2;a++)for(int b=0;b<2;b++)
   plate[(46+2*(n/3)+a)*64+11+9*j+2*(n%3)+b]=rgb(255,235,167);
 }
 glTexSubImage2D(GL_TEXTURE_2D,0,640,736,64,64,GL_RGBA,GL_UNSIGNED_BYTE,plate);
 glTexSubImage2D(GL_TEXTURE_2D,0,724,736,16,16,GL_RGBA,GL_UNSIGNED_BYTE,icon);
}
