#!/usr/bin/env python3
"""tSYSSCR-9C census — star->row->record census from a ring save (pointer law).

STATUS (t9c): the STAR/ROW/RECORD half is VALID (F35 in
docs/re/_wip_tSYSSCR8.md): star name grid stride 96, planet ptrs u32[5] at
name+0x2A -> planet record base = NAME-0x24, terrain/size u16 pair at
base+0x14/+0x16, sphere record = 5*size + terrain (fn 0x14bc0 0x14c28..0x14c41
math; Vega row1 (4,8)->44 == t9d banked fire record EXACT).
THE GATE-FIELD HALF IS AMBIGUOUS (F36): fn 0x14bc0's [esi+0x54/+0x57/+0x88/
+0xa7] reads sit on the 123-B grid record (esi = grid base, strong evidence)
BUT +0x88/+0xa7 CROSS the stride into the next record's pre-name bytes — the
gate columns below are printed but NOT trustworthy as gate state until the
t9D BPX dumps live esi. The trustworthy output is the per-star row/record/
name census + owner/pip bytes (+0x54/+0x57, in-record). NEXT (F37/F36): BPX
0x14d07/0x14f28/0x53dd8/0x53e58, dump esi+0x00..0xb0 on hit.
Usage: tSYSSCR9c_census.py [slot_idx] [run_dir]
"""
import os
import re
import struct
import sys
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from r1_sav_scan import build_anchors, find_base  # noqa: E402

PAY = os.path.join(os.path.dirname(HERE), "work/ascend_payload.bin")
PLANET_N = 0x26d07b      # planet NAME grid base (r1_star_table law)
STRIDE_P = 123
STRIDE_S = 96
S_PTR = 0x2A             # u32[5] planet pointers (targets are name-0x24)
S_IDX = -0x18
S_XYZ = -0x14
S_COLON = 0x5a           # star colonized count (assignment-stated)
NAME_ANCHOR_HINT = 0x255be1
PNAME_RE = rb"[A-Z][A-Za-z]{2,}(?: [IVX]+)?\x00"
SNAME_RE = rb"[A-Z][a-z]{2,15}\x00"
CUR_RACE_OFF = 0x7458e   # byte, ds-offset (linear = B + off)


def load_slot(path):
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)
    mem = zipfile.ZipFile(path).read("Memory")
    v, _ = find_base(mem, anch)
    if not v:
        raise SystemExit("base vote empty")
    B = v.most_common(1)[0][0]
    return mem, B


def planet_name(mem, H, j):
    p = PLANET_N + H + j * STRIDE_P
    z = mem[p:p + 30].find(b"\x00")
    return mem[p:p + (z if 0 <= z <= 25 else 0)].decode("ascii", "replace")


def find_star_names(mem, H):
    best = []
    for delta in range(0, 0x21):
        for sign in (-1, 1):
            cand = NAME_ANCHOR_HINT + sign * delta
            names, k = [], 0
            while True:
                p = cand + k * STRIDE_S + H
                m = re.match(SNAME_RE, mem[p:p + 18])
                if not m:
                    break
                names.append((cand + k * STRIDE_S, m.group()[:-1].decode()))
                k += 1
                if k > 60:
                    break
            if len(names) > len(best):
                best = names
    return best


def main():
    slot = sys.argv[1] if len(sys.argv) > 1 else None
    run_dir = sys.argv[2] if len(sys.argv) > 2 else \
        "work/r1/dbg-tSYSSCR9d-a1-20261202-171757"
    sd = os.path.join(run_dir, "save")
    files = sorted(os.listdir(sd), key=lambda f: os.stat(os.path.join(sd, f)).st_mtime)
    f = files[slot] if slot is not None else files[-1]
    mem, B = load_slot(os.path.join(sd, f))
    H = B - 0x1BF450
    cur_race = mem[B + CUR_RACE_OFF]
    print(f"slot={f} B={hex(B)} H={hex(H)} current_race_byte[0x7458e]={cur_race}")

    nplanets = 0
    while re.match(PNAME_RE, mem[PLANET_N + H + nplanets * STRIDE_P:][:40]):
        nplanets += 1
        if nplanets > 400:
            break
    names = find_star_names(mem, H)
    print(f"stars={len(names)} planets={nplanets}")

    ship_rows = []
    for k, (SB, sn) in enumerate(names):
        p = SB + H
        idx = struct.unpack_from("<i", mem, p + S_IDX)[0]
        x, y, z = struct.unpack_from("<fff", mem, p + S_XYZ)
        colon = struct.unpack_from("<I", mem, p + S_COLON)[0]
        row = []
        for i in range(5):
            v = struct.unpack_from("<I", mem, p + S_PTR + 4 * i)[0]
            if v == 0:
                continue
            off = v - (PLANET_N - 0x24)
            if off < 0 or off >= nplanets * STRIDE_P or off % STRIDE_P:
                continue                      # stale residue slot
            j = off // STRIDE_P
            pn = planet_name(mem, H, j)
            if pn.rsplit(" ", 1)[0] != sn:
                continue                      # not LIVE-owned
            # RECORD BASE (t9c live-confirmed): row-object base = star-ptr
            # target = NAME linear - 0x24 (FIRE12 candidate 0x26d0d2 = Vega II
            # name-0x24; [base+0x14]/[+0x16]=(4,8) -> rec 5*terr+size = 44 =
            # the t9d banked fire record EXACT). mem[] is member-indexed:
            # member = linear + H. CAUTION (F35): the F20 gate fields +0x88/
            # +0xa7 CROSS the 123-byte stride (name at +0x24, orbit f32 pair
            # at +0x7b/+0x83) - u32 reads there hit NEXT-record bytes; live
            # gate-register dump is the ground truth (t9D).
            pl = v + H
            race = struct.unpack_from("<I", mem, pl + 0x54)[0] >> 16
            pip = mem[pl + 0x57]
            cnt = struct.unpack_from("<i", mem, pl + 0x88)[0]
            rec = struct.unpack_from("<I", mem, pl + 0xa7)[0] >> 24
            f8c = struct.unpack_from("<I", mem, pl + 0x8c)[0]
            f98 = struct.unpack_from("<I", mem, pl + 0x98)[0]
            row.append((i, pn, race, pip, cnt, rec, f8c, f98))
            if cnt > 0 or (pip != 0xFF and race == cur_race):
                ship_rows.append((sn, i, pn, race, pip, cnt, rec))
        print(f"k={k:<3}{SB:#x} {sn:<13} idx={idx} xyz=({x:7.1f},{y:7.1f},{z:7.1f}) "
              f"colon={colon} rows=" +
              " | ".join(f"[{i}]{pn} race={r} pip={pip:#x} n={c} rec={rc} "
                         f"f8c={f8c} f98={f98}" for (i, pn, r, pip, c, rc, f8c, f98) in row))
    print("\n== CHROME-GATE-OPEN ROWS (cnt>0 or own-race pip) ==")
    if not ship_rows:
        print("NONE — every listed planet shipless/pip-gated in this slot")
    for sn, i, pn, r, pip, c, rc in ship_rows:
        own = "OWN" if r == cur_race else "other(contact-unread)"
        print(f"  star={sn} slot={i} planet={pn} race={r}({own}) pip={pip:#x} "
              f"shipcount={c} shipart_rec={rc}")


if __name__ == "__main__":
    main()
