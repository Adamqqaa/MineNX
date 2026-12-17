#ifdef __SWITCH__
asm(".pushsection .rodata.chestpanel,\"a\"\n.balign 16\nchestPanel:\n.incbin \"chestpanel.bin\"\n.popsection\n");
extern const U chestPanel[];
#else
static U chestPanel[176*78];
#endif
static void inventoryInit(void){
#ifndef __SWITCH__
 FILE*f=fopen("chestpanel.bin","rb");if(!f)return;fread(chestPanel,sizeof chestPanel,1,f);fclose(f);
#endif
 glTexSubImage2D(GL_TEXTURE_2D,0,0,736,176,78,GL_RGBA,GL_UNSIGNED_BYTE,chestPanel);
 uv[NIMG+293]=(Rect){0,736,176,78};
}
static void inventory(void){
 int pos=count?mod(indexGame,count):0,start=pos/PAGE_SIZE*PAGE_SIZE;
 char s[256];U ink=rgb(72,72,72);
 snprintf(s,sizeof s,"%s    |    %s",filtered?"Избранное":"Большой сундук",sortNames[order]);
 label(s,25,0,rgb(255,255,140));
 sprite(NIMG+293,200,76,880,390);
 textAt(query[0]?query:"Библиотека игр",240,108,ink);
 snprintf(s,sizeof s,"%d / %d",count?pos/PAGE_SIZE+1:0,(count+26)/27);
 textAt(s,1040-textWidth(s),108,ink);
 for(int i=0;i<27&&start+i<count;i++){
  Entry*e=&entries[list[start+i]];int slot=slotOf(e),x=240+i%9*90,y=166+i/9*90;

  if(slot>=0)sprite(NIMG+256+slot,x,y,80,80);
  else sprite(CHEST_ITEM,x+16,y+16,48,48);
  cardBadge(e,x,y,80);
  if(e->liked)sprite(STAR,x+55,y+1,24,24);
 }
 if(count){
  int x=240+pos%9*90,y=166+(pos%27)/9*90;
  for(int j=0;j<2;j++){
   int r=j?5:8,w=80+2*r,b=j?5:3;U c=j?rgb(255,244,119):rgb(50,36,24);
   rectangle(x-r,y-r,w,b,c);rectangle(x-r,y-r+w-b,w,b,c);
   rectangle(x-r,y-r,b,w,c);rectangle(x-r+w-b,y-r,b,w,c);
  }
 }
 if(!count){
  const char*msg=!doneGames||metadataCount<ng?"Загрузка...":(!nsOK||fail&2)?"Библиотека недоступна":query[0]?"Ничего не найдено":filtered?"В избранном пока пусто":"Игр не найдено";
  textAt(msg,640-textWidth(msg)/2,283,~0u);
 }else{
  Entry*e=&entries[list[pos]];
  label(e->name,492,1,e->liked?rgb(255,255,100):~0u);
  if(detail){
   if(*e->author)label(e->author,545,0,~0u);
   snprintf(s,sizeof s,"ID %016llX%s%s",(unsigned long long)e->id,*e->lastDate?"     Последний запуск   ":"",e->lastDate);
   label(s,580,0,rgb(185,185,185));
  }else if(metadataCount==ng&&e->history){
   snprintf(s,sizeof s,"В игре   %llu ч %02llu мин",(unsigned long long)(e->minutes/60),(unsigned long long)(e->minutes%60));
   label(s,543,0,rgb(200,218,210));
  }
 }
 if(!detail){
  if(!doneGames||metadataCount<ng){snprintf(s,sizeof s,"Загрузка названий   %d / %d",metadataCount,ng);label(s,547,0,rgb(220,220,220));}
  keyHints("L / R  Страницы    -  Поиск    ZR  Сортировка    < Сведения",601);
 }
 keyHints("A Запуск   ZL Меню   Y Избранное   X Фильтр   > Карусель   B Назад",660);
}
