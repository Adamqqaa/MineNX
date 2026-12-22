// Draw only standalone Switch button names as keycaps. Cyrillic text stays intact.
static int layoutHints(const char *s,int x,int y,bool paint){
 int start=x;
 while(*s){
  if(*s==' '){int n=0;while(*s==' '){n++;s++;}x+=n>2?26:9;continue;}
  int stick=*s=='<'||*s=='>';
  int len=s[0]=='Z'&&(s[1]=='L'||s[1]=='R')?2:1;
  if((stick||strchr("ABXYLR+-",*s)||len==2)&&(!s[len]||s[len]==' ')){
   char key[3]={stick?(*s=='<'?'L':'R'):s[0],len==2?s[1]:0,0};
   int w=len==2?48:34;
   if(paint){
    U edge=stick?rgb(222,176,255):menuAccent();
    for(int j=0;j<2;j++){
     U c=j?rgb(25,39,46):edge;
     int left=x+3*j,top=y-2+3*j,width=w-6*j,h=32-6*j,r=stick?8:3;
     rectangle(left+r,top,width-2*r,h,c);
     rectangle(left,top+r,width,h-2*r,c);
     if(stick)rectangle(left+3,top+3,width-6,h-6,c);
    }
    if(stick)for(int i=0;i<3;i++)rectangle(x+10+i*2,y-10+i*2,14-i*4,2,edge);
    textAt(key,x+(w-textWidth(key))/2,y,~0u);
   }
   x+=w;s+=len;
  }else{
   while(*s&&*s!=' '){
    int i=letter(&s);
    if(paint)sprite(glyphImage(i),x,y,FONT,FONT);
    x+=glyphWidth(i);
   }
  }
 }
 return x-start;
}
static void buildHintStrip(const char *s,int y){
 int w=layoutHints(s,0,y,false);
 if(w>1230){
  int first=used;
  rectangle(12,y-13,1256,52,rgba(224,10,19,24));
  layoutHints(s,0,y,true);
  for(int i=first;i<used;i++)ui[i].x=25+ui[i].x*1230.f/w;
  return;
 }
 int x=640-w/2;
 rectangle(x-18,y-13,w+36,52,rgba(224,10,19,24));
 rectangle(x-18,y+39,w+36,2,rgb(63,113,104));
 layoutHints(s,x,y,true);
}
// Cache unmodified vertices. Opacity and launch fades run on the frame copy.
static void hintStrip(const char *s,int y){
 static char previous[384];
 static Ui vertices[960];
 static int lastY,n;
 if(n&&lastY==y&&!strcmp(s,previous)&&used+n<=8192){
  memcpy(ui+used,vertices,n*sizeof *vertices);used+=n;return;
 }
 int first=used;
 buildHintStrip(s,y);
 int count=used-first;
 if(count>0&&count<=960&&used<8187&&strlen(s)<sizeof previous){
  memcpy(vertices,ui+first,count*sizeof *vertices);
  strcpy(previous,s);n=count;lastY=y;
 }
}
static void keyHints(const char *s,int y){
 if(noticeTime>0)label(notice,y,1,rgb(255,215,120));
 else hintStrip(s,y);
}
