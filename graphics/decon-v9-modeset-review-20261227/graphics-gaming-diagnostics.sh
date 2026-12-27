#!/bin/sh
# Read-only diagnostics except log output; optional bounded GUI smoke tests.
# Run as the logged-in user in KDE Wayland, not as root.
set -u
umask 077
dir="${1:-$HOME/.s10-diagnostics/reports/graphics-gaming}"
mkdir -p "$dir" || exit 1
run() {
 name=$1; shift
 if ! command -v "$1" >/dev/null 2>&1; then
  printf 'UNAVAILABLE: %s\n' "$1" >"$dir/$name.txt"; return
 fi
 timeout 35s "$@" >"$dir/$name.txt" 2>&1
 printf '\nexit=%s\n' "$?" >>"$dir/$name.txt"
}
run packages pacman -Q mesa libdrm vulkan-icd-loader vulkan-tools vulkan-panfrost vulkan-mesa-implicit-layers libkscreen
run kscreen kscreen-doctor -j
run gl-info glxinfo -B
run egl-info eglinfo
run vulkan-summary vulkaninfo --summary
{
 for f in /sys/class/drm/card*-DSI-1/{status,modes} /sys/class/devfreq/*/{name,cur_freq,min_freq,max_freq,available_frequencies}; do
  [ -r "$f" ] || continue
  printf '\n%s\n' "$f"; cat "$f"
 done
} >"$dir/drm-devfreq.txt"
# No experimental overrides (VK_DRIVER_FILES, PAN_I_WANT_A_BROKEN_VULKAN_DRIVER).
# Benchmarks require explicit test choice, not launched during passive collection.
if [ "${2:-}" = "--smoke" ]; then
 run glmark2 glmark2-es2-wayland --benchmark build
 run vkcube vkcube --c 120
fi
printf '%s\n' "$dir"
