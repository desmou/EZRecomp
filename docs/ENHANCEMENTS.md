# Enhancements: the plan, and what was found

Part of [Enemy Zero Recomp](../README.md). The plan for the port, step by step, as
[Shining the Holy Ark Recomp](https://github.com/desmou/STHARecomp) and
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) were made. Each step says what was found about the
game, what was made and how it was checked. The table says where each step is.

| Step | What | State |
| --- | --- | --- |
| 1 | Scaffold: the repository, the toolkit clone, `play.cmd` | Done |
| 2 | Boot and translate: every scene on translated code | Under way: the setup's two recordings run entirely on translated code; later scenes to come |
| 3 | Four discs | Done, but for the ends of Disc 1 and Disc 2 (not yet reached) |
| 4 | Controls (and the 3D Control Pad) | Done: the 3D Control Pad in the toolkit, the Controls tables; a real pad not yet tried ([Step 4](#step-4-controls)) |
| 5 | Features | Not started |
| 6 | Launchers | Done: updates on with a new key, artwork drawn in code; not yet played through ([Step 6](#step-6-launchers)) |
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
- 0.BIN, the program, is the same on all four discs, and so are the rooms, models and sounds: only the movies
  differ. What a disc does is judged from the number in its header, which the game keeps at `0x06097716`
  beside its mode (`0x06097714`, the main loop's dispatch at `0x060301C4`: 6 the title, 2 the backup check).
- The 3D part plays on translated code too: the training (disc 0's title, TRAINING) has a level card, then a
  wireframe maze with a turning map at the bottom left, in which Laura walks, turns, runs, sidesteps, looks up
  and draws and fires the gun.

### Made

- Three recordings in `games/enemyzero/movies/`, button presses only:
  - `disc1_new_game.txt` (Disc 1, 10600 frames): NEW GAME, NORMAL, the opening movie, and Laura's room:
    walking, turning, the item list, examining. A setup recording.
  - `disc0_training.txt` (Disc 0, 10000 frames): TRAINING, level 1, and the maze: walking, turning, the gun
    drawn and fired, sidestepping, running, looking up. A setup recording: the 3D part's code, which Disc 1's
    start does not reach.
  - `disc0_to_disc1.txt` (Disc 0 with the other discs, 5000 frames): NEW GAME, the ATTENTION screen, the port
    putting Disc 1 in, the CD player and Disc 1's title. A check recording.
- The setup plays each setup recording on its own disc (`scripts/build_game.py`, `tools/dev.py`: `RECORDINGS`
  lists the disc of each). A recording whose disc is missing is left out: the code only it reaches is then
  left to the interpreter, which runs it more slowly, and the setup says so.
- A fix in the toolkit (`441fc83`): a write to the other CPU's SINIT or MINIT in a branch's delay slot asks
  for the other CPU's turn, and the translated code had lost that request where the interpreter kept it.
  Enemy Zero's master does this, and `disc1_new_game`'s check parted at frame 4350 by one register of the
  slave's.

### Checked

- `--stats` over the two setup recordings: `interpreted 0` on both (373 million and 368 million block runs).
  6942 blocks are recorded by the setup.
- `python tools/dev.py check` passes on all three recordings: interpreter and translated code alike, two runs
  alike.
- Mega Man 8 Recomp (`title_and_menu`, `opening_stage`) and Shining the Holy Ark Recomp (`title_and_opening`)
  pass their checks against the clone with the fix, and their frame hashes are the same bytes as before it.

### Still to do

- The later scenes GOAL.md lists (VPS, an enemy killed, Laura hurt and killed, GAMEOVER.AVI, the network and
  crew databases, a voice-recorder save read back, the ending), each with a recording. They are far into the
  game: they come with the features that need them (step 5).
- `tools/devsaves.py`, as Mega Man 8 Recomp's.

## Step 3: the four discs

All of it is in [DISCS.md](DISCS.md). In short:

### Made

- In the toolkit, in commits of their own with nothing of Enemy Zero's in them, for Deep Fear too:
  - `af136be`: the drive's tray. Opening and closing it as a Saturn's drive does (status 0x06 while it is
    open, DCHG raised), the BIOS's CD player (SYS_EXECDMP, which games call on DCHG), a disc read anew when it
    is put in, and save states that keep which disc is in.
  - `3462286`: `--disc` once for each disc, game.cfg's `discs` (their names), the menu's **Game › Change
    disc** page with a **Put in Disc N** row for each disc given, `Game::wantedDisc` (a game's hook that says
    which disc it asks for, which the port then puts in once), and a message on screen when the game asks for
    a disc the port was not given.
  - `e6f5295`: the toolkit's own launcher gives a game the other discs found beside the one chosen.
  - `cc91ea9`: `check.sh` gives every run the game's other discs, for a recording that changes discs.
- `games/enemyzero/src/discs.cpp`: which disc the game asks for. The ATTENTION screen (the title's step 35 or
  36) has been up for 2.5 seconds, and the disc is Disc 1 after Disc 0, or else the one the story's count of
  events (`0x0607CF90`) belongs to: 0 Disc 1, 180 Disc 2, 289 Disc 3, the values the title checks before it
  goes on (`0x0600EDB8`).
- The launchers: Choose disc… takes any of the four and finds the others in its folder, the folders in it and
  the folders beside it. The Build page has an **Other discs** line that says which were found, which were
  chosen by hand and which are missing, and **Choose by hand…** to pick one from anywhere (kept in
  `launcher.ini`). `--play` and `--prepare-content` take `--disc` once for each disc, for RecompLauncher.
- `recomplauncher.json`: four inputs of the role `disc`, `disc1` to `disc4`, each checked by a file only that
  disc has (`OPEN1.AVI`, `LAURAS.AVI`, `GOBRIDGE.AVI`, `END.AVI`, each in its disc's top folder alone), and
  given to both steps as `--disc=`. `launcher/package.py` refuses a file whose disc lines do not match
  `game.cfg`.

### Checked

- NEW GAME on Disc 0: the ATTENTION screen, Disc 1 put in at frame 3644, the CD player, Disc 1's title
  (`disc0_to_disc1.txt`, checked by `dev.py check`).
- NEW GAME on Disc 2 with no save: "This is disc 2. Insert disc 1 to begin.", and the port puts Disc 1 in.
- A save state made after the change, loaded in a port started with Disc 0 first: Disc 1's title, and NEW
  GAME plays Disc 1's own movie.
- The missing disc: with Disc 1 not given, the message on screen and in the log.
- The launchers' Build page drawn with all discs beside the chosen one, and with one chosen by hand and two
  missing; both launchers built.

### Not yet seen

- The ends of Disc 1 and Disc 2: the same screen and the same count, answered by the same rule, but no test
  has played that far. The menu's Change disc is there if the port does not change the disc there.
- A voice-recorder save made on one disc and loaded from another. The backup memory is one file for all four
  discs, so it can be; the game's own LOAD on another disc then asks for the save's disc, by the same rule.

## Step 4: controls

All of it is in [CONTROLS.md](CONTROLS.md). In short:

### Found

- The game reads the 3D Control Pad: it asks for its id (`0x16`) where it reads the pad (the pad's data at
  `[0x0604ECA8]`: the id, the buttons at +4, the stick's X and Y at +8 and +9). In analog mode the stick
  walks and turns Laura in the corridors and the D-pad there does nothing; in the rooms and the menus the
  D-pad works in either mode (`disc1_new_game` plays the same, picture for picture, with a 3D pad plugged
  in). L and R are read as buttons; the triggers' analog travel was not seen to do anything.
- What each button does, from the tests and players' guides of the US release: the table in CONTROLS.md,
  the README and the launcher's Controls page. Start chooses on the title; nothing was seen that Start or
  Z does during play.
- No combined buttons: the game asks for none (looking up is C with a direction, which `combos` cannot
  hold).

### Made

- In the toolkit, with nothing of Enemy Zero's in it, for Deep Fear too: the 3D Control Pad at the
  peripheral's level. `Machine::readAnalog`: when it says so, the SMPC reports the 3D Control Pad (`0x16`,
  six bytes) in place of the control pad. `Game::analogPad` offers **Control pad** (Automatic, Saturn pad,
  3D Control Pad) on the menu's Controls page. Automatic plugs in the 3D Control Pad and sets its mode
  switch by what the player last used: the left stick analog, the D-pad or the arrow keys digital, so that
  the D-pad still walks in the corridors. The stick and triggers are a gamepad's left stick and triggers.
  Recordings always play with the control pad. `SATRECOMP_3D_PAD` plugs one in for tests.
- `games/enemyzero/src/controls.cpp`: the game reads the 3D Control Pad, and what its stick does.
- The default layouts are the toolkit's, as STHA Recomp's are.
- The launchers' Controls page: a column for what each button does in Enemy Zero.

### Checked

- In the training maze, with a 3D pad plugged in by `SATRECOMP_3D_PAD`: the stick held forward, fully or
  half way, walks Laura; held a little left or right (`44` or `BC`, inside what the title's menus take for
  a press), it turns her one way or the other; at rest, with the recording's D-pad presses, she does not
  move. Laura's room plays as without it.
- All three recordings pass `dev.py check` with the toolkit's change (the pad is the control pad while a
  recording plays). Mega Man 8 Recomp and Shining the Holy Ark Recomp pass theirs against it, with the
  same frame hashes as before.
- The menu's Game › Controls page shows Control pad; both launchers' Controls pages drawn.

### Not yet seen

- A real gamepad's stick and triggers, and how Automatic's switching feels: only you can try that.

## Step 6: launchers

### Made

- STHA Recomp's launchers, for Windows and Linux, with the game's four discs (step 3).
- Updates on Windows, as Mega Man 8 Recomp has them: `launcher/appcast.py` (its key maker and its feed),
  and the public half of a new key in `launcher/update-key.pub`. The private half is kept outside the
  repository, and `.gitignore` and `tools/audit.sh` refuse `*.key`.
- The artwork, drawn in code: `launcher/launcher_icon.py` draws the icon, a sonar scope with its sweep and
  one red blip (Enemy Zero's enemies are unseen, and found by sound), and the Home page draws the same
  scope larger (`hero()` in `LauncherView.cpp` and `LinuxView.cpp`). No logo, lettering, character, box art
  or picture from the game.

### Checked

- Both launchers build with no warnings. The Windows one says "updates from …/appcast.xml", and its Build
  page has Check for updates and the daily check. The private key matches `update-key.pub` (checked
  without printing either).
- The Home page drawn by each: the Windows launcher, and the Linux one under WSL.

### Not yet seen

- A player going through either launcher, and an update made and installed: the first can come with the
  release after 0.1.0.
