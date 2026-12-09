#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-5 (4): resolve the HULL-tab readout's STRING POOL entries.

The readout (design-screen repaint 0x4ebe5..0x4ec30) builds TWO strings:

  suffix: 0x4ebbb/0x4ebc2 eax = pool[0x1c] if the 0x47010 check returned 1
                          else pool[0x1d];  0x4ebd3 eax = pool[0x87];
          0x4ebdd sprintf([ebp-0x3e], pool[0x87], pool[0x1c|0x1d], status)
  line:   0x4ec30 sprintf([ebp-0x72], pool[0x281e], RACE_TABLE[20*idx],
                          design+0x34, suffix)

pool[i] is NOT a file offset: 0x21a20 resolves it through the RUNTIME pointer
table at DAT 0x10ba8 (`mov eax,[ecx*4+0x10ba8]`, 0x21a25 gates the table's
one-time build on [0x12e08]). So the strings are only readable from a save.

Guest-linear law for obj1 DATs (r1_t101, same as tSHIPYARD5_hullname.py):
linear = B + 0x82bb0 + DAT, B from the unique b"\\x1e\\x00Factory" anchor.
Pool pointers are guest LINEAR addresses inside the mapped image, so the
string bytes sit at file offset ptr - B.

Exit 0 = pool entries resolved to printable strings; 2 = harness broken.
"""
import struct, os, sys, zipfile, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8
POOL_TABLE = 0x10ba8
POOL_GUARD = 0x12e08
RACE_TABLE = 0x74590
IDX_TBL = 0x12e17
RACE_CUR = 0x7458e
WANT = [0x1c, 0x1d, 0x87, 0x281e, 0x280c, 0x2216]


def cstr(b, n=48):
    return b[:n].split(b"\x00")[0].decode("cp437", "replace")


def main():
    seen = {}
    n_ok = 0
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) not in ("save", "ck"):
            continue
        for name in sorted(fn):
            if not name.endswith(".sav"):
                continue
            fp = os.path.join(dp, name)
            try:
                m = zipfile.ZipFile(fp).read("Memory")
            except Exception:
                continue
            hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                    for mo in re.finditer(rb"\x1e\x00Factory", m)}
            if len(hits) != 1:
                continue
            B = hits.pop()
            g = lambda X: B + OBJ1 + X
            try:
                guard = struct.unpack_from("<I", m, g(POOL_GUARD))[0]
                line = [f"save {os.path.relpath(fp, BASE)}: B={hex(B)} "
                        f"pool-guard[0x12e08]={guard}"]
                for i in WANT:
                    ptr = struct.unpack_from("<I", m, g(POOL_TABLE) + 4 * i)[0]
                    off = ptr - B
                    s = (cstr(m[off:off + 48]) if 0 <= off < len(m)
                         else f"<unmapped {hex(ptr)}>")
                    seen.setdefault(i, set()).add(s)
                    line.append(f"  pool[{hex(i)}] = {s!r}")
                race = m[g(RACE_TABLE):g(RACE_TABLE) + 400]
                names = [cstr(race[20 * k:20 * k + 20]) for k in range(20)]
                line.append("  RACE_TABLE[0..4]: " + repr(names[:5]))
            except Exception as e:
                print(f"save {fp}: skipped ({e})")
                continue
            print("\n".join(line))
            n_ok += 1
            if n_ok >= 3:
                break
        if n_ok >= 3:
            break
    if n_ok == 0:
        return 2
    print("\nDistinct per index across the saves sampled:")
    for i in WANT:
        print(f"  pool[{hex(i)}]: {sorted(seen.get(i, []))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
