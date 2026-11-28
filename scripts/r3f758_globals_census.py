#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tAI-LAUNCH: corpus readout of the FUN_0003f758 branch-1 gate operands.

ZERO CAPTURE: offline over existing .sav files.

Laws (all banked): DS-seg linear = B + 0x82bb0 + X (r1_slot.py header,
OQ-011); turn clock u32 DS+0x12e10 (r1_slot); planet heap records via
r1_income_law.find_records; owner byte rb+0x57 (t248); slot array ptr
[p+0x10] stride 4 u8 item at +1, count word [p+0x1a] (disasm 0x3958c read
verbatim this session); research ownership mask = BYTE3 of dword at
row_base + 0x7478b-2? NO — verbatim from 0x3f7d7: dword [eax*5*16... ]
simply: dword at 0x7478b + idx*75, tested >>24 (t105 banked: row0
0x0f000000, base candidates resolved to 0x7478b runtime).

Operands (disasm work/ai_3f758_disasm.txt verbatim):
  ds:0x741b5  BYTE  tech index whose ownership gates the Shipyard queue
  ds:0x13bc1  BYTE3 (i.e. byte at 0x13bc4)  early-game gate (turn<=0xaa
              path requires ==2)
  ds:0x12e10  turn
Also census: per-save count of planets owning item 22 (Shipyard) by owner,
and the FIRST save where any AI owner (owner!=0) has item 22, to corroborate
that the vendor AI acquires yards early.

Exit codes: 0 ran with findings, 1 ran negative, 2 harness error.
"""
import os, struct, struct as st, sys, glob, zipfile, collections, json

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_income_law as IL
from r1_sav_scan import build_anchors, find_base

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OFF = 0x82bb0

def candidates():
    dirs = []
    r1 = os.path.join(ROOT, "work", "r1")
    for name in sorted(os.listdir(r1)):
        d = os.path.join(r1, name, "save")
        if os.path.isdir(d):
            dirs.append((os.path.join(r1, name), d))
    pc = os.path.join(r1, "playcap")
    if os.path.isdir(pc):
        for name in sorted(os.listdir(pc)):
            d = os.path.join(pc, name, "save")
            if os.path.isdir(d):
                dirs.append((os.path.join(pc, name), d))
    return dirs

def main():
    pay_path = os.path.join(ROOT, "work", "ascend_payload.bin")
    if not os.path.isfile(pay_path):
        print("harness: no payload", file=sys.stderr); return 2
    pay = open(pay_path, "rb").read()
    anch = build_anchors(pay)

    b741 = collections.Counter()
    b13bc4 = collections.Counter()
    pairs = collections.Counter()
    yard_first = {}          # run -> (turn, owner, planet)
    yard_hist = collections.Counter()   # (owner class) -> planets with item22
    n_slots = 0; n_ingame = 0
    seen_content = set()
    CAP_PER_DIR = 40
    for run, savedir in candidates():
        files = sorted(glob.glob(os.path.join(savedir, "*.sav")),
                       key=os.path.getmtime)
        run_base = None   # heap is stable within one run dir (t340 law)
        n_in_dir = 0
        for sp in files:
            if n_in_dir >= CAP_PER_DIR:
                break
            try:
                mem = zipfile.ZipFile(sp).read("Memory")
            except Exception:
                continue
            h = hash(mem)
            if h in seen_content:
                continue
            seen_content.add(h)
            n_in_dir += 1
            if run_base is None:
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
            B = run_base
            base = B + OFF
            turn = struct.unpack_from("<I", mem, base + 0x12e10)[0]
            if turn > 20000:   # cached base went stale (heap moved mid-run)
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
                base = run_base + OFF
                turn = struct.unpack_from("<I", mem, base + 0x12e10)[0]
            if not (turn > 0):
                continue
            n_slots += 1
            n_ingame += 1
            t1b5 = mem[base + 0x741b5]
            t13bc4 = mem[base + 0x13bc4]
            b741[t1b5] += 1
            b13bc4[t13bc4] += 1
            pairs[(t1b5, t13bc4)] += 1
            # item-22 ownership census
            try:
                recs = IL.find_records(mem)
            except Exception:
                recs = []
            for rec in recs:
                rb = rec if isinstance(rec, int) else rec[0]
                owner = mem[rb + 0x57]
                if owner == 0xFF:
                    continue
                cnt = st.unpack_from("<H", mem, rb + 0x1a)[0]
                if cnt == 0 or cnt > 200:
                    continue
                try:
                    # banked slot-array law: [rb+0x10] + 0x88 (r1_* family)
                    arrp = struct.unpack_from("<I", mem, rb + 0x10)[0] + 0x88
                except Exception:
                    continue
                if not (0 < arrp < len(mem) - cnt*4):
                    continue
                for i in range(cnt):
                    if mem[arrp + i*4 + 1] == 22:
                        key = "AI" if owner != 0 else "player"
                        yard_hist[key] += 1
                        if owner != 0 and (run not in yard_first or turn < yard_first[run][0]):
                            name = mem[rb+0x24:mem.index(b"\x00", rb+0x24)].decode("cp437","replace")
                            yard_first[run] = (turn, owner, name)
                        break
    print(f"slots scanned={n_slots} in-game={n_ingame}")
    print("ds:0x741b5 histogram:", dict(b741))
    print("ds:0x13bc4 histogram:", dict(b13bc4))
    print("pair (741b5,13bc4):", dict(pairs))
    print("planets-with-item22 by owner class:", dict(yard_hist))
    for run, (t, o, nm) in sorted(yard_first.items(), key=lambda kv: kv[1][0]):
        print(f"first AI yard: run={os.path.basename(run)} t={t} owner={o} {nm}")
    return 0

if __name__ == "__main__":
    sys.exit(main())
