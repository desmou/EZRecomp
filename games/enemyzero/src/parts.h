// SPDX-License-Identifier: GPL-3.0-only
// The parts of the game's own sources: each registers the routines it replaces and what else it has.
#pragma once

namespace enemyzero {

void RegisterDiscs();    // discs.cpp: which disc the game asks for
void RegisterControls(); // controls.cpp: the 3D Control Pad
void RegisterRumble();   // rumble.cpp: the gamepad shakes

} // namespace enemyzero
