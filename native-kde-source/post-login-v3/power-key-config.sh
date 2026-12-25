#!/bin/sh
# KDE PowerDevil 6.8.4-1: ordinary profile configuration only.
# Run in installed Arch rootfs as the actual KDE user (or equivalent offline user context).
set -eu
export LC_ALL=C
umask 077
mode=${1:---check}
conf=${2:-${XDG_CONFIG_HOME:-$HOME/.config}/powerdevilrc}
backup=${3:-}
die(){ echo "$*" >&2; exit 1; }
case "$mode" in --check|--apply-toggle|--apply-off|--restore) ;; *) die "Usage: $0 [--check|--apply-toggle|--apply-off|--restore] [ABS_CONFIG] [BACKUP]";; esac
[ "$#" -le 3 ] || die "Too many arguments"
case "$conf" in /*/powerdevilrc) ;; *) die "Expected absolute path to the exact powerdevilrc";; esac
command -v kreadconfig6 >/dev/null && command -v kwriteconfig6 >/dev/null && command -v pacman >/dev/null || die "KDE config tools and package DB required"
[ "$(pacman -Q powerdevil 2>/dev/null)" = 'powerdevil 6.8.4-1' ] || die "Unexpected PowerDevil version; no configuration changed"
[ ! -L "$conf" ] || die "Refusing symbolic config path"
get(){ kreadconfig6 --file "$conf" --group "$1" --group SuspendAndShutdown --key PowerButtonAction --default '__unset__'; }
setkey(){ kwriteconfig6 --file "$conf" --group "$1" --group SuspendAndShutdown --key PowerButtonAction "$2"; }
hash(){ sha256sum "$1" | awk '{print $1}'; }
report(){ for profile in AC Battery LowBattery; do printf '%s PowerButtonAction=%s\n' "$profile" "$(get "$profile")"; done; }
report
[ "$mode" = --check ] && exit 0
[ -n "$backup" ] || die "Supply a dedicated backup file path"
case "$backup" in /*) ;; *) die "Backup must be an absolute path";; esac
[ "$backup" != "$conf" ] && [ ! -L "$backup" ] && [ ! -L "$backup.sha256" ] || die "Unsafe backup path"
[ -f "$conf" ] || die "No existing regular powerdevilrc; create it in the correct normal user's config first or use GUI"
case "$mode" in
 --restore)
  [ -f "$backup" ] && [ -f "$backup.sha256" ] || die "Missing verified backup"
  expected=$(cat "$backup.sha256")
  [ "$(hash "$conf")" = "$expected" ] || die "Config changed since application; refusing to overwrite newer edits"
  cp -p -- "$backup" "$conf"
  cmp -s "$backup" "$conf" || die "Restore verification failed"
  echo "Exact prior configuration restored."
  report; exit 0;;
 --apply-toggle) target=128;;
 --apply-off) target=64;;
esac
[ ! -e "$backup" ] && [ ! -e "$backup.sha256" ] || die "Backup already exists; choose a fresh path"
# Exact prior config copy (no new automatic power, sleep or system-wide settings).
( set -C; cat "$conf" > "$backup" ) || die "Backup failed"
cmp -s "$conf" "$backup" || die "Backup verification failed"
apply(){
 for profile in AC Battery LowBattery; do setkey "$profile" "$target" || return 1; done
 for profile in AC Battery LowBattery; do [ "$(get "$profile")" = "$target" ] || return 1; done
}
if apply; then
 ( set -C; hash "$conf" > "$backup.sha256" ) || { cp -p -- "$backup" "$conf"; die "Unable to save applied receipt; restored prior config"; }
 echo "Verified only the three profile PowerButtonAction keys. Change takes effect next normal KDE login; no immediate screen/suspend action."
 report
else
 cp -p -- "$backup" "$conf"
 cmp -s "$backup" "$conf" || die "Rollback failed; preserve backup"
 die "Configuration was not verified; restored prior contents"
fi

