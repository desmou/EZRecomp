# Smooth motion in the corridors

Part of [Enemy Zero Recomp](../README.md).

Original unless asked for. The game draws its corridors 30 times a second. With **Frame rate** at 60 fps or 120 fps,
on the Display tab of the launcher, of the menu that Esc opens or of RecompLauncher, it also draws the pictures in
between itself, with the camera part of the way, so walking and turning go smoothly. 120 fps is for a screen of
120 Hz or more. `--features smooth_motion=1` (60) or `2` (120) sets it for one run. It was first tried behind a
switch and made a setting by the maintainer's choice on 2026-12-23 ([ENHANCEMENTS.md](ENHANCEMENTS.md), step 5):

```sh
python tools/dev.py run -- --features smooth_motion=1
```

## How often the game makes a picture

- **The corridors** (the walks between rooms, and the training's maze): a picture of 3D every other
  frame, 30 a second, and the camera with it. A step moves Laura 12.0 a picture (a corridor's cell is
  256.0, crossed in 21 pictures), and a turn goes at most 4.2 degrees a picture. The FPS counter reads
  59.8 FPS, 59.8 GAME and 29.9 NEW there.
- **The rooms** are pictures made beforehand (films and still pictures), with no 3D camera of the game's.
  The FPS counter's NEW reads 29.5 to 29.9 there while something is drawn over them (the items), and 0 in
  the films.
- **The films** run at 15 pictures a second and stay so.

## How it works

The same way as in Shining the Holy Ark Recomp. A picture in between is the game's own. After a frame
in which the game drew a new picture of the corridor, the port runs the frames that made it again,
from a copy of the machine taken before them, with the same buttons. Once a picture, the game hands
the camera to its library's look-at routine (SGL's `slLookAt`, `0x06056118`). In a run again,
`games/enemyzero/src/motion.cpp` first puts the eye, the point looked at and the roll part of the way
from the camera before. The port keeps what the VDP1 then draws and puts the machine back. So the
walls, the floor, the ceiling and the perspective are the game's own. The map in the corner and the
other things drawn over the 3D are as the frame has them.

A picture gets pictures in between only when its camera moved since the picture before: the eye at
most a quarter of a cell, the view at most 45 degrees, made within 4 frames. The rooms, the films, the
menus and the cuts get none. `EZ_CAMERA_LOG=file` writes each camera and what each picture got.
`EZ_CAMERA_TEST=t` draws every picture with the camera that much of the way, to check the pictures in
between against.

## What was measured

From a saved state in the training's first corridor: a walk forward, a turn, and walks and turns for
520 frames. Every picture was written to a file and compared with the camera test's.

- **Every picture in between is the camera test's.** At 60, 52 of 52 pictures in between are identical
  to the camera test's at one half. At 120, each picture's three are identical to the camera test's at
  one quarter, one half and three quarters. The game's own pictures are identical to those without it,
  each a frame (1/60 s) later.
- **None where none was wanted.** Over the training recording (10,000 frames at 120), the pictures that
  got pictures in between all come from frame 4,316 to 9,866, the training's corridors: 2,105 of them.
  The two level starts, where the camera jumps 31 cells, are cuts. The title, the menus and the films
  got none (911 pictures with no camera of their own). Over the Disc 1 recording (the opening film,
  Laura's room, 10,600 frames) not one picture had a camera: the rooms make none.
- **The game runs as ever.** Over the training recording, every frame's memory and processors are the
  same with it at 120 as with it off (the frame hashes without the picture, `SATRECOMP_HASH_NO_PICTURE=1`).
  With Frame rate on Original the game runs as without it: over the same recording the frame hashes are identical
  to those of a build that does not have it (2026-12-23, when it became a setting).
- **The time** (an i9-12900K, no window, the picture drawn), over the 520 frames of walking and turning:
  see [ENHANCEMENTS.md](ENHANCEMENTS.md), step 5. A frame lasts 16.7 ms.

## What it does not do, and what is not known

- The rooms, which are most of the game, get nothing: their pictures were made beforehand, and their
  films are 15 a second. Smooth motion is for the corridors alone.
- Things that move by themselves move at the game's 30.
- What is seen is a frame (1/60 s) later than without it.
- Not with run-ahead, not while going a frame at a time or at another speed, and not while the menu is
  on the picture. It needs the graphics card's picture (`--video gpu`, the default in a window).
- Only the training's corridors were tried. The ship's corridors in the story (Disc 1 on) were not
  reached by a recording yet.
- By eye: not yet watched on a real screen at 60 or at 120, nor timed in a real window. Everything
  above was measured in pictures written to files.
