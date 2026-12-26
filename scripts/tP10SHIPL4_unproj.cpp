// tP10SHIPL4-L4 VERIFICATION HARNESS (not in the suite; run manually):
//   g++ -std=c++17 -Irewrite/src scripts/tP10SHIPL4_unproj.cpp \
//     rewrite/build/libascend_ui.a rewrite/build/libascend_core.a -lSDL2 -o /tmp/t_hover
// Pins: fieldHoverPoint round-trips through fieldProject within 1px over the
// whole BatModeWnd field rect at 4 zooms x 3 yaws (18576 samples, 0 fails,
// measured 2026-12-26), and sysPointHeightWorldYw lands row 247 on the plane.

#include "ui/sysview.h"
#include <cstdio>
#include <cmath>
using namespace ascend::ui;
static Pt fwd(const SysFieldCam& fc, double Xr, double Yr, double Zr) {
    const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
    const double Xc = (Xr * ca - Zr * sa) / kFieldWorldPerCell;
    const double Zc = (Xr * sa + Zr * ca) / kFieldWorldPerCell;
    const double planeYw = kFieldPlaneRatio * sysZoomScalar(fc.zs);
    return fieldProject(fc, Xc, Zc, (planeYw - Yr) / kFieldWorldPerCell);
}
int main() {
    int fails = 0, tested = 0, invalid = 0;
    for (double zs : {0.0, 0.35, 1.0, 2.5}) {
        for (double yaw : {0.0, 0.7, -2.2}) {
            SysFieldCam fc; fc.zs = zs; fc.yaw = yaw;
            for (int sx = 8; sx <= 464; sx += 13) {
                for (int sy = 8; sy <= 471; sy += 11) {
                    FieldPoint fp;
                    if (!fieldHoverPoint(fc, double(sx), double(sy), fp))
                        { ++invalid; continue; }
                    Pt p2 = fwd(fc, fp.x, fp.y, fp.z);
                    ++tested;
                    if (std::fabs(p2.x - sx) > 1 || std::fabs(p2.y - sy) > 1) {
                        if (fails < 6)
                            std::printf("FAIL zs=%.2f yaw=%.2f (%d,%d) -> (%.0f,%.0f,%.0f) -> (%d,%d)\n",
                                        zs, yaw, sx, sy, fp.x, fp.y, fp.z, p2.x, p2.y);
                        ++fails;
                    }
                }
            }
        }
    }
    std::printf("hover round-trip: %d valid samples, %d fails(>1px), %d invalid(czm<=0)\n",
                tested, fails, invalid);
    // z-drag law: row 247 -> plane; below 247 -> Yw grows (down).
    SysFieldCam fc; fc.zs = 0.0; fc.yaw = 0.0;
    std::printf("drag: h(247)=%.1f plane=%.1f h(400)-plane=%+.1f h(100)-plane=%+.1f\n",
                sysPointHeightWorldYw(fc, 247.0), kFieldPlaneRatio * sysZoomScalar(0.0),
                sysPointHeightWorldYw(fc, 400.0) - kFieldPlaneRatio * sysZoomScalar(0.0),
                sysPointHeightWorldYw(fc, 100.0) - kFieldPlaneRatio * sysZoomScalar(0.0));
    return fails ? 1 : 0;
}
