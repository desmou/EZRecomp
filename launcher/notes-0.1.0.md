# Enemy Zero Recomp v0.1.0 — First preview

The Sega Saturn game *Enemy Zero* (USA, four discs) runs natively on a Windows or Linux PC, from a copy the launcher builds on your computer from your own discs.

- **Your own discs:** open **Enemy-Zero-Recomp-Windows-x64.exe** (on Linux, unpack the tarball and start **Enemy-Zero-Recomp-Linux-x64**), click **Choose disc…** and pick the image (.cue) of one of your *Enemy Zero* (USA) Saturn discs; the launcher finds the other three beside it. It downloads its build tools once and builds the game from your discs; no game files and no BIOS image are part of the download.
- **The discs change for you:** when the game asks for another disc, the port puts it in, as you would on a Saturn.
- **How far it is checked:** the logos, the opening film, the titles, the training's first level, and a new game up to Laura's room run on translated code, checked in recorded runs with no window. Nothing after Laura's room has been looked at yet: the ship's corridors, the enemies, saving and the later discs. Code no run has reached still runs, in the interpreter.
- **3D Control Pad:** the game was made for its stick. With a gamepad, the left stick walks and turns Laura in the corridors, as the 3D pad's analog mode does.
- **Rumble:** a gamepad that can rumble shakes when Laura fires her gun, harder when it was charged. The Saturn's pad had no motor, so this is new; it is on by default and **Rumble** on the Controls page of the menu turns it off.
- **Widescreen (experimental):** the corridors fill a 16:9 picture, with the rooms, films and menus in 4:3. Only the training's corridors have been seen wide. It is off until you switch it on, on the launcher's Options page or the menu's Display page.
- **Save states, run-ahead, keys and gamepads:** in the menu that **Esc** opens while playing.
- **Updates:** the Windows launcher checks for new versions and updates itself.

The preview is unsigned. [Player guide and status](https://github.com/desmou/EZRecomp/blob/v0.1.0/README.md#status) · [Widescreen's known issues](https://github.com/desmou/EZRecomp/blob/v0.1.0/docs/WIDESCREEN.md#known-issues)
