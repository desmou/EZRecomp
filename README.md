# Enemy Zero Recomp

An unofficial native PC port, in progress, of the Sega Saturn game *Enemy Zero* (USA, 1997, four
discs), made by static recompilation on [satrecomp](https://github.com/tmcleroy/satrecomp). The game's
SH-2 code is translated to C++ ahead of time and runs on satrecomp's own machine: no emulator and no
BIOS image is part of the port.

> **Not ready to play.** The work is under way; [docs/ENHANCEMENTS.md](docs/ENHANCEMENTS.md) says
> where it stands.

**No game files are included.** You need disc images you made from your own *Enemy Zero* (USA)
Saturn discs. This project cannot help you find game files.

## Controls

Keys and gamepad buttons as in the other Saturn ports, until you change them in the port's menu (Esc).
What each does in Enemy Zero, in the corridors (3D, where Laura walks) and in the rooms (from one view to
the next):

| Saturn | Keyboard | Gamepad | In the corridors | In the rooms |
| --- | --- | --- | --- | --- |
| D-pad | Arrow keys | D-pad | Walk and turn | Next view, look around |
| 3D Control Pad stick | | Left stick | Walk and turn | As the D-pad |
| A | Z | West | Draw and fire the gun | Examine; use the item chosen |
| B | X | South | Hold to run | |
| C | C | East | With up or down: look up, or at the floor | |
| X, Y | A, S | Left shoulder, north | Step sideways | |
| L, R | Q, E | Triggers | Turn round quickly | Bring up the items |
| Start | Enter | Start | Choose on the title | |

Z (D, right shoulder) has done nothing yet that the tests have seen. The game reads the Saturn's 3D
Control Pad: with a gamepad, the port plugs one in, in analog mode while you use the left stick and in
digital mode while you use the D-pad (**Control pad** in the menu's Controls page changes that).
[docs/CONTROLS.md](docs/CONTROLS.md) has the details.

## License

GPL-3.0-only (see [LICENSE](LICENSE)); satrecomp's own notices are in `satrecomp/`. *Enemy Zero* is
© 1996, 1997 WARP. An unofficial fan project, not affiliated with or endorsed by Sega or WARP.
