#!/usr/bin/env python3
"""tADJ-AI-CORPUS probe: validate addressing primitives on one save before
the full corpus census.

Checks (all addresses from work/r331_disasm.txt fn 0x3f758 + banked laws):
 P1 planitem req bytes: BYTE[0x73e45 + item*0x28] for items 26/27/28/29/30
    == planitem.txt REQUIRES column (file-verified 26:0 27:43 28:9 29:37 30:61).
 P2 research owned byte: dword[0x7478b + req*0x4b] >> 24 — owned-bit mask per
    race bit (arm filter reads sar16, bit (1<<race)).
 P3 race index for a planet owner: planet rb+0x57 owner byte; race row r
    (row base 0x12e16 stride 0x1ee) — find which row belongs to owner via
    home-star ptr +0x7 and the row's DIP-ish byte +0x19d; census
    owner->row mapping consistency.
 P4 planet star index: sar16(dword[rb+0xa]) within star count.
 P5 slot array: [rb+0x10]+0x88 stride 4, item u8 at +1, count word rb+0x1a;
    arm items 26/27/28/29/30 presence by owner class; queued item vs built
    split via rb+0x18 surface cells.
"""
import os, struct, sys, zipfile, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base
import r1_income_law as IL

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_payload.bin")
D = 0x82BB0
DS_PLANITEM = 0x73E45      # +item*0x28 -> req byte (disasm 0x3fa84)
DS_RESEARCH = 0x7478B       # +req*0x4b -> dword, >>24 owned mask (0x3fa99)
DS_ROWBASE, ROWSTRIDE = 0x12E16, 0x1EE
DS_STARTAB, STRIDE = 0x13BC5, 96
DS_NCIV = 0x16145           # star count (u16) — same as tADJAI_lanetable DS_COUNT
ITEMS = {26: 0, 27: 43, 28: 9, 29: 37, 30: 61}

def main(path):
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)
    mem = zipfile.ZipFile(path).read("Memory")
    votes, _ = find_base(mem, anch)
    B = votes.most_common(1)[0][0]
    base = B + D
    print(f"save={path} B=0x{B:x}")

    # P1 req bytes
    reqs = {i: mem[base + DS_PLANITEM + i * 0x28] for i in ITEMS}
    print("P1 req bytes:", reqs, "expected", ITEMS,
          "OK" if reqs == ITEMS else "MISMATCH")

    # P2 owned mask for those req rows
    for i, req in ITEMS.items():
        if req == 0xFF:
            continue
        dword = struct.unpack_from("<I", mem, base + DS_RESEARCH + req * 0x4B)[0]
        print(f"P2 item {i} req {req}: research dword 0x{dword:08x} ownedbyte 0x{dword >> 24:02x}")

    # P3 owner->row mapping: rows have home-star ptr at +7; owners rb+0x57
    nstar = struct.unpack_from("<H", mem, base + DS_NCIV)[0]
    star_base_ptr = base + DS_STARTAB - 0x88  # physical addr of star rec 0
    nrow = struct.unpack_from("<H", mem, base + 0x12E10 + 0xD88)[0]
    print(f"P3 nstar={nstar} nrow={nrow}")
    rows = []
    for r in range(min(nrow, 20)):
        p = struct.unpack_from("<I", mem, base + DS_ROWBASE + ROWSTRIDE * r + 7)[0]
        off = p - star_base_ptr
        home = off // STRIDE if (off >= 0 and off % STRIDE == 0) else -1
        b19d = struct.unpack_from("<I", mem, base + DS_ROWBASE + ROWSTRIDE * r + 0x19d)[0]
        rows.append((r, home, b19d))
    print("   rows (r, home_star, dword+0x19d):", rows)

    # owners present among planets
    recs = IL.find_records(mem)
    owners = collections.Counter()
    star_idx_bad = 0
    arm_presence = collections.Counter()   # (owner, item) -> count
    for rec in recs:
        rb = rec if isinstance(rec, int) else rec[0]
        owner = mem[rb + 0x57]
        if owner == 0xFF:
            continue
        owners[owner] += 1
        si = struct.unpack_from("<I", mem, rb + 0xa)[0] >> 16
        if not (0 <= si < nstar):
            star_idx_bad += 1
        cnt = struct.unpack_from("<H", mem, rb + 0x1a)[0]
        arrp = struct.unpack_from("<I", mem, rb + 0x10)[0] + 0x88
        if 0 < cnt <= 200 and 0 < arrp < len(mem) - cnt * 4:
            for i in range(cnt):
                it = mem[arrp + i * 4 + 1]
                if it in ITEMS:
                    arm_presence[(owner, it)] += 1
    print("P3 owners:", dict(owners), "star_idx_bad:", star_idx_bad)
    print("P5 arm presence (owner,item)->planets:", dict(arm_presence))
    return 0

if __name__ == "__main__":
    p = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        ROOT, "work/r1/playcap/save-bank-20261204/41.sav")
    sys.exit(main(p))
