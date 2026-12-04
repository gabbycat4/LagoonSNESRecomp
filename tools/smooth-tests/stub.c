#include <string.h>
#include <stdio.h>
#include "lagoon_scene_renderer.h"
LagoonSceneMotion g_pkt; int g_ok=1;
int LagoonSceneRenderer_Motion(LagoonSceneMotion *m){if(!g_ok)return 0;*m=g_pkt;return 1;}
/* "Picture" = the positions written as pixels: [0]=wx [1]=wy [2+i]=ox[i] [130+i]=oy[i] */
int LagoonSceneRenderer_RenderMotion(uint32_t *out,unsigned width,const LagoonSceneMotion *p){
  if(p->serial!=g_pkt.serial)return 0;
  memset(out,0,width*224*4);out[0]=(uint32_t)p->wx;out[1]=(uint32_t)p->wy;
  for(int i=0;i<128;i++){out[2+i]=(uint32_t)(int32_t)p->ox[i];out[130+i]=p->oy[i];}
  return 1;}
/* 2x stub, consistent with the 1x stub doubled when no half offsets are set:
 * value v at 1x index j appears at 2x indices 2j and 2j+1 of rows 0 and 1;
 * a half offset marks the odd copy with 0x40000000. */
int LagoonSceneRenderer_RenderMotion2x(uint32_t *out,unsigned width,const LagoonSceneMotion *p){
  if(p->serial!=g_pkt.serial)return 0;
  memset(out,0,width*2*448*4);
  for(int r=0;r<2;r++){uint32_t *row=out+r*2*width;
    row[0]=row[1]=(uint32_t)p->wx; if(p->half_bg&1)row[1]|=0x40000000u;
    row[2]=row[3]=(uint32_t)p->wy;
    for(int i=0;i<128;i++){row[4+2*i]=row[5+2*i]=(uint32_t)(int32_t)p->ox[i]; if(p->half_o[i]&1)row[5+2*i]^=0x40000000u;
      row[260+2*i]=row[261+2*i]=p->oy[i];}
  }
  return 1;}
void LagoonSceneRenderer_SetMotionCache(int on){(void)on;}

/* Engine CPU-speed hooks (beam_frame_driver.c) for offline tests. */
#include <stdint.h>
static unsigned s_test_cpu_speed = 100;
void snes_beam_frame_driver_set_cpu_speed(unsigned p) { s_test_cpu_speed = p; }
unsigned snes_beam_frame_driver_cpu_speed(void) { return s_test_cpu_speed; }
void snes_beam_frame_driver_cpu_speed_stats(uint64_t *a, uint64_t *b, uint64_t *c) {
  if (a) *a = 0; if (b) *b = 0; if (c) *c = 0;
}

void LagoonSceneRenderer_SetDrawThreads(unsigned n) { (void)n; }
unsigned LagoonSceneRenderer_DrawThreads(void) { return 1; }
unsigned long long LagoonSceneRenderer_BandPictures(void) { return 0; }

void LagoonShake_Set(int on) { (void)on; }
/* round 15: GPU layers are never built in these tests (no presenter linked) */
__attribute__((weak)) int LagoonSceneRenderer_BuildLayers(const LagoonSceneMotion *p, unsigned w, int s, LagoonLayer *l, unsigned m, unsigned *n)
{ (void)p; (void)w; (void)s; (void)l; (void)m; if (n) *n = 0; return 0; }
__attribute__((weak)) const uint32_t *LagoonSceneRenderer_ColorTable(void) { return 0; }
__attribute__((weak)) int LagoonSceneRenderer_BuildLayersCheck(const LagoonSceneMotion *p, unsigned w, int s, LagoonLayer *l, unsigned m, unsigned *n)
{ (void)p; (void)w; (void)s; (void)l; (void)m; if (n) *n = 0; return 0; }
__attribute__((weak)) void LagoonSceneRenderer_ComposeLayers(const LagoonLayer *l, unsigned n, unsigned w, int s, uint32_t *o, size_t p)
{ (void)l; (void)n; (void)w; (void)s; (void)o; (void)p; }
unsigned long long LagoonSceneRenderer_LayerBuilds(void) { return 0; }
unsigned long long LagoonSceneRenderer_LayerGroupRebuilds(void) { return 0; }
void LagoonSceneRenderer_SetSoften(unsigned level) { (void)level; }
unsigned LagoonSceneRenderer_Soften(void) { return 0; }
