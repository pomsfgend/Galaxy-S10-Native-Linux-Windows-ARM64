#!/usr/bin/env python3
"""Dry-run state machine tests; no device/tool invocation."""
import importlib.util
import io
import json
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

spec = importlib.util.spec_from_file_location("plan", Path(__file__).with_name("guided-plan-v9.py"))
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)


class Simulation(unittest.TestCase):
    def test_entire_plan_is_not_install(self):
        messages = []
        with patch("subprocess.run", side_effect=AssertionError("No command execution")):
            r = m.walkthrough(out=messages.append)
        self.assertEqual(len(r["stages"]), 11)
        self.assertTrue(all(not stage["executed"] for stage in r["stages"]))
        self.assertFalse(r["device_write"])
        self.assertFalse(r["installation_allowed"])
        self.assertFalse(r["reboot"])
        self.assertEqual(r["status"], "SIMULATION_COMPLETE_NOT_INSTALL_READY")
        self.assertIn("Windows пока не работает", "\n".join(messages))
        self.assertTrue(all("expected" in stage and "observed" in stage for stage in r["stages"]))
        self.assertEqual(r["support"]["telegram"], "https://t.me/g2gb2b")

    def test_blocked_stages_cannot_change(self):
        r = m.walkthrough(interactive=True, ask=lambda _: "NEXT", out=lambda _: None)
        stages = {s["id"]: s for s in r["stages"]}
        for key in ("build", "layout", "consent", "install", "boot"):
            self.assertTrue(stages[key]["availability"].startswith("BLOCKED"))
            self.assertFalse(stages[key]["executed"])
        self.assertFalse(r["installation_allowed"])

    def test_manual_prompts_and_cues(self):
        prompts, cues = [], []
        def ask(text): prompts.append(text); return "NEXT"
        m.walkthrough(interactive=True, audible=True, ask=ask, cue=lambda: cues.append(True), out=lambda _: None)
        count = sum(x[3] for x in m.STAGES)
        self.assertEqual(len(prompts), count)
        self.assertEqual(len(cues), count)

    def test_decline_stops_next_stage(self):
        r = m.walkthrough(interactive=True, ask=lambda _: "no", out=lambda _: None)
        self.assertEqual(r["status"], "SIMULATION_STOPPED")
        self.assertEqual(sum(s["simulation_viewed"] for s in r["stages"]), 2)
        self.assertTrue(all(not s["executed"] for s in r["stages"]))

    def test_eof_stops(self):
        def eof(_): raise EOFError
        r = m.walkthrough(interactive=True, ask=eof, out=lambda _: None)
        self.assertEqual(r["status"], "SIMULATION_STOPPED")

    def test_report_exact_json_and_fresh_dir(self):
        with tempfile.TemporaryDirectory() as t:
            r = m.walkthrough(out=lambda _: None)
            a = m.save_report(r, t)
            b = m.save_report(r, t)
            self.assertNotEqual(a, b)
            self.assertEqual(json.loads(a.read_bytes()), r)
            self.assertEqual(json.loads(b.read_bytes()), r)

    def test_audio_failure_keeps_text(self):
        def failed(): raise OSError
        logs = []
        r = m.walkthrough(audible=True, cue=failed, out=logs.append)
        self.assertTrue(any("audio unavailable" in l for l in logs))
        self.assertFalse(r["installation_allowed"])

    def test_exact_mock_geometry_never_admits(self):
        r = m.assess_mock_geometry(dict(m.REFERENCE_MOCK))
        self.assertEqual(r["status"], "MOCK_REFERENCE_MATCH_ONLY")
        self.assertFalse(r["actual_hardware_verified"])
        self.assertFalse(r["installation_allowed"])
        self.assertFalse(r["automatic_resize"])
        self.assertEqual((r["nominal_linux_gb"], r["nominal_windows_gb"]), (50, 50))

    def test_bad_geometry_each_field(self):
        for field, value in (("model", "SM-G975F"), ("device", "beyond2lte"), ("soc", "unknown"),
                             ("board", "N07A"), ("nominal_ram_gb", 12), ("nominal_flash_gb", 512),
                             ("nominal_flash_gb", 1024), ("logical_sector_bytes", 512),
                             ("total_logical_sectors", 31236095), ("total_disk_bytes", 128000000000),
                             ("existing_linux_bytes", 60000000000), ("existing_windows_bytes", 0),
                             ("existing_layout_reviewed", False), ("protected_entries_confirmed", False)):
            with self.subTest(field=field):
                result = m.assess_mock_geometry({**m.REFERENCE_MOCK, field: value})
                self.assertEqual(result["status"], "STOP_DIFFERENT_OR_UNVERIFIED_LAYOUT")
                self.assertIn(field, result["differing_fields"])
                self.assertFalse(result["installation_allowed"])
                self.assertFalse(result["automatic_resize"])

    def test_missing_geometry_and_untrusted_bool(self):
        self.assertEqual(m.assess_mock_geometry({})["status"], "STOP_DIFFERENT_OR_UNVERIFIED_LAYOUT")
        r = m.assess_mock_geometry({**m.REFERENCE_MOCK, "existing_layout_reviewed": 1})
        self.assertIn("existing_layout_reviewed", r["differing_fields"])

    def test_terminal_bel_and_nonterm(self):
        class Tty(io.StringIO):
            def isatty(self): return True
        stream = Tty()
        with patch.object(m.os, "name", "posix"):
            self.assertTrue(m.audible_cue(stream))
            self.assertEqual(stream.getvalue(), "\a")
            nonterminal = io.StringIO()
            self.assertFalse(m.audible_cue(nonterminal))
            self.assertEqual(nonterminal.getvalue(), "")

    def test_windows_cue_uses_only_standard_beep(self):
        calls = []
        fake = SimpleNamespace(MB_ICONEXCLAMATION=48, MessageBeep=calls.append)
        with patch.object(m.os, "name", "nt"), patch.dict(sys.modules, {"winsound": fake}):
            self.assertTrue(m.audible_cue(io.StringIO()))
        self.assertEqual(calls, [48])


if __name__ == "__main__": unittest.main(verbosity=2)
