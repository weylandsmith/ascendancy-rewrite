#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A: dump every windows.txt record whose STATE list contains 16,
with the fields the D43 item-2 (object-list selection) wiring needs:
TYPE, NAME, PARENT, rect, SHAPEFRAME, SENDMESSAGE/PARAMS, and any
KEYS/HOTKEY/TYPE2/FLAGS-ish fields verbatim. Read-only census."""
import re
import sys

path = sys.argv[1] if len(sys.argv) > 1 else \
    "extracted/ascend00/windows.txt"
txt = open(path, "rb").read().decode("latin-1").replace("\r\n", "\n")
# Records are blank-line separated blocks of KEY value lines.
recs = [r for r in re.split(r"\n\s*\n", txt) if r.strip()]
n16 = 0
for r in recs:
    d = {}
    order = []
    for line in r.strip().split("\n"):
        parts = line.split(None, 1)
        if not parts or parts[0].startswith("//"):
            continue
        k = parts[0]
        v = parts[1].strip() if len(parts) == 2 else ""
        d[k] = v
        order.append(k)
    st = d.get("STATE", "")
    if not re.search(r"(^|\s)16(\s|$)", st):
        continue
    n16 += 1
    keys = " ".join(f"{k}={d[k]}" for k in order
                    if k not in ("TYPE", "NAME", "PARENT", "STATE"))
    print(f"{n16:2d} TYPE={d.get('TYPE','?'):>3} NAME={d.get('NAME','?'):<14} "
          f"PARENT={d.get('PARENT','-'):<14} STATE='{st}'")
    print(f"     {keys}")
print(f"\nTOTAL state-16 records: {n16}")
