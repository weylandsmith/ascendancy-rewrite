#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tFIXUPAUDIT C3 — the t315 FLEETWND gate-record chain, re-walked with the
member/guest skew applied at every hop.

Claim under audit (docs/re/_wip_t315.md:155-164, OPEN-QUESTIONS.md:1172):
  "win=[0xfe7a90+0xab]=0xfe7ac0 (the FLEETWND instance block); slot0 =
   [0xfe7ac0+0xc7] = 0x600000. GATE RECORD = guest-physical 0x600000: gate byte
   [rec+0x58] = 0x600058 == 0 and datum 0x600059..0x60005c == 0 in 212/212
   saves with a valid chain ... Record block 0x600000..0x600078 all-zero"

Two addressing habits are conflated there. Per F0 (calibration, positive
controls): member = guest + 0x88. A value READ OUT OF MEMORY is guest-linear,
so the next hop must add 0x88 before indexing; a value taken as a FILE/static
offset must add B+0x82bb0. t315 indexed memory by the raw pointer value at
every hop after the first.

This script walks the chain both ways and reports which hop's value lands on a
magic rec (magic u32 0x12345678 at rec+0, NAME at rec+0x20 — t313/t315 law),
so the verdict comes from content, not from a rule.

Usage: tFIXUPAUDIT_gate_chain.py SAVE.SAV [more ...]
"""
import os
import re
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
SKEW = 0x88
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
                if 0 <= a + 4 <= len(mem) else None

        def name(m):
            if m is None or not (0 <= m < len(mem) - 0x40) or u32(m) != MAGIC:
                return None
            return mem[m + 0x20:m + 0x40].split(b"\0")[0].decode("cp437", "replace")

        # every FLEETWND magic rec in the image (template + live instance both
        # exist in general; t315 pinned one by const)
        recs = []
        for m in re.finditer(re.escape(b"FLEETWND"), mem):
            h = m.start()
            for back in range(0, 0x40):
                if h - back >= 0 and u32(h - back) == MAGIC:
                    recs.append(h - back)
                    break
        recs = sorted(set(recs))
        print(f"\n== {os.path.basename(path)} B={B:#x}  "
              f"FLEETWND magic recs (member offsets): {[hex(r) for r in recs]}")
        for r in recs:
            win = u32(r + 0xab)
            # hop 1 as t315 did it: index memory by the raw value
            w_no = win
            w_yes = (win + SKEW) if win is not None else None
            n_no, n_yes = name(w_no), name(w_yes)
            print(f"  rec member {r:#x} (guest {r - SKEW:#x}) [rec+0xab]={win and hex(win)}"
                  f"  -> as-member {w_no and hex(w_no)} name={n_no!r}"
                  f" | +0x88 {w_yes and hex(w_yes)} name={n_yes!r}")
            win_mem = w_yes if n_yes else (w_no if n_no else None)
            if win_mem is None:
                tally["chain_broken"] = tally.get("chain_broken", 0) + 1
                continue
            slot0 = u32(win_mem + 0xc7)
            for lbl, g in (("as-read (no skew)", slot0),
                           ("guest+0x88", None if slot0 is None else slot0 + SKEW)):
                if g is None or not (0 <= g + 0x80 <= len(mem)):
                    print(f"    slot0 {lbl}: oob")
                    continue
                blk = mem[g:g + 0x79]
                nb = sum(1 for b in blk if b)
                gate = mem[g + 0x58]
                datum = mem[g + 0x59:g + 0x5d].hex()
                print(f"    slot0 {lbl} = {g:#x}: block 0x79 bytes "
                      f"nonzero={nb} gate[+0x58]={gate} datum={datum}")
                if lbl == "guest+0x88":
                    tally["gate_zero"] = tally.get("gate_zero", 0) + (gate == 0)
                    tally["blk_allzero"] = tally.get("blk_allzero", 0) + (nb == 0)
                    tally["blk_nonzero"] = tally.get("blk_nonzero", 0) + (nb > 0)
        tally["n"] = tally.get("n", 0) + 1
    n = tally.get("n", 0)
    print(f"\n== SUMMARY over {n} saves ==")
    for k in ("chain_broken", "gate_zero", "blk_allzero", "blk_nonzero"):
        print(f"  {k}: {tally.get(k, 0)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
