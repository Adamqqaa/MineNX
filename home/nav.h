// One gesture produces one axis. Release the previous gesture on menu transitions.
typedef struct {int context,axis,blocked;float wait,held;} NavState;
typedef struct {int x,y,first;} NavPulse;
static NavPulse menuPulse(NavState*s,int context,int dx,int dy,int x,int y,float dt,int fast){
 NavPulse out={0};
 int ax=abs(x),ay=abs(y);
 if(!dx&&!dy){
  int threshold=s->axis||s->blocked?10500:17500;
  if(ax>threshold||ay>threshold){
   int horizontal=ax>=ay;
   if(s->axis&&abs(ax-ay)<4200)horizontal=abs(s->axis)==1;
   if(horizontal)dx=x>0?1:-1;
   else dy=y>0?-1:1;
  }
 }
 if(dy)dx=0;
 int dir=dx+dy*2;
 if(s->context!=context){s->context=context;s->blocked=s->axis!=0;s->axis=0;}
 if(!dir){s->blocked=s->axis=0;return out;}
 if(s->blocked)return out;
 s->held=s->axis==dir?s->held+dt:0;
 s->wait-=dt;
 if(s->axis==dir&&s->wait>0)return out;
 out=(NavPulse){dx,dy,s->axis!=dir};
 s->axis=dir;s->wait=out.first?.34f:fast&&dx?.055f:s->held>1.3f?.068f:s->held>.72f?.105f:.155f;
 return out;
}
