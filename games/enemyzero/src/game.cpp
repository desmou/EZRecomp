// SPDX-License-Identifier: GPL-3.0-only
// What the port has of its own for Enemy Zero: the toolkit calls RegisterGame before the machine starts.
#include "game.h"
#include "lift.h"
#include "parts.h"
#include <cstdio>
#include <cstdlib>

namespace satrecomp {
namespace {

// For the player's first setup (scripts/build_game.py): with EZ_FRAME_PROGRESS set, a line `frame N` every
// that many frames, so that the setup can say how far the input recording has got. Nothing otherwise.
unsigned long long g_framesRun, g_every;

void CountFrame() {
    if (++g_framesRun % g_every == 0) {
        std::printf("frame %llu\n", g_framesRun);
        std::fflush(stdout);
    }
}

} // namespace

void RegisterGame() {
    static bool registered = false;
    if (registered) {
        return; // (the toolkit can call it twice: the lifts and the frame hook are registered once)
    }
    registered = true;
    // (first: the parts that watch every frame keep the hook they find and call it)
    if (const char *every = std::getenv("EZ_FRAME_PROGRESS")) {
        g_every = std::strtoull(every, nullptr, 10);
        if (g_every > 0) {
            TheGame().frame = CountFrame;
        }
    }
    enemyzero::RegisterDiscs();
    enemyzero::RegisterControls();
    enemyzero::RegisterRumble();
    enemyzero::RegisterMotion();
    enemyzero::RegisterWidescreen();
    enemyzero::RegisterZoom();
}

} // namespace satrecomp
