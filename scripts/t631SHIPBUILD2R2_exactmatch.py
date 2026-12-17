#!/usr/bin/env python3
"""probe 3b: exact-match census of each tab rect vs each record, per shot."""
import os, numpy as np
from PIL import Image
import importlib.util
spec = importlib.util.spec_from_file_location("pc", "scripts/t631SHIPBUILD2R2_padcensus.py")
pc = importlib.util.module_from_spec(spec); spec.loader.exec_module(pc)
d = open(pc.ROOT + '/extracted/ascend01/data/8shipdes.shp', 'rb').read()
n, starts = pc.parse(d); pal = pc.load_pal()
recs = {k: pc.decode(d, starts, k, n) for k in range(n)}
RECTS = {'WEAPONS': (485,7,515,37), 'HULL': (524,7,593,37), 'DEFENSES': (602,7,632,37),
         'ENGINES': (485,46,515,76), 'SENSORS': (524,46,554,76), 'ENERGY': (563,46,593,76),
         'SPECIAL': (602,46,632,76)}
SHOTS = {'def_act': 'design2_defenses_game.png', 'hull_act': 'tab2_hull_game.png',
         'eng_act': 'tab3_engines_game.png'}
imgs = {k: np.asarray(Image.open('work/screens/t253/' + v).convert('RGB')).astype(np.int16)
        for k, v in SHOTS.items()}

def canvas_for(k, x0, y0, x1, y1):
    Lr, Tr, Wr, Hr, plane = recs[k]
    canvas = np.full((y1-y0+1, x1-x0+1, 3), -1, dtype=np.int16)
    ys0, ys1 = max(0, -Tr), min(Hr, canvas.shape[0]-Tr)
    xs0, xs1 = max(0, -Lr), min(Wr, canvas.shape[1]-Lr)
    if ys1 > ys0 and xs1 > xs0:
        sub = plane[ys0:ys1, xs0:xs1]; m = sub >= 0
        tgt = canvas[Tr+ys0:Tr+ys1, Lr+xs0:Lr+xs1]
        tgt[m] = pal[sub[m].astype(int)]
    return canvas

print('exact-match census (record vs rect, per shot; match = all written px equal):')
for name, (x0, y0, x1, y1) in RECTS.items():
    line = []
    for k in range(2, n):
        c = canvas_for(k, x0, y0, x1, y1)
        w = c[..., 0] >= 0
        if w.sum() < 50:
            continue
        for st, img in imgs.items():
            crop = img[y0:y1+1, x0:x1+1]
            match = (np.abs(c[w] - crop[w]).max(axis=1) == 0).mean()
            if match > 0.999:
                line.append(f'{st}==rec{k}')
    print(f'  {name:8s}', ' '.join(line) if line else '(no exact match)')

# For the HULL rect (70 wide, the wide record 3): the active shot mismatches rec3
# at 0.320 (probe 2). Where do the mismatches sit?
x0, y0, x1, y1 = RECTS['HULL']
c = canvas_for(3, x0, y0, x1, y1)
w = c[..., 0] >= 0
for st in SHOTS:
    crop = imgs[st][y0:y1+1, x0:x1+1]
    diff = np.abs(c - crop).max(axis=2)
    mm = (diff > 0) & w
    ys, xs = np.nonzero(mm)
    print(f'{st}: mismatched written px {mm.sum()}/{w.sum()}',
          f'x range {xs.min() if len(xs) else "-"}..{xs.max() if len(xs) else "-"}',
          f'y range {ys.min() if len(ys) else "-"}..{ys.max() if len(ys) else "-"}')
