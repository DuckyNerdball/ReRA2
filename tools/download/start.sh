#!/bin/sh
set -eu
cd "$(dirname "$0")"
if ! command -v python3 >/dev/null 2>&1; then
    echo "ReRA2 requires Python 3.11 or newer. See README.txt." >&2
    exit 1
fi
exec python3 -B start.py "$@"
