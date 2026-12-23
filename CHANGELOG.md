# Changelog

## 0.1.2

- **The shared launcher.** The launcher is now the one the maintainer's recomps share (desmou/recomp-launcher,
  version 2, taken into `src/recomp-launcher`; `release/game.json` is this game's part: its colours, title,
  Home picture, icon, the Saturn's buttons on Controls and the four discs). Its settings are on the tabs every
  recomp has: Display (Window mode, Aspect ratio, VSync, Scaling), Controls and Build & updates. Aspect ratio,
  VSync and Scaling are kept in the game's own `settings.ini`, so the launcher, the game's menu and
  RecompLauncher show the same choice.
- The discs are chosen as before: Disc 0, the others found beside it or added by hand, each given to the game
  as it starts. RecompLauncher asks for Disc 0 and takes Discs 1 to 3 if given.
- A standard installation keeps the player's settings and saves in `%APPDATA%\Enemy Zero Recomp` and the build
  in `%LOCALAPPDATA%\Enemy Zero Recomp`; on Linux everything is in `~/.local/share/enemy-zero-recomp`. The
  launcher moves an earlier version's files there itself, once, and writes what it moved to `logs/moved.log`.
  The earlier Options page's widescreen moves into `settings.ini`.
- The Linux program is `enemy-zero-recomp`, in the tarball's `Enemy-Zero-Recomp/` folder.
- The toolkit copy is now branch `recomps` of desmou/satrecomp (8a45561), the one the Saturn ports share,
  in place of this port's own branch `ez`. It has everything `ez` had, with Deep Fear Recomp's and Virtual
  On Recomp's toolkit work. The game runs as before (its recordings give the same state at every frame),
  but some things a player sees change: the menu's Control pad is now **Controller** (Automatic, Saturn
  pad, 3D Control Pad; a choice made before goes back to Automatic once), the menu has a **Mesh as
  transparency** row (the game draws no mesh, so it changes nothing here), the game also takes its other
  discs as `--other-disc`, and save states made with 0.1.1 are refused ("from another version of the game
  program"); the backup memory (`saves/backup.bin`) is kept.
- Checked from the real 0.1.1 release with this version's package (`dist/0.1.2-987b8334607cf4d6`, shared
  launcher 83f30c9), in test folders on Windows 11 and in WSL (Ubuntu 24.04). A standard installation that
  0.1.1 had made and built, with a save, widescreen on in `launcher.ini` and changed settings in the game's
  `settings.ini`, then 0.1.2 started as 0.1.1's updater starts it: the files moved to `%APPDATA%` and
  `%LOCALAPPDATA%` with a link at the old folder and `logs\moved.log`, the player told so; widescreen in
  `settings.ini` with the game's own settings kept; the save byte for byte; Build again (220 s) and `--verify`
  (the first 600 frames, every block run recompiled). The same from a Portable folder: its files left in place,
  built again in 198 s, `--verify`. On Linux the files moved from `~/.local/share/Enemy Zero Recomp` to
  `enemy-zero-recomp` with a link, the same settings and save checks, the earlier build kept beside the new
  one (202 s), `--verify`. Not checked: a play past the first 600 frames with this launcher, with sound, or with
  a controller.
- The final package (shared launcher 6ee7c72) differs from the one checked above in the launcher only: a
  launcher downloaded and opened by hand offers to update a standard installation of 0.1.0 or 0.1.1 (which
  registered none, so only their own updater found it before), and the Build page lists the four discs one line
  each in the window's font, a long file name shortened in its middle. Checked: the Build page drawn on Windows
  from the standard installation above, the four discs each on its line.
- **Every setting in three places** (the shared launcher's `docs/RULES.md`): the game's menu has the standard's
  tabs (Controls, Display, Graphics, Interface) and every setting under the standard's name, and so do the
  launcher and RecompLauncher: Window mode (Windowed, Fullscreen, Borderless), Window size, Scaling mode (Fit,
  Whole pixels, Stretch), Frame rate (smooth motion's rates), Aspect ratio (with Square pixels), VSync, CRT
  output and CRT screen; Scaling filter (Sharp, Smooth and the shaders); Rumble (Off, Low, Medium, High),
  Run-ahead and Touch controls; FPS counter. A `settings.ini` from before is read into the new keys once, by the
  launcher and by the game.
- **Smooth motion in the corridors is a setting**, by the maintainer's choice: Frame rate (Original, 60 fps, 120
  fps) on the Display tab, in the launcher and RecompLauncher too, Original by default. It was there only with
  `EZ_SMOOTH_MOTION=1`, which is gone. Checked on the training recording at 120: the same 2,105 pictures got
  pictures in between (frames 4,316 to 9,866) as in the trial; with Frame rate on Original the frame hashes are
  identical to a build without it, over 10,000 frames.
- Checked again with the final package (shared launcher cff15ae) on 2026-12-23, in test folders on Windows 11 and
  in WSL (Ubuntu 24.04). From the real 0.1.1, a standard installation and a Portable folder, each updated as
  0.1.1's updater starts this version, with full screen, widescreen and the earlier Scaling's smooth: the
  settings moved to the standard's names (Window mode Fullscreen, Aspect ratio Widescreen, Scaling filter
  Smooth), the save byte for byte, built again (352 s and 246 s) and `--verify` (the first 600 frames, every
  block run recompiled); the Display page drawn after it on Windows, its nine settings and the widescreen note
  within the frame. On Linux the same from 0.1.1's own launcher, the files moved to
  `~/.local/share/enemy-zero-recomp` with a link, built again (241 s), `--verify`. From empty folders:
  RecompLauncher's setup (3.8 min, with the build tools this PC keeps for every recomp) and a Portable setup with
  those hidden, so that it downloaded them from their publisher (4.4 min), each `--verify`. Not checked: a play
  past the first 600 frames, Discs 1 to 3 in play, sound, or a controller.

## 0.1.1

- The launchers say which disc to choose: Disc 0, where the game begins, with the other three found in
  its folder or in folders beside it. Once the game is built, the line at the bottom of the window says
  where Play starts from the disc chosen and names any disc not found (`launcher/Discs.h`). The README
  has a Your discs part with the same, and docs/DISCS.md and docs/LAUNCHER.md say it too.
- Zoom, off by default (the menu's Display page, or `--zoom`): the black frame the game draws round its
  films, rooms and corridors is cut away as far as the picture's shape allows. In 4:3 the box fills the
  width; in widescreen it fills the height. The titles and the training, which draw beyond the box, are
  shown whole (`games/enemyzero/src/zoom.cpp`, docs/WIDESCREEN.md). The toolkit (51328a7) shows a part
  of the picture for a game that says where it is (`Game::zoomView`); the game runs the same either way.
- The README no longer says that nothing after Laura's room has been looked at: the later scenes were
  reached with save states and checked, as its Status table and the release notes say.

## 0.1.0

The first preview.

- *Enemy Zero* (USA, four discs) runs from its own SH-2 code translated to C++, on satrecomp's own
  machine, with no BIOS image. The training and the story's start, up to Laura's room, are checked in
  runs with no window: three input recordings in `games/enemyzero/movies/` (button presses only), each
  passing the toolkit's check (the translated code and the interpreter alike, two runs alike). Later
  scenes were reached with save states, up to the ending: the ends of Disc 1 and Disc 2, an enemy killed,
  Laura killed, an item used, and a voice-recorder save read back in a new run.
- The four discs: the launcher finds the other three beside the one chosen, the game is built from any of
  them, and when the game shows its "insert disc" screen the port changes the disc as a player would on a
  Saturn, from a title's ATTENTION screen and at the end of a disc (`games/enemyzero/src/discs.cpp`,
  docs/DISCS.md). The setup plays its recordings on Disc 0 and Disc 1.
- The 3D Control Pad: the game gets one, in analog mode while the left stick is used and in digital mode
  while the D-pad is, and Control pad on the menu's Controls page says which. The Controls tables, in the
  README and both launchers, say what each button does in Enemy Zero (docs/CONTROLS.md).
- Rumble, on by default: a gamepad that can rumble shakes when Laura fires her gun (harder for a charged
  shot), hard when the shot kills an enemy, longest when an enemy reaches her, and a tap as the VPS starts
  its near warning. Caught where the game asks for those sounds and read from its memory
  (`games/enemyzero/src/rumble.cpp`), changing nothing in the game (docs/RUMBLE.md).
- Widescreen (experimental), off by default: the corridors fill a 16:9 picture, and the rooms, the films
  and the menus keep to 4:3. The game's 3D library is let draw further to the sides; at turns and
  crossings in the ship's corridors, pieces are still missing at the sides (docs/WIDESCREEN.md).
- Smooth motion in the corridors, tried and waiting on a decision: there only with `EZ_SMOOTH_MOTION=1`
  (docs/SMOOTH_MOTION.md).
- The launchers for Windows and Linux, as Shining the Holy Ark Recomp's, with updates on Windows (a key of
  this project's own) and a picture drawn in code: a sonar scope with one red blip.
- `recomplauncher.json` for RecompLauncher.
- The toolkit copy (`satrecomp/COMMIT`) has what this game needed: a game on several discs (and save
  states that keep the discs by number), the 3D Control Pad, and a fix in the translated code for a write
  to the other CPU's SINIT or MINIT in a delay slot.
