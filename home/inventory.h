static void inventory(void){
 int pos=count?mod(indexGame,count):0,start=pos/PAGE_SIZE*PAGE_SIZE;
 char s[256];U ink=rgb(169,226,208);
 snprintf(s,sizeof s,"%s    |    %s",filtered?tr("Избранное"):tr("Большой сундук"),tr(sortNames[order]));
 menuTitle(s,filtered?STAR:CHEST_ITEM,25);
 rectangle(156,74,968,394,rgb(10,8,18));
 rectangle(160,78,960,386,rgb(63,113,104));
 rectangle(164,82,952,378,rgba(245,16,37,40));
 textAt(query[0]?query:tr("Библиотека игр"),184,98,ink);
 snprintf(s,sizeof s,"%d / %d",count?pos/PAGE_SIZE+1:0,(count+26)/27);
 textAt(s,1096-textWidth(s),98,ink);
 for(int i=0;i<PAGE_SIZE;i++){
  int j=start+i,x=184+i%9*104,y=148+i/9*104;
  enderSlot(x,y,80,j==pos&&j<count);
  if(j<count)carouselItem(j,x,y,80,~0u);
 }
 if(!count){
  const char*msg=!doneGames||metadataCount<ng?tr("Загрузка..."):(!nsOK||fail&2)?tr("Библиотека недоступна"):query[0]?tr("Ничего не найдено"):filtered?tr("В избранном пока пусто"):tr("Игр не найдено");
  textAt(msg,640-textWidth(msg)/2,283,~0u);
 }else{
  Entry*e=&entries[list[pos]];
  label(e->name,492,1,rgb(255,255,155));
  if(detail){
   if(*e->author)label(e->author,545,0,~0u);
   snprintf(s,sizeof s,"ID %016llX%s%s",(unsigned long long)e->id,*e->lastDate?tr("     Последний запуск   "):"",e->lastDate);
   label(s,580,0,rgb(185,185,185));
  }else if(metadataCount==ng&&e->history){
   snprintf(s,sizeof s,tr("В игре   %llu ч %02llu мин"),(unsigned long long)(e->minutes/60),(unsigned long long)(e->minutes%60));
   label(s,543,0,rgb(200,218,210));
  }
 }
 if(!detail){
  if(!doneGames||metadataCount<ng){snprintf(s,sizeof s,tr("Загрузка названий   %d / %d"),metadataCount,ng);label(s,547,0,rgb(220,220,220));}
  if(noticeTime<=0)hintStrip(tr("L / R  Страницы"),601);
 }
#ifdef MINENX_HOME
 keyHints(gameHints(),660);
#else
 keyHints(tr("A Запуск   ZL Игра   X Библиотека   B Назад"),660);
#endif
}
