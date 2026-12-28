#!/bin/sh
# Bulk Slash for BananaOS on the RG DS Plus: everything is in bulkslash-rgds/ (launch.sh)
exec sh "$(cd "$(dirname "$0")" && pwd)/bulkslash-rgds/launch.sh" "$@"
