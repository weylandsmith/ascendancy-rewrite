#!/usr/bin/env python3
"""tSYSSCR-9 fire decoder: map a BPLM fire at the row-1 OVERLAY pixel to
(library, record, dest) and byte-match the captured esi source row against
THE OVERLAY CANDIDATE LIBS: smship{19,02,11,00,09,05,06}.shp (ship arm,
slot [0x6fd60+2*race] registry-resolved F20), shipicon.shp (pip column,
slot [0x6fd8a]=35 F20), raceflag.shp (owner pip, slot [0x6fd84]=32), plus
planets.shp (sphere, for cross-check).

Laws (docs/re/_wip_tSYSSCR8.md F7/F20..F25): fire EIP = insn AFTER the store;
code-range dwords in the esp dump (CODE = [0x1d4000,0x242000), file = v-P0,
P0 = 0x1bf450) name the chain: 0x14f2d-ret 0x14f28-call = SHIP ARM RAW BLIT
(0x5caac), 0x53ed3-ret = TRANSLATED 0x5cf96 (pip or team-block ship),
0x14c75-ret = sphere (should NOT fire at the row-1 arm pixel).
Record base = esi - offset; the t8 fire sat 381 B into its record. The wide
esi dump (esi-0x40..esi+0x200) is matched VERBATIM against decoded record
rows of every candidate lib (walk_rows_FIX golden law).
Usage: tSYSSCR9_decode.py RUN_DIR
"""
import glob
import json
import os.path as op
import struct
import sys

import numpy as np

ROOT = op.dirname(op.dirname(op.abspath(__file__)))
P0 = 0x1bf450
DATA = op.join(ROOT, "extracted/ascend01/data")
LIBS = ["smship19.shp", "smship02.shp", "smship11.shp", "smship00.shp",
        "smship09.shp", "smship05.shp", "smship06.shp", "shipicon.shp",
        "raceflag.shp", "planets.shp"]
RAW = {n: open(op.join(DATA, n), "rb").read() for n in LIBS}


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
        recs[k] = {"w": w + 1, "h": h + 1, "bbox": bbox, "grid": grid,
                   "ok": ok, "start": s}
    return recs


def file_match(wide, raw, recs):
    """THE EXACT MATCH: the blitter walks the RLE stream IN PLACE (t8 F6), so
    the fire esi-dump bytes appear VERBATIM in the library FILE. Search the
    widest prefix of wide[0x40:] in the raw file bytes; map the file offset
    back to (record, byte-offset-in-record)."""
    hits = []
    for n in (256, 192, 128, 96, 64, 32):
        probe = wide[0x40:0x40 + n]
        pos = raw.find(probe)
        while pos >= 0:
            for k, r in recs.items():
                nxt = None
                for k2, r2 in recs.items():
                    if r2["start"] > r["start"] and (nxt is None or r2["start"] < nxt):
                        nxt = r2["start"]
                end = nxt if nxt is not None else len(raw)
                if r["start"] <= pos < end:
                    hits.append((n, k, pos - r["start"], pos))
            pos = raw.find(probe, pos + 1)
        if hits:
            break
    return hits


def main():
    run = sys.argv[1]
    fires = json.load(open(op.join(run, "wp_fires.json")))
    libs = {n: load_lib(n) for n in LIBS}
    raws = {n: open(op.join(DATA, n), "rb").read() for n in LIBS}  # noqa: F841
    for f in fires:
        tag = f["tag"]
        print("=" * 70)
        print(tag, "old", f.get("old"), "new", f.get("new"),
              "eip_file", f.get("eip_file_off") and hex(f["eip_file_off"]),
              "klass", f.get("klass"), "artifact", f.get("artifact"))
        cs = f.get("code_stack") or []
        print("  code_stack(file offs):", cs[:14])
        for marker, what in (("14f28", "SHIP-ARM raw blit 0x5caac"),
                             ("5cc24", "0x5caac inner (any caller)"),
                             ("53ed3", "0x5cf96 translated"),
                             ("14c75", "sphere blit"),
                             ("14f51", "pip call 0x53dd8 site"),
                             ("14f81", "shipicon column site")):
            if any(v.endswith(marker) for v in cs):
                print("  CHAIN MARKER", marker, "->", what)
        wide = f.get("src_row_wide")
        if not wide:
            print("  (no wide esi dump — t8-era rig?) row:",
                  f.get("row_x489_on"))
            continue
        wide = bytes(wide)
        print("  esi wide bytes[0x40:0x60]:", list(wide[0x40:0x60]))
        sh = f.get("src_hdr_dwords")
        if sh:
            print("  src_hdr dwords:", sh[:16])
        for name, recs in libs.items():
            hits = file_match(wide, raws[name], recs)
            for n, k, off_in_rec, pos in hits[:4]:
                print(f"  MATCH {name} rec{k} file@{pos} "
                      f"rec-offset {off_in_rec} prefix {n}B EXACT")


if __name__ == "__main__":
    main()
