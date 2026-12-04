#!/usr/bin/env python3
"""tSYSSCR-19 — race-row BASE arbitration + tpld1 join re-key audit.

QUESTION (spawned by tSYSSCR-18): is the race-row base 0x12e10 (tpld1 scripts)
or 0x12e16 (aicode.md 8.2 / diplomacy.md:667 / r270), and is the vendor's
home-table index byte [STATE+0x1ee*r + 7] (0x23aeb `mov dl,[eax+0x7]`,
scenario-init fn 0x238e8, callers pass eax=0x12e10 immediate) the ABILITY byte
(row+0x01 at base 0x12e16) or a DIFFERENT byte (row+7 at base 0x12e10)?

MEASURED PER SAVE (banked corpus, earliest turn>=1 save per lineage):
  J1 byte[STATE+7] (the vendor index byte, STATE=0x12e10 base) vs
     byte[row0x16+1] vs byte[row0x16+7] vs dword[row0x16+0x19a]>>24 vs
     byte[row0x16+0x19d]  -> which address holds the ability/species byte.
  J2 home pointer: dword[STATE+0xd] (tpld1's row[0x0d]) vs
     dword[0x12e1d + 0x1ee*r] (r270 law) — which joins to a star record base
     (star table 0x13bc5 stride 0x60).
  J3 HOME TABLE JOIN: home planet size idx == T1[k] and terrain row == T2[k]
     for k = byte[STATE+7] (vendor law per 0x23ae7) — the 85/85 re-run.
  J4 OWNER->SPEC ORDER: measured map owner r -> spec byte vs the PORT's
     specOf assumption (specOf[0]=player spec, owners 1.. = other specs in
     ascending specnum order). campaign.cpp:206-211.
T1 = payload 0x88f90 21 u32 (home size idx), T2 = payload 0x88fe4 (terrain row)
— tPL-D1 tables, keys measured here.
RC=0 always; prints per-lineage map + aggregate tallies.
"""
import os, os.path as op, struct, sys, zipfile
from collections import defaultdict, Counter

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S
from tpld1_homecap_census import planets

OFF = 0x82bb0
STATE = 0x12e10          # state base (turn u32 @+0, count word @+0xd88, T @+0x3333)
ROW = 0x12e16            # documented race-row base (aicode.md 8.2)
STAR = 0x13bc5           # star table base, stride 0x60
pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()
T1 = struct.unpack_from("<21I", pay, 0x88f90)
T2 = struct.unpack_from("<21I", pay, 0x88fe4)
CELLS = [7, 11, 23, 45, 73]


def analyse(path):
    mem = zipfile.ZipFile(path).read("Memory")
    anch = S.anchors_cached(".", pay)
    B = S.base_of(mem, anch)
    if B is None:
        return None
    M = B + OFF
    turn = struct.unpack_from("<I", mem, M + STATE)[0]
    n = struct.unpack_from("<H", mem, M + STATE + 0xd88)[0]
    n = min(n, 8)
    P = planets(mem)
    TEMPLATE = {"Xerxes I", "Stavern I", "Hannibal III", "Gasball V",
                "Burphee III", "Hurble I", "Vishnu IV"}
    by_owner = defaultdict(list)
    for p in P.values():
        if p["owner"] != 0xFF:
            by_owner[p["owner"]].append(p)
    template = any(p["name"] in TEMPLATE for v in by_owner.values() for p in v)
    rows = []
    for r in range(n):
        srow = M + STATE + 0x1ee * r
        rr = M + ROW + 0x1ee * r
        if rr + 0x1ee > len(mem):
            break
        b_s7 = mem[srow + 7]                       # vendor index byte (0x23aeb)
        b_r1 = mem[rr + 1]                         # row+0x01 at 0x12e16
        b_r7 = mem[rr + 7]                         # row+0x07 at 0x12e16
        d19a = struct.unpack_from("<I", mem, rr + 0x19a)[0] >> 24
        b19d = mem[rr + 0x19d]
        ptr_state = struct.unpack_from("<I", mem, srow + 0x0d)[0]   # tpld1 row[0x0d]
        ptr_r270 = struct.unpack_from("<I", mem, M + 0x12e1d + 0x1ee * r)[0]
        rows.append(dict(r=r, b_s7=b_s7, b_r1=b_r1, b_r7=b_r7,
                         d19a=d19a, b19d=b19d,
                         ptr_state=ptr_state, ptr_r270=ptr_r270))
    return turn, n, rows, by_owner, mem, template


def star_join(ptr):
    # NOT A VALID CHECK IN THIS ADDRESS SPACE (home ptr is a guest-LINEAR
    # pointer, r270 joins it via the name grid anchor; r270 already validated
    # 20/20). Kept as a sanity histogram only: ptr in plausible linear range.
    return 0x100000 <= ptr < 0x4000000


def main():
    r1 = op.join(ROOT, "work/r1")
    dirs = []
    for d in sorted(os.listdir(r1)):
        if not (d.startswith(("r1ad-", "r1deep-")) and op.isdir(op.join(r1, d))):
            continue
        sub = op.join(r1, d, "save")
        dirs.append(sub if op.isdir(sub) else op.join(r1, d))
    t = dict(s7_eq_r1=0, s7_ne_r1=0, r1_eq_19d=0, r1_ne_19d=0,
             r7_eq_19d=0, ptr_state_join=0, ptr_state_total=0,
             ptr_r270_join=0, ptr_r270_total=0,
             T1_hit=0, T1_miss=0, T2_hit=0, T2_miss=0,
             port_order_ok=0, port_order_bad=0)
    miss_detail = []
    t2_detail = []
    order_detail = []
    nlin = 0
    for d in dirs:
        files = sorted(f for f in os.listdir(d) if f.endswith((".sav", ".SAV")))
        if not files:
            continue
        res = None
        for f in files[:6]:
            try:
                res = analyse(op.join(d, f))
            except Exception:
                res = None
            if res and res[0] >= 1:
                files = [f]
                break
        if not res:
            continue
        turn, n, rows, by_owner, mem_full, template = res
        nlin += 1
        # player spec = ds:0x7458e byte
        pspec = mem_ps = None
        try:
            mem_full = zipfile.ZipFile(op.join(d, files[0])).read("Memory")
            Bf = S.base_of(mem_full, S.anchors_cached(".", pay))
            if Bf is not None:
                pspec = mem_full[Bf + OFF + 0x7458e]
        except Exception:
            pass
        specs = [r_["b_s7"] for r_ in rows]
        # port expectation: owners 1.. = ascending specnums excluding player
        exp = {}
        if pspec is not None and pspec < 21:
            exp[0] = pspec
            others = [sp for sp in sorted(set(range(21)) - {pspec})]
            o = 1
            for sp in others:
                if o >= len(specs):
                    break
                exp[o] = sp
                o += 1
        ok = all(exp.get(r_["r"]) == r_["b_s7"] for r_ in rows
                 if r_["b_s7"] < 21 and exp.get(r_["r"]) is not None)
        if any(r_["b_s7"] >= 21 for r_ in rows):
            ok = None  # absent-row byte not a spec; only judge fully-populated maps
        print(f"{op.basename(op.dirname(d))}/{op.basename(files[0])} t={turn:5d} "
              f"pspec={pspec} specs={specs}")
        if ok is True:
            t["port_order_ok"] += 1
        elif ok is False:
            t["port_order_bad"] += 1
            order_detail.append((op.basename(d), turn, specs,
                                 [exp.get(r_["r"]) for r_ in rows]))
        for r_ in rows:
            if r_["b_s7"] == r_["b_r1"]:
                t["s7_eq_r1"] += 1
            else:
                t["s7_ne_r1"] += 1
            if r_["b_r1"] == r_["b19d"] == r_["d19a"]:
                t["r1_eq_19d"] += 1
            else:
                t["r1_ne_19d"] += 1
                print(f"  R1-EXC {op.basename(op.dirname(d))}/{op.basename(files[0])} "
                      f"t={turn} row{r_['r']} b_s7={r_['b_s7']} b_r1={r_['b_r1']} "
                      f"d19a={r_['d19a']} b19d={r_['b19d']}")
            if r_["b_r7"] == r_["b19d"]:
                t["r7_eq_19d"] += 1
            if r_["ptr_state"]:
                t["ptr_state_total"] += 1
                t["ptr_state_join"] += star_join(r_["ptr_state"])
            if r_["ptr_r270"]:
                t["ptr_r270_total"] += 1
                t["ptr_r270_join"] += star_join(r_["ptr_r270"])
            # J3 home table join keyed by the VENDOR index byte b_s7
            pv = by_owner.get(r_["r"], [])
            if len(pv) == 1 and r_["b_s7"] < 21 and not template:
                p = pv[0]
                ci = CELLS.index(p["cells"]) if p["cells"] in CELLS else -1
                terr = struct.unpack_from("<H", mem_full, p["base"] + 0x16)[0]
                if ci >= 0:
                    if ci == T1[r_["b_s7"]]:
                        t["T1_hit"] += 1
                    else:
                        t["T1_miss"] += 1
                        miss_detail.append((op.basename(d), turn, r_["r"],
                                            r_["b_s7"], p["cells"], T1[r_["b_s7"]]))
                    if terr == T2[r_["b_s7"]]:
                        t["T2_hit"] += 1
                    else:
                        t["T2_miss"] += 1
                        t2_detail.append((op.basename(d), turn, r_["r"],
                                          r_["b_s7"], terr, T2[r_["b_s7"]]))
    print(f"\nlineages={nlin}")
    for k, v in t.items():
        print(f"  {k:16s} {v}")
    if miss_detail:
        print("T1 misses (lineage,turn,owner,key,cells,T1[key]):")
        for m in miss_detail[:20]:
            print("   ", m)
    if t2_detail:
        print("T2 misses (lineage,turn,owner,key,terr_at_+0x16,T2[key]):")
        for m in t2_detail[:30]:
            print("   ", m)
    if order_detail:
        print("port-order mismatches (lineage,turn,vendor_specs,port_expect):")
        for m in order_detail[:20]:
            print("   ", m)


if __name__ == "__main__":
    main()
