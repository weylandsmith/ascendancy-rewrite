#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-18 PROBE: reconcile the D1 argmax-tie numbers (tie_A 0.7% /
tie_B 20.7%) against the pairwise tie rates from tSYSSCR18_tiecheck.py
(A 8.5% / B 4.6%). Prints the (tieA,tieB) joint distribution and raw score
vectors for the first few singleton-owned non-home stars so the argmax tie
counter can be checked by eye."""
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
    joint = collections.Counter()
    examples = []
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
            by_owner = collections.defaultdict(list)
            for i in valid:
                if sl[i]["owner"] != 255:
                    by_owner[sl[i]["owner"]].append(i)
            others = [i for i in valid if sl[i]["owner"] == 255]
            for o, owned in by_owner.items():
                if a["homes"].get(o) == row["k"] or len(owned) != 1 or not others:
                    continue
                avail = [i for i in valid if sl[i]["owner"] in (o, 255)]
                va = [sl[i]["a"] if i in avail else None for i in range(len(sl))]
                vb = [sl[i]["b"] if i in avail else None for i in range(len(sl))]
                ia, ta = L.argmax(va)
                ib, tb = L.argmax(vb)
                n += 1
                joint[(ta > 1, tb > 1)] += 1
                if len(examples) < 8:
                    examples.append((os.path.basename(p), row["name"],
                                     "avail", avail,
                                     [(i, sl[i]["a"], sl[i]["b"], sl[i]["cnt"])
                                      for i in valid],
                                     f"argA={ia} tieA={ta} argB={ib} tieB={tb}"))
    print("stars", n)
    print("joint (tieA,tieB):", dict(joint))
    for e in examples:
        print(e)
    return 0


if __name__ == "__main__":
    sys.exit(main())
