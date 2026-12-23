// SPDX-License-Identifier: GPL-3.0-only
// Smooth motion (docs/SMOOTH_MOTION.md): the game draws pictures in between its own in the corridors, with the
// camera part of the way. The setting is Frame rate, on the Display tab (Original, 60 fps, 120 fps).
//
// The game makes a picture of its 3D every other frame, in perspective, so nothing of a picture can be moved as a
// whole to make one in between. But a picture of the corridors depends on the camera alone (and on what moves by
// itself, at the game's own rate). So a picture in between is the game's own: the port runs the frames that made
// the newest picture again (an in-between run, runtime/game.h Game::betweenRuns), and when the game hands the
// camera to the library's look-at routine (SGL's slLookAt, at kLookAt: the eye, the point looked at and the roll,
// from the record at kCamera that the camera routine at 0x060254EC makes from Laura's) they are put part of the way
// from the picture before's (LookAt). Which they are is kept here from the frames that count (not those run again,
// nor run ahead), with the frame each camera was made in: by the time the port runs a picture's frames again, the
// game may have made the next picture's camera already, so the camera made in a run is matched with the one made in
// the same frame when it counted, and the one made before that is the picture before's. The port makes pictures in
// between only while the camera has been moving (BetweenWanted).
//
// Tried first behind a switch and made a setting by the maintainer's choice (2026-12-23; docs/ENHANCEMENTS.md,
// step 5), as Shining the Holy Ark Recomp has it (or --features smooth_motion=1 or 2).
//
// EZ_CAMERA_TEST=t (a fraction): every picture is drawn with the camera that much of the way from the picture
// before's, for checking the camera alone (0: each picture as the one before was seen; 1: as the game has it).
// EZ_CAMERA_LOG=path: each camera the game makes, in the frames that count, a line in that file (frame, eye x y z,
// point looked at x y z, roll), and with the feature on whether each new picture gets pictures in between
// ("picture FRAME moved", or still, cut, no camera of its own).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>

#include "enemyzero.h"
#include "game.h"
#include "lift.h"
#include "parts.h"

namespace enemyzero {

using satrecomp::Guest;

namespace {
    // What the camera's matrix is made from (16.16: a cell of the corridors is 256.0, and the point looked at is
    // 1.0 in front of the eye)
    struct Camera {
        int32_t eye[3], target[3];
        uint16_t roll;
        bool operator==(const Camera &) const = default;
    };

    Camera Read(Guest &guest) {
        Camera c;
        for (int i = 0; i < 3; i++) {
            c.eye[i] = static_cast<int32_t>(guest.Read32(guest.R(4) + 4 * i));
            c.target[i] = static_cast<int32_t>(guest.Read32(guest.R(5) + 4 * i));
        }
        c.roll = static_cast<uint16_t>(guest.R(6));
        return c;
    }

    void Write(Guest &guest, const Camera &c) {
        for (int i = 0; i < 3; i++) {
            guest.Write32(guest.R(4) + 4 * i, static_cast<uint32_t>(c.eye[i]));
            guest.Write32(guest.R(5) + 4 * i, static_cast<uint32_t>(c.target[i]));
        }
        guest.R(6) = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(c.roll)));
    }

    int32_t Between(int32_t from, int32_t to, double t) {
        return static_cast<int32_t>(from + std::llround((static_cast<double>(to) - from) * t));
    }
    // (an angle the short way round)
    uint16_t BetweenAngle(uint16_t from, uint16_t to, double t) {
        return static_cast<uint16_t>(from + std::lround(static_cast<int16_t>(to - from) * t));
    }

    Camera Between(const Camera &from, const Camera &to, double t) {
        Camera c;
        for (int i = 0; i < 3; i++) {
            c.eye[i] = Between(from.eye[i], to.eye[i], t);
            c.target[i] = Between(from.target[i], to.target[i], t);
        }
        c.roll = BetweenAngle(from.roll, to.roll, t);
        return c;
    }

    double g_test = -1;    // (EZ_CAMERA_TEST)
    FILE *g_log = nullptr; // (EZ_CAMERA_LOG)
    // The cameras the game made in the frames that count, the last few (by how many there have been), with the
    // frames they were made in
    struct Built {
        uint64_t frame;
        Camera camera;
    };
    constexpr uint64_t kKept = 8;
    Built g_built[kKept];
    uint64_t g_count = 0;
    uint64_t g_pictureFrame = 0; // (the frame the picture before was drawn in: BetweenWanted)
    uint64_t g_loads = 0;

    // From one picture's camera to the next's, a move the camera makes, which a picture in between can show part
    // of the way: not a cut. In the training's corridors a step moves the eye 12.0 a picture (a cell in 21 pictures)
    // and a turn goes at most 4.2 degrees a picture.
    constexpr double kMostMove = 64.0 * 65536;  // (16.16: a quarter of a cell)
    constexpr double kMostTurn = 45;            // degrees
    constexpr uint64_t kMostFramesBetween = 4; // (a picture of the game's takes 2)

    double Length(const int32_t a[3], const int32_t b[3]) {
        double sum = 0;
        for (int i = 0; i < 3; i++) {
            const double d = static_cast<double>(a[i]) - b[i];
            sum += d * d;
        }
        return std::sqrt(sum);
    }

    // The angle between the two views, in degrees
    double ViewTurn(const Camera &a, const Camera &b) {
        double da[3], db[3], la = 0, lb = 0, dot = 0;
        for (int i = 0; i < 3; i++) {
            da[i] = static_cast<double>(a.target[i]) - a.eye[i];
            db[i] = static_cast<double>(b.target[i]) - b.eye[i];
            la += da[i] * da[i];
            lb += db[i] * db[i];
            dot += da[i] * db[i];
        }
        if (la == 0 || lb == 0) {
            return 0;
        }
        return std::acos(std::clamp(dot / std::sqrt(la * lb), -1.0, 1.0)) * 180 / 3.14159265358979323846;
    }

    double AngleTurn(uint16_t a, uint16_t b) {
        return std::abs(static_cast<int16_t>(b - a)) * 360.0 / 65536;
    }

    bool Smooth(const Built &from, const Built &to) {
        const Camera &a = from.camera, &b = to.camera;
        if (to.frame - from.frame > kMostFramesBetween || a == b) {
            return false; // (not the picture before's, or nothing moved)
        }
        return Length(a.eye, b.eye) <= kMostMove && ViewTurn(a, b) <= kMostTurn && AngleTurn(a.roll, b.roll) <= kMostTurn;
    }

    // The camera's matrix is about to be made
    bool LookAt(Guest &guest) {
        if (guest.PR() != kLookAtCaller) {
            return false;
        }
        const Camera now = Read(guest);
        const double t = satrecomp::BetweenFraction();
        if (t >= 0) {
            // An in-between run: the frames that made the newest picture again. The camera the game made in this
            // frame when it counted, and the one it made before that: the picture is drawn that much of the way
            // from the one to the other.
            for (uint64_t n = g_count; n > 1 && n + kKept > g_count + 1; n--) {
                const Built &built = g_built[(n - 1) % kKept], &before = g_built[(n - 2) % kKept];
                if (built.frame == satrecomp::FrameNumber() && built.camera == now) {
                    if (Smooth(before, built)) {
                        Write(guest, Between(before.camera, now, t));
                    }
                    break;
                }
            }
            return false;
        }
        if (satrecomp::RunningAhead()) {
            return false; // (frames that will be taken back)
        }
        if (satrecomp::StateLoads() != g_loads) {
            g_loads = satrecomp::StateLoads();
            g_count = 0;
            g_pictureFrame = 0;
        }
        g_built[g_count % kKept] = {satrecomp::FrameNumber(), now};
        g_count++;
        if (g_log) {
            std::fprintf(g_log, "%llu %d %d %d %d %d %d %u\n", static_cast<unsigned long long>(satrecomp::FrameNumber()), now.eye[0],
                         now.eye[1], now.eye[2], now.target[0], now.target[1], now.target[2], now.roll);
        }
        if (g_test >= 0 && g_count > 1) {
            Write(guest, Between(g_built[(g_count - 2) % kKept].camera, now, g_test));
        }
        return false; // (the game's routine makes the matrix)
    }

    // The VDP1 has drawn a new picture in this frame: pictures in between it and the one before if its camera
    // moved from the one before's, and did not jump. Its camera is the last the game made before this frame (one
    // made in it is the next picture's), and made since the picture before was drawn (else it has none of its
    // own: a room's picture, a film, a menu).
    bool BetweenWanted() {
        const uint64_t drawnIn = satrecomp::FrameNumber(), before = g_pictureFrame;
        g_pictureFrame = drawnIn;
        const char *why = "no camera";
        bool wanted = false;
        for (uint64_t n = g_count; n > 1 && n + kKept > g_count + 1; n--) {
            const Built &built = g_built[(n - 1) % kKept], &previous = g_built[(n - 2) % kKept];
            if (built.frame >= drawnIn) {
                continue;
            }
            wanted = built.frame >= before && Smooth(previous, built);
            why = built.frame < before ? "no camera of its own" : wanted ? "moved" : previous.camera == built.camera ? "still" : "cut";
            break;
        }
        if (g_log) {
            std::fprintf(g_log, "picture %llu %s\n", static_cast<unsigned long long>(drawnIn), why);
        }
        return wanted;
    }
} // namespace

void RegisterMotion() {
    using namespace satrecomp;
    if (const char *test = std::getenv("EZ_CAMERA_TEST")) {
        g_test = std::atof(test);
    }
    if (const char *log = std::getenv("EZ_CAMERA_LOG")) {
        g_log = std::fopen(log, "w");
    }
    static const Lift lifts[] = {
        {"slLookAt", kLookAt, kLookAtSize, kLookAtHash, LookAt},
    };
    RegisterLifts(lifts, std::size(lifts));
    TheGame().betweenRuns = BetweenWanted;
    TheGame().betweenRunsAbout =
        "Pictures in between the game's own 30 a second in the corridors, drawn by the game itself with the camera part "
        "of the way, so that walking and turning go smoothly: 60 a second, or 120 for a screen of 120 Hz or more. The "
        "rooms and the films stay as they are (their pictures were made beforehand), what moves by itself still moves at "
        "the game's own rate, and the game itself runs as ever. The newest picture is shown a frame (1/60 s) later. Each "
        "picture in between is the game's frames run again, which takes the computer time: 120 needs a fast one. Where "
        "the screen's rate is that many, the pictures keep time with the screen. Needs high resolution; not with "
        "run-ahead; the menu on the picture stops it while it shows.";
}

} // namespace enemyzero
