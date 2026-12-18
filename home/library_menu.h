static int libraryMenu,libraryRow;
static void drawLibraryMenu(void){
 const char *items[]={grid?"Вид: сетка":"Вид: карусель",filtered?"Показать все игры":"Показать избранное","Поиск по названию","Сменить сортировку","Сведения об игре"};
 rectangle(0,0,1280,720,rgba(190,0,0,0));
 menuTitle("Библиотека",CHEST_ITEM,95);
 for(int i=0;i<5;i++)menuButton(340,170+i*80,600,64,items[i],libraryRow==i);
 keyHints("Вверх / вниз  Выбор     A  Выбрать     B  Назад",646);
}
#ifdef __SWITCH__
static void applyLibraryOption(void){
 libraryMenu=0;
 switch(libraryRow){
 case 0:toggleGrid();break;
 case 1:filtered=!filtered;gamesList();break;
 case 2:if(!grid)toggleGrid();searchGames();break;
 case 3:if(!grid)toggleGrid();nextOrder();break;
 case 4:if(count)detail=1;else showNotice("Нет выбранной игры");break;
 }
}
#endif
