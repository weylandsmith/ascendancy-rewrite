// SPDX-License-Identifier: GPL-3.0-only

// tFIRSTCONTACT PIN (D34: "an invading ship must first trigger the
// 'unidentified ship ... transmission from an unknown species' FIRST-CONTACT
// event before capture is possible"). LAW (docs/re/_wip_tFIRSTCONTACT.md S8):
// the vendor dispatch FUN_0004a74c 0x4a8c2..0x4a937 fires ONLY at the
// lane-progress==endpoint point (0x4a8b5/0x4a8c2 fcomp [esi+0x9e]) and picks
// the leg by the ship's owner: owner == viewer -> FUN_00045e48, else iff star
// vision (0x4a911) -> FUN_00046144. BOTH legs test the star latch byte
// [star]+0x48304 bit 0 first (0x45e8d/0x45e9b return, 0x46213) — set after
// queueing (0x4611c/0x4623e), cleared only by the scenario sweep 0x24e39.
// Leg A scans empires at relation state 0 (row(viewer)+0x1c0+r == 0, 0x45ed7)
// named by the star's vision bytes, FIRST match breaks (0x45f0a), and the
// EP_FINDRACE body 0x45f0f..0x45f52 IS the contact — BOTH state bytes
// (row(p)[r] 0x45f13, row(r)[p] 0x45f3c) and BOTH attitudes with their own
// START_ATTITUDE (0x45f26, 0x45f52). Leg B: relation 0 -> event08 + the same
// bookkeeping (0x461a8); relation 2 -> event09 (0x461fe); else silent.
// Strings verbatim: help.txt event04 text 2615-2616, event08 text 2702-2703,
// event09 text 2746.
//
// PORT MODEL (documented in firstContactPhase): noticeStar_ carries the per-STAR
// latch; contacted_ row 0 carries the relation state the notices gate on.
#include "game/campaign.h"
#include "harness.h"

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

namespace ag = ascend::game;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

namespace {

struct FcTables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};

const FcTables& fcTables() {
    static const FcTables t = [] {
        FcTables x;
        std::string err;
        auto st = ag::StarStats::load((kRepo / "extracted/ascend00/starstat.txt").string(), &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames((kRepo / "extracted/ascend00/names.txt").string(), &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 2; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

// CROSS galaxy: lanes 0-2, 1-2, 2-3, 3-4. STAR (2, "Charlie") is the meeting
// point: neighbours Alpha (0), Beta (1) and Delta (3). Staged owners: player 0
// owns Alpha; owner 1 owns Beta; owner 2 owns Delta. Delta is NOT adjacent to
// any player star, so owner 2 stays UNKNOWN until an arrival (or the OQ-026
// adjacency leg after a claim) says otherwise.
ag::Campaign fixtureFc(int aiCount = 2) {
    const FcTables& t = fcTables();
    ag::Galaxy g;
    const char* nm[5] = {"Alpha", "Beta", "Charlie", "Delta", "Echo"};
    for (int i = 0; i < 5; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = std::string(nm[i]) + " I";
        st.id = i;
        st.x = 100 * i;
        st.y = (i == 2) ? 0 : 1;
        st.name = nm[i];
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    g.lanes.push_back({0, 2});
    g.lanes.push_back({1, 2});
    g.lanes.push_back({2, 3});
    g.lanes.push_back({3, 4});
    ag::CampaignConfig cfg;
    cfg.seed = 4242;
    cfg.aiCount = aiCount;
    cfg.freeForAll = false;
    std::vector<ag::SpeciesAbility> ab{
        ag::SpeciesAbility::HealShips, ag::SpeciesAbility::BuildOnBlack};
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos,
                   {t.ai[0], t.ai[1]}, ab, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, 0);
    c.setStarOwnerForTest(1, 1);
    c.setStarOwnerForTest(2, -1);   // the ctor's random home pick may have
                                    // landed an AI on Charlie; the fixture
                                    // needs the meeting star UNOWNED
    c.setStarOwnerForTest(3, aiCount > 1 ? 2 : -1);
    return c;
}

int countWith(const ag::Campaign& c, const std::string& needle) {
    int n = 0;
    for (const auto& e : c.events())
        if (e.text.find(needle) != std::string::npos) ++n;
    return n;
}

const char* kEvent04 = "player: We've entered the Charlie system and we're "
                       "receiving a transmission from an unknown species.";
const char* kEvent08 = "An unidentified ship has entered the Charlie system "
                       "which we occupy.  They seem to be contacting us.";

}  // namespace

// P1: ONE player arrival at the meeting star queues the help.txt event04 line
// VERBATIM, exactly once (the -1 flag breaks the scan, 0x45f0a — two fires
// would be two notices).
TEST(first_contact_player_arrival_event04_verbatim) {
    REQUIRE_DATA();
    auto c = fixtureFc();
    c.setFleetForTest({{0, 0, 2}});
    c.advance();
    CHECK(countWith(c, kEvent04) == 1);
}

// P2: the STAR latch (0x45e9b). Two transports arrive at the same star the same
// turn: the vendor notifies ONCE per star, so the second transport of the SAME
// turn is silent even though a second, still-unknown empire (Delta's owner) is
// also seen at that star. Mutation "latch gate removed" fires twice here.
TEST(first_contact_star_latch_one_notice_per_star) {
    REQUIRE_DATA();
    auto c = fixtureFc();
    c.setFleetForTest({{0, 0, 2}, {0, 0, 2}});
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 1);
}

// P3: no alien presence seen at the arrival star -> silence (the scan marks
// only empires the star names; 0x45ee2..0x45f08, self skipped at 0x45ed0).
// Charlie's two alien presences are Beta (star 1) and Delta (star 3) — strip
// BOTH; the player's own adjacent Alpha must NOT count (viewer skip).
TEST(first_contact_no_notice_without_presence) {
    REQUIRE_DATA();
    auto c = fixtureFc();
    c.setStarOwnerForTest(1, -1);
    c.setStarOwnerForTest(3, -1);
    c.setFleetForTest({{0, 0, 2}});
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 0);
    CHECK(countWith(c, "unidentified ship has entered") == 0);
}

// P4 (the D34 capture-pre-condition): the notice and the relation flip fire
// together — the vendor pays contact INSIDE the notice body 0x45f0f..0x45f52.
TEST(first_contact_notice_establishes_knowledge) {
    REQUIRE_DATA();
    auto c = fixtureFc();
    CHECK(!c.playerKnows(1));
    c.setFleetForTest({{0, 0, 2}});
    c.advance();
    CHECK(c.playerKnows(1));
}

// P5: the MIRROR leg (FUN_00046144 -> help.txt event08, EP_RACEFINDUS) fires
// verbatim when an UNKNOWN empire's transport arrives at a star the player has
// vision of (owns it or a lane-adjacent star — 0x4a911's vision bytes).
TEST(first_contact_alien_arrival_event08_verbatim) {
    REQUIRE_DATA();
    auto c = fixtureFc();
    c.setFleetForTest({{2, 3, 2}});   // owner 2 Delta -> Charlie (adjacent to
                                      // player's Alpha via lane 0-2)
    c.advance();
    CHECK(countWith(c, kEvent08) == 1);
}

// P6: once known, an arrival is NOT an EP_RACEFINDUS any more (leg B gates on
// the relation byte, 0x461a4/0x461fe). First the player's arrival contacts
// owner 1 at Charlie (which star-latches Charlie), then owner 1's transport
// arrives at ALPHA — player-owned (vision gate) and never notified, so the
// ONLY thing that can silence it is the relation gate. aiCount=2: with one AI
// the player holding both homes wins "Captured" instantly.
TEST(first_contact_known_arrival_is_silent) {
    REQUIRE_DATA();
    auto c = fixtureFc(2);
    c.setFleetForTest({{0, 0, 2}});   // meeting with owner 1 (Beta adjacent)
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 1);
    c.setFleetForTest({{1, 1, 0}});   // Alpha: un-latched, player vision
    c.advance();
    CHECK(countWith(c, "unidentified ship has entered") == 0);
    CHECK(countWith(c, "hostile ship belonging") == 0);
}

// P8: relation 2 (WAR) routes leg B to event09, not event08 (0x461fe). Contact
// owner 1 first (peace, event04 at Charlie), then declare war; owner 1's next
// arrival at the player's vision is "A hostile ship belonging to the <name>
// has just entered the <star> system." (help.txt `help event09`,
// EP_BADSHIPENTERS, text 2746 verbatim).
TEST(first_contact_war_arrival_event09_verbatim) {
    REQUIRE_DATA();
    // aiCount=2: with one AI the player holding both homes wins "Captured"
    // instantly and advance() short-circuits before the second arrival.
    auto c = fixtureFc(2);
    c.setFleetForTest({{0, 0, 2}});
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 1);
    c.setWarForTest(0, 1, true);
    c.setFleetForTest({{1, 1, 0}});   // Alpha (player-owned, never notified —
                                      // Charlie is star-latched by the event04)
    c.advance();
    CHECK(countWith(c, "unidentified ship has entered") == 0);
    CHECK(countWith(c, "A hostile ship belonging to the ") == 1);
}

// P9: a SECOND player arrival, at an UN-LATCHED star where the only alien
// presence is an empire we already contacted, is silent — Leg A gates on the
// relation STATE (0x45ed7 `cmp byte [row+0x1c0+r], 0`), not just the star bit.
// (Charlie is latched by the first notice; Beta is not, and owner 1 sits on it.)
TEST(first_contact_second_player_arrival_known_empire_silent) {
    REQUIRE_DATA();
    auto c = fixtureFc(2);
    c.setFleetForTest({{0, 0, 2}});   // contact owner 1 at Charlie
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 1);
    c.setFleetForTest({{0, 0, 1}});   // player transport onto Beta (owner 1's
                                      // star; star un-latched)
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 1);
}

// P7 INVERTED by tHANS-1 (docs/re/_wip_tHANS1.md S1-S3). The old pin asserted
// "SA_KnowRaces pre-contacts NOBODY" from three consumer sweeps that covered
// the ability dispatcher 0x43b10 and the chooser — and MISSED the scenario
// init FUN_00022ce4 final ability loop. MEASURED LAW (4/4 fresh vendor
// campaigns, 19 early saves: state 1 on 20/20 ability-4-touching pairs, zero
// nonzero on 207 saves without one; attitude arithmetic exact on ck001):
// every pair touching the ability-4 race starts at relation state 1 with both
// attitudes seeded to the row-owner's own START_ATTITUDE. Player Hanshak =>
// playerKnows(e) true at t0 and dipState_[e-1].attitude == e's START; AI
// Hanshak => contacted_ seeds bidirectionally (playerKnows true) but the two
// attitude cells sit on rows with no port-side home (dipState_ is AI->player),
// so attitudes stay unseeded — the documented port residue.
TEST(know_races_precontacts_everyone_tHANS1) {
    REQUIRE_DATA();
    const FcTables& t = fcTables();
    ag::Galaxy g;
    for (int i = 0; i < 5; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = "S" + std::to_string(i);
        st.id = i;
        st.x = 100 * i;
        st.name = "S" + std::to_string(i);
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    for (int i = 0; i + 1 < 5; ++i) g.lanes.push_back({i, i + 1});
    ag::CampaignConfig cfg;
    cfg.seed = 99;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    cfg.playerSpecies = 4;  // HANSHAKS / SA_KnowRaces (docs/re/species.md)
    std::vector<ag::SpeciesAbility> ab{
        ag::SpeciesAbility::HealShips, ag::SpeciesAbility::BuildOnBlack};
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos,
                   {t.ai[0], t.ai[1]}, ab, &err);
    if (!err.empty()) std::abort();
    c.setStarOwnerForTest(0, 0);
    c.setStarOwnerForTest(2, 2);
    CHECK(c.abilityOf(0) == ag::SpeciesAbility::KnowRaces);
    CHECK(c.playerKnows(1));                       // discovered from the start
    CHECK(c.playerKnows(2));
    CHECK(c.dipStateAt(0).attitude == t.ai[0].values.startAttitude);  // 340
    CHECK(c.dipStateAt(1).attitude == t.ai[1].values.startAttitude);  // 340
    // State-1 pair: the arrival leg's state!=0 gate SUPPRESSES event04
    // (vendor EP_FINDRACE 0->1-only law, diplomacy.md §18).
    c.setFleetForTest({{0, 0, 2}});
    c.advance();
    CHECK(countWith(c, "transmission from an unknown species") == 0);
}

// AI-held Hanshak seeds the SAME state matrix (vendor branch has NO player
// gate) but no port-side attitude cells (dipState_ is AI->player; the seeded
// cells live on row(o) toward the Hanshak and row(H) — neither maps).
TEST(know_races_ai_hanshak_seeds_state_only_tHANS1) {
    REQUIRE_DATA();
    const FcTables& t = fcTables();
    ag::Galaxy g;
    for (int i = 0; i < 5; ++i) {
        ag::Star st;
        ag::Planet pl;
        pl.index = 0;
        pl.name = "S" + std::to_string(i);
        st.id = i;
        st.x = 100 * i;
        st.name = "S" + std::to_string(i);
        st.planets.push_back(pl);
        g.stars.push_back(st);
    }
    for (int i = 0; i + 1 < 5; ++i) g.lanes.push_back({i, i + 1});
    ag::CampaignConfig cfg;
    cfg.seed = 99;
    cfg.aiCount = 2;
    cfg.freeForAll = false;
    std::vector<ag::SpeciesAbility> ab{
        ag::SpeciesAbility::KnowRaces, ag::SpeciesAbility::BuildOnBlack};
    std::string err;
    ag::Campaign c(cfg, g, &t.tree, t.items, t.gizmos,
                   {t.ai[0], t.ai[1]}, ab, &err);
    if (!err.empty()) std::abort();
    CHECK(c.abilityOf(1) == ag::SpeciesAbility::KnowRaces);
    CHECK(c.playerKnows(1));    // pair (player, Hanshak) seeded state-1
    CHECK(!c.playerKnows(2));   // non-touching pair stays state-0
    // No port home for EITHER seeded cell: dipStateAt(0) is the Hanshak's own
    // row (vendor seeds ITS cells toward others := Hanshak START — unmapped)
    // and dipStateAt(1) is owner 2's row toward the PLAYER (vendor seeds
    // owner 2's cell toward the HANSHAK, not toward the player — must NOT be
    // seeded here; mutation M2 law).
    CHECK(c.dipStateAt(0).attitude == 0);
    CHECK(c.dipStateAt(1).attitude == 0);
}

TEST(fc_debug_p8) {
    REQUIRE_DATA();
    auto c = fixtureFc(1);
    c.setFleetForTest({{0, 0, 2}});
    c.advance();
    for (const auto& e : c.events()) printf("T2: %s\n", e.text.c_str());
    c.setWarForTest(0, 1, true);
    c.setFleetForTest({{1, 1, 0}});
    c.advance();
    for (const auto& e : c.events()) printf("T3: %s\n", e.text.c_str());
    printf("owner2=%d knows1=%d\n", c.starOwner(2), (int)c.playerKnows(1));
}
