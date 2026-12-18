#pragma once
#include "translations.h"
#include "unicode.h"
static int languageChoice,systemLocale=1;
static int activeLocale(void){return languageChoice?languageChoice-1:systemLocale;}
static void readSystemLocale(void){
#ifdef __SWITCH__
 u64 code;
 SetLanguage lang;
 if(R_FAILED(setGetSystemLanguage(&code))||R_FAILED(setMakeLanguage(code,&lang)))return;
 static const unsigned char mapping[]={9,1,2,3,4,5,11,10,6,7,0,12,1,2,5,11,12,8};
 if((unsigned)lang<sizeof mapping)systemLocale=mapping[lang];
#endif
}
static const char *tr(const char *key){
 int locale=activeLocale();
 if(!locale)return key;
 int lo=0,hi=sizeof messages/sizeof *messages;
 while(lo<hi){
  int mid=(lo+hi)/2,cmp=strcmp(key,messages[mid][0]);
  if(!cmp)return messages[mid][locale];
  if(cmp<0)hi=mid;else lo=mid+1;
 }
 return key;
}
enum { EXTRA_COUNT=sizeof extraFont/sizeof *extraFont, EXTRA_COLS=51 };
static int unicodeLetter(unsigned code){
 int lo=0,hi=EXTRA_COUNT;
 while(lo<hi){
  int m=(lo+hi)/2;
  if(extraFont[m].code==code)return 256+m;
  if(code<extraFont[m].code)hi=m;else lo=m+1;
 }
 return 31;
}
