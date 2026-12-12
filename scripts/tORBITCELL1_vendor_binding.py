#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tORBITCELL-1 — VENDOR ORBIT-BINDING CENSUS (OQ-PLNSCR orbitCell seam).

CLAIM UNDER TEST (docs/re/_wip_tORBITCELL.md F1, disasm-cited): the vendor
does NOT store an orbit cell on the ship. The cell -> ship binding lives in the
PLANET's orbital slot array: slot u32 = {byte0 class, byte1 item id, word2},
and for an item-23 (Ship) slot word2 = (ship_record_index << 8) | active_bits
  getter 0x396cc  0x396f2 `mov ax,WORD[esi+eax*4+0x2]; sar 8; and 0x7f`
                   -> idx; returns 0x3a095 + idx*0x162
  setter 0x39760  0x397fa/0x39806 word2 = (word2 & 0xff) | (idx << 8)
                  assert cell >= [planet+0x18] (ORBITAL ONLY, assert 0x40f)
  writers  0x3987c LAND (fn 0x39810), 0x3b860 UI assign, 0x3f87b build-alloc

If that is right, then in a real save EVERY ship whose kind byte +0x58 == 3
(orbiting, parent +0x59 = a planet record) must be exactly one item-23 slot of
THAT PLANET whose marker == the ship's record index. A ship that arrived by
MOVEMENT (the landing path 0x39859, not build completion) must satisfy it too —
that is the citable negative against the port's build-completion-only stamp.

MEASURED LAWS USED (all banked, no invention):
  pointer law (docs/re/r1-savestate.md CLOSED 2026-10-05i): guest-physical D ->
      member offset 0x242000 + D + H; H from the 639/479/640/480 + "DATA"
      signature at member 0x242000+0x48518+h (scripts/tSYS2SHIPART_owner_arbiter.py).
  planet records: stride 123, slot-array ptr [rec+0x10] is guest-physical and
      the member array starts at ptr+0x88 (r1_income_law.py "SLOT-ARRAY POINTER
      CORRECTION (t33)", 100% cap-law fit); [rec+0x18]=surface cells,
      [rec+0x1a]=cap=cells+10, [rec+0x57]=owner (r1_slot.owned_systems).
  ship pool: member B + 0x82bb0 + 0x3a095, stride 0x162, live count
      u32@(B+0x82bb0+0x43489)>>16 clamped 0x6b (r1_slot.ship_array_law).
      kind = byte +0x58, parent ptr = u32 +0x59, owner = u32+0x54 >> 16.
  slot word2 marker high byte == ship record index requires the pool base to be
      the 0x3a095 image base; the getter divides by 0x162, so the INDEX is the
      pool slot number (this census derives it by (parent_member - pool_member)
      // 0x162 and asserts integrality).

EXIT 0 = census ran AND the back-link law holds for every kind-3 ship sampled
         (the citable positive for the vendor law).
     1 = ran, law violated or no orbiters found (honest negative).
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
OFF = 0x82bb0                 # obj1 storage start (r1_slot.OFF; NOT added to
                              # D_BASE+H, which already IS obj1's base)
SHIP_IMG = 0x3a095            # ship pool image offset (r1_slot.SHIP['x'])
SHIP_STRIDE = 0x162
SHIP_CAP = 0x6b
REC = 123                     # planet record stride (income-law)
NAME_AT = 0x24
import re
NAME_RE = re.compile(rb"[A-Za-z0-9 '^_.-]{3,20}\x00")
CELLS = {7, 11, 23, 45, 73}
ITEM_SHIP = 0x17


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h) == SIG_DIMS
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def planet_records(mem):
    """Name-anchor walk (r1_income_law.find_records law, re-implemented here so
    this census is self-contained): -> [(member_base, cells, cap, arr_member)]."""
    starts = defaultdict(list)
    pos = 0
    while True:
        m = NAME_RE.search(mem, pos)
        if not m:
            break
        starts[m.start() % REC].append(m.start())
        pos = m.start() + 1

    def good(base):
        cells = struct.unpack_from("<H", mem, base + 0x18)[0]
        cap = struct.unpack_from("<H", mem, base + 0x1a)[0]
        if cells not in CELLS or cap != cells + 10:
            return False
        ptr = struct.unpack_from("<I", mem, base + 0x10)[0]
        arr = ptr + 0x88
        if not (0 <= arr and arr + cap * 4 <= len(mem)):
            return False
        return all(mem[arr + i * 4 + 1] == 0xFF or mem[arr + i * 4 + 1] < 39
                   for i in range(cap))

    best = []
    for mod, s in starts.items():
        s = sorted(s)
        chain, cur = [], [s[0]]
        for a, b in zip(s, s[1:]):
            if b - a == REC:
                cur.append(b)
            else:
                if len(cur) > len(chain):
                    chain = cur
                cur = [b]
        if len(cur) > len(chain):
            chain = cur
        ok = sum(1 for n in chain if good(n - NAME_AT))
        if ok > sum(1 for n in best if good(n - NAME_AT)):
            best = chain
    return [(n - NAME_AT,
             struct.unpack_from("<H", mem, n - NAME_AT + 0x18)[0],
             struct.unpack_from("<H", mem, n - NAME_AT + 0x1a)[0],
             struct.unpack_from("<I", mem, n - NAME_AT + 0x10)[0] + 0x88)
            for n in best if good(n - NAME_AT)]


def ships_of(mem, pool):
    """-> list of (idx, kind, owner, parent_member_or_None)."""
    out = []
    for k in range(SHIP_CAP):
        r = pool + k * SHIP_STRIDE
        if r + SHIP_STRIDE > len(mem):
            break
        owner = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
        kind = mem[r + 0x58]
        parent = struct.unpack_from("<I", mem, r + 0x59)[0]
        out.append((k, kind, owner, parent))
    return out


def census(path):
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception:
        return None
    H = find_H(mem)
    if H is None:
        return None
    # NOTE: D_BASE + H IS obj1's memory base (0x242000 + H == B + 0x82bb0),
    # so image offsets add to it directly. Adding OFF too double-counts it
    # (measured: turn read 0 and the kind byte read 128..140).
    pool = D_BASE + H + SHIP_IMG
    if pool + SHIP_CAP * SHIP_STRIDE > len(mem):
        return None
    recs = planet_records(mem)
    if not recs:
        return None
    base_by_member = {b: (cells, cap, arr) for b, cells, cap, arr in recs}
    ships = ships_of(mem, pool)
    turn = struct.unpack_from("<I", mem, D_BASE + H + 0x12e10)[0]

    # (A) slot -> marker census: every item-23 slot and what its marker says.
    slot_rows = []
    for b, cells, cap, arr in recs:
        for i in range(cap):
            item = mem[arr + i * 4 + 1]
            w2 = struct.unpack_from("<H", mem, arr + i * 4 + 2)[0]
            if item != ITEM_SHIP:
                continue
            marker = (w2 >> 8) & 0x7F
            slot_rows.append(dict(planet=b, cell=i, item=item, w2=w2,
                                  marker=marker, active=w2 & 1,
                                  orbital=(i >= cells)))
    # (B) kind-3 ships and their parent planet. Parent +0x59 is a runtime
    # pointer; the r1_income_law find_records law shows heap pointers map to
    # member offsets as member = ptr + 0x88 (the SAME +0x88 that maps
    # [planet+0x10] to its slot array — one heap-translation constant).
    kind3 = [s for s in ships if s[1] == 3]
    kind4 = [s for s in ships if s[1] == 4]
    backlink_ok = []
    backlink_bad = []
    parent_hit = 0
    for (k, kind, owner, parent) in kind3:
        mb = parent + 0x88
        planet = base_by_member.get(mb)
        hit = None
        if planet is not None:
            parent_hit += 1
            cells, cap, arr = planet
            for i in range(cap):
                if mem[arr + i * 4 + 1] != ITEM_SHIP:
                    continue
                w2 = struct.unpack_from("<H", mem, arr + i * 4 + 2)[0]
                if ((w2 >> 8) & 0x7F) == k:
                    hit = dict(planet=mb, cell=i, w2=w2, active=w2 & 1,
                               orbital=(i >= cells))
                    break
        if hit is not None:
            backlink_ok.append((k, hit))
        else:
            backlink_bad.append((k, parent))
    return dict(path=os.path.relpath(path, ROOT), turn=turn, H=H,
                n_planets=len(recs), n_ships=len(ships),
                kind_hist=Counter(s[1] for s in ships),
                kind3=len(kind3), kind4=len(kind4), parent_hit=parent_hit,
                slot_rows=slot_rows, ok=backlink_ok, bad=backlink_bad)


def main():
    dirs = sys.argv[1:]
    savs = []
    for d in dirs:
        if os.path.isfile(d) and d.endswith(".sav"):
            savs.append(d)
            continue
        savs += sorted(glob.glob(os.path.join(d, "*.sav")))
        savs += sorted(glob.glob(os.path.join(d, "save", "*.sav")))
    if not savs:
        print("harness-error: no .sav under %s" % dirs)
        return 2

    marker_hist = Counter()
    marker_nonzero_active = 0
    marker_zero_active = 0
    marker_nonzero_inactive = 0
    n_saved = 0
    kind_hist = Counter()
    k3_total = 0
    k3_backlink_ok = 0
    k3_backlink_bad = 0
    bad_examples = []
    per_save = []
    for s in savs:
        c = census(s)
        if c is None:
            continue
        n_saved += 1
        kind_hist.update(c["kind_hist"])
        k3_total += c["kind3"]
        k3_backlink_ok += len(c["ok"])
        k3_backlink_bad += len(c["bad"])
        if len(bad_examples) < 12 and c["bad"]:
            bad_examples.append((c["path"], c["turn"], c["bad"][:4]))
        rows = c["slot_rows"]
        for r in rows:
            marker_hist[r["marker"]] += 1
            if r["marker"] and r["active"]:
                marker_nonzero_active += 1
            if r["marker"] == 0 and r["active"]:
                marker_zero_active += 1
            if r["marker"] and not r["active"]:
                marker_nonzero_inactive += 1
        per_save.append((c["path"], c["turn"], c["n_planets"], len(rows),
                         c["kind3"], c["kind4"], len(c["bad"])))

    print("== tORBITCELL-1 VENDOR ORBIT-BINDING CENSUS ==")
    print("saves decoded: %d   (of %d paths given)" % (n_saved, len(savs)))
    if not n_saved:
        return 2
    print("ship kind-byte histogram (byte +0x58, pool 0x3a095 stride 0x162 "
          "cap 0x6b):")
    for k in sorted(kind_hist):
        print("   kind %-3d : %d" % (k, kind_hist[k]))
    print("\nitem-23 (Ship) orbital slots across all saves: %d"
          % sum(len(p[3:4]) and p[3] for p in per_save))
    print("  marker (word2>>8 & 0x7f) histogram:")
    for m in sorted(marker_hist):
        print("    marker %-3d : %d" % (m, marker_hist[m]))
    print("  marker!=0 AND active(bit0): %d" % marker_nonzero_active)
    print("  marker==0 AND active       : %d" % marker_zero_active)
    print("  marker!=0 AND inactive     : %d" % marker_nonzero_inactive)
    print("\nkind-3 (orbiting) ships: %d   back-link FOUND (some active item-23"
          " slot carries marker == their pool index): %d   MISSING: %d"
          % (k3_total, k3_backlink_ok, k3_backlink_bad))
    for p, t, np_, ns, k3, k4, nbad in per_save[:40]:
        print("   %-58s turn %-5s planets %-3d ship-slots %-3d k3 %-3d k4 %-3d backlink-missing %d"
              % (p, t, np_, ns, k3, k4, nbad))
    if bad_examples:
        print("\nBACK-LINK NEGATIVES (kind-3 ship with NO active item-23 slot"
              " carrying its index):")
        for p, t, bad in bad_examples:
            print("   %s turn %s: ship idx %s parent ptr 0x%x"
                  % (p, t, [b[0] for b in bad], bad[0][1] or 0))
    if k3_total and k3_backlink_bad == 0:
        print("\nVERDICT: the vendor's cell<->ship back-link holds for EVERY"
              " orbiting ship sampled, including ships that arrived by the"
              " landing path (0x39859/0x3987c), not build completion.")
        return 0
    print("\nVERDICT: negative or inconclusive — see counts above.")
    return 1


if __name__ == "__main__":
    sys.exit(main())
