// SPDX-License-Identifier: GPL-3.0-only
// Widescreen (experimental, docs/WIDESCREEN.md). The game draws the corridors' 3D with the VDP1 inside a user
// clipping rectangle 32 dots in from the picture's sides (32,40 to 320,184 of 352 by 224: a wide view framed in
// black). So the toolkit widens that rectangle with the picture, keeping its distance from the sides, and keeps the
// rest of the VDP1's work (the training's map, Laura's gun, the words over the view) where the 4:3 picture has it
// (Game::wideViewClip). A frame with the view is shown wide; the rest (the title, the menus, the films, the rooms'
// pictures, which were made beforehand at their size) in 4:3 with black at the sides.
//
// With a 4:3 picture nothing here does anything: the game runs as it is.
#include "game.h"
#include "parts.h"

namespace enemyzero {

void RegisterWidescreen() {
    satrecomp::Game &game = satrecomp::TheGame();
    game.wideExperimental = true;
    game.wideViewClip = 40; // (the game's view is 32 dots in at each side)
}

} // namespace enemyzero
