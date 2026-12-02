#!/usr/bin/env python3
"""tSYSSCR-6 hits analyser: msg->arm map + painter attribution.

Reads work/r1/dbg-tSYSSCR6-*/hits.json + census.json; prints per-leg msg set,
ret0 attribution for painter/slot3/emblloop stops, window names, the +0xd4
gate value, draw-list counts.
"""
import glob
import json
import sys

for d in sorted(glob.glob(sys.argv[1] if len(sys.argv) > 1
                          else "work/r1/dbg-tSYSSCR6-*")):
    try:
        hits = json.load(open(d + "/hits.json"))
    except Exception as e:
        print(f"== {d}: no hits ({e})")
        continue
    try:
        cen = json.load(open(d + "/census.json")).get("pty_census", {})
    except Exception:
        cen = {}
    print(f"== {d}  hits={len(hits)}")
    print("   pty census:", cen)
    per = {}
    for h in hits:
        per.setdefault(h.get("leg"), []).append(h)
    for leg, hs in sorted(per.items(), key=lambda kv: str(kv[0])):
        msgs = sorted({h.get("msg_dx") for h in hs if h.get("msg_dx")
                       is not None})
        rets = sorted({h.get("ret0_file_off") for h in hs})
        names = sorted({(h.get("head_eax") or {}).get("name")
                        or (h.get("head_esi") or {}).get("name") or "?"
                        for h in hs})
        print(f"   leg {leg}: n={len(hs)} msgs="
              f"{[hex(m) for m in msgs if m is not None]} ret0={rets} "
              f"win={names}")
        for h in hs[:4]:
            f = h.get("fields") or {}
            print(f"      {h['tag']} {h['wall']} msg={h.get('msg_dx')} "
                  f"ret0={h.get('ret0_file_off')} d4={f.get('+0xd4')} "
                  f"bb={f.get('+0xbb')} c8={f.get('+0xc8')} "
                  f"dlc={h.get('drawlist_count')} cam={h.get('cam16')} "
                  f"err={h.get('dump_error')}")
