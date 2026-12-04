**Unofficial eye-comfort fork** of [rages4calm/LagoonSNESRecomp](https://github.com/rages4calm/LagoonSNESRecomp) 0.5.2. This release: **even motion drawn by the graphics card** and a **60 Hz TV mode for plasma TVs and CRTs**. Everything is optional, in **Options → Comfort**.

### New in 0.5.2-2
- **Graphics-card in-between pictures.** Background, roofs/HUD and each moving group of sprites are built once per game field; the graphics card places them for every picture, a quarter pixel at a time on a 1080p screen. At 240 the scene now moves on every refresh (before: still one picture in four, then a jump, which an LED showed as blur on busy roofs). Fewer skipped pictures than before (0.2% of fields in testing).
- **Screen: Monitor / TV 60 Hz / TV 60 Hz, fill** (next start). TV mode: VSync on with the TV as the clock (no repeated pictures), whole-number scaling, and even motion at 60: the halfway picture of each game step, so a plasma never shows a step twice in the same place. *Fill* makes the picture fill the screen (slightly uneven pixel sizes, may shimmer a little on fine patterns). Tested on an i5-4570 + HD 7800 with a 1024×768 plasma.
- **Soften busy floors** (Off by default; Light / Medium): calms fine high-contrast patterns in motion, backgrounds only.
- The game runs on a second core in TV mode too (no audio gaps).

**Bring your own clean Lagoon (USA) ROM** (unheadered, 1 MiB, CRC32 `d2554270`). No ROM is included; the game asks for it on first start.

### Linux — `Lagoon-EyeComfort-x86_64.AppImage`
1. Download it, then make it executable: right-click → Properties → *Allow executing as program* (or `chmod +x Lagoon-EyeComfort-x86_64.AppImage`).
2. Double-click it and choose your ROM.
- For Linux desktops from 2024 on (Ubuntu 24.04+, Fedora 40+, Arch/CachyOS and similar). If it does not start, install `fuse2` / `libfuse2`.
- Settings and saves: `~/.local/share/LagoonEyeComfort`.

### Windows
No new Windows build (it can't be tested here). The 0.5.2-1 Windows zip stays on its release. The code builds on Windows as before, untested; see the README.

### Starting settings
16:9 widescreen, borderless full screen, 120 pictures per second, half pixels, steady camera, no slowdown, no screen shake. On a 240 Hz monitor set **Pictures per second** to 240; on a plasma or CRT set **Screen** to **TV 60 Hz**; restart the game. See the README ("Monitor or TV?") for the details.

Credits: the original port is by rages4calm and contributors (CREDITS.md), built with SNESRecomp. License: PolyForm Noncommercial 1.0.0. `SHA256SUMS.txt` lists the file checksum.
