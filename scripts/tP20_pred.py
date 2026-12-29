#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP20-PASSAUTO: replay the vendor's msg-7 day-HOLD predicate (fn 0x24dd0) and
read the Pass/Auto gate operands straight out of a save.

Answers, per save:
  * the WAR mask fn 0x439f4 builds for the current actor (alive races whose
    diplo byte toward the actor == 2, self excluded), and the actor's own diplo
    ROW — the mask the sweep 0x24dd0 ANDs with each star's presence byte;
  * the sweep state: mark array DS+0x48304, sweep counter word DS+0x12e14,
    sweep-active word DS+0x12e12, record count DS+0x16145;
  * whether the predicate WOULD HOLD (a star whose presence byte +0x15 holds
    both the actor bit and a war bit, with an owned/hostile object there whose
    dword +0x88 > 0) — fn 0x24dd0's own loop replayed verbatim;
  * the Pass/Auto gate operands: [DS+0x43504] (the viewed star pointer,
    ships.md S297-A), its +0x14/+0x15 presence|sensed words, the star-record
    index it points at, and the debug-flag pair DS+0x10ba0 ('nougat.lf') /
    DS+0x10ba4 ('flash.pop') whose sole writer is the startup probe 0x2132b.

LAW: data lives at mem[DS+H+off] (H = the save-header offset the pointer law
derives) — an H-less read returns 0 and reads as "state absent" (tP20 trap,
docs/REFUTED-ROUTES.md). Code offsets are P0+H+off per tNOTATION-1.

usage: tP20_pred.py [sav ...]     (default: work/r1/playcap/save/*.sav)
"""
import glob
import struct
import sys
import zipfile

DS = 0x242000
REC = 0x13BC5        # star-record array base (fn 0x24dd0: ebp+0xdb5)
REC_STRIDE = 0x60
OBJ = 0x3A095        # object array base (fn 0x22304)
OBJ_STRIDE = 0x162
RT = 0x12E16         # race-record table base
DIPLO_ROW_STRIDE = 248   # fn 0x439f4: (rec<<5 - rec) << 3
RACE_STRIDE = 0x1EE


def load(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def report(path):
    mem, H, p0 = load(path)
    b = lambda off: mem[DS + H + off]
    w = lambda off: struct.unpack_from("<H", mem, DS + H + off)[0]
    d = lambda off: struct.unpack_from("<I", mem, DS + H + off)[0]

    actor = b(0x7458E)
    races = w(0x13B98)
    row_base = RT + DIPLO_ROW_STRIDE * actor
    self_idx = b(row_base)
    war = 0
    rows = []
    for i in range(races):
        alive = d(RT + RACE_STRIDE * i + 3) != 0xFFFFFFFF
        st = b(row_base + 0x1C0 + i)
        rows.append((i, alive, st))
        if i != self_idx and alive and st == 2:
            war |= 1 << i

    n = w(0x16145)
    nobj = w(0x4348B)
    holds = []
    for i in range(n):
        rec = DS + H + REC + REC_STRIDE * i          # blob offset of record i
        rec_guest = DS + REC + REC_STRIDE * i        # guest address (no +H)
        presence = mem[rec + 0x15]
        if not (presence & (1 << actor)) or not (presence & war):
            continue
        objs = 0
        accepted = 0
        for j in range(nobj):
            o = DS + H + OBJ + OBJ_STRIDE * j
            if (d_of(mem, o, 0x54) >> 16) == 0xFFFF:   # fn 0x22304 0x22349 skip
                continue
            kind = mem[o + 0x58]
            if kind in (1, 2, 3):
                own = d_of(mem, o, 0x59) - DS + H    # the object's own record
                if own < 0 or own + 0x0A >= len(mem):
                    continue
                star_idx = struct.unpack_from("<I", mem, own + 0x0A)[0] >> 16
                if DS + REC + star_idx * REC_STRIDE != rec_guest:
                    continue
            elif kind == 4:
                # fn 0x22304 0x22383: cmp record_addr, [obj+0x59]
                if d_of(mem, o, 0x59) != rec_guest:
                    continue
            else:
                continue
            objs += 1
            owner = d_of(mem, o, 0x54) >> 16
            if (owner == actor or b(RT + DIPLO_ROW_STRIDE * actor + 0x1C0 + owner) == 2) \
                    and d_of(mem, o, 0x88) > 0:
                accepted += 1
        if accepted:
            holds.append((i, presence, objs, accepted))

    core = d(0x43504)
    core_off = core - DS
    rec_idx = (core_off - REC) // REC_STRIDE if REC <= core_off < REC + REC_STRIDE * 4096 else None
    print(f"{path.split('/')[-1]}  actor={actor} races={races} war_mask={war:#x} "
          f"diplo_row={rows}  stars={n} objects={nobj}")
    print(f"    day={d(0x12E10)} sweep_active_w[+2]={w(0x12E12)} sweep_count_w[+4]={w(0x12E14)} "
          f"marks[0:8]={list(mem[DS+H+0x48304:DS+H+0x4830C])}")
    print(f"    viewed star: [DS+0x43504]={core:#x} -> record {rec_idx} "
          f"+0x14={mem[DS+H+core_off+0x14]:#x} +0x15={mem[DS+H+core_off+0x15]:#x} "
          f"actor-bit-set={bool(mem[DS+H+core_off+0x14] & (1 << actor))}")
    print(f"    debug flags: nougat.lf[DS+0x10ba0]={d(0x10BA0):#x} "
          f"flash.pop[DS+0x10ba4]={d(0x10BA4):#x}")
    print(f"    PREDICATE fn 0x24dd0 would HOLD: {bool(holds)}"
          + (f"  stars={holds[:5]}" if holds else ""))


def d_of(mem, base_off, delta):
    return struct.unpack_from("<I", mem, base_off + delta)[0]


if __name__ == "__main__":
    paths = sys.argv[1:] or sorted(
        glob.glob("work/r1/playcap/save/*.sav"),
        key=lambda s: int("".join(c for c in s.split("/")[-1] if c.isdigit()) or 0))
    for p in paths:
        report(p)
