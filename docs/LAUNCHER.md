# The launchers, for Windows and Linux

Part of [Enemy Zero Recomp](../README.md).

One program, `Enemy-Zero-Recomp-Windows-x64.exe` on Windows and `enemy-zero-recomp` on Linux, that carries this
repository's sources, has the game built from your own discs on your PC, and starts it. Nothing of the game is in it.
Since v0.1.2 it is the launcher the maintainer's recomps share, desmou/recomp-launcher (version 2, GPL-3.0-only;
[`src/recomp-launcher.txt`](../src/recomp-launcher.txt) records the commit), taken whole into `src/recomp-launcher` by
`scripts/update_launcher.py` and never edited here. What is this port's is [`release/game.json`](../release/game.json):
its names, colours, the title ENEMY over ZERO, the sidebar's corner and stripes, the sonar scope over the night grid on
the Home page, the icon, the table of the Saturn's buttons on Controls (with what each does in Enemy Zero), the four
discs and what the launcher says about them. The Saturn's part (how a Saturn game is built, started and set) is the
shared launcher's `consoles/saturn.json`.

## Building it

```sh
python release/package.py --fetch-windows-tools
```

builds from the committed files (it stops while a tracked file has changes) and writes
`dist/<version>-<sixteen digits>/`: `Enemy-Zero-Recomp-Windows-x64.exe`, `Enemy-Zero-Recomp-v<version>-Windows-x64.zip`
(the same program with `recomplauncher.json`, for RecompLauncher), `Enemy-Zero-Recomp-v<version>-Linux-x64.tar.gz` (the
folder `Enemy-Zero-Recomp/` with the Linux program, `recomplauncher.json`, the Read me, the changelog, the notes and the
notices) and `SHA256SUMS`. `--fetch-windows-tools` downloads the pinned LLVM-MinGW and WinSparkle the first time; the
Linux program is cross-compiled with the same clang against the Linux build-tool pack. `python release/package.py
--help` lists the rest. What each program carries is the files the profile names (`carried`: `scripts/`, `games/`,
`satrecomp/` but its Android part, `docs/`, `tools/dev.py`, `VERSION` and the documents), as Git keeps them; never a
disc image, a save, an archive or a program, nor a file over 2 MiB. `python release/package.py --check` checks without
building, and `python release/check_release.py dist/<folder>` checks a release folder as RecompLauncher would pick from
it.

Then `python release/update_tools.py sign dist/<folder>` signs the update feed, with the private half of this
project's key (kept outside the repository: `EZ_UPDATE_KEY` names it, or
`%USERPROFILE%\.config\enemy-zero-recomp\update-signing.key`).

## What a player does

1. Starts the program, and chooses **Choose disc…**: the image of Disc 0 of their four Enemy Zero (USA) Saturn discs,
   its `.cue` file with the `.bin` files beside it, or an `.iso`. The launcher finds the other three beside it, in the
   same folder, in the folders inside it or in the folders beside it ([DISCS.md](DISCS.md)).
2. A downloaded launcher asks where it is to live: installed for this Windows user (with a Start menu shortcut), or
   portable (everything in a `Data` folder beside it).
3. Waits while the game is built: about six minutes on a fast PC once the build tools are there, most of it the game
   playing its input recordings to find its code (`scripts/build_game.py`).
4. Clicks **Play**.

Any of the four discs works, and choosing another later keeps the build. The disc chosen is the one in the drive when
Play starts the game: Disc 0 starts with the opening and the training, Disc 1 at its title (NEW GAME, LOAD), and Disc 2
or Disc 3 at theirs, to go on with a saved game. Once the game is built, the line at the bottom of the window says so,
and names the first disc not found. The Build & updates page lists the four discs and where each was found (chosen,
beside it, or added by hand); **Add disc…** picks one kept somewhere else, and **Forget added** forgets those. The
launcher keeps the disc chosen and those added by hand in `launcher.ini`. The game asks for a missing disc when it needs
it.

The first build needs the internet: for the build tools (one pinned pack, about 200 MB, checked against its SHA-256;
a copy of the same version another recomp project put on the PC is used instead), and for the sources of two small
libraries the toolkit's build fetches. About 1 GB of disk is used, most of it the tools. The disc images are only ever
read, and are needed every time the game is played.

## Where things are kept

| | Installed (Windows) | Portable | Linux, installed |
| --- | --- | --- | --- |
| The launcher | `%LOCALAPPDATA%\Programs\Enemy Zero Recomp\<build>\Enemy Zero Recomp.exe` | the program's folder | `~/.local/bin/enemy-zero-recomp` |
| Your files: `launcher.ini` (the discs, the window), `settings.ini` (the game's settings), `saves/` | `%APPDATA%\Enemy Zero Recomp` | `Data` beside the program | `~/.local/share/enemy-zero-recomp` |
| What can be made again: `Installations/<16 digits>/MK-81076/` (the build), `Tools/`, `Source/`, `logs/` | `%LOCALAPPDATA%\Enemy Zero Recomp` | `Data` | the same as your files |

An installed launcher records its folder and version under `HKCU\Software\Enemy Zero Recomp`; it has no entry in
Windows' list of installed apps, and is removed by deleting its three folders and the Start menu shortcut (back up
`saves` first). The digits under `Installations` name what a build is made from (the setup scripts, the game's
sources, the toolkit, the recordings, `VERSION`): a launcher made from other sources builds the game again, keeps the
previous build, and removes older ones.

A launcher before v0.1.2 kept everything in `%LOCALAPPDATA%\Enemy Zero Recomp` (Linux: `~/.local/share/Enemy Zero
Recomp`), with the installed launcher alone in `%LOCALAPPDATA%\Programs\Enemy Zero Recomp`. The first start of v0.1.2
moves your files to their new place, leaves a link where the `saves` folder was, writes every step to
`logs\moved.log`, and says once where they went. Its Options page's widescreen moves into the game's `settings.ini`,
and its full screen choice becomes Window mode; the discs it kept are read as they are.

## On Linux

The `Enemy-Zero-Recomp-v<version>-Linux-x64.tar.gz` file holds the folder `Enemy-Zero-Recomp/`. Unpack it and start
`enemy-zero-recomp` in it: the first time, it asks where it is to live. **Install** copies it to
`~/.local/bin/enemy-zero-recomp`, with an entry in your applications menu, and keeps its files in
`~/.local/share/enemy-zero-recomp`; **Keep it here** puts everything beside the program. `enemy-zero-recomp help`
lists what it does from a terminal (`setup`, `play`, `verify`, `folders`, ...).

It runs on any 64-bit x86 Linux with glibc 2.35 or newer: Ubuntu 22.04 and later, Fedora 36 and later, Debian 12,
Arch, SteamOS 3 (in desktop mode on a Steam Deck). SDL opens X11 or Wayland, and the sound system, itself. The setup
(`scripts/prepare_linux.sh`) needs the internet the first time, for the Linux build-tool pack: about 830 MB to download
and 2.6 GB unpacked, with its own compiler and system root, so nothing from your distribution is needed but `curl` or
`wget` and something to unpack it. A copy of the same pack another recomp project put on the PC is used instead.

## The pages

- **Home**: Choose disc…, Build game or Play, whichever is next, and how far a build is.
- **Controls**: Controller (Automatic, Saturn pad, 3D Control Pad), Rumble (Off, Low, Medium, High), Run-ahead (Off,
  1 frame, 2 frames), Touch controls (Automatic, On, Off), and what each Saturn button is on a keyboard and on a
  gamepad, and what it does in Enemy Zero ([CONTROLS.md](CONTROLS.md)).
- **Display**: Window mode (Windowed, Fullscreen, Borderless), Window size (2x to 6x), Scaling mode (Fit, Whole
  pixels, Stretch), Frame rate (Original, 60 or 120 fps: [SMOOTH_MOTION.md](SMOOTH_MOTION.md)), Aspect ratio
  (Original (4:3), Widescreen (16:9, experimental) or Square pixels: [WIDESCREEN.md](WIDESCREEN.md)), VSync, Zoom
  ([WIDESCREEN.md](WIDESCREEN.md#zoom)), CRT output (Off, TV, Arcade monitor) and CRT screen (Auto, Main, Second,
  Third, Fourth).
- **Graphics**: Scaling filter (Sharp, Smooth, or one of RetroArch's shaders: CRT Geom, CRT Lottes, CRT Royale, CRT
  Guest, CRT Light, four kinds of scanlines, xBRZ, ScaleFX, Your own) and Mesh as transparency.
- **Interface**: FPS counter.
- **Build & updates**: Build again, Set up from disc…, Choose installation folder…, the log, the Read me, the version,
  the four discs with Add disc… and Forget added, and on Windows Check for Updates… and Check for launcher updates
  automatically.

Every setting is kept in the game's own `settings.ini`, so the launcher, the game's menu (Esc while playing) and
RecompLauncher show and change the same choice. Window mode is there too (an earlier launcher kept it in
`launcher.ini`); F11 and Alt+Enter switch it while playing, and keep it. Window size, CRT output and CRT screen take
effect when the game next starts. The keys and gamepads are set in the game's own menu.

## Settings in three places

Every setting a player can change is in three places, under the same name, choices and default: the game's menu, this
launcher and RecompLauncher (the shared launcher's `docs/RULES.md` and `docs/SETTINGS.md`), all three reading and
writing the same key of `settings.ini`. The menu's tabs are the standard's: the Saturn runtime gives each setting its
tab, name and choices (`satrecomp/port/settings_standard.cpp`), and the shared launcher's `consoles/saturn.json`
offers the same.

Window size's choices are written 2x to 6x, not 2× to 6×, in all three places: the menu's dot font has no ×, and
the standard (`docs/SETTINGS.md`) writes x then, alike in all three.

A `settings.ini` from an earlier version is read into today's keys once, by the launcher (the profile's `moves`) and
by the game as it starts: Scaling's Whole pixels and Picture shape's whole window become Scaling mode, Scaling's
Smooth and the Shader become Scaling filter, Picture shape's square pixels become Aspect ratio's Square pixels, and
Full screen as borderless becomes Window mode's Borderless. `launcher.ini`'s `fullscreen` line becomes Window mode.

## Updates

The Windows launcher updates itself through [WinSparkle](https://github.com/vslavik/winsparkle) 0.9.4. Each release
carries an update feed, `appcast.xml`, signed with this project's own Ed25519 key; the launcher checks the feed and the
program it names with the public half, [`release/update-public-key.txt`](../release/update-public-key.txt), built into
it. The launchers from v0.1.0 on take an update the same way (the new program is started with `--apply-update` and
takes the old one's place). A launcher RecompLauncher manages leaves its updates to RecompLauncher. On Linux,
download the new tarball and start the program in it: it offers to update the installed one.

## For RecompLauncher, and for scripts

```text
--prepare-content --disc=DISC [--disc=DISC ...]
--play [--disc=DISC ...] [--windowed|--fullscreen|--borderless] [--window-size=2x|3x|4x|5x|6x]
       [--scaling-mode=fit|whole|stretch] [--smooth-motion=off|60|120] [--aspect=4:3|16:9|square] [--vsync=off|on]
       [--zoom=off|on] [--crt-output=off|tv|arcade] [--crt-screen=auto|main|second|third|fourth]
       [--controller=automatic|saturn|3d] [--rumble=off|low|medium|high] [--run-ahead=off|1|2]
       [--touch-controls=automatic|on|off]
       [--scaling-filter=sharp|smooth|crt-geom|crt-lottes|crt-royale|crt-guest|crt-light|scanlines-light|scanlines-strong|scanlines-ossc|scanlines-dark|xbrz|scalefx|your-own]
       [--mesh=off|on] [--fps-counter=off|on]
--verify [--disc=DISC ...]
```

`--disc` is given once for each disc: the first is the one chosen (`--game=DISC` too), and an empty one, a disc
RecompLauncher was not given, is passed over. `--prepare-content` builds with no window and prints `progress <0..1>
<text>` lines. `--play` starts the game and waits for it; the discs given are for that start alone. A setting given
to `--play` is written to the game's `settings.ini` (the window for that start alone; the word `menu`
RecompLauncher's earlier profile passed leaves it as it is). `--verify` runs the built game's first 600 frames with
no window. With `RECOMPLAUNCHER=1` or `RECOMPLAUNCHER_DATA` set, the folder RecompLauncher names takes the place of
both of yours.

[`recomplauncher.json`](../recomplauncher.json) tells [RecompLauncher](https://recomplauncher.com) all of this: what
to ask the player for (Disc 0, and Discs 1 to 3 if they have them, each checked by a file only that disc has), the
setup step, how to start the game, where saves, settings and logs are, and its settings (window, aspect ratio,
scaling, VSync), each of the game's with In-game setting first. It has no `dumps` entries (the discs' records for
RecompLauncher's verified badge) yet: those are to be Redump's records of the data tracks, checked against Redump
itself. Its `prepare.done` names the folder a build is made in: `python release/package.py --write-manifest`
rewrites it when what a build is made from changes, and the packager refuses to package while it is behind. The game
is not in RecompLauncher's catalog yet; [`release/launcher-catalogs.json`](../release/launcher-catalogs.json) records
the patterns to ask for.

## Checks

`python -B -m unittest discover -s tests -p "test_*.py"` runs the shared launcher's checks of this game
(`tests/test_shared_launcher.py`): the copy of the launcher, the profile, `recomplauncher.json`, what the packages
carry, the release check and the update feed. The shared launcher's own tests (in its repository) build both
launchers for a made-up Saturn game of two discs and draw their pages.

## Not there yet

- The Windows program is not signed (Windows SmartScreen may warn about it).
- A `.chd` image is refused by the setup's disc check, though the game itself reads one.
- The game program is not a Unicode program, so Windows gives it its paths in the PC's code page for such programs.
  Accented letters in a folder's name are fine on a Western PC. With letters that code page lacks, a disc image is
  given to the game by its folder's short name, where the drive keeps short names, and refused with a message where
  it does not.
- No entry in Windows' list of installed apps: an installed launcher is removed by hand (above).
