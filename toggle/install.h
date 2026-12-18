// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <errno.h>
#include <sys/stat.h>
#include <zlib.h>
#ifdef __SWITCH__
#include <switch.h>
static bool flushSD(void){return R_SUCCEEDED(fsdevCommitDevice("sdmc"));}
#else
#include <openssl/sha.h>
#define sha256CalculateHash(dst,p,n) SHA256(p,n,dst)
static bool flushSD(void){return true;}
#endif
#define ROOT "sdmc:/"
#define DIR ROOT "config/MineNX/toggle/"
#define MENU ROOT "switch/CardsNX/bin/menu/main"
#define HOME_OVERRIDE ROOT "atmosphere/contents/0100000000001000"
#define DAEMON HOME_OVERRIDE "/exefs.nsp"
#define LIMIT (48u*1024*1024)
#define NFILES 4
static const char *paths[]={MENU ".npdm",MENU,ROOT "config/CardsNX/frontend.txt",DAEMON};
static const char *magic[]={"META","NSO0","cards\n","PFS0"};
static const char *orig[]={DIR "npdm.bak",DIR "menu.bak",DIR "frontend.bak",DIR "daemon.bak"};
typedef struct {const unsigned char *data;size_t len;} Part;
typedef struct {char version[20];unsigned size;char hash[65];} Release;
static char error[160];
static bool fail(const char *msg){snprintf(error,sizeof error,"%s",msg);return false;}
static void digest(const void *data,size_t n,char hex[65]){
 unsigned char hash[32];sha256CalculateHash(hash,data,n);
 for(int i=0;i<32;i++)sprintf(hex+i*2,"%02x",hash[i]);
}
static bool parseRelease(const char *s,Release *r){
 char extra;unsigned a,b,c;char canonical[64];
 if(sscanf(s,"%19[0-9.] %u %64[0-9a-f] %c",r->version,&r->size,r->hash,&extra)!=3||
    strlen(r->hash)!=64||r->size<1024||r->size>LIMIT||
    sscanf(r->version,"%4u.%4u.%4u",&a,&b,&c)!=3)return false;
 snprintf(canonical,sizeof canonical,"%u.%u.%u",a,b,c);
 return !strcmp(canonical,r->version);
}
static unsigned le(const unsigned char *p,int len){
 unsigned x=0;while(len)x=(x<<8)|p[--len];return x;
}
// Stored ZIP records in a fixed order. Never use an archive path as an output path.
static bool unpack(const unsigned char *p,size_t n,const Release *r,Part parts[]){
 char hex[65];digest(p,n,hex);
 if(n!=r->size||strcmp(hex,r->hash))return fail("Archive SHA-256 mismatch. No files were changed.");
 for(int i=0;i<NFILES;i++){
  const char *name=paths[i]+strlen(ROOT);
  size_t k=strlen(name);
  if(n<30+k||le(p,4)!=0x04034b50||le(p+6,4)||le(p+26,2)!=k||
     le(p+28,2)||memcmp(p+30,name,k))return fail("Invalid archive layout.");
  unsigned size=le(p+18,4);
  const unsigned char *body=p+30+k;
  if(size>n-30-k||size!=le(p+22,4)||size<strlen(magic[i])||
     memcmp(body,magic[i],strlen(magic[i]))||crc32(0,body,size)!=le(p+14,4))
     return fail("The HOME menu file is damaged.");
  parts[i]=(Part){body,size};p=body+size;n-=30+k+size;
 }
 return (n>=22&&le(p,4)==0x02014b50&&le(p+n-22,4)==0x06054b50&&le(p+n-12,2)==NFILES)
    ||fail("The archive download is incomplete.");
}
static bool exists(const char *p){struct stat st;return !stat(p,&st)||errno!=ENOENT;}
static bool folders(void){
 const char *dirs[]={ROOT "config",ROOT "config/MineNX",ROOT "config/MineNX/toggle",ROOT "config/CardsNX",
   ROOT "switch",ROOT "switch/CardsNX",ROOT "switch/CardsNX/bin",ROOT "switch/CardsNX/bin/menu",
   ROOT "atmosphere/contents",ROOT "atmosphere/contents/0100000000001000"};
 if(!exists(ROOT "atmosphere"))return fail("The atmosphere folder is missing from the microSD card.");
 for(unsigned i=0;i<sizeof dirs/sizeof *dirs;i++){
  const char *dir=dirs[i];
  struct stat st;if(mkdir(dir,0777)&&(stat(dir,&st)||!S_ISDIR(st.st_mode)))return fail("Could not create folders on the microSD card.");
 }
 return true;
}
static unsigned char buf[65536];
static bool matches(const char *path,Part part){
 if(!part.data)return !exists(path);
 FILE *f=fopen(path,"rb");if(!f)return false;
 size_t pos=0;
 while(pos<part.len){
  size_t n=part.len-pos;if(n>sizeof buf)n=sizeof buf;
  if(fread(buf,1,n,f)!=n||memcmp(buf,part.data+pos,n))break;
  pos+=n;
 }
 bool ok=pos==part.len&&fgetc(f)==EOF&&!ferror(f);fclose(f);return ok;
}
static bool put(const char *path,Part part){
 FILE *f=fopen(path,"wb");if(!f)return false;
 bool ok=fwrite(part.data,1,part.len,f)==part.len;
 return !fclose(f)&&ok&&matches(path,part);
}
static bool load(const char *path,Part *part){
 FILE *f=fopen(path,"rb");if(!f)return false;
 long len=fseek(f,0,SEEK_END)?-1:ftell(f);
 if(len<0||len>LIMIT){fclose(f);return false;}
 rewind(f);unsigned char *p=malloc(len+1);
 bool ok=p&&fread(p,1,len,f)==(size_t)len;fclose(f);
 if(!ok){free(p);return false;}
 p[len]=0;*part=(Part){p,len};return true;
}
static void releaseParts(Part *p){for(int i=0;i<NFILES;i++)free((void*)p[i].data);}
#define BACKUP DIR "original.sha256"
#define VERSION_FILE DIR "version"
// Move all HOME overrides together, including loose ExeFS files and flags.
static bool stockHome(void){
 if(!exists(ROOT "atmosphere"))return fail("Check the atmosphere folder on the SD card.");
 if(exists(HOME_OVERRIDE)){
  char inactive[128];
  unsigned slot=0;
  do{
   if(slot>=1000)return fail("Check disabled HOME folders under atmosphere.");
   snprintf(inactive,sizeof inactive,ROOT "atmosphere/MineNX-disabled-%03u",slot++);
  }while(exists(inactive));
  if(rename(HOME_OVERRIDE,inactive))
   return fail("Could not move the HOME folder. Check the SD card before restarting.");
  if(!flushSD()||exists(HOME_OVERRIDE)||!exists(inactive))
   return fail("Could not verify the move. Check the HOME folder before restarting.");
 }
 if(exists(VERSION_FILE)&&remove(VERSION_FILE))
  return fail("HOME disabled. Could not clear the MineNX version file.");
 return flushSD()||fail("Could not commit SD card changes.");
}
static bool backup(void){
 if(exists(BACKUP))return true;
 char hashes[NFILES][65]={{0}};
 for(int i=0;i<NFILES;i++){
  if(exists(orig[i]))return fail("Incomplete backup. Copy config/MineNX/toggle to your computer for safekeeping.");
  if(!exists(paths[i]))continue;
  Part src={0};if(!load(paths[i],&src))return fail("Could not read the HOME files.");
  digest(src.data,src.len,hashes[i]);
  bool ok=put(orig[i],src);free((void*)src.data);
  if(!ok)return fail("Could not create a backup. Check available space.");
 }
 return (put(BACKUP,(Part){(unsigned char*)hashes,sizeof hashes})&&flushSD())||fail("Could not write the backup.");
}
static bool originals(Part *out){
 Part h={0};if(!load(BACKUP,&h))return false;
 bool ok=h.len==NFILES*65;
 for(int i=0;ok&&i<NFILES;i++){
  const unsigned char *expected=h.data+65*i;
  if(!expected[0]){ok=!exists(orig[i]);continue;}
  char hex[65];ok=load(orig[i],&out[i]);
  if(ok){digest(out[i].data,out[i].len,hex);ok=!memcmp(expected,hex,65);}
 }
 free((void*)h.data);return ok;
}
static bool checkOriginals(Part *prior){
 for(int i=0;i<NFILES;i++){
  if(!matches(paths[i],prior[i]))return fail("Files on the card have changed. Check config/MineNX/toggle.");
 }
 return true;
}
static bool apply(Part *parts,const char *version){
 char stage[NFILES][160],old[NFILES][160];
 bool changed[NFILES]={0},moved[NFILES]={0},placed[NFILES]={0},created[NFILES]={0};
 if(!folders())return false;
 for(int i=0;i<NFILES;i++){
  snprintf(stage[i],160,"%s.mnx-new",paths[i]);snprintf(old[i],160,"%s.mnx-old",paths[i]);
  if(exists(stage[i])||exists(old[i]))return fail("Update interrupted. Check the .mnx-old and .mnx-new files.");
  changed[i]=!matches(paths[i],parts[i]);
 }
 for(int i=0;i<NFILES;i++)if(changed[i]&&parts[i].data){
  created[i]=true;
  if(!put(stage[i],parts[i]))goto rollback;
 }
 if(!flushSD())goto rollback;
 for(int k=0;k<NFILES;k++){
  int i=version?k:NFILES-1-k; // activate last, deactivate first
  if(!changed[i])continue;
  if(exists(paths[i])){
   if(rename(paths[i],old[i]))goto rollback;
   moved[i]=true;
  }
  if(parts[i].data){
   if(rename(stage[i],paths[i]))goto rollback;
   placed[i]=true;
  }
 }
 if(!flushSD())goto rollback;
 for(int i=0;i<NFILES;i++)if(moved[i]&&remove(old[i]))return fail("Installation complete. Check for leftover .mnx-old files.");
 if(version){
  if(!put(VERSION_FILE,(Part){(const unsigned char*)version,strlen(version)}))return fail("HOME installed, but the version number could not be saved.");
 }else if(exists(VERSION_FILE)&&remove(VERSION_FILE))return fail("HOME restored, but the version number could not be cleared.");
 return flushSD()||fail("Could not write to the microSD card.");
rollback:;
 bool ok=true;
 for(int k=NFILES-1;k>=0;k--){
  int i=version?k:NFILES-1-k;
  if(placed[i]&&remove(paths[i]))ok=false;
  if(moved[i]&&rename(old[i],paths[i]))ok=false;
  if(created[i]&&exists(stage[i])&&remove(stage[i]))ok=false;
 }
 return fail(flushSD()&&ok?"The card is busy or full. Changes were rolled back.":"Rollback failed. Check the card before restarting.");
}
