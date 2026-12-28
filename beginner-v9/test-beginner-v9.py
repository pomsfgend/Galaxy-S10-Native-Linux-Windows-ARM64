#!/usr/bin/env python3
"""Offline fixtures. Never invoke ADB, Git, real hardware or network."""
import contextlib
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

F = Path(__file__).with_name("beginner-v9.py")
spec = importlib.util.spec_from_file_location("beginner", F)
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)


class Preflight(unittest.TestCase):
    def fake(self, devices="List of devices attached\nprivate-serial\tdevice\n", model=m.MODEL,
             device=m.DEVICE, locked="0", vbmeta="unlocked", twrp="3.7.1_12-0", bootmode="recovery"):
        calls = []
        def run(argv):
            calls.append(argv)
            if argv == ["adb", "devices"]: return devices
            if argv[:5] != ["adb", "-s", "private-serial", "shell", "getprop"]:
                raise AssertionError("Unexpected operation: " + str(argv))
            return {"ro.product.model": model, "ro.product.device": device,
                    "ro.boot.flash.locked": locked, "ro.boot.vbmeta.device_state": vbmeta,
                    "ro.twrp.version": twrp, "ro.bootmode": bootmode}[argv[5]] + "\n"
        return run, calls

    def test_exact_identity(self):
        run, calls = self.fake()
        r = m.device_preflight("adb", run)
        self.assertEqual(len(calls), 7)
        self.assertFalse(r["installation_allowed"])
        self.assertIn("unlocked", r["bootloader_report"])
        self.assertNotIn("private-serial", json.dumps(r))
        self.assertEqual(r["reported_twrp_version"], "3.7.1_12-0")
        self.assertIn("unknown", r["installed_recovery_match"])

    def test_twrp_version_not_identity(self):
        for version in ("", "not valid\nserial:example"):
            run, _ = self.fake(twrp=version, bootmode="normal")
            r = m.device_preflight("adb", run)
            self.assertEqual(r["reported_twrp_version"], "not reported")
            self.assertFalse(r["recovery_environment_reported"])
            self.assertIn("unknown", r["installed_recovery_match"])

    def test_wrong_device_stops(self):
        for model, device in [("SM-G970F", m.DEVICE), (m.MODEL, "beyond0lte"), ("", "")]:
            with self.subTest(model=model, device=device):
                run, calls = self.fake(model=model, device=device)
                with self.assertRaises(m.Stop): m.device_preflight("adb", run)
                self.assertEqual(len(calls), 3)

    def test_bad_devices_stops_before_query(self):
        for devices in ["List of devices attached\n", "List of devices attached\na\tunauthorized\n",
                        "List of devices attached\na\toffline\n", "List of devices attached\na\tdevice\nb\tdevice\n"]:
            with self.subTest(devices=devices):
                run, calls = self.fake(devices=devices)
                with self.assertRaises(m.Stop): m.device_preflight("adb", run)
                self.assertEqual(len(calls), 1)

    def test_boot_state_never_authorizes(self):
        for locked, vbmeta, expected in [("1", "unlocked", "locked"), ("0", "locked", "locked"),
                                          ("", "", "unknown"), ("0", "", "unknown")]:
            with self.subTest(locked=locked, vbmeta=vbmeta):
                run, _ = self.fake(locked=locked, vbmeta=vbmeta)
                r = m.device_preflight("adb", run)
                self.assertIn(expected, r["bootloader_report"])
                self.assertFalse(r["installation_allowed"])

    def test_adb_read_failure(self):
        def failed(argv): raise m.Stop("Read-only query failed")
        with self.assertRaises(m.Stop): m.device_preflight("adb", failed)


class ArtifactFixture(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.paths = {}
        self.catalog = {"schema": 1, "model": m.MODEL, "device": m.DEVICE, "release": m.RELEASE,
                        "artifacts": {}}
        for role in m.ROLES:
            data = (role + " harmless fixture").encode()
            file = self.root / role
            file.write_bytes(data)
            self.paths[role] = file
            self.catalog["artifacts"][role] = {"bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()}
        self.cat_file = self.root / "catalog.json"
        self.save_catalog()

    def tearDown(self): self.temp.cleanup()

    def save_catalog(self):
        data = json.dumps(self.catalog).encode()
        self.cat_file.write_bytes(data)
        self.cat_hash = hashlib.sha256(data).hexdigest()

    def test_exact_catalog(self):
        cat, sha = m.load_catalog(self.cat_file, self.cat_hash)
        self.assertEqual(cat, self.catalog)
        self.assertEqual(sha, self.cat_hash)

    def test_wrong_catalog_sha(self):
        with self.assertRaises(m.Stop): m.load_catalog(self.cat_file, "0" * 64)

    def test_wrong_release(self):
        self.catalog["release"] = "7.3.8"
        self.save_catalog()
        with self.assertRaises(m.Stop): m.load_catalog(self.cat_file, self.cat_hash)

    def test_wrong_model(self):
        self.catalog["model"] = "SM-G975F"
        self.save_catalog()
        with self.assertRaises(m.Stop): m.load_catalog(self.cat_file, self.cat_hash)

    def test_missing_role(self):
        del self.catalog["artifacts"]["dtb"]
        self.save_catalog()
        with self.assertRaises(m.Stop): m.load_catalog(self.cat_file, self.cat_hash)

    def test_bad_pin(self):
        self.catalog["artifacts"]["kernel"]["sha256"] = "unknown"
        self.save_catalog()
        with self.assertRaises(m.Stop): m.load_catalog(self.cat_file, self.cat_hash)

    def test_four_roles(self):
        self.assertEqual(len(m.verify_inputs(self.catalog, self.paths)), 4)

    def test_wrong_bytes(self):
        self.paths["kernel"].write_bytes(b"oops")
        with self.assertRaises(m.Stop): m.verify_inputs(self.catalog, self.paths)

    def test_wrong_same_length_sha(self):
        p = self.paths["kernel"]
        p.write_bytes(b"X" * p.stat().st_size)
        with self.assertRaises(m.Stop): m.verify_inputs(self.catalog, self.paths)

    def test_directory_input(self):
        self.paths["kernel"] = self.root
        with self.assertRaises(m.Stop): m.verify_inputs(self.catalog, self.paths)

    def test_nonexistent(self):
        self.paths["kernel"] = self.root / "missing"
        with self.assertRaises(m.Stop): m.verify_inputs(self.catalog, self.paths)

    def test_link_input(self):
        link = self.root / "link"
        try:
            link.symlink_to(self.paths["kernel"])
        except OSError:
            self.skipTest("OS refuses unprivileged symlink creation")
        self.paths["kernel"] = link
        with self.assertRaises(m.Stop): m.verify_inputs(self.catalog, self.paths)

    def test_stage_regular_files_and_receipt(self):
        out = m.stage_files(self.catalog, self.cat_hash, self.paths, self.root)
        self.assertEqual(out.parent, self.root)
        self.assertTrue(out.name.startswith("POCKETNEX-v9-stage-"))
        self.assertEqual(set(x.name for x in out.iterdir()), set(m.ROLES.values()) | {"RECEIPT.json"})
        receipt = json.loads((out / "RECEIPT.json").read_bytes())
        self.assertEqual(receipt["status"], "HOST_INGREDIENTS_VERIFIED_ONLY")
        self.assertFalse(receipt["device_write"])
        self.assertFalse(receipt["fresh_install_ready"])
        self.assertFalse(receipt["windows_available"])
        self.assertNotIn(str(self.root), json.dumps(receipt))
        out2 = m.stage_files(self.catalog, self.cat_hash, self.paths, self.root)
        self.assertNotEqual(out, out2)

    def test_no_copy_when_mismatch(self):
        self.paths["modules"].write_bytes(b"wrong")
        before = set(self.root.iterdir())
        with self.assertRaises(m.Stop): m.stage_files(self.catalog, self.cat_hash, self.paths, self.root)
        self.assertEqual(before, set(self.root.iterdir()))

    def test_not_enough_disk(self):
        class Fake: free = 1
        before = set(self.root.iterdir())
        with patch.object(m.shutil, "disk_usage", return_value=Fake()):
            with self.assertRaises(m.Stop): m.stage_files(self.catalog, self.cat_hash, self.paths, self.root)
        self.assertEqual(before, set(self.root.iterdir()))

    def test_root_directory_rejected(self):
        with self.assertRaises(m.Stop): m.check_host_parent(Path(self.root.anchor))


class EntryPoint(unittest.TestCase):
    def test_status_windows_unavailable(self):
        with contextlib.redirect_stdout(io.StringIO()) as out, patch.object(m.subprocess, "run", side_effect=AssertionError("no subprocess")):
            self.assertEqual(m.main(["status"]), 0)
        self.assertIn("Windows пока не работает", out.getvalue())

    def test_links_official_and_no_file(self):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(m.main(["links"]), 0)
        self.assertIn("https://github.com/ExtremeXT/ExtremeROM/wiki/Supported-models", out.getvalue())
        self.assertIn("https://github.com/DaDevMikey/OneROM/releases/tag/v9.5.0.4", out.getvalue())
        self.assertNotIn("https://twrp.me/", out.getvalue())
        self.assertNotIn(".tar", out.getvalue())

    def test_menu_exit_does_not_invoke_tools(self):
        with patch("builtins.input", return_value="0"), contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(m.main([]), 0)
        self.assertIn("Windows пока не работает", out.getvalue())

    def test_guided_companion_from_entrypoint(self):
        with contextlib.redirect_stdout(io.StringIO()) as out, patch.object(m.subprocess, "run", side_effect=AssertionError("no subprocess")):
            self.assertEqual(m.main(["guided", "--mock-geometry"]), 0)
        self.assertIn("SIMULATION_COMPLETE_NOT_INSTALL_READY", out.getvalue())
        self.assertIn("BLOCKED_NO_DEVICE_WRITE_IMPLEMENTATION", out.getvalue())

    def test_sanitized_stop_support_fields(self):
        with patch.object(m.shutil, "which", return_value=None), contextlib.redirect_stderr(io.StringIO()) as err:
            self.assertEqual(m.main(["preflight"]), 2)
        report = json.loads(err.getvalue())
        self.assertEqual(report["stage_id"], "preflight")
        self.assertEqual(report["code"], "DEVICE_PREFLIGHT_STOP")
        self.assertEqual(report["model"], m.MODEL)
        self.assertEqual(report["release"], m.RELEASE)
        self.assertIn("observed", report)
        self.assertIn("expected", report)
        self.assertIn("log_path", report)
        self.assertEqual(report["support"]["telegram"], "https://t.me/g2gb2b")

    def test_adb_onboarding_is_owner_manual(self):
        with contextlib.redirect_stdout(io.StringIO()) as out, patch.object(m.subprocess, "run", side_effect=AssertionError("no commands")):
            m.print_adb_onboarding()
        self.assertIn("Build number seven times", out.getvalue())
        self.assertIn("USB debugging", out.getvalue())
        self.assertIn("approve the normal ADB prompt yourself", out.getvalue())


if __name__ == "__main__":
    unittest.main(verbosity=2)
