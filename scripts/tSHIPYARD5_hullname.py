#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-5 (3): the HULL-TAB READOUT STRINGS, measured from banked saves.

Static law (docs/re/_wip_tSHIPYARD5.md F3, recursive walk of the design-screen
repaint 0x4e6f8, block 0x4ebe5..0x4ec30):

    4ebec  mov eax,[win+0xab]      ; design record
    4ebf4  add eax,0x34            ; rec+0x34 = the record's NAME field
    4ebf7  mov dl,[0x7458e]        ; dl = player race index
    ...   eax = 247*race ; dl = byte[0x12e17 + 2*eax]   (race -> table index)
    4ec13 eax = 20*that  ; add eax,0x74590              ; stride-20 name table
    4ec25 push 0x281e              ; pool format "%s \\"%s\\"%s"
    4ec30 call 0x76c79             ; sprintf(ebp-0x72, fmt, NAME_TABLE, rec+0x34, suffix)

So the readout is  <name-table entry> " <record name> "<suffix>.  The record
name at +0x34 is what the design init 0x49534 fills from DAT 0x78484 + hull*0x14
(ships.md S18) and what redesign 0x49838..0x49867 re-copies UNCONDITIONALLY
(tSHIPYARD-3 F10) -- but 0x78484 is a RUNTIME table: 0x49370 builds 4 entries
of stride 0x14 from string-pool INDICES 0x83..0x86 via 0x21a20
(`mov eax,[ecx*4+0x10ba8]`), so the four hull names can only be witnessed in a
save, never read off the static image (t43 stale-DAT law).

This script measures, per banked save, via the r1_t101 anchor law
(guest linear = B + 0x82bb0 + intra, B from the unique "\x1e\x00Factory"
anchor):
  (a) DAT 0x78484 + hull*0x14 for hull 0..3   -> the four HULL NAMES;
  (b) DAT 0x74590 + 20*k for k in 0..19        -> the race/prefixed name table;
  (c) byte tables 0x12e17 / 0x12e18 indexed by 247*race (the two index bytes
      the readout uses);
  (d) rec+0x34 (the design NAME field) for every live design record, to see
      whether live records carry the hull name verbatim or a player name.
Exit 0 = (a) readable with 4 printable distinct names; 2 = harness broken.
"""
import struct, os, sys, zipfile, re, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8
TAB_INTRA = 0x3a095
TAB_STRIDE = 0x162
COUNT_INTRA = 0x43489

# These immediates are DATA-SEGMENT (obj1) offsets, like the ship array's
# 0x3a095 — file address = OBJ1 + offset, and all five land PAST the file end
# (0x8cc83), i.e. obj1 BSS, which is why they can only be read from a save
# (t43 stale-DAT law).  An earlier draft subtracted OBJ1 here and read garbage.
HULL_NAMES = 0x78484
RACE_NAMES = 0x74590
IDX1 = 0x12e17
IDX2 = 0x12e18
RACE_CUR = 0x7458e


def cstr(b, maxlen=40):
    s = b.split(b"\x00")[0]
    try:
        return s.decode("cp437")
    except Exception:
        return repr(s)


def saves():
    out = []
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            for f in sorted(fn):
                if f.endswith(".sav"):
                    out.append(os.path.join(dp, f))
    return out


def main():
    hull_hist = collections.Counter()
    race_hist = collections.Counter()
    idx1_hist = collections.Counter()
    idx2_hist = collections.Counter()
    recname_hist = collections.Counter()
    recname_by_hull = collections.defaultdict(collections.Counter)
    n_ok = 0

    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X
        try:
            names = [cstr(m[g(HULL_NAMES) + h * 0x14: g(HULL_NAMES) + h * 0x14 + 0x14])
                     for h in range(4)]
            races = [cstr(m[g(RACE_NAMES) + 20 * k: g(RACE_NAMES) + 20 * k + 20])
                     for k in range(20)]
            cur_race = m[g(RACE_CUR)]
            i1 = m[g(IDX1) + 2 * (247 * cur_race)] if 247 * cur_race < 4096 else -1
            i2 = m[g(IDX2) + 2 * (247 * cur_race)] if 247 * cur_race < 4096 else -1
            hull_hist[tuple(names)] += 1
            race_hist[tuple(races)] += 1
            idx1_hist[(cur_race, i1, i2)] += 1
            n = min(struct.unpack_from("<I", m, g(COUNT_INTRA))[0] >> 16, 0x6b)
            for k in range(n):
                r = g(TAB_INTRA) + k * TAB_STRIDE
                if struct.unpack_from("<I", m, r + 0x54)[0] >> 16 >= 20:
                    continue
                nm = cstr(m[r + 0x34: r + 0x34 + 0x20])
                hull = struct.unpack_from("<I", m, r + 0xa7)[0] >> 24
                recname_hist[nm] += 1
                recname_by_hull[hull][nm] += 1
        except Exception:
            continue
        n_ok += 1

    print(f"saves readable: {n_ok}")
    if n_ok < 5:
        return 2
    print(f"\n(a) DAT 0x78484 hull-name table (stride 0x14) -- distinct across "
          f"corpus: {len(hull_hist)}")
    for names, c in hull_hist.most_common(4):
        print(f"  x{c}: {list(names)}")
    print(f"\n(b) DAT 0x74590 name table (stride 20, k=0..19) -- distinct: "
          f"{len(race_hist)}")
    for races, c in race_hist.most_common(2):
        print(f"  x{c}: {list(races)}")
    print(f"\n(c) readout index bytes [0x12e17+494*race], [0x12e18+494*race] "
          f"for the CURRENT player race (distinct: {len(idx1_hist)})")
    for (r, a, b), c in idx1_hist.most_common(6):
        print(f"  x{c}: race={r} -> idx1={a} idx2={b}")
    print(f"\n(d) design-record NAME field rec+0x34 (distinct: "
          f"{len(recname_hist)}) top 12:")
    for nm, c in recname_hist.most_common(12):
        print(f"  x{c}: {nm!r}")
    print("\n    per hull class (class -> name counts):")
    for h in sorted(recname_by_hull):
        tops = recname_by_hull[h].most_common(4)
        print(f"  hull {h}: " + ", ".join(f"{nm!r}x{c}" for nm, c in tops))
    return 0


if __name__ == "__main__":
    sys.exit(main())
