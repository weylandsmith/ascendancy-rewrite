// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-FRAME: discriminates 16battle.shp k10 (the measured upper-rail chrome)
// from the other two 174x142 records k11/k19, so the pin can assert RECORD
// IDENTITY and not merely "some 174x142 record". Prints, for k10/k11/k19:
// painted-pixel count, the painted count of the four full-width gutter rows,
// the painted count inside the five upper button rects, the divider-column
// painted count, and the palette index at three landmark screen positions.
#include <cstdio>
#include <string>
#include <vector>

#include "formats/shp.h"

int main() {
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load("extracted/ascend01/data/16battle.shp", &err)) {
        std::printf("load failed %s\n", err.c_str());
        return 1;
    }
    // The five upper button rects (windows.txt verbatim), in record coords for
    // an anchor at (466,0).
    const int kBtns[5][4] = {{479, 55, 522, 85}, {531, 55, 574, 85},
                             {583, 55, 626, 85}, {479, 103, 548, 133},
                             {557, 103, 626, 133}};
    for (int rec : {10, 11, 19}) {
        std::vector<uint8_t> px;
        if (!lib.decode(rec, px)) { std::printf("k%d decode FAIL\n", rec); continue; }
        const auto& r = lib.record(rec);
        const int W = int(r.width), H = int(r.height);
        auto at = [&](int sx, int sy) -> int {
            const int x = sx - 466, y = sy;
            if (x < 0 || y < 0 || x >= W || y >= H) return -1;
            return px[size_t(y) * W + x];
        };
        int painted = 0;
        for (size_t i = 0; i < px.size(); i++) if (px[i]) painted++;
        int gut = 0;
        for (int sy : {0, 3, 40, 50, 90, 100, 135, 140})
            for (int sx = 466; sx <= 638; sx++) if (at(sx, sy) > 0) gut++;
        int inbtn = 0;
        for (auto& b : kBtns)
            for (int y = b[1]; y <= b[3]; y++)
                for (int x = b[0]; x <= b[2]; x++) if (at(x, y) > 0) inbtn++;
        int div = 0;
        for (int y = 0; y < H; y++)
            for (int x = 466; x <= 473; x++) if (at(x, y) > 0) div++;
        std::printf("k%-2d %dx%d painted=%d gutter8rows=%d insideButtons=%d divider=%d"
                    " landmarks(466,0)=%d (552,79)=%d (638,141)=%d\n",
                    rec, W, H, painted, gut, inbtn, div, at(466, 0), at(552, 79),
                    at(638, 141));
    }
    return 0;
}
