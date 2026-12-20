# The four discs

Part of [Enemy Zero Recomp](../README.md).

*Enemy Zero* came on four discs, Disc 0 to Disc 3. Their headers number them `CD-1/4` to `CD-4/4`.
Give the port all four, and it changes discs when the game asks, as you would on a Saturn.

| Disc | Header | What is on it | Told apart by |
| --- | --- | --- | --- |
| Disc 0 | `CD-1/4` | The opening, the training, the staff list, and the pictures in its `BMP` folder | `OPEN1.AVI` |
| Disc 1 | `CD-2/4` | The story's first part | `LAURAS.AVI` |
| Disc 2 | `CD-3/4` | The story's second part | `GOBRIDGE.AVI` |
| Disc 3 | `CD-4/4` | The story's last part and the ending | `END.AVI` |

Every disc carries the whole game: the program (`0.BIN`, the same on all four), the ship's rooms and
models, and the sounds. Only the movies differ. The game is built from whichever disc you choose. The
setup also plays a recording on Disc 0 and one on Disc 1 to find the code it translates, so give it
all four.

## How the discs change

On a Saturn, when the game needs another disc, it shows its ATTENTION screen: "This is disc 2. Insert
disc 1 to begin." at a title, or "Insert disc 2." at the end of a disc, once the game has saved. You open
the lid, and the Saturn goes to its CD player and starts the new disc.

The port does the same with its drive. When the ATTENTION screen has been up for two and a half
seconds, the port opens the drive, puts the disc in and closes it. The game then goes to the CD player
and the new disc starts. Nothing is skipped: what you see is what the Saturn shows when you change the
disc by hand.

Which disc it puts in:

- From Disc 0, always Disc 1.
- From the others, the disc the story is on. The game keeps the scene it is in (each view of a room,
  each part of the corridors) and puts it in your save. At the end of a disc it moves the story to a
  scene of its own, saves, and asks for the next disc. A disc's part starts only from its scene: 0 for
  Disc 1, 180 for Disc 2 and 289 for Disc 3. The game's title checks this before it goes on (at
  `0x0600EDB8`), and the port reads the same scene.

What has been seen working, and is checked by a recording:

- NEW GAME on Disc 0 leads to Disc 1 (`disc0_to_disc1.txt`).
- NEW GAME on Disc 2 asks for Disc 1, and the port puts it in.
- **The end of Disc 1.** Kimberly's film plays, the game saves, and "Insert disc 2." comes up. The
  port puts Disc 2 in. Disc 2's title loads the save by itself, and Disc 2's opening plays: Laura and
  Kimberly in the tower, then the network's monitoring screens.
- **The end of Disc 2.** Its film plays, the game saves, and the port puts Disc 3 in. Disc 3 loads the
  save by itself, its part's first film plays, and the story goes on from there.
- A save state made after the change comes back with Disc 1 in the drive, though the port was started
  with Disc 0, and the game goes on from it. So does one made while the tray was open.
- **Reset** in the menu after the change starts Disc 1, the disc in the drive, as a Saturn's reset
  button does.
- Run-ahead changes nothing in the change: the same frames, to the byte, as without it.

The ends of Disc 1 and Disc 2 were reached with save states, which the repository does not keep (they
hold the game's memory), and not by a recording from power on: that would take hours of play. If the
port does not change the disc somewhere, change it in the menu (below), and please say so in an issue.

## Changing the disc yourself

Press Esc, then **Game › Change disc**. There is a row for each disc you gave that is not in the
drive: **Put in Disc 2**, for one. It opens the drive, puts that disc in and closes it, as you would on
a Saturn. The game does what it does when you change the disc on a Saturn: it goes to the CD player
and starts the new disc.

## A disc you did not give

If the game asks for a disc the port was not given, the port says so on screen: "THE GAME ASKS FOR
DISC 2, WHICH IT WAS NOT GIVEN: CHOOSE IT IN THE LAUNCHER". The game waits on its ATTENTION screen
until you close it and start it again with that disc.

## Where to give them

- **The launcher** (Windows and Linux): Choose disc… takes any of the four; choose Disc 0, where the
  game begins. The disc chosen is in the drive when Play starts the game: Disc 0 starts with the opening
  and the training, Disc 1 at its title (NEW GAME, LOAD), and Disc 2 or Disc 3 at theirs, to go on with
  a saved game. Choosing another disc later keeps the build (the setup answers "Already built"). The
  line at the bottom of the window says where Play starts, and names the first disc not found. It finds the
  others in the same folder, in the folders inside it, and in the folders beside it, which is where they are
  when each disc has its own folder (`Enemy Zero (USA) (Disc 1)\`, and so on). The Build & updates page
  lists the four discs and where each was found. For a disc kept somewhere else, click **Add disc…** and
  pick it. The launcher remembers it in `launcher.ini`, and a disc added by hand comes before one found
  beside it ([LAUNCHER.md](LAUNCHER.md)).
- **RecompLauncher**: four lines, one for each disc: Disc 0, which it needs, and Discs 1 to 3, which it
  takes if given. Each line checks its disc by a file only that disc has (the table above). Disc 0 is in
  the drive when the game starts.
- **The game on its own**: `--disc` once for each disc. The first is in the drive when the Saturn is
  switched on.

## Saves and save states

- Enemy Zero saves with the voice recorder, to the Saturn's backup memory. The port keeps one backup
  memory for all four discs (`saves/backup.bin`), as the Saturn has one. The save the game makes at the
  end of a disc is in it too, and the next disc reads it, also when the port is started again with that
  disc first.
- A save made with the voice recorder on Disc 3 (three slots: "SAVE to", "OVER WRITE?", "DONE") was
  read back in a new run: LOAD at Disc 3's title, "LOAD from #1. 00:15:15", and the game went on at the
  place it was saved. Read in a new run started with Disc 1 instead, the same save loads from Disc 1's
  LOAD; the game then shows its ATTENTION screen, the port puts Disc 3 in, and Disc 3 goes on at the
  place it was saved.
- A save state keeps which discs are in the drive and next to it, by their numbers. Loading one puts
  them back, whichever disc the port was started with and in whatever order the discs were given. One
  saved with a disc that was not given is not loaded: "This state was saved with Disc 2, which was not
  given." **Reset** keeps the disc that is in.

## For developers

- `game.cfg`'s `discs` line names the discs in their numbers' order. The toolkit's menu, its launcher
  and its setup take their names from it.
- `games/enemyzero/src/discs.cpp` is the rule above: the game's mode (`0x06097714`), the disc it
  started from (`0x06097716`), the title's screen and step (`0x0607D194`: the title's 1 at step 35 or
  36, or the end of a disc's 9 at step 6, on the ATTENTION screen) and the scene (`0x0607CF90`).
- `SATRECOMP_DISC_CHANGE=FRAME:NUMBER,...` puts a disc in after a frame, as the menu does, for a test.
- `tools/dev.py check` gives every run the game's other discs found beside the one checked, so a
  recording may change discs.
