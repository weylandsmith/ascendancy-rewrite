// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-3 (D44 ship-builder "no way to place modules on the ship") —
// THE HULL GRID: pick, place, remove, redesign. Vendor law
// docs/re/_wip_tSHIPYARD3.md F2/F3/F4/F6/F7/F10, all read from the
// SHIPDESSCREEN handler 0x4dd50 + the writers 0x49698/0x496e4/0x497a8 with
// the recursive-descent disassembler (scripts/tSHIPYARD2_disasm.py):
//   THE LATTICE (pick 0x4d748 + repaint 0x4e6f8, cross-checked 55/55 by
//   scripts/tSHIPYARD3_picklaw.py): 14 rows, LEFT {0,0,1,2,3,4,5,5,4,3,2,1,
//   2,3} / WIDTH {2,3,3,3,3,3,3,4,5,5,5,5,3,1} (obj1 intra 0x684c/0x685c,
//   identical in RAM in 4141/4141 saves), silhouette MASK[class+4*row] at
//   obj1 BSS 0x764cc with popcounts {5,10,15,25} == the ships.md S18 cap law.
//   Cell centre: SCREEN X = 0x193 + 36*(L+c-row), SCREEN Y = 0xa6 +
//   18*(L+c+row); the ordinal is the row-major count over VALID cells seeded
//   -1 (0x4d83a..0x4d8bf).
//   PLACE 0x49698: refuse iff ordinal > cap (idx==cap ADMITTED — the phantom
//   slot), refuse iff the SAME id already in that slot, filled++ only when
//   the slot was 0xff. REMOVE 0x496e4: clear to 0xff, filled-- iff non-empty.
//   REDESIGN 0x497a8: refuse iff new cap < filled, else STABLE COMPACTION of
//   occupied slots to 0..filled-1 preserving order.
//   RAIL GATE 0x4dcb4: the rail lists category rows whose resReq is 0xff OR
//   an OWNED restree row (the OQ-013 byte+3 owner bit).
#include "ui/shipdesign.h"
#include "game/campaign.h"
#include "harness.h"

#include <vector>

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
}  // namespace

// Shared fixture (test_campaign.cpp): a real campaign with the shipped data
// tables loaded; the tests here only touch orbiters_ via setOrbitersForTest.
ag::Campaign makeCampaignSized(unsigned seed, int aiCount, int starCount);

// THE PICK IS THE PAINT'S INVERSE ON EVERY VALID CELL OF EVERY HULL (5+10+15
// +25 = 55 cells): the cell centre feeds the pick and must return that
// cell's row-major ordinal. Mirrors scripts/tSHIPYARD3_picklaw.py.
TEST(hullgrid_pick_is_the_paint_inverse_tshipyard3) {
    int total = 0;
    for (int hc = 0; hc < 4; ++hc) {
        int ordinal = 0;
        for (int row = 0; row < au::kHullGridRows; ++row)
            for (int bit = 0; bit < au::kHullGridWidth[row]; ++bit) {
                if (((au::kHullGridMask[hc][row] >> bit) & 1) == 0) continue;
                const au::Pt c = au::hullGridCellCentre(hc, row, bit);
                int pr = -1, pb = -1;
                const int got = au::hullGridPick(hc, c.x, c.y, &pr, &pb);
                CHECK(got == ordinal);
                CHECK(pr == row && pb == bit);
                ++ordinal;
                ++total;
            }
        CHECK(ordinal == (hc == 3 ? 25 : 5 * (hc + 1)));  // cap law {5,10,15,25}
    }
    CHECK(total == 55);
}

// OFF-GRID POINTS RETURN -1: above the lattice (u<=0 leg 0x4d767), and the
// mask holes (envelope cells the silhouette clears — e.g. Small hull row 1
// has WIDTH 3 but mask 0x00: no valid cell in that row at all).
TEST(hullgrid_pick_rejects_offgrid_tshipyard3) {
    CHECK(au::hullGridPick(0, 0x193, 0x94) == -1);   // u <= 0 (0x4d767)
    CHECK(au::hullGridPick(0, 43, 454) >= 0);        // row 13 cell (Small)
    CHECK(au::hullGridPick(3, 43, 454) >= 0);        // same cell, Enormous
    // A mask hole: class 0 row 1 (mask byte 0x00, WIDTH 3): every point on
    // that row's cells must reject.
    for (int bit = 0; bit < au::kHullGridWidth[1]; ++bit) {
        const au::Pt c = au::hullGridCellCentre(0, 1, bit);
        CHECK(au::hullGridPick(0, c.x, c.y) == -1);
    }
}

// PLACE 0x49698 LAWS on the campaign record: idx==cap ADMITTED (0x4969b is a
// `jg` — the phantom slot ships.md S18 measured live), idx>cap refused; the
// SAME id in the SAME slot refused (0x496b4), the same id in ANOTHER slot
// legal (live saves carry duplicate gizmo ids across slots); filled counts
// NON-EMPTY slots and moves only on empty->occupied / occupied->empty.
TEST(hullgrid_place_laws_tshipyard3) {
    REQUIRE_DATA();  // makeCampaignSized loads vendor tables (tPUSH6 census)
    auto camp = makeCampaignSized(2, 1, 50);
    ag::ShipInTransit s;
    s.orbitStar = 0;
    s.hullClass = 0;  // cap 5
    camp.setOrbitersForTest({s});
    CHECK(camp.placeDesignGizmo(0, 0, 7));        // empty slot fills
    CHECK(camp.orbiters()[0].designFilled == 1);
    CHECK(camp.placeDesignGizmo(0, 0, 7) == false);  // same id same slot 0x496b4
    CHECK(camp.placeDesignGizmo(0, 0, 8));        // overwrite OTHER id: legal
    CHECK(camp.orbiters()[0].designFilled == 1);  // was non-empty: no ++
    CHECK(camp.placeDesignGizmo(0, 1, 7));        // duplicate id OTHER slot OK
    CHECK(camp.orbiters()[0].designFilled == 2);
    CHECK(camp.placeDesignGizmo(0, 4, 9));        // idx 4 == cap-1 legal
    CHECK(camp.placeDesignGizmo(0, 5, 9));        // idx == cap ADMITTED (0x4969b jg)
    CHECK(camp.placeDesignGizmo(0, 6, 9) == false);  // idx > cap refused
    CHECK(camp.removeDesignGizmo(0, 5));
    CHECK(camp.orbiters()[0].designFilled == 3);
    CHECK(camp.removeDesignGizmo(0, 5) == false);  // empty slot: no-op, no --
    CHECK(camp.orbiters()[0].designFilled == 3);
}

// REDESIGN 0x497a8: the refuse test is `new_cap < filled` (0x497da `jl`) —
// EQUAL ADMITS. A legal change COMPACTS occupied slots to 0..filled-1 in
// placement order (0x497ec..0x4981f remove-then-place sweep); a shrink below
// filled REFUSES and leaves the record untouched.
TEST(hullgrid_redesign_compacts_tshipyard3) {
    REQUIRE_DATA();  // makeCampaignSized loads vendor tables (tPUSH6 census)
    auto camp = makeCampaignSized(2, 1, 50);
    ag::ShipInTransit s;
    s.orbitStar = 0;
    s.hullClass = 2;  // cap 15
    camp.setOrbitersForTest({s});
    CHECK(camp.placeDesignGizmo(0, 3, 10));
    CHECK(camp.placeDesignGizmo(0, 9, 11));
    CHECK(camp.placeDesignGizmo(0, 14, 12));
    CHECK(camp.setOrbiterHullClass(0, 0));  // cap 5 >= filled 3: admitted
    const auto& o = camp.orbiters()[0];
    CHECK(o.hullClass == 0);
    CHECK(o.designSlots[0] == 10 && o.designSlots[1] == 11 &&
          o.designSlots[2] == 12);  // order-preserving compaction 0x497ec
    CHECK(o.designSlots[3] == 0xff && o.designSlots[4] == 0xff);
    CHECK(o.designFilled == 3);
    // Overwrites of a DIFFERENT id are legal (0x496b4 refuses only the SAME
    // id) and do not move `filled` (0x496b8 increments on empty slots only).
    CHECK(camp.placeDesignGizmo(0, 0, 15));  // slot 0 held 10 -> 15
    CHECK(camp.orbiters()[0].designSlots[0] == 15);
    CHECK(camp.orbiters()[0].designFilled == 3);
    // Fill to 6 (one over the Small cap), then shrink to class 0: cap 5 <
    // filled 6 -> REFUSE (0x497da `jl`), record untouched.
    CHECK(camp.placeDesignGizmo(0, 3, 13));
    CHECK(camp.placeDesignGizmo(0, 4, 14));
    CHECK(camp.placeDesignGizmo(0, 5, 16));
    CHECK(camp.orbiters()[0].designFilled == 6);
    CHECK(camp.setOrbiterHullClass(0, 0) == false);   // cap 5 < 6 refuse
    CHECK(camp.orbiters()[0].hullClass == 0);         // class unchanged (the
    // FIRST shrink above already moved 2->0; the refuse must not touch it)
    CHECK(camp.setOrbiterHullClass(0, 1));            // cap 10 >= 6: admitted
    const auto& o2 = camp.orbiters()[0];
    CHECK(o2.hullClass == 1);
    // Order-preserving compaction: occupied slots after the sweep are
    // 15,11,12,13,14,16 at indices 0..5 (placement order of the survivors).
    std::vector<int> occ;
    for (int i = 0; i < 25; ++i)
        if (o2.designSlots[size_t(i)] != 0xff)
            occ.push_back(o2.designSlots[size_t(i)]);
    CHECK(occ.size() == 6 && occ[0] == 15 && occ[1] == 11 && occ[2] == 12 &&
          occ[3] == 13 && occ[4] == 14 && occ[5] == 16);
    CHECK(o2.designFilled == 6);
}

// THE RAIL GATE (0x4dcb4 via shipDesignRailRows): a gizmo is listed iff its
// resReq is 255 (no-tech) OR the player owns that restree row. Placement
// itself has NO gate — availability is enforced at the rail only.
TEST(hullgrid_rail_gate_tshipyard3) {
    std::vector<ag::Gizmo> gz(3);
    gz[0].cat = ag::GizmoCat::Generator;
    gz[0].resReq = 255;  // ungated
    gz[1].cat = ag::GizmoCat::Generator;
    gz[1].resReq = 7;  // gated on row 7
    gz[2].cat = ag::GizmoCat::Weapon;
    gz[2].resReq = 255;  // wrong category
    std::vector<bool> owned(66, false);
    auto rows = au::shipDesignRailRows(gz, 55 /*ENERGY*/, owned);
    CHECK(rows.size() == 1 && rows[0] == 0);  // gated row hidden
    owned[7] = true;
    rows = au::shipDesignRailRows(gz, 55, owned);
    CHECK(rows.size() == 2 && rows[1] == 1);  // owned -> listed, file order
    CHECK(au::shipDesignRailRows(gz, 50 /*HULL*/, owned).empty());
}
