# Widescreen

> **Experimental.** Widescreen is not finished. The game was made for a 4:3 picture, and in the ship's
> corridors pieces of wall are missing at the sides at turns and crossings: see
> [Known issues](#known-issues). The launcher and the game's
> menu mark the option "experimental". With it off the game is drawn as on the Saturn.

Part of [Enemy Zero Recomp](../README.md). Off unless asked for: Widescreen on the launcher's Options
page, Aspect ratio in RecompLauncher's settings, Widescreen on the Display page of the menu that Esc
opens, or `--widescreen` when the game is started by hand. It needs the graphics card's renderer (the
default). The corridors then fill a 16:9 picture, with more of them at both sides.

## How

Enemy Zero is two kinds of picture:

- **The corridors** (the ship's passages, and the training's maze) are 3D, drawn as the VDP1's
  polygons inside a rectangle 32 dots in from the picture's sides (32,40 to 320,184 of 352 by 224). On
  a 4:3 screen that is already a wide view, framed in black.
- **The rooms** are pictures and films made beforehand, at a fixed size, framed in black as well. So
  are the films between the scenes.

`games/enemyzero/src/widescreen.cpp` tells the toolkit how the game draws (`Game::wideViewClip`), and
with a wide picture the toolkit:

- **widens the corridors' view** with the picture, keeping it as far from the wide picture's sides as
  it was from the 4:3 one's, so the walls, floors and ceilings run on to the sides;
- **keeps everything else to the 4:3 picture**: the training's map, Laura's gun when she draws it, and
  the words over the view stay where they were;
- **lets more of the corridors through**: the game's 3D library leaves out a polygon whose corners are
  all more than 50 dots outside its view's sides. With a wide picture, `widescreen.cpp` moves that
  margin out by as much as the view was widened at each side (59 more dots at 16:9), so pieces of wall
  at the sides are drawn. It is the one change widescreen makes in the game's memory, so the game may
  run a little differently with it: a recording made with widescreen off may not play back the same
  with it on;
- **shows a frame without the view in 4:3**, with black at the sides: the title, the menus, the films
  and the rooms, whose pictures cannot be made wider.

With a 4:3 picture none of this does anything.

## Seen so far

In runs with no window, the training recording (10,000 frames, every 400th taken), a walk and a turn
in the training's first corridor (every frame), the Disc 1 recording (the opening film and Laura's
room, every 1,000th frame), and a walk through the ship's corridors from Laura's room at Disc 1's end
(reached with a save state, 27 pictures), each at 16:9:

- **The training's corridors:** the view fills the picture's width, and the walls, the floor and the
  ceiling run on to the sides. Over the walk and the turn, the 4:3 part of the view is identical to
  the 4:3 picture's in 50 of 50 pictures: what widescreen adds is at the sides alone.
- **The ship's corridors:** the walls, the floor and the ceiling run on to the sides along a straight
  passage. The 4:3 part of the view is the 4:3 picture's in 24 of 27 pictures, to within rounding. In
  the other 3 it shows a piece of wall that the 4:3 picture leaves out; why has not been found. At
  turns and crossings, pieces are missing at the sides (below).
- **The title, the menus, the level cards, the films and Laura's room** are in 4:3 in the middle, as on
  the Saturn.
- **Smooth motion** ([SMOOTH_MOTION.md](SMOOTH_MOTION.md), a trial) works with it: its pictures in
  between are the camera test's, 50 of 50.

## Known issues

- **Pieces of the ship's corridors are missing at the sides at turns and crossings**: black holes
  beyond the 4:3 picture, where a side passage or the wall round a corner would be. The game picks
  which parts of a corridor to draw for its 4:3 view before the 3D library sees them, so what is
  outside that view is never sent. The wider margin fills the smaller holes (in the pictures measured,
  568 black dots down to 138, 262 to 54, 30 to none) but not the large ones (4,634 to 4,482). Filling
  them would mean finding and changing how the game picks the parts of a corridor to draw.
- **The training's map stays where it was**, inside the view, about 60 dots from the wide view's left side
  instead of next to it. Moving it to the edge needs the toolkit to move chosen VDP1 sprites in
  widescreen, which it cannot do yet. It is only in the training.
- **Rooms stay 4:3.** Their pictures were made beforehand at their size, so there is nothing to show at
  the sides.
- Not yet watched on a real screen. Everything above was measured in pictures written to files.
