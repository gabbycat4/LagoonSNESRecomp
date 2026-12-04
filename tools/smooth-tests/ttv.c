/* ttv (Dec 4, round 17): the 60 Hz TV mode. Lagoon at 60 pictures a second on a
 * plasma: Nasir walks 3 px per game step (2 fields), the camera follows (or
 * not). With TV mode every picture (one per field) is drawn with GPU layers
 * at the halfway/whole step positions, so in the world Nasir moves exactly
 * 1.5 px = 3 half-pixel units EVERY picture (never 0 then 3) and the guard
 * never moves. Positions are read from what BuildLayers is asked for (scale 2).
 * Build: gcc -std=gnu11 -w -I src -I snesrecomp/runner/src/desktop -I snesrecomp/runner/src
 *        tools/smooth-tests/ttv.c tools/smooth-tests/stub.c src/lagoon_smooth.c -lm -o /tmp/ttv && /tmp/ttv */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lagoon_scene_renderer.h"
#include "lagoon_smooth.h"
#include "opengl.h"
extern LagoonSceneMotion g_pkt;
int LagoonSceneRenderer_RenderMotion(uint32_t*,unsigned,const LagoonSceneMotion*);
static int tv_set=-1, built, submitted; static LagoonSceneMotion asked; static int asked_scale;
void snesrecomp_tv_mode_set(int on){tv_set=on;}
int snesrecomp_gpu_layers_scale(int w,int h){(void)w;(void)h;return 2;}
void snesrecomp_gpu_layers_off(void){}
void snesrecomp_gpu_layers_submit(const SnesGpuLayerFrame *f){if(f&&f->scale==2)submitted++;}
void snesrecomp_gpu_layers_stats(unsigned long long*a,unsigned long long*b,unsigned long long*c){if(a)*a=0;if(b)*b=0;if(c)*c=0;}
const uint32_t *LagoonSceneRenderer_ColorTable(void){static uint32_t t[32768];return t;}
int LagoonSceneRenderer_BuildLayers(const LagoonSceneMotion *p,unsigned w,int s,LagoonLayer *l,unsigned m,unsigned *n){
  (void)w;(void)l;(void)m;asked=*p;asked_scale=s;built++;*n=0;return 1;}
/* the self-check: the "layers" at the packet's positions compose to exactly
 * what the 1x stub draws for that packet */
int LagoonSceneRenderer_BuildLayersCheck(const LagoonSceneMotion *p,unsigned w,int s,LagoonLayer *l,unsigned m,unsigned *n){
  (void)p;(void)w;(void)s;(void)l;(void)m;*n=0;return 1;}
void LagoonSceneRenderer_ComposeLayers(const LagoonLayer *l,unsigned n,unsigned w,int s,uint32_t *o,size_t pitch){
  (void)l;(void)n;(void)s;(void)pitch;LagoonSceneRenderer_RenderMotion(o,w,&g_pkt);}
static uint32_t base[256*224]; static uint8_t ram[0x20000];
static void w16(unsigned a,int v){ram[a]=(uint8_t)v;ram[a+1]=(uint8_t)(v>>8);}
static int run(const char *name,int camera_follows,int threaded){
  LagoonSmooth_Reset();
  int cam=1000,nas=1128,guard=1150,tick=0;
  int pcam=cam,pnas=nas, lastn=-99999, bad=0, drawn=0, checked=0;
  static unsigned frame=0;
  for(int i=1;i<=70;i++){
    unsigned f=++frame; pcam=cam; pnas=nas;
    if(i%2==0){ tick++; if(i>=6&&i<=60){ nas+=3; if(camera_follows)cam+=3; } }
    ram[0x408]=(uint8_t)tick; w16(0x480,cam); w16(0x482,500);
    ram[0x500]=0xc0; w16(0x502,nas); w16(0x504,600); ram[0x540]=0xc0; w16(0x542,guard); w16(0x544,600);
    LagoonSmooth_AfterFrame(f,ram);
    memset(&g_pkt,0,sizeof g_pkt); g_pkt.generation=1; g_pkt.serial=f; g_pkt.frame=f;
    g_pkt.wx=cam; g_pkt.wy=501; g_pkt.native_x=cam; g_pkt.native_y=501;
    g_pkt.visible[0]=g_pkt.visible[1]=1;
    g_pkt.ox[0]=(int16_t)(pnas-pcam-8); g_pkt.oy[0]=84; g_pkt.tile[0]=1;
    g_pkt.ox[1]=(int16_t)(guard-pcam-8); g_pkt.oy[1]=84; g_pkt.tile[1]=2;
    LagoonSceneRenderer_RenderMotion(base,256,&g_pkt);
    int before=built;
    if(!threaded){
      LagoonSmooth_BeginPicture(1); LagoonSmooth_SetCalm(1);
      LagoonSmooth_Draw((uint8_t*)base,1024,256,224,1.0);   /* the one picture of this field */
    } else {   /* second core: the field's base picture (not shown), then its one picture */
      LagoonSmooth_BeginPicture(-1); LagoonSmooth_SetCalm(1);
      LagoonSmooth_Draw((uint8_t*)base,1024,256,224,-1);
      static uint32_t pic[256*224]; int sx,sy;
      LagoonSmooth_DrawInbetween((uint8_t*)pic,1024,256,224,1.0,&sx,&sy);
    }
    if(built==before||!LagoonSmooth_LayersPending())continue;
    LagoonSmooth_SubmitLayers(NULL,0,0,0);
    drawn++;
    if(asked_scale!=2){bad++;printf("  %s: scale %d\n",name,asked_scale);}
    if(i>12&&i<58){
      checked++;
      int bg=2*asked.wx+asked.sub_bg_x;
      int nw=2*asked.ox[0]+asked.sub_ox[0]+bg, gw=2*asked.ox[1]+asked.sub_ox[1]+bg;  /* world, half px */
      if(gw!=2*(guard-8)){bad++; if(bad<6)printf("  %s f%d: guard moved in the world (%d)\n",name,i,gw-2*(guard-8));}
      if(lastn!=-99999 && nw-lastn!=3){bad++; if(bad<6)printf("  %s f%d: Nasir moved %d half px\n",name,i,nw-lastn);}
      lastn=nw;
    }
  }
  printf("%-34s pictures %d checked %d: %s\n",name,drawn,checked,bad?"FAIL":"PASS");
  return bad;
}
int main(void){
  unsetenv("LAGOON_PICTURES"); setenv("LAGOON_SCREEN","tv",1); LagoonSmooth_AfterConfig(NULL);
  int bad=0;
  if(tv_set!=1||LagoonSmooth_PicturesPerSecond()!=60){printf("TV mode not set up (tv=%d pps=%u)\n",tv_set,LagoonSmooth_PicturesPerSecond());bad++;}
  if(!LagoonSmooth_SecondCore()){printf("TV: second core not offered\n");bad++;}
  bad+=run("TV: camera still (church, map edge)",0,0)+run("TV: camera follows",1,0)
      +run("TV 2nd core: camera still",0,1)+run("TV 2nd core: camera follows",1,1);
  if(!submitted){printf("no layers submitted\n");bad++;}
  /* monitor mode at 60 stays exactly as before: no smoothing, no layers */
  setenv("LAGOON_SCREEN","monitor",1); LagoonSmooth_AfterConfig(NULL); built=0;
  if(tv_set!=0){printf("monitor: TV mode left on\n");bad++;}
  run("monitor 60 (unchanged, no layers)",1,0);
  if(LagoonSmooth_SecondCore()){printf("monitor 60: second core on\n");bad++;}
  if(built){printf("monitor 60 built layers (%d)\n",built);bad++;}
  printf("%s\n",bad?"FAIL":"PASS: TV at 60 (one core and second core): Nasir moves 1.5 px every picture, the guard stays put; monitor 60 unchanged");
  return bad!=0;}
