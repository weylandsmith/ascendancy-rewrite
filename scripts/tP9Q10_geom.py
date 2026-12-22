from PIL import Image
import numpy as np
import sys

p = sys.argv[1]
a = np.array(Image.open(p).convert("RGB"))
print("raw shape", a.shape)
nz = (a.sum(axis=2) > 30)
rows = np.where(nz.any(axis=1))[0]
cols = np.where(nz.any(axis=0))[0]
print("content bbox rows", int(rows.min()), int(rows.max()),
      "cols", int(cols.min()), int(cols.max()))
g = (a[:, :, 1].astype(int) - a[:, :, 0] > 60) & (a[:, :, 1] > 140)
rowsum = g.sum(axis=1)
peaks = [int(y) for y in np.where(rowsum > 40)[0]]
print("green text rows:", peaks[:60])
