#!/usr/bin/env bash
# Native Arch ARM chroot, manual GitHub Actions runner only. No device access.
set -Eeuo pipefail
umask 022
[[ $# == 3 && $(uname -m) == aarch64 && "${GITHUB_ACTIONS:-}" == true ]]
inputs=$(realpath "$1")
linux=$(realpath "$2")
out=$(realpath -m "$3")
[[ "$out" == "$RUNNER_TEMP/kwin-reviewed-output" && ! -e "$out" ]]
[[ $(git -C "$linux" rev-parse HEAD) == 57e47558460a7561f267cc5a0373e4a20d187558 ]]
[[ $(df -PB1 "$RUNNER_TEMP" | awk 'END{print $4}') -ge 10737418240 ]]
work=$(mktemp -d "$RUNNER_TEMP/kwin-build.XXXXXXXX")
chmod 0755 "$work"
root="$work/root"
mkdir "$work/packages" "$work/source"
sudo install -d -o 0 -g 0 -m 0755 "$root"
mounted=()
cleanup() {
  local rc=$?
  trap - EXIT
  # Stop only GnuPG agents created by this disposable chroot before unmounting.
  if [[ -x "$root/usr/bin/gpgconf" ]]; then
    sudo chroot "$root" gpgconf --homedir /etc/pacman.d/gnupg --kill all || echo 'Chroot pacman GnuPG agent shutdown returned an error' >&2
    if [[ -n "${user:-}" && -d "$root/work/build/keyring" ]]; then
      sudo chroot "$root" runuser -u "$user" -- env HOME=/work/build GNUPGHOME=/work/build/keyring gpgconf --kill all || echo 'Chroot build GnuPG agent shutdown returned an error' >&2
    fi
  fi
  for ((i=${#mounted[@]}-1;i>=0;i--)); do sudo umount -R "${mounted[$i]}" || rc=1; done
  exit "$rc"
}
trap cleanup EXIT
check() { printf '%s  %s\n' "$1" "$2" | sha256sum -c --status || { printf 'SHA256 verification failed: %s\n' "$(basename "$2")" >&2; return 1; }; }
fetch() { curl --fail --silent --show-error --location --proto '=https' --proto-redir '=https' --connect-timeout 20 --max-time 900 --output "$2" "$1"; }
archkey="$work/archlinuxarm.gpg"
archkeyarmor="$work/archlinuxarm.asc"
base64 --decode "$inputs/archlinuxarm.gpg.b64" > "$archkeyarmor"
check 6ce771e853f04a38a5b533cb33e61f877b9b06b58b6db051eb8a15d737a2332f "$archkeyarmor"
# gpgv reads a binary OpenPGP keyring, not the pinned ASCII-armored export.
gpg --batch --dearmor --output "$archkey" "$archkeyarmor"
check 9403f923eed777ba0896a0b225e1522d3a7625234694c753ae26b27c29672aae "$archkey"
echo 'Verified exact Arch ARM public key and binary keyring format'
check 42d90864dbfb2f2dac66275e46751650d983256b7a31722c3f3c101c30284697 "$inputs/PKGBUILD.arch-6.8.4-3"
check 82e522e47e8eb316a6a4c75c602c32226687678d21267889bf6066900022c8f2 "$inputs/610e4f3b0fa4c97838f28c981321e8ec2068aef2.patch"
check 1fc46617a8ffd6d4a7c478a5fc6938009ea4827ea8160820f1447d1a3af8943a "$inputs/native-arm-packaging-pins.txt"
check 8e22bd027fbf36915ed7665510701b22176cb15a823e121f0217a27681d0c2f7 "$linux/native-kde-source/post-login-v7/kwin/kwin-touchpad-like-preview.patch"
check 6ee08bacadfdbb4466be83ea42b86a237f27ce3bbe32166aa1f66988e6d1f296 "$linux/native-kde-source/post-login-v7/kwin/kwin-touchpad-like-drag-preview.patch"
check b31c075f4957c033ff770140d876cbee9c54aed3a16d6df35f08b58012477bc4 "$linux/native-kde-source/post-login-v8/kwin/cutout/kwin-cutout-workarea-preview.patch"
check 1b4514a92a78ccf3207b23f6ff808231847faad1a29038cb21c9607b9712e226 "$inputs/native-touch-capability-gate.patch"
# Official Arch ARM signer fingerprint is published at archlinuxarm.org/about/package-signing.
archfp=68B3537F39A313B3E574D06777193F152BDBE6A6
verify_arch() {
  local result
  result=$(gpgv --status-fd 1 --keyring "$archkey" "$1.sig" "$1") || { printf 'Arch ARM signature verification failed: %s\n' "$(basename "$1")" >&2; return 1; }
  awk -v f="$archfp" '$2=="VALIDSIG" && ($3==f || $NF==f) {ok++} END{exit ok!=1}' <<<"$result"
}
base=ArchLinuxARM-aarch64-latest.tar.gz
mirror=https://mirror.math.princeton.edu/pub/archlinuxarm
fetch "$mirror/os/$base" "$work/$base"
fetch "$mirror/os/$base.sig" "$work/$base.sig"
[[ $(stat -c %s "$work/$base") == 829367415 ]]
check 42a4eeaa038994ffd31fa173256ef2f0ef511358eeb41b9ea1f8626391b9b319 "$work/$base"
verify_arch "$work/$base"
echo 'Verified exact signed Arch ARM base'
export archkey archfp
python3 - "$inputs/native-arm-packaging-pins.txt" "$work/packages" <<'PY'
import concurrent.futures, hashlib, pathlib, re, subprocess, sys, urllib.parse
manifest=pathlib.Path(sys.argv[1]); dest=pathlib.Path(sys.argv[2])
rows=[line.split('|') for line in manifest.read_text().splitlines()]
assert len(rows)==265 and all(len(r)==5 for r in rows)
assert sum(int(r[3]) for r in rows)==384280680
assert len({r[0] for r in rows})==len(rows)
def fetch_one(row):
    name, version, url, size, sha = row
    parsed=urllib.parse.urlsplit(url)
    assert parsed.scheme=='https' and parsed.netloc=='mirror.math.princeton.edu'
    assert parsed.path.startswith('/pub/archlinuxarm/aarch64/')
    filename=urllib.parse.unquote(parsed.path.rsplit('/',1)[1])
    assert re.fullmatch(r'[A-Za-z0-9_.+@:-]+\.pkg\.tar\.(?:xz|zst)',filename)
    assert re.fullmatch('[0-9a-f]{64}',sha)
    # Official mirrors publish current packages only. The community archive
    # retains exact older Arch ARM artifacts; size, SHA and signer checks below
    # remain unchanged. Only HTTP 404 triggers this alternate source.
    archive='https://pkgmirror.sametimetomorrow.net/aarch64/packages/'+urllib.parse.quote(name[0],safe='')+'/'+urllib.parse.quote(name,safe='')+'/'+urllib.parse.quote(filename,safe='')
    def fetch_pair(base):
        for suffix in ('','.sig'):
            proc=subprocess.run(['curl','--fail','--silent','--show-error','--location','--proto','=https','--proto-redir','=https','--connect-timeout','20','--max-time','180','--remove-on-error','--write-out','%{http_code}','--output',str(dest/(filename+suffix)),base+suffix],capture_output=True,text=True)
            if proc.returncode==22 and proc.stdout.strip()=='404':
                return False
            if proc.returncode:
                raise RuntimeError(f'Exact package download failed: {filename+suffix}: {proc.stderr.strip()}')
            if proc.stdout.strip()!='200':
                raise RuntimeError(f'Unexpected HTTP status for {filename+suffix}: {proc.stdout.strip()}')
        return True
    if not fetch_pair(url):
        if not fetch_pair(archive):
            raise RuntimeError(f'Exact pinned package absent on both mirrors: {filename}')
        print(f'Archive fallback: {filename}',flush=True)
    file=dest/filename
    assert file.stat().st_size==int(size)
    with file.open('rb') as f: assert hashlib.file_digest(f,'sha256').hexdigest()==sha
    return filename
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
    for count, name in enumerate(pool.map(fetch_one,rows),1):
        if count%25==0 or count==len(rows): print(f'Pinned archives downloaded {count}/{len(rows)}',flush=True)
PY
shopt -s nullglob
packages=("$work/packages/"*.pkg.tar.xz "$work/packages/"*.pkg.tar.zst)
[[ ${#packages[@]} == 265 ]]
for p in "${packages[@]}"; do verify_arch "$p"; done
echo "All ${#packages[@]} signed dependency archives verified"

kde=https://download.kde.org/stable/plasma/6.8.4
fetch "$kde/kwin-6.8.4.tar.xz" "$work/source/kwin-6.8.4.tar.xz"
fetch "$kde/kwin-6.8.4.tar.xz.sig" "$work/source/kwin-6.8.4.tar.xz.sig"
check f5aab060c861f0961b747585da631d7bd781052d5096335af2afbec535daad2b "$work/source/kwin-6.8.4.tar.xz"
check 40e8f0838a8bdbbfd4f23ed9c9edb30e488bc8246d14738eab94584c9c501e36 "$work/source/kwin-6.8.4.tar.xz.sig"
base64 --decode "$inputs/kde-release-signer-public.gpg.b64" > "$work/source/kde-signing-public.gpg"
check e5601114d209ab21f4d15e1c540d9b87bb84ccdc57ea62b9746c9ac652d2e4dc "$work/source/kde-signing-public.gpg"
kdestatus=$(gpgv --status-fd 1 --keyring "$work/source/kde-signing-public.gpg" "$work/source/kwin-6.8.4.tar.xz.sig" "$work/source/kwin-6.8.4.tar.xz")
awk '$2=="VALIDSIG" && $3=="FCAB0BE4409158D0DA74C07B9F027EB21F7D0A18" && $NF=="58743C0A93487794BC44ECE873C3D7758E7A544A" {ok++} END{exit ok!=1}' <<<"$kdestatus"
echo 'Verified exact KDE tar and approved release signer'

# Standard isolated native package installation. Fresh keyring and ordinary signed transaction only.
sudo tar --extract --gzip --file "$work/$base" --directory "$root" --numeric-owner --same-owner --same-permissions --xattrs --acls
[[ -x "$root/usr/bin/pacman" && -x "$root/usr/bin/makepkg" ]]
# Preserve an ordinary root-owned chroot regardless of the archive root entry.
sudo chown 0:0 "$root"
sudo chmod 0755 "$root"
[[ $(stat -c "%u:%g" "$root") == 0:0 ]]
echo "Isolated chroot top directory is root:root"
sudo mkdir -p "$root/proc" "$root/sys" "$root/dev" "$root/work/build" "$root/work/out" "$root/work/packages"
# Make the isolated chroot itself a mount point so pacman CheckSpace can resolve /.
# Keep all disk-space and signature checks enabled; cleanup unmounts only our tree.
sudo mount --bind "$root" "$root"; mounted+=("$root")
sudo mount --make-private "$root"
[[ $(findmnt -rn -o TARGET --target "$root") == "$root" ]]
sudo mount -t proc proc "$root/proc"; mounted+=("$root/proc")
sudo mount --bind /sys "$root/sys"; mounted+=("$root/sys")
sudo mount --make-private "$root/sys"; sudo mount -o remount,bind,ro "$root/sys"
sudo mount --rbind /dev "$root/dev"; mounted+=("$root/dev")
sudo mount --make-rslave "$root/dev"
sudo mount --bind "$work/packages" "$root/work/packages"; mounted+=("$root/work/packages")
sudo mount -o remount,bind,ro "$root/work/packages"
ch() { sudo chroot "$root" "$@"; }
ch /bin/bash -c 'set -e; awk "\$5 == \"/\" {found=1} END{exit !found}" /proc/self/mountinfo; df -PB1 /'
[[ $(ch df -PB1 / | awk 'END{print $4}') -ge 5368709120 ]]
echo 'Isolated root mount and free-space checks passed'
sudo cp "$archkey" "$root/work/archlinuxarm.gpg"
# The verified public archive signing key is explicitly certified only in this throwaway keyring.
ch pacman-key --init
ch pacman-key --populate archlinuxarm
ch pacman-key --add /work/archlinuxarm.gpg
ch pacman-key --lsign-key "$archfp"
sudo python3 - "$root/etc/pacman.conf" <<'PY'
import pathlib, re, sys
p=pathlib.Path(sys.argv[1]); s=p.read_text()
for key,value in [('SigLevel','Required DatabaseOptional'),('LocalFileSigLevel','Required TrustedOnly')]:
    pattern=r'(?m)^\s*#?\s*'+key+r'\s*=.*$'
    s,n=re.subn(pattern,key+' = '+value,s,count=1)
    assert n==1
p.write_text(s)
PY
[[ $(ch pacman-conf LocalFileSigLevel) == *Required* && $(ch pacman-conf LocalFileSigLevel) == *TrustedOnly* ]]
ch /bin/bash -c 'set -e; shopt -s nullglob; a=(/work/packages/*.pkg.tar.xz /work/packages/*.pkg.tar.zst); [[ ${#a[@]} == 265 ]]; pacman -U --needed --noconfirm "${a[@]}"'
python3 - "$root" "$inputs/native-arm-packaging-pins.txt" <<'PY'
import pathlib, subprocess, sys
expected={}
for row in pathlib.Path(sys.argv[2]).read_text().splitlines():
    name, version, *_=row.split('|'); expected[name]=version
installed=dict(line.split(' ',1) for line in subprocess.check_output(['sudo','chroot',sys.argv[1],'pacman','-Q'],text=True).splitlines())
assert len(expected)==265
assert all(installed.get(name)==version for name,version in expected.items()), [(name,version,installed.get(name)) for name,version in expected.items() if installed.get(name)!=version]
print('Exact native dependency versions installed 265/265')
PY
ch /bin/bash -c 'for x in makepkg fakeroot patch strip debugedit gcc cmake ninja gpg; do command -v "$x" || exit 1; done'
[[ $(df -PB1 "$RUNNER_TEMP" | awk 'END{print $4}') -ge 5368709120 ]]
user=$(ch getent passwd 1000 | cut -d: -f1)
[[ -n "$user" && "$user" != root ]]
group=$(ch id -g "$user")
sudo cp "$work/source/"kwin-6.8.4.tar.xz{,.sig} "$root/work/build/"
sudo cp "$inputs/PKGBUILD.arch-6.8.4-3" "$root/work/build/PKGBUILD"
sudo cp "$inputs/610e4f3b0fa4c97838f28c981321e8ec2068aef2.patch" "$root/work/build/"
sudo cp "$linux/native-kde-source/post-login-v7/kwin/"kwin-touchpad-like{,-drag}-preview.patch "$root/work/build/"
sudo cp "$linux/native-kde-source/post-login-v8/kwin/cutout/kwin-cutout-workarea-preview.patch" "$root/work/build/"
sudo cp "$inputs/native-touch-capability-gate.patch" "$root/work/build/"
sudo cp "$work/source/kde-signing-public.gpg" "$root/work/build/"
sudo python3 - "$root/work/build/PKGBUILD" <<'PY'
import pathlib,sys
p=pathlib.Path(sys.argv[1]);s=p.read_text()
def replace(a,b):
    global s
    assert s.count(a)==1,a
    s=s.replace(a,b)
replace('arch=(x86_64)','arch=(aarch64)')
replace('pkgrel=3\n','pkgrel=3.2\n')
anchor='  patch -d $pkgname-$pkgver -p1 < 610e4f3b0fa4c97838f28c981321e8ec2068aef2.patch # Fix screencasting regression'
patches=[
('kwin-touchpad-like-preview.patch','8e22bd027fbf36915ed7665510701b22176cb15a823e121f0217a27681d0c2f7'),
('kwin-touchpad-like-drag-preview.patch','6ee08bacadfdbb4466be83ea42b86a237f27ce3bbe32166aa1f66988e6d1f296'),
('kwin-cutout-workarea-preview.patch','b31c075f4957c033ff770140d876cbee9c54aed3a16d6df35f08b58012477bc4'),
('native-touch-capability-gate.patch','1b4514a92a78ccf3207b23f6ff808231847faad1a29038cb21c9607b9712e226')]
replace(anchor,anchor+'\n'+'\n'.join(f'  patch -d "$pkgname-$pkgver" -p1 --fuzz=0 < {name}' for name,digest in patches))
s+='\nsource+=('+' '.join(name for name,digest in patches)+')\n'
s+='sha256sums+=('+' '.join(digest for name,digest in patches)+')\n'
s+='options+=(!debug)\n'
# Preserve Arch recipe flags; native Ninja object smoke and full build reuse one build tree.
replace('  cmake --build build','  ninja -C build -t targets all > /work/out/ninja-targets.txt\n  mapfile -t targets < <(awk -F: \'$1 ~ /\\/(input|pointer_input|touch_input|workspace)\\.cpp\\.o$/ {print $1}\' /work/out/ninja-targets.txt)\n  [[ ${#targets[@]} -ge 4 ]]\n  ninja -C build -j2 "${targets[@]}"\n  echo TOUCHED_OBJECTS_COMPILE_PASS\n  cmake --build build --parallel 2')
p.write_text(s)
PY
sudo chown -R "1000:$group" "$root/work/build" "$root/work/out"
ch runuser -u "$user" -- env HOME=/work/build GNUPGHOME=/work/build/keyring /bin/bash -c 'umask 077; mkdir -m700 -p "$GNUPGHOME"; gpg --batch --import /work/build/kde-signing-public.gpg'
ch runuser -u "$user" -- env HOME=/work/build GNUPGHOME=/work/build/keyring PKGDEST=/work/out MAKEFLAGS=-j2 CMAKE_GENERATOR=Ninja CMAKE_BUILD_PARALLEL_LEVEL=2 /bin/bash -c 'set -e; cd /work/build; makepkg --noconfirm --cleanbuild --clean'
# Inspect the actual package metadata and AArch64 ELF; don't execute or install candidate.
sudo mkdir -p "$out"
ch /bin/bash -c 'set -e; shopt -s nullglob; f=(/work/out/kwin-6.8.4-3.2-aarch64.pkg.tar.*); [[ ${#f[@]} == 1 ]]; bsdtar -xOf "${f[0]}" .PKGINFO > /work/out/PKGINFO.txt; grep -Fx "pkgname = kwin" /work/out/PKGINFO.txt; grep -Fx "pkgver = 6.8.4-3.2" /work/out/PKGINFO.txt; grep -Fx "arch = aarch64" /work/out/PKGINFO.txt; bsdtar -xOf "${f[0]}" usr/bin/kwin_wayland > /work/kwin-inspect; readelf -h /work/kwin-inspect > /work/out/elf-header.txt; grep -E "Machine:.*AArch64" /work/out/elf-header.txt'
sudo cp "$root/work/out/"kwin-6.8.4-3.2-aarch64.pkg.tar.* "$root/work/out/PKGINFO.txt" "$root/work/out/elf-header.txt" "$out/"
sudo chown -R "$(id -u):$(id -g)" "$out"
printf 'native_arm64=true\nsource_tar_sha256=f5aab060c861f0961b747585da631d7bd781052d5096335af2afbec535daad2b\nsource_ref=57e47558460a7561f267cc5a0373e4a20d187558\nexact_signed_dependencies=265\ncompile_and_pack=PASS\nproject_package_signature=NOT_SIGNED\nruntime=NOT_TESTED\n' > "$out/receipt.txt"
(cd "$out"; sha256sum kwin-*.pkg.tar.* > SHA256SUMS)
[[ $(du -sb "$out" | cut -f1) -le 100000000 ]]
# Defined only after makepkg, metadata inspection, AArch64 ELF, receipt, SHA and size gates succeeded.
[[ -n "${GITHUB_OUTPUT:-}" && -f "$GITHUB_OUTPUT" ]]
printf 'package_ready=true\n' >> "$GITHUB_OUTPUT"
echo 'Native ARM64 package candidate built; locally sign before any installation.'
