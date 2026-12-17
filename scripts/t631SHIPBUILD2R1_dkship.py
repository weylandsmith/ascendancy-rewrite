#!/usr/bin/env python3
"""t631-SHIPBUILD2-R1 probe 1 — dkshipNN.shp container + desync autopsy.

Why: shp.md:581 records "dkship00 rec1 walk desynced mid-record" as the named
residual of the S16/S17 unified stream-start law (186/208 libs pass every
record). The drydock viewport needs these libs to decode, so this probe
autopsies the failing records rather than re-running a blind sweep (GOAL's
7th-sweep ban; REFUTED-ROUTES R2).

Law under test (docs/re/shp.md S16, S20 t196/t197 correction):
  container: magic '1.10', u32 count@4, u32 table_size@8 (== 8*(count+1)),
             table entries u64 at 0x10; te = 0x10 + table_size;
             rec0 starts at te, rec k>0 at table[k-1].
  V (k==0): dims u32 pair at rec,   stream rec+8
  A (k>=1): dims u32 pair at rec+0x10, stream rec+0x18
  walk: x-unbounded row-walk (S14/S15: blit clamps writes at row end but
        advances the stream unconditionally; H rows, no length arg).
Prints, per dkship lib: header, per-record dims candidates, span, walk
consumption under bounded and unbounded (X) semantics, and the byte offset
where a bounded walk desyncs. Read-only.
"""
import struct, glob, os, sys

DATA = sys.argv[1] if len(sys.argv) > 1 else \
    '/home/hrethric/projects/ascendancy/work/r1/game-t288/data'

def parse(d):
    assert d[:4] == b'1.10', d[:8]
    count = struct.unpack_from('<I', d, 4)[0]
    tsz = struct.unpack_from('<I', d, 8)[0]
    te = 0x10 + tsz
    starts = [te] + [struct.unpack_from('<Q', d, 0x10 + 8*k)[0] for k in range(count-1)]
    ends = starts[1:] + [len(d)]
    return count, tsz, te, starts, ends

def rowwalk(d, i, H, end):
    """Bounded x-unbounded walk; returns (end_offset, rows_done) or (None, row)."""
    for r in range(H):
        while True:
            if i >= end: return None, r
            C = d[i]; i += 1
            if C == 0: break
            if C == 1:
                if i >= end: return None, r
                i += 1
            elif C & 1:
                n = C >> 1; i += n
                if i > end: return None, r
            else:
                n = C >> 1; i += 1
                if i > end: return None, r
    return i, H

def rowwalk_free(d, i, H):
    """Unbounded walk (file length only): returns offset after H rows or None."""
    for r in range(H):
        while True:
            if i >= len(d): return None
            C = d[i]; i += 1
            if C == 0: break
            if C == 1:
                if i >= len(d): return None
                i += 1
            elif C & 1:
                n = C >> 1; i += n
                if i > len(d): return None
            else:
                n = C >> 1; i += 1
                if i > len(d): return None
    return i

def main():
    libs = sorted(glob.glob(os.path.join(DATA, 'dkship*.shp')))
    print('dkship libs: %d' % len(libs))
    tally = {}
    for p in libs:
        d = open(p, 'rb').read()
        try:
            count, tsz, te, starts, ends = parse(d)
        except AssertionError:
            print('%s BAD MAGIC %r' % (os.path.basename(p), d[:8])); continue
        print('\n%s size=%d count=%d tsz=%d te=0x%x' % (
            os.path.basename(p), len(d), count, tsz, te))
        for k in range(count):
            rec, nxt = starts[k], ends[k]
            span = nxt - rec
            hdr = d[rec:rec+0x20].hex()
            # candidates
            Vw, Vh = struct.unpack_from('<II', d, rec) if rec+8 <= len(d) else (0,0)
            Aw, Ah = struct.unpack_from('<II', d, rec+0x10) if rec+0x18 <= len(d) else (0,0)
            Bu, Bv = struct.unpack_from('<HH', d, rec+0x18) if rec+0x1a <= len(d) else (0,0)
            row = {'rec': k, 'off': hex(rec), 'span': span, 'hdr': hdr,
                   'V': (Vw, Vh), 'A': (Aw, Ah), 'B': (Bu, Bv)}
            # walk the candidate for this record class
            if k == 0:
                cand = ('V', Vw, Vh, rec+8)
            else:
                cand = ('A', Aw, Ah, rec+0x18)
                if not (0 < Aw <= 2000 and 0 < Ah <= 2000):
                    cand = ('B', Bu, Bv, rec+0x20)
            tag, w, h, s = cand
            e, rows = rowwalk(d, s, h, nxt) if (0 < w <= 2000 and 0 < h <= 2000) else (None, -1)
            ef = rowwalk_free(d, s, h) if (0 < w <= 2000 and 0 < h <= 2000) else None
            row['cand'] = tag
            row['WxH'] = (w, h)
            row['bounded'] = ('OK@0x%x/+%d' % (e, e-rec)) if e else ('FAIL row %d (at 0x%x, span end 0x%x)' % (rows, s, nxt))
            row['free'] = ('OK@0x%x consume %d' % (ef, ef-s)) if ef else 'FAIL'
            tally[(tag, bool(e))] = tally.get((tag, bool(e)), 0) + 1
            print('  rec%-2d off=%-8s span=%-7d hdr=%s' % (k, hex(rec), span, hdr))
            print('        V=%r A=%r B=%r -> cand %s %dx%d bounded=%s free=%s' % (
                row['V'], row['A'], row['B'], tag, w, h, row['bounded'], row['free']))
    print('\ntally (cand, bounded_ok):', tally)

main()
