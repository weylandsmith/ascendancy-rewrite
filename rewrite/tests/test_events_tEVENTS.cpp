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

// E3 (RE-PINNED tEVENTS-1 iteration 2 — probe scripts/tEVENTS_probe.cpp):
// edge while a PARTY item (Endless Party 33, COST 1, FLAGS 0x22 per
// planitem.txt row @156) is queued. The pending-FLAGS-0x20 leg at 0x39375 is
// UNREACHABLE for party items in BOTH engines: COST 1 + storedIndFor >= 1
// ALWAYS (colonyChannel t19 grant at acc 0, campaign.cpp:79) means the item
// completes on the tick it is queued, so the wrap tick is ALWAYS a
// completion tick -> the 0x39131/0x39365 latch makes event01 win and event15
// stay silent. Pinned: event01 fires verbatim, event15 absent, the pop step
// still happens (free pop created), and the party STANDS in the item list
// (never observed pending-incomplete). The t2 wrap with an EMPTY queue
// firing event15 is E1's pin.
TEST(events_free_pop_party_completion_wins_latch_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    stageEdge(c, home);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pendingItem = c.itemByName("Endless Party");
    ps.buildAcc = 0;
    const int popBefore = int(ps.pop);
    c.advance();
    CHECK(countWith(c, "Construction of Endless Party is complete on " +
                           planetName(c, home) + ".") == 1);
    CHECK(countWith(c, " has free population.") == 0);  // latch: completion
    CHECK(int(ps.pop) == popBefore + 1);                // growth step intact
    bool partyBuilt = false;
    for (int it : ps.items) if (it == c.itemByName("Endless Party")) partyBuilt = true;
    CHECK(ps.pendingItem == -1 && partyBuilt);  // pending reset; item stands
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

// E6: the gate is an EDGE, not a level (0x3935f tests pop(+0x42)==used
// (+0x4c) BEFORE the increment). A planet that ALREADY has free pop at the
// wrap fires NOTHING — a level test (pop>=used) would re-notify every step.
TEST(events_free_pop_no_repeat_when_already_free_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pop = c.usedPopFor(home) + 1;  // free pop exists BEFORE the step
    ps.growthCounter = 49;
    ps.pendingItem = -1;
    c.advance();
    CHECK(countWith(c, " has free population.") == 0);
}

// E7: star operand — every free-pop/completion notice carries its planet's
// star (the vendor ring entry stores the planet record at +0x4760; the
// EVENTWIN pump routes Go^to^Planet from it). -1 would strand the button.
TEST(events_notices_carry_their_star_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pendingItem = c.itemByName("Factory");
    ps.buildAcc = 29;                     // completes this tick
    c.advance();
    int seen = 0;
    for (const auto& e : c.events()) {
        if (e.text.find(" has free population.") == std::string::npos &&
            e.text.find("Construction of") == std::string::npos) continue;
        ++seen;
        CHECK(e.star == home);
    }
    CHECK(seen >= 1);
}

// E8: AI-owned planet, edge at the wrap, EMPTY queue -> no free-pop notice
// names the AI planet (growth-leg owner gate 0x39343). E5's staging
// completes its pending item, so it never traverses THIS leg — without E8
// an owner-gate mutant on the no-pending path survives.
TEST(events_ai_edge_empty_queue_fires_neither_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    int aiStar = -1;
    for (size_t s = 0; s < c.galaxy().stars.size(); ++s)
        if (int(s) != home && c.starOwner(int(s)) > 0) { aiStar = int(s); break; }
    if (aiStar < 0) { CHECK(false); return; }  // fixture data
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(aiStar));
    ps.pop = c.usedPopFor(aiStar);
    ps.growthCounter = 49;
    ps.pendingItem = -1;
    const std::string nm = planetName(c, aiStar);
    c.advance();
    for (const auto& e : c.events())
        CHECK(e.text.find(nm) == std::string::npos ||
              (e.text.find(" has free population.") == std::string::npos &&
               e.text.find("Construction of") == std::string::npos));
}

// E9: the edge flag is CONSUMED at the gate even when SUPPRESSED (the
// vendor latch is a register inside one per-planet call — a suppressed wrap
// must not leak a notice on a LATER tick). Staging: edge + Factory about to
// complete. t1 = completion: event01 fires, event15 suppressed by the
// latch. THEN the queue is emptied (staged: player cancels; the t1 selector
// had already re-queued). t2 gate sees NO pending and NO completion: a
// leaked flag would fire a spurious notice. Expect: event01 once, event15
// ZERO.
TEST(events_suppressed_edge_does_not_leak_tEVENTS1) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pop = c.usedPopFor(home);          // edge at t1's wrap
    ps.growthCounter = 49;
    ps.pendingItem = c.itemByName("Factory");
    ps.buildAcc = 29;                     // completes t1
    c.advance();
    ps.pendingItem = -1;                  // queue emptied before t2
    c.advance();
    CHECK(countWith(c, "Construction of Factory is complete on " +
                           planetName(c, home) + ".") == 1);
    CHECK(countWith(c, " has free population.") == 0);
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

// E7 t631-POPUPART: the event01 completion notice carries the POPUP CONTENT
// the vendor topic-1 handler 0x2acfa formats (docs/re/_wip_t631POPUPART.md
// W9): topic==1, the completed ITEM id (rec+6 byte -> planitem.shp record),
// and the free-population paragraph UNCONDITIONALLY (the handler always
// pushes WORD[planet+0x42]-WORD[planet+0x4c] for the %d — the t245 "line one
// only" vision note is refuted by the handler bytes). '@@' is the help.txt
// DSL paragraph mark (popupDslTransform -> newline, test_poplayout leg).
TEST(events_completion_carries_topic_item_freepop_t631POPUPART) {
    REQUIRE_DATA();
    auto c = makeCampaignForDemolish(7);
    const int home = c.homeStarFor(0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(home));
    ps.pendingItem = c.itemByName("Factory");
    ps.buildAcc = 29;                        // cost 30, IND 1/turn
    ps.pop = c.usedPopFor(home);             // zero free pop BEFORE advance
    c.advance();
    const ag::CampaignEvent* ev = nullptr;
    for (const auto& e : c.events())
        if (e.text.find("Construction of Factory is complete on ") == 0 &&
            e.topic == 1) ev = &e;
    CHECK(ev != nullptr);
    if (!ev) return;
    CHECK(ev->item == c.itemByName("Factory"));
    CHECK(ev->star == home);
    // The @@ second paragraph is present EVEN STARTING AT ZERO free pop
    // (vendor handler formats it unconditionally, 0x2ad06 pushes the %d
    // every time). The count is the POST-TICK value: the vendor formats at
    // DISPLAY time (handler reads +0x42/+0x4c when the popup fills), and
    // the port formats at push time inside the same advance() — the growth
    // step (pop+1) has already run by the push site, so the displayed
    // number equals ps.pop - usedPopFor after the tick (W11b residue note:
    // same-tick display makes the two orderings unobservable apart).
    CHECK(ev->text.find("@@") != std::string::npos);
    const int freePop =
        int(c.planetAt(home).pop) - c.usedPopFor(home);
    CHECK(ev->text.find(" has " + std::to_string(freePop) +
                        " free population for additional projects.") !=
          std::string::npos);
}
