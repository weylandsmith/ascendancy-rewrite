#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-BODYLIFT W1 — which row does a PLANET item actually draw at: the
camera-height row (W5 law, Yw=0) or a fixed 2.5-cell lift (F7 law (c))?

WHY THIS IS DECIDABLE OFFLINE: the two laws differ by
    f*cos(th)*(0.125*zoom - 2.5*160) / czm  ~=  726.3*456.7/czm  ~=  41 px
at the captured camera (czm ~ 6700..8000), i.e. far more than the 1-px
subpixel floor noise. Any kind-1 (planet) item row in a paint dump decides it.

WITNESS (banked, no rig): work/r1/tP9SHIPGONE-20261222-145312
  MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN  live item array, stride 0x35,
      count win+0x1d32; WORD x @+0x27, WORD y @+0x29, FLOAT depth @+0x2f,
      kind @+0x00, record ptr DWORD @+0x01 (guest LINEAR; save-blob index =
      linear + 0x88 per the closed pointer law OQ-011), flags @+0x33.
  MEM_W3_PAINT#0_WIN_*.BIN                  the same-instant window block;
      f=+0x4e6e, D=+0x4f1a, screen centres +0x4f20>>16 / +0x4f22>>16,
      tilt basis +0x4e46 (yaw 0 at this capture, W2).
  save/*.sav                                the capture's own saves (W1: the
      live playcap save/ has drifted; these reproduce the items).

THE TWO LAWS, both expressed through the pinned affine (tSYSZOOM F1-F6,
tQ11PLANETPOS W1 — NOT re-derived here):
    czm = D + cos(th)*Zw
    sx  = cx + floor(f*Xw/czm + 0.5)
    sy  = cy + floor(f*(t + sin(th)*cos... ) -- see below
with the camera-height (Yw=0) form W1 verified 3/3:
    sy_cam = cy + floor(f*(t - sin(th)*Zw)/czm + 0.5)
and the lift form adding the height term of Yw cells above the plane:
    sy_lift = cy + floor(f*(t + cos(th)*Yw*160 - sin(th)*Zw)/czm + 0.5)
Yw=0  -> the W5 camera-height law;  Yw=2.5 -> the F7 law (c) lift.
NOTE the SIGN convention used by the port (ui/sysview.h): the plane sits at
Yw = 0.125*zoom BELOW the camera, so "lifted 2.5 cells above the plane" is
Yw = 0.125*zoom_port - 2.5*160 in the same units, which is NEGATIVE at the
record zoom (0.125*7051.63 = 881.5 vs 400) -> the F7 row sits BELOW the
camera-height row, matching F7's own "45 px below" claim.
"""
import glob
import math
import os
import os.path as op
import struct
import sys

ROOT = "/home/hrethric/projects/ascendancy"
RUN = op.join(ROOT, "work/r1/tP9SHIPGONE-20261222-145312")
ITEMS = op.join(RUN, "MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN")
WIN_GLOB = op.join(RUN, "MEM_W3_PAINT#0_WIN_*.BIN")
SAVE_DIR = op.join(RUN, "save")

ITEM_STRIDE = 0x35
ITEM_KIND, ITEM_REC, ITEM_X, ITEM_Y, ITEM_DEPTH, ITEM_FLAGS = 0x00, 0x01, 0x27, 0x29, 0x2F, 0x33
WIN_F, WIN_D, WIN_CX, WIN_CY, WIN_BASIS, WIN_COUNT = 0x4E6E, 0x4F1A, 0x4F20, 0x4F22, 0x4E46, 0x1D32
PLANET_STRIDE = 123
PLANET_NAME_OFF = 0x24
PTR_TO_BLOB = 0x88          # OQ-011: blob index = guest linear + 0x88
WORLD_PER_CELL = 160.0
PLANE_CELLS_AT_ZOOM = 0.125


def load_win():
    chunks = sorted(glob.glob(WIN_GLOB))
    if not chunks:
        sys.exit(f"no WIN dumps at {WIN_GLOB}")
    base = int(os.path.basename(chunks[0]).rsplit("_", 1)[1].split(".")[0], 16)
    blob = b"".join(open(c, "rb").read() for c in chunks)

    # The WIN dump starts AT the window block, so the win+0xNNNN fields cited
    # in the docs are offsets INTO this blob (not absolute guest addresses).
    def u32(off):
        return struct.unpack_from("<I", blob, off)[0]

    def f32(off):
        return struct.unpack_from("<f", blob, off)[0]

    win = {"base": base, "len": len(blob), "count": u32(WIN_COUNT)}
    win["f"] = f32(WIN_F)
    win["D"] = f32(WIN_D)
    win["cx"] = u32(WIN_CX) >> 16
    win["cy"] = u32(WIN_CY) >> 16
    # tilt basis: 3x3 floats at +0x4e46 (yaw-0 form [1,0,0 | 0,c,-s | 0,s,c])
    win["basis"] = struct.unpack_from("<9f", blob, WIN_BASIS)
    return win


def load_items():
    blob = open(ITEMS, "rb").read()
    out = []
    for i in range(len(blob) // ITEM_STRIDE):
        o = i * ITEM_STRIDE
        out.append({
            "i": i,
            "kind": blob[o + ITEM_KIND],
            "rec": struct.unpack_from("<I", blob, o + ITEM_REC)[0],
            "x": struct.unpack_from("<h", blob, o + ITEM_X)[0],
            "y": struct.unpack_from("<h", blob, o + ITEM_Y)[0],
            "depth": struct.unpack_from("<f", blob, o + ITEM_DEPTH)[0],
            "flags": blob[o + ITEM_FLAGS],
        })
    return out


def save_base(mem):
    """Blob index B of guest-linear 0 (the save Memory image base), via the
    BDA scan used across the repo (scripts/tQ11PLANETPOS_census.py)."""
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        return None
    return hs[0]


def planet_table(mem):
    """Locate the stride-123 planet record table and return
    {guest_linear_rec_base: (name, x, y, z)}.

    ADDRESSING (measured here, and the bug this script must not repeat): the
    record base is the blob offset holding rec+0x00 float x; the name field is
    at rec+0x24; a guest LINEAR rec pointer maps to blob offset linear + B
    (B = the save Memory image base from the BDA scan, 0x88 in these saves).
    The chain is ANCHORED on the first record whose name parses at +0x24 with a
    finite mirrored triple at +0x00/+0x08, then walked +-123. Anchoring on the
    longest regex-name chain is WRONG here: planet names are stored as
    "Name I\\0" then bare "II\\0" "III\\0" continuations, so the regex chain
    starts 6 records early at the first full name and mis-keys every row
    (measured: chain start 0x26d103 blob = Vega I's *name*, while the record
    base holding Vega I's triple is 0x26d07b-0x88 linear)."""
    import re
    B = save_base(mem)
    if B is None:
        return {}
    name_re = re.compile(rb"[A-Za-z][A-Za-z\-']*(?: [IVX]+)?\x00")

    def valid_record(rb):
        if rb < 0 or rb + 123 > len(mem):
            return None
        x, y, z = struct.unpack_from("<3f", mem, rb)
        t14 = struct.unpack_from("<3f", mem, rb + 0x14)
        if not all(math.isfinite(v) and abs(v) < 1e4 for v in (x, y, z) + t14):
            return None
        if not all(abs(t14[i]) < 1e-3 or abs(t14[i]) < 1e-3 for i in range(3)):
            pass
        raw = mem[rb + 0x24:rb + 0x24 + 30].split(b"\x00")[0]
        if not raw or not name_re.fullmatch(raw + b"\x00"):
            return None
        return (raw.decode("cp437", "replace"), x, y, z)

    # anchor: every record base whose +0x24 name parses AND whose +0x00 triple
    # is finite; then keep the stride-123 chain through the Atropos I record
    # (blob 0x26d3e5 - 0x24) when present, else the longest chain.
    anchors = []
    for m in re.finditer(rb"[A-Z][A-Za-z\-']{2,} (?:I|II|III|IV|V|VI|VII|VIII|IX|X)\x00", mem):
        rb = m.start() - 0x24
        if valid_record(rb):
            anchors.append(rb)
    if not anchors:
        return {}
    # group anchors into stride-123 chains, keep the longest
    aset = set(anchors)
    seen, chains = set(), []
    for rb in sorted(anchors):
        if rb in seen:
            continue
        start = rb
        while start - 123 in aset:
            start -= 123
        chain, q = [], start
        while q in aset:
            chain.append(q)
            seen.add(q)
            q += 123
        chains.append(chain)
    chain = max(chains, key=len)
    out = {}
    for rb in chain:
        v = valid_record(rb)
        out[rb - B] = v
    return out


def main():
    win = load_win()
    items = load_items()
    print(f"WIN base=0x{win['base']:x} len={win['len']:#x} count(win+0x1d32)={win['count']}")
    print(f"camera f={win['f']!r} D={win['D']!r} centre=({win['cx']},{win['cy']})")
    b = win["basis"]
    s = math.sqrt(b[4] * b[4] + b[5] * b[5]) if abs(b[5]) > abs(b[4]) else None
    print("basis:", [round(v, 6) for v in b])
    sin_t, cos_t = 0.31622776601683794, 0.9486832980505138   # W1 pinned tilt
    T = 6.65e-05
    zs = 7051.62890625                                       # record zoom
    plane_units = PLANE_CELLS_AT_ZOOM * zs                   # 881.45 world units
    lift_units = 2.5 * WORLD_PER_CELL                        # 400 units

    saves = sorted(glob.glob(op.join(SAVE_DIR, "*.sav")), key=os.path.getmtime)
    tables = {}
    for p in saves:
        import zipfile
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception as e:
            print(f"  {os.path.basename(p)}: {e}")
            continue
        t = planet_table(mem)
        if t:
            tables[p] = t
    if not tables:
        sys.exit("no planet table found in any capture save")
    print(f"planet tables found in {len(tables)}/{len(saves)} capture saves")
    ref = next(iter(tables.values()))

    kinds = {}
    for it in items:
        kinds[it["kind"]] = kinds.get(it["kind"], 0) + 1
    print(f"items={len(items)} kinds={{{', '.join(f'{k:#x}:{v}' for k, v in sorted(kinds.items()))}}}")

    print("\n== KIND-1 (planet) ITEMS: observed row vs the two laws ==")
    print(f"{'i':>3} {'name':<14} {'rec':>10} {'x':>9} {'z':>9} {'obs_x':>6} {'obs_y':>6} "
          f"{'cam_y':>6} {'lift_y':>7} {'d_obs':>9} {'d_cam':>9} {'dcam-dobs':>9}")
    rows = []
    for it in items:
        if it["kind"] != 1:
            continue
        rec = ref.get(it["rec"])
        if rec is None:
            print(f"{it['i']:>3} {'<no record>':<14} {hex(it['rec']):>10}")
            continue
        name, x, y, z = rec
        czm = win["D"] + cos_t * z
        cam_y = win["cy"] + math.floor(win["f"] * (T - sin_t * z) / czm + 0.5)
        # F7 law (c): body lifted 2.5 CELLS above the plane, i.e. world height
        # (plane_units - lift_units) relative to the camera plane (0 = camera).
        yw = plane_units - lift_units
        lift_y = win["cy"] + math.floor(win["f"] * (T + cos_t * yw - sin_t * z) / czm + 0.5)
        cam_x = win["cx"] + math.floor(win["f"] * x / czm + 0.5)
        rows.append((it["y"] - cam_y, it["y"] - lift_y))
        print(f"{it['i']:>3} {name:<14} {hex(it['rec']):>10} {x:>9.2f} {z:>9.2f} "
              f"{it['x']:>6} {it['y']:>6} {cam_y:>6} {lift_y:>7} "
              f"{it['depth']:>9.2f} {czm:>9.2f} {czm - it['depth']:>9.2f}")
    if rows:
        d_cam = [abs(a) for a, _ in rows]
        d_lft = [abs(bv) for _, bv in rows]
        print(f"\nn={len(rows)}  |obs-camera_row| max={max(d_cam)}  |obs-lift_row| max={max(d_lft)}")
        print(f"VERDICT: camera-height law fits {'YES' if max(d_cam) <= 2 else 'NO'}; "
              f"2.5-cell-lift law fits {'YES' if max(d_lft) <= 2 else 'NO'}")
    print("\n== ALL ITEM KINDS: observed y vs camera-height projection (where a record triple exists) ==")
    for it in items:
        rec = ref.get(it["rec"])
        if rec is None:
            continue
        name, x, y, z = rec
        czm = win["D"] + cos_t * z
        cam_y = win["cy"] + math.floor(win["f"] * (T - sin_t * z) / czm + 0.5)
        cam_x = win["cx"] + math.floor(win["f"] * x / czm + 0.5)
        print(f"kind={it['kind']} i={it['i']:>2} {name[:14]:<14} flags={it['flags']:#04x} "
              f"x={x:>9.2f} y={y:>8.2f} z={z:>9.2f} obs=({it['x']},{it['y']}) cam=({cam_x},{cam_y}) "
              f"dy={it['y'] - cam_y:+d} depth={it['depth']:.2f} czm={czm:.2f}")


if __name__ == "__main__":
    main()
