#ifndef LAGOON_SETTINGS_H
#define LAGOON_SETTINGS_H
#include <stddef.h>
#include <stdint.h>
enum {LAGOON_SETTINGS_UP=1,LAGOON_SETTINGS_DOWN,LAGOON_SETTINGS_LEFT,LAGOON_SETTINGS_RIGHT,LAGOON_SETTINGS_CLOSE,LAGOON_SETTINGS_ACTIVATE,LAGOON_SETTINGS_NEXT_TAB,LAGOON_SETTINGS_PREVIOUS_TAB};
#define LAGOON_SETTINGS_PREV_TAB LAGOON_SETTINGS_PREVIOUS_TAB
/* Host preferences only. Call from the host/main thread at a frame boundary;
 * guest execution remains frozen by the title-overlay host while open. */
void LagoonSettings_Configure(const char *config_path);
/* Copy a bounded read-only adventure view after a completed game frame. */
void LagoonSettings_Observe(const uint8_t *ram,size_t size);
/* The host supplies current travel eligibility. Text is copied; this UI never
 * decides whether a return is safe or changes the adventure itself. */
void LagoonSettings_SetTravelStatus(const char *message,int available);
void LagoonSettings_Open(void);
void LagoonSettings_Close(void);
int LagoonSettings_IsOpen(void);
/* Host-only optional attack-range drawing; never affects combat/hit detection. */
int LagoonSettings_SwordRangeEnabled(void);
int LagoonSettings_PollOpen(uint32_t human);
/* A host action only. Consume once at the overlay boundary, then open the
 * achievement browser and retain the host's release-before-gameplay input gate. */
int LagoonSettings_TakeAchievementsRequest(void);
/* Two explicit confirmations queue one request. The host must revalidate it
 * against the live game state before returning to the entrance. */
int LagoonSettings_TakeReturnRequest(void);
/* Confirmed host exit only. The main thread must route this to its orderly
 * quit event so the runtime flushes persistent data and closes audio normally. */
int LagoonSettings_TakeQuitRequest(void);
/* Live host presentation preference; percent is100,125or150. Synchronize from
 * the active presenter on open/hotkey, then consume deliberate menu edits. */
void LagoonSettings_SetZoom(unsigned percent);
int LagoonSettings_TakeZoomRequest(unsigned *percent);
/* Save only [Lagoon] ViewExtent in the configured INI using an atomic,
 * concurrent-edit-checked replacement. A refusal leaves the document intact;
 * the host may keep the requested zoom active for this session. */
int LagoonSettings_SaveZoom(unsigned percent);
/* gabbycat4 Comfort tab: after a deliberate edit, the host takes the live
 * options once (steady camera 0/1, CPU speed percent) and applies them.
 * Pictures per second and half pixels are saved for the next start. */
int LagoonSettings_TakeComfortChange(unsigned *steady_camera,unsigned *cpu_speed,unsigned *screen_shake);
/* gabbycat4: Soften busy floors, 0 Off / 1 Light / 2 Medium (read with each comfort change). */
unsigned LagoonSettings_SoftenFloors(void);

void LagoonSettings_Command(unsigned command);
void LagoonSettings_Tick(uint32_t human,uint32_t ticks);
int LagoonSettings_Image(const uint32_t **pixels,int *width,int *height);
#endif
