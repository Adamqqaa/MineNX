#ifdef __SWITCH__
asm(".pushsection .rodata.fx21,\"a\"\n.balign 16\nhearth:\n.incbin \"hearth.wav\"\ncatHum:\n.incbin \"purr.wav\"\nthunder:\n.incbin \"thunder.wav\"\nfxEnd:\n.popsection\n");
extern const unsigned char hearth[],catHum[],thunder[],fxEnd[];

static void environmentInit(void){
 const unsigned char*p[]={hearth,catHum,thunder,fxEnd};
 for(int i=0;i<3;i++)environment[i]=Mix_LoadWAV_RW(SDL_RWFromConstMem(p[i],(int)((uintptr_t)p[i+1]-(uintptr_t)p[i])),1);
}
static void soundAt(int i,float angle,int volume,int play){
 if(!audioReady||audioPaused||!environment[i])return;
 int channel=i+1,pan=sin(yaw-angle)*100;
 Mix_VolumeChunk(environment[i],ambience?volume:0);
 if(!ambience){if(Mix_Playing(channel))Mix_HaltChannel(channel);return;}
 if(!play&&!Mix_Playing(channel))return;
 Mix_SetPanning(channel,255-(pan>0?pan:0),255+(pan<0?pan:0));
 if(play&&!Mix_Playing(channel))Mix_PlayChannel(channel,environment[i],i?0:-1);
}
#endif
static void atmosphere(float dt){
 if(locked)return;
 flash=fmaxf(0,flash-dt*3.4f);
 meteor=fmodf(seconds+17.5f,23.f)/.86f;
 if((weather==3||(weather==2&&stormChance))&&rain>.72f){
  stormTimer-=dt;
  if(stormTimer<=0){flash=1;thunderWait=1.1f+.1f*(rand()%23);stormTimer=13+rand()%23;}
 }else stormTimer=4;
 int boom=thunderWait>0&&thunderWait<=dt;
 if(thunderWait>0)thunderWait-=dt;
#ifdef __SWITCH__
 static float mixAt,catAt=12;
 if(seconds>=mixAt||boom){
  mixAt=seconds+.1f;
  soundAt(0,1.38f,16+9*cosf(yaw-1.38f),1);
  soundAt(1,yAngle(5),21+13*cosf(yaw-yAngle(5)),seconds>=catAt);
  if(seconds>=catAt)catAt=seconds+22+rand()%40;
  soundAt(2,0,72,boom);
 }
#else
 (void)boom;
#endif
}
