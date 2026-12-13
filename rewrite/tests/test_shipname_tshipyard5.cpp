// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-5 (D44 ship-builder series iteration 5) — THE DESIGN NAME and the
// slot CHARGE dword. Law docs/re/_wip_tSHIPYARD5.md F1..F6.
//
// THE DESIGN NAME (vendor [design+0x34]). MEASURED over 4141 banked saves
// (scripts/tSHIPYARD5_hullname.py): the field DEFAULTS TO THE HULL-CLASS NAME —
// 40,608 live rows carry "Small"/"Medium"/"Large"/"Enormous" verbatim while a
// 2,696-row bank carries player names (Adirondack, Excelsior B, Erebor,
// Escutcheon, Ipshitz, ...). The class names are DAT 0x78484 + hull*0x14,
// measured IDENTICAL in 4141/4141 saves (the static image at 0x78484 is CODE —
// 0x49370..0x493a8 builds the table at scenario load from pool indices
// 0x83..0x86 through 0x21a20, so only a save witness counts: t43 stale-DAT
// law). Redesign 0x49838..0x49867 re-copies that name into [rec+0x34]
// UNCONDITIONALLY (tSHIPYARD-3 F10) — past the player-name gate that build/
// init 0x49534 honours (byte3[rec+0x31] && owner == DAT_0007458e, ships.md
// S18) — so CHANGING THE HULL RENAMES THE DESIGN even over a player name, and
// a REFUSED redesign (0x497da new_cap < filled) returns before the copy and
// must leave the name alone.
//
// THE SLOT CHARGE DWORD (slot stride 7, bytes +3..+6). The upkeep walk
// FUN_0004a658 0x4a6b6..0x4a727 iterates the ring (`add ebx,7` at 0x4a6cf) and
// gates each occupied slot's power draw on `cmp dword [ebx+3], -1` (0x4a6f9,
// `jne` to the next slot) — so the dword is a READER input, not padding. The
// corpus says it is live state: 10,922 of 702,104 occupied slots hold -1 and
// it is GIZMO-SELECTIVE (cidx 0x0c 66.4% charged, 0x0f 6.2%, 0x09 0.4%, every
// other id 0.0%) — scripts/tSHIPYARD5_slotfields.py. The u16 at slot +1..+2 has
// ZERO readers across the 16-function design-record walk and is per-gizmo
// constant for 27 of 30 ids, so it stays unmodelled (cited-only patch law).
#include "formats/shipsave.h"
#include "game/campaign.h"
#include "harness.h"

#include <string>

namespace {
namespace ag = ascend::game;
using ascend::formats::ShipSave;
}  // namespace

ag::Campaign makeCampaignSized(unsigned seed, int aiCount, int starCount);

// THE HULL-CLASS NAME TABLE IS THE MEASURED DAT 0x78484 CONTENT, in class
// order 0..3 (scripts/tSHIPYARD5_hullname.py, one distinct value in 4141
// saves). A silent rename here would silently rename every default design.
TEST(hull_class_names_are_the_measured_table_tshipyard5) {
    CHECK(std::string(ag::kHullClassNames[0]) == "Small");
    CHECK(std::string(ag::kHullClassNames[1]) == "Medium");
    CHECK(std::string(ag::kHullClassNames[2]) == "Large");
    CHECK(std::string(ag::kHullClassNames[3]) == "Enormous");
    // A fresh record's name matches ITS hull class (the 0x49534 default law:
    // the name field is filled from the class-name table). hullClass defaults
    // to 3 (the tSYSSCR-9k witness ship), so the name defaults to Enormous.
    ag::ShipInTransit s;
    CHECK(s.hullClass == 3);
    CHECK(s.designName == "Enormous");
}

// REDESIGN RENAMES THE DESIGN (0x49838..0x49867, UNCONDITIONAL): a player
// name is OVERWRITTEN by the new class name on an accepted hull change, and
// the name survives a REFUSED one (0x497da returns before the copy).
TEST(redesign_renames_the_design_tshipyard5) {
    REQUIRE_DATA();  // makeCampaignSized loads vendor tables (tPUSH6 census)
    auto camp = makeCampaignSized(2, 1, 50);
    ag::ShipInTransit s;
    s.orbitStar = 0;
    s.hullClass = 1;              // cap 10
    s.designName = "Excelsior B";  // the corpus's player-name shape
    camp.setOrbitersForTest({s});
    CHECK(camp.orbiters()[0].designName == "Excelsior B");
    // Overfilled -> REFUSE (0x497da jl): cap 5 < filled 6.
    for (int i = 0; i < 6; ++i) CHECK(camp.placeDesignGizmo(0, i, 10 + i));
    CHECK(camp.orbiters()[0].designFilled == 6);
    CHECK(camp.setOrbiterHullClass(0, 0) == false);   // cap 5 < 6 refuse
    CHECK(camp.orbiters()[0].designName == "Excelsior B");  // name SURVIVES
    CHECK(camp.orbiters()[0].hullClass == 1);
    // Accepted change -> the class name replaces the player name (0x49838 is
    // UNCONDITIONAL: it bypasses the 0x49534 player-name gate).
    CHECK(camp.setOrbiterHullClass(0, 2));            // cap 15 >= 6 admitted
    CHECK(camp.orbiters()[0].hullClass == 2);
    CHECK(camp.orbiters()[0].designName == "Large");
    CHECK(camp.setOrbiterHullClass(0, 3));
    CHECK(camp.orbiters()[0].designName == "Enormous");
}

// THE SLOT CHARGE DWORD ROUND-TRIPS (tSHIPYARD-5 F2). Before this change
// serializeRecord wrote ONLY the cidx byte, so a parse->write cycle zeroed a
// value the vendor's own upkeep pass consumes (0x4a6f9 `cmp dword [ebx+3],-1`
// gates the module's power draw). The write side now carries it; the use-word
// at +1..+2 (0 readers measured) stays an untouched gap.
TEST(shipsave_slot_charge_roundtrips_tshipyard5) {
    std::vector<uint8_t> buf(ShipSave::kRecordStride, 0xa5);
    ShipSave::Record r;
    r.dead = false;
    r.hullKind = 3;
    r.ringCidx.assign(ShipSave::kRingSlots, 0xFF);
    r.ringCidx[0] = 0x0c;   // the corpus's mostly-charged module id
    r.ringCidx[1] = 0x47;   // the corpus's never-charged module id
    r.ringCharge.assign(ShipSave::kRingSlots, 0u);
    r.ringCharge[0] = 0xffffffffu;  // charged (the measured live value)
    ShipSave::serializeRecord(r, buf.data());
    auto rd32 = [&](size_t o) {
        return uint32_t(buf[o]) | (uint32_t(buf[o + 1]) << 8) |
               (uint32_t(buf[o + 2]) << 16) | (uint32_t(buf[o + 3]) << 24);
    };
    CHECK(buf[0xab] == 0x0c && buf[0xab + 7] == 0x47);
    // Slot 0's charge survives the round trip; slot 1's zero charge too.
    CHECK(rd32(0xab + 3) == 0xffffffffu);
    CHECK(rd32(0xab + 7 + 3) == 0u);
    // The use-word (+1..+2) is NOT written: 0 readers in the design-record
    // family, per-gizmo constant in the corpus (tSHIPYARD5_slotfields.py).
    CHECK(buf[0xab + 1] == 0xa5 && buf[0xab + 2] == 0xa5);
    CHECK(buf[0xab + 8] == 0xa5 && buf[0xab + 9] == 0xa5);
    // STRIDE IS 7, not 9 (tSHIPYARD-5 F1/F7: the corpus satisfies
    // filled == count(byte0 != 0xff over slots 0..cap INCLUSIVE) on
    // 70810/70810 rows at stride 7 — the EXCLUSIVE form fails on 230 rows,
    // which is the phantom-slot law, see the test below — and the writers
    // compute 7*idx via `lea edx,[ebx*8]; sub edx,ebx` at
    // 0x496a3/0x496c3/0x496e7).
    // Slot 2 was never assigned: its cidx byte is 0xff, its use-word +1..+2
    // stayed patterned, and its (zero) charge dword now overwrites +3..+6 —
    // so the slot-base dword reads {ff, a5, a5, 0}, NOT the untouched
    // {ff, a5, a5, a5}. That difference IS the change: the charge is stored.
    CHECK(rd32(0xab + 14) == 0x00a5a5ffu);
    // Slot 24 (the last of the 25) must not run past the cap field at +0x15a:
    // 0xab + 7*24 + 4 == 0x15a exactly (25*7 == 175 == 0xaf).
    r.ringCharge[24] = 0x12345678u;
    ShipSave::serializeRecord(r, buf.data());
    CHECK(rd32(0xab + 7 * 24 + 3) == 0x12345678u);
    CHECK(0xab + 7 * ShipSave::kRingSlots == 0x15a);
}

// THE PHANTOM SLOT IS LIVE STATE (tSHIPYARD-5 F7, the correction to F1's
// wording). `filled` counts occupied slots over indices 0..cap INCLUSIVE:
// scripts/tSHIPYARD5b_phantomslot.py (RC=0, 70,810 owned rows across 4141
// banked saves) finds the EXCLUSIVE form filled == count(0..cap-1) FAILS on
// 230 rows while the INCLUSIVE form holds on 70,810/70,810. All 230 are
// cap=10 / filled=11 with gizmo 43 at slot index == cap and NOTHING beyond it
// (the past-cap census is empty on every row) — 6 banks only (t261-drive 100,
// t288-probe-rel 65, tTITLE-w 55, t260-loadstate 5, t288-probe-dbg 5), 214
// banks zero. That is exactly what the vendor's PLACE writer admits: 0x4969b
// is a SIGNED `jg` on `cell > [design+0x15a]`, so cell == cap passes
// (tSHIPYARD-3 F2); the corpus shows the vendor's own saves carry such ships,
// so cap is an inclusive max INDEX, not a count. The grid pick can never
// produce it (the Medium mask popcount is 10, so ordinals are 0..9), so its
// producer is a non-UI path — named seam, NOT ported, only preserved.
TEST(shipsave_phantom_slot_survives_roundtrip_tshipyard5) {
    std::vector<uint8_t> buf(ShipSave::kRecordStride, 0xa5);
    ShipSave::Record r;
    r.dead = false;
    r.hullKind = 1;  // Medium, the hull class of all 230 witness rows
    r.invCap = 10;   // the witness cap
    r.ringCidx.assign(ShipSave::kRingSlots, 0xFF);
    r.ringCharge.assign(ShipSave::kRingSlots, 0u);
    // The witness row t261-drive/save/41.sav ship rows 2/4/11/12/15: 11
    // occupied slots on a cap-10 hull, the 11th at index == cap holding 43.
    static const uint8_t kWitness[11] = {29, 29, 17, 43, 6, 71, 71, 73, 36, 73,
                                         43};
    for (int i = 0; i < 11; ++i) r.ringCidx[size_t(i)] = kWitness[i];
    ShipSave::serializeRecord(r, buf.data());
    // The phantom slot byte survives a serialize pass at 0xab + 7*10.
    CHECK(buf[0xab + 7 * 10] == 43);
    CHECK(buf[0xab + 7 * 9] == 73);
    // ...and round-trips back through the FULL-WINDOW parser without being
    // clipped to cap (parseShipRecords reads all kArraySlots records, so the
    // record is written at the array base of a full-size window).
    // parseShipRecords memsets the window at base + kDataSeg + kShipArrayX
    // (the ship-array X address), so the record must be laid down THERE.
    const size_t arr = size_t(ShipSave::kDataSeg) + ShipSave::kShipArrayX;
    std::vector<uint8_t> win(arr + size_t(ShipSave::kArraySlots) *
                                 ShipSave::kRecordStride,
                             0);
    ShipSave::serializeRecord(r, win.data() + arr);
    std::vector<ShipSave::Record> recs;
    std::string err;
    CHECK(ShipSave::parseShipRecords(win, 0, &recs, &err));
    CHECK(recs.size() == ShipSave::kArraySlots);
    CHECK(recs[0].ringCidx.size() == ShipSave::kRingSlots);
    CHECK(recs[0].ringCidx[10] == 43);
    CHECK(recs[0].ringCidx[9] == 73);
    CHECK(recs[0].invCap == 10);  // cap is NOT overwritten by slot 10's bytes
    // The cap dword starts exactly where slot 24's charge dword ENDS, so the
    // phantom slot at index==cap(10) is far from it — but a cap-25 hull's
    // phantom slot WOULD land on it: the guard is the 25-slot array bound,
    // and the corpus shows no save ever did that (past-cap census empty).
    CHECK(0xab + 7 * ShipSave::kRingSlots == 0x15a);
}
