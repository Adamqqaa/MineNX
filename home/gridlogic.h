#define PAGE_SIZE 27
#define CACHE_SIZE 36
static int grid,order,scanIndex,metadataCount,hasHistory;
static char query[100];
static const char*sortNames[]={"Порядок Switch","По названию","Недавние","Время игры"};
static int folded(const char **s){
 const unsigned char*p=(const unsigned char*)*s;int c=*p++;
 if(c>=192){int n=c<224?1:c<240?2:3;c&=127>>(n+1);while(n--&&(*p&192)==128)c=c*64+(*p++&63);}
 *s=(const char*)p;
 if((c>='A'&&c<='Z')||(c>=1040&&c<=1071))c+=32;
 return c==1025||c==1105?1077:c;
}
static int matches(const char*s){
 if(!query[0])return 1;
 while(*s){
  const char *a=s,*b=query;
  while(*a&&*b){const char*next=b;if(folded(&a)!=folded(&next))break;b=next;}
  if(!*b)return 1;
  folded(&s);
 }
 return 0;
}
static int compareEntries(const void*l,const void*r){
 int i=*(const int*)l,j=*(const int*)r;
 Entry*a=entries+i,*b=entries+j;
 if(!order){
  int x=cardContains(&gameCard,a->id)?2:a->pinned;
  int y=cardContains(&gameCard,b->id)?2:b->pinned;
  return x==y?i-j:y-x;
 }
 if(order>=2){
  uint64_t x=order==2?a->last:a->minutes,y=order==2?b->last:b->minutes;
  if(x!=y)return x>y?-1:1;
 }
 const char *x=a->name,*y=b->name;
 while(*x&&*y){int d=folded(&x)-folded(&y);if(d)return d;}
 if(*x||*y)return *x?1:-1;
 return i-j;
}
static void rebuild(int preserve){
 int old=count?mod(indexGame,count):0,id=preserve&&count?list[old]:-1;
 count=0;
 for(int i=0;i<ng;i++)if(inCollection(entries[i].id)&&(!filtered||entries[i].liked)&&matches(entries[i].name))list[count++]=i;
 if(count>1)qsort(list,count,sizeof *list,compareEntries);
 indexGame=preserve&&old<count?old:0;
 if(id>=0)for(int i=0;i<count;i++)if(list[i]==id){indexGame=i;break;}
 slide=indexGame;
}
// Update only the completed entry, keeping the cursor on the same game.
static void updateResult(int id){
 int selected=count?list[mod(indexGame,count)]:-1;
 for(int k=0;k<count;k++)if(list[k]==id){
  --count;memmove(list+k,list+k+1,(count-k)*sizeof *list);break;
 }
 if(inCollection(entries[id].id)&&(!filtered||entries[id].liked)&&matches(entries[id].name)){
  int lo=0,hi=count;
  while(lo<hi){
   int m=(lo+hi)/2;
   if(compareEntries(&id,list+m)>0)lo=m+1;else hi=m;
  }
  memmove(list+lo+1,list+lo,(count-lo)*sizeof *list);list[lo]=id;count++;
 }
 indexGame=0;
 for(int k=0;k<count;k++)if(list[k]==selected){indexGame=k;break;}
 slide=indexGame;
}
static void toggleGrid(void){
 grid=!grid;detail=0;clearNotice();
 if(!grid){query[0]=0;order=0;rebuild(1);}
 else if(count)slide=indexGame=mod(indexGame,count);
 audioSfx(SFX_CLICK);
}
static void moveGrid(int dx,int dy,int page){
 if(!count)return;
 int pos=mod(indexGame,count);
 if(page){
  int next=mod(pos/PAGE_SIZE+page,(count+PAGE_SIZE-1)/PAGE_SIZE);
  pos=next*PAGE_SIZE+pos%PAGE_SIZE;if(pos>=count)pos=count-1;
 }else if(dy){
  int row=mod(pos/9+dy,(count+8)/9);
  pos=row*9+pos%9;if(pos>=count)pos=count-1;
 }else pos=mod(pos+dx,count);
 indexGame=pos;slide=pos;detail=0;clearNotice();audioSfx(SFX_CLICK);
}
static void nextOrder(void){
 order=(order+1)%(hasHistory?4:2);rebuild(1);detail=0;audioSfx(SFX_CLICK);
 if(!hasHistory&&metadataCount==ng&&order==0)showNotice(tr("История игр недоступна"));
}
#ifdef __SWITCH__
static void searchGames(void){
 SwkbdConfig cfg;
 if(R_FAILED(swkbdCreate(&cfg,0))){showNotice(tr("Клавиатура недоступна"));return;}
 swkbdConfigMakePresetDefault(&cfg);
 swkbdConfigSetGuideText(&cfg,tr("Название игры"));
 swkbdConfigSetInitialText(&cfg,query);
 swkbdConfigSetStringLenMax(&cfg,24);
 char out[100]={0};audioPause();Result rc=swkbdShow(&cfg,out,sizeof out);swkbdClose(&cfg);audioResume();
 if(R_SUCCEEDED(rc)){snprintf(query,sizeof query,"%s",out);detail=0;rebuild(0);}
}
#endif
