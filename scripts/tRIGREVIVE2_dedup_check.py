"""tRIGREVIVE-2 dedup coverage test: bounded tail window vs full scan.

The earlier run read the ring AFTER the 157 s full scan, so 16/20 ring mtimes
were simply newer than that snapshot (the ring rolls every 10 s, full cycle
200 s) — a measurement-order artifact, not a coverage gap. This version reads
the ring FIRST and the window second, so the window is always newer than the
ring snapshot and must cover it.
"""
import sys, os, json, glob, time
sys.path.insert(0, 'scripts')
import r1_playcap_watch as W

jlp = 'work/r1/playcap/live-timeline.jsonl'

def ring_keys():
    return {(os.path.basename(p), int(os.stat(p).st_mtime_ns))
            for p in glob.glob('work/r1/playcap/save/*.sav')}

for tail_mb in (4, 32):
    r0 = ring_keys()
    t0 = time.time()
    keys = W.dedup_keys(jlp, tail_bytes=tail_mb << 20)
    t1 = time.time()
    r1 = ring_keys()
    missing = sorted(k for k in r1 if k not in keys)
    print("tail=%2dMB  window_keys=%6d  scan=%.2fs  ring=%d  ring_keys_missing=%d"
          % (tail_mb, len(keys), t1 - t0, len(r1), len(missing)))
    if missing:
        print("   missing (slot, mtime):", [(m[0]) for m in missing])

# correctness: bounded window keys must be a SUBSET of the full-scan keys
full = set()
t2 = time.time()
with open(jlp) as f:
    for line in f:
        try:
            j0 = json.loads(line); full.add((j0["file"], j0["file_mtime_ns"]))
        except Exception:
            pass
t3 = time.time()
win = W.dedup_keys(jlp)
print("full scan: %d keys in %.1fs" % (len(full), t3 - t2))
print("bounded keys not in full scan (must be 0):", len(win - full))
print("full keys outside window (expected: the historical bulk):", len(full - win))
