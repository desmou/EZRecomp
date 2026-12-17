# Rumble

Part of [Enemy Zero Recomp](../README.md).

The Saturn's pad had no motor, so the game never asks for this: it is added. On by default, for a
gamepad that can rumble; Rumble on the Controls page of the menu that Esc opens (or Start and Back
together on a gamepad) turns it off, and `--features rumble=1` does for one run.

So far it shakes for Laura's gun:

| What happens | Rumble |
| --- | --- |
| A shot fired charged (A held until the gun's charge sound) | Medium, 0.18 s |
| A shot fired before the gun was charged | Light, 0.1 s, on the small motor |
| The charge held too long, so that the gun discharges | Strong, 0.5 s |

These are the strengths that Mega Man 8 Recomp and Shining the Holy Ark Recomp use.

## How it knows

The game asks for a sound at each of these moments, through one routine of its own, `RequestSound`
at `0x060312B4` (the sound's number in r4). The port watches that routine without changing it and
looks at who asked: the gun's code asks for the shot from `0x06026AD4` and for the discharge from
`0x06026972`, in the training and in the story alike (it is the same program on every disc). Whether
the shot was charged is the gun's count while A was held, read once a frame from its record at
`0x06088200` (the game plays the charge's sound when that count reaches 8). A saved state loaded starts
that count again, so that a state loaded with the gun up is not taken for a charge, and frames run
ahead (Run-ahead in the menu) are not watched. All of it is in `games/enemyzero/src/rumble.cpp`.

The watching changes nothing: over the training recording, the frames' hashes are the same with it and
with `SATRECOMP_NO_LIFTS=1`.

## Not yet

GOAL.md asks for these too, and they have not been found yet:

- **Laura hurt** and **Laura killed**, **an enemy killed**, and **a pulse with the VPS's beep**. Each
  needs an enemy to meet, and the first is in the story past where the recordings reach (the training's
  one enemy stays where it is, and the recording never comes upon it). The sound routine above is where
  to catch them, as for the gun: the enemies' cries and the VPS's beep come through it.

## Checking it

`SATRECOMP_RUMBLE_LOG=1` prints what is asked of the gamepad. In the training, A held for 6 frames,
for 20 and for 140 gave the light, the medium and the strong rumble, and the training recording (whose
shots are all charged) gave a medium one at each shot and nothing else. It has not yet been felt on a
real gamepad.
