// SPDX-License-Identifier: GPL-3.0-or-later

// tSHIPYARD-5-SAVE (D40 ruling 2026-12-19 "commission-save-writer"): the
// campaign save writer round-trip pins. Law doc: docs/re/_wip_tSHIPYARD5SAVE.md.
//
// The format is the PORT's own ('CSAV' magic; the vendor RESUME.GAM store is a
// REFUTED route — docs/REFUTED-ROUTES.md, docs/re/savegame.md). The pins prove:
//   P1 save -> load -> campaignStateEqual over the FULL saved inventory;
//   P2 RNG continuity: the restored campaign advances to the SAME state as the
//      original when driven identically (the six RNG streams round-trip);
//   P3 the slot-list law: u32@0 is the campaign day (ui/menulaw.h slot lister
//      reads day from offset 0 — docs/re/boot.md tTITLE-witness);
//   P4 refusals: foreign magic / truncated body / <4-byte torn file all fail
//      with a NAMED reason and no crash;
//   P5 the atomic-write law: a successful save leaves no .tmp sibling
//      (the t366/t369 torn-slot law in listSaveSlots can never fire on one).
#include "game/campaign.h"
#include "game/camsave.h"
#include "harness.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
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

SaveTables& saveTables() {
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
    t.tree = &saveTables().tree;
    t.items = &saveTables().items;
    t.gizmos = &saveTables().gizmos;
    t.aiDip = saveTables().ai;  // moved copy per restore (ctor takes by value)
    return t;
}

ag::Campaign makeSavedCampaign(unsigned seed) {
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    ag::Galaxy g = ag::MapGenerator(mc, saveTables().stats, saveTables().names).generate();
    std::string err;
    ag::Campaign c(cfg, g, &saveTables().tree, saveTables().items,
                   saveTables().gizmos, saveTables().ai, &err);
    if (!err.empty()) std::abort();
    return c;
}

fs::path tmpSlot(const char* name) {
    fs::path p = fs::temp_directory_path() / ("camsave_t5_" + std::string(name));
    std::error_code ec;
    fs::remove(p, ec);
    fs::remove(p.string() + ".tmp", ec);
    return p;
}

}  // namespace

// P1: full-inventory round-trip. Advance the campaign enough that the fleet
// bridge exists (advance() lazily creates it — campaign.cpp combat phase), so
// the bridge blob leg is exercised, not just the plain fields.
TEST(camsave_roundtrip_full_inventory_tshipyard5) {
    REQUIRE_DATA();  // fixture loads extracted/ascend00 tables; aborts without vendor data (tPUSH7 F3 fix shape)
    ag::Campaign a = makeSavedCampaign(0xC0FFEEu);
    for (int i = 0; i < 12; i++) a.advance();
    fs::path p = tmpSlot("p1.sav");
    std::string err;
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
    CHECK(b != nullptr);
    if (!b) return;
    std::string what;
    bool eq = ag::campaignStateEqual(a, *b, &what);
    CHECK(eq);
    if (!eq) std::printf("  first differing field: %s\n", what.c_str());
    fs::remove(p);
}

// P2: RNG continuity — the restored campaign must play identically. This is
// the pin that catches a dropped RNG stream (any of the six).
TEST(camsave_roundtrip_advance_parity_tshipyard5) {
    REQUIRE_DATA();  // fixture loads extracted/ascend00 tables; aborts without vendor data (tPUSH7 F3 fix shape)
    ag::Campaign a = makeSavedCampaign(0xBEEF01u);
    for (int i = 0; i < 8; i++) a.advance();
    fs::path p = tmpSlot("p2.sav");
    std::string err;
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
    CHECK(b != nullptr);
    if (!b) return;
    for (int i = 0; i < 6; i++) {
        a.advance();
        b->advance();
    }
    std::string what;
    bool eq = ag::campaignStateEqual(a, *b, &what);
    CHECK(eq);
    if (!eq) std::printf("  diverged at field: %s\n", what.c_str());
    fs::remove(p);
}

// P3: the slot-list law — day is the FIRST u32 at offset 0 (ui/menulaw.h's
// lister reads it there; docs/re/boot.md tTITLE-witness "Day N" rows).
TEST(camsave_slot_day_at_offset_zero_tshipyard5) {
    REQUIRE_DATA();  // fixture loads extracted/ascend00 tables; aborts without vendor data (tPUSH7 F3 fix shape)
    ag::Campaign a = makeSavedCampaign(0x5A17u);
    for (int i = 0; i < 3; i++) a.advance();
    fs::path p = tmpSlot("p3.sav");
    std::string err;
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    std::ifstream f(p, std::ios::binary);
    uint32_t day = 0, magic = 0;
    f.read(reinterpret_cast<char*>(&day), 4);
    f.read(reinterpret_cast<char*>(&magic), 4);
    CHECK(day == 3u);  // turn counter == day after three advances
    CHECK(magic == 0x56415343u);  // 'CSAV'
    fs::remove(p);
}

// P4: refusals with named reasons (never a crash, never a silent success).
TEST(camsave_refusals_named_tshipyard5) {
    REQUIRE_DATA();  // fixture loads extracted/ascend00 tables; aborts without vendor data (tPUSH7 F3 fix shape)
    // foreign magic: a vendor ZIP member header ("PK\x03\x04") is not 'CSAV'.
    {
        fs::path p = tmpSlot("p4_zip.sav");
        std::ofstream f(p, std::ios::binary);
        f.write("PK\x03\x04garbagegarbage", 18);
        f.close();
        std::string err;
        auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
        CHECK(b == nullptr);
        CHECK(!err.empty());
        fs::remove(p);
    }
    // truncated body: valid header, body cut mid-field.
    {
        ag::Campaign a = makeSavedCampaign(0x5A18u);
        for (int i = 0; i < 2; i++) a.advance();
        fs::path p = tmpSlot("p4_trunc.sav");
        std::string err;
        CHECK(ag::writeCampaignSave(a, p.string(), &err));
        std::ifstream f(p, std::ios::binary);
        std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                                   std::istreambuf_iterator<char>());
        f.close();
        bytes.resize(bytes.size() / 2);
        std::ofstream w(p, std::ios::binary);
        w.write(reinterpret_cast<const char*>(bytes.data()),
                (std::streamsize)bytes.size());
        w.close();
        auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
        CHECK(b == nullptr);
        CHECK(!err.empty());
        fs::remove(p);
    }
    // torn slot: < 4 bytes (the t366/t369 listSaveSlots law).
    {
        fs::path p = tmpSlot("p4_torn.sav");
        std::ofstream f(p, std::ios::binary);
        f.write("ab", 2);
        f.close();
        std::string err;
        auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
        CHECK(b == nullptr);
        fs::remove(p);
    }
}

// P5: the atomic-write law — success leaves no .tmp sibling (a reader that
// globs the slot dir can never observe a half-written file).
TEST(camsave_atomic_no_tmp_sibling_tshipyard5) {
    REQUIRE_DATA();  // fixture loads extracted/ascend00 tables; aborts without vendor data (tPUSH7 F3 fix shape)
    ag::Campaign a = makeSavedCampaign(0x5A19u);
    fs::path p = tmpSlot("p5.sav");
    std::string err;
    CHECK(ag::writeCampaignSave(a, p.string(), &err));
    std::error_code ec;
    CHECK(!fs::exists(p.string() + ".tmp", ec));
    CHECK(fs::exists(p, ec));
    fs::remove(p);
}
