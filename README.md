# Enemy Zero Recomp

[![GitHub stars](https://img.shields.io/github/stars/desmou/EZRecomp?style=flat)](https://github.com/desmou/EZRecomp)
[![Windows and Linux preview](https://img.shields.io/github/v/release/desmou/EZRecomp?label=Windows%20%26%20Linux%20preview&color=blue)](https://github.com/desmou/EZRecomp/releases/latest)
[![GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue)](LICENSE)
[![CI](https://github.com/desmou/EZRecomp/actions/workflows/ci.yml/badge.svg)](https://github.com/desmou/EZRecomp/actions/workflows/ci.yml)

An unofficial native PC port, in progress, of the Sega Saturn game *Enemy Zero* (USA, 1997, four
discs), made by static recompilation on [satrecomp](https://github.com/tmcleroy/satrecomp). The game's
SH-2 code is translated to C++ ahead of time and runs on satrecomp's own machine: no emulator and no
BIOS image is part of the port.

> **An early preview, built on your own computer.** The game starts from any of its four discs, and
> changes discs when it asks: choose Disc 0 ([Your discs](#your-discs)). Its films, title and menus
> run. The training and the start of the story, up to Laura's room, are checked by input recordings in
> runs with no window; later scenes, up to the ending, were reached with save states and checked the same
> way. Nobody has played the story through by hand yet. Widescreen is experimental. No game is
> downloaded: on Windows and Linux,
> [the launcher](https://github.com/desmou/EZRecomp/releases/latest) builds the port on your own
> computer from this source and your own discs; elsewhere you build it yourself
> ([Building](#building)). See [Status](#status) for what is wrong and what has not been looked at.

**No game files are included.** You need disc images you made from your own *Enemy Zero* (USA)
Saturn discs. This project cannot help you find game files.

## Your discs

*Enemy Zero* came on four discs, and the game numbers them from 0: Disc 0 has the opening film and the
training, and Discs 1 to 3 have the story.

1. Keep the four disc images together: in one folder, or each in a folder of its own side by side (as
   `Enemy Zero (USA) (Disc 0)` to `Enemy Zero (USA) (Disc 3)` are).
2. In the launcher, click **Choose disc…** and pick **Disc 0**: its `.cue` file, with its `.bin` files
   beside it, or an `.iso`. The launcher finds the other three. The Build & updates page lists the four
   discs and where each was found, and **Add disc…** picks one kept somewhere else.
3. Click **Play**. The game starts from the disc you chose. When it asks for another disc, the port
   puts that disc in, as you would on a Saturn. If it ever does not, press Esc and choose **Game ›
   Change disc**.

Any of the four can be chosen, and choosing another one later keeps the build. The disc chosen is where
Play starts:

| Disc chosen | Play starts at |
| --- | --- |
| Disc 0 | The opening film, then Disc 0's title: the training, and START for a new game (it then asks for Disc 1) |
| Disc 1 | Disc 1's title: NEW GAME and LOAD, without the opening |
| Disc 2 or Disc 3 | That disc's title, to go on with a saved game |

The four discs share one save memory, as on a Saturn. A save made on one disc loads from another
disc's title too, and the game then asks for the disc it needs. More in [docs/DISCS.md](docs/DISCS.md).

## What the port adds

All of it is optional. With everything off the game runs as it did on the Saturn.

- **The four discs, changed for you.** Give the launcher all four discs, and when the game shows its
  "insert disc" screen, the port changes the disc as you would on a Saturn
  ([docs/DISCS.md](docs/DISCS.md)).
- **Rumble.** The Saturn's pad had no motor, so this is new: a gamepad that can rumble shakes when Laura
  fires her gun (harder for a charged shot), hard when the shot kills an enemy, and longest when an enemy
  reaches her, with a tap as the VPS starts its near warning ([docs/RUMBLE.md](docs/RUMBLE.md)). High by
  default; Rumble on the Controls tab makes it Medium, Low or Off.
- **Widescreen (experimental).** The corridors fill a 16:9 picture, with more of them at both sides. The
  rooms, the films and the menus keep to 4:3. Off by default: Aspect ratio on the Display tab, or
  `--widescreen`. In the ship's corridors, pieces of wall are missing at the sides at turns and
  crossings: [docs/WIDESCREEN.md](docs/WIDESCREEN.md).
- **Zoom.** The game shows its films, rooms and corridors in a box with a wide black frame round it,
  even on a Saturn. Zoom cuts that frame away as far as the picture's shape allows: in 4:3 the box fills
  the width, and in widescreen it fills the height, with slim bars at the sides (on a 1920 by 1080
  screen, about 1834 by 1080 instead of 1178 by 694). The titles and the training draw over the frame,
  so they are shown whole. Off by default: Zoom on the Display tab, or `--zoom`
  ([docs/WIDESCREEN.md](docs/WIDESCREEN.md#zoom)).
- **The 3D Control Pad.** The game was made for it: in analog mode its stick walks and turns Laura. With
  a gamepad, the port plugs one in, in analog mode while you use the left stick and in digital mode while
  you use the D-pad ([docs/CONTROLS.md](docs/CONTROLS.md)).
- **Smooth motion in the corridors.** The game draws its corridors 30 times a second. A higher frame
  rate has the game itself draw pictures in between, with the camera part of the way, so walking and
  turning go smoothly: 60 fps, or 120 fps for a screen of 120 Hz or more. The rooms and the films were
  made beforehand and stay as they are. Original by default: Frame rate on the Display tab
  ([docs/SMOOTH_MOTION.md](docs/SMOOTH_MOTION.md)).
- **FPS counter.** Three rates in the picture's top left corner, over the last second: the pictures
  sent to the screen (FPS), the Saturn's frames (GAME, 60 at full speed) and how many of the pictures
  were new (NEW: 30 in the corridors, 60 or 120 with a higher frame rate while Laura moves). Off by
  default: FPS counter on the Interface tab.
- **What satrecomp gives every port:** a launcher, a menu in the game (Esc), keys and gamepads set up
  to your liking, run-ahead against input lag, save states, pause and speed
  ([satrecomp/docs/FEATURES.md](satrecomp/docs/FEATURES.md)).

## Settings

Every setting is in three places, under the same name, with the same choices and default: the launcher's
tabs, the game's menu (Esc while playing) and RecompLauncher's settings. A change takes effect at once,
but Window size, CRT output and CRT screen take effect when the game next starts.

| Tab | Settings |
| --- | --- |
| Controls | Controller, Rumble (Off, Low, Medium, High), Run-ahead, Touch controls |
| Display | Window mode (Windowed, Fullscreen, Borderless), Window size (2x to 6x), Scaling mode (Fit, Whole pixels, Stretch), Frame rate (Original, 60 or 120 fps), Aspect ratio (Original (4:3), Widescreen (16:9, experimental), Square pixels), VSync, Zoom, CRT output, CRT screen |
| Graphics | Scaling filter (Sharp, Smooth, CRT and scanline shaders, xBRZ, ScaleFX, your own), Mesh as transparency |
| Interface | FPS counter |

Window size counts times the Saturn's 240 lines, written 2x to 6x: the menu's letters have no ×, and the
standard writes x then.

## The discs

| Header field | Value |
| --- | --- |
| Product number | `MK-81076` |
| Version | `V1.001` |
| Release date | `19971021` |
| Area | `JTU` |
| Discs | `CD-1/4` to `CD-4/4`: Disc 0 to Disc 3 |
| Tracks | each: track 1 data (MODE1/2352), track 2 audio (the Saturn's warning for CD players) |

The game can be built from any of the four discs, since each carries the whole program. Give all four:
the setup plays a recording on Disc 0 and one on Disc 1 to find the code it translates, and the game
needs each disc in turn as the story goes on. Other releases (Japan's, Europe's) are not what this is
made from and have not been tried.

## Status

Seen in runs with no window, driven by the input recordings in `games/enemyzero/movies/`. Nobody has
played it in a window or listened to it yet.

| | |
| --- | --- |
| Start-up | Starts with no BIOS image, from any of the four discs; reads the disc's files and streams the films as the game asks. |
| Discs | NEW GAME on Disc 0 shows the game's "insert disc 1" screen, and the port puts Disc 1 in: the Saturn's CD player, then Disc 1's title. Checked by a recording. At the ends of Disc 1 and Disc 2 the game saves and asks for the next disc, and the port puts it in; the next disc loads the save by itself and its part begins. Those were reached with save states. |
| Films | The WARP and TrueMotion logos, the opening film and the film a new game starts with play, through the game's own decoder. |
| Title and menus | Disc 0's title (OPENING, TRAINING, WARPSTAFF, START), Disc 1's (NEW GAME, LOAD), the level choice and the training's level cards look right. |
| The game | The training's first level: the corridors, walking, turning, running, stepping sideways, looking up, the gun drawn, charged and fired. The story's start: the film, and Laura's room, looking round, the items, examining. Reached with save states: the network and the crew database, the ship's corridors, the VPS's warning, an enemy killed, Laura killed (GAMEOVER.AVI), an item used, a voice-recorder save read back in a new run, and the ending with its staff roll. |
| Translation | Every block those runs reach is translated; the toolkit's check finds the translated code and the interpreter the same for all 10,600, 10,000 and 5,000 frames of the three recordings, and two runs alike. The later scenes run on translated code once their blocks are recorded (no block interpreted in any of them). A player's setup records only what its two recordings reach, so in a player's build the rest runs in the interpreter, more slowly but the same. |
| Sound | Comes out (the game's own sound driver, on the 68000) through the films, the title and the training, at a steady level with nothing clipped: measured over the training recording's first 100 seconds. Not listened to. |
| Zoom | Off by default. The box the game shows its films, rooms and corridors in fills the picture's width in 4:3 and its height in widescreen; the titles and the training are shown whole. Seen in pictures from runs in a hidden window, in 4:3 and 16:9: the opening film, Laura's room, a corridor, the item list, the voice recorder, the end of Disc 1. The game runs the same with it on or off (the same machine state, frame by frame). Not seen on a real screen. |
| Widescreen | **Experimental**, off by default. The corridors fill a 16:9 picture, their 4:3 part the 4:3 picture's; the rooms, films and menus stay 4:3. In the ship's corridors, pieces are missing at the sides at turns and crossings: [docs/WIDESCREEN.md](docs/WIDESCREEN.md#known-issues). Not played by hand. |
| Rumble | On by default, and can be turned off. A weak shot, a charged shot, an enemy killed, Laura killed and the VPS's near warning, checked in the training and the story in runs with no window. Laura is never only hurt: one touch kills her. Not yet felt on a real gamepad. |
| 3D Control Pad | The game gets one in analog mode while the left stick is used: in the corridors the stick walks and turns Laura. Checked with a stick given by a test switch; not yet tried with a real gamepad's stick. |
| FPS counter | Off by default. Read in a hidden window: NEW 29.9 in the corridors, 0 in the films. |

What the toolkit needed for this game, and has now (`satrecomp/COMMIT`, and
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)):

- A game on several discs: the drive's tray, the Saturn's CD player, a `--disc` for each disc, the menu's
  Change disc, and the game's request followed (`Game::wantedDisc`).
- The 3D Control Pad, in analog or digital mode, for a game that reads it (`Game::analogPad`).
- A fix in the translated code: a write to the other CPU's SINIT or MINIT in a branch's delay slot gives
  that CPU its turn, as in the interpreter.
- Save states that keep the discs by their numbers, so a state loads whatever order the discs are given
  in.

Not looked at yet: the story played through by hand, and the pause and speed keys. The later scenes
were reached with save states, not by a recording from power on, so a player's setup does not translate
their code: it runs in the interpreter, more slowly but the same.
[docs/ENHANCEMENTS.md](docs/ENHANCEMENTS.md) says how each part was made and checked, and what is left
open.

## Controls

Keys and gamepad buttons as in the other Saturn ports, until you change them in the port's menu (Esc).
What each does in Enemy Zero, in the corridors (3D, where Laura walks) and in the rooms (from one view to
the next):

| Saturn | Keyboard | Gamepad | In the corridors | In the rooms |
| --- | --- | --- | --- | --- |
| D-pad | Arrow keys | D-pad | Walk and turn | Next view, look around |
| 3D Control Pad stick | | Left stick | Walk and turn | As the D-pad |
| A | Z | West | Draw and fire the gun | Examine; use the item chosen |
| B | X | South | Hold to run | |
| C | C | East | With up or down: look up, or at the floor | |
| X, Y | A, S | Left shoulder, north | Step sideways | |
| L, R | Q, E | Triggers | Turn round quickly | Bring up the items |
| Start | Enter | Start | Choose on the title | |

Z (D, right shoulder) has done nothing yet that the tests have seen. **Controller** on the Controls
tab chooses how the 3D Control Pad is plugged in. [docs/CONTROLS.md](docs/CONTROLS.md) has the
details. While playing: Esc opens the menu, F11 switches full screen, F12 saves a picture; F5 and F9
save and load a state, and P pauses.

## The launcher

`python release/package.py` makes one program for Windows and one for Linux that carry this
repository's sources, build the game from your own discs on your PC (with the build tools they
download once), and start it: [docs/LAUNCHER.md](docs/LAUNCHER.md). They are what a
[release](https://github.com/desmou/EZRecomp/releases) holds, with `recomplauncher.json` for
[RecompLauncher](https://recomplauncher.com). Choose Disc 0, and the launcher finds the other three
beside it ([Your discs](#your-discs)). The Windows launcher keeps itself up to date from the releases. The setup they run is
`scripts/prepare_windows.ps1` or `scripts/prepare_linux.sh`, which bring the build tools and run
`scripts/build_game.py`:

```sh
scripts\prepare_windows.cmd --game "D:\Discs\Enemy Zero (USA) (Disc 1).cue" --build-root "D:\Games\EnemyZero"
scripts/prepare_linux.sh --game "/path/to/Enemy Zero (USA) (Disc 1).cue" --build-root ~/Games/EnemyZero
```

## Building

You need CMake, Ninja, Python 3, a GCC or clang C++20 compiler (MinGW-w64 on Windows; not MSVC),
SDL 3 and zlib. Tell the build where your disc images are, in a file `local.mk` that git ignores:

```make
DISC = C:/path/to/Enemy Zero (USA) (Disc 0).cue
```

A fresh tree has no translated code, because that is made from your disc. The first build runs
everything in the interpreter; running it records the code that runs, and the next build has that
translated. Code that no run reached still runs, in the interpreter.

Without make (plain Windows), `tools/dev.py` does all of it, and then builds the toolkit's launcher
(your disc images, settings, controllers, Play):

```sh
python tools/dev.py --disc "C:/path/to/Enemy Zero (USA) (Disc 0).cue" prepare
python tools/dev.py launcher
```

or step by step:

```sh
python tools/dev.py build
python tools/dev.py record -- --headless --frames 10000 --movie games/enemyzero/movies/disc0_training.txt
python tools/dev.py build
python tools/dev.py check 10000 games/enemyzero/movies/disc0_training.txt
python tools/dev.py run
```

With make (Linux, macOS, MSYS2):

```sh
make                                          # build/enemyzero/enemyzero (interpreter only at first)
make record ARGS="--headless --frames 10000 --movie games/enemyzero/movies/disc0_training.txt"
make                                          # translate what was recorded, and rebuild
make check FRAMES=10000 MOVIE=games/enemyzero/movies/disc0_training.txt
make run                                      # play, in a window
```

`python tools/devsaves.py make` makes save states at the points the recordings reach (the training's
corridor, Laura's room, the screen asking for a disc, the titles), and `play NAME` starts the game from
one. Generated files go to `work/enemyzero/` (the block database, the translated C++, saves) and builds
to `build/enemyzero/`. Both are made from the game and are never committed.
[CONTRIBUTING.md](CONTRIBUTING.md) has the rules for changes, and `tools/audit.sh` checks the files for
what must not be in them.

## Layout

| Path | What |
| --- | --- |
| `games/enemyzero/` | `game.cfg` (the discs this is made from), `src/` (what the port has of its own: the discs, the 3D Control Pad, rumble, widescreen, and what has been found out about the game in `enemyzero.h`) and `movies/` (input recordings for recording code and for the checks) |
| `satrecomp/` | A copy of the toolkit, made by its `tools/sync-toolkit.sh`. Never changed here: changes go to a clone of the toolkit's repository and are copied in. `satrecomp/COMMIT` says which commit it is (THIRD_PARTY_NOTICES.md lists what is on top of satrecomp's own). |
| `docs/` | The discs, the controls, rumble, widescreen, smooth motion, the launcher, and the plan with what was found ([ENHANCEMENTS.md](docs/ENHANCEMENTS.md)) |
| `tools/dev.py` | The build steps for a system without make, `prepare` for a fresh tree, and `launcher` |
| `tools/devsaves.py` | Save states at the points the recordings reach, for trying a change there |
| `tools/audit.sh` | Checks that nothing from the game, and no personal path, is among the tracked files |
| `scripts/` | A player's setup: the build tools, then the build from the discs (`build_game.py`) |
| `release/` | This game's part of the launchers (`game.json`: its names, colours, pictures, discs and settings), `package.py`, which builds them, `update_tools.py`, which signs the update feed, the release checks, the notes and the update key's public half |
| `src/recomp-launcher/` | The shared launcher, which carries the sources and runs that setup, taken whole by `scripts/update_launcher.py` (`src/recomp-launcher.txt` records the commit). Never changed here. |
| `tests/` | The shared launcher's checks of this game |
| `recomplauncher.json` | What RecompLauncher needs to know to set the game up and start it |

## License

GPL-3.0-only (see [LICENSE](LICENSE)); third-party code is listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with, endorsed by or sponsored by Sega or WARP. *Enemy Zero* is © 1996,
1997 WARP, and *Sega Saturn* is a trademark of Sega. Developed with AI assistance (Claude).
