// SPDX-License-Identifier: GPL-3.0-only
// Zoom (the Display page's, off unless chosen; docs/WIDESCREEN.md, Zoom). Enemy Zero shows its films, rooms and
// corridors inside a box of 288 by 144 dots with black round it (enemyzero.h, kBoxX). With Zoom on, the toolkit shows
// that box as large as the picture's shape lets it (Game::zoomView): as wide as a 4:3 picture, about as tall as a 16:9
// one. The screens that draw beyond the box are shown whole: the titles and their menus, and the training. The voice
// recorder, the ATTENTION screens and the end of a disc are in the title's part of the program but keep to the box.
//
// It only reads the game's memory: the game runs the same with it on or off.
#include <cstdint>

#include "enemyzero.h"
#include "game.h"
#include "parts.h"

namespace enemyzero {

namespace {
    // The box, unless the frame just run is one of the screens that draw beyond it
    bool ZoomView(int &x, int &y, int &w, int &h) {
        const uint16_t mode = satrecomp::Ram16(kMode);
        if (mode == kModeTitle) {
            const uint16_t screen = satrecomp::Ram16(kTitleScreen), step = satrecomp::Ram16(kTitleStep);
            const bool boxed = screen == kScreenRecorder || screen == kScreenDiscEnd ||
                               (screen == kScreenTitle && (step == kTitleAttention || step == kTitleAttentionDisc0));
            if (!boxed) {
                return false;
            }
        } else if (mode == kModeCorridors && satrecomp::Ram16(kDiscNumber) == 1) {
            return false; // (the training: Disc 0's corridors)
        }
        x = kBoxX;
        y = kBoxY;
        w = kBoxWidth;
        h = kBoxHeight;
        return true;
    }
} // namespace

void RegisterZoom() {
    satrecomp::Game &game = satrecomp::TheGame();
    game.zoomView = ZoomView;
    game.zoomAcross = 352;
}

} // namespace enemyzero
