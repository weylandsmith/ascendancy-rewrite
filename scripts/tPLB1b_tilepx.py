#!/usr/bin/env python3
# tPL-B1b witness helper: parse the app's "home-cb cell C size S surf N" log
# line and print FOUR integers: adjacent-tile px, non-adjacent-tile px.
# tPLB-R2 (2026-11-29): this law had DRIFTED from the app — it carried the
# superseded t418 F2 SHORTHAND (x=110+34c+17r, y=410+17c-34r, which
# transposed the two cursor axes). The CURRENT law is tPL-V1 F1/F3 verbatim,
# identical to rewrite/src/ui/planetview.cpp tileCenter():
#   X = 410 + 34*col - 34*row ; Y = 127 + 17*col + 17*row (anchor top vertex
#   + (0,17); |det| = 1156 exact edge-to-edge tiling). Cell addressing
#   (cum+C walk, B-table offsets) is unchanged. MEASURED affordance check on
#   seed 5 (scripts/_wip_tplb_r2_probe.sh): cell 6 center (410,263) ->
#   "ui planet tile 6 selected", cell 5 center (376,246) -> "tile 5
#   selected", Factory on active-neighbour cell 5 -> "ordered"; the old
#   formula's pixels logged NO hit at all. Never eyeballed. If every
# surface cell is adjacent (tiny grids), prints "ADJ px px NOADJ" with NOADJ
# replaced by -1 -1 (the refuse leg is then vacuous — the witness says so).
import re, sys

B = [[0,0,0,0,4,4,5,0,0,0,0,0,0,0,0],
     [0,0,0,4,3,4,5,6,0,0,0,0,0,0,0],
     [0,0,3,2,3,3,4,5,7,0,0,0,0,0,0],
     [0,2,1,1,2,2,3,4,5,7,0,0,0,0,0],
     [1,0,0,0,1,1,2,3,4,5,7,0,0,0,0]]
C = [[0,0,0,0,2,3,2,0,0,0,0,0,0,0,0],
     [0,0,0,1,3,3,3,1,0,0,0,0,0,0,0],
     [0,0,1,4,4,5,4,4,1,0,0,0,0,0,0],
     [0,2,5,6,6,7,6,6,5,2,0,0,0,0],
     [3,6,7,8,8,9,8,8,7,6,3,0,0,0,0]]

log = open(sys.argv[1]).read()
m = re.search(r"home-cb cell (\d+) size (\d+) surf (\d+)", log)
if not m:
    sys.exit(1)
cb, size, surf = map(int, m.groups())

def rowcol(cell):
    cum = 0
    for r in range(15):
        if cum + C[size][r] > cell:
            return r, cell - cum + B[size][r]
        cum += C[size][r]
    sys.exit(1)

def cellat(r, c):
    if r < 0 or r >= 15 or c < B[size][r] or c >= B[size][r] + C[size][r]:
        return -1
    return sum(C[size][:r]) + c - B[size][r]

def px(r, c):
    # tPL-V1 F1/F3 == planetview.cpp tileCenter (symmetric-offset axis is X;
    # Y = anchor top vertex + 17). The old shorthand transposed the axes.
    return 410 + c * 34 - r * 34, 127 + c * 17 + r * 17

r0, c0 = rowcol(cb)
nbrs = {cellat(r0 + 1, c0), cellat(r0 - 1, c0),
        cellat(r0, c0 - 1), cellat(r0, c0 + 1)}
nbrs = {n for n in nbrs if n >= 0 and n != cb}
if not nbrs:
    sys.exit(1)
adj = sorted(nbrs)[0]
mis = next((x for x in range(surf) if x not in nbrs and x != cb), -1)
ax, ay = px(*rowcol(adj))
if mis < 0:
    print(ax, ay, -1, -1)
else:
    mx, my = px(*rowcol(mis))
    print(ax, ay, mx, my)
