# Building

## The decomp
Needs Python 3, GNU binutils for `sh-elf` (on Debian and Ubuntu, and so in WSL: `apt install binutils-sh-elf`; tested
with 2.40) and your disc image in `gamefiles/`. A `.chd` also needs `chdman`, which comes with MAME
(`apt install mame-tools`).
```
python tools/build.py
```
Add `--en` for the English patch, here and to the other tools: its files go to `decomp/en/` and `build/en/`.

The assembly is the game's own code, so it isn't in the repo: this takes the files from your disc, makes
`decomp/*.s` from them, builds each program and checks that it is the same as the original. If the tools aren't in
`PATH`, set `SH_PREFIX` to what comes before `as` (such as `C:/sh/bin/sh-elf-`), and `CHDMAN` to `chdman`.

What the assembly is made from:
- `decomp/symbols.txt`: names of routines and variables, by program. A name given in one is given to the same routine in
  the others
- `decomp/hardware.txt`: the Saturn's registers and the boot ROM's routines
- `decomp/entries.txt`: code that can't be found by following the program

## The C
`match/PROGRAM/*.c` is C that the game's own compiler turns into the same bytes:
```
python tools/cmatch.py
```
Needs that compiler, Cygnus 2.7-96Q3 for the Saturn, which isn't in the repo: put the folder with `CC1.EXE`, `CPP.EXE`,
`GO32.EXE` and `EMU387` at `compiler/`, or set `COMPILER_DIR` to it. It is a DOS program and is run in
[DOSBox](https://www.dosbox.com) (`dosbox` in `PATH`, or `DOSBOX` set to it). `-v` shows both sides of a routine that differs.

## Tools
- `tools/disc.py`: takes the files out of the disc image, to `build/jp/disc/` and `build/en/disc/`
- `tools/modules.py`: the programs, and where each is loaded
- `tools/sh2.py`: SH-2 instructions
- `tools/codemap.py`: finds the code; run it for how much of each program is code
- `tools/names.py`: names, and the same routine in several programs
- `tools/gen_asm.py`: makes the assembly, and counts the names
- `tools/left.py`: which of the game's routines have no matching C yet

For finding C that matches (these need `pycparser`):
- `tools/autodraft.py`: a first draft of each routine, in `build/draft/`
- `tools/trydraft.py PROGRAM FILE`: compiles several versions of a routine and shows how far each is from the original
- `tools/permute.py PROGRAM ROUTINE`: makes small changes to a draft until it matches
- `tools/adopt.py PROGRAM`: puts the drafts that match in `match/`, in the files that `match/files.txt` lists

## The port
Needs Python 3 with `pycparser`, CMake 3.20, a C compiler, and the decomp's files from your disc (`python tools/build.py`).
```
python port/tools/translate.py
cmake -S port -B build/port
cmake --build build/port --config Release
```
CMake uses an installed SDL3, or fetches 3.2.20. For Windows it is built on Linux (or WSL) with MinGW: add
`-DCMAKE_TOOLCHAIN_FILE=port/mingw.cmake` to the first `cmake`.

For a Linux handheld with a mobile graphics chip (Adreno, Mali) add `-DMOBILE_GPU=ON`: it draws with the lean shaders of the
Android version, and Auto resolution may go below the display's.

For the Anbernic RG DS Plus see [port/handheld](port/handheld/README.md).

## Releases
```
python3 port/tools/package.py windows linux android
```
The downloads go to `build/release/`. The version is the one in `port/CMakeLists.txt`.
- **Windows:** needs `gcc-mingw-w64-x86-64-posix`.
- **Linux / Steam Deck:** needs Docker; it is built in Valve's Steam Runtime 3, so that it runs on older systems too.
- **Android:** needs git, a JDK (17 or newer), and `ANDROID_HOME` with NDK 28.2.13676358 and CMake 3.31.6. Without a key it makes a test
  app that installs beside the real one.

The script stops if a program needs a library that players may not have.

To sign the Android release, either copy `port/android/keystore.properties.example` to `keystore.properties` and fill it in, or
make it with `package.py android-unsigned`, put it in a draft release and start the "Sign Android" workflow, which has the key
as repository secrets. The key and its passwords never go in the repo.
