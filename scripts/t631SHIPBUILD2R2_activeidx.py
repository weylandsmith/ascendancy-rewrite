#!/usr/bin/env python3
"""t631-SHIPBUILD2-R2 probe 4 — the ACTIVE-tab face treatment, measured as a
palette-index mapping inactive->active on the SAME tab rect across the three
native t253 captures.

Result shape wanted: is the active face (a) the same record with a fill-index
remap, (b) a different record, (c) an overlay?
"""
import os, numpy as np
from PIL import Image
ROOT = '/home/hrethric/projects/ascendancy'
pal_raw = open(os.path.join(ROOT, 'extracted/ascend01/data/game.pal'), 'rb').read()
pal = np.array([[(b << 2) | (b >> 4) for b in pal_raw[i*3:i*3+3]] for i in range(256)], dtype=np.int16)
SH = {'def_act': 'design2_defenses_game.png', 'hull_act': 'tab2_hull_game.png',
      'eng_act': 'tab3_engines_game.png'}
imgs = {k: np.asarray(Image.open(os.path.join(ROOT, 'work/screens/t253', v)).convert('RGB')).astype(np.int16)
        for k, v in SH.items()}

def to_idx(crop, tol=5):
    flat = crop.reshape(-1, 3)
    dist = np.abs(pal[None, :, :] - flat[:, None, :]).max(axis=2)
    idx = dist.argmin(axis=1).astype(np.int16)
    md = int(dist.min(axis=1).max())
    return idx.reshape(crop.shape[0], crop.shape[1]), md

PAIRS = [('HULL', (524, 7, 593, 37), 'def_act', 'hull_act'),
         ('DEFENSES', (602, 7, 632, 37), 'hull_act', 'def_act'),
         ('ENGINES', (485, 46, 515, 76), 'def_act', 'eng_act')]
for name, (x0, y0, x1, y1), a, b in PAIRS:
    ca = imgs[a][y0:y1+1, x0:x1+1]
    cb = imgs[b][y0:y1+1, x0:x1+1]
    ia, mda = to_idx(ca)
    ib, mdb = to_idx(cb)
    print(f'\n== {name}: {a}(inactive) -> {b}(ACTIVE); palette quantisation maxdist in {mda} out {mdb}')
    same = ia == ib
    print(f'  same-index px: {same.sum()}/{ia.size} = {same.mean():.3f}')
    m = {}
    for u in np.unique(ia):
        sel = ia == u
        vals, cnts = np.unique(ib[sel], return_counts=True)
        top = sorted(zip(cnts.tolist(), vals.tolist()), reverse=True)[:3]
        m[int(u)] = [(int(v), int(c)) for c, v in top], int(sel.sum())
    for u, (tops, n) in sorted(m.items(), key=lambda kv: -kv[1][1]):
        print(f'  idx {u:3d} (n={n:4d}) -> ' + ', '.join(f'{v}:{c}' for v, c in tops))
