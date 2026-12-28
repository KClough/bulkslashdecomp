# Bulk Slash on the RG DS Plus

A build of [wootbeer's Bulk Slash port](https://github.com/wootbeer/bulkslashdecomp) for the Anbernic RG DS Plus running
[BananaOS](https://github.com/Bananalinux/BananaLinux), as a Ports entry: the game on the top screen, the radar, energy, points,
time and speed on the bottom one. The decompilation and the port are wootbeer's work, thank you! This adds an OpenGL ES
renderer and the second screen ([port/handheld](../port/handheld/README.md)), and here a package with a launcher.

I maintain this build. **Please report problems with it [here](https://github.com/KClough/bulkslashdecomp/issues)**, not to the
original project.

**No disc image is included.** You need your own disc of Bulk Slash with the English patch 1.001. The Japanese disc doesn't work
with this package.

## Install

1. Download `bulkslash-rgds-v...zip` from [Releases](https://github.com/KClough/bulkslashdecomp/releases).
2. Unzip it into the top folder of the SD card that holds BananaOS, the one with the `roms` folder in it. If your computer
   asks about the `roms` folder, choose to merge, not to replace: replacing it would delete the games in it.
3. Put your disc image in `roms/ports/bulkslash-rgds/disc/`: a CHD, or a CUE with its BIN files.
4. Put the card back and start **Ports > Bulk Slash (RG DS Plus)**. If it isn't there, restart the handheld. Without a disc image
   it says on the screen where to put it.

**Update:** close the game and unzip the new version the same way, merging the folders. Your saves and settings (`data/`) and your
disc image stay, since the zip has none of them. Save states only work with the version that made them, so use the game's own
saves to keep your progress.

**Remove:** delete the folder `roms/ports/bulkslash-rgds` and `roms/ports/Bulk Slash (RG DS Plus).sh`. Your saves and your disc
image are in that folder, so copy what you want to keep first.

## Controls

Back or Select opens the settings: save states, picture, sound, buttons, and Quit. The right stick isn't used.

## Build

You need Docker, and Python 3 with `pycparser` and the tools named in [BUILDING.md](../BUILDING.md). First make the game's C from
your own disc, then the package:

```
python tools/build.py --en
python port/tools/translate.py --en
rgds/build.sh
```

It writes the zip to `rgds/out/`. The program has the game's code translated to C compiled in, like the original project's own
downloads. Please don't publish `port/gen/` or `rgds/out/` with a disc image in it.

## Licence

GNU GPL 3 (`COPYING`), as the original project. SDL is under the zlib licence (`licenses/SDL3.txt`). Unofficial, and not
affiliated with the rights holders.
