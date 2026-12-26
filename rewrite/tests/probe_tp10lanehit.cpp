// tP10-SHIPCMD L3 probe: does sysHoverHit resolve a click on Crell's lane
// drops to SysHoverKind::Lane with the right farStar, at the default camera?
#include <cstdio>
#include <string>
#include "game/campaign.h"
#include "game/camsave.h"
#include "ui/sysview.h"
#include "ui/statuslist.h"
#include "formats/shp.h"

namespace ag = ascend::game;
namespace au = ascend::ui;

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    const std::string save = argc > 1 ? argv[1] : "/tmp/tp10sc/saves/03.sav";
    const std::string dataRoot = argc > 2 ? argv[2]
        : "/home/hrethric/projects/ascendancy";
    std::string err;
    auto camp = ag::loadCampaignSaveWithTablesFor(save, dataRoot, &err);
    if (!camp) { std::printf("LOAD FAILED %s\n", err.c_str()); return 1; }
    int star = -1;
    for (const auto& s : camp->galaxy().stars)
        if (s.name == "Crell") star = int(s.id);
    if (star < 0) star = camp->homeStarFor(ag::kPlayer);
    au::SysFieldCam fc;
    auto lanes = au::systemLaneDrops(*camp, star, fc);
    std::printf("lanes=%zu\n", lanes.size());
    ascend::formats::ShapeLibrary lanesLib;
    std::string lerr;
    bool loaded = lanesLib.load(dataRoot + "/extracted/ascend01/data/lanes.shp",
                                &lerr);
    std::printf("lanes.shp load=%d count=%u err=%s\n", loaded ? 1 : 0,
                lanesLib.count(), lerr.c_str());
    au::SysHoverArt laneArt;
    double scale = au::sysFieldSpriteScale(fc.zs);
    if (lanesLib.count() > au::kLaneShapeRecord) {
        const auto& r = lanesLib.record(au::kLaneShapeRecord);
        laneArt = au::SysHoverArt{int(r.left), int(r.top), int(r.width),
                                  int(r.height)};
        std::printf("lane rec0 bbox l=%d t=%d w=%d h=%d scale=%.3f\n",
                    laneArt.left, laneArt.top, laneArt.w, laneArt.h, scale);
    }
    au::Pt sunPt = au::fieldProject(fc, 0.0, 0.0,
                                    au::sysSunHeightCells(fc.zs));
    const auto dots = au::systemOrbits(*camp, star, fc);
    std::printf("sun anchor (%d,%d)\n", sunPt.x, sunPt.y);
    for (const auto& ld : lanes) {
        const au::Pt pts[] = {ld.top, ld.foot,
                              au::Pt{(ld.top.x + ld.foot.x) / 2,
                                     (ld.top.y + ld.foot.y) / 2},
                              au::Pt{ld.top.x, ld.top.y - 5},
                              au::Pt{ld.foot.x + 2, ld.foot.y + 2}};
        for (const auto& pt : pts) {
            auto h = au::sysHoverHit(dots, {}, 0.0, sunPt, lanes, pt,
                                     laneArt, scale);
            std::printf("lane %d far %d drop(%d,%d)-(%d,%d) pt(%d,%d) -> kind %d idx %d far %d\n",
                        ld.lane, ld.farStar, ld.top.x, ld.top.y, ld.foot.x,
                        ld.foot.y, pt.x, pt.y, int(h.kind), h.index,
                        h.farStar);
        }
    }
    return 0;
}
