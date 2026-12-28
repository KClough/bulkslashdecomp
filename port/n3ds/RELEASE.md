Bulk Slash for the New Nintendo 3DS, with stereoscopic 3D (3D slider): built on [wootbeer's decompilation](https://github.com/wootbeer/bulkslashdecomp). **No game data is included**: you need your own disc. Like the desktop downloads, the program has the game's code translated to C in it.

New in v0.1.1: smoother play.

- Stage 2, the heaviest, now keeps 30 pictures a second in its busy parts. v0.1.0 was late there with up to a quarter of the pictures, measured in 3D at the farthest view distance.
- The ground no longer costs extra time twice a second, in any stage.
- The short pause when a stage starts now falls while the screen is black or nearly black.
- Save states of v0.1.0 can't be loaded. Normal saves and settings stay.

You need:

- a **New** 3DS, New 3DS XL or New 2DS XL with custom firmware. The original 3DS, 3DS XL and 2DS can't run it.
- your own disc of Bulk Slash with the English patch 1.001, as `/3ds/bulkslash/bulkslash.bin` on the SD card ([how to make it](https://github.com/KClough/bulkslashdecomp/blob/n3ds/port/n3ds/README.md#install)). The Japanese disc isn't tested on the 3DS.
- `/3ds/dspfirm.cdc` for sound (dumped with DSP1)

Pick one:

- `bulkslash.cia` puts the game on the HOME Menu: install it with FBI
- `bulkslash.3dsx` starts from the Homebrew Launcher: copy it to `/3ds/`

Or scan this with FBI (Remote Install, then Scan QR Code) to install the CIA of this version:

{QR}

What is in it:

- 30 pictures a second in the stages, as on the Saturn, in 3D and in wide screen
- radar, energy, weapon, points, time and speed on the lower screen
- SELECT opens the settings: save states, picture, volumes, buttons, cheats

What has been tested: I played this version on my New 3DS, installed from a CIA I built on my Mac from the same source, and it plays well. GitHub built the files here. I haven't played the game from start to finish.

Controls and more in the [README](https://github.com/KClough/bulkslashdecomp/blob/n3ds/port/n3ds/README.md). Please don't report problems of the 3DS version to the original project.

An unofficial fan project, not connected to Hudson Soft, Konami or Sega.
