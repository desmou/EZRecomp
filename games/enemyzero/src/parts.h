// SPDX-License-Identifier: GPL-3.0-only
// The parts of the game's own sources: each registers the routines it replaces and what else it has.
#pragma once

namespace enemyzero {

void RegisterDiscs();    // discs.cpp: which disc the game asks for
void RegisterControls(); // controls.cpp: the 3D Control Pad
void RegisterRumble();   // rumble.cpp: the gamepad shakes
void RegisterMotion();   // motion.cpp: smooth motion in the corridors (a trial)
void RegisterWidescreen(); // widescreen.cpp: the corridors' view at 16:9
void RegisterZoom();       // zoom.cpp: the box the game shows everything in, shown larger

} // namespace enemyzero
