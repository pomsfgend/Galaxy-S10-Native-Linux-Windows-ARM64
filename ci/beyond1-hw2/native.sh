#!/bin/bash
set -euo pipefail
test "$(uname -m)" = aarch64
cat /etc/os-release
pacman-key --init
pacman-key --populate archlinuxarm
printf '%s\n' 'Server = https://mirror.math.princeton.edu/pub/archlinuxarm/$arch/$repo' 'Server = https://mirror.archlinuxarm.org/$arch/$repo' > /etc/pacman.d/mirrorlist
sed -i 's/^#*SigLevel[[:space:]]*=.*/SigLevel = Required DatabaseOptional/' /etc/pacman.conf
grep '^SigLevel' /etc/pacman.conf
pacman -Syu --noconfirm --needed base-devel cmake ninja extra-cmake-modules qt6-base qt6-declarative kcmutils kcoreaddons libkscreen polkit python mkinitcpio kmod gzip
pacman -Q > /result/pacman.lock
mkdir /tmp/kcm
cp /src/* /tmp/kcm/
cd /tmp/kcm
id alarm >/dev/null 2>&1 || useradd -m alarm
chown -R alarm:alarm /tmp/kcm
runuser -u alarm -- env HOME=/home/alarm MAKEFLAGS=-j3 CMAKE_BUILD_PARALLEL_LEVEL=3 makepkg --cleanbuild --clean --noconfirm 2>&1 | tee /result/makepkg.log
pkg=$(find . -maxdepth 1 -name 'g973f-settings-[0-9]*-aarch64.pkg.tar.*' ! -name '*.sig' | head -1)
test -s "$pkg"
pacman -Qip "$pkg"
pacman -Qlp "$pkg"
mkdir /tmp/view
bsdtar -xpf "$pkg" -C /tmp/view
so=$(find /tmp/view/usr -name kcm_g973f.so)
readelf -h "$so" | grep AArch64
ldd "$so" | tee /result/ldd.txt
if grep -q 'not found' /result/ldd.txt; then exit 1;fi
cmp /tmp/view/usr/lib/g973f/g973f-control /src/g973f-control
python - "$so" <<'PY'
import sys,ctypes
ctypes.CDLL(sys.argv[1])
print('KCM_NATIVE_AARCH64_DLOPEN_OK')
PY
cp "$pkg" /result/
cd /
release=$(cat /base/kernel.release)
test "$release" = 7.3.8-g973f-hw2-g0860dabd419c-dirty
test ! -e "/usr/lib/modules/$release"
bsdtar -xpf /base/modules.tar.gz -C /usr
depmod -a "$release"
test "$(find /usr/lib/modules/"$release" -name '*.ko*' -type f | wc -l)" = 58
depmod -e -E /base/Module.symvers "$release" 2> /tmp/depcheck
cat /tmp/depcheck
if grep -E 'disagrees about version|unknown symbol' /tmp/depcheck;then exit 1;fi
for m in efivarfs pcie-exynos9820 panfrost brcmfmac bcm4773_sensorhub uvcvideo udl uas ch341 cp210x lan78xx s5k-cis exynos9820-csis;do
  modprobe -S "$release" --show-depends "$m"
done | tee /result/kmod.txt
cat > /tmp/clean.conf <<'CONF'
MODULES=(efivarfs pcie-exynos9820)
BINARIES=()
FILES=()
HOOKS=(base systemd modconf filesystems fsck)
COMPRESSION="gzip"
CONF
mkinitcpio -v -k "$release" -c /tmp/clean.conf -g /tmp/clean.img > /result/init.log 2>&1 || { tail -n 50 /result/init.log;exit 1; }
lsinitcpio /tmp/clean.img > /result/init.list
grep -E 'pcie-exynos9820.ko|efivarfs.ko|systemd-fstab-generator|initrd-switch-root|fsck.ext4' /result/init.list
grep -F "usr/lib/modules/$release/" /result/init.list > /result/early.txt
if grep -F 'usr/lib/modules/' /result/init.list | grep -F '.ko' | grep -vF "$release/";then exit 1;fi
mkdir /tmp/checkram
cd /tmp/checkram
lsinitcpio -x /tmp/clean.img
test -e usr/lib/systemd/systemd
test -e usr/lib/systemd/system-generators/systemd-fstab-generator
test -f usr/bin/fsck.ext4 || test -f usr/bin/e2fsck
for m in pcie-exynos9820 efivarfs;do
  f=$(find usr/lib/modules -name "$m.ko*" | head -1)
  test -n "$f"
  test "$(modinfo -F vermagic ./"$f"|cut -d' ' -f1)" = "$release"
done
cp /tmp/clean.img /result/initramfs-hw2.img
cd /result
sha256sum * >SHA256SUMS
sha256sum -c SHA256SUMS
cat SHA256SUMS
