#!/usr/bin/env python3
# tSYSSCR9i R1 FIT — does the team-colour block [ds:0x48c33]+0x600 EXPLAIN the
# witness ship-row pixels?
#
# LAW (verified bytes this session, work/ascend_restored.bin):
#   0x14ecc mov eax,[0x48c33]; add eax,0x600; push eax; call 0x5cf77
#   0x5cf77: esi:=arg; edi:=0x8308; ecx:=0x40; rep movsd  -> installs the
#            256-byte table into the STATIC active-map buffer ds:0x8308
#   0x14f00 call 0x5cf96 (the TRANSLATED blit)
#   0x5d1be..0x5d1c1 (inner loop): al := [src]; al := [eax+0x8308]; store
#            => screen := TABLE[source]   (direction verified, not assumed)
# rec33 (race 0, [rec+0x88]=1>0, [rec+0x8c]=[rec+0x98]=0x28 -> 0x14e06 path,
# T17[race0]=19 -> neither 0 nor 0xd -> 0x14ecc) selects BLOCK INDEX 6.
#
# THE TABLE IS READABLE FROM BANKED SAVES (t9i F1 refutes the t9H "runtime
# heap, zero in every save" premise): pointer law ds-relative D at guest
# LINEAR 0x242000+D, H from the BDA signature, base self-verified by the
# 639/479/640/480+'DATA' sig at ds:0x48518 (scripts/tSELGREY_block21.py law).
#
# FIT = per-src-index agreement of observed screen index vs BLOCK6[src] over
# the opaque pixels of smship19 rec3 at the LAW dest, using the t9H geometry
# (scripts/tSYSSCR9h_rowfit.py). PASS >= 0.90 explains R1; else name residual.
import glob, os, struct, sys, zipfile
from collections import Counter, defaultdict
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHOT = sys.argv[1] if len(sys.argv) > 1 else \
    REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png"
SAVD = sys.argv[2] if len(sys.argv) > 2 else \
    REPO + "/work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/save"
D_BASE = 0x242000
SIG = (639, 479, 640, 480)


def read_block(savpath, off):
    """[ds:0x48c33] + off (256 B) from one save slot; None if unverifiable."""
    mem = zipfile.ZipFile(savpath).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        return None, f"H ambiguous {hs}"
    H = hs[0]
    if tuple(struct.unpack_from("<4I", mem, D_BASE + 0x48518 + H)) != SIG:
        return None, "signature mismatch"
    if mem[D_BASE + 0x48528 + H:D_BASE + 0x48528 + H + 4] != b"DATA":
        return None, "tag mismatch"
    base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
    o = base + off + H
    return mem[o:o + 256], f"base={hex(base)}"


def decode(p, k):
    d = open(p, "rb").read()
    magic, count, tsz = struct.unpack_from("<III", d, 0)
    st = [0x10 + tsz] + [struct.unpack_from("<Q", d, 0x10 + 8 * q)[0]
                         for q in range(count - 1)]
    soff = st[k] + (8 if k == 0 else 0x18)
    L, T, R, B = struct.unpack_from("<iiii", d, st[k] + 8)
    W, Hh = R - L + 1, B - T + 1
    img = [[255] * W for _ in range(Hh)]
    i = soff
    for row in range(Hh):
        x = 0
        while True:
            c = d[i]; i += 1
            if c == 0: break
            if c == 1: x += d[i] + 1; i += 1; continue
            if c & 1:
                n = c >> 1
                for _ in range(n):
                    if x < W: img[row][x] = d[i]
                    x += 1; i += 1
            else:
                n = c >> 1; v = d[i]; i += 1
                for _ in range(n):
                    if x < W: img[row][x] = v
                    x += 1
    return W, Hh, img


def main():
    # 1. the table, cross-save stable?
    slots = sorted(glob.glob(os.path.join(SAVD, "*.sav")), key=os.path.getmtime)
    variants = Counter()
    for sp in slots:
        tab, why = read_block(sp, 0x600)
        if tab is None:
            print(f"  {os.path.basename(sp)}: {why}")
            continue
        variants[tab.hex()] += 1
    if not variants:
        print("NEGATIVE: block 6 unreadable in any save")
        return 1
    tabhex, n = variants.most_common(1)[0]
    tab = bytes.fromhex(tabhex)
    print(f"BLOCK6 [ds:0x48c33]+0x600: {len(variants)} variant(s) across "
          f"{sum(variants.values())} saves; modal {n}/{sum(variants.values())}"
          f"; distinct_out={len(set(tab))}")
    print("  head24:", tab[:24].hex())

    # 2. the fit at the law dest
    palraw = open(REPO + "/extracted/ascend01/data/game.pal", "rb").read()
    pal = [tuple((v << 2) | (v >> 4) for v in palraw[3 * i:3 * i + 3])
           for i in range(256)]
    rgb2idx = {}
    for i, c in enumerate(pal):
        rgb2idx.setdefault(c, i)
    im = Image.open(SHOT).convert("RGB")
    px = im.load()
    W, Hh, img = decode(REPO + "/extracted/ascend01/data/smship19.shp", 3)
    DX, DY = 471, 320            # t9H law dest (row idx 2), left/top EXACT
    hits = Counter()
    tot = 0
    exact = 0
    pairs = defaultdict(Counter)
    for y in range(DY, min(480, DY + Hh)):
        row = img[y - DY]
        for x in range(DX, min(640, DX + W)):
            v = row[x - DX]
            if v == 255:
                continue
            gi = rgb2idx.get(px[x, y])
            if gi is None:
                continue
            tot += 1
            pairs[v][gi] += 1
            if gi == tab[v]:
                exact += 1
            hits["mapped"] += 1
    print(f"FIT at law dest ({DX},{DY}) smship19 rec3 {W}x{Hh}: "
          f"classifiable {tot} px, exact BLOCK6[src]==observed {exact} "
          f"= {exact/max(tot,1):.4f}")
    # per-src modal agreement vs the block (occlusion-tolerant)
    agree = 0
    rows = []
    for v in sorted(pairs):
        n = sum(pairs[v].values())
        (g, c), = pairs[v].most_common(1)
        agree += c
        rows.append((v, n, g, c, tab[v]))
    print(f"per-src modal consensus {agree}/{tot} = {agree/max(tot,1):.4f}")
    print(" src  n     modal_dst  agree  BLOCK6[src]  match")
    for v, n, g, c, t in rows:
        print(f" {v:3d} {n:5d}  {g:8d}  {c/n:5.2f}  {t:9d}  "
              f"{'YES' if g == t else 'no'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
