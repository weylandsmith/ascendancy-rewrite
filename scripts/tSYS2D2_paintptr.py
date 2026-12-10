#!/usr/bin/env python3
"""tSYS2-DETAIL-2: the four BATCTRL list-painter immediates at file 0x16799/
0x16909/0x16ac9/0x16c26 read 0 in ascend_restored.bin (the restore pass only
rewrote IMAGE-class fixup slots; these four are classed heap/other in
work/fixup_sites.tsv). Recover the TRUE painter-pointer values from banked
save RAM via the pointer law: runtime_linear = P0 + payload_file_offset,
P0 = B - H per-run (OQ-011 CLOSED). Anchor B by locating a fixup-free code
window at its known linear address in the save's Memory member; cross-check
with the restored control site 0x4df80 (0x4d6c4 gizlist painter)."""
import glob, struct, sys, zipfile

ROOT = "/home/hrethric/projects/ascendancy"
ref = open(ROOT + "/work/ascend_payload.bin", "rb").read()  # RAW payload: the
# save's runtime image matches the RAW payload at fixup-free windows (the
# restored bin carries 2080 rewritten slots -> poisons window matching).
SITES = [(0x16799, "arm-1 (mode1) painter imm"),
         (0x16909, "arm-2 (mode2) painter imm"),
         (0x16ac9, "arm-3 (mode3) painter imm"),
         (0x16c28, "arm-4 painter imm"),
         (0x4df80, "CONTROL gizlist painter (restored 0x4d6c4)")]

# anchor windows: 32-byte code windows in obj0 with no fixup sites inside
# (pick windows away from the fixup sites listed in fixup_sites.tsv)
import csv
fixoffs = set()
for r in csv.DictReader(open(ROOT + "/work/fixup_sites.tsv"), delimiter="\t"):
    o = int(r["file_off"], 16)
    for k in range(0, 4):
        fixoffs.add(o + k)

def clean_windows(lo, hi, n=6, w=48):
    out, p = [], lo
    while len(out) < n and p < hi - w:
        if not any(lo <= p + k < hi and (p + k) in fixoffs for k in range(w)):
            out.append(p)
        p += 0x400
    return out

wins = clean_windows(0x14c00, 0x82bb0)

for path in sorted(glob.glob(ROOT + "/work/r1/playcap/save/*.sav")):
    mem = zipfile.ZipFile(path).read("Memory")
    base = None
    for w in wins:
        needle = ref[w:w + 48]
        first = mem.find(needle)
        if first < 0:
            continue
        if mem.find(needle, first + 1) >= 0:
            continue  # ambiguous
        b = first - w
        if base is None:
            base = b
        elif base is not None and b != base:
            base = None
            break
    if base is None:
        print(path, "BASE NOT ANCHORED")
        continue
    P0 = base - 0x1d4000 + 0x14bb0  # runtime_linear = P0 + file_off
    line = []
    for site, note in SITES:
        v = struct.unpack_from("<I", mem, base + (site - 0x14bb0))[0]
        line.append(f"{note}: u32@{hex(site)}={hex(v)} -> target file-off {hex(v - P0)}")
    print(f"{path.rsplit('/',1)[-1]} base(lin@0x14bb0)={hex(base)} P0={hex(P0)}")
    for l in line:
        print("   ", l)
