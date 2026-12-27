#!/usr/bin/env python3
"""Reproducible, source-only S10 contributor bootstrap (Linux or WSL2).
No device access, flashing, raw disks, packages installed, or trust changes.
"""
import argparse
import pathlib
import shutil
import subprocess
import sys
import tempfile

REPO = "https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64.git"
CHECKPOINTS = {"main": "b2a2840799ff2d6c3de6551b804b4174b57da334", "linux": "fb46bfb17a0563be0e4e51394cfd191371feb625"}

def run(cmd, cwd=None):
    print("+", " ".join(map(str, cmd)), flush=True)
    subprocess.run([str(x) for x in cmd], cwd=cwd, check=True)

def head(path):
    return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=path, text=True).strip()

def checkout(root, name):
    target = root / name
    commit = CHECKPOINTS[name]
    if target.exists():
        if not (target / ".git").is_dir() or head(target) != commit:
            raise RuntimeError(f"Existing {target} is not the exact pinned checkout; choose a fresh workspace")
        if subprocess.check_output(["git", "status", "--porcelain"], cwd=target, text=True).strip():
            raise RuntimeError(f"Existing {target} has local modifications; choose a fresh workspace")
    else:
        target.mkdir()
        run(["git", "init", "-q"], target)
        run(["git", "remote", "add", "origin", REPO], target)
        run(["git", "fetch", "--depth", "1", "origin", commit], target)
        run(["git", "checkout", "--detach", "FETCH_HEAD"], target)
    if head(target) != commit:
        raise RuntimeError("Git checkout mismatch")
    return target

def compile_tests(main, compiler):
    def buildrun(out, sources, includes=()):
        run([compiler, "-std=c17", "-Wall", "-Wextra", "-Werror", "-O2", *[f"-I{x}" for x in includes], *sources, "-o", out], main)
        run([out])
    with tempfile.TemporaryDirectory(prefix="g973f-host-tests-") as temporary:
        output = pathlib.Path(temporary)
        for name, sources in {
            "touch": ["components/touch-parser/touch_core.c", "components/touch-parser/test_touch_core.c"],
            "gauge": ["components/battery-decoder/gauge.c", "components/battery-decoder/test_gauge.c"],
            "splash": ["components/splash-player/splash_player.c", "components/splash-player/test_splash_player.c"],
            "visual": ["components/visual-layout-checkpoint-1700/diag_font.c", "components/visual-layout-checkpoint-1700/test_restored_visual.c"],
        }.items():
            buildrun(output / name, sources)
        old = main / "experiments/20261227-handoff-review/windows"
        new = main / "experiments/20261227-native-ufs-r4-r7"
        dirs = [old / "workspace-r2", old / "cold-hci", new / "cold-link-start-r4", new / "queue-base-r5", new / "native-start-coordinator-r6", new / "native-nop-probe-r7"]
        names = [["g973f_workspace.c", "g973f_workspace_wdk.c"], ["g973f_cold_hci.c", "g973f_cold_hci_wdk.c"], ["g973f_cold_link.c", "g973f_cold_link_wdk.c"], ["g973f_queue_base.c", "g973f_queue_base_wdk.c"], ["g973f_native_start.c"], ["g973f_nop.c", "g973f_nop_test.c"]]
        sources = [directory / name for directory, group in zip(dirs, names) for name in group]
        buildrun(output / "ufs-nop-fixture", sources, [dirs[4] / "host-only-wdk-fixture", *dirs])

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--workspace", type=pathlib.Path, default=pathlib.Path("s10-build-workspace"), help="new or clean exact-pinned checkout directory")
    p.add_argument("--fetch-inputs", action="store_true", help="download and verify the Linux builder's locked inputs (large download, historical availability not guaranteed)")
    p.add_argument("--compiler", help="host C17 compiler")
    a = p.parse_args()
    if sys.platform != "linux": p.error("Run in Ubuntu 24.04 WSL2 or Linux, not native Windows Python")
    if sys.version_info < (3, 11): p.error("Python 3.11+ is required")
    compiler = a.compiler or "clang-19"
    required = ["git", "gpg", "gpgv", "blkid", "e2fsck"]
    missing = [x for x in required if not shutil.which(x)]
    if not compiler or not shutil.which(compiler): missing.append("clang-19 (tested host compiler)")
    if missing: p.error("Missing tools: " + ", ".join(missing))
    root = a.workspace.expanduser().resolve()
    root.mkdir(parents=True, exist_ok=True)
    source_main = checkout(root, "main")
    source_linux = checkout(root, "linux")
    compile_tests(source_main, compiler)
    builder = source_linux / "linux-autobuilder"
    for args in (["builder.py", "plan"], ["test-builder.py"], ["test-adapters.py"]):
        run([sys.executable, *args], builder)
    run([sys.executable, "tools/check_status.py"], source_linux)
    if a.fetch_inputs:
        cache = root / "input-cache"
        cache.mkdir(exist_ok=True)
        run([sys.executable, "builder.py", "check-inputs", "--cache", cache, "--fetch-missing"], builder)
    print("PASS: published offline host tests and pinned Linux builder plan. NOT a device boot or full rootfs build.")

if __name__ == "__main__":
    try:
        main()
    except (RuntimeError, subprocess.CalledProcessError) as err:
        print(f"STOP: {err}", file=sys.stderr)
        sys.exit(1)