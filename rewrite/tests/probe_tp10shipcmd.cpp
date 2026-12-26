// tP10-SHIPCMD F1 probe (docs/re/_wip_tP10SHIPCMD.md): loads the USER'S OWN
// playtest-12 fixture save (work/r1/evidence/tp10shipcmd_repro_03.sav, 'CSAV'
// v4, day 391, ship "Enterprise", star "Crell") through the port's own load
// path and prints, for the Crell system view at the DEFAULT camera:
//   * every fleet record at that star (owner/from/target/hull/posX,Y,Z)
//   * the systemRowList rows (the right-hand pane the user says is inert)
//   * the systemShipObjects projected screen points + depths (what the field
//     draws, and therefore where a click must land for sysShipHit, whose
//     radius is kSysHoverFallbackRadius = 9 px)
//   * the systemOrbits planet dot screen points
// Purpose: name the F1 failure geometrically (is the ship sprite drawn inside
// BatModeWnd at all? is it under the sun sprite where the sun hover arm
// swallows the click?) rather than guessing.
#include <cstdio>
#include <string>

#include "game/campaign.h"
#include "game/camsave.h"
#include "ui/sysview.h"

namespace ag = ascend::game;
namespace au = ascend::ui;

int main(int argc, char** argv) {
    const std::string save = argc > 1 ? argv[1]
        : "/tmp/tp10sc/saves/03.sav";
    const std::string dataRoot = argc > 2 ? argv[2]
        : "/home/hrethric/projects/ascendancy";
    std::string err;
    auto camp = ag::loadCampaignSaveWithTablesFor(save, dataRoot, &err);
    if (!camp) { std::printf("LOAD FAILED %s\n", err.c_str()); return 1; }
    std::printf("loaded %s turn=%d stars=%zu fleet=%zu\n", save.c_str(),
                camp->turn(), camp->galaxy().stars.size(),
                camp->fleet().size());

    // The star the user named, else the player's home star.
    int star = -1;
    for (const auto& s : camp->galaxy().stars)
        if (s.name == "Crell") star = int(s.id);
    if (star < 0) star = camp->homeStarFor(ag::kPlayer);
    std::printf("view star %d (%s) owner %d\n", star,
                star >= 0 ? camp->galaxy().stars[size_t(star)].name.c_str()
                          : "?",
                star >= 0 ? camp->starOwner(star) : -1);

    std::printf("--- fleet records at this star (kind-4 analogs) ---\n");
    for (size_t i = 0; i < camp->fleet().size(); ++i) {
        const auto& sh = camp->fleet()[i];
        std::printf("fleet[%zu] owner=%d from=%d target=%d order=%d hull=%d "
                    "pos=(%.1f,%.1f,%.1f) birth=%d orbitStar=%d name=%s\n",
                    i, sh.owner, sh.from, sh.target, sh.orderTarget,
                    sh.hullClass,
                    double(sh.posX), double(sh.posY), double(sh.posZ),
                    sh.birthTurn, sh.orbitStar, sh.designName.c_str());
    }
    std::printf("--- orbiters (kind-3 analogs) ---\n");
    for (size_t i = 0; i < camp->orbiters().size(); ++i) {
        const auto& o = camp->orbiters()[i];
        std::printf("orbiter[%zu] owner=%d orbitStar=%d from=%d hull=%d "
                    "name=%s\n",
                    i, o.owner, o.orbitStar, o.from, o.hullClass,
                    o.designName.c_str());
    }

    au::SysFieldCam cam;  // the default camera the system view opens with
    std::printf("--- systemShipObjects (default cam yaw=%.2f zs=%.3f) ---\n",
                cam.yaw, cam.zs);
    const auto objs = au::systemShipObjects(*camp, star, cam);
    for (const auto& o : objs)
        std::printf("  ship obj fleet=%d owner=%d hull=%d art=%d pos=(%d,%d) "
                    "foot=(%d,%d) depth=%.1f above=%d\n",
                    o.fleetIndex, o.owner, o.hullClass, o.artRec, o.pos.x,
                    o.pos.y, o.foot.x, o.foot.y, o.depth, o.abovePlane ? 1 : 0);
    std::printf("--- systemOrbits dots (default cam) ---\n");
    const auto dots = au::systemOrbits(*camp, star, cam);
    for (size_t i = 0; i < dots.size(); ++i)
        std::printf("  dot[%zu] pos=(%d,%d) colonised=%d\n", i,
                    dots[i].pos.x, dots[i].pos.y, dots[i].colonised ? 1 : 0);
    std::printf("--- systemRowList (right pane) ---\n");
    const auto rows = au::systemRowList(*camp, star);
    for (size_t i = 0; i < rows.size(); ++i)
        std::printf("  row[%zu] ship=%d owner=%d planet=%d fleetIdx=%d\n", i,
                    rows[i].ship ? 1 : 0, rows[i].shipOwner,
                    rows[i].planetIndex, rows[i].shipFleetIndex);
    // tP10-SHIPCMD L3: the LANE DROPS' screen points (what a lane click must
    // hit) with the far endpoint each names.
    {
        au::SysFieldCam fc;  // default camera, same as the other legs
        const auto lanes = au::systemLaneDrops(*camp, star, fc);
        std::printf("--- systemLaneDrops (default cam) ---\n");
        for (const auto& ld : lanes)
            std::printf("  lane lane=%d far=%d top=(%d,%d) foot=(%d,%d)\n",
                        ld.lane, ld.farStar, ld.top.x, ld.top.y, ld.foot.x,
                        ld.foot.y);
    }
    // The sun's screen point at the default camera (the click-swallowing
    // sprite per tP10-SUNSIZE): the field's pinhole centre.
    std::printf("--- sun disc anchor ---\n");
    const au::Pt sun = au::sysSunDiscAnchor();
    std::printf("  sun anchor (%d,%d)\n", sun.x, sun.y);

    // F2 EXACTNESS LEG (the decisive measurement for the fix): regenerate
    // the planet field positions from the SAVE's OWN cfg.seed/starCount with
    // mapgen's own draw, and compare PER STAR SLOT against the save's star
    // names + planet counts. If every slot matches, the load path can
    // regenerate fx/fz EXACTLY (the law mapgen.h:205 already claims) and old
    // saves are fixed rather than refused. If any slot mismatches, the
    // regeneration route is wrong and the positions must be serialised.
    if (argc > 3 && std::string(argv[3]) == "regen") {
        const unsigned seed = camp->scenarioSeed();
        std::string e2;
        auto st = ag::StarStats::load(dataRoot + "/extracted/ascend00/starstat.txt", &e2);
        auto names = ag::loadStarNames(dataRoot + "/extracted/ascend00/names.txt", &e2);
        ag::MapConfig mc;
        mc.seed = seed;
        mc.starCount = int(camp->galaxy().stars.size());
        ag::Galaxy g = ag::MapGenerator(mc, *st, names).generate();
        const auto& gs = camp->galaxy().stars;
        size_t nameMatch = 0, countMatch = 0, fxMatch = 0;
        for (size_t k = 0; k < gs.size() && k < g.stars.size(); ++k) {
            if (gs[k].name == g.stars[k].name) nameMatch++;
            if (gs[k].planets.size() == g.stars[k].planets.size()) countMatch++;
            for (size_t pk = 0; pk < gs[k].planets.size() &&
                              pk < g.stars[k].planets.size(); ++pk)
                if (gs[k].planets[pk].name == g.stars[k].planets[pk].name)
                    fxMatch++;
        }
        std::printf("REGEN seed=%u stars save=%zu regen=%zu name-slot-match=%zu "
                    "planet-count-match=%zu planet-name-match=%zu\n",
                    seed, gs.size(), g.stars.size(), nameMatch, countMatch,
                    fxMatch);
        for (size_t k = 0; k < gs.size(); ++k)
            if (k >= g.stars.size() || gs[k].name != g.stars[k].name) {
                std::printf("  first MISMATCH slot %zu save='%s' regen='%s'\n", k,
                            gs[k].name.c_str(),
                            k < g.stars.size() ? g.stars[k].name.c_str() : "?");
                break;
            }
        // What the regen WOULD give for the viewed star's planets.
        for (size_t k = 0; k < g.stars.size(); ++k)
            if (g.stars[k].name == "Crell") {
                for (const auto& pl : g.stars[k].planets)
                    std::printf("  regen Crell slot %zu planet %d fx=%.1f fz=%.1f\n",
                                k, pl.index, pl.fx, pl.fz);
                break;
            }
    }
    return 0;
}
