#!/usr/bin/env python3
"""tSYSSCR-23 — corpus cross-check for the race-row +0x1aa/+0x1ac WORD triple.

STATIC LAW (disasm, docs/re/_wip_tSYSSCR23.md W1): the reset helper 0x3e648
writes WORD[row+0x1aa]=18, WORD[row+0x1ac]=22, WORD[row+0x1ae]=0; the only
other writer of +0x1b0 in the image is the DIPVALUES hook 0x444e9 (8th
positional DIPVALUES value = SHIP_PATIENCE). The 'dword' readers 0x3fa58/
0x3fb60/0x4047d all sar 16 = read the HIGH half -> fields are WORDs +0x1aa
(=18 const), +0x1ac (=22 const), +0x1b0 (SHIP_PATIENCE from raceNN.dip).

MEASURE per save (all banked lineage dirs, r1ad-/r1deep-/bank-*):
  W1  WORD[row+0x1aa] histogram per owner  (expect {18})
  W2  WORD[row+0x1ac] histogram per owner  (expect {22})
  W3  WORD[row+0x1ae] histogram            (expect {0})
  W4  WORD[row+0x1b0] per owner vs SHIP_PATIENCE from raceNN.dip keyed by
      row+1 specnum (the tSYSSCR-22 hook law)  -> equality rate
  W5  static tables: payload 0x89360 (arm-B item triple 28/29/30 + 26/27 +
      12/13/14/15/37) and 0x45beb distance-table shape sanity
      (aicode.md: starlane distance table stride-25 law (idx*4-idx)<<3*4).
RC=0 always.
"""
import os, os.path as op, struct, sys, re, glob
from collections import Counter, defaultdict

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S

OFF = 0x82bb0
ROW = 0x12e16
pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()

def ship_patience(specnum):
    """8th positional DIPVALUES value of raceNN.dip (N=specnum, 0-based file
    numbering race00..race20? files are race00..race19+? check existence)."""
    p = op.join(ROOT, f"extracted/ascend00/race{specnum:02d}.dip")
    if not op.exists(p):
        return None
    txt = open(p, errors="replace").read()
    m = re.search(r"(?im)^\s*DIPVALUES\s*$", txt)
    if not m:
        return None
    vals = []
    for line in txt[m.end():].splitlines():
        line = line.strip()
        if not line:
            if vals:
                break
            continue
        parts = line.split()
        if len(parts) >= 2 and re.match(r"^-?\d+$", parts[-1]):
            vals.append(int(parts[-1]))
        elif vals:
            break
    return vals  # full positional ladder

def main():
    r1 = op.join(ROOT, "work/r1")
    dirs = []
    for d in sorted(os.listdir(r1)):
        p = op.join(r1, d)
        if not op.isdir(p):
            continue
        if d.startswith(("r1ad-", "r1deep-", "bank-", "bank-play")):
            sub = op.join(p, "save")
            dirs.append(sub if op.isdir(sub) else p)
    anch = S.anchors_cached(".", pay)
    h1aa, h1ac, h1ae = Counter(), Counter(), Counter()
    w4_eq = w4_ne = w4_nofile = 0
    w4_detail = Counter()
    nsaves = nlin = 0
    for d in dirs:
        files = sorted(f for f in os.listdir(d) if f.endswith((".sav", ".SAV")))
        if not files:
            continue
        nlin += 1
        for f in files:
            try:
                import zipfile
                mem = zipfile.ZipFile(op.join(d, f)).read("Memory")
            except Exception:
                continue
            B = S.base_of(mem, anch)
            if B is None:
                continue
            M = B + OFF
            try:
                n = struct.unpack_from("<H", mem, M + 0x12e10 + 0xd88)[0]
            except Exception:
                continue
            n = min(n, 8)
            nsaves += 1
            for r in range(n):
                rr = M + ROW + 0x1ee * r
                if rr + 0x1ee > len(mem):
                    break
                w1aa = struct.unpack_from("<H", mem, rr + 0x1aa)[0]
                w1ac = struct.unpack_from("<H", mem, rr + 0x1ac)[0]
                w1ae = struct.unpack_from("<H", mem, rr + 0x1ae)[0]
                w1b0 = struct.unpack_from("<H", mem, rr + 0x1b0)[0]
                h1aa[w1aa] += 1
                h1ac[w1ac] += 1
                h1ae[w1ae] += 1
                spec = mem[rr + 1]
                ladder = ship_patience(spec)
                if ladder is None or len(ladder) < 8:
                    w4_nofile += 1
                    continue
                if ladder[7] == w1b0:
                    w4_eq += 1
                else:
                    w4_ne += 1
                    w4_detail[(r, spec, ladder[7], w1b0)] += 1
    print(f"lineages={nlin} saves={nsaves}")
    print("W1 WORD[row+0x1aa] histogram:", dict(h1aa))
    print("W2 WORD[row+0x1ac] histogram:", dict(h1ac))
    print("W3 WORD[row+0x1ae] histogram:", dict(h1ae))
    print(f"W4 +0x1b0 == DIPVALUES[7] (SHIP_PATIENCE by row+1): eq={w4_eq} ne={w4_ne} nofile={w4_nofile}")
    for k, c in w4_detail.most_common(12):
        print("   mismatch r/spec/dip/saved:", k, "x", c)
    # W5 static tables
    print("W5 payload 0x89360 first 16 bytes:", pay[0x89360:0x89370].hex(" "))
    # distance table sanity: aicode.md law (idx*4-idx)<<3*4 stride
    tbl = pay[0x45beb:0x45beb + 25 * 25]
    print("W5 0x45beb 25x25 grid row0:", list(tbl[:25]))
    print("W5 0x45beb row1:", list(tbl[25:50]))
    print("W5 0x45beb row24:", list(tbl[600:625]))

if __name__ == "__main__":
    main()
