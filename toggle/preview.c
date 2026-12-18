#include "ui.h"
static void shot(Page p,const char *path){
 ui.page=p;render();FILE*f=fopen(path,"wb");
 fprintf(f,"P6\n1280 720\n255\n");
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)fwrite(&pixels[i][j],1,3,f);
 fclose(f);
}
int main(void){
 const char *files[]={"romfs/fonts/DejaVuSans.ttf","docs/screenshots/sunset.jpg","docs/screenshots/taiga.jpg","docs/screenshots/desert.jpg"};
 for(int i=0;i<4;i++){
  FILE*f=fopen(files[i],"rb");if(!f)return 1;fseek(f,0,2);long n=ftell(f);rewind(f);
  unsigned char *data=malloc(n);if(fread(data,1,n,f)!=(size_t)n)return 2;fclose(f);
  assets[i]=data;ends[i]=data+n;
 }
 if(!initArt())return 3;
 shot(START,"first.ppm");
 strcpy(ui.remote,"0.23.18");strcpy(ui.size,"28.1 MiB");
 shot(CONFIRM,"confirm.ppm");
 strcpy(ui.version,ui.remote);ui.overrideActive=true;
 shot(START,"toggle.ppm");changeScene(1);
 ui.percent=67;shot(DOWNLOAD,"download.ppm");
 ui.selection=1;shot(RESTORE,"restore.ppm");
 changeScene(2);shot(DONE,"done.ppm");
 strcpy(ui.issue,"Could not verify the backup. Check config/MineNX/toggle and the free space on your microSD card.");
 shot(ERROR_PAGE,"error.ppm");
 ui.self=true;ui.selection=0;changeScene(0);
 shot(CURRENT,"current.ppm");
 strcpy(ui.remote,"1.3.0");strcpy(ui.size,"4.0 MiB");
 shot(CONFIRM,"self.ppm");shot(DONE,"updated.ppm");
}
