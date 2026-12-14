#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tFIXUPAUDIT C4 — the FLEETWND gate chain walked from the LIVE REGISTRY
ENTRY (not the template record), with the member/guest skew applied per hop.

Why: t315 walked win=[0xfe7a90+0xab] — 0xfe7a90 is the FLEETWND magic rec found
by string back-walk, which tFIXUPAUDIT_gate_chain.py now shows holds [rec+0xab]
== 0 in the sampled saves (t315's own note: 221 of 433 saves take the accessor
error path). The registry census (tFIXUPAUDIT_registry.py) proves the LIVE
window rec is reachable another way: registry[obj1+0x7a35c + idx*12 + 4] holds
a GUEST-LINEAR pointer V whose magic rec is at member V+0x88, and slot 95 is
FLEETWND in 789/789 saves.

Chain (t313/t315/t316 laws, each hop re-derived):
  obj   = B + 0x82bb0 + 0x7a35c                     (static obj1 offset + base)
  V     = u32[obj + 95*12 + 4]                      (guest-linear window ptr)
  rec   = V + 0x88                                  (magic 0x12345678, name@+0x20)
  win   = u32[rec + 0xab]                           (instance block, guest)
  winm  = win + 0x88
  slot0 = u32[winm + 0xc7]                          (gate record, guest)
  gate  = byte[slot0 + 0x58], datum = [slot0+0x59..0x5c]
Reports the gate under BOTH spellings (skew applied / not applied) so the
verdict does not rest on the skew law alone.

Usage: tFIXUPAUDIT_livegate.py SAVE.SAV [more ...]
"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
SKEW = 0x88
OFF = 0x82bb0
OBJ = 0x7a35c
SLOT_FLEETWND = 95
MAGIC = 0x12345678


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    tally = {}
    for path in sys.argv[1:]:
        mem = zipfile.ZipFile(path).read("Memory")
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            continue
        B, nv = votes.most_common(1)[0]
        if nv < 5:
            continue

        def u32(a):
            return struct.unpack_from("<I", mem, a)[0] \
                if a is not None and 0 <= a + 4 <= len(mem) else None

        def name(m):
            if m is None or not (0 <= m < len(mem) - 0x40) or u32(m) != MAGIC:
                return None
            return mem[m + 0x20:m + 0x40].split(b"\0")[0].decode("cp437", "replace")

        obj = B + OFF + OBJ
        V = u32(obj + SLOT_FLEETWND * 12 + 4)
        rec = V + SKEW if V else None
        nm = name(rec)
        win = u32(rec + 0xab) if rec else None
        winm_no, winm_yes = win, (win + SKEW if win else None)
        row = {}
        for lbl, wm in (("no-skew", winm_no), ("skew", winm_yes)):
            if wm is None or not (0 <= wm + 0xcc <= len(mem)):
                row[lbl] = "oob"
                continue
            if u32(wm) != MAGIC:
                row[lbl] = f"{wm:#x} NOTMAGIC"
                continue
            slot0 = u32(wm + 0xc7)
            for l2, g in (("raw", slot0), ("+0x88", None if slot0 is None else slot0 + SKEW)):
                if g is None or not (0 <= g + 0x5d <= len(mem)):
                    row[f"{lbl}/{l2}"] = f"slot0={g and hex(g)} oob"
                    continue
                blk = mem[g:g + 0x79]
                row[f"{lbl}/{l2}"] = (
                    f"slot0={g:#x} gate[+0x58]={mem[g+0x58]} "
                    f"datum={mem[g+0x59:g+0x5d].hex() if False else mem[g+0x59:g+0x5d].hex()} "
                    f"blk0x79_nonzero={sum(1 for b in blk if b)}")
        print(f"{os.path.basename(path)} V={V and hex(V)} rec_name={nm!r} "
              f"win={win and hex(win)}")
        for k, v in row.items():
            print(f"    {k:12s} {v}")
        # tally the skew-applied spelling
        key = "skew/+0x88"
        v = row.get(key)
        if isinstance(v, str) and "gate[+0x58]=" in v:
            g = int(v.split("gate[+0x58]=")[1].split()[0])
            nz = int(v.split("blk0x79_nonzero=")[1])
            tally["n"] = tally.get("n", 0) + 1
            tally["gate0"] = tally.get("gate0", 0) + (g == 0)
            tally["blk_nonzero"] = tally.get("blk_nonzero", 0) + (nz > 0)
            tally.setdefault("gatevals", {}).setdefault(g, 0)
            tally["gatevals"][g] += 1
        tally.setdefault("names", {}).setdefault(nm, 0)
        tally["names"][nm] += 1
    n = tally.get("n", 0)
    print(f"\n== SUMMARY over {n} saves with a resolved skew-applied chain ==")
    print(f"  registry slot95 name: {tally.get('names')}")
    print(f"  gate byte == 0: {tally.get('gate0', 0)}/{n}  values={tally.get('gatevals')}")
    print(f"  gate record block 0x79 nonzero somewhere: "
          f"{tally.get('blk_nonzero', 0)}/{n}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
