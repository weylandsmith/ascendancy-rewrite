#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-RSHOVERETA-Q12: PREDICT the vendor research pane's days line for a
banked save, straight from the cited law (docs/re/_wip_tP9RSHOVERETA.md F5-F9),
so the mid-game screenshot check tests a PREDICTION instead of a guess.

Law (all addresses runtime code offsets, cited F5/F6/F7):
  rate    = FUN_00046de0(race): sum word[planet+0x46] over planets whose
            owner byte rec+0x57 == race; 0 if sum==0 else TRUNC((sum+1)**0.85)
  prog    = word[0x2b84a0 + race*2]                      (0x48902..0x48914)
  cost    = word[row*75 + 0x2b6782]                      (record+0x3e, OQ-013)
  owned   = dword[row*75 + 0x2b678b] >> 24 & (1<<race)    (0x488ec gate)
  studied = word[0x2b8492 + race*2]                       (0x4862b pane select)
  days    = FUN_00047010: rate<=0 -> 0xffff ('(No Progress)')
            else max(1, (cost-prog-1)//rate + 1)   (C++ truncation)
Data addressing: guest-linear A -> mem[A + H], H from the BDA scan (OQ-011).

usage: ~/tools/revenv/bin/python scripts/tP9RSHOVERETA_Q12_predict.py [save.sav]
"""
import glob
import math
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
PLANET_BASE = 0x26D057
PLANET_STRIDE = 0x7B
PLANET_COUNT_PTR = 0x27C091
REST_BASE = 0x2B6782             # cost word addr = row*75 + 0x2b6782 (F5 verbatim: ecx = word[esi+0x2b6782], esi=row*75; == record+0x3e, record base 0x2b6744, OQ-013 runtime cost u16@+62)
OWNED_OFF = 0x2B678B
PROG_BASE = 0x2B84A0
STUDIED_BASE = 0x2B8492
RESTREE_COUNT = 66               # OQ-013: 66 main rows live


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    args = sys.argv[1:]
    fs = args or sorted(glob.glob(f"{ROOT}/work/r1/playcap/save-bank-*/*.sav"),
                        key=os.path.getmtime)[-20:]
    if not fs:
        print("NO SAVES")
        return 1
    for path in fs:
        try:
            mem, H = save_mem(path)
        except Exception as e:  # noqa: BLE001
            print(f"{os.path.basename(path)}: SKIP {e}")
            continue
        u16 = lambda a: struct.unpack_from("<H", mem, a + H)[0]  # noqa: E731
        u8 = lambda a: mem[a + H]                                # noqa: E731
        u32 = lambda a: struct.unpack_from("<I", mem, a + H)[0]  # noqa: E731
        nplanets = u32(PLANET_COUNT_PTR) >> 16
        # sanity anchor (F10): the race-name pool sits near 0x2b6590
        name = mem[0x2B6590 + H:0x2B6590 + H + 12].split(b"\0")[0]
        res = {}
        for race in range(4):
            s = 0
            n = 0
            for p in range(nplanets):
                rec = PLANET_BASE + p * PLANET_STRIDE
                if u8(rec + 0x57) == race:
                    s += u16(rec + 0x46)
                    n += 1
            rate = 0 if s == 0 else int(math.trunc((s + 1) ** 0.85))
            res[race] = (s, n, rate)
        studied = {r: u16(STUDIED_BASE + r * 2) for r in range(4)}
        prog = {r: u16(PROG_BASE + r * 2) for r in range(4)}
        print(f"== {os.path.basename(path)} H={H:#x} nplanets={nplanets} "
              f"name@0x2b6590={name!r}")
        for r in range(4):
            s, n, rate = res[r]
            st, pr = studied[r], prog[r]
            unowned = []
            for row in range(RESTREE_COUNT):
                if not (u32(OWNED_OFF + row * 75) >> 24) & (1 << r):
                    c = u16(REST_BASE + row * 75)
                    days = 0xFFFF if rate <= 0 else max(
                        1, int((c - pr - 1) // rate) + 1)
                    unowned.append((row, c, days))

            def fmt_days(days):
                if days == 0xFFFF:
                    return "(No Progress)"
                return "(%d day%s)" % (days, "" if days == 1 else "s")

            line = (f"  race{r}: RESsum={s} owned={n} rate={rate} "
                    f"prog={pr} studied={st}")
            if st != 0xFFFF:
                c = u16(REST_BASE + st * 75)
                owned_st = bool((u32(OWNED_OFF + st * 75) >> 24) & (1 << r))
                days = 0xFFFF if rate <= 0 else max(1, (c - pr - 1) // rate + 1)
                line += (f" studied_cost={c} studied_owned={owned_st} -> "
                         + fmt_days(days))
            print(line)
            dd = {}
            for row, c, days in unowned:
                dd.setdefault(fmt_days(days), []).append(row)
            print(f"    unowned rows={len(unowned)} distinct predicted "
                  f"days-strings={len(dd)}")
            print("    " + ", ".join(f"{k}:[rows {v[:6]}{'...' if len(v)>6 else ''}]"
                                     for k, v in sorted(
                                         dd.items(),
                                         key=lambda kv: len(kv[1]),
                                         reverse=True)[:8]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
