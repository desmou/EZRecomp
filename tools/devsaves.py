#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Developer saves: the game at a point the input recordings reach, without playing there.

  python tools/devsaves.py list                       every save there is to make, and which are made
  python tools/devsaves.py make [NAME ...]            make them (none named: all)
  python tools/devsaves.py play NAME [-- ARGS]        start the game from one (made first if it is not);
                                                      ARGS go to the game (--widescreen, --fullscreen, ...)
  python tools/devsaves.py slots FOLDER NAME [...]    copy up to nine into the game's save state slots in
                                                      FOLDER (where the game's backup.bin is; the launcher's
                                                      is Data/saves): F6 and F7 choose a slot, F9 loads it

Options: --disc PATH  your disc image, as for tools/dev.py (the other discs are found beside it)
         --sr PATH    the toolkit, as for tools/dev.py (../satrecomp: the build against a clone)
         --force      (make) again, though the file is there

A save here is one of the toolkit's save states (the menu's Save state and Load state), written by the
game itself in a run with no window: a recording in games/enemyzero/movies/ is played from its own disc,
with the game's other discs given too, up to the point, and the state is taken there. So each point is
where a recording goes, as Mega Man 8 Recomp's are where its stages start: the story past Laura's room
has no point yet, because no recording reaches it.

The files are made from the game, so they are kept in work/ (never committed): work/enemyzero/devsaves/.
A state is promised only for the build that wrote it. When one is refused, make them again (--force).
"""
import argparse
import os
import shutil
import subprocess
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dev  # noqa: E402

ROOT = dev.ROOT
OUT = os.path.join(ROOT, "work", dev.GAME, "devsaves")

# NAME: the recording, the disc it plays from (its header's number), the frame the state is taken at, and what
# is on the screen then
POINTS = {
    "disc0-title": ("disc0_training.txt", 1, 2990, "Disc 0's title: OPENING, TRAINING, WARPSTAFF, START"),
    "training": ("disc0_training.txt", 1, 4300, "the training's first level, Laura in its first corridor"),
    "disc0-attention": ("disc0_to_disc1.txt", 1, 3500, "NEW GAME on Disc 0: the screen asking for Disc 1"),
    "disc1-title": ("disc1_new_game.txt", 2, 1990, "Disc 1's title: NEW GAME, LOAD"),
    "room": ("disc1_new_game.txt", 2, 4320, "a new game: Laura's room, after the film"),
}


def say(text):
    print(f"devsaves.py: {text}", flush=True)


def stop(text):
    sys.exit(f"devsaves.py: {text}")


def state_path(name):
    return os.path.join(OUT, name + ".state")


def make(build, disc, name, force):
    if name not in POINTS:
        stop(f"no point {name}: 'list' says which there are")
    path = state_path(name)
    if os.path.exists(path) and not force:
        say(f"{name}: made already ({os.path.relpath(path, ROOT)})")
        return path
    movie, number, frame, about = POINTS[name]
    first = dev.disc_for(disc, number)
    others = [other for n, other in sorted(dev.find_discs(disc).items()) if other != first and n]
    os.makedirs(OUT, exist_ok=True)
    say(f"{name}: {about} (frame {frame} of {movie})")
    env = dict(os.environ, SDL_AUDIODRIVER="dummy", SATRECOMP_WINDOW_HIDDEN="1")
    result = subprocess.run([os.path.join(ROOT, build.port), *[a for p in [first, *others] for a in ("--disc", p)],
                             "--headless", "--frames", str(frame + 1), "--movie", f"games/{dev.GAME}/movies/{movie}",
                             "--state-save", f"{frame}:{path}"], cwd=ROOT, env=env, stdout=subprocess.DEVNULL)
    if result.returncode != 0 or not os.path.exists(path):
        stop(f"{name}: the game did not write the state (exit code {result.returncode})")
    return path


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--sr", default="satrecomp")
    parser.add_argument("--disc")
    parser.add_argument("--force", action="store_true")
    parser.add_argument("command", choices=["list", "make", "play", "slots"])
    parser.add_argument("rest", nargs="*")
    argv = sys.argv[1:]
    extra = []
    if "--" in argv:
        split = argv.index("--")
        argv, extra = argv[:split], argv[split + 1:]
    args = parser.parse_args(argv)
    build = dev.Build(args.sr.rstrip("/\\"))

    if args.command == "list":
        for name, (movie, number, frame, about) in POINTS.items():
            made = "made" if os.path.exists(state_path(name)) else "    "
            print(f"{made}  {name:16} {about}")
        return
    if not os.path.exists(os.path.join(ROOT, build.port)):
        stop(f"no game built at {build.port}: python tools/dev.py build first")
    disc = dev.find_disc(args.disc)
    if args.command == "make":
        for name in args.rest or list(POINTS):
            make(build, disc, name, args.force)
    elif args.command == "play":
        if len(args.rest) != 1:
            stop("play NAME")
        path = make(build, disc, args.rest[0], False)
        first = dev.disc_for(disc, POINTS[args.rest[0]][1])
        build.play_all(first, ["--state-load", f"1:{path}", *extra])
    elif args.command == "slots":
        if len(args.rest) < 2:
            stop("slots FOLDER NAME [...]")
        folder, names = args.rest[0], args.rest[1:]
        if len(names) > 9:
            stop("there are nine slots")
        if not os.path.isdir(folder):
            stop(f"no folder {folder}")
        lines = []
        for slot, name in enumerate(names, 1):
            shutil.copyfile(make(build, disc, name, False), os.path.join(folder, f"state{slot}.bin"))
            lines.append(f"slot {slot}: {name}")
        with open(os.path.join(folder, "devsaves-slots.txt"), "w", encoding="utf-8") as f:
            f.write("\n".join(lines) + "\n")
        say("\n".join(lines))


if __name__ == "__main__":
    main()
