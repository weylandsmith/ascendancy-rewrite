// SPDX-License-Identifier: GPL-3.0-or-later

// tPF6-CPU HOVER-REPAINT ECONOMY (D34 "Orbital squares still smash the CPU
// to hover or interact with", 2026-11-28). MEASURED mechanism
// (docs/re/_wip_tPF6CPU.md P1-P3, post-tPL-V1g baselines): hover floods add
// NO draw calls (blit volume flat 800->870/s) — they add FULL repaints
// (every queued motion event woke the loop and repainted), and every blit
// re-ran THREE full RLE walks (the t411 transparent-skip probe decodes
// twice more) + per-pixel ARGB composition + CreateTexture/UpdateTexture/
// DestroyTexture churn. FLOOD 83.8% CPU vs idle 51.2% -> per-frame
// 20.4 ms vs 15.9 ms. FIX (faithful, not a deviation: the vendor keeps the
// whole .cob pool resident, OQ-004 CLOSED): (a) composed-texture cache
// keyed by (lib, rec, mode+params, palette) in vendortext.cpp, released
// before every SDL_DestroyRenderer (tESC-1 recreates renderers);
// (b) EVENT COALESCING: the loop drains every queued event per pass and
// paints once, with a ~16 ms paint-slot gate so a saturated mouse queue
// costs one repaint per slot. POST-FIX MEASURED: idle 37.4 / flood 37.6,
// frame cadence 62 fps both legs, per-frame 6.0/6.1 ms.
//
// Pins are source-scan (the behaviour is a frame-loop property; the runtime
// bound is scripts/tPF6cpu_ceiling_witness.sh). Anchored on STATEMENTS
// (tSPEC-1 law), comments stripped (tESC-1 M1 law).
#include "harness.h"

#include <fstream>
#include <sstream>
#include <string>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
const std::string kRepo = ASCENDANCY_SOURCE_DIR;
std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo + "/" + rel);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}
std::string stripComments(const std::string& s) {
    std::string out;
    std::istringstream f(s);
    std::string line;
    while (std::getline(f, line)) {
        const size_t c = line.find("//");
        if (c != std::string::npos) line.resize(c);
        out += line;
        out += '\n';
    }
    return out;
}
int countOf(const std::string& s, const std::string& needle) {
    int n = 0;
    for (size_t i = s.find(needle); i != std::string::npos;
         i = s.find(needle, i + needle.size()))
        n++;
    return n;
}
}  // namespace

TEST(blit_texture_cache_law_tpf6cpu) {
    const std::string src = stripComments(slurp("rewrite/src/ui/vendortext.cpp"));
    // Every composition path consults the cache before decoding. FOUR at the
    // tPF6-CPU measurement (circular/scaled, palswap, palramp, scaleF) plus
    // the tSYSSCR-9i TEAM-BLOCK INDEXED path (mode 4, keyed by the [ds:0x48c33]
    // block OFFSET — never a pointer, so two tables can never alias under one
    // key): five sites as of t9i. SIXTH as of t631-SHIPINPROG-B2: the FLAT-PEN
    // silhouette path (mode 5, key a=pen b=scale-millis — the orbital build
    // cell's ghost, vendortext.cpp blitShapeFlatPen).
    CHECK(countOf(src, "blitCacheGet(ren, &lib, rec,") == 6);
    // ... and cache the composed texture INSTEAD of destroying it: six
    // stores, and NO per-frame SDL_DestroyTexture(tex) left in the file
    // (the release path uses kv.second).
    CHECK(countOf(src, "blitCacheStore(ren, &lib, rec,") == 6);
    CHECK(src.find("SDL_DestroyTexture(tex);") == std::string::npos);
    // The circular path's key carries SCALE (clip maths + texture dims both
    // track it) — get AND store legs.
    CHECK(src.find("blitCacheGet(ren, &lib, rec, 0, clipR, scale)") !=
          std::string::npos);
    CHECK(src.find("blitCacheStore(ren, &lib, rec, 0, clipR, scale,") !=
          std::string::npos);
    // t9i: the indexed path's key carries the BLOCK OFFSET (mode 4).
    CHECK(src.find("blitCacheGet(ren, &lib, rec, 4, blockOffset, 0)") !=
          std::string::npos);
    CHECK(src.find("blitCacheStore(ren, &lib, rec, 4, blockOffset, 0,") !=
          std::string::npos);
    // Palette readiness is part of the key (composed pixels bake it).
    CHECK(countOf(src, "g_chromePal.ready()}") >= 2);
    // Owner-renderer re-verification (belt for a missed release site).
    CHECK(src.find("if (g_blitCacheOwner != ren)") != std::string::npos);
}

TEST(blit_cache_released_before_renderer_death_tpf6cpu) {
    // releaseBlitCache() is declared for the loop files...
    CHECK(stripComments(slurp("rewrite/src/ui/ui_internal.h"))
              .find("void releaseBlitCache();") != std::string::npos);
    // ... and every SDL_DestroyRenderer site in the two state-loop files is
    // immediately preceded by it (textures die before their renderer; the
    // tESC-1 eject loop then creates a NEW one). ui.cpp:3918's intro-video
    // renderer is the one exception the scan must still see covered by the
    // owner-check backstop — assert the file-wide rule: no DestroyRenderer
    // without a releaseBlitCache within the preceding 6 lines.
    for (const char* rel : {"rewrite/src/ui/ui.cpp", "rewrite/src/ui/title.cpp"}) {
        const std::string src = stripComments(slurp(rel));
        std::istringstream f(src);
        std::string line;
        std::vector<std::string> lines;
        while (std::getline(f, line)) lines.push_back(line);
        int seen = 0;
        for (size_t i = 0; i < lines.size(); i++) {
            if (lines[i].find("SDL_DestroyRenderer(") == std::string::npos)
                continue;
            seen++;
            bool covered = false;
            for (size_t j = i > 6 ? i - 6 : 0; j < i; j++)
                if (lines[j].find("releaseBlitCache();") != std::string::npos)
                    covered = true;
            if (!covered)
                std::printf("UNCOVERED DestroyRenderer %s:%zu\n", rel, i + 1);
            CHECK(covered);  // rel + line printed above on failure
        }
        CHECK(seen >= 1);  // scan must not be vacuous
    }
}

TEST(event_coalescing_and_paint_slot_tpf6cpu) {
    const std::string src = stripComments(slurp("rewrite/src/ui/ui.cpp"));
    // Drain leg exists EXACTLY ONCE (the trailing-PollEvent trap was about
    // DISCARDING; this one re-enters the chain with each drained event).
    CHECK(countOf(src, "have = SDL_PollEvent(&ev) != 0;") == 1);
    // The old one-event shape must NOT return.
    CHECK(src.find("const bool gotEvent") == std::string::npos);
    // Paint-slot gate: a pass before its slot handles input, skips paint,
    // and the slot advances by ~16 ms.
    CHECK(src.find("if (!paintNow) continue;") != std::string::npos);
    CHECK(src.find("nextPaint = SDL_GetTicks() + 16;") != std::string::npos);
    // The wait is bounded by the slot (a 0 wait = SDL poll-then-return; a
    // missing bound would free-run the loop at fire-loop rate, tPF-12).
    CHECK(src.find("SDL_WaitEventTimeout(&ev, waitMs)") != std::string::npos);
    // Anti-vacuity: the drain sits in the campaign loop (between the loop
    // head and the paint block), not in some dead helper.
    const size_t head = src.find("bool have = SDL_WaitEventTimeout");
    const size_t drain = src.find("have = SDL_PollEvent(&ev) != 0;");
    const size_t paint = src.find("if (!paintNow) continue;");
    const size_t present = src.find("SDL_RenderPresent(ren);");
    CHECK(head != std::string::npos && drain > head && paint > drain &&
          present > paint);
}
