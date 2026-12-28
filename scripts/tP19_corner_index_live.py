#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19-CORNERPROBE — LIVE witness of the vendor's corner-index EXTENT.

THE QUESTION (docs/re/_wip_tP18RACECTRL.md F11). The port paints the
"Exit <ESC>" glyph whenever the cursor is within kCornerProbePx = 24 px of BOTH
edges of a corner — a LABELLED PORT DEFAULT (exitpopup.h:34: "no vendor capture
covers the corner probe"). Its 78x47 glyph, flush to the bottom-right corner at
(562,433)-(639,479), therefore covers 3 of the 7 RACECONTROLS filter slots
(474,442-632,472). The vendor frames show no glyph there (tP18 F11 pixel
census), so the default is too big. The EXTENT is what needs measuring.

THE STATIC ANSWER THIS CONFIRMS (scripts/tP19CORNER_probe.py, same task):
fn_0x54650 0x5473b..0x54783 computes the corner index [core+0x24da8] from
`test X,0` / `cmp X,0x27f` / `test Y,0` / `cmp Y,0x1df` — equality only, no
subtraction, no threshold immediate. Prediction: the index is non-(-1) at
EXACTLY FOUR PIXELS of 640x480: (0,0)=0, (639,0)=1, (0,479)=2, (639,479)=3.

THE LIVE MEASUREMENT: park the pointer at a probe point (RFB->XTEST MOTION
ONLY — a LEFT BUTTON HELD while the index != -1 pops a screen state per
fn_0x549d1..0x54a1c, so clicking is FORBIDDEN here), wait for the ring writer's
next autosave, then read out of the save:

  [DS 0x484ec] u32  MOUSE X          (the sampler's word, tMSG45GESTURE F1)
  [DS 0x484f0] u32  MOUSE Y
  [DS 0x2da4]  u32  core shift-latch guard   (must be 0 or the index is forced -1)
  [core+0x489e] u32 guard 2                  (must be 0)
  [core+0x4226] u16 hi half = screen-stack STATE ID (must be != 0)
  [core+0x24da8] s32 THE CORNER INDEX

Guards are read as CONTROLS: if a guard is nonzero the index would stay -1
regardless of position and the probe is inconclusive, not a refutation.

core obj absolute = DS + 0x7a35c (ships.md:1747 rebase law 0x7a35c -> 0x2bc35c),
DS = 0x242000, so the index is guest-physical 0x2e1104 - member index + H.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP19_corner_index_live.py
"""
import glob
import os
import os.path as P
import struct
import subprocess
import sys
import time
import zipfile

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
RING = P.join(ROOT, "work/r1/playcap/save")
DS = 0x242000
CORE_DS = 0x7A35C          # ships.md:1747 (0x7a35c -> 0x2bc35c guest)
IDX_OFF, X_OFF, Y_OFF = 0x24DA8, 0x484EC, 0x484F0
LATCH_OFF, G2_OFF, STACK_OFF = 0x24DA4, 0x489E, 0x4226
NAMES = {-1: "NOT-IN-A-CORNER", 0: "TOP-LEFT", 1: "TOP-RIGHT",
         2: "BOTTOM-LEFT", 3: "BOTTOM-RIGHT"}


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA shift not unique ({hs})")
    return mem, hs[0]


def ring_files():
    """name -> mtime. The ring REUSES filenames (0..60.sav cyclically), so a
    set difference can never see a new capture — the baseline must be the
    mtime of each name (measured this task: the first sweep read no new save
    for any probe because `ring_files() - before` was always empty)."""
    out = {}
    for f in glob.glob(P.join(RING, "*.sav")):
        try:
            out[f] = os.path.getmtime(f)
        except OSError:
            pass
    return out


def newest_readable(before):
    """Newest .sav whose mtime advanced past its baseline entry and which
    actually opens (the writer churns one every ~10 s, so the newest can be
    mid-write -> BadZipFile)."""
    cur = ring_files()
    fresh = [f for f, m in cur.items() if m > before.get(f, 0) + 0.05]
    for f in sorted(fresh, key=lambda p: cur[p], reverse=True):
        try:
            with zipfile.ZipFile(f) as z:
                z.read("Memory")
            return f
        except Exception:
            continue
    return None


def read_fields(path):
    mem, H = save_mem(path)
    core = DS + CORE_DS + H
    idx = struct.unpack_from("<i", mem, core + IDX_OFF)[0]
    mx = struct.unpack_from("<I", mem, DS + X_OFF + H)[0]
    my = struct.unpack_from("<I", mem, DS + Y_OFF + H)[0]
    latch = struct.unpack_from("<i", mem, core + LATCH_OFF)[0]
    g2 = struct.unpack_from("<I", mem, core + G2_OFF)[0]
    stack = struct.unpack_from("<I", mem, core + STACK_OFF)[0]
    return dict(idx=idx, mx=mx, my=my, latch=latch, g2=g2,
                state=stack >> 16, stack=stack)


def move(x, y):
    return subprocess.run(
        [sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"), "move",
         str(x), str(y)], capture_output=True, text=True, timeout=30)


# Probe points. The static law predicts the index ONLY at the four exact
# corners; the port's 24 px default predicts it across the whole 24x24 box,
# which is what swallows race slots 5-7 (slot 7 = 611,449-627,465).
PROBES = [("park", 200, 400, -1),
          ("br_exact", 639, 479, 3),
          ("br_in1", 638, 478, -1),
          ("br_in2", 637, 477, -1),
          ("br_in6", 633, 473, -1),
          ("slot7_c", 619, 457, -1),      # the port's failing probe (tP18 F11)
          ("br_in20", 620, 460, -1),
          ("x_exact_y_off", 639, 460, -1),
          ("y_exact_x_off", 620, 479, -1),
          ("tl_exact", 0, 0, 0),
          ("tr_exact", 639, 0, 1),
          ("bl_exact", 0, 479, 2),
          ("park_again", 200, 400, -1)]

print(f"{'probe':16s} {'sent':>9s}  {'save':>8s} {'mouseX':>7s} {'mouseY':>7s} "
      f"{'IDX':>4s} {'->':>14s}  guards(latch,g2,state)  pred  ok")
rows = []
for name, x, y, pred in PROBES:
    before = ring_files()
    r = move(x, y)
    if r.returncode != 0:
        print(f"{name:16s} move FAILED rc={r.returncode} {r.stderr.strip()[:80]}")
        continue
    path = None
    deadline = time.time() + 45
    while time.time() < deadline and path is None:
        time.sleep(2.0)
        path = newest_readable(before)
    if path is None:
        print(f"{name:16s} no new autosave within 45 s — inconclusive")
        continue
    f = read_fields(path)
    ok = "YES" if f["idx"] == pred else "NO"
    guards_ok = (f["latch"] == 0 and f["g2"] == 0 and f["state"] != 0)
    rows.append((name, x, y, pred, f, ok, guards_ok))
    print(f"{name:16s} {x:4d},{y:4d}  {P.basename(path):>8s} "
          f"{f['mx']:7d} {f['my']:7d} {f['idx']:4d} {NAMES.get(f['idx'],'?'):>14s}  "
          f"{f['latch']:5d},{f['g2']:4d},{f['state']:4d}      {pred:4d}  {ok}"
          f"{'' if guards_ok else '   <- GUARD NONZERO: inconclusive'}")

print("\nREAD: 'IDX' is [core+0x24da8], the vendor's corner index, read from the")
print("autosave taken AFTER the pointer was parked at 'sent'. mouseX/mouseY are")
print("the game's own sampler words [DS 0x484ec]/[0x484f0] — they confirm the")
print("motion landed where it was sent. Static prediction (tP19CORNER_probe.py")
print("F1): index != -1 at the FOUR exact corner pixels ONLY.")
n_ok = sum(1 for r in rows if r[5] == "YES")
n_g = sum(1 for r in rows if r[6])
print(f"\n{n_ok}/{len(rows)} probes match the exact-pixel prediction; "
      f"{n_g}/{len(rows)} have all three guards clean (conclusive).")
