#!/bin/bash
# release_page.sh TAG OWNER/REPO FOLDER: the QR code of that release's .cia, for FBI, and the release's text with it. Needs qrencode and zbarimg
set -euo pipefail; cd "$(dirname "$0")/.."
files="https://github.com/$2/releases/download/$1"; mkdir -p "$3"
qrencode -l M -s 12 -m 4 -o "$3/bulkslash-qr.png" "$files/bulkslash.cia"
[ "$(zbarimg -q --raw "$3/bulkslash-qr.png")" = "$files/bulkslash.cia" ] || { echo "The QR code can't be read"; exit 1; }
[ "$(grep -c '^{QR}$' RELEASE.md)" = 1 ] || { echo "RELEASE.md needs one line {QR}"; exit 1; }
sed "s#^{QR}\$#<img src=\"$files/bulkslash-qr.png\" width=\"300\" alt=\"QR code of bulkslash.cia\">#" RELEASE.md > "$3/notes.md"
