#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
# Run only inside a dedicated prepared source copy (port.py), never a mounted rootfs.
set -euo pipefail
export ARCH=arm64 LLVM=-19
base=$(realpath "$1")
out=$(realpath -m "$2")
results=$(realpath -m "$3")
test ! -e "$out"
test -f drivers/iio/common/bcm4773/bcm4773_hub.c
test "$(git rev-parse HEAD)" = 0860dabd419c9e1bf5b5606ee6750e9ce1478ec5
echo "908f9226464be5aff9c22d0b4dfa483f44deda657935f79c320efbc3b4df8020  $base/config" | sha256sum -c -
case "$4" in
  off) export LOCALVERSION=-g973f-hw2; cp_flags=(-d S10_CP_BOOT -d S10_MODEM_TTY) ;;
  modules) export LOCALVERSION=-g973f-hw2-cp-lab; cp_flags=(-m S10_CP_BOOT -m S10_MODEM_TTY) ;;
  *) echo "choose off or modules";exit 2;;
esac
mkdir -p "$out" "$results"
cp "$base/config" "$out/.config"
scripts/config --file "$out/.config" -d IIO_SSP_BCM477X -m IIO_BCM4773_SENSORHUB \
  -e MEDIA_CAMERA_SUPPORT -e MEDIA_USB_SUPPORT -m USB_VIDEO_CLASS \
  -e USB_VIDEO_CLASS_INPUT_EVDEV -m USB_UAS -m DRM_UDL -m USB_LAN78XX \
  -m USB_SERIAL_CH341 -m USB_SERIAL_CP210X \
  -e USB_ACM -e USB_DWC3_DUAL_ROLE -e USB_ROLE_SWITCH \
  -m USB_STORAGE_REALTEK -m USB_STORAGE_ALAUDA -m USB_STORAGE_SDDR09 \
  -e INPUT_MAX77693_HAPTIC -e HID_MULTITOUCH -e USB_HID -e USB_STORAGE \
  -e USB_RTL8152 -e USB_NET_AX88179_178A -e SND_USB_AUDIO \
  "${cp_flags[@]}"
make -s O="$out" olddefconfig
cp "$out/.config" "$results/config"
for n in USB_VIDEO_CLASS USB_UAS DRM_UDL USB_LAN78XX USB_SERIAL_CH341 USB_SERIAL_CP210X IIO_BCM4773_SENSORHUB; do
  grep -Fx "CONFIG_$n=m" "$out/.config"
done
if grep -q '^CONFIG_IIO_SSP_BCM477X=' "$out/.config";then exit 1;fi
if [ "$4" = off ];then
  if grep -Eq '^CONFIG_S10_(CP_BOOT|MODEM_TTY)=' "$out/.config"; then exit 1;fi
else
  grep -Fx CONFIG_S10_CP_BOOT=m "$out/.config"
  grep -Fx CONFIG_S10_MODEM_TTY=m "$out/.config"
fi
# All shipping profiles keep the CP device disabled, including modules-only builds.
# Build a distinct, explicitly named opt-in DT only when requested.
dts=arch/arm64/boot/dts/exynos
prefix=exynos9820-beyond1lte
suffixes=('' -sensor -media -media-sensor)
if [ "$4" = modules ];then
  printf '#include "exynos9820-beyond1lte.dts"\n&modem { status = "okay"; };\n' > "$dts/$prefix-cp-lab.dts"
  suffixes+=(-cp-lab)
fi
for suf in "${suffixes[@]}";do
  dest="$results/${suf#-}.dtb"
  if [ -z "$suf" ];then dest="$results/board.dtb";fi
  make -s O="$out" -j4 "exynos/$prefix$suf.dtb"
  cp "$out/$dts/$prefix$suf.dtb" "$dest"
  test "$(fdtget "$dest" / model)" = 'Samsung Galaxy S10 (SM-G973F)'
  wanted=disabled
  if [ "$suf" = -cp-lab ]; then wanted=okay; fi
  test "$(fdtget "$dest" /soc@0/modem@15020000 status)" = "$wanted"
  dtc -q -I dtb -O dts "$dest" > "${dest%.dtb}.dts"
done
make -s O="$out" -j4 Image modules 2>&1 | tee "$results/build.log"
make -s O="$out" -j4 INSTALL_MOD_PATH="$out/stage" modules_install
cp "$out/arch/arm64/boot/Image" "$out/Module.symvers" "$out/include/config/kernel.release" "$results/"
tar --exclude=source --exclude=build -C "$out/stage" -czf "$results/modules.tar.gz" lib/modules
cd "$results"
python3 - "$out" <<'PY'
import sys,pathlib,subprocess
P=pathlib.Path
release=P('kernel.release').read_text().strip()
assert P('Image').read_bytes()[56:60]==b'ARM\x64'
kernel=P(sys.argv[1])/'stage/lib/modules'/release
mods=sorted(kernel.rglob('*.ko.zst'))
assert len(mods)>=46
symbols={l.split()[1]:int(l.split()[0],16) for l in P('Module.symvers').read_text().splitlines() if l}
names={p.name.split('.')[0] for p in mods}
assert {'panfrost','uvcvideo','udl','bcm4773_sensorhub','uas','ch341','cp210x','lan78xx','s5k-cis','exynos9820-csis'}<=names,names
if 'cp-lab' not in release:assert not {'s10-cp-boot','s10-modem-tty'}&names
assert 'ssp_bcm477x' not in names
count=0
for mod in mods:
    raw=subprocess.check_output(['zstd','-dc',mod])
    assert raw[18:20]==b'\xb7\x00'
    assert subprocess.check_output(['modinfo','-F','vermagic',mod],text=True).split()[0]==release
    for line in subprocess.check_output(['modprobe','--dump-modversions',mod],text=True).splitlines():
        crc,symbol=line.split()
        assert symbols.get(symbol)==int(crc,16),symbol
        count+=1
print('HW2_ARM64_VERIFIED',release,len(mods),'modules',count,'CRCs')
P('modules.txt').write_text(''.join(str(p.relative_to(kernel))+'\n' for p in mods))
PY
sha256sum * > SHA256SUMS
sha256sum -c SHA256SUMS
cat SHA256SUMS
