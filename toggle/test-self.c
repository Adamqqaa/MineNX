// SPDX-License-Identifier: GPL-3.0-only
#include <assert.h>
#include <stdio.h>
static int failAt;
static int mockRename(const char *a,const char *b){
 if(failAt&&!--failAt)return -1;
 return rename(a,b);
}
#define rename mockRename
#include "self.h"
#undef rename

int main(int argc,char **argv){
 assert(argc==4);
 assert(!mkdir(ROOT,0777)&&!mkdir(ROOT "switch",0777));
 char target[512];
 assert(!togglePath(NULL,target));
 assert(!togglePath("/switch/../hbmenu.nro",target));
 assert(!togglePath("sdmc:/hbmenu.nro",target));
 assert(!togglePath("sdmc:/switch/Toggle.nro.new",target));
 assert(togglePath("/switch/sub dir/Toggle.nro",target));
 assert(!strcmp(target,"sdmc:/switch/sub dir/Toggle.nro"));
 assert(togglePath("sdmc:/switch/Custom Toggle.nro",target));
 Release r={0};
 Part old={0},next={0},index={0};
 assert(load(argv[1],&old)&&load(argv[2],&next)&&load(argv[3],&index));
 assert(parseRelease((char*)index.data,&r));
 assert(!strcmp(r.version,TOGGLE_VERSION));
 assert(isToggle(old,"0.0.1")&&isToggle(next,TOGGLE_VERSION));
 assert(newer("1.10.0","1.9.9"));
 assert(!newer("1.2.0","1.2.0")&&!newer("1.1.9","1.2.0"));
 assert(put(target,old));
 assert(!replaceToggle(target,next,&r,"0.0.2"));
 assert(!replaceToggle(target,next,&r,TOGGLE_VERSION));
 unsigned char *bytes=(unsigned char*)next.data;
 bytes[100]^=1;
 assert(!replaceToggle(target,next,&r,"0.0.1")&&matches(target,old));
 bytes[100]^=1;
 assert(!isToggle((Part){next.data,38},TOGGLE_VERSION));
 bytes[16]^=1;assert(!isToggle(next,TOGGLE_VERSION));bytes[16]^=1;
 for(int i=1;i<=2;i++){
  failAt=i;
  assert(!replaceToggle(target,next,&r,"0.0.1"));
  assert(matches(target,old)&&!exists(ROOT "switch/Custom Toggle.nro.new"));
 }
 assert(replaceToggle(target,next,&r,"0.0.1"));
 assert(matches(target,next));
 assert(matches(ROOT "switch/Custom Toggle.nro.0.0.1.bak",old));
 assert(!exists(ROOT "atmosphere")&&!exists(ROOT "config"));
 assert(!replaceToggle(target,next,&r,"0.0.1"));
 puts("Self-update OK: 0.0.1 to " TOGGLE_VERSION ", path, NACP, SHA, rollback, backup, downgrade, HOME isolation");
}
