#include "wildmesh.h"
#define WILD_OFFSET (COUNT*4+30+CLOUD_VERTS)
static int region,plant,ambience=1,standMode=1,joyL,joyR,moonIndex;
static float localHour=12,flash,meteor,stormTimer=5,thunderWait=-1;
static GLint uSky,uStorm,skyStorm;
#ifdef __SWITCH__
asm(".pushsection .rodata.wild,\"a\"\n.balign 16\nwildTex:\n.incbin \"wildtex.bin\"\nwildMesh:\n.incbin \"wildmesh.bin\"\n.popsection\n");
extern const unsigned char wildTex[],wildMesh[];
#else
static unsigned char wildTex[262144],wildMesh[WILD_COUNT*56];
#endif
static void drawWild(int base,int n){glDrawArrays(GL_TRIANGLES,WILD_OFFSET+base,n);}
static void skyUniforms(void){
 float h=night==2?localHour:night?0:12;
 int lunar=h<6.5f||h>=19.5f;
 float t=lunar?fmodf(h+4.5f,24)/11:(h-6.5f)/13;
 glUniform4f(uSky,(t-.5f)*.60f,.04f+.253f*sinf(t*PI),lunar?1+moonIndex:0,meteor);
 glUniform2f(skyStorm,flash,sinf(seconds*.17f));
}
