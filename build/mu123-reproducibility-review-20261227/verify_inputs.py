# SPDX-License-Identifier: MIT
"""Read-only subset check. Does not authorize a build or flash."""
import argparse, hashlib, json
from pathlib import Path
p=argparse.ArgumentParser()
p.add_argument("tree",type=Path)
p.add_argument("stage",choices=["frozen","coherent"])
a=p.parse_args()
root=a.tree.resolve(strict=True)
data=json.loads(Path(__file__).with_name("source-inputs.json").read_text(encoding="utf-8"))
rows=data["frozen_source_subset"] if a.stage=="frozen" else data["coherent_source_subset"]
ok=True
for row in rows:
    file=(root/row["path"]).resolve()
    good=(file.is_relative_to(root) and file.is_file() and hashlib.sha256(file.read_bytes()).hexdigest()==row["sha256"])
    print(("PASS " if good else "FAIL ")+row["path"])
    ok=ok and good
print("Listed subset only; not full source closure.")
raise SystemExit(0 if ok else 1)
