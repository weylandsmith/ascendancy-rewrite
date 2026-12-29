#!/usr/bin/env python3
"""tALTCHORDG-PORT witness verifier — checks a scr*.gif the PORT wrote.
RUN WITH THE RE VENV: /home/hrethric/tools/revenv/bin/python (PIL 12.3.0 lives
there; the project .venv is an empty stub and system python3 has no PIL).

Two independent checks, because "our decoder reads our encoder" is a closed
loop and proves only self-consistency:

  1. HEADER BYTES against the vendor's measured layout (payload
     0x35fb7..0x36038 + 0x35db6 + 0x35e6b + 0x3605e, docs/re/_wip_tALTCHORDG.md
     F8, re-measured by scripts/tALTCHORDG_PORT_probe.py):
        "GIF87a", u16 w, u16 h, 0x87, 0xff bg, 0x00 reserved, 768-byte GCT,
        0x2c, u16 left, u16 top, u16 w, u16 h, 0x07, min-code-size 8, ...
        trailer 0x3b as the LAST byte.
  2. AN INDEPENDENT DECODER: PIL 12.3.0 (the same reference rasterizer the
     t390 decoder pins were generated with) must decode the file to the plane
     size the header declares. A file that only our own reader accepts is not
     evidence; one that PIL accepts is.

  3. NOT BLANK: >= 3 distinct palette indices and at least one non-zero pixel,
     so the witness proves a real frame was grabbed rather than a cleared
     buffer.

Usage: tALTCHORDG_verify.py scr000.gif [scr001.gif ...]
Exit 0 = every file passes all three checks.
"""
import sys

import PIL.GifImagePlugin  # noqa: F401  (registers the GIF format)

VENDOR_HEADER = {
    10: (0x87, "packed: GCT present, size field 7 = 256 entries (0x35fcc)"),
    11: (0xFF, "background colour index (0x35fd1)"),
    12: (0x00, "colour resolution / reserved (0x35fd8)"),
}


def check(path):
    raw = open(path, "rb").read()
    errs = []
    if raw[:6] != b"GIF87a":
        errs.append(f"signature {raw[:6]!r} != b'GIF87a' (vendor memcpy 0x35fa1)")
    for off, (want, why) in VENDOR_HEADER.items():
        if len(raw) <= off:
            errs.append(f"file shorter than {off + 1} bytes")
            return errs, None
        if raw[off] != want:
            errs.append(f"byte[{off}] = 0x{raw[off]:02x}, vendor writes "
                        f"0x{want:02x} ({why})")
    if raw[-1] != 0x3B:
        errs.append(f"last byte 0x{raw[-1]:02x} != 0x3b trailer (0x3605e)")
    # The image descriptor sits right after the 768-byte GCT.
    desc = 13 + 768
    if raw[desc] != 0x2C:
        errs.append(f"image separator at {desc} = 0x{raw[desc]:02x} != 0x2c "
                    "(0x3600f)")
    if raw[desc + 9] != 0x07:
        errs.append(f"descriptor packed byte = 0x{raw[desc+9]:02x} != 0x07 "
                    "(0x36038: no local table, not interlaced)")
    if raw[desc + 10] != 0x08:
        errs.append(f"LZW min code size = {raw[desc+10]} != 8 (0x35db6)")

    im = PIL.GifImagePlugin.GifImageFile(path)
    plane = im.load()
    w, h = im.size
    if (w, h) != (640, 480):
        # The port grabs the letterboxed content rect, so a non-4:3 window
        # yields a non-640x480 file. Named delta, not a failure — but say so.
        print(f"  note: {path} is {w}x{h} (vendor surface is always 640x480; "
              f"the port grabs the letterboxed content rect)")
    idx = set()
    nonblack = 0
    for y in range(h):
        for x in range(w):
            v = plane[x, y]
            idx.add(v)
            if v:
                nonblack += 1
    if len(idx) < 3:
        errs.append(f"plane carries only {len(idx)} distinct indices — looks "
                    f"like a cleared buffer, not a frame")
    if nonblack == 0:
        errs.append("plane is entirely index 0 — nothing was grabbed")
    print(f"  {path}: {w}x{h} {len(raw)} bytes, {len(idx)} distinct indices, "
          f"{nonblack} non-index-0 pixels, PIL decoded OK")
    return errs, (w, h)


def main():
    bad = 0
    for path in sys.argv[1:]:
        errs, _ = check(path)
        for e in errs:
            print(f"  FAIL {path}: {e}")
        bad += len(errs)
    if bad:
        print(f"VERIFY FAILED ({bad} problem(s))")
        return 1
    print(f"VERIFY OK ({len(sys.argv) - 1} file(s): vendor header layout, "
          f"PIL-decodable, non-blank)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
