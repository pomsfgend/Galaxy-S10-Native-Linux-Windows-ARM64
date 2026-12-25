#!/bin/bash
# One second ordinary read-only native telemetry, no benchmark or thermal changes.
set -u
umask 077
D="$HOME/.s10-diagnostics/reports"; [ -d "$D" ] && [ ! -L "$D" ] || exit 1
T=$(mktemp -d "$D/.thermal-passive.XXXXXXXX") || exit 1
trap 'rm -f -- "$T/data" "$T/report"; rmdir "$T"' EXIT
helper="$HOME/.local/share/g973f-benchmark/passive-performance-audit.sh"
[ -f "$helper" ] || exit 1
bash "$helper" 1 "$T/data" || exit 1
[ -s "$T/data" ] || exit 1
{ cat "$T/data"; echo '===== END ====='; } > "$T/report"
mv -f -- "$T/report" "$D/thermal-passive.txt"
