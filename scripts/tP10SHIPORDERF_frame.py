#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPORDER-F W1 — WHICH FRAME is the state-5 lane-march triple, and
what frame does the ARRIVAL seed (lane+0x08/+0x14) live in? Resolves the
tQ11SHIPARMPORT W4(a) residue from BANKED SAVES ONLY.

Witness bank: work/r1/bank-t261-t1255 — the only banked ring whose 20 slots
contain 5->4 state flips (3 flips; scripts/tP10SHIPORDERF_scan.py census).

ADDRESSING (all banked laws):
 * stored u32 pointer = guest-physical; mem index = value + 0x88 (OQ-011 +
   t298 POINTER-VALUE law).
 * lane record stride 0x27; endpoints lane+0x00/+0x04 = STAR RECORD pointers;
   KEY LAW (tSYS2LANES6 F5, 111/116 endpoints): star NAME read address ==
   endpoint pointer - 0x1c, star record base = name - 0x18, star triple at
   name - 0x14 (r1_star_table S_XYZ). In mem-index space: name @ p+0x6c,
   base @ p+0x54, triple @ p+0x58.
 * cached triple pair lane+0x08 / lane+0x14 = EXACT NEGATIONS (tSYS2-SUN).
 * ship array B+0x82bb0+0x3a095 stride 0x162 (r1_slot); +0x58 state, +0x59
   handle (lane ptr while st5; STAR ptr when st4, tP9SHIPGONE S1), +0x8/+0xc
   march addends (S22 L2), +0x9e/+0xa2/+0xa6 triple.
 * arrival law 0x21f58 tail: st5->4 triple := [lane+0x08] (if edi==[lane])
   else [lane+0x14], + (LCG%200 X, -200.0 Y, LCG%200 Z), quantised g=32
   ties-away => post-quantum delta band x,z in [-16,208], y == -192.
"""
import glob
import math
import os
import re
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

STRIDE_SHIP = 0x162
STRIDE_LANE = 0x27
PAY = open(os.path.join(ROOT, "work/ascend_payload.bin"), "rb").read()
ANCH = S.anchors_cached(ROOT, PAY)
BANK = os.path.join(ROOT, sys.argv[1] if len(sys.argv) > 1
                    else "work/r1/bank-t261-t1255")
SNAME_RE = re.compile(rb"[A-Z][a-z]{2,15}\x00")


def f32(m, o):
    return struct.unpack_from("<f", m, o)[0]


def u32(m, o):
    return struct.unpack_from("<I", m, o)[0]


def load(p):
    mem = zipfile.ZipFile(p).read("Memory")
    B = S.base_of(mem, ANCH)
    return mem, B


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


def star_names(mem):
    """mem-index -> name for plausible star names (stride-96 chain verified
    afterwards by the caller if it cares; here membership tests only)."""
    out = {}
    for m in SNAME_RE.finditer(mem):
        nb = m.start()
        raw = mem[nb:nb + 16].split(b"\x00")[0]
        if 3 <= len(raw) <= 15:
            out[nb] = raw.decode("cp437", "replace")
    return out


def star_from_endpoint(mem, p, names):
    """p = stored endpoint u32. Returns (name, triple) via the key law."""
    name_addr = p + 0x88 - 0x1c
    nm = names.get(name_addr)
    if nm is None:
        return None, None
    return nm, tuple(f32(mem, name_addr - 0x14 + 4 * i) for i in range(3))


def lane_desc(mem, handle, names):
    lo = handle + 0x88
    if lo <= 0x88 or lo + STRIDE_LANE > len(mem):
        return None
    pa, pb = u32(mem, lo + 0x00), u32(mem, lo + 0x04)
    ca = tuple(f32(mem, lo + 8 + 4 * i) for i in range(3))
    cb = tuple(f32(mem, lo + 0x14 + 4 * i) for i in range(3))
    na, sa = star_from_endpoint(mem, pa, names)
    nb, sb = star_from_endpoint(mem, pb, names)
    return dict(pa=pa, pb=pb, na=na, nb=nb, cachedA=ca, cachedB=cb,
                starA=sa, starB=sb, flag=mem[lo + 0x23])


def vsub(a, b):
    return tuple(a[i] - b[i] for i in range(3))


def vlen(a):
    return math.sqrt(sum(v * v for v in a))


def perp(P, A, B):
    d = vsub(B, A)
    L = vlen(d)
    if L < 1e-6:
        return None, None
    u = tuple(c / L for c in d)
    w = vsub(P, A)
    t = sum(w[i] * u[i] for i in range(3))
    return vlen(tuple(w[i] - t * u[i] for i in range(3))), t / L


def main():
    files = sorted(glob.glob(BANK + "/*.sav"), key=os.path.getmtime)
    snaps = []
    names0 = None
    for p in files:
        mem, B = load(p)
        if names0 is None:
            names0 = star_names(mem)
        snaps.append((os.path.basename(p), ship_rows(mem, B), mem))
    print(f"bank {BANK}: {len(snaps)} slots; {len(names0)} name candidates")

    # ---- W1a: state-5 triples vs the two candidate frames ----------------
    print("\n== W1a  state-5 ship triple: perp distance to the CACHED endpoint"
          " segment (lane+0x08/+0x14) vs the STAR-triple segment ==")
    seen = {}
    for fname, sh, mem in snaps:
        for k, v in sh.items():
            if v["state"] != 5:
                continue
            key = (k, round(v["xyz"][0], 3), v["handle"])
            seen.setdefault(key, (fname, k, v))
    perpsA, perpsB = [], []
    rows = 0
    for fname, k, v in sorted(seen.values(), key=lambda t: t[1]):
        ld = lane_desc(snaps[0][2], v["handle"], names0)
        if not ld or ld["starA"] is None or ld["starB"] is None:
            continue
        P = v["xyz"]
        pA, tA = perp(P, ld["cachedA"], ld["cachedB"])
        pB, tB = perp(P, ld["starA"], ld["starB"])
        if pA is None or pB is None:
            continue
        perpsA.append(pA)
        perpsB.append(pB)
        if rows < 16:
            print(f" slot{k:>3} own{v['owner']} P=({P[0]:9.2f},{P[1]:6.1f},"
                  f"{P[2]:9.2f}) step={v['step']:7.3f} {ld['na']}->{ld['nb']} "
                  f"|cA|={vlen(ld['cachedA']):7.1f} |cA-cB|={vlen(vsub(ld['cachedB'],ld['cachedA'])):7.1f}"
                  f" |sA-sB|={vlen(vsub(ld['starB'],ld['starA'])):7.1f}"
                  f" perpCACHED={pA:8.2f} perpSTAR={pB:9.2f} tC={tA:6.3f}")
        rows += 1
    if perpsA:
        perpsA.sort()
        perpsB.sort()
        print(f"\n rows={rows}  perp-to-CACHED-seg: median "
              f"{perpsA[len(perpsA)//2]:.3f} max {perpsA[-1]:.3f}")
        print(f"           perp-to-STAR-seg:     median "
              f"{perpsB[len(perpsB)//2]:.3f} max {perpsB[-1]:.3f}")

    # ---- W1b: 5->4 flip witnesses ----------------------------------------
    print("\n== W1b  5->4 flips: post-flip triple vs arrival-law band ==")
    prev = {}
    nflip = 0
    for fname, sh, mem in snaps:
        names = names0
        for k, v in sh.items():
            pv = prev.get(k)
            if pv and pv["state"] == 5 and v["state"] == 4:
                nflip += 1
                ld = lane_desc(mem, pv["handle"], names)
                P = v["xyz"]
                print(f"\n flip slot{k} own{v['owner']} file {fname}: "
                      f"P5=({pv['xyz'][0]:.2f},{pv['xyz'][1]:.1f},"
                      f"{pv['xyz'][2]:.2f}) -> P4=({P[0]:.2f},{P[1]:.1f},"
                      f"{P[2]:.2f}) march-step={pv['step']}")
                if not ld:
                    print("   lane handle unresolved")
                else:
                    print(f"   lane {ld['na']}<->{ld['nb']} flag={ld['flag']} "
                          f"cachedA={tuple(round(x,1) for x in ld['cachedA'])}"
                          f" cachedB={tuple(round(x,1) for x in ld['cachedB'])}")
                    print(f"   starA ={tuple(round(x,1) for x in ld['starA'])}"
                          f" starB ={tuple(round(x,1) for x in ld['starB'])}")
                    dst = v["handle"]
                    dnm, dtri = star_from_endpoint(mem, dst, names)
                    print(f"   new +0x59 -> star {dnm} triple "
                          f"{tuple(round(x,1) for x in dtri) if dtri else None}")
                    for label, E in (("cachedA", ld["cachedA"]),
                                     ("cachedB", ld["cachedB"]),
                                     ("starA", ld["starA"]),
                                     ("starB", ld["starB"]),
                                     ("dest-star", dtri)):
                        if E is None:
                            continue
                        d = vsub(P, E)
                        band = (-16.5 <= d[0] <= 208.5 and
                                -208.0 <= d[1] <= -176.0 and
                                -16.5 <= d[2] <= 208.5)
                        print(f"   P4 - {label:10s} = ({d[0]:9.2f},{d[1]:9.2f},"
                              f"{d[2]:9.2f}) |d|={vlen(d):8.1f} "
                              f"IN-BAND(x,z[-16,208] y~-192): {band}")
            prev[k] = v
    print(f"\n total flips seen: {nflip}")


if __name__ == "__main__":
    main()
