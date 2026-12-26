#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-F W2 — the lane endpoint KEY + the two frames, measured on
bank-t261-t1255's flip witnesses.

W1b already landed (this session): flip slot6 own1 52.sav P5=(191.33,1,-1312)
-> P4=(-1408,1536,-224); lane cachedA=(-1200,1557.4,-1326.8) cachedB=-cachedA;
P4-cachedA = (-208, -21.4, +1102.8). Star names did NOT resolve with the
tSYS2LANES6 key (p-0x1c) on THIS bank, so W2 measures the key empirically
(delta histogram endpoint-pointer -> nearest star name, the
scripts/tSYS2LANES6_key.py method) and then answers:
  W2a  the lane direction vs the cached pair direction (same line?);
  W2b  the st5 march triple expressed in the CACHED frame (is the march
       segment the cached segment? perp distance + t fraction);
  W2c  the flip witness P4 vs cachedA band AND vs the dest-star frame;
  W2d  are the arrival seeds of ALL st4 ships in the bank inside the
       cachedA/cachedB +- jitter band of their CURRENT lane (stale-lane
       caveat noted).
"""
import glob
import math
import os
import re
import struct
import sys
import zipfile
import collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

STRIDE_SHIP = 0x162
STRIDE_LANE = 0x27
PAY = open(os.path.join(ROOT, "work/ascend_payload.bin"), "rb").read()
ANCH = S.anchors_cached(ROOT, PAY)
BANK = os.path.join(ROOT, "work/r1/bank-t261-t1255")
SNAME_RE = re.compile(rb"[A-Z][a-z]{2,15}\x00")


def f32(m, o):
    return struct.unpack_from("<f", m, o)[0]


def u32(m, o):
    return struct.unpack_from("<I", m, o)[0]


def ship_rows(mem, B):
    base, n = S.ship_array_law(mem, B)
    out = {}
    for k in range(n):
        r = base + k * STRIDE_SHIP
        if r + STRIDE_SHIP > len(mem):
            break
        owner = u32(mem, r + 0x54) >> 16
        if owner == 0xFFFF:
            continue
        out[k] = dict(state=mem[r + 0x58], owner=owner,
                      xyz=(f32(mem, r + 0x9e), f32(mem, r + 0xa2),
                           f32(mem, r + 0xa6)),
                      step=float(u32(mem, r + 8) + u32(mem, r + 0xc)),
                      handle=u32(mem, r + 0x59))
    return out


def main():
    files = sorted(glob.glob(BANK + "/*.sav"), key=os.path.getmtime)
    mem = None
    snaps = []
    for p in files:
        m = zipfile.ZipFile(p).read("Memory")
        B = S.base_of(m, ANCH)
        if mem is None:
            mem = m
        snaps.append((os.path.basename(p), ship_rows(m, B), m))

    names = {}
    for mm in SNAME_RE.finditer(mem):
        nb = mm.start()
        raw = mem[nb:nb + 16].split(b"\x00")[0]
        if 3 <= len(raw) <= 15:
            names[nb] = raw.decode("cp437", "replace")

    # W2a: endpoint key law on this bank. Collect lane handles from st5 ships.
    handles = sorted({v["handle"] for _, sh, _ in snaps for v in sh.values()
                      if v["state"] == 5 and v["handle"]})
    handles += sorted({v["handle"] for _, sh, _ in snaps for v in sh.values()
                       if v["state"] == 4 and v["handle"]})
    print(f"distinct handles seen: {len(handles)}")
    hist = collections.Counter()
    for h in handles:
        lo = h + 0x88
        if lo <= 0x88 or lo + STRIDE_LANE > len(mem):
            continue
        for off in (0x00, 0x04):
            p = u32(mem, lo + off)
            if not (0 < p + 0x88 < len(mem)):
                continue
            d, nm = min(((p + 0x88 - q, names[q]) for q in names
                         if abs(p + 0x88 - q) < 0x300), key=lambda t: abs(t[0]),
                        default=(None, None))
            if d is not None:
                hist[d] += 1
    print("endpoint(mem-idx) - nearest-name delta histogram (top 8):")
    for d, c in hist.most_common(8):
        print(f"  {d:+#x} x{c}")

    if not hist:
        print("NO name resolves near any endpoint — dumping endpoint words")
        for h in handles[:6]:
            lo = h + 0x88
            print(f" lane {h:#x}: A={u32(mem,lo):#x} B={u32(mem,lo+4):#x} "
                  f"cachedA={tuple(round(f32(mem,lo+8+4*i),1) for i in range(3))}")
        return
    MODE = hist.most_common(1)[0][0]
    print(f"MODE key delta = {MODE:+#x} covers {hist[MODE]}/{sum(hist.values())}")

    def star_of(p):
        key = p + 0x88 - MODE
        nm = names.get(key)
        if nm is None:
            return None, None
        return nm, tuple(f32(mem, key - 0x14 + 4 * i) for i in range(3))

    def lane(h):
        lo = h + 0x88
        if lo <= 0x88 or lo + STRIDE_LANE > len(mem):
            return None
        ca = tuple(f32(mem, lo + 8 + 4 * i) for i in range(3))
        cb = tuple(f32(mem, lo + 0x14 + 4 * i) for i in range(3))
        na, sa = star_of(u32(mem, lo))
        nb, sb = star_of(u32(mem, lo + 4))
        return dict(na=na, nb=nb, cA=ca, cB=cb, sA=sa, sB=sb,
                    flag=mem[lo + 0x23])

    def vsub(a, b):
        return tuple(a[i] - b[i] for i in range(3))

    def vlen(a):
        return math.sqrt(sum(v * v for v in a))

    def perp(P, A, B):
        d = vsub(B, A)
        L = vlen(d)
        if L < 1e-6:
            return None, None, L
        u = tuple(c / L for c in d)
        w = vsub(P, A)
        t = sum(w[i] * u[i] for i in range(3))
        return vlen(tuple(w[i] - t * u[i] for i in range(3))), t / L, L

    # W2a/W2b: every st5 row: perp to cached segment vs star segment
    print("\n== st5 rows: lane geometry ==")
    seen = set()
    rows = 0
    pC, pS = [], []
    for fname, sh, _ in snaps:
        for k, v in sh.items():
            if v["state"] != 5:
                continue
            key = (k, round(v["xyz"][0], 3))
            if key in seen:
                continue
            seen.add(key)
            ld = lane(v["handle"])
            if not ld or ld["cA"] is None or ld["sA"] is None:
                continue
            P = v["xyz"]
            pc, tc, Lc = perp(P, ld["cA"], ld["cB"])
            ps, ts, Ls = perp(P, ld["sA"], ld["sB"])
            pC.append(pc)
            pS.append(ps)
            if rows < 20:
                print(f" s{k:>3} own{v['owner']} P=({P[0]:8.2f},{P[1]:6.1f},"
                      f"{P[2]:8.2f}) st={v['step']:6.2f} {ld['na']}->{ld['nb']} "
                      f"|cA|={vlen(ld['cA']):7.1f} |cA-cB|={Lc:7.1f} "
                      f"|sA-sB|={Ls:7.1f} perpC={pc:8.2f} perpS={ps:9.2f} "
                      f"tC={tc:6.3f}")
            rows += 1
    if pC:
        pC.sort(), pS.sort()
        print(f" rows={rows} perpCACHED median {pC[len(pC)//2]:.3f} max "
              f"{pC[-1]:.3f} | perpSTAR median {pS[len(pS)//2]:.2f} max "
              f"{pS[-1]:.2f}")

    # W2c: flips with resolved stars
    print("\n== flips 5->4 with resolved endpoints ==")
    prev = {}
    for fname, sh, m in snaps:
        for k, v in sh.items():
            pv = prev.get(k)
            if pv and pv["state"] == 5 and v["state"] == 4:
                ld = lane(pv["handle"])
                P = v["xyz"]
                dst_nm, dst_tri = star_of(v["handle"])
                print(f"\n flip slot{k} own{v['owner']} {fname} "
                      f"P5=({pv['xyz'][0]:.2f},{pv['xyz'][1]:.1f},"
                      f"{pv['xyz'][2]:.2f}) -> P4=({P[0]:.2f},{P[1]:.1f},"
                      f"{P[2]:.2f}) step={pv['step']}")
                if ld:
                    print(f"  lane {ld['na']}<->{ld['nb']} flag={ld['flag']} "
                          f"cA={tuple(round(x,1) for x in ld['cA'])} "
                          f"sA={tuple(round(x,1) for x in ld['sA'])} "
                          f"sB={tuple(round(x,1) for x in ld['sB'])}")
                    for label, E in (("cA", ld["cA"]), ("cB", ld["cB"]),
                                     ("sA", ld["sA"]), ("sB", ld["sB"]),
                                     ("dest-star", dst_tri)):
                        if E is None:
                            continue
                        d = vsub(P, E)
                        print(f"  P4-{label:9s}=({d[0]:9.2f},{d[1]:9.2f},"
                              f"{d[2]:9.2f}) |d|={vlen(d):8.1f}")
                else:
                    print("  lane unresolved")
            prev[k] = v

    # W2d: all st4 ships vs their CURRENT handle's cached endpoints
    print("\n== st4 rows vs current handle (stale-lane caveat) ==")
    seen2 = set()
    n4 = 0
    for fname, sh, _ in snaps:
        for k, v in sh.items():
            if v["state"] != 4:
                continue
            key = (k, round(v["xyz"][0], 3))
            if key in seen2:
                continue
            seen2.add(key)
            ld = lane(v["handle"])
            if not ld:
                continue
            P = v["xyz"]
            n4 += 1
            if n4 <= 16:
                print(f" s{k:>3} own{v['owner']} P=({P[0]:9.1f},{P[1]:8.1f},"
                      f"{P[2]:9.1f}) handle-star={ld['nb']} "
                      f"cA={tuple(round(x,1) for x in ld['cA'])} "
                      f"cB={tuple(round(x,1) for x in ld['cB'])}")
    print(f" total st4 distinct rows: {n4}")


if __name__ == "__main__":
    main()
