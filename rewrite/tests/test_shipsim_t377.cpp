// SPDX-License-Identifier: GPL-3.0-or-later

// t377R MAGNETRON USE-SITE pins — ShipSim::useMagnetron, the dispatcher-
// entry composition of the orderType-2 handler (FUN_0004ca50) magnetron leg
// (case tree 0x4cd0d..0x4cd43). Evidence: docs/re/_wip_t377.md S2 (C1..C8
// verbatim static + three corrections) / S3 (landing contract); witness M1
// docs/re/ships.md S64 (s28 INSTANT jump, POWER 90->80 = gizmos.txt row 60
// 'Power 10' EXACT, ring slot REMOVED same event). Laws pinned:
//   C7 prologue DEC BEFORE the handler, mode-1-only, ungated by handler-side
//     gates (gate-fail still consumes);
//   C1 range gate is MAX-RANGE: PASS iff dist <= Range<<5, EQUAL passes,
//     Range==0 skips the maths entirely (tT377-MAGNETRON-POLARITY F1/F2,
//     docs/re/_wip_tT377POLARITY.md — the earlier "too-close rejected" reading
//     of 0x4cb93 is REFUTED by re-dumped bytes + executed x87; the fail leg
//     0x4cb95 stores ebx AFTER `xor ebx,ebx` at 0x4cb01, so it writes FALSE).
//     The distance is to the handler's AIM triple [ship+0x78] (stored 0x4caed
//     from the lane record), NOT to the placement star — witness M1 measures
//     257.2 to the mouth vs ~4571 to the star, so the fixtures below keep the
//     aim and the star SEPARATE (see magAim()).
//   C2 commit tests bit0 ONLY (TARGETLANE is a return flag);
//   C3 charge min(power,cost) at entry;
//   C4 single-use via clearSlot; mode-0 probe lands nothing.
// NO vendor coordinates are pinned (S64 neg-(a): which star is unreconciled)
// — the placement pin asserts the FORM (star triple + (0,-200,0) + two LCG
// draws %200, snapped to the 32-grid) computed from the sim's own seed.
// NO OQ row closes on these facts (user-gated; OQ-019 residue).
#include "game/shipsim.h"
#include "harness.h"

#include <cmath>
#include <utility>
#include <vector>

namespace as = ascend::game;

namespace {

// gizmos.txt row 60 Lane Magnetron as MEASURED in loaded RAM
// (scripts/r377_design_rows.py, t377: cat=5 flags=0x0002(TARGETLANE)
// power=10 range=50 level=0 numUses=1).
as::SimDesign magnetronRow(int32_t uses = 1) {
    as::SimDesign d;
    d.cat = 5; d.power = 10; d.range = 50; d.numUses = uses;
    d.targetLane = true;
    return d;
}
std::vector<as::SimDesign> mkMagDesigns(int32_t uses = 1) {
    std::vector<as::SimDesign> t(0x4a);
    t[0x3c] = magnetronRow(uses);
    return t;
}
// M1-class ship: s28 Guandagnini Vernunft, power 90, InSystem, magnetron in
// ring slot 14 (M1's slot), invCap 16.
as::Ship mkMagShip(int id, uint16_t use = 1) {
    as::Ship s;
    s.id = id; s.owner = 0; s.kind = as::OrderKind::InSystem;
    s.pos[0] = -1184; s.pos[1] = 1344; s.pos[2] = -1184;   // M1 start
    s.power = 90; s.powerMax = 90;
    s.invCap = 16; s.invFilled = 1;
    s.inv[14].cidx = 0x3c; s.inv[14].use = use;
    s.activeSlot = 14;
    return s;
}
// The placement star for the pins: M1's landing-form star (y = -1560 so
// star.y + (-200) = -1760, M1's landing y — form corroboration only; the pins
// compute the expected landing from the LCG and never assert M1's x/z). NOTE
// this star is ~4571 from M1's ship, i.e. OUTSIDE the 1600 range budget: the
// gate does not measure to it (see setMagAim below) — the handler measures to the
// aim triple it stored at [ship+0x78] and only the PLACEMENT uses the star.
as::SimStar farStar(int id) {
    as::SimStar st;
    st.id = id; st.pos[0] = 1280; st.pos[1] = -1560; st.pos[2] = 1344;
    return st;
}
// THE AIM TRIPLE the range gate measures (tT377-MAGNETRON-POLARITY F1/F5):
// the handler measures [ship+0x9e] -> the aim it stored at [ship+0x78]
// (0x4caed), which for a lane target is the lane MOUTH stub, NOT the
// placement star. Witness M1 (docs/re/ships.md S64 + _wip_tP10SHIPL6TARGETS
// F17): ship (-1184,1344,-1184), lane 57 [lane+8] mouth (-1200.0,1557.4,
// -1326.8) -> gate distance 257.27 <= 50<<5 = 1600 PASS, while the star it
// lands at is ~4571 away. The sim has no lane record on ShipSim, so
// Ship::targetPos stands in for the aim triple; the placement star stays
// farStar(). Keeping them SEPARATE is what makes the max-range gate testable
// at all — with targetPos := star (4571) the corrected gate refuses, which is
// how the inverted predicate survived these pins.
constexpr float kMagAimX = -1200.0f, kMagAimY = 1557.4f, kMagAimZ = -1326.8f;
// The FAR mouth of the same lane, [lane+14] = -[lane+8] (F17 census 58/58):
// distance 4517.2 > 1600 -> the measured BEYOND-RANGE witness.
constexpr float kMagAimFarX = 1200.0f, kMagAimFarY = -1557.4f,
                kMagAimFarZ = 1326.8f;
void setMagAim(as::Ship* s) {
    s->targetPos[0] = kMagAimX; s->targetPos[1] = kMagAimY;
    s->targetPos[2] = kMagAimZ;
}
float snapRef(float v) {
    const float a = v < 0 ? -v : v;
    const float r = std::round(a / 32.0f) * 32.0f;
    return v < 0 ? -r : r;
}

}  // namespace

TEST(shipsim_magnetron_commit_burn_exact_t377) {
    // M1: mode-1 commit on the active magnetron slot burns EXACTLY
    // min(design power, power) = 10 (90 -> 80), sets flags bit0 (affordable
    // && rangeOK) + bit1 (TARGETLANE return flag), kind byte stays 4.
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns());
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.ranHandler);
    CHECK(rep.committed);
    CHECK(rep.cost == 10);
    CHECK(s->power == 80);                    // 90 -> 80 = 'Power 10' EXACT
    CHECK((rep.flags & 1) != 0);              // C2 bit0 commit condition
    CHECK((rep.flags & 2) != 0);              // TARGETLANE flag in the word
    CHECK(s->kind == as::OrderKind::InSystem);
    CHECK(rep.placed);
}

TEST(shipsim_magnetron_slot_consumed_once_t377) {
    // C4 + M1: the ring slot is REMOVED in the same event (single-use).
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns());
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.placed);
    CHECK(s->inv[14].cidx == 0xff);           // slot GONE same event
    CHECK(s->invFilled == 0);                 // filled dec (0x496f7)
}

TEST(shipsim_magnetron_placement_form_t377) {
    // FUN_00021f58 FORM (never vendor coordinates — S64 neg-(a)): pos :=
    // star triple + (0,-200,0) + TWO draws %200 on x/z, quantizer-snapped on
    // ALL THREE axes (M1 landing on the 32-grid). Expected value computed
    // from the sim's own isolated LCG stream (seed 1, first two draws).
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns());
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    as::Lcg l; l.state = 1;
    const int jx = l.next();
    const int jz = l.next();
    const float ex = snapRef(1280.0f + static_cast<float>(jx % 200));
    const float ey = snapRef(-1560.0f - 200.0f);
    const float ez = snapRef(1344.0f + static_cast<float>(jz % 200));
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.placed);
    CHECK(s->pos[0] == ex);
    CHECK(s->pos[1] == ey);
    CHECK(s->pos[2] == ez);
    CHECK(std::fmod(s->pos[0], 32.0f) == 0.0f);   // quantizer g=32 at rest
    CHECK(std::fmod(s->pos[1], 32.0f) == 0.0f);
    CHECK(std::fmod(s->pos[2], 32.0f) == 0.0f);
    CHECK(sim.totalRngDraws() == 2);              // exactly two draws
}

TEST(shipsim_magnetron_no_second_use_t377) {
    // numUses 1: after the commit the slot is 0xff, so a repeat call runs
    // NOTHING (no DEC, no charge, no placement) — digest identical.
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns());
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto r1 = sim.useMagnetron(28, 1);
    CHECK(r1.committed);
    const uint64_t d1 = sim.digest();
    const int32_t p1 = s->power;
    auto r2 = sim.useMagnetron(28, 1);
    CHECK(!r2.ranHandler);                   // 0xff active slot: refused
    CHECK(!r2.committed);
    CHECK(s->power == p1);
    CHECK(sim.digest() == d1);
}

TEST(shipsim_magnetron_zero_carried_t377) {
    // A ship that carries no magnetron never fires the seam: activeSlot -1
    // (never selected; the vendor entry derefs [+0x63] — named divergence)
    // and an empty 0xff active slot both refuse with ZERO state change.
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns());
    sim.addStar(farStar(0));
    as::Ship a = mkMagShip(1);
    a.activeSlot = -1;
    sim.addShip(a);
    as::Ship b = mkMagShip(2);
    b.inv[14].cidx = 0xff; b.invFilled = 0;
    sim.addShip(b);
    const uint64_t d0 = sim.digest();
    auto ra = sim.useMagnetron(1, 1);
    auto rb = sim.useMagnetron(2, 1);
    CHECK(!ra.ranHandler && !ra.committed);
    CHECK(!rb.ranHandler && !rb.committed);
    CHECK(sim.findShip(1)->power == 90);
    CHECK(sim.findShip(2)->power == 90);
    CHECK(sim.digest() == d0);
}

TEST(shipsim_magnetron_gate_fail_decs_still_t377) {
    // C7 (the mutant-visible seam): the prologue DEC runs BEFORE the
    // handler and is UNGATED by handler-side gates — a use rejected by the
    // MAX-RANGE gate (0x4cb93: pass iff dist <= Range<<5) still consumes a
    // charge (use 3 -> 2) and charges NO power (bit0 fail -> the charge tail
    // is behind the commit test). Zero-witness law, flagged.
    // THE REFUSING WITNESS IS MEASURED, not invented: the FAR mouth of M1's
    // lane 57, [lane+14] = -[lane+8] = (1200.0,-1557.4,1326.8) (F17 census
    // 58/58, docs/re/_wip_tP10SHIPL6TARGETS.md) is 4517.2 from M1's ship
    // (-1184,1344,-1184) against a budget of 50<<5 = 1600 -> REFUSE, where
    // the near mouth at 257.27 PASSES (the commit pin above). tT377-
    // MAGNETRON-POLARITY F1/F2.
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns(3));          // numUses 3 (M2-shape row)
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28, 3));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    s->targetPos[0] = kMagAimFarX;            // 4517.2 away > 1600 -> refuse
    s->targetPos[1] = kMagAimFarY;
    s->targetPos[2] = kMagAimFarZ;
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.ranHandler);
    CHECK(!rep.committed);                    // bit0 clear -> fail leg
    CHECK((rep.flags & 1) == 0);
    CHECK(s->power == 90);                    // NO charge on gate fail
    CHECK(s->inv[14].use == 2);               // DEC STILL APPLIED (C7)
    CHECK(s->inv[14].cidx == 0x3c);           // slot NOT consumed
    CHECK(s->pos[0] == -1184.0f);             // nothing placed
}

TEST(shipsim_magnetron_range_polarity_t377) {
    // C1 POLARITY PIN (tT377-MAGNETRON-POLARITY F1/F2, executed x87 of the
    // vendor leg 0x4cb88..0x4cb93: `fild budget; fcomp dist; fnstsw; sahf;
    // jae pass` -> pass iff budget >= dist). Budget = design[+0x3a]<<5 =
    // 50<<5 = 1600. Three boundaries, all on the x axis from the ship at
    // (-1184,1344,-1184) so dist is exact:
    //   inside (800)   -> PASS    (the t377 "too-close" reading refused this)
    //   EQUAL (1600)   -> PASS    (0x4cb93 jae takes the equal case)
    //   beyond (1601)  -> REFUSE  (the t377 reading accepted this)
    // The polarity mutant `dist >= range*32` fails the inside case and the
    // equal case; `dist < range*32` fails the beyond case.
    struct { float dx; bool expectPass; } cases[] = {
        {  800.0f, true },    // M1-class: well inside the budget
        { 1600.0f, true },    // exactly on the boundary -> jae takes it
        { 1601.0f, false },   // one unit beyond -> fail leg 0x4cb95
    };
    for (const auto& c : cases) {
        as::ShipSim sim(1, 1253);
        sim.setDesigns(mkMagDesigns());
        sim.addStar(farStar(0));
        sim.addShip(mkMagShip(28));
        as::Ship* s = sim.findShip(28);
        s->targetStar = 0;
        s->targetPos[0] = -1184.0f + c.dx;
        s->targetPos[1] = 1344.0f;
        s->targetPos[2] = -1184.0f;
        auto rep = sim.useMagnetron(28, 1);
        CHECK(rep.ranHandler);
        CHECK(((rep.flags & 1) != 0) == c.expectPass);
        CHECK(rep.committed == c.expectPass);
        CHECK((s->power == 80) == c.expectPass);   // charge only on commit
    }
}

TEST(shipsim_magnetron_range_zero_unlimited_t377) {
    // 0x4cb76..0x4cb7f: `mov eax,[ebp+0x3a]; test eax,eax; je 0x4cb99` skips
    // the whole distance computation, so the range accumulator keeps its -1
    // TRUE init (0x4ca79 `mov ebx,0xffffffff; mov [esp+0x58],ebx`) — Range 0
    // means UNLIMITED, not "always refuse". A design row with range 0 at a
    // distance the 50-range row refuses must still commit.
    as::ShipSim sim(1, 1253);
    std::vector<as::SimDesign> t = mkMagDesigns();
    t[0x3c].range = 0;
    sim.setDesigns(t);
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    s->targetPos[0] = kMagAimFarX;            // 4517.2: refused when range=50
    s->targetPos[1] = kMagAimFarY;
    s->targetPos[2] = kMagAimFarZ;
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.committed);                     // range 0 -> no gate at all
    CHECK((rep.flags & 1) != 0);
    CHECK(s->power == 80);
    CHECK(rep.placed);
}

TEST(shipsim_magnetron_unaffordable_decs_still_t377) {
    // C7 on the affordability axis: power 5 < cost 10 -> bit0 clear, no
    // charge, DEC still consumed.
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns(3));
    sim.addStar(farStar(0));
    as::Ship s0 = mkMagShip(28, 3);
    s0.power = 5;
    sim.addShip(s0);
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.ranHandler);
    CHECK(!rep.committed);
    CHECK((rep.flags & 1) == 0);
    CHECK(s->power == 5);                     // cost = min(10,5) NOT charged
    CHECK(s->inv[14].use == 2);               // DEC STILL APPLIED
}

TEST(shipsim_magnetron_mode0_probe_lands_nothing_t377) {
    // 0x4cbcd: mode != 1 exits BEFORE any store — flags + cost reported,
    // no DEC, no charge, no placement (digest identical after the probe).
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns());
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    const uint64_t d0 = sim.digest();
    auto rep = sim.useMagnetron(28, 0);
    CHECK(rep.ranHandler);
    CHECK(!rep.committed);                    // mode-1-only commit edges
    CHECK(rep.cost == 10);                    // entry value reported
    CHECK((rep.flags & 1) != 0);              // probe sees the gates
    CHECK((rep.flags & 2) != 0);
    CHECK(s->power == 90);
    CHECK(s->inv[14].use == 1);               // no DEC on probe
    CHECK(s->inv[14].cidx == 0x3c);
    CHECK(s->pos[0] == -1184.0f);
    CHECK(sim.totalRngDraws() == 0);          // no draws before the store leg
    CHECK(sim.digest() == d0);
}

TEST(shipsim_magnetron_nonmagnetron_cidx_no_leg_t377) {
    // Case-tree shape (0x4cd51): a DIFFERENT cidx under this seam passes the
    // generic gates (charge lands) but runs NO magnetron leg — no placement,
    // no slot consumption (the 0x20/0x34../0x3e bookkeeping legs are named
    // non-goals OUTSIDE the ship model; the sim returns for them).
    as::ShipSim sim(1, 1253);
    std::vector<as::SimDesign> t(0x4a);
    t[0x49] = as::SimDesign{};                // Invasion Module shape: cat 5
    t[0x49].power = 6; t[0x49].numUses = 3;   // cost 6 (M2's decrement)
    sim.setDesigns(t);
    sim.addStar(farStar(0));
    as::Ship s0 = mkMagShip(22, 3);
    s0.inv[14].cidx = 0x49;
    sim.addShip(s0);
    as::Ship* s = sim.findShip(22);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto rep = sim.useMagnetron(22, 1);
    CHECK(rep.ranHandler);
    CHECK(rep.committed);
    CHECK(rep.cost == 6);
    CHECK(s->power == 84);                    // 90 - 6 (M2-class decrement)
    CHECK(!rep.placed);
    CHECK(s->pos[0] == -1184.0f);
    CHECK(s->inv[14].cidx == 0x49);           // NOT consumed
    CHECK(s->inv[14].use == 2);               // DEC law is cidx-independent
}

TEST(shipsim_magnetron_targetlane_not_a_gate_t377) {
    // C2: the commit test 0x4cbd4 tests bit0 ONLY. A magnetron row WITHOUT
    // the TARGETLANE flag commits exactly like the flagged row (flags carry
    // bit0, no bit1; burn exact; slot consumed). Pin exists so the
    // "gate also tests bit1" mutant cannot survive (flag consumers are
    // elsewhere, unbanked).
    as::ShipSim sim(1, 1253);
    std::vector<as::SimDesign> t = mkMagDesigns();
    t[0x3c].targetLane = false;
    sim.setDesigns(t);
    sim.addStar(farStar(0));
    sim.addShip(mkMagShip(28));
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.committed);
    CHECK((rep.flags & 1) != 0);
    CHECK((rep.flags & 2) == 0);              // flag word, not a gate
    CHECK(s->power == 80);
    CHECK(rep.placed);
    CHECK(s->inv[14].cidx == 0xff);
}

TEST(shipsim_magnetron_target_gate_shape_t377) {
    // FUN_000220a8 target-gate surrogate shape (S3): a ship OUTSIDE the
    // cited InSystem kind pays DEC + charge (both precede the case tree in
    // the bytes) and lands NOTHING (placement refused). Zero-witness
    // composition consequence, flagged at the declaration.
    as::ShipSim sim(1, 1253);
    sim.setDesigns(mkMagDesigns(3));
    sim.addStar(farStar(0));
    as::Ship s0 = mkMagShip(28, 3);
    s0.kind = as::OrderKind::Move;
    sim.addShip(s0);
    as::Ship* s = sim.findShip(28);
    s->targetStar = 0;
    setMagAim(s);   // the AIM triple (257.27 away, <= 1600 budget), not the star
    auto rep = sim.useMagnetron(28, 1);
    CHECK(rep.ranHandler);
    CHECK(rep.committed);                     // gates passed (kind is not a
                                              // handler gate, only a leg gate)
    CHECK(!rep.placed);
    CHECK(s->power == 80);                    // charge PAID
    CHECK(s->inv[14].use == 2);               // DEC PAID
    CHECK(s->inv[14].cidx == 0x3c);           // slot NOT consumed
    CHECK(s->pos[0] == -1184.0f);             // no placement
    CHECK(s->kind == as::OrderKind::Move);
}

TEST(shipsim_magnetron_determinism_t377) {
    // Same seed + same inputs -> same digest AND same landing point; seed 2
    // lands elsewhere (the draws feed the placement).
    auto run = [](unsigned seed) {
        as::ShipSim sim(seed, 1253);
        sim.setDesigns(mkMagDesigns());
        sim.addStar(farStar(0));
        sim.addShip(mkMagShip(28));
        as::Ship* s = sim.findShip(28);
        s->targetStar = 0;
            setMagAim(s);
        sim.useMagnetron(28, 1);
        return std::pair<uint64_t, float>(sim.digest(), s->pos[0]);
    };
    auto a = run(1), b = run(1), c = run(2);
    CHECK(a.first == b.first);
    CHECK(a.second == b.second);
    CHECK(a.first != c.first);
}
