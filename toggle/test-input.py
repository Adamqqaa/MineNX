"""Exercise controller and touch routes in the Switch event loop with a host stub."""
from pathlib import Path
import subprocess,tempfile
src=Path(__file__).with_name('main.c').read_text()
loop=src[src.index('static u64 waitKey'):src.index('typedef struct')]
stub=r'''
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
typedef uint64_t u64;
enum {START,CONFIRM,RESTORE,DONE,CURRENT,ERROR_PAGE};
enum {HidNpadButton_Plus=1,HidNpadButton_A=2,HidNpadButton_B=4,HidNpadButton_X=8,
 HidNpadButton_Y=16,HidNpadButton_R=32,HidNpadButton_L=64,HidNpadButton_AnyDown=128,
 HidNpadButton_AnyUp=256,HidNpadButton_AnyRight=512,HidNpadButton_AnyLeft=1024};
struct {int page,selection,scene;char version[2];bool backup;} ui;
typedef struct {int count;struct {int x,y;}touches[1];} HidTouchScreenState;
static int pad,closing,keys[4],tx,ty;
static bool appletMainLoop(void){return ++pad<=3;}
static void padUpdate(int*p){}
static u64 padGetButtonsDown(int*p){return keys[pad];}
static int hidGetTouchScreenStates(HidTouchScreenState *t,int n){
 if(pad!=2||!tx)return 0;
 t->count=1;t->touches[0].x=tx;t->touches[0].y=ty;return 1;
}
static void present(void){}
static void changeScene(int n){ui.scene=n;}
static void svcSleepThread(int n){}
'''
tests=r'''
static int run(int page,int k,int next,int x,int y){
 ui.page=page;ui.selection=page==RESTORE||page==DONE;
 pad=0;keys[1]=k;keys[2]=next;tx=x;ty=y;
 return waitKey(31);
}
int main(void){
 assert(run(START,0,0,995,64)==8);
 assert(run(START,8,0,0,0)==8);
 assert(run(CURRENT,0,0,810,530)==4);
 assert(run(START,128,2,0,0)==2);
 ui.version[0]='1';ui.backup=true;
 assert(run(START,128,2,0,0)==16);
 assert(run(START,32,2,0,0)==2&&ui.scene==1);
 assert(run(START,0,0,820,540)==16);
 assert(run(CONFIRM,128,2,0,0)==4);
 assert(run(CONFIRM,0,0,822,444)==2);
 assert(run(RESTORE,2,0,0,0)==4);
 assert(run(RESTORE,256,2,0,0)==16);
 assert(run(DONE,2,0,0,0)==1);
 assert(run(DONE,0,0,822,444)==8);
 assert(run(ERROR_PAGE,2,0,0,0)==4);
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'inputs'
    subprocess.run(['cc','-x','c','-','-o',exe],input=stub+loop+tests,text=True,check=True)
    subprocess.run([exe],check=True)
    print('Input checks passed')
