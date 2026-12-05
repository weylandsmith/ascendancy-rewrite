// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-FRAME probe: decode 16battle.shp k10 with the CURRENT library and dump
// the plane so the Python fitter can verify what the PORT would actually draw
// (the tools/shp_pngdump binary is stale w.r.t. the tA1 bbox-diff dims law —
// it prints 173x141 where rewrite/src/formats/shp.cpp now computes 174x142).
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#include "formats/shp.h"

int main(int argc, char** argv) {
    const std::string lib = argc > 1 ? argv[1] : "extracted/ascend01/data/16battle.shp";
    const int rec = argc > 2 ? std::atoi(argv[2]) : 10;
    const std::string out = argc > 3 ? argv[3] : "/tmp/k10_current.idx";
    ascend::formats::ShapeLibrary s;
    std::string err;
    if (!s.load(lib, &err)) { std::printf("load failed %s\n", err.c_str()); return 1; }
    const auto& r = s.record(rec);
    std::vector<uint8_t> px;
    bool swapped = false;
    const bool ok = s.decode(rec, px, &swapped);
    std::printf("rec %d left=%d top=%d w=%u h=%u decode=%s plane=%zu swapped=%d\n",
                rec, r.left, r.top, r.width, r.height, ok ? "OK" : "FAIL",
                px.size(), int(swapped));
    if (!ok) return 2;
    std::ofstream o(out, std::ios::binary);
    o.write(reinterpret_cast<const char*>(px.data()), px.size());
    std::printf("wrote %s\n", out.c_str());
    return 0;
}
