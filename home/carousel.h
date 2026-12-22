static void carouselItem(int i,int l,int t,int s,U tint){
 if(focus==3){
  int side=s*3/4;
  quad(i?ART+i-1:PAINTING_ITEM,l+(s-side)/2,t+(s-side)/2,side,side,-1,tint);
  return;
 }
 if(focus==1||focus==6){
  static const int icons[]={NEWS_ITEM,SHOP_ITEM,PAINTING_ITEM,SWORD_ITEM,TABLE_ITEM,BED_ITEM,PLAYER_ITEM,PEARL_ITEM};
  int disc=focus==6,icon=disc?DISCIMG+i%4:icons[i];
  int side=s*3/4,x=l+s/2,y=t+s/2,base=used;
  if(disc&&i==track&&musicOn&&songTime<.52f&&zoom>.85f){
   P point=view((P){target[6].x,target[6].y+.45f,target[6].z});
   if(point.z>.2f){
    P projected=proj(point);
    float fly=ease(songTime/.52f);
    int dx=x+(2*projected.x-x)*fly,dy=y+(2*projected.y-y)*fly-96*4*fly*(1-fly);
    int size=side*(1-.82f*fly);
    quad(icon,dx-size/2,dy-size/2,size,size,-1,tint);base=used;
   }
  }
  quad(icon,x-side/2,y-side/2,side,side,-1,tint);
  if(disc&&i==track){
   float c=cosf(songTime*.75f),sn=sinf(songTime*.75f);
   for(int k=base;k<used;k++){
    float dx=ui[k].x-x,dy=ui[k].y-y;
    ui[k].x=x+dx*c-dy*sn;ui[k].y=y+dx*sn+dy*c;
   }
  }
  return;
 }
 Entry *e=&entries[list[i]];
 if(i==mod(indexGame,count))visibleCover=(LaunchOrigin){e,l+s/2,t+s/2,s};
 int slot=slotOf(e);
 quad(slot<0?hotItem(focus):(int)NIMG+256+slot,l,t,s,s,-1,tint);
 if(focus==0){
  cardBadge(e,l,t,s);
  if(e->liked&&s>=56)sprite(STAR,l+s-25,t+3,22,22);
 }
}

static void carousel(int start,int n,float position){
 if(n<=0)return;
 Vec origin=target[focus];
 P source=view((P){origin.x,origin.y+.24f,origin.z,0,0});
 P anchor=source.z>.1f?proj(source):(P){320,260,0,0,0};
 int center=(int)floorf(position+.5f);
 if((focus==0||focus==8)&&zoom>.32f&&zoom<.88f){
  for(int j=-1;j<=1;j++){
   int slot=slotOf(&entries[list[mod(center+j,n)]]);
   int size=(int)(36*ease((zoom-.32f)*5)*ease((.88f-zoom)*6));
   if(size>0)sprite(slot<0?hotItem(focus):NIMG+256+slot,anchor.x*2+j*size-size/2,anchor.y*2-size,size,size);
  }
 }
 bool compact=n<5;
 int first=compact?0:center-3,last=compact?n-1:center+3;
 for(int k=first;k<=last;k++){
  float x=compact?k-(n-1)*.5f:k-position,d=fabsf(x);
  float delta=k-position;
  if(compact)delta-=n*floorf(delta/n+.5f);
  float weight=ease(1-fabsf(delta)),fade=compact?1:ease((fminf(2.85f,n*.5f)-d)*2);
  float flight=ease((zoom-.16f-.065f*d)/.65f);
  int s=2*(int)((56+24*weight)*flight*fade);
  if(s<6)continue;
  float arc=4*flight*(1-flight);
  int l=2*anchor.x+(640+192*x-2*anchor.x)*flight-s/2;
  int t=2*anchor.y+(310+12*d-2*anchor.y)*flight-arc*(68-10*d)-s/2;
  int i=mod(k,n),light=179+76*weight;
  enderSlot(l,t,s,i==mod(center,n));
  carouselItem(start+i,l,t,s,rgba(255,light,light,light));
 }
}

static void carouselHeader(const char *title,int icon,int pos,int n){
 menuTitle(title,icon,79);
 if(n){
  char b[32];snprintf(b,sizeof b,"%d / %d",pos+1,n);
  label(b,118,0,rgb(169,226,208));
 }
}

static void player(void){
 char b[256];int g=groupOf[track];
 int start=track;while(start>0&&groupOf[start-1]==g)start--;
 int end=track+1;while(end<totalTracks&&groupOf[end]==g)end++;
 carousel(start,end-start,track-start+discOffset);
 if(!opened||zoom<.81f)return;
 carouselHeader(folderLabel(g),DISCIMG+track%4,track-start,end-start);
 int art=sleeveIcon(-1);
 if(art>=0){enderSlot(1010,58,128,0);sprite(art,1016,64,116,116);}
 if(musicOn)for(int i=0;i<3;i++){
  float t=fmodf(seconds*.65f+i*.33f,1);
  int x=762+i*20+6*sinf(t*5),y=200-t*58;U c=rgba(255*(1-t),255,205,88);
  rectangle(x,y,4,16,c);rectangle(x-7,y+13,11,7,c);rectangle(x,y,9,4,c);
 }
 label(tracks[track],452,1,rgb(255,255,155));
 int t=songTime,len=songLength;
 sprite(BAR+2,367,513,546,15);
 if(len>0)quadPart(BAR+3,367,513,546,15,clamp(songTime/songLength,0,1));
 if(len)snprintf(b,sizeof b,"%d:%02d / %d:%02d",t/60,t%60,len/60,len%60);else snprintf(b,sizeof b,"%d:%02d",t/60,t%60);
 label(b,541,0,~0u);
 snprintf(b,sizeof b,"%s     %s",musicOn?tr("Играет"):tr("Пауза"),(const char*[]){tr("По кругу"),tr("Повтор трека"),tr("Вразброс")}[playMode]);
 label(b,581,0,rgb(255,234,138));
#ifdef MINENX_HOME
 label(tr("Вверх / вниз   10 сек"),613,0,menuAccent());
#endif
#ifdef MINENX_HOME
 if(!musicOpen)keyHints(tr("L / R  Трек    X  Плейлист    Y  Режим    ZL  Меню    A  Пауза / играть    B  Назад"),674);
#else
 keyHints(tr("L / R  Трек    X  Плейлист    Y  Режим    A  Пауза / играть    B  Назад"),674);
#endif
}
