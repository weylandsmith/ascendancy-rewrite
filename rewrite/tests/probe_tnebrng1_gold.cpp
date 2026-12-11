// tNEBRNG-1 re-golden probe: prints the seed-202 ring anchors under the
// shipped vendor generator (0x22728) so test_nebring_tsys2bg2 (4b) can be
// re-goldened. Throwaway; not in CMakeLists.
#include "ui/sysview.h"
#include <cstdio>
namespace au = ascend::ui;
int main() {
    au::SysFieldCam cam;
    const auto g = au::systemNebulae(202u, cam);
    std::printf("kept=%zu\n", g.size());
    for (const auto& n : g)
        std::printf("rec=%d x=%d y=%d depth=%f\n", n.rec, n.pos.x, n.pos.y, n.depth);
    const auto r = au::nebulaRingTable(202u);
    for (size_t i = 0; i < r.size(); ++i)
        std::printf("gen i=%zu az=%d h=%d\n", i, r[i].azDeg, r[i].height);
    return 0;
}
