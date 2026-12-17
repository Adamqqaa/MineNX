// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "version.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H
#define STBI_ONLY_JPEG
// Single-threaded preview decoder. Avoid Clang native TLS accesses on Switch.
#define STBI_NO_THREAD_LOCALS
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION
#include "../home/stb_image.h"

typedef uint32_t Color;
enum { W=1280,H=720, WHITE=0xf3f5fc, SOFT=0xa8b1c9, BLUE=0xa2b9ff,
       GREEN=0x75e1ba, AMBER=0xffc77f, RED=0xff8991, LINE=0x363d50 };
typedef enum {START,CHECK,CONFIRM,DOWNLOAD,VERIFY,SAVE,WRITE,RESTORE,RESTORING,DONE,CURRENT,ERROR_PAGE} Page;
static struct {
 Page page;
 int scene,selection,percent;
 bool backup,restored,self;
 char version[21],remote[21],size[32],issue[180];
} ui;
static FT_Library library;
static FT_Face font;
static unsigned char *photo;
static int pw,ph;
static Color pixels[H][W];
static const char *scenes[]={"Вишнёвая роща","Тайга","Пустыня"};
#ifdef __SWITCH__
#define EMBED(id,path) extern const unsigned char id[],id##End[]; \
 asm(".pushsection .rodata.ui,\"a\"\n.balign 16\n"#id":\n.incbin \"" path "\"\n"#id"End:\n.popsection\n")
EMBED(faceData,"../romfs/fonts/DejaVuSans.ttf");
EMBED(sakura,"../docs/screenshots/sunset.jpg");
EMBED(taiga,"../docs/screenshots/taiga.jpg");
EMBED(desert,"../docs/screenshots/desert.jpg");
static const unsigned char *assets[]={faceData,sakura,taiga,desert};
static const unsigned char *ends[]={faceDataEnd,sakuraEnd,taigaEnd,desertEnd};
#else
static const unsigned char *assets[4],*ends[4];
#endif
static void changeScene(int i){
 ui.scene=(i+3)%3;
 stbi_image_free(photo);
 int n=ui.scene+1;
 photo=stbi_load_from_memory(assets[n],ends[n]-assets[n],&pw,&ph,NULL,4);
}
static bool initArt(void){
 if(FT_Init_FreeType(&library)||FT_New_Memory_Face(library,assets[0],ends[0]-assets[0],0,&font))return false;
 changeScene(0);return true;
}
static inline Color mix(Color a,Color b,int t){
 unsigned inv=256-t;
 return ((((a&0xff00ff)*inv+(b&0xff00ff)*t)>>8)&0xff00ff)|
        ((((a&0xff00)*inv+(b&0xff00)*t)>>8)&0xff00);
}
static inline Color rgba(Color c){return 0xff000000|(c&0xff00)|(c>>16)|((c&255)<<16);}
static inline void point(int x,int y,Color c){
 if((unsigned)x<W&&(unsigned)y<H)pixels[y][x]=rgba(c);
}
static int edge(int i,int h,int radius){
 int d=i<h-1-i?i:h-1-i;
 if(d>=radius)return 0;
 int x=0;
 while((radius-x)*(radius-x)+(radius-d-1)*(radius-d-1)>radius*radius)x++;
 return x;
}
static void box(int x,int y,int w,int h,int r,Color c){
 for(int i=0;i<h;i++){
  int d=edge(i,h,r);
  for(int j=d;j<w-d;j++)point(x+j,y+i,c);
 }
}
static int glyphs(int x,int base,int size,Color c,const char *s,bool bold,bool paint){
 FT_Set_Pixel_Sizes(font,0,size);
 const unsigned char *p=(const unsigned char*)s;
 int start=x;
 while(*p){
  unsigned ch=*p++;
  if(ch>=192){
   int n=ch>=240?3:ch>=224?2:1;
   ch&=127>>(n+1);
   while(n--&&(*p&192)==128)ch=(ch<<6)|(*p++&63);
  }
  if(FT_Load_Char(font,ch,FT_LOAD_DEFAULT))continue;
  FT_GlyphSlot g=font->glyph;
  if(bold)FT_GlyphSlot_Embolden(g);
  if(paint&&!FT_Render_Glyph(g,FT_RENDER_MODE_NORMAL)){
   FT_Bitmap b=g->bitmap;
   for(unsigned j=0;j<b.rows;j++)for(unsigned i=0;i<b.width;i++){
    int xx=x+g->bitmap_left+i,yy=base-g->bitmap_top+j;
    if((unsigned)xx<W&&(unsigned)yy<H){
     int a=b.buffer[j*b.pitch+i];
     if(a)pixels[yy][xx]=0xff000000|mix(pixels[yy][xx],rgba(c),a+1);
    }
   }
  }
  x+=(g->advance.x+32)>>6;
 }
 return x-start;
}
static int measure(const char*s,int size,bool bold){return glyphs(0,0,size,0,s,bold,false);}
static void text(int x,int y,int size,Color c,const char*s){glyphs(x,y,size,c,s,false,true);}
static void strong(int x,int y,int size,Color c,const char*s){glyphs(x,y,size,c,s,true,true);}
static void right(int end,int y,int size,Color c,const char*s){text(end-measure(s,size,false),y,size,c,s);}
static void key(int x,int y,const char*s,Color bg,Color fg){
 box(x,y,30,30,15,bg);
 strong(x+(30-measure(s,17,true))/2,y+21,17,fg,s);
}
static void panel(int x,int w){
 box(x+3,151,w,470,28,0x10131e);
 box(x,144,w,470,28,0x404858);
 box(x+1,145,w-2,468,27,0x242a38);
}
static void logo(void){
 // Isometric grass block with a stepped dirt edge.
 for(int j=0;j<60;j++)for(int i=-28;i<28;i++){
  int k=abs(i),t=j+k/2;
  if(j<k/2||t>57)continue;
  int a=((i+28)/5*29+(j+i/2+30)/5*13)%7;
  Color c;
  if(t<28)c=a<3?0x9dde6f:0xb8ed82;
  else if(t<36+((k/5)%3)*3)c=i<0?0x7abc53:0x539744;
  else c=i<0?(a<3?0x995f3f:0xb5784d):(a<3?0x67402e:0x80533d);
  point(93+i,34+j,c);
 }
}
static void gallery(void){
 panel(60,618);
 int w=616,h=468;
 for(int y=0;y<h;y++){
  int inset=edge(y,h,27);
  for(int x=inset;x<w-inset;x++){
   Color c=0x263043;
   if(photo){
    int u=pw/2+(x-w/2)*ph/h,v=y*ph/h;
    const unsigned char *p=photo+4*(v*pw+u);
    c=p[0]*65536+p[1]*256+p[2];
   }
   int a=y<211?0:(y-211)*(y-211)*246/(257*257);
   point(61+x,145+y,mix(c,0x090f1e,a));
  }
 }
 box(88,171,176,36,18,0x171e2b);
 box(104,184,10,10,5,0x9fbbff);
 text(124,195,16,WHITE,"Предпросмотр");
 strong(94,528,34,WHITE,scenes[ui.scene]);
 text(95,570,19,0xd7dded,"MineNX HOME");
 for(int i=0,x=568;i<3;i++){
  int w=i==ui.scene?28:9;
  box(x,558,w,9,4,i==ui.scene?WHITE:0x7b8598);x+=w+9;
 }
}
static void button(int y,const char *label,const char *hint,bool selected,bool disabled){
 Color bg=disabled?0x2a303e:selected?0x4969dc:0x323b50;
 Color fg=disabled?0x8992a8:WHITE;
 if(selected){
  box(736,y-5,452,76,21,BLUE);
  box(739,y-2,446,70,18,0x171d2c);
 }
 box(741,y,442,66,16,bg);
 key(762,y+18,hint,disabled?0x485064:selected?WHITE:0xc2cde7,selected?0x405dcc:0x252b39);
 strong(809,y+41,21,fg,label);
}
static void header(const char*tag,const char*title,Color col){
 strong(741,202,16,col,tag);
 int size=30;
 while(size>20&&measure(title,size,true)>444)size--;
 strong(740,253,size,WHITE,title);
}
static void body(int y,const char *s){text(741,y,19,SOFT,s);}
static void render(void){
 for(int y=0;y<H;y++){
  Color c=rgba(mix(0x1b2030,0x131721,y*256/H));
  for(int x=0;x<W;x++)pixels[y][x]=c;
 }
 logo();strong(144,78,36,WHITE,"MineNX Toggle");
 if(ui.page==START){
  box(875,37,345,54,16,0x2a344f);
  key(894,49,"X",BLUE,0x19213a);
  strong(940,71,19,WHITE,"Обновление Toggle");
 }else right(1218,73,19,SOFT,"Adamqqaa / MineNX");
 box(60,112,1160,1,0,LINE);
 gallery();panel(704,516);
 bool installed=ui.version[0],canRestore=installed&&ui.backup;
 char t[100];
 if(ui.page==START){
  header("СИСТЕМНОЕ МЕНЮ","MineNX HOME",BLUE);
  body(310,"Версия MineNX");
  right(1180,310,19,installed?GREEN:WHITE,installed?ui.version:"Нет данных");
  box(741,331,442,1,0,LINE);
  body(371,"Резервная копия");right(1180,371,19,ui.backup?GREEN:SOFT,ui.backup?"Сохранена":"Не создана");
  button(418,installed?"Проверить HOME":"Установить HOME","A",!ui.selection,false);
  button(506,"Вернуть прежнее меню","Y",ui.selection,!canRestore);
 }else if(ui.page==CURRENT){
  header("MINENX TOGGLE","Версия актуальна",GREEN);
  body(310,"Установлена последняя версия");
  body(343,"MineNX Toggle " TOGGLE_VERSION ".");
  body(378,"Для проверки HOME нажмите B, затем A.");
  button(506,"Назад","B",true,false);
 }else if(ui.self&&ui.page==CONFIRM){
  header("ОБНОВЛЕНИЕ TOGGLE","Обновить установщик?",BLUE);
  snprintf(t,sizeof t,"%s   →   %s    /    %s",TOGGLE_VERSION,ui.remote,ui.size);
  text(741,300,21,WHITE,t);
  body(345,"Сохраним копию текущего NRO.");
  body(378,"Меню HOME останется прежним.");
  button(418,"Скачать и обновить","A",!ui.selection,false);
  button(506,"Отмена","B",ui.selection,false);
 }else if(ui.page==CONFIRM){
  bool same=!strcmp(ui.version,ui.remote);
  header("ВЕРСИЯ НА GITHUB",same?"Версия актуальна":installed?"Обновить MineNX?":"Установить HOME?",BLUE);
  snprintf(t,sizeof t,"MineNX HOME  %s   /   %s",ui.remote,ui.size);
  text(741,300,20,WHITE,t);
  text(741,345,18,AMBER,"Тестовая сборка для emuMMC.");
  body(378,"Закройте игру перед заменой HOME.");
  button(418,same?"Переустановить":"Скачать и установить","A",!ui.selection,false);
  button(506,"Отмена","B",ui.selection,false);
 }else if(ui.page==RESTORE){
  header("РЕЗЕРВНАЯ КОПИЯ","Вернуть прежнее меню?",AMBER);
  body(302,"Будут восстановлены файлы,");
  body(333,"сохранённые перед первой установкой.");
  body(377,"Подключение к сети не требуется.");
  button(418,"Восстановить","Y",!ui.selection,false);
  button(506,"Отмена","B",ui.selection,false);
 }else if(ui.page==DONE&&ui.self){
  header("ГОТОВО","Установщик обновлён",GREEN);
  snprintf(t,sizeof t,"MineNX Toggle %s",ui.remote);
  text(741,310,21,WHITE,t);
  body(350,"Консоль перезагружать не нужно.");
  button(418,"Открыть новую версию","X",!ui.selection,false);
  button(506,"Выйти","+",ui.selection,false);
 }else if(ui.page==DONE){
  header("ГОТОВО",ui.restored?"Меню восстановлено":"MineNX установлен",GREEN);
  body(309,"Изменения вступят в силу после");
  body(341,"перезагрузки консоли.");
  button(418,"Перезагрузить","X",!ui.selection,false);
  button(506,"Перезагрузить позже","+",ui.selection,false);
 }else if(ui.page==ERROR_PAGE){
  header("ВНИМАНИЕ","Сообщение установщика",RED);
  char *s=ui.issue;
  for(int y=298;*s&&y<487;y+=30){
   char row[180];int i=0;
   while(s[i]){int j=i+1;while((s[j]&192)==128)j++;memcpy(row,s,j);row[j]=0;if(measure(row,18,false)>438)break;i=j;}
   if(!i)break;
   if(s[i])for(int k=i;k>i/2;k--)if(s[k]==' '){i=k;break;}
   row[i]=0;text(741,y,18,WHITE,row);s+=i;while(*s==' ')s++;
  }
  button(506,"Назад","B",true,false);
 }else{
  const char *label=ui.page==CHECK?"Проверка версии":ui.page==DOWNLOAD?(ui.self?"Загрузка NRO":"Загрузка архива"):ui.page==VERIFY?(ui.self?"Проверка и замена NRO":"Проверка SHA-256"):ui.page==SAVE?"Резервная копия":ui.page==WRITE?"Установка HOME":"Восстановление";
  header(ui.self?"ОБНОВЛЕНИЕ TOGGLE":ui.page==RESTORING?"ВОЗВРАТ HOME":"УСТАНОВКА",label,BLUE);
  if(ui.page==DOWNLOAD){
   snprintf(t,sizeof t,"%d%%",ui.percent);strong(740,354,48,WHITE,t);
   right(1182,354,19,SOFT,ui.size);
  }else body(349,ui.page==CHECK?"Соединение с GitHub…":"Обработка файлов…");
  if(ui.page==DOWNLOAD){
   box(741,386,442,13,6,0x141a29);
   int filled=442*ui.percent/100;
   if(filled)box(741,386,filled,13,filled<12?0:6,BLUE);
  }else if(!ui.self&&(ui.page==VERIFY||ui.page==SAVE||ui.page==WRITE)){
   int current=ui.page-VERIFY;
   for(int i=0;i<3;i++)box(741+i*150,386,140,10,5,i<current?GREEN:i==current?BLUE:0x141a29);
   snprintf(t,sizeof t,"Этап %d из 3",current+1);
   body(435,t);
  }
  body(511,"Не выключайте консоль");
  body(543,"и не извлекайте microSD.");
 }
 box(60,647,1160,1,0,LINE);
 text(62,690,18,SOFT,"Toggle  " TOGGLE_VERSION);
 if(ui.page==START){
  box(733,667,35,27,7,SOFT);box(774,667,35,27,7,SOFT);
  strong(745,687,17,0x151a24,"L");strong(785,687,17,0x151a24,"R");
  text(822,688,19,WHITE,"Сменить вид");
  key(1078,666,"+",WHITE,0x151a24);text(1120,688,19,WHITE,"Выход");
 }else if(ui.page==CONFIRM||ui.page==RESTORE||ui.page==DONE){
  right(1218,689,19,SOFT,"↑  ↓    Выбор       A    Подтвердить");
 }
}
