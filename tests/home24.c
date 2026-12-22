#define main testmain
#include "../home/main.c"
#undef main
#include <assert.h>
#include <unistd.h>
int main(){
 for(int tab=0;tab<3;tab++){
  int max=tab==0?MUSIC_SEARCH_LIMIT+1:tab==1?MUSIC_PLAYLISTS+1:RECORDS;
  int base=tab==0;
  for(int rows=1;rows<=max;rows++){
   for(int dir=-1;dir<=1;dir+=2){
    int row=0,previous=base;
    for(int step=0;step<rows;step++){
     int first=musicFirstRow(tab,row,rows);
     assert(first>=base&&(row<base||(first<=row&&row<first+6)));
     if(row>=previous&&row<previous+6)assert(first==previous);
     previous=first;row=mod(row+dir,rows);
    }
    assert(row==0);
   }
  }
 }
 char dir[]="/tmp/nx24.XXXXXX";assert(mkdtemp(dir)&&!chdir(dir));
 for(int i=1;i<sizeof messages/sizeof *messages;i++)assert(strcmp(messages[i-1][0],messages[i][0])<0);
 musicMakeDirs();FILE *f=fopen(MUSIC_DIR "/hello.mp3","wb");assert(f);fputs("audio",f);fclose(f);
 scanMusic();assert(totalTracks==BUILTINS+1);track=BUILTINS;
 assert(!musicPlaylistCreate("Demo"));assert(!musicPlaylistAdd("Demo"));
 assert(musicPlaylistAdd("Demo")==MUSIC_PL_TAKEN);
 assert(totalTracks==BUILTINS+2&&!strcmp(files[track],files[track+1]));
 assert(!musicOpenPlaylist("Demo"));assert(groupOf[track]==2);
 assert(editPlaylist("Demo","Radio")==MUSIC_PL_OK);
 assert(!musicOpenPlaylist("Radio"));
 assert(editPlaylist("Radio",NULL)==MUSIC_PL_OK);
 assert(totalTracks==BUILTINS+1&&track==BUILTINS);
 assert(!musicPlaylistCreate("Originals"));
 f=fopen(MUSIC_DIR "/Originals/audio.wav","wb");assert(f);fclose(f);
 assert(editPlaylist("Originals",NULL)==MUSIC_PL_BAD);
 f=fopen(MUSIC_DIR "/.pending","wb");assert(f);
 fputs(MUSIC_DIR "/Downloads/../hello.mp3.part",f);fclose(f);
 f=fopen(MUSIC_DIR "/hello.mp3.part","wb");assert(f);fclose(f);
 cleanupPending();assert(!access(MUSIC_DIR "/hello.mp3.part",F_OK));
 enqueueSong(2);enqueueSong(track);assert(songNext(0,0)==2&&songNext(1,0)>=BUILTINS&&!queueSize);
 assert(!askPlayer&&!eco);
 int seen[36]={0};
 for(settingsPage=0;settingsPage<TAB_COUNT;settingsPage++){
  for(settingsRow=0;settingsRow<rowCount();settingsRow++){
   int first=firstSettingRow(),id=rowOption();
   assert(first<=settingsRow&&settingsRow<first+VISIBLE_ROWS);
   if(settingsPage!=CONSOLE_TAB){assert(id>=0&&id<36);seen[id]++;}
  }
 }
 for(int i=0;i<36;i++)assert(seen[i]==(i!=5&&i!=31&&i!=32));
 settingsPage=6;assert(rowCount()==4);
 for(settingsRow=0;settingsRow<rowCount();settingsRow++)assert((rowOption()==(int[]){30,12,29,35}[settingsRow]));
 reserved31=reserved32=1;eco=1;
 favoriteSong(track);favoriteSong(2);showQueuePage(2);
 assert(queueRows()==2&&queueTrack(0)==2&&queueTrack(1)==track);
 enqueueSong(2);enqueueSong(3);showQueuePage(1);removeUpcoming(0);
 assert(queueRows()==1&&queueTrack(0)==3);
 removeUpcoming(0);assert(queueRows()==0);
 askPlayer=1;tourSeen=1;
 ng=2;entries[0].id=22;entries[1].id=33;*membership(33,1)=4;collection=3;rebuild(0);
 assert(count==1&&list[0]==1);collection=0;rebuild(0);assert(count==2);
 dirty=1;sceneEffects=1;save();assert(!saveError);sceneEffects=0;dirty=1;save();
 f=fopen(CONFIG "/settings.txt","w");fputs("bad",f);fclose(f);
 collectionCount=nStars=askPlayer=tourSeen=eco=0;optionsLoad();assert(askPlayer&&tourSeen&&eco&&nStars==2);assert(sceneEffects==1&&recoveringSettings&&*membership(33,0)==4);
 save();assert(!saveError);
 NavState ns={0};int early=0,late=0;
 for(int i=0;i<180;i++){NavPulse out=menuPulse(&ns,1,0,1,0,0,1.f/60,0);if(i<60)early+=out.y;else if(i>=120)late+=out.y;}
 assert(late>early);puts("settings, collections, queue, playlists, nav OK");
}
