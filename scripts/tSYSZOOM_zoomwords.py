#!/usr/bin/env python3
"""t631-SYSZOOM: census the BatModeWnd zoom-word family over banked saves.

WHY THIS EXISTS. The t631-SYSZOOM assignment (docs/STATE.md) says the vendor's
sprite scale is "16384*[win+0x4f1a]/depth". The disassembly agrees that the
NUMERATOR is [win+0x4f1a]:

    0x1c5a3  fld  DWORD PTR [ecx+0x4f1a]     ; NUMERATOR (not +0x4f16!)
    0x1c5ae  fmul DWORD PTR ds:0x83052       ; * 16384.0
    0x1c5d7  fdiv DWORD PTR [item+0x2f]      ; / item depth
    0x1c76f  fistp QWORD [esp+0x100] -> 0x1c77d mov [esi+0xf],eax   ; scale16

but t631-SYSARTFLICKER F2 MEASURED [win+0x4f1a] = 7300.080566 as the zoom
handler's UPPER CLAMP (0x1ceeb fcomp [ebx+0x4f1a] / 0x1cef6 mov eax,[ebx+0x4f1a]
/ 0x1cefc mov [ebx+0x4f16],eax) while the LIVE zoom [win+0x4f16] = 7051.628906.
Two different words, two different values. So either

  (a) the two words are equal in every save and the sprite scale tracks the
      live zoom (the port's sysFieldSpriteScale = 0.25*zs is right), or
  (b) they differ, and the sprite numerator is a CONSTANT the zoom pump never
      writes -> sprites do NOT magnify with zoom at all.

This script settles it, and re-checks the FOCAL-4a one-point ratio R/zoom
(0x1cda0: R = 2*zoom*cos(0.5*deg2rad*[win+0x4f26])) across every save that has
a resident camera, since a ratio measured on saves that all hold ONE zoom value
is a one-point law.

Addressing is the tSYSVIEWBANK-1-CORRECTED window block (docs/re/
_wip_tSYSVIEWBANK1.md F1/F5, scripts/tSYSARTFLICKER_zoomclamp.py:36-100): data
segment slide H by the (639,479,640,480)+"DATA" signature, then a u32 view with
cap==0x80 / cnt<=0x80 / nebula-toggle==0xFFFFFFFF, base = 4*i.
"""
import glob
import os
import struct
import sys
import zipfile

import numpy as np

DS = 0x242000
SIG_OFF = 0x48518
CAP_OFF = 0x1d2e
CNT_OFF = 0x1d32
NEBTOG_OFF = 0x504a
MAGIC_OFF = 0x0

# (name, offset) -- every word the zoom/scale laws read.
WORDS = [
    ("focal_4e6e", 0x4E6E),   # lower clamp AND the 0x53374 pinhole focal
    ("near_4e72", 0x4E72),    # item depth-near cull (0x1c518)
    ("far_4e76", 0x4E76),     # item depth-far cull  (0x1c52e)
    ("lo_4f0e", 0x4F0E),      # 0x1ce0f: 0.5*R - zoom
    ("hi_4f12", 0x4F12),      # 0x1cdf7: 0.5*UPPER + zoom
    ("zoom_4f16", 0x4F16),    # LIVE ZOOM (pump 0x1cecc, init 0x1d37e)
    ("num_4f1a", 0x4F1A),     # sprite-scale numerator + upper clamp
    ("seed_4f26", 0x4F26),    # R seed, INTEGER (fild at 0x1cda6, init 35)
    ("R_4f2a", 0x4F2A),       # R = 2*zoom*cos(0.5*deg2rad*seed)
]
FLOATS = {"focal_4e6e", "near_4e72", "far_4e76", "lo_4f0e", "hi_4f12",
          "zoom_4f16", "num_4f1a", "R_4f2a"}


def find_saves(paths):
    out = []
    for p in paths:
        if os.path.isdir(p):
            out += sorted(glob.glob(os.path.join(p, "**", "*.sav"),
                                    recursive=True))
        else:
            out.append(p)
    return out


def slide(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def main(paths):
    savs = find_saves(paths)
    if not savs:
        print("harness-error: no saves")
        return 2
    rows = []
    for p in savs:
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception as exc:  # noqa: BLE001
            print(f"  SKIP {os.path.basename(p)} ({exc})")
            continue
        h = slide(mem)
        if h is None:
            continue
        a = np.frombuffer(mem, dtype=np.uint8)
        n = len(a)

        def u32(off):
            return np.frombuffer(mem, dtype="<u4", offset=off,
                                 count=(n - off) // 4)
        cap, cnt, tog = u32(CAP_OFF), u32(CNT_OFF), u32(NEBTOG_OFF)
        m = min(len(cap), len(cnt), len(tog), n - NEBTOG_OFF - 4)
        cand = np.flatnonzero((cap[:m] == 0x80) & (cnt[:m] <= 0x80) &
                              (tog[:m] == 0xFFFFFFFF))
        for c in cand:
            base = 4 * int(c)
            if base + NEBTOG_OFF + 4 > n:
                continue
            magic = struct.unpack_from("<I", mem, base + MAGIC_OFF)[0]
            vals = {}
            for name, off in WORDS:
                if base + off + 4 > n:
                    vals = None
                    break
                raw = struct.unpack_from("<I", mem, base + off)[0]
                vals[name] = (struct.unpack("<f", struct.pack("<I", raw))[0]
                              if name in FLOATS else raw)
            if not vals:
                continue
            z = vals["zoom_4f16"]
            # plausibility: a camera, not an arbitrary object with the magic
            if not (100.0 < z < 1e6 and 100.0 < vals["focal_4e6e"] < 1e6):
                continue
            rows.append((os.path.basename(p), base, magic, vals))
    if not rows:
        print("NO camera object resident in any save")
        return 1

    print(f"scanned {len(savs)} saves -> {len(rows)} resident camera objects\n")
    groups = {}
    for name, base, magic, vals in rows:
        key = tuple(round(vals[k], 6) for k, _ in WORDS)
        groups.setdefault(key, []).append(name)
    print("distinct camera word-sets:")
    for key, files in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        vals = dict(zip([k for k, _ in WORDS], key))
        z = vals["zoom_4f16"]
        print(f"  {len(files):4d} save(s)  e.g. {files[0]}"
              + (f" .. {files[-1]}" if len(files) > 1 else ""))
        for k, off in WORDS:
            print(f"      +{off:#06x} {k:<11} = {vals[k]:.6f}")
        print(f"      num_4f1a / zoom_4f16 = {vals['num_4f1a']/z:.6f}"
              f"   (1.000000 => sprites DO scale with the live zoom)")
        print(f"      R_4f2a / zoom_4f16   = {vals['R_4f2a']/z:.6f}")
        print(f"      zoom / focal         = {z/vals['focal_4e6e']:.6f}")
    zs = sorted({round(r[3]["zoom_4f16"], 6) for r in rows})
    print(f"\nDISTINCT LIVE ZOOM VALUES over all saves: {len(zs)}")
    for v in zs[:60]:
        print(f"   {v:.6f}")
    if len(zs) < 2:
        print("=> ONE distinct zoom only: R/zoom and num/zoom remain ONE-POINT "
              "measurements (FOCAL-4a seam stays open).")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:] or ["work/r1/playcap/save"]))
