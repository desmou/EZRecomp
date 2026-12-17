// SPDX-License-Identifier: GPL-3.0-only
// Rumble (docs/RUMBLE.md): the gamepad shakes when Laura fires her gun (harder for a charged shot), when a charged
// shot kills an enemy, when an enemy reaches her and she dies, and once when the VPS's near warning starts.
//
//   A weak shot (A let go too soon, or held too long)   a tap of the small motor, 0.05 s
//   The charged shot                                    light, 0.1 s
//   An enemy killed                                     strong, 0.6 s
//   Laura caught by an enemy: she dies                  strongest, 1.2 s
//   The VPS's near warning starts (an enemy within two  a tap of the small motor, 0.06 s, once: not again until
//   cells)                                              the warning has been quiet for two seconds
//
// The strengths and lengths are Mega Man 8 Recomp's: its tap when a shot destroys something, its full-charged shot,
// its life lost, its boss beaten and its boss hit.
//
// The Saturn's pad had no motor, so the game never asks for this. The shots and the VPS are caught where the game's
// code asks for their sounds: RequestSound and PlaySound (the sound's number in r4) are left to run as they are, and
// the caller says what happened (enemyzero.h). An enemy killed and Laura caught are read once a frame: an enemy's
// state turning to kEnemyKilled, and the game event (kPlay + 4) turning to Laura's death (kEventDeath). A save state
// loaded takes what it holds as it is, so that a state loaded after a kill or a death is not taken for one; frames run
// ahead are not watched.
//
// Laura is not hurt in Enemy Zero: an enemy that reaches her kills her. The VPS's near warning sounds every 16 frames
// while an enemy is near; a pulse on each would shake almost four times a second for the whole approach, so it is
// given once, as the warning starts.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>

#include "enemyzero.h"
#include "game.h"
#include "lift.h"
#include "parts.h"

namespace enemyzero {

namespace {
    uint64_t g_loads = ~0ull;
    uint16_t g_enemyState[kEnemyCount] = {};
    uint16_t g_event = 0;
    uint64_t g_nearLast = 0; // (the frame of the last near warning; 0: none since the start or a state loaded)
    void (*g_frameBefore)() = nullptr;

    // (developers: EZ_SOUND_LOG=1, each sound asked for, with the code that asked)
    void Log(const char *routine, satrecomp::Guest &guest) {
        static const bool log = getenv("EZ_SOUND_LOG") != nullptr;
        if (log) {
            fprintf(stderr, "%s %u from %08X at frame %llu\n", routine, static_cast<unsigned>(guest.R(4)), guest.PR(),
                    static_cast<unsigned long long>(satrecomp::FrameNumber()));
        }
    }

    bool RequestSoundRumble(satrecomp::Guest &guest) {
        if (satrecomp::RunningAhead()) {
            return false;
        }
        Log("sound", guest);
        if (guest.PR() == kWeakShotCaller) {
            satrecomp::Rumble(0, 0.0f, 0.3f, 50);
        } else if (guest.PR() == kShotCaller) {
            satrecomp::Rumble(0, 0.3f, 0.2f, 100);
        }
        return false; // (the game's own code runs: nothing is changed)
    }

    bool PlaySoundRumble(satrecomp::Guest &guest) {
        if (satrecomp::RunningAhead()) {
            return false;
        }
        Log("play", guest);
        if (guest.PR() == kNearCaller && guest.R(4) == kNearSound) {
            const uint64_t frame = satrecomp::FrameNumber();
            if (g_nearLast == 0 || frame > g_nearLast + 120) {
                satrecomp::Rumble(0, 0.0f, 0.25f, 60);
            }
            g_nearLast = frame;
        }
        return false;
    }

    void Watch() {
        if (satrecomp::RunningAhead()) {
            return;
        }
        uint16_t states[kEnemyCount];
        for (uint32_t i = 0; i < kEnemyCount; i++) {
            const uint32_t record = kEnemies + i * kEnemySize;
            states[i] = satrecomp::Ram16(record) != 0 ? satrecomp::Ram16(record + 2) : 0;
        }
        const uint16_t event = satrecomp::Ram16(kPlay + 4);
        const uint64_t loads = satrecomp::StateLoads();
        const bool fresh = loads != g_loads;
        if (fresh) {
            g_loads = loads;
            g_nearLast = 0;
        } else {
            for (uint32_t i = 0; i < kEnemyCount; i++) {
                if (states[i] == kEnemyKilled && g_enemyState[i] != kEnemyKilled) {
                    satrecomp::Rumble(0, 1.0f, 0.7f, 600);
                }
            }
            if (event == kEventDeath && g_event != kEventDeath) {
                satrecomp::Rumble(0, 1.0f, 0.8f, 1200);
            }
        }
        for (uint32_t i = 0; i < kEnemyCount; i++) {
            g_enemyState[i] = states[i];
        }
        g_event = event;
    }

    void AfterFrame() {
        if (g_frameBefore) {
            g_frameBefore();
        }
        Watch();
    }
} // namespace

void RegisterRumble() {
    using namespace satrecomp;
    static const Lift lifts[] = {
        {"RequestSound", kRequestSound, kRequestSoundSize, kRequestSoundHash, RequestSoundRumble},
        {"PlaySound", kPlaySound, kPlaySoundSize, kPlaySoundHash, PlaySoundRumble},
    };
    RegisterLifts(lifts, std::size(lifts));
    Game &game = TheGame();
    game.rumble = "The gamepad shakes when Laura fires her gun, harder for a charged shot, hard when the shot kills an enemy "
                  "and long when an enemy reaches her, with a tap when the VPS starts its near warning. The Saturn's pad had "
                  "no motor: this is added. For a gamepad that can rumble; on until turned off here.";
    g_frameBefore = game.frame;
    game.frame = AfterFrame;
}

} // namespace enemyzero
