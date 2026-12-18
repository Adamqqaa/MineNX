// Read just one local article at a time. The news database stores MessagePack.
static int newsOpen,newsIndex,newsCount,newsScroll,newsLines;
static char newsText[160][256];
static void newsWrap(const char *p,size_t n){
 const char *end=p+n;
 while(p<end&&newsLines<160){
  char *out=newsText[newsLines++];int len=0,width=0;
  const char *space=NULL;int word=0;
  while(p<end){
   unsigned char ch=*p;
   if(ch=='\n'){p++;break;}
   if(ch==' '){space=p+1;word=len;}
   int bytes=ch<128?1:ch<224?2:ch<240?3:4;
   if(bytes>end-p){out[len]=0;return;}
   char buf[5]={0};memcpy(buf,p,bytes);
   if(ch<32)buf[0]=' ';
   int w=textWidth(buf);
   if(width+w>886||len+bytes>=255){
    if(space&&word){p=space;len=word;}
    break;
   }
   memcpy(out+len,buf,bytes);len+=bytes;p+=bytes;width+=w;
  }
  out[len]=0;
 }
}
typedef struct {const unsigned char *p,*end;const char *subject,*body;size_t sn,bn;} Article;
static bool newsValue(Article *a,int depth,int field,int *key){
 if(depth>16||a->p>=a->end)return false;
 unsigned t=*a->p++,n=0,bytes=0;int map=0,array=0,str=0;
 if(t<=127||t>=224||t==192||t==194||t==195)return true;
 if(t<144){map=1;n=t&15;}
 else if(t<160){array=1;n=t&15;}
 else if(t<192){str=1;n=t&31;}
 else if(t>=217&&t<=219){str=1;bytes=1u<<(t-217);}
 else if(t>=196&&t<=198)bytes=1u<<(t-196);
 else if(t>=220){map=t>=222;array=!map;bytes=t&1?4:2;}
 else if(t>=204&&t<=211)n=1u<<(t&3);
 else if(t==202||t==203)n=t==202?4:8;
 else if(t>=212&&t<=216)n=1+(1u<<(t-212));
 else if(t>=199&&t<=201){bytes=1u<<(t-199);if(a->p>=a->end)return false;}
 else return false;
 if(bytes>a->end-a->p)return false;
 while(bytes--)n=n*256+*a->p++;
 if(t>=199&&t<=201){if(a->p>=a->end)return false;a->p++;}
 if(n>a->end-a->p)return false;
 if(map||array){
  for(unsigned i=0;i<n;i++){
   int k=0;
   if(map&&!newsValue(a,depth+1,0,&k))return false;
   if(!newsValue(a,depth+1,k==3?field:depth==0?k:0,NULL))return false;
  }
  return true;
 }
 const char *p=(const char*)a->p;
 if(str){
  if(key)*key=n==7&&!memcmp(p,"subject",7)?1:n==4&&!memcmp(p,"body",4)?2:n==4&&!memcmp(p,"text",4)?3:0;
  else if(field==1){a->subject=p;a->sn=n;}
  else if(field==2){a->body=p;a->bn=n;}
 }
 a->p+=n;return true;
}
#ifdef __SWITCH__
static NewsRecord articles[64];
static int newestFirst(const void *a,const void *b){
 s64 x=((const NewsRecord*)a)->received_at,y=((const NewsRecord*)b)->received_at;
 return (x<y)-(x>y);
}
static void readArticle(void){
 NewsDataService data;
 if(R_FAILED(newsCreateNewsDataService(&data)))return;
 u64 size=0;
 if(R_SUCCEEDED(newsDataOpenWithNewsRecord(&data,&articles[newsIndex]))&&
    R_SUCCEEDED(newsDataGetSize(&data,&size))&&size&&size<=8*1024*1024){
  unsigned char *buf=malloc(size);
  if(buf){
   u64 pos=0;
   while(pos<size){
    u64 got=0,len=size-pos>262144?262144:size-pos;
    if(R_FAILED(newsDataRead(&data,&got,pos,buf+pos,len))||!got||got>len)break;
    pos+=got;
   }
   Article a={buf,buf+size};
   if(pos==size&&newsValue(&a,0,0,NULL)){
    if(a.sn)newsWrap(a.subject,a.sn);
    if(a.bn)newsWrap(a.body,a.bn);
   }
   free(buf);
  }
 }
 newsDataClose(&data);
}
#endif
static void newsStep(int dir){
 newsScroll=newsLines=0;
#ifdef __SWITCH__
 if(hosversionBefore(6,0,0)||R_FAILED(newsInitialize(NewsServiceType_Administrator))){
  newsOpen=0;showNotice(tr("Служба новостей недоступна"));return;
 }
 if(!dir){
  newsCount=0;NewsDatabaseService db;
  if(R_SUCCEEDED(newsCreateNewsDatabaseService(&db))){
   const char *where[]={"","","1=1","1=1","1"};
   for(int i=0;i<5&&!newsCount;i++){
    u32 n=0;
    if(R_SUCCEEDED(newsDatabaseGetList(&db,articles,64,where[i],i%2||i==4?"":"received_at DESC",&n,0))&&n<=64)newsCount=n;
   }
   newsDatabaseClose(&db);
  }
  qsort(articles,newsCount,sizeof *articles,newestFirst);
 }
 if(newsCount){newsIndex=mod(newsIndex+dir,newsCount);readArticle();}
 newsExit();
#endif
 if(!newsLines)strcpy(newsText[newsLines++],newsCount?tr("Нет доступного текста статьи"):tr("На консоли нет сохранённых новостей"));
}
static void openNews(void){
 newsIndex=0;newsOpen=1;newsStep(0);
 if(!newsLines)newsOpen=0;
}
static void drawNews(void){
 char title[96];snprintf(title,sizeof title,"%s",tr("Новости"));
 if(newsCount)snprintf(title,sizeof title,tr("Новости   %d / %d"),newsIndex+1,newsCount);
 menuTitle(title,NEWS_ITEM,64);
 enderFrame(160,134,960,446,3,false);
 for(int i=0;i<9&&i+newsScroll<newsLines;i++)
  textAt(newsText[i+newsScroll],196,162+44*i,i+newsScroll?~0u:menuInk(true));
 if(newsLines>9)rectangle(1094,163+350*newsScroll/(newsLines-9),6,34,menuAccent());
 keyHints(tr("L / R  Статья     Вверх / вниз  Прокрутка     B  Назад"),650);
}
