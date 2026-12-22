static int libraryMenu,libraryRow,folderChoice;
static void drawLibraryMenu(void){
 char folder[128];
 unsigned *bits=count?membership(entries[list[mod(indexGame,count)]].id,0):NULL;
 if(folderChoice)snprintf(folder,sizeof folder,"<  %s %d  >     Y  %s",tr("Коллекция"),folderChoice,
  bits&&(*bits&(1u<<(folderChoice-1)))?"-":"+");
 else snprintf(folder,sizeof folder,"<  %s  >",tr("Показать все игры"));
 const char *items[]={grid?tr("Вид: сетка"):tr("Вид: карусель"),filtered?tr("Показать все игры"):tr("Показать избранное"),tr("Поиск по названию"),tr("Сменить сортировку"),tr("Сведения об игре"),folder};
 rectangle(0,0,1280,720,rgba(190,0,0,0));
 menuTitle(tr("Библиотека"),CHEST_ITEM,95);
 for(int i=0;i<6;i++)menuButton(340,153+i*77,600,64,items[i],libraryRow==i);
 keyHints(tr("Вверх / вниз  Выбор     A  Выбрать     B  Назад"),646);
}
#ifdef __SWITCH__
static void applyLibraryOption(void){
 libraryMenu=0;
 switch(libraryRow){
 case 0:toggleGrid();break;
 case 1:filtered=!filtered;gamesList();break;
 case 2:if(!grid)toggleGrid();searchGames();break;
 case 3:if(!grid)toggleGrid();nextOrder();break;
 case 5:collection=folderChoice;filtered=0;query[0]=0;rebuild(1);break;
 case 4:if(count)detail=1;else showNotice(tr("Нет выбранной игры"));break;
 }
}
#endif
