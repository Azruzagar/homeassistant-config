"""Validate dashboards/sigen_savings.yaml against packages/sigen_savings.yaml and write the JSON
that tools/hews.py (lovelace/config/save) expects.

Usage: python3 -I dashboards/build.py
"""
import json
import pathlib
import re

import yaml

root = pathlib.Path(__file__).resolve().parent.parent
dash = yaml.safe_load((root / "dashboards/sigen_savings.yaml").read_text())
pkg = yaml.safe_load((root / "packages/sigen_savings.yaml").read_text())

defined = {"input_number." + k for k in pkg["input_number"]}
for block in pkg["template"]:
    for s in block["sensor"]:
        defined.add("sensor." + s["unique_id"])

used = set(re.findall(r"(?:sensor|input_number)\.[a-z0-9_]+", json.dumps(dash)))
missing = sorted(u for u in used if "sigen_savings" in u and u not in defined)
if missing:
    raise SystemExit(f"dashboard references undefined entities: {missing}")
print("external entities used:", sorted(u for u in used if "sigen_savings" not in u))
print("package entities not on dashboard:", sorted(defined - used))

out = root / "dashboards/sigen_savings.json"
out.write_text(json.dumps({"type": "lovelace/config/save", "url_path": "dashboard-sparande", "config": dash},
                          ensure_ascii=False, indent=1))
print("wrote", out)
