#ifdef __SWITCH__
asm(".pushsection .rodata.cat,\"a\"\n.balign 16\ncatPixels:\n.incbin \"cat.bin\"\n.popsection\n");
extern const U catPixels[];
#else
static U catPixels[64*32];
#endif
static float attention;
static float catX=1,catZ=3.49f,catBase=.5625f,catYaw,standing,stride,ground=.5625f;
static void walkPose(void){
 float t=catWalk?fmodf(seconds,54.f):0;
 if(preview&&setting==26)t=0;
 // Jump from the long side of the mattress, walk down the empty aisle and return.
 float away=ease((t-11)*1.6f)-ease((t-30)*1.6f);
 float forward=clamp((t-13)/5,0,1),back=clamp((t-24)/5,0,1);
 float jump=4*away*(1-away);
 standing=ease(t-9)-ease(t-31);
 catX=1-2.32f*(forward-back);
 catZ=3.49f-1.42f*away;
 ground=away>.5f?.008f:.5625f;
 catBase=.5625f*(1-away)+.008f*away+.42f*jump;
 catYaw=PI*(-.5f*ease(t-10)-.5f*ease(t-12)+ease((t-21)*.6f)+.5f*ease(t-29)-.5f*ease(t-31));
 stride=((t>13&&t<18)||(t>24&&t<29))?sinf(4*PI*t):0;
}
static Vec catPoint(float x,float y,float z){
 float co=cosf(catYaw),si=sinf(catYaw);
 return (Vec){catX+x*co-z*si,catBase+y,catZ+x*si+z*co};
}
static bool catHit,checkCat;

// The camera is at (0,1.62,.65) while exploring. Intersect the mattress
// and frame in world space, including both halves of the bed.
static bool lookingAtBed(void){
 if(pitch>=0||fabsf(yaw)<PI*.5f)return false;
 float dz=-cosf(yaw),dx=-sinf(yaw),dy=tanf(pitch);
 if(dx<-.00001f||dz<=0)return false;
 float near=(3.f-.65f)/dz,far=(4.f-.65f)/dz;
 float t=fmaxf(near,(.5625f-1.62f)/dy);
 if(t>far||dx*t>2.f)return false;
 float height=1.62f+dy*t;
 if(height>=.1875f)return true;
 // Below the frame only the two front feet can be seen from this camera.
 if(height<0)return false;
 float end=fminf((3.1875f-.65f)/dz,-1.62f/dy);
 return dx*t<=.1875f||dx*end>=1.8125f;
}

// With positive depth the signs of the projected edges at the crosshair
// are unchanged by perspective division. Test the actual animated quads.
static bool centeredFace(Vec *corners,int a,int b,int c,int d){
 int order[]={a,b,d,c};
 P v[4];
 for(int i=0;i<4;i++){
  Vec p=corners[order[i]];
  v[i]=view((P){p.x,p.y,p.z,0,0});
  if(v[i].z<=.06f)return false;
 }
 int signs=0;
 for(int i=0;i<4;i++){
  P p=v[i],q=v[(i+1)%4];
  float cross=p.x*q.y-p.y*q.x;
  signs|=cross>0?1:cross<0?2:0;
  if(signs==3)return false;
 }
 return signs!=0;
}

static void updateAttention(float dt,bool freeLook){
 static float gaze;
 gaze=freeLook&&catHit?fminf(.2f,gaze+dt):0;
 attention=clamp(attention+(gaze>.13f?1.18f:-.65f)*dt,0,1);
}
static GLuint catBuffer;
static Vertex fur[36*20];
static int nf;
static void catInit(void){
#ifndef __SWITCH__
 FILE*f=fopen("cat.bin","rb");if(!f)return;fread(catPixels,sizeof catPixels,1,f);fclose(f);
#endif
 glTexSubImage2D(GL_TEXTURE_2D,0,960,800,64,32,GL_RGBA,GL_UNSIGNED_BYTE,catPixels);
 U mask[32*16];
 for(int j=0;j<16;j++)for(int i=0;i<32;i++){
  float x=(i-15.5f)/16,y=(j-7.5f)/8;
  mask[j*32+i]=rgba(138*ease(1.65f*(1-x*x-y*y)),31,9,13);
 }
 glTexSubImage2D(GL_TEXTURE_2D,0,960,832,32,16,GL_RGBA,GL_UNSIGNED_BYTE,mask);
 glGenBuffers(1,&catBuffer);
}
static void patch(Vec*corners,int a,int b,int c,int d,int u,int v,int w,int h,float shade){
 if(checkCat&&!catHit)catHit=centeredFace(corners,a,b,c,d);
 int ids[]={a,b,c,c,b,d};
 for(int j=0;j<6;j++){
  int k=ids[j];Vec p=corners[k];
  fur[nf++]=(Vertex){{p.x,p.y,p.z,k==b||k==d,k==c||k==d},{960+u,800+v,w,h},0,0,0,1,
    rgb(76*shade,30*shade,0)&0xffffff};
 }
}
// Local model units are cat skin pixels. Positive local Z points toward the viewer.
static void part(float x,float y,float z,float w,float h,float depth,int u,int v,int tw,int th,int D,float turn,float pitch,int body){
 Vec p[8];float co=cosf(turn),si=sinf(turn),cp=cosf(pitch),sp=sinf(pitch);
 for(int i=0;i<8;i++){
  float X=(i&1?-.5f:.5f)*w,Y=(i&2?-.5f:.5f)*h,Z=(i&4?-.5f:.5f)*depth;
  float f=Z*cp-Y*sp,up=Y*cp+Z*sp;
  p[i]=catPoint(.05f*(x+X*co+f*si),.05f*(y+up+standing*4.2f),-.05f*(z+f*co-X*si));
 }
 if(body){
  patch(p,4,0,5,1,20,6,6,16,1.04f);
  patch(p,0,2,1,3,30,6,6,16,.91f);
  patch(p,6,4,7,5,26,6,4,16,.8f);
  patch(p,4,0,6,2,26,0,4,6,.86f);
  patch(p,1,5,3,7,30,0,4,6,.82f);
  return;
 }
 patch(p,0,1,2,3,u+D,v+D,tw,th,.97f);
 patch(p,5,4,7,6,u+2*D+tw,v+D,tw,th,.76f);
 patch(p,4,0,6,2,u,v+D,D,th,.87f);
 patch(p,1,5,3,7,u+D+tw,v+D,D,th,.85f);
 patch(p,4,5,0,1,u+D,v,tw,D,1.06f);
 patch(p,2,3,6,7,u+D+tw,v,tw,D,.7f);
}
static void bedCat(bool freeLook){
 catHit=false;
 if(!catBuffer)return;
 walkPose();
 P q=view((P){catX,catBase+.26f+.21f*standing,catZ,0,0});
 if(q.z<-.98f||fabsf(q.x)>q.z+1.6f||fabsf(q.y)>.57f*q.z+1.3f)return;
 checkCat=freeLook&&q.z>0&&fabsf(q.x)<.85f&&fabsf(q.y)<.85f;
 nf=0;
 Ui plane[4];int shadow=1;
 for(int k=0;k<4;k++){
  Vec shadowPoint=catPoint(k&1?.64f:-.68f,0,k&2?-.36f:.36f);
  P p=view((P){shadowPoint.x,ground+.003f,shadowPoint.z,0,0});
  if(p.z<.1f){shadow=0;break;}
  P v=proj(p);
  plane[k]=(Ui){2*v.x,2*v.y,1.001877f-.120113f*v.z,k&1?992:960,k&2?848:832,~0u};
 }
 if(shadow)for(int j=0;j<6;j++)ui[used++]=plane[(int[]){0,2,1,1,2,3}[j]];
 float breath=.12f*sinf(seconds*2.35f),wake=fmaxf(standing,ease(attention));
 float nod=3.88f+wake*2.35f+breath*.4f,turn=-.23f+.12f*wake;
 float twitch=.38f*powf(fmaxf(0,cosf(seconds*1.6f)),8);
 float cycle=fmodf(seconds,34.f);
 float stretch=sceneEffects?(1-wake)*ease((cycle-24.f)*.9f)*ease((28.f-cycle)*.9f):0;
 float groom=sceneEffects?(1-standing)*wake*ease(cycle-10.f)*ease(15.f-cycle):0;
 nod+=stretch*.55f-groom*(.46f+.32f*cosf(seconds*6));
 turn+=.28f*groom;
 // Tucked paws, body and two hinged tail segments.
 if(standing>.02f){
  for(int j=0;j<4;j++){
   float step=stride*((j==0||j==3)?1:-1);
   part((j<2?4.7f:-6.1f)+step*1.65f,-2.1f*standing+fmaxf(step,0)*.64f,
        (j&1)?1:-2.5f,1.8f,4.2f*standing,1.8f,40,0,2,10,2,0,0,0);
  }
 }else for(int i=0;i<2;i++)part(5.2f+i*2.25f,1+(i?groom*2.6f:0),2.4f+stretch*1.4f+(i?groom*1.8f:0),2,2,5,40,0,2,10,2,0,0,0);
 part(-.9f,2.4f+breath*.5f,-.8f,15,4.8f+breath,5.6f,0,0,0,0,0,0,0,1);
 part(-8.8f,.59f,.9f,1.1f,1.1f,6,0,15,1,8,1,.08f,0,0);
 float swing=.06f*sinf(seconds*2.1f)+twitch;
 part(-8.56f+3*cosf(swing),.62f,3.9f-3*sinf(swing),1.1f,1.1f,6,4,15,1,8,1,PI*.5f+swing,0,0);
 // Head and features share one rotating pivot.
 float hx=6.1f,hz=1.44f;
 part(5.43f,3.65f+.58f*wake,.25f,3.5f,2.4f,3.2f,20,0,4,16,6,0,0,0);
 #define HEAD(X,Y,Z,tw,th,D,U,V,I,J,K) part(hx+(X)*cosf(turn)+(Z)*sinf(turn),nod+(Y),hz+(Z)*cosf(turn)-(X)*sinf(turn),tw,th,D,U,V,I,J,K,turn,0,0)
 HEAD(0,0,0,5,4,5,0,0,5,4,5);
 HEAD(0,-.94f,2.95f,3,1.9f,1,0,24,3,2,2);
 for(int i=-1;i<=1;i+=2){
  HEAD(i*1.94f,2.42f+.18f*twitch,-.46f,1,1.3f,2,i<0?0:6,10,1,1,2);
  if(wake<.38f||fmodf(seconds,4.9f)<.12f){
   HEAD(i*1.02f,.51f,2.51f,2.04f,1.04f,.035f,4,0,2,1,1);
   int start=nf;
   HEAD(i*1.1f,.26f,2.54f,1.3f,.29f,.03f,1,25,1,1,1);
   for(int j=start;j<nf;j++)fur[j].radiance=rgb(24,7,0)&0xffffff;
  }
 }
 #undef HEAD
 glBindBuffer(GL_ARRAY_BUFFER,catBuffer);
 glBufferData(GL_ARRAY_BUFFER,nf*sizeof(Vertex),fur,GL_STREAM_DRAW);
 glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),0);
 glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)12);
 glVertexAttribPointer(2,4,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)20);
 glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)36);
 glVertexAttribPointer(4,4,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(Vertex),(void*)52);
 glDrawArrays(GL_TRIANGLES,0,nf);
}
