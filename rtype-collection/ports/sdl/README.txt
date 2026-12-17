R-Type Collection Recompiled
============================

R-Type (1987), R-Type II (1989) and R-Type Leo (1992) in one program, for Windows, Linux and Steam Deck.

Each arcade game's original program is translated to C and checked frame by frame against MAME 0.289, sound included.
This is an unofficial fan project. It isn't affiliated with or endorsed by Irem. No game files are included: you need
your own ROMs.

Getting started
---------------
Windows: unzip the folder anywhere you can write to, then run rtype-collection.exe. Windows may show "Windows protected
your PC" because the program isn't signed: choose More info, then Run anyway.

Linux: extract the archive, then run ./rtype-collection. It uses your system's SDL2 library.

Steam Deck: in Desktop Mode, extract the archive, then add rtype-collection to Steam ("Add a Non-Steam Game"). Copy your
ROMs to the Downloads folder, and start the game from Game Mode.

Your ROMs
---------
You need these MAME sets, as ZIP files. One game is enough to play.

  rtype.zip       R-Type (World)
  rtype2.zip      R-Type II
  rtypeleo.zip    R-Type Leo

Copy them next to the program, to a folder called "roms" next to it, or to your Downloads folder. On Linux, the EmuDeck and
RetroDECK arcade folders are searched too. If the program doesn't find them, a screen shows which games are ready: drag your
ZIP files onto the window, or copy them to one of these folders and choose "Search again". The same screen opens when you
choose a dark cabinet, a game without ROMs.

ROMs are recognized by their contents, so a renamed ZIP works. If a ZIP is refused, the screen names the first file that
is missing or different: it's another version of the game, or an incomplete set.

Controls
--------
Keys are read by position, so they work on any keyboard layout. The names below are for QWERTY; the menu shows the names
for your keyboard. Everything can be changed in Options, Controls.

                        Keyboard, player 1      Keyboard, player 2    Gamepad (Xbox names)
  Move                  arrows or WASD          numpad 8 4 6 2        D-pad or left stick
  Shoot (hold: charge)  X or J                  numpad 0              A or X
  Force                 C or K                  numpad .              B or Y
  Auto-fire             V or L                                        RB or RT
  Insert coin           5                       6                     Back
  Start                 1 or Enter              2                     Start

  Menu                  Esc or Tab                                    LB + RB
  Pause                 P                                             Start, during a game
  Rewind (hold)         Backspace                                     LT
  Fast-forward (hold)   Space                                         right stick, right
  Quick save, load      F2, F3                                        Back + RB, Back + LB
  Instant power-up      F4                                            Back + Y
  Next ship speed       Page Down                                     Back + X
  Mark, go back         F5, F6                                        left stick click: go back
  Debug bar             F1                                            right stick click
  Screenshot            F9
  Scaling, full screen  F10, F11
  Service switch        9

To start a game: insert a coin, then press Start. A second gamepad plays as player 2.

R-Type Leo has no Force and no charged shot. The Force button sends out the two satellites once you've picked them up;
they come back to recharge when their gauge is empty. Two players play together, and player 2 can join at any time.

The menu
--------
  Saves       9 slots and the quick save. When you quit during a game, it's kept, and you can continue it next time.
  Training    starting point, power-ups, infinite lives, invincibility, return to a marked point.
  Options     the essentials: video, sound, speed, language. Then Controls, and Advanced for the rest, with the arcade
              board's own settings (lives, difficulty...).
  Extras      Arcade mode with a set number of credits, Boss rush and Second loop (not in Leo), Challenges and Gallery (R-Type),
              Jukebox, Achievements, Statistics. Boss rush starts you right before each boss; before each one, and after each
              lost ship, a page lets you change your gear or fight.
              Challenges are twelve rules to beat, stage by stage: no Force, 120 shots, no shooting... A medal for each:
              gold without losing a ship, then silver and bronze. Any help (invincibility, power-ups, rewind, debug) loses it.
              The jukebox is a full player: A plays or pauses, left and right move by 5 seconds, LT and RT change track,
              X repeats, Y shuffles, LB and RB change tab.
              The gallery shows the enemies and bosses you've met and defeated, stage by stage. Its pictures are prepared
              from your ROM the first time you play R-Type, in the background: up to 3 minutes, and 20 MB.
  Quit        close the program, restart the board, or change game. The current game is kept.

The collection opens on a row of arcade cabinets, one per game: left and right to move, A to play. Each cabinet plays its
own demo, with sound (Options, Advanced, "Cabinet sound" turns it off). The demos are prepared from your ROMs the first
time, in less than a minute, and take about 40 MB.

A game changed by training, rewinding, a loaded save or an instant power-up keeps its scores apart.

Debug bar
---------
Right stick click, or F1. It freezes the game: left and right pick a tool, up and down its value, A uses it, LB and RB change
group, Y lets the game run, B closes the bar. The triggers step one frame forward or back. Every game has frame stepping, slow
motion, timing, sound voices and layers (not in Leo). R-Type also has hitboxes, names, enemy health, paths, what's coming next,
and tools that change the game (go to any stage or boss, give items, destroy everything). Those keep the game's scores apart.
Object names are in French, as in the source code.

Speed and slowdown
------------------
R-Type and R-Type II run at 55 frames per second, R-Type Leo at 60, as on the arcade boards. There's nothing to set: the
game picks the best refresh rate your screen offers. On a screen that only does 60 Hz, one frame in 11 is shown twice in
R-Type and R-Type II.

The arcade boards slow down when the screen is busy, and so does this program. To turn that off in R-Type and R-Type II:
Options, Timing, "No slowdowns". The speed can also be set from 25% to 400%.

Where your files are
--------------------
              Windows                                 Linux and Steam Deck
  Settings    %APPDATA%\ArcRecomp-rtype-collection    ~/.config/arcrecomp-rtype-collection
  Saves       %APPDATA%\ArcRecomp-rtype               ~/.local/share/arcrecomp-rtype
              %APPDATA%\ArcRecomp-rtype2              ~/.local/share/arcrecomp-rtype2
              %APPDATA%\ArcRecomp-rtypeleo            ~/.local/share/arcrecomp-rtypeleo

Saves, scores, achievements and screenshots are in the Saves folders. Saved games work on every system.

Options
-------
  --fenetre, --plein-ecran    start in a window, or full screen
  --jeu rtype                 open a game directly (rtype, rtype2 or rtypeleo)
  --roms PATH                 use this ZIP file or folder

Licenses
--------
ArcRecomp: BSD 3-Clause. SDL2: zlib. Atkinson Hyperlegible font: SIL Open Font License 1.1, Braille Institute of America.
The full texts are next to this file. R-Type, R-Type II and R-Type Leo are the property of Irem.
