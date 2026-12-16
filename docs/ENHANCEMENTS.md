# Enhancements: the plan, and what was found

Part of [Enemy Zero Recomp](../README.md). The plan for the port, step by step, as
[Shining the Holy Ark Recomp](https://github.com/desmou/STHARecomp) and
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) were made. Each step says what was found about the
game, what was made and how it was checked. The table says where each step is.

| Step | What | State |
| --- | --- | --- |
| 1 | Scaffold: the repository, the toolkit clone, `play.cmd` | Done |
| 2 | Boot and translate: every scene on translated code | Under way |
| 3 | Four discs | Not started |
| 4 | Controls (and the 3D Control Pad) | Not started |
| 5 | Features | Not started |
| 6 | Launchers | Not started |
| 7 | RecompLauncher and packaging | Not started |
| 8 | Verify and document | Not started |

States: Not started, Under way, Done, Stopped (with the reason, and the question for the maintainer).

## For every step

- **Off is the Saturn.** Each feature is optional. With it off the game runs exactly as it did, and
  `python tools/dev.py check` passes for every recording in `games/enemyzero/movies/`: translated code and
  interpreter alike, two runs alike.
- **What is found out about the game** (addresses of its routines and of what it keeps in memory, what each is
  for) goes in `games/enemyzero/src/enemyzero.h`; the code in `games/enemyzero/src/`, one file per feature,
  registered from `game.cpp`. A routine of the game is changed or watched by a lift (`lift.h`: its address,
  size and hash, so that a disc that is not this one leaves it alone).
- **The toolkit** is changed only in its own clone (beside this repository, branch `ez`), committed there, and
  copied in with `satrecomp/tools/sync-toolkit.sh`: never in `satrecomp/` here. Each such change is listed in
  `THIRD_PARTY_NOTICES.md`. Before a change to shared code is kept, Mega Man 8 Recomp and Shining the Holy Ark
  Recomp are built against the clone and their checks run on their recordings.
- **Tests** run with no window and no sound (`--headless`, `SDL_AUDIODRIVER=dummy`,
  `SATRECOMP_WINDOW_HIDDEN=1`), from the recordings in `games/enemyzero/movies/` or save states made from them,
  and are judged by what they print and by pictures (`--shot-every N:PREFIX`, contact sheets).
- **Nothing from the game** is committed: no pictures, sound, save states or block lists (`tools/audit.sh`).

## Step 1: scaffold

### Made

- `EZRecomp\EZRecomp`: this repository, with Shining the Holy Ark Recomp's public layout (`tools/`, `scripts/`,
  `launcher/`, `recomplauncher.json`, CI, `CONTRIBUTING.md`, `THIRD_PARTY_NOTICES.md`) and every game-specific
  value renamed: game id `enemyzero`, app id `io.github.desmou.ezrecomp`, environment prefix `EZ_`, the
  release files' names, the data folders, the disc's product number `MK-81076`. `games/enemyzero/game.cfg`
  has the header's values (`MK-81076`, `V1.001`). The disc's path is in `local.mk`, which git ignores.
- `EZRecomp\satrecomp`: the toolkit clone, cloned from Shining the Holy Ark's clone with
  `core.autocrlf=false`; `origin` is upstream (tmcleroy/satrecomp), `sthaclone` the clone it came from.
  Branch `ez` starts at `stha`'s head (`9cfdf83`).
- `EZRecomp\play.cmd`, as Shining the Holy Ark's.

### Deep Fear's toolkit work

Deep Fear's port needs the same two toolkit features as this one (multi-disc games and the 3D Control Pad).
On 2026-12-16 its branch `df` had a PAL Saturn (`e1d14f2`) and more of the CD drive's selector (`b541f33`),
but neither multi-disc games nor the 3D pad. So `ez` starts from `stha`, and this port builds both, in commits
of their own that hold nothing of Enemy Zero's, so that Deep Fear can take them. They are listed here as they
are made.

### What upstream has added since `stha`

Fourteen commits on upstream's `main` that `stha` does not have: online play with rollback and its launcher
page and match menu; save states from a gamepad button; a Quit to launcher key; the mouse pointer hidden while
still; shaders always drawn; and five syncs of recomp-common's launcher look (tiles, the top bar's tab,
scrolling text, messages from the developer, a launcher window at once). None of it is needed by this game:
it is single-player, and the launcher look follows the sibling ports, which are on `stha`. None was taken.

## Step 2: boot and translate

### Found so far

- The toolkit runs the game as it is, with no change: from disc 0, the WARP logo, the TrueMotion logo, the
  opening movie and the title (OPENING, TRAINING, WARPSTAFF, START) all play, the movies through the game's own
  TrueMotion decoder and the toolkit's CD drive. SGL's file library (GFS_SGL 2.12) and its streaming
  (STM_SGL 2.11) work on the drive as SBL's do.
- START on disc 0 shows "Insert disc 1 to begin game" and waits for the disc to be changed.
- Disc 1 boots by itself to a title of its own (NEW GAME, LOAD), then a level (NORMAL, EASY, BEGINNER), and
  the game begins: a movie, then Laura's room. Disc 0 is not needed to play.
