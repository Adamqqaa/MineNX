// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "install.h"
#include "version.h"
#include <strings.h>

static bool newer(const char *version,const char *current){
 unsigned v[3],c[3];
 if(sscanf(version,"%u.%u.%u",v,v+1,v+2)!=3||
    sscanf(current,"%u.%u.%u",c,c+1,c+2)!=3)return false;
 for(int i=0;i<3;i++)if(v[i]!=c[i])return v[i]>c[i];
 return false;
}

// Only the actual hbmenu launch path may be replaced. Never guess another copy.
static bool togglePath(const char *arg,char out[512]){
 if(!arg)return false;
 if(!strncasecmp(arg,"sdmc:",5))arg+=5;
 size_t len=strlen(arg);
 if(len<13||len>480||strncasecmp(arg,"/switch/",8)||strcasecmp(arg+len-4,".nro")
    ||strpbrk(arg,"\\:\"\r\n")||strstr(arg,"/../")||strstr(arg,"/./")||strstr(arg,"//"))return false;
 snprintf(out,512,"sdmc:%s",arg);
 return true;
}
static bool isToggle(Part part,const char *version){
 const unsigned char *p=part.data;
 if(part.len<0x80||memcmp(p+16,"NRO0",4))return false;
 size_t end=le(p+24,4);
 if(end<0x80||end>part.len-56||memcmp(p+end,"ASET",4))return false;
 const unsigned char *a=p+end;
 size_t offset=le(a+24,4);
 if(offset<56||le(a+28,4)||le(a+32,4)!=0x4000||le(a+36,4)||
    offset>part.len-end||part.len-end-offset<0x4000||strlen(version)>=16)return false;
 const unsigned char *meta=a+offset;
 return !memcmp(meta,"MineNX Toggle",sizeof "MineNX Toggle")&&
        !memcmp(meta+512,"Adamqqaa",sizeof "Adamqqaa")&&
        !memcmp(meta+0x3060,version,strlen(version)+1);
}
static bool replaceToggle(const char *path,Part next,const Release *r,const char *current){
 char target[512],stage[544],backupPath[544],hex[65];
 if(!togglePath(path,target)||!newer(r->version,current))
  return fail("Update cancelled. Check the Toggle path and version.");
 digest(next.data,next.len,hex);
 if(next.len!=r->size||strcmp(hex,r->hash)||!isToggle(next,r->version))
  return fail("NRO verification failed. The installer is unchanged.");
 Part old={0};
 if(!load(target,&old))return fail("Could not open the current NRO.");
 bool valid=isToggle(old,current);
 free((void*)old.data);
 if(!valid)return fail("The Toggle file or version on the card has changed. Restart Toggle.");
 snprintf(stage,sizeof stage,"%s.new",target);
 snprintf(backupPath,sizeof backupPath,"%s.%s.bak",target,current);
 if(exists(stage)||exists(backupPath))
  return fail("A .new file or a backup of this version already exists. Check the NRO folder.");
 if(!put(stage,next)||!flushSD()){
  remove(stage);
  return fail("Could not write the update. Check available space on the microSD card.");
 }
 if(rename(target,backupPath)){
  remove(stage);
  return fail("NRO in use. Close Toggle and reopen it from hbmenu.");
 }
 if(rename(stage,target)){
  if(rename(backupPath,target))return fail("Rename the .bak file to the original NRO filename in the switch folder.");
  remove(stage);flushSD();
  return fail("Replacement failed. The previous version was restored.");
 }
 if(!flushSD()||!matches(target,next)){
  if(rename(target,stage)||rename(backupPath,target)||!flushSD())
   return fail("Write failed. Keep the .bak file and check the NRO on the card.");
  remove(stage);
  return fail("Verification on the card failed. The previous version was restored.");
 }
 return true;
}
