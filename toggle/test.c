// Build on the host with OpenSSL, zlib. Run only in a temporary directory.
#include <assert.h>
#include <stdio.h>
static int countdown;
static int test_rename(const char *from,const char *to){
 if(countdown&&!--countdown)return -1;
 return rename(from,to);
}
#define rename test_rename
#include "install.h"
#undef rename
int main(int argc,char **argv){
 assert(argc==4);
 assert(!mkdir("sdmc:",0777));
 assert(!mkdir(ROOT "atmosphere",0777));
 Part zip={0},index={0},files[4]={0},saved[4]={0};
 Release ver={0};
 assert(load(argv[1],&index)&&load(argv[2],&zip));
 assert(parseRelease((char*)index.data,&ver));
 assert(unpack(zip.data,zip.len,&ver,files));
 assert(!unpack(zip.data,zip.len-1,&ver,files));
 ((unsigned char*)zip.data)[120]^=1;
 assert(!unpack(zip.data,zip.len,&ver,files));
 ((unsigned char*)zip.data)[120]^=1;
 assert(unpack(zip.data,zip.len,&ver,files));
 assert(folders());
 Part previous[4]={0};
 for(int i=0;i<4;i++)if(atoi(argv[3])&(1<<i)){
  previous[i]=(Part){(unsigned char*)"original",8};assert(put(paths[i],previous[i]));
 }
 assert(backup()&&originals(saved)&&checkOriginals(saved));
 for(int i=0;i<4;i++)assert(matches(paths[i],saved[i]));
 countdown=4;
 assert(!apply(files,ver.version));
 for(int i=0;i<4;i++)assert(matches(paths[i],previous[i]));
 assert(apply(files,ver.version)&&apply(files,ver.version));
 for(int i=0;i<4;i++)assert(matches(paths[i],files[i]));
 Part next[4];memcpy(next,files,sizeof next);
 next[1]=(Part){(unsigned char*)"NEW",3};
 assert(apply(next,"0.23.2")&&matches(paths[1],next[1]));
 assert(put(HOME_OVERRIDE "/extra.flag",next[1]));
 countdown=1;
 assert(!stockHome()&&exists(DAEMON)&&exists(VERSION_FILE));
 assert(stockHome()&&!exists(HOME_OVERRIDE));
 assert(matches(ROOT "atmosphere/MineNX-disabled-000/extra.flag",next[1]));
 assert(apply(files,ver.version));
 assert(remove(BACKUP)==0&&remove(VERSION_FILE)==0);
 assert(stockHome()&&!exists(HOME_OVERRIDE));
 assert(exists(ROOT "atmosphere/MineNX-disabled-001/exefs.nsp"));
 assert(stockHome());
 assert(!exists(VERSION_FILE));
 releaseParts(saved);free((void*)zip.data);free((void*)index.data);
 puts("OK: ZIP hash, interrupted replacement, install, reinstall, update, restore");
}
