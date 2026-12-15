// SPDX-License-Identifier: GPL-3.0-or-later
// t631-POPUPTEXT — THE EVENT POPUP'S SPEAKER IS THE PLAYER'S RACE NAME.
// LAW (docs/re/_wip_t631POPUPTEXT.md F1/F2, disasm work/ascend_payload.bin):
//  1. The EVENTWIN filler 0x2ab04 dispatches on the event topic (jmp table at
//     linear 0x15eec == file 0x2aa9c, 26 entries; entry 0 -> handler 0x2ac25).
//  2. TOPIC-0 HANDLER 0x2ac25 (help.txt event00 "%s Science Report: Our
//     researchers have discovered %s.", help.txt:2517) pushes, in cdecl arg
//     order: records[0] DSL text, the text buffer, THE RACE NAME, THE TECH
//     NAME. The race-name pointer is built at 0x2ac27..0x2ac4f:
//        mov  bl,[0x7458e]              ; the player's DIP-ROW index
//        eax = 247*bl                   ; (shl5-sub, shl3-sub)
//        mov  bl,[eax*2+0x12e17]        ; == byte[0x12e16+0x1ee*r+1] = the
//                                       ; row's SPECNUM (writer 0x3e6bc,
//                                       ; income-law S-TSYSSCR20/21)
//        eax = 20*bl ; add eax,0x74590  ; THE RACE NAME TABLE (stride 20)
//        push eax                        ; 0x2ac54 -> the FIRST %s
//     The tech name is the dispatcher's own eax (0x2abf3..0x2ac19:
//     75*rec.arg2 + 0x74746 = the restree row NAME pointer; _wip_tSYSSCR11
//     "base ds:0x74744, name at base+2 => row i = 0x74746+0x4b*i"), pushed at
//     0x2ac2d. NO human special-case exists anywhere in the handler.
//  3. THE SAME CHAIN IN THE OTHER THREE "%s Scien*ist Report" HANDLERS:
//     topic 22 0x2ac80 pushes (race, planet arg3+0x24, tech) = help.txt:2536
//     order; topic 21 0x2b2c0 pushes ONLY the race name (0x2b2c2..0x2b2e9) —
//     help.txt:2936 has one %s; topic 25 0x2b321 likewise (0x2b323..0x2b34a),
//     help.txt:2996 one %s. `mov bl/dl,[0x7458e]` occurs at EXACTLY 0x2ac27
//     and 0x2ac82 in 0x2ac25..0x2b380; the 0x74590 add at
//     0x2ac4f/0x2acae/0x2af33/0x2afdd/0x2b0ee/0x2b140/0x2b201/0x2b2e9/0x2b34a.
//  4. The port's index is speciesRoster()[0] (tSYSSCR-21: "Index 0 =
//     playerSpecies") into kRaceNames (campaign.h:187 == DAT 0x74590,
//     tROSTERREADOUT F1: byte-exact in the save corpus, static.txt 101..121).
//     The port-only human case (playerSpecies -1) has NO vendor reading — the
//     vendor always has a specnum (81/81 corpus combos resolve, tROSTERREADOUT
//     F1(c)) — so it keeps the documented "player" token rather than inventing
//     "Humanity".
#include "game/campaign.h"
#include "harness.h"
#include "human_clicks.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {

namespace ag = ascend::game;

struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
    bool ok = false;
};

Tables& tables() {
    static Tables x;
    static bool tried = false;
    if (!tried) {
        tried = true;
        std::string err;
        const std::string R = ASCENDANCY_SOURCE_DIR;
        auto st = ag::StarStats::load(R + "/extracted/ascend00/starstat.txt", &err);
        if (!st) return x;
        x.stats = *st;
        x.names = ag::loadStarNames(R + "/extracted/ascend00/names.txt", &err);
        x.tree = ag::ResearchTree::loadFromFile(R + "/extracted/ascend00/restree.txt", err);
        x.items = ag::loadPlanItems(R + "/extracted/ascend00/planitem.txt", err);
        x.gizmos = ag::loadGizmos(R + "/extracted/ascend00/gizmos.txt", err);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &err)) return x;
            x.ai.push_back(std::move(df));
        }
        x.ok = !x.items.empty() && !x.tree.all().empty();
    }
    return x;
}

ag::Campaign makeCampaign(unsigned seed, int species) {
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    cfg.playerSpecies = species;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, tables().stats, tables().names).generate();
    std::string err;
    return ag::Campaign(cfg, g, &tables().tree, tables().items, tables().gizmos,
                        tables().ai, &err);
}

// Runs a player research to completion and returns the topic-0 notice text
// (empty if none posted). `techOut` receives the completed row's name.
// HumanClicks plays the user's economy clicks (Factory, Laboratory) so the
// research bucket actually accrues — the resevent_tresevent precedent.
std::string researchNoticeText(unsigned seed, int species, std::string& techOut) {
    techOut.clear();
    auto c = makeCampaign(seed, species);
    const auto* tree = c.researchTree();
    if (!tree) return {};
    int row = -1;
    for (int r = 0; r < tree->mainCount(); ++r)
        if (!c.techRowOwnedFor(ag::kPlayer, r)) { row = r; break; }
    if (row < 0) return {};
    c.setAutoResearch(false);           // the measured default (0x764ae == 0)
    c.setQueuedTechFor(ag::kPlayer, row);
    ascend::test::HumanClicks clicks(c);
    clicks.setResearchClicks(false);    // a real player who does NOT re-click
    for (int t = 0; t < 400 && !c.over(); ++t) {
        c.advance();
        clicks.click();
        if (c.techRowOwnedFor(ag::kPlayer, row)) break;
    }
    if (!c.techRowOwnedFor(ag::kPlayer, row)) return {};
    techOut = tree->all()[row].name;
    for (const auto& ev : c.events())
        if (ev.topic == 0) return ev.text;
    return {};
}

}  // namespace

// 1. playerRaceName() IS the vendor chain: 0x74590 + 20*specnum, specnum ==
//    speciesRoster()[0] (the dip-row +1 law, tSYSSCR-21 index-0 identity).
TEST(popuptext_race_name_is_roster_specnum_t631popuptext) {
    REQUIRE_DATA();
    if (!tables().ok) { CHECK(false); return; }
    for (int spec = 0; spec < 21; ++spec) {
        auto c = makeCampaign(7u + unsigned(spec), spec);
        const int s = c.speciesRoster().empty() ? c.playerSpecies()
                                                : c.speciesRoster()[0];
        CHECK(s == spec);  // roster row 0 IS the player's specnum (no draw)
        CHECK(std::string(c.playerRaceName()) == ag::kRaceNames[spec]);
    }
    // The port-only human case: the vendor has no species-less game, so the
    // documented "player" token stands (never an invented "Humanity").
    auto h = makeCampaign(11, -1);
    CHECK(std::string(h.playerRaceName()) == "player");
}

// 2. THE SHIPPED DEFECT: the research-complete popup carries the race name
//    where the vendor's FIRST %s goes (handler 0x2ac25's push at 0x2ac54),
//    and the tech name in the second slot (dispatcher 0x74746+75*row).
TEST(popuptext_research_notice_names_the_race_t631popuptext) {
    REQUIRE_DATA();
    if (!tables().ok) { CHECK(false); return; }
    const int spec = 2;  // Orfa == kRaceNames[2] == DAT 0x74590 slot 2
    std::string tech;
    const std::string t = researchNoticeText(5u, spec, tech);
    CHECK(!t.empty());
    if (t.empty() || tech.empty()) return;
    CHECK(t == std::string(ag::kRaceNames[spec]) +
                   " Science Report: Our researchers have discovered " + tech +
                   ".");
    CHECK(t.rfind("player ", 0) != 0);  // the shipped defect, pinned away
    // A DIFFERENT species yields a DIFFERENT speaker (the name is not baked).
    std::string tech2;
    const std::string t2 = researchNoticeText(5u, 19, tech2);  // Chamachies
    CHECK(!t2.empty());
    if (!t2.empty())
        CHECK(t2.rfind(std::string(ag::kRaceNames[19]) + " Science Report:", 0) == 0);
}

// 3. The human fallback keeps the token it always had (no invented name).
TEST(popuptext_human_keeps_player_token_t631popuptext) {
    REQUIRE_DATA();
    if (!tables().ok) { CHECK(false); return; }
    std::string tech;
    const std::string t = researchNoticeText(5u, -1, tech);
    CHECK(t.rfind("player Science Report: Our researchers have discovered ",
                  0) == 0);
}

// 4. TOPIC 22 (ruins grant, handler 0x2ac80) and TOPIC 21 (first-ship-ready,
//    handler 0x2b2c0) take the SAME first %s = the race name.
TEST(popuptext_ruins_and_firstship_name_the_race_t631popuptext) {
    REQUIRE_DATA();
    if (!tables().ok) { CHECK(false); return; }
    const int spec = 19;  // Chamachies
    const std::string race = ag::kRaceNames[spec];
    auto c = makeCampaign(9u, spec);
    const int pick = c.freeTechGrantFor(ag::kPlayer, /*digStar=*/3);
    CHECK(pick >= 0);
    bool ruins = false;
    for (const auto& ev : c.events()) {
        if (ev.topic != 22) continue;
        ruins = true;
        CHECK(ev.text.rfind(race + " Science Report: Excavation and analysis "
                                 "of ruins on ", 0) == 0);
        CHECK(ev.text.find("has led to the discovery of ") != std::string::npos);
    }
    CHECK(ruins);
    // First-ship-ready needs restree rows 0..3 owned (FUN_0x46cf0's four
    // ownership dwords); dbgSetSeenTech sets BOTH vendor bytes (0x46c4d/5d).
    auto d = makeCampaign(9u, spec);
    for (int r = 0; r < 4; ++r) d.dbgSetSeenTech(ag::kPlayer, r);
    d.maybePostFirstShipNotice(ag::kPlayer);
    bool first = false;
    for (const auto& ev : d.events()) {
        if (ev.topic != 21) continue;
        first = true;
        CHECK(ev.text.rfind(race + " Scientist Report: We now have all "
                                 "technology", 0) == 0);
    }
    CHECK(first);
}

// 5. WIRING PINS (statement-anchored, the tESC-1/tWIN-1 discipline): no
//    hard-coded "player Scien* Report" literal survives, all four sites call
//    playerRaceName(), and the accessor's index law is the roster row 0.
TEST(popuptext_wiring_t631popuptext) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/game/campaign.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    CHECK(src.find("\"player Science Report") == std::string::npos);
    CHECK(src.find("\"player Scientist Report") == std::string::npos);
    const char* kCall = "std::string(playerRaceName())";
    size_t n = 0;
    for (size_t p = src.find(kCall); p != std::string::npos; p = src.find(kCall, p + 1))
        ++n;
    CHECK(n == 4);  // event00, event21, event22, event25
    std::ifstream h(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/game/campaign.h");
    std::string hdr((std::istreambuf_iterator<char>(h)),
                    std::istreambuf_iterator<char>());
    const size_t fn = hdr.find("const char* playerRaceName() const");
    CHECK(fn != std::string::npos);
    if (fn != std::string::npos) {
        const std::string blk = hdr.substr(fn, 400);
        CHECK(blk.find("specOf_[0]") != std::string::npos);
        CHECK(blk.find("kRaceNames[s]") != std::string::npos);
        CHECK(blk.find("\"player\"") != std::string::npos);
    }
}
