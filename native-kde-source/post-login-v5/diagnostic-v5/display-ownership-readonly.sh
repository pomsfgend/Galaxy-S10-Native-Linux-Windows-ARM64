#!/bin/bash
# Ordinary read-only display ownership inventory; no /dev/mem, debugfs, register access, module load or writes.
set -u
printf '===== G973F display ownership =====\n'
printf 'kernel: '; uname -r
for x in /sys/class/drm/card[0-9]*; do
 [ -e "$x" ] || continue
 case "${x##*/}" in *-*) continue;; esac
 printf 'DRM %s: ' "${x##*/}"; readlink -f "$x/device/driver" 2>/dev/null | sed 's@.*/@@' || true
 done
for x in /sys/class/drm/card*-*; do
 [ -f "$x/status" ] || continue
 printf '%s: ' "${x##*/}"; cat "$x/status" 2>/dev/null
 if [ -r "$x/modes" ]; then sed -n '1,12p' "$x/modes"; fi
 done
printf 'framebuffer owners\n'
for x in /sys/class/graphics/fb[0-9]*; do
 [ -f "$x/name" ] || continue
 printf '%s: ' "${x##*/}"; cat "$x/name"; [ -r "$x/virtual_size" ] && cat "$x/virtual_size"
 done
printf 'Platform device ownership (only display-controller, DSIM and DPU SysMMU)\n'
for x in /sys/bus/platform/devices/*; do
 case "${x##*/}" in *19030000*|*19080000*|*190a0000*|*ca000000*) ;; *) continue;; esac
 printf '%s driver=' "${x##*/}"; if [ -L "$x/driver" ]; then basename "$(readlink -f "$x/driver")"; else echo unbound; fi
 if [ -L "$x/iommu_group" ]; then printf '  iommu_group='; basename "$(readlink -f "$x/iommu_group")"; else echo '  iommu_group=not-exported'; fi
 done
printf 'Backlight class\n'
for x in /sys/class/backlight/*; do
 [ -d "$x" ] || continue
 printf '%s\n' "${x##*/}"
 for prop in type brightness max_brightness actual_brightness bl_power; do [ -r "$x/$prop" ] && printf '%s=%s\n' "$prop" "$(cat "$x/$prop")"; done
 done
printf 'Loaded display modules\n'
grep -E '^(exynos9820_decon|simpledrm|panfrost|exynos_iommu) ' /proc/modules 2>/dev/null || true
printf 'Relevant ordinary kernel log (if accessible)\n'
if dmesg >/dev/null 2>&1; then dmesg | grep -Ei 'simpledrm|simple-framebuffer|framebuffer_region|DECON0|exynos9820-decon|SysMMU DPU0|s10-panel' | tail -40 || true; else echo 'dmesg not available to current user'; fi
printf 'NOTE: no ordinary exported hardware run-status/actual IOVA proof is assumed; absent means unknown.\n===== END =====\n'
