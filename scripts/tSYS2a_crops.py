#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-A: side-by-side crops of the CRELL row-click witness pair (before /
after) for human readout. Writes work/tSYS2/*.png. Read-only."""
from PIL import Image

G = "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/"
V = "work/r1/dbg-tSYSSCR9eA-a1-20261202-230302/"


def sbs(a_src, b_src, box, out, scale=2):
    a = Image.open(a_src).convert("RGB").crop(box)
    b = Image.open(b_src).convert("RGB").crop(box)
    w, h = box[2] - box[0], box[3] - box[1]
    canvas = Image.new("RGB", (w * scale * 2 + 8, h * scale), (40, 0, 0))
    canvas.paste(a.resize((w * scale, h * scale), Image.NEAREST), (0, 0))
    canvas.paste(b.resize((w * scale, h * scale), Image.NEAREST),
                 (w * scale + 8, 0))
    canvas.save(out)
    print("wrote", out, canvas.size)


# right panel full (header + button rows + list)
sbs(G + "79_crell_after.png", G + "81_row_after.png",
    (466, 7, 640, 400), "work/tSYS2/crell_panel_sbs.png", 2)
# VEGA pair right panel
sbs(V + "11_ve_after.png", V + "13_row_after.png",
    (466, 7, 640, 400), "work/tSYS2/vega_panel_sbs.png", 2)
# field selection marker zoom
sbs(G + "79_crell_after.png", G + "81_row_after.png",
    (255, 180, 330, 255), "work/tSYS2/crell_marker_sbs.png", 4)
