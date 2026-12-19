#pragma once
// Parser for Muzofond's keyless search/track pages. Each track is a list item
// with data-artist, data-title and data-duration attributes; the nested
// "play" list item carries an HTTPS wrapper URL that returns the MP3 directly.
// The site requires neither an account nor a special client, so the console
// can search it and download MP3 files with the existing curl worker.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int mz_attr(const char *start,const char *end,const char *name,const char **value,size_t *length){
 size_t n=strlen(name);
 for(const char *p=start;p+n<end;p++){
  if(p>start&&p[-1]!=' '&&p[-1]!='\t'&&p[-1]!='\n'&&p[-1]!='\r')continue;
  if(strncmp(p,name,n))continue;
  const char *q=p+n;
  while(q<end&&(*q==' '||*q=='\t'))q++;
  if(q>=end||*q!='=')continue;
  q++;
  while(q<end&&(*q==' '||*q=='\t'))q++;
  if(q>=end||(*q!='"'&&*q!='\''))continue;
  char quote=*q++;
  const char *from=q;
  while(q<end&&*q!=quote)q++;
  if(q>=end)return 0;
  *value=from;*length=(size_t)(q-from);
  return 1;
 }
 return 0;
}

static void mz_codepoint(char *out,size_t cap,size_t *used,unsigned cp){
 char bytes[4];int n=0;
 if(cp<0x80)bytes[n++]=(char)cp;
 else if(cp<0x800){bytes[n++]=(char)(0xc0|(cp>>6));bytes[n++]=(char)(0x80|(cp&0x3f));}
 else if(cp<0x10000){bytes[n++]=(char)(0xe0|(cp>>12));bytes[n++]=(char)(0x80|((cp>>6)&0x3f));bytes[n++]=(char)(0x80|(cp&0x3f));}
 else if(cp<0x110000){bytes[n++]=(char)(0xf0|(cp>>18));bytes[n++]=(char)(0x80|((cp>>12)&0x3f));bytes[n++]=(char)(0x80|((cp>>6)&0x3f));bytes[n++]=(char)(0x80|(cp&0x3f));}
 for(int i=0;i<n&&*used+1<cap;i++)out[(*used)++]=bytes[i];
}

static int mz_entity(const char *text,size_t left,size_t *consumed){
 if(left<3||text[0]!='&')return -1;
 if(left>=5&&!memcmp(text,"&amp;",5)){*consumed=5;return '&';}
 if(left>=6&&!memcmp(text,"&quot;",6)){*consumed=6;return '"';}
 if(left>=5&&!memcmp(text,"&#39;",5)){*consumed=5;return '\'';}
 if(left>=6&&!memcmp(text,"&apos;",6)){*consumed=6;return '\'';}
 if(left>=4&&!memcmp(text,"&lt;",4)){*consumed=4;return '<';}
 if(left>=4&&!memcmp(text,"&gt;",4)){*consumed=4;return '>';}
 if(left>=6&&!memcmp(text,"&nbsp;",6)){*consumed=6;return ' ';}
 if(text[1]=='#'){
  size_t i=2;int hex=0;unsigned cp=0;
  if(i<left&&(text[i]=='x'||text[i]=='X')){hex=1;i++;}
  size_t first=i;
  while(i<left&&text[i]!=';'){
   unsigned char c=(unsigned char)text[i];int d;
   if(c>='0'&&c<='9')d=c-'0';
   else if(hex&&c>='a'&&c<='f')d=c-'a'+10;
   else if(hex&&c>='A'&&c<='F')d=c-'A'+10;
   else return -1;
   if(cp>0x10ffff)return -1;
   cp=cp*(hex?16u:10u)+(unsigned)d;i++;
  }
  if(i<=first||i>=left||text[i]!=';')return -1;
  *consumed=i+1;
  return (int)cp;
 }
 return -1;
}

static void mz_copy(const char *source,size_t length,char *out,size_t cap){
 size_t n=0;
 for(size_t i=0;i<length&&n+1<cap;){
  if(source[i]=='&'){
   size_t consumed=0;
   int cp=mz_entity(source+i,length-i,&consumed);
   if(cp>=0){
    if(cp<' ')cp=' ';
    mz_codepoint(out,cap,&n,(unsigned)cp);
    i+=consumed;
    continue;
   }
  }
  out[n++]=source[i++];
 }
 size_t k=n;
 while(k>0&&((unsigned char)out[k-1]&0xc0)==0x80)k--;
 if(k>0){
  unsigned char lead=(unsigned char)out[k-1];
  int need=lead<0x80?1:(lead&0xe0)==0xc0?2:(lead&0xf0)==0xe0?3:(lead&0xf8)==0xf0?4:1;
  if(k-1+(size_t)need>n)n=k-1;
 }
 out[n]=0;
}

static int mz_span(const char *start,const char *end,const char *type,char *out,size_t cap){
 char open[64],close[]="</span>";
 if(snprintf(open,sizeof open,"<span class=\"%s\">",type)>=(int)sizeof open)return 0;
 const char *p=strstr(start,open);
 if(!p||p>=end)return 0;
 p+=strlen(open);
 const char *q=strstr(p,close);
 if(!q||q>=end)return 0;
 mz_copy(p,(size_t)(q-p),out,cap);
 return out[0]!=0;
}

static int musicParseMuzofond(const char *html,OnlineTrack *out,int max){
 if(!html||!out||max<=0)return 0;
 int count=0;
 const char *p=html;
 static const char marker[]="<li class=\"item\"";
 while(count<max&&(p=strstr(p,marker))){
  const char *tagEnd=strchr(p,'>');
  if(!tagEnd)break;
  const char *next=strstr(tagEnd+1,marker);
  const char *blockEnd=next?next:html+strlen(html);
  const char *value=NULL;size_t length=0;
  OnlineTrack track;memset(&track,0,sizeof track);
  int ok=1;
  int title=0,artist=0;
  if(mz_attr(p,tagEnd,"data-title",&value,&length)){
   mz_copy(value,length,track.title,sizeof track.title);
   title=track.title[0]!=0;
  }
  if(mz_attr(p,tagEnd,"data-artist",&value,&length)){
   mz_copy(value,length,track.artist,sizeof track.artist);
   artist=track.artist[0]!=0;
  }
  if(ok&&!title)title=mz_span(tagEnd,blockEnd,"track",track.title,sizeof track.title);
  if(ok&&!artist)artist=mz_span(tagEnd,blockEnd,"artist",track.artist,sizeof track.artist);
  if(ok&&(!title||!artist))ok=0;
  if(ok&&mz_attr(p,tagEnd,"data-duration",&value,&length)){
   char duration[24];
   if(length>=sizeof duration)ok=0;
   else{
    memcpy(duration,value,length);duration[length]=0;
    long seconds=strtol(duration,NULL,10);
    if(seconds>0&&seconds<24*3600)track.durationMs=(int)(seconds*1000);
   }
  }
  if(ok&&mz_attr(p,tagEnd,"data-id",&value,&length)&&length<sizeof track.landing-32){
   char id[32];
   if(length<sizeof id){
    memcpy(id,value,length);id[length]=0;
    char *end=NULL;strtoull(id,&end,10);
    if(end&&end!=id)snprintf(track.landing,sizeof track.landing,"https://muzofond.fm/track/%s",id);
   }
  }
  if(ok){
   const char *url=strstr(tagEnd,"data-url=\"");
   if(!url||url>=blockEnd)ok=0;
   else{
    url+=10;const char *urlEnd=strchr(url,'"');
    if(!urlEnd||urlEnd>=blockEnd)ok=0;
    else{
     mz_copy(url,(size_t)(urlEnd-url),track.url,sizeof track.url);
     if(strncmp(track.url,"https://",8))ok=0;
    }
   }
  }
  if(ok){
   snprintf(track.source,sizeof track.source,"Muzofond");
   snprintf(track.ext,sizeof track.ext,"mp3");
   out[count++]=track;
  }
  if(!next)break;
  p=next;
 }
 return count;
}
