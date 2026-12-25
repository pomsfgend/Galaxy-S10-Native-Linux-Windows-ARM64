#!/bin/sh
# Read-only sleep-vs-display diagnostic. Run after the observed immediate wake.
export LC_ALL=C
section(){ printf '\n== %s ==\n' "$1"; }
section "Kernel sleep capability (read only)"
for f in /sys/power/state /sys/power/mem_sleep; do
 [ -r "$f" ] && printf '%s: %s\n' "$f" "$(cat "$f" 2>/dev/null)"
done
section "System suspend service status"
if command -v systemctl >/dev/null 2>&1; then
 timeout 5s systemctl show systemd-suspend.service -p ActiveState -p SubState -p Result -p ExecMainStatus
fi
section "Recent kernel suspend transitions (filtered)"
if command -v journalctl >/dev/null 2>&1; then
 timeout 8s journalctl -b -k -o cat --no-pager -n 1500 2>/dev/null | grep -Ei '(^PM: (suspend entry|suspend exit|suspend devices|early wake|Some devices failed|failed to suspend|wakeup)|^Freezing (user space processes|remaining freezable tasks)|^Restarting tasks|^OOM killer (disabled|enabled))' | tail -n 45
 timeout 8s journalctl -b -u systemd-suspend.service -o cat --no-pager -n 100 2>/dev/null | grep -Ei 'sleep operation|suspend|wakeup|failed' | tail -n 20
fi
section "DRM connector output/DPMS"
for d in /sys/class/drm/card*-*; do
 [ -r "$d/dpms" ] || continue
 printf '%s dpms=%s' "${d##*/}" "$(cat "$d/dpms" 2>/dev/null)"
 [ -r "$d/enabled" ] && printf ' enabled=%s' "$(cat "$d/enabled" 2>/dev/null)"
 printf '\n'
done
section "KDE PowerDevil service (active graphical user only)"
if [ "$(id -u)" -ne 0 ] && command -v systemctl >/dev/null 2>&1; then
 timeout 5s systemctl --user show plasma-powerdevil.service -p ActiveState -p SubState -p Result
else printf 'Run in active non-root KDE session for user service.\n'; fi
printf '\nNo suspend, lock, DPMS or configuration action was requested by this script.\n'

