# The launchers, for Windows and Linux

Part of [Enemy Zero Recomp](../README.md).

One program, `Enemy-Zero-Recomp-Windows-x64.exe` on Windows and
`Enemy-Zero-Recomp-Linux-x64` on Linux, that carries this repository's sources, has the game
built from your own disc on your PC, and starts it. Nothing of the game is in it. It is
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp)'s launcher, by the same maintainer, with that
game's own options taken out (its other discs, movies, voices and smooth motion); that one's
window and packaging code came from [Command Mission Recomp](https://github.com/desmou/MMXCMRecomp)'s.
The Linux one has the same window, pages and files; what is its own is in [On Linux](#on-linux).

## Building it

With the build tools on the search path (clang++ of an LLVM-MinGW toolchain with its windres, and
zlib; the `cmake-clang-v1` pack's `env` script sets all of it):

```sh
python launcher/package.py
```

writes `dist/<version>-<sixteen digits>/Enemy-Zero-Recomp-Windows-x64.exe`, about 6 MB (half of
it the updater, WinSparkle: [Updates](#updates)), and beside it
`Enemy-Zero-Recomp-v<version>-Windows-x64.zip`: the same program with `recomplauncher.json`, for
RecompLauncher (below). It also writes `Enemy-Zero-Recomp-v<version>-Linux-x64.tar.gz`: the Linux
program, about 7 MB, with `recomplauncher.json` and `THIRD-PARTY-LICENSES.txt`. The same clang makes it
(clang is a cross-compiler for Linux as it is), with the system root, SDL 3 and zlib of the Linux
build-tool pack, which `package.py` downloads once (about 830 MB, pinned by its SHA-256) and unpacks only
those parts of; Dear ImGui and the Inter typeface come pinned too, as the toolkit's launcher pins them.
`EZ_UPDATE_TOOLS` names the folder these downloads are kept in (another recomp project's, say, to
download them once for both). `--system windows` or `--system linux` builds one of them. What goes
into each is the files git tracks here that a player's build or the Read me button needs
(`launcher/package.py` lists them, and refuses the file types of disc images, saves and programs);
`python launcher/package.py --check` says how many without building.

## What a player does

1. Starts the program, and chooses where it lives: **Install** (for this Windows user, with a Start
   menu shortcut) or **Keep it in this folder** (portable: a `Data` folder beside the program). A
   program with a `Data` folder beside it already is portable and does not ask.
2. Clicks **Choose disc…** and picks the image of Disc 0 of their four Enemy Zero (USA) Saturn
   discs: its `.cue` file with the `.bin` files beside it, or an `.iso`. The launcher finds the other
   three beside it, in the same folder or in the folders beside it ([DISCS.md](DISCS.md)). Any of the
   four works, and the window says so: the disc chosen is the one the game starts from.
3. Waits while the game is built: about six minutes on a fast PC, most of it the game playing its
   input recording to find its code (`scripts/build_game.py`). The window shows how far it is.
4. Clicks **Play**.

The first build needs the internet: for the build tools (one pinned pack, about 200 MB, checked
against its SHA-256; a copy of the same version that another recomp project already put on the PC is
used instead), and for the sources of two small libraries the toolkit's build fetches, each pinned
the same way. About 1 GB of disk is used, most of it the tools.

The disc images are only ever read, and are needed every time the game is played.

## Where things are kept

Everything is in one folder: `Data` beside the program when it is portable, and
`%LOCALAPPDATA%\Enemy Zero Recomp` when it is installed. The installed program itself is
`%LOCALAPPDATA%\Programs\Enemy Zero Recomp\Enemy Zero Recomp.exe`, and the Start
menu shortcut is `Enemy Zero Recomp`. Neither needs administrator rights, and nothing goes in
the registry. To remove an installed launcher, delete those two folders and the shortcut (back up
`saves` first). The folder, named `Data` below for both:

| Path | What |
| --- | --- |
| `Data/Source/<16 digits>/` | The sources, unpacked from the program |
| `Data/Tools/` | The build tools, if the PC had none to share |
| `Data/Installations/<16 digits>/MK-81076/` | What is built from the disc: `native/enemyzero.exe`, and `ready` once it has been built and started |
| `Data/launcher.ini` | The disc chosen, the other discs chosen by hand, and the Options page's choices |
| `Data/settings.ini`, `Data/saves/` | The game's own settings, and its saves |
| `Data/logs/` | `setup.log` and `play.log` |
| `Data/Updater/` | The updater's files, once it is on ([Updates](#updates)) |

The digits under `Installations` name what a build is made from (the game's sources, the toolkit,
the recording, the build scripts). A launcher made from other sources builds the game again and
then removes the older build.

## On Linux

The `Enemy-Zero-Recomp-v<version>-Linux-x64.tar.gz` file holds the program. Unpack it into a
folder of your own and start `Enemy-Zero-Recomp-Linux-x64`. The first time, it asks where it
is to live, as the Windows one does: **Install** copies it to `~/.local/bin/enemy-zero-recomp`,
with an entry in your applications menu (`~/.local/share/applications/enemy-zero-recomp.desktop`
and its icon), and keeps its `Data` folder in `~/.local/share/Enemy Zero Recomp`; **Keep it in
this folder** puts `Data` beside the program. Then **Choose disc…**, as on Windows; you can also drop
the disc image on the window, or start the program with its path.

It runs on any 64-bit x86 Linux with glibc 2.35 or newer: Ubuntu 22.04 and later, Fedora 36 and later,
Debian 12, Arch, SteamOS 3 (in desktop mode on a Steam Deck). It needs no packages of its own. SDL opens
X11 or Wayland, and the sound system, itself. Choose disc… uses the desktop's own file chooser (through
xdg-desktop-portal, or zenity where that is missing); with neither, drop the disc on the window.

The setup (`scripts/prepare_linux.sh`) needs the internet the first time, for the Linux build-tool
pack: about 830 MB to download and 2.6 GB unpacked, with its own compiler and system root, so nothing
from your distribution is needed but `curl` or `wget` and `unzip`, `bsdtar` or `python3` to unpack it.
A copy of the same pack that another recomp project put in `~/.local/share/retcomm/toolchains/` is
used instead. The game it builds is `Data/Installations/<16 digits>/MK-81076/native/enemyzero`.

The Linux launcher has no updater: the Build page has **Releases page** in place of the update
buttons.

## The pages

- **Home**: Choose disc…, Build game or Play, whichever is next, and how far a build is. Before a
  disc is chosen, the line at the bottom asks for Disc 0 and says where the others are looked for.
  Once the game is built, it says where Play starts from the disc chosen (Disc 0: the opening and the
  training; Disc 1: its title; Disc 2 or 3: its title, for a saved game), and names any disc not found
  (`launcher/Discs.h`, the same text in both launchers).
- **Options**: widescreen (marked experimental: [WIDESCREEN.md](WIDESCREEN.md)) and starting in full
  screen. They are used the next time the game starts. The rest of the
  options (the picture, the sound, run-ahead, the keys and gamepads) are in the port's own menu, which
  Esc opens while playing.
- **Controls**: what each Saturn button is on a keyboard and on a gamepad.
- **Build**: Build again, Choose another disc…, the log, the Data folder, the Read me, and the
  version; on Windows the update buttons too ([Updates](#updates)), and on Linux **Releases page**. Under them, the disc chosen and an **Other discs** line: which of
  the game's other discs were found beside it, which were chosen by hand and which are missing, with
  **Choose by hand…** to pick one kept somewhere else ([DISCS.md](DISCS.md)).

## Updates

The Windows launcher updates itself through [WinSparkle](https://github.com/vslavik/winsparkle) 0.9.4
(pinned by its SHA-256), as Mega Man 8 Recomp's does. Once a day, and when Check for updates is
clicked, it reads `appcast.xml` from the newest release; when that names a newer version, WinSparkle
shows its notes and, if the player agrees, downloads the new launcher and checks its Ed25519
signature against the public key the launcher was built with (`launcher/update-key.pub`). Only then
does the new launcher wait for the old one to close, take its place (installed or portable, wherever
it is), and start. The `Data` folder is kept, and the game is built again from the discs the next
time, as for any new version. The check runs in a process of its own, so a slow connection never
holds up Play.

There are no updates under RecompLauncher, which installs every release itself: `--install`,
`--check-release` and `--apply-update` refuse to run there, and the Build page says RecompLauncher
keeps the game up to date. A launcher built without `launcher/update-key.pub` has no updates either,
and the Linux launcher has none (its Build page has **Releases page**).

Making a release with updates, after packaging:

```sh
python launcher/appcast.py keygen PATH/ez-update.key   # once: the key (its public half: launcher/update-key.pub)
python launcher/appcast.py feed dist/<version>-<digits> PATH/ez-update.key
```

and upload `appcast.xml` with the release. The private key stays out of this repository (`keygen`
refuses a path inside it; `.gitignore` and `tools/audit.sh` refuse `*.key`). Whoever has it can sign
an update that every launcher installs, and a lost key means a launcher that can only be updated by
downloading it again.

## For RecompLauncher, and for scripts

```text
--install
--prepare-content [--disc=DISC ...] [--rebuild]
--play [--disc=DISC ...] [--fullscreen|--windowed] [--aspect=16:9|4:3] [--scaling=menu|sharp|whole|smooth] [--vsync=off|on]
       [--smooth-motion=menu|off|60|120]
```

`--install` installs the program for this Windows user (on Linux, for this user as Install does), with no
window, and prints where. `--disc` is given once for each disc, Disc 0 first: the first is built from and
is in the drive when the game starts, and the others go with it (`--game=DISC` gives one disc, and the
others are looked for beside it). `--prepare-content` builds with no window and prints `progress <0..1>
<text>` lines; a first disc that is not the right one gets `wrong-input disc1 <reason>` and exit code 2.
`--play` starts the game and waits for it; `--scaling`, `--vsync` and `--smooth-motion` are for that start alone (the game's own settings are
left as they are when they are not given). With `RECOMPLAUNCHER=1` or `RECOMPLAUNCHER_DATA` set, the
folder RecompLauncher names takes the place of `Data`.

[`recomplauncher.json`](../recomplauncher.json), at the top of this repository, tells
[RecompLauncher](https://recomplauncher.com) all of this: what to ask the player for (the four discs,
`disc1` to `disc4`, each checked by a file only that disc has), the setup step, how to start the game,
where saves, settings and logs are, and the options it shows (window, aspect ratio, scaling, VSync).
`launcher/package.py` refuses a `recomplauncher.json` whose disc lines do not match `game.cfg`'s discs. It has no `dumps` entries (the discs' records for RecompLauncher's verified badge)
yet: those are to be Redump's records of the data tracks, checked against Redump itself. It reaches players
only in the release zip and the Linux tarball. Its `start` and `prepare` name both programs, and each
system runs its own. Its `prepare.done` names the folder a build is made in, which changes whenever what
a build is made from does: `launcher/package.py` refuses to package while the file is behind, and says
what to write. To try it, unpack the zip into a folder and add that folder in RecompLauncher under
Settings → Developers → Developer tools → Add a build.

The game is not in RecompLauncher's catalog. Its release files are named as Mega Man 8 Recomp's are,
whose catalog entry picks them by these patterns: `Enemy-Zero-Recomp-Windows-x64.exe` for
Windows and `Enemy-Zero-Recomp-*-Linux-x64.tar.gz` for Linux. `launcher/release_check.py`
checks that RecompLauncher would pick exactly one right file for each system by those patterns and by the
file names alone; `package.py` runs it on every folder it makes, and CI on the Linux build. It carries a
port of RecompLauncher's rules at a pinned commit, and `--self-test` runs them on known cases.

Starting the program with the path of a disc image (or dropping the image on it) opens the window
and sets the game up from that disc.

## Trying it without a window

```text
--screenshot PREFIX [PERCENT] [building]    each page as PREFIX-<page>.png
--selftest PREFIX DISC                      a whole setup, as a click on Choose disc… starts it
```

Neither shows a window. `EZ_DATA` names another folder than `Data` for a test, and
`EZ_TOOL_CACHE` another place for the tools.

## Not there yet

- Nobody has played through either launcher yet. Both setups have run with no window, from the
  release's own files: the Windows program's `--selftest` from Disc 0 (Disc 1 found beside it, the
  build tools found in the shared cache: under 4 minutes), and the Linux program's
  `--prepare-content` with the four discs on Ubuntu 22.04 under WSL (the build tools downloaded: about
  5 minutes). Each played both recordings, built the game with its code translated, and ran it for
  600 frames: "100.00% of the game's code translated, 0 blocks interpreted". The screen asking for
  another disc, which neither recording reaches, runs in the interpreter. The game the Linux setup
  built and the one the Windows setup built give the same frames, to the byte, over the change from
  Disc 0 to Disc 1.
- The Windows program is not signed (Windows SmartScreen may warn about it), and no update has been
  made and installed yet: the first is the release after 0.1.0 ([Updates](#updates)).
- A `.chd` image is refused by the setup's disc check, though the game itself reads one.
- The game program is not a Unicode program, so Windows gives it its paths in the PC's code page for
  such programs. Accented letters in the launcher's folder or the discs' are fine on a Western PC. With
  letters that code page lacks, a disc image is given to the game by its folder's short name, where the
  drive keeps short names, and refused with a message where it does not; a launcher folder with such
  letters is refused by the setup, with a message that says to move it.
- No entry in Windows' list of installed apps: an installed launcher is removed by hand (above).
- The setup's `prepare_windows.ps1` shows no progress while the tools download.
