#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18-HOTFACE-RACECONTROLS — census instrument for the RACECONTROLS strip.

Question: do the seven RACEnCONTROL sub-slots (windows.txt ln429-435, children
of the TYPE 3 RACECONTROLS strip ln415-435, rect 474,442-632,472, STATE
"3 1 7 13") have a HOVER FACE?

GEOMETRY (windows.txt verbatim, NOT the y=50..290 guess in the tasking):
  strip        474,442-632,472   SHAPEFRAME 19   SENDMESSAGE 62
  RACE1CONTROL 479,449-495,465   bit 1
  RACE2CONTROL 501,449-517,465   bit 2      (pitch 22, 17 px wide inclusive,
  ...                            ...         5 px gaps at 496..500 etc.)
  RACE7CONTROL 611,449-627,465   bit 64

WHY A DIFF-BASED CENSUS AND NOT A PALETTE CENSUS ALONE: the slots are NOT flat
navy fills. t425b FACE FAMILY LAW (docs/re/_wip_t425.md F5) measured slot i as
FIVE 1starmap records at base 20+5i: +0 dark 16x16, +1 brighter 16x16,
+2 dark+idx103 OUTLINE 17x17, +3 brighter+outline 17x17, +4 GREY 16x16; the
vendor paints +2 when the race is VISIBLE and +4 when FILTERED. So a hover face
here can be any of four mechanisms and a navy->teal count alone would miss all
of them. This instrument therefore reports, per slot:
  n242 n150 n202   palette counts (cold navy / hot teal / hot purple)
  DIFF                 px changed vs the cold reference frame
  TOPCH                the 4 most-changed colours (cold->hot, counts)
  LUM                  mean luminance (the +1/+3 "brighter tone" members are a
                       LUMINANCE change, not a hue change — t425b measured
                       visible 82.8..149.8 vs hidden 23.2)
so a brighter-tone swap, an outline on/off, a flat fill swap, or nothing at all
are all distinguishable from one frame pair.

usage: tP18RACECTRL_census.py REF_FRAME FRAME [FRAME ...]
"""
import sys
import numpy as np
from PIL import Image

ORIGIN = (80, 100)  # t250: root 800x600, game frame at +80+100
STRIP = (474, 442, 632, 472)
SLOTS = [(479 + 22 * i, 449, 495 + 22 * i, 465) for i in range(7)]
PAL = {242: (12, 32, 48), 150: (16, 69, 77), 202: (77, 60, 85)}
TOL = 6  # live x11 colour drift +-1 (tP16 F6)


def crop(path):
    im = Image.open(path).convert("RGB")
    a = np.asarray(im).astype(int)
    if im.size != (640, 480):
        a = a[ORIGIN[1]:ORIGIN[1] + 480, ORIGIN[0]:ORIGIN[0] + 640]
    return a


def close(a, c, tol=TOL):
    return int((np.abs(a - np.array(c)).sum(axis=2) <= tol).sum())


def lum(a):
    return float((a * np.array([0.299, 0.587, 0.114])).sum(axis=2).mean())


def shift_resolve(a):
    """Max-navy shift resolution over the strip (t386 law), 0 or 40."""
    best, bs = None, -1
    for sh in (0, 40):
        s = 0
        for x0, y0, x1, y1 in SLOTS:
            s += close(a[y0 + sh:y1 + sh + 1, x0:x1 + 1], PAL[242])
        # the strip backdrop is chrome, not navy; fall back to total px mass
        if s == 0:
            s = close(a[STRIP[1] + sh:STRIP[3] + sh + 1, STRIP[0]:STRIP[2] + 1],
                      (8, 32, 49))
        if s > bs:
            best, bs = sh, s
    return best


def top_changes(ref, a, n=4):
    """The n most-changed colours in a region, as (cold_rgb, hot_rgb, count)."""
    d = (np.abs(ref - a).sum(axis=2) > TOL)
    if not d.any():
        return []
    keys, counts = np.unique(ref[d].reshape(-1, 3), axis=0, return_counts=True)
    hk = a[d].reshape(-1, 3)
    # pair each changed cold px with its hot counterpart by cold colour mode
    out = []
    for k in keys[np.argsort(-counts)][:n]:
        sel = (np.abs(ref[d] - k).sum(axis=1) <= TOL)
        if sel.sum() == 0:
            continue
        hot = np.median(hk[sel], axis=0).astype(int)
        out.append((tuple(int(v) for v in k), tuple(int(v) for v in hot),
                    int(sel.sum())))
    return out


def census(path, ref):
    a = crop(path)
    sh = shift_resolve(a)
    r = crop(ref)
    out = {"shift": sh, "slots": []}
    for i, (x0, y0, x1, y1) in enumerate(SLOTS, 1):
        z = a[y0 + sh:y1 + sh + 1, x0:x1 + 1]
        zr = r[y0 + sh:y1 + sh + 1, x0:x1 + 1]
        out["slots"].append({
            "name": f"RACE{i}CONTROL",
            "rect": (x0, y0, x1, y1),
            "n242": close(z, PAL[242]),
            "n150": close(z, PAL[150]),
            "n202": close(z, PAL[202]),
            "diff": int((np.abs(zr - z).sum(axis=2) > TOL).sum()),
            "lum": round(lum(z), 1), "lum_ref": round(lum(zr), 1),
            "top": top_changes(zr, z),
            "area": z.shape[0] * z.shape[1],
        })
    # strip backdrop excluding the slots (does the STRIP itself react?)
    back = a[STRIP[1] + sh:STRIP[3] + sh + 1, STRIP[0]:STRIP[2] + 1].copy()
    backr = r[STRIP[1] + sh:STRIP[3] + sh + 1, STRIP[0]:STRIP[2] + 1].copy()
    for (x0, y0, x1, y1) in SLOTS:
        back[y0 - STRIP[1]:y1 - STRIP[1] + 1, x0 - STRIP[0]:x1 - STRIP[0] + 1] = 0
        backr[y0 - STRIP[1]:y1 - STRIP[1] + 1, x0 - STRIP[0]:x1 - STRIP[0] + 1] = 0
    out["backdrop_diff"] = int((np.abs(backr - back).sum(axis=2) > TOL).sum())
    return out


def hue_preserved(cold, hot):
    """True if a CHROMATIC colour keeps its channel ORDERING and gains
    luminance — the signature of a same-hue brighten (tP18 F2), as opposed to a
    hue swap (the 242->150 rail fill) or the mouse arrow's NEUTRAL grey/black
    overlay. The chromaticity gate (max-min channel >= 20 on BOTH sides) is what
    excludes the arrow: (74,40,74)->(189,186,189) passes a naive ordering test
    but is grey paint, not a brightened face."""
    def chroma(c):
        return max(c) - min(c) >= 20
    return (chroma(cold) and chroma(hot) and
            (cold[0] <= cold[1]) == (hot[0] <= hot[1]) and
            (cold[1] <= cold[2]) == (hot[1] <= hot[2]) and
            sum(hot) > sum(cold))


def report(p, c):
    """Print one frame's census, flagging the two candidate hover signatures.
    FACE_CHROMA = hue-preserving brighten (the visible-slot case).
    FACE_NEUTRAL = luminance rise on a NEUTRAL colour (the filtered/grey-slot
      case, t425b: hidden faces are neutral, max-min channel < 1, so a brighten
      there CANNOT be chromatic — it must be detected by luminance alone).
      The mouse arrow is also neutral, so this counter is only trustworthy when
      read together with the px count (the arrow is <=40 px, a face is ~191)."""
    print(f"\n== {p}  shift={c['shift']}  backdrop-diff={c['backdrop_diff']}")
    for s in c["slots"]:
        chroma = sum(n for cold, hot, n in s["top"] if hue_preserved(cold, hot))
        neutral = sum(n for cold, hot, n in s["top"]
                      if not hue_preserved(cold, hot)
                      and max(cold) - min(cold) < 20 and sum(hot) > sum(cold))
        print(f"  {s['name']:<13} {str(s['rect']):<24} area={s['area']:4} "
              f"n242={s['n242']:4} n150={s['n150']:4} n202={s['n202']:4} "
              f"diff={s['diff']:4} FACE_CHROMA={chroma:4} NEUTRAL_UP={neutral:4} "
              f"lum {s['lum_ref']}->{s['lum']}")
        for cold, hot, n in s["top"]:
            tag = "CHROMA-BRIGHTEN" if hue_preserved(cold, hot) else (
                "neutral-up" if max(cold) - min(cold) < 20 and sum(hot) > sum(cold)
                else "")
            print(f"      {cold} -> {hot}  x{n}  {tag}")


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    ref, frames = sys.argv[1], sys.argv[2:]
    for p in frames:
        report(p, census(p, ref))


if __name__ == "__main__":
    main()
