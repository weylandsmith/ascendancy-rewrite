#!/usr/bin/env python3
"""t631-SHIPBUILD2-R2 probe 6 — SELECTED or HOVERED? The three t253 tab shots
all have the mouse cursor ON the highlighted tab (confounded). Scan EVERY
native 640x480 capture in the corpus for the design-screen tab pad, and for
each: (a) does the screen show the design pad (all 7 rects match their
record), (b) which tab (if any) shows the 242->150 well swap, (c) where is
the cursor arrow (the 102-px arrow blob)? A design-screen shot with the
cursor NOT on a tab settles it.
"""
import os, glob, numpy as np
from PIL import Image
import importlib.util
ROOT = '/home/hrethric/projects/ascendancy'
spec = importlib.util.spec_from_file_location("pc", os.path.join(ROOT, "scripts/t631SHIPBUILD2R2_padcensus.py"))
pc = importlib.util.module_from_spec(spec); spec.loader.exec_module(pc)
d = open(os.path.join(ROOT, 'extracted/ascend01/data/8shipdes.shp'), 'rb').read()
n, starts = pc.parse(d); pal = pc.load_pal()
recs = {k: pc.decode(d, starts, k, n) for k in range(n)}
TABS = {'WEAPONS': (485, 7, 515, 37, 2), 'HULL': (524, 7, 593, 37, 3),
        'DEFENSES': (602, 7, 632, 37, 4), 'ENGINES': (485, 46, 515, 76, 5),
        'SENSORS': (524, 46, 554, 76, 6), 'ENERGY': (563, 46, 593, 76, 7),
        'SPECIAL': (602, 46, 632, 76, 8)}

def render(k, x0, y0, x1, y1, swap=None):
    Lr, Tr, Wr, Hr, plane = recs[k]
    idx = plane.copy()
    if swap: idx[idx == swap[0]] = swap[1]
    return pal[idx.astype(int) & 0xFF].astype(np.int16)

def analyse(path):
    im = Image.open(path).convert('RGB')
    if im.size != (640, 480):
        return None
    img = np.asarray(im).astype(np.int16)
    res = {}
    for name, (x0, y0, x1, y1, k) in TABS.items():
        crop = img[y0:y1+1, x0:x1+1]
        out = {}
        for tag, swap in (('raw', None), ('swap', (242, 150))):
            c = render(k, x0, y0, x1, y1, swap)
            diff = np.abs(c - crop).max(axis=2) > 4
            out[tag] = int(diff.sum())
        res[name] = out
    return res

for p in sorted(glob.glob(os.path.join(ROOT, 'work/screens/t253/*_game.png'))):
    r = analyse(p)
    if r is None: continue
    # design pad present? all 7 rects within 150 mismatched px of raw-or-swap
    states = []
    ok = True
    for name, o in r.items():
        if min(o['raw'], o['swap']) > 250:
            ok = False
        states.append(f"{name[:4]}:{'SWAP' if o['swap'] < o['raw'] else 'raw'}({min(o['raw'],o['swap'])})")
    print(('PAD   ' if ok else 'nopad ') + os.path.basename(p), ' '.join(states))
