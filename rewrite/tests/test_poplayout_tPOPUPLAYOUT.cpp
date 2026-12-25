// SPDX-License-Identifier: GPL-3.0-or-later

// tPOPUPLAYOUT-1 POPUP TEXT LAYOUT pins (D37 item 4).
// Law (docs/re/ui-runtime.md "POPUP TEXT LAYOUT LAW", working log
// docs/re/_wip_tPOPUPLAYOUT.md):
//   ENGINE  FUN_0002fb38 — wrap at REAL ink width against the box
//           (0x2fbd4..0x2fc35: hard '\n' leg 0x2fbf8; overflow test 0x2fc0e
//           breaks at the LAST SPACE tracked at 0x2fc2b; a word wider than
//           the box is never split); JUSTIFY bit1 = centre
//           x = boxX0 + (boxW - w)/2 (0x2fd63..0x2fd83) — the value at ALL
//           27 popup-family call sites (census); pitch = face height + 2
//           (0x2fc42 `add eax,2`), MEASURED popup pitch 12 px on the refcap.
//   DSL     '@' -> '\n', '_' -> ' ' BEFORE layout (0x2bbec..0x2bc01).
//   PIXELS  scratchpad/original-planet-screen-popup-after-clicking-non-
//           adjacent-square.png: every text line's ink centre == popup
//           centre (318.8 logical for title AND both body lines); body
//           line pitch 10 capture rows = 12.06 logical px.
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "ui/layout.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;
std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo + "/" + rel);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// Monospace 6-px metric stands in for VendorText::width (advance == width
// law, fnt.md): every behavioural assertion below is metric-shape, not
// glyph-table specific.
int w6(const std::string& s) { return int(s.size()) * 6; }

// 1. DSL transform verbatim: '@' newline, '_' space, everything else kept.
TEST(popup_dsl_transform_tpoplayout) {
    CHECK(au::popupDslTransform("a@b_c") == "a\nb c");
    CHECK(au::popupDslTransform("@@") == "\n\n");
    CHECK(au::popupDslTransform("no markup") == "no markup");
    CHECK(au::popupDslTransform("") == "");
}

// 2. WRAP LAW: greedy fill to the box at ink width; breaks at spaces; a
//    word wider than the box goes on its OWN line (never split); explicit
//    '\n' forces a break (the event01 '@@' paragraph leg).
TEST(popup_wrap_law_tpoplayout) {
    // box 60 px = 10 chars at 6 px. "AAAA BBBB CC DD": 14 chars -> break
    // after BBBB (10 exactly fits), remainder continues.
    auto l = au::popupWrap("AAAA BBBB CC DD", 60, w6);
    CHECK(l.size() == 2);
    CHECK(l[0] == "AAAA BBBB");   // 9 chars = 54 <= 60; +10th would be 66
    CHECK(l[1] == "CC DD");
    // hard newline leg
    auto l2 = au::popupWrap("one\ntwo", 600, w6);
    CHECK(l2.size() == 2 && l2[0] == "one" && l2[1] == "two");
    // over-wide word: own line, unsplitted
    auto l3 = au::popupWrap("hi AAAAAAAAAAAA ok", 60, w6);
    CHECK(l3.size() == 3);
    CHECK(l3[0] == "hi");
    CHECK(l3[1] == "AAAAAAAAAAAA");
    CHECK(l3[2] == "ok");
    // The user's defect string ("...on Amoroso / I." broke MID-NAME under
    // the 42-char wrap). At the EVENTWIN box (305 px) the whole 48-char
    // line FITS (w6 = 288) => ONE line, no bad break; at a narrower box it
    // breaks at a SPACE, never inside "Amoroso" or "Factory".
    const std::string ev =
        "Construction of Factory is complete on Amoroso I.";
    auto l5 = au::popupWrap(ev, 305, w6);
    CHECK(l5.size() == 1 && l5[0] == ev);
    auto l4 = au::popupWrap(ev, 240, w6);
    CHECK(l4.size() == 2);
    CHECK(l4[0] == "Construction of Factory is complete on");
    CHECK(l4[1] == "Amoroso I.");
    for (const auto& s : l4) CHECK(w6(s) <= 240 || s.find(' ') == std::string::npos);
    // round-trip: rejoining lines with single spaces reproduces the input
    std::string joined;
    for (size_t i = 0; i < l4.size(); ++i)
        joined += (i ? " " : "") + l4[i];
    CHECK(joined == ev);
    CHECK(au::popupWrap("", 60, w6).empty());
}

// 3. CENTRE law + pitch constant.
TEST(popup_centre_and_pitch_tpoplayout) {
    CHECK(au::popupCentreX(100, 300, 100) == 200);   // exact centre
    CHECK(au::popupCentreX(100, 300, 101) == 199);   // integer law == C div
    CHECK(au::popupCentreX(75, 305, 0) == 227);      // EVENTWIN box x0
    // tP10-FONTS: 13, measured AT SCALE 1.0 (banked t298 notice-popup
    // witness, guest ink tops 250/263/289 -> pitch 13, paragraph gap 26 =
    // 2x13; docs/re/_wip_tP10FONTS.md F10). The old 12 came from the 512x398
    // refcap (10 capture rows / 0.829 = 12.06) — a scale-converted reading
    // that cannot separate 12 from 13. Law 0x2fc42 pitch = faceH + 2 with
    // the MEASURED popup face height 11 (bigfont) gives 13.
    CHECK(au::kPopupLinePitch == 13);
}

// 3b. tP10-FONTS FACE LAW: the popup family draws the BIG face. Witness:
// the t728 rewrite-vs-original composite (planet-square popup, scale 1.0)
// fits bigfont at IoU 1.000 on four independent strings (title/body/Build/
// Cancel) while smfont fits at <=0.44; the banked t298 notice witness at
// scale 1.0 shows 10-11-row ink bands (bigfont caps 0..9; sm caps 0..6).
// docs/re/_wip_tP10FONTS.md F6/F10. Port-side re-measure:
// scripts/tP10FONTS_witness.sh (title 'Research' big IoU 1.000 / sm 0.279).
TEST(popup_face_big_tP10fonts) {
    const std::string ui = slurp("rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());  // anti-vacuity
    // The planet-square popup title/body loop draws the BIG face (true) with
    // the wrap lambda measuring the SAME face.
    CHECK(ui.find("ly, s, true, kText);") != std::string::npos);
    CHECK(ui.find("return txt.width(q, true);") != std::string::npos);
    // Planet popup button labels: big face at the measured ink-top law
    // band y0 + 8 (witness ink rows 345..354 = band 337+8).
    CHECK(ui.find("b.y0 + 8, lab, true, kText);") != std::string::npos);
    // Notice (EVENTWIN) body + button label: big face; body anchor moved to
    // the scale-1.0 witness ink top win.y0+130 (tP9-POPUPCHROME named seam).
    CHECK(ui.find("int ly = nw.y0 + 130;") != std::string::npos);
    CHECK(ui.find("br.y0 + 8, label, true,") != std::string::npos);
    // Ability dialog: same family, big face.
    CHECK(ui.find("kAbilityWin.y0 + 50, ap->title, true, grn);") !=
          std::string::npos);
    // The planet project-box lines draw the big face (witness: "No Project"
    // ink rows 18..28 = PLBUILD y0 8 + 10, 11 rows big caps).
    CHECK(ui.find("pb.y0 + 10, pj, true, kText);") != std::string::npos);
    // RETIRED: the sm-face popup draws these replaced must stay gone.
    CHECK(ui.find("ly, s, false, kText);") == std::string::npos);
    CHECK(ui.find("b.y0 + 11, lab, false, kText);") == std::string::npos);
    CHECK(ui.find("int ly = nw.y0 + 120;") == std::string::npos);
}

// 4. WIRING: every popup paint route uses the shared helper. Source-scan
//    pins anchored on STATEMENTS (anti-comment law tSPEC-1): the draw
//    statements inside the three popup blocks call popupCentreX, and the
//    retired defects are GONE.
TEST(popup_layout_wiring_tpoplayout) {
    const std::string ui = slurp("rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());  // anti-vacuity: a failed slurp must not pass
    auto count = [&](const std::string& tok) {
        size_t n = 0, p = 0;
        while ((p = ui.find(tok, p)) != std::string::npos) { ++n; p += tok.size(); }
        return n;
    };
    // EVENTWIN modal + planet popup + ability dialog all centre via the law.
    CHECK(count("popupCentreX") >= 4);
    CHECK(count("popupWrap") >= 3);
    CHECK(count("kPopupLinePitch") >= 3);
    // RETIRED defects: the 42-char naive wrap and the fixed-x left draw.
    CHECK(ui.find("line.size()) > 42") == std::string::npos);
    CHECK(ui.find("txt.draw(ren, 70, ly") == std::string::npos);
    // the char-count button-label approximation is gone (real metrics).
    CHECK(ui.find(".size()) * 7") == std::string::npos);
    // ability body no longer wraps by CHAR count (wrapBody call retired in
    // the paint path; the pure fn may stay for other consumers).
    CHECK(ui.find("wrapBody(ap->body") == std::string::npos);
}

}  // namespace
