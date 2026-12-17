// SPDX-License-Identifier: GPL-3.0-only
// Enemy Zero (Saturn, USA, MK-81076 V1.001): what its code and memory have been found to be, by reading the
// program as it runs. Addresses are the Saturn's. The program is the same on the four discs, so they hold on each.
#pragma once

#include <cstdint>

namespace enemyzero {

// --- The game's mode and its discs (discs.cpp, docs/DISCS.md) ---------------------------------------------------
//
// The game's mode (its main loop's dispatch: 6 the title screen) and the number of the disc it was started from
// (1-4, as the disc header's "CD-n/4"), which the game keeps beside it; both found by comparing memory after each
// disc's start.
constexpr uint32_t kMode = 0x06097714;
constexpr uint32_t kDiscNumber = 0x06097716;
constexpr uint16_t kModeTitle = 6;
// The title screen's own step: 35 or 36 while the ATTENTION screen is drawn and waiting (36 on Disc 0, after its
// START; 35 on the others' title)
constexpr uint32_t kTitleStep = 0x0607D196;
constexpr uint16_t kTitleAttention = 35, kTitleAttentionDisc0 = 36;
// How far the story has gone: the game's count of its events, kept in the save. A new disc goes on only if the count
// is the one its story starts at (the title's check, 0x0600EDB8): 0 on Disc 1, 0xB4 on Disc 2, 0x121 on Disc 3.
constexpr uint32_t kStory = 0x0607CF90;
constexpr uint32_t kStoryDisc2 = 0xB4, kStoryDisc3 = 0x121;

// --- Laura and her gun (rumble.cpp) ---------------------------------------------------------------------------
//
// Laura's record in the corridors: a word of state first, whose bits 16-19 are the gun's (1 while A is held and the
// gun is up, 2 while it is lowered after a shot, 4 discharged); her position at +0x2C (x) and +0x34 (z), 16.16, a
// corridor's cell 256.0.
constexpr uint32_t kLaura = 0x06083E30;
constexpr uint32_t kLauraX = 0x06083E5C, kLauraZ = 0x06083E64;
constexpr uint32_t kGunUp = 1;
// The gun's record: the count of its state, a word at +2 (one every other frame: the game runs at 30), which the
// game asks for the charge's sound at (kCharged)
constexpr uint32_t kGun = 0x06088200;
constexpr uint16_t kCharged = 8;

// --- Sounds (rumble.cpp) --------------------------------------------------------------------------------------
//
// RequestSound(number r4, volume r5): sets the sound's request in the table at 0x060726C0 (three bytes a sound: the
// request, the bank, the song), which the sound manager (0x0603197C) plays at the end of the frame through the
// sound library's sequence start (0x06037380). Who asks says what happened (the return address, PR):
constexpr uint32_t kRequestSound = 0x060312B4, kRequestSoundSize = 0x38;
constexpr uint64_t kRequestSoundHash = 0x5EDEE63485EFC88Cull;
constexpr uint32_t kShotCaller = 0x06026AD8;      // sound 5: the gun fired (at A's release)
constexpr uint32_t kDischargeCaller = 0x06026976; // sound 6: the charge held too long (about 130 frames of A)
// Others seen: 0x06025EAE footsteps (sounds 0-3); 0x06026918 the gun charging (4, once the count reaches 8);
// 0x0602F86C and 0x0602F8A0 the pause menu (9, 10); 0x0600F1D2, 0x0600F52E, 0x0600F670, 0x0602DC72 the title and
// its menus.

// --- The camera in the corridors (motion.cpp) ------------------------------------------------------------------
//
// Once a picture, the camera routine (0x060254EC) makes the camera's record at 0x060849A0 from Laura's (the pitch,
// turn and roll as words at +2, +4, +6; the eye at +8, the point looked at, 1.0 in front of it, at +0x14; 16.16)
// and hands it to the graphics library's look-at routine, SGL's slLookAt(eye r4, point looked at r5, roll r6),
// which makes the camera's matrix. Called from that routine alone (its return address kLookAtCaller).
constexpr uint32_t kCamera = 0x060849A0;
constexpr uint32_t kLookAt = 0x06056118, kLookAtSize = 0x40;
constexpr uint64_t kLookAtHash = 0xAF7A8972E8137CB9ull;
constexpr uint32_t kLookAtCaller = 0x0602577C;

// --- The 3D Control Pad (controls.cpp) ------------------------------------------------------------------------
//
// The pad's data as the game reads it: a pointer at 0x0604ECA8, to the pad's kind at +0 (0x16 for the 3D Control
// Pad in analog mode, which the game asks for: `cmp/eq #22`), its buttons at +4 and the stick at +8 (x) and +9 (y).
constexpr uint32_t kPadData = 0x0604ECA8;

} // namespace enemyzero
