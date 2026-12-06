import numpy as np
from PIL import Image

palraw = open("extracted/ascend01/data/game.pal", "rb").read()[:768]
pal = np.array([[int((v << 2) | (v >> 4)) for v in palraw[3 * i:3 * i + 3]]
                for i in range(256)], dtype=int)
k19 = np.frombuffer(open("/tmp/tSYS2D/cur/r19.idx", "rb").read(), dtype=np.uint8)
k19 = k19[:142 * 174].reshape(142, 174)
rgb19 = pal[k19]

for tag, p in (("CRELL", "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/81_row_after.png"),
               ("VEGA", "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/13_row_after.png")):
    a = np.asarray(Image.open(p).convert("RGB")).astype(int)
    # button wells rows y55..85 and y103..133, x474..632 (frame coords x8..166)
    for y0, y1 in ((55, 86), (103, 134)):
        reg = a[y0:y1, 474:633]
        pl = rgb19[y0:y1, 8:167]
        vis = k19[y0:y1, 8:167] > 0
        print(tag, f"btn y{y0}..{y1-1}: k19 painted {int(vis.sum())}/{vis.size}",
              "exact of painted:", round(float((reg[vis] == pl[vis]).mean()), 4))
    # full rail INCLUDING wells, excluding only header text/emblem/disc zone y10..36 x474..610
    reg = a[0:142, 466:640]
    pl = rgb19
    vis = k19 > 0
    vis2 = vis.copy()
    vis2[10:37, 8:144] = False
    print(tag, "rail excl header-band: painted", int(vis2.sum()),
          "exact", round(float((reg[vis2] == pl[vis2]).mean()), 4))
    # header band under k19 EXCLUDING disc+emblem+text: sample the top chrome rows y0..8
    vis3 = vis.copy(); vis3[9:37, :] = False
    print(tag, "rail y0..8 + y37..141 painted", int(vis3.sum()),
          "exact", round(float((reg[vis3] == pl[vis3]).mean()), 4))
