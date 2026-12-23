// SPDX-License-Identifier: GPL-3.0-or-later
// tP9-NOBUILDPOPUP — THE REPLACEMENT NEW-SHIP NOTICE (topic 0x11 / event17).
// LAW (docs/re/_wip_tP9NOBUILDPOPUP.md W1-W7, runtime code bytes via
// scripts/tP9NOBUILD_decode.py on save runtime image):
//   PRODUCER 0x49c14 (called from the item-23 build-completion tail 0x391ba,
//   right after the 0x39117 gate skipped event01): kind==1 arm stamps the
//   birth day (0x49c7c), then 0x49c8c gates owner == player race (ds:0x7458e)
//   and 0x49c9d posts ring topic 0x11 via 0x55a60 (ebx = ship record, ecx =
//   the build-planet record from 0x49c4e). kind==2 posts 0x12 (refit — the
//   port has no refit completion pipeline, named residue W7).
//   TEXT (help.txt event17 2857-2858): 'Construction of ship "%s" is complete
//   on %s.' + '@@%s has %d free population for additional projects.'; the
//   topic-17 handler 0x2ad76 formats (ship name rec+0x34 = the hull-class NAME
//   copied by 0x49534, planet name +0x24, +0x24 again, free pop +0x42-+0x4c) —
//   the free-pop paragraph is UNCONDITIONAL, same as event01 (0x2ad8b always
//   pushes the difference).
//   GOTO (0x55ae8 dispatch 0x55d1c -> 0x55bc7): topics 0x10/0x11/0x12 arm edi
//   = 0x11 (PLANET view) and DAT_0x43508 := p2 (the build planet) — the port's
//   noticeGoto() default 17 + front.star already match; no change shipped.
//   SHAPE SLOTS (0x2adad..0x2ade3): records[1]+1 := 0x0E + player race,
//   records[1]+3 := BYTE[ship+0xaa] (hull class), records[2] = planets.shp
//   5*terrain+size — the slot table word[0x6fd44+2i] measured IDENTITY 45/45
//   on runtime save bytes, so slot 14+race is the owner-keyed smship family.
// Pins: P1 the notice fires with topic 17, event17 text, the build star, and
// the hull class, and event01 does NOT fire for the ship (0x39117 skip);
// P2 the hull class and name follow setPendingHullClass (0x49534 name copy);
// P3 the save round-trip preserves topic/shipClass (camsave v2 field).
// Mutation anchors: dropping the events_.push_back fails P1; writing topic 1
// instead of 17 fails P1-topic; dropping the class from the event fails P2/
// P3; reverting the 0x39117 skip fails P1-no-event01.
#include "game/campaign.h"
#include "game/camsave.h"

#include "harness.h"

#include <cstdio>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace fs = std::filesystem;

inline const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

ag::StarStats g_stats;
std::vector<std::string> g_names;
ag::ResearchTree g_tree;
std::vector<ag::PlanetItem> g_items;
std::vector<ag::Gizmo> g_gizmos;
std::vector<ag::DipFile> g_ai;

// Save-table refs for the round-trip pin (the tP9-EVQREPLAY fixture pattern).
ag::CampaignSaveTables tablesRef() {
    ag::CampaignSaveTables t;
    t.tree = &g_tree;
    t.items = &g_items;
    t.gizmos = &g_gizmos;
    t.aiDip = g_ai;
    return t;
}

fs::path tmpSlot(const char* name) {
    fs::path p = fs::temp_directory_path() / std::string("tp9nobuild_") / name;
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    fs::remove(p, ec);
    fs::remove(p.string() + ".tmp", ec);
    return p;
}

std::optional<ag::Campaign> seededCampaign(int seed) {
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        g_stats = *st;
        g_names = ag::loadStarNames(kRepo() + "/extracted/ascend00/names.txt", &e);
        g_tree = ag::ResearchTree::loadFromFile(kRepo() + "/extracted/ascend00/restree.txt", e);
        g_items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
        g_gizmos = ag::loadGizmos(kRepo() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepo().c_str(), i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            g_ai.push_back(std::move(df));
        }
        loaded = !g_items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = false;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, g_stats, g_names).generate();
    if (g.stars.empty()) return std::nullopt;
    std::string err;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &g_tree, g_items, g_gizmos, g_ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// Order + complete one player ship build at the home star; false if the
// fixture could not build (never fake the witness).
bool buildOneShip(ag::Campaign& c, int star, int hullClass) {
    const int shipId = c.itemByName("Ship");
    if (shipId != 23) return false;
    c.setTechRowOnlyForTest(ag::kPlayer, 1);  // planitem row 23 req byte 1
    if (c.pendingItemFor(star) >= 0) return false;
    if (!c.orderProject(star, shipId)) return false;
    c.setPendingHullClass(star, hullClass);
    int turns = 0;
    while (c.pendingItemFor(star) >= 0 && turns < 400) { c.advance(); ++turns; }
    return c.pendingItemFor(star) < 0;
}
}  // namespace

// P1 — THE NOTICE FIRES: topic 17, event17 text shape, build star, hull
// class; and NO event01 for the ship (0x39117 skip stays ported).
TEST(newship_notice_fires_tp9nobuildpopup) {
    REQUIRE_DATA();
    bool witnessed = false;
    for (int seed : {2024, 11, 7, 99}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int before = int(c.events().size());
        if (!buildOneShip(c, star, 0)) continue;
        witnessed = true;
        const auto& evs = c.events();
        const ag::CampaignEvent* n17 = nullptr;
        for (size_t k = before; k < evs.size(); ++k)
            if (evs[k].topic == 17 && evs[k].star == star) n17 = &evs[k];
        CHECK(n17 != nullptr);  // 0x49c9d post ported
        if (!n17) continue;
        // event17 text (help.txt 2857-2858): 'Construction of ship "<name>"
        // is complete on <planet>.@@<planet> has <N> free population...'
        CHECK(n17->text.rfind("Construction of ship \"", 0) == 0);
        CHECK(n17->text.find("\" is complete on ") != std::string::npos);
        CHECK(n17->text.find("@@") != std::string::npos);
        CHECK(n17->text.find(" free population for additional projects.") !=
              std::string::npos);
        // hull class 0 -> kHullClassNames[0] == "Small" in the name slot
        CHECK(n17->text.find("\"Small\"") != std::string::npos);
        CHECK(n17->shipClass == 0);   // 0x2adc0 BYTE[ship+0xaa]
        CHECK(n17->item == -1);       // not an event01 item id
        // 0x39117: NO event01 construction notice for the ship item.
        for (size_t k = before; k < evs.size(); ++k)
            CHECK(!(evs[k].text.rfind("Construction of Ship is complete", 0) ==
                        0 && evs[k].star == star));
    }
    CHECK(witnessed);  // at least one seed must witness, never fake
}

// P2 — THE HULL CLASS FOLLOWS THE DESIGN (0x49534 name copy + 0x2adc0 shape
// selector byte): class 2 -> "Large" in the text AND shipClass == 2.
TEST(newship_notice_hull_class_tp9nobuildpopup) {
    REQUIRE_DATA();
    bool witnessed = false;
    for (int seed : {2024, 11, 7, 99}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int before = int(c.events().size());
        if (!buildOneShip(c, star, 2)) continue;
        witnessed = true;
        const auto& evs = c.events();
        for (size_t k = before; k < evs.size(); ++k) {
            if (evs[k].topic != 17) continue;
            CHECK(evs[k].shipClass == 2);
            CHECK(evs[k].text.find("\"Large\"") != std::string::npos);
        }
    }
    CHECK(witnessed);
}

// P3 — SAVE ROUND-TRIP (camsave v2): topic and shipClass survive save/load;
// the loaded campaign replays NOTHING (tP9-EVQREPLAY load-reset law holds for
// the new event type too).
TEST(newship_notice_saveroundtrip_tp9nobuildpopup) {
    REQUIRE_DATA();
    bool witnessed = false;
    for (int seed : {2024, 11}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int before = int(c.events().size());
        if (!buildOneShip(c, star, 0)) continue;
        const ag::CampaignEvent* n17 = nullptr;
        for (size_t k = before; k < c.events().size(); ++k)
            if (c.events()[k].topic == 17 && c.events()[k].star == star)
                n17 = &c.events()[k];
        if (!n17) continue;
        witnessed = true;
        std::string err;
        const auto pth = tmpSlot("nobuildpopup.sav");
        if (!ag::writeCampaignSave(c, pth.string(), &err)) {
            CHECK(false);
            continue;
        }
        auto b = ag::loadCampaignSave(pth.string(), tablesRef(), &err);
        if (!b) { CHECK(false); continue; }
        CHECK(b->events().size() == c.events().size());
        bool found = false;
        for (const auto& e : b->events())
            if (e.topic == 17 && e.star == star && e.shipClass == n17->shipClass &&
                e.text == n17->text)
                found = true;
        CHECK(found);  // topic + text + shipClass survive
        CHECK(b->noticeQueue().empty());  // load queues nothing (F5 law)
    }
    CHECK(witnessed);
}
