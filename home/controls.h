// Circle with the side letter and a press mark distinguishes sticks from L/R.
static void keyHints(const char*s,int y){
 if(noticeTime>0){label(notice,y,0,rgb(255,190,90));return;}
 const char*p=s;int w=0;
 while(*p){if(*p=='<'||*p=='>'){w+=42;p++;}else w+=widths[letter(&p)];}
 int x=640-w/2;
 while(*s){
  if(*s=='<'||*s=='>'){
   for(int k=0;k<2;k++){
    U c=k?rgb(39,39,43):~0u;
    int a=x+4+3*k,b=y-1+3*k,d=32-6*k;
    rectangle(a+7,b,d-14,d,c);rectangle(a+3,b+3,d-6,d-6,c);rectangle(a,b+7,d,d-14,c);
   }
   textAt(*s=='<'?"L":"R",x+13,y,~0u);
   for(int i=0;i<3;i++)rectangle(x+13+i*2,y-10+i*2,14-i*4,2,~0u);
   x+=42;s++;
  }else{int i=letter(&s);sprite(NIMG+i,x,y,FONT,FONT);x+=widths[i];}
 }
}
