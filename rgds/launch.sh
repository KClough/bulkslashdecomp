#!/bin/sh
# Bulk Slash for BananaOS on the RG DS Plus: the game on the top screen, the radar on the bottom one. Plays from your own disc
# image in disc/; says on the screen where it goes when there is none. Back or Select = settings (there: Quit)
DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR" || exit 1
[ -f log.txt ] && mv -f log.txt log.old.txt
export HOME="$DIR" XDG_CONFIG_HOME="$DIR/config" XDG_DATA_HOME="$DIR/config" XDG_CACHE_HOME="$DIR/cache"
export SDL_VIDEO_DRIVER=kmsdrm SDL_AUDIO_DRIVER=alsa
export SDL_VIDEO_DISPLAY_PRIORITY="${BANANA_TOP:-DSI-2}"           # for rgds-say
export BULKSLASH_DISPLAY="${BANANA_TOP:-DSI-2}"
export BULKSLASH_BOTTOM="${BANANA_BOTTOM:-DSI-1}"                   # the radar and the rest; empty: all on the top screen
export SDL_GAMECONTROLLERCONFIG_FILE="$DIR/gamecontrollerdb.txt" RGDS_SAY_PADS="$DIR/gamecontrollerdb.txt"
# the loading screen in the color of BananaOS's menu
export BULKSLASH_ACCENT="$("$DIR/rgds-say" --print-accent 2>/dev/null | sed -n 's/.*title \(#[0-9a-f]*\).*/\1/p')"
say() { "$DIR/rgds-say" --wait --yes "Back" --no "" "$@" 2>>"$DIR/log.txt"; }

# a .bin alone has no CD music, so a .cue goes first
DISC=
for f in disc/*.chd disc/*.CHD disc/*.cue disc/*.CUE disc/*.iso disc/*.ISO disc/*.bin disc/*.BIN; do
  case "$f" in disc/._*) continue;; esac
  [ -f "$f" ] && { DISC=$f; break; }
done
if [ -z "$DISC" ]; then
  say "Bulk Slash needs your disc" "Put the image of your own disc on the SD card, in" "" "  roms/ports/bulkslash-rgds/disc/" "" \
    "It has to be the Saturn disc with the English patch 1.001: a CHD, or a CUE with its BIN files." "" "Then start the game again."
  exit 0
fi

# the menu's launch sound may still hold the speaker (no dmix): wait up to 3 s for it
i=0
while [ $i -lt 30 ] && ls -l /proc/[0-9]*/fd 2>/dev/null | grep -q '/dev/snd/pcmC[0-9]D[0-9]p'; do sleep 0.1; i=$((i+1)); done
# the bottom screen's light on, and as it was afterwards
BL=/sys/class/backlight/backlight0/bl_power
OLD_BL=$(cat $BL 2>/dev/null)
echo 0 2>/dev/null > $BL
# local overrides
[ -f "$DIR/env.sh" ] && . "$DIR/env.sh"
./bulkslash "$DISC" >> "$DIR/log.txt" 2>&1
S=$?
[ -n "$OLD_BL" ] && echo "$OLD_BL" 2>/dev/null > $BL
# it stopped with an error: say so
if [ $S -ne 0 ]; then
  if grep -q "the Japanese game starts" data/log.txt 2>/dev/null; then
    say "This needs the English patch" "This version of Bulk Slash plays only the disc with the English patch 1.001." "" \
      "Your image in disc/ is a different one."
  else
    say "Bulk Slash stopped" "The end of its log:" "" "$(tail -n 8 "$DIR/log.txt" | cut -c1-120)"
  fi
fi
exit 0
