# Lagoon: Easy on the Eyes (gabbycat4's fork)

> **An unofficial fork** of [rages4calm/LagoonSNESRecomp](https://github.com/rages4calm/LagoonSNESRecomp).
> The original port keeps Lagoon's authentic 30 fps feel with quality-of-life
> features. This fork aims at the **least eye strain**: even motion, the least
> blur and no slowdown, on a high-refresh monitor **and** on a plasma TV or CRT.
> All the original port's features are still here; everything this fork adds
> is optional and lives in the in-game **Options → Comfort** tab.

Lagoon (SNES) moves its world only 30 times a second, in jumps of a few
pixels. On a modern LCD/LED monitor that reads as blur and judder; on a plasma
TV or a CRT as a double image. This fork adds what the SNES could never do:

- **Even motion at 120, 180 or 240 pictures a second.** In-between pictures
  are made from the game's own data (where the camera and every character
  really are), so the scenery glides and characters move in one piece
  instead of hopping.
- **Drawn by the graphics card, a quarter pixel at a time.** Once per game
  field the CPU builds a few small layers (the background, the roofs and
  HUD, each group of sprites that moves together) and the **graphics card**
  places them for every picture, at the screen's own resolution: ¼ SNES pixel
  on a 1080p screen. The scene moves on every single refresh, never standing
  still and then jumping. This is the technique of the
  [Final Fantasy I Origins](https://github.com/gabbycat4/FinalFantasy1OriginsEasyOnTheEyes)
  port (see [How the smooth picture works](#how-the-smooth-picture-works)).
- **A 60 Hz TV mode for plasma TVs and CRTs:** the TV is the clock, every
  picture is shown exactly once, and the halfway picture of each game step
  is added so nothing is shown twice in the same place
  ([Monitor or TV?](#monitor-or-tv-one-switch)).
- **Steady camera:** no stop-and-go when walking diagonally.
- **Remove slowdown:** more processor time for the game, so busy places
  (the town) never chug. Music and sound keep their timing.
- **Screen shake off:** the boss quake keeps the picture still; the event and
  its sound still happen.
- **Soften busy floors** (optional): calms fine high-contrast patterns
  (roofs, cave floors) in motion; backgrounds only.
- **Second core:** the game runs the next field on a second CPU core while
  the current one is shown, so pictures stay evenly spaced.
- Guards, doors, townspeople, the chicken, cave monsters and Samson stay in
  one piece and in step while smoothed.

Everything above changes only the picture (and, with Remove slowdown, gives
the game more time); the game itself plays as on a SNES.

**You need your own ROM.** No game data is included. Bring a clean
*Lagoon (USA)* dump (unheadered, 1 MiB, CRC32 `d2554270`); the game checks it
before it runs.

## Download (Linux)

Get the latest version from the
[Releases page](https://github.com/gabbycat4/LagoonSNESRecomp/releases/latest):
**[`Lagoon-EyeComfort-x86_64.AppImage`](https://github.com/gabbycat4/LagoonSNESRecomp/releases/latest/download/Lagoon-EyeComfort-x86_64.AppImage)**.
Make it executable (right-click → Properties → *Allow executing as program*,
or `chmod +x Lagoon-EyeComfort-x86_64.AppImage`), then double-click it. The
first time, the game asks for your ROM and checks it.

- Built in an Ubuntu 24.04 container with a current **SDL3** inside (native
  Wayland and X11 windows), so it runs on Linux desktops from 2024 on:
  Ubuntu 24.04+, Fedora 40+, Arch/CachyOS, Manjaro and similar. If it does
  not start, install `fuse2` (`libfuse2` on Ubuntu) or run it with
  `--appimage-extract-and-run`.
- Settings and saves are kept in `~/.local/share/LagoonEyeComfort`.
- The download starts with the eye-comfort setup on: 16:9 widescreen,
  borderless full screen, **120 pictures a second**, half pixels, steady
  camera, no slowdown, no screen shake. Then pick your screen (next section).
  **Alt+Enter** switches between full screen and a window.

### Windows

**There are no new Windows builds**: they can't be tested here, and an
untested build isn't worth shipping. The earlier **0.5.2-1 Windows zip stays on
the Releases page** (it has that version's features, not this one's). The code
still builds on Windows the same way as the original port
([Build & mod](docs/BUILDING.md); `scripts/release/build_release.sh windows`
cross-compiles a zip), but this version is **untested there**: the
graphics-card drawing and the TV mode are written for the OpenGL presenter,
and Windows uses Direct3D 11 by default, where the in-between pictures are
drawn the older way on the CPU. Try it if you like, and tell us how it goes.

## Monitor or TV? One switch

In game: **Options → Comfort → Screen** (applies at the next start). Pick what
you play on:

| Screen | What it does | For |
|---|---|---|
| **Monitor** | 120 / 180 / 240 pictures a second (**Pictures per second** row), graphics-card in-between pictures at ¼ pixel | an LCD / LED / OLED monitor of 120 Hz or more, ideally with FreeSync or G-Sync |
| **TV 60 Hz** | 60 pictures a second with VSync, the TV as the clock, whole-number scaling (sharpest), even motion at 60 | a plasma TV, a CRT, or any 60 Hz screen |
| **TV 60 Hz, fill** | the same, but the picture fills the screen | the same, if you prefer a bigger picture (see below) |

### Why a plasma TV (or a CRT) wants 60, not 240

The SNES was made for CRT TVs. A CRT, and a plasma TV too, shows each picture
as a short flash of light, so a moving picture stays sharp to your eye. An
LCD/LED monitor instead **holds** each picture until the next one, and your
eye, following the motion, smears it. The 240 pictures a second exist for
those monitors: many small steps instead of a few big ones, so less smear.

A plasma or CRT doesn't need that and can't use it: a TV's HDMI input takes
**60 pictures a second**, never 120 or 240. So on a TV the game shows 60
sharp pictures with VSync on, and three things make them even:

- **The TV is the clock.** The next game field starts as soon as the TV has
  shown the last picture, so the game follows the TV's exact rate (60.00
  instead of the SNES's 60.10) and no picture is ever shown twice. Waiting
  for the PC's own clock as well made the two clocks fight: pictures of 8 to
  37 ms instead of 16.7, a repeated picture every few seconds. If the
  pictures ever take longer than a refresh (see the compositor note below),
  the game stops following the TV by itself, prints a note in the terminal
  and never runs slow.
- **Even motion at 60.** Lagoon moves its world every second field. On a
  sharp plasma that is each step shown twice in the same place: a double
  image. TV mode draws the halfway position on the second field (Nasir's
  3-pixel step becomes 1.5 + 1.5), with the same graphics-card layers as the
  monitor mode, so every flash of the TV moves.
- **Whole-number scaling.** Every SNES pixel is exactly 3×3 or 4×4 screen
  pixels, so every pixel is the same width and nothing shimmers. On a
  1024×768 plasma that is a 3× picture (672 of the 768 lines) with black
  borders.

**TV 60 Hz, fill** stretches the picture to the full height instead (3.43× on
a 1024×768 plasma). Some rows are then one screen pixel taller than others,
and on fine patterns that can shimmer a little while the picture scrolls.
Some people prefer the bigger picture; that's why it is a choice, not the
default.

**On the PC: no double VSync.** A desktop compositor that syncs to the screen
as well (XFCE's, by default) makes every other picture wait two refreshes:
the game stutters. On XFCE: *Settings → Window Manager Tweaks → Compositor*,
untick *Enable display compositing* (or keep it and tick *Display fullscreen
overlay windows directly*, and play fullscreen).

**On the TV itself:** use *Game* mode, turn off motion smoothing, set the
picture size to *Just Scan* / *Screen Fit* (no overscan), and set the PC's
output to the TV's own resolution. Plasma screens can keep a faint image of
things that never move (the HUD): take breaks, and turn on the TV's pixel
shift if it has one.

**An older PC is fine.** Tested on an Intel i5-4570 with a 2 GB Radeon
(HD 7800 series) and a Samsung 43" plasma at 1024×768: the game needs about
5 ms of each 16.7 ms field (17.8 ms at its very worst), every picture lands
exactly one refresh apart, and the second core keeps the sound even.

## How the smooth picture works

1. **Read the motion, don't guess it.** Every field the game's own memory
   says where the camera is and where every character stands. Each sprite
   piece is tied to its character, so a character moves in one piece, and a
   pose change appears at once instead of sliding.
2. **Take the picture apart.** Once per field the background (both layers,
   with a margin for the edges motion reveals), the HUD, and each group of
   sprites that moves together become small textures at the SNES's own size.
   They are sent to the graphics card only when they change.
3. **Put it together on the graphics card.** For every picture, the graphics
   card places each layer at its position for that moment (¼ pixel at 1080p)
   and composes them by the SNES's own priority rules (roofs in front of
   Nasir, sprite order, HUD on top). The CPU only computes positions: about
   0.1 ms a picture.
4. **Check it.** At every new scene and every second, the layers drawn at
   the game's own positions are compared with the game's real picture pixel
   for pixel; if they ever differ, that scene goes back to the CPU drawing.
5. **Keep the timing even.** At 240 the game runs at 59.94 fields a second so
   that four pictures fit each field on a 240 Hz screen (the music is
   unaffected), and the next field runs on a second core while pictures are
   shown. On a TV, the TV's refresh is the clock.

Why it matters: at 240 Lagoon's camera moves 3 pixels per game step, which is
8 pictures. In half-pixel steps that came out 1, 1, 1, 0: the scene stood
still one picture in four, then jumped, which an LED shows as a blur on busy
roofs. In quarter-pixel steps it moves on every picture. `notes.txt` has the
measurements behind every step.

## Recommended settings

In game: **Options → Comfort** (**R2 / Ctrl+comma**, then the Comfort tab):

| Setting | Recommended |
|---|---|
| Screen | **Monitor** on an LCD/LED/OLED monitor; **TV 60 Hz** (or **TV 60 Hz, fill**) on a plasma or CRT. Next start |
| Steady camera | **On** |
| Remove slowdown | **On** |
| Screen shake | **Off** |
| Soften busy floors | **Off**; try **Light** or **Medium** if fine patterns still bother you in motion |
| Pictures per second | **240** on a 240 Hz monitor (**180** also works well), your monitor's rate or lower otherwise. Next start (TV: always 60) |
| Half pixels | **On** (needed for the graphics-card in-between pictures) |

The same as `[Lagoon]` keys in `config.ini`:

| Key | Values | Default |
|---|---|---|
| `ScreenType` | 0 Monitor, 1 TV 60 Hz, 2 TV 60 Hz fill | 0 |
| `PicturesPerSecond` | 60 (off), 120, 180, 240 | 120 in the download |
| `HalfPixels` | 1 / 0 | 1 |
| `SmoothCamera` | 1 / 0 | 1 |
| `CpuSpeed` | 100 (original) / 150 (no slowdown), up to 400 | 150 in the download |
| `ScreenShake` | 1 / 0 | 0 in the download |
| `SoftenFloors` | 0 Off, 1 Light, 2 Medium | 0 |
| `GpuLayers` | 1 / 0 (0: in-between pictures on the CPU) | 1 |
| `SecondCore` | 1 / 0 | 1 |
| `DrawThreads` | 1–4 (CPU drawing only) | 3 |

**Troubleshooting**

- **Stutter at 120/180/240:** use full screen with FreeSync/G-Sync on (on KDE:
  Adaptive sync *Always*); check that Second core and Half pixels are On.
- **Stutter or about 40 pictures a second on a TV:** the desktop compositor is
  syncing too (see above). The terminal says `VSync lock OFF` when this happens.
- **Testing:** `LAGOON_SCREEN=tv` (or `tvfill`, `monitor`) chooses the screen for
  one run; `LAGOON_GPU_LAYERS=0` draws the in-between pictures on the CPU;
  `LAGOON_SMOOTH_LOG=FILE` logs every picture; `SNESRECOMP_FRAME_TIMING=FILE`
  logs every field's timing. On exit the terminal reports the pictures drawn,
  the self-checks and any audio gaps.

Build it the same way as the original port ([Build & mod](docs/BUILDING.md));
`scripts/release/build_release.sh linux` makes the AppImage in a container.
Developed on Linux (CachyOS; Ryzen 7 with an RX 6600 and a 240 Hz FreeSync
monitor, and the i5-4570 plasma PC above).

**Credits:** the original port and everything below is by rages4calm and
contributors ([CREDITS.md](CREDITS.md)), built with
[SNESRecomp](https://github.com/RetroPortingToolKit/snesrecomp). This fork's
engine changes are in `patches/` (graphics-card layers, TV mode, second core,
timing). Same license as the original:
[PolyForm Noncommercial 1.0.0](LICENSE). *Lagoon* is © Kemco; this project is
not affiliated with Kemco and includes none of the game. The download buttons
below are the **original** port's releases, without this fork's changes.

---

## The original port


<p align="center"><img src="docs/branding/lagoon-logo.png" width="680" alt="Lagoon — redrawn box-art logo contributed by DarkShadowRage"></p>

[![Windows x64 download](docs/badges/windows.svg)](https://github.com/rages4calm/LagoonSNESRecomp/releases/download/v0.5.2/Lagoon-Companion-0.5.2-win-x64.zip)
[![Linux x64 download](docs/badges/linux.svg)](https://github.com/rages4calm/LagoonSNESRecomp/releases/download/v0.5.2/Lagoon-Companion-0.5.2-linux-x64.tar.gz)

[![macOS Apple Silicon download](docs/badges/macos-arm64.svg)](https://github.com/rages4calm/LagoonSNESRecomp/releases/download/v0.5.2/Lagoon-Companion-0.5.2-macos-arm64.tar.gz)
[![macOS Intel download](docs/badges/macos-intel.svg)](https://github.com/rages4calm/LagoonSNESRecomp/releases/download/v0.5.2/Lagoon-Companion-0.5.2-macos-x64.tar.gz)

[Release notes & checksums](https://github.com/rages4calm/LagoonSNESRecomp/releases/tag/v0.5.2) · [Screenshots](docs/screenshots/README.md) · [Controls](docs/PLAYING.md) · [Build & mod](docs/BUILDING.md)

**Lagoon for Windows, Linux and macOS, with 100% native execution of the game's
main 65816 CPU.** Built with [SNESRecomp](https://github.com/RetroPortingToolKit/snesrecomp),
with widescreen, enhanced original pixels, quality-of-life improvements, an
exploration map, achievements and an optional bundled X68000 soundtrack.

Normal play uses compiled game code with **no CPU interpreter fallback**.
The interpreter is retained as an explicit debugging/reference option. SNES
video, DMA, timers and SPC700/DSP audio hardware still use the runtime; native
CPU execution does not mean every hardware component has been replaced.

**Bring your own clean Lagoon USA ROM.** Downloads include the playable game
and self-contained Companion launcher. No ROM, game-code source extracted from
the ROM, saves or private test captures are included.

![Phantom Hill with a complete cloud, moving bird and1.5x zoom out](docs/screenshots/phantom-hill-square-zoom150-1920x1080.png?v=2)

Square pixels, D3D11 MMPX Enhanced pixels and1.5x world zoom out at1920×1080.
[More screenshots, maps and menus](docs/screenshots/README.md).

**Community full playthrough:** [DarkShadowRage plays Lagoon Recomp](https://www.youtube.com/watch?v=YdY6WtsjzGg).

## Features

0.5.2 fixes disappearing doors, actors clipped by the original viewport, shared NPC graphics and Phantom Hill cloud flashes. It also corrects cameo dialogue proportions and adds live zoom controls and a confirmed Quit to desktop option. These rendering fixes preserve enemy aggression and combat balance.

- **Widescreen:** 16:9, 16:10, 21:9, 32:9 and window-driven aspects, with added
  scenery and supported NPCs, enemies, boss parts, projectiles and magic effects.
- **Enhanced original graphics:** optional GPU EPX or refined MMPX reconstruction with sharp
  fractional scaling keeps pixel interiors crisp and the HUD readable. No
  replacement artwork or whole-image blur is required.
- **D3D11 on Windows:** GPU Enhanced pixels, borderless fullscreen and tested
  OBS Game Capture/modern Window Capture through focus changes. OpenGL remains
  available and is used by the Linux/macOS packages.
- **Live world zoom out:**1x,1.25x and1.5x, selectable in Options or with **R3 / Ctrl+Z**, reveal additional scenery horizontally
  and vertically across the playable areas. All74 authored travel areas passed
  a bounded1.5x entry/render check; this is not a new full playthrough. The HUD remains readable over the
  scenery. Original authored scenes keep their original composition.
- **Game Over framing:** the original overlay keeps the expanded world and zoom
  instead of snapping back to a larger 4:3 image.
- **Active wider world:** newly revealed ordinary enemies wander with the
  original random-walk routine, without extending aggression or attack ranges.
  Their authored AI resumes in the original viewport. Neutral NPC animation extends
  beyond the old viewport; quest scripts and conversations retain their triggers.
- **Combat and balance options:** longer sword reach and matching sword artwork,
  modest cleave, extra hit protection, a gentler opening and stronger magic.
- **Less repetition:** independent EXP and gold rates up to 8x, faster walking,
  quicker menus, longer jumps and a centered camera.
- **Better escorts:** first aid for Giles without consuming a Healing Pot,
  followers that navigate walls and stairs at Nasir's pace, and Thor's bridge
  crossing. The cloud-to-castle landing is more forgiving too.
- **Scenery map (0.4.0):** **M / L2** opens the current area's full terrain,
  with pan, zoom, fit-to-area and recenter controls. Numbered discovered exits,
  destination pages, treasure and early tablet-quest hints help with navigation.
  Visited scenery stays available while browsing and after a restart. Older
  exploration-only areas gain scenery on a fresh visit; unavailable scenery
  retains the labeled explored-layout view.
- **Readable extra menus (0.4.0):** Lagoon-style black panels, ivory frames and
  clear lettering across the map, achievements and **R2 / Ctrl+comma** Options.
  Five tabs cover **Sound, Journal, Items, Display and Travel**.
- **Adventure help (0.4.0):** a journal follows your actual story progress;
  25 item explanations include carried status and Atland/Voloh shop prices.
- **Optional sword range cue (0.4.0):** see the active reach and cleave while
  attacking. It defaults off and does not change combat.
- **Dungeon return (0.4.0):** after defeating its boss, return inside a supported
  dungeon's main entrance through **Options → Travel**. Stand safely still,
  away from nearby threats and outside an escort; confirm before returning.
- **26 local achievements:** bosses, exploration, the ending and a hidden guest.
  Compact notifications and a chime; **Ctrl+J** opens the browser. Progress works offline.
- **Two soundtracks:** choose **Original SNES** or the bundled **X68000** album
  in Companion, with separate music-volume control and original sound effects.
- **Companion launcher:** display, audio, keyboard/controller bindings and QoL
  settings, plus achievement browsing. Windows and portable Linux/macOS interfaces.

## Play

1. Download the package for your OS and extract the entire folder somewhere writable.
2. Open **Setup Lagoon.cmd / lagoon.Companion.exe** on Windows, or
   **Start Lagoon.command / lagoon.Companion** on Linux/macOS.
3. On first launch, click **Choose ROM file…** and select your original USA .sfc or .smc file. Verification and setup run automatically; then press **Play**.

Choose the actual ROM file, not its folder or ZIP. You can keep it outside the game folder.
Use **Choose ROM.cmd / Choose ROM.command** to select a different ROM later.
For recording, use **Borderless fullscreen** and OBS **Game Capture → Capture specific window → LagoonSNESRecomp.exe**. [Recording help](docs/RECORDING.md).

No compiler or first-run game recompilation is needed. Windows needs no separate
.NET or Python installation; Linux/macOS bundle .NET and use Python 3.11+ for
first-run ROM setup. Keep `local/` for your saves, settings, map and achievements.
[Controls and upgrading](docs/PLAYING.md) · [Linux/macOS requirements](docs/PORTING.md) · [Soundtrack details](docs/SOUNDTRACK.md).

## What's new in 0.5.2

Moving actors and doors now use the camera, pose and animation from the same
completed draw packet. Doors remain visible after walking fully past the old
viewport and returning. Supported actors whose entire sprite lies above or
below that viewport can still appear in the expanded view. Shared NPC graphics,
including wizard sprites, have their own complete graphics-source checks.

Phantom Hill clouds now use their completed sprite draw, avoiding flashes of
the original cloud over its expanded replacement. Wind keeps the original
speed independent of zoom, continues through native cloud retirement, and
does not restart when palette colors change.

Crono's dialogue and portrait retain their proportions over the expanded frozen
world. **Options → Display**, **R3** or **Ctrl+Z** changes zoom immediately;
**Options → Sound → Quit to desktop** exits after confirmation. Square pixels
and original CRT proportions remain independent of widescreen and zoom.

Focused checks include long checkpoint walking, menu return, original transitions
and cloud motion. The F1 final-boss-door route corrected 21 disappearing-door frames
within 120 consecutive GPU captures, with unchanged game memory. Phantom Hill
walking retained 3,644 accepted scene frames and all 13 matched memory checkpoints;
a separate GPU sequence shows a complete cloud moving after its native sprite
retires. Denegul's wizard also passed a 60-frame expanded-view check with all
eight matched memory checkpoints unchanged. These checks are not a new campaign or a guarantee against every
rendering bug. The strict native default and explicit interpreter debugging
option remain intact.

A report of muffled Natela sound effects remains under investigation. A separate
matched native/reference fight produced identical raw audio; that comparison
does not establish how the streamer's audio device or OBS processed it.

## What's new in 0.5.0

Windows now has a D3D11 flip presenter with GPU Enhanced pixels and tested OBS
capture through focus changes. Companion adds1x,1.25x and1.5x world zoom-out
options on all platforms. Qualified world scenes show additional terrain and
actors in both directions, with a transparent HUD over the scenery. Visible
ordinary enemies stay active rather than waiting for the old viewport's
awareness range. Neutral NPC animation extends to the wider view too.

The strict native CPU default and explicit interpreter reference option remain.
Original authored scenes and unqualified visual states keep their original
composition. See [Display and recording](docs/RECORDING.md) for settings.

## What's new in 0.4.1

First launch now offers a ROM file picker and automatic verification/setup, with
clear messages for folders, archives and unsupported ROMs. Desktop fullscreen
is now labeled **Borderless fullscreen**. OBS capture instructions cover explicit
game-window selection. The qualified 0.4.0 game engine is retained unchanged.

## Scenery maps and menus introduced in 0.4.0

The map now draws complete zone terrain from the game's own scenery instead of
using only collision-cell diagrams. It keeps the original art, including the
layered backgrounds in Gold Cave, Philips Castle, Dwarf Cave, Phantom Hill and
the Cloud. Actors and the HUD stay out of the terrain image. Seeing the terrain
does not mark it explored, reveal an undiscovered chest or unlock a door.

Pan and zoom independently of readable labels, fit the whole area, or recenter
on Nasir. Discovered exits receive matching numbers on the map and destination
list, with pages for busier areas. Destinations remain unnamed until visited.
L/R browsing retains each area's last mapped scenery across room changes, state
loads and restarts. It stores only local terrain data, without actors or progress.

The new Options tabs bring story guidance, item help and optional sword-range
display into the game. Travel supports the main entrances of **Gold Cave,
Philips Castle, Dwarf Cave, Siegfried Castle, Ice Cave and Lagoon Castle** after
the corresponding boss is defeated. It uses the game's normal room-loading
sequence and checks safety again when you confirm. It does not bypass a boss,
escort or story gate.

These additions passed focused source, UI and affected-route checks.
They do not represent another complete playthrough or a new Linux/macOS campaign.

## What's new in 0.3.0

- Native CPU execution is the default in every platform package, without a
  Python test wrapper or environment setup. Unknown CPU paths stop before
  interpretation rather than silently falling back.
- Fixed one-frame black widescreen margins caused by briefly different
  background-layer scroll positions.
- Fixed the old doorway scene reappearing after fade-out while another room loads.
- Fixed an alternate legitimate ending path missing its achievement trigger.

The main CPU backend passed 95 exact native/reference test cases, with
568 million generated instructions and zero interpreter invocations. Room
loading checks cover all 74 nonempty original areas. State, timing, frames and
offline DSP output matched; the two rendering fixes also preserve game state.
The owner previously completed the Windows campaign and explored every map.
These are finite checks, not a promise of bug-free behavior in every mod or edited save.

Linux/macOS builds have target compilation, graphics, persistence and launcher
checks. Their complete target gameplay and real controller/audio playthroughs
remain separate from the Windows campaign. [Testing scope](docs/PORTING.md).
Unsupported widescreen effects may still use the original view; that is a
presentation decision, not CPU interpreter fallback.

## Build and mod

The native title code, renderer, UI, QoL hooks, shaders and mod manifests are
available to extend. [Build instructions](docs/BUILDING.md) explain how to
reproduce the game locally from your ROM and the pinned, patched framework.
Native CPU profile generation stays local; generated ROM-derived C is never
committed to the public repository. ROM code patches need matching native
profiles. Incompatible code changes stop instead of reverting to interpretation.

The scenery map, journal, item guide and extra-menu presentation are title-owned
code available to extend. [Development guide](docs/DEVELOPMENT.md).

## Credits and licensing

QoL ideas were inspired by **oipo's**
[Lagoon QoL hack](https://www.romhacking.net/hacks/9856/).
See [full credits](CREDITS.md) for the original developers and project dependencies.

Retain the included licenses: the SNESRecomp foundation and derivatives use
**PolyForm Noncommercial**; Companion Launcher and the Lagoon launcher adapter
use **MIT**, as do CompanionAchievements and cJSON under their own included
notices. Public source availability does not remove the noncommercial terms.
The readable extra-menu font is **Atkinson Hyperlegible Next**, under the
separate **SIL Open Font License 1.1**; its notices accompany playable packages.
ROMs, extracted Lagoon assets, saves and private validation captures are not
uploaded or distributed. Generated ROM-derived code is excluded from public
source and downloads; authorized platform builds use private build inputs.
The tiny credited Chrono Trigger cameo has its
own original copyright; it is not MIT-licensed artwork. The gallery contains
selected development screenshots.

## Community and contact

Discord: **chrono.trigger**

[**R.A.I.D. — Retro AI Development**](https://discord.gg/Ad9BwSzctP) · a Discord
for AI-assisted retro reverse-engineering, decomp & recomp. I post my work there;
join to discuss this project and the others.
