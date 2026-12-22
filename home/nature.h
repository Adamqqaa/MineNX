#ifdef __SWITCH__
asm(".pushsection .rodata.bee,\"a\"\n.balign 16\nbeePixels:\n.incbin \"bee.bin\"\n.popsection\n");
extern const U beePixels[];
#else
static U beePixels[4096];
#endif
static void natureInit(void){
#ifndef __SWITCH__
 FILE*f=fopen("bee.bin","rb");if(!f)return;fread(beePixels,sizeof beePixels,1,f);fclose(f);
#endif
 glTexSubImage2D(GL_TEXTURE_2D,0,960,736,64,64,GL_RGBA,GL_UNSIGNED_BYTE,beePixels);
}
static void droplets(void){
 if(cy<=0||rain<.03f)return;
 for(int i=0;i<64;i++){
  float t=fmodf(seconds*(.18f+.013f*(i%11))+i*.613f,1);
  float run=ease((t-.35f)*1.7f);
  float x=-1.93f+3.86f*((i*37)%67)/66.f;
  float y=1.16f+2.78f*((i*23)%65)/64.f-run*(.14f+.065f*(i%7));
  if(y<1.04f)continue;
  P pt=view((P){x,y,-4.5f,0,0});if(pt.z<.4f)continue;
  P q=proj(pt);int l=q.x*2,b=q.y*2;
  if(l<0||l>=1280||b<0||b>=720)continue;
  int w=clamp(17*q.z,2,6),len=(int)(w*(1+run*5));
  float alpha=rain*ease(t*7)*ease((1-t)*5)*(1-.36f*dark);
  float z=1.001877f-.120113f*q.z;
  quad(-1,l,b-len,w-1,len,z,rgba(alpha*48,167,210,255));
  quad(-1,l,b,w,w,z,rgba(alpha*148,108,158,201));
  quad(-1,l,b,w-1,w/2,z,rgba(alpha*210,228,249,255));
 }
}
typedef struct {float x,y,z,c,s,scale;int alpha;} Bee;
static void beeFace(Bee b,Vec o,Vec right,Vec down,int u,int v,int w,int h,int light){
 Ui point[4];if(used+6>8192)return;
 for(int j=0;j<4;j++){
  int i=j&1,k=j>>1;
  float x=(o.x+i*right.x+k*down.x)*b.scale,z=(o.z+i*right.z+k*down.z)*b.scale;
  P p=view((P){b.x+x*b.c+z*b.s,b.y+(o.y+i*right.y+k*down.y)*b.scale,b.z+z*b.c-x*b.s,0,0});
  if(p.z<.2f)return;
  P q=proj(p);
  point[j]=(Ui){2*q.x,2*q.y,1.001877f-.120113f*q.z,960+u+w*i,736+v+h*k,rgba(b.alpha,light,light,light)};
 }
 for(int j=0;j<6;j++)ui[used++]=point[(int[]){0,2,1,1,2,3}[j]];
}
static void beeWing(Bee b,int side,float flap){
 beeFace(b,(Vec){side*2,3,2},(Vec){side*7*cosf(flap),7*sinf(flap),0},(Vec){0,0,-6},8,18,7,6,255);
}
static void gardenVisitor(int passing){
 if(cy<=0||dark>.75f||rain>.8f)return;
 float t=seconds*.37f,day=ease(1-dark/.75f)*ease(1-rain/.8f);
 float angle=atan2f(1.45f*cosf(t),.68f*cosf(2*t+.45f));
 Bee b={2.9f+1.45f*sinf(t)+3*(1-day),1.72f+.32f*sinf(t*2+.6f)+.09f*sinf(4*seconds),
 -9.35f+.34f*sinf(2*t+.45f),cosf(angle),sinf(angle),.054f,(int)(255*day)};
 if(passing){
  float u=fmodf(seconds+9,49)/13;
  if(u>1)return;
  b.x=-6+12*u;b.z=-11.2f+.62f*sinf(9*u);
  b.y=1.42f+.22f*cosf(13*u);b.scale=.048f;
  angle=atan2f(12,5.58f*cosf(9*u));b.c=cosf(angle);b.s=sinf(angle);
  b.alpha*=ease(u*7)*ease((1-u)*7);
 }
 float dx=cam.x-b.x,dz=cam.z-b.z;
 float x=(dx*b.c-dz*b.s)/b.scale,z=(dx*b.s+dz*b.c)/b.scale,y=(cam.y-b.y)/b.scale;
 float flap=.49f+.79f*sinf(seconds*48);
 int side=x>0?1:-1;
 beeWing(b,-side,flap);
 for(int sign=-1;sign<=1;sign+=2){
  beeFace(b,(Vec){sign*1.25f,5.5f,6.6f},(Vec){sign*3,0,0},(Vec){0,-2,-1.7f},sign>0?6:5,sign>0?6:3,sign>0?3:-3,2,245);
  for(int j=0;j<3;j++)
   beeFace(b,(Vec){sign*2.35f,-3.45f,3-j*2.5f},(Vec){sign*.4f,0,-1},(Vec){sign*.35f,-1.65f,-.48f},27,3,1,3,210);
 }
 if(y>3.5f||y< -3.5f)beeFace(b,(Vec){-3.5f,y>0?3.5f:-3.5f,-5},(Vec){7,0,0},(Vec){0,0,10},y>0?10:17,0,7,10,y>0?255:174);
 if(fabsf(x)>3.5f)beeFace(b,(Vec){side*3.5f,3.5f,-5},(Vec){0,0,10},(Vec){0,-7,0},0,10,10,7,223);
 if(fabsf(z)>5)beeFace(b,(Vec){-3.5f,3.5f,z>0?5:-5},(Vec){7,0,0},(Vec){0,-7,0},z>0?10:27,10,7,7,244);
 beeWing(b,side,flap);
}
static void gardenBee(void){
 gardenVisitor(0);
 if(sceneEffects)gardenVisitor(1);
}
