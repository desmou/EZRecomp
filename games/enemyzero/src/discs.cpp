// SPDX-License-Identifier: GPL-3.0-only
// Enemy Zero's four discs (docs/DISCS.md): which one the game asks for, so that the port puts it in by itself.
// Whenever the game needs another disc it shows its ATTENTION screen ("This is disc 2. Insert disc 1 to begin."):
// Disc 0's title after START, NEW GAME or LOAD on a disc the story is not on, and the end of a disc ("Insert disc
// 2.", after it has saved). It then waits for the tray to open, goes to the CD player (SYS_EXECDMP) and the player
// starts the new disc from there. The port changes the disc once that screen has been up long enough to read.
#include "enemyzero.h"
#include "game.h"
#include "parts.h"
#include <cstdint>

namespace enemyzero {
namespace {

// How long that screen stays before the port changes the disc (frames: 2.5 seconds)
constexpr int kReadingTime = 150;

int g_waiting;

// The disc the story is on, by its scene (2-4: Disc 1 to Disc 3)
int SceneDisc() {
    const uint32_t scene = satrecomp::Ram32(kScene);
    return scene < kSceneDisc2 ? 2 : scene < kSceneDisc3 ? 3 : 4;
}

// Whether the ATTENTION screen is up and waiting for the disc
bool Attention() {
    if (satrecomp::Ram16(kMode) != kModeTitle) {
        return false;
    }
    const uint16_t screen = satrecomp::Ram16(kTitleScreen), step = satrecomp::Ram16(kTitleStep);
    return (screen == kScreenTitle && (step == kTitleAttention || step == kTitleAttentionDisc0)) ||
           (screen == kScreenDiscEnd && step == kDiscEndAttention);
}

int WantedDisc() {
    if (Attention()) {
        if (++g_waiting < kReadingTime) {
            return 0;
        }
        // (Disc 0 always leads to Disc 1; the others to the disc of the scene the story is in, if it is not in the drive)
        const int disc = satrecomp::Ram16(kDiscNumber);
        const int wanted = disc == 1 ? 2 : SceneDisc();
        return wanted != disc ? wanted : 0;
    }
    g_waiting = 0;
    return 0;
}

} // namespace

void RegisterDiscs() {
    satrecomp::TheGame().wantedDisc = WantedDisc;
}

} // namespace enemyzero
