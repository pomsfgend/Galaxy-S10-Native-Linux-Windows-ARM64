#!/usr/bin/env python3
"""POCKETNEX v9: non-destructive PC preflight and local ingredient staging.

No device writes, unlock, rooting, flashing, partitioning, security changes,
boot execution, archive extraction, or Windows launch. No device serial is printed.
"""

import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import shutil
import stat
import subprocess
import sys
import tempfile


MODEL = "SM-G973F"
DEVICE = "beyond1lte"
RELEASE = "7.2.0-rc2-gcf43bd497a47-fhandle-s10v9"
ROLES = {"kernel": "Image", "dtb": "board.dtb", "initramfs": "initramfs.img",
         "modules": "modules.tar.gz"}
REPO = "https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64"
# Pinned pre-existing source checkpoint for the *historical* baseline autobuilder.
# This is not a reproducible build pin for the complete hardware-booted v9 image.
BUILDER_REF = "1a7e7d6f9cf6de690e490c2339e30ded83529931"
LINKS = {
    "Official Android platform tools": "https://developer.android.com/tools/releases/platform-tools",
    "Original ExtremeROM Nexus project reference": "https://github.com/ExtremeXT/ExtremeROM",
    "ExtremeROM supported models": "https://github.com/ExtremeXT/ExtremeROM/wiki/Supported-models",
    "Published exact historical recovery asset (OneROM publisher)": "https://github.com/DaDevMikey/OneROM/releases/tag/v9.5.0.4",
    "Official Arch Linux ARM package signing": "https://archlinuxarm.org/about/package-signing",
    "Project baseline source builder": f"{REPO}/tree/{BUILDER_REF}/linux-autobuilder",
    "Baseline build recipe": f"{REPO}/blob/{BUILDER_REF}/linux-autobuilder/BUILD-RECIPE.md",
    "Project support / GitHub Issues": REPO + "/issues",
    "Project support / Telegram @g2gb2b": "https://t.me/g2gb2b",
}
SUPPORT = {"issues": REPO + "/issues", "telegram": "https://t.me/g2gb2b"}
WINDOWS = "Windows пока не работает / Windows is not working yet (unavailable)."


class Stop(RuntimeError):
    pass


def sha256_file(path):
    digest = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def ordinary_path(path, directory=False):
    """Reject non-regular objects and any symlink/reparse point in the path."""
    p = Path(os.path.abspath(os.path.expanduser(str(path))))
    # Never resolve through a symlink first: inspect each actual ancestor.
    for q in reversed((p, *p.parents)):
        try:
            s = q.lstat()
        except OSError as err:
            raise Stop("An input path does not exist or cannot be read.") from err
        if stat.S_ISLNK(s.st_mode) or getattr(s, "st_file_attributes", 0) & 0x400:
            raise Stop("Symbolic links and Windows reparse points are not accepted.")
    s = p.stat()
    if directory and not stat.S_ISDIR(s.st_mode):
        raise Stop("Expected an ordinary directory.")
    if not directory and not stat.S_ISREG(s.st_mode):
        raise Stop("Expected an ordinary regular file, not a device or special file.")
    return p


def check_host_parent(path):
    p = ordinary_path(path, directory=True)
    if p == Path(p.anchor):
        raise Stop("Do not stage in a filesystem root.")
    if os.name == "nt":
        # Refuse removable, network, CD and unknown drives. The CLI only uses HOME.
        import ctypes
        if ctypes.windll.kernel32.GetDriveTypeW(str(p.anchor)) != 3:
            raise Stop("Use a regular folder on a local fixed PC disk.")
    elif str(p).startswith(("/dev/", "/sys/", "/proc/", "/run/media/", "/media/", "/mnt/")):
        raise Stop("Use a regular PC home directory, not a device/mount directory.")
    return p


def load_catalog(path, expected_hash):
    if not re.fullmatch(r"[0-9a-fA-F]{64}", expected_hash or ""):
        raise Stop("Supply the SHA-256 of the separately verified catalogue.")
    p = ordinary_path(path)
    if p.stat().st_size > 64 * 1024:
        raise Stop("Catalogue too large.")
    raw = p.read_bytes()
    actual = hashlib.sha256(raw).hexdigest()
    if actual != expected_hash.lower():
        raise Stop("Catalogue SHA-256 mismatch.")
    try:
        c = json.loads(raw)
    except (ValueError, UnicodeError) as err:
        raise Stop("Invalid JSON catalogue.") from err
    if not isinstance(c, dict) or c.get("schema") != 1 or c.get("model") != MODEL or c.get("device") != DEVICE or c.get("release") != RELEASE:
        raise Stop("Catalogue must identify exactly SM-G973F, beyond1lte, and v9.")
    items = c.get("artifacts")
    if not isinstance(items, dict) or set(items) != set(ROLES):
        raise Stop("Catalogue must contain exactly four v9 ingredient roles.")
    for role, item in items.items():
        if (not isinstance(item, dict) or type(item.get("bytes")) is not int or item["bytes"] <= 0
                or not isinstance(item.get("sha256"), str)
                or not re.fullmatch(r"[0-9a-f]{64}", item["sha256"])):
            raise Stop(f"Unverified catalogue field: {role}.")
    return c, actual


def verify_inputs(catalog, provided):
    if set(provided) != set(ROLES):
        raise Stop("Supply all four matching v9 ingredients.")
    verified = {}
    for role in ROLES:
        p = ordinary_path(provided[role])
        item = catalog["artifacts"][role]
        if p.stat().st_size != item["bytes"] or sha256_file(p) != item["sha256"]:
            raise Stop(f"Size or SHA-256 mismatch: {role}. Do not mix v9 and other releases.")
        verified[role] = p
    if len(set(verified.values())) != len(ROLES):
        raise Stop("Ingredients must be four distinct regular files.")
    return verified


def stage_files(catalog, catalogue_hash, provided, host_parent):
    """Copy only verified files, into a new PC directory, and re-check every byte."""
    verified = verify_inputs(catalog, provided)
    parent = check_host_parent(host_parent)
    needed = sum(x["bytes"] for x in catalog["artifacts"].values()) + 1024 * 1024
    if shutil.disk_usage(parent).free < needed:
        raise Stop("Not enough free PC storage for a verified private staging copy.")
    out = Path(tempfile.mkdtemp(prefix="POCKETNEX-v9-stage-", dir=parent))
    # No file is overwritten and no archive is extracted. A failed stage is visibly incomplete.
    for role, p in verified.items():
        dest = out / ROLES[role]
        with p.open("rb") as src, dest.open("xb") as dst:
            shutil.copyfileobj(src, dst, 1024 * 1024)
            dst.flush()
            os.fsync(dst.fileno())
    verify_inputs(catalog, {role: out / filename for role, filename in ROLES.items()})
    receipt = {"status": "HOST_INGREDIENTS_VERIFIED_ONLY", "model": MODEL, "device": DEVICE,
               "release": RELEASE, "catalogue_sha256": catalogue_hash,
               "artifacts": catalog["artifacts"], "fresh_install_ready": False,
               "device_write": False, "boot_tested_by_helper": False,
               "windows_available": False, "proprietary_or_restricted_material": "private local copy only",
               "stage_id": "host-copy", "code": "HOST_INPUTS_MATCH",
               "expected": "four exact catalogue role sizes and SHA-256",
               "observed": "four local regular files verified again after host copy",
               "log_path": "RECEIPT.json", "support": SUPPORT}
    with (out / "RECEIPT.json").open("x", encoding="utf-8", newline="\n") as f:
        json.dump(receipt, f, ensure_ascii=False, indent=2)
        f.write("\n")
    return out


def run_readonly(argv):
    try:
        return subprocess.run(argv, check=True, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, text=True, timeout=15).stdout
    except (OSError, subprocess.SubprocessError) as err:
        # Never echo serials, command arguments, or unrelated ADB output.
        raise Stop("Read-only ADB query did not succeed. Check the cable and normal authorization.") from err


def parse_devices(text):
    rows = []
    for line in text.splitlines():
        fields = line.split()
        if len(fields) >= 2 and fields[0] != "List" and not fields[0].startswith("*"):
            rows.append((fields[0], fields[1]))
    if len(rows) != 1:
        raise Stop("Connect exactly one authorized device (none or multiple detected).")
    serial, state = rows[0]
    if state not in {"device", "recovery"}:
        raise Stop("Device is not normally authorized in Android/recovery. No action taken.")
    return serial, state


def device_preflight(adb, runner=run_readonly):
    serial, state = parse_devices(runner([adb, "devices"]))
    def prop(name):
        return runner([adb, "-s", serial, "shell", "getprop", name]).strip()
    model, device = prop("ro.product.model"), prop("ro.product.device")
    if (model, device) != (MODEL, DEVICE):
        raise Stop("Exact model/device identity not confirmed. Stop; do not touch the target.")
    locked = prop("ro.boot.flash.locked")
    vbmeta = prop("ro.boot.vbmeta.device_state").lower()
    reported_version = prop("ro.twrp.version")
    boot_mode = prop("ro.bootmode").lower()
    if not re.fullmatch(r"[A-Za-z0-9._+-]{1,80}", reported_version):
        reported_version = "not reported"
    reported_recovery = state == "recovery" or boot_mode == "recovery" or reported_version != "not reported"
    if (locked == "1" or vbmeta == "locked"):
        lock_status = "locked or conflicting; stop"
    elif locked == "0" and vbmeta == "unlocked":
        lock_status = "both reported unlocked; not a boot or installation proof"
    else:
        lock_status = "unknown; check on the phone via normal owner controls; stop"
    return {"reported_model": MODEL, "reported_device": DEVICE, "adb_state": state,
            "bootloader_report": lock_status, "recovery_environment_reported": reported_recovery,
            "reported_twrp_version": reported_version,
            "required_recovery_family": "ExtremeROM Nexus G973 custom v2",
            "installed_recovery_match": "unknown; reported TWRP version is not byte identity",
            "installation_allowed": False,
            "reason": "fresh install/partition/normal boot route must be separately verified"}


def tools_status():
    print("POCKETNEX v9 / PC checks only")
    print(WINDOWS)
    print("Linux: prior hardware boot reported; fresh-device install not validated.")
    print("Experimental test build. Future install can fail or erase data; separate owner consent is required.")
    print("Python:", sys.version.split()[0])
    for name in ("adb", "git", "gpg", "gpgv"):
        print(f"{name}: {'found' if shutil.which(name) else 'not found (see official links)'}")
    print_adb_onboarding()


def print_adb_onboarding():
    print("На своём Android: Настройки → Сведения о телефоне → Сведения о ПО → 7 раз «Номер сборки».")
    print("В Параметрах разработчика включите «Отладка по USB», подключите ПК и подтвердите обычный запрос ADB.")
    print("On your Android: Settings → About phone → Software information → tap Build number seven times;")
    print("Developer options → USB debugging → connect and approve the normal ADB prompt yourself.")
    print("Do not enable rooting, change boot security, or bypass a lock. If the ordinary options are unavailable, stop.")


def print_links():
    for label, url in LINKS.items():
        print(f"{label}: {url}")
    print("No recovery or OEM firmware file is redistributed by this helper.")


def fetch_source():
    """Explicit standard Git fetch of the pinned public historical source only."""
    git = shutil.which("git")
    if not git:
        raise Stop("Git is needed. Install it yourself from the official distributor.")
    parent = check_host_parent(Path.home())
    if shutil.disk_usage(parent).free < 256 * 1024 * 1024:
        raise Stop("Not enough free PC disk space for source checkout.")
    out = Path(tempfile.mkdtemp(prefix="POCKETNEX-baseline-source-", dir=parent))
    def cmd(*args):
        subprocess.run([git, *args], cwd=out, check=True, timeout=300)
    try:
        cmd("init", "-q")
        cmd("remote", "add", "origin", REPO + ".git")
        cmd("fetch", "--depth", "1", "origin", BUILDER_REF)
        cmd("checkout", "--detach", "FETCH_HEAD")
        actual = subprocess.check_output([git, "rev-parse", "HEAD"], cwd=out, text=True).strip()
    except (OSError, subprocess.SubprocessError) as err:
        raise Stop("Pinned source fetch failed. Incomplete new source folder retained; do not run it.") from err
    if actual != BUILDER_REF:
        raise Stop("Unexpected checked-out commit. Do not run these sources.")
    print("Exact Git commit fetched:", BUILDER_REF)
    print("Source only:", out)
    print("In ordinary Linux/WSL, review linux-autobuilder/README.md and use its 'plan'.")
    print("Its explicit check-inputs --fetch-missing path verifies locked hashes and Arch signatures.")
    print("This is not a v9 deployment package or byte-identical fresh v9 build.")


def run_artifact_action(args):
    catalog, digest = load_catalog(args.catalog, args.catalog_sha256)
    supplied = {role: getattr(args, role) for role in ROLES}
    if args.command == "verify":
        verify_inputs(catalog, supplied)
        print("4/4 private v9 ingredients match locked sizes and SHA-256.")
    elif args.command == "stage":
        out = stage_files(catalog, digest, supplied, Path.home())
        print("4/4 ingredients verified again after host-only copy:", out)
    print("No rootfs, firmware acceptance, live target layout, or successful fresh install established.")
    print(WINDOWS)


def guided_dry_run(arguments):
    # Import the companion from this exact source directory; not a download.
    f = Path(__file__).with_name("guided-plan-v9.py")
    if not f.is_file():
        raise Stop("Guided dry-run companion is missing; use the complete source ZIP.")
    spec = importlib.util.spec_from_file_location("pocketnex_guided_dry_run", f)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.main(arguments)


def recovery_host(arguments):
    f = Path(__file__).with_name("recovery-host-v9.py")
    if not f.is_file(): raise Stop("Recovery host companion missing; use the complete source ZIP.")
    spec = importlib.util.spec_from_file_location("pocketnex_recovery_host", f)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.main(arguments)


def parser():
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="command")
    sub.add_parser("status", help="check installed PC tools (no device access)")
    sub.add_parser("links", help="official upstream links and existing source builder")
    pre = sub.add_parser("preflight", help="read exact normally authorized ADB identity/state only")
    pre.add_argument("--adb", default="adb", help="official adb executable on PATH or explicit path")
    sub.add_parser("fetch-source", help="explicit fetch of pinned historical source, no build")
    g = sub.add_parser("guided", help="eleven-stage guided dry-run, no installation")
    for flag in ("interactive", "audible", "mock-geometry", "report"):
        g.add_argument("--" + flag, action="store_true")
    r = sub.add_parser("recovery", help="private PC-only exact ExtremeROM recovery verification or pinned fetch")
    r.add_argument("recovery_args", nargs=argparse.REMAINDER)
    for name in ("verify", "stage"):
        a = sub.add_parser(name, help="verify four private local v9 ingredients" + (" and copy into a new PC home folder" if name == "stage" else ""))
        a.add_argument("--catalog", required=True, type=Path)
        a.add_argument("--catalog-sha256", required=True)
        for role in ROLES:
            a.add_argument("--" + role, required=True, type=Path)
    return p


def menu():
    print_adb_onboarding()
    while True:
        print("\nPOCKETNEX v9 — подготовка на ПК / PC preparation")
        print("1. Проверка инструментов ПК / PC tools")
        print("2. Проверить модель телефона (чтение) / read-only ADB identity")
        print("3. Официальные ссылки / official links")
        print("4. Скачать только исходники базовой сборки / fetch historical source")
        print("5. Проверить четыре локальных файла v9 / verify private ingredients")
        print("6. Собрать проверенную копию в новой папке ПК / stage private ingredients")
        print("7. Просмотр 11 шагов будущей установки, отчёт / guided dry-run (no install)")
        print("8. Получить и проверить точную ExtremeROM Recovery на ПК / fetch & verify exact recovery on PC")
        print("9. Проверить локальный архив ExtremeROM Recovery / verify a local recovery archive")
        print("Windows — " + WINDOWS)
        print("0. Выход / exit")
        try:
            choice = input("> ").strip()
        except (EOFError, KeyboardInterrupt):
            return 0
        if choice == "0":
            return 0
        if choice not in {"1", "2", "3", "4", "5", "6", "7", "8", "9"}:
            print("Номер не выбран; ничего не изменено / no action.")
            continue
        if choice == "1": tools_status()
        elif choice == "3": print_links()
        elif choice == "2": main(["preflight"])
        elif choice == "4":
            print("Только публичные исходники в новой папке ПК. / Source files only in a new PC folder.")
            try: answer = input("Напишите SOURCE для подтверждения / type SOURCE to continue: ")
            except (EOFError, KeyboardInterrupt): return 0
            if answer == "SOURCE": main(["fetch-source"])
        elif choice in {"5", "6"}:
            print("Нужен отдельно проверенный каталог и исходные 4 файла v9, не новые сборки.")
            print("Requires the separately verified catalogue and four exact v9 files.")
            try:
                path = lambda text: input(text).strip().strip('"')
                arguments = ["verify" if choice == "5" else "stage",
                             "--catalog", path("Каталог / catalogue JSON: "),
                             "--catalog-sha256", input("SHA-256 каталога / catalogue hash: ").strip()]
                for role in ROLES: arguments.extend(["--" + role, path(role + ": ")])
                main(arguments)
            except (EOFError, KeyboardInterrupt): return 0
        elif choice == "7":
            print("Это только симуляция, отчёт будет сохранён в новой папке на ПК.")
            print("Simulation only; its JSON report will be saved in a new PC folder.")
            try: answer = input("Звуковой сигнал необязателен. Y — включить / optional beep: Y to enable: ").strip()
            except (EOFError, KeyboardInterrupt): return 0
            options = ["--interactive", "--report", "--mock-geometry"]
            if answer == "Y": options.append("--audible")
            guided_dry_run(options)
        elif choice == "8":
            print("Будет получен точный публичный архив и проверен SHA-256; сохраняется только recovery member на ПК.")
            print("No flashing, no vbmeta extraction. Publisher release, fixed URL and digest.")
            try: answer = input("Напишите RECOVERY для получения / type RECOVERY to fetch: ").strip()
            except (EOFError, KeyboardInterrupt): return 0
            if answer == "RECOVERY": recovery_host(["fetch"])
        elif choice == "9":
            try:
                path = input("Локальный исходный TAR / local original TAR: ").strip().strip('"')
                only = input("Только recovery member в историческом локальном repack? Y / recovery-only repack? Y: ").strip()
            except (EOFError, KeyboardInterrupt): return 0
            recovery_host(["verify", "--archive", path] + (["--recovery-only"] if only == "Y" else []))


def main(argv=None):
    command = "menu"
    try:
        args = parser().parse_args(argv)
        command = args.command or "menu"
        if not args.command:
            return menu()
        if args.command == "status": tools_status()
        elif args.command == "links": print_links()
        elif args.command == "preflight":
            print_adb_onboarding()
            adb = shutil.which(args.adb)
            if not adb:
                raise Stop("Official adb not found. See the Android platform-tools link.")
            print(json.dumps(device_preflight(adb), ensure_ascii=False, indent=2))
            print("Read-only preflight only. No installation authorization.")
        elif args.command == "fetch-source": fetch_source()
        elif args.command == "guided":
            return guided_dry_run(["--" + f for f in ("interactive", "audible", "mock-geometry", "report")
                                   if getattr(args, f.replace("-", "_"))])
        elif args.command == "recovery": return recovery_host(args.recovery_args)
        elif args.command in ("verify", "stage"): run_artifact_action(args)
    except (Stop, OSError) as err:
        # Stop messages are constructed here from stage labels, not raw ADB output.
        # OS exceptions can contain private paths, so never print their raw string.
        observed = str(err) if isinstance(err, Stop) else "PC file or local tool operation unavailable."
        code = {"preflight": "DEVICE_PREFLIGHT_STOP", "fetch-source": "SOURCE_FETCH_STOP",
                "verify": "HOST_INPUT_VERIFY_STOP", "stage": "HOST_COPY_STOP",
                "guided": "GUIDED_DRY_RUN_STOP"}.get(command, "PC_PREPARATION_STOP")
        print(json.dumps({"status": "STOP", "stage_id": command, "code": code,
                          "model": MODEL, "device": DEVICE, "release": RELEASE,
                          "expected": "exact normally supported v9 PC preparation; no device write",
                          "observed": observed, "log_path": "none (no failure log file written)",
                          "support": SUPPORT}, ensure_ascii=False, indent=2), file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
