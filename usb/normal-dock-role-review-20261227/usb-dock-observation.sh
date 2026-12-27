#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Bounded keyboard-free dock observation. Only a local report is written.
set -u
umask 077
D="$HOME/.s10-diagnostics"; R="$D/reports"; helper="$D/usb-dock-passive-report.sh"
[[ -d "$D" && -d "$R" && ! -L "$D" && ! -L "$R" && -f "$helper" && ! -L "$helper" ]] || exit 1
out="$R/usb-dock-observation.txt"; [[ ! -L "$out" ]] || exit 1
tmp=$(mktemp "$R/.usb-dock.XXXXXXXX") || exit 1
complete=0
cleanup(){ if (( complete == 0 )) && [[ -f "$tmp" ]]; then mv -f -- "$tmp" "$out.incomplete"; fi; }
trap cleanup EXIT; trap 'exit 130' INT; trap 'exit 143' TERM
printf '===== USB dock observation =====\nNo data-role, CC, VBUS or power changes are requested by this script.\n' > "$tmp"
sample(){ local name="$1"; printf '\n=== %s ===\n' "$name" >> "$tmp"; date -u +%FT%TZ >> "$tmp"; timeout --kill-after=1s 7s bash "$helper" >> "$tmp" 2>&1 || return 1; }
echo 'Проверка док-станции: отключи её. Первый снимок состояния через 5 секунд.'; sleep 5; sample 'before attachment' || exit 1
echo 'Подключи запитанную док-станцию обычным способом. Подожди 12 секунд.'; sleep 12; sample 'after attachment' || exit 1
echo 'Теперь отключи док-станцию обычным способом. Подожди 12 секунд.'; sleep 12; sample 'after removal' || exit 1
printf '\n===== END =====\n' >> "$tmp"; mv -f -- "$tmp" "$out" || exit 1; complete=1
