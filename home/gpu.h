#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include "sky21.h"
static EGLDisplay display;
static EGLSurface surface;
static EGLContext context;
static int smoothing=1,stats,fps;
static bool initDisplay(void){
 display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
 if(display==EGL_NO_DISPLAY||!eglInitialize(display,0,0)||!eglBindAPI(EGL_OPENGL_ES_API))return false;
 EGLConfig cfg;EGLint n=0;
 EGLint attr[]={EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_DEPTH_SIZE,24,EGL_STENCIL_SIZE,8,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,EGL_SURFACE_TYPE,
#ifdef __SWITCH__
 EGL_WINDOW_BIT,
#else
 EGL_PBUFFER_BIT,
#endif
 EGL_NONE};
 if(!eglChooseConfig(display,attr,&cfg,1,&n)||!n)return false;
#ifdef __SWITCH__
#ifdef MINENX_HOME
 surface=eglCreateWindowSurface(display,cfg,&homeWindow,NULL);
#else
 surface=eglCreateWindowSurface(display,cfg,nwindowGetDefault(),NULL);
#endif
#else
 EGLint size[]={EGL_WIDTH,1280,EGL_HEIGHT,720,EGL_NONE};
 surface=eglCreatePbufferSurface(display,cfg,size);
#endif
 if(!surface)return false;
 EGLint ca[]={EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};
 context=eglCreateContext(display,cfg,EGL_NO_CONTEXT,ca);
 if(!context||!eglMakeCurrent(display,surface,surface,context))return false;
 eglSwapInterval(display,1);
 return true;
}
static void finishDisplay(void){
 if(display){
 eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
 if(context)eglDestroyContext(display,context);
 if(surface)eglDestroySurface(display,surface);
 eglTerminate(display);}
}
#define ATLAS 1024
#define NIMG (sizeof(tex)/sizeof(tex[0]))
typedef struct {float x,y,w,h;} Rect;
enum { MAP_FIRST=NIMG+316, MAP_TILES=4 };
enum { SLEEVE=MAP_FIRST+MAP_TILES };
static Rect uv[SLEEVE+1];
static Rect mapTile(int i){return (Rect){960,1024+64*i,64,64};}
#ifdef __SWITCH__
asm(".pushsection .rodata.cartography,\"a\"\n.balign 16\nmapPixels:\n.incbin \"worldmap.bin\"\n.popsection\n");
extern const U mapPixels[];
#else
static U mapPixels[256*64];
#endif
static GLuint skyProgram;
static GLint skyAngle,skyNight,skyWeather;
static GLuint image,mesh,indices,program,overlay,stream;
static GLint dayBeam,uCam,uAngle,uFx,uAnim,uArt,uLight,uPalette,uFilter,uCloudAnim,uCloudPass,uCloudTint;
typedef struct {P point;Rect rect;float light,glow,tag,frames;U radiance;} Vertex;
typedef struct {P point;uint16_t rect[4];uint8_t shade,pad,tag,frames;U radiance;} Compact;
_Static_assert(sizeof(Compact)==36,"vertex format");
static Compact packVertex(Vertex v){
 Compact p={v.point,{v.rect.x,v.rect.y,v.rect.w,v.rect.h},0,0,v.tag,v.frames,v.radiance};
 if(v.tag==6)p.shade=(uint8_t)(100*v.light+.5f);
 return p;
}
static void packAsset(Compact*dst,const unsigned char *src,int n){
 for(int i=0;i<n;i++){
  Vertex v;memcpy(&v,src+i*sizeof v,sizeof v);dst[i]=packVertex(v);
 }
}
typedef struct {float x,y,z,u,v;U color;} Ui;
static Ui ui[8192];
static int used;
static char error[512];
#ifdef __SWITCH__
asm(".pushsection .rodata.glass,\"a\"\n.balign 16\nlighting:\n.incbin \"lighting.bin\"\nglass:\n.incbin \"glass.bin\"\n.popsection\n");
extern const U lighting[],glass[];
#else
static U lighting[4*COUNT],glass[256];
#endif
static const char *skyVS=
"precision highp float;attribute vec3 pos;uniform vec4 angle;uniform float night;uniform vec2 weather;varying highp vec2 uv;varying highp vec4 area;varying mediump vec3 extra;"
"void main(){gl_Position=vec4(pos.xy,.999999,1.);float sx=pos.x/.99375;float d=angle.z-pos.y*.566*angle.w;area=vec4(d*angle.x+sx*angle.y,0.,0.,0.);uv=vec2(sx*angle.x-d*angle.y,pos.y*.566*angle.z+angle.w);extra=vec3(night,weather);return;}"
;
static const char *skyFS=
"precision highp float;uniform sampler2D atlas;uniform vec4 celestial;uniform vec2 storm;varying highp vec2 uv;varying highp vec4 area;varying mediump vec3 extra;"
"void main(){float h=smoothstep(-.08,.55,uv.y);"
"vec3 low=mix(vec3(.76,.89,1.),vec3(.13,.19,.34),extra.x);"
"vec3 high=mix(vec3(.31,.61,.98),vec3(.025,.045,.14),extra.x);"
"low=mix(low,vec3(1.,.63,.37),extra.z);high=mix(high,vec3(.39,.35,.66),extra.z*.65);"
"vec3 sky=mix(low,high,h);"
"vec2 ray=uv/max(.15,area.x);"
"if(extra.x>.55){"
"vec2 st=mod(floor(ray*230.),vec2(256.,64.));"
"float star=texture2D(atlas,(vec2(768.5,1984.5)+st)/vec2(1024.,2560.)).r;"
"sky+=vec3(star*.78*extra.x);"
"if(celestial.w<1.){"
"vec2 m=ray-vec2(-.36+.78*celestial.w,.44-.22*celestial.w);"
"float trail=abs(m.y+.282*m.x);"
"if(m.x<.003&&m.x>-.125&&trail<.0026)sky+=vec3(.79,.89,1.)*(1.+m.x*8.)*extra.x;"
"}"
"}"
"vec2 disk=(ray-celestial.xy)*vec2(1.,-1.);"
"float halo=max(0.,1.-dot(disk,disk)*5.);"
"sky+=halo*halo*vec3(.27,.14,.045)*(1.-extra.x);"
"vec2 q=floor(disk*98.+16.);"
"if(min(q.x,q.y)>=0.&&max(q.x,q.y)<32.){"
"vec3 c=texture2D(atlas,(vec2(64.5+32.*celestial.z,1984.5)+q)/vec2(1024.,2560.)).rgb;"
"sky=all(lessThan(abs(q-15.5),vec2(4.)))?c:sky+c*.55;"
"}"
"sky=mix(sky,vec3(.51,.58,.65)*(1.-.75*extra.x),extra.y*.87);"
"if(storm.x>.01){"
"float y=floor(ray.y*150.);"
"float dx=abs(ray.x-.155*storm.y-.0018*abs(mod(y,16.)-8.)-.00063*y-.0019*abs(mod(y,6.)-3.));"
"sky+=storm.x*vec3(.46,.52,.72)*(dx<.0035?3.:1.);"
"}"
"gl_FragColor=vec4(sky,1.);return;}"
;
static const char *vs=
"precision highp float;attribute vec3 pos;attribute vec2 tc;attribute vec4 rect;attribute vec4 info;attribute vec4 radiance;"
"uniform vec4 windowLight;uniform vec3 camera;uniform vec4 angle,fx,anim,art;uniform float night;uniform highp vec3 palette[4];uniform vec2 cloudAnim;uniform highp vec2 storm;"
"varying highp vec2 uv;varying highp vec4 area;varying mediump vec3 light;varying mediump vec3 extra;"
"void main(){vec3 v=pos;float id=info.z;area=rect;"
"if(id==fx.x && id>0.0){float s=id==2.?-1.:1.;vec2 pivot=vec2(.5625,-3.9375*s);vec2 h=v.yz-pivot;v.yz=vec2(h.x*fx.y+h.y*fx.z*s,-h.x*fx.z*s+h.y*fx.y)+pivot;}"
"if(id==3.0){float a=fx.w*4.71238898;vec2 d=v.xz-vec2(4.5,.5);v.xz=vec2(d.x*cos(a)-d.y*sin(a),d.x*sin(a)+d.y*cos(a))+vec2(4.5,.5);v.y+=fx.w*.5;}if(id==4.0)area=art;"
"if(id==8.&&storm.y>0.){vec2 pivot=vec2(sign(v.x)*2.5,v.z<0.?3.:4.);"
"float a=.034*sin(1.59534*storm.y+sign(v.x)*1.3+sign(v.z));"
"vec2 r=v.xy-pivot;v.xy=pivot+mat2(cos(a),sin(a),-sin(a),cos(a))*r;}"
"if(id==6.0){float bx=tc.x+cloudAnim.x;bx=mod(bx+256.,512.)-256.;v=vec3(pos.x+bx,cloudAnim.y+pos.y,pos.z+tc.y);}"
"if(info.w>1.0)area.y+=area.w*(info.w==8.0?anim.x:(info.w==4.0?anim.y:anim.z));"
"uv=tc;vec3 p=v-camera;float d=dot(p.xz,-angle.yx);float z=dot(vec2(p.y,d),angle.wz);"
"gl_Position=vec4((p.x*angle.x-p.z*angle.y)*.99375,(p.y*angle.z-d*angle.w)*1.76666667,z*1.001877-.120113,z);"
"if(id==6.){light=vec3(info.x/100.);extra=vec3(0.);return;}vec4 l=radiance*2.;float outside=step(v.z,-4.95);"
"light=l.x*palette[0]+l.w*palette[1]+l.y*vec3(1.06,.71,.37)+l.z*vec3(1.15,.59,.22)*anim.w;"
"if(id==7.&&storm.y>0.){float wave=sin(v.x*1.6+v.z*2.4+storm.y*2.45437);light+=vec3(.055,.085,.11)*wave*(1.-night*.7);}"
"if(outside<.5&&windowLight.z>0.){"
"float reach=max(v.z+4.5,0.);vec2 hit=v.xy+reach*windowLight.xy;"
"float beam=clamp(2.42-abs(hit.x),0.,1.)*clamp(1.95-abs(hit.y-2.55),0.,1.);"
"light+=windowLight.z*(.06+beam*.34)*vec3(1.,.51+windowLight.y*.31,.22+windowLight.y*.4)*min(1.,l.x*1.6);}"
"if(outside>.5){float k=windowLight.w;"
"if(k>2.5)light*=vec3(.87,.99,1.18);else if(k>1.5)light*=vec3(1.14,.81,.58);"
"else if(k>.5)light*=vec3(.94,1.09,.92);}"
"if(l.x>1.92)light=palette[2];"
"light+=storm.x*vec3(.32,.38,.56)*(.26+.74*outside);extra=vec3(id==5.?1.:0.,night,outside*smoothstep(16.,51.,-v.z)*.72);}";
static const char *fs=
"#extension GL_OES_standard_derivatives : enable\n"
"precision highp float;varying highp vec2 uv;varying highp vec4 area;varying mediump vec3 light;varying mediump vec3 extra;uniform sampler2D atlas;uniform float soft;uniform highp vec3 palette[4];uniform highp vec4 celestial;uniform highp vec2 storm;uniform float cloudPass;uniform vec4 cloudTint;"
"void main(){if(cloudPass>.5){gl_FragColor=vec4(cloudTint.rgb*light+storm.x*.54,1.0);return;}vec2 p=fract(uv)*area.zw;"
"vec2 width=clamp(fwidth(uv)*area.zw*1.25,vec2(.001),vec2(1.));"
"vec2 a=fract(p);vec2 b=clamp((a-.5)/width+.5,0.,1.);"
"vec2 coord=floor(p+.5)+clamp((fract(p+.5)-.5)/width,-.5,.5);"
"coord=mix(floor(p)+.5,coord,soft);"
"vec4 c=texture2D(atlas,(area.xy+clamp(coord,vec2(.5),area.zw-.5))/vec2(1024.,2560.));"
"if(extra.x>.5){vec2 tile=fract(uv);float edge=step(.437, max(abs(tile.x-.5),abs(tile.y-.5)));"
"vec3 tint=mix(vec3(.61,.86,1.),vec3(.45,.65,.93),extra.y);"
"gl_FragColor=vec4(mix(tint,c.rgb,.24*c.a),.04+c.a*mix(.45,.22,edge));return;}"
"if(c.a<.38)discard;gl_FragColor=vec4(mix(c.rgb*light,palette[3],extra.z),1.);}";
static const char *uvs=
"attribute vec3 pos;attribute vec2 tc;attribute vec4 tint;varying highp vec2 v;varying lowp vec4 c;"
"void main(){gl_Position=vec4(pos.x/640.-1.,1.-pos.y/360.,pos.z,1.);v=tc/vec2(1024.,2560.);c=tint;}";
static const char *ufs=
"precision highp float;varying highp vec2 v;varying lowp vec4 c;uniform sampler2D atlas;"
 "void main(){vec4 t=texture2D(atlas,(floor(abs(v)*vec2(1024.,2560.))+.5)/vec2(1024.,2560.));if(v.y<0.&&t.r<.9)discard;t*=c;if(t.a<=0.)discard;gl_FragColor=vec4(t.rgb,t.a);}";
// Shared by all terrain and room vertices. Only update when the sky changes.
static void sceneLighting(float night,float rain,float dusk){
 static float previousNight=-1,previousRain=-1,previousDusk=-1;
 if(night==previousNight&&rain==previousRain&&dusk==previousDusk)return;
 previousNight=night;
 previousRain=rain;
 previousDusk=dusk;
 float direct=1-.88f*rain;
 float clouds=1-.56f*rain;
 float palette[4][3]={
  {(.99f-.68f*night)*(1-.31f*rain)*(1+.12f*dusk),
   (.97f-.56f*night)*(1-.22f*rain)*(1-.13f*dusk),
   (.99f-.37f*night)*(1-.10f*rain)*(1-.18f*dusk)},
  {(1-.80f*night)*(1+.48f*dusk)*direct,
   (.945f-.595f*night)*(1-.28f*dusk)*direct,
   (.81f-.26f*night)*(1-.58f*dusk)*direct},
  {(1-.23f*night)*clouds,(1-.14f*night)*clouds,(.85f+.50f*night)*clouds},
  {.78f-.67f*night+.27f*dusk,.89f-.71f*night+.04f*dusk,1-.64f*night-.19f*dusk}
 };
 glUniform3fv(uPalette,4,&palette[0][0]);
}
static GLuint compile(GLenum type,const char *src){
 GLuint s=glCreateShader(type);glShaderSource(s,1,&src,NULL);glCompileShader(s);
 GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){glGetShaderInfoLog(s,sizeof error,0,error);return 0;}return s;
}
static GLuint linkShaders(const char *v,const char *f,int hud){
 GLuint a=compile(GL_VERTEX_SHADER,v),b=compile(GL_FRAGMENT_SHADER,f);
 if(!a||!b)return 0;
 GLuint p=glCreateProgram();glAttachShader(p,a);glAttachShader(p,b);
 glBindAttribLocation(p,0,"pos");glBindAttribLocation(p,1,"tc");glBindAttribLocation(p,2,hud?"tint":"rect");if(!hud){glBindAttribLocation(p,3,"info");glBindAttribLocation(p,4,"radiance");}
 glLinkProgram(p);glDeleteShader(a);glDeleteShader(b);
 GLint ok;glGetProgramiv(p,GL_LINK_STATUS,&ok);if(!ok){glGetProgramInfoLog(p,sizeof error,0,error);return 0;}return p;
}
#include "mantle.h"
#include "sectors.h"
#ifdef __SWITCH__
asm(".pushsection .rodata.views,\"a\"\n.balign 16\nviews:\n.incbin \"sectors.bin\"\n.popsection\n");
extern const unsigned char views[];
#else
static unsigned char views[SECTOR_BYTES];
#endif
static int initGL(void){
#ifndef __SWITCH__
 FILE*vf=fopen("sectors.bin","rb");if(!vf||fread(views,1,sizeof views,vf)!=sizeof views)return 0;fclose(vf);
 FILE *f=fopen("lighting.bin","rb");fread(lighting,1,sizeof lighting,f);fclose(f);
 f=fopen("glass.bin","rb");fread(glass,1,sizeof glass,f);fclose(f);
#endif
 program=linkShaders(vs,fs,0);if(!program)return 0;
 overlay=linkShaders(uvs,ufs,1);if(!overlay)return 0;
 uCam=glGetUniformLocation(program,"camera");uAngle=glGetUniformLocation(program,"angle");uFx=glGetUniformLocation(program,"fx");
 uAnim=glGetUniformLocation(program,"anim");uArt=glGetUniformLocation(program,"art");uPalette=glGetUniformLocation(program,"palette[0]");uLight=glGetUniformLocation(program,"night");uFilter=glGetUniformLocation(program,"soft");
 skyProgram=linkShaders(skyVS,skyFS,0);if(!skyProgram)return 0;
 skyAngle=glGetUniformLocation(skyProgram,"angle");
 skyWeather=glGetUniformLocation(skyProgram,"weather");
 skyNight=glGetUniformLocation(skyProgram,"night");
 skyStorm=glGetUniformLocation(skyProgram,"storm");
 dayBeam=glGetUniformLocation(program,"windowLight");
 uSky=glGetUniformLocation(skyProgram,"celestial");uStorm=glGetUniformLocation(program,"storm");
 uCloudAnim=glGetUniformLocation(program,"cloudAnim");uCloudPass=glGetUniformLocation(program,"cloudPass");uCloudTint=glGetUniformLocation(program,"cloudTint");
 U *atlas=calloc(ATLAS*512,4);if(!atlas)return 0;atlas[0]=0xffffffff;
 int x=2,y=0,line=1;
 for(unsigned i=0;i<NIMG;i++){
 Tex t=tex[i];int height=t.h*t.frames;
 if(x+t.w>ATLAS){x=0;y+=line+2;line=0;}
 if(y+height>512){free(atlas);return 0;}
 uv[i]=(Rect){x,y,t.w,t.h};
 for(int h=0;h<height;h++)memcpy(atlas+(y+h)*ATLAS+x,raw+t.offset+t.w*h,t.w*4);
 x+=t.w+2;if(height>line)line=height;
 }
 glGenTextures(1,&image);glBindTexture(GL_TEXTURE_2D,image);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,ATLAS,2560,0,GL_RGBA,GL_UNSIGNED_BYTE,NULL);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,ATLAS,512,GL_RGBA,GL_UNSIGNED_BYTE,atlas);free(atlas);glTexSubImage2D(GL_TEXTURE_2D,0,0,992,16,16,GL_RGBA,GL_UNSIGNED_BYTE,glass);
#ifndef __SWITCH__
 FILE*mf=fopen("worldmap.bin","rb");if(!mf||fread(mapPixels,1,sizeof mapPixels,mf)!=sizeof mapPixels)return 0;fclose(mf);
#endif
 for(int i=0;i<MAP_TILES;i++)uv[MAP_FIRST+i]=mapTile(i);
 glTexSubImage2D(GL_TEXTURE_2D,0,960,1024,64,256,GL_RGBA,GL_UNSIGNED_BYTE,mapPixels);
 _Static_assert(COUNT*4<65536,"index overflow");
 Compact *data=malloc((WILD_OFFSET+WILD_COUNT)*sizeof(Compact));if(!data)return 0;
 for(int i=0;i<COUNT;i++){
 const Face *q=&world[i];int tile=-1;
 if(q->id==58||q->id==102){
  float center=0;for(int j=0;j<4;j++)center+=q->pts[j].x*.25f;
  tile=(int)floorf(2-center);
 }
 for(int j=0;j<4;j++){
 P p=q->pts[j];Rect r=q->tag==5?(Rect){0,992,16,16}:uv[q->id];
 if(tile>=0){r=mapTile(tile);p.u=2-p.x-tile;p.v=3-p.y;}
 data[4*i+j]=packVertex((Vertex){p,r,q->brightness,q->glow,(i>=INSIDE&&q->id==17)?7:q->id==96?8:q->tag,tex[q->id].frames,lighting[4*i+j]});}
 }
 for(int i=INSIDE;i<COUNT;i++)if(world[i].id==20||world[i].id==21)for(int j=1;j<4;j++)data[4*i+j]=data[4*i];
#ifndef __SWITCH__
 FILE *wf=fopen("wildmesh.bin","rb");if(!wf||fread(wildMesh,1,sizeof wildMesh,wf)!=sizeof wildMesh)return 0;fclose(wf);
 wf=fopen("wildtex.bin","rb");if(!wf||fread(wildTex,1,sizeof wildTex,wf)!=sizeof wildTex)return 0;fclose(wf);
#endif
 packAsset(data+WILD_OFFSET,wildMesh,WILD_COUNT);
 glTexSubImage2D(GL_TEXTURE_2D,0,0,1984,1024,64,GL_RGBA,GL_UNSIGNED_BYTE,wildTex);
 Vertex clockVertices[30];clockMesh(clockVertices);
 for(int i=0;i<30;i++)data[COUNT*4+i]=packVertex(clockVertices[i]);
#ifndef __SWITCH__
 static unsigned char cloudMeshData[CLOUD_VERTS*sizeof(Vertex)];
 FILE *cf=fopen("cloudmesh.bin","rb");if(!cf||fread(cloudMeshData,sizeof(Vertex),CLOUD_VERTS,cf)!=CLOUD_VERTS)return 0;fclose(cf);
#endif
 packAsset(data+COUNT*4+30,cloudMeshData,CLOUD_VERTS);
 glGenBuffers(1,&mesh);glBindBuffer(GL_ARRAY_BUFFER,mesh);glBufferData(GL_ARRAY_BUFFER,(WILD_OFFSET+WILD_COUNT)*sizeof(Compact),data,GL_STATIC_DRAW);
 glGenBuffers(1,&indices);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,indices);glBufferData(GL_ELEMENT_ARRAY_BUFFER,SECTOR_BYTES,views,GL_STATIC_DRAW);
 free(data);
 glGenBuffers(1,&stream);glEnableVertexAttribArray(0);glEnableVertexAttribArray(1);glEnableVertexAttribArray(2);
 glViewport(0,0,1280,720);
 return glGetError()==GL_NO_ERROR;
}
static void quad(int id,float x,float y,float w,float h,float z,U tint){
 if(used+6>8192||w<=0||h<=0)return;
 Rect t;
 if(id>=(int)NIMG+4096){
  int k=id-NIMG-4096;
  t=(Rect){k%EXTRA_COLS*20,2048+k/EXTRA_COLS*20,20,20};
  y+=h/7;w*=20.f/28;h*=20.f/28;
 }else t=id<0?(Rect){.5,.5,0,0}:uv[id];
 for(int j=0;j<6;j++){int n=(int[]){0,2,1,1,2,3}[j],i=n&1,k=n>>1;
 ui[used++]=(Ui){x+i*w,y+k*h,z,t.x+i*t.w,t.y+k*t.h,tint};}
}
static void quadPart(int id,float x,float y,float w,float h,float frac){
 if(frac<=0)return;
 if(frac>1)frac=1;
 if(used+6>8192||w<=0||h<=0)return;
 Rect t=uv[id];w*=frac;t.w*=frac;
 for(int j=0;j<6;j++){int n=(int[]){0,2,1,1,2,3}[j],i=n&1,k=n>>1;
  ui[used++]=(Ui){x+i*w,y+k*h,-1,t.x+i*t.w,t.y+k*t.h,~0u};}
}
static void rectangle(int x,int y,int w,int h,U c){quad(-1,x,y,w,h,-1,c);}
static void sprite(int id,int x,int y,int w,int h){quad(id,x,y,w,h,-1,~0u);}
static void flushUI(void){
 glUseProgram(overlay);glDisableVertexAttribArray(3);glDisableVertexAttribArray(4);glBindBuffer(GL_ARRAY_BUFFER,stream);
 glBufferData(GL_ARRAY_BUFFER,used*sizeof(Ui),ui,GL_STREAM_DRAW);
 glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Ui),0);glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(Ui),(void*)12);
 glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(Ui),(void*)20);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glDepthMask(GL_FALSE);glDepthFunc(GL_LEQUAL);glDrawArrays(GL_TRIANGLES,0,used);glDepthMask(GL_TRUE);glDepthFunc(GL_LESS);glDisable(GL_BLEND);used=0;
}
