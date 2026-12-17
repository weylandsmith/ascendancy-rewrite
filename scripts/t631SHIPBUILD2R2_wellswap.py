#!/usr/bin/env python3
"""t631-SHIPBUILD2-R2 probe 5 — TEST THE LAW: the ACTIVE tab face is the same
SHAPEFRAME record with ONE palette well substituted 242 -> 150 (the t425c
TYPE-25 toggle family: 242(OFF) -> 80(ON)).

Predict active face = render(record, well 242 -> 150) at rect origin, compare
pixel-exact against the native t253 capture where that tab IS the active one.
Report residuals (where they are, what colour).
"""
import os, numpy as np
from PIL import Image
import importlib.util
ROOT = '/home/hrethric/projects/ascendancy'
spec = importlib.util.spec_from_file_location("pc", os.path.join(ROOT, "scripts/t631SHIPBUILD2R2_padcensus.py"))
pc = importlib.util.module_from_spec(spec); spec.loader.exec_module(pc)
d = open(os.path.join(ROOT, 'extracted/ascend01/data/8shipdes.shp'), 'rb').read()
n, starts = pc.parse(d); pal = pc.load_pal()
recs = {k: pc.decode(d, starts, k, n) for k in range(n)}
SH = {'def_act': 'design2_defenses_game.png', 'hull_act': 'tab2_hull_game.png',
      'eng_act': 'tab3_engines_game.png'}
imgs = {k: np.asarray(Image.open(os.path.join(ROOT, 'work/screens/t253', v)).convert('RGB')).astype(np.int16)
        for k, v in SH.items()}
# tab index (windows.txt file order) -> SHAPEFRAME record (F2: record == SHAPEFRAME n)
TABS = {'WEAPONS': (485, 7, 515, 37, 2), 'HULL': (524, 7, 593, 37, 3),
        'DEFENSES': (602, 7, 632, 37, 4), 'ENGINES': (485, 46, 515, 76, 5),
        'SENSORS': (524, 46, 554, 76, 6), 'ENERGY': (563, 46, 593, 76, 7),
        'SPECIAL': (602, 46, 632, 76, 8)}
ACTIVE = {'def_act': 'DEFENSES', 'hull_act': 'HULL', 'eng_act': 'ENGINES'}
WELL_OFF, WELL_ON = 242, 150

def render(k, x0, y0, x1, y1, swap=None):
    Lr, Tr, Wr, Hr, plane = recs[k]
    c = np.full((y1-y0+1, x1-x0+1, 3), -1, dtype=np.int16)
    idx = plane.copy()
    if swap:
        idx[idx == swap[0]] = swap[1]
    ys0, ys1 = max(0, -Tr), min(Hr, c.shape[0]-Tr)
    xs0, xs1 = max(0, -Lr), min(Wr, c.shape[1]-Lr)
    sub = idx[ys0:ys1, xs0:xs1]; m = sub >= 0
    c[Tr+ys0:Tr+ys1, Lr+xs0:Lr+xs1][m] = pal[sub[m].astype(int)]
    return c

print('LAW TEST: face = SHAPEFRAME record, well 242->150 when the tab is ACTIVE')
for st, act in ACTIVE.items():
    img = imgs[st]
    for name, (x0, y0, x1, y1, k) in TABS.items():
        crop = img[y0:y1+1, x0:x1+1]
        swap = (WELL_OFF, WELL_ON) if name == act else None
        c = render(k, x0, y0, x1, y1, swap)
        w = c[..., 0] >= 0
        diff = np.abs(c - crop).max(axis=2)
        exact = float((diff[w] == 0).mean()); tol4 = float((diff[w] <= 4).mean())
        tag = 'ACTIVE ' if name == act else '       '
        line = f'  {st} {name:8s} rec{k} {tag}swap={"242->150" if swap else "none ":9s}: exact {exact:.3f} tol4 {tol4:.3f}'
        if tol4 < 0.999:
            bad = (diff > 4) & w
            ys, xs = np.nonzero(bad)
            cols, cnt = np.unique(crop[bad].reshape(-1, 3), axis=0, return_counts=True)
            top = sorted(zip(cnt.tolist(), cols.tolist()), reverse=True)[:3]
            line += f' | residual {bad.sum()}px x[{xs.min()}..{xs.max()}] y[{ys.min()}..{ys.max()}] topshot ' + str([(tuple(int(v) for v in cc), int(cc2)) for cc2, cc in top])
        print(line)
