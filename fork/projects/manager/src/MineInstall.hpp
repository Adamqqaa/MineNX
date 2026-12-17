// MineNX integration for CardsNX 2.2. HOME selector, modified 2026-12-17.
#pragma once
#include <cstdio>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <cerrno>
#include <cstdint>
#include <zlib.h>
namespace mine {
struct Asset {const char *src,*dst;size_t size;unsigned crc;};
inline constexpr const char* menu="sdmc:/switch/CardsNX/bin/menu/main";
inline constexpr const char* backup="sdmc:/switch/CardsNX/bin/menu/main.before-MineNX";
inline constexpr const char* stage="sdmc:/switch/CardsNX/bin/menu/main.MineNX-stage";
inline const Asset files[]={
#include "MinePayload.inc"
};
inline bool exists(const std::string &p){struct stat st{};return !stat(p.c_str(),&st)||errno!=ENOENT;}
inline bool mkdirSafe(const char *p){
 if(!mkdir(p,0777))return true;
 struct stat st{};return errno==EEXIST&&!stat(p,&st)&&S_ISDIR(st.st_mode);
}
inline bool stream(const Asset &a,const char *src,const char *target){
 static unsigned char block[65536];
 FILE *f=fopen(src,"rb");if(!f)return false;
 FILE *out=target?fopen(target,"wb"):nullptr;
 if(target&&!out){fclose(f);return false;}
 size_t total=0;uLong sum=0;bool ok=true;
 while(size_t n=fread(block,1,sizeof block,f)){
  total+=n;
  if(total>a.size||(out&&fwrite(block,1,n,out)!=n)){ok=false;break;}
  sum=crc32(sum,block,n);
 }
 if(ferror(f))ok=false;
 fclose(f);if(out&&fclose(out))ok=false;
 return ok&&total==a.size&&sum==a.crc;
}
inline bool valid(const char *path){
 unsigned char h[256];
 FILE *f=fopen(path,"rb");if(!f)return false;
 bool ok=fread(h,1,sizeof h,f)==sizeof h&&!memcmp(h,"NSO0",4);
 if(ok)ok=!fseek(f,0,SEEK_END)&&ftell(f)>65536;
 fclose(f);return ok;
}
inline std::string install(bool restore){
 const auto &a=files[0];
 if(!valid(menu)||exists(stage)||restore!=exists(backup))
  return "Проверьте main и резервную копию в CardsNX/bin/menu.";
 if(restore){
  if(!valid(backup)||!stream(a,menu,nullptr))
   return "Файлы меню изменены. Автоматический откат отменён.";
  if(rename(menu,stage))return "Не удалось переместить активное меню.";
  if(rename(backup,menu)){
   if(rename(stage,menu))return "До перезагрузки верните main.before-MineNX в main!";
   return "Не удалось вернуть CardsNX.";
  }
  if(remove(stage))return "CardsNX восстановлен. Удалите main.MineNX-stage вручную.";
  return {};
 }
 if(stream(a,menu,nullptr))return "MineNX уже установлен. Нет копии оригинала.";
 if(!stream(a,a.src,stage)||!stream(a,stage,nullptr)){
  remove(stage);return "Ошибка записи или проверки. Проверьте microSD.";
 }
 if(rename(menu,backup)){remove(stage);return "Меню занято. Запустите из hbmenu.";}
 if(rename(stage,menu)){
  if(rename(backup,menu))return "До перезагрузки верните main.before-MineNX в main!";
  remove(stage);return "Не удалось применить тему. CardsNX сохранён.";
 }
 return {};
}
}
