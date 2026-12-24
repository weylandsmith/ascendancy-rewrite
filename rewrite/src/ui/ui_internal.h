// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Shared internal renderer pieces for the SDL UI layers (title screen +
// campaign loop). NOT a public API — consumers use ui/ui.h.
#include <SDL.h>

#include <cstdint>
#include <functional>  // tSHIPYARD-5-SAVE: the save-screen writer callback
#include <string>
#include <vector>

#include "formats/fnt.h"
#include "formats/gamepal.h"
#include "formats/shp.h"
#include "ui/boot.h"
#include "ui/layout.h"
#include "ui/menulaw.h"

namespace ascend::ui {

// Vendor text faces (docs/re/fnt.md, OQ-017 CLOSED): SMALLFONT/BIGFONT as
// windows.txt:30-32 maps them (ui-runtime.md §3). Each face is blitted from a
// white-with-alpha atlas (one row, glyphs packed left-to-right with a 1px
// gutter) tinted per draw call via SDL_SetTextureColorMod. sm/big ink is the
// SINGLE value 0xF3 [verified corpus-wide, fnt_probe]: binary ink/background,
// so atlas alpha is 255/0 — no intensity ramp is invented. advance == width,
// no bearings [verified]; codes 0..31 and @^{|}~ carry no ink (blank, still
// advance) exactly as in the vendor font.
struct VendorText {
    ascend::formats::Font sm, big;
    struct Face {
        SDL_Texture* tex = nullptr;
        int gx[ascend::formats::Font::kGlyphCount] = {};
        int gw[ascend::formats::Font::kGlyphCount] = {};
        int h = 0;
    };
    Face smFace, bigFace;

    bool buildFace(SDL_Renderer* r, const ascend::formats::Font& f, Face* out,
                   std::string* err);
    bool load(SDL_Renderer* r, const std::string& root, std::string* err);
    void draw(SDL_Renderer* r, int x, int y, const std::string& s, bool large,
              SDL_Color c);
    // Width of `s` in px on `large` face (advance == width law).
    int width(const std::string& s, bool large) const;
    void release();
    ~VendorText() { release(); }
};

// t388: chrome blit shared by the title loop (title.cpp) and the campaign
// loop (ui.cpp). Definition in vendortext.cpp; semantics documented there.
bool blitShape(SDL_Renderer* ren, const ascend::formats::ShapeLibrary& lib,
               int rec, int x, int y);

// tRS-V2p: FRACTIONAL-SCALE ANCHORED BLIT (the research disk picture law,
// research.md S9(a)/(c)). Mirrors FUN_0005d5a1's scaled branch shape: the
// passed (x,y) is an ANCHOR, not a top-left — dest rect =
// (x + scale*rec.left, y + scale*rec.top, round(scale*W), round(scale*H)),
// so a record whose signed bbox is centred (restree.shp: EVERY record
// L,T=(-25,-25), 24x24, measured this iteration) stays centred on the
// anchor at every scale (the tRS-V1d anchor law, unchanged). scale in
// (0,1] here (q/20 = 0.10..1.00); scale<=0 or decode failure -> false,
// nothing painted. Same decode/transparent-skip/palette path as
// blitShapeCircular. SEAM TRSV2p-B: the vendor rounds its 16.16 affine
// step math unrecovered (0x5d5a1 p2/p3 roles suspect per _wip_tRSV2 P7);
// the port uses nearest (lround) per edge.
bool blitShapeScaleF(SDL_Renderer* ren,
                     const ascend::formats::ShapeLibrary& lib, int rec,
                     int x, int y, double scale);

// t401: same decode/palette path as blitShape, drawn at scale (integer,
// NEAREST filter — the scale FACTOR for RACELIST portraits is a port law;
// the vendor's own filter is a named seam, docs/re/t401-newgame-art.md S10).
bool blitShapeScaled(SDL_Renderer* ren,
                     const ascend::formats::ShapeLibrary& lib, int rec,
                     int x, int y, int scale);

// t414: blitShapeScaled with an optional CIRCULAR CLIP (clipR > 0 discards
// scaled pixels outside radius clipR about the rect centre — the vendor's
// ring-clipped race portraits; docs/re/_wip_t414.md S2e). clipR == 0 is
// exactly blitShapeScaled.
bool blitShapeCircular(SDL_Renderer* ren,
                       const ascend::formats::ShapeLibrary& lib, int rec,
                       int x, int y, int scale, int clipR);

// t425c TOGGLE-STATE WELL LAW: blitShape with ONE palette substitution
// applied on the colour path (source index `from` renders as `to`). The
// vendor paints layer-toggle buttons this way: SHAPEFRAME k15..k18 blitted
// with well idx242 -> idx80 when ON, raw when OFF — measured 900/900
// bit-exact on all four buttons of docs/assets/refcap/original-
// strategic-map.png (png = screen + 40) by scripts/t425c_toggle_state_law.py;
// law docs/re/_wip_t425.md F8. from == to is exactly blitShape.
bool blitShapePalSwap(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, int from, int to);

// tNG-C CHIP RAMP LAW [verified 0x53ee0 decompile + F13 refcap census]:
// the chip row blits the SELECTED race's raceflag record SEVEN times, chip
// i with palette slots 0x10..0x13 remapped to game.pal[0x10+4i..0x13+4i]
// (0x53ee0 rewrites the four slots in a loop eax 0..3, then blits). Only
// indices {16,17,18,19} shift (raceflag ink census k3/k5; navy 242 and any
// stray render through their own entries). Witness: chip i brightest ink ==
// pal[4i+19] EXACT i=1..6 on scratchpad/newgame-original.png. family==0 is
// the identity map = exactly blitShape.
int chipInkSlot(int family, int slot);
bool blitShapePalRamp(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, int family);

// tSYSSCR-9i TEAM-BLOCK TRANSLATED BLIT (law docs/re/_wip_tSYSSCR9i.md F1:
// installer 0x5cf77 memcpy's a 256-byte team block into the static active-map
// buffer ds:0x8308, then the translating blitter 0x5cf96 reads it at 0x5d1c1
// as `al:=[eax+0x8308]` => SCREEN := TABLE[SOURCE]). Composes exactly like
// blitShapeCircular at scale 1 but looks the palette entry up as
// game.pal[block[index]]; transparent-skip semantics unchanged. The argument
// is the [ds:0x48c33] BLOCK OFFSET the vendor pushes to 0x5cf77
// (0x300/0x600/0x800/0x1600 = sysShipBlitBlockOffset in ui/sysview.h); 0 or
// an unmeasured offset draws UNTRANSLATED, which is exactly the vendor's Raw
// arm (0x14f07 -> 0x5caac, no install). Keying on the OFFSET (never a
// pointer) keeps the tPF6-CPU cache key sound: one cached texture per
// (lib,rec,block). Tables: ui/teamblock_law.h (measured [ds:0x48c33] blocks).
// Witness: block +0x600 reproduces 0.7579 of the vendor ship-row pixels at
// the law dest (471,320) of dbg-tSYSSCR9gA-a1/79_crell_after.png vs 0.0427
// raw, 0.9455 with the post-blit painters masked
// (scripts/tSYSSCR9i_blockfit.py).
bool blitShapeIndexed(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, int blockOffset);

// t631-SHIPINPROG-B2 FLAT-PEN SILHOUETTE BLIT (law docs/re/_wip_t631SHIPINPROG.md
// S12/S15): the orbital BUILD-CELL ghost. The vendor fills a 256-byte table
// with ONE pen byte (0x76e30; pen 242, or 150 when the slot is hovered,
// 0x3c687..0x3c694), installs it into the sticky blit table ds:0x8308
// (0x5cf77), and blits the FULL sprite with flags=1 — every non-transparent
// source pixel renders as chromePaletteArgb(pen). Composition = the
// blitShapeScaleF ANCHOR law (x,y = anchor, dest = anchor + scale*bbox).
bool blitShapeFlatPen(SDL_Renderer* ren,
                      const ascend::formats::ShapeLibrary& lib, int rec,
                      int x, int y, double scale, int pen);

// t398: load DATA\game.pal for blitShape's colour path (process-wide; the
// data root never changes mid-session — only the FIRST call in a process
// reads the file and prints the diagnostic line; later calls just report
// readiness). Success: `ui palette: game.pal ...`; failure names the tried
// path and the greyscale-ramp degradation (never aborts — silent-degrade).
bool loadChromePalette(const std::string& dataRoot);

// tPF6-CPU BLIT TEXTURE CACHE (D34 hover-CPU; vendortext.cpp +
// docs/re/_wip_tPF6CPU.md): the blitShape* composition paths cache their
// composed ARGB texture per (library, record, mode params, palette) instead
// of re-running three RLE walks + CreateTexture/Destroy per frame. Textures
// belong to their creating renderer, and the title<->campaign eject loop
// recreates renderers (tESC-1), so EVERY SDL_DestroyRenderer site must call
// releaseBlitCache() first (lookup also re-verifies the owner renderer).
void releaseBlitCache();

// t412: the loaded game.pal entry as ARGB (alpha 255), or 0xFF808080 when
// the palette refused to load (callers draw something honest, never abort).
// Used by the race-intro ink law game.pal[racebyte*4 + 0x13]
// (docs/re/_wip_t412.md F4).
uint32_t chromePaletteArgb(int index);

// t388: the load screen moved out of title.cpp's anonymous namespace so the
// campaign loop can reuse it (t388 task: Save/Load reuse the t387 windows).
// Return >=0 accepted slot index; kLoadCancel (Esc); kLoadQuit (SDL_QUIT).
constexpr int kLoadCancel = -1;
constexpr int kLoadQuit = -2;
// tTITLE-SAVE: saveMode paints the SAVE GAME SCREEN flavour of the SAME
// window (windows.txt LOADSCREEN/LOADLIST carry STATE "3 2 4 15" — one screen
// serving state 2 = save and state 4 = load; help ids savescr/loadscr at
// payload 0x846da/0x846e2). In saveMode WITHOUT a writer the pick is REFUSED
// with the reason "no campaign writer (t382)" — the title screen has no live
// campaign, so the refusal is the honest state there. WITH a writer
// (tSHIPYARD-5-SAVE, D40 "commission-save-writer": the in-campaign Alt-S seam,
// which HAS a live Campaign) a pick calls writer(slotIndex, &err): true =
// written, the screen returns the slot index and the caller resumes the
// campaign ("take you to the Galactic Display", help savescr); false = the
// named refusal is printed and the screen stays open, never silent.
int runLoadScreen(SDL_Renderer* ren, VendorText& txt,
                  const std::string& dataRoot,
                  const std::vector<SaveSlot>& slots, bool saveMode = false,
                  const std::function<bool(int, std::string*)>& saveWriter =
                      nullptr,
                  // tP10-LOAD: when a load dir is given, a LOAD-mode pick is
                  // validated with readCampaignSaveHeader BEFORE the screen
                  // closes — a foreign/torn file is REFUSED in place (the
                  // screen stays open, refusal-not-clamp), so the caller
                  // never exits to a restore that must fail. Empty dir =
                  // the pre-tP10-LOAD accept law (torn-only).
                  const std::string& loadDir = std::string());

// t412: the race-intro screen (docs/re/raceintro.h + _wip_t412.md F3-F5 +
// _wip_t415.md F1-F5). Reads history.txt (supply-your-own; a refusal
// prints the reason and the screen STILL renders the chrome — silent-
// degrade), draws the framed three-well panel (chrome page, lgrace
// portrait, raceflag emblem, centred text) and blocks until a click or
// any key. raceName feeds the centred "<Name>: <POWER>" header (empty ->
// the bare POWER line). Returns BootState::Campaign or Quit.
BootState runRaceIntro(SDL_Renderer* ren, VendorText& txt,
                       const std::string& dataRoot, int specnum,
                       int atmosphere, const std::string& raceName);

}  // namespace ascend::ui
