#!/usr/bin/env python3
"""tSYSSCR-17 pass-2 ANALYSIS (no re-scan): (1) clean-subset stats from
work/tSYSSCR17_land2.json; (2) targeted two-save diffs deciding NULL->owned
(record materialises with owner = discovery artifact) vs 255->owned
(colonisation of an existing unowned record)."""
import json, os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_slot as S, r270_homeplace as HP
from tSYSSCR17_land2 import snapshot

ev = json.load(open("work/tSYSSCR17_land2.json"))
print(f"events {len(ev)}")
clean = [e for e in ev if e["minvac"] >= 0]
print(f"clean (star had valid-vacant orbit in prev save): {len(clean)}")
eq = sum(1 for e in clean if e["orbit"] == e["minvac"])
print(f"  landing == lowest-vacant: {eq}/{len(clean)}")
print("  chosen-orbit hist (clean):", dict(sorted(collections.Counter(e['orbit'] for e in clean).items())))
print("  minvac hist (clean):      ", dict(sorted(collections.Counter(e['minvac'] for e in clean).items())))
dirty = [e for e in ev if e["minvac"] < 0]
print(f"dirty (no valid-vacant orbit in prev save): {len(dirty)}; "
      f"chosen hist {dict(sorted(collections.Counter(e['orbit'] for e in dirty).items()))}")

# (2) two-save diffs: for a few dirty events, dump slot state around the flip
pay = S.load_payload(".")
anch = S.anchors_cached(".", pay)
import glob
picked = collections.Counter()
shown = 0
for e in dirty:
    key = (e["run"], e["star"], e["orbit"])
    if picked[key] >= 1:
        continue
    picked[key] += 1
    paths = sorted(glob.glob(e["run"] + "/save/*.sav") +
                   glob.glob(e["run"] + "/ck/*.sav") +
                   glob.glob(e["run"] + "/*.sav") +
                   glob.glob(e["run"] + "/ring-final/*.sav"))
    snaps = []
    for p in paths:
        s = snapshot(p, anch)
        if "err" not in s:
            snaps.append(s)
    snaps.sort(key=lambda s: s["turn"])
    idx = next((i for i, s in enumerate(snaps) if s["turn"] == e["turn"]), None)
    if idx is None or idx == 0:
        continue
    a, b = snaps[idx - 1], snaps[idx]
    sa, sb = a["occ"].get(e["star"]), b["occ"].get(e["star"])
    print(f"\n{e['run'].split('/')[-1]} star {e['star']} orbit {e['orbit']} "
          f"turn {a['turn']}->{b['turn']}")
    print(f"  prev: in-chain={sa is not None} slots={sa}")
    print(f"  now : slots={sb}")
    shown += 1
    if shown >= 6:
        break
