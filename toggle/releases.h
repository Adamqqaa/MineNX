// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "self.h"
#include <json-c/json.h>

static const char *field(json_object *obj,const char *key){
 json_object *v=json_object_object_get(obj,key);
 return json_object_is_type(v,json_type_string)?json_object_get_string(v):"";
}

// GitHub's "latest" mixes two independently versioned products.
static void scanReleases(const char *json,bool self,Release *best){
 json_object *root=json_tokener_parse(json);
 if(json_object_is_type(root,json_type_array)){
  for(size_t i=0;i<json_object_array_length(root);i++){
   json_object *r=json_object_array_get_idx(root,i);
   if(!json_object_is_type(r,json_type_object))continue;
   json_object *draft=json_object_object_get(r,"draft"),*pre=json_object_object_get(r,"prerelease");
   if(!json_object_is_type(draft,json_type_boolean)||json_object_get_boolean(draft)||
      !json_object_is_type(pre,json_type_boolean)||json_object_get_boolean(pre))continue;
   char version[20],tag[48];
   const char *name=field(r,"tag_name");
   if(sscanf(name,self?"toggle-v%19[0-9.]":"v%19[0-9.]",version)!=1)continue;
   snprintf(tag,sizeof tag,self?"toggle-v%s":"v%s-home",version);
   if(strcmp(name,tag))continue;
   json_object *assets=json_object_object_get(r,"assets");
   if(!json_object_is_type(assets,json_type_array))continue;
   for(size_t j=0;j<json_object_array_length(assets);j++){
    json_object *a=json_object_array_get_idx(assets,j);
    if(!json_object_is_type(a,json_type_object)||
       strcmp(field(a,"name"),self?"MineNX-Toggle.nro":"MineNX-HOME.zip")||
       strcmp(field(a,"state"),"uploaded"))continue;
    const char *hash=field(a,"digest");
    int64_t size=json_object_get_int64(json_object_object_get(a,"size"));
    if(size<1024||size>LIMIT||strlen(hash)!=71||strncmp(hash,"sha256:",7))continue;
    char line[128];Release candidate={0};
    snprintf(line,sizeof line,"%s %u %s",version,(unsigned)size,hash+7);
    if(parseRelease(line,&candidate)&&(!best->version[0]||newer(version,best->version)))
     *best=candidate;
   }
  }
 }
 json_object_put(root);
}
