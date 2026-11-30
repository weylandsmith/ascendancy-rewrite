// SPDX-License-Identifier: GPL-3.0-or-later
// tAI-DIPFIX-R2 pins for the CITED mood-drift writer FUN_0003ef2c
// (docs/re/diplomacy.md §23.3/§23.5; adjudication §23.4; doctrine
// docs/re/_wip_tAI-dipfix.md). Each pin names one cited leg so the §23.4
// mutation class (cadence 10->1, bias sign flip, gov term removal,
// contact-seed->t1-seed) is caught at unit level.
#include "game/diplomacy.h"
#include "harness.h"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <string>

namespace ag = ascend::game;
namespace fs = std::filesystem;

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif
static const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

namespace {
ag::DipFile loadRace00() {
    ag::DipFile df;
    std::string err;
    if (!df.loadFromFile((kRepo / "extracted/ascend00/race00.dip").string(), &err))
        std::abort();
    return df;
}
}  // namespace

// L1 CADENCE (0x3ef35 idiv 0xa / jne): the drift step is ZERO on every turn
// except turn % 10 == 0. Catches cadence 10->1 mutants (they make t5 nonzero).
TEST(dipdrift_cadence_zero_off_ticks_taidf) {
    REQUIRE_DATA();
    auto df = loadRace00();
    ag::AttitudeModel m(df.values);
    for (int t = 0; t <= 200; ++t)
        if (t % 10 != 0) CHECK(m.driftDelta(t) == 0);
    // And ON the ticks it is non-zero (race00 at gov==1 drifts up, §23.4).
    CHECK(m.driftDelta(10) == 2);   // blend 0.4715 +0.5 -> 0.9715 (clamp 4 no-op)
                                    // +gov1 1.0 = 1.9715 -> frndint 2
    CHECK(m.driftDelta(20) == 2);   // blend 0.9365 -> 1.4365 +1 -> 2
}

// L2 RAW BLEND, NO NORMALISATION (§23.3 0x3ef93..0x3f000; §23.4 error (b)):
// race00 BIO_SIN_X=3 must reach |blend| ~3 at the sine peak — the deleted
// model divided by the |coefficient| sum and capped the mood at +-4 via a
// unit fraction. A re-normalising mutant keeps mood(100) < 2.
TEST(dipdrift_blend_is_raw_taidf) {
    REQUIRE_DATA();
    auto df = loadRace00();
    ag::AttitudeModel m(df.values);
    CHECK(std::abs(m.mood(100) - 3.0) < 1e-9);    // sin(2*pi*100/400) = 1
    CHECK(std::abs(m.mood(300) + 3.0) < 1e-9);    // sin(3pi/2) = -1
    // idiv-remainder phase (0x3ef4e..63): period wraps exactly.
    CHECK(std::abs(m.mood(500) - m.mood(100)) < 1e-9);
}

// L3 ROUND BIAS + CLAMP ORDER (0x3f004..0x3f061): d = blend + (blend<0 ?
// -0.5 : +0.5) BEFORE the clamp. Synthesised values make the bias exact:
// blend=+4.0 -> 4.5 clamps to 4 -> +gov1 = 5; blend=-4.0 -> -4.5 clamps to
// -4 -> +gov1 = -3. A sign-flipped bias (the §23.4 mutation) gives 3/1.
TEST(dipdrift_round_bias_and_clamp_taidf) {
    REQUIRE_DATA();
    ag::DipValues v;
    v.hasOscillation = true;
    v.bioPeriod = 400;
    v.bioMaxPositive = 4;
    v.bioMaxNegative = -4;
    v.bioSinX = 3;   // peak at t=100 (blend 3), trough t=300 (-3)
    // Direct clamp legs need |blend|+0.5 > bound: scale up.
    v.bioSinX = 4;
    ag::AttitudeModel m(v);
    CHECK(m.driftDelta(100, 1) == 5);   // 4 + 0.5 -> clamp 4 -> +1
    CHECK(m.driftDelta(300, 1) == -3);  // -4 - 0.5 -> clamp -4 -> +1
    // Sub-clamp bias rounding: blend 0.6 -> +1.1 -> 1; blend -0.6 -> -1.1 -> -1
    v.bioSinX = 1;
    ag::AttitudeModel m2(v);
    const double b = m2.mood(40);       // 40/400 -> sin(0.2pi) = 0.5878
    const int expect = static_cast<int>(std::lround((b < 0 ? b - 0.5 : b + 0.5))) + 1;
    CHECK(m2.driftDelta(40, 1) == expect);
    CHECK(b > 0.5 && b < 0.7);          // fixture sanity: mid-ramp blend
}

// L4 GOV TERM AFTER THE CLAMP (0x3f086..0x3f0b3): the {0,1,2} ladder is
// +2/+1/-2 ADDED AFTER clamp. Catches gov-term-removal mutants (all three
// readings collapse to the same value without it).
TEST(dipdrift_gov_ladder_after_clamp_taidf) {
    REQUIRE_DATA();
    ag::DipValues v;
    v.hasOscillation = true;
    v.bioPeriod = 400;
    v.bioMaxPositive = 4;
    v.bioMaxNegative = -4;
    v.bioSinX = 1;   // t=10 blend 0.4715; +0.5 bias -> 0.9715 (no .5 alias)
    ag::AttitudeModel m(v);
    // Ladder is the cited +2 / +1 / -2 law: 2.9715->3, 1.9715->2, -1.0285->-1.
    CHECK(m.driftDelta(10, 0) == 3);
    CHECK(m.driftDelta(10, 1) == 2);
    CHECK(m.driftDelta(10, 2) == -1);
    // The scenario byte itself (measured ==1 in 20/20 playcap saves).
    CHECK(ag::kAttackDipGovByte == 1);
    CHECK(m.driftDelta(10) == m.driftDelta(10, 1));  // default == scenario byte
}

// L5 CONTACT GATE (§23.3 write-back loop skips state-byte-0 cells 0x3f0d4 +
// §20.3 seed-at-contact): an UNCONTACTED cell is inert — no action, no write,
// even on a cadence tick past a hostile threshold.
TEST(dipdrift_inert_until_contact_taidf) {
    REQUIRE_DATA();
    auto df = loadRace00();
    ag::AttitudeModel m(df.values);
    ag::DipPolicyState st;
    st.attitude = 0;   // below DECLARE_WAR 290: the chooser WOULD war if fed
    const auto act = ag::decideDipAction(df.values, m, 200, &st, /*contacted=*/false);
    CHECK(act == ag::DipAction::None);
    CHECK(st.attitude == 0);       // NOTHING written (inert cell)
    CHECK(!st.atWar);
    // Contacted arm of the same call: war fires (distinguishing witness).
    ag::DipPolicyState st2;
    st2.attitude = 0;
    CHECK(ag::decideDipAction(df.values, m, 200, &st2, true) == ag::DipAction::DeclareWar);
}

// L6 CUMULATIVE +2 AT t10 EXACT (write-back 0x3f0d4..: ONE cumulative add per
// tick; the RUN LOG probe sequence 256 FLAT t5-t9 then 258 at t10). Re-keyed
// here as a pure-model pin so a campaign-wiring regression cannot mask it.
TEST(dipdrift_cumulative_walk_taidf) {
    REQUIRE_DATA();
    auto df = loadRace00();
    ag::AttitudeModel m(df.values);
    ag::DipPolicyState st;
    st.attitude = 256;
    st.atWar = true;   // the probe state (t204 cascade already declared);
                       // 256 < PROPOSE_PEACE 450 keeps the chooser silent
    for (int t = 5; t <= 9; ++t) {
        ag::decideDipAction(df.values, m, t, &st, true);
        CHECK(st.attitude == 256);            // flat: no cadence
    }
    ag::decideDipAction(df.values, m, 10, &st, true);
    CHECK(st.attitude == 258);                // exactly one +2 tick
    ag::decideDipAction(df.values, m, 11, &st, true);
    CHECK(st.attitude == 258);
    ag::decideDipAction(df.values, m, 20, &st, true);
    CHECK(st.attitude == 260);                // +2 again, cumulative
}
