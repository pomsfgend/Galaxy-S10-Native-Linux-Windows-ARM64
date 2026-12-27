#!/usr/bin/env bash
# Native Arch ARM chroot, manual GitHub Actions runner only. No device access.
set -Eeuo pipefail
umask 022
[[ $# == 2 && $(uname -m) == aarch64 && "${GITHUB_ACTIONS:-}" == true ]]
inputs=$(realpath "$1")
shared=$(realpath "$inputs/../dolphin-arm64")
releasekey=$(realpath "$inputs/../kwin-arm64")
out=$(realpath -m "$2")
[[ "$out" == "$RUNNER_TEMP/plasma-workspace-tray-reviewed-output" && ! -e "$out" ]]
[[ $(df -PB1 "$RUNNER_TEMP" | awk 'END{print $4}') -ge 10737418240 ]]
work=$(mktemp -d "$RUNNER_TEMP/plasma-workspace-tray-build.XXXXXXXX")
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
base64 --decode "$shared/archlinuxarm.gpg.b64" > "$archkeyarmor"
check 6ce771e853f04a38a5b533cb33e61f877b9b06b58b6db051eb8a15d737a2332f "$archkeyarmor"
# gpgv reads a binary OpenPGP keyring, not the pinned ASCII-armored export.
gpg --batch --dearmor --output "$archkey" "$archkeyarmor"
check 9403f923eed777ba0896a0b225e1522d3a7625234694c753ae26b27c29672aae "$archkey"
echo 'Verified exact Arch ARM public key and binary keyring format'
check 107eeb4d9b90eaf24389eb43b8d00f737326e24dd8b9a190b1d0ef8be5b4f31f "$inputs/PKGBUILD.official-review"
check 17e83e531ac99622e8ea821b28c163e6d33016ce58c5134f03c981fa67a46b06 "$inputs/existing-tray-toggle-only.patch"
check 6297dec949c07ba6a82b4b0567bfce20d77b41b506423561f06c692442244d73 "$shared/native-arm-dolphin-pins.txt"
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
python3 - "$shared/native-arm-dolphin-pins.txt" "$work/packages" <<'PY'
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

kde=https://download.kde.org/stable/plasma/6.8.4
fetch "$kde/plasma-workspace-6.8.4.tar.xz" "$work/source/plasma-workspace-6.8.4.tar.xz"
fetch "$kde/plasma-workspace-6.8.4.tar.xz.sig" "$work/source/plasma-workspace-6.8.4.tar.xz.sig"
check 3e2038802b7317ffdd11d43282e92447dd8586bb564561b95e3273879d27f918 "$work/source/plasma-workspace-6.8.4.tar.xz"
check 4391c3e61cacfa95ee1b48e50bf8b1acd65b5100f7f5e15707cca1015a9199e8 "$work/source/plasma-workspace-6.8.4.tar.xz.sig"
base64 --decode "$releasekey/kde-release-signer-public.gpg.b64" > "$work/source/kde-signing-public.gpg"
check e5601114d209ab21f4d15e1c540d9b87bb84ccdc57ea62b9746c9ac652d2e4dc "$work/source/kde-signing-public.gpg"
kdestatus=$(gpgv --status-fd 1 --keyring "$work/source/kde-signing-public.gpg" "$work/source/plasma-workspace-6.8.4.tar.xz.sig" "$work/source/plasma-workspace-6.8.4.tar.xz")
awk '$2=="VALIDSIG" && $3=="FCAB0BE4409158D0DA74C07B9F027EB21F7D0A18" && $NF=="58743C0A93487794BC44ECE873C3D7758E7A544A" {ok++} END{exit ok!=1}' <<<"$kdestatus"
echo 'Verified exact KDE tar and approved release signer'
tar -xOf "$work/source/plasma-workspace-6.8.4.tar.xz" plasma-workspace-6.8.4/applets/manage-inputmethod/qml/main.qml > "$work/source/tray-original.qml"
check 66a1dbc205723ead45200170666927cb608733c188c8e5672131a3ead8bb1197 "$work/source/tray-original.qml"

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
    if grep -Eq '^(systemd-resolvconf|netctl)\|' "$shared/native-arm-dolphin-pins.txt"; then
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
python3 - "$root" "$shared/native-arm-dolphin-pins.txt" <<'PY'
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
# Exact modern package provides the Wayland compile interfaces formerly split into qt6-wayland.
ch pacman -Q qt6-base qt6-declarative qt6-virtualkeyboard extra-cmake-modules wayland-protocols
[[ -f "$root/usr/lib/cmake/Qt6WaylandClient/Qt6WaylandClientConfig.cmake" && -f "$root/usr/lib/cmake/Qt6WaylandClientPrivate/Qt6WaylandClientPrivateConfig.cmake" && -x "$root/usr/lib/qt6/qtwaylandscanner" ]]
[[ $(ch pacman -Q qt6-base) == 'qt6-base 6.12.1-2' ]]
[[ $(df -PB1 "$RUNNER_TEMP" | awk 'END{print $4}') -ge 5368709120 ]]

# Verify installed stock component from exact official locked package and real direct deps.
stock="$root/usr/lib/qt6/plugins/plasma/applets/org.kde.plasma.manage-inputmethod.so"
check d68b3a2bb4e65c67e30a4d424499a60a33e6e594b5dda9c3e82260059c005236 "$stock"
[[ $(ch pacman -Q plasma-workspace) == 'plasma-workspace 6.8.4-1' ]]
# Standard direct dependency test using the reviewed official recipe's exact names, not executing PKGBUILD.
python3 - "$inputs/PKGBUILD.official-review" "$root" <<'PY'
import pathlib,re,sys,subprocess
s=pathlib.Path(sys.argv[1]).read_text()
names=[]
for pat in ('depends','makedepends'):
    block=re.search(r'^'+pat+r'=\((.*?)\)$',s,re.M|re.S).group(1)
    names+=re.sub(r'#.*','',block).split()
assert len(names)==105 and len(set(names))==105 and 'sh' in names
subprocess.run(['sudo','chroot',sys.argv[2],'pacman','-T',*names],check=True)
print('All 105 direct official recipe requirements satisfied by isolated package DB')
PY
user=$(ch getent passwd 1000 | cut -d: -f1)
[[ -n "$user" && "$user" != root ]]
group=$(ch id -g "$user")
sudo cp "$work/source/plasma-workspace-6.8.4.tar.xz" "$root/work/build/"
sudo cp "$inputs/existing-tray-toggle-only.patch" "$root/work/build/"
sudo chown -R "1000:$group" "$root/work/build" "$root/work/out"
ch runuser -u "$user" -- env HOME=/work/build CMAKE_GENERATOR=Ninja CMAKE_BUILD_PARALLEL_LEVEL=2 /bin/bash -c '
 set -euo pipefail; cd /work/build
 bsdtar -xf plasma-workspace-6.8.4.tar.xz
 cd plasma-workspace-6.8.4
 printf "%s  %s\n" 66a1dbc205723ead45200170666927cb608733c188c8e5672131a3ead8bb1197 applets/manage-inputmethod/qml/main.qml | sha256sum --check --strict
 patch --dry-run -p1 < ../existing-tray-toggle-only.patch
 patch -p1 < ../existing-tray-toggle-only.patch
 printf "%s  %s\n" f88e6fe7b3fab7b024e6d1947fc52e1f0f4d7fecfabf95a2d0c78c4c3a4c307d applets/manage-inputmethod/qml/main.qml | sha256sum --check --strict
 # Standard signed distribution makepkg flags for the selected target, not a full package build.
 source /etc/makepkg.conf
 [[ ${LDFLAGS:-} == *--as-needed* && -n ${CFLAGS:-} && -n ${CXXFLAGS:-} ]]
 export CFLAGS CXXFLAGS CPPFLAGS LDFLAGS
 printf "Using installed standard makepkg linker flags: %s\n" "$LDFLAGS"
 cmake -B ../build -S . -G Ninja -DKDE_INSTALL_LIBEXECDIR=lib -DGLIBC_LOCALE_GEN=OFF -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
 cmake --build ../build --target org.kde.plasma.manage-inputmethod --parallel 2
 mapfile -t libs < <(find ../build -type f -name org.kde.plasma.manage-inputmethod.so)
 [[ ${#libs[@]} == 1 ]]; cp "${libs[0]}" /work/out/org.kde.plasma.manage-inputmethod.so
 readelf -h /work/out/org.kde.plasma.manage-inputmethod.so > /work/out/elf-header.txt
 grep -E "Machine:.*AArch64" /work/out/elf-header.txt
 readelf -d /work/out/org.kde.plasma.manage-inputmethod.so > /work/out/elf-dynamic.txt
 readelf --version-info /work/out/org.kde.plasma.manage-inputmethod.so > /work/out/elf-version.txt
 cp applets/manage-inputmethod/qml/main.qml /work/out/main.qml
'
# Resolve every required version against known stock compatibility, and the sole reviewed new ABI marker against exact signed libc/loader.
provider="$work/packages/glibc-2.43+r22+g8362e8ce10b2-2-aarch64.pkg.tar.xz"
check 8fac217e98c6e4342326726b2640ac254e8c82032f06f30bfa13ebbcc4fcb25b "$provider"
check 82501115482ffeb93cce58cbc36372d917159f9dd60e3b98fd465e94e16c2103 "$provider.sig"
verify_arch "$provider"
[[ $(ch pacman -Q glibc) == 'glibc 2.43+r22+g8362e8ce10b2-2' ]]
check 6ab264fb4e8df9942b0fb75b48fcd5c30b2f081d8dfaa6c25d7be1d3fce5b2ab "$root/usr/lib/libc.so.6"
check b1f2738bdb51e6419d7062f96c8a44bd68853698dc5ac624fa6ca9f9b03d456d "$root/usr/lib/ld-linux-aarch64.so.1"
python3 - "$root" "$work/provider-proof.json" <<'PY'
import pathlib,subprocess,re,sys
r=pathlib.Path(sys.argv[1]); old=r/'usr/lib/qt6/plugins/plasma/applets/org.kde.plasma.manage-inputmethod.so'; new=r/'work/out/org.kde.plasma.manage-inputmethod.so'
libc=r/'usr/lib/libc.so.6'; loader=r/'usr/lib/ld-linux-aarch64.so.1'
def rd(opt,p):return subprocess.check_output(['readelf',opt,str(p)],text=True)
def dynamic(p):
 s=rd('-d',p)
 return set(re.findall(r'\(NEEDED\).*?\[(.*?)\]',s)),re.findall(r'\(SONAME\).*?\[(.*?)\]',s)
a,b=dynamic(old),dynamic(new); assert a==b,(a,b)
def version_requirements(p):
 s=rd('--version-info',p).split('Version needs section',1)[-1]
 cur=None;out=set()
 for line in s.splitlines():
  f=re.search(r'File: (\S+)\s+Cnt:',line)
  if f:cur=f.group(1)
  v=re.search(r'Name: (\S+)\s+Flags:',line)
  if v:assert cur;out.add((cur,v.group(1)))
 assert out
 return out
av,bv=version_requirements(old),version_requirements(new)
allowed={('libc.so.6','GLIBC_ABI_DT_RELR')}
assert av<=bv and bv-av<=allowed,(sorted(bv-av),sorted(av-bv))
assert bv-av==allowed,sorted(bv-av)
# Prove actual provider version definition, not an unresolved need or symbol-string match.
s=rd('--version-info',libc); definition=s.split('Version definition section',1)[1].split('Version needs section',1)[0]
assert re.search(r'Name: GLIBC_ABI_DT_RELR(?:\s|$)',definition)
def relr(p):
 s=rd('-d',p)
 assert re.search(r'\(RELR\)\s+0x[0-9a-fA-F]+',s)
 size=int(re.search(r'\(RELRSZ\)\s+(\d+) \(bytes\)',s).group(1))
 ent=int(re.search(r'\(RELRENT\)\s+(\d+) \(bytes\)',s).group(1))
 assert size>0 and ent==8 and size%ent==0
 return size,ent
proof={'stock_required_versions':len(av),'candidate_required_versions':len(bv),'old_versions_all_preserved':True,'sole_addition':sorted(bv-av),'libc_version_definition':'GLIBC_ABI_DT_RELR','candidate_RELR_size_entry':relr(new),'libc_RELR_size_entry':relr(libc),'loader_RELR_size_entry':relr(loader),'native_runtime':'NOT_TESTED'}
import json
pathlib.Path(sys.argv[2]).write_text(json.dumps(proof,indent=2)+'\n')
print('Exact direct ELF NEEDED/SONAME and all prior version pairs preserved; sole additional RELR version resolved to exact signed libc and loader',json.dumps(proof))
PY
sudo mkdir -p "$out"
sudo cp "$root/work/out/"{org.kde.plasma.manage-inputmethod.so,elf-header.txt,elf-dynamic.txt,elf-version.txt,main.qml} "$out/"
sudo cp "$work/provider-proof.json" "$out/"
sudo chown -R "$(id -u):$(id -g)" "$out"
printf 'native_arm64=true\nsource_tar_sha256=3e2038802b7317ffdd11d43282e92447dd8586bb564561b95e3273879d27f918\npatch_sha256=17e83e531ac99622e8ea821b28c163e6d33016ce58c5134f03c981fa67a46b06\nexact_signed_dependencies=633\ntarget=org.kde.plasma.manage-inputmethod\nlink_abi_direct=PASS\nlink_abi_provider_resolved=PASS\nsource_scope=upstream_recipe_flags_target_only_not_distribution_rebuild\npackage_signature=NOT_SIGNED\nruntime=NOT_TESTED\n' > "$out/receipt.txt"
(cd "$out"; sha256sum org.kde.plasma.manage-inputmethod.so main.qml > SHA256SUMS)
[[ $(du -sb "$out" | cut -f1) -le 2000000 ]]
[[ -n "${GITHUB_OUTPUT:-}" && -f "$GITHUB_OUTPUT" ]]
printf 'plugin_ready=true\n' >> "$GITHUB_OUTPUT"
echo 'Native ARM64 existing tray plugin compiled; review artifact only, no install.'