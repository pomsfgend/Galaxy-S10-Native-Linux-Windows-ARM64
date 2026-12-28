#!/bin/sh
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
command -v python3 >/dev/null 2>&1 || { echo 'Python 3 is required.' >&2; exit 2; }
exec python3 "$HERE/beginner-v9.py" "$@"
