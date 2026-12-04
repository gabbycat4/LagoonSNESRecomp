/* Round 15: GPU layers. For random scenes and random moves (camera within
 * the cache margin, every sprite piece and scene object its own whole-pixel
 * move, random half-pixel offsets), what the graphics card makes of the
 * layers (LagoonSceneRenderer_ComposeLayers = the shader's rules on the CPU)
 * must equal the CPU half-pixel picture (RenderMotion2x) pixel for pixel, at
 * scale 2 and, with every offset doubled, at scale 4 (= the 2x picture with
 * every pixel doubled). Parallax rooms must be refused (CPU path).
 * Build: gcc -std=gnu11 -O2 -w -pthread -I src -I snesrecomp/runner/src -I snesrecomp/runner/src/snes
 *        tools/smooth-tests/tlayers.c -o /tmp/tlayers -Wl,--unresolved-symbols=ignore-all */
#include "../../src/lagoon_scene_renderer.c"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
static uint32_t ref[2*512*2*H], got[4*512*4*H];
static int owner_o[128], owner_obj[OBJECTS];
static LagoonSceneMotion last_m; static unsigned last_w;
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(void){
  srand(15); init_tables();
  int fails=0,tested=0,later=0,checks=0,refused_ok=0,groups_max=0; double build_ms=0,again_ms=0,check_ms=0; unsigned builds=0;
  for(int trial=0;trial<120;trial++){
    ScenePacket *s=&s_packets[s_complete]; memset(s,0,sizeof *s);
    s->valid=1; s->serial=500+trial; s->generation=1;
    for(unsigned i=0;i<32768;i++)s->vram[i]=(uint16_t)rand();
    for(unsigned i=0;i<256;i++)s->pal[i]=(uint16_t)(rand()&0x7fff);
    for(unsigned l=0;l<2;l++){for(unsigned i=0;i<16384;i++)s->maps[l][i]=(uint8_t)rand();for(unsigned i=0;i<1024;i++)s->defs[l][i]=(uint16_t)rand();}
    for(unsigned i=0;i<256;i++)s->oam[i]=(uint16_t)rand();
    for(unsigned i=0;i<32;i++)s->high[i]=(uint8_t)rand();
    for(unsigned i=0;i<128;i++){s->policy.allow[i]=rand()%3!=0;s->policy.x[i]=(int16_t)(rand()%300-40);s->policy.clip_left[i]=rand()&1;}
    s->count=rand()%6;
    for(unsigned i=0;i<s->count;i++){SceneObject*a=&s->objects[i];a->x=rand()%300-20;a->y=rand()%200;a->width=8+rand()%24;a->height=8+rand()%24;a->priority=rand()&3;a->slot=rand()&127;a->order=rand()%3;for(int p=0;p<a->width*a->height;p++)a->pixels[p]=(uint16_t)((rand()&1)?0x8000|(rand()&0x7fff):0);}
    s->wx=rand()%600; s->wy=rand()%600; s->native_x=rand()%1024; s->native_y=rand()%1024;
    s->world_width=trial%4==1?s->wx+200:1024; s->world_height=trial%4==1?s->wy+150:1024; s->finite_clip=trial%2; s->parallax=trial%7==0; s->bg2_x=rand()%512; s->bg2_y=rand()%512;
    s->map_fill=1;
    unsigned width=256+2*(rand()%72);
    s_motion_cache_on=trial%3!=0;
    LagoonSceneMotion m; memset(&m,0,sizeof m);
    s_view_serial=s->serial; s_mode=2;
    if(!LagoonSceneRenderer_Motion(&m)){printf("motion refused\n");return 1;}
    /* moves: camera within the margin, pieces and objects a few pixels */
    int move=trial%5!=0;
    if(move){m.wx+=rand()%11-5;m.wy+=rand()%11-5;m.native_x+=m.wx-s->wx;m.native_y+=m.wy-s->wy;
      /* like the game: a few characters, each moving its pieces together */
      int vx[6],vy[6];for(int k=0;k<6;k++){vx[k]=rand()%7-3;vy[k]=rand()%7-3;}
      for(unsigned i=0;i<128;i++){int k=rand()%6;owner_o[i]=k;m.ox[i]=(int16_t)(m.ox[i]+vx[k]);m.oy[i]=(uint8_t)(m.oy[i]+vy[k]);}
      for(unsigned i=0;i<m.count;i++){int k=rand()%6;owner_obj[i]=k;m.objx[i]+=vx[k];m.objy[i]+=vy[k];}}
    m.half_bg=(uint8_t)(rand()&3);m.sub_bg_x=m.half_bg&1;m.sub_bg_y=m.half_bg>>1;
    for(unsigned i=0;i<128;i++){m.half_o[i]=(uint8_t)(rand()%8==0?rand()&3:m.half_bg);m.sub_ox[i]=m.half_o[i]&1;m.sub_oy[i]=m.half_o[i]>>1;}
    for(unsigned i=0;i<m.count;i++){m.half_obj[i]=(uint8_t)(rand()&3);m.sub_objx[i]=m.half_obj[i]&1;m.sub_objy[i]=m.half_obj[i]>>1;}
    LagoonLayer L[LAGOON_LAYERS_MAX];unsigned n=0;
    double t0=now();int built=LagoonSceneRenderer_BuildLayers(&m,width,2,L,LAGOON_LAYERS_MAX,&n);build_ms+=1000*(now()-t0);
    if(s->parallax){if(built){printf("trial %d: parallax room NOT refused\n",trial);fails++;}else refused_ok++;continue;}
    if(!built){printf("trial %d: refused (width %u)\n",trial,width);continue;}
    last_m=m;last_w=width;
    builds++;if((int)n>groups_max)groups_max=n;
    { LagoonLayer L2[LAGOON_LAYERS_MAX];unsigned n2=0;unsigned long long before=s_l_group_builds;
      double t1=now();LagoonSceneRenderer_BuildLayers(&m,width,2,L2,LAGOON_LAYERS_MAX,&n2);again_ms+=1000*(now()-t1);
      int same=n2==n;for(unsigned i=0;same&&i<n;i++)same=L[i].texels==L2[i].texels&&L[i].width==L2[i].width&&L[i].height==L2[i].height&&L[i].slot==L2[i].slot&&L[i].version==L2[i].version&&L[i].x==L2[i].x&&L[i].y==L2[i].y&&L[i].kind==L2[i].kind&&L[i].clip_x0==L2[i].clip_x0&&L[i].clip_x1==L2[i].clip_x1;
      if(!same||s_l_group_builds!=before){printf("trial %d: second build of the same picture differs or rebuilt\n",trial);fails++;} }
    LagoonSceneRenderer_SetDrawThreads(1);
    if(!LagoonSceneRenderer_RenderMotion2x(ref,width,&m)){printf("render2x refused\n");return 1;}
    LagoonSceneRenderer_ComposeLayers(L,n,width,2,got,2*width);
    unsigned bad=0,fx=0,fy=0;
    for(unsigned y=0;y<2*H;y++)for(unsigned x=0;x<2*width;x++)if((got[y*2*width+x]&0xffffff)!=(ref[y*2*width+x]&0xffffff)){if(!bad){fx=x;fy=y;}bad++;}
    if(bad){fails++;printf("trial %d width %u layers %u: %u pixels differ (first x=%u y=%u ref %06x got %06x)\n",trial,width,n,bad,fx,fy,ref[fy*2*width+fx]&0xffffff,got[fy*2*width+fx]&0xffffff);}
    /* scale 4 with doubled offsets == the 2x picture doubled */
    LagoonSceneMotion m4=m;
    m4.sub_bg_x*=2;m4.sub_bg_y*=2;for(unsigned i=0;i<128;i++){m4.sub_ox[i]*=2;m4.sub_oy[i]*=2;}
    for(unsigned i=0;i<m4.count;i++){m4.sub_objx[i]*=2;m4.sub_objy[i]*=2;}
    if(!LagoonSceneRenderer_BuildLayers(&m4,width,4,L,LAGOON_LAYERS_MAX,&n)){printf("trial %d: scale 4 refused\n",trial);fails++;continue;}
    LagoonSceneRenderer_ComposeLayers(L,n,width,4,got,4*width);
    bad=0;
    for(unsigned y=0;y<4*H;y++)for(unsigned x=0;x<4*width;x++)if((got[y*4*width+x]&0xffffff)!=(ref[(y/2)*2*width+x/2]&0xffffff))bad++;
    if(bad){fails++;printf("trial %d scale 4: %u pixels differ\n",trial,bad);}
    /* a later picture of the same field: every character moves on by its own
     * new amount (the groups stay; each is placed anew), the camera too */
    if(move){
      LagoonSceneMotion m2=m;int wx[6],wy[6];for(int k=0;k<6;k++){wx[k]=rand()%3-1;wy[k]=rand()%3-1;}
      int c=rand()%3-1;m2.wx+=c;m2.native_x+=c;
      for(unsigned i=0;i<128;i++){m2.ox[i]=(int16_t)(m2.ox[i]+wx[owner_o[i]]);m2.oy[i]=(uint8_t)(m2.oy[i]+wy[owner_o[i]]);}
      for(unsigned i=0;i<m2.count;i++){m2.objx[i]+=wx[owner_obj[i]];m2.objy[i]+=wy[owner_obj[i]];}
      if(LagoonSceneRenderer_BuildLayers(&m2,width,2,L,LAGOON_LAYERS_MAX,&n)&&LagoonSceneRenderer_RenderMotion2x(ref,width,&m2)){
        LagoonSceneRenderer_ComposeLayers(L,n,width,2,got,2*width);
        bad=0;for(unsigned y=0;y<2*H;y++)for(unsigned x=0;x<2*width;x++)if((got[y*2*width+x]&0xffffff)!=(ref[y*2*width+x]&0xffffff))bad++;
        if(bad){fails++;printf("trial %d later picture: %u pixels differ\n",trial,bad);}
        later++;
      }
    }
    tested++;
    if(tested>=5&&tested<=25&&move){
      /* the self-check build (plain look, own buffers) between two pictures of
       * the field must not disturb the field's layers: no regrouping, same
       * versions (no upload), same softened background; and its picture at
       * scale 1 must equal the CPU 1x drawing at the packet's positions */
      LagoonSceneRenderer_SetSoften(1);
      LagoonLayer A[LAGOON_LAYERS_MAX],B[LAGOON_LAYERS_MAX],C[LAGOON_LAYERS_MAX];unsigned na=0,nb=0,nc=0;
      LagoonSceneRenderer_BuildLayers(&m,width,4,A,LAGOON_LAYERS_MAX,&na);
      static uint16_t softbg[BGC_W*BGC_H*2];memcpy(softbg,s_l_bg,sizeof softbg);
      unsigned long long rb=s_l_group_rebuilds;
      LagoonSceneMotion own;memset(&own,0,sizeof own);LagoonSceneRenderer_Motion(&own);
      double t1=now();
      int okc=LagoonSceneRenderer_BuildLayersCheck(&own,width,1,C,LAGOON_LAYERS_MAX,&nc);
      LagoonSceneRenderer_ComposeLayers(C,nc,width,1,got,width);check_ms+=1000*(now()-t1);checks++;
      LagoonSceneRenderer_BuildLayers(&m,width,4,B,LAGOON_LAYERS_MAX,&nb);
      int same=okc&&na==nb&&rb==s_l_group_rebuilds&&!memcmp(softbg,s_l_bg,sizeof softbg);
      for(unsigned i=0;same&&i<na;i++)same=A[i].version==B[i].version&&A[i].texels==B[i].texels;
      if(!same){fails++;printf("trial %d: the self-check disturbed the field's layers\n",trial);}
      static uint32_t one[512*H];LagoonSceneRenderer_RenderMotion(one,width,&own);
      unsigned bad1=0;for(unsigned y=0;y<H;y++)for(unsigned x=0;x<width;x++)if((one[y*width+x]^got[y*width+x])&0xffffff)bad1++;
      if(bad1){fails++;printf("trial %d: self-check picture differs from the 1x drawing in %u pixels\n",trial,bad1);}
      LagoonSceneRenderer_SetSoften(0);
    }
    if(tested==10){
  /* Soften busy floors: on one scene, Light and Medium change only
   * background texels that differ from a neighbour (flat areas stay), Off is
   * exact again, and the texture's version changes so it is uploaded. */
  { LagoonLayer A[LAGOON_LAYERS_MAX];unsigned na=0;int ok=1;
    if(!LagoonSceneRenderer_BuildLayers(&last_m,last_w,2,A,LAGOON_LAYERS_MAX,&na)){printf("soften: no layers\n");fails++;}
    static uint16_t plain[BGC_W*BGC_H*2];memcpy(plain,s_l_bg,sizeof plain);unsigned long long v0=A[0].version;
    for(unsigned level=1;level<=2;level++){
      LagoonSceneRenderer_SetSoften(level);LagoonSceneRenderer_BuildLayers(&last_m,last_w,2,A,LAGOON_LAYERS_MAX,&na);
      unsigned changed=0,flat_changed=0,bw=last_w+2*BGC_M+1;
      for(unsigned r=0;r<BGC_H;r++)for(unsigned j=0;j<bw;j++){size_t i=(size_t)r*BGC_W+j;unsigned c=plain[2*i]&0x7fff;
        int flat=(!j||(plain[2*(i-1)]&0x7fff)==c)&&(j+1>=bw||(plain[2*(i+1)]&0x7fff)==c)&&(!r||(plain[2*(i-BGC_W)]&0x7fff)==c)&&(r+1>=BGC_H||(plain[2*(i+BGC_W)]&0x7fff)==c);
        if(s_l_bg[2*i]!=plain[2*i]){changed++;if(flat)flat_changed++;}
        if(s_l_bg[2*i+1]!=plain[2*i+1])ok=0;}
      printf("soften level %u: %u background texels changed, %u flat ones changed, version %s\n",level,changed,flat_changed,A[0].version!=v0?"new":"SAME");
      if(!changed||flat_changed||A[0].version==v0)ok=0;
    }
    LagoonSceneRenderer_SetSoften(0);LagoonSceneRenderer_BuildLayers(&last_m,last_w,2,A,LAGOON_LAYERS_MAX,&na);
    if(memcmp(plain,s_l_bg,sizeof plain))ok=0;
    if(!ok){fails++;printf("soften: FAIL\n");}
  }
    }
  }
  printf("layer pictures compared: %d (parallax refused as expected: %d), most layers in one picture: %d, build %.3f ms (first of a field), %.3f ms (same field again)\n",
         tested,refused_ok,groups_max,builds?build_ms/builds:0,builds?again_ms/builds:0);
  printf("later pictures of the same field compared: %d, group rebuilds %llu\n",later,s_l_group_rebuilds);
  printf("self-checks: %d, build + compose at scale 1 %.3f ms average (this machine)\n",checks,checks?check_ms/checks:0);
  printf("%s (%d failures)\n",fails?"FAIL":"PASS: GPU layers == CPU half-pixel picture, pixel for pixel (scale 2 and 4)",fails);
  return fails!=0;
}
