#!/usr/bin/env python3
"""t631-SHIPBUILD2-R2 probe 3 — what distinguishes the ACTIVE tab face from an
inactive one, measured on the t253 native vendor captures.

design2_defenses_game.png : DEFENSES active  (HULL inactive)
tab2_hull_game.png        : HULL active      (DEFENSES inactive)
tab3_engines_game.png     : ENGINES active   (HULL/DEFENSES inactive)

Same rect, three states -> a pixel-pair census of active-vs-inactive for the
SAME rect tells us the active treatment exactly (identity? brighten? overlay?).
"""
import os, numpy as np
from PIL import Image
ROOT = '/home/hrethric/projects/ascendancy'
S = lambda n: os.path.join(ROOT, 'work/screens/t253', n)
RECTS = {'HULL': (524,7,593,37), 'DEFENSES': (602,7,632,37), 'ENGINES': (485,46,515,76),
         'WEAPONS': (485,7,515,37), 'SENSORS': (524,46,554,76), 'ENERGY': (563,46,593,76),
         'SPECIAL': (602,46,632,76)}
SHOTS = {'def_act': 'design2_defenses_game.png', 'hull_act': 'tab2_hull_game.png',
         'eng_act': 'tab3_engines_game.png'}
imgs = {k: np.asarray(Image.open(S(v)).convert('RGB')).astype(np.int16) for k, v in SHOTS.items()}

def crop(k, name):
    x0,y0,x1,y1 = RECTS[name]
    return imgs[k][y0:y1+1, x0:x1+1]

# 1) Which rects CHANGED between shots = which is active in each.
print('per-rect mean |delta| between shots (0.0 = pixel-identical):')
for name in RECTS:
    row = []
    for a, b in (('def_act','hull_act'), ('def_act','eng_act'), ('hull_act','eng_act')):
        row.append(f'{a[:3]}vs{b[:3]}={np.abs(crop(a,name)-crop(b,name)).mean():6.2f}')
    print(f'  {name:8s} ' + '  '.join(row))

# 2) For a rect that is inactive in A and active in B, characterise the transform.
def characterise(name, inact, act):
    a, b = crop(inact, name), crop(act, name)
    d = b - a
    nz = (d != 0).any(axis=2)
    print(f'\n{name}: {inact}(inactive) -> {act}(active): changed px {nz.sum()}/{nz.size} ({100*nz.mean():.1f}%)')
    if nz.sum() == 0:
        return
    da, db = a[nz], b[nz]
    deltas = d[nz]
    print(f'  delta per channel mean: R{deltas[:,0].mean():+.1f} G{deltas[:,1].mean():+.1f} B{deltas[:,2].mean():+.1f}'
          f'  min/max R {deltas[:,0].min()}/{deltas[:,0].max()}')
    # is it a constant additive lift?
    for ch,cn in enumerate('RGB'):
        u = np.unique(deltas[:,ch])
        print(f'  {cn}: {len(u)} distinct deltas; top5 {np.bincount(deltas[:,ch]-deltas[:,ch].min()).argsort()[-5:]+deltas[:,ch].min()}')
    # palette mapping test: is b a function of a (a LUT)?
    key_a = (a[...,0].astype(np.int64)*65536 + a[...,1]*256 + a[...,2])
    key_b = (b[...,0].astype(np.int64)*65536 + b[...,1]*256 + b[...,2])
    m = nz.ravel()
    ka, kb = key_a.ravel()[m], key_b.ravel()[m]
    lut = {}
    consistent = True
    conflicts = 0
    for x, y in zip(ka.tolist(), kb.tolist()):
        if x in lut and lut[x] != y:
            conflicts += 1
        lut[x] = y
    print(f'  LUT-consistent (same source px -> same dest px): conflicts={conflicts}/{len(ka)} distinct src={len(lut)}')

characterise('HULL', 'def_act', 'hull_act')
characterise('DEFENSES', 'def_act', 'hull_act')
characterise('ENGINES', 'def_act', 'eng_act')
characterise('WEAPONS', 'hull_act', 'eng_act')

# 3) the changed pixels' geometry: frame (border) or fill?
def geom(name, inact, act):
    a, b = crop(inact, name), crop(act, name)
    nz = (b != a).any(axis=2)
    h, w = nz.shape
    inner = nz[2:h-2, 2:w-2]
    border = nz.copy(); border[2:h-2, 2:w-2] = False
    print(f'  {name} {inact}->{act}: changed border px {border.sum()}, inner px {inner.sum()} (inner area {inner.size})')
geom('HULL', 'def_act', 'hull_act')
geom('ENGINES', 'def_act', 'eng_act')
