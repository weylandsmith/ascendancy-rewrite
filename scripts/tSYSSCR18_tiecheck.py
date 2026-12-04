#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSYSSCR-18 SANITY: why does LAW-B (2*rich + class1) tie MORE often than
LAW-A (2*rich)? tSYSSCR18_lawdelta D1 reports tie_A 0.7% vs tie_B 20.7%, which
is the opposite of the naive expectation (B is a finer sum). This probe prints
the actual score distributions + pair-level tie structure on a subset so the
scorer can be trusted before it is ported. Read-only, no port code."""
import collections
import glob
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tSYSSCR18_lawdelta as L
import r1_slot as S

def main():
    pay = S.load_payload(".")
    anch = S.anchors_cached(".", pay)
    runs = collections.defaultdict(list)
    for p in sorted(glob.glob("work/r1/**/*.sav", recursive=True)):
        run = p.split("/save/")[0].split("/ck/")[0].split("/ring-final/")[0]
        runs[run].append(p)
    targets = [(r, ps[-1]) for r, ps in sorted(runs.items())][:120]
    ha = collections.Counter()
    hb = collections.Counter()
    cells = collections.Counter()
    pair = collections.Counter()
    n = 0
    for run, p in targets:
        a = L.analyse(p, anch)
        if a is None:
            continue
        for row in a["rows"]:
            sl = row["slots"]
            valid = [i for i, s in enumerate(sl) if s is not None]
            if len(valid) < 2:
                continue
            n += 1
            for i in valid:
                s = sl[i]
                ha[s["a"]] += 1
                hb[s["b"]] += 1
                cells[s["cnt"]] += 1
            for x in range(len(valid)):
                for y in range(x + 1, len(valid)):
                    sx, sy = sl[valid[x]], sl[valid[y]]
                    pair[("A_tie", sx["a"] == sy["a"])] += 1
                    pair[("B_tie", sx["b"] == sy["b"])] += 1
                    if sx["a"] == sy["a"] and sx["b"] != sy["b"]:
                        pair["A_tie_B_differs"] += 1
                    if sx["b"] == sy["b"] and sx["a"] != sy["a"]:
                        pair["B_tie_A_differs"] += 1
    print(f"stars analysed {n}")
    print("score_A (2*rich) distinct values:", len(ha), "top:", ha.most_common(8))
    print("score_B (2*rich+class1) distinct:", len(hb), "top:", hb.most_common(8))
    print("cells(+0x18) distinct:", len(cells), "top:", cells.most_common(8))
    print("pair counts:", dict(sorted(pair.items(), key=lambda kv: str(kv[0]))))
    tot = pair[("A_tie", True)] + pair[("A_tie", False)]
    print(f"pairwise A tie rate {100.0*pair[('A_tie',True)]/max(1,tot):.1f}%  "
          f"B tie rate {100.0*pair[('B_tie',True)]/max(1,tot):.1f}%")
    return 0

if __name__ == "__main__":
    sys.exit(main())
