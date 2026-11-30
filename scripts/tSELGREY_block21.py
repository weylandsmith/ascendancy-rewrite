#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSEL-GREY BLOCK-21 RUNTIME READ (no capture, no debugger).

LAW (tSEL-GREY F9b, docs/re/_wip_tSELGREY.md): inside the planet tile paint
body the SELECTED cell (widget WORD[+0xac] == cellIdx) gets
    0x5cf77( [ds:0x48c33] + 0x1500 )
installed immediately before its blit (0x3c03e..0x3c049 fall-through arm and
0x3c0d1..0x3c110 other arm), while every other cell gets the plain blit
(0x5caac / 0x5cf96 with the ambient table). 0x1500 == 21*0x100, so the
selection override is TRANSLATION TABLE BLOCK 21 of the same per-index
256-entry colour-translation family tPF-3d measured for slots {0,1,7,8,9,10,13}.

Pointer law (CLOSED, docs/re/r1-savestate.md): ds-relative D lives at guest
LINEAR 0x242000 + D; guest linear L at Memory-member offset L + H (H per-run
from the BDA signature). Base self-verifies per save via the
639/479/640/480 + 'DATA' signature at ds:0x48518.

QUESTION: is TABLE[21] a grey/near-neutral collapse, and is it byte-stable
across banked saves the way the ramp slots are (tPF-3d F16: 60/60)?

EXIT 0 = block 21 read; 1 = negative everywhere; 2 harness.
"""
import glob, os, struct, sys, zipfile
from collections import Counter

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
SEL = 21                      # 0x1500 / 0x100
CTRL = (20, 22)               # neighbours: are they distinct tables too?
RAMP = (0, 1, 7, 8, 9, 10, 13)  # tPF-3d F16 controls


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def grey_frac(tab, pal):
    """fraction of mapped outputs whose palette entry is near-neutral
    (max-min channel spread <= 8) — a colour-space test, not a name test."""
    n = 0
    for v in tab:
        r, g, b = pal[v * 3:v * 3 + 3]
        if max(r, g, b) - min(r, g, b) <= 8:
            n += 1
    return n / len(tab)


def main():
    slots = []
    for d in sys.argv[1:]:
        slots += sorted(glob.glob(os.path.join(d, "*.sav")))
    if not slots:
        print("harness-error: no .sav under", sys.argv[1:])
        return 2
    pal = open(os.path.expanduser(
        "extracted/ascend01/data/game.pal"), "rb").read()
    if len(pal) < 768:
        print("harness-error: game.pal short")
        return 2
    idxs = (SEL,) + CTRL + RAMP
    hashes = {i: Counter() for i in idxs}
    ok = 0
    for slot in slots:
        try:
            mem = zipfile.ZipFile(slot).read("Memory")
        except Exception as e:
            print(f"{slot}: unreadable ({e})")
            continue
        hs = bda_h(mem)
        if len(hs) != 1:
            print(f"{slot}: H ambiguous {hs}")
            continue
        H = hs[0]
        dims = struct.unpack_from("<4I", mem, D_BASE + 0x48518 + H)
        tag = mem[D_BASE + 0x48528 + H: D_BASE + 0x48528 + H + 4]
        if tuple(dims) != SIG_DIMS or tag != b"DATA":
            print(f"{slot}: signature MISMATCH dims={dims} tag={tag}")
            continue
        base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
        good = 0
        for i in idxs:
            o = base + i * 0x100 + H
            tab = mem[o:o + 256]
            if len(tab) < 256:
                continue
            hashes[i][tab.hex()] += 1
            good += 1
        print(f"{os.path.basename(slot)} base={base:#x} tables={good}/{len(idxs)}")
        ok += good
    print(f"TABLES_READ {ok} across {len(slots)} saves")
    for i in idxs:
        c = hashes[i]
        if not c:
            print(f"idx {i}: no data")
            continue
        top, n = c.most_common(1)[0]
        tab = bytes.fromhex(top)
        ident = all(tab[k * 2:k * 2 + 2] == bytes([k]).hex() for k in range(256))
        print(f"idx {i}: {len(c)} variants; modal {n}/{sum(c.values())} saves; "
              f"identity={ident}; distinct_out={len(set(tab))}; "
              f"grey_frac={grey_frac(tab, pal):.3f}")
        if i == SEL:
            print(f"  SEL hex: {top}")
            print("  SEL row[0x96]=%d row[0xf2]=%d" % (tab[0x96], tab[0xf2]))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
