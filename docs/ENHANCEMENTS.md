# Enhancements: the plan, and what was found

Part of [Enemy Zero Recomp](../README.md). The plan for the port, step by step, as
[Shining the Holy Ark Recomp](https://github.com/desmou/STHARecomp) and
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) were made. Each step says what was found about the
game, what was made and how it was checked. The table says where each step is.

| Step | What | State |
| --- | --- | --- |
| 1 | Scaffold: the repository, the toolkit clone, `play.cmd` | Done |
| 2 | Boot and translate: every scene on translated code | Done: the setup's two recordings run entirely on translated code; every later scene was reached with save states and runs on translated code once its blocks are recorded ([Step 2](#the-later-scenes)) |
| 3 | Four discs | Done: every change, the ends of Disc 1 and Disc 2 included, seen working ([Step 3](#step-3-the-four-discs)) |
| 4 | Controls (and the 3D Control Pad) | Done: the 3D Control Pad in the toolkit, the Controls tables; a real pad not yet tried ([Step 4](#step-4-controls)) |
| 5 | Features | Done: rumble (the gun, an enemy killed, Laura killed, the VPS), widescreen (experimental; holes at the sides at turns in the ship's corridors), the FPS counter checked, the write-ups. Smooth motion Stopped: tried and waiting on the maintainer ([Step 5](#step-5-features), question below) |
| 6 | Launchers | Done: updates on with a new key, artwork drawn in code; not yet played through ([Step 6](#step-6-launchers)) |
| 7 | RecompLauncher and packaging | Done: the release's files made, its feed signed and checked; nothing published ([Step 7](#step-7-recomplauncher-and-packaging)) |
| 8 | Verify and document | Done: the documents, both setups run from the release's files ([Step 8](#step-8-verify-and-document)); what only a player can check is listed there |

States: Not started, Under way, Done, Stopped (with the reason, and the question for the maintainer).

## For every step

- **Off is the Saturn.** Each feature is optional. With it off the game runs exactly as it did, and
  `python tools/dev.py check` passes for every recording in `games/enemyzero/movies/`: translated code and
  interpreter alike, two runs alike.
- **What is found out about the game** (addresses of its routines and of what it keeps in memory, what each is
  for) goes in `games/enemyzero/src/enemyzero.h`; the code in `games/enemyzero/src/`, one file per feature,
  registered from `game.cpp`. A routine of the game is changed or watched by a lift (`lift.h`: its address,
  size and hash, so that a disc that is not this one leaves it alone).
- **The toolkit** is changed only in its own clone, committed there, and copied in with
  `satrecomp/tools/sync-toolkit.sh`: never in `satrecomp/` here. Each such change is listed in
  `THIRD_PARTY_NOTICES.md`. Since 2026-12-18 the copy is branch `recomps` of desmou/satrecomp, the one the
  Saturn ports share (cloned beside the ports, in `Recomps\satrecomp`); until then it was branch `ez`. Before
  a change to shared code is kept, the other Saturn ports are built against the clone and their checks run
  on their recordings.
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
are made. Later the same day `df` gained both of its own: [open question 2](#open-questions).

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
- `tools/devsaves.py`, as Mega Man 8 Recomp's: save states at five points the recordings reach (Disc 0's
  title, the training's first corridor, the screen asking for Disc 1, Disc 1's title, Laura's room), made by
  playing a recording from its own disc and taken by the game itself; `play` starts from one and `slots`
  puts them in the menu's slots. Mega Man 8's are where its stages start, set by a few bytes of memory;
  Enemy Zero's story points are not known well enough for that yet, so these are where the recordings go.
  Each was looked at in a picture, and from the screen asking for Disc 1 the port changes the disc.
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

### The later scenes

GOAL.md's later scenes are far into the game: a recording from power on would be hours of play. So they were
reached with save states made in runs with no window, and the game's memory changed in a few of them to
skip ahead (a place to load, an enemy moved, an item given). The states hold the game's memory, so they are
not in the repository. Each scene was looked at in contact sheets.

- **The network and the crew database** (Disc 1, Laura's room): from the bed, the VEXX Network's ring
  (Video Phone, Data Base, Information), Data Base, CREW DATA, the crew's names and Laura's record.
- **The ship's corridors**: from Laura's room into the corridors (the game's event 26, "gosummer"), walked
  at 4:3 and at 16:9 (step 5).
- **The VPS's warning, the gun, an enemy killed**: as an enemy closes in, the VPS plays where it is (sound
  11 ahead, 12 to a side, 13 behind) and, within two cells, its near warning (14) every 16 frames. In the
  training, with the enemy moved near Laura, a charged shot kills it: its state turns to 4, it fades, and
  "OK" and the next level's card follow.
- **Laura killed**: an enemy that reaches her kills her; she is never only hurt. In the training, "YOU
  DIED". In the story, with the corridor's enemy moved two cells from her at Disc 1's end, GAMEOVER.AVI (read
  from its place on the disc), then the title, whose LOAD goes on from the last save: the continue.
- **An item picked up and used**: in Laura's room, the red item taken from the shelf goes into the item
  list, but it has no use from there (the item list calls the game's second event switch, `0x060086A8`,
  with the item's number, and item 1's case does nothing). Item 0 is the voice recorder: given to Laura in a
  state, chosen in the item list and used with A, Laura takes it out (`VREC.AVI`) and its screen opens.
- **A save with the voice recorder, read back in a new process** (Disc 3): REC, A twice, the first slot,
  "OVER WRITE?", "DONE", the recorder's battery down from 64 to 60, and the backup memory written. Then a new
  run with that backup memory and Disc 3 first: LOAD at the title, PLAY, "LOAD from #1. 00:15:15",
  "PLAYING", "DONE" (the battery at 58), B, and the game goes on at the place it was saved. The saves the
  game makes at the end of a disc are read back too: Disc 1's by Disc 2, in a new run started with Disc 2.
- **The disc changes 1 to 2 and 2 to 3** (step 3).
- **The ending** (Disc 3, sent to the place whose film is `END.AVI`: scene 15, from the game's table of
  places): `END.AVI`, `EREMIX.AVI` and the staff roll (`ESTAFF.AVI`), 49,000 frames, then Disc 3's title.

**On translated code.** A player's setup translates what its two recordings reach. Code that only these later
scenes meet is not in them, so it runs in the interpreter: the same, but more slowly. Over the twelve runs
from save states, the interpreter ran between none and a fifth of the code: 13% and 21% at the ends of Disc 1
and Disc 2, 7% in the ending, 3% in the ship's corridors, and under 0.3% elsewhere. So the blocks those runs
reached (1,171 more, 8,112 in all) were recorded into a block database of their own, outside the repository,
and translated. The twelve runs were then played again from the same states, and every one gave `found this
run 0`, `interpreted 0 (0.00%)`. Checked as `check.sh` checks a recording: in all twelve, the
interpreter alone and the translated blocks alone give the same frame hashes (the memory, the CPUs, the
picture and the sound), 101,700 frames in all, and two runs of the port as it plays give the same as each
other. A player's setup cannot do the same: it would need a
recording from power on through the whole story, which would take hours to make and an hour to play at
setup. Until then the interpreter keeps those scenes right.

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
  - The menu's Reset game keeps the disc in the drive (`Machine::PutDiscIn`), for a game given several discs.
- `games/enemyzero/src/discs.cpp`: which disc the game asks for. The ATTENTION screen (the title's step 35 or
  36, or the end of a disc's step 6) has been up for 2.5 seconds, and the disc is Disc 1 after Disc 0, or
  else the one the scene the game is in (`0x0607CF90`) belongs to: 0 Disc 1, 180 Disc 2, 289 Disc 3, the
  scenes the title checks before it starts a disc's part (`0x0600EDB8`). At first it was taken for a count of
  the story's events, and the end of a disc's screen was not known: the port waited there for ever. Both
  found once Disc 1's end was reached.
- In the toolkit, `9376ee6`: a save state keeps the numbers of the discs in the drive and next to it, and
  puts those discs back when it is loaded, whatever order they were given in. Before it, a state made after
  a disc change and loaded with the discs given in another order came back on the wrong disc, the picture
  garbled. A state saved with a disc that was not given is refused with a message. States made before keep
  loading as they did.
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
- A save state made while the tray was open (frame 3670), loaded in a new port: the change completes, and
  Disc 1's title comes.
- Run-ahead (2 frames) over `disc0_to_disc1`: the same frame hashes as without it, all 5000 frames, the change
  included.
- The menu's **Reset** after the change: it started the game from Disc 0, because it loads the power-on state
  and that state has Disc 0 in the drive. Fixed in the toolkit (below): the disc in the drive stays in and is
  the one started, as with a Saturn's reset button (Disc 1's title, the disc number going 0 then 2 as after the
  change). With the disc never changed, a reset gives the same frame hashes as before the fix (6000 frames, a
  reset at 3000, the frame after it the same as the first frame after power on).
- The launchers' Build page drawn with all discs beside the chosen one, and with one chosen by hand and two
  missing; both launchers built.

- **The end of Disc 1** (from a state sent to the place of scene 180, at `0x06063A84` in the game's table
  of places): Kimberly's film, the save written, "Insert disc 2.", Disc 2 put in at frame 3355, the CD player, Disc 2's title loading the save
  by itself, and Disc 2's opening (Laura and Kimberly in the tower, the network's monitoring screens), to
  frame 14000 in one run.
- **The end of Disc 2** (from a state on Disc 2 sent to the place of scene 289, at `0x06064138`): its film, the save, the ATTENTION screen, Disc 3 put in (frame 304 of a
  run from that screen with the discs given as 3, 2, 1, 0), Disc 3's title loading the save, its first film,
  and the story going on.
- The save state fix: a state made after the change with the discs given as 1, 0, 2, 3, loaded with them
  given as 2, 0, 1, 3, goes on with the film; loaded with only Disc 3 given, the message. Mega Man 8 Recomp
  (`title_and_menu`, `opening_stage`) and Shining the Holy Ark Recomp (`title_and_opening`) pass their checks
  against the clone with it.
- A save made at the end of Disc 1, read in a new run started with Disc 2: Disc 2's title loads it by itself.
- A voice-recorder save made on Disc 3, read in a new run started with Disc 1: Disc 1's LOAD reads it, the
  game shows the ATTENTION screen (the end of a disc's screen, 9), the port puts Disc 3 in (frame 4827), and
  Disc 3 loads it and goes on at the place it was saved. Its making and reading on Disc 3: step 2.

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

## Step 5: features

| Feature | State |
| --- | --- |
| Rumble | Done: the gun, an enemy killed, Laura killed and the VPS's near warning; Laura is never only hurt ([RUMBLE.md](RUMBLE.md)) |
| Widescreen (experimental) | Done for every corridor, with holes at the sides at turns in the ship's corridors ([WIDESCREEN.md](WIDESCREEN.md)) |
| Smooth motion | Stopped: tried on a corridor walk, behind a hidden switch; the decision is the maintainer's (question below) |
| FPS counter | Done: it reads right here |
| VDP1 shadow and half transparency on the GPU | Not needed: the game uses neither |
| Mesh as transparency | Not needed: the game draws no mesh |
| Custom soundtrack | Not needed: the game plays no CD audio |
| Write-ups | Done (below) |

### What the toolkit gives every port

Checked with this game in a hidden window, the keys pressed as from the keyboard (`SATRECOMP_WINDOW_KEYS`),
from the developer save at the screen asking for Disc 1, with the four discs:

- **The menu** (Esc): opened and closed; the Game page has Speed, Mute, Run-ahead, Change disc, the reset
  point's rows, Controls and Reset all options.
- **Save states** (F5, F9, F6 and F7 for the slot): slot 1 saved on Disc 0 before the change, slot 2 on Disc
  1's title after it. Slot 1 loaded brings back the screen asking for Disc 1 with Disc 0 in, and the port then
  changes the disc again by itself; slot 2 loaded brings back Disc 1's title with Disc 1 in.
- **Run-ahead**: over the change, the same frames as without it (step 3).
- **Speed** (- and =): 3/4 (91 frames in 2.0 seconds), then Full again.
- **Pictures** (F12): a screenshot written to `screenshots/`. The game has no pictures for the menu's Export
  pictures rows, so they are not shown.
- **Reset game**: starts the disc in the drive (step 3).
- **Keys and gamepads**: the keyboard's keys above, and the recordings' buttons. A real gamepad is the
  player's to try.

### Rumble

**Found.** The game asks for each sound through `RequestSound` (`0x060312B4`, the sound's number in r4),
and the code that asks says what happened: the weak shot (sound 5, asked from `0x06026AD4`), the charged
shot (6, from `0x06026972`), the charge (4). A charged shot is A let go between about 120 and 260 frames;
it kills an enemy ahead within two cells. The corridors play their placed sounds through a second routine
(`0x0603144C`): for each enemy, where it is from Laura (11, 12, 13) and, within two cells, the VPS's near
warning (14, from `0x06027412`, every 16 frames). The enemies are 16 records of 64 bytes at `0x06084590`, a
state word at +2 (4 once a charged shot has killed one). The corridors' record of play at `0x060881F2`
holds the game event under way at +4, which becomes 2, Laura's death, when an enemy reaches her. Laura is
never only hurt: one touch kills her (all in `games/enemyzero/src/enemyzero.h`).

**Made.** `games/enemyzero/src/rumble.cpp`: lifts on the two routines that change nothing and go by their
caller, and two reads once a frame. A weak shot is a tap (0.05 s), the charged shot light (0.1 s), an enemy
killed strong (0.6 s), Laura's death the strongest (1.2 s): Mega Man 8 Recomp's lengths and strengths. The
VPS gives one tap (0.06 s) as its near warning starts, and another only after two quiet seconds: a pulse on
every beep would shake four times a second for the whole approach and wear, where one tap warns. A save state
loaded is taken as it is, so a state loaded after a kill or a death is not taken for one; frames run ahead
are not watched.

**Checked.** With `SATRECOMP_RUMBLE_LOG=1` and `EZ_SOUND_LOG=1`, in runs with no window: in the training,
a charged shot at the enemy gave the VPS's tap, the charged shot and the kill; the enemy left to reach
Laura, the VPS's tap and the death; a charged shot with no enemy near, that alone; the training recording,
14 taps for its 14 weak shots. In the story, the VPS's tap and then the death, 120 frames on, before
GAMEOVER.AVI. The recordings' checks pass with the lifts in. Not felt on a real gamepad: whether the VPS's
tap adds to the tension is the player's to say ([RUMBLE.md](RUMBLE.md)).

### Widescreen (experimental)

**Found.** The corridors are the VDP1's polygons inside a rectangle 32 dots in from the sides
(32,40 to 320,184 of 352 by 224). The rooms and the films are pictures made beforehand, at a fixed size.
The 3D is SGL's, which leaves out a polygon whose corners are all more than 50 dots beyond its window's
sides (the margin, a long at `0x060FFF88`).

**Made.** `games/enemyzero/src/widescreen.cpp` tells the toolkit (`Game::wideViewClip`), as STHA Recomp
does: in widescreen the view is widened with the picture, and the rest stays in 4:3. With a wide picture it
also makes SGL's margin larger by as many dots as the picture is wider at each side (59 at 16:9), so the
walls there are drawn. No toolkit change.

**Checked.** The training's corridors fill the 16:9 picture, and the 4:3 part of the view is identical to
the 4:3 picture's in 50 of 50 pictures of a walk and a turn. In the ship's corridors, walked from Laura's
room, the walls run on to the sides; the 4:3 part is the 4:3 picture's in 24 of 27 pictures, and shows a
piece of wall the 4:3 picture leaves out in the other 3. At turns and crossings, pieces are missing at the
sides: the wider margin filled the small holes (568 black dots to 138, 262 to 54, 30 to none) but not the
large ones (4,634 to 4,482), which the game's own choice of what to draw for its 4:3 view leaves out. The
title, the menus, the level cards, the films and the rooms stay 4:3 in the middle. The rest is in
[WIDESCREEN.md](WIDESCREEN.md)'s known issues.

### Smooth motion: tried, and waiting

**Measured.** In the corridors the game makes a picture of its 3D every other frame, 30 a second, and the
camera with it: a step moves Laura 12.0 a picture (a cell is 256.0), a turn at most 4.2 degrees a picture.
The rooms have no 3D camera at all: their pictures were made beforehand. The films are 15 a second. So
smooth motion can only ever be for the corridors.

**Tried.** `games/enemyzero/src/motion.cpp` does what STHA Recomp's does, with the camera the game hands
to SGL's `slLookAt` (`0x06056118`): in a run again, the eye, the point looked at and the roll are put part
of the way from the picture before's. It was there only with `EZ_SMOOTH_MOTION=1`; without it, the menu
had no Smooth motion and nothing of it runs.

- Over a walk and a turn in the training's first corridor, every picture in between is identical to the
  camera test's (`EZ_CAMERA_TEST`) at the same fraction: 52 of 52 at 60; at 120, each picture's three at
  one quarter, one half and three quarters. In widescreen too, 50 of 50.
- Over the training recording at 120, only the corridors' pictures got pictures in between (2,105, from
  frame 4,316 to 9,866); the two level starts were cuts. Over the Disc 1 recording, no picture had a
  camera.
- The game runs as ever: every frame's memory and processors are the same at 120 as off, over the whole
  training recording.
- The time (an i9-12900K, no window, the picture drawn), over 520 frames of walking and turning: 3.4 ms a
  frame off, 6.9 at 60 and 12.0 at 120. A frame lasts 16.7 ms. At 120, the three runs all fall in the frame
  in which the game drew, as in STHA Recomp, so a window in time with a 120 Hz screen may lose speed while
  walking, as STHA Recomp's does (its [SMOOTH_MOTION.md](https://github.com/desmou/STHARecomp/blob/main/docs/SMOOTH_MOTION.md)).

**Decided (2026-12-23):** the first, a setting: Frame rate (Original, 60 fps, 120 fps) on the Display tab, in the
menu, the launcher and RecompLauncher, Original by default, and `EZ_SMOOTH_MOTION` gone. Over the training
recording at 120, the same 2,105 pictures got pictures in between; at Original the frame hashes are identical to a
build without it.

**The question was:** make smooth motion a setting of this game as STHA Recomp has it (Off, 60,
120 on the menu's Display page, the launcher's Options page and RecompLauncher's `smooth`, off by
default), keep it behind `EZ_SMOOTH_MOTION=1` until the ship's corridors have been seen, or leave it out?
The recommendation is the first. The corridors are where Laura moves and where 30 pictures a second shows
most, the pictures are the game's own and exact, it costs little, and the toolkit already has everything
for it. Its text should say it is for the corridors: the rooms and films stay as they are.

### FPS counter

Read in a hidden window: 59.8 FPS, 59.8 GAME and 29.9 NEW in the training's corridors, 0 NEW in the films,
29.5 to 59.8 in Laura's room while something is drawn over its picture. These are the rates the game has,
so the counter reads right. Nothing changed.

### What does not apply

- **VDP1 shadow and half transparency on the GPU.** With `--video gpu` over both setup recordings, the
  renderer reported no command in a mode it does not draw (shadow, half transparency, MSB on). So no
  toolkit change; Mega Man 8 and STHA Recomp are left alone.
- **Mesh as transparency.** Counted over both recordings (a counter added for the purpose and taken out
  again): not one VDP1 command with mesh. The game's enemies are unseen, not meshed.
- **Custom soundtrack.** Each disc's second track is the Saturn's 8-second warning for CD players. Over
  both recordings every Play command the game sent the drive starts in the data track. The music is the
  sound processor's own and the voices are files, so there is nothing for a soundtrack to replace, and the
  toolkit offers none (the game's sources name no songs).

### Write-ups

- **An on-screen VPS.** The VPS, the sensor Laura carries, tells where an unseen enemy is by its beeps
  alone, which leaves out players who cannot hear them well. An aid could show the same thing: a
  ring over the picture (the toolkit's `SetHudCircles`) with a mark where the sound points, off by default
  on the Controls page. It would change nothing in the game: the beeps come through `RequestSound`, and
  the enemy's place is in memory. **Recommendation:** do it once a recording reaches the story's first
  enemy, so that the beeps and the enemy's record can be found; until then there is nothing to read.
- **Japanese voices.** Mega Man 8 Recomp's undub takes the Japanese disc's voices. Here the voices are in
  the films' sound (`*.AVI`) and in the AIFF files, and the American version shows no subtitles. So an
  undub would leave English players with Japanese speech and nothing to read, unless the port drew
  subtitles of its own: a translation, and far more work. **Recommendation:** not for now. Worth looking at only with a Japanese
  disc set at hand, to see whether its files match these by name and length.
- **Disc 0's `BMP` pictures.** 83 Windows bitmaps, `001.BMP` to `083.BMP`, 640 by 320 in 24-bit colour:
  the game's rendered scenes as stills, for a computer (the Saturn game does not read them). Some show
  scenes from late in the story. **Recommendation:** the launcher should not show them. Its picture is
  drawn in code by rule, they spoil the story, and a gallery is a feature nobody asked for. A player can
  open them from the disc with any picture viewer.
- **Loading waits.** The toolkit's drive reads at the Saturn's double speed, so the game's waits are as
  they were. Its films stream from the disc at that speed, so a faster drive would not help them, only the
  loads between rooms and corridors. A lift on the game's file reads could make those instant, but it would
  change the machine's timing, and recordings replay only on the timing they were made with: it would have
  to be a setting, off by default, and the recordings checked with it off. **Recommendation:** leave it
  until the loads have been timed in the story; none has been timed yet.
- **Saturn bugs and slowdowns.** None seen in the recordings: the corridors keep their 30 pictures a
  second (NEW 29.9) and nothing went wrong in them. **Recommendation:** none to make yet; to look at again
  with the story's recordings, and from what players report.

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

## Step 7: RecompLauncher and packaging

### Made

- `recomplauncher.json`: the four discs (`disc1` to `disc4`, each told by a film only it has), the setup
  (`--prepare-content`), the start (`--play`), and where saves, settings and logs are. Its `prepare.done`
  names the build (`7e3117d8b7423562` for 0.1.0), and `launcher/package.py` refuses to package while it is
  behind.
- `python launcher/package.py` writes the release into `dist/0.1.0-<hash>/`:
  `Enemy-Zero-Recomp-Windows-x64.exe` (5.9 MB), `Enemy-Zero-Recomp-v0.1.0-Windows-x64.zip` (the program
  and `recomplauncher.json`), `Enemy-Zero-Recomp-v0.1.0-Linux-x64.tar.gz` (7.3 MB: the program, its
  licenses and `recomplauncher.json`) and `SHA256SUMS`. Each program carries the 294 source files a
  build needs.
- `python launcher/appcast.py feed dist/0.1.0-<hash> <private key>` writes the update feed,
  `appcast.xml`, with the program's signature. The private half of the key stays outside the repository.

### Checked

- `package.py --check` and `tools/audit.sh` pass.
- `release_check.py --self-test` passes (22 cases), and `release_check.py` on the release folder passes:
  RecompLauncher's rules pick exactly one right file for each system, by the file names and by Mega Man 8
  Recomp's patterns put to this game's names; archives, programs, `recomplauncher.json` and `SHA256SUMS`.
- The feed's signature checked with the public half alone (`launcher/update-key.pub`), by an Ed25519
  check written apart from `appcast.py`'s signing code: good for the program, and not for the program
  changed by one byte. The feed's length is the program's.

### Not done

- Nothing is published: no repository on GitHub, no tag, no release, no entry in RecompLauncher's catalog.
  That is the maintainer's to do, or to ask for.

## Step 8: verify and document

### Made

- The README in full, as Mega Man 8 Recomp's: what the port adds, the discs, the status, the controls,
  the launcher, building, the layout. `CHANGELOG.md`, `launcher/notes-0.1.0.md` (the release's notes, and
  the update feed's), `CONTRIBUTING.md` with this game's checks, and `THIRD_PARTY_NOTICES.md` with this
  game's toolkit changes told apart from Shining the Holy Ark's.
- The docs: `LAUNCHER.md`, `DISCS.md`, `CONTROLS.md`, `RUMBLE.md`, `WIDESCREEN.md`, `SMOOTH_MOTION.md`.

### Checked

- The Windows program's `--selftest` from Disc 0, from a copy of the release's program with a Data folder
  of its own: the build tools found in the shared cache, Disc 1 found beside Disc 0 (both recordings
  played, each from its own disc), the game built and run for 600 frames with 0 blocks interpreted, "The
  game is built. Click Play." in 216 seconds. The game it built changes from Disc 0 to Disc 1 on
  `disc0_to_disc1`.
- The Linux program's setup from the release's tarball, on Ubuntu 22.04 under WSL, with no window
  (`--prepare-content`, the four discs): the build tools downloaded (833 MB), both recordings played, the
  game built and run for 600 frames with 0 blocks interpreted, in 309 seconds. Its build has the same name
  as the Windows one, and over `disc0_to_disc1` the two builds give the same frame hashes (memory, the
  CPUs, the picture and the sound), all 5000 frames, the disc change included.
- Both were run again on the release made after the toolkit's Reset fix, and again on the one made after
  the later scenes' changes (build `7e3117d8b7423562`): the Windows setup in 188 s and the Linux one in
  276 s, 0 blocks interpreted in each first 600 frames, and the two builds' frame hashes the same over all
  5000 frames of `disc0_to_disc1`. Each time the feed was signed again, its signature checked with the
  public half alone, and `release_check.py` passed on the folder.
- The sound over the training recording's first 100 seconds: not silent, and nothing clipped (at most
  20,362 of 32,767). Not listened to.
- Every relative link in the documents leads to a file.

### What only a player can check

- The sound, by ear.
- Rumble and the 3D Control Pad's stick, on a real gamepad.
- Widescreen, and smooth motion if it is kept, on a real screen; smooth motion at 120 on a 120 Hz screen.
- A long session, and the story played through by hand: the scenes past Laura's room were reached with save
  states.
- The Linux launcher on a Linux desktop, in a window.

## Open questions

For the maintainer, gathered from the steps above, each with its recommendation.

1. **Smooth motion** ([step 5](#smooth-motion-tried-and-waiting)). (Settled 2026-12-23: a setting, Frame rate,
   in all three places, Original by default; `EZ_SMOOTH_MOTION` is gone.) Make it a setting as STHA Recomp has it
   (Off, 60, 120; the menu, the launcher's Options page and RecompLauncher's `smooth`; off by default), keep
   it behind `EZ_SMOOTH_MOTION=1` until the ship's corridors have been seen, or leave it out? Recommended:
   the first.
2. **Deep Fear's toolkit branch has both features too.** (Settled 2026-12-18: see the end of this list.) While
   `ez` was being made, `df` gained its own game on several discs (`f99a0a2`: `--other-disc`, `AskForDisc`, the
   console started again from the new disc) and its own 3D Control Pad (`6ff8856`). `ez`'s are `--disc` given
   once for each disc, `Game::wantedDisc` with the tray opened and closed as the game waits for it, and
   `Game::analogPad` with the Control pad setting. Upstream should get one of each. Recommended: decide when the
   first of the two goes upstream, by which fits both games; `wantedDisc` and `AskForDisc` are the same idea
   seen from the two sides, and either can carry the other game, checked on both games' recordings. Nothing was
   changed on `df`.
3. **Virtual On: Cyber Troopers and Deep Fear could not be checked against `ez`.** (Settled 2026-12-18: see the
   end of this list.) Both have recordings now, but neither builds against the clone: Virtual On's sources use
   `Game::secondPortEmpty` and `twinStick`, and Deep Fear needs its branch's PAL machine and `--other-disc`.
   Those toolkit commits (`4276edb`, `2923fba`) are not in `ez`'s history. So every toolkit change here was
   checked on Mega Man 8 Recomp and Shining the Holy Ark Recomp only. Recommended: check all four on one toolkit
   when the branches meet upstream. Nothing was changed on their branches.
4. **The training's map in widescreen** stays where 4:3 has it, inside the wide view
   ([WIDESCREEN.md](WIDESCREEN.md)). Moving it to the edge needs a toolkit change (moving chosen VDP1 sprites
   in widescreen). Recommended: not for now; it is only in the training.
5. **Settled 2026-12-18: one toolkit for the Saturn ports.** Questions 2 and 3 are answered by branch
   `recomps` of desmou/satrecomp: `stha` with all of `df`, `voct` and `ez`, one CD drive and one way of
   changing discs (this game's tray and `Game::wantedDisc`, Deep Fear's `AskForDisc` on top of them, and
   `--other-disc` kept), Deep Fear's 3D Control Pad (this game keeps its own Control pad setting). Each port's
   recordings were run on it and on its own branch: Deep Fear and this game give the same state at every
   frame; Mega Man 8, Shining the Holy Ark and Virtual On differ from frame 110 by one word in the BIOS's
   table (its CD player's address, 0x0600026C, where they had none), which none of them calls. This game's
   copy is `recomps` from then on; its 3 recordings pass and match v0.1.1's, its features and options are
   v0.1.1's, and a save state made with v0.1.1 loads and runs the same.

## Handoff (2026-12-19)

Written here rather than in AGENTS.md, which another session added and which is not committed.

- **Done:**
  - The Saturn ports' shared toolkit branch `recomps` (desmou/satrecomp, 8a45561; clone in
    `Recomps\satrecomp`).
  - This game switched to it (7efe532), with recomplauncher.json naming the new build dad27cdc281b512f
    (d67f55a).
  - CI passes, apart from macOS, which GitHub had no runner for.
- **Committed, not pushed:** this note alone, on `main`. Everything before it is pushed.
- **Wrong in 7efe532, to correct:** the CHANGELOG's Unreleased entry and open question 5 above say nothing
  changes for players. Measured on the real build (`build/enemyzero`; an old `build/enemyzero-dev` binary
  had been tested by mistake):
  - a new Mesh as transparency row;
  - Control pad becomes `analog_pad`, "Controller" (a player's choice goes back to Automatic once);
  - `--other-disc`;
  - save states from 0.1.1 are refused ("from another version of the game program").

  The recording checks are right: the same state at every frame.
- **Then (the same day), on branch `v2`, not pushed:** the shared launcher (desmou/recomp-launcher) in place of
  `launcher/`, version 0.1.2 (docs/LAUNCHER.md); the CHANGELOG's entry for the toolkit is corrected there, and
  README and CONTROLS.md say Controller.
- **Waiting on the owner:** the owner wants every setting both on the launcher and in the in-game menu.
  Proposed:
  - the launcher's Options page built from the game's own feature list;
  - the menu also offering VSync, Window size, Full screen as, CRT output and CRT screen (a `recomps`
    change, checked on the other four ports);
  - the docs above corrected.

  Not started. Follow `../../recomp-launcher/docs/` (RULES.md, SETTINGS.md, IN_GAME_MENU.md).
- **Other ports:** not switched to `recomps` (the owner: Enemy Zero alone for now). Smooth motion for this
  game is still the owner's call.
