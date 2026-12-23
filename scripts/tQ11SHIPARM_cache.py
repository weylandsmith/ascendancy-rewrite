#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-SHIPARM W1 — is ship rec+0x9e (f32 x/y/z) the AUTHORITATIVE field
position, or a projection CACHE the system-view painter writes?

WHY IT MATTERS: tQ11-BODYLIFT W2 measured (docs/re/_wip_tQ11BODYLIFT.md W2)
that the 13 kind-2 (SHIP) paint items of the banked tP9SHIPGONE-20261222-145312
paint dump reproduce their painted screen words EXACTLY (max |dx|=|dy|=1 px,
depth exact, 13/13) from FLOAT[rec+0x9e]/+0xa2/+0xa6 through the pinned field
affine (tSYSZOOM F1-F8, identity permutation, Yw NOT negated). A fit proves the
numbers are USED by the painter; it does not prove who OWNS them. If +0x9e is a
painter cache, the port must keep deriving its own position and only mirror the
cache shape; if it is authoritative world state, the port must READ it.

THREE INDEPENDENT LEGS, all offline (no rig, no new capture):

 LEG S (static, runtime-decoded bytes — the tNOTATION-1 discipline): census
   every instruction in the obj0 code span that WRITES [reg+0x9e] and every one
   that READS it, and report which FUNCTION each site sits in. Decisive half:
   are there any WRITERS inside the system-view paint path (the frame painter
   0x1d85d / item producer 0x1d6bb region, docs/re/_wip_tP9SHIPGONE1.md S5g)?
   A cache must have a writer in the paint path.

 LEG A (cross-yaw, save-side): compare rec+0x9e per ship slot between two
   banked captures whose system-view camera tilt basis (win+0x4e46) DIFFERS —
   the yaw-0 identity basis of tP9SHIPGONE-20261222-145312 vs the yaw-rotated
   basis banked by tQ11NEB2-20261223-013650 (rest_mats in its q11_summary.json:
   [0.848048,0,0.529919 | 0.167575,0.948683,-0.268176 | -0.502726,0.316228,
   0.804529], i.e. yaw ~32 deg over the same tilt). If +0x9e were a projection
   cache, repainting the field at a different yaw would rewrite it; if the
   triples are IDENTICAL across the two yaws it is view-independent.

 LEG D (the 32-lattice): ships.md S68 (quantizer FUN_000533e0, g = 32, 4020
   live rest rows, kinds 1/3/4 zero exceptions) says every COMMITTED galactic
   position is 32-aligned IN WORLD UNITS. A screen-space or view-space cache
   cannot be 32-aligned in world units across every yaw. Census the live
   playcap timeline's per-slot xyz (517k rows) by ship state.

Reading laws used verbatim from the repo (not re-derived here):
  * ship array base = B + 0x82bb0 + 0x3a095, stride 0x162, live count
    u32[B+0x82bb0+0x43489]>>16  (scripts/r1_slot.py SHIP / ship_array_law).
  * B = save Memory image base via the BDA scan (OQ-011 CLOSED pointer law).
  * runtime code bytes must be decoded from the SAVE, never from
    work/ascend_restored.bin (tNOTATION-1).
EXIT 0 always.
"""
import glob
import json
import math
import os
import os.path as op
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
# the system-view paint path region (frame painter 0x1d85d, item producer
# 0x1d6bb, blit arm 0x1a6d8 per docs/re/_wip_tP9SHIPGONE1.md S5g). Give it a
# generous window so a writer cannot hide just outside a function boundary.
PAINT_LO, PAINT_HI = 0x1A000, 0x1F000

CAPTURES = {
    "yaw0-145312": "work/r1/tP9SHIPGONE-20261222-145312",
    "yaw32-013650": "work/r1/tQ11NEB2-20261223-013650",
}


def mem_of(path):
    return zipfile.ZipFile(path).read("Memory")


def leg_s():
    """Writer/reader census for disp +0x9e/+0xa2/+0xa6 over the runtime code."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
    mem = mem_of(fs[-1])
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = []
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for i in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            ins.append(i)
            a = i.address + i.size
        if not got:
            a += 1
    print(f"LEG S: save={os.path.basename(fs[-1])} P0={p0:#x} "
          f"insns={len(ins)} span=[{CODE_LO:#x},{CODE_HI:#x})")

    targets = {0x9E, 0xA2, 0xA6}
    import re
    FPU_READ = {"fld", "fldenv", "fxam"}
    NON_STORE = {"cmp", "test", "scasb", "scasd"} | FPU_READ
    writers, readers = [], []
    for i in ins:
        ops = i.op_str
        m = re.search(r"\[([^,\]]*?)([+-])\s*0x(9e|a2|a6)\]", ops)
        if not m:
            continue
        base = (m.group(1).strip().split()[0] if m.group(1).strip() else "")
        if base == "esp":
            continue                      # stack slot, disp collision
        disp = int(m.group(3), 16)
        if disp not in targets:
            continue
        first = ops.split(",")[0].strip()
        mem_first = "[" in first
        rec = (i.address, i.mnemonic, ops)
        # WRITE iff the MEMORY operand is the destination (first operand) and
        # the mnemonic is not a pure read. A read whose memory operand is the
        # SOURCE ("mov eax, [ecx+0x9e]") is a READ — counted here too, which an
        # earlier version of this census got wrong by skipping it.
        if mem_first and i.mnemonic not in NON_STORE:
            writers.append(rec)
            if i.mnemonic.startswith("f") and i.mnemonic not in ("fst", "fstp",
                                                                 "fist", "fistp"):
                readers.append(rec)       # fsub/fadd/rmw: reads AND writes
        else:
            readers.append(rec)
    print(f"  record writes: {len(writers)}   reads/arithmetic: {len(readers)}")
    in_paint_w = [w for w in writers if PAINT_LO <= w[0] < PAINT_HI]
    in_paint_r = [r for r in readers if PAINT_LO <= r[0] < PAINT_HI]
    print(f"  WRITERS inside the paint region [{PAINT_LO:#x},{PAINT_HI:#x}): "
          f"{len(in_paint_w)}   reads there: {len(in_paint_r)}")
    for w in in_paint_w:
        print(f"    WRITE-IN-PAINT {w[0]:#07x} {w[1]} {w[2]}")
    for r in in_paint_r:
        print(f"    read-in-paint  {r[0]:#07x} {r[1]} {r[2]}")
    print("  all writers (function-region attribution):")
    for a_, mn, ops in sorted(writers):
        where = "PAINT" if PAINT_LO <= a_ < PAINT_HI else "sim/combat"
        print(f"    {a_:#07x} [{where}] {mn:<7} {ops}")
    return writers, readers


def leg_a():
    """rec+0x9e per ship slot, per capture; cross-yaw comparison."""
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    out = {}
    for tag, rel in CAPTURES.items():
        saves = sorted(glob.glob(op.join(ROOT, rel, "save", "*.sav")),
                       key=os.path.getmtime)
        per = {}
        for p in saves:
            mem = mem_of(p)
            B = S.base_of(mem, anch)
            if B is None:
                continue
            d = S.read_slot(p, mem, B)
            base, n = S.ship_array_law(mem, B)
            rows = {}
            for k in range(n):
                r = base + k * S.SHIP["stride"]
                xyz = struct.unpack_from("<3f", mem, r + 0x9e)
                rows[k] = (struct.unpack_from("<I", mem, r + 0x54)[0] >> 16,
                           mem[r + 0x58], xyz)
            per[op.basename(p)] = {"turn": d["turn"], "mtime": os.path.getmtime(p),
                                   "rows": rows}
        out[tag] = per
        turns = sorted({v["turn"] for v in per.values()})
        print(f"LEG A {tag}: {len(per)} saves, turns {turns[:6]}"
              f"{'...' if len(turns) > 6 else ''}")
    # compare at matched turn where possible, else at each capture's own turn
    tags = list(out)
    for i in range(len(tags)):
        for j in range(i + 1, len(tags)):
            A, Bt = out[tags[i]], out[tags[j]]
            ta = max(A.values(), key=lambda v: v["mtime"])
            tb = max(Bt.values(), key=lambda v: v["mtime"])
            same_turn = ta["turn"] == tb["turn"]
            common = sorted(set(ta["rows"]) & set(tb["rows"]))
            ident = diff = 0
            details = []
            for k in common:
                oa, sa, xa = ta["rows"][k]
                ob, sb, xb = tb["rows"][k]
                if oa == 65535 or ob == 65535:
                    continue
                if xa == xb and sa == sb:
                    ident += 1
                else:
                    diff += 1
                    details.append((k, sa, xa, sb, xb))
            print(f"LEG A {tags[i]}(t{ta['turn']},{ta['mtime']:.0f}) vs "
                  f"{tags[j]}(t{tb['turn']},{tb['mtime']:.0f})  "
                  f"same_turn={same_turn}  identical={ident} differing={diff}")
            for d in details[:20]:
                print(f"    slot {d[0]:>2} state {d[1]}->{d[3]}  "
                      f"{[round(v, 3) for v in d[2]]} -> {[round(v, 3) for v in d[4]]}")
    return out


def leg_d():
    """32-lattice census of the live timeline's per-slot xyz by ship state."""
    jlp = op.join(ROOT, "work/r1/playcap/live-timeline.jsonl")
    from collections import Counter, defaultdict
    stats = defaultdict(Counter)          # state -> Counter(aligned/unaligned)
    vals = defaultdict(set)               # slot -> distinct xyz
    rows = 0
    with open(jlp, "r", errors="replace") as f:
        for line in f:
            if '"xyz"' not in line:
                continue
            try:
                j = json.loads(line)
            except Exception:
                continue
            ships = j.get("ships")
            if not ships:
                continue
            rows += 1
            for s in ships:
                if s["owner"] == 65535:
                    continue
                x, y, z = s["xyz"]
                st = s["state"]
                al = all(abs(v - round(v / 32.0) * 32.0) < 1e-4 for v in (x, z))
                stats[st]["aligned" if al else "offgrid"] += 1
                vals[s["slot"]].add((x, y, z))
    print(f"LEG D: timeline rows with ships = {rows}")
    tot_a = tot_o = 0
    for st in sorted(stats):
        a = stats[st]["aligned"]
        o = stats[st]["offgrid"]
        tot_a += a
        tot_o += o
        print(f"  state {st}: x/z 32-aligned {a}  off-grid {o}")
    print(f"  TOTAL aligned {tot_a}  off-grid {tot_o}")
    # how much does a slot's triple actually vary over the run, and is the
    # variation view-coupled? (view changes every repaint; a cache would churn
    # thousands of distinct values per slot)
    distinct = {k: len(v) for k, v in vals.items()}
    print(f"  distinct xyz per slot (max over slots): {max(distinct.values())}, "
          f"median {sorted(distinct.values())[len(distinct)//2]}")
    for k in sorted(distinct)[:8]:
        vv = sorted(vals[k])
        print(f"   slot {k:>2}: {len(vv)} distinct, first {vv[0]} last {vv[-1]}")
    return stats


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "s"
    if "s" in which:
        leg_s()
    if "a" in which:
        leg_a()
    if "d" in which:
        leg_d()
