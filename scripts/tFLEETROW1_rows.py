import numpy as np
from PIL import Image
p='work/screens/t253/fleet_open_game.png'
im=np.array(Image.open(p).convert('RGB')).astype(int)
H,W,_=im.shape
print("shot",W,H)
# column ink profile over the art column region to find chrome vs sprite
col=(im[52:476,:,:].sum(axis=2)>30).sum(axis=0)
print("col ink x0..40:", [int(col[x]) for x in range(0,40)])
print("col ink 120..165:", [int(col[x]) for x in range(120,166)])
for i in range(4):
    top=52+i*106
    band=(im[top:top+106,16:158,:].sum(axis=2)>30)
    ys,xs=np.where(band)
    if len(xs)==0: print("row",i,"empty"); continue
    print("row%d band: ink x %d..%d w=%d  y %d..%d h=%d npx=%d"%(
      i, xs.min()+16, xs.max()+16, xs.max()-xs.min()+1,
      ys.min()+top, ys.max()+top, ys.max()-ys.min()+1, len(xs)))
print()
print("predicted record bboxes (bbox-diff law) smship19, anchor x=73+L, y=rowTop+45+T:")
recs={0:(-27,-17,60,27),1:(-46,-26,96,42),2:(-66,-41,116,59),3:(-77,-42,145,65)}
for k,(L,T,w,h) in recs.items():
    print("  class%d L=%d T=%d %dx%d -> x %d..%d  row0 y %d..%d"%(k,L,T,w,h,73+L,73+L+w-1,52+45+T,52+45+T+h-1))
