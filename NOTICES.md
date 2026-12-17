# Third-party notices

## In the game

| Component | License | Copyright |
|---|---|---|
| SDL2 | zlib | Sam Lantinga and contributors |
| Atkinson Hyperlegible font | SIL Open Font License 1.1 ([OFL.txt](frontal/tiers/atkinson-hyperlegible/OFL.txt)) | 2020 Braille Institute of America, Inc. |

The arcade cabinets of the game selection screen (`rtype-collection/bornes/`) were generated with [PixelLab](https://www.pixellab.ai/) from our own sketch. Nothing from the games was used to make them: the logos and demos shown on them come from your ROMs while the program runs. PixelLab's terms let anyone use and share these images, except to train other models.

The YM2151 sound chip, the Z80 and the arcade boards are our own code. Their behavior was studied in MAME and in ymfm (Aaron Giles), and is checked against them. No code of theirs is copied.

## In the translator (`arcrecomp/`)

The translator is a fork of [arcade-decomp](https://github.com/cheviman/arcade-decomp), Copyright (c) 2026 Sebastian Toyos, BSD 3-Clause License ([LICENSE](arcrecomp/LICENSE)).

Parts of it are ported to Python from [MAME](https://github.com/mamedev/mame)'s NEC V30 processor core and disassembler, under the BSD 3-Clause License. Their authors are named at the top of each file:

| File | Authors |
|---|---|
| `arcrecomp/v30/lift.py` | Bryan McPhail |
| `arcrecomp/v30/disassembler.py` | Aaron Giles, Olivier Galibert, Ville Linde |

"MAME" is a registered trademark of Gregory Ember. This project isn't affiliated with the MAME team.

## BSD 3-Clause License, for the MAME parts

Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.
3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
