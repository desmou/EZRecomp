# Widescreen

> **Experimental.** Widescreen is not finished. The game was made for a 4:3 picture, and only its
> corridors have been seen wide so far: see [Known issues](#known-issues). The launcher and the game's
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
- **shows a frame without the view in 4:3**, with black at the sides: the title, the menus, the films
  and the rooms, whose pictures cannot be made wider.

With a 4:3 picture none of this does anything.

## Seen so far

In runs with no window, the training recording (10,000 frames, every 400th taken), a walk and a turn
in the training's first corridor (every frame), and the Disc 1 recording (the opening film and
Laura's room, every 1,000th frame), each at 16:9:

- **The training's corridors:** the view fills the picture's width, and the walls, the floor and the
  ceiling run on to the sides. Over the walk and the turn, the 4:3 part of the view is identical to
  the 4:3 picture's in 50 of 50 pictures: what widescreen adds is at the sides alone.
- **The title, the menus, the level cards, the films and Laura's room** are in 4:3 in the middle, as on
  the Saturn.
- **Smooth motion** ([SMOOTH_MOTION.md](SMOOTH_MOTION.md), a trial) works with it: its pictures in
  between are the camera test's, 50 of 50.

## Known issues

- **The ship's corridors have not been seen wide.** No recording reaches them yet (they start once
  Laura leaves her room on Disc 1). The training's corridors are lines; the ship's are textured walls.
  Whether the game leaves out walls beyond the 4:3 picture's sides there is not known.
- **The training's map stays where it was**, inside the view, about 60 dots from the wide view's left side
  instead of next to it. Moving it to the edge needs the toolkit to move chosen VDP1 sprites in
  widescreen, which it cannot do yet. It is only in the training.
- **Rooms stay 4:3.** Their pictures were made beforehand at their size, so there is nothing to show at
  the sides.
- Not yet watched on a real screen. Everything above was measured in pictures written to files.
