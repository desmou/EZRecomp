# Controls

The keys and gamepad buttons are those of the other Saturn ports made with satrecomp (Shining the Holy
Ark Recomp's and Mega Man 8 Recomp's), until you change them: the port's own menu (Esc while playing)
has the keys and gamepads, and the launcher's Controls page shows the layout.

## What each button does

Enemy Zero has two kinds of scenes, and some buttons do different things in each: the corridors, where
Laura walks in 3D and the enemies are heard but not seen, and the rooms, where she goes from one view to
the next and looks at things.

| Saturn | Keyboard | Gamepad | In the corridors | In the rooms |
| --- | --- | --- | --- | --- |
| D-pad | Arrow keys | D-pad | Walk and turn | Go to the next view, look around |
| 3D Control Pad stick | | Left stick | Walk and turn (analog mode) | As the D-pad |
| Start | Enter | Start | | |
| A | Z | West (X on an Xbox pad) | Draw and fire the gun | Examine; use the item chosen |
| B | X | South (A) | Hold to run | |
| C | C | East (B) | With up or down: look up, or at the floor | |
| X, Y | A, S | Left shoulder, north (Y) | Step sideways | |
| Z | D | Right shoulder | | |
| L, R | Q, E | Left and right triggers | Turn round quickly | Bring up the items and choose one |

Start chooses on the title and in its menus. Nothing has been found yet that Start or Z does during
play; this table will say when something is. The rest is what the game was seen to do in the port's
tests and what players' guides say of the US release.

While playing: Esc opens the menu, F11 switches full screen, F12 saves a picture, F5 and F9 save and
load a state, and P pauses.

## The 3D Control Pad

The game reads the Saturn's 3D Control Pad (its header lists peripheral `E`), and the port can plug one
in. Its stick is your gamepad's left stick, and its two analog triggers are the gamepad's triggers.

What Enemy Zero does with it: in analog mode the stick walks and turns Laura in the corridors, and the
D-pad there does nothing. In the rooms and the menus the D-pad works
in either mode, and the stick works as it does. The game reads L and R as buttons, as on the control pad:
the triggers' analog travel was not seen to do anything.

The 3D Control Pad has a switch for its mode, and the game reads which mode it is in every time it reads
the pad, so a player could flip it mid-game. **Controller** (until 0.1.1 **Control pad**), on the menu's **Game › Controls**
page, says what the Saturn has plugged in (since 0.1.2 a choice made before goes back to Automatic once):

| Choice | What is plugged in |
| --- | --- |
| Automatic (the first choice) | The 3D Control Pad, its switch set by what you last used: the left stick puts it in analog mode, the D-pad or an arrow key in digital mode. Walk with either, and the other takes over when you use it. |
| Saturn pad | The Saturn's own control pad. The left stick works as its D-pad, as in the other ports. |
| 3D Control Pad | The 3D Control Pad, always in analog mode. The D-pad then does nothing in the corridors, as on a Saturn. |

A keyboard player is in digital mode all along, whichever is chosen but the last. Each player has their
own pad and switch.

Input recordings are button presses only, so they always play with the control pad: the setting is not
used while one plays or is made.

## Buttons pressed together

There are none to add (`game.cfg`'s `combos`). Looking up or down is C held with a direction, and a
combined button can only hold buttons, not directions; the game asks for no two buttons at once.

## For developers

- The toolkit's part: `machine/machine.h`'s `readAnalog`, asked when the game reads the pads; the
  SMPC's report is then the 3D Control Pad's (`0x16`, six bytes: the two of buttons, X, Y, R, L) in place
  of the control pad's (`0x02`, two bytes). `Game::analogPad` (`runtime/game.h`) offers the setting;
  `Port::AnalogPad` and the frontend's `ReadAnalog` decide what is plugged in and what it reads.
- This game's part is one line: `games/enemyzero/src/controls.cpp` says the game reads the pad, and what
  the stick does in it. Nothing of the game is changed.
- `SATRECOMP_3D_PAD=XX,YY[,RR,LL]` (hex) plugs a 3D Control Pad into port 1 for a test, its stick and
  triggers held there all along, a recording playing or not: `80,00` holds the stick forward.

## Not yet seen

- A real gamepad's stick and triggers on the port, and how Automatic's switching feels to play: the tests
  so far hold the stick at fixed places in the training maze.
- How fast Laura walks with the stick half pushed, against fully: both walk.
