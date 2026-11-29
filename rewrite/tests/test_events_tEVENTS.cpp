// SPDX-License-Identifier: GPL-3.0-or-later

// tEVENTS-1 NOTICE PINS — build-complete (help.txt event01) + free-pop
// (event15) fire law.
// Law source: docs/re/_wip_tEVENTS.md S1 (strings VERBATIM from
// extracted/ascend00/help.txt event01 @2553 text 2556 / event15 @2814 text
// 2817) + S3 (fire gates MEASURED from FUN_00038f68 disasm 0x390a3..0x393a4:
// player-only; event15 = EDGE pop(+0x42)==used(+0x4c) at the counter wrap;
// suppression by pending item unless FLAGS bit 0x20; completion-wins latch).
#include "harness.h"
#include "game/campaign.h"

namespace ag = ascend::game;

ag::Campaign makeCampaignForDemolish(unsigned seed);  // test_campaign.cpp

namespace {
int countWith(const ag::Campaign& c, const std::string& needle) {
    int n = 0;
    for (const auto& e : c.events())
        if (e.text.find(needle) != std::string::npos) ++n;
    return n;
}
std::string planetName(ag::Campaign& c, int star) {
    const auto& s = c.galaxy().stars[size_t(star)];
    return s.planets.empty() ? s.name : s.planets[0].name;
}
// Stage the growth edge: pop == used-pop with the counter one step from the
// wrap (storedProsFor floors at 1, so any planet wraps next advance()).
void stageEdge(ag::Campaign& c, int star) {
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    ps.pop = c.usedPopFor(star);   // zero free pop BEFORE the step
    ps.growthCounter = 49;         // wrap next tick (threshold 50, S6c)
}
}  // namespace

// E1: player planet, edge at the wrap, queue EMPTY -> event15 line EXACTLY
// once, verbatim, carrying the star (0x3935f gate + 0x39396 fallthrough).
TEST(events_free_pop_edge_fires_once_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    stageEdge(c, home);
    c.advance();
    CHECK(countWith(c, " has free population.") == 1);
    CHECK(countWith(c, "Colony " + planetName(c, home) +
                           " has free population.") == 1);
    // The event carries the star for Go^to^Planet (ring record operand).
    for (const auto& e : c.events())
        if (e.text.find(" has free population.") != std::string::npos)
            CHECK(e.star == home);
}

// E2: edge while a REAL project is queued -> suppressed (0x39375..0x39394:
// pending FLAGS bit 0x20 clear -> skip). Factory pending, not complete.
TEST(events_free_pop_suppressed_by_real_queue_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    stageEdge(c, home);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pendingItem = c.itemByName("Factory");
    ps.buildAcc = 0;  // nowhere near cost 30
    c.advance();
    CHECK(countWith(c, " has free population.") == 0);
}

// E3: edge while a PARTY item (Endless Party 33, FLAGS 0x22) is queued ->
// NOT suppressed (the bit-0x20 leg falls through to the fire).
TEST(events_free_pop_party_item_does_not_suppress_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    stageEdge(c, home);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pendingItem = c.itemByName("Endless Party");
    ps.buildAcc = 0;
    c.advance();
    CHECK(countWith(c, "Colony " + planetName(c, home) +
                           " has free population.") == 1);
}

// E4: completion fires event01 EXACTLY once, verbatim, player-only; the
// same tick's edge is swallowed by the latch (0x39131 set / 0x39365 test:
// at most ONE notice per planet per tick, completion wins).
TEST(events_completion_fires_event01_once_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pendingItem = c.itemByName("Factory");
    ps.buildAcc = 29;                        // cost 30, IND 1/turn
    ps.pop = c.usedPopFor(home);             // edge would fire if not latched
    ps.growthCounter = 49;
    c.advance();
    CHECK(countWith(c, "Construction of Factory is complete on " +
                           planetName(c, home) + ".") == 1);
    CHECK(countWith(c, " has free population.") == 0);  // latch: one notice
    CHECK(ps.pendingItem == -1);             // completion state intact
}

// E5: the SAME staging on an AI-owned planet fires NEITHER line (both legs
// gate owner==[0x7458e]: 0x390b2/0x39102 completion, 0x39343 growth).
TEST(events_ai_planet_fires_neither_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    int aiStar = -1;
    for (size_t s = 0; s < c.galaxy().stars.size(); ++s)
        if (int(s) != home && c.starOwner(int(s)) > 0) { aiStar = int(s); break; }
    if (aiStar < 0) { CHECK(false); return; }  // fixture data
    stageEdge(c, aiStar);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(aiStar));
    ps.pendingItem = c.itemByName("Factory");
    ps.buildAcc = 29;
    const std::string nm = planetName(c, aiStar);
    c.advance();
    // Neither notice line may name the AI planet (owner-gate law).
    for (const auto& e : c.events()) {
        if (e.text.find(" has free population.") == std::string::npos &&
            e.text.find("Construction of") == std::string::npos) continue;
        CHECK(e.text.find(nm) == std::string::npos);
    }
}
