#!/bin/bash
# Passive current Linux boot path audit: no EFI variable writes, no services started or stopped.
set -u
umask 077
D="$HOME/.s10-diagnostics/reports"
[ -d "$D" ] && [ ! -L "$D" ] || exit 1
T=$(mktemp "$D/.boot-splash-audit.XXXXXXXX") || exit 1
trap 'rm -f -- "$T"' EXIT
export LC_ALL=C
{
 echo '===== Linux boot splash audit ====='
 echo 'Selected boot flags (only requested flags, not root UUID or unrelated kernel options):'
 if [ -r /proc/cmdline ]; then
   for flag in quiet splash; do if grep -Eq "(^| )$flag( |$)" /proc/cmdline; then echo "$flag=yes"; else echo "$flag=no"; fi; done
 else echo 'cmdline unavailable'; fi
 if command -v bootctl >/dev/null 2>&1; then
   echo 'Selected/default entry (standard bootctl only; filtered output):'
   timeout 8s bootctl status --no-pager 2>&1 | grep -Ei '^[[:space:]]*(Current Boot Loader|Current Boot Entry|Default Boot Loader Entry|Default Boot Entry|Selected Boot Loader Entry|Entry ID|Title|ID|Loader|Product|File):|Failed to read|Access denied|Permission denied' | grep -Eiv 'UUID|serial|machine-id' | head -40 || true
   timeout 8s bootctl list --no-pager 2>&1 | grep -Ei '^[[:space:]]*(title|id|type):' | head -50 || true
 else echo 'bootctl unavailable'; fi
 echo 'Plymouth configuration:'
 timeout 5s plymouth-set-default-theme 2>&1 || true
 echo 'Plymouth service statuses:'
 for u in plymouth-start.service plymouth-switch-root.service plymouth-quit.service plymouth-quit-wait.service; do
   echo "-- $u"; timeout 5s systemctl show "$u" --property=LoadState,ActiveState,SubState,Result,ExecMainCode,ExecMainStatus --no-pager 2>&1 || true
 done
 echo 'Plymouth journal, filtered to actual boot activity and errors:'
 timeout 10s journalctl -b --no-pager -o cat -n 120 -u plymouth-start.service -u plymouth-switch-root.service -u plymouth-quit.service -u plymouth-quit-wait.service 2>&1 | grep -Ei 'plymouth|splash|renderer|framebuffer|drm|failed|error|warn|permission|access denied|no entries|journal' | sed -E 's/[0-9a-fA-F]{8}-([0-9a-fA-F]{4}-){3}[0-9a-fA-F]{12}/<uuid>/g;s/([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}/<mac>/g' | head -100 || true
 echo 'Ordinary display driver inventory:'
 for card in /sys/class/drm/card[0-9]*; do
   [ -e "$card/device/driver" ] || continue
   case "${card##*/}" in *-*) continue;; esac
   printf '%s: ' "${card##*/}"; basename "$(readlink -f "$card/device/driver")"
 done
 echo 'NOTE: Plymouth operates only after Linux starts; U-Boot/UEFI output is outside its scope.'
 echo '===== END ====='
} > "$T" 2>&1
mv -f -- "$T" "$D/boot-splash-audit.txt"
trap - EXIT
printf '%s\n' 'Report: ~/.s10-diagnostics/reports/boot-splash-audit.txt'
