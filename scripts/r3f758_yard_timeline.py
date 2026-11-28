#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tAI-LAUNCH: per-save AI item-22 timeline for ONE run dir.

Question: is the corpus 'first AI yard t=473' the TRUE first (capture
window covered t<473), or is it floored by the save window? Prints
(save_turn, ai_planets_with_item22) per in-game save, mtime order.

Laws: same as scripts/r3f758_globals_census.py (anchor base + 0x82bb0,
IL.find_records, owner rb+0x57, slot ptr [rb+0x10]+0x88, count rb+0x1a).
"""
import os, struct, struct as st, sys, glob, zipfile, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_income_law as IL
from r1_sav_scan import build_anchors, find_base

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OFF = 0x82bb0

def main():
    run = sys.argv[1]
    pay = open(os.path.join(ROOT, "work", "ascend_payload.bin"), "rb").read()
    anch = build_anchors(pay)
    files = sorted(glob.glob(os.path.join(run, "save", "*.sav")),
                   key=os.path.getmtime)
    run_base = None
    seen = set()
    rows = []
    for sp in files:
        try:
            mem = zipfile.ZipFile(sp).read("Memory")
        except Exception:
            continue
        h = hash(mem)
        if h in seen: continue
        seen.add(h)
        if run_base is None:
            v, _ = find_base(mem, anch)
            if not v or v.most_common(1)[0][1] < 5: continue
            run_base = v.most_common(1)[0][0]
        base = run_base + OFF
        turn = struct.unpack_from("<I", mem, base + 0x12e10)[0]
        if turn > 20000:
            v, _ = find_base(mem, anch)
            if not v or v.most_common(1)[0][1] < 5: continue
            run_base = v.most_common(1)[0][0]
            base = run_base + OFF
            turn = struct.unpack_from("<I", mem, base + 0x12e10)[0]
        if turn == 0: continue
        ai22 = 0
        try:
            for rec in IL.find_records(mem):
                rb = rec if isinstance(rec, int) else rec[0]
                o = mem[rb + 0x57]
                if o == 0 or o == 0xFF: continue
                cnt = st.unpack_from("<H", mem, rb + 0x1a)[0]
                if cnt == 0 or cnt > 200: continue
                arrp = struct.unpack_from("<I", mem, rb + 0x10)[0] + 0x88
                if not (0 < arrp < len(mem) - cnt * 4): continue
                if any(mem[arrp + i * 4 + 1] == 22 for i in range(cnt)):
                    ai22 += 1
        except Exception:
            pass
        rows.append((turn, ai22))
    rows.sort()
    for t, a in rows:
        print(f"t={t} ai_yards={a}")
    return 0

if __name__ == "__main__":
    sys.exit(main())
