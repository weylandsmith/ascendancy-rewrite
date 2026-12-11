#!/usr/bin/env python3
"""tSYS2LANES11_distinct2.py — distinct-star-layout census over ALL of work/.

tSYS2LANES11 step (1) gate: bank-* + dbg holds only 2 distinct layouts
(623+20 saves). But the whole tree holds 5824 .sav files (r1ad-*/ck
checkpoint dirs, wp-*/ring-final, t*-run save dirs). load_slots() only reads
run_dir/save/, so 369 dirs failed the first pass; this version reads every
dir's .sav files directly via the same anchor law (find_base -> H).

Hash = sha1 of sorted (x,y,z,class) over the save's star records
(key law: rec = name_addr + H - 0x1c; class rec+0x00, pos f32 rec+0x08..).
"""
import os, sys, glob, struct, hashlib, collections, zipfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import (find_star_names, build_anchors, find_base, PAY)

NSTAR, DS_BASE = 0x16145, 0x242000

pay = open(PAY, "rb").read()
anch = build_anchors(pay)


def layout_of(mem, H):
    DS = DS_BASE + H
    n = struct.unpack_from('<H', mem, NSTAR + DS)[0]
    if not (1 <= n <= 200):
        return None, 'n_out_of_range'
    names = find_star_names(mem, H)
    if len(names) < 10:
        return None, 'few_names'
    lay = []
    for a, nm in names:
        rec = a + H - 0x1c
        cls, x, y, z = struct.unpack_from('<I3f', mem, rec)
        lay.append((round(x, 4), round(y, 4), round(z, 4), cls))
    return hashlib.sha1(repr(sorted(lay)).encode()).hexdigest()[:12], n


def iter_saves():
    """Yield (dir, fname, mem, H) for every .sav under work/, however nested."""
    seen = set()
    for pat in ("work/**/save/*.sav", "work/**/*.sav"):
        for p in sorted(glob.glob(pat, recursive=True)):
            rp = os.path.realpath(p)
            if rp in seen:
                continue
            seen.add(rp)
            try:
                mem = zipfile.ZipFile(p).read("Memory")
            except Exception:
                yield (os.path.dirname(p), os.path.basename(p), None, 'noz')
                continue
            v, _ = find_base(mem, anch)
            if not v:
                yield (os.path.dirname(p), os.path.basename(p), None, 'noanchor')
                continue
            yield (os.path.dirname(p), os.path.basename(p), mem,
                   v.most_common(1)[0][0] - 0x1BF450)


layout_map = collections.defaultdict(list)
n_saves = 0
skips = collections.Counter()
for d, fname, mem, H in iter_saves():
    if mem is None:
        skips[H] += 1
        continue
    try:
        h, n = layout_of(mem, H)
    except Exception:
        skips['read_err'] += 1
        continue
    if h is None:
        skips[n] += 1
        continue
    layout_map[h].append((d, fname, n))
    n_saves += 1

print(f"saves read: {n_saves}  skipped: {dict(skips)}")
print(f"DISTINCT STAR LAYOUTS: {len(layout_map)}")
for h, members in sorted(layout_map.items(), key=lambda kv: -len(kv[1])):
    dirs = collections.Counter(d for d, f, n in members)
    ns = sorted({n for _, _, n in members})
    print(f"  {h}: {len(members):>5} saves, n_stars {ns[:3]}, {len(dirs)} dirs")
    for d in sorted(dirs)[:8]:
        print(f"      {d}")
    if len(dirs) > 8:
        print(f"      ... {len(dirs)-8} more dirs")
