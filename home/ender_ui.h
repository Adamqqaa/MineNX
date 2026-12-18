// Ender chest palette and pixel trim shared by carousels and menu controls.
static U menuInk(bool active){return active?rgb(255,255,155):~0u;}
static U menuAccent(void){return rgb(169,226,208);}

static void enderFrame(int x,int y,int w,int h,int p,bool active){
 if(p<=0)return;
 rectangle(x-p,y-p,w+2*p,h+2*p,rgb(10,8,18));
 rectangle(x,y,w,h,active?rgb(247,245,255):rgb(11,15,20));
 rectangle(x+p,y+p,w-2*p,h-2*p,rgb(63,113,104));
 rectangle(x+2*p,y+2*p,w-3*p,h-3*p,rgb(16,37,40));
 rectangle(x+2*p,y+2*p,w-4*p,h-4*p,rgb(31,63,61));
 rectangle(x+3*p,y+3*p,w-6*p,h-6*p,active?rgb(154,80,213):rgb(10,19,24));
 if(active){
  rectangle(x+4*p,y+4*p,w-8*p,h-8*p,rgb(24,18,37));
  int cx=x+w/2,cy=y+h-2*p;
  rectangle(cx-3*p,cy-2*p,6*p,6*p,rgb(27,23,24));
  rectangle(cx-2*p,cy-p,4*p,4*p,rgb(166,106,35));
  rectangle(cx-2*p,cy-p,3*p,3*p,rgb(255,206,71));
  rectangle(cx-2*p,cy-p,3*p,p,rgb(255,246,170));
 }
}
static void enderSlot(int l,int t,int s,bool active){
 int p=(s+20)/40;
 enderFrame(l-4*p,t-4*p,s+8*p,s+8*p,p,active);
}
static void menuButton(int x,int y,int w,int h,const char *name,bool active){
 enderFrame(x,y,w,h,2,active);
 textAt(name,x+(w-textWidth(name))/2,y+(h-FONT)/2,menuInk(active));
}
static void menuTitle(const char *title,int icon,int y){
 int w=textWidth(title);
 if(w>1080){label(title,y,0,~0u);return;}
 sprite(icon,640-w/2-46,y-2,32,32);
 textAt(title,640-w/2,y,~0u);
 sprite(icon,640+w/2+14,y-2,32,32);
}
