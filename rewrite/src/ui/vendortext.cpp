// SPDX-License-Identifier: GPL-3.0-or-later
// VendorText implementation — moved verbatim out of ui.cpp (t385) so the
// title-screen loop (title.cpp) and the campaign loop share ONE renderer.
// Laws + citations live in ui_internal.h / docs/re/fnt.md.
#include "ui/ui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>  // tPF6-CPU blit texture cache

#include "ui/mapchrome.h"  // t415: textureColourAt (the chrome page law)
#include "game/camsave.h"  // tP10-LOAD: readCampaignSaveHeader (load-pick
                           // validation — the same header the restore uses)
#include "ui/raceintro.h"
#include "ui/teamblock_law.h"  // tSYSSCR-9i: ship-row team-block tables

namespace ascend::ui {

bool VendorText::buildFace(SDL_Renderer* r, const ascend::formats::Font& f,
                           Face* out, std::string* err) {
    out->h = f.height();
    int total = 1;
    for (int i = 0; i < ascend::formats::Font::kGlyphCount; i++) {
        out->gx[i] = total;
        out->gw[i] = int(f.glyph(i).width);
        total += out->gw[i] + 1;  // 1px gutter, NEAREST sampling anyway
    }
    std::vector<uint32_t> px(size_t(total) * out->h, 0x00000000u);
    for (int i = 0; i < ascend::formats::Font::kGlyphCount; i++) {
        const auto& g = f.glyph(i);
        for (int y = 0; y < out->h; y++)
            for (uint32_t x = 0; x < g.width; x++)
                if (g.px[size_t(y) * g.width + x] != 0xFF)  // 0xFF = bg [fnt.md]
                    px[size_t(y) * total + out->gx[i] + x] = 0xFFFFFFFFu;
    }
    out->tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888,
                                 SDL_TEXTUREACCESS_STATIC, total, out->h);
    if (!out->tex) {
        *err = std::string("atlas: ") + SDL_GetError();
        return false;
    }
    SDL_SetTextureBlendMode(out->tex, SDL_BLENDMODE_BLEND);
    SDL_UpdateTexture(out->tex, nullptr, px.data(), total * int(sizeof(uint32_t)));
    return true;
}

bool VendorText::load(SDL_Renderer* r, const std::string& root, std::string* err) {
    const std::string smPath = root + "/extracted/ascend01/data/smfont.fnt";
    const std::string bigPath = root + "/extracted/ascend01/data/bigfont.fnt";
    if (!sm.load(smPath, err)) return false;
    if (!big.load(bigPath, err)) return false;
    if (!buildFace(r, sm, &smFace, err)) return false;
    if (!buildFace(r, big, &bigFace, err)) return false;
    return true;
}

void VendorText::draw(SDL_Renderer* r, int x, int y, const std::string& s,
                      bool large, SDL_Color c) {
    if (s.empty()) return;
    Face& fa = large ? bigFace : smFace;
    SDL_SetTextureColorMod(fa.tex, c.r, c.g, c.b);
    for (unsigned char ch : s) {
        // Vendor fonts define codes 0..127 only (docs/re/fnt.md). CP437
        // high bytes in event text render as a space-width gap, not UB.
        const int gw = ch < ascend::formats::Font::kGlyphCount
                           ? fa.gw[ch]
                           : fa.gw[' '];
        if (gw > 0 && ch < ascend::formats::Font::kGlyphCount) {
            // Whole-glyph clipping at the display edge: a half-drawn
            // glyph reads as corruption; a missing one reads as wrap.
            if (x + gw > kDisplayW) break;
            SDL_Rect src{fa.gx[ch], 0, gw, fa.h};
            SDL_Rect dst{x, y, gw, fa.h};
            SDL_RenderCopy(r, fa.tex, &src, &dst);
        }
        x += gw;  // advance == width [verified, fnt.md]
    }
}

int VendorText::width(const std::string& s, bool large) const {
    const Face& fa = large ? bigFace : smFace;
    int w = 0;
    for (unsigned char ch : s)
        w += ch < ascend::formats::Font::kGlyphCount ? fa.gw[ch] : fa.gw[' '];
    return w;
}

void VendorText::release() {
    if (smFace.tex) SDL_DestroyTexture(smFace.tex), smFace.tex = nullptr;
    if (bigFace.tex) SDL_DestroyTexture(bigFace.tex), bigFace.tex = nullptr;
}

// ---- t388 shared chrome helpers (declared in ui_internal.h) ---------------
// Moved verbatim out of title.cpp's anonymous namespace so the campaign loop
// (ui.cpp) can draw vendor chrome with the SAME semantics as the title loop.
//
// blitShape: decode a .shp record's palette-index plane and upload it as an
// ARGB texture, honouring the vendor's untouched-destination semantics
// (formats/shp.h: skipped/clamped pixels keep the destination). Mask law:
// decode twice into two differently-prefilled buffers and diff — a pixel that
// decodes identically from both prefills was WRITTEN; one that differs was
// skipped, so it gets alpha 0 and the backdrop shows through. Mechanical, no
// guessed transparent index value.
//
// PALETTE [t398 CLOSED]: chrome indices render through DATA\game.pal — the
// exe loads it by name (payload 0x83579/0x84207) and every pixel of the
// pinned in-game refcap shots lies inside it under the DOSBox 6->8-bit
// conversion, while the title screen sits at 8.79% (different palette, the
// t386 TSV). 1starmap k3/k4/k5 register at the cited kRail rects through it
// (mean |RGB diff| 3..6/765). formats/gamepal.h carries the law. If the file
// is unavailable the ramp remains, with a one-time printed degradation line
// (silent-degrade law: never abort the frame loop over a palette).
static ascend::formats::GamePalette g_chromePal;

// tPF6-CPU BLIT TEXTURE CACHE (D34 "orbital squares still smash the CPU to
// hover"; law docs/re/ui-runtime.md + _wip_tPF6CPU.md P3). MEASURED: hover
// floods do NOT add draw calls (blit volume flat 800->870/s) — they add
// FULL repaints, and every blit used to re-run THREE full RLE walks (the
// t411 transparent-skip probe decodes twice more) + per-pixel ARGB
// composition + SDL_CreateTexture/UpdateTexture/DestroyTexture churn per
// frame. The vendor keeps the whole .cob pool resident (OQ-004 CLOSED: "the
// cache is verbatim whole-library") and its blit reads resident pixels, so
// caching the composed texture is the FAITHFUL direction, not a deviation.
// Key = (library identity, record, composition mode + its params, palette
// readiness). Textures belong to the renderer that created them: the title
// <-> campaign eject loop recreates renderers (tESC-1), so releaseBlitCache()
// runs before EVERY SDL_DestroyRenderer site AND every lookup re-verifies
// the owner renderer (belt-and-braces against a missed site).
struct BlitCacheKey {
    const void* lib;
    int rec;
    int mode;  // 0 circular/scaled, 1 palswap, 2 palramp, 3 scaleF
    int a, b;  // mode params (clipR / from,to / family / round(scale*1000),0)
    bool pal;  // g_chromePal.ready() baked into the composed pixels
    bool operator<(const BlitCacheKey& o) const {
        if (lib != o.lib) return lib < o.lib;
        if (rec != o.rec) return rec < o.rec;
        if (mode != o.mode) return mode < o.mode;
        if (a != o.a) return a < o.a;
        if (b != o.b) return b < o.b;
        return pal < o.pal;
    }
};
static std::map<BlitCacheKey, SDL_Texture*> g_blitCache;
static SDL_Renderer* g_blitCacheOwner = nullptr;

void releaseBlitCache() {
    for (auto& kv : g_blitCache) SDL_DestroyTexture(kv.second);
    g_blitCache.clear();
    g_blitCacheOwner = nullptr;
}

// Lookup for one composition call: returns the cached texture (already
// updated + blend-mode-set) or nullptr on miss (caller composes and calls
// blitCacheStore). Drops the whole cache first if the renderer changed.
static SDL_Texture* blitCacheGet(SDL_Renderer* ren, const void* lib, int rec,
                                 int mode, int a, int b) {
    if (g_blitCacheOwner != ren) {
        releaseBlitCache();
        g_blitCacheOwner = ren;
    }
    const auto it = g_blitCache.find(
        BlitCacheKey{lib, rec, mode, a, b, g_chromePal.ready()});
    return it == g_blitCache.end() ? nullptr : it->second;
}
static void blitCacheStore(SDL_Renderer* ren, const void* lib, int rec,
                           int mode, int a, int b, SDL_Texture* tex) {
    g_blitCache[BlitCacheKey{lib, rec, mode, a, b, g_chromePal.ready()}] =
        tex;
}

bool loadChromePalette(const std::string& dataRoot) {
    // Once per process: the title loop and the campaign loop both call this;
    // the data root never changes mid-session, and the diagnostic line prints
    // exactly once either way.
    static bool attempted = false;
    if (attempted) return g_chromePal.ready();
    attempted = true;
    std::string err;
    if (g_chromePal.load(dataRoot + "/extracted/ascend01/data/game.pal",
                         &err)) {
        std::printf("ui palette: game.pal (256 entries, 6->8 bit)\n");
        return true;
    }
    std::printf("ui palette: %s (degraded: greyscale ramp)\n", err.c_str());
    return false;
}

uint32_t chromePaletteArgb(int index) {
    if (!g_chromePal.ready()) return 0xFF808080u;
    return g_chromePal.argb(index & 0xff);
}

bool blitShape(SDL_Renderer* ren, const ascend::formats::ShapeLibrary& lib,
               int rec, int x, int y) {
    return blitShapeScaled(ren, lib, rec, x, y, 1);
}

// t414: blitShape at scale WITH an optional circular clip (clipR > 0
// discards scaled pixels outside radius clipR about the rect centre; 0 =
// no clip). Definition below; header law in ui_internal.h.
bool blitShapeCircular(SDL_Renderer* ren,
                       const ascend::formats::ShapeLibrary& lib, int rec,
                       int x, int y, int scale, int clipR);

bool blitShapeScaled(SDL_Renderer* ren,
                     const ascend::formats::ShapeLibrary& lib, int rec,
                     int x, int y, int scale) {
    return blitShapeCircular(ren, lib, rec, x, y, scale, 0);
}

// tRS-V2p: fractional-scale ANCHORED blit (header law in ui_internal.h;
// research.md S9(a)/(c)). Decode/alpha path identical to
// blitShapeCircular; only the destination-rect composition differs: the
// passed point is the vendor ANCHOR and the record's signed bbox scales
// WITH the picture, so a centred-bbox record stays centred at q/20.
bool blitShapeScaleF(SDL_Renderer* ren,
                     const ascend::formats::ShapeLibrary& lib, int rec,
                     int x, int y, double scale) {
    if (!(scale > 0.0)) return false;  // refuse, never clamp-to-visible
    // tPF6-CPU: cached composed texture (key mode 3, a = scale millis).
    if (SDL_Texture* ct = blitCacheGet(ren, &lib, rec, 3,
                                       int(std::lround(scale * 1000.0)), 0)) {
        const auto& cr = lib.record(rec);
        SDL_Rect cdst{
            x + int(std::lround(scale * double(cr.left))),
            y + int(std::lround(scale * double(cr.top))),
            std::max(1, int(std::lround(scale * double(cr.width)))),
            std::max(1, int(std::lround(scale * double(cr.height))))};
        SDL_RenderCopy(ren, ct, nullptr, &cdst);
        return true;
    }
    std::vector<uint8_t> a, b;
    if (!lib.decode(rec, a) || a.empty()) return false;
    b = a;
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return false;
    const auto& r = lib.record(rec);
    std::vector<uint32_t> argb(a.size());
    for (size_t k = 0; k < a.size(); k++) {
        const uint8_t idx = a[k];
        uint32_t rgb;
        if (g_chromePal.ready()) {
            rgb = g_chromePal.argb(idx) & 0x00FFFFFFu;
        } else {
            const uint32_t lum = 40u + (uint32_t(idx) * 185u) / 255u;
            rgb = (lum << 16) | (lum << 8) | lum;
        }
        const uint32_t alpha = a[k] == b[k] ? 0xFF000000u : 0x00000000u;
        argb[k] = alpha | rgb;
    }
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC,
                                         int(r.width), int(r.height));
    if (!tex) return false;
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);  // t411 law
    SDL_UpdateTexture(tex, nullptr, argb.data(),
                      int(r.width) * int(sizeof(uint32_t)));
    // Anchor-composed rect: bbox corner AND extents both scale (the vendor
    // scales the whole source polygon, corners included — 0x5d5a1's 5-pt
    // project per _wip_tRSV2 P2).
    SDL_Rect dst{
        x + int(std::lround(scale * double(r.left))),
        y + int(std::lround(scale * double(r.top))),
        std::max(1, int(std::lround(scale * double(r.width)))),
        std::max(1, int(std::lround(scale * double(r.height))))};
    SDL_RenderCopy(ren, tex, nullptr, &dst);  // NEAREST (SDL default)
    blitCacheStore(ren, &lib, rec, 3, int(std::lround(scale * 1000.0)), 0,
                   tex);  // tPF6-CPU: cache instead of destroy
    return true;
}

// t414: the vendor's race-list portraits are CIRCULAR ART clipped to the
// ring (measured on the user original — 2x crop native-vision read: disc +
// ring, no square corners; docs/re/_wip_t414.md S2e). clipR > 0 discards
// every source pixel whose scaled centre falls outside a circle of that
// radius about the scaled rect's centre (alpha 0 -> BLEND skips it, the
// same skip-dst-untouched semantics as a TRANSPARENT-SKIP stream pixel).
bool blitShapeCircular(SDL_Renderer* ren,
                       const ascend::formats::ShapeLibrary& lib, int rec,
                       int x, int y, int scale, int clipR) {
    if (scale < 1) scale = 1;  // refuse-not-clamp applies to the FRAME,
                               // never to the draw scale (a 0-scale blit
                               // would be an invisible no-op at best)
    // tPF6-CPU: cached composed texture (key mode 0, a = clipR, b = scale).
    // The composed pixels depend on (lib,rec,scale,clipR,palette) ONLY — the
    // destination position is NOT part of the key (scale IS: the clip maths
    // and the texture dims both track it).
    if (SDL_Texture* ct = blitCacheGet(ren, &lib, rec, 0, clipR, scale)) {
        const auto& cr = lib.record(rec);
        SDL_Rect cdst{x, y, int(cr.width) * scale, int(cr.height) * scale};
        SDL_RenderCopy(ren, ct, nullptr, &cdst);
        return true;
    }
    std::vector<uint8_t> a, b;
    if (!lib.decode(rec, a) || a.empty()) return false;
    b = a;
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return false;
    const auto& r = lib.record(rec);
    std::vector<uint32_t> argb(a.size());
    // t414 circular clip: source pixel (sx,sy) centre in scaled destination
    // coords is (sx+0.5)*scale from the rect left; clip about the rect
    // centre (W*scale/2, H*scale/2).
    const double halfW = double(r.width) * scale / 2.0;
    const double halfH = double(r.height) * scale / 2.0;
    const long clipR2 = long(clipR) * long(clipR);
    for (size_t k = 0; k < a.size(); k++) {
        const uint8_t idx = a[k];
        uint32_t rgb;
        if (g_chromePal.ready()) {
            rgb = g_chromePal.argb(idx) & 0x00FFFFFFu;
        } else {
            const uint32_t lum = 40u + (uint32_t(idx) * 185u) / 255u;
            rgb = (lum << 16) | (lum << 8) | lum;
        }
        uint32_t alpha = a[k] == b[k] ? 0xFF000000u : 0x00000000u;
        if (clipR > 0 && alpha != 0) {
            const double dx = (double(k % r.width) + 0.5) * scale - halfW;
            const double dy = (double(k / r.width) + 0.5) * scale - halfH;
            if (dx * dx + dy * dy > double(clipR2)) alpha = 0x00000000u;
        }
        argb[k] = alpha | rgb;
    }
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC,
                                         int(r.width), int(r.height));
    if (!tex) return false;
    // t411 TRANSPARENCY LAW [measured]: SDL_CreateTexture defaults the
    // blend mode to NONE, which IGNORES the alpha byte — every .shp
    // TRANSPARENT-SKIP pixel (never written by walkRows, so it keeps the
    // 0xAA first-decode stuffer -> game.pal[170] (146,178,134) pale sage)
    // painted OPAQUE. Measured: 3340 px of exactly (146,178,134) across our
    // map screen's chrome zones (docs/re/_wip_t411.md F2) — the washed-out
    // digit faces / dial faces / rail bands defect. BLEND makes alpha 0
    // mean skip, matching the vendor blit (skip = dst untouched).
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_UpdateTexture(tex, nullptr, argb.data(),
                      int(r.width) * int(sizeof(uint32_t)));
    SDL_Rect dst{x, y, int(r.width) * scale, int(r.height) * scale};
    SDL_RenderCopy(ren, tex, nullptr, &dst);  // SDL default scale mode is
                                              // NEAREST (integer upscale)
    blitCacheStore(ren, &lib, rec, 0, clipR, scale,
                   tex);  // tPF6-CPU: cache instead of destroy
    return true;
}

// t425c: blitShape with one palette substitution on the colour path (see
// ui_internal.h for the measured law). Decodes twice exactly like
// blitShapeCircular (transparent-skip detection), then maps index `from`
// through game.pal entry `to`.
bool blitShapePalSwap(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, int from, int to) {
    // tPF6-CPU: cached composed texture (key mode 1, a=from, b=to).
    if (SDL_Texture* ct = blitCacheGet(ren, &lib, rec, 1, from, to)) {
        const auto& cr = lib.record(rec);
        SDL_Rect cdst{x, y, int(cr.width), int(cr.height)};
        SDL_RenderCopy(ren, ct, nullptr, &cdst);
        return true;
    }
    std::vector<uint8_t> a, b;
    if (!lib.decode(rec, a) || a.empty()) return false;
    b = a;
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return false;
    const auto& r = lib.record(rec);
    std::vector<uint32_t> argb(a.size());
    for (size_t k = 0; k < a.size(); k++) {
        const uint8_t idx = (int(a[k]) == from) ? uint8_t(to) : a[k];
        uint32_t rgb;
        if (g_chromePal.ready()) {
            rgb = g_chromePal.argb(idx) & 0x00FFFFFFu;
        } else {
            const uint32_t lum = 40u + (uint32_t(idx) * 185u) / 255u;
            rgb = (lum << 16) | (lum << 8) | lum;
        }
        const uint32_t alpha = a[k] == b[k] ? 0xFF000000u : 0x00000000u;
        argb[k] = alpha | rgb;
    }
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC,
                                         int(r.width), int(r.height));
    if (!tex) return false;
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);  // t411 law
    SDL_UpdateTexture(tex, nullptr, argb.data(),
                      int(r.width) * int(sizeof(uint32_t)));
    SDL_Rect dst{x, y, int(r.width), int(r.height)};
    SDL_RenderCopy(ren, tex, nullptr, &dst);
    blitCacheStore(ren, &lib, rec, 1, from, to,
                   tex);  // tPF6-CPU: cache instead of destroy
    return true;
}

// tNG-C CHIP RAMP LAW (see ui_internal.h for the citations). The vendor
// rewrites the four palette slots IN PLACE (0x53ee0) and blits; the port
// maps the four ink indices through the family ramp at decode time, which
// is the same ARGB result without mutating the shared palette.
int chipInkSlot(int family, int slot) {
    if (slot < 16 || slot > 19) return slot;  // navy 242 + strays: identity
    return slot + 4 * family;
}

bool blitShapePalRamp(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, int family) {
    // tPF6-CPU: cached composed texture (key mode 2, a = family).
    if (SDL_Texture* ct = blitCacheGet(ren, &lib, rec, 2, family, 0)) {
        const auto& cr = lib.record(rec);
        SDL_Rect cdst{x, y, int(cr.width), int(cr.height)};
        SDL_RenderCopy(ren, ct, nullptr, &cdst);
        return true;
    }
    std::vector<uint8_t> a, b;
    if (!lib.decode(rec, a) || a.empty()) return false;
    b = a;
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return false;
    const auto& r = lib.record(rec);
    std::vector<uint32_t> argb(a.size());
    for (size_t k = 0; k < a.size(); k++) {
        const uint8_t idx = uint8_t(chipInkSlot(family, int(a[k])));
        uint32_t rgb;
        if (g_chromePal.ready()) {
            rgb = g_chromePal.argb(idx) & 0x00FFFFFFu;
        } else {
            const uint32_t lum = 40u + (uint32_t(idx) * 185u) / 255u;
            rgb = (lum << 16) | (lum << 8) | lum;
        }
        const uint32_t alpha = a[k] == b[k] ? 0xFF000000u : 0x00000000u;
        argb[k] = alpha | rgb;
    }
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC,
                                         int(r.width), int(r.height));
    if (!tex) return false;
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);  // t411 law
    SDL_UpdateTexture(tex, nullptr, argb.data(),
                      int(r.width) * int(sizeof(uint32_t)));
    SDL_Rect dst{x, y, int(r.width), int(r.height)};
    SDL_RenderCopy(ren, tex, nullptr, &dst);
    blitCacheStore(ren, &lib, rec, 2, family, 0,
                   tex);  // tPF6-CPU: cache instead of destroy
    return true;
}

// tSYSSCR-9i TEAM-BLOCK TRANSLATED BLIT (ui/teamblock_law.h). The vendor's
// own-row ship painter installs a 256-byte team block into the static
// active-map buffer ds:0x8308 (0x5cf77: esi:=arg; edi:=0x8308; ecx:=0x40;
// rep movsd) and then blits through the TRANSLATING blitter 0x5cf96, whose
// inner loop reads the INSTALLED table: 0x5d1be..0x5d1c1 `al:=[src];
// al:=[eax+0x8308]; store` => SCREEN := TABLE[SOURCE] (direction verified in
// bytes, docs/re/_wip_tSYSSCR9i.md F1). Composition is blitShapeCircular at
// scale 1 with the palette index replaced by block[index] BEFORE the game.pal
// lookup; transparent-skip semantics unchanged (a[k]==b[k] marks written px).
// blockOffset = the [ds:0x48c33] block the vendor pushes (0x300/0x600/0x800/
// 0x1600, i.e. sysShipBlitBlockOffset); 0 or an unmeasured offset draws
// UNTRANSLATED (identity), which is the vendor's Raw arm (0x14f07 -> 0x5caac
// blits with whatever table is ambient — the port has no ambient-table model,
// so identity is the honest reading and reproduces the raw draw exactly).
// Keyed by OFFSET, never a pointer, so the tPF6-CPU cache key stays sound.
bool blitShapeIndexed(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, int blockOffset) {
    const uint8_t* table = ui::kShipTeamBlockTable(blockOffset);
    if (SDL_Texture* ct = blitCacheGet(ren, &lib, rec, 4, blockOffset, 0)) {
        const auto& cr = lib.record(rec);
        SDL_Rect cdst{x, y, int(cr.width), int(cr.height)};
        SDL_RenderCopy(ren, ct, nullptr, &cdst);
        return true;
    }
    std::vector<uint8_t> a, b;
    if (!lib.decode(rec, a) || a.empty()) return false;
    b = a;
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return false;
    const auto& r = lib.record(rec);
    std::vector<uint32_t> argb(a.size());
    for (size_t k = 0; k < a.size(); k++) {
        const uint8_t idx = table ? table[a[k]] : a[k];
        uint32_t rgb;
        if (g_chromePal.ready()) {
            rgb = g_chromePal.argb(idx) & 0x00FFFFFFu;
        } else {
            const uint32_t lum = 40u + (uint32_t(idx) * 185u) / 255u;
            rgb = (lum << 16) | (lum << 8) | lum;
        }
        const uint32_t alpha = a[k] == b[k] ? 0xFF000000u : 0x00000000u;
        argb[k] = alpha | rgb;
    }
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC,
                                         int(r.width), int(r.height));
    if (!tex) return false;
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);  // t411 law
    SDL_UpdateTexture(tex, nullptr, argb.data(),
                      int(r.width) * int(sizeof(uint32_t)));
    SDL_Rect dst{x, y, int(r.width), int(r.height)};
    SDL_RenderCopy(ren, tex, nullptr, &dst);
    blitCacheStore(ren, &lib, rec, 4, blockOffset, 0,
                   tex);  // tPF6-CPU: cache instead of destroy
    return true;
}

// t631-SHIPINPROG-B2 FLAT-PEN SILHOUETTE BLIT (law docs/re/_wip_t631SHIPINPROG.md
// S12/S15). The vendor's orbital BUILD-CELL ghost: 0x3c687..0x3c694 picks pen
// byte 242, or 150 when the slot is hovered (widget+0xac == cell); 0x76e30
// FILLS a 256-byte table with that pen replicated (ecx=0x100, call 0x7a0c0);
// 0x5cf77 installs it into the sticky active-map buffer ds:0x8308 (rep movsd
// 0x40 dwords, tSELGREY F11); the blit then runs with flags=1 (the TABLE
// path), so EVERY non-transparent source pixel renders as
// chromePaletteArgb(pen) — a flat silhouette of the FULL sprite at the SAME
// anchor and scale the real sprite later uses (the real sprite is blit #2 at
// the same anchor, clipped to the build progress). Composition is
// blitShapeScaleF's ANCHOR law (x,y = anchor; dest rect = anchor +
// scale*bbox, FUN_0005d5a1's corner map); transparent-skip semantics
// unchanged (a[k]==b[k] marks written px, t411).
bool blitShapeFlatPen(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, double scale, int pen) {
    if (!(scale > 0.0)) return false;  // refuse, never clamp-to-visible
    // Cache key mode 5 (0 circular/scaled, 1 palswap, 2 palramp, 3 scaleF,
    // 4 teamblock-indexed; 5 = flat pen), a = pen, b = scale millis.
    if (SDL_Texture* ct = blitCacheGet(ren, &lib, rec, 5, pen,
                                       int(std::lround(scale * 1000.0)))) {
        const auto& cr = lib.record(rec);
        SDL_Rect cdst{
            x + int(std::lround(scale * double(cr.left))),
            y + int(std::lround(scale * double(cr.top))),
            std::max(1, int(std::lround(scale * double(cr.width)))),
            std::max(1, int(std::lround(scale * double(cr.height))))};
        SDL_RenderCopy(ren, ct, nullptr, &cdst);
        return true;
    }
    std::vector<uint8_t> a, b;
    if (!lib.decode(rec, a) || a.empty()) return false;
    b = a;
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return false;
    const auto& r = lib.record(rec);
    const uint32_t penRgb = chromePaletteArgb(pen) & 0x00FFFFFFu;
    std::vector<uint32_t> argb(a.size());
    for (size_t k = 0; k < a.size(); k++)
        argb[k] = (a[k] == b[k]) ? (0xFF000000u | penRgb) : 0u;
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STATIC,
                                         int(r.width), int(r.height));
    if (!tex) return false;
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);  // t411 law
    SDL_UpdateTexture(tex, nullptr, argb.data(),
                      int(r.width) * int(sizeof(uint32_t)));
    SDL_Rect dst{
        x + int(std::lround(scale * double(r.left))),
        y + int(std::lround(scale * double(r.top))),
        std::max(1, int(std::lround(scale * double(r.width)))),
        std::max(1, int(std::lround(scale * double(r.height))))};
    SDL_RenderCopy(ren, tex, nullptr, &dst);
    blitCacheStore(ren, &lib, rec, 5, pen, int(std::lround(scale * 1000.0)),
                   tex);
    return true;
}

// The load screen (t387 windows, t388-reusable). Windows law: LOADSCREEN
// title strip (7,7)-(632,37) + LOADLIST interior (7,46)-(632,472). Rows come
// from listSaveSlots (supply-your-own dir ONLY) via the loadRowAt pitch law.
//
// tTITLE-LOAD-ART (D34: "the load game button has incorrect background art -
// another one of those 'not used anywhere, leave as a historical curiosity'
// pieces"): the 4loadgam.shp k0 blit this function used to attempt is REMOVED.
// The static record (docs/re/_wip_tTITLE.md F7) shows NO route by which the
// vendor engine loads it: states 2/4 have no TYPE-100 SHAPEFILE block in
// windows.txt (LOADSCREEN/LOADLIST re-read verbatim at game/ascend00.cob
// 0x2c2fe..0x2c3f0), and the winmgr lib table (payload 0x863a2..0x86450) lists
// 1starmap/3cfgnew/7racesel/8shipdes/9ENDGAME/12start/13negot/16battle/20res/
// 10status .tmp — no 2savegam, no 4loadgam. The t387 blit rested on a
// name-match guess; a guess is not a citation, so the backdrop is now a NAMED
// SEAM (vector chrome only) rather than art the record cannot support.
int runLoadScreen(SDL_Renderer* ren, VendorText& txt,
                  const std::string& dataRoot,
                  const std::vector<SaveSlot>& slots, bool saveMode,
                  const std::function<bool(int, std::string*)>& saveWriter,
                  const std::string& loadDir) {
    const SDL_Color kInk{235, 235, 235, 255};
    const SDL_Color kSelInk{255, 244, 160, 255};
    // tP9-SAVETITLE MEASURED CHROME (docs/re/_wip_tP9SAVETITLE.md W5-W7,
    // numpy over the banked vendor shots tTITLE-w-20261130-061828/20_save.png
    // + tTITLE-wl-20261130-063600/10_load_t1.png; W7 CORRECTION: those
    // captures carry the +40 y letterbox t426 named for the map refcaps —
    // png = screen + 40 — and every law below is stated in PORT screen
    // coordinates): CHROME FRAME = the screen-fixed Markov field (chrome.md
    // §1) on all four sides (margins x0..6/x633..639 measured PIXEL-IDENTICAL
    // to original-strategic-map.png: col x0 380/380 rows, x639 480/480; top
    // band rows 0..6 field-identical at x=300); MODE BAND = the LOADSCREEN
    // rect (7,7)-(632,37) solid game.pal 115 save (142,0,0) / 16 load
    // (0,85,40), caption white large centred; BEVEL rows 38..45 (the
    // SHAPEFRAME-7 widget frame, flat per-row reads; art = named seam); BODY
    // = flat navy 242 (12,32,48) over the LOADLIST interior with (36,56,60)
    // edge columns. Rows 473..479 were never captured (letterbox ate them);
    // the bottom chrome band is the t426 map law EXTENDED — named
    // extrapolation, not measurement.
    (void)dataRoot;  // no backdrop lib: W4/W6 MEASURED the body flat navy,
                     // the 2savegam/4loadgam art family is UNUSED (inverted
                     // band colours vs the live screens) — tTITLE.md F7.
    auto palCol = [](int idx) {
        const uint32_t a = chromePaletteArgb(idx);
        return SDL_Color{Uint8((a >> 16) & 0xff), Uint8((a >> 8) & 0xff),
                         Uint8(a & 0xff), 255};
    };
    std::printf("ui %s open slots=%zu backdrop=none chrome=measured (docs/re/"
                "_wip_tP9SAVETITLE.md W5)\n",
                saveMode ? "save" : "load", slots.size());
    std::fflush(stdout);

    // Bevel ramp rows below the band, measured at x=300 on BOTH shots
    // (identical save/load): screen y 38..45 (png 78..86 minus the +40
    // letterbox, W7).
    static const SDL_Color kBevelBelow[8] = {
        {85, 125, 125, 255}, {125, 182, 182, 255}, {125, 182, 182, 255},
        {85, 125, 125, 255}, {69, 105, 109, 255},  {48, 77, 81, 255},
        {56, 85, 89, 255},   {36, 56, 60, 255}};

    // The chrome (frame + bevels + body) is mode-independent: build it ONCE
    // as a static texture (the t417b statusPerimTex pattern), then each frame
    // blits chrome + paints only the mode-dependent band/caption/rows. The
    // guard destroys it on EVERY return path (the loop returns from five
    // places; a leaked texture per open would accumulate across screens).
    SDL_Texture* chromeTex = nullptr;
    struct TexGuard {
        SDL_Renderer* ren;
        SDL_Texture** tex;
        ~TexGuard() { if (*tex) SDL_DestroyTexture(*tex); }
    } texGuard{ren, &chromeTex};
    {
        chromeTex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                      SDL_TEXTUREACCESS_STATIC, kDisplayW,
                                      kDisplayH);
        if (chromeTex) {
            std::vector<uint32_t> px(size_t(kDisplayW) * kDisplayH, 0u);
            auto put = [&](int x, int y, uint32_t argb) {
                px[size_t(y) * kDisplayW + x] = argb;
            };
            // Chrome frame: the map-margin Markov field at the SAME screen
            // coords (chrome.md cross-screen identity — the two vendor
            // shots' margins are pixel-identical to the map's, so sampling
            // the same field at the same x columns reproduces them).
            for (int y = 0; y < kDisplayH; y++) {
                for (int x = 0; x <= 6; x++) {
                    const RGB c = textureColourAt(x, y);
                    put(x, y, 0xFF000000u | (uint32_t(c.r) << 16) |
                                  (uint32_t(c.g) << 8) | c.b);
                    const RGB c2 = textureColourAt(kDisplayW - 7 + x, y);
                    put(kDisplayW - 7 + x, y,
                        0xFF000000u | (uint32_t(c2.r) << 16) |
                            (uint32_t(c2.g) << 8) | c2.b);
                }
            }
            // Top band rows 0..6 (the map's own top chrome band, t426,
            // measured field-identical on this screen's shot at x=300) and
            // the bottom rows 473..479 (t426 law EXTENDED — never captured
            // on this screen; named extrapolation).
            for (int y = 0; y < kLoadBandTop; y++)
                for (int x = kLoadScreen.x0; x <= kLoadScreen.x1; x++) {
                    const RGB c = textureColourAt(x, y);
                    px[size_t(y) * kDisplayW + x] =
                        0xFF000000u | (uint32_t(c.r) << 16) |
                        (uint32_t(c.g) << 8) | c.b;
                }
            for (int y = kLoadList.y1 + 1; y < kDisplayH; y++)
                for (int x = kLoadScreen.x0; x <= kLoadScreen.x1; x++) {
                    const RGB c = textureColourAt(x, y);
                    px[size_t(y) * kDisplayW + x] =
                        0xFF000000u | (uint32_t(c.r) << 16) |
                        (uint32_t(c.g) << 8) | c.b;
                }
            // Bevel ramp rows 38..45 between the margins (x 7..632).
            for (int i = 0; i < 8; i++)
                for (int x = kLoadScreen.x0; x <= kLoadScreen.x1; x++)
                    put(x, kLoadBandBottom + 1 + i,
                        0xFF000000u | (uint32_t(kBevelBelow[i].r) << 16) |
                            (uint32_t(kBevelBelow[i].g) << 8) |
                            kBevelBelow[i].b);
            // Body: flat navy 242 with the (36,56,60) edge columns, the
            // LOADLIST interior (screen rows 46..472).
            const uint32_t navy = chromePaletteArgb(242);
            const uint32_t edge = 0xFF000000u | (36u << 16) | (56u << 8) | 60u;
            for (int y = kLoadRowTop; y <= kLoadList.y1; y++)
                for (int x = kLoadScreen.x0; x <= kLoadScreen.x1; x++)
                    put(x, y, x == kLoadScreen.x0 || x == kLoadScreen.x1
                                  ? edge
                                  : navy);
            SDL_UpdateTexture(chromeTex, nullptr, px.data(),
                              kDisplayW * int(sizeof(uint32_t)));
        }
    }

    int hover = -1;
    for (;;) {
        // Rows outside the frame paint black (the chrome texture covers the
        // frame itself; its alpha-0 interior lets the clear show through —
        // the body fill below covers the LOADLIST interior).
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        SDL_RenderClear(ren);
        if (chromeTex)
            SDL_RenderCopy(ren, chromeTex, nullptr, nullptr);
        else  // texture creation failed: flat fallbacks, never a blank screen
            SDL_RenderFillRect(ren, nullptr);
        // MODE BAND (the one state-dependent band): solid pal 115 save /
        // 16 load over the LOADSCREEN rect, caption centred white large.
        const SDL_Color band = palCol(saveMode ? kLoadBandPalSave
                                               : kLoadBandPalLoad);
        SDL_SetRenderDrawColor(ren, band.r, band.g, band.b, 255);
        SDL_Rect bandRect{kLoadScreen.x0, kLoadBandTop,
                          kLoadScreen.x1 - kLoadScreen.x0 + 1,
                          kLoadBandBottom - kLoadBandTop + 1};
        SDL_RenderFillRect(ren, &bandRect);
        const char* caption = saveMode ? "Save Game" : "Load Game";
        txt.draw(ren, (kDisplayW - txt.width(caption, true)) / 2,
                 kLoadBandTop + 8, caption, true,
                 SDL_Color{255, 255, 255, 255});
        if (slots.empty()) {
            txt.draw(ren, kLoadList.x0 + 8, kLoadRowTop + 2,
                     "No save slots: supply a saves dir (--saves DIR)", false,
                     kInk);
        }
        if (saveMode && !saveWriter) {  // honest on-screen state where NO
            // writer is installed: a COLD title has no game in progress to
            // serialise (tP9-SAVETITLE: the eject leg now arms a real writer;
            // this banner is the cold-title refusal, never silent).
            txt.draw(ren, kLoadList.x0 + 8, kLoadRowTop + 2 + 20,
                     "No game in progress to save", false, kInk);
        }
        for (int i = 0; i < int(slots.size()) && i < kLoadRowCap; i++) {
            const int ry = kLoadRowTop + i * kLoadRowPitch;
            const SaveSlot& s = slots[size_t(i)];
            // tLAUNCH-0ARGS: a virtual row (no file yet) reads "(empty)",
            // never "day N" — day is meaningless without a file, and the
            // row is a WRITE target for the save-mode writer.
            const std::string line =
                s.emptySlot ? s.name + "  (empty)"
                            : s.name + (s.torn ? "  (torn)"
                                               : "  day " + std::to_string(s.day));
            if (i == hover) {
                SDL_Rect hl{kLoadList.x0, ry,
                            kLoadList.x1 - kLoadList.x0 + 1, kLoadRowH};
                SDL_SetRenderDrawColor(ren, 40, 44, 66, 255);
                SDL_RenderFillRect(ren, &hl);
            }
            txt.draw(ren, kLoadList.x0 + 8, ry + 2, line, false,
                     i == hover ? kSelInk : kInk);
        }
        SDL_RenderPresent(ren);

        SDL_Event e;
        if (!SDL_WaitEvent(&e)) continue;
        if (e.type == SDL_QUIT) return kLoadQuit;
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
            std::printf("ui load cancel\n");
            std::fflush(stdout);
            return kLoadCancel;
        }
        if (e.type == SDL_MOUSEMOTION) {
            hover = loadRowAt(Pt{e.motion.x, e.motion.y}, int(slots.size()));
            continue;
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            const int idx = loadRowAt(Pt{e.button.x, e.button.y},
                                       int(slots.size()));
            if (idx < 0) continue;  // click in a gutter / outside: no-op
            if (saveMode) {
                // Vendor law (help savescr): a pick SAVES into the slot and
                // goes to the Galactic Display. tSHIPYARD-5-SAVE (D40
                // "commission-save-writer"): WITH a writer the pick WRITES the
                // slot and RETURNS the index (the caller resumes the campaign =
                // "take you to the Galactic Display"); a write FAILURE prints
                // the named reason and the screen stays open. WITHOUT a writer
                // (a COLD title with no game in progress since tP9-SAVETITLE —
                // the eject-leg title now carries one) the pick stays REFUSED
                // with the named reason, never silent, never faked.
                std::string werr;
                if (saveWriter && saveWriter(idx, &werr)) {
                    std::printf("ui save wrote %s\n",
                                slots[size_t(idx)].name.c_str());
                    std::fflush(stdout);
                    return idx;
                }
                std::printf("ui save refuse %s (%s)\n",
                            slots[size_t(idx)].name.c_str(),
                            saveWriter ? werr.c_str()
                                       : "no game in progress to save "
                                         "(tP9-SAVETITLE cold-title refusal)");
                std::fflush(stdout);
                continue;
            }
            std::string why;
            if (!loadPickAccepts(slots, idx, &why)) {
                std::printf("ui load refuse %s (%s)\n",
                            slots[size_t(idx)].name.c_str(), why.c_str());
                std::fflush(stdout);
                continue;  // refusal is not a cancel and never a clamp
            }
            // tP10-LOAD: with a load dir given, the pick is validated with
            // the SAME header the restore will use (readCampaignSaveHeader:
            // size + CSAV magic + version) BEFORE the screen closes. A
            // foreign file (a vendor .SAV ZIP, an autosave stub) is refused
            // IN PLACE like a torn slot — the player never exits to a
            // restore that must fail. Refusal-not-clamp, the t387 law.
            if (!loadDir.empty()) {
                const std::string path =
                    loadDir + "/" + slots[size_t(idx)].name;
                std::ifstream f(path, std::ios::binary);
                std::vector<uint8_t> bytes;
                bool ok = false;
                std::string herr = "cannot open";
                if (f) {
                    f.seekg(0, std::ios::end);
                    const std::streamsize n = f.tellg();
                    if (n >= 4) {
                        bytes.resize(size_t(n));
                        f.seekg(0);
                        f.read(reinterpret_cast<char*>(bytes.data()), n);
                        uint32_t day = 0;
                        ok = ascend::game::readCampaignSaveHeader(bytes, &day,
                                                                  &herr);
                    } else {
                        herr = "torn save (< 4 bytes)";
                    }
                }
                if (!ok) {
                    std::printf("ui load refuse %s (%s)\n",
                                slots[size_t(idx)].name.c_str(),
                                herr.c_str());
                    std::fflush(stdout);
                    continue;  // stays open; never exit to a doomed restore
                }
            }
            std::printf("ui load pick %s day %u\n", slots[size_t(idx)].name.c_str(),
                        slots[size_t(idx)].day);
            std::fflush(stdout);
            return idx;
        }
    }
}

// ---- t412/t415 race intro (docs/re/raceintro.h; law _wip_t412.md F3-F5
// + _wip_t415.md F1-F5) ------------------------------------------------------
// The vendor loads history.txt at scenario start (FUN_0002b48a) and draws
// the player species' block in THREE wells (decompile rects + screenshot
// census agree): header (7,7)-(632,37) emblem+name, right well
// (312,46)-(632,245) INTRO block white, body (7,261)-(632,465) TEXT(+gate)
// in race ink; the portrait lgrace k0 sits at (7,46) native. LGRACE is
// preloaded per race at boot (FUN_00023388: SMRACE/LGRACE/SMSHIP/DKSHIP
// registered per race byte, stride 0x1ee).
static void introWellLines(const std::vector<std::string>& paras,
                           int wrapPx, int charW,
                           std::vector<std::string>* out) {
    for (const auto& para : paras)
        for (auto& l : wrapIntroLine(para, wrapPx, charW))
            out->push_back(std::move(l));
}

BootState runRaceIntro(SDL_Renderer* ren, VendorText& txt,
                       const std::string& dataRoot, int specnum,
                       int atmosphere, const std::string& raceName) {
    std::ifstream f(dataRoot + "/extracted/ascend00/history.txt",
                    std::ios::binary);
    std::string history;
    if (f)
        history.assign(std::istreambuf_iterator<char>(f),
                       std::istreambuf_iterator<char>());
    IntroPanel panel;
    std::string err;
    const bool ok =
        f && buildIntroPanel(history, specnum, atmosphere, &panel, &err);
    std::printf("ui raceintro specnum %d atmosphere %d %s\n", specnum,
                atmosphere, ok ? "ok" : err.c_str());
    std::fflush(stdout);

    // Ink: game.pal[racebyte*4 + 0x13] (F4). kIntroRaceBytes is the static
    // table census; chromePaletteArgb degrades to grey with no palette.
    const int raceByte =
        (specnum >= 0 && specnum < 21) ? kIntroRaceBytes[specnum] : 0;
    const uint32_t argb = chromePaletteArgb(introPalIndex(raceByte));
    const SDL_Color ink{uint8_t((argb >> 16) & 0xff),
                        uint8_t((argb >> 8) & 0xff), uint8_t(argb & 0xff),
                        255};
    // Right-well ink [measured t415 F5]: white; the Ghidra colour
    // immediate 0xf3 == 243 decodes game.pal[243] = (252,252,252).
    const uint32_t whiteArgb = chromePaletteArgb(0xf3);
    const SDL_Color whiteInk{uint8_t((whiteArgb >> 16) & 0xff),
                             uint8_t((whiteArgb >> 8) & 0xff),
                             uint8_t(whiteArgb & 0xff), 255};
    // Frame ink [measured t415 F5]: (125,182,182) ~= game.pal[62].
    const uint32_t frameArgb = chromePaletteArgb(62);
    const SDL_Color frameInk{uint8_t((frameArgb >> 16) & 0xff),
                             uint8_t((frameArgb >> 8) & 0xff),
                             uint8_t(frameArgb & 0xff), 255};

    // Art: lgrace portrait (ascend02 data; refuse-once law) + raceflag
    // emblem (ascend01; the t401 crest class).
    ascend::formats::ShapeLibrary lgrace;
    {
        // t424b FIX: the old char[64] snprintf TRUNCATED long dataRoots at
        // 63 chars (".../extracted/ascend0" — witness t424b_intro_witness.sh
        // with the repo at a 63+ char path), so the portrait never loaded.
        const std::string lp = dataRoot + "/extracted/ascend02/data/lgrace" +
                               (specnum < 10 ? "0" : "") +
                               std::to_string(specnum < 0 ? 0 : specnum) +
                               ".shp";
        std::string aerr;
        if (!lgrace.load(lp, &aerr))
            std::printf("ui raceintro portrait refused: %s\n", aerr.c_str());
        std::fflush(stdout);
    }
    ascend::formats::ShapeLibrary raceflag;
    {
        std::string aerr;
        if (!raceflag.load(dataRoot + "/extracted/ascend01/data/raceflag.shp",
                           &aerr))
            std::printf("ui raceintro raceflag refused: %s\n", aerr.c_str());
        std::fflush(stdout);
    }

    // Wrap law (t415): right well kIntroRightWrap, body kIntroBodyWrap,
    // small face (pitch 13 measured; smfont h8). Honest truncation, count
    // printed once (no scroll driver — named seam).
    const int cw = txt.width("M", false);
    std::vector<std::string> rightLines, bodyLines;
    introWellLines(panel.introWell, kIntroRightWrap, cw, &rightLines);
    introWellLines(panel.textWell, kIntroBodyWrap, cw, &bodyLines);
    const int rightShown = std::min(int(rightLines.size()),
                                    kIntroRightMaxLines);
    const int bodyShown =
        std::min(int(bodyLines.size()), kIntroBodyMaxLines);
    if (int(rightLines.size()) > rightShown)
        std::printf("ui raceintro right truncated %d of %zu lines\n",
                    int(rightLines.size()) - rightShown, rightLines.size());
    if (int(bodyLines.size()) > bodyShown)
        std::printf("ui raceintro body truncated %d of %zu lines\n",
                    int(bodyLines.size()) - bodyShown, bodyLines.size());
    std::fflush(stdout);

    // t424b BACKGROUND LAW (docs/re/_wip_t424b.md F1) [measured boundary
    // census]: the bright chrome page covers ONLY the screen-fixed margins
    // OUTSIDE the outer frame (x0..6, x634..639, y0..6, y474..479); the
    // ENTIRE frame interior (7,7)-(633,473) — all three wells AND the gaps
    // between them — is the DARK speckle field (introSpeckleAt, F2 census).
    // The t415 "chrome page full-screen" reading was wrong: it produced the
    // D-report "background greyscale + text unreadable" (bright grey-teal
    // field, race ink with no contrast). ONE static texture, deterministic.
    static SDL_Texture* introPage = nullptr;
    if (!introPage) {
        introPage = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                      SDL_TEXTUREACCESS_STATIC, kDisplayW,
                                      kDisplayH);
        if (introPage) {
            std::vector<uint32_t> px(size_t(kDisplayW) * kDisplayH);
            for (int y = 0; y < kDisplayH; y++)
                for (int x = 0; x < kDisplayW; x++) {
                    const bool margin =
                        x <= 6 || x >= 634 || y <= 6 || y >= 474;
                    const RGB c = margin ? textureColourAt(x, y)
                                         : introSpeckleAt(x, y);
                    px[size_t(y) * kDisplayW + x] =
                        0xFF000000u | (uint32_t(c.r) << 16) |
                        (uint32_t(c.g) << 8) | uint32_t(c.b);
                }
            SDL_UpdateTexture(introPage, nullptr, px.data(),
                              kDisplayW * int(sizeof(uint32_t)));
        }
    }

    // Centred line helper (t415: both wells centre their lines).
    const auto drawCentred = [&](int x0, int x1, int y,
                                 const std::string& s, const SDL_Color& c) {
        if (s.empty()) return;
        const int w = txt.width(s, false);
        txt.draw(ren, x0 + ((x1 - x0) - w) / 2, y, s, false, c);
    };

    for (;;) {
        if (introPage)
            SDL_RenderCopy(ren, introPage, nullptr, nullptr);
        else {
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderClear(ren);
        }

        // FRAME (measured bright runs): outer rect + header divider + band
        // divider + vertical separator (TOP BAND ONLY — verified present
        // at y44..60 and y232..244, absent below y250).
        SDL_SetRenderDrawColor(ren, frameInk.r, frameInk.g, frameInk.b, 255);
        for (int t = 0; t < 2; t++) {  // 2-px-thick lines
            SDL_Rect top{kIntroFrameX0, kIntroFrameY0 + t,
                         kIntroFrameX1 - kIntroFrameX0 + 1, 1};
            SDL_Rect bot{kIntroFrameX0, kIntroFrameY1 - t,
                         kIntroFrameX1 - kIntroFrameX0 + 1, 1};
            SDL_Rect lft{kIntroFrameX0 + t, kIntroFrameY0, 1,
                         kIntroFrameY1 - kIntroFrameY0 + 1};
            SDL_Rect rgt{kIntroFrameX1 - t, kIntroFrameY0, 1,
                         kIntroFrameY1 - kIntroFrameY0 + 1};
            SDL_RenderFillRect(ren, &top);
            SDL_RenderFillRect(ren, &bot);
            SDL_RenderFillRect(ren, &lft);
            SDL_RenderFillRect(ren, &rgt);
        }
        {
            SDL_Rect hdr{kIntroFrameX0, kIntroHeaderDivY,
                         kIntroFrameX1 - kIntroFrameX0 + 1, 1};
            SDL_Rect band{kIntroFrameX0, kIntroBandDivY,
                          kIntroFrameX1 - kIntroFrameX0 + 1, 1};
            SDL_Rect sep{kIntroSepX, kIntroHeaderDivY + 1, 1,
                         kIntroBandDivY - kIntroHeaderDivY - 1};
            SDL_RenderFillRect(ren, &hdr);
            SDL_RenderFillRect(ren, &band);
            SDL_RenderFillRect(ren, &sep);
        }

        if (ok) {
            // Header: emblem (raceflag native 14x24 at (9,10)) + centred
            // "<Name>: <POWER>" in race ink (measured centre 319.4 == 320;
            // the "%s: " pool prefix is verified FUN_0002b48a).
            if (specnum >= 0 && specnum < raceflag.count())
                blitShape(ren, raceflag, specnum, kIntroEmblemX,
                          kIntroEmblemY);
            if (!panel.header.empty()) {
                const std::string h =
                    raceName.empty() ? panel.header : raceName + ": " + panel.header;
                const int w = txt.width(h, false);
                txt.draw(ren, (kDisplayW - w) / 2, 17, h, false, ink);
            }
            // Portrait: lgrace k0 NATIVE at (7,46) (template match MSE 73;
            // never scaled, never clamped — it fits its well exactly).
            if (lgrace.count() > 0)
                blitShape(ren, lgrace, 0, kIntroPortraitX, kIntroPortraitY);
            // Right well: INTRO paras, white, centred, pitch 13 from one
            // pitch inside the well top (measured first row y56 = 46+13-3;
            // glyph top offset within the 13-px row ~3 px [measured]).
            for (int i = 0; i < rightShown; i++)
                drawCentred(kIntroSepX + 2, kIntroRightX1,
                            kIntroRightY + kIntroLinePitch * (i + 1) - 3,
                            rightLines[size_t(i)], whiteInk);
            // Body well: TEXT(+gated) paras, race ink, centred (measured
            // first row y271 = 261+13-3).
            for (int i = 0; i < bodyShown; i++)
                drawCentred(kIntroBodyX, kIntroBodyX1,
                            kIntroBodyY + kIntroLinePitch * (i + 1) - 3,
                            bodyLines[size_t(i)], ink);
        } else {
            txt.draw(ren, kIntroBodyX, kIntroBodyY + 13,
                     "History file unavailable - supply extracted/ascend00/"
                     "history.txt",
                     false, ink);
        }
        SDL_RenderPresent(ren);

        SDL_Event e;
        SDL_WaitEvent(&e);
        if (e.type == SDL_QUIT) return BootState::Quit;
        if (e.type == SDL_KEYDOWN ||
            (e.type == SDL_MOUSEBUTTONDOWN &&
             e.button.button == SDL_BUTTON_LEFT)) {
            std::printf("ui raceintro dismiss -> campaign\n");
            std::fflush(stdout);
            return BootState::Campaign;
        }
    }
}

}  // namespace ascend::ui
