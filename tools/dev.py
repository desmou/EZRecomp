#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The steps of satrecomp/build.mk for a system without make (plain Windows).

  python tools/dev.py prepare                 all a fresh tree needs before playing: build, run the input
                                              recording so that the code it reaches is recorded, build again
                                              with that code translated, and build the launcher
  python tools/dev.py launcher                build the launcher and start it: your disc image, settings,
                                              controllers, Play
  python tools/dev.py build                   translate the block database to C++ and build the game
  python tools/dev.py run [-- ARGS]           run it (windowed)
  python tools/dev.py record [-- ARGS]        run it and add every block of code it reaches to the block database
  python tools/dev.py check [FRAMES] [MOVIE]  interpreter against translated code, and two runs alike

The game has four discs: run and record give the game every disc found beside the one given (in folders
next to its folder, or with it), that one in the drive first; each recording is played from its own disc.

Options: --sr PATH   the toolkit (default: satrecomp, the copy in this repository). ../satrecomp builds
                     against a clone of the toolkit instead, into build/<game>-dev.
         --disc PATH your disc image (.cue, .chd or .iso). Otherwise the DISC environment variable,
                     DISC in local.mk, or the first image in disc/.

Needs cmake, ninja and a GCC or clang C++20 compiler on PATH, and SDL 3 and zlib where CMake finds
them. 'check' also needs a POSIX sh (Git Bash has one). ARGS go to the game as they are
(--headless --frames N --movie FILE --shot-every N:PREFIX --stats, and so on). The launcher's build
downloads SDL 3, Dear ImGui and a font.

On Windows the programs are linked with -static, so that the compiler's own libraries are not needed
beside them: where SDL 3 and zlib are static libraries too, they start from Explorer as they are.
"""
import argparse
import glob
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = "enemyzero"
# Blocks to translate: the game's own code (work RAM above the BIOS's area), as build.mk has it
GEN_REGIONS = ["--region", "00200000-00300000", "--region", "06002000-08000000"]
# The input recordings a fresh tree is prepared with, how many frames each is run for, and the disc each is played
# from: the number in its header (CD-1/4 is disc 0's, CD-2/4 disc 1's), found beside the disc image given
RECORDINGS = [("disc1_new_game.txt", 10600, 2), ("disc0_training.txt", 10000, 1)]
# (Windows: no need of the compiler's runtime libraries beside the programs)
LINK = ["-DCMAKE_EXE_LINKER_FLAGS=-static"] if os.name == "nt" else []


def run(cmd, quiet=False, env=None):
    result = subprocess.run(cmd, cwd=ROOT, env=env, stdout=subprocess.DEVNULL if quiet else None)
    if result.returncode != 0:
        sys.exit(result.returncode)


def say(text):
    print(f"dev.py: {text}", flush=True)


def find_disc(given):
    if given:
        return given
    if os.environ.get("DISC"):
        return os.environ["DISC"]
    local = os.path.join(ROOT, "local.mk")
    if os.path.exists(local):
        with open(local, encoding="utf-8") as f:
            for line in f:
                m = re.match(r"\s*DISC\s*[:?]?=\s*(.+?)\s*$", line)
                if m:
                    return m.group(1).strip('"')
    for pattern in ("disc/*.cue", "disc/*.chd", "disc/*.iso"):
        found = sorted(glob.glob(os.path.join(ROOT, pattern)))
        if found:
            return found[0]
    sys.exit("dev.py: no disc image: give --disc PATH, set DISC (the environment, or local.mk), or put one in disc/")


def disc_header(image):
    """A disc image's header (the first 256 bytes of its data track; .cue or .iso), or b"" when it cannot be read."""
    try:
        path, raw = image, False
        if image.lower().endswith(".cue"):
            with open(image, encoding="utf-8", errors="replace") as f:
                text = f.read()
            name = re.search(r'FILE\s+"([^"]+)"', text) or re.search(r"FILE\s+(\S+)", text)
            path = os.path.join(os.path.dirname(image), name.group(1))
        with open(path, "rb") as f:
            start = f.read(16 + 256)
        raw = start[:12] == bytes([0x00] + [0xFF] * 10 + [0x00])
        return start[16:] if raw else start[:256]
    except (OSError, AttributeError):
        return b""


def disc_number(header):
    """The disc's number among the game's (its header's "CD-n/m"), 0 if it has none."""
    m = re.match(rb"CD-(\d+)/\d+", header[0x38:0x40])
    return int(m.group(1)) if m else 0


def find_discs(image):
    """The game's discs: the image given and those of the same game in the folders beside it (or with it), by number."""
    given = disc_header(image)
    found = {disc_number(given): image}
    top = os.path.dirname(os.path.dirname(os.path.abspath(image)))
    for pattern in ("*.cue", "*/*.cue", "*.iso", "*/*.iso"):
        for other in sorted(glob.glob(os.path.join(top, pattern))):
            header = disc_header(other)
            if header[0x20:0x30] == given[0x20:0x30] and disc_number(header) not in found:
                found[disc_number(header)] = other
    return found


def disc_for(image, number):
    """The game's disc of that number, beside the image given; exits with a message when there is none."""
    disc = find_discs(image).get(number)
    if not disc:
        sys.exit(f"dev.py: no disc CD-{number} of the game beside {image}")
    return disc


class Build:
    def __init__(self, sr):
        self.sr = sr
        # (a build against a clone of the toolkit is kept apart from the usual one)
        self.dir = f"build/{GAME}" + ("" if sr == "satrecomp" else "-dev")
        self.work = f"work/{GAME}"
        self.gen = f"{self.work}/gen"
        self.blocks = f"{self.work}/blocks.txt"
        self.port = f"{self.dir}/{GAME}" + (".exe" if os.name == "nt" else "")
        self.front = f"{self.dir}/{GAME}-launcher" + (".exe" if os.name == "nt" else "")

    def cfg(self, *args):
        return subprocess.run([sys.executable, f"{self.sr}/tools/gamecfg.py", *args, GAME], cwd=ROOT, check=True,
                              capture_output=True, text=True).stdout.strip()

    def build(self):
        os.makedirs(os.path.join(ROOT, self.gen), exist_ok=True)
        run([sys.executable, f"{self.sr}/tools/gamecfg.py", "--header", f"{self.gen}/game_info.h", GAME])
        if os.path.exists(os.path.join(ROOT, self.blocks)):
            run([sys.executable, f"{self.sr}/tools/recomp.py", "--blocks", self.blocks, "--ops",
                 f"{self.sr}/machine/sh2_ops.h", "--out", self.gen, "--stops", self.cfg("sync_points"), *GEN_REGIONS])
        run(["cmake", "-S", self.sr, "-B", self.dir, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release", f"-DGAME={GAME}",
             f"-DGAME_DIR={ROOT}/games/{GAME}".replace("\\", "/"), f"-DWORK_DIR={ROOT}/{self.work}".replace("\\", "/"),
             "-DSATRECOMP_REFERENCE=OFF", *LINK], quiet=True)
        run(["ninja", "-C", self.dir, GAME])

    def launcher(self):
        # (as build.mk's 'launcher': built beside the game, which it starts)
        version = ""
        if os.path.exists(os.path.join(ROOT, "VERSION")):
            with open(os.path.join(ROOT, "VERSION"), encoding="utf-8") as f:
                version = f.read().strip()
        top = ROOT.replace("\\", "/")
        run(["cmake", "-S", f"{self.sr}/launcher", "-B", f"{self.dir}/launcher", "-G", "Ninja",
             f"-DCMAKE_RUNTIME_OUTPUT_DIRECTORY={top}/{self.dir}", f"-DGAME_DIR={top}/games/{GAME}",
             f"-DGAME_NAME={self.cfg('name')}", f"-DGAME_EXE={GAME}", f"-DDISC_NAME={self.cfg('disc_name')}",
             f"-DDISC_PRODUCT={self.cfg('disc_product')}", f"-DDISC_VERSION={self.cfg('disc_version')}",
             f"-DAPP_ID={self.cfg('app_id')}", f"-DHOME_ENV={GAME.upper()}_HOME", f"-DDISCLAIMER={self.cfg('disclaimer')}",
             f"-DGAME_VERSION={version}", f"-DUPDATE_REPO={self.cfg('update_repo')}", *LINK], quiet=True)
        run(["cmake", "--build", f"{self.dir}/launcher"])

    def play(self, disc, extra):
        run([os.path.join(ROOT, self.port), "--disc", disc, "--backup", f"{self.work}/backup.bin", *extra])

    def play_all(self, disc, extra):
        # (every disc of the game found beside the one given, that one in the drive first)
        others = [path for number, path in sorted(find_discs(disc).items()) if path != disc]
        run([os.path.join(ROOT, self.port), *[a for path in [disc, *others] for a in ("--disc", path)],
             "--backup", f"{self.work}/backup.bin", *extra])

    def check(self, disc, frames, movie):
        sh = shutil.which("sh") or shutil.which("bash")
        if not sh:
            sys.exit("dev.py: 'check' runs the toolkit's check.sh, which needs a POSIX sh on PATH (Git Bash has one)")
        if self.sr == "satrecomp":
            run([sh, "satrecomp/tools/sync-toolkit.sh", "--check"])
        env = dict(os.environ, GAME=GAME, B=self.dir, DISC=disc, SR=self.sr)
        # (the game's other discs go to every run too, for a recording that changes discs)
        others = [other for number, other in sorted(find_discs(disc).items()) if other != disc and number]
        run([sh, f"{self.sr}/tools/check.sh", str(frames), movie, *others], env=env)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--sr", default="satrecomp")
    parser.add_argument("--disc")
    parser.add_argument("command", choices=["prepare", "launcher", "build", "run", "record", "check"])
    parser.add_argument("rest", nargs="*")
    argv = sys.argv[1:]
    extra = []
    if "--" in argv:
        split = argv.index("--")
        argv, extra = argv[:split], argv[split + 1:]
    args = parser.parse_args(argv)
    build = Build(args.sr.rstrip("/\\"))

    if args.command == "prepare":
        disc = find_disc(args.disc)
        say("building (the game's code runs in the interpreter until it has been recorded)")
        build.build()
        for name, frames, number in RECORDINGS:
            say(f"recording the code that {name} reaches ({frames} frames, no window)")
            build.play(disc_for(disc, number), ["--record-blocks", build.blocks, "--headless", "--frames", str(frames), "--movie",
                              f"games/{GAME}/movies/{name}"])
        say("building again, with that code translated")
        build.build()
        say("building the launcher")
        build.launcher()
        say(f"ready: 'python tools/dev.py launcher' starts {build.front}; 'python tools/dev.py run' starts the game itself")
    elif args.command == "launcher":
        build.build()
        build.launcher()
        run([os.path.join(ROOT, build.front), *extra])
    elif args.command == "build":
        build.build()
    elif args.command == "run":
        build.build()
        build.play_all(find_disc(args.disc), extra)
    elif args.command == "record":
        build.build()
        build.play_all(find_disc(args.disc), ["--record-blocks", build.blocks, "--stats", *extra])
    elif args.command == "check":
        build.build()
        frames = args.rest[0] if args.rest else "3000"
        movie = args.rest[1] if len(args.rest) > 1 else ""
        disc = find_disc(args.disc)
        # (a recording of RECORDINGS is checked on its own disc)
        for name, _, number in RECORDINGS:
            if movie and os.path.basename(movie) == name:
                disc = disc_for(disc, number)
        build.check(disc, frames, movie)


if __name__ == "__main__":
    main()
