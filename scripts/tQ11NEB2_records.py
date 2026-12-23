#!/usr/bin/env python3
"""tQ11-NEBULA-2 (offline half) — the D44 planet-record field positions, read
from the tP9SHIPGONE W3 paint dump + a live autosave Memory blob of the SAME
RESUME.GAM scenario (turn 1086).

WHY THIS IS LEGIT OFFLINE WORK (no rig needed for this half): the W3 paint dump
(work/r1/tP9SHIPGONE-20261222-145312/MEM_W3_PAINT#0_ITEMS_*.BIN = the live item
array at 0xfe18f0, stride 0x35, count win+0x1d32=30) names the two kind-3
(planet) item record pointers 0x258195 / 0x2589f6. F4
(docs/re/_wip_tQ11NEBULA1.md) says the position source is chosen by
BYTE[item+0x33]:
    bit 0x10 SET   -> xyz = [win+0x4f80 + 12*(BYTE[item+0x31]>>24)]  (table)
    bit 0x10 CLEAR -> xyz = [record+0x14/+0x18/+0x1c]                (record)
Both kind-3 items carry flags33 in {0x0, 0x1} = bit 0x10 CLEAR, and the W3 win
dump shows win+0x4f80 rows 0..16 ALL ZERO while 30 items paint. So for the two
planet items the RECORD is the source; the record bytes are in the save.

ADDRESSING (OQ-011 pointer law, CLOSED): runtime_u32 = P0 + payload_file_offset,
P0 = B - 0x88 with B = the save Memory image base from the anchor vote
(scripts/r1_slot.base_of). So a runtime address R lives at mem[B + (R - P0)].
Nothing here is hard-coded except the 0x88 delta the pointer law closed.
"""
import glob
import os
import os.path as op
import struct
import sys
import zipfile

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL  # noqa: E402

H_DELTA = 0x88          # P0 = B - 0x88 (pointer law OQ-011, CLOSED)
RUN = op.join(ROOT, "work/r1/tP9SHIPGONE-20261222-145312")
ITEMS = op.join(RUN, "MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN")
SAVE_DIRS = [op.join(ROOT, "work/r1/playcap/save")]


def load_items(path):
    blob = open(path, "rb").read()
    out = []
    for i in range(len(blob) // 0x35):
        rec = blob[i * 0x35:(i + 1) * 0x35]
        out.append({
            "i": i, "kind": rec[0],
            "rec_ptr": struct.unpack_from("<I", rec, 1)[0],
            "scale": struct.unpack_from("<I", rec, 0xF)[0],
            "vis": struct.unpack_from("<I", rec, 0x23)[0],
            "x25": struct.unpack_from("<i", rec, 0x25)[0],
            "x27": struct.unpack_from("<i", rec, 0x27)[0],
            "y29": struct.unpack_from("<i", rec, 0x29)[0],
            "depth": struct.unpack_from("<f", rec, 0x2F)[0],
            "idx31": rec[0x31], "flags33": rec[0x33],
        })
    return out


def main():
    items = load_items(ITEMS)
    kinds = {}
    for it in items:
        kinds[it["kind"]] = kinds.get(it["kind"], 0) + 1
    print(f"items={len(items)} kinds={ {hex(k): v for k, v in kinds.items()} }")
    k3 = [it for it in items if it["kind"] == 3]
    k2 = [it for it in items if it["kind"] == 2]
    k4 = [it for it in items if it["kind"] == 4]
    print("kind-3 (planet) items:",
          [(hex(i["rec_ptr"]), f"flags={i['flags33']:#x}",
            f"idx31={i['idx31']:#x}") for i in k3])
    print("kind-3 flag bit 0x10 set on ANY:", any(i["flags33"] & 0x10 for i in k3),
          "-> source arm:",
          "win+0x4f80 TABLE" if any(i["flags33"] & 0x10 for i in k3)
          else "RECORD +0x14/+0x18/+0x1c (F4 bit-clear arm 0x1c63c)")
    print("kind-2 (ship) items:", len(k2),
          [(hex(i["rec_ptr"]), f"flags={i['flags33']:#x}") for i in k2[:4]], "...")
    print("kind-4 (nebula) rec ptrs:", [hex(i["rec_ptr"]) for i in k4])

    for sd in SAVE_DIRS:
        saves = sorted(glob.glob(op.join(sd, "*.sav")), key=os.path.getmtime)
        if not saves:
            print(f"no saves under {sd}")
            continue
        pay = SL.load_payload(ROOT)
        anch = SL.anchors_cached(ROOT, pay)
        P0 = None
        for sv in reversed(saves):
            try:
                mem = zipfile.ZipFile(sv).read("Memory")
            except Exception as e:  # noqa: BLE001
                print(f"{op.basename(sv)}: unreadable {e}")
                continue
            B = SL.base_of(mem, anch)
            if B is None:
                continue
            P0 = B - H_DELTA
            print(f"\nsave {op.basename(sv)}  B={B:#x} P0={P0:#x} "
                  f"turn={SL.read_slot(sv, mem, B)['turn']}")
            for it in k3:
                off = B + (it["rec_ptr"] - P0)
                raw = mem[off:off + 0x30]
                t08 = [round(v, 2) for v in struct.unpack_from("<3f", raw, 0x08)]
                t14 = [round(v, 2) for v in struct.unpack_from("<3f", raw, 0x14)]
                nm = raw[0x0:0x0]  # placeholder, name offset unknown
                print(f"  kind3 rec R={it['rec_ptr']:#x} -> mem off {off:#x}")
                print(f"    raw[0x00:0x30] = {raw.hex()}")
                print(f"    triple@+0x08 {t08}   triple@+0x14 {t14}"
                      f"   (F4 bit-clear arm reads +0x14/+0x18/+0x1c)")
            # cross-check: the kind-2 ship records ARE ship records at
            # SHIP_LIN stride 0x162 (tP9SHIPGONE law) -> proves the addressing
            ship_lin = 0x242000 + 0x3A095
            hits = sum(1 for it in k2
                       if (it["rec_ptr"] - ship_lin) % 0x162 == 0)
            print(f"  addressing cross-check: {hits}/{len(k2)} kind-2 rec ptrs"
                  f" land on the ship array stride 0x162 base {ship_lin:#x}")
            break


if __name__ == "__main__":
    main()
