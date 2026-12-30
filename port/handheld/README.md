# Handhelds: Anbernic RG DS Plus

A build with OpenGL ES 3 for handhelds whose GPU is too slow for the port's own renderer, made for the RG DS Plus (RK3566, Mali-G52,
two screens of 1024x768) with BananaOS. As everywhere: bring your own disc. No game data is in here.

This build is maintained by [KClough](https://github.com/KClough). Please report problems with it [on their fork](https://github.com/KClough/bulkslashdecomp/issues), not to the main project.

- `port/src/gles/render.c`: the picture. The same shapes and layers as `port/src/render.c`, but without its effects.
- `port/src/gles/bottom.c`: the second screen, driven beside SDL's KMSDRM.
- `port/src/gles/handheld.c`: which display the game is on, its refresh, and the BACK button (settings).
- `port/src/gles/maker.c`: a process of its own that makes the sound effects for "Effects at once: All".

## What is on the second screen
The radar, larger and in the middle; energy at the top left; points and time at the top; speed at the right. Behind them the stage's
own sky turns with the view. Everything else, messages for example, stays on the top one. Without `BULKSLASH_BOTTOM` the game has all
of it on one screen.

Save states (see [docs/STATES.md](../../docs/STATES.md)) keep what is on the second screen too. A state only works with the very same program.

## Building
On arm64 Linux (or in an arm64 container), with the development files of libdrm, GBM, EGL, OpenGL ES, ALSA and udev, after
`python tools/build.py --en` and `python port/tools/translate.py --en` (see [BUILDING.md](../../BUILDING.md); without `--en` for the
Japanese disc, which was not tried here):
```
cmake -S port -B build/handheld -DRENDERER=gles -DCMAKE_C_FLAGS="-fsigned-char -ffp-contract=off -mcpu=cortex-a55" \
      -DSDL_UNIX_CONSOLE_BUILD=ON -DFETCHCONTENT_SOURCE_DIR_SDL3=/path/to/SDL
cmake --build build/handheld
```
The first two flags are needed: the game's C counts on signed characters, and on sums that aren't fused. It was tested with SDL 3.4.22.

## Installing
`Bulk Slash.sh` goes to the folder of the ports; beside it a folder `bulkslash` with the program `bulkslash`, `gamecontrollerdb.txt` and your
disc image (`.chd`).

- `BULKSLASH_DISPLAY`: the display with the game (`DSI-2`)
- `BULKSLASH_BOTTOM`: the display with the radar and the rest (`DSI-1`)
- `BULKSLASH_ACCENT`: the color of the loading screen, `#rrggbb`

Each start takes 3 to 8 seconds: the disc is read, and each shader drawn once, before the title. Beside the game, that held up its sound.

## Speed
Measured on the RG DS Plus with both screens, about 70 seconds of each stage played by the test pilot: 30 pictures a second in all seven stages,
each shown for two refreshes. "View distance" and "Object distance" are at "Farthest" at first: with both, the two
slowest stages (4 and 5) were measured and hold 30 too. So are "Effects at once: All", "Clear sound", "Smooth
transparency", "Smooth films" and "Film motion: 30 FPS" (60 drops pictures); a process of its own makes the effects' sounds on another core at the start of
a stage. "Smooth motion" gives 53 to 59 on average, down to 47 in busy places (measured
with both distances at "Saturn"), so it is off at first.

Not tried yet: whole stages and bosses played by hand, the ending, rumble. The right stick isn't used: it rested far from its middle on the
unit this was made on.
