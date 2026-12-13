#include "play.hpp"
#include <psp2/display.h>
extern "C" {unsigned _newlib_heap_size_user=134*1024*1024;unsigned sceUserMainThreadStackSize=2*1024*1024;}
int main(int argc,char**argv){
 sceIoMkdir("ux0:data/streamflix",0777);
 verify=true;
 if(auto f=fopen((save+"vita.log").c_str(),"w"))fclose(f);
 scePowerSetArmClockFrequency(444);
 curl_global_init(CURL_GLOBAL_DEFAULT);
 SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER);
 auto window=SDL_CreateWindow("Streamflix",0,0,960,544,SDL_WINDOW_SHOWN);
 SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"1");
 renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
 SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);fonts[0].init("Regular");fonts[1].init("Bold");
 player.start(0,0,"Test");player.stats=false;
 auto csv=fopen((save+"frames.csv").c_str(),"w");
 unsigned start=SDL_GetTicks();int seen=0;bool snap=false;int phase=0;unsigned pause=0;
 while(SDL_GetTicks()-start<34000){
  SDL_PumpEvents();
  bool painted=player.draw();player.pace(painted);if(painted){
    if(seen!=player.presented){
     seen=player.presented;
     auto&f=player.frames[(player.consumed.load()+player.N-1)%player.N];
     int id=0;for(int b=0;b<12;b++)if(f.p[f.pitch*46+44+32*b]>128)id|=(1<<b);
     int screen=-1,upper=-2,lower=-3;
     SceDisplayFrameBuf db{};db.size=sizeof(db);
     if(!sceDisplayGetFrameBuf(&db,SCE_DISPLAY_SETBUF_NEXTFRAME)&&db.base&&db.width==960&&db.height==544){
      auto pixels=(uint32_t*)db.base;
      auto light=[&](int x,int y){return (pixels[db.pitch*y+x]&255)>160;};
      screen=0;for(int b=0;b<12;b++)if(light((44+b*32)*960/854,54))screen|=(1<<b);
      for(int x=0;x<960;x++){if(upper<0&&light(x,105))upper=x;if(lower<0&&light(x,355))lower=x;}
     }
     fprintf(csv,"%d,%d,%u,%d,%d,%d,%d,%d,%d,%d\n",seen,id,SDL_GetTicks(),sceDisplayGetVcount(),player.frameTime,player.clock,player.sound.clock.load(),screen,upper,lower);
    }
  }
  if(player.clock>18500||player.finished())break;
 }
 fclose(csv);logmsg("ms="+to_string(SDL_GetTicks()-start)+" tempo="+to_string(player.clock));player.end();SDL_Quit();return 0;
}
