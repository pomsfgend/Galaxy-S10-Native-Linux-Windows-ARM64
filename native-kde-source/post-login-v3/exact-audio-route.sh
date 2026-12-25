#!/bin/sh
# Exact G973F measured mixer baseline; default is read-only.
set -eu
export LC_ALL=C
mode=${1:---check}
case "$mode" in --check|--apply|--restore) ;; *) echo "usage: $0 [--check|--apply|--restore]" >&2; exit 2;; esac
[ "$#" -le 1 ] || exit 2
command -v amixer >/dev/null && command -v timeout >/dev/null || { echo "alsa-utils and timeout required" >&2; exit 2; }
readc(){ timeout 5s amixer -D "hw:$1" cget "name=$2"; }
value(){ printf '%s\n' "$1" | sed -n 's/^  : values=\([0-9][0-9]*\)$/\1/p'; }
expect(){ printf '%s\n' "$1" | grep -F -- "$2" >/dev/null; }
die(){ echo "$*" >&2; exit 1; }
load(){
  B=$(readc S10 'Bottom Analog PCM Volume') || return 1
  R=$(readc S10 'Receiver Analog PCM Volume') || return 1
  BD=$(readc S10 'Bottom Digital PCM Volume') || return 1
  RD=$(readc S10 'Receiver Digital PCM Volume') || return 1
  X=$(readc S10Mic 'AIF1TX1 Input 1') || return 1
  Y=$(readc S10Mic 'AIF1TX2 Input 1') || return 1
  for a in "$B" "$R"; do
    expect "$a" 'type=INTEGER' && expect "$a" 'values=1,min=0,max=20' && expect "$a" 'dBscale-min=0.50dB,step=1.00dB' || return 1
  done
  for a in "$BD" "$RD"; do
    expect "$a" 'type=INTEGER' && expect "$a" 'values=1,min=0,max=913' && [ "$(value "$a")" = 817 ] || return 1
  done
  for a in "$X" "$Y"; do
    expect "$a" 'type=ENUMERATED' && expect "$a" "Item #0 'None'" && expect "$a" "Item #12 'IN3L'" && expect "$a" "Item #14 'IN4L'" || return 1
  done
  bottom=$(value "$B"); receiver=$(value "$R"); tx1=$(value "$X"); tx2=$(value "$Y")
  [ "$receiver" = 0 ] || return 1
  state="$bottom:$tx1:$tx2"
  case "$state" in 0:0:0|14:12:14) ;; *) return 1;; esac
}
writec(){ timeout 5s amixer -D "hw:$1" cset "name=$2" "$3" >/dev/null; }
load || die "Unexpected or mixed mixer state; no write performed."
printf 'Bottom=%s Receiver=%s Digital=817/817 TX=%s/%s\n' "$bottom" "$receiver" "$tx1" "$tx2"
[ "$mode" = --check ] && exit 0
case "$mode" in --apply) target=14:12:14; nb=14; nx=12; ny=14;; --restore) target=0:0:0; nb=0; nx=0; ny=0;; esac
[ "$state" = "$target" ] && { echo "Already at requested baseline."; exit 0; }
ob=$bottom; ox=$tx1; oy=$tx2
rollback(){
  echo "Change not verified; attempting original values for only these three controls." >&2
  writec S10 'Bottom Analog PCM Volume' "$ob" || :
  writec S10Mic 'AIF1TX1 Input 1' "$ox" || :
  writec S10Mic 'AIF1TX2 Input 1' "$oy" || :
  if load && [ "$state" = "$ob:$ox:$oy" ]; then echo "Original values verified restored." >&2
  else echo "Rollback NOT verified; inspect mixer controls." >&2; fi
}
# Change routing first, then documented bottom speaker analog baseline. No receiver/digital changes.
if writec S10Mic 'AIF1TX1 Input 1' "$nx" && writec S10Mic 'AIF1TX2 Input 1' "$ny" && writec S10 'Bottom Analog PCM Volume' "$nb" && load && [ "$state" = "$target" ]; then
 echo "Requested three controls verified; no playback, capture or automatic persistence."
else
 rollback; exit 1
fi

