#!/bin/sh
# Bulk Slash (Hudson, Saturn 1997; own arm64 build of the decompilation's port, OpenGL ES) for BananaOS on the RG DS Plus
DIR="$(cd "$(dirname "$0")" && pwd)/bulkslash"
cd "$DIR" || exit 1
# the menu's launch sound may still hold the speaker (no dmix): wait up to 3 s for it
i=0
while [ $i -lt 30 ] && ls -l /proc/[0-9]*/fd 2>/dev/null | grep -q '/dev/snd/pcmC[0-9]D[0-9]p'; do
  sleep 0.1; i=$((i+1))
done
export HOME="$DIR" XDG_CONFIG_HOME="$DIR/config" XDG_DATA_HOME="$DIR/config" XDG_CACHE_HOME="$DIR/cache"
export SDL_VIDEO_DRIVER=kmsdrm SDL_AUDIO_DRIVER=alsa
export BULKSLASH_DISPLAY="${BANANA_TOP:-DSI-2}"
export BULKSLASH_BOTTOM="${BANANA_BOTTOM:-DSI-1}"       # radar, energy, points, time and speed; empty: all on the top screen
[ -f "$DIR/gamecontrollerdb.txt" ] && export SDL_GAMECONTROLLERCONFIG_FILE="$DIR/gamecontrollerdb.txt"
# the bottom screen's light on, and as it was afterwards
BL=/sys/class/backlight/backlight0/bl_power
OLD_BL=$(cat $BL 2>/dev/null)
echo 0 > $BL 2>/dev/null

./bulkslash "$DIR"/*.chd > "$DIR/output.txt" 2>&1
[ -n "$OLD_BL" ] && echo "$OLD_BL" > $BL 2>/dev/null
exit 0
