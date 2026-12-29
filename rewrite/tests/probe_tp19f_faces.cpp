// SPDX-License-Identifier: GPL-3.0-or-later
// tP19f PROBE (not a pin): census the five 1starmap face members of each race
// family with the PORT's own decoder, so the two arms the vendor's strip-paint
// jumptable assigns to a FILTERED slot (flags 1 -> +0, flags 3 -> +1; docs/re/
// _wip_tP19FCLICK.md F1/F5) get real numbers before anything is pinned.
#include "formats/shp.h"

#include <cstdio>
#include <string>
#include <vector>

int main() {
    ascend::formats::ShapeLibrary lib;
    std::string err;
    const std::string path = std::string(ASCENDANCY_SOURCE_DIR) +
                             "/extracted/ascend01/data/1starmap.shp";
    if (!lib.load(path, &err)) {
        std::printf("load failed: %s\n", err.c_str());
        return 1;
    }
    std::printf("lib %s\n", path.c_str());
    for (int fam = 0; fam < 7; fam++) {
        for (int off = 0; off < 5; off++) {
            const int rec = 20 + 5 * fam + off;
            const auto& r = lib.record(rec);
            std::vector<uint8_t> px;
            std::vector<int> hist(256, 0);
            bool ok = lib.decode(rec, px);
            for (uint8_t b : px) hist[b]++;
            std::vector<std::pair<int, int>> top;
            for (int i = 0; i < 256; i++)
                if (hist[i]) top.push_back({hist[i], i});
            for (size_t i = 1; i < top.size(); i++)
                for (size_t j = i; j && top[j - 1].first < top[j].first; j--)
                    std::swap(top[j - 1], top[j]);
            std::printf("fam %d rec %3d (+%d) %s %ux%u L=%d T=%d px=%zu",
                        fam, rec, off, ok ? "ok " : "ERR",
                        unsigned(r.width), unsigned(r.height), r.left, r.top,
                        px.size());
            int shown = 0;
            for (auto& hv : top) {
                std::printf(" idx%d:%d", hv.second, hv.first);
                if (++shown >= 4) break;
            }
            std::printf("\n");
        }
    }
    return 0;
}
