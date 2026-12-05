// SPDX-License-Identifier: GPL-3.0-or-later

// tADJ-AI-BUILD PIN — FUN_0003f758 ORBITAL ARMS (0x3f88e..0x3fc40).
// Law source: docs/re/_wip_tADJAI.md W0 (full disasm read
// work/r331_disasm.txt 0x3f758..0x3fc40) + W1 (lane matrix ds:0x45beb MEASURED
// == BFS hop grid over the lane pool, 5000/5000 cells on two banked saves,
// scripts/tADJAI_lanetable.py) + W2 (control-flow corrections: arm-A list cap
// 2, pre-arm gate >=2, queue legs). Item req rows MEASURED from
// extracted/ascend00/planitem.txt this session: 26 req0, 27 req43, 28 req9,
// 29 req37, 30 req61; thresholds 18/22 corpus-constant 5444/5444 (tSYSSCR-23
// W4). Arm lists from payload 0x89360 / ds:0x67b4: A={26,27} cap 2,
// B={28,29,30} cap 3.
#include "game/campaign.h"
#include "harness.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace ag = ascend::game;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

ascend::game::Campaign makeCampaignSized(unsigned seed, int aiCount, int starCount);

namespace {

// A star the AI owns (its home) and one at BFS distance >= 2 from it.
int aiHomeStar(const ag::Campaign& c, int owner) { return c.homeStarFor(owner); }

int starAtHops(const ag::Campaign& c, int owner, int want) {
    const int n = static_cast<int>(c.galaxy().stars.size());
    for (int s = 0; s < n; ++s)
        if (c.laneHopsFromHome(owner, s) == want) return s;
    return -1;
}

// Raise (IND+RES) at `star` to at least `target` using req-255 items
// (Factory IND 1, Laboratory RES 1 — planitem rows 0/2, both always
// available so the research filter is untouched). The test never assumes
// the compression curve: it MEASURES storedIndFor+storedResFor after each
// add and stops when the measured quotient crosses the target.
void raiseIndRes(ag::Campaign& c, int star, int target) {
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int fac = c.itemByName("Factory"), lab = c.itemByName("Laboratory");
    while (c.storedIndForTest(star) + c.storedResForTest(star) < target) {
        ps.items.push_back(ps.items.size() % 2 ? lab : fac);
        if (ps.items.size() > 400) return;  // guard: curve plateaus
    }
}

int ringCapacity(const ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    return static_cast<int>(ps.cellClasses.size()) - ps.surfaceCells;
}

}  // namespace

// (1) LANE LAW: adj = hops<3 ? 2*(3-hops) : 0 (W0 index math + W1 BFS
//     identity: hops 0->6, 1->4, 2->2, >=3 or unreachable -> 0).
TEST(campaign_orbital_lane_adjust_tadjai) {
    CHECK(ag::Campaign::orbitalLaneAdjustForHops(0) == 6);
    CHECK(ag::Campaign::orbitalLaneAdjustForHops(1) == 4);
    CHECK(ag::Campaign::orbitalLaneAdjustForHops(2) == 2);
    CHECK(ag::Campaign::orbitalLaneAdjustForHops(3) == 0);
    CHECK(ag::Campaign::orbitalLaneAdjustForHops(9) == 0);
    CHECK(ag::Campaign::orbitalLaneAdjustForHops(-1) == 0);  // unreachable
    REQUIRE_DATA();
    auto c = makeCampaignSized(2, 6, 50);
    const int home = aiHomeStar(c, 1);
    CHECK(home >= 0);
    CHECK(c.laneHopsFromHome(1, home) == 0);
    for (int nb : c.galaxy().neighbours(home))
        CHECK(c.laneHopsFromHome(1, nb) == 1);
    // BFS symmetry on a sampled pair (matrix symmetric: ships.md L2 census
    // sym_viol 0; W1 C1 star self-index identity 100/100).
    const int far = starAtHops(c, 1, 2);
    if (far >= 0) CHECK(c.laneHopsFromHome(1, far) == 2);
}

// (2) ADJ FIRES THROUGH THE THRESHOLD: at the owner's HOME (hops 0, adj 6)
//     arm A fires at measured quotient 13 (13 > 18-6=12) and arm B does NOT
//     (13 <= 22-6=16); at a hops-2 star (adj 2) quotient 17 fires arm A
//     (17 > 16) but NOT arm B (17 <= 20). Without the adj neither firing
//     pattern is possible (13<=18 and 17<=18 would both fail arm A).
TEST(campaign_orbital_lane_adjust_fires_tadjai) {
    REQUIRE_DATA();
    auto c = makeCampaignSized(2, 6, 50);
    const int home = aiHomeStar(c, 1);
    const int far = starAtHops(c, 1, 2);
    if (home < 0 || far < 0) return;
    c.setAllTechs(1, true);  // both arms' req rows owned
    raiseIndRes(c, home, 13);
    const int qHome = c.storedIndForTest(home) + c.storedResForTest(home);
    CHECK(qHome >= 13 && qHome <= 18);  // inside the adj-6 firing window
    const int pickHome = c.aiOrbitalBuildPick(1, home);
    CHECK(pickHome == c.itemByName("Orbital Shield"));  // arm A, first kept
    raiseIndRes(c, far, 17);
    const int qFar = c.storedIndForTest(far) + c.storedResForTest(far);
    CHECK(qFar >= 17 && qFar <= 18);  // fires A only with adj>=2 (hops<=2)
    const int pickFar = c.aiOrbitalBuildPick(1, far);
    CHECK(pickFar == c.itemByName("Orbital Shield"));
    // Control: same quotient band at hops>=3 (adj 0) must NOT fire arm A.
    const int vfar = starAtHops(c, 1, 3);
    if (vfar >= 0) {
        raiseIndRes(c, vfar, 17);
        const int qv = c.storedIndForTest(vfar) + c.storedResForTest(vfar);
        if (qv <= 18) CHECK(c.aiOrbitalBuildPick(1, vfar) == -1);
    }
}

// (3) RESEARCH FILTER (0x3fa73 owned-bit): with NO techs owned, arm A keeps
//     only Orbital Shield (req row 0 is the requiresAvailable... NO: req 0
//     needs row 0 OWNED) — with zero techs BOTH arm-A rows fail the filter
//     (26 req0, 27 req43) and both arm-B rows fail (req 9/37/61), so the
//     pick is -1 even with a firing quotient; owning row 0 alone keeps ONLY
//     item 26 (27 req43 filtered -> the all-kept-queued rng leg can never
//     pick 27).
TEST(campaign_orbital_research_filter_tadjai) {
    REQUIRE_DATA();
    auto c = makeCampaignSized(2, 6, 50);
    const int home = aiHomeStar(c, 1);
    if (home < 0) return;
    raiseIndRes(c, home, 13);
    const int q = c.storedIndForTest(home) + c.storedResForTest(home);
    CHECK(q >= 13 && q <= 18);
    // No techs at all: kept==0 both arms -> 0x3fc40 return.
    c.setAllTechs(1, false);
    CHECK(c.aiOrbitalBuildPick(1, home) == -1);
    // Own row 0 only: arm A keeps {26}; 27 filtered (req 43).
    c.setTechRowOnlyForTest(1, 0);
    const int pick = c.aiOrbitalBuildPick(1, home);
    CHECK(pick == c.itemByName("Orbital Shield"));
    // Item 26 already in slots, 27 filtered -> kept={26} all-queued -> rng
    // leg queues 26 ANYWAY (0x3fb03): deterministic single-candidate.
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.items.push_back(c.itemByName("Orbital Shield"));
    CHECK(c.aiOrbitalBuildPick(1, home) == c.itemByName("Orbital Shield"));
}

// (4) PRE-ARM GATE 0x3f9aa: empty orbital ring slots >= 2 (jl 0x3fc40 —
//     the >=2 boundary, NOT >2; >2 is branch a's gate at 0x3f894). Fill the
//     ring to capacity-1 -> pick -1 despite a firing quotient and all techs;
//     one slot back -> fires.
TEST(campaign_orbital_ring_gate_tadjai) {
    REQUIRE_DATA();
    auto c = makeCampaignSized(2, 6, 50);
    const int home = aiHomeStar(c, 1);
    if (home < 0) return;
    c.setAllTechs(1, true);
    raiseIndRes(c, home, 13);
    const int q = c.storedIndForTest(home) + c.storedResForTest(home);
    CHECK(q >= 13 && q <= 18);
    const int cap = ringCapacity(c, home);
    CHECK(cap == 10);  // ring = [surfaceCells, +10) (campaign.h S10 law)
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    const int yard = c.itemByName("Shipyard");  // ring item, req 0-safe?
    // Shipyard req row is 0 per planitem row 22; techs are all-owned here.
    for (int k = 0; k < cap - 1; ++k) ps.items.push_back(yard);
    CHECK(c.aiOrbitalBuildPick(1, home) == -1);  // 10-9=1 < 2 -> 0x3f9b3 jl
    ps.items.push_back(yard);                    // ring FULL -> still -1
    CHECK(c.aiOrbitalBuildPick(1, home) == -1);
    ps.items.pop_back();
    ps.items.pop_back();                         // 8 empty -> fires
    CHECK(c.aiOrbitalBuildPick(1, home) == c.itemByName("Orbital Shield"));
}

// (6) ARM B BAND + FALL-THROUGH (0x3fb33..0x3fc40): the arms divide by
//     DIFFERENT threats (0x3fa4f /div [59] shields vs arm-B /div [58]
//     orbital weapons), so arm B fires exactly when qA <= 18-adj AND
//     qB > 22-adj. Fixtures on stars at hops>=3 (adj 0) with shT=2
//     (items 26+27, flags bit8) + orbT=1 (item 28, flags bit4):
//       IR ~19..22: qA=IR/2<=11 fails A; qB=IR/1<=22 fails B -> -1
//                   (MUTATION: T_B=18 would fire here).
//       IR ~24..30: qB>22 fires B; kept (tech row 9 = item 28 req only)
//                   = {28} already in slots -> rng leg queues 28 ANYWAY.
//     Fall-through fixture (hops==2, adj 2, NO shields -> shT 0): tech row
//     9 only makes arm A kept-EMPTY at a firing qA -> clean falls to arm B
//     (q=IR > 20) and queues 28; a break-instead-of-continue mutant returns
//     -1 (0x3fab6 jg is a CONTINUE to arm B, not an exit).
TEST(campaign_orbital_arm_b_band_tadjai) {
    REQUIRE_DATA();
    auto c = makeCampaignSized(2, 6, 50);
    const int home = aiHomeStar(c, 1);
    const int n = static_cast<int>(c.galaxy().stars.size());
    int sA = -1, sB = -1, sF = -1;
    for (int s = 0; s < n && (sA < 0 || sB < 0 || sF < 0); ++s) {
        if (s == home) continue;
        const int h = c.laneHopsFromHome(1, s);
        if (h >= 3) { if (sA < 0) sA = s; else if (sB < 0) sB = s; }
        else if (h == 2 && sF < 0) sF = s;
    }
    if (sA < 0 || sB < 0 || sF < 0) return;  // map shape without both bands
    const int sh26 = c.itemByName("Orbital Shield"),
              sh27 = c.itemByName("Orbital Mega Shield"),
              mb28 = c.itemByName("Orbital Missile Base");
    auto& pA = const_cast<ag::PlanetState&>(c.planetAt(sA));
    auto& pB = const_cast<ag::PlanetState&>(c.planetAt(sB));
    for (auto* p : {&pA, &pB}) {
        p->items.push_back(sh26); p->items.push_back(sh27);  // shT = 2
        p->items.push_back(mb28);                            // orbT = 1
    }
    c.setTechRowOnlyForTest(1, 9);  // keeps ONLY item 28 (req 9)
    // sA: raise to just over 18 (qA fails, qB must still fail clean).
    raiseIndRes(c, sA, 19);
    const int qa = c.storedIndForTest(sA) + c.storedResForTest(sA);
    CHECK(qa >= 19 && qa <= 22);  // band: A fails (<=18), B fails clean (<=22)
    if (qa >= 19 && qa <= 22)
        CHECK(c.aiOrbitalBuildPick(1, sA) == -1);
    // sB: raise past 22 -> arm B fires, kept {28} all-queued -> rng queues 28.
    raiseIndRes(c, sB, 24);
    const int qb = c.storedIndForTest(sB) + c.storedResForTest(sB);
    CHECK(qb >= 24 && qb <= 36);  // qB>22 fires; qA=qb/2<=18 keeps A silent
    if (qb >= 24 && qb <= 36)
        CHECK(c.aiOrbitalBuildPick(1, sB) == mb28);
    // sF: fall-through (arm A kept-empty -> arm B). No shields/weapons.
    raiseIndRes(c, sF, 21);
    const int qf = c.storedIndForTest(sF) + c.storedResForTest(sF);
    CHECK(qf >= 21 && qf <= 22);  // qA=IR>16 fires A (kept 0); qB>20 fires B
    if (qf >= 21 && qf <= 22)
        CHECK(c.aiOrbitalBuildPick(1, sF) == mb28);
}

// (5) SOURCE PINS (tSPEC-1 idiom: anchor statements, skip comments).
TEST(campaign_orbital_source_tadjai) {
    const fs::path p = kRepo / "rewrite/src/game/campaign.cpp";
    const fs::path ph = kRepo / "rewrite/src/game/campaign.h";
    std::ifstream f(p);
    CHECK(f.is_open());
    std::ifstream fh(ph);
    CHECK(fh.is_open());
    if (!f.is_open() || !fh.is_open()) return;
    std::stringstream ss; ss << f.rdbuf();
    std::stringstream ssh; ssh << fh.rdbuf();
    const std::string src = ss.str() + "\n" + ssh.str();
    auto codeHas = [&](const std::string& lit) {
        size_t pos = 0;
        while ((pos = src.find(lit, pos)) != std::string::npos) {
            size_t ls = src.rfind('\n', pos);
            std::string line = src.substr(ls + 1, pos - ls - 1);
            if (line.find("//") == std::string::npos) return true;
            pos += lit.size();
        }
        return false;
    };
    // Corpus-constant thresholds 18/22 (row+0x1aa/+0x1ac, 5444/5444).
    CHECK(codeHas("kOrbitalShieldThreshold = 18"));
    CHECK(codeHas("kOrbitalWeaponThreshold = 22"));
    // Lane adjust law hops<3 ? 2*(3-hops) : 0 (0x3f9cf..0x3fa28).
    CHECK(codeHas("hops >= 0 && hops < 3 ? 2 * (3 - hops) : 0"));
    // Pre-arm gate >= 2 (0x3f9b0 cmp 2 / jl).
    CHECK(codeHas("10 - occupiedRing < 2"));
    // Divide guard (0x3fa36 store-1-if-zero) + fire test shape.
    CHECK(codeHas("indRes / std::max(1, threat) <= thresh"));
    // Arm lists verbatim (payload 0x89360 / ds:0x67b4) with caps 2/3.
    CHECK(codeHas("\"Orbital Shield\""));
    CHECK(codeHas("\"Orbital Mega Shield\""));
    CHECK(codeHas("\"Orbital Missile Base\""));
    CHECK(codeHas("\"Short Range Orbital Whopper\""));
    CHECK(codeHas("\"Long Range Orbital Whopper\""));
    CHECK(codeHas("cap = arm == 0 ? 2 : 3"));
    // Selector wiring: arms run in the SAME selector call after the
    // shipyard channel and consume the turn on a pick.
    CHECK(codeHas("aiOrbitalBuildPick(o, s); pick >= 0"));
}
