import numpy as np
from PIL import Image
im=np.array(Image.open('work/screens/t253/fleet_open_game.png').convert('RGB')).astype(int)
# row3 top=370. Art column x8..157. The window footer text sits near the
# window bottom (y>440?). Probe ink bbox in y-bands within row 3.
for y0,y1 in [(370,440),(370,430),(440,476),(389,435),(374,432)]:
    band=(im[y0:y1,8:158,:].sum(axis=2)>30)
    ys,xs=np.where(band)
    if len(xs)==0: print(f"y{y0}..{y1}: no ink"); continue
    print(f"y{y0}..{y1}: ink x {xs.min()+8}..{xs.max()+8} y {ys.min()+y0}..{ys.max()+y0} n={len(xs)}")
# per-row ink x-min restricted to y band rows 0-2 used (rowTop+19..+60)
for i in range(4):
    top=52+i*106
    band=(im[top+14:top+70,8:158,:].sum(axis=2)>30)
    ys,xs=np.where(band)
    if len(xs)==0: print(f"row{i}: none"); continue
    print(f"row{i} (y{top+14}..{top+70}): x {xs.min()+8}..{xs.max()+8} y {ys.min()+top+14}..{ys.max()+top+14}")
print("predicted class1 x27..122 y+19..+60 ; class2 x7..122 y+4..+62 ; class3 x-4..140 y+3..+67")
