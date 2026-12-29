// SPDX-License-Identifier: GPL-3.0-or-later
// tALTCHORDG-PORT pins — the GIF87a WRITER the Alt-G screenshot key uses.
//
// WHY THESE PINS EXIST (docs/re/_wip_tALTCHORDG.md F8/F13): the vendor's Alt-G
// arm (TRIGGER Gate B 0x54939 -> dispatcher 0x54d18 -> 0x54f90 `cmp ax,0x22 /
// je 0x2142b9`) terminates in fn 0x35ea8, which WRITES `scr%03d.gif` (template
// DS+0x1b8f, measured byte-for-byte). The port has no Mode-X index plane to
// dump, so it builds its own 8-bpp plane and its own encoder. Two things are
// therefore pinned here and nothing else:
//   (1) THE HEADER BYTES, byte-for-byte in the vendor's order (payload
//       0x35fa1..0x36038 + the min-code-size byte at 0x35db6 + the terminator
//       at 0x35e6b + the trailer at 0x3605e).
//   (2) THE LZW CODE-WIDTH LAW, which is the VENDOR'S and not the textbook's:
//       fn 0x1f5114 emits the prefix code (0x35d09) BEFORE it bumps its
//       next-code counter (`inc` 0x35d15, `add eax,0x102` 0x35d24) and compares
//       it against the limit word (`cmp eax,edx / jle ret` 0x35d30, limit
//       initialised 0x200 at 0x35d9e beside width 9 at 0x35d9c). So the width
//       grows AFTER the code equal to 2^width has been emitted. A
//       giflib-style "early change" encoder is ONE CODE EARLY and desyncs this
//       project's own decoder (gif.cpp grows at `next >= (1<<width)`, the law
//       measured against the vendor's own 0opening.gif plane at t390).
//       gif_port_early_change_encoder_would_desync is the mutation pin that
//       proves the round-trip test actually discriminates.
// WHAT IS NOT PINNED, because the vendor gives no basis for it (named delta
// F9/F11): the palette CONTENT. The vendor's GCT is its VGA DAC scaled
// `imul 0xff / idiv 0x3f` (0x35fe3..0x3600d) over its index plane; the port
// composites truecolour ARGB and has no DAC. Pixel equality against a vendor
// scr*.gif is UNREACHABLE and is not claimed by any test here.
#include "formats/gif.h"
#include "ui/ui.h"
#include "harness.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace af = ascend::formats;
static const std::string kRepo = ASCENDANCY_SOURCE_DIR;

namespace {

// A plane with long runs, a 256-index sweep and a KwKwK-forcing stripe, so the
// encoder exercises code growth, the clear code and the repeat case in one pass.
std::vector<uint8_t> synthPlane(size_t w, size_t h) {
    std::vector<uint8_t> p(w * h);
    size_t i = 0;
    for (size_t y = 0; y < h; ++y) {
        for (size_t x = 0; x < w; ++x, ++i) {
            if (y < 4) p[i] = 7;                        // long run
            else if (y < 8) p[i] = uint8_t(x & 0xff);   // 256-index sweep
            else if (y < 12) p[i] = uint8_t(i % 3);     // KwKwK territory
            else p[i] = uint8_t((x * 7 + y * 13) & 0xff);
        }
    }
    return p;
}

// THE MUTATION: the textbook "early change" width law (grow when the NEXT code
// to be emitted would need the extra bit, i.e. bump before the emit instead of
// after). Everything else is identical to gifEncodeFrame. If the round-trip
// test below passes for BOTH encoders, it is not pinning the law.
std::vector<uint8_t> encodeEarlyChange(const uint8_t* idx, size_t plane,
                                       const std::vector<uint8_t>& gct,
                                       uint32_t w, uint32_t h) {
    std::vector<uint8_t> out;
    out.insert(out.end(), {'G', 'I', 'F', '8', '7', 'a'});
    out.push_back(uint8_t(w & 0xff)); out.push_back(uint8_t(w >> 8));
    out.push_back(uint8_t(h & 0xff)); out.push_back(uint8_t(h >> 8));
    out.push_back(0x87); out.push_back(0xff); out.push_back(0x00);
    out.insert(out.end(), gct.begin(), gct.end());
    out.push_back(0x2c);
    out.push_back(0); out.push_back(0); out.push_back(0); out.push_back(0);
    out.push_back(uint8_t(w & 0xff)); out.push_back(uint8_t(w >> 8));
    out.push_back(uint8_t(h & 0xff)); out.push_back(uint8_t(h >> 8));
    out.push_back(0x07);
    out.push_back(8);
    // LSB-first packer into 255-byte sub-blocks (same as the real one).
    std::vector<uint8_t> blk;
    uint32_t acc = 0; int nb = 0;
    auto put = [&](uint32_t code, int wd) {
        acc |= (code & ((1u << wd) - 1)) << nb; nb += wd;
        // Packing is IDENTICAL to the real encoder (flush at 255 INSIDE the
        // byte loop) so the width law below is the ONLY difference; otherwise
        // this pin would fail for a packing reason and prove nothing.
        while (nb >= 8) {
            blk.push_back(uint8_t(acc & 0xff)); acc >>= 8; nb -= 8;
            if (blk.size() == 255) {
                out.push_back(255);
                out.insert(out.end(), blk.begin(), blk.end());
                blk.clear();
            }
        }
    };
    std::vector<uint32_t> slot(8192, 0), code(8192, 0);
    auto keyf = [](uint32_t p, uint8_t s) { return ((p << 8) | s) + 1; };
    auto mix = [&](uint32_t p, uint8_t s) {
        uint32_t k = keyf(p, s); k ^= k >> 15; k *= 0x2545f491u; k ^= k >> 15;
        return k & 8191u;
    };
    int wd = 9;
    uint32_t next = 258;
    put(256, wd);
    uint32_t cur = idx[0];
    for (size_t i = 1; i < plane; ++i) {
        const uint8_t c = idx[i];
        uint32_t f = UINT32_MAX;
        for (uint32_t j = mix(cur, c); slot[j]; j = (j + 1) & 8191)
            if (slot[j] == keyf(cur, c)) { f = code[j]; break; }
        if (f != UINT32_MAX) { cur = f; continue; }
        // EARLY CHANGE: grow BEFORE the emit when the code being emitted needs
        // the wider width. This is the giflib convention and NOT the vendor's.
        if (int(cur) >= (1 << wd) && wd < 12) ++wd;
        put(cur, wd);   // the mutate: width applied AT the emit, not after
        uint32_t j = mix(cur, c);
        while (slot[j]) j = (j + 1) & 8191;
        slot[j] = keyf(cur, c); code[j] = next++;
        if (next > 4095u) { put(256, wd); wd = 9; next = 258;
                            std::fill(slot.begin(), slot.end(), 0u); }
        cur = c;
    }
    put(cur, wd);
    put(257, wd);
    if (nb) blk.push_back(uint8_t(acc & 0xff));
    if (!blk.empty()) { out.push_back(uint8_t(blk.size()));
                       out.insert(out.end(), blk.begin(), blk.end()); }
    out.push_back(0x00);
    out.push_back(0x3b);
    return out;
}

}  // namespace

// THE HEADER, byte for byte, in the vendor's order. Values cited at
// docs/re/_wip_tALTCHORDG.md F8 (payload 0x35fa1..0x36038, 0x35db6, 0x35e6b,
// 0x3605e) and re-measured this iteration by scripts/tALTCHORDG_PORT_probe.py
// (DS+0x1b88 = "GIF87a\0", DS+0x1b8f = "scr%03d.gif", self-test DS+0x1ca1 ==
// "abres%02d" PASS).
TEST(gifport_header_matches_the_vendor_byte_for_byte) {
    std::vector<uint8_t> gct;
    af::gifCubePalette(&gct);
    const std::vector<uint8_t> plane(640 * 480, 3);
    std::vector<uint8_t> out;
    std::string err;
    if (!af::gifEncodeFrame(plane.data(), gct.data(), 640, 480, &out, &err)) {
        CHECK(!"encode failed");
        std::printf("    (bail: %s)\n", err.c_str());
        return;
    }
    CHECK(out.size() > 13 + 768 + 10);
    CHECK(std::memcmp(out.data(), "GIF87a", 6) == 0);          // 0x35fa1 memcpy
    CHECK(out[6] == 0x80 && out[7] == 0x02);                   // 0x35fba w=0x280
    CHECK(out[8] == 0xe0 && out[9] == 0x01);                   // 0x35fc3 h=0x1e0
    CHECK(out[10] == 0x87);                                    // 0x35fcc packed
    CHECK(out[11] == 0xff);                                    // 0x35fd1 bg
    CHECK(out[12] == 0x00);                                    // 0x35fd8 reserved
    CHECK(out[13] == gct[0] && out[780] == gct[767]);          // 768-byte GCT
    CHECK(out[781] == 0x2c);                                   // 0x3600f separator
    CHECK(out[782] == 0 && out[783] == 0);                     // left 0
    CHECK(out[784] == 0 && out[785] == 0);                     // top 0
    CHECK(out[786] == 0x80 && out[787] == 0x02);               // 0x36026 w
    CHECK(out[788] == 0xe0 && out[789] == 0x01);               // 0x3602f h
    CHECK(out[790] == 0x07);                                   // 0x36038 packed
    CHECK(out[791] == 0x08);                          // 0x35db6 LZW min code 8
    // Trailer LAST, immediately after the sub-block terminator (0x35e6b then
    // 0x3605e): a solid-colour plane compresses hard, so the stream is short.
    CHECK(out.back() == 0x3b);
    CHECK(out[out.size() - 2] == 0x00);
}

// THE ROUND TRIP IS THE PIN. The port's decoder pins its code-width law
// against the VENDOR's own asset (test_gif_t390_full_plane_pins, PIL reference
// plane), so encoder->decoder identity proves the encoder follows the same law
// the vendor's writer does — without needing a vendor scr*.gif to compare
// pixels against (which the port can never produce: no index plane, F9).
TEST(gifport_roundtrips_a_synthetic_plane) {
    std::vector<uint8_t> gct;
    af::gifCubePalette(&gct);
    const auto plane = synthPlane(640, 60);  // 38400 px: crosses 258/512/1024
    std::vector<uint8_t> out;
    std::string err;
    if (!af::gifEncodeFrame(plane.data(), gct.data(), 640, 60, &out, &err)) {
        CHECK(!"encode failed");
        std::printf("    (bail: %s)\n", err.c_str());
        return;
    }
    af::GifFrame fr;
    std::string derr;
    if (!af::gifDecodeFrame(out.data(), out.size(), &fr, &derr)) {
        CHECK(!"decode of our own file failed");
        std::printf("    (bail: %s)\n", derr.c_str());
        return;
    }
    CHECK(fr.width == 640);
    CHECK(fr.height == 60);
    CHECK(fr.gct == gct);
    CHECK(fr.indices.size() == plane.size());
    size_t firstBad = SIZE_MAX;
    for (size_t i = 0; i < plane.size() && firstBad == SIZE_MAX; ++i)
        if (fr.indices[i] != plane[i]) firstBad = i;
    CHECK(firstBad == SIZE_MAX);
    if (firstBad != SIZE_MAX)
        std::printf("    (first differing index at %zu: got %u want %u)\n",
                    firstBad, fr.indices[firstBad], plane[firstBad]);
}

// THE MUTATION PIN: the textbook "early change" width law — grow BEFORE the
// emit instead of the vendor's AFTER (fn 0x1f5114: emit 0x35d09, inc 0x35d15,
// cmp 0x35d30) — MUST NOT survive this suite. It produces a file this project's
// decoder reads WRONG (or refuses). If this test ever passes, the round-trip
// test above is not pinning the law and neither file is evidence.
TEST(gifport_early_change_encoder_would_desync) {
    std::vector<uint8_t> gct;
    af::gifCubePalette(&gct);
    const auto plane = synthPlane(640, 60);
    const auto bad = encodeEarlyChange(plane.data(), plane.size(), gct, 640, 60);
    af::GifFrame fr;
    std::string derr;
    const bool ok = af::gifDecodeFrame(bad.data(), bad.size(), &fr, &derr);
    bool identical = ok && fr.indices.size() == plane.size();
    if (identical)
        identical = std::memcmp(fr.indices.data(), plane.data(),
                                plane.size()) == 0;
    CHECK(!identical);
    if (identical)
        std::printf("    (MUTATION SURVIVED: early-change encoder round-trips)"
                    "\n");
    else
        std::printf("    mutation killed: %s\n",
                    ok ? "plane differs" : derr.c_str());
}

// The vendor's own plane, re-encoded by the port and read back. This is the
// closest thing to a vendor witness available: the INDEX SEQUENCE of a file the
// vendor's own writer produced, round-tripped through the port's writer and the
// port's decoder. Skips (not fails) without the user-supplied data.
TEST(gifport_roundtrips_the_vendor_plane) {
    REQUIRE_DATA();
    af::GifFrame src;
    std::string serr;
    const std::string path = kRepo + "/extracted/ascend01/data/0opening.gif";
    if (!af::gifDecodeFile(path, &src, &serr)) {
        CHECK(!"vendor gif unreadable");
        std::printf("    (bail: %s)\n", serr.c_str());
        return;
    }
    std::vector<uint8_t> out;
    std::string err;
    if (!af::gifEncodeFrame(src.indices.data(), src.gct.data(), src.width,
                            src.height, &out, &err)) {
        CHECK(!"encode of the vendor plane failed");
        std::printf("    (bail: %s)\n", err.c_str());
        return;
    }
    af::GifFrame back;
    std::string derr;
    if (!af::gifDecodeFrame(out.data(), out.size(), &back, &derr)) {
        CHECK(!"re-decode of the vendor plane failed");
        std::printf("    (bail: %s)\n", derr.c_str());
        return;
    }
    CHECK(back.width == src.width);
    CHECK(back.height == src.height);
    CHECK(back.indices.size() == src.indices.size());
    size_t firstBad = SIZE_MAX;
    for (size_t i = 0; i < src.indices.size() && firstBad == SIZE_MAX; ++i)
        if (back.indices[i] != src.indices[i]) firstBad = i;
    CHECK(firstBad == SIZE_MAX);
    if (firstBad != SIZE_MAX)
        std::printf("    (first differing index at %zu: got %u want %u)\n",
                    firstBad, back.indices[firstBad], src.indices[firstBad]);
    // Determinism: encoding the same plane twice gives byte-identical files,
    // so two presses of Alt-G on an unchanged frame cannot differ.
    std::vector<uint8_t> again;
    std::string aerr;
    CHECK(af::gifEncodeFrame(src.indices.data(), src.gct.data(), src.width,
                             src.height, &again, &aerr));
    CHECK(again == out);
}

// THE COUNTER LAW (vendor: read DS+0x2b21e0 at 0x36048 BEFORE the write,
// `inc` at 0x360cd AFTER the write+close): first press = scr000.gif, and a
// FAILED write does not burn a number.
TEST(gifport_shot_name_and_counter_law) {
    using ascend::ui::altChordShotAdvance;
    using ascend::ui::altChordShotName;
    CHECK(altChordShotName(0) == "scr000.gif");
    CHECK(altChordShotName(1) == "scr001.gif");
    CHECK(altChordShotName(42) == "scr042.gif");
    CHECK(altChordShotName(999) == "scr999.gif");
    // %03d is a MINIMUM field width, not a modulus: the vendor pushes the raw
    // dword (0x3604e) into "scr%03d.gif", so 1000 names scr1000.gif.
    CHECK(altChordShotName(1000) == "scr1000.gif");
    // Success advances; failure does NOT (the increment sits after the write).
    CHECK(altChordShotAdvance(true, 0) == 1u);
    CHECK(altChordShotAdvance(false, 0) == 0u);
    CHECK(altChordShotAdvance(false, 7) == 7u);
    CHECK(altChordShotAdvance(true, 7) == 8u);
}

// The palette is the port's OWN choice (named delta F9/F11 — the vendor's GCT
// is its VGA DAC scaled `imul 0xff / idiv 0x3f`, which the port has no access
// to). It is still pinned so it cannot drift silently, and so the quantiser's
// two candidate families (cube vertex / grey ramp) hit their own levels exactly.
TEST(gifport_palette_is_the_port_cube_and_grey_ramp) {
    std::vector<uint8_t> g;
    af::gifCubePalette(&g);
    CHECK(g.size() == 768);  // the vendor's packed byte 0x87 demands 256
    // Cube: index = 36*qr + 6*qg + qb, level q*51.
    CHECK(g[0] == 0 && g[1] == 0 && g[2] == 0);            // idx 0
    CHECK(g[215 * 3] == 255 && g[215 * 3 + 1] == 255 &&
          g[215 * 3 + 2] == 255);                           // idx 215
    // index 36 = qr=1,qg=0,qb=0 -> level 1*51 = 51 on RED only.
    CHECK(g[36 * 3] == 51 && g[36 * 3 + 1] == 0 && g[36 * 3 + 2] == 0);
    // Grey ramp 216..255, black..white, monotonic.
    CHECK(g[216 * 3] == 0 && g[216 * 3 + 1] == 0 && g[216 * 3 + 2] == 0);
    CHECK(g[255 * 3] == 255 && g[255 * 3 + 1] == 255 && g[255 * 3 + 2] == 255);
    for (int k = 1; k < 40; ++k)
        CHECK(g[(216 + k) * 3] > g[(215 + k) * 3]);
    // The quantiser lands pure colours on their own entry exactly. Memory
    // order is SDL_PIXELFORMAT_ARGB8888 little-endian = B,G,R,A in bytes, so
    // {0,0,255,255} is RED (r=255), not blue.
    const uint8_t px[] = {0, 0, 255, 255,     255, 0, 0, 255,
                          0, 255, 0, 255,     255, 255, 255, 255,
                          0, 0, 0, 255,       128, 128, 128, 255};
    uint8_t idx[6] = {0};
    af::gifQuantiseArgb(px, 6, g, idx);
    CHECK(idx[0] == 180);            // red   = 36*5 + 6*0 + 0 -> (255,0,0)
    CHECK(idx[1] == 5);                // blue  = 36*0 + 6*0 + 5 -> (0,0,255)
    CHECK(idx[2] == 30);               // green = 36*0 + 6*5 + 0 -> (0,255,0)
    CHECK(idx[3] == 215);            // white: cube 215 and grey 255 tie, low wins
    CHECK(idx[4] == 0);              // black: cube 0 and grey 216 tie, low wins
    CHECK(idx[5] == 236);            // mid grey (128) -> ramp step 20 (level 131)
}
