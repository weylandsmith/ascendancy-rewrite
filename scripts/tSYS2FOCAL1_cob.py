#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2FOCAL-1 (1) — NAME THE SOURCE STRUCTURE OF THE VENDOR FOCAL.

Seam BG-2 named the field [win+0x4e6e] (the projector's focal, read at 0x53374
and 11 other sites in work/r331_disasm.txt) as having NO writer in the image.
tSYSVIEWBANK-1 F5 measured its VALUE in 639/786 saves (726.2952270507812) and
found the same float32 14 times in game/ascend02.cob in seven pairs, intra-pair
delta 6690 bytes, each inside the float sextet 0.0, 1.0, 35.0, FOCAL, 1.0,
100000.0.

This script answers the two questions the assignment poses about that file:
  (a) WHICH named blob of the .cob TOC holds each occurrence (i.e. name the
      source structure rather than pointing at a byte offset), and
  (b) do the SEVEN pairs hold SEVEN DIFFERENT focals (a per-screen /
      per-resolution / per-view-class law) or the same one?

.cob grammar (OQ-001/OQ-004 CLOSED, docs/re/datafiles.md):
    u32 N ; N x 50-byte names ; N x u32 blob offsets (into the file).
"""
import struct
import sys

TARGET = 726.2952270507812
PATH = sys.argv[1] if len(sys.argv) > 1 else "game/ascend02.cob"


def toc(blob):
    n = struct.unpack_from("<I", blob, 0)[0]
    names = []
    for i in range(n):
        raw = blob[4 + 50 * i: 4 + 50 * (i + 1)]
        names.append(raw.split(b"\0")[0].decode("latin1"))
    base = 4 + 50 * n
    offs = list(struct.unpack_from("<%dI" % n, blob, base))
    return names, offs


def main():
    blob = open(PATH, "rb").read()
    names, offs = toc(blob)
    print("file %s  size %d  TOC entries %d" % (PATH, len(blob), len(names)))
    tgt = struct.pack("<f", TARGET)
    hits = []
    i = blob.find(tgt)
    while i >= 0:
        hits.append(i)
        i = blob.find(tgt, i + 1)
    print("target %.7f (bits 0x%08x) occurrences: %d" %
          (TARGET, struct.unpack("<I", tgt)[0], len(hits)))

    # map each hit to its owning blob (blobs sorted by offset; a hit belongs to
    # the last blob whose offset <= hit)
    order = sorted(range(len(offs)), key=lambda k: offs[k])
    for h in hits:
        owner = None
        for k in order:
            if offs[k] <= h:
                owner = k
            else:
                break
        rel = "?" if owner is None else "0x%x" % (h - offs[owner])
        print("  hit 0x%06x  blob[%d]=%s @0x%x  rel %s" %
              (h, owner, names[owner] if owner is not None else "?",
               offs[owner] if owner is not None else 0, rel))

    print("\n-- float neighbourhood (stride 4, -6..+7 words) --")
    for h in hits:
        vals = []
        for k in range(-6, 8):
            v = struct.unpack_from("<f", blob, h + 4 * k)[0]
            vals.append("%+d:%.6g" % (4 * k, v))
        print("0x%06x %s" % (h, " ".join(vals)))

    print("\n-- pair structure: intra-pair delta and cross-pair focal values --")
    pairs = []
    for i in range(0, len(hits) - 1):
        d = hits[i + 1] - hits[i]
        if d == 6690:
            pairs.append((hits[i], hits[i + 1]))
    print("pairs (delta 6690): %d" % len(pairs))
    for a, b in pairs:
        fa = struct.unpack_from("<f", blob, a)[0]
        fb = struct.unpack_from("<f", blob, b)[0]
        print("  pair 0x%06x/0x%06x  focals %.7f %.7f  equal=%s" %
              (a, b, fa, fb, fa == fb))

    print("\n-- full record dump of pair 1 (6690 bytes) : distinct float runs --")
    if pairs:
        a, b = pairs[0]
        seg = blob[a - 0x40: b + 0x40]
        print("segment %d bytes 0x%06x..0x%06x" % (len(seg), a - 0x40, b + 0x40))
        # find every float in the segment that equals one of the sextet values
        # and every other occurrence of the FOCAL-adjacent pattern
        for k in range(0, len(seg) - 24, 4):
            w = struct.unpack_from("<6f", seg, k)
            if abs(w[2] - 35.0) < 1e-6 and abs(w[3] - TARGET) < 1e-4:
                print("  sextet at 0x%06x: %s" %
                      (a - 0x40 + k, ["%.6g" % v for v in w]))
    # cross-pair: are there OTHER focals (near 726) in the file?
    print("\n-- distinct float32 values in the 600..900 range near each hit --")
    seen = {}
    for h in hits:
        for k in range(-40, 41):
            v = struct.unpack_from("<f", blob, h + 4 * k)[0]
            if 600.0 < v < 900.0:
                seen.setdefault(round(v, 7), []).append((hex(h), 4 * k))
    for v in sorted(seen):
        print("  %.7f  n=%d  e.g. %s" % (v, len(seen[v]), seen[v][:4]))


if __name__ == "__main__":
    main()
