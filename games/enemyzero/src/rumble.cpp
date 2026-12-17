// SPDX-License-Identifier: GPL-3.0-only
// Rumble (docs/RUMBLE.md): the gamepad shakes when Laura fires her gun, harder when it was charged, and hard when
// she holds the charge too long and it discharges.
//
//   Shot fired before the gun was charged   light, 0.1 s
//   Shot fired charged                      medium, 0.18 s
//   The charge held too long: discharged    strong, 0.5 s
//
// The Saturn's pad had no motor, so the game never asks for this. Each moment is caught where the game's code asks
// for its sound: RequestSound (the sound's number in r4) is left to run as it is, and its caller says what happened
// (the gun's code asks for the shot at kShotCaller and the discharge at kDischargeCaller, whichever scene it is in:
// enemyzero.h). Whether the shot was charged is the gun's count while A was held, read once a frame (the record at
// kGun: the game asks for the charge's sound at kCharged, and the shot then is a charged one). A save state loaded
// starts that count again, so that a state loaded with the gun up is not taken for a charge.
//
// Not yet: Laura hurt or killed, an enemy killed, the VPS's pulse. They come in the story past where the recordings
// reach (docs/RUMBLE.md).
#include <cstdint>
#include <iterator>

#include "enemyzero.h"
#include "game.h"
#include "lift.h"
#include "parts.h"

namespace enemyzero {

namespace {
    uint64_t g_loads = 0;
    uint16_t g_charge = 0; // (the gun's count the last frame it was up)
    void (*g_frameBefore)() = nullptr;

    bool RequestSoundRumble(satrecomp::Guest &guest) {
        if (satrecomp::RunningAhead()) {
            return false;
        }
        if (guest.PR() == kShotCaller) {
            if (g_charge >= kCharged) {
                satrecomp::Rumble(0, 0.45f, 0.6f, 180);
            } else {
                satrecomp::Rumble(0, 0.0f, 0.35f, 100);
            }
            g_charge = 0;
        } else if (guest.PR() == kDischargeCaller) {
            satrecomp::Rumble(0, 1.0f, 0.8f, 500);
            g_charge = 0;
        }
        return false; // (the game's own code runs: nothing is changed)
    }

    void Watch() {
        if (satrecomp::RunningAhead()) {
            return;
        }
        const uint64_t loads = satrecomp::StateLoads();
        if (loads != g_loads) {
            g_loads = loads;
            g_charge = 0;
            return;
        }
        if (((satrecomp::Ram32(kLaura) >> 16) & 0xF) == kGunUp) {
            g_charge = satrecomp::Ram16(kGun + 2);
        }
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
    };
    RegisterLifts(lifts, std::size(lifts));
    Game &game = TheGame();
    game.rumble = "The gamepad shakes when Laura fires her gun, harder when it was charged, and hard when the charge is held "
                  "too long and discharges. The Saturn's pad had no motor: this is added. For a gamepad that can rumble; on "
                  "until turned off here.";
    g_frameBefore = game.frame;
    game.frame = AfterFrame;
}

} // namespace enemyzero
