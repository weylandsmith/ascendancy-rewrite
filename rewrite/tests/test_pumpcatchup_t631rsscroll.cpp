// SPDX-License-Identifier: GPL-3.0-or-later
// t631-RSSCROLL PUMP CATCH-UP PINS (user notes Research-3 "Up/down scroll
// speed is too slow", scratchpad/t631-build-notes.txt:17).
//
// MEASURED DEFECT (docs/re/_wip_t631RSSCROLL.md W4): the three camera pumps
// (cosmos kFireLoopMs, system view kFireLoopMs, research ResCam::kPumpMs)
// live INSIDE the paint block (ui.cpp tPF6-CPU `if (!paintNow) continue`),
// so their `now - last >= period` thresholds are only TESTED once per paint
// pass. At the research screen's measured ~25 ms paint-pass period a single
// tick per gate fired every SECOND pass: scripts/t631rss_rate.py measured
// median pump gap 50.5 ms = 19.8 pumps/s against the pinned 34.19 ms law
// (tPF7 P6: 1000/29.25 from the measured 58.5 deg/s cosmos azimuth / 2 deg
// step). The vendor has no paint grid: fire loop 0x56608 runs once per
// main-loop pass and the interval-0 msg fires EVERY pass (t631-ADVSPD W4),
// so its rate IS the period.
//
// THE FIX (ui.h pumpTicks): catch-up delivery — n = floor(elapsed/period)
// ticks (cap 2: the vendor never catches up after a stall, its pass rate IS
// the rate), stamp advanced by n*period so the REMAINDER CARRIES and the
// average rate equals the period whatever the paint-pass phase.
//
// These pins: (1) the arithmetic contract (carry, cap, stall reset);
// (2) the steady-state average rate at a 25 ms grid == the pinned period
// (the measured defect grid); (3) wiring: all three pump sites call
// pumpTicks and no site re-introduces the bare `last = nowMs` reset that
// quantized the period.
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>

#include "harness.h"
#include "ui/ui.h"
#include "ui/cam3d.h"
#include "ui/researchview.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace au = ascend::ui;

static int occurrences(const std::string& hay, const std::string& needle) {
    int n = 0;
    for (size_t pos = hay.find(needle); pos != std::string::npos;
         pos = hay.find(needle, pos + 1))
        ++n;
    return n;
}

static std::string slurp(const std::string& p) {
    std::ifstream in(p);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

TEST(pumpcatchup_arithmetic_t631rsscroll) {
    // Exact multiple: one period, one tick, stamp lands exactly.
    unsigned last = 1000;
    CHECK(au::pumpTicks(1034, &last, 34) == 1);
    CHECK(last == 1034u);
    // THE GRID CASE (the shipped defect): on a 25 ms paint grid the 34 ms
    // threshold is only reached every SECOND pass (elapsed 50). Old shape:
    // stamp := now -> one tick per 50 ms = 20/s (the measured 19.8). New
    // shape: one tick here PLUS the 16 ms remainder carried into the next
    // pass, so the AVERAGE period stays 34 ms (see the rate test below).
    last = 1000;
    CHECK(au::pumpTicks(1050, &last, 34) == 1);
    CHECK(last == 1034u);
    // Next pass 25 ms later: elapsed 41 >= 34 -> 1 tick, carry again.
    CHECK(au::pumpTicks(1075, &last, 34) == 1);
    CHECK(last == 1068u);
    // A 68 ms pass delivers TWO ticks (2 periods) and lands flush.
    CHECK(au::pumpTicks(1136, &last, 34) == 2);
    CHECK(last == 1136u);
    // STALL CAP: elapsed beyond 2 periods is a stall (window drag,
    // debugger): 2 ticks run, the backlog is DROPPED, stamp resets to now
    // (the vendor loses that motion rather than fast-forwarding).
    last = 2000;
    CHECK(au::pumpTicks(2500, &last, 34) == 2);
    CHECK(last == 2500u);
    // Degenerate period: never ticks, never advances (no div-by-zero).
    last = 7;
    CHECK(au::pumpTicks(50, &last, 0) == 0);
    CHECK(last == 7u);
    // The stamp can never pass `now` (no unsigned wrap): exhaustive sweep.
    for (unsigned period : {16, 32, 34})
        for (unsigned grid : {8, 16, 17, 25, 33, 34, 50}) {
            unsigned s = 0;
            for (unsigned t = grid; t <= 100000; t += grid) {
                if (t - s < period) continue;  // the call-site gate
                const int n = au::pumpTicks(t, &s, int(period));
                if (n <= 0 || s > t) { CHECK(!"stamp overshot now"); break; }
            }
        }
}

TEST(pumpcatchup_rate_t631rsscroll) {
    // THE MEASURED DEFECT GRID: a 25 ms paint pass (the research screen's
    // measured pass period, _wip_t631RSSCROLL W4) over a 20 s virtual clock.
    // The OLD shape (one tick per gate crossing, stamp := now) delivers
    // floor into every 2nd pass = 20 ticks/s; the catch-up contract must
    // deliver the PINNED period within 5% (29.4/s +- 5%).
    for (int grid : {25, 33, 50}) {
        unsigned last = 0;
        long ticks = 0;
        for (unsigned t = unsigned(grid); t <= 20000u; t += unsigned(grid)) {
            if (t - last < 34) continue;
            ticks += au::pumpTicks(t, &last, 34);
        }
        const double rate = double(ticks) / 20.0;
        CHECK(std::fabs(rate - 1000.0 / 34.0) < 0.05 * (1000.0 / 34.0));
    }
    // The OLD shape on the same grid reproduces the MEASURED defect band
    // (19.8/s at grid 25 — W4): pins that this test measures the right law
    // by pinning the broken baseline too.
    {
        unsigned last = 0; long ticks = 0;
        for (unsigned t = 25; t <= 20000u; t += 25)
            if (t - last >= 34) { ++ticks; last = t; }
        const double rate = double(ticks) / 20.0;
        CHECK(rate > 19.0 && rate < 21.0);  // measured 19.8/s
    }
}

TEST(pumpcatchup_wiring_t631rsscroll) {
    const std::string ui = slurp(std::string(ASCENDANCY_SOURCE_DIR) +
                                 "/rewrite/src/ui/ui.cpp");
    if (ui.empty()) { CHECK(!"ui.cpp unreadable"); return; }
    // All THREE pump sites deliver via pumpTicks (cosmos, system view,
    // research). The bare stamp-reset the defect shipped with must be gone
    // from every pump block.
    CHECK(occurrences(ui, "pumpTicks(nowMs, &lastPumpMs,") == 1);
    CHECK(occurrences(ui, "pumpTicks(nowMs, &lastSysPumpMs,") == 1);
    CHECK(occurrences(ui, "pumpTicks(nowMs, &lastResPumpMs,") == 1);
    CHECK(occurrences(ui, "lastPumpMs = nowMs;") == 0);
    CHECK(occurrences(ui, "lastSysPumpMs = nowMs;") == 0);
    CHECK(occurrences(ui, "lastResPumpMs = nowMs;") == 0);
    // The law constants are UNTOUCHED (the fix delivers the pinned period,
    // it does not re-fit a number): kFireLoopMs 34 (cam3d.h) and kPumpMs 34
    // (researchview.h) stay, and every pump tick loop is bounded by the
    // pumpTicks cap, never by an inline literal.
    CHECK(au::Camera3d::kFireLoopMs == 34);
    CHECK(au::ResCam::kPumpMs == 34);
    // The research tick loop runs n ticks (not one) per gate crossing.
    CHECK(occurrences(ui, "for (int i = 0; i < n; ++i) resCam.tick();") == 1);
    CHECK(occurrences(ui, "for (int i = 0; i < n; ++i) cam.tick();") == 1);
    // The vendor clamp per pump pass (0x1ce68 tail 0x1ced2) stays INSIDE the
    // system-view tick loop: the clamp call appears between the loop-open
    // and the sysview printf.
    const auto loopAt = ui.find("pumpTicks(nowMs, &lastSysPumpMs,");
    CHECK(loopAt != std::string::npos);
    if (loopAt != std::string::npos) {
        const auto win = ui.substr(loopAt, 900);
        const auto clampAt = win.find("sysZoomClampZs");
        const auto endAt = win.find("ui sysview pump yaw");
        CHECK(clampAt != std::string::npos && endAt != std::string::npos &&
              clampAt < endAt);
    }
}
