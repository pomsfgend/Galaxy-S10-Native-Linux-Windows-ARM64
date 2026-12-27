#!/usr/bin/env bash
# Native Arch ARM chroot, manual GitHub Actions runner only. No device access.
set -Eeuo pipefail
umask 022
[[ $# == 2 && $(uname -m) == aarch64 && "${GITHUB_ACTIONS:-}" == true ]]
inputs=$(realpath "$1")
out=$(realpath -m "$2")
[[ "$out" == "$RUNNER_TEMP/dolphin-reviewed-output" && ! -e "$out" ]]
[[ $(df -PB1 "$RUNNER_TEMP" | awk 'END{print $4}') -ge 10737418240 ]]
work=$(mktemp -d "$RUNNER_TEMP/dolphin-build.XXXXXXXX")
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
check bc3b096e97bc01d4b9233838dba9322fa4eb4b9c1ac3c4fccb667b56502bd552 "$inputs/PKGBUILD-1.2"
check a3d8ec5e1910f8c09a2579d2a15113361a2630e62ae893de9cd405a3fe17eaf8 "$inputs/dolphin-touch-doubletap.patch"
check e2f82f2df209d6816674747a712aab8cdc9e17a706b0207c5ea0e266b2e87759 "$inputs/dolphin-native-tap-order-review.patch"
check 6297dec949c07ba6a82b4b0567bfce20d77b41b506423561f06c692442244d73 "$inputs/native-arm-dolphin-pins.txt"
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
python3 - "$inputs/native-arm-dolphin-pins.txt" "$work/packages" <<'PY'
import concurrent.futures, hashlib, pathlib, re, subprocess, sys, urllib.parse, threading, time
archive_lock=threading.Lock()
manifest=pathlib.Path(sys.argv[1]); dest=pathlib.Path(sys.argv[2])
rows=[line.split('|') for line in manifest.read_text().splitlines()]
assert len(rows)==633 and all(len(r)==5 for r in rows)
assert sum(int(r[3]) for r in rows)==734532788
assert len({r[0] for r in rows})==len(rows)
def fetch_one(row):
    name, version, url, size, sha = row
    parsed=urllib.parse.urlsplit(url)
    assert parsed.scheme=='https' and parsed.netloc=='mirror.math.princeton.edu'
    assert parsed.path.startswith('/pub/archlinuxarm/aarch64/')
    filename=urllib.parse.unquote(parsed.path.rsplit('/',1)[1])
    assert re.fullmatch(r'[A-Za-z0-9_.+@:-]+\.pkg\.tar\.(?:xz|zst)',filename)
    assert re.fullmatch('[0-9a-f]{64}',sha)
    # Exact same public archive fallback used by the successful KWin native job.
    # Only a genuine HTTP 404 on the primary pair selects it; no downgrade of
    # the pinned byte/hash or signature verification. Archive requests are
    # serialized and paced; any rate limit or unavailable input stops the job.
    archive='https://pkgmirror.sametimetomorrow.net/aarch64/packages/'+urllib.parse.quote(name[0],safe='')+'/'+urllib.parse.quote(name,safe='')+'/'+urllib.parse.quote(filename,safe='')
    def fetch_pair(base, paced=False):
        for suffix in ('','.sig'):
            target=dest/(filename+suffix)
            proc=subprocess.run(['curl','--fail','--silent','--show-error','--location','--proto','=https','--proto-redir','=https','--connect-timeout','20','--max-time','180','--remove-on-error','--write-out','%{http_code}','--output',str(target),base+suffix],capture_output=True,text=True)
            if paced: time.sleep(3)
            if proc.returncode==22 and proc.stdout.strip()=='404':
                return False
            if proc.returncode:
                raise RuntimeError(f'Exact input unavailable: {name} HTTP {proc.stdout.strip()} ({proc.returncode})')
        return True
    if not fetch_pair(url):
        with archive_lock:
            if not fetch_pair(archive, paced=True):
                raise RuntimeError(f'Exact archived package/signature unavailable: {name}')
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
[[ ${#packages[@]} == 633 ]]
for p in "${packages[@]}"; do verify_arch "$p"; done
echo "All ${#packages[@]} signed dependency archives verified"

kde=https://download.kde.org/stable/release-service/26.12.0/src
fetch "$kde/dolphin-26.12.0.tar.xz" "$work/source/dolphin-26.12.0.tar.xz"
fetch "$kde/dolphin-26.12.0.tar.xz.sig" "$work/source/dolphin-26.12.0.tar.xz.sig"
check 9183717f72c2a937fead2a5819b5d6f400c38b1345e73fa389a456d20d586a16 "$work/source/dolphin-26.12.0.tar.xz"
check 8687c7a845fcfccafb64cba3f9bafa197cc7249ce0ff9b69f502338b51200b85 "$work/source/dolphin-26.12.0.tar.xz.sig"
base64 --decode "$inputs/kde-dolphin-signer-public.gpg.b64" > "$work/source/kde-signing-public.gpg"
check bd367f0208cf3922038d274fe8fa09913b93fe9816b58fd05c03c000b8ce91d9 "$work/source/kde-signing-public.gpg"
kdestatus=$(gpgv --status-fd 1 --keyring "$work/source/kde-signing-public.gpg" "$work/source/dolphin-26.12.0.tar.xz.sig" "$work/source/dolphin-26.12.0.tar.xz")
awk '$2=="VALIDSIG" && ($3=="D81C0CB38EB725EF6691C385BB463350D6EF31EF" || $NF=="D81C0CB38EB725EF6691C385BB463350D6EF31EF") {ok++} END{exit ok!=1}' <<<"$kdestatus"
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
# Verified clean-base package DB: optional netctl depends on virtual resolvconf
# provided by old systemd-resolvconf; target lock has neither. Remove only
# this exact reverse-dependency group in the disposable build chroot.
if ch pacman -Q systemd-resolvconf >/dev/null 2>&1; then
    if grep -Eq '^(systemd-resolvconf|netctl)\|' "$inputs/native-arm-dolphin-pins.txt"; then
        echo 'Pinned packages must not be removed' >&2
        exit 1
    fi
    resolver_info=$(ch env LC_ALL=C pacman -Qi systemd-resolvconf)
    network_info=$(ch env LC_ALL=C pacman -Qi netctl)
    printf '%s\n%s\n' "$resolver_info" "$network_info"
    grep -Eq '^Required By[[:space:]]*:[[:space:]]*netctl[[:space:]]*$' <<<"$resolver_info"
    grep -Eq '^Required By[[:space:]]*:[[:space:]]*None[[:space:]]*$' <<<"$network_info"
    ch pacman -R --noconfirm netctl systemd-resolvconf
    for extra in netctl systemd-resolvconf; do
        if ch pacman -Q "$extra" >/dev/null 2>&1; then
            echo "Optional old package still present: $extra" >&2
            exit 1
        fi
    done
    echo 'Removed only optional unpinned netctl/systemd-resolvconf from disposable CI root'
fi
ch /bin/bash -c 'set -e; shopt -s nullglob; a=(/work/packages/*.pkg.tar.xz /work/packages/*.pkg.tar.zst); [[ ${#a[@]} == 633 ]]; pacman -U --needed --noconfirm "${a[@]}"'
python3 - "$root" "$inputs/native-arm-dolphin-pins.txt" <<'PY'
import pathlib, subprocess, sys
expected={}
for row in pathlib.Path(sys.argv[2]).read_text().splitlines():
    name, version, *_=row.split('|'); expected[name]=version
installed=dict(line.split(' ',1) for line in subprocess.check_output(['sudo','chroot',sys.argv[1],'pacman','-Q'],text=True).splitlines())
assert len(expected)==633
assert all(installed.get(name)==version for name,version in expected.items()), [(name,version,installed.get(name)) for name,version in expected.items() if installed.get(name)!=version]
print('Exact native dependency versions installed 633/633')
PY
ch /bin/bash -c 'for x in makepkg fakeroot patch strip debugedit gcc cmake ninja gpg; do command -v "$x" || exit 1; done'
[[ $(df -PB1 "$RUNNER_TEMP" | awk 'END{print $4}') -ge 5368709120 ]]
user=$(ch getent passwd 1000 | cut -d: -f1)
[[ -n "$user" && "$user" != root ]]
group=$(ch id -g "$user")
sudo cp "$work/source/"dolphin-26.12.0.tar.xz{,.sig} "$root/work/build/"
sudo cp "$inputs/PKGBUILD-1.2" "$root/work/build/PKGBUILD"
sudo cp "$inputs/dolphin-touch-doubletap.patch" "$root/work/build/"
sudo cp "$inputs/dolphin-native-tap-order-review.patch" "$root/work/build/"
sudo cp "$work/source/kde-signing-public.gpg" "$root/work/build/"
sudo chown -R "1000:$group" "$root/work/build" "$root/work/out"
ch runuser -u "$user" -- env HOME=/work/build GNUPGHOME=/work/build/keyring /bin/bash -c 'umask 077; mkdir -m700 -p "$GNUPGHOME"; gpg --batch --import /work/build/kde-signing-public.gpg'
ch runuser -u "$user" -- env HOME=/work/build GNUPGHOME=/work/build/keyring PKGDEST=/work/out MAKEFLAGS=-j2 CMAKE_GENERATOR=Ninja CMAKE_BUILD_PARALLEL_LEVEL=2 /bin/bash -c 'set -e; cd /work/build; makepkg --noconfirm --cleanbuild --clean'
# Inspect actual native package; do not install or execute it.
sudo mkdir -p "$out"
ch /bin/bash -c 'set -e; shopt -s nullglob; f=(/work/out/dolphin-26.12.0-1.2-aarch64.pkg.tar.*); [[ ${#f[@]} == 1 ]]; bsdtar -xOf "${f[0]}" .PKGINFO > /work/out/PKGINFO.txt; grep -Fx "pkgname = dolphin" /work/out/PKGINFO.txt; grep -Fx "pkgver = 26.12.0-1.2" /work/out/PKGINFO.txt; grep -Fx "arch = aarch64" /work/out/PKGINFO.txt; bsdtar -xOf "${f[0]}" usr/bin/dolphin > /work/dolphin-inspect; readelf -h /work/dolphin-inspect > /work/out/elf-header.txt; grep -E "Machine:.*AArch64" /work/out/elf-header.txt'
sudo cp "$root/work/out/"dolphin-26.12.0-1.2-aarch64.pkg.tar.* "$root/work/out/PKGINFO.txt" "$root/work/out/elf-header.txt" "$out/"
sudo chown -R "$(id -u):$(id -g)" "$out"
printf 'native_arm64=true\nsource_tar_sha256=9183717f72c2a937fead2a5819b5d6f400c38b1345e73fa389a456d20d586a16\npatch_sha256=a3d8ec5e1910f8c09a2579d2a15113361a2630e62ae893de9cd405a3fe17eaf8\nevent_order_patch_sha256=e2f82f2df209d6816674747a712aab8cdc9e17a706b0207c5ea0e266b2e87759\nexact_signed_dependencies=633\ncompile_and_pack=PASS\nproject_package_signature=NOT_SIGNED\nruntime=NOT_TESTED\n' > "$out/receipt.txt"
(cd "$out"; sha256sum dolphin-*.pkg.tar.* > SHA256SUMS)
[[ $(du -sb "$out" | cut -f1) -le 100000000 ]]
[[ -n "${GITHUB_OUTPUT:-}" && -f "$GITHUB_OUTPUT" ]]
printf 'package_ready=true\n' >> "$GITHUB_OUTPUT"
echo 'Native ARM64 Dolphin package candidate built; locally sign before installation.'
