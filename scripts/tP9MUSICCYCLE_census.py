#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9MUSICCYCLE_census.py — measure the vendor's music-tune state across banked
save states: which tune was loaded, and whether the in-game tune-ADVANCE driver
(FUN_00054650's music block 0x54ba8..0x54c88) is the thing that put it there.

Static basis (work/ascend_restored.bin, scripts/t442_disasm.py; docs/re/
_wip_tP9MUSICCYCLE.md):
  FUN_00054650 (the per-main-loop-pass core pump, reached from 0x217b3 —
  docs/re/flowmap-eventpopup.md:36) contains a music block:
    0x54ba8 gate [obj+0x223]==-1 ; 0x54bb5 gate [obj+0x22b]==0
    0x54bc3 gate [obj+0x227]==0  (NOT playing; 0x4f99b sets -1 on play,
                                  0x4f9bc sets 0 on stop)
    0x54bd0 gate state id [core+0x4226]>>16 not in {6,7,13}
    0x54bf4 explicit-request leg: req=[0x6a52]>>16, guard [req*28+0x789ca]!=0
            -> tune = WORD[0x6a54]
    0x54c33 auto-pick leg: cand = ([0xa2044]tick + [0x484ec]mouseX)/5 mod 5;
            if cand == WORD[0x89604] then cand = (last+1) mod 5
    0x54c7c RESOLVER: mov eax,0x78638; call 0x4f86c (play tune)
    0x54c81 WORD[0x6a54] = si     <-- THE ONLY WRITER OF last-tune IN THE IMAGE
      (work/ascend_restored.bin renders this immediate as 0x89604; same address,
      payload 0x82bb0 <-> DS 0 -- see the CORRECTED note below)
  The audio object's tune id is WORD[obj+0x6fc] (written at 0x4f9aa by
  FUN_0004f86c on every play, whatever the caller), and the tune NAME is
  obj + 0x37a + tuneid*28 (t440 F1/F4, ZERO-based, bound WORD[obj+0x6fa]==29).

COORDINATE LAW (validated by this script, see --selftest): the disasm's
data-segment immediates (0x6a52, 0x89604, 0xa2044, 0x7885f, ...) map to guest
LINEAR 0x242000 + ds_off, and a guest LINEAR L lives at Memory-member offset
L + H (H from the BDA signature) — same law as docs/re/_wip_t440.md F3.

EXIT: 0 = census produced readings (the census is descriptive; the pool-law
      check on WORD[obj+0x6fc] is what can fail); 1 = a tune id left the
      0..28 table bound; 2 = harness error.
"""
import argparse, glob, os, re, struct, sys, zipfile

TAIL = bytes.fromhex("8b9208020000")   # mov edx,[edx+0x208] (t440 anchor)
DS = 0x242000                          # data-segment linear base
F_COUNT, F_CUR, F_TBL, F_PLAYING, F_223, F_22B, F_20B = (
    0x6fa, 0x6fc, 0x37a, 0x227, 0x223, 0x22b, 0x20b)
PITCH = 28
# CORRECTED 2026-12-21 (tP9MUSICCYCLE-2, docs/re/_wip_tP9MUSICCYCLE.md F9).
# S_LASTTUNE was 0x89604, a value taken from work/ascend_restored.bin, where
# r1_restore_sites.py rewrites loader-relocated data immediates into
# payload-file-offset notation. 0x89604 and 0x6a54 are THE SAME ADDRESS
# (payload 0x82bb0 <-> DS 0): the runtime bytes at the pump read
# `mov ax,[0x248a54]` / `mov [0x248a54],si` at 0x54c5a/0x54c81 where the
# restored image shows 0x89604 (proof: scripts/tP9MUSIC2_runtime_disasm.py).
# Mapping 0x89604 through the DS law below lands on guest linear 0x2cb604, a BSS
# hole that is zero in every save -- which is what produced the earlier
# "the pump's last-tune word is 0 in 1304/1304 saves, therefore the pump is
# dormant" verdict. It is not dormant. S_REQ likewise: 0x89602 == DS 0x6a52.
# RULE: never map a restored-image immediate >= 0x82bb0 through DS + a; decode
# data immediates from the save's runtime code bytes instead.
S_LASTTUNE, S_TICK, S_MOUSEX = 0x6a54, 0xa2044, 0x484ec
S_REQ, S_REQTUNE, S_RAMP, S_GUARD0 = 0x6a52, 0x6a54, 0x6a58, 0x789ca


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def audio_object(mem, H):
    for m in re.finditer(re.escape(TAIL), mem):
        p = m.start()
        if p >= 5 and mem[p - 5] == 0xB8:
            v = struct.unpack_from("<I", mem, p - 4)[0]
            if 0x100000 < v < 0x400000:
                return v
    return None


def cstr(mem, off, lim=64):
    if off < 0 or off + 1 >= len(mem):
        return None
    e = mem.find(b"\0", off, off + lim)
    if e < 0:
        return None
    raw = mem[off:e]
    if not raw or any(c < 0x20 or c > 0x7e for c in raw):
        return None
    return raw.decode("ascii", "replace")


def read(mem, H, esi):
    def lin(a):
        return (a if a >= 0x100000 else DS + a) + H

    def g(a, fmt):
        return struct.unpack_from(fmt, mem, lin(a))[0]
    r = {
        "obj": esi,
        "count": g(esi + F_COUNT, "<H"),
        "cur": g(esi + F_CUR, "<h"),
        "playing": g(esi + F_PLAYING, "<i"),
        "f223": g(esi + F_223, "<i"),
        "f22b": g(esi + F_22B, "<i"),
        "f20b": g(esi + F_20B, "<i"),
        "last": g(S_LASTTUNE, "<h"),
        "tick": g(S_TICK, "<I"),
        "msex": g(S_MOUSEX, "<I"),
        "req": g(S_REQ, "<h"),
        "reqtune": g(S_REQTUNE, "<h"),
        "ramp": g(S_RAMP, "<i"),
        "guard0": g(S_GUARD0, "<i"),
        # core state id: the pump loads the ADDRESS 0x7a35c (not a pointer
        # deref), so the id is the high half of the dword at DS 0x7a35c+0x4226
        # (ships.md S56).
        "state": g(0x7a35c + 0x4226, "<I") >> 16,
    }
    r["name"] = (cstr(mem, esi + H + F_TBL + r["cur"] * PITCH)
                 if 0 <= r["cur"] < 29 else None)
    return r


def selftest(mem, H):
    """Bias validation: the OQ-014 item table at ds 0x73e40, stride 0x28,
    IND@0 RES@+1 PROS@+2 MPOP@+3 UPOP@+4 REQUIRES@+5."""
    base = DS + 0x73e40 + H
    row = mem[base:base + 0x28]
    ok = (len(row) == 0x28 and row[5] == 0xFF and row[0] == 1)
    return ok, row[:8].hex()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--saves", default="work/r1/bank-*")
    ap.add_argument("--limit", type=int, default=0, help="0 = all")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()
    dirs = sorted(glob.glob(args.saves)) if any(c in args.saves for c in "*?[") \
        else [args.saves]
    files = []
    for d in dirs:
        files += sorted(glob.glob(os.path.join(d, "*.sav")), key=os.path.getmtime)
    if args.limit:
        files = files[-args.limit:]
    if not files:
        print(f"harness-error: no .sav under {args.saves}")
        return 2
    bad, n = 0, 0
    seen, trans, pump_credit = {}, [], 0
    prev = None
    for f in files:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception as e:
            print(f"{os.path.basename(f)}: harness-error {e}")
            return 2
        hs = bda_h(mem)
        if len(hs) != 1:
            print(f"{os.path.basename(f)}: H ambiguous {hs}")
            return 2
        H = hs[0]
        esi = audio_object(mem, H)
        if esi is None:
            print(f"{os.path.basename(f)}: audio object not found")
            return 2
        ok, hx = selftest(mem, H)
        if not ok:
            print(f"{os.path.basename(f)}: BIAS SELFTEST FAILED item-row={hx}")
            return 2
        r = read(mem, H, esi)
        n += 1
        if not (-1 <= r["cur"] <= 28):
            bad += 1
        seen.setdefault((r["cur"], r["name"]), 0)
        seen[(r["cur"], r["name"])] += 1
        if prev is not None and prev["cur"] != r["cur"]:
            trans.append((os.path.basename(f), prev["cur"], r["cur"],
                          prev["last"], r["last"], prev["state"], r["state"]))
            if r["last"] == r["cur"]:
                pump_credit += 1
        if not args.quiet:
            print(f"{os.path.basename(f):>10} cur={r['cur']:<3} {str(r['name']):26} "
                  f"last={r['last']:<3} play={r['playing']:<3} state={r['state']:<3} "
                  f"f223={r['f223']:<3} f22b={r['f22b']:<2} req={r['req']:<3} "
                  f"reqtune={r['reqtune']:<3} guard0={r['guard0']:<3} "
                  f"tick={r['tick']} mx={r['msex']}")
        prev = r
    print(f"\nsaves={n} bias_selftest=PASS tune_ids_out_of_table_bound={bad}")
    print("tune id -> name (decoded from each save's OWN loaded table "
          "obj+0x37a+id*28), saves:")
    for (cur, name), c in sorted(seen.items(), key=lambda kv: (kv[0][0] < 0, kv[0])):
        print(f"   cur={cur:>3} {str(name):26} saves={c}")
    print(f"\ntune-id TRANSITIONS between consecutive saves: {len(trans)}")
    for t in trans[:25]:
        print(f"   {t[0]}: tune {t[1]} -> {t[2]}   last-tune {t[3]} -> {t[4]}   "
              f"state {t[5]} -> {t[6]}")
    attributed = sum(1 for t in trans if t[4] == t[2])
    print(f"transitions where the pump's OWN last-tune word (DS 0x6a54, sole "
          f"writer 0x54c81) matches the new tune: {attributed}/{len(trans)}")
    print("VERDICT " + ("PASS (census complete)" if bad == 0 else
                        "FAIL: tune id outside the 0..28 table bound"))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
