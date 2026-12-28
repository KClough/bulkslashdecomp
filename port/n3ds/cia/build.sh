#!/bin/bash
# build.sh: build/n3ds-play/bulkslash.elf as build/n3ds-play/bulkslash.cia. Needs makerom (github.com/3DSGuy/Project_CTR), or MAKEROM=its path.
# The box and the title's music in banner.bnr, and the icon, are Hudson Soft's.
set -euo pipefail; cd "$(dirname "$0")"; O=../../../build/n3ds-play
"${MAKEROM:-makerom}" -f cia -o "$O/bulkslash.cia" -elf "$O/bulkslash.elf" -rsf bulkslash.rsf -icon icon.smdh -banner banner.bnr -exefslogo -target t
ls -l "$O/bulkslash.cia"
