// SPDX-License-Identifier: GPL-3.0-only
// Enemy Zero's four discs (docs/DISCS.md): which one the game asks for, so that the port puts it in by itself.
// Disc 0 (the opening, training and staff list) ends at its title's START, a screen saying "Insert disc 1 to
// begin game": the game then waits for the tray to open, goes to the CD player (SYS_EXECDMP) and the player
// starts disc 1 from there. The port changes the disc once that screen has been up long enough to read.
#include "game.h"
#include "parts.h"
#include <cstdint>

namespace enemyzero {
namespace {

// The game's mode (its main loop's dispatch: 6 the title screen) and the number of the disc it was started from
// (1-4, as the disc header's "CD-n/4"), which the game keeps beside it; both found by comparing memory after each
// disc's start.
constexpr uint32_t kMode = 0x06097714;
constexpr uint32_t kDiscNumber = 0x06097716;
constexpr uint16_t kModeTitle = 6;
// The title screen's own step (disc 0's title: 0x0600EF14): 36 once the "insert disc 1" screen is drawn and
// waiting
constexpr uint32_t kTitleStep = 0x0607D196;
constexpr uint16_t kTitleInsertDisc1 = 36;
// How long that screen stays before the port changes the disc (frames: 2.5 seconds)
constexpr int kReadingTime = 150;

int g_waiting;

int WantedDisc() {
    if (satrecomp::Ram16(kMode) == kModeTitle && satrecomp::Ram16(kDiscNumber) == 1 &&
        satrecomp::Ram16(kTitleStep) == kTitleInsertDisc1) {
        if (++g_waiting >= kReadingTime) {
            return 2;
        }
        return 0;
    }
    g_waiting = 0;
    return 0;
}

} // namespace

void RegisterDiscs() {
    satrecomp::TheGame().wantedDisc = WantedDisc;
}

} // namespace enemyzero
