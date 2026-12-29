#!/bin/sh
# Builds Bulk Slash for the RG DS Plus (BananaOS) in an arm64 container. Writes rgds/out/bulkslash-rgds-v<VERSION>.zip, which
# holds no disc image and no save. port/gen/ comes first, from your own disc (see README.md)
set -eu
cd "$(dirname "$0")"
V=$(cat VERSION)
[ -e ../port/gen/main.c ] || { echo "port/gen is empty: see rgds/README.md, Build"; exit 1; }
docker image inspect bulkslash-rgds-build >/dev/null 2>&1 || docker build --platform linux/arm64 -t bulkslash-rgds-build .
rm -rf out/stage; mkdir -p out/dl out/stage
docker run --rm --platform linux/arm64 -v "$PWD/..:/src" -w /src/rgds bulkslash-rgds-build sh inside.sh
S=out/stage/roms/ports; D=$S/bulkslash-rgds
cp "Bulk Slash (RG DS Plus).sh" $S/
cp launch.sh menu-picture.sh box.png README.md $D/; cp ../port/handheld/gamecontrollerdb.txt $D/
cp ../COPYING $D/COPYING
echo "$V" > $D/VERSION
mkdir -p $D/disc
printf 'The image of your own Bulk Slash disc with the English patch 1.001 goes here: a CHD, or a CUE with its BIN files.\n' > "$D/disc/PUT YOUR DISC HERE.txt"
chmod 755 "$S/Bulk Slash (RG DS Plus).sh" $D/launch.sh $D/menu-picture.sh $D/bulkslash $D/rgds-say
rm -f out/bulkslash-rgds-v*.zip*
(cd out/stage && find . -name .DS_Store -delete && zip -q -9 -X -r ../bulkslash-rgds-v$V.zip roms)
(cd out && shasum -a 256 bulkslash-rgds-v$V.zip > bulkslash-rgds-v$V.zip.sha256)
ls -l out/bulkslash-rgds-v$V.zip
