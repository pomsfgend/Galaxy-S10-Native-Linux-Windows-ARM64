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
 echo 'Console policy flags:'
 for flag in systemd.show_status=false rd.systemd.show_status=false plymouth.ignore-serial-consoles plymouth.debug=file:/var/log/plymouth-debug.log; do if grep -Fqw "$flag" /proc/cmdline; then echo "$flag=yes"; else echo "$flag=no"; fi; done
 if grep -Eq '(^| )plymouth\.debug( |$)' /proc/cmdline; then echo 'plain_plymouth_debug=yes'; else echo 'plain_plymouth_debug=no'; fi
 echo 'Current/previous Plymouth daemon renderer / VT log (filtered):'
 for file in /var/log/plymouth-debug.log /var/log/boot.log; do
   if [ -r "$file" ]; then
     echo "-- $file"
     grep -Ei 'renderer|framebuffer|/dev/fb|/dev/dri|terminal|virtual terminal|VT |activate|deactivate|failed|error|show splash|theme|script.so|g973f-furry|serial consoles detected|details forced|built-in theme' "$file" | tail -100 | sed -E 's/[0-9a-fA-F]{8}-([0-9a-fA-F]{4}-){3}[0-9a-fA-F]{12}/<uuid>/g;s/([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}/<mac>/g;s/(\b[0-9]{1,3}\.){3}[0-9]{1,3}\b/<ip>/g' || true
   else echo "$file unavailable to ordinary user"; fi
 done
 echo 'Previous kernel boot: scoped Plymouth and user-manager shutdown journal:'
 uid=$(id -u)
 timeout 12s journalctl -b -1 --no-pager -o short-monotonic -n 120 -u "user@$uid.service" -u plymouth-poweroff.service -u plymouth-reboot.service -u plymouth-switch-root-initramfs.service 2>&1 | grep -Ei 'plymouth|user manager|stop job|stopping|stopped|timeout|failed|error|function not implemented|no journal|boot|cannot|killing|terminated' | sed -E 's/[0-9a-fA-F]{8}-([0-9a-fA-F]{4}-){3}[0-9a-fA-F]{12}/<uuid>/g;s/([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}/<mac>/g' | tail -100 || true
 echo 'Previous user unit stop/timeout evidence (no unfiltered application logs):'
 timeout 12s journalctl --user -b -1 --no-pager -o short-monotonic -n 150 2>&1 | grep -Ei 'stop job|stopping|stopped|stop-sigterm|timed out|timeout|failed with result|killing|cannot|no journal|failed to get boot' | sed -E 's/[0-9a-fA-F]{8}-([0-9a-fA-F]{4}-){3}[0-9a-fA-F]{12}/<uuid>/g;s/([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}/<mac>/g' | tail -100 || true
 echo 'Active tty (ordinary exported only):'
 if [ -r /sys/class/tty/tty0/active ]; then cat /sys/class/tty/tty0/active; else echo 'tty active unavailable'; fi
 echo 'NOTE: Plymouth operates only after Linux starts; U-Boot/UEFI output is outside its scope.'
 echo '===== END ====='
} > "$T" 2>&1
mv -f -- "$T" "$D/boot-splash-audit.txt"
trap - EXIT
printf '%s\n' 'Report: ~/.s10-diagnostics/reports/boot-splash-audit.txt'
