// SPDX-License-Identifier: GPL-3.0-only
// Widescreen (experimental, docs/WIDESCREEN.md). The game draws the corridors' 3D with the VDP1 inside a user
// clipping rectangle 32 dots in from the picture's sides (32,40 to 320,184 of 352 by 224: a wide view framed in
// black). So the toolkit widens that rectangle with the picture, keeping its distance from the sides, and keeps the
// rest of the VDP1's work (the training's map, Laura's gun, the words over the view) where the 4:3 picture has it
// (Game::wideViewClip). A frame with the view is shown wide; the rest (the title, the menus, the films, the rooms'
// pictures, which were made beforehand at their size) in 4:3 with black at the sides.
//
// The 3D is SGL's, which leaves out a polygon whose corners are all beyond the window by more than a margin
// (enemyzero.h, kSglMargin): in the ship's corridors, walls and ceilings at the wide picture's sides went missing.
// So with a wide picture the margin is made larger by as many dots as the picture is wider at each side, and the
// polygons there are drawn; with a 4:3 picture it is the game's.
//
// With a 4:3 picture nothing here does anything: the game runs as it is.
#include <cmath>
#include <cstdint>

#include "enemyzero.h"
#include "game.h"
#include "parts.h"

namespace enemyzero {

namespace {
    void (*g_frameBefore)() = nullptr;

    // The dots a side that a wide picture shows beyond the game's 352 (0: the picture is 4:3)
    uint32_t WideDots() {
        const float wider = satrecomp::PictureAspect() / (4.0f / 3.0f) - 1.0f;
        return wider > 0.01f ? static_cast<uint32_t>(std::lround(352.0f * wider / 2.0f)) : 0;
    }

    // Each frame: SGL's margin, the game's with a 4:3 picture, wider with a wide one. (Only once SGL has set it: a
    // value that is not the game's, or the game's widened, is left alone.)
    void WidenMargin() {
        const uint32_t now = satrecomp::Ram32(kSglMargin);
        if (now < kSglMarginGame || now > kSglMarginGame + kSglMarginMost) {
            return;
        }
        const uint32_t wanted = kSglMarginGame + WideDots();
        if (now != wanted) {
            satrecomp::SetRam32(kSglMargin, wanted);
        }
    }

    void EachFrame() {
        if (g_frameBefore) {
            g_frameBefore();
        }
        WidenMargin();
    }
} // namespace

void RegisterWidescreen() {
    satrecomp::Game &game = satrecomp::TheGame();
    game.wideExperimental = true;
    game.wideViewClip = 40; // (the game's view is 32 dots in at each side)
    g_frameBefore = game.frame;
    game.frame = EachFrame;
}

} // namespace enemyzero
