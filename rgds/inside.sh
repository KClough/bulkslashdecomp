#!/bin/sh
# in the container: SDL 3 (linked in), the game, and rgds-say, which shows the launcher's messages
set -eu
D=/src/rgds/out/stage/roms/ports/bulkslash-rgds; S=/src/rgds/out/sdl-src; T=/src/rgds/out/dl/sdl3.tar.gz; B=/tmp/build
mkdir -p "$D/licenses"
[ -s $T ] || curl -fsSL -o $T https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
echo "60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427  $T" | sha256sum -c
rm -rf $S; mkdir -p $S; tar xzf $T -C $S --strip-components=1
cmake -G Ninja -S /src/port -B $B -DRENDERER=gles -DFETCHCONTENT_SOURCE_DIR_SDL3=$S -DSDL_UNIX_CONSOLE_BUILD=ON -DSDL_TESTS=OFF \
  -DSDL_TEST_LIBRARY=OFF -DCMAKE_C_FLAGS="-fsigned-char -ffp-contract=off -mcpu=cortex-a55 -ffile-prefix-map=/src/=" > /src/rgds/out/cmake.txt
ninja -C $B > /src/rgds/out/ninja.txt || { tail -30 /src/rgds/out/ninja.txt; exit 1; }
cp $B/bulkslash "$D/"
gcc -O2 -mcpu=cortex-a55 -I$S/include -o "$D/rgds-say" /src/rgds/setup/say.c "$(find $B -name libSDL3.a | head -1)" -lm -ldl -lpthread
strip "$D/bulkslash" "$D/rgds-say"
cp $S/LICENSE.txt "$D/licenses/SDL3.txt"
