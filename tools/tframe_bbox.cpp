// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-FRAME probe: the DECODER's authoritative bbox quad for the 16battle.shp
// records the state-16 rail uses. blitShape places a record at (x + r.left,
// y + r.top), so the port needs k10's (left, top) to land its content corner
// at the MEASURED screen anchor (466,0).
#include <cstdio>
#include <string>

#include "formats/shp.h"

int main() {
    ascend::formats::ShapeLibrary lib;
    std::string err;
    const std::string path = "extracted/ascend01/data/16battle.shp";
    if (!lib.load(path, &err)) {
        std::printf("load failed: %s\n", err.c_str());
        return 1;
    }
    std::printf("lib %s records %d\n", path.c_str(), lib.count());
    for (int i = 0; i < lib.count(); i++) {
        const auto& r = lib.record(i);
        std::printf("rec %2d  left=%d top=%d  w=%u h=%u  stream=0x%x span=0x%x..0x%x\n",
                    i, r.left, r.top, r.width, r.height, r.stream, r.start, r.end);
    }
    return 0;
}
