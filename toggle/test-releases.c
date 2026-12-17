// SPDX-License-Identifier: GPL-3.0-only
#include <assert.h>
#include "releases.h"
#define HASH "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
#define ITEM(tag,file,pre,draft,hash) "{\"tag_name\":\"" tag "\",\"draft\":" draft ",\"prerelease\":" pre ",\"assets\":[{\"name\":\"" file "\",\"state\":\"uploaded\",\"size\":123456,\"digest\":\"sha256:" hash "\"}]}"
#define HOME "MineNX-HOME.zip"
#define NRO "MineNX-Toggle.nro"
int main(int argc,char **argv){
 const char *list="["
 ITEM("v0.23.10-home",HOME,"false","false",HASH) ","
 ITEM("v0.23.9-home",HOME,"false","false",HASH) ","
 ITEM("v0.24.0-home",HOME,"true","false",HASH) ","
 ITEM("v0.25.0-home",HOME,"false","true",HASH) ","
 ITEM("v0.26.0-home",NRO,"false","false",HASH) ","
 ITEM("v0.27.0-home",HOME,"false","false","bad") ","
 ITEM("toggle-v1.2.2",NRO,"false","false",HASH) "]";
 Release home={0},toggle={0};
 assert(parseRelease("0.23.2 123456 " HASH,&home));
 scanReleases(list,false,&home);
 scanReleases(list,true,&toggle);
 assert(!strcmp(home.version,"0.23.10")&&!strcmp(toggle.version,"1.2.2"));
 assert(parseRelease("0.24.1 123456 " HASH,&home));
 scanReleases(list,false,&home);
 scanReleases("invalid",false,&home);
 assert(!strcmp(home.version,"0.24.1"));
 if(argc==2){
  static char json[1048577];
  FILE *f=fopen(argv[1],"rb");assert(f&&fread(json,1,sizeof json-1,f));fclose(f);
  Release h={0},t={0};
  scanReleases(json,false,&h);scanReleases(json,true,&t);
  assert(h.version[0]&&t.version[0]);
  printf("%s %u %s\n%s %u %s\n",h.version,h.size,h.hash,t.version,t.size,t.hash);
 }
}
