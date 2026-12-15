// SPDX-License-Identifier: GPL-3.0-or-later
// t631-POPUPQUEUE — EVENT POPUP SEQUENCING. The user's report: a planet-project
// popup's "Go to Planet" takes the player to the planet and the research popup
// then paints ON TOP of the planet screen; in the original the second popup
// waits until the player is back on the galaxy view.
//
// LAW SOURCE (docs/re/_wip_t631POPUPQUEUE.md W1/W2/W2d/W2e; all addresses
// disassembled from work/ascend_restored.bin, base-0, capstone):
//
//  THE CALL SITE. FUN_00055ae8 (the EVENTWIN ring-B pump) has exactly ONE
//  rel32 caller, 0x54b74 inside the core-state pump FUN_00054650, guarded by
//  three tests:
//     0x54b51 cmp word [esi+0x475a],0 ; je 0x54b79   ring-B write cursor empty
//     0x54b5b mov eax,[esi+0x4226] / sar eax,16 / cmp eax,1 ; jne 0x54b79
//     0x54b69 cmp dword [esi+0x489e],0 ; jne 0x54b79
//  [core+0x4226]>>16 is the CURRENT STATE ID: t337 S56 (docs/re/ships.md S56)
//  measured dword core+0x4226 as TWO u16s — LOW = distinct-group count, HIGH =
//  core+0x4228 the state id SET by SET-STATE 0x56e10 — histogram
//  {0:122, 1:236, 16:5, 17:174} over 537 saves. State 1 = the galaxy map;
//  planet 17, system 16, research 20 all FAIL the ==1 test, so while the
//  player is on any of them the pump is not called at all and the queue HOLDS.
//  [core+0x489e] is the nested-modal-pump flag: its ONLY arming store in the
//  image is 0x555ac (=-1, first thing inside the nested pump loop 0x5558c,
//  behind the assert 0x55592 that it was clear); the five disarming stores are
//  0x5450a / 0x54a26 / 0x54ecb / 0x56324 (all =0). The event popup RUNS INSIDE
//  the pump call: 0x55b80 calls the modal runner 0x5526c, whose 0x553f3 calls
//  0x5558c. So ONE POPUP AT A TIME and THE NEXT POPUP WAITS FOR THE MAP SCREEN
//  are the SAME TEST at 0x54b64/0x54b69, not two rules.
//
//  ONE RECORD PER PASS. The pump reads ONE record (0x55b46 read cursor
//  [core+0x475a]>>16 into core+0x475e+rdc*10) and advances the cursor ONCE at
//  0x55d6f; there is no inner drain loop, and the caller calls it once per
//  pump pass. So the queue hands out at most one popup per pass.
//
//  NO RE-QUEUE. The cursor advance 0x55d6f happens BEFORE the goto is posted
//  at 0x55da3..0x55dac (ring-A code 1, param = the arm edi), and the ring-A
//  resolver's code-1 arm 0x55e8e..0x55ea3 calls SET-STATE 0x56e10 with that
//  param (t337 S56 law; t338 witnessed SET-STATE edx=0x10 live). A popup whose
//  button navigates therefore CONSUMES its record and SWITCHES STATE; the rest
//  of the queue waits behind the state gate. Nothing re-queues, nothing is
//  replaced.
//
//  RING CAP 32. The post fn 0x55a60 refuses at depth 32: 0x55a7f
//  `cmp edx,0x20 ; jne` -> return 0 WITHOUT storing (0x55a84..0x55a8a), where
//  edx = [core+0x4758]>>16 is the write cursor. Holding records on a non-map
//  screen makes the cap reachable, so the port must drop the 33rd.
//
// THE PORT DEFECT this pins: ui.cpp computed `noticeUp` as plain
// `!noticeQueue.empty()` with no state term and no modal term, so a held
// notice painted over whatever screen was up.
#include "ui/layout.h"
#include "ui/statuslaw.h"

#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

namespace {
namespace au = ascend::ui;

std::string slurp(const char* rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
}  // namespace

// 1. THE MAP SCREEN IS THE ONLY SCREEN THE PUMP HANDS OUT ON. State 1 opens
//    the gate; every other port screen id (all of which ARE vendor state ids,
//    statuslaw.h:43-61) holds the queue.
TEST(popupqueue_gate_is_the_galaxy_map_state_t631) {
    // ring non-empty, no modal pump armed: opens on state 1 ONLY.
    CHECK(au::eventPumpOpen(au::kScreenMap, true, false));
    CHECK(!au::eventPumpOpen(au::kScreenPlanet, true, false));      // 17
    CHECK(!au::eventPumpOpen(au::kScreenSystemView, true, false));  // 16
    CHECK(!au::eventPumpOpen(au::kScreenResearch, true, false));    // 20
    CHECK(!au::eventPumpOpen(au::kScreenStatus, true, false));      // 10
    CHECK(!au::eventPumpOpen(au::kScreenFleet, true, false));       // 18
    CHECK(!au::eventPumpOpen(au::kScreenIntel, true, false));       // 14
    CHECK(!au::eventPumpOpen(au::kScreenSpecies, true, false));     // 7
    CHECK(!au::eventPumpOpen(au::kScreenShipDesign, true, false));  // 8
    CHECK(!au::eventPumpOpen(0, true, false));    // title state 0 (t337 122x)
    CHECK(!au::eventPumpOpen(-1, true, false));   // no screen at all
    // THE REPORTED DEFECT, stated as a law: the planet-project popup's goto
    // puts the player in state 17, and from there the queued research popup
    // cannot be handed out; returning to the map (state 1) reopens the gate.
    CHECK(!au::eventPumpOpen(au::kScreenPlanet, true, false));
    CHECK(au::eventPumpOpen(au::kScreenMap, true, false));
}

// 2. ONE POPUP AT A TIME IS THE SAME GATE: the modal pump (the port's ability
//    dialog, whose vendor runner 0x5526c reaches the arming loop 0x5558c)
//    blocks the hand-out even on the map; an empty ring never opens it.
TEST(popupqueue_modal_and_empty_ring_hold_t631) {
    CHECK(!au::eventPumpOpen(au::kScreenMap, true, true));   // modal pump armed
    CHECK(!au::eventPumpOpen(au::kScreenMap, false, false)); // ring empty
    CHECK(!au::eventPumpOpen(au::kScreenMap, false, true));
    CHECK(au::eventPumpOpen(au::kScreenMap, true, false));   // the only open leg
}

// 3. RING CAP 32 (0x55a60 0x55a7f cmp edx,0x20 refuses to store).
TEST(popupqueue_ring_cap_32_t631) {
    CHECK(au::kEventRingCap == 32);
    // The vendor's own arithmetic: the post index is the write cursor hi word
    // (0x55a76 sar edx,16) and the reject test is == 0x20 BEFORE storing, so
    // indices 0..31 store and the 33rd post is dropped. Model it the same way.
    int stored = 0;
    for (int i = 0; i < 40; ++i)
        if (stored < au::kEventRingCap) ++stored;
    CHECK(stored == 32);
}

// 4. WIRING PINS (statement-anchored, the tESC-1/tRES2-1 discipline): the ui
//    loop must gate the notice modal on the CURRENT SCREEN through the law
//    helper, must re-evaluate it at every use site (so a click that navigates
//    mid-drain hides the notice in the same pass), and must apply the ring cap
//    at the drain.
TEST(popupqueue_wiring_t631) {
    const std::string u = slurp("rewrite/src/ui/ui.cpp");
    CHECK(!u.empty());
    // The gate is the law helper, called with the live screen and the modal
    // flag — NOT a bare emptiness test.
    CHECK(u.find("eventPumpOpen(screen, !noticeQueue.empty(),") !=
          std::string::npos);
    CHECK(u.find("abilityOpen);") != std::string::npos);
    // Re-evaluated at EVERY use site (a `const bool` snapshot is the defect).
    const std::string snapshot = "const bool noticeUp = !noticeQueue.empty();";
    CHECK(u.find(snapshot) == std::string::npos);
    int calls = 0;
    for (size_t pos = u.find("noticeUp()"); pos != std::string::npos;
         pos = u.find("noticeUp()", pos + 1))
        ++calls;
    CHECK(calls >= 4);  // 3 input legs + the paint
    // Ring cap applied at the drain that admits new notices.
    CHECK(u.find("size_t(ascend::ui::kEventRingCap)") != std::string::npos);
    // The law helper itself lives in the pure-layout header (unit-testable,
    // no SDL) and its gate term is the state id, not a screen-name string.
    const std::string h = slurp("rewrite/src/ui/layout.h");
    CHECK(h.find("stateId == 1") != std::string::npos);
    CHECK(h.find("kEventRingCap = 32") != std::string::npos);
}
