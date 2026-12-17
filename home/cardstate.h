typedef struct {int valid,present,n;uint64_t ids[32];} CardState;
static CardState gameCard;
static int cardContains(const CardState*c,uint64_t id){
 for(int i=0;i<c->n;i++)if(c->ids[i]==id)return 1;
 return 0;
}
static uint64_t pins[1536],covers[1536];static int npin,ncover;
static int hasId(const uint64_t*a,int n,uint64_t id){for(int i=0;i<n;i++)if(a[i]==id)return 1;return 0;}
static void flipId(uint64_t*a,int*n,uint64_t id){
 for(int i=0;i<*n;i++)if(a[i]==id){a[i]=a[--*n];return;}
 if(*n<1536)a[(*n)++]=id;
}
#ifdef __SWITCH__
static CardState readCard(void){
 CardState out={0};FsDeviceOperator dev;bool present=false;
 if(R_FAILED(fsOpenDeviceOperator(&dev)))return out;
 if(R_SUCCEEDED(fsDeviceOperatorIsGameCardInserted(&dev,&present))){
  out.valid=1;out.present=present;
  if(present&&R_SUCCEEDED(nsInitialize())){
   NsApplicationRecord rec[32];NsApplicationView views[32];u64 ids[32];
   for(int offset=0;offset<1536;){
    s32 n=0;if(R_FAILED(nsListApplicationRecord(rec,32,offset,&n))||n<=0||n>32)break;
    for(int i=0;i<n;i++)ids[i]=rec[i].application_id;
    if(R_FAILED(nsGetApplicationView(views,ids,n)))break;
    for(int i=0;i<n&&out.n<32;i++)if(views[i].application_id==ids[i]&&(views[i].flags&192)==192&&!cardContains(&out,ids[i]))out.ids[out.n++]=ids[i];
    offset+=n;if(n<32)break;
   }
   nsExit();
   if(R_FAILED(fsDeviceOperatorIsGameCardInserted(&dev,&present))||!present)out=(CardState){0};
  }
 }
 fsDeviceOperatorClose(&dev);return out;
}
static void storageInfo(Entry*e){
 NsApplicationContentMetaStatus meta[32];s32 count=0;int complete=1;
 if(R_FAILED(nsListApplicationContentMetaStatus(e->id,0,meta,32,&count))||count<=0||count>32)return;
 int dbOk=R_SUCCEEDED(ncmInitialize());
 for(int i=0;i<count;i++){
  if(meta[i].meta_type==NcmContentMetaType_Application)e->storage=meta[i].storageID;
  if(!dbOk)continue;
  NcmContentMetaDatabase db;
  if(R_FAILED(ncmOpenContentMetaDatabase(&db,meta[i].storageID))){complete=0;continue;}
  NcmContentMetaKey key={.id=meta[i].application_id,.type=meta[i].meta_type,.version=meta[i].version};
  NcmContentInfo info[32];s32 n=0;
  if(R_SUCCEEDED(ncmContentMetaDatabaseListContentInfo(&db,&n,info,32,&key,0))&&n>0&&n<32){
   for(int j=0;j<n;j++)e->bytes+=((u64)info[j].size_high<<32)|info[j].size_low;
  }else complete=0;
  ncmContentMetaDatabaseClose(&db);
 }
 if(!complete||count==32)e->bytes=0;
 if(dbOk)ncmExit();
}
#endif
