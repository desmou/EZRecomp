# Rumble

Part of [Enemy Zero Recomp](../README.md).

The Saturn's pad had no motor, so the game never asks for this: it is added. High by default, for
a gamepad that can rumble; Rumble on the Controls tab of the launcher, of the menu that Esc opens
(or Start and Back together on a gamepad) or of RecompLauncher makes it Medium, Low or Off, and
`--features rumble=1` turns it off for one run.

| What happens | Rumble |
| --- | --- |
| A weak shot: A let go before the gun's charge was full, or held so long that the charge died away | A tap of the small motor, 0.05 s |
| The charged shot: A let go once the charge is full | Light, 0.1 s |
| An enemy killed by the charged shot | Strong, 0.6 s |
| Laura caught by an enemy: she dies | The strongest, 1.2 s |
| The VPS's near warning starts: an enemy within two cells | A tap of the small motor, 0.06 s, once |

The strengths and lengths are Mega Man 8 Recomp's: its tap when a shot destroys something, its
full-charged shot, its life lost, its boss beaten and its boss hit.

Laura is never only hurt in Enemy Zero: an enemy that reaches her kills her. So there is no rumble for
a hit.

**The VPS.** Near an enemy, the VPS beeps every 16 frames, almost four times a second, for as long as
the enemy is near. A pulse on every beep would buzz for the whole approach and drown out the moment
the enemy arrives. So the port gives one tap as the near warning starts, and gives another only after
the warning has been quiet for two seconds. That keeps the tap as a warning, and leaves the strong
rumbles for the kill and the death. Whether it adds to the tension has to be felt on a real gamepad,
which has not been done yet.

## The gun

Hold A and Laura raises the gun and charges it; its charge sound comes a third of a second in. Let go
before about two seconds, and the shot is weak and hurts nothing. Let go between about two and four
and a third seconds, and it is the charged shot, which kills an enemy in front of her (within 45°)
and within two cells. Hold it longer, and the charge dies away by itself in a weak shot.

## How it knows

- **The shots** come through the game's routine that asks for a sound, `RequestSound` at `0x060312B4`
  (the sound's number in r4). The port watches it without changing it and looks at who asked. The
  gun's code asks for the weak shot's sound (5) from `0x06026AD4`, and for the charged shot's (6)
  from `0x06026972`. It is the same program on every disc, so this holds in the training and in the
  story.
- **The VPS** comes through the routine the corridors play their placed sounds with, at `0x0603144C`.
  For each enemy, the routine for its nearness plays where it is from Laura's facing (sound 11 ahead,
  12 to a side, 13 behind). Within two cells it adds the near warning (sound 14), asked from
  `0x06027412`.
- **An enemy killed** is read once a frame. The enemies are 16 records of 64 bytes at `0x06084590`.
  The game's hit test (`0x0602D3F8`) sets a record's state word (+2) to 4 when a charged shot kills
  that enemy, and empties the record once the enemy has faded.
- **Laura's death** is read once a frame too. The corridors' record of play at `0x060881F2` holds the
  game event under way at +4. The routine for an enemy's nearness sets it to 2, Laura's death, when an
  enemy reaches her. The game then shows GAMEOVER.AVI in the story, and YOU DIED in the training.

A saved state loaded is taken as it is: one loaded after a kill or a death is not taken for one, and
the VPS's tap may come again. Frames run ahead (Run-ahead in the menu) are not watched. All of it is in
`games/enemyzero/src/rumble.cpp`, and the addresses are in `games/enemyzero/src/enemyzero.h`.

The watching changes nothing in the game. Both routines are left to run as they are, and the reads
change nothing.

## Checking it

`SATRECOMP_RUMBLE_LOG=1` prints what is asked of the gamepad, and `EZ_SOUND_LOG=1` every sound asked
for, with the code that asked. Seen in runs with no window, on translated code:

- **In the training,** with the enemy moved near Laura in a save state, she charged and fired at it:
  the VPS's tap, the charged shot, then the kill (its state turned to 4 and the enemy faded; "OK", then
  the next level's card). With the enemy left to reach her: the VPS's tap, then the death ("YOU
  DIED"). With no enemy near: a charged shot alone. The training recording's 14 shots are all weak
  ones (A let go too soon), and it gives 14 taps and nothing else.
- **In the story,** in the corridor at Disc 1's end, with its enemy moved two cells from Laura: the
  VPS's tap at once, then the death when the enemy reached her, 120 frames on. Then GAMEOVER.AVI (the
  film read from its place on the disc) and the title.

None of it has been felt on a real gamepad.
