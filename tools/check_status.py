"""Validate the public evidence table, not a physical phone or downloaded archives."""
import json
from pathlib import Path
import re

data = json.loads((Path(__file__).resolve().parents[1] / "status-data.json").read_text(encoding="utf-8"))
assert (data["model"], data["codename"], data["soc"]) == ("SM-G973F", "beyond1lte", "Exynos9820")
kde = data["kde"]
assert 0 <= kde["installed"] <= kde["staged"] <= kde["verified"] <= kde["total"]
assert kde["total"] == 594 and kde["resolver"] == "transaction-started" and kde["installed"] == 0
assert re.fullmatch(r"[a-f0-9]{64}", data["ext4"]["sha256"])
assert data["ext4"]["e2fsck_readonly_pass"] and data["ext4"]["xattr_acl_pass"]
assert not data["boot_route_verified"] and not data["hardware_boot_verified"]
assert data["completed_milestones"] == 6 and data["total_milestones"] == 10
print("PASS: public evidence counters are consistent; not hardware validation.")
