#!/usr/bin/env python3
"""t631-R3 step 7: CONTROL TEST for the string search — prove the payload image
holds plaintext at all (so a zero hit for SCHEME/DONE is a true negative, not a
search artifact), then search the vendor manual PDF for the five claimed
button labels."""
import re, subprocess, os

P = '/home/hrethric/projects/ascendancy/work/ascend_restored.bin'
data = open(P, 'rb').read()
print('payload bytes', len(data))
CONTROLS = [b'SHAPEFRAME', b'SHIPDESSCREEN', b'SENDMESSAGE', b'HELPINDEX',
            b'TEXTITEM', b'Gizmo', b'gizmo', b'Hull', b'HULL', b'STARTRAIL']
for pat in CONTROLS:
    hits = [m.start() for m in re.finditer(re.escape(pat), data)]
    print(f'  CONTROL {pat!r}: {len(hits)}',
          [hex(h) for h in hits[:4]])

print('--- the five claimed labels, all case variants, whole payload ---')
for word in [b'scheme', b'ship design', b'clear', b'dish', b'done', b'load', b'save']:
    hits = [m.start() for m in re.finditer(re.escape(word), data, re.IGNORECASE)]
    print(f'  {word!r}: {len(hits)}', [hex(h) for h in hits[:6]])

PDF = '/home/hrethric/projects/ascendancy/game/Ascendancy-(The_White_Label)_Manual.pdf'
if os.path.exists(PDF):
    out = subprocess.run(['pdftotext', PDF, '-'], capture_output=True, text=True)
    txt = out.stdout
    print('--- manual pdf text', len(txt), 'chars; hits for claimed labels ---')
    for word in ['scheme', 'clear grid', 'build dish', 'done', 'load ship', 'save ship']:
        n = len(re.findall(word, txt, re.IGNORECASE))
        print(f'  {word!r}: {n}')
        for m in list(re.finditer(word, txt, re.IGNORECASE))[:4]:
            print('      ...', txt[max(0, m.start()-90):m.start()+90].replace('\n', ' '))
else:
    print('pdf missing')
