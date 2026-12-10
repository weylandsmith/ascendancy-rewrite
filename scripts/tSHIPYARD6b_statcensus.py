#!/usr/bin/env python3
"""tSHIPYARD-6b: census the design record's stat fields (rec+0x00/04/10/20/18)
and the hull-seed field rec+0x14 across the banked-save corpus, via the
owned-ship table (same anchor method as scripts/tSHIPYARD6_cost.py)."""
import struct, os, re, zipfile, collections

BASE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "work", "r1")
OBJ1 = 0x82bb0
ANCHOR = 0x73E40 + 8
TAB = 0x3a095
STRIDE = 0x162
CNT = 0x43489


def saves():
    out = []
    for dp, _dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            out += [os.path.join(dp, f) for f in sorted(fn) if f.endswith(".sav")]
    return out


def main():
    hullbase = collections.Counter()   # (hull, rec+0x14)
    stats_hist = collections.Counter() # per-field value histogram
    nonzero = collections.Counter()
    n = 0
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR) for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        p0 = B - 0x88
        try:
            cnt = struct.unpack_from("<I", m, B + OBJ1 + CNT)[0] >> 16
        except Exception:
            continue
        for k in range(min(cnt, 0x6B)):
            row = B + OBJ1 + TAB + STRIDE * k
            if row + STRIDE > len(m):
                break
            rec = struct.unpack_from("<I", m, row + 0xA7)[0]
            ptr = rec & 0xFFFFFF
            hull = (rec >> 24) & 0xFF
            if ptr == 0:
                continue
            moff = ptr - p0
            if not (0 < moff and moff + 0x160 < len(m)):
                continue
            try:
                v = struct.unpack_from("<5I", m, moff + 0)  # +0,+4,+8,+c,+10
                v14 = struct.unpack_from("<I", m, moff + 0x14)[0]
                v18 = struct.unpack_from("<I", m, moff + 0x18)[0]
                v20 = struct.unpack_from("<I", m, moff + 0x20)[0]
            except Exception:
                continue
            n += 1
            hullbase[(hull, v14)] += 1
            for name, val in (("w", v[0]), ("s", v[1]), ("d", v[3]), ("sen", v20), ("u", v18)):
                stats_hist[name] += 0  # placeholder
                if val:
                    nonzero[name] += 1
            stats_hist[("vals", v[0], v[1], v[3], v20, v18)] += 1
    print("designs read:", n)
    print("hull-seed (hull, rec+0x14) top:", hullbase.most_common(12))
    print("nonzero counts per field:", dict(nonzero))
    print("distinct (w,s,d,sen,u) tuples:", len([k for k in stats_hist if isinstance(k, tuple)]))
    for k, c in [kv for kv in stats_hist.most_common(15) if isinstance(kv[0], tuple)]:
        print("  ", k, "x", c)


if __name__ == "__main__":
    main()
