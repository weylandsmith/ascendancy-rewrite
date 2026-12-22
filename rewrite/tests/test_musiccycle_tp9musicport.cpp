// SPDX-License-Identifier: GPL-3.0-or-later
// tP9-MUSICCYCLE-PORT pins (docs/re/audio.md S9.1-S9.3, law + port shape
// docs/re/_wip_tP9MUSICPORT.md F1-F6). The vendor's campaign music CYCLE:
// re-arm at tune EOF (stream read()==0 -> stop helper -> 0x4f9d2 stores
// obj+0x227=0; WITNESSED 4/4, witness run work/r1/tP9M3-20261221-172031),
// then the pump's auto-pick leg plays (tick+mouseX) mod 5 over
// theme00..theme04, (last+1) mod 5 on a repeat (measured 4/4 at the play
// edge 0x54c7c; instruction stream re-decoded from the SAVE's runtime bytes
// by scripts/tP9MUSICPORT_decode.py: 0x54c44 tick / 0x54c49 mouseX / 0x54c54
// add / 0x54c56 xor edx,edx / 0x54c58 div 5 -> THE REMAINDER edx is the
// candidate; the quotient in eax is dead — the law is MOD 5, not /5-then-mod-5).
#include "ui/audio.h"
#include "harness.h"

namespace au = ascend::ui;

TEST(music_cycle_pick_law_tp9musicport) {
    // THE FOUR BANKED WITNESSES (audio.md S9.2, BP at 0x54c7c, edx = chosen
    // tune read BEFORE the 0x54c81 store): tick, mouseX, last -> played.
    CHECK(au::AudioEngine::musicCyclePick(36874, 320, 0) == 4);
    CHECK(au::AudioEngine::musicCyclePick(51298, 320, 4) == 3);
    CHECK(au::AudioEngine::musicCyclePick(66649, 320, 3) == 4);
    CHECK(au::AudioEngine::musicCyclePick(81073, 320, 4) == 3);
    // The law is (tick+mouseX) MOD 5: mouseX actually contributes (a mouseX
    // that is not 0 mod 5 shifts the pick — 320 IS 0 mod 5, so a /5-then-mod-5
    // mis-transcription would pass the four witnesses above ONLY because
    // eax's quotient is dead; these pins would fail under that misreading).
    CHECK(au::AudioEngine::musicCyclePick(100, 1, -1) == 1);   // 101 mod 5 = 1
    CHECK(au::AudioEngine::musicCyclePick(100, 2, -1) == 2);   // 102 mod 5 = 2
    CHECK(au::AudioEngine::musicCyclePick(101, 0, -1) == 1);
    // NEGATIVE mouseX is legal: 0x54c49 loads the raw dword and 0x54c56
    // zeroes EDX for the UNSIGNED div — the add wraps modulo 2^32 first
    // ((tick + mouseX) as u32), so -1 shifts the remainder by -1 mod 5.
    CHECK(au::AudioEngine::musicCyclePick(101, -1, -1) == 0);  // (101-1)%5 = 0
    CHECK(au::AudioEngine::musicCyclePick(100, -1, -1) == 4);  // (100-1)%5 = 4
    // REPEAT BRANCH (0x54c67..0x54c72: last+1 idiv 5 -> remainder; static-
    // cited only, 0/4 direct witnesses — kept because the static chain is
    // complete): when cand == last, the NEXT index modulo 5 plays.
    CHECK(au::AudioEngine::musicCyclePick(100, 0, 0) == 1);
    CHECK(au::AudioEngine::musicCyclePick(101, 0, 1) == 2);
    CHECK(au::AudioEngine::musicCyclePick(104, 0, 4) == 0);    // wraps 4 -> 0
    // last == -1 (nothing played yet) can never collide: cand is 0..4.
    for (unsigned t = 0; t < 40; t++)
        CHECK(au::AudioEngine::musicCyclePick(t, 0, -1) == int(t % 5));
    // Domain: the pick always lands in the cycle window 0..4 (theme00..04).
    for (int mx = -700; mx <= 700; mx += 7)
        for (unsigned t = 0; t < 37; t++) {
            const int p = au::AudioEngine::musicCyclePick(t, mx, int(t % 5));
            CHECK(p >= 0 && p < 5);
            CHECK(p != int(t % 5));  // never repeats the previous tune
        }
}

TEST(music_cycle_state_machine_tp9musicport) {
    // Headless (no device opened): the engine's own EOF analogue is
    // "not playing", so the vendor's re-arm -> pick -> play -> tune-open ->
    // EOF -> re-arm chain steps one transition per pump pass. The sequence
    // law (never two same tunes in a row; every pick satisfies the mod-5 law
    // for the tick given) must hold through the state machine, not just the
    // pure pick.
    au::AudioEngine a;
    a.beginCampaignMusic();          // nothing playing -> arms the cycle
    CHECK(a.musicCycleArmed());
    int last = a.currentTune();      // -1: nothing played yet
    unsigned tick = 1000;
    for (int pass = 0; pass < 40; pass++) {
        a.pumpMusicCycle(tick, 320);
        if (a.currentTune() != last) {
            // a pick happened THIS pass: it must satisfy the law at this tick
            CHECK(a.currentTune() ==
                  au::AudioEngine::musicCyclePick(tick, 320, last));
            CHECK(a.currentTune() != last);   // never repeats consecutively
            last = a.currentTune();
        }
        // headless: after the pick pass the engine re-arms (EOF is instant),
        // so one pick happens per pass. tick advances by 1: cand =
        // (tick+320) mod 5 walks 0,1,2,3,4,0... and consecutive candidates
        // differ, so the repeat branch never fires here.
        tick += 1;
    }
    // 40 passes, picks at tick 1000..1039: pick p = (tick+320) mod 5; the
    // last pick is (1039+320) mod 5 = 4.
    CHECK(last == (1039 + 320) % 5);
    // A stopped tune re-arms and the NEXT pass picks again (the vendor's EOF
    // edge is indistinguishable from a halt in the headless state machine;
    // playTune(-1) does not itself arm, the service leg does).
    a.playTune(-1);
    CHECK(a.currentTune() == -1);
    a.pumpMusicCycle(tick, 320);     // pick leg fires (service leg had armed)
    CHECK(a.currentTune() == au::AudioEngine::musicCyclePick(tick, 320, -1));
    // CAMPAIGN-ENTRY LAW (witness: theme00 ran UNBROKEN across the title->
    // campaign transition and EOFed at its full 371.5 s at tick 36872,
    // audio.md S9.3 / _wip F5-F6): entering the campaign with a tune playing
    // must NOT pick a new tune and must NOT arm the cycle immediately — it
    // re-issues the current tune as a single play (de-loop; SDL2_mixer cannot
    // change the loop count of a playing tune), so the tune keeps running to
    // its own EOF. Observable headlessly as the armed flag + unchanged tune.
    {
        au::AudioEngine b;
        b.playTune(0);                    // title screen: theme00 looping
        CHECK(!b.musicCycleArmed());
        b.beginCampaignMusic();
        CHECK(b.currentTune() == 0);      // NOT re-picked
        CHECK(!b.musicCycleArmed());      // NOT armed (the tune still runs)
        b.pumpMusicCycle(5000, 320);      // headless EOF -> service leg arms
        CHECK(b.musicCycleArmed());
        b.pumpMusicCycle(5001, 320);      // pick leg plays the law's tune
        CHECK(b.currentTune() ==
              au::AudioEngine::musicCyclePick(5001, 320, 0));
    }
}

TEST(music_cycle_tick_scale_tp9musicport) {
    // Vendor tick clock: DS 0xa2044 advanced ~954 ticks per 10 s save-ring
    // interval (audio.md S9.3), and the two measured tune durations pin it at
    // 98.3 +-0.1 ticks/s (theme04 3232595 B / 22050 B/s = 146.6 s vs 14423
    // ticks; theme03 3445912 B = 156.3 s vs 15353 ticks). The port's scale is
    // the integer 98/s; only the pick's PHASE depends on it (audio.md S9.2:
    // the pick is uniform over 0..4 regardless of scale).
    CHECK(au::AudioEngine::vendorTick(0) == 0);
    CHECK(au::AudioEngine::vendorTick(1000) == 98);
    CHECK(au::AudioEngine::vendorTick(10000) == 980);   // ring rate ~954/10s
    CHECK(au::AudioEngine::vendorTick(146600) == 14366);  // theme04 length
}

TEST(music_cycle_table_domain_tp9musicport) {
    // The pick indexes theme00..theme04 == vendor TUNEIDs 0..4 == the first
    // five members of the vendor-aligned trackNames() table (t440 zero-based
    // table law). If the table ever reorders, the cycle breaks — pin it.
    const auto& t = au::AudioEngine::trackNames();
    CHECK(t.size() >= 5);
    if (t.size() >= 5) {
        CHECK(t[0] == "theme00");
        CHECK(t[1] == "theme01");
        CHECK(t[2] == "theme02");
        CHECK(t[3] == "theme03");
        CHECK(t[4] == "theme04");
    }
    CHECK(au::AudioEngine::kMusicCycleCount == 5);
}
