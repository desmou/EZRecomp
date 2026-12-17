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
// (the gun's code asks for the shot at kShotCaller and the discharge at kDischargeCaller, whichever scene it is in).
// Whether the shot was charged is the gun's count while A was held, read once a frame (the record at kGun: the game
// asks for the charge's sound at kCharged, and the shot then is a charged one). A save state loaded starts that count
// again, so that a state loaded with the gun up is not taken for a charge.
//
// Not yet: Laura hurt or killed, an enemy killed, the VPS's pulse. They come in the story past where the recordings
// reach (docs/RUMBLE.md).
#include <cstdint>
#include <iterator>

#include "game.h"
#include "lift.h"
#include "parts.h"

namespace enemyzero {

namespace {
    // RequestSound(number r4, volume r5): sets the sound's request in the table at 0x060726C0, which the sound
    // manager (0x0603197C) plays at the end of the frame
    constexpr uint32_t kRequestSound = 0x060312B4, kRequestSoundSize = 0x38;
    constexpr uint64_t kRequestSoundHash = 0x5EDEE63485EFC88Cull;
    constexpr uint32_t kShotCaller = 0x06026AD8;      // (the return address of the gun's call for the shot, sound 5)
    constexpr uint32_t kDischargeCaller = 0x06026976; // (the charge held too long, sound 6)
    // The gun: its state in bits 16-19 of the word at kGunState (1 while A is held and the gun is up), and the
    // count of its state, a 16-bit word at kGun + 2 (one every other frame: the game runs at 30)
    constexpr uint32_t kGunState = 0x06083E30, kGun = 0x06088200;
    constexpr uint32_t kGunUp = 1;
    constexpr uint16_t kCharged = 8; // (the count at which the game asks for the charge's sound, 4)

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
        if (((satrecomp::Ram32(kGunState) >> 16) & 0xF) == kGunUp) {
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
