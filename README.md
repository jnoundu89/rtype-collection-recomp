# R-Type Collection Recompiled

Native Windows, Linux and Steam Deck versions of Irem's three arcade R-Type games, in one program:

- **R-Type** (1987)
- **R-Type II** (1989)
- **R-Type Leo** (1992)

Each game's original arcade program is translated to C ahead of time, then compiled. It isn't an emulator running a ROM's code, and it isn't a remake: the game logic is the arcade board's own, slowdown included.

**You need your own ROMs.** This project contains no game files. It's an unofficial fan project, not affiliated with or endorsed by Irem.

![The game selection screen: three arcade cabinets, R-Type II in the middle](docs/screenshots/1-cabinets.png)

| R-Type | R-Type II | R-Type Leo |
|---|---|---|
| ![Stage 1 of R-Type](docs/screenshots/2-r-type.png) | ![Stage 2 of R-Type II](docs/screenshots/3-r-type-ii.png) | ![Area 2 of R-Type Leo](docs/screenshots/4-r-type-leo.png) |

| Gallery of enemies | Debug bar, with hitboxes |
|---|---|
| ![The gallery, open on a walking robot](docs/screenshots/5-gallery.png) | ![The debug bar, with a box around each object](docs/screenshots/6-debug-bar.png) |

## Download and play

1. Download the latest version from [Releases](../../releases/latest).
2. Start the game (see your system below).
3. If it doesn't find your ROMs by itself, a screen shows which games are ready. Drag your ROM ZIP files onto it, then choose **Play**.
4. Pick a game from the row of arcade cabinets: left and right to move, A or Enter to play. A dark cabinet is a game without ROMs: choose it to add them.

The demos shown on the cabinets are prepared from your ROMs the first time. It takes less than a minute and about 40 MB. The first time you play R-Type, its gallery is prepared too, in the background: up to 3 minutes and 20 MB.

| System | File | How to start |
|---|---|---|
| Windows 10 or 11, 64-bit | `…-windows-x64.zip` | Unzip it, then run `rtype-collection.exe`. If Windows says it protected your PC, choose **More info**, then **Run anyway**: the program isn't signed. |
| Linux, 64-bit | `…-linux-x64.tar.gz` | Extract it, then run `./rtype-collection`. It needs SDL2 (`libsdl2-2.0-0` on Debian and Ubuntu, `SDL2` on Fedora, `sdl2` on Arch) and glibc 2.35 or newer. |
| Steam Deck | `…-linux-x64.tar.gz` | In Desktop Mode, extract it and add `rtype-collection` to Steam as a non-Steam game. Copy your ROMs to `Downloads`, then play in Game Mode. |

There's no macOS version.

## ROMs

One game is enough to start playing. You need these MAME sets:

| File | Game | Won't work |
|---|---|---|
| `rtype.zip` | R-Type (World) | The US and Japan versions on their own |
| `rtype2.zip` | R-Type II | The Japan versions on their own |
| `rtypeleo.zip` | R-Type Leo (World) | The Japan version on its own |

ROMs are recognized by their contents, so file names don't matter, and merged sets work. [ROMS.md](ROMS.md) lists every file with its CRC32.

The game looks for them:

- next to the program, and in a `roms` folder next to it;
- in your Downloads folder;
- on Linux, in the arcade folders of EmuDeck and RetroDECK.

## Controls

Keys are read by position, so they work on any keyboard layout. Everything can be changed in **Options › Controls**.

| | Keyboard | Gamepad (Xbox names) |
|---|---|---|
| Move | Arrows or WASD | D-pad or left stick |
| Shoot (hold to charge) | X or J | A or X |
| Force | C or K | B or Y |
| Auto-fire | V or L | RB or RT |
| Insert coin | 5 | Back |
| Start, pause | 1 or Enter, P | Start |
| Menu | Esc or Tab | LB + RB |
| Rewind (hold) | Backspace | LT |
| Fast-forward (hold) | Space | Right stick, right |
| Quick save, quick load | F2, F3 | Back + RB, Back + LB |
| Instant power-up | F4 | Back + Y |
| Next ship speed | Page Down | Back + X |
| Debug bar | F1 | Right stick click |
| Screenshot | F9 | |
| Full screen | F11 | |

To start a game, insert a coin, then press Start. Player 2 uses the numeric keypad or a second gamepad.

## Features

- Saves: 9 slots, a quick save, and a game kept when you quit
- Rewind, up to 30 seconds
- Training: start at any stage, choose your power-ups, infinite lives, invincibility
- Arcade mode with a set number of credits, plus boss rush and second loop in R-Type and R-Type II. In boss rush, you choose your gear before each boss
- Challenges for R-Type: twelve rules to beat stage by stage, like no Force, 120 shots or no shooting at all, with bronze, silver and gold medals
- Jukebox for each game's music and sounds, with repeat, shuffle and crossfade
- Gallery of R-Type's enemies and bosses, filled in as you meet and defeat them
- Debug bar: frame stepping, slow motion, timing, sound voices, and for R-Type hitboxes, enemy health, paths and what's coming next
- Achievements and statistics
- Original slowdown, or none (R-Type and R-Type II)
- Refresh rate chosen for each game: 55 Hz for R-Type and R-Type II, 60 Hz for R-Type Leo, when your screen offers it
- Two players, remappable controls, screen filters, English and French menus

A game changed by training, rewinding, a loaded save, an instant power-up or a debug tool keeps its scores apart.

## Troubleshooting

| Problem | What to do |
|---|---|
| A ZIP is refused | The screen names the first file that is missing or different. It's usually another version of the game. Compare it with [ROMS.md](ROMS.md). |
| The game doesn't start on Linux | Run it from a terminal to see the message. The usual cause is that SDL2 isn't installed. |
| One frame in 11 is shown twice | R-Type and R-Type II run at 55 frames per second. A screen that only does 60 Hz can't show that evenly. |
| I want to start over with default settings | Delete `%APPDATA%\ArcRecomp-rtype-collection` on Windows, or `~/.config/arcrecomp-rtype-collection` on Linux. Your saves are kept elsewhere. |

Found a bug? [Open an issue](../../issues) with the game, your system, what happened, and the text shown in the terminal if there is any. Please don't attach ROMs.

## How accurate is it?

Each game is compared with MAME 0.289 on recorded play sessions, frame by frame: memory, picture and sound. They include a full playthrough of R-Type, into the second loop, and two full playthroughs of R-Type Leo. All of them match.

If the game ever reaches code that wasn't translated, a small built-in interpreter runs it. It's checked against MAME's processor instruction by instruction. The sound program of R-Type Leo is the exception: every instruction found by analysis is translated, and if one were ever missing, the sound would restart and the game would go on.

## Building it yourself

See [BUILDING.md](BUILDING.md). You need your own ROMs for that too: the C code of the games is made from them and is never part of this repository.

## How AI was used

Most of the code and documentation was written with AI (Claude, by Anthropic), under the maintainer's direction. The comparison with MAME described above is what the results are judged by.

Comments and names in the source code are in French.

## Credits

- [arcade-decomp](https://github.com/cheviman/arcade-decomp) by Sebastian Toyos, which the translator is built on
- [MAME](https://www.mamedev.org/), the reference for every comparison, and the source of parts of the translator
- [PixelLab](https://www.pixellab.ai/), which the arcade cabinets of the game selection screen were generated with
- [SDL](https://www.libsdl.org/), and the [Atkinson Hyperlegible](https://www.brailleinstitute.org/freefont/) font by the Braille Institute

[NOTICES.md](NOTICES.md) has the details and licenses.

## License and legal

The code of this repository is under the [BSD 3-Clause License](LICENSE). That license doesn't cover the games: R-Type, R-Type II and R-Type Leo, their programs, graphics, music and names are the property of Irem. Please support the official releases.
