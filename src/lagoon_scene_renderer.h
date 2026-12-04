#ifndef LAGOON_SCENE_RENDERER_H
#define LAGOON_SCENE_RENDERER_H
#include <stddef.h>
#include <stdint.h>
struct Ppu;
enum { LAGOON_SCENE_WORLD = 1, LAGOON_SCENE_INCOMING_MOSAIC = 2 };
typedef struct LagoonSceneRendererStats {
  uint64_t resets, packets, refused_packets, renders, independent_pixels;
  uint64_t verified_presents, replaced_presents, mismatches, fallbacks;
} LagoonSceneRendererStats;
/* Exact authored scene resources00..4A. Observe lines1..224, then EndFrame.
 * All presentation data is copied; TryPresent never reads the mutable guest. */
/* Pure exact descriptor matcher for the additional rooms09..4A. This is
 * background resource scope, not actor, fade, map-upload or raster authority. */
int LagoonSceneRenderer_AdditionalRoom(const uint8_t *ram);
/* Exact source-owned layered scenes, including the original room07 contract. */
int LagoonSceneRenderer_ParallaxRoom(const uint8_t *ram);
int LagoonSceneRenderer_ExactRoom(const uint8_t *ram);
void LagoonSceneRenderer_Reset(void);
void LagoonSceneRenderer_ObserveRaster(const struct Ppu *ppu,unsigned line,
    const uint8_t *ram,const uint8_t *rom,size_t rom_size,
    uint64_t generation,int authority);
void LagoonSceneRenderer_EndFrame(unsigned frame,uint64_t generation,int authority);
/* Ordinary world: full-word, whole-field equality before output changes.
 * Proven incoming mosaic: full native256x224 word equality, then margins only;
 * the original native center is never replaced by this presentation class.
 * Default auto replaces exact candidates. Explicit verify never replaces. */
int LagoonSceneRenderer_TryPresent(uint8_t *dst,size_t pitch,
    const uint8_t *reference,size_t reference_pitch,unsigned width,unsigned height,
    uint64_t generation);
void LagoonSceneRenderer_GetStats(LagoonSceneRendererStats *out);
int LagoonSceneRenderer_DrawView(uint8_t *dst,size_t pitch,unsigned width,unsigned height,
    const uint8_t *source,size_t source_pitch,unsigned sw,unsigned sh,uint64_t generation);
/* Fresh packet only: BG3 lettering and eight source-owned equipment cells;
 * never copy world pixels from the original HUD rows. */
int LagoonSceneRenderer_DrawHud(uint8_t *dst,size_t pitch,unsigned width,unsigned height,uint64_t generation);
/* Full finite terrain from the latest immutable qualified ordinary room source. Opaque
 * ARGB, no actors/HUD, at original resolution or an integer2x reduction so
 * neither side exceeds1024. The returned image is owned here, valid until the
 * next call/reset. All outputs clear on refusal; room and generation must match
 * the current completed field's verified identity. A presentation-only refusal
 * may reuse the last source only after fresh exact terrain/resource equality;
 * another room/generation, changed art, fades or loading cannot reuse it.
 * Parallax BG2 retains its actual qualified quarter-scroll anchor and32x64 page
 * layout over full BG1 terrain. No guest state is read or advanced here. */
int LagoonSceneRenderer_MapImage(unsigned room,uint64_t generation,
    const uint32_t **pixels,unsigned *width,unsigned *height,
    unsigned *world_width,unsigned *world_height);
/* UI-only visited terrain archive. Authenticate the original clean ROM before
 * title patches, once per ROM/session; ordinary renderer/state resets retain
 * this archive. It never grants current-world packet/render authority. */
int LagoonSceneRenderer_ArchiveOnRomInit(const uint8_t *rom,size_t size);
/* Call only after a committed live host frame, never speculative/runahead or
 * rollback replay. The exact latest completed packet/source/identity must match
 * this room and generation. Returns1accepted(including unchanged),0refused. */
int LagoonSceneRenderer_ArchiveCommit(unsigned room,uint64_t generation);
/* Lazy load at map opening; save only on modal close or normal quit. Load merges
 * untouched rooms without replacing newer qualified terrain from this session.
 * Returns1 loaded/saved,0 missing/unchanged,-1 refused/error. Corrupt or foreign
 * files are preserved and disable writes for this session. UTF8 path, one file. */
int LagoonSceneRenderer_ArchiveLoad(const char *path);
int LagoonSceneRenderer_ArchiveSave(const char *path);
unsigned LagoonSceneRenderer_ArchivedRoomCount(void);
int LagoonSceneRenderer_ArchivePersistenceBlocked(void);
/* Same dimensions/ARGB contract as MapImage, but explicitly last-seen terrain.
 * No generation/current-room claim. Never calls guest code or disk I/O. */
int LagoonSceneRenderer_VisitedMapImage(unsigned room,
    const uint32_t **pixels,unsigned *width,unsigned *height,
    unsigned *world_width,unsigned *world_height);
/* Read-only original Game Over backdrop identity; no execution authority. */
int LagoonSceneRenderer_GameOver(const uint8_t *ram,const uint8_t *rom,size_t size);

int LagoonSceneRenderer_ViewPlacement(unsigned width,unsigned height,uint64_t generation,int *left,int *top);

/* gabbycat4 smooth motion: positions of the current verified packet, and a
 * redraw of that same packet at other positions (in-between pictures). The
 * redraw takes the backgrounds from the room map, never the live guest, and
 * changes nothing that the ordinary presentation uses. */
enum { LAGOON_SCENE_MOTION_OBJECTS = 512 };
typedef struct LagoonSceneMotion {
  uint64_t generation;
  unsigned serial, frame, room, parallax;
  int wx, wy, native_x, native_y, bg2_x, bg2_y;
  uint8_t visible[128], oy[128];
  uint16_t tile[128];   /* OAM tile + attributes word, for matching */
  int16_t ox[128];
  unsigned count;
  int32_t objx[LAGOON_SCENE_MOTION_OBJECTS], objy[LAGOON_SCENE_MOTION_OBJECTS];
  uint32_t objorder[LAGOON_SCENE_MOTION_OBJECTS];
  uint8_t objslot[LAGOON_SCENE_MOTION_OBJECTS];
  /* 0: centre from the PPU tile memory (as the verified picture), margins
   * from the room map. 1: everything from the room map (diagnostics). */
  uint8_t map_only;
  /* Half-pixel offsets for RenderMotion2x: bit0 = +0.5 px in x, bit1 = +0.5
   * px in y. half_bg moves the backgrounds; half_o / half_obj the sprites. */
  uint8_t half_bg, half_o[128], half_obj[LAGOON_SCENE_MOTION_OBJECTS];
  /* gabbycat4 GPU layers: the same offsets for any scale (0..scale-1 units
   * of 1/scale px, added to the whole-pixel positions above). */
  uint8_t sub_bg_x, sub_bg_y, sub_ox[128], sub_oy[128];
  uint8_t sub_objx[LAGOON_SCENE_MOTION_OBJECTS], sub_objy[LAGOON_SCENE_MOTION_OBJECTS];
} LagoonSceneMotion;
/* 1 when the latest completed packet was verified and presented this field. */
int LagoonSceneRenderer_Motion(LagoonSceneMotion *out);
/* Draw the latest completed packet with these positions into out (width x 224
 * ARGB, pitch width*4). Returns 0 when the packet no longer matches pos. */
int LagoonSceneRenderer_RenderMotion(uint32_t *out, unsigned width, const LagoonSceneMotion *pos);
/* The same at double resolution (2*width x 448, pitch 2*width*4) with the
 * half-pixel offsets in pos. width <= 512. The HUD layer (BG3) is not moved. */
int LagoonSceneRenderer_RenderMotion2x(uint32_t *out, unsigned width, const LagoonSceneMotion *pos);
/* 1 while half-pixel pictures are on: the verified render shares their
 * per-field background cache (decoded once a field). */
void LagoonSceneRenderer_SetMotionCache(int on);
/* gabbycat4: cores that draw one half-pixel picture together (1 = only the
 * calling thread; up to 4). Helpers start on first use from the drawing
 * thread and inherit its CPU set. Pictures are identical for any count. */
void LagoonSceneRenderer_SetDrawThreads(unsigned threads);
unsigned LagoonSceneRenderer_DrawThreads(void);
unsigned long long LagoonSceneRenderer_BandPictures(void);

/* gabbycat4 GPU layers (round 15). The picture of pos as a few native-size
 * layers that the graphics card places at 1/scale-pixel positions and
 * composes by depth (snesrecomp opengl.h, SnesGpuLayer; same field layout).
 * Built from the latest completed packet: the backgrounds once per field
 * (the half-pixel background cache), the HUD once per field, and the sprites
 * grouped by how far they moved from the packet (each group's texture is the
 * packet's own pieces, so it is uploaded once a field, not once a picture).
 * Returns 0 where only the CPU drawing is exact (parallax, mosaic, a camera
 * outside the cache margin, too many groups): draw that picture the old way. */
enum { LAGOON_LAYER_SCENE = 0, LAGOON_LAYER_SPRITE = 1, LAGOON_LAYER_OVERLAY = 2,
       LAGOON_LAYERS_MAX = 48, LAGOON_LAYER_FIRST_FREE_SLOT = 60 };
typedef struct LagoonLayer {
  const void *texels;
  int width, height, stride;
  unsigned slot;
  unsigned long long version;
  int kind;
  int x, y;
  int clip_x0, clip_y0, clip_x1, clip_y1;
} LagoonLayer;
int LagoonSceneRenderer_BuildLayers(const LagoonSceneMotion *pos, unsigned width, int scale,
                                    LagoonLayer *layers, unsigned max, unsigned *count);
/* The same at the packet's plain look for the self-check: own buffers, no
 * softening, and the field's prepared layers are left as they are. */
int LagoonSceneRenderer_BuildLayersCheck(const LagoonSceneMotion *pos, unsigned width, int scale,
                                         LagoonLayer *layers, unsigned max, unsigned *count);
/* 32768 colours (0x00RRGGBB) for the layers' SNES colours. */
const uint32_t *LagoonSceneRenderer_ColorTable(void);
/* What the graphics card makes of these layers, on the CPU (tests and the
 * self-check): width*scale x 224*scale pixels, 0x00RRGGBB, pitch in pixels. */
void LagoonSceneRenderer_ComposeLayers(const LagoonLayer *layers, unsigned count, unsigned width,
                                       int scale, uint32_t *out, size_t pitch);
unsigned long long LagoonSceneRenderer_LayerBuilds(void);
/* gabbycat4 "Soften busy floors" for the background layer: 0 off, 1 light, 2 medium. */
void LagoonSceneRenderer_SetSoften(unsigned level);
unsigned LagoonSceneRenderer_Soften(void);
/* times the sprite groups were formed again (new field, or members moved apart) */
unsigned long long LagoonSceneRenderer_LayerGroupRebuilds(void);
#endif
