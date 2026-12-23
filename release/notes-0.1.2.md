# Enemy Zero Recomp v0.1.2 — The shared launcher

The launcher is now the one the maintainer's other recomps share, and the game is built on the toolkit the Saturn ports share. It plays as in v0.1.1, with smooth motion in the corridors new; **widescreen is still experimental**.

- **Settings:** every setting is in three places, with the same names: the launcher's tabs (Controls, Display, Graphics, Interface, then Build & updates), the game's own menu (Esc), which has the same tabs now, and RecompLauncher. New on the launcher: Window mode's Borderless, Window size, Scaling mode and Scaling filter (Sharp, Smooth and the CRT and scanline shaders), Aspect ratio's Square pixels, CRT output and CRT screen, Rumble's strengths (Off, Low, Medium, High), Run-ahead, Touch controls and the FPS counter. Your earlier choices are kept.
- **Smooth motion in the corridors:** **Frame rate** on the Display tab (Original, 60 fps, 120 fps; Original by default). The game draws its corridors 30 times a second; at 60 or 120 fps it also draws the pictures in between itself, with the camera part of the way, so walking and turning go smoothly. The rooms and the films were made beforehand and stay as they are. 120 fps needs a fast computer and a screen of 120 Hz or more.
- **Your discs:** choose Disc 0, as before; the other three are found beside it, or added by hand on Build & updates. The game asks for a missing one when it needs it.
- **Your files:** a standard installation keeps your settings and saves in `%APPDATA%\Enemy Zero Recomp`, and the build in `%LOCALAPPDATA%\Enemy Zero Recomp`. The launcher moves them there itself the first time it starts; nothing is lost.
- **The game's menu:** Control pad is now **Controller**, and is back on Automatic once; it has a Mesh as transparency row, which changes nothing in this game.
- **Save states made with v0.1.1 no longer load.** Your saves (the voice recorder's) are kept.
- **Updating:** this version builds the game again from your discs, as every new version does. The Windows launcher from v0.1.0 on offers it by itself; on Linux, download the new tarball.

The preview is unsigned. [Player guide and status](https://github.com/desmou/EZRecomp/blob/v0.1.2/README.md#status)
