#!/bin/bash
# inputs.sh sum: a sum of all in the repo that port/gen and port/n3ds/gen are made with. inputs.sh put FOLDER: both, and that sum, into a
# checkout of the branch n3ds-gen, which the automatic build takes them from.
set -euo pipefail; cd "$(dirname "$0")/../../.."
sum() { git ls-files -z match decomp tools port/src/hle.h port/tools/translate.py port/n3ds/tools | LC_ALL=C sort -z | xargs -0 cat | sha256sum | cut -d' ' -f1; }
case ${1:-} in
sum) sum;;
put) mkdir -p "$2/port/gen" "$2/port/n3ds/gen"; cp port/gen/*.[ch] "$2/port/gen/"; cp port/n3ds/gen/driver.h port/n3ds/gen/dsp.c "$2/port/n3ds/gen/"; sum > "$2/made_from";;
*) sed -n 2,3p "$0"; exit 1;;
esac
