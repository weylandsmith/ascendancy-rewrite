#!/usr/bin/env python3
"""t631-SHIPBUILD2-R3 step 3: does the vendor binary/payload contain the five
claimed bottom-button labels at all? Search every byte of the payload string
region and the raw exe for case-insensitive substrings."""
import re, sys, os

CAND = [b'SCHEME', b'Scheme', b'scheme', b'DISH', b'Dish', b'CLEAR', b'Clear',
        b'LOAD ', b'SAVE ', b'Done', b'DONE', b'Reset', b'ERASE', b'Erase']

paths = ['/home/hrethric/projects/ascendancy/work/ascend_restored.bin',
         '/home/hrethric/projects/ascendancy/work/ascend_payload.bin',
         '/home/hrethric/projects/ascendancy/game/ascend.exe']
for p in paths:
    if not os.path.exists(p):
        print('MISSING', p); continue
    data = open(p, 'rb').read()
    print('===', p, len(data), 'bytes')
    for pat in CAND:
        hits = [m.start() for m in re.finditer(re.escape(pat), data)]
        if not hits:
            print(f'  {pat!r}: 0')
            continue
        # show up to 6 hits with surrounding printable context
        out = []
        for h in hits[:6]:
            lo = max(0, h-24); hi = min(len(data), h+40)
            ctx = re.sub(rb'[^\x20-\x7e]', b'.', data[lo:hi]).decode()
            out.append(f'{h:#x}: {ctx}')
        print(f'  {pat!r}: {len(hits)} hits')
        for o in out:
            print('     ', o)
