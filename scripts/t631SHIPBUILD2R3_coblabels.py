#!/usr/bin/env python3
"""t631-R3 step 4: search the .cob archives (compressed?) and every extracted
data file for the five claimed button labels. Also: does the SHP/tmp art hold
text-bitmaps? Search extracted/ascend01/data/8shipdes.{shp,tmp} too."""
import re, os, glob

CAND = [b'SCHEME', b'Scheme', b'scheme', b'DISH', b'Dish', b'CLEAR', b'Clear',
        b'LOAD SCHEME', b'DONE', b'Done', b'RESET', b'ERASE', b'QUIT', b'BUILD']
roots = ['/home/hrethric/projects/ascendancy/game/ascend00.cob',
         '/home/hrethric/projects/ascendancy/game/ascend01.cob',
         '/home/hrethric/projects/ascendancy/game/ascend02.cob']
for p in roots:
    data = open(p, 'rb').read()
    hits = {}
    for pat in CAND:
        n = len(re.findall(re.escape(pat), data))
        if n:
            hits[pat] = n
    print(os.path.basename(p), len(data), 'bytes ->', hits if hits else 'no label hits')

print('--- extracted data files ---')
for p in glob.glob('/home/hrethric/projects/ascendancy/extracted/**/*', recursive=True):
    if not os.path.isfile(p):
        continue
    data = open(p, 'rb').read()
    hits = {pat.decode(): len(re.findall(re.escape(pat), data)) for pat in CAND
            if re.search(re.escape(pat), data)}
    if hits:
        print(os.path.relpath(p, '/home/hrethric/projects/ascendancy'), hits)
