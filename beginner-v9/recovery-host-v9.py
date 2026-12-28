#!/usr/bin/env python3
"""Verify/fetch the exact historical ExtremeROM Nexus recovery on a PC only.

No device commands, flashing, boot, partition updates, broad extraction,
execution of downloaded files, or publishing/rehosting of firmware. A matching
file or reported version is not evidence of installed recovery bytes.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import stat
import sys
import tarfile
import tempfile
from urllib.parse import urlparse
from urllib.request import build_opener, HTTPRedirectHandler, Request
from urllib.error import URLError

MODEL = "SM-G973F"
DEVICE = "beyond1lte"
RELEASE = "7.2.0-rc2-gcf43bd497a47-fhandle-s10v9"
PACK_NAME = "ExtremeROM_Nexus_G973_TWRP_OdinPack_v2.tar"
PACK_BYTES = 39305728
PACK_SHA256 = "f59e860a54384bd581bbf990ab20a63a5e6082eea8f1d8c8547b94332f00b530"
MEMBER = "recovery.img.lz4"
MEMBER_BYTES = 39299187
MEMBER_SHA256 = "65aa122b14354698435ffd0175fb869d8340bedd861f18f2789f846705a07c15"
OTHER = "vbmeta.img.lz4"
OTHER_BYTES = 3648
RELEASE_PAGE = "https://github.com/DaDevMikey/OneROM/releases/tag/v9.5.0.4"
ASSET_URL = "https://github.com/DaDevMikey/OneROM/releases/download/v9.5.0.4/" + PACK_NAME
RELEASE_ASSET_ID = 941607536
ALLOWED_HOSTS = {"github.com", "release-assets.githubusercontent.com", "objects.githubusercontent.com",
                 "github-releases.githubusercontent.com"}
SUPPORT = {"issues": "https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues",
           "telegram": "https://t.me/g2gb2b"}


class Stop(RuntimeError):
    pass


def checked_path(path, directory=False):
    p = Path(os.path.abspath(os.path.expanduser(str(path))))
    for q in reversed((p, *p.parents)):
        try: s = q.lstat()
        except OSError as err: raise Stop("PC input path not accessible.") from err
        if stat.S_ISLNK(s.st_mode) or getattr(s, "st_file_attributes", 0) & 0x400:
            raise Stop("Links and reparse points are not accepted.")
    s = p.stat()
    if not (stat.S_ISDIR(s.st_mode) if directory else stat.S_ISREG(s.st_mode)):
        raise Stop("Expected ordinary PC directory or regular file, not a device.")
    return p


def checked_home(parent):
    p = checked_path(parent, directory=True)
    if p == Path(p.anchor): raise Stop("Use a normal PC home directory.")
    if os.name == "nt":
        import ctypes
        if ctypes.windll.kernel32.GetDriveTypeW(str(p.anchor)) != 3:
            raise Stop("Local fixed PC disk required.")
    elif str(p).startswith(("/dev/", "/sys/", "/proc/", "/run/media/", "/media/", "/mnt/")):
        raise Stop("Use an ordinary PC home directory, not a device or mount path.")
    if shutil.disk_usage(p).free < PACK_BYTES + MEMBER_BYTES + 1024 * 1024:
        raise Stop("Insufficient space on the PC for private recovery verification/staging.")
    return p


def stream_sha(f, nlimit):
    h, count = hashlib.sha256(), 0
    while True:
        b = f.read(1024 * 1024)
        if not b: break
        count += len(b)
        if count > nlimit: raise Stop("Input exceeds the expected exact size.")
        h.update(b)
    return count, h.hexdigest()


def check_member_file(path):
    """Only compare the exact compressed member representation on a PC."""
    p = checked_path(path)
    if p.stat().st_size != MEMBER_BYTES: raise Stop("Recovery member length differs.")
    with p.open("rb") as f:
        if stream_sha(f, MEMBER_BYTES) != (MEMBER_BYTES, MEMBER_SHA256):
            raise Stop("Recovery member SHA-256 differs; stop.")
    return receipt("HOST_RECOVERY_MEMBER_MATCH", "compressed member bytes match historical reference")


def receipt(code, observed, full_package=False):
    return {"status": "PC_ONLY_NOT_INSTALLED", "stage_id": "recovery-package", "code": code,
            "model": MODEL, "device": DEVICE, "release": RELEASE,
            "expected": "historical exact ExtremeROM Nexus G973 custom recovery member",
            "observed": observed, "public_asset_id": RELEASE_ASSET_ID,
            "published_pack_sha256": PACK_SHA256, "published_pack_bytes": PACK_BYTES,
            "recovery_member_sha256": MEMBER_SHA256, "recovery_member_bytes": MEMBER_BYTES,
            "full_package_hash_verified": full_package, "other_member_extracted": False,
            "installed_recovery_match": "unknown (no live byte witness)", "device_write": False,
            "installation_allowed": False, "log_path": "none (unless PC-only member copy was requested)",
            "support": SUPPORT, "publisher_release": RELEASE_PAGE}


def checked_members(t, only):
    expected = {MEMBER: MEMBER_BYTES} if only else {MEMBER: MEMBER_BYTES, OTHER: OTHER_BYTES}
    seen = {}
    for m in t:
        if (m.name not in expected or m.name in seen or not m.isfile()
                or m.size != expected[m.name] or len(seen) >= len(expected)):
            raise Stop("Unexpected archive member, duplicate, type, or length. Nothing extracted.")
        seen[m.name] = m
    if set(seen) != set(expected): raise Stop("Expected exact archive member set not present.")
    return seen[MEMBER]


def verify_archive(path, recovery_only=False):
    """Read exact full pack or explicitly supplied recovery-only historical archive."""
    p = checked_path(path)
    if recovery_only:
        # Header/padding identity of a repackage is not claimed. Only its sole
        # exact recovery member is checked. No arbitrary two-member alternative.
        if p.stat().st_size > MEMBER_BYTES + 1024 * 1024:
            raise Stop("Recovery-only archive outside size limit.")
    else:
        if p.stat().st_size != PACK_BYTES: raise Stop("Original archive length differs.")
        with p.open("rb") as f:
            if stream_sha(f, PACK_BYTES) != (PACK_BYTES, PACK_SHA256):
                raise Stop("Original pinned archive SHA-256 differs. Stop; no substitute.")
    try:
        with tarfile.open(p, "r:") as t:
            m = checked_members(t, recovery_only)
            with t.extractfile(m) as f:
                if stream_sha(f, MEMBER_BYTES) != (MEMBER_BYTES, MEMBER_SHA256):
                    raise Stop("Recovery member SHA-256 mismatch; stop.")
    except (tarfile.TarError, OSError) as err:
        raise Stop("Archive is not the expected readable plain TAR format.") from err
    return receipt("HOST_RECOVERY_ARCHIVE_MATCH" if not recovery_only else "HOST_RECOVERY_ONLY_MEMBER_MATCH",
                   "exact published pack and exact recovery member" if not recovery_only
                   else "sole compressed recovery member matches; repack header provenance not asserted",
                   full_package=not recovery_only)


def stage_member(path, parent, recovery_only=False):
    r = verify_archive(path, recovery_only)
    parent = checked_home(parent)
    p = checked_path(path)
    out = Path(tempfile.mkdtemp(prefix="POCKETNEX-v9-recovery-PC-only-", dir=parent))
    dst = out / MEMBER
    try:
        # Re-read the checked member; NEVER extract all, and never read/extract
        # the vbmeta member. The member copy is itself independently checked.
        with tarfile.open(p, "r:") as t:
            m = checked_members(t, recovery_only)
            with t.extractfile(m) as f, dst.open("xb") as g:
                shutil.copyfileobj(f, g, 1024 * 1024)
                g.flush(); os.fsync(g.fileno())
        check_member_file(dst)
    except (tarfile.TarError, OSError) as err:
        raise Stop("PC-only member copy failed; incomplete new folder retained.") from err
    r["log_path"] = "RECOVERY-RECEIPT.json"
    r["observed"] += "; exact compressed recovery member copied and re-read on PC only"
    with (out / r["log_path"]).open("x", encoding="utf-8", newline="\n") as f:
        json.dump(r, f, ensure_ascii=False, indent=2); f.write("\n")
    return out, r


def check_https(url):
    p = urlparse(url)
    try: port = p.port
    except ValueError as err: raise Stop("Invalid release redirect port; no fallback.") from err
    if p.scheme != "https" or p.hostname not in ALLOWED_HOSTS or p.username or p.password or port not in (None, 443):
        raise Stop("Unexpected release redirect host or protocol; no fallback.")


class PinnedReleaseRedirect(HTTPRedirectHandler):
    def redirect_request(self, req, fp, code, msg, headers, newurl):
        check_https(newurl)
        return super().redirect_request(req, fp, code, msg, headers, newurl)


def fetch_exact(parent, opener=None, progress=None):
    """Explicit host-only fetch of one pinned release asset; no mirror or fallback.

    Full source archive is held in an ordinary temporary PC directory and is not
    retained as a distribution file. Only the exact recovery member is copied.
    """
    parent = checked_home(parent)
    if opener is None: opener = build_opener(PinnedReleaseRedirect())
    check_https(ASSET_URL)
    with tempfile.TemporaryDirectory(prefix="POCKETNEX-v9-recovery-download-", dir=parent) as work:
        p = Path(work) / PACK_NAME
        req = Request(ASSET_URL, headers={"User-Agent": "POCKETNEX-v9-PC-prep", "Accept": "application/octet-stream"})
        try:
            with opener.open(req, timeout=30) as f, p.open("xb") as dst:
                check_https(f.geturl())
                if getattr(f, "status", 200) != 200: raise Stop("Release did not return HTTP 200.")
                declared = f.headers.get("Content-Length")
                if declared is not None and declared != str(PACK_BYTES):
                    raise Stop("Unexpected HTTP length; no substitute.")
                count, digest, last_bucket = 0, hashlib.sha256(), -1
                while True:
                    b = f.read(1024 * 1024)
                    if not b: break
                    count += len(b)
                    if count > PACK_BYTES: raise Stop("Download exceeds exact archive length.")
                    digest.update(b); dst.write(b)
                    bucket = count * 10 // PACK_BYTES
                    if progress is not None and bucket > last_bucket:
                        progress(count, PACK_BYTES)
                        last_bucket = bucket
                if count != PACK_BYTES or digest.hexdigest() != PACK_SHA256:
                    raise Stop("Downloaded archive size/SHA-256 differs. Nothing staged.")
        except (URLError, OSError, TimeoutError) as err:
            raise Stop("Pinned publisher release unavailable. No replacement selected.") from err
        return stage_member(p, parent)


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="action", required=True)
    v = sub.add_parser("verify", help="private local TAR verification, no flash")
    v.add_argument("--archive", required=True, type=Path)
    v.add_argument("--recovery-only", action="store_true", help="only compare sole recovery member of an existing local repack")
    v.add_argument("--stage-host", action="store_true", help="copy exact recovery member only into new ordinary PC home folder")
    b = sub.add_parser("compare-member", help="compare a local compressed recovery member, NOT a live device or raw partition")
    b.add_argument("--member", required=True, type=Path)
    sub.add_parser("fetch", help="download one fixed public asset, verify and retain exact recovery member only on PC")
    a = p.parse_args(argv)
    try:
        if a.action == "fetch":
            def progress(count, total):
                print(f"[Recovery PC download / загрузка] {count * 100 // total}% ({count}/{total} B)", flush=True)
            out, r = fetch_exact(Path.home(), progress=progress)
            print("PRIVATE PC-only recovery member and receipt:", out)
        elif a.action == "compare-member": r = check_member_file(a.member)
        elif a.stage_host:
            out, r = stage_member(a.archive, Path.home(), a.recovery_only)
            print("PRIVATE PC-only recovery member and receipt:", out)
        else: r = verify_archive(a.archive, a.recovery_only)
        print(json.dumps(r, ensure_ascii=False, indent=2))
        print("No Odin/ADB device write, no vbmeta extraction, no installation or boot authorization.")
    except (Stop, OSError) as err:
        observed = str(err) if isinstance(err, Stop) else "PC file operation unavailable."
        print(json.dumps({"status": "STOP", "stage_id": "recovery-package", "code": "RECOVERY_" + a.action.replace("-", "_").upper() + "_STOP",
                          "model": MODEL, "device": DEVICE, "release": RELEASE,
                          "expected": "exact pinned ExtremeROM G973 recovery package/member", "observed": observed,
                          "publisher_release": RELEASE_PAGE, "log_path": "none (failure, no complete PC receipt)",
                          "support": SUPPORT, "device_write": False}, ensure_ascii=False, indent=2), file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__": raise SystemExit(main())
