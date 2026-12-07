// SPDX-License-Identifier: GPL-3.0-or-later

// tABIL-USE — D44 item 1: "The special ability screen shouldn't expose a 'use'
// button while the ability is charging (IE, when it's not available to use)."
// LAW: docs/re/_wip_tABILUSE.md W1..W6.
//
// WHAT THE VENDOR ACTUALLY DOES (measured, NOT assumed — this is the part that
// contradicts the report's premise, so it is pinned here rather than buried):
//  * The dialog painter FUN_00034a04 (0x34a04..0x34d18) walks the parsed
//    help-block record array at obj+0xc95, stride 0x1b (0x34bcd `ADD EBP,0xc95`,
//    advance 0x34cec `ADD EBP,0x1b`, bound obj+0xda3) and dispatches on the
//    record TYPE byte: 0x34bfb `MOV AH,byte ptr [EBP]`; 0 -> draw text
//    (0x34c02..0x34c43); 1 -> draw button (0x34c48..0x34ccc -> CALL 0x2fb38,
//    which takes NO state/disabled operand); 2 -> 0x34cce `CMP AH,2 /
//    JZ 0x34ce4` = DRAW NOTHING, then fall into the loop tail 0x34ce4 which
//    advances the cursor anyway (so a suppressed record keeps its slot);
//    anything else -> 0x34cd3 CALL 0x2a438 with EDX=0x1afd = the parse trap,
//    i.e. 2 is an intended, first-class value.
//  * The ONLY write to a record type byte in the whole restored image is
//    0x37bb9 `MOV byte ptr [EBP+0xccb],2` (scripts/tABILUSE_recscan.py: the
//    disp32 `cb 0c 00 00` has exactly one hit image-wide; the stride-0x1b
//    walks are 0x34176 the loader, 0x34ba1/0x34cec the painter). +0xccb ==
//    0xc95 + 2*27 == records[2].TYPE, and the SAME handler sprintf's the
//    countdown into obj+0xcd0 == records[2]+5 == that record's text pointer —
//    so the record it suppresses is the "It will take %d day%s ..." CHARGE
//    LINE, and it suppresses it on the READY leg of the 0x43b50 probe.
//  * No readiness gate exists on the open path (0x55ffb -> 0x56d1c "ABILITYWIN"
//    -> 0x37b14) nor on the fire path (msg 50 param1 1 -> 0x37cad, whose
//    0x43b50 return value is IGNORED — an unready fire still swaps in the
//    abresNN "Done." panel while consuming nothing, 0x43b82).
// CONCLUSION: hiding the Use face is a DELIBERATE DEVIATION the user asked
// for, implemented with the vendor's OWN suppression mechanism (record type 2
// = draw nothing, slot still reserved) instead of an invented grey-out. These
// pins hold the deviation to exactly that: fire face absent while charging,
// slot positions unmoved, click-through to the vendor's full-rect dismiss, and
// the parsed table untouched.
#include "game/campaign.h"
#include "game/diplomacy.h"
#include "game/economy.h"
#include "game/mapgen.h"
#include "game/research.h"
#include "game/species.h"
#include "game/starstat.h"
#include "harness.h"
#include "ui/abilitylaw.h"
#include "ui/layout.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

struct Shared {
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    ag::StarStats stats;
    std::vector<std::string> names;
};
Shared& shared() {
    static Shared s = [] {
        Shared x;
        std::string err;
        const fs::path d = fs::path(kRepo) / "extracted" / "ascend00";
        x.tree = ag::ResearchTree::loadFromFile((d / "restree.txt").string(), err);
        x.items = ag::loadPlanItems((d / "planitem.txt").string(), err);
        x.gizmos = ag::loadGizmos((d / "gizmos.txt").string(), err);
        auto st = ag::StarStats::load(d / "starstat.txt", &err);
        if (st) x.stats = *st;
        x.names = ag::loadStarNames((d / "names.txt").string(), &err);
        return x;
    }();
    return s;
}

// Player (owner 0) has ability `ab`; AI owners get Unknown. Same fixture shape
// as test_abilityfire_tres23.cpp so the charge numbers are comparable.
ag::Campaign makePlayerAbility(ag::SpeciesAbility ab, unsigned seed = 7,
                               int aiCount = 2, int stars = 30) {
    Shared& s = shared();
    std::vector<ag::SpeciesAbility> abilities(aiCount,
                                              ag::SpeciesAbility::Unknown);
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = aiCount;
    cfg.playerSpecies = static_cast<int>(ab);
    cfg.freeForAll = false;
    ag::MapConfig mc;
    mc.seed = seed;
    mc.starCount = stars;
    ag::Galaxy g = ag::MapGenerator(mc, s.stats, s.names).generate();
    std::vector<ag::DipFile> dip;
    std::string err;
    for (int i = 0; i < aiCount; ++i) {
        ag::DipFile df;
        char p[256];
        std::snprintf(p, sizeof(p), "%s/extracted/ascend00/race%02d.dip",
                      kRepo.c_str(), i + 1);
        if (!df.loadFromFile(p, &err)) std::abort();
        dip.push_back(std::move(df));
    }
    ag::Campaign c(cfg, g, &s.tree, s.items, s.gizmos, std::move(dip), abilities,
                   &err);
    if (!err.empty()) std::abort();
    return c;
}

// Chamachi = SA_FreeResearch, ability index 19, cadence 89 (the measured
// WORD[0x6780+2*ab] table, docs/re/aicode.md 6.4 / species.cpp kCad).
constexpr ag::SpeciesAbility kAb = ag::SpeciesAbility::FreeResearch;
constexpr int kCad = 89;

int faceWidth(const std::string& s) { return (int)s.size() * 6; }

// The two faces a charged ability block declares, in draw order (help.txt
// abil19 2439..2445: `title Use^Ability / msg 1` then `title Cancel / msg 0`).
std::vector<au::AbilityButton> faces() {
    return {{"Use Ability", 1}, {"Cancel", 0}};
}
// x of face i under the draw/hit geometry (kAbilityWin.x0+10, pitch w+10).
int faceX(int i) {
    const int x0 = au::kAbilityWin.x0 + 10;
    int bx = x0;
    const auto f = faces();
    for (int k = 0; k < i; ++k) bx += faceWidth(f[k].title) + 10 + 12;
    return bx;
}
const int kFaceY = au::kAbilityWin.y1 - 40;
}  // namespace

// ---- 1. the readiness predicate IS the vendor's cadence gate, inverted ----
TEST(tabiluse_ready_predicate_is_the_gate_inverted) {
    // 0x43b7c: `mov eax,WORD[0x6780+2*ab] ; cmp eax,[row+0x19e] ; jg not-ready`
    // -> NOT ready iff cadence > charge. abilityIsReady is that inverted.
    CHECK(ag::abilityChargeTurns(kAb) == kCad);
    CHECK(!au::abilityIsReady(0, kCad));
    CHECK(!au::abilityIsReady(kCad - 1, kCad));   // one day short: charging
    CHECK(au::abilityIsReady(kCad, kCad));        // EXACT equality is ready
    CHECK(au::abilityIsReady(kCad + 1, kCad));    // counts up unbounded
    // A PASSIVE (cadence 0 in the measured WORD[0x6780+2*ab] table) satisfies
    // the gate at charge 0 — `cmp 0,charge / jg` cannot fire. That is the
    // vendor's reading, and it is harmless: the 7 passive blocks carry ONLY an
    // `OK msg 0` button (tRES23 census: exactly the 14 charged indices have a
    // msg-1 face), so the suppression predicate has nothing to suppress. Pin
    // both halves so a future "fix" here can't silently gate a passive.
    CHECK(au::abilityIsReady(0, 0));
    CHECK(ag::abilityChargeTurns(ag::SpeciesAbility::KnowStarLanes) == 0);
}

// ---- 2. the fire face is suppressed while charging; Cancel never is --------
TEST(tabiluse_fire_face_hidden_while_charging) {
    const auto f = faces();
    CHECK(f.size() == size_t(2));
    CHECK(f[0].msg == 1);   // the FIRE face
    CHECK(f[1].msg == 0);   // the dismiss face
    // CHARGING: the msg==1 face is not drawn (vendor record type 2 = draw
    // nothing, painter 0x34cce); the msg==0 face is unaffected — the vendor's
    // suppression is per-record, and only ever applied to ONE record.
    CHECK(!au::abilityFaceVisible(f[0], /*ready=*/false));
    CHECK(au::abilityFaceVisible(f[1], /*ready=*/false));
    // READY: both drawn (the vendor always drew both; we restore ours).
    CHECK(au::abilityFaceVisible(f[0], /*ready=*/true));
    CHECK(au::abilityFaceVisible(f[1], /*ready=*/true));
    // A result panel's OK button (msg 0, abres19) is never suppressed, so the
    // post-fire "Done." panel can never end up with zero buttons.
    const au::AbilityButton ok{"OK", 0};
    CHECK(au::abilityFaceVisible(ok, false));
    CHECK(au::abilityFaceVisible(ok, true));
}

// ---- 3. hit law: hidden face -> the vendor's full-rect dismiss, NOT a fire -
TEST(tabiluse_hit_on_hidden_fire_face_dismisses) {
    const auto f = faces();
    const auto w = faceWidth;
    // CHARGING: the Use slot returns -1 = "inside, no face" = the ABILBUTTON0/1
    // msg-50-param1-0 dismiss (windows.txt ln2152-2185), never msg 1. The
    // click is therefore answered the way the vendor answers any click that
    // hits no button — no new click semantics invented.
    CHECK(au::abilityButtonHitReady(f, false, w, faceX(0) + 2, kFaceY) == -1);
    // Cancel still dismisses while charging (slot unchanged).
    CHECK(au::abilityButtonHitReady(f, false, w, faceX(1) + 2, kFaceY) == 0);
    // READY: the Use face is live again and routes msg 1 = the 0x37cad fire.
    CHECK(au::abilityButtonHitReady(f, true, w, faceX(0) + 2, kFaceY) == 1);
    CHECK(au::abilityButtonHitReady(f, true, w, faceX(1) + 2, kFaceY) == 0);
    // SLOT POSITIONS DO NOT MOVE when the fire face is suppressed: the vendor's
    // record walk advances past a type-2 record anyway (0x34ce4) and every
    // record carries absolute coords (rec+0x11/+0x13), so Cancel must NOT slide
    // left into the hidden Use slot. If it had slid, the click at faceX(0)+2
    // above would have returned Cancel's msg 0 instead of -1. Probe Cancel's own
    // slot in both states to pin the geometry itself:
    for (bool ready : {false, true}) {
        CHECK(au::abilityButtonHitReady(f, ready, w, faceX(1), kFaceY) == 0);
        CHECK(au::abilityButtonHitReady(f, ready, w, faceX(1) + 2, kFaceY) == 0);
    }
    // Outside the modal stays inert in both states (-2, the vendor waits).
    CHECK(au::abilityButtonHitReady(f, false, w, 10, 10) == -2);
    CHECK(au::abilityButtonHitReady(f, true, w, 10, 10) == -2);
    // The ungated law is unchanged for callers that need it (a ready dialog
    // behaves exactly as tRES23 pinned).
    CHECK(au::abilityButtonHit(f, w, faceX(0) + 2, kFaceY) == 1);
}

// ---- 4. the parsed TABLE is untouched: suppression is a render/hit law ------
TEST(tabiluse_parsed_table_still_carries_both_buttons) {
    REQUIRE_DATA();
    std::string err;
    std::vector<au::AbilityPanel> ab;
    CHECK(au::loadAbilityPanels(kRepo + "/extracted/ascend00/help.txt", &ab,
                                &err));
    const au::AbilityPanel* a19 = au::panelForIndex(ab, 19);
    CHECK(a19 != nullptr);
    if (!a19) return;
    // The vendor's block still declares BOTH buttons; the deviation lives in
    // the draw/hit layer, so anything else that reads the table (help viewer,
    // a future re-host) still sees the vendor's truth.
    CHECK(a19->buttons.size() == size_t(2));
    if (a19->buttons.size() == 2) {
        CHECK(a19->buttons[0].title == "Use Ability");
        CHECK(a19->buttons[0].msg == 1);
        CHECK(a19->buttons[1].title == "Cancel");
        CHECK(a19->buttons[1].msg == 0);
    }
    // Every CHARGED block (the 14 with a msg-1 face) is gated by the same one
    // predicate — no per-ability special case for the Chamachies.
    int gated = 0;
    for (const auto& p : ab) {
        bool hasFire = false;
        for (const auto& b : p.buttons)
            if (b.msg == 1) hasFire = true;
        if (hasFire) ++gated;
    }
    CHECK(gated == 14);
    // The charge line the vendor DOES gate (record 2, hidden when READY) is
    // still parsed verbatim for all 14 charged blocks.
    int withChargeLine = 0;
    for (const auto& p : ab)
        if (p.chargeLine.find("day%s") != std::string::npos) ++withChargeLine;
    CHECK(withChargeLine == 14);
}

// ---- 5. the game-side gate is unchanged: an unready fire consumes nothing --
TEST(tabiluse_unready_fire_still_consumes_nothing) {
    REQUIRE_DATA();
    auto c = makePlayerAbility(kAb);
    for (int t = 0; t < 10; ++t) c.advance();
    CHECK(c.chargeFor(0) == 10);
    CHECK(!au::abilityIsReady(c.chargeFor(0), ag::abilityChargeTurns(kAb)));
    CHECK(!c.fireAbilityFor(0));            // 0x43b82 gate
    CHECK(c.chargeFor(0) == 10);            // gate touched NOTHING
}

// ---- 6. wiring pins: BOTH the draw loop and the hit law ask the predicate --
TEST(tabiluse_wiring_pins) {
    REQUIRE_DATA();
    auto slurp = [](const char* rel) {
        std::ifstream f(kRepo + rel, std::ios::binary);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string ui = slurp("/rewrite/src/ui/ui.cpp");
    // The HIT law is the gated one AND is handed the live readiness value —
    // grepping only for the callee name would survive a mutation that passes
    // `true` at the call site (mutant 3, caught only after this pin was
    // tightened), so pin the argument itself and the value it comes from.
    CHECK(ui.find("shown->buttons, abilReady,") != std::string::npos);
    CHECK(ui.find("abilityButtonHit(shown->buttons,") == std::string::npos);
    // BOTH call sites compute readiness live (draw loop + hit law) — one of
    // the two being dropped is exactly how draw and hit drift apart.
    size_t readySites = 0;
    for (size_t p = ui.find("const bool abilReady = ascend::ui::abilityIsReady(");
         p != std::string::npos;
         p = ui.find("const bool abilReady = ascend::ui::abilityIsReady(",
                     p + 1))
        ++readySites;
    CHECK(readySites == size_t(2));
    CHECK(ui.find("abilityFaceVisible(b, abilReady)") != std::string::npos);
    // The slot still advances for a suppressed face (no neighbour slide).
    CHECK(ui.find("bx += w + 10;  // slot advances even when suppressed") !=
          std::string::npos);
    // The vendor's own readiness cue is untouched: the countdown line still
    // draws only while NOT ready (query leg 0x37bc5 / record-type-2 0x37bb9).
    CHECK(ui.find("if (rem > 0)") != std::string::npos);
    // The fire leg is unchanged: msg 1 still routes to the vendor fire path.
    CHECK(ui.find("camp.fireAbilityFor(ag::kPlayer)") != std::string::npos);
}
