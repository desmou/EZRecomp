# Changelog

## 0.1.0

The first preview.

- *Enemy Zero* (USA, four discs) runs from its own SH-2 code translated to C++, on satrecomp's own
  machine, with no BIOS image. The training and the story's start, up to Laura's room, are checked in
  runs with no window: three input recordings in `games/enemyzero/movies/` (button presses only), each
  passing the toolkit's check (the translated code and the interpreter alike, two runs alike).
- The four discs: the launcher finds the other three beside the one chosen, the game is built from any of
  them, and when the game shows its "insert disc" screen the port changes the disc as a player would on a
  Saturn (`games/enemyzero/src/discs.cpp`, docs/DISCS.md). The setup plays its recordings on Disc 0 and
  Disc 1.
- The 3D Control Pad: the game gets one, in analog mode while the left stick is used and in digital mode
  while the D-pad is, and Control pad on the menu's Controls page says which. The Controls tables, in the
  README and both launchers, say what each button does in Enemy Zero (docs/CONTROLS.md).
- Rumble, on by default: a gamepad that can rumble shakes when Laura fires her gun, harder when it was
  charged, and hard when the charge is held too long and discharges. Caught where the game asks for those
  sounds (`games/enemyzero/src/rumble.cpp`), changing nothing in the game (docs/RUMBLE.md).
- Widescreen (experimental), off by default: the corridors fill a 16:9 picture, and the rooms, the films
  and the menus keep to 4:3 (docs/WIDESCREEN.md).
- Smooth motion in the corridors, tried and waiting on a decision: there only with `EZ_SMOOTH_MOTION=1`
  (docs/SMOOTH_MOTION.md).
- The launchers for Windows and Linux, as Shining the Holy Ark Recomp's, with updates on Windows (a key of
  this project's own) and a picture drawn in code: a sonar scope with one red blip.
- `recomplauncher.json` for RecompLauncher.
- The toolkit copy (`satrecomp/COMMIT`) has what this game needed: a game on several discs, the 3D Control
  Pad, and a fix in the translated code for a write to the other CPU's SINIT or MINIT in a delay slot.
