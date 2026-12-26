// SPDX-License-Identifier: GPL-3.0-or-later

// tP10-SHIPCMD-L2 ship-context pane law pins (USER LAW D48 item L2:
// "selecting a ship shows its systems, weapon systems selectable there").
// Law source: docs/re/_wip_tP10SHIPL2_F2.md F2..F7 — runtime-byte decodes
// (save 49.sav, instrument scripts/tP10SHIPL2_decode.py) of the vendor
// BatControlWnd msg handler fn 0x156d4, the mode-2 list arm 0x168c6, and the
// row painter fn 0x15218. THE TRIGGER CHAIN IS MEASURED END TO END:
//   TRIGGER   msg 0x1c01 row click -> arm 0x15ebf -> 0x15f2e kind:=3 +
//             0x15f35 [win+0xb9]:=2 (SHIP detail); tab buttons W/S/Z/I
//             (windows.txt SENDMESSAGE 810/811/812/813) -> 0x16286/0x15926/
//             0x1594c/0x15972 store the [win+0xba] filter 0/1/4/5.
//   PREDICATE include law 0x16a32..0x16a6d + the row-click flag gates
//             0x1603e (PASSIVE not selectable) / 0x16058 (TOGGLEABLE toggles).
//   RESOLVER  list rebuild 0x16754 -> arm 0x168c6 (gizmo ring rec+0xab
//             stride 7 filtered by +0xba); selection store [win+0xb0/b1]
//             0x16076; target-request arm [ship+0x62]=1 kind 5 at
//             0x16094..0x1611b (the L6 precondition).
#include "ui/sysview.h"
#include "game/economy.h"

#include <string>
#include <vector>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
const std::string kA00 =
    std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/";

using ascend::ui::SysGizFilter;

// The MEASURED category histogram of the 76 design records in RAM at
// DS 0x7650c stride 0x6a (scripts/tP10SHIPL2_census.py gizmo, save 49.sav):
// byte[+0x32] {0:10, 1:6, 2:5, 3:6, 4:5, 5:44}; byte[+0x33] bit 0x80 set for
// ALL of cat 2/3/4 and 7 of the 44 cat-5 items (23 passive total).
const int kVendorCatCount[6] = {10, 6, 5, 6, 5, 44};
}  // namespace

// The port's gizmo table (gizmos.txt via loadGizmos) must reproduce the
// vendor RAM category census — the include law filters on this byte.
TEST(shipctx_categories_match_vendor_ram_census) {
    REQUIRE_DATA();
    std::string err;
    const auto gz = ascend::game::loadGizmos(kA00 + "gizmos.txt", err);
    CHECK(gz.size() == 76);
    if (gz.size() != 76) return;
    int cats[6] = {0, 0, 0, 0, 0, 0};
    int passive = 0;
    for (const auto& g : gz) {
        cats[int(g.cat)]++;
        if (g.flags & 0x80) passive++;
    }
    for (int c = 0; c < 6; c++) CHECK(cats[c] == kVendorCatCount[c]);
    CHECK(passive == 23);  // 5 drives + 6 scanners + 5 generators + 7 cat-5
}

// THE INCLUDE LAW CLOSURE (0x16a32..0x16a6d + help.txt batlw/batls/batelse/
// batspec): the four tabs partition all 76 gizmos EXACTLY ONCE —
// 10 weapons + 6 shields + 23 passive + 37 specials = 76. Any overlap or
// orphan means the include predicate is wrong.
TEST(shipctx_four_tabs_partition_all_76) {
    REQUIRE_DATA();
    std::string err;
    const auto gz = ascend::game::loadGizmos(kA00 + "gizmos.txt", err);
    if (gz.size() != 76) return;
    int counts[4] = {0, 0, 0, 0};
    const SysGizFilter filters[4] = {SysGizFilter::kWeapons,
                                     SysGizFilter::kShields,
                                     SysGizFilter::kPassive,
                                     SysGizFilter::kSpecials};
    for (const auto& g : gz) {
        int hits = 0;
        for (int f = 0; f < 4; f++) {
            if (ascend::ui::sysShipPaneIncludes(int(g.cat), g.flags,
                                                filters[f])) {
                counts[f]++;
                hits++;
            }
        }
        CHECK(hits == 1);  // exactly one tab admits every gizmo
    }
    CHECK(counts[0] == 10);  // W: the ten weapons
    CHECK(counts[1] == 6);   // S: the six shields
    CHECK(counts[2] == 23);  // I: every PASSIVE item (0x80), any category
    CHECK(counts[3] == 37);  // Z: the specials with bit 0x80 CLEAR
}

// The W/S/Z/I -> filter map is the measured msg-dispatch mapping
// (810->0, 811->1, 812->4, 813->5); the non-tab buttons map to none.
TEST(shipctx_tab_button_message_map) {
    CHECK(ascend::ui::sysGizFilterForCtl(810) == 0);  // W -> Weapons
    CHECK(ascend::ui::sysGizFilterForCtl(811) == 1);  // S -> Shields
    CHECK(ascend::ui::sysGizFilterForCtl(812) == 4);  // I -> Additional
    CHECK(ascend::ui::sysGizFilterForCtl(813) == 5);  // Z -> Special
    CHECK(ascend::ui::sysGizFilterForCtl(804) == -1);  // My^Items (mode 1)
    CHECK(ascend::ui::sysGizFilterForCtl(805) == -1);  // Other^Items (mode 4)
}

// THE ROW MODE LAW (0x1697d..0x169e7, sequential stores — the 500/600/700
// stores OVERWRITE the grey stores, so grey survives only for non-passive
// cat {0,1,3,5} items).
TEST(shipctx_row_mode_law) {
    // Normal weapon row: mode 0 (the only mode the 0x15250 selection bar
    // paints).
    CHECK(ascend::ui::sysShipRowMode(0, 0x0f, 0, 0, 0, 3) == 0);
    // Depleted: per-day budget != 0 and charges == 0 -> 2 ("(depleted)").
    CHECK(ascend::ui::sysShipRowMode(0, 0x0f, 1, 0, 5, 3) == 2);
    // Under-powered: power-cost > ship power -> 3 ("(insufficient power)").
    CHECK(ascend::ui::sysShipRowMode(0, 0x0f, 0, 0, -1, 3) == 3);
    // Depleted BEATS under-powered (0x1698e jumps over the power test).
    CHECK(ascend::ui::sysShipRowMode(0, 0x0f, 1, 0, -1, 3) == 2);
    // TOGGLEABLE (bit 0x20) rows skip BOTH grey tests (0x16988 jne 0x169b0).
    CHECK(ascend::ui::sysShipRowMode(1, 0x20, 1, 0, -1, 10) == 0);
    // PASSIVE -> 500+cidx; drives (cat 2) overwrite to 600+cidx; generators
    // (cat 4) overwrite to 700+cidx (sequential stores).
    CHECK(ascend::ui::sysShipRowMode(5, 0x80, 0, 0, 0, 71) == 571);
    CHECK(ascend::ui::sysShipRowMode(2, 0x80, 0, 0, 0, 12) == 612);
    CHECK(ascend::ui::sysShipRowMode(4, 0x80, 0, 0, 0, 66) == 766);
    // A passive item that ALSO reads grey still takes 500+ (overwrite order,
    // 0x169b0 re-stores ebx after the grey store at 0x16998).
    CHECK(ascend::ui::sysShipRowMode(5, 0x80, 1, 0, 0, 71) == 571);
}

// THE ROW-CLICK LAW (msg 0x1c01 mode-2 arm 0x15fed): PASSIVE rows ret -1
// (0x1603e, not selectable); TOGGLEABLE rows toggle (0x16058 -> 0x49e78);
// everything else selects, and NOTARGET-clear rows ALSO arm the
// awaiting-target block (0x16094..0x1611b, the L6 precondition).
TEST(shipctx_row_click_law) {
    using ascend::ui::SysShipRowClick;
    CHECK(ascend::ui::sysShipRowClickOf(0x80) == SysShipRowClick::kIgnored);
    // PASSIVE wins over TOGGLEABLE (0x1603e is tested FIRST).
    CHECK(ascend::ui::sysShipRowClickOf(0xa0) == SysShipRowClick::kIgnored);
    CHECK(ascend::ui::sysShipRowClickOf(0x20) == SysShipRowClick::kToggle);
    CHECK(ascend::ui::sysShipRowClickOf(0x40) == SysShipRowClick::kSelect);
    // Weapons (TARGETSHIP 0x01, NOTARGET clear) select AND arm.
    CHECK(ascend::ui::sysShipRowClickOf(0x0f) ==
          SysShipRowClick::kSelectArmed);
    CHECK(ascend::ui::sysShipRowClickOf(0x00) ==
          SysShipRowClick::kSelectArmed);
}

// The row list walks the ring in SLOT ORDER skipping 0xff empties (0x16919
// ..0x16a2d: stride 7 forward, `cmp byte,0xff; je skip`).
TEST(shipctx_row_list_slot_order_and_skip) {
    REQUIRE_DATA();
    std::string err;
    const auto gz = ascend::game::loadGizmos(kA00 + "gizmos.txt", err);
    if (gz.size() != 76) return;
    int catOf[76], flgOf[76];
    for (int i = 0; i < 76; i++) {
        catOf[i] = int(gz[size_t(i)].cat);
        flgOf[i] = gz[size_t(i)].flags;
    }
    std::array<uint8_t, 25> slots{};
    slots.fill(0xff);
    // A weapon, a shield, a passive item, a special, in slot order with a
    // gap: the W filter must show ONLY the weapon, in slot order.
    slots[3] = 0;    // Mass Barrage Gun (cat 0, weapon)
    slots[1] = 10;   // first shield (cat 1)
    slots[7] = 16;   // a drive (cat 2, passive)
    slots[2] = 40;   // some special (cat 5, non-passive assumed below)
    const auto w = ascend::ui::sysShipPaneRows(
        slots, SysGizFilter::kWeapons, catOf, flgOf);
    CHECK(w.size() == (catOf[0] == 0 ? 1u : 0u));
    if (!w.empty()) CHECK(w[0] == 0);
    const auto s = ascend::ui::sysShipPaneRows(
        slots, SysGizFilter::kShields, catOf, flgOf);
    CHECK(s.size() == (catOf[10] == 1 ? 1u : 0u));
    if (!s.empty()) CHECK(s[0] == 10);
    const auto p = ascend::ui::sysShipPaneRows(
        slots, SysGizFilter::kPassive, catOf, flgOf);
    CHECK(p.size() == ((flgOf[16] & 0x80) ? 1u : 0u));
    if (!p.empty()) CHECK(p[0] == 16);
    // Slot order: the list follows SLOT order (slot 1 shield before slot 3
    // weapon is irrelevant per-filter, but a two-weapon loadout keeps slot
    // order).
    slots[9] = 4;  // a second weapon if cat 4? guard by cat
    if (catOf[4] == 0) {
        const auto w2 = ascend::ui::sysShipPaneRows(
            slots, SysGizFilter::kWeapons, catOf, flgOf);
        CHECK(w2.size() == 2u);
        CHECK(w2.size() == 2u && w2[0] == 0);  // slot 3 first
        CHECK(w2.size() == 2u && w2[1] == 4);  // slot 9 second: SLOT order
    }
}
