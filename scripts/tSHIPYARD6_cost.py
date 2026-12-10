#!/usr/bin/env python3
"""tSHIPYARD-6 (2): the design-screen readout's COST operands, measured.

Static law that motivates this census (scripts/tSHIPYARD6_disasm.py, this
iteration, recursive-descent over 0x4a3d4/0x4a41c/0x47010):

  FUN_0004a3d4(design)  -- module cost sum
      4a3e3  ecx = [esi+0x15a]                 ; cap
      4a3ec  cmp edx,ecx / jge end             ; i < cap  (EXCLUSIVE)
      4a3f0  edx = i*7 + esi                   ; slot ring stride 7
      4a3f5  cmp byte[edx+0xab],0xff / je next ; empty slot
      4a3fe  edx = [edx+0xa8] >> 24            ; slot byte0 = gizmo id
      4a40a  ebx += [edx*0x6a + 0x76552]       ; += gizmo row +0x46 (dword)
  FUN_0004a41c(design)  -- TOTAL DESIGN COST
      4a424  copy 4 dwords from 0x687c to stack   ; per-HULL cost table
      4a42d  edx = [eax+0xa7] >> 24               ; hull class
      4a436  edx = [esp + edx*4]                  ; hull cost
      4a439  call 0x4a3d4 ; 4a43e eax += edx      ; hull + modules
  FUN_00047010(cost=eax, IND=ebx, CAP=edx)  -- BUILD DAYS
      47013  eax = 0xffff
      47018  test ebx,ebx / jle -> return 0xffff ; IND <= 0 => NO ESTIMATE
      4701c  ecx = cost - CAP ; edx = ecx-1 ; eax = (ecx-1) idiv IND ; eax += 1
      47029  if eax < 1: eax = 1
  Readout call site (design-screen repaint 0x4eb7e..0x4ebdd):
      cost = 0x4a41c([win+0xab]) with edx = [0x43508] (order destination)
      IND  = u16 [dest+0x44]   CAP = u16 [dest+0x50]   (income-law.md +0x44=IND
               +0x50=production capacity)
      eax == 0xffff -> the WHOLE readout is skipped (0x4ebaf je 0x4ebe5)
      else suffix = pool[0x1c] ("" ) when days==1, pool[0x1d] ("s") otherwise,
           sprintf(buf, pool[0x87] == " (%d Day%s)", days, suffix)

Census questions:
  (a) are the 4 dwords at image 0x687c stable across saves and plausible costs?
  (b) gizmo row +0x46 (image 0x7650c + 0x6a*i): does it match the Industry
      column of extracted/ascend00/gizmos.txt row order (t185 T1 proved
      loaded row order == file order)?
  (c) real design cost via the formula, per banked design, using only saved
      bytes: hull class byte [rec+0xa7]>>24 and the slot ring.
"""
import struct, os, sys, zipfile, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8
TAB_INTRA = 0x3a095
TAB_STRIDE = 0x162
COUNT_INTRA = 0x43489
GIZMO_BASE = 0x7650c
GIZMO_STRIDE = 0x6a
COST_TBL = 0x687c
GIZ_COST_OFF = 0x46


def saves():
    out = []
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            for f in sorted(fn):
                if f.endswith(".sav"):
                    out.append(os.path.join(dp, f))
    return out


def anchor(m):
    """r1_t101 anchor (same as scripts/tSHIPYARD5_slotfields.py): the unique
    '\x1e\x00Factory' string sits at intra-member offset OBJ1+ANCHOR_INTRA."""
    import re
    hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
            for mo in re.finditer(rb"\x1e\x00Factory", m)}
    if len(hits) != 1:
        return None
    return hits.pop()


def main():
    hull_tbl_seen = collections.Counter()
    giz_cost_seen = collections.defaultdict(collections.Counter)
    n_ok = 0
    design_costs = collections.Counter()
    hull_hist = collections.Counter()
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        B = anchor(m)
        if B is None or B < 0:
            continue
        ht_off = B + OBJ1 + COST_TBL
        if ht_off + 16 > len(m):
            continue
        ht = struct.unpack_from("<4I", m, ht_off)
        hull_tbl_seen[ht] += 1
        n_ok += 1
        # gizmo cost column over the 76 loaded rows
        for i in range(80):
            off = B + OBJ1 + GIZMO_BASE + GIZMO_STRIDE * i + GIZ_COST_OFF
            if off + 4 > len(m):
                continue
            giz_cost_seen[i][struct.unpack_from("<I", m, off)[0]] += 1
        # design costs from the owned-ship table
        cnt = struct.unpack_from("<I", m, B + OBJ1 + COUNT_INTRA)[0] >> 16
        for k in range(min(cnt, 0x6b)):
            row = B + OBJ1 + TAB_INTRA + TAB_STRIDE * k
            if row + TAB_STRIDE > len(m):
                break
            rec = struct.unpack_from("<I", m, row + 0xa7)[0]
            hull = (rec >> 24) & 0xFF
            ptr = rec & 0x00FFFFFF
            if ptr == 0:
                continue
            # design record lives in the heap; only measure hull part + slots
            cap = struct.unpack_from("<I", m, row + 0x15a)[0] if row + 0x15e <= len(m) else 0
            hull_hist[hull] += 1
            tot = ht[hull] if hull < 4 else None
            if tot is None:
                continue
            for s in range(cap):          # EXCLUSIVE per 0x4a3ec
                o = row + 0xab + 7 * s
                if o >= len(m):
                    break
                g = m[o]
                if g == 0xFF:
                    continue
                go = B + OBJ1 + GIZMO_BASE + GIZMO_STRIDE * g + GIZ_COST_OFF
                if go + 4 <= len(m):
                    tot += struct.unpack_from("<I", m, go)[0]
            design_costs[tot] += 1
    print("saves parsed:", n_ok)
    print("hull cost table @image 0x687c, distinct values across saves:")
    for v, c in hull_tbl_seen.most_common(6):
        print("   ", v, "x", c)
    print("gizmo row +0x46 (cost) distinct-value histogram, first 40 rows:")
    for i in sorted(giz_cost_seen)[:40]:
        vals = giz_cost_seen[i].most_common(3)
        print(f"   row {i:3d}: {vals}")
    print("hull class histogram:", hull_hist.most_common())
    print("computed TOTAL design cost histogram (top 15):",
          design_costs.most_common(15))


main()
