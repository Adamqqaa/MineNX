static int fromShulker;
static void readBrightness(void){
 brightness=-1;
#ifdef __SWITCH__
 if(lightService!=1)lightService=R_SUCCEEDED(lblInitialize())?1:-1;
 float b;
 if(lightService==1&&R_SUCCEEDED(lblGetCurrentBrightnessSetting(&b)))
  brightness=clamp(b*100+.5f,0,100);
#endif
}
static void consoleBrightness(int step){
 int old=row;row=0;quickAdjust(step);row=old;
}
static void consoleChoose(void){
 if(!settingsRow){consoleBrightness(1);return;}
 const int actions[]={0,9,10,8,12,11};
 launchSystemApp(actions[settingsRow]);
}
static void drawConsole(void){
 const char *names[]={"Яркость экрана","Подключение к интернету","Назначение кнопок","Мой профиль","Добавить пользователя","Редактор Mii"};
 for(int i=0;i<6;i++){
  int y=196+66*i,on=settingsRow==i;
  enderFrame(250,y,780,60,2,on);
  textAt(names[i],279,y+15,menuInk(on));
  char b[40]="Открыть  >";
  if(!i){
   if(brightness>=0)snprintf(b,sizeof b,"<  %d%%  >",brightness);
   else strcpy(b,"Недоступно");
  }
  textAt(b,1000-textWidth(b),y+15,menuAccent());
 }
 keyHints(settingsRow?"L / R  Раздел     A  Открыть     B  Назад":"L / R  Раздел     Влево / вправо  Яркость     B  Назад",652);
}
