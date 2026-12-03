#!/usr/bin/env python3
"""tSYSSCR-9K P1 — SHIP-RECORD design/art census across banked saves.

QUESTION (R2): is [rec+0xa7]>>24 (the 'art recidx' the ship row paints,
witness rec33 -> smship19 rec 3) DERIVABLE from save-visible data? ships.md
S18 names it the HULL index (cap table 0x6842 law). If every ship record's
byte3 is a small int consistent with the cap law AND the design pointer
[+0x10] resolves to a design record that CARRIES that hull index, R2 closes
as a READ (art recidx = hull idx stored per-ship in the save).

Ship table law (t9F F49): base = B + 0x82bb0 + 0x3a095, stride 0x162,
bound hi16([0x43489]) clamped, valid = [r+0x54]>>16 < 20 (owner), kind
[r+0x58] (4=ship 5=cargo 3=colony). Anchor B: '\\x1e\\x00Factory' unique hit
(r1_t184_inv_law.py law).

Usage: tSYSSCR9k_census.py [savedir ...]   (default: bank-t1086-preplay)
"""
import collections
import glob
import os
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
ANCHOR = b"\x1e\x00Factory"
OFF = 0x82bb0


def base_of(mem):
    hits = {mo.start() - (OFF + 0x73e40 + 8)
            for mo in __import__("re").finditer(ANCHOR, mem)}
    if len(hits) != 1:
        return None
    return hits.pop()


def census(path):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception as e:
        return None, f"unzip {repr(e)[:50]}"
    B = base_of(mem)
    if B is None:
        return None, "anchor not unique"
    g = lambda X: B + OFF + X
    n = struct.unpack_from("<I", mem, g(0x43489))[0] >> 16
    n = min(n, 0x6b)
    rows = []
    for k in range(n):
        r = g(0x3a095) + k * 0x162
        own = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        if own >= 20:
            continue
        kind = mem[r + 0x58]
        a7 = struct.unpack_from("<I", mem, r + 0xa7)[0]
        f10 = struct.unpack_from("<I", mem, r + 0x10)[0]
        cap = struct.unpack_from("<I", mem, r + 0x15a)[0]
        filled = struct.unpack_from("<I", mem, r + 0x15e)[0]
        star = struct.unpack_from("<I", mem, r + 0x59)[0]
        birth = struct.unpack_from("<I", mem, r + 0x52)[0]
        b31 = mem[r + 0x31 + 3]
        nm = mem[r + 0x34:r + 0x34 + 30].split(b"\x00")[0].decode(
            "latin1", "replace")
        rows.append(dict(k=k, own=own, kind=kind, a7=a7, hull=a7 >> 24,
                         f10=f10, cap=cap, filled=filled, star=star,
                         birth=birth, b31=b31, name=nm))
    return (mem, B, rows), None


def main():
    dirs = sys.argv[1:] or [os.path.join(BASE, "bank-t1086-preplay")]
    hull_hist = collections.Counter()
    kind_hist = collections.Counter()
    design_hist = collections.Counter()
    pairs = collections.Counter()
    cap_pairs = collections.Counter()
    kind4 = 0
    first_shown = set()
    for d in dirs:
        for p in sorted(glob.glob(os.path.join(d, "*.sav"))):
            res, err = census(p)
            if res is None:
                print(f"{p}: SKIP {err}")
                continue
            mem, B, rows = res
            for r in rows:
                kind_hist[r["kind"]] += 1
                if r["kind"] != 4:
                    continue
                kind4 += 1
                hull_hist[r["hull"]] += 1
                design_hist[r["f10"]] += 1
                pairs[(r["f10"], r["hull"])] += 1
                cap_pairs[(r["hull"], r["cap"])] += 1
                key = (r["f10"], r["hull"], r["name"])
                if key not in first_shown and len(first_shown) < 40:
                    first_shown.add(key)
                    print(f"  ship rec{r['k']:3d} own={r['own']} "
                          f"f10={r['f10']:#x} a7={r['a7']:#x} hull={r['hull']} "
                          f"cap={r['cap']} filled={r['filled']} b31={r['b31']} "
                          f"star={r['star']:#x} birth={r['birth']} "
                          f"name={r['name']!r}  [{os.path.basename(d)}/"
                          f"{os.path.basename(p)}]")
    print(f"kind_hist={dict(kind_hist)} kind4_rows={kind4}")
    print(f"hull_hist={dict(sorted(hull_hist.items()))}")
    print(f"design_f10_hist={dict(sorted(design_hist.items()))}")
    print("design->hull pairs:")
    for (f, h), c in sorted(pairs.items()):
        print(f"  f10={f:#09x} hull={h} x{c}")
    print("hull->cap pairs:")
    for (h, c), c2 in sorted(cap_pairs.items()):
        print(f"  hull={h} cap={c} x{c2}")


if __name__ == "__main__":
    main()
