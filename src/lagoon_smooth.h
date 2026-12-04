#pragma once
/*
 * lagoon_smooth.h -- in-between pictures for Lagoon (gabbycat4 fork).
 *
 * Lagoon's game logic moves the camera and every character once every two
 * fields (30 Hz), in 2-3 pixel hops. With PicturesPerSecond above 60 the host
 * presents at that rate and this module redraws the latest verified scene
 * packet with the camera and sprites placed part of the way between the last
 * two game steps. Positions are whole pixels at the game's resolution, so the
 * pixel art stays crisp (and GPU Enhanced pixels still work).
 *
 * Safety: drawn only from the scene renderer's frozen packet, only when that
 * packet's own redraw matched the original picture exactly, and only after a
 * second check that the room-map redraw at the real positions matches too.
 * Anything else shows the original picture.
 *
 * Settings: config.ini [Lagoon] PicturesPerSecond = 60 | 120 | 180 | 240
 * (60 = off, the default). LAGOON_PICTURES=<n> overrides for one run.
 * LAGOON_SMOOTH_LOG=file writes a per-picture log for measuring.
 */
#include <stddef.h>
#include <stdint.h>

void LagoonSmooth_AfterConfig(const char *config_path);
void LagoonSmooth_Reset(void);
/* Live options from the Comfort menu (main thread). The CPU speed is handed
 * to the engine at the next game-frame boundary on the game's own thread. */
void LagoonSmooth_SetSmoothCamera(int on);
void LagoonSmooth_SetCpuSpeed(unsigned percent);
unsigned LagoonSmooth_PicturesPerSecond(void);
/* Field rate the host should run the game at (0 = the SNES rate). 59.94 at
 * 240 pictures, so 4 pictures per field fit a 240 Hz panel. */
double LagoonSmooth_SimulationHz(void);
/* after_run_frame: record the game tick, camera and actor table ($0408,
 * $0480/$0482, $0500..) for the field that just ran. */
void LagoonSmooth_AfterFrame(unsigned frame, const uint8_t *ram);
/* SnesDesktopHostGame.presentation_hz */
double LagoonSmooth_PresentationHz(double display_refresh);
/* After the scene renderer replaced dst with its verified picture. May
 * overwrite dst with an in-between picture. */
void LagoonSmooth_Draw(uint8_t *dst, size_t pitch, unsigned width, unsigned height, double alpha);
/* Second core ([Lagoon] SecondCore = 1, default; LAGOON_SECOND_CORE=0 turns it
 * off). alpha < 0 marks the field's base picture (composed, not shown). */
int LagoonSmooth_SecondCore(void);
/* Half-pixel pictures ([Lagoon] HalfPixels = 1, default with the second core;
 * LAGOON_HALF_PIXELS=0 turns it off): 1 when a source_w x source_h picture
 * should be presented at double size. */
int LagoonSmooth_HalfPixels(int source_w, int source_h);
/* gabbycat4 round 15: 1 after LagoonSmooth_DrawInbetween built GPU layers for
 * this picture (dst was not drawn). Then call LagoonSmooth_SubmitLayers with
 * the keyed 1x overlay (boss HUD, cameo, toast; key = transparent) before
 * returning from the draw hook. */
int LagoonSmooth_LayersPending(void);
/* gabbycat4 Soften busy floors: 0 Off, 1 Light, 2 Medium (live, from the Comfort tab). */
void LagoonSmooth_SetSoftenFloors(unsigned level);
void LagoonSmooth_SubmitLayers(const uint32_t *overlay, unsigned w, unsigned h, uint32_t key);
void LagoonSmooth_BeginPicture(double alpha);
/* The base picture may carry in-between pictures only when nothing else is
 * drawn over the scene (no fade, no loader, no Game Over panel). */
void LagoonSmooth_SetCalm(int calm);
/* Camera shift of the last drawn in-between picture (world things drawn by
 * other code, like the cameo, move by minus this). */
void LagoonSmooth_LastShift(int *x, int *y);
/* SnesDesktopHostGame.draw_inbetween body: frozen data only. */
int LagoonSmooth_DrawInbetween(uint8_t *dst, size_t pitch, unsigned width, unsigned height,
                               double alpha, int *shift_x, int *shift_y);
