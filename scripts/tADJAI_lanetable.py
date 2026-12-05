#!/usr/bin/env python3
"""tADJ-AI-BUILD: lane-distance table ds:0x45beb identity verification.

LAW UNDER TEST (fn 0x3f758 arm adj 0x3f9cf..0x3fa28, work/r331_disasm.txt):
  v = BYTE[0x45beb + 100*sar16(dword[star(d)+2]) + sar16(dword[[row+7]+2])]
      d = sar16(dword[planet+0xa]) (planet's star index)
  adj = 2*(3-v) if v < 3 else 0
CLAIMS TO MEASURE (ships.md L2 producer chain says the matrix is the BFS
hop-count grid FUN_0002351c fills per scenario => RUNTIME-COMPUTED, so the
port must compute BFS over its own lane graph, NOT dump a static table):
  C1 star index field: sar16(dword at ds 0x13bc7 + 96*d) == d for all d < count
  C2 matrix == BFS hop distance over the lane pool (0x16147 stride 39,
     rec[0]/rec[4] star obj pointers; count u16 ds 0x177D3), 0xFF unreachable,
     lane pairs == 1, diagonal 1 (per FUN_00023e00 diagonal law).
  C3 home-star index: dword[row base 0x12e16 + 0x1ee*r + 7] resolves to a star
     record whose +2 index field is the home star index.
  C4 arm-A item-0 garbage probe: byte ds 0x79344 (research row 255 read
     sar16 byte of [0x79342] in arm A's item-0 filter) across saves.
MEMBER LAW: member = B + 0x82bb0 + X; physical = member - 0x88 (STATE.md).
"""
import os, struct, sys, zipfile, collections
from collections import deque
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_payload.bin")
D = 0x82BB0
DS_MATRIX, DS_COUNT = 0x45BEB, 0x16145
DS_POOL, DS_NLANES = 0x16147, 0x177D3
DS_STARTAB, STRIDE = 0x13BC5, 96
DS_ROWBASE, ROWSTRIDE = 0x12E16, 0x1EE
DS_GARBAGE = 0x79344


def banks():
    pdir = os.path.join(ROOT, "work", "r1", "playcap")
    for d in sorted(os.listdir(pdir)):
        p = os.path.join(pdir, d)
        if os.path.isdir(p) and d.startswith("save-bank"):
            f = os.path.join(p, "41.sav")
            if os.path.exists(f):
                yield f
    # plus a couple of other lineages
    for f in ("work/r1/playcap/save/41.sav",):
        p = os.path.join(ROOT, f)
        if os.path.exists(p):
            yield p


def main():
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)
    total = {"C1": [0, 0], "C2": [0, 0], "C3": [0, 0], "C4": collections.Counter()}
    for path in banks():
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception as e:
            print(f"{path}: unreadable {e}")
            continue
        votes, _ = find_base(mem, anch)
        if not votes:
            print(f"{path}: no base")
            continue
        B = votes.most_common(1)[0][0]
        n = struct.unpack_from("<H", mem, B + D + DS_COUNT)[0]
        if not (0 < n <= 100):
            print(f"{path}: bad star count {n}")
            continue
        mat = mem[B + D + DS_MATRIX: B + D + DS_MATRIX + 100 * 100]
        nl = struct.unpack_from("<H", mem, B + D + DS_NLANES)[0]

        # C1 star index field
        idx_ok = 0
        for d in range(n):
            v = struct.unpack_from("<I", mem, B + D + DS_STARTAB + STRIDE * d + 2)[0]
            if (v >> 16) == d:
                idx_ok += 1
        total["C1"][0] += idx_ok; total["C1"][1] += n

        # lane pool -> adjacency (pointer -> star index via star table base)
        base_ptr = B + D + DS_STARTAB - 0x88  # physical addr of star rec 0
        adj = [set() for _ in range(n)]
        bad_ptrs = 0
        for k in range(min(nl, 148)):
            rec = B + D + DS_POOL + 0x27 * k
            pa = struct.unpack_from("<I", mem, rec)[0]
            pb = struct.unpack_from("<I", mem, rec + 4)[0]
            ia, ib = (pa - base_ptr), (pb - base_ptr)
            if ia % STRIDE or ib % STRIDE:
                bad_ptrs += 1; continue
            ia, ib = ia // STRIDE, ib // STRIDE
            if 0 <= ia < n and 0 <= ib < n:
                adj[ia].add(ib); adj[ib].add(ia)
            else:
                bad_ptrs += 1

        # C2 BFS vs matrix
        ok = tot = 0
        mism = []
        for s in range(n):
            dist = [-1] * n; dist[s] = 0
            q = deque([s])
            while q:
                u = q.popleft()
                for v in adj[u]:
                    if dist[v] < 0:
                        dist[v] = dist[u] + 1; q.append(v)
            for t in range(n):
                mv = mat[s * 100 + t]
                exp = 255 if dist[t] < 0 else dist[t]
                tot += 1
                if mv == exp:
                    ok += 1
                elif len(mism) < 5:
                    mism.append((s, t, mv, exp))
        total["C2"][0] += ok; total["C2"][1] += tot
        diag1 = sum(1 for s in range(n) if mat[s * 100 + s] == 1)

        # C3 home pointers per race row (rows 0..count word at row base -6? use
        # STATE law: row base 0x12e16, +7 = home star ptr; count = STATE+0xd88)
        nrow = struct.unpack_from("<H", mem, B + D + 0x12E10 + 0xD88)[0]
        nrow = min(nrow, 20)
        c3ok = 0
        homes = []
        for r in range(nrow):
            p = struct.unpack_from("<I", mem, B + D + DS_ROWBASE + ROWSTRIDE * r + 7)[0]
            off = p - base_ptr
            if off >= 0 and off % STRIDE == 0 and off // STRIDE < n:
                hi = struct.unpack_from("<I", mem, B + D + DS_STARTAB + STRIDE * (off // STRIDE) + 2)[0] >> 16
                if hi == off // STRIDE:
                    c3ok += 1
                homes.append((r, off // STRIDE, hi))
        total["C3"][0] += c3ok; total["C3"][1] += nrow

        # C4 arm-A item-0 garbage byte
        total["C4"][mem[B + D + DS_GARBAGE]] += 1

        print(f"-- {os.path.basename(os.path.dirname(path))}/{os.path.basename(path)}"
              f" B=0x{B:x} n={n} lanes={nl} bad_ptrs={bad_ptrs}"
              f" BFS-mat {ok}/{tot} diag1={diag1}/{n} C3 {c3ok}/{nrow}"
              f" homes={homes[:8]} mism={mism}")
    print("TOTALS:", dict(total))


if __name__ == "__main__":
    main()
