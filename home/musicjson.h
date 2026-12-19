#pragma once
// Minimal reader for the Openverse audio search result used by the jukebox
// as the fallback catalogue. Openverse is keyless, so the console can look
// up and download freely licensed tracks without an account or a VPN.
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MUSIC_SEARCH_LIMIT 20

typedef struct {
 char title[160];
 char artist[120];
 char url[768];
 char license[48];
 char licenseVersion[24];
 char landing[320];
 char ext[8];
 char source[32];
 int durationMs;
} OnlineTrack;

static const char *mj_ws(const char *p){
 while(*p==' '||*p=='\n'||*p=='\r'||*p=='\t')p++;
 return p;
}

static const char *mj_skipString(const char *p){
 if(*p!='"')return p;
 for(p++;*p;p++){
  if(*p=='\\'){if(p[1])p++;}else if(*p=='"')return p+1;
 }
 return p;
}

static const char *mj_skipValue(const char *p,int depth);

static const char *mj_skipObject(const char *p,int depth){
 p=mj_ws(p+1);
 if(*p=='}')return p+1;
 for(;;){
  p=mj_ws(p);
  if(*p!='"')return NULL;
  p=mj_skipString(p);
  p=mj_ws(p);
  if(*p!=':')return NULL;
  p=mj_skipValue(p+1,depth+1);
  if(!p)return NULL;
  p=mj_ws(p);
  if(*p==','){p++;continue;}
  if(*p=='}')return p+1;
  return NULL;
 }
}

static const char *mj_skipArray(const char *p,int depth){
 p=mj_ws(p+1);
 if(*p==']')return p+1;
 for(;;){
  p=mj_skipValue(p,depth+1);
  if(!p)return NULL;
  p=mj_ws(p);
  if(*p==','){p++;continue;}
  if(*p==']')return p+1;
  return NULL;
 }
}

static const char *mj_skipValue(const char *p,int depth){
 if(depth>32)return NULL;
 p=mj_ws(p);
 if(*p=='"')return mj_skipString(p);
 if(*p=='{')return mj_skipObject(p,depth);
 if(*p=='[')return mj_skipArray(p,depth);
 if(!strncmp(p,"true",4))return p+4;
 if(!strncmp(p,"false",5))return p+5;
 if(!strncmp(p,"null",4))return p+4;
 const char *start=p;
 while(*p&&*p!=','&&*p!='}'&&*p!=']'&&!isspace((unsigned char)*p))p++;
 return p==start?NULL:p;
}

static int mj_hex(const char *p,unsigned *value){
 unsigned v=0;
 for(int i=0;i<4;i++){
  unsigned char c=(unsigned char)p[i];
  int d;
  if(c>='0'&&c<='9')d=c-'0';
  else if(c>='a'&&c<='f')d=c-'a'+10;
  else if(c>='A'&&c<='F')d=c-'A'+10;
  else return 0;
  v=(v<<4)|(unsigned)d;
 }
 *value=v;return 1;
}

static void mj_append(char *out,size_t cap,size_t *n,unsigned char c,int *trunc){
 if(*n+1<cap)out[(*n)++]=c;
 else *trunc=1;
}

static const char *mj_string(const char *p,char *out,size_t cap,int *trunc){
 if(cap)out[0]=0;
 if(*p!='"')return NULL;
 p++;
 size_t n=0;
 while(*p&&*p!='"'){
  unsigned char c=(unsigned char)*p;
  if(c=='\\'){
   p++;
   unsigned char escape=(unsigned char)*p;
   if(!escape)return NULL;
   p++;
   if(escape=='u'){
    unsigned cp;
    if(!mj_hex(p,&cp))return NULL;
    p+=4;
    if(cp>=0xd800&&cp<=0xdbff&&p[0]=='\\'&&p[1]=='u'){
     unsigned low;
     if(!mj_hex(p+2,&low))return NULL;
     if(low>=0xdc00&&low<=0xdfff){cp=0x10000+((cp-0xd800)<<10)+(low-0xdc00);p+=6;}
    }
    char bytes[4];
    int count;
    if(cp<0x80){bytes[0]=(char)cp;count=1;}
    else if(cp<0x800){bytes[0]=(char)(0xc0|(cp>>6));bytes[1]=(char)(0x80|(cp&0x3f));count=2;}
    else if(cp<0x10000){bytes[0]=(char)(0xe0|(cp>>12));bytes[1]=(char)(0x80|((cp>>6)&0x3f));bytes[2]=(char)(0x80|(cp&0x3f));count=3;}
    else{bytes[0]=(char)(0xf0|(cp>>18));bytes[1]=(char)(0x80|((cp>>12)&0x3f));bytes[2]=(char)(0x80|((cp>>6)&0x3f));bytes[3]=(char)(0x80|(cp&0x3f));count=4;}
    for(int i=0;i<count;i++)mj_append(out,cap,&n,(unsigned char)bytes[i],trunc);
    continue;
   }
   switch(escape){
    case '"':c='"';break;case '\\':c='\\';break;case '/':c='/';break;
    case 'b':c='\b';break;case 'f':c='\f';break;case 'n':c='\n';break;
    case 'r':c='\r';break;case 't':c='\t';break;
    default:c=escape;break;
   }
  }else p++;
  mj_append(out,cap,&n,c,trunc);
 }
 if(cap){
  if(*trunc&&n>0){
   while(n>0&&(out[n-1]&0xc0)==0x80)n--;
   if(n>0)n--;
  }
  out[n]=0;
 }
 return *p=='"'?p+1:p;
}

static void mj_setExt(OnlineTrack *track,const char *type){
 if(!strncasecmp(type,"mp3",3))snprintf(track->ext,sizeof track->ext,"mp3");
 else if(!strncasecmp(type,"ogg",3))snprintf(track->ext,sizeof track->ext,"ogg");
 else if(!strncasecmp(type,"wav",3))snprintf(track->ext,sizeof track->ext,"wav");
 else track->ext[0]=0;
}

static void mj_extFromUrl(OnlineTrack *track){
 const char *extension=strrchr(track->url,'.');
 if(!extension)return;
 if(!strncasecmp(extension,".mp3",4))strcpy(track->ext,"mp3");
 else if(!strncasecmp(extension,".ogg",4))strcpy(track->ext,"ogg");
 else if(!strncasecmp(extension,".wav",4))strcpy(track->ext,"wav");
}

static const char *mj_track(const char *p,OnlineTrack *track){
 p=mj_ws(p+1);
 if(*p=='}')return p+1;
 for(;;){
  p=mj_ws(p);
  if(*p!='"')return NULL;
  char key[32];int trunc=0;
  p=mj_string(p,key,sizeof key,&trunc);
  if(!p)return NULL;
  p=mj_ws(p);
  if(*p!=':')return NULL;
  p=mj_ws(p+1);
  if(!*p)return NULL;
  if(!strcmp(key,"title")||!strcmp(key,"creator")||!strcmp(key,"url")||
     !strcmp(key,"license")||!strcmp(key,"license_version")||
     !strcmp(key,"foreign_landing_url")||!strcmp(key,"filetype")){
   char *target=NULL;size_t cap=0;
   if(!strcmp(key,"title")){target=track->title;cap=sizeof track->title;}
   else if(!strcmp(key,"creator")){target=track->artist;cap=sizeof track->artist;}
   else if(!strcmp(key,"url")){target=track->url;cap=sizeof track->url;}
   else if(!strcmp(key,"license")){target=track->license;cap=sizeof track->license;}
   else if(!strcmp(key,"license_version")){target=track->licenseVersion;cap=sizeof track->licenseVersion;}
   else if(!strcmp(key,"foreign_landing_url")){target=track->landing;cap=sizeof track->landing;}
   if(target){
    if(*p=='"'){int fieldTrunc=0;p=mj_string(p,target,cap,&fieldTrunc);}
    else p=mj_skipValue(p,0);
   }else{
    char type[16];
    if(*p=='"'){int fieldTrunc=0;p=mj_string(p,type,sizeof type,&fieldTrunc);mj_setExt(track,type);}
    else p=mj_skipValue(p,0);
   }
  }else if(!strcmp(key,"duration")){
   if(*p>='0'&&*p<='9'){
    char *end=NULL;long value=strtol(p,&end,10);
    if(end!=p){track->durationMs=(int)value;p=end;}else p=mj_skipValue(p,0);
   }else p=mj_skipValue(p,0);
  }else p=mj_skipValue(p,0);
  if(!p)return NULL;
  p=mj_ws(p);
  if(*p==','){p++;continue;}
  if(*p=='}')return p+1;
  return NULL;
 }
}

static int musicParseTracks(const char *json,OnlineTrack *out,int max){
 if(!json||!out||max<=0)return 0;
 const char *p=strstr(json,"\"results\"");
 if(!p)return 0;
 p=strchr(p,':');
 if(!p)return 0;
 p=mj_ws(p+1);
 if(*p!='[')return 0;
 p++;
 int count=0;
 for(;;){
  p=mj_ws(p);
  if(!p||!*p)break;
  if(*p==']')break;
  if(*p==','){p++;continue;}
  if(*p!='{'){p=mj_skipValue(p,0);if(!p)break;continue;}
  OnlineTrack track;memset(&track,0,sizeof track);
  p=mj_track(p,&track);
  if(!p)break;
  if(!track.ext[0])mj_extFromUrl(&track);
  if(track.url[0]&&!strncmp(track.url,"https://",8)&&track.ext[0]&&track.title[0]){
   snprintf(track.source,sizeof track.source,"Openverse");
   if(count<max)out[count++]=track;else break;
  }
  p=mj_ws(p);
  if(*p==',')p++;
 }
 return count;
}

static int musicEncodeQuery(const char *input,char *out,size_t cap){
 if(!out||cap<1)return 0;
 static const char hex[]="0123456789ABCDEF";
 size_t n=0;
 for(const unsigned char *p=(const unsigned char*)input;*p;p++){
  unsigned char c=*p;
  int plain=(c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'||c=='~';
  if(plain){
   if(n+2>cap)return 0;
   out[n++]=c;
  }else{
   if(n+4>cap)return 0;
   out[n++]='%';out[n++]=hex[c>>4];out[n++]=hex[c&15];
  }
 }
 out[n]=0;
 return 1;
}
