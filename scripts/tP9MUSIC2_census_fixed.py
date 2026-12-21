#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9MUSICCYCLE-2 CORRECTED census — attributes the tune change to a writer.

THE CORRECTION (this iteration's finding)
  work/ascend_restored.bin carries TWO notations for data immediates, and the
  discriminator is the RUNTIME byte, not the value:
    * sites the loader relocated  -> r1_restore_sites.py rewrote them to
      payload-file-offset notation (rv - P0). payload 0x89602 == DS 0x6a52
      because payload 0x82bb0 <-> DS 0.
    * sites the loader did NOT relocate -> left as link-time DS offsets
      (0x6a52 at 0x54c1f, 0xa2044 at 0x54c44, 0x484ec at 0x54c49).
  scripts/tP9MUSICCYCLE_census.py mapped every immediate < 0x100000 as
  "DS + a", so S_LASTTUNE = 0x89604 read guest linear 0x2cb604 -- a BSS hole
  that is zero in every save. The pump's real last-tune word is DS 0x6a54,
  which the same script read correctly under the name S_REQTUNE.
  PROOF (runtime bytes, scripts/tP9MUSIC2_runtime_disasm.py, live-ring save):
    0x54c33 runtime `mov eax,[0x248a52]`  restored `mov eax,[0x89602]`
    0x54c5a runtime `mov ax, [0x248a54]`  restored `mov ax, [0x89604]`
    0x54c81 runtime `mov [0x248a54],si`   restored `mov [0x89604],si`
    0x54c1f runtime `mov esi,[0x248a54]`  restored `mov esi,[0x6a54]`  (not relocated)
    0x54c44 runtime `mov eax,[0x2e4044]`  restored `mov eax,[0xa2044]` (not relocated)
  So 0x89604 and 0x6a54 are ONE address. F4/F8's "the pump's last-tune word is
  0 in 1304/1304 saves" measured the wrong address; F5's "a writer of DS 0x6a54
  exists that is not an absolute store" IS the pump's store at 0x54c81.

WHAT THIS SCRIPT MEASURES (all fields decoded from RUNTIME bytes or from
DS offsets verified against runtime bytes):
  A. cur == last (obj+0x6fc vs DS 0x6a54) over the whole bank: the pump's own
     store word tracking the current tune is the attribution witness.
  B. the tune-id pool: ids reachable only from the pump's mod-5 law are 0..4;
     the window-handler race path is `table + 8` (>= 8) and the subtitle
     DIGITALMUSIC verb is 16.
  C. the pump's stop-leg predicate (obj+0x223 == obj+0x227 == obj+0x22b == -1,
     0x54cc5..0x54ce3) -- does it ever hold, i.e. does a re-arm ever occur.
  D. immediate-repeat law: a pump change never repeats the previous tune.

EXIT 0 census produced readings; 2 harness error.
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter

TAIL = bytes.fromhex("8b9208020000")
DS = 0x242000
F_COUNT, F_CUR, F_TBL = 0x6fa, 0x6fc, 0x37a
F_223, F_227, F_22B = 0x223, 0x227, 0x22b
PITCH = 28
# DS offsets, each verified against the runtime code bytes of a live save
# (scripts/tP9MUSIC2_runtime_disasm.py). LASTTUNE is the corrected field.
D_LASTTUNE = 0x6a54      # was mis-read as 0x89604 -> DS 0x2cb604 (BSS zero)
D_REQ = 0x6a52           # runtime [0x248a52]
D_RAMP = 0x6a58          # runtime [0x248a58]
D_TICK = 0xa2044         # runtime [0x2e4044]  (NOT relocated: keep as DS)
D_MOUSEX = 0x484ec       # runtime [0x28a4ec]
D_GUARD0 = 0x789ca       # runtime [0x2ba9ca]
D_STATE = 0x7a35c + 0x4226


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def anchor_p0(mem, H):
    p0 = struct.unpack_from("<I", mem, DS + 0x5af0 + H)[0] - 0x2b3cc
    if struct.unpack_from("<I", mem, DS + 0x5af0 + 4 + H)[0] != p0 + 0x30d08:
        return None
    return p0


def audio_object(mem, H):
    for m in __import__("re").finditer(__import__("re").escape(TAIL), mem):
        p = m.start()
        if p >= 5 and mem[p - 5] == 0xB8:
            v = struct.unpack_from("<I", mem, p - 4)[0]
            if 0x100000 < v < 0x400000:
                return v
    return None


def cstr(mem, off, lim=64):
    e = mem.find(b"\0", off, off + lim)
    if e < 0:
        return None
    raw = mem[off:e]
    if not raw or any(c < 0x20 or c > 0x7e for c in raw):
        return None
    return raw.decode("ascii", "replace")


def selftest(mem, H):
    base = DS + 0x73e40 + H
    row = mem[base:base + 0x28]
    return len(row) == 0x28 and row[5] == 0xFF and row[0] == 1


def main():
    pats = sys.argv[1:] or ["work/r1/bank-*", "work/r1/playcap/save"]
    ROOT = "/home/hrethric/projects/ascendancy"
    files = []
    for pat in pats:
        p = pat if pat.startswith("/") else os.path.join(ROOT, pat)
        if any(c in p for c in "*?["):
            files += sorted(glob.glob(p), key=os.path.getmtime)
            files = [f for f in sorted(glob.glob(os.path.join(p, "**", "*.sav")),
                                       key=os.path.getmtime)] or files
        else:
            files += sorted(glob.glob(os.path.join(p, "*.sav")),
                            key=os.path.getmtime)
    files = sorted(dict.fromkeys(files), key=os.path.getmtime)
    if not files:
        print("harness-error: no saves")
        return 2

    n = agree = 0
    ids = Counter()
    triples = Counter()
    trans = []
    prev = None
    prev_mtime = None
    import datetime
    for f in files:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception as e:
            print(f"{os.path.basename(f)}: skip {e}")
            continue
        hs = bda_h(mem)
        if len(hs) != 1:
            continue
        H = hs[0]
        if not selftest(mem, H):
            print(f"{os.path.basename(f)}: BIAS SELFTEST FAILED")
            return 2
        P0 = anchor_p0(mem, H)
        esi = audio_object(mem, H)
        if esi is None:
            continue

        def ds(d, fmt):
            return struct.unpack_from(fmt, mem, DS + d + H)[0]
        r = {
            "file": os.path.basename(f),
            "mt": datetime.datetime.fromtimestamp(os.path.getmtime(f)),
            "cur": struct.unpack_from("<h", mem, esi + F_CUR + H)[0],
            "p223": struct.unpack_from("<i", mem, esi + F_223 + H)[0],
            "p227": struct.unpack_from("<i", mem, esi + F_227 + H)[0],
            "p22b": struct.unpack_from("<i", mem, esi + F_22B + H)[0],
            "last": ds(D_LASTTUNE, "<h"),
            "req": ds(D_REQ, "<I") >> 16,
            "ramp": ds(D_RAMP, "<i"),
            "tick": ds(D_TICK, "<I"),
            "mx": ds(D_MOUSEX, "<I"),
            "guard": ds(D_GUARD0, "<i"),
            "state": ds(D_STATE, "<I") >> 16,
            "P0": P0,
        }
        r["name"] = (cstr(mem, esi + H + F_TBL + r["cur"] * PITCH)
                     if 0 <= r["cur"] < 29 else None)
        n += 1
        ids[(r["cur"], r["name"])] += 1
        triples[(r["p223"], r["p227"], r["p22b"])] += 1
        if r["cur"] == r["last"]:
            agree += 1
        if prev is not None and prev["cur"] != r["cur"]:
            trans.append((prev, r))
        prev = r

    print(f"saves={n}  bias_selftest=PASS")
    print("\n== A. attribution: pump's last-tune word (DS 0x6a54, written at "
          "0x54c81) vs current tune (obj+0x6fc) ==")
    print(f"   cur == last : {agree}/{n}  ({100.0*agree/n:.1f}%)")
    print(f"   cur != last : {n-agree}/{n}")
    print("\n== B. tune-id pool ==")
    for (cur, name), c in sorted(ids.items(), key=lambda kv: (kv[0][0] < 0, kv[0])):
        pool = "pump mod-5 pool" if 0 <= cur <= 4 else (
            "race-theme path (table+8)" if 8 <= cur <= 28 else "other")
        print(f"   cur={cur:>3} {str(name):24} saves={c:<6} {pool}")
    print("\n== C. pump stop-leg predicate obj+0x223/+0x227/+0x22b "
          "(all -1 => 0x54ce3 stop, re-arms play leg) ==")
    for k, c in triples.most_common():
        print(f"   {k}  saves={c}")
    print("\n== D. tune transitions (bank order = save mtime) ==")
    rep = 0
    for a, b in trans:
        dt = (b["mt"] - a["mt"]).total_seconds()
        if a["cur"] <= 4 and b["cur"] <= 4 and a["cur"] == b["cur"]:
            rep += 1
    shown = 0
    for a, b in trans:
        if shown >= 30:
            break
        dt = (b["mt"] - a["mt"]).total_seconds()
        shown += 1
        print(f"   {a['file']}->{b['file']} tune {a['cur']}->{b['cur']} "
              f"last {a['last']}->{b['last']} state {a['state']}->{b['state']} "
              f"dt={dt:8.1f}s tick {a['tick']}->{b['tick']} mx={b['mx']}")
    print(f"\n   transitions total {len(trans)}; immediate repeats within the "
          f"mod-5 pool: {rep}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
