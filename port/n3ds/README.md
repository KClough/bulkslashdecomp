# Bulk Slash on the New Nintendo 3DS

Bulk Slash with stereoscopic 3D on the top screen, and the radar, energy, points and time on the lower one. It needs a **New** 3DS, New 3DS XL
or New 2DS XL with custom firmware (128 MB of memory, the second core for the sound), and your own disc. The older models can't run it.

## Install

1. `bulkslash.cia` with FBI, for the HOME Menu, or `bulkslash.3dsx` in `/3ds/` for the Homebrew Launcher. One of them is enough.
2. Your disc as one raw `.bin` with all tracks, named `/3ds/bulkslash/bulkslash.bin`. From a `.chd`:
   `chdman extractcd -i "Bulk Slash.chd" -o bulkslash.cue -ob bulkslash.bin`; the `.cue` isn't needed. If your image has a `.bin` for each track, put them
   together in their order. This is tested with the English patch 1.001; the Japanese disc isn't tested on the 3DS.
3. `/3ds/dspfirm.cdc` for sound (dumped with DSP1).

Saves, `settings.txt`, save states and `log.txt` go to `/3ds/bulkslash/`. A save state only works with the very build that made it, and has parts of the
game in it: don't share one.

## Build

Two folders are made with the disc: `port/gen/` and `port/n3ds/gen/`, the game's code as C. The branch `n3ds-gen` has them ready, for the automatic build
(`.github/workflows/3ds.yml`): copy its `port/` over this one and go on with step 3. No other part of the game is in the repo.

1. As for the desktop: the disc in `gamefiles/`, `tools/build.py --en`, `port/tools/translate.py --en`.
2. The sound chip's programs as C: `port/n3ds/tools/driver.py build/en/1ST.BIN` and `port/n3ds/tools/dsp_programs.py LIST`.
   LIST comes from a run of the computer build (`host.mk`) made with `X=-DDSP_DUMP`.
3. `make -C port -f n3ds/n3ds.mk` with a current devkitARM, libctru and citro3d: `build/n3ds-play/bulkslash.3dsx`.
4. `port/n3ds/cia/build.sh` with makerom: `build/n3ds-play/bulkslash.cia`.

After a change to `match/`, `decomp/`, `tools/`, `port/tools/translate.py` or `port/n3ds/tools/`, the automatic build stops until `port/n3ds/tools/inputs.sh put FOLDER` has renewed `n3ds-gen`.

## Controls

SELECT opens the port's own menu (`src/menu.c`) on the lower screen, by the buttons or by touch, with what the 3DS can do of it: aspect
ratio, where the HUD is, view distance, volumes, control style and buttons, cheats, restart, and save states (six slots, `slotN.state` beside the saves; `docs/STATES.md`). In the game's own menus
the lower screen is dark.

In a stage the lower screen has the radar, larger, the energy, the weapon, the points, the time and the speed, over the stage's sky.

| | Modern | Original |
|---|---|---|
| Circle Pad, Control Pad | move, step aside; plane: up, down, turn | the Saturn's directions |
| C-Stick, L, R | turn; plane: slide | L, R |
| ZR, Y | attack | ZR: Z; Y: A |
| ZL, A | jump; plane: speed | ZL: X; A: C |
| B | robot or plane | B |
| X | call the navigator | Y |

## How it works

- `src/main_n3ds.c`: the frame. The game runs, then the sound (`scsp_n3ds.c`, second core) and the picture (first core) are made
  side by side while the game stands still, so it behaves as on the desktop. 30 pictures a second in a stage, as on the Saturn.
- `src/vdp_n3ds.c`: what changed in the Saturn's video memory, and its pictures, cells and ground pages as textures.
- `src/render_n3ds.c`: draws them. 400 x 240 of the Saturn's dots in a stage. The quads come first, then what is behind them is
  drawn under them, then what is in front: so what shines through is what shone through on the Saturn.
- 3D: each corner moves by its depth. The player's machine is at the screen, the panels a little in front of it.
- `src/state_n3ds.c`: save states, in place of `src/state.c`: packed, and only for the very same build.
- `src/menu_n3ds.c`: what `src/menu.c` needs of SDL to draw itself, and the 3DS's buttons for it.
- Not here: the desktop's newer effects, farther objects, field of view, and pictures between the game's own.

## Tests

`MODE=test` has the pilot and the hashes, `MODE=check` also ends at an access through NULL or at an uneven address. Options go into
`/3ds/bulkslash/test.txt`: `--pilot N --hash 50 --frames N --fast --pictures N --tell N --saturn --navigator N --one-screen --select N` (0 to 6; without it no portrait, voice or arrow).
