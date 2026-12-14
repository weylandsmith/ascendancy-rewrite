#!/usr/bin/env python3
"""tSTYLEBLOCK F5 — read the RUNTIME bytes of the readout's style-copy
instruction and follow the loader's fixup to the real style block.

Law (docs/re/r1-savestate.md, OQ-011 CLOSED): the payload image loads verbatim
at guest-physical P0 = B - 136, guest linear == guest physical, and the Memory
member of a dosbox-x save maps physical memory 1:1 (B = member offset of the
payload start, found by unanimous high-entropy anchor vote -- r1_sav_scan).

Therefore: the instruction at payload file offset F lives at member offset
B + F.  If the loader fixes up the immediate at file 0x4eb47 (`mov esi,0x6978`),
the runtime dword there is the relocated address A of the style block, and the
block's bytes are at member offset A.

Usage: tSTYLEBLOCK_fixup.py SAVE.SAV [--site 0x4eb47] [--imm-off 1]
Exit 0 = fixup value found and != static 0x6978 (fixup hypothesis CONFIRMED).
     1 = ran, negative (immediate unchanged / base not found).
"""
import argparse
import struct
import sys
import zipfile

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from r1_sav_scan import build_anchors  # noqa: E402

PAY = "/home/hrethric/projects/ascendancy/work/ascend_restored.bin"


def find_base(mem, anch):
    """Unanimous-vote base finder (same voting rule as r1_sav_scan)."""
    from collections import Counter
    votes = Counter()
    for p, w in anch:
        hits, start = [], 0
        while True:
            o = mem.find(w, start)
            if o < 0:
                break
            hits.append(o)
            start = o + 1
            if len(hits) > 5:
                break
        if len(hits) == 1:
            votes[hits[0] - p] += 1
    if not votes:
        return None, 0
    base, n = votes.most_common(1)[0]
    return base, n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("save")
    ap.add_argument("--site", type=lambda s: int(s, 0), default=0x4eb47)
    ap.add_argument("--imm-off", type=int, default=0)
    ap.add_argument("--min-votes", type=int, default=5)
    args = ap.parse_args()

    pay = open(PAY, "rb").read()
    with zipfile.ZipFile(args.save) as z:
        name = [n for n in z.namelist() if "mem" in n.lower()][0]
        mem = z.read(name)
    print(f"save={args.save} member={name} size={len(mem)}")

    anch = build_anchors(pay)
    B, n = find_base(mem, anch)
    if B is None or n < args.min_votes:
        print(f"BASE NOT FOUND (top vote {n} < {args.min_votes})")
        return 1
    P0 = B - 136
    print(f"B=0x{B:x} votes={n} P0=0x{P0:x}")

    static = struct.unpack_from("<I", pay, args.site + args.imm_off)[0]
    runtime = struct.unpack_from("<I", mem, B + args.site + args.imm_off)[0]
    code = mem[B + args.site - 1: B + args.site + 6]
    print(f"site 0x{args.site:x} static imm=0x{static:08x} "
          f"runtime imm=0x{runtime:08x}  code bytes={code.hex()}")
    if runtime == static:
        print("VERDICT: immediate UNCHANGED at runtime -> not a fixup site")
        return 1
    print("VERDICT: FIXUP CONFIRMED (immediate rewritten by the loader)")
    if runtime >= len(mem):
        print(f"fixed-up addr 0x{runtime:x} beyond memory image")
        return 1
    blk = mem[runtime:runtime + 64]
    print(f"BLOCK @ guest-linear 0x{runtime:x} (64 bytes):")
    print("  " + blk[:32].hex())
    print("  " + blk[32:64].hex())
    print("  dwords: " + " ".join(f"0x{v:08x}" for v in
                                  struct.unpack_from("<8I", blk, 0)))
    # does the static file image at that payload offset match the runtime block?
    foff = runtime - P0
    if 0 <= foff < len(pay):
        fblk = pay[foff:foff + 64]
        print(f"payload file offset for that addr: 0x{foff:x}")
        print(f"  file bytes match runtime: {fblk[:32] == blk[:32]}")
        print("  " + fblk[:32].hex())
    return 0


if __name__ == "__main__":
    sys.exit(main())
