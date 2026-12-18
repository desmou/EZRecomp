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
// Mode 8 is the corridors, the story's and the training's (on Disc 0, whose training menu is mode 8 as well); 3 a film
constexpr uint16_t kModeCorridors = 8;
// The title's part of the program shows one of its screens (a word: 1 the title, 9 the end of a disc) and keeps that
// screen's step in the word after it. The ATTENTION screen ("This is disc 2. Insert disc 1 to begin.", "Insert disc
// 2.") is drawn and waiting at: the title's step 36 on Disc 0, after its START; the title's step 35 on the others,
// after NEW GAME or LOAD on a disc the story is not on; the end of a disc's step 6, once the game has saved.
constexpr uint32_t kTitleScreen = 0x0607D194, kTitleStep = 0x0607D196;
constexpr uint16_t kScreenTitle = 1, kScreenRecorder = 2, kScreenDiscEnd = 9;
constexpr uint16_t kTitleAttention = 35, kTitleAttentionDisc0 = 36, kDiscEndAttention = 6;
// Where the story is: the scene the game is in (a long: each view of a room, each part of the corridors), kept in the
// save. The end of a disc puts the story in a scene of its own, 0xB4 at Disc 1's end and 0x121 at Disc 2's, then
// saves and asks for the next disc; the game's title starts a disc's part only from that scene (0x0600EDB8: 0 on
// Disc 1, 0xB4 on Disc 2, 0x121 on Disc 3: the part's first event then moves the story to the part's own scenes)
// and goes on in the scene a save holds otherwise. The port takes the disc a scene wants by those numbers.
constexpr uint32_t kScene = 0x0607CF90;

// --- The picture (zoom.cpp, widescreen.cpp) ---------------------------------------------------------------------
//
// The game shows its films, its rooms and its corridors inside a box of 288 by 144 dots, 32 in from the sides of its
// 352 by 224 picture and 40 down, black round it. Only the titles (the logo and their menus) and the training (its
// menu, and the TRAINING MODE banner over the view's top edge) draw beyond it: seen in every 20th frame of the three
// recordings and of save states through the later scenes.
constexpr int kBoxX = 32, kBoxY = 40, kBoxWidth = 288, kBoxHeight = 144;
constexpr uint32_t kSceneDisc2 = 0xB4, kSceneDisc3 = 0x121;

// --- Laura, her gun and the enemies (rumble.cpp) ---------------------------------------------------------------
//
// Laura's record in the corridors: a word of state first, whose bits 16-19 are the gun's (1 while A is held and the
// gun is up, 2 after a weak shot, 4 after a charged one) and whose bit 20 is set the frame a charged shot leaves;
// her position at +0x2C (x) and +0x34 (z), 16.16, a corridor's cell 256.0.
constexpr uint32_t kLaura = 0x06083E30;
constexpr uint32_t kLauraX = 0x06083E5C, kLauraZ = 0x06083E64;
// The gun: A held raises it and charges it. Let go before about 120 frames, or held past about 260, it gives a
// weak shot that hurts nothing (sound 5); let go in between, the charged shot (sound 6), which kills an enemy in
// front of Laura (within 45 degrees) and within two cells.
//
// The enemies: sixteen records of 0x40 bytes, a word that is not 0 while the record is in use, a word of state at
// +2 (2 while it comes for Laura; the hit test at 0x0602D3F8 sets 4 when a charged shot kills it, and the record is
// emptied once it has gone), its position at +0x10 (x) and +0x18 (z).
constexpr uint32_t kEnemies = 0x06084590, kEnemySize = 0x40, kEnemyCount = 16;
constexpr uint16_t kEnemyKilled = 4;
// The game's record of play in the corridors: at +4 a word, the game event under way (26 on the walk to the Summer
// tower at Disc 1's end; 1 in the training), which the routine for an enemy's nearness (the VPS's sounds, below)
// sets to 2, Laura's death, when an enemy reaches her (0x0602742E in the story, 0x0602744A in the training). The
// game then shows her death: GAMEOVER.AVI in the story, YOU DIED in the training.
constexpr uint32_t kPlay = 0x060881F2;
constexpr uint16_t kEventDeath = 2;

// --- SGL's 3D (widescreen.cpp) ----------------------------------------------------------------------------------
//
// The game's 3D is SGL's (its work at the top of work RAM, 0x060FFC00, which its code reads through GBR). As it
// puts each corner on the screen, it marks the corner out of the view when it is farther from the window's centre
// than half the window's width (or height) and kSglMargin's dots more (0x06057216 to 0x060572E6), and it leaves out
// a polygon whose corners are all out. SGL sets the margin once as it starts: 50, the window 288 by 144 around the
// centre of the corridors' view. (Not written again in the corridors: no code wrote it over 200 frames of one.)
constexpr uint32_t kSglMargin = 0x060FFF88;
constexpr uint32_t kSglMarginGame = 50, kSglMarginMost = 512;

// --- Sounds (rumble.cpp) --------------------------------------------------------------------------------------
//
// RequestSound(number r4, volume r5): sets the sound's request in the table at 0x060726C0 (three bytes a sound: the
// request, the bank, the song), which the sound manager (0x0603197C) plays at the end of the frame through the
// sound library's sequence start (0x06037380). Who asks says what happened (the return address, PR):
constexpr uint32_t kRequestSound = 0x060312B4, kRequestSoundSize = 0x38;
constexpr uint64_t kRequestSoundHash = 0x5EDEE63485EFC88Cull;
// PlaySound(number r4, volume r5): the same request, for the sounds the corridors play by where things are
constexpr uint32_t kPlaySound = 0x0603144C, kPlaySoundSize = 0x30;
constexpr uint64_t kPlaySoundHash = 0x634D06C0E67657B6ull;
// The VPS: each frame, for each enemy, the routine for its nearness plays where it is from Laura's facing (sound 11 in
// front, 12 to a side, 13 behind; asked from 0x060273FA), and within two cells the near warning, every 16 frames
// (sound 14, asked from kNearCaller)
constexpr uint32_t kNearCaller = 0x06027416;
constexpr uint32_t kNearSound = 14;
constexpr uint32_t kWeakShotCaller = 0x06026AD8; // sound 5: a weak shot (A let go too soon, or held too long)
constexpr uint32_t kShotCaller = 0x06026976;     // sound 6: the charged shot
// Others seen: 0x06025EAE footsteps (sounds 0-3); 0x06026918 the gun charging (4, about 19 frames after A);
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
