// SPDX-License-Identifier: GPL-3.0-or-later

// tP9-EVQREPLAY (playtest-9 defect P9-EVQ-REPLAY): returning from the title
// screen replayed EVERY notice the campaign had ever produced. Root cause:
// the port's notice-ring stand-in (queue + watermark) lived as locals of
// runCampaignUi, so re-entering the loop on the SAME live campaign re-derived
// the whole events_ history into the queue.
//
// LAW SOURCE (docs/re/_wip_tP9EVQREPLAY.md F1-F6; addresses disassembled from
// work/ascend_restored.bin, base-0, capstone 5.0.7):
//
//  THE RING (F1). The vendor's notice ring lives on the game object 0x7a35c:
//  write cursor WORD +0x475a, read cursor WORD +0x475c, records 10 bytes at
//  +0x475e (type word +0x475e, params +0x4760/+0x4764). Post fn 0x55a60
//  refuses at 32 (0x55a7f `cmp edx,0x20` on [eax+0x4758]>>16), stores the
//  record at the write cursor (0x55a92/0x55aac/0x55ac5) and INCs ONLY the
//  write cursor (0x55acc/0x55ad9). The EVENTWIN pump 0x55ae8 reads one record
//  off the READ cursor (0x55cbc..0x55cdf) and advances it at 0x55d6f; when the
//  read cursor CATCHES the write cursor, 0x55d8a/0x55d93 zero BOTH.
//
//  NO DRAIN EXISTS (F2 — the task's vendor fact). Exhaustive aligned
//  displacement census over the whole payload (scripts/tEVQESCAPE_xref3.py,
//  1949 anchors, 0x14bb0..0x82bb0): [+0x475a] has 7 refs (pump read 0x54b51,
//  post INC 0x55acc/0x55ad9, consumer reads 0x55b46/0x55cbc/0x55d77, the
//  consume-path reset 0x55d93) and [+0x475c] has 4 (record read 0x55cd3,
//  advance 0x55d6f/0x55d7e, consume-path reset 0x55d8a). EVERY store sits
//  inside the post fn or the consume tail: there is NO eject-side, title-side
//  or mode-side clear. The three other stores in the same dword neighbourhood
//  (+0x4758 at 0x56f27/0x56f32/0x56f56/0x5705b) belong to the SEPARATE 16-deep
//  SCREEN-HISTORY ring at +0x4736 (depth +0x4756) inside SET-STATE 0x56e10 /
//  POP-STATE 0x57020, and never touch +0x475a/+0x475c. The memset-like helper
//  0x304b4's nine call sites target 0x484f8 and scratch buffers, never the
//  game object. VERDICT: the ring SURVIVES a title return; a drain-on-eject
//  would be an unported edge (EVIDENCE-ROLE: no TRIGGER calls it).
//
//  SAVES CARRY AN EMPTY RING (F5). Measured over 100 banked vendor saves
//  (save-bank-20261219 + live ring, convention-A member addressing
//  B + 0x82bb0 + 0x7a35c per scripts/tFIXUPAUDIT_registry.py): write cursor
//  +0x475a == 0 in 100/100, read cursor +0x475c == 0 in 100/100, screen-ring
//  +0x4736..+0x4755 == the all-0xffff init canary in 100/100. So a LOAD must
//  start with nothing queued and the watermark past all restored history.
//
// THE PORT FIX this pins: the queue + watermark are CAMPAIGN state
// (campaign.h noticeQueue_/noticeSeen_, accessors noticeQueue()/noticeSeen())
// — the ring's lifetime is the game object's, and the eject leg hands the same
// live Campaign back (tESC-1 law) — with the load reset in
// readCampaignStateInto (camsave.cpp, the F5 law).
#include "game/campaign.h"
#include "game/camsave.h"
#include "harness.h"
#include "human_clicks.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace fs = std::filesystem;

const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

struct SaveTables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};
SaveTables& tables() {
    static SaveTables t = [] {
        SaveTables x;
        std::string err;
        auto st = ag::StarStats::load(kRepo / "extracted/ascend00/starstat.txt", &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames(kRepo / "extracted/ascend00/names.txt", &err);
        if (x.names.empty()) std::abort();
        x.tree = ag::ResearchTree::loadFromFile((kRepo / "extracted/ascend00/restree.txt").string(), err);
        x.items = ag::loadPlanItems((kRepo / "extracted/ascend00/planitem.txt").string(), err);
        if (x.items.size() != 39) std::abort();
        x.gizmos = ag::loadGizmos((kRepo / "extracted/ascend00/gizmos.txt").string(), err);
        if (x.gizmos.size() != 76) std::abort();
        for (int i = 0; i < 6; ++i) {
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
ag::CampaignSaveTables tablesRef() {
    ag::CampaignSaveTables t;
    t.tree = &tables().tree;
    t.items = &tables().items;
    t.gizmos = &tables().gizmos;
    t.aiDip = tables().ai;
    return t;
}
ag::Campaign makeCampaign(unsigned seed) {
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, tables().stats, tables().names).generate();
    std::string err;
    return ag::Campaign(cfg, g, &tables().tree, tables().items, tables().gizmos,
                        tables().ai, &err);
}
fs::path tmpSlot(const char* name) {
    fs::path p = fs::temp_directory_path() / std::string("tp9evq_") / name;
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    fs::remove(p, ec);
    fs::remove(p.string() + ".tmp", ec);
    return p;
}

std::string slurp(const std::string& rel) {
    std::ifstream f((kRepo / rel).string());
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
// The anti-comment-trap helper (tPF-10 law): the found statement must sit on
// a line that is NOT a comment.
bool realStatement(const std::string& src, size_t pos) {
    if (pos == std::string::npos) return false;
    const size_t ls = src.rfind('\n', pos);
    const std::string line = src.substr(ls + 1, 120);
    const size_t t = line.find_first_not_of(" \t");
    return t != std::string::npos && line.compare(t, 2, "//") != 0;
}
}  // namespace

// 1. THE WATERMARK IS CAMPAIGN STATE, NOT LOOP STATE. Drain the queue the way
//    runCampaignUi does (advance the watermark over events(), queue the
//    notice-bearing lines), then "re-enter the loop" by draining AGAIN off a
//    second reference to the SAME campaign — the defect re-queued everything.
//    The vendor law: entries leave the ring only by being displayed
//    (0x55d6f advance / 0x55d8a+0x55d93 reset), and no eject edge clears it
//    (F2), so a second drain must find NOTHING new while the first drain's
//    undisplayed entries STAY queued.
TEST(noticering_watermark_survives_a_second_drain_tp9evqreplay) {
    REQUIRE_DATA();
    auto c = makeCampaign(0xE0C1u);
    for (int i = 0; i < 12; ++i) c.advance();
    // Drain pass 1 (a "first visit" to the campaign screen).
    auto& q1 = c.noticeQueue();
    size_t& seen1 = c.noticeSeen();
    while (seen1 < c.events().size()) {
        const auto& e = c.events()[seen1];
        if (e.star >= 0 || e.topic >= 0) q1.push_back(e);
        ++seen1;
    }
    const size_t queuedAfterPass1 = q1.size();
    CHECK(seen1 == c.events().size());
    // Drain pass 2 = the title eject + re-entry on the SAME campaign. With
    // the old loop-local watermark this re-queued all `queuedAfterPass1`
    // notices; with campaign-scoped state it must add ZERO.
    auto& q2 = c.noticeQueue();
    size_t& seen2 = c.noticeSeen();
    const size_t before = q2.size();
    while (seen2 < c.events().size()) {
        const auto& e = c.events()[seen2];
        if (e.star >= 0 || e.topic >= 0) q2.push_back(e);
        ++seen2;
    }
    CHECK(q2.size() == before);
    CHECK(q2.size() == queuedAfterPass1);
    // And the two references are the SAME ring (not two copies).
    if (!q2.empty()) {
        const size_t n = q2.size();
        q2.erase(q2.begin());  // display one (the pump's cursor advance)
        CHECK(c.noticeQueue().size() == n - 1);
    }
}

// 2. A NEW CAMPAIGN STARTS WITH A COLD RING (the post fn starts at cursor 0;
//    nothing is queued before anything is posted).
TEST(noticering_fresh_campaign_ring_is_cold_tp9evqreplay) {
    REQUIRE_DATA();
    auto c = makeCampaign(1234u);
    CHECK(c.noticeQueue().empty());
    CHECK(c.noticeSeen() == 0u);
}

// 3. THE LOAD LAW (F5): a loaded campaign carries NO pending notices and the
//    watermark sits PAST all restored history — the vendor's saves measure
//    cursors 0/0 + the all-0xffff screen-ring canary in 100/100 banked saves,
//    so events restored from a save never re-popup.
TEST(noticering_load_starts_with_an_empty_ring_tp9evqreplay) {
    REQUIRE_DATA();
    auto a = makeCampaign(0xBEEF01u);
    // Produce a GUARANTEED notice-bearing event: queue the cheapest research
    // row (the 0x47e34 disk-click analog) and advance to completion — the
    // completion posts a topic-0 event00 notice (test_resevent pin 2).
    const auto* tree = a.researchTree();
    if (!tree) { CHECK(false); return; }
    int row = -1;
    for (int r = 0; r < tree->mainCount(); ++r)
        if (!a.techRowOwnedFor(ag::kPlayer, r)) { row = r; break; }
    if (row < 0) { CHECK(false); return; }
    a.setAutoResearch(false);
    a.setQueuedTechFor(ag::kPlayer, row);
    ascend::test::HumanClicks clicks(a);
    clicks.setResearchClicks(false);  // a player who does NOT re-click
    for (int i = 0; i < 400 && !a.over() && !a.techRowOwnedFor(ag::kPlayer, row);
         ++i) {
        a.advance();
        clicks.click();
    }
    CHECK(a.techRowOwnedFor(ag::kPlayer, row));
    fs::path p = tmpSlot("ring.sav");
    std::string err;
    // Queue some notices in the writer, then save: the ring itself must NOT
    // travel (the vendor's saves carry none).
    auto& qa = a.noticeQueue();
    for (const auto& e : a.events())
        if (e.star >= 0 || e.topic >= 0) qa.push_back(e);
    CHECK(!qa.empty());  // else this pin proves nothing — need real notices
    a.noticeSeen() = 0;  // deliberately wrong value: the load must reset it
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
    CHECK(b != nullptr);
    if (!b) return;
    CHECK(b->noticeQueue().empty());
    CHECK(b->noticeSeen() == b->events().size());
    // A drain of the loaded campaign queues NOTHING (the replay the player
    // reported is gone).
    auto& qb = b->noticeQueue();
    size_t& seenb = b->noticeSeen();
    while (seenb < b->events().size()) {
        const auto& e = b->events()[seenb];
        if (e.star >= 0 || e.topic >= 0) qb.push_back(e);
        ++seenb;
    }
    CHECK(qb.empty());
    // The ring is not serialised: campaignStateEqual must stay clean over the
    // saved inventory even though the writer had a non-empty ring.
    std::string what;
    CHECK(ag::campaignStateEqual(a, *b, &what));
    fs::remove(p);
}

// 4. THE WIRING PIN (source scan, the established ui.cpp pattern): the UI
//    loop's queue/watermark are REFERENCES INTO THE CAMPAIGN, not locals, and
//    the drain loop still advances the watermark unconditionally (the
//    gate-4c-b spin law).
TEST(noticering_ui_drains_the_campaign_ring_tp9evqreplay) {
    const std::string ui = slurp("rewrite/src/ui/ui.cpp");
    CHECK(realStatement(ui, ui.find("auto& noticeQueue = camp.noticeQueue();")));
    CHECK(realStatement(ui, ui.find("size_t& noticeSeen = camp.noticeSeen();")));
    // The old loop-local declaration is GONE (a `size_t noticeSeen = 0` local
    // is precisely the defect).
    CHECK(ui.find("size_t noticeSeen = 0") == std::string::npos);
    // The drain still advances the watermark for EVERY event (the spin guard).
    const size_t loop = ui.find("while (noticeSeen < allEv.size())");
    CHECK(loop != std::string::npos);
    if (loop != std::string::npos) {
        const size_t inc = ui.find("++noticeSeen;", loop);
        CHECK(inc != std::string::npos);
        CHECK(inc - loop < 2000);  // inside the same loop body (the body is
                                   // ~1.4 KB of cited comments + the cap arm)
    }
    // The load-side reset is wired in the save reader (F5).
    const std::string cs = slurp("rewrite/src/game/camsave.cpp");
    CHECK(realStatement(cs, cs.find("c.noticeQueue_.clear();")));
    CHECK(realStatement(cs, cs.find("c.noticeSeen_ = c.events_.size();")));
}
