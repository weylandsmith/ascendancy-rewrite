#!/usr/bin/env python3
# THROWAWAY tBUILD-LOCK probe: does vendor +0x4c USED include the PENDING
# item's UPOP? Samples where pending != 0xff (280 exist banked-wide).
import glob, os, struct as st, zipfile, collections, sys, json
sys.path.insert(0, 'scripts')
from r1_sav_scan import build_anchors, find_base
import r1_income_law as IL

pj = json.load(open('work/planitem_file_rows.json'))
upop = {i: v[4] for i, (n, v) in enumerate(pj)}
pay = open(IL.PAY, 'rb').read()
anch = build_anchors(pay)
runs = sorted(glob.glob('work/r1/r1deep-*')) + sorted(glob.glob('work/r1/r1-*'))
samples = []
for rd in runs:
    files = sorted(glob.glob(os.path.join(rd, 'save', '*.sav')), key=os.path.getmtime)
    for f in files:
        try:
            m = zipfile.ZipFile(f).read('Memory')
        except Exception:
            continue
        v, _ = find_base(m, anch)
        if not v:
            continue
        for rec in IL.find_records(m):
            rb = rec[0]
            own = m[rb + 0x57]
            if own == 0xFF:
                continue
            ptr = st.unpack_from('<I', m, rb + 0x10)[0] + 0x88
            capw = st.unpack_from('<H', m, rb + 0x1a)[0]
            if not (0 <= ptr and ptr + capw * 4 <= len(m)):
                continue
            pend = m[rb + 0x54]
            if pend == 0xFF:
                continue
            pop = st.unpack_from('<H', m, rb + 0x42)[0]
            used = st.unpack_from('<H', m, rb + 0x4c)[0]
            act = []
            for k in range(capw):
                it = m[ptr + 4 * k + 1]
                if it == 0xFF or it >= IL.N_ITEMS:
                    continue
                if st.unpack_from('<H', m, ptr + 4 * k + 2)[0] & 1:
                    act.append(it)
            actU = sum(upop[i] for i in act if i != 23)
            samples.append((own, pop, used, pend, tuple(act), actU))
print('pending samples', len(samples))
a = sum(1 for s in samples if s[2] == s[5])
b = sum(1 for s in samples if s[2] == s[5] + upop[s[3]])
print('used==activeU:', a, ' used==activeU+upop(pend):', b)
print('census (own,pop,used,pend):',
      dict(sorted(collections.Counter((s[0], s[1], s[2], s[3]) for s in samples).items())))
lk = [s for s in samples if s[2] >= s[1]]
print('used>=pop WITH pending:', len(lk))
for s in lk[:12]:
    print('  own%d pop%d used%d pend%d act%s actU%d' % (s[0], s[1], s[2], s[3], s[4], s[5]))
