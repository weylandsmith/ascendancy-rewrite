// SPDX-License-Identifier: GPL-3.0-or-later

// tABIL-USE-2 — D44 item 1 CORRECTED: the vendor's charging dialog is a STATE
// MACHINE, not a static suppression. LAW: docs/re/_wip_tABILUSE2.md W1..W6.
//
// t631-ABILCHARGE (2026-12-15) CORRECTS *WHEN* that state is entered: the
// collapse is computed AT OPEN, not latched by a press. docs/re/
// _wip_t631ABILCHARGE.md W8/W9. The TRIGGER is the window-realize routine:
// the pump opens ABILITYWIN (0x56010 call 0x37b14, block loader) and its very
// next statement 0x56029 calls 0x5526c, which UNCONDITIONALLY dispatches msg 1
// to the window's handler slot (0x553e5 `mov edx,1` / `call [win+0xa7+8]`)
// before laying out the children. msg 1 IS the handler's readiness leg
// (0x37b90 `cmp dx,1` -> 0x37bab probe 0x43b50), so the hide+relabel runs
// before the first paint. Two independent confirmations: (a) the generic dialog
// handler 0x33ff8's own msg-1 leg 0x34033 is invalidate+repaint, i.e. msg 1 is
// the generic REFRESH that ABILITYWIN overrides with the probe; (b) a button
// press never delivers msg 1 — a help.txt `msg N` becomes PARAM1 of the
// windows.txt SENDMESSAGE 50 (child+0x47 -> 0x2f32c posts it) and 50 is the
// handler's FIRE leg 0x37c9c. Corollary: before msg 1 the countdown buffer
// holds help.txt's RAW "%d day%s" template (only two sprintf sites exist,
// 0x37c13 and 0x3b28f, neither in the block loader 0x34148 nor the painter
// 0x34a04), so a both-faces first paint would show a literal "%d day%s"; the
// user's capture shows "23 days".
//
// WHAT THE VENDOR DOES (measured, work/ascend_restored.bin):
//  * The help-block child loader creates ONE CHILD WINDOW per `button` record:
//    'BUTTON' 0x845a1 advances the child index (0x3443a `ADD [EBP+0x72],4 /
//    INC [EBP+0x66]`), 'TITLE' 0x845b7 sprintf's into child+0x20 (0x344a4),
//    'MSG' 0x845c3 writes child+0x47 (0x3450f). help abil19's
//    `Use^Ability msg 1` / `Cancel msg 0` ARE children [0]/[1] of the array
//    at [window+0x67] (alloc 0x30c5a, append 0x30c8a, 20 slots).
//  * The msg-1 QUERY leg 0x37bab probes readiness (0x43b50 edx=0). NOT ready
//    (0x37bc5): WM 0x56ca4(child[0]+0x41, mode 2) HIDES the Use child, then
//    0x37c49 strcpy's static id 0x1e "OK" into child[1]+0x20 — the survivor's
//    TITLE slot — and 0x37bc5..0x37c48 rebuilds the countdown; repaint 0x37c78.
//    READY (0x37bb9): records[2].TYPE=2 (charge-line draw-nothing) and NO
//    button is touched. The witness
//    work/r1/evidence/chamachies-special-ability-charging.png shows exactly
//    this state: countdown line + ONE bar reading "OK".
// The port models it as abilityCollapsedAtOpen(buttons, charge, cadence)
// evaluated when the dialog opens (the vendor's msg-1 dispatch at open), so a
// charging dialog's first paint already shows one centred "OK".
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
// x of face i under the tABILS1 vendor layout (docs/re/_wip_tABILS1.md W2/W6):
// the layout pass 0x34a04 splits the band into EQUAL columns by the signed
// idiv at 0x34b02 — text widths play no part. tEVENTBTN (docs/re/
// _wip_tEVENTBTN.md W10) fixes the ANCHOR to the RUNTIME rect 0x33f40 writes
// (80,120-415,375), so the band is x 88..407. Visible=2 -> 88..247 / 247..407;
// collapsed (the Use child hidden, its slot +0x35 disarmed to 0 by msg 2 at
// 0x30d63) -> the survivor takes the WHOLE band 88..407.
const int kFaceY = au::abilityButtonBandY0();
}  // namespace

// ---- 1. the readiness predicate IS the vendor's cadence gate, inverted ----
TEST(tabiluse2_ready_predicate_is_the_gate_inverted) {
    // 0x43b7c: `mov eax,WORD[0x6780+2*ab] ; cmp eax,[row+0x19e] ; jg not-ready`
    // -> NOT ready iff cadence > charge. abilityIsReady is that inverted.
    CHECK(ag::abilityChargeTurns(kAb) == kCad);
    CHECK(!au::abilityIsReady(0, kCad));
    CHECK(!au::abilityIsReady(kCad - 1, kCad));   // one day short: charging
    CHECK(au::abilityIsReady(kCad, kCad));        // EXACT equality is ready
    CHECK(au::abilityIsReady(kCad + 1, kCad));    // counts up unbounded
    // A PASSIVE (cadence 0) satisfies the gate at charge 0, and the 7 passive
    // blocks carry ONLY an `OK msg 0` button (tRES23 census: exactly the 14
    // charged indices have a msg-1 face) — nothing to collapse.
    CHECK(au::abilityIsReady(0, 0));
    CHECK(ag::abilityChargeTurns(ag::SpeciesAbility::KnowStarLanes) == 0);
}

// ---- 2. face visibility is the COLLAPSE state, not raw readiness ----------
// t631-ABILCHARGE: the COLLAPSE itself is computed at OPEN (test 8); visibility
// remains a function of the collapse flag, so a READY open keeps both faces and
// a CHARGING open arrives already collapsed.
TEST(tabiluse2_face_visibility_is_collapse_not_readiness) {
    const auto f = faces();
    CHECK(f.size() == size_t(2));
    CHECK(f[0].msg == 1);   // the FIRE face (child[0], `Use^Ability msg 1`)
    CHECK(f[1].msg == 0);   // the dismiss face (child[1], `Cancel msg 0`)
    // OPEN WHILE READY (collapsed=false): BOTH faces visible with their block
    // titles — the open-time msg-1 leg takes the READY branch 0x37bb9, which
    // touches NO button (only records[2].TYPE=2 on the charge line).
    CHECK(au::abilityFaceVisible(f[0], /*collapsed=*/false));
    CHECK(au::abilityFaceVisible(f[1], /*collapsed=*/false));
    // CHARGING (collapsed=true, set at OPEN by the msg-1 leg 0x37bc5): the fire
    // child is hidden (WM 0x56ca4 mode 2), the survivor stays visible.
    CHECK(!au::abilityFaceVisible(f[0], /*collapsed=*/true));
    CHECK(au::abilityFaceVisible(f[1], /*collapsed=*/true));
    // A passive's OK button (msg 0) is NEVER hidden, so a collapsed state can
    // never end up with zero buttons.
    const au::AbilityButton ok{"OK", 0};
    CHECK(au::abilityFaceVisible(ok, false));
    CHECK(au::abilityFaceVisible(ok, true));
}

// ---- 3. the collapse relabels the SURVIVOR "OK", never the msg ------------
TEST(tabiluse2_collapse_relabels_survivor_ok) {
    const auto f = faces();
    // Not collapsed: the block's own titles (help.txt `title Use^Ability` /
    // `title Cancel`, '^' already joined by the parser).
    CHECK(au::abilityFaceLabel(f[0], false) == "Use Ability");
    CHECK(au::abilityFaceLabel(f[1], false) == "Cancel");
    // Collapsed: static id 0x1e "OK" (work/r1/game/static.txt id 30) into the
    // survivor's title slot child[1]+0x20 (write 0x37c49..0x37c75). The
    // hidden face's label is irrelevant (not drawn) but must not claim OK.
    CHECK(au::abilityFaceLabel(f[1], true) == "OK");
    CHECK(au::abilityFaceLabel(f[0], true) == "Use Ability");
    // A LABEL change, never a msg change: the survivor keeps msg 0 (dismiss).
    au::AbilityButton keep = f[1];
    const std::string lbl = au::abilityFaceLabel(keep, true);
    CHECK(lbl == "OK" && keep.msg == 0);
    // A block that already says OK is idempotent under collapse.
    const au::AbilityButton ok{"OK", 0};
    CHECK(au::abilityFaceLabel(ok, true) == "OK");
}

// ---- 4. hit law: collapsed = the survivor owns the WHOLE BAND --------------
// tABILS1 W5(3)/W6 CORRECTS the earlier "slot reserved, survivor does not
// slide" reading. The layout pass 0x34a04 only lays out children whose layout
// slot [child+0x35] == -1; hiding a child runs msg 2 -> 0x30d63 which writes
// [w+0x35] = 0, so a hidden child takes NO COLUMN and the survivor's divisor
// drops to 1 — the survivor expands across the full band (x 68..387 for
// ABILITYWIN). That is also what the user's charging screenshot shows: ONE bar
// spanning the dialog, not a narrow bar parked in the right half.
TEST(tabiluse2_hit_law_collapse) {
    const auto f = faces();
    const auto w = faceWidth;
    // OPEN WHILE CHARGING (not collapsed): two equal columns; the Use column
    // routes msg 1 — the QUERY leg 0x37bab, which the click handler runs
    // (probe -> collapse).
    CHECK(au::abilityButtonHitGated(f, false, w, 88, kFaceY) == 1);
    CHECK(au::abilityButtonHitGated(f, false, w, 246, kFaceY) == 1);
    CHECK(au::abilityButtonHitGated(f, false, w, 248, kFaceY) == 0);
    CHECK(au::abilityButtonHitGated(f, false, w, 407, kFaceY) == 0);
    // COLLAPSED: the hidden Use child takes no column, so the survivor ("OK",
    // msg 0) covers the whole band. A press anywhere in the band — including
    // where the Use face used to be — is msg 0 = dismiss, NEVER msg 1.
    CHECK(au::abilityButtonHitGated(f, true, w, 88, kFaceY) == 0);
    CHECK(au::abilityButtonHitGated(f, true, w, 247, kFaceY) == 0);
    CHECK(au::abilityButtonHitGated(f, true, w, 407, kFaceY) == 0);
    // The survivor REALLY moved: the point 88 is Use's column when open and
    // the survivor's when collapsed.
    CHECK(au::abilityButtonHitGated(f, false, w, 88, kFaceY) == 1);
    CHECK(au::abilityButtonHitGated(f, true, w, 88, kFaceY) == 0);
    // Outside the 30-px band but inside the modal: the ABILBUTTON
    // msg-50-param1-0 full-rect dismiss (-1).
    CHECK(au::abilityButtonHitGated(f, false, w, 200, 336) == -1);
    CHECK(au::abilityButtonHitGated(f, true, w, 200, 368) == -1);
    // Outside the modal stays inert in both states (-2, the vendor waits).
    CHECK(au::abilityButtonHitGated(f, false, w, 10, 10) == -2);
    CHECK(au::abilityButtonHitGated(f, true, w, 10, 10) == -2);
    // The ungated law is unchanged for callers that need it.
    CHECK(au::abilityButtonHit(f, w, 88, kFaceY) == 1);
    // A single-button (passive `OK msg 0`) block takes the WHOLE band, which is
    // what the one-button help blocks render.
    const std::vector<au::AbilityButton> one{{"OK", 0}};
    CHECK(au::abilityButtonEdges(1).size() == size_t(2));
    CHECK(au::abilityButtonEdges(1)[0] == 88 &&
          au::abilityButtonEdges(1)[1] == 407);
    CHECK(au::abilityButtonHit(one, w, 400, kFaceY) == 0);
}

// ---- 5. the parsed TABLE is untouched: collapse is a render/hit state ------
TEST(tabiluse2_parsed_table_still_carries_both_buttons) {
    REQUIRE_DATA();
    std::string err;
    std::vector<au::AbilityPanel> ab;
    CHECK(au::loadAbilityPanels(kRepo + "/extracted/ascend00/help.txt", &ab,
                                &err));
    const au::AbilityPanel* a19 = au::panelForIndex(ab, 19);
    CHECK(a19 != nullptr);
    if (!a19) return;
    // The vendor's block still declares BOTH buttons; the collapse lives in
    // the draw/hit state, so anything else that reads the table still sees the
    // vendor's truth (children [0]/[1] of [window+0x67], loader 0x3442d).
    CHECK(a19->buttons.size() == size_t(2));
    if (a19->buttons.size() == 2) {
        CHECK(a19->buttons[0].title == "Use Ability");
        CHECK(a19->buttons[0].msg == 1);
        CHECK(a19->buttons[1].title == "Cancel");
        CHECK(a19->buttons[1].msg == 0);
    }
    // Every CHARGED block (the 14 with a msg-1 face) is collapsed by the same
    // one predicate — no per-ability special case for the Chamachies.
    int gated = 0;
    for (const auto& p : ab) {
        bool hasFire = false;
        for (const auto& b : p.buttons)
            if (b.msg == 1) hasFire = true;
        if (hasFire) ++gated;
    }
    CHECK(gated == 14);
    // The charge line the READY leg hides (record 2, type 2, 0x37bb9) is still
    // parsed verbatim for all 14 charged blocks.
    int withChargeLine = 0;
    for (const auto& p : ab)
        if (p.chargeLine.find("day%s") != std::string::npos) ++withChargeLine;
    CHECK(withChargeLine == 14);
}

// ---- 6. the game-side gate is unchanged: an unready fire consumes nothing --
TEST(tabiluse2_unready_fire_still_consumes_nothing) {
    REQUIRE_DATA();
    auto c = makePlayerAbility(kAb);
    for (int t = 0; t < 10; ++t) c.advance();
    CHECK(c.chargeFor(0) == 10);
    CHECK(!au::abilityIsReady(c.chargeFor(0), ag::abilityChargeTurns(kAb)));
    CHECK(!c.fireAbilityFor(0));            // 0x43b82 gate
    CHECK(c.chargeFor(0) == 10);            // gate touched NOTHING
}

// ---- 7. wiring pins: draw + hit both run the COLLAPSE state ----------------
TEST(tabiluse2_wiring_pins) {
    REQUIRE_DATA();
    auto slurp = [](const char* rel) {
        std::ifstream f(kRepo + rel, std::ios::binary);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string ui = slurp("/rewrite/src/ui/ui.cpp");
    // The HIT law is the collapse-gated one AND is handed the session state —
    // grepping only for the callee name would survive a mutation that passes
    // `false` at the call site, so pin the argument itself.
    CHECK(ui.find("shown->buttons, abilityCollapsed,") != std::string::npos);
    CHECK(ui.find("abilityButtonHitReady(") == std::string::npos);
    // The DRAW loop labels via abilityFaceLabel and gates via
    // abilityFaceVisible, both on the collapse state — one of the two being
    // dropped is exactly how draw and hit drift apart.
    CHECK(ui.find("abilityFaceLabel(b, abilCollapsed)") != std::string::npos);
    CHECK(ui.find("abilityFaceVisible(b, abilCollapsed)") != std::string::npos);
    // t631-ABILCHARGE: the collapse is COMPUTED AT OPEN from readiness (the
    // realize path 0x5526c dispatches msg 1 -> the readiness leg right after
    // the block loader), not latched by a press and not hard-cleared. Pin the
    // call and its arguments so a mutation to a constant fails here.
    CHECK(ui.find("ascend::ui::abilityCollapsedAtOpen(") != std::string::npos);
    // The open site must feed the predicate all three inputs (the panel's own
    // buttons, the player's charge, the cadence) — dropping any one silently
    // reverts to "always both faces" or "always collapsed".
    {
        const size_t at = ui.find("ascend::ui::abilityCollapsedAtOpen(");
        const std::string win =
            at == std::string::npos ? std::string() : ui.substr(at, 400);
        CHECK(win.find("panelForIndex(abilityPanels, abIdx)->buttons") !=
              std::string::npos);
        CHECK(win.find("camp.chargeFor(ag::kPlayer)") != std::string::npos);
        CHECK(win.find("camp.abilityOf(ag::kPlayer)") != std::string::npos);
    }
    // The open path must NOT hard-clear the flag (the pre-t631-ABILCHARGE law):
    // the ONLY `= false` for this flag in ui.cpp is its declaration.
    {
        size_t n = 0, at = std::string::npos;
        while ((at = ui.find("abilityCollapsed = false;", at + 1)) !=
               std::string::npos) {
            ++n;
            // the declaration is the sole legal occurrence
            CHECK(ui.compare(at - 5, 5, "bool ") == 0);
        }
        CHECK(n == 1);
    }
    CHECK(ui.find("const bool abilCollapsed = abilityCollapsed && !abilityResult;") !=
          std::string::npos);
    // The fire leg still PROBES readiness (the vendor's fire leg 0x37cad re-
    // probes with edx=1) — a wiring that fired unconditionally fails this pin.
    CHECK(ui.find("const bool ready = ascend::ui::abilityIsReady(") !=
          std::string::npos);
    // tABILS1: the DRAW loop lays the faces out through the same vendor layout
    // law the hit test uses (layout pass 0x34a04 band + equal-column split),
    // and a HIDDEN child takes no column at all — the survivor expands to the
    // whole band (msg 2 -> 0x30d63 disarms its slot [w+0x35]). Grepping the
    // helper names is what keeps draw and hit from drifting apart.
    CHECK(ui.find("abilityButtonEdges(abilVisible)") != std::string::npos);
    CHECK(ui.find("abilityButtonBandY0()") != std::string::npos);
    CHECK(ui.find("hidden child takes no column (0x30d63)") != std::string::npos);
    // The old text-width geometry must be GONE (it was a port invention).
    CHECK(ui.find("bx += w + 10;  // slot advances even when suppressed") ==
          std::string::npos);
    // The vendor's own readiness cue is untouched: the countdown line still
    // draws only while NOT ready (query leg 0x37bc5 / record-type-2 0x37bb9).
    CHECK(ui.find("if (rem > 0)") != std::string::npos);
    // The fire leg is unchanged: a READY msg-1 press still routes to the
    // vendor fire path.
    CHECK(ui.find("camp.fireAbilityFor(ag::kPlayer)") != std::string::npos);
}

// ---- 8. t631-ABILCHARGE: THE COLLAPSE IS COMPUTED AT OPEN ------------------
// THE USER-REPORTED DEFECT (t631 notes General-3): opening the ability dialog
// while the ability still charges showed BOTH bars in the port; the original
// shows ONE centred "OK" (work/r1/evidence/
// chamachies-special-ability-charging.png). The port's earlier law ("open
// shows both faces; pressing Use collapses") came from _wip_tABILUSE2.md W4's
// observation that the OPENER 0x37b14 never probes readiness — true, but the
// probe does not live in the opener. It lives one call later:
//   TRIGGER   0x56010 call 0x37b14 (build the abilNN panel)  then
//             0x56029 call 0x5526c (window realize), which at 0x553e5 does
//             `mov edx,1` + `call [window+0xa7 + 8]` UNCONDITIONALLY — msg 1
//             to the window's own handler slot, before the child layout loop
//             at 0x55410..0x55438.
//   PREDICATE handler 0x37b6c routes msg 1 (0x37b90 cmp dx,1 / 0x37b9a jbe
//             0x37bab) to 0x43b50 (edx=0 = probe), gate 0x43b7c
//             `cmp WORD[0x6780+2*ab], [race+0x19e] / jg not-ready`.
//   RESOLVER  0x37bc5 hides child[0] and relabels child[1] "OK" (static id
//             0x1e) before repainting at 0x37c78.
// msg 1 IS the generic REFRESH: the generic dialog handler 0x33ff8's own msg-1
// leg 0x34033 is `mov [w+0x35],-1 / mov [w+0x39],-1 / call [vt+0xc]` =
// invalidate + repaint. ABILITYWIN overrides that leg with the probe.
// And a button press CANNOT be the trigger: a help.txt `msg N` is stored at
// child+0x47 by the block loader (0x3450f) and posted as PARAM1 of the
// windows.txt SENDMESSAGE 50 (0x2f326..0x2f32c `mov ebx,[esi+0x47]` /
// `mov edx,[esi+0x43]>>16` / call 0x56ad4), and 50 is the handler's FIRE leg
// 0x37b9c/0x37c9c. So msg 1 arrives from the realize path, not from a click.
TEST(t631_abilcharge_collapse_is_computed_at_open) {
    const auto f = faces();
    // CHARGING: the open-time msg-1 leg takes the not-ready branch, so the
    // dialog is collapsed before its first paint — one "OK", no Use face.
    CHECK(au::abilityCollapsedAtOpen(f, /*charge=*/0, kCad));
    CHECK(au::abilityCollapsedAtOpen(f, kCad - 1, kCad));  // one day short
    // READY at exactly the cadence and beyond: the msg-1 leg takes 0x37bb9
    // (charge-line suppressed, NO button touched) -> both faces.
    CHECK(!au::abilityCollapsedAtOpen(f, kCad, kCad));
    CHECK(!au::abilityCollapsedAtOpen(f, kCad + 40, kCad));
    // A PASSIVE block (no msg==1 face, cadence 0) can NEVER collapse: there is
    // no fire child to hide, so the OK button always keeps the whole band.
    const std::vector<au::AbilityButton> passive{{"OK", 0}};
    CHECK(!au::abilityCollapsedAtOpen(passive, 0, 0));
    CHECK(!au::abilityCollapsedAtOpen(passive, 0, kCad));
    // THE COLLAPSE IS NOT A PRESS ARTEFACT: with the open-time value fed to the
    // hit law, a charging dialog offers NO fire face anywhere in the band — the
    // user's defect was the Use face being live on open.
    const bool collapsed = au::abilityCollapsedAtOpen(f, 10, kCad);
    CHECK(collapsed);
    for (int x = 88; x <= 407; x += 13)
        CHECK(au::abilityButtonHitGated(f, collapsed, faceWidth, x, kFaceY) == 0);
    // Ready open: the Use face is live in the left column, Cancel right.
    const bool ready = au::abilityCollapsedAtOpen(f, kCad, kCad);
    CHECK(!ready);
    CHECK(au::abilityButtonHitGated(f, ready, faceWidth, 88, kFaceY) == 1);
    CHECK(au::abilityButtonHitGated(f, ready, faceWidth, 407, kFaceY) == 0);
}

// ---- 9. the campaign-side charge really is the predicate's other input -----
// The open-time predicate reads the same charge/cadence pair the vendor's
// 0x43b50 gate reads (WORD[0x6780+2*ab] vs [race+0x19e]), so a young game must
// open collapsed and a mature one must not.
TEST(t631_abilcharge_open_state_tracks_the_campaign_charge) {
    REQUIRE_DATA();
    auto c = makePlayerAbility(kAb);
    const int cad = ag::abilityChargeTurns(kAb);
    CHECK(cad == kCad);
    // Turn 1 of an 89-turn cadence: charging -> collapsed on open.
    c.advance();
    CHECK(au::abilityCollapsedAtOpen(faces(), c.chargeFor(0), cad));
    // Run past the cadence: ready -> the open dialog keeps both faces and the
    // Use face is pressable.
    for (int t = 0; t < cad + 5; ++t) c.advance();
    CHECK(c.chargeFor(0) >= cad);
    CHECK(!au::abilityCollapsedAtOpen(faces(), c.chargeFor(0), cad));
    // Firing resets the charge, so the NEXT open is collapsed again (the
    // vendor recomputes on every open; nothing is latched).
    CHECK(c.fireAbilityFor(0));
    CHECK(au::abilityCollapsedAtOpen(faces(), c.chargeFor(0), cad));
}
