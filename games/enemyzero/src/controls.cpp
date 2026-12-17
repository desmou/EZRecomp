// SPDX-License-Identifier: GPL-3.0-only
// Enemy Zero's controls (docs/CONTROLS.md): the 3D Control Pad, which the game reads (peripheral E in its header).
// It asks for the analog pad's id (0x16) where it reads the pad: the pad's data at [0x0604ECA8], the id, the buttons
// at +4, the stick's X and Y at +8 and +9. In analog mode the stick walks and turns Laura in the corridors and the
// D-pad there does nothing; in the rooms and the menus the D-pad works in either mode. The port plugs in a 3D Control
// Pad as the Control pad setting says (the toolkit's Port::AnalogPad), and nothing of the game is changed for it.
#include "game.h"
#include "parts.h"

namespace enemyzero {

void RegisterControls() {
    satrecomp::TheGame().analogPad = "In Enemy Zero, in analog mode the stick walks and turns Laura in the corridors, and "
                                     "the D-pad there does nothing; in the rooms and the menus the D-pad works either way.";
}

} // namespace enemyzero
