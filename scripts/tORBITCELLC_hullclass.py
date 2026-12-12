#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tORBIT-CELL-C — IS BYTE[ship+0xaa] (hull class) NON-ZERO FOR NON-HUMAN OWNERS?

QUESTION (OQ-PLNSCR residue (b), docs/re/_wip_tORBITCELL.md F2 open list,
docs/re/_wip_tSYS2SHIPART.md S6 "ALSO NOT MEASURED"): the orbital paint arm
0x3c8b0 draws the ship's HULL ART RECORD as BYTE[ship_record + 0xaa]
(0x3c968, asserted < 4 at 0x3c94e) out of the OWNER-keyed shape lib
WORD[ds:0x6fd60 + 2*(record+0x54 >> 16)] (0x3c936, tSYS2-SHIPART OWNER law).
The port's ShipInTransit::hullClass defaults to 3 and was only ever verified
for human hulls. If the vendor's byte is a per-design class that varies for
AI-owned ships, the port's constant is wrong for AI orbiters.

STATIC GROUND (work/r331_disasm.txt, verbatim):
  WRITER  FUN_00049534 (build/init, 5 callers 0x40441 0x40492 0x49059 0x4982a
          0x49d06): 0x4953a `mov BYTE[eax+0xaa],dl` then 0x49540 `cmp dl,4 /
          0x49543 jl` assert 0x2577 -> THE BYTE IS A 0..3 HULL CLASS.
          0x49556 then takes the CAP from BYTE3 of the design pointer:
          `eax=[ecx+0xa7]; sar 24; eax=DWORD[eax*2+0x6842]; sar 16` ->
          rec+0x15a.  So +0xaa (class) and cap come from the same hull class.
  READER  0x3c941 `eax=[esi+0xa7]; sar 0x18; test/jl assert` then 0x3c94e
          `cmp BYTE[esi+0xaa],4 / jl 0x3c968` -> 0x3c968 record = BYTE[+0xaa].
  So the TESTABLE LAW is: BYTE[rec+0xaa] == BYTE3(u32[rec+0xa7]) AND
  rec+0x15a == CAP_TABLE[BYTE[rec+0xaa]] with CAP_TABLE = dword ds:0x6842
  (4 entries, >>16).  ships.md measured that cap law 1234/1234 rows on the
  DESIGN table (scripts/r1_t184_inv_law.py); this census re-tests it on the
  SHIP POOL and adds the owner/species grouping that was never done.

MEASURED LAWS REUSED (no invention):
  pointer law: ds-relative D -> member 0x242000 + D + H (r1-savestate CLOSED);
  ship pool member base = 0x242000 + H + 0x3a095, stride 0x162, cap 0x6b
  (r1_slot.ship_array_law); owner = u32@+0x54 >> 16 (0xffff = dead slot);
  kind = byte +0x58 (1 under construction, 3 orbiting, 4 fleet);
  roster rows ds:0x12e16 stride 0x1ee, [row+0]==owner, [row+1]==specnum
  (tSYS2SHIPART_owner_arbiter.py, income-law S-TSYSSCR21).

EXIT 0 = census ran and the class law (+0xaa == byte3 of +0xa7, cap ==
         table[class]) holds for every live ship sampled.
     1 = ran, law violated (report per-owner, do not generalise).
     2 = harness error.
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
SHIP_IMG = 0x3a095
SHIP_STRIDE = 0x162
SHIP_CAP = 0x6b
COUNT_DS = 0x43489            # u32 >>16 = live ship count (clamped 0x6b)
CAP_TABLE_DS = 0x6842         # 4 words (>>16 of the dword at 0x6842+2*h)
# Production-builder class law (0x40388/0x40397/0x403ad): class = the count of
# consecutive set bits at bit (BYTE[type+0]) across the byte-3 masks of
# ds:0x747d6 / ds:0x74d1c / ds:0x750a0 (>>24 == byte at +3).
MASK_DS = (0x747d6, 0x74d1c, 0x750a0)
ROSTER_BASE_DS = 0x12e16
ROSTER_STRIDE = 0x1ee
KIND_NAME = {0: "empty?", 1: "under-construction", 2: "2", 3: "orbiting",
             4: "fleet/other", 5: "5", 6: "6", 7: "7"}


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def roster_of(mem, base):
    out = []
    for r in range(8):
        rb = base + ROSTER_BASE_DS + ROSTER_STRIDE * r
        if rb + ROSTER_STRIDE > len(mem):
            break
        if mem[rb] != r:
            break
        spec = mem[rb + 1]
        if spec > 20:
            break
        out.append(spec)
    return tuple(out)


def ships_of(mem, base):
    """-> list of dicts for slots with owner != 0xffff."""
    pool = base + SHIP_IMG
    live = struct.unpack_from("<I", mem, base + COUNT_DS)[0] >> 16
    rows = []
    for k in range(SHIP_CAP):
        r = pool + k * SHIP_STRIDE
        if r + SHIP_STRIDE > len(mem):
            break
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        if owner == 0xffff:
            continue
        design = struct.unpack_from("<I", mem, r + 0xa7)[0]
        rows.append(dict(
            idx=k,
            member=r,
            kind=mem[r + 0x58],
            owner=owner,
            hull_byte=mem[r + 0xaa],
            design_byte3=(design >> 24) & 0xFF,
            design=design,
            cap=struct.unpack_from("<I", mem, r + 0x15a)[0],
        ))
    return rows, live


def main():
    dirs = sys.argv[1:]
    savs = []
    for d in dirs:
        if os.path.isfile(d) and d.endswith(".sav"):
            savs.append(d)
            continue
        savs += sorted(glob.glob(os.path.join(d, "*.sav")))
        savs += sorted(glob.glob(os.path.join(d, "save", "*.sav")))
        savs += sorted(glob.glob(os.path.join(d, "*", "*.sav")))
    savs = sorted(set(savs))
    if not savs:
        print("harness-error: no .sav under %s" % dirs)
        return 2

    n_saved = 0
    rosters = Counter()
    hull_hist = Counter()                       # hull byte -> count (all owners)
    hull_by_owner = defaultdict(Counter)        # owner -> hull byte -> count
    hull_by_kind = defaultdict(Counter)         # kind -> hull byte -> count
    hull_by_spec = defaultdict(Counter)         # specnum -> hull byte -> count
    hull_by_owner_kind = defaultdict(Counter)   # (owner,kind) -> hull -> count
    hull_by_spec_kind = defaultdict(Counter)    # (spec,kind) -> hull -> count
    hull_by_kind_class = defaultdict(Counter)   # (kind,hull) -> n (paint-arm view)
    mask_hist = Counter()                       # scenario tier masks (0x40388 law)
    hull_by_mask = defaultdict(Counter)         # masks -> hull -> count
    hull_by_mask_owner = defaultdict(Counter)   # (masks, is_player) -> hull
    name_by_class = defaultdict(Counter)        # hull class -> rec+0x34 name
    hull_by_mask_kind_human = defaultdict(Counter)  # (masks,kind,is_human)->hull
    ai_class_hist = Counter()                   # AI-owned records -> hull class
    human_class_hist = Counter()                # human-owned records -> hull
    player_owner_hist = Counter()               # owner index of the HUMAN race
    player_race_mismatch = 0                    # saves where roster[0] != DAT_7458e
    class_mismatch = []                         # (save, idx, owner, byte, byte3)
    cap_mismatch = []                           # (save, idx, owner, hull, cap)
    cap_table_hist = Counter()
    cap_by_hull = defaultdict(Counter)
    ai_saves = 0
    ai_ships = 0
    ai_nonzero_hull = 0
    design_hist = Counter()                     # design ptr byte3 -> count
    per_save = []

    for s in savs:
        try:
            mem = zipfile.ZipFile(path := s).read("Memory")
        except Exception:
            continue
        H = find_H(mem)
        if H is None:
            continue
        base = D_BASE + H
        if base + SHIP_IMG + SHIP_CAP * SHIP_STRIDE > len(mem):
            continue
        n_saved += 1
        ros = roster_of(mem, base)
        rosters[ros] += 1
        # ships.md law: cap := DWORD[0x6842 + 2*hull] >> 16, i.e. the u16 at
        # 0x6844 + 2*hull (r1_t184_inv_law.py: "u16 word at 0x6844+2*hull").
        # Reading 4-byte-strided dwords at 0x6842 reads the NEIGHBOURING pairs
        # and produced (5,15,0,1027) — a harness bug, not a vendor finding.
        cap_tbl = tuple(struct.unpack_from("<H", mem, base + CAP_TABLE_DS + 2 + 2 * i)[0]
                        for i in range(4))
        cap_table_hist[cap_tbl] += 1
        masks = tuple(mem[base + m + 3] for m in MASK_DS)   # byte 3 of each DAT
        mask_hist[masks] += 1
        # The HUMAN index is BYTE ds:0x7458e. Its SEMANTICS are pinned by the
        # hull writer itself: 0x4957b `mov eax,[rec+0x54]; sar eax,0x10` (the
        # ship record's OWNER hi-16) `cmp eax, edx` where dl = BYTE ds:0x7458e
        # — so it is an OWNER INDEX, not a species index. Reading it as a
        # specnum and resolving through the roster is wrong (it maps 0 -> the
        # roster SLOT holding spec 0, i.e. owner 3 in the 627-save lineage).
        player_owner = mem[base + 0x7458e]
        player_owner_hist[(player_owner, ros[0] if ros else -1)] += 1
        if player_owner != 0:
            player_race_mismatch += 1
        rows, live = ships_of(mem, base)
        has_ai = any(r["owner"] not in (0,) for r in rows)
        ai_saves += 1 if has_ai else 0
        n_ai = 0
        for r in rows:
            hull_hist[r["hull_byte"]] += 1
            hull_by_owner[r["owner"]][r["hull_byte"]] += 1
            hull_by_kind[r["kind"]][r["hull_byte"]] += 1
            design_hist[r["design_byte3"]] += 1
            cap_by_hull[r["hull_byte"]][r["cap"]] += 1
            spec = ros[r["owner"]] if r["owner"] < len(ros) else None
            if spec is not None:
                hull_by_spec[spec][r["hull_byte"]] += 1
                hull_by_spec_kind[(spec, r["kind"])][r["hull_byte"]] += 1
            hull_by_owner_kind[(r["owner"], r["kind"])][r["hull_byte"]] += 1
            hull_by_mask[masks][r["hull_byte"]] += 1
            hull_by_mask_owner[(masks, r["owner"] == player_owner)][r["hull_byte"]] += 1
            # 0x49534 copies the hull-CLASS NAME (DAT_00078484 + class*0x14)
            # into rec+0x34: 0x495ab.. reads src bytes and stops at the first
            # zero (`mov al,[esi]; mov [edi],al; cmp al,0; je end; mov al,
            # [esi+1]; mov [edi+1],al; add esi,2; add edi,2; cmp al,0; jne`)
            # — a plain byte copy terminated by 0. So the NAME is an
            # INDEPENDENT witness of the class the writer was handed, not a
            # restatement of +0xaa (and 0x4956f/0x49587 SKIP it for
            # player-designed ships, so player rows may carry player names).
            nb = r["member"] + 0x34
            raw = mem[nb:nb + 40]
            z = raw.find(b"\x00")
            nm = raw[:z if z >= 0 else 40]
            name_by_class[r["hull_byte"]][nm.decode("cp437", "replace")] += 1
            hull_by_mask_kind_human[(masks, r["kind"],
                                    r["owner"] == player_owner)][r["hull_byte"]] += 1
            (human_class_hist if r["owner"] == player_owner else ai_class_hist)[r["hull_byte"]] += 1
            hull_by_kind_class[(r["kind"], r["hull_byte"])][
                "player" if r["owner"] == player_owner else "ai"] += 1
            if r["owner"] != 0:
                n_ai += 1
                ai_ships += 1
                if r["hull_byte"] != 0:
                    ai_nonzero_hull += 1
            if r["hull_byte"] != r["design_byte3"]:
                if len(class_mismatch) < 20:
                    class_mismatch.append((os.path.relpath(s, ROOT), r["idx"],
                                           r["owner"], r["hull_byte"],
                                           r["design_byte3"], hex(r["design"])))
            if r["hull_byte"] < len(cap_tbl) and cap_tbl[r["hull_byte"]] != r["cap"]:
                if len(cap_mismatch) < 20:
                    cap_mismatch.append((os.path.relpath(s, ROOT), r["idx"],
                                         r["owner"], r["hull_byte"], r["cap"],
                                         cap_tbl))
        per_save.append((os.path.relpath(s, ROOT), len(rows), live, n_ai,
                         Counter(r["hull_byte"] for r in rows),
                         Counter(r["owner"] for r in rows)))

    print("== tORBIT-CELL-C hull-class BYTE[ship+0xaa] CENSUS ==")
    print("saves decoded: %d (of %d paths given); saves with a non-owner-0 ship: %d"
          % (n_saved, len(savs), ai_saves))
    if not n_saved:
        return 2
    print("\nROSTERS (owner->specnum, ds:0x12e16 stride 0x1ee):")
    for ros, n in rosters.most_common():
        print("   %-40s %d saves" % (str(ros), n))
    print("\nCAP TABLE ds:0x6842 (4 dwords >>16) histograms:")
    for tbl, n in cap_table_hist.most_common():
        print("   %-24s %d saves" % (str(tbl), n))
    print("\nBYTE[ship+0xaa] histogram over ALL live ship records:")
    for h in sorted(hull_hist):
        print("   hull %-3d : %d" % (h, hull_hist[h]))
    print("\nsame, grouped by OWNER (0 = player in most banks):")
    for o in sorted(hull_by_owner):
        print("   owner %-3d : %s" % (o, dict(sorted(hull_by_owner[o].items()))))
    print("\nsame, grouped by SPECIES (roster[owner]):")
    for sp in sorted(hull_by_spec):
        print("   spec  %-3d : %s" % (sp, dict(sorted(hull_by_spec[sp].items()))))
    print("\nsame, grouped by KIND (+0x58):")
    for k in sorted(hull_by_kind):
        print("   kind %-2s %-20s : %s" % (k, KIND_NAME.get(k, "?"),
                                           dict(sorted(hull_by_kind[k].items()))))
    print("\n(owner, kind) cross-tab — the paint arm reads kind-1 (mid-build) and")
    print("kind-3 (orbiting) records, so this is the answer to residue (b):")
    for (o, k) in sorted(hull_by_owner_kind):
        print("   owner %-2d kind %-2s : %s" % (o, k,
              dict(sorted(hull_by_owner_kind[(o, k)].items()))))
    print("\n(species, kind) cross-tab (kind 1/3 only):")
    for (sp, k) in sorted(hull_by_spec_kind):
        if k not in (1, 3):
            continue
        print("   spec %-3d kind %-2s : %s" % (sp, k,
              dict(sorted(hull_by_spec_kind[(sp, k)].items()))))
    print("\nscenario tier masks (byte3 of ds:0x747d6/0x74d1c/0x750a0 — the")
    print("production-builder class law 0x40388..0x403c3):")
    for m, n in mask_hist.most_common():
        print("   masks %-18s %3d saves  hulls %s"
              % (str(m), n, dict(sorted(hull_by_mask[m].items()))))
    print("\nHUMAN attribution (race byte ds:0x7458e -> owner index via roster):")
    for (race, owner), n in player_owner_hist.most_common():
        print("   race %-3d -> owner %-3d : %d saves" % (race, owner, n))
    print("   saves where the human race is NOT owner 0: %d" % player_race_mismatch)
    print("\nPAINT-ARM VIEW — hull class of the record the orbital arm 0x3c968")
    print("draws, per kind, split by HUMAN vs AI owner (human = ds:0x7458e):")
    for (k, h) in sorted(hull_by_kind_class):
        c = hull_by_kind_class[(k, h)]
        print("   kind %-2s hull %d : human %-6d ai %-6d"
              % (k, h, c.get("player", 0), c.get("ai", 0)))
    print("\n(scenario masks, human?) -> hull class:")
    for (m, isp) in sorted(hull_by_mask_owner, key=lambda k: (str(k[0]), k[1])):
        print("   masks %-18s %-6s : %s"
              % (str(m), "human" if isp else "AI",
                 dict(sorted(hull_by_mask_owner[(m, isp)].items()))))
    print("\nHULL-NAME corroboration (rec+0x34, written by 0x49534 from")
    print("DAT_00078484 + class*0x14; player-designed rows SKIP the copy so")
    print("player rows may carry player names):")
    for h in sorted(name_by_class):
        top = name_by_class[h].most_common(6)
        print("   hull %d : %s" % (h, ", ".join("%s x%d" % (n or "<empty>", c)
                                                for n, c in top)))
    print("\ndesign-pointer byte3 ([rec+0xa7]>>24) histogram:")
    for h in sorted(design_hist):
        print("   byte3 %-3d : %d" % (h, design_hist[h]))
    print("\nCAP per hull byte (rec+0x15a):")
    for h in sorted(cap_by_hull):
        print("   hull %-3d : %s" % (h, dict(sorted(cap_by_hull[h].items()))))
    print("\nAI (owner != 0) ship records: %d ; with BYTE[+0xaa] != 0: %d"
          % (ai_ships, ai_nonzero_hull))
    print("\nCLASS LAW  BYTE[+0xaa] == byte3(u32[rec+0xa7]) : mismatches %d"
          % len(class_mismatch))
    for m in class_mismatch[:10]:
        print("   %s idx %d owner %d byte=0x%02x byte3=0x%02x design %s" % m)
    print("CAP LAW    rec+0x15a == CAP_TABLE[BYTE[+0xaa]]   : mismatches %d"
          % len(cap_mismatch))
    for m in cap_mismatch[:10]:
        print("   %s idx %d owner %d hull %d cap %d table %s" % m)
    print("\nper-save detail (first 30 with AI ships):")
    shown = 0
    for p, nrows, live, n_ai, hh, oo in per_save:
        if not n_ai:
            continue
        print("   %-56s ships %-3d (count-fld %-3d) ai %-3d hull %s owners %s"
              % (p, nrows, live, n_ai, dict(sorted(hh.items())),
                 dict(sorted(oo.items()))))
        shown += 1
        if shown >= 30:
            break
    if class_mismatch or cap_mismatch:
        print("\nVERDICT: the class/cap law is VIOLATED somewhere — see rows above.")
        return 1
    print("\nVERDICT: BYTE[+0xaa] is the hull class (0..3) for every live ship in"
          " every save sampled, human AND AI: it equals byte3 of the design"
          " pointer and indexes the 0x6842 cap table exactly.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
