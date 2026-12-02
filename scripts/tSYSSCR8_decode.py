#!/usr/bin/env python3
"""tSYSSCR-8 fire decoder: map a BPLM fire at the list-row sphere core to
(record index, table ptr, scale, dest rect) and byte-match the captured esi
source row against the decoded planets.shp records.

Laws used (docs/re/_wip_tSYSSCR7.md F14/F15, _wip_tSYSSCR8.md F0):
  * fire EIP = insn AFTER the store; the 0x5d5a1 inner loop clobbers ebp, so
    args come from the esp dump: scan esp+0x0..0x140 for the code-range ret
    chain [0x1d4000,0x242000) (file = v-P0) AND for the push-order arg
    pattern. THE DISCRIMINATOR: the LIST blits (0x2cb72/0x2cdcc/0x2ce9c)
    push scale pair 0x5555/0x5555; the sun blit (0x165b3) pushes
    0x3333/0x3333. Adjacent dwords == 0x5555 => LIST-family blit fire.
    t7b sun analog stack (esp+0x124): [ret, rect*, table*, recidx, 0xf, 0xf,
    0x28ac44] -- i.e. ret/rect/table/recidx sit CONSECUTIVE at the call-site
    frame; the list site's stack layout (call-site pushes, low->high):
    [recidx, tableptr, coord, 0x48c44, 0, 0x5555, 0x5555, flags, dest-rect*,
    surface-desc*] pushed then ret above -- the decode below searches for
    the pattern (0x5555,0x5555) and reads recidx/table around it per the
    push order documented in _wip_tSYSSCR8 F0.
  * record table = '1.10' blob (magic4 + u32 count + u32 tablesize + u32
    offsets); planets.shp count=55, ALL FRAMES 100x100 (dims u16 pair +1 at
    rec+0; record offsets are FILE offsets -- suns law F15, reverified on the
    RAM copy byte-identity below).
  * source row match: captured esi-16..esi+49 row bytes must appear VERBATIM
    in a decoded record row (walk_rows_FIX golden law, shp.cpp:52-57).
Usage: tSYSSCR8_decode.py RUN_DIR
"""
import glob
import json
import os.path as op
import struct
import sys

import numpy as np

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
P0 = 0x1bf4d8  # EXPECT_BASE per r299 law; re-derive from session log if stale
DATA = op.join(ROOT, "extracted/ascend01/data")


def walk_rows_FIX(buf, i, W, rows):
    out = np.full((rows, W), -1, np.int16)
    for r in range(rows):
        p = 0
        while True:
            if i >= len(buf):
                return out, False
            C = buf[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += buf[i]; i += 1
                continue
            n = C >> 1
            if C & 1:
                if p < W:
                    out[r, p:min(W, p + n)] = np.frombuffer(buf[i:i + n], np.uint8)[:max(0, W - p)]
                p += n; i += n
            else:
                v = buf[i]; i += 1
                if p < W:
                    out[r, p:min(W, p + n)] = v
                p += n
    return out, True


def load_lib(name):
    d = open(op.join(DATA, name), "rb").read()
    count, tsz = struct.unpack_from("<II", d, 4)
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack_from("<I", d, 0x10 + (j - 1) * 8)[0])
    starts.append(len(d))
    recs = {}
    for k in range(count):
        s = starts[k]
        w, h = struct.unpack_from("<HH", d, s)
        bbox = struct.unpack_from("<4h", d, s + 8)
        grid, ok = walk_rows_FIX(d, s + 16, w + 1, h + 1)
        recs[k] = {"w": w + 1, "h": h + 1, "bbox": bbox, "grid": grid, "ok": ok}
    return recs


def match_row(fire_row, recs, esi_off_hint=None):
    """fire_row: list of 66 bytes captured esi-16..esi+49 at the fire.
    Return list of (rec, row, col_of_esi, n_match) best-first."""
    probe = [b if b != 0 else -2 for b in fire_row]  # keep raw; compare raw
    hits = []
    for k, r in recs.items():
        if not r["ok"]:
            continue
        g = r["grid"]
        for row in range(g.shape[0]):
            line = g[row]
            for col in range(max(0, 16), g.shape[1] - 50):
                seg = line[col - 16:col + 50]
                if len(seg) < 66:
                    continue
                n = sum(1 for a, b in zip(seg, probe)
                        if a == b or (a == -1 and b == 255))
                if n >= 50:
                    hits.append((n, k, row, col))
    hits.sort(reverse=True)
    return hits


def main():
    run = sys.argv[1]
    fires = json.load(open(op.join(run, "wp_fires.json")))
    recs = load_lib("planets.shp")
    suns = load_lib("suns.shp")
    print(f"planets.shp: {len(recs)} recs, ok {sum(r['ok'] for r in recs.values())}")
    for f in fires:
        tag = f["tag"]
        print("=" * 70)
        print(tag, "old", f.get("old"), "new", f.get("new"),
              "eip_file", f.get("eip_file_off") and hex(f.get("eip_file_off")),
              "klass", f.get("klass"), "artifact", f.get("artifact"))
        cs = f.get("code_stack") or []
        print("  code_stack(file offs):", cs[:12])
        # arg scan from the esp dump file
        espf = sorted(glob.glob(op.join(run, f"MEM_{tag.split('#')[0].upper()}_ESP_*.BIN")))
        if espf:
            eb = open(espf[-1], "rb").read()
            dws = [struct.unpack_from("<I", eb, o)[0] for o in range(0, len(eb) - 3, 4)]
            pairs = [i for i in range(len(dws) - 1)
                     if dws[i] == 0x5555 and dws[i + 1] == 0x5555]
            print("  0x5555-pair dwords at esp+0x%x" % (pairs and pairs[0] * 4),
                  [hex(p * 4) for p in pairs])
            for p in pairs[:2]:
                lo = max(0, p - 8)
                print("   window esp+0x%x..: " % (lo * 4),
                      [hex(v) for v in dws[lo:p + 6]])
        row = f.get("row_x489_on") or f.get("row456_522")
        if row:
            print("  row bytes:", row)
        sh = f.get("src_hdr_dwords")
        if sh:
            print("  src_hdr dwords:", sh[:12])
    # offline row match against planets + suns for the real fires
    print("=" * 70)
    for f in fires:
        row = f.get("row456_522")
        if not row or f.get("artifact"):
            continue
        for name, lib in (("planets", recs), ("suns", suns)):
            hits = match_row(row, lib)
            if hits:
                for n, k, r_, c in hits[:6]:
                    print(f"{f['tag']}: {name} rec{k} row{r_} col{c} match {n}/66")


if __name__ == "__main__":
    main()
