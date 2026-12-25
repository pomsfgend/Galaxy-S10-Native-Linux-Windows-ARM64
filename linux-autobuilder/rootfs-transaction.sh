#!/bin/bash
# Invoked ONLY inside the new private systemd-nspawn guest; no device operations.
set -euo pipefail
[ "$(id -u)" = 0 ]
[ "$(uname -m)" = aarch64 ]
[ "$(systemd-detect-virt --container)" = systemd-nspawn ]
[ -d /kde-cache ] && [ -f /run/mkinitcpio-g973f.conf ]
release="$1"
account="$2"
[[ "$release" =~ ^7\.2\.0-rc2-gcf43bd497a47-fhandle$ ]]
[[ "$account" =~ ^[a-z_][a-z0-9_-]{0,30}$ ]] && [ "$account" != root ] && [ "$account" != alarm ]
if getent passwd "$account" >/dev/null; then echo 'New account already exists; stop'; exit 1; fi
shopt -s nullglob
packages=(/kde-cache/*.pkg.tar.xz)
signatures=(/kde-cache/*.sig)
[ "${#packages[@]}" = 594 ] && [ "${#signatures[@]}" = 594 ]
# Standard stricter local signature policy; no key/check bypass.
if grep -Fxq 'LocalFileSigLevel = Optional' /etc/pacman.conf; then
  [ "$(grep -Fxc 'LocalFileSigLevel = Optional' /etc/pacman.conf)" = 1 ]
  sed -i 's/^LocalFileSigLevel = Optional$/LocalFileSigLevel = Required TrustedOnly/' /etc/pacman.conf
fi
grep -Fxq 'LocalFileSigLevel = Required TrustedOnly' /etc/pacman.conf
grep -Eq '^CheckSpace[[:space:]]*$' /etc/pacman.conf
pacman-key --init
pacman-key --populate archlinuxarm
pacman-key --finger 68B3537F39A313B3E574D06777193F152BDBE6A6 | tr -d ' ' | grep -q 68B3537F39A313B3E574D06777193F152BDBE6A6
# Exact ordinary legacy-package removal plan from the reference transaction.
mapfile -t legacy < <(pacman -R --print --print-format '%n' netctl systemd-resolvconf | sort)
[ "${#legacy[@]}" = 2 ] && [ "${legacy[0]}" = netctl ] && [ "${legacy[1]}" = systemd-resolvconf ]
pacman -R --noconfirm --noprogressbar netctl systemd-resolvconf
pacman -U --needed --noconfirm --noprogressbar "${packages[@]}"
pacman -Dk
# Offline service enable only, no service start or host networking.
for service in systemd-networkd.service systemd-networkd.socket systemd-networkd-wait-online.service; do
  if [ "$(systemctl --root=/ is-enabled "$service" 2>/dev/null || true)" = enabled ]; then systemctl --root=/ disable "$service"; fi
done
systemctl --root=/ enable systemd-resolved.service NetworkManager.service
systemctl --root=/ mask ModemManager.service
mkdir -p /etc/NetworkManager/conf.d
[ ! -e /etc/NetworkManager/conf.d/10-dns-systemd-resolved.conf ]
printf '%s\n' '[main]' 'dns=systemd-resolved' > /etc/NetworkManager/conf.d/10-dns-systemd-resolved.conf
[ "$(readlink /etc/resolv.conf)" = /run/systemd/resolve/resolv.conf ]
systemctl --root=/ enable sddm.service
systemctl --root=/ set-default graphical.target
[ -d "/usr/lib/modules/$release" ]
depmod "$release"
mkinitcpio -c /run/mkinitcpio-g973f.conf -k "$release" -g /var/tmp/g973f-system-initramfs.img
[ -s /var/tmp/g973f-system-initramfs.img ]
content=$(lsinitcpio -l /var/tmp/g973f-system-initramfs.img)
for required in usr/bin/blkid usr/bin/e2fsck usr/bin/switch_root usr/bin/udevadm usr/lib/systemd/systemd; do
  grep -Fxq "$required" <<< "$content"
done
grep -Eq "^usr/lib/modules/${release}/.*efivarfs\.ko(\..*)?$" <<< "$content"
grep -Eq "^usr/lib/modules/${release}/.*pcie-exynos9820\.ko(\..*)?$" <<< "$content"
actual_releases=$(awk -F/ '$1=="usr"&&$2=="lib"&&$3=="modules"&&$4!="" {print $4}' <<< "$content" | sort -u)
[ "$actual_releases" = "$release" ]
# Ordinary new-account provisioning: operator enters passwords only in the terminal.
# No credentials passed as arguments, stdout logs, source files, or repository data.
useradd -m -s /bin/bash "$account"
printf '%s\n' 'Set a password for the new normal account in this terminal:'
passwd "$account"
printf '%s\n' 'Set a fresh root administration password in this terminal:'
passwd root
if getent passwd alarm >/dev/null; then passwd -l alarm; fi
printf '%s\n' 'New local rootfs account setup completed.'

