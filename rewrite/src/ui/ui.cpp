// SPDX-License-Identifier: GPL-3.0-or-later

#include "ui/ui.h"

#include <SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>  // tLAUNCH-0ARGS: lazy savegames dir creation in the writer
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "formats/flic.h"
#include "formats/gif.h"  // tALTCHORDG-PORT: the Alt-G screenshot writer
#include "formats/fnt.h"
#include "formats/shp.h"
#include "game/campaign.h"
#include "game/camsave.h"  // tSHIPYARD-5-SAVE: the Alt-S seam's campaign writer
#include "ui/boot.h"
#include "ui/cam3d.h"
#include "ui/hudlayout.h"
#include "ui/layout.h"
#include "ui/menulaw.h"
#include "ui/mapchrome.h"
#include "ui/statusbg.h"
#include "ui/statuslaw.h"
#include "ui/planetwin.h"
#include "ui/indpopups.h"  // tPL-B2 msg-50 indicator popups
#include "ui/planetstrip.h"
#include "ui/projbox.h"
#include "ui/shipdesign.h"  // tPLN2-5 SHIPDESSCREEN (D43 item 5)
#include "ui/statuslist.h"
#include "ui/planetview.h"
#include "ui/rampfill_law.h"  // tPF-3e ramp-fill law data (docs/re/_wip_tPF3.md F15/F16)
#include "ui/teamblock_law.h"  // tSYSSCR-9i ship-row team-block tables (docs/re/_wip_tSYSSCR9i.md)
#include "ui/abilitylaw.h"
#include "ui/speciesmenu.h"

// tA1-CONT DIMSCHECK WITNESS (see title.cpp): one-shot cited-dims +
// destination printf consumed by scripts/t441_screen_diff.py.
namespace {
void dimsCheck(const char* name, int w, int h, int x, int y) {
    static std::vector<std::string> seen;
    const std::string n(name);
    for (const auto& s : seen)
        if (s == n)
            return;
    seen.push_back(n);
    std::printf("ui dimscheck %s %d %d %d %d\n", name, w, h, x, y);
    std::fflush(stdout);
}
}  // namespace
#include "ui/fleetlist.h"
#include "ui/raceintro.h"  // t434: kIntroRaceBytes (race colour-byte table)
#include "ui/researchview.h"
#include "ui/exitpopup.h"
#include "ui/sysview.h"
#include "ui/ui_internal.h"

namespace ascend::ui {
namespace ag = ascend::game;

namespace {

// Owner colours come from ui/layout.cpp (kOwnerRgb) where the CVD rule is
// unit-tested; ui-runtime.md §4. Owner order is FIXED per campaign.
inline SDL_Color toSdl(ascend::ui::RGB c) { return {c.r, c.g, c.b, 255}; }
const SDL_Color kBg{16, 16, 24, 255};
const SDL_Color kLane{120, 120, 120, 255};
const SDL_Color kText{235, 235, 235, 255};
const SDL_Color kDim{150, 130, 110, 255};
// tA3 RAIL TEXT LAW (hudlayout.h, docs/re/_wip_tA3.md F1b): the palette-exact
// map refcap rail label core is (255,255,255) (260 px, original-
// strategic-map.png rows 328..338) — NOT kText (a port value no refcap
// site ever measured). Rail labels draw kRailInk; other kText sites stay.
const SDL_Color kRailInk{255, 255, 255, 255};

// tGIZMO-TARGETMODE F1 (docs/re/_wip_tGIZMOTARGET.md): build the OS cursor
// from a MOUSE.SHP record. The vendor's cursor chooser fn 0x1be10 selects a
// record of the window's CURSORSHAPE library (windows.txt: only BatModeWnd
// L1186 and cosmos L216 carry CURSORSHAPE, both value 2 — this library) by
// id = base + mode-offset + (clip-under-cursor ? 1 : 0). Transparent pixels
// are the row-walk SKIP runs: decode() writes only written pixels, so the
// blitShapeFlatPen double-decode sentinel trick (fill 0xAA / 0x55, decode
// both, equal == written) marks them. Hotspot = the record anchor: every
// target-mode record measures bbox (-8,-8)-(8,8), i.e. hotspot (-left,-top)
// = the glyph CENTRE (the measured k10/k11 rings are centred on the anchor).
static SDL_Cursor* makeShapeCursor(
    const ascend::formats::ShapeLibrary& lib, int rec) {
    if (rec < 0 || rec >= int(lib.count())) return nullptr;
    const auto& r = lib.record(rec);
    // tP19E-CORNERCURSOR: the bound was 64 ("vendor cursors are <=16x16") —
    // FALSE for this library: mouse.shp k1 is 27x23 and the four corner-cursor
    // records k4..k7 are 78x47 (signed bbox measured this iteration: k4
    // (0,0)-(77,46), k5 (-77,0), k6 (0,-46), k7 (-77,-46)). 128 is MEASURED,
    // not guessed: SDL 2.32.4 SDL_CreateColorCursor accepts a 128x128
    // ARGB8888 surface and a 78x47 surface with the hotspot at each of the four
    // bbox corners, and rejects only an out-of-bounds hotspot ("Cursor hot spot
    // doesn't lie within cursor") — /tmp/sdlcur4.c under xvfb-run, x11 driver.
    if (r.width == 0 || r.height == 0 || r.width > 128 || r.height > 128)
        return nullptr;  // cursor sanity bound (SDL's own limit is higher)
    std::vector<uint8_t> a(size_t(r.width) * r.height, 0xAA),
        b(size_t(r.width) * r.height, 0x55);
    if (!lib.decode(rec, a) || !lib.decode(rec, b)) return nullptr;
    SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(
        0, int(r.width), int(r.height), 32, SDL_PIXELFORMAT_ARGB8888);
    if (!surf) return nullptr;
    if (SDL_MUSTLOCK(surf)) SDL_LockSurface(surf);
    auto* px = static_cast<uint32_t*>(surf->pixels);
    for (int y = 0; y < int(r.height); y++)
        for (int x = 0; x < int(r.width); x++) {
            const size_t k = size_t(y) * r.width + size_t(x);
            // Written pixel -> game.pal colour; skip-run -> fully
            // transparent (the cursor shows the game beneath it).
            px[y * surf->pitch / 4 + x] =
                (a[k] == b[k])
                    ? (0xFF000000u | (chromePaletteArgb(a[k]) & 0x00FFFFFFu))
                    : 0u;
        }
    if (SDL_MUSTLOCK(surf)) SDL_UnlockSurface(surf);
    SDL_Cursor* c = SDL_CreateColorCursor(surf, -int(r.left), -int(r.top));
    SDL_FreeSurface(surf);
    return c;
}

// tP19E-SHIFTSHAPE: installs a mouse.shp record into the ONE shared shape slot
// and frees the previous cursor. The vendor keeps a single
// (cursor-object, shape-index) pair in globals DS+0xa208c / DS+0xa2074 and
// re-applies it ONLY when one of the two changes (0x64ec1..0x64ece), so every
// writer of this slot is change-guarded — installedCursorRec == -2 means
// "nothing installed yet", -1 means "SDL's default arrow" (the pre-tP19E-SHIFTSHAPE
// rest shape, now replaced by mouse.shp k0 whenever the library loaded).
// Returns false and touches nothing when the record is already installed or
// cannot be built. [MEASURED tP19E-SHIFTSHAPE F1/F3]
static bool installMouseShape(const ascend::formats::ShapeLibrary& lib, int rec,
                              SDL_Cursor*& installed, int& installedRec) {
    if (rec == installedRec || rec < 0 || rec >= int(lib.count())) return false;
    SDL_Cursor* nc = makeShapeCursor(lib, rec);
    if (!nc) return false;
    SDL_SetCursor(nc);
    if (installed) SDL_FreeCursor(installed);
    installed = nc;
    installedRec = rec;
    return true;
}

// tP19E-SHIFTSHAPE: the REST shape. The vendor's latch EXIT leg 0x546d6 applies
// shape 0 of the cursor object's own table, which the save census proves is the
// mouse.shp handle (DS+0xa208c == [cursor obj + 0x733] in 20/20 saves, and the
// handle resolves through the pointer law to a 10435-byte blob byte-identical to
// extracted/ascend01/data/mouse.shp). So the REST shape is mouse.shp k0 — the
// vendor's own 12x16 arrow at hotspot (1,1) — NOT SDL's default arrow; named
// delta (iii) of ui/exitpopup.h is retired by it. Falls back to SDL's arrow only
// when the library failed to load, so a data-less run still has a pointer.
static void setRestCursor(const ascend::formats::ShapeLibrary& lib,
                          SDL_Cursor*& installed, int& installedRec) {
    const bool haveK0 = lib.count() > ascend::ui::kShiftShapeOff;
    if (haveK0) {
        if (installedRec == ascend::ui::kShiftShapeOff) return;  // already k0
        if (installMouseShape(lib, ascend::ui::kShiftShapeOff, installed,
                              installedRec))
            return;
    }
    // No mouse.shp (data-less run): fall back to SDL's default arrow.
    if (installedRec == -1) return;
    SDL_SetCursor(SDL_GetDefaultCursor());
    if (installed) {
        SDL_FreeCursor(installed);
        installed = nullptr;
    }
    installedRec = -1;
}

void filledCircle(SDL_Renderer* r, int cx, int cy, int rad) {
    for (int dy = -rad; dy <= rad; ++dy)
        for (int dx = -rad; dx <= rad; ++dx)
            if (dx * dx + dy * dy <= rad * rad)
                SDL_RenderDrawPoint(r, cx + dx, cy + dy);
}

// tGREY-1: filledDiamond (the per-cell pal-150 tile fill, t418b) is DELETED.
// Its citation was the t421 F5 reading of 0x3c274 `mov eax,0x960000` + four
// stores as a FILL — retraction docs/re/_wip_tGREY1.md P2c: those stores write
// the COLOR WORDS of the four vertex records of the 24B-stride vertex table
// (hover leg 0x3bea5..0x3bec4 pushes pal 0x96 from the same slots into the
// LINE primitive 0x5bf71; the inset/tiny legs 0x3bcd5..0x3bd28/0x3bdcb..0x3be1e
// push `mov ax,di` class-pen colour into the same slot — slot+8 is a per-call
// colour ARGUMENT). The paint fn 0x3bb19..0x3c335 contains NO polygon fill for
// the full diamond; its only fills are the overlay 0x62d15 calls. Vendor
// pixels (433 composite RIGHT half, 0/72 flat conv-150 cell-interior patches)
// confirm: planet art shows through every cell.
int ipow10(int e) { int v = 1; while (e-- > 0) v *= 10; return v; }

// t394 WM-SCALE FIX (D10 "everything small/wonky"; diagnosis _wip_t394.md
// S1): the user's WM rescales our 640x480 window to 512x384. SDL's own
// header law (SDL_render.h:805-810, "Set a device independent resolution
// for rendering"): with a logical size set, "mouse and touch events in the
// window will be filtered and scaled so they seem to arrive within the
// logical resolution" — which is exactly the hit-map fix (every windows.txt
// rect is logical). Rendering letterboxes/scales to whatever the WM gives
// us; SDL_HINT_RENDER_LOGICAL_SIZE_MODE is left at its documented default
// ("letterbox", SDL_hints.h:1942). Applied to EVERY window we create.
void applyLogicalSize(SDL_Renderer* ren) {
    SDL_RenderSetLogicalSize(ren, kDisplayW, kDisplayH);
}

// tRES2-1 NOTICE BUTTON LAW helpers moved to ui/layout.h (ascend::ui::) so
// the unit pin can reach them; ui.cpp is inside namespace ascend::ui already.

}  // namespace

// tALTCHORDG-PORT — grabs the frame the renderer JUST PRESENTED, for the Alt-G
// screenshot key. The vendor dumps its video surface (obj+0x2ee4, the pointer
// the gizmo allocator fills at 0x1f8f7 — see _wip_tALTCHORDG.md F12), which is
// ALWAYS 640x480 because that is the only mode the vendor's surface has. The
// port composites ARGB8888 through SDL into a window the WM may rescale, so
// there is no 640x480 surface to dump: this reads the LOGICAL CONTENT RECT of
// what was presented (SDL's letterbox law, SDL_render.h:809-815 + the default
// SDL_HINT_RENDER_LOGICAL_SIZE_MODE "letterbox" this port leaves in place at
// applyLogicalSize() above), which IS the 640x480 game picture at whatever
// pixel size the window shows it at. NAMED DELTA: a window that is not 4:3
// yields a file that is the letterboxed content size (e.g. 960x720 for a 1280x720
// window), not the vendor's fixed 640x480; at the size the port asks for
// (kDisplayW x kDisplayH) the two agree exactly.
struct ShotGrab {
    std::vector<uint8_t> argb;
    int w = 0;
    int h = 0;
};

bool grabPresentedFrame(SDL_Renderer* ren, ShotGrab* out, std::string* err) {
    int ow = 0, oh = 0;
    if (SDL_GetRendererOutputSize(ren, &ow, &oh) != 0 || ow <= 0 || oh <= 0) {
        if (err) *err = std::string("grab: SDL_GetRendererOutputSize: ") +
                        SDL_GetError();
        return false;
    }
    int lw = 0, lh = 0;
    SDL_RenderGetLogicalSize(ren, &lw, &lh);
    SDL_Rect r{0, 0, ow, oh};
    if (lw > 0 && lh > 0 && (lw != ow || lh != oh)) {
        // Letterbox: scale = min(ow/lw, oh/lh), content centred (SDL's own
        // rule; the port never sets the "overscan" hint).
        const double s = std::min(double(ow) / lw, double(oh) / lh);
        r.w = int(double(lw) * s);
        r.h = int(double(lh) * s);
        r.x = (ow - r.w) / 2;
        r.y = (oh - r.h) / 2;
    }
    out->argb.assign(size_t(r.w) * r.h * 4, 0);
    if (SDL_RenderReadPixels(ren, &r, SDL_PIXELFORMAT_ARGB8888,
                             out->argb.data(), r.w * 4) != 0) {
        if (err) *err = std::string("grab: SDL_RenderReadPixels: ") +
                        SDL_GetError();
        return false;
    }
    out->w = r.w;
    out->h = r.h;
    return true;
}

// Writes one screenshot in the vendor's format and returns whether the WRITE
// succeeded — the counter advances only on success, because the vendor's
// increment at 0x360cd sits AFTER the write and the close (ui.h
// altChordShotAdvance). The file lands in `dir` (the port's standing answer to
// "where does a vendor bare-relative name go": main.cpp's ascend.cfg law —
// --saves DIR, since the launch directory need not be writable).
bool writeScreenshot(SDL_Renderer* ren, const std::string& dir,
                     unsigned counter, std::string* pathOut,
                     std::string* err) {
    ShotGrab g;
    if (!grabPresentedFrame(ren, &g, err)) return false;
    std::vector<uint8_t> gct;
    ascend::formats::gifCubePalette(&gct);  // NAMED DELTA: not the vendor's DAC
    std::vector<uint8_t> idx(size_t(g.w) * g.h);
    ascend::formats::gifQuantiseArgb(g.argb.data(), idx.size(), gct,
                                     idx.data());
    const std::string path = dir + altChordShotName(counter);
    if (!ascend::formats::gifEncodeFile(path, idx.data(), gct.data(),
                                        unsigned(g.w), unsigned(g.h), err))
        return false;
    if (pathOut) *pathOut = path;
    return true;
}

// tHALT-1 (D37 item 2): the continuous-advance HALT predicate — the port
// analogue of the vendor frame-pump legs 0x54b51/0x54b79/0x54b82 VERBATIM
// (docs/re/_wip_tHALT1.md H4): advance is posted each pass IFF the notice
// ring is EMPTY, so ANY queued notice halts motion. The port's ring-B entry
// is the star-bearing event line (tEVENTS-1 law: star>=0 is set exactly at
// the FUN_00055a60 call-site analogues — completion, free-pop, arrival/
// contact families); VICTORY halts as game end (the pump's own over-leg).
// The old TPF1-A text heuristic (owner-0 prefix / "player" / sfx) is
// SUPERSEDED: the vendor filters relevance at the FIRE gates (tEVENTS S3),
// never at the test site. sfxForEvent stays sound-only (audio.md §5).
bool contAdvanceHalts(const ascend::game::CampaignEvent& ev) {
    if (ev.text.rfind("VICTORY", 0) == 0) return true;  // end of campaign
    // tRESEARCH-EVENT: a ring entry is a star-BEARING record OR a vendor
    // eventNN TOPIC record (event00 research-complete posts ebx=race,
    // ecx=0 — no planet record — and the pump still displays it, 0x55bae).
    return ev.star >= 0 || ev.topic >= 0;
}

int runCampaignUi(ag::Campaign& camp, int turns, bool autoplay,
                  const std::string& dataRoot, AudioEngine* audio,
                  void* window, const std::string& savesDir,
                  const std::vector<ag::SpeciesInfo>* roster,
                  bool* outToTitle, void** windowOut,
                  std::string* outLoadPath) {
    // t385: on a title->campaign transition the title loop hands over its
    // LIVE window (ui.h law: a fresh Xvfb window drops its first synthetic
    // click, so per-state window swaps eat injected gate input). Reuse it;
    // only a bare boot creates one.
    SDL_Window* win = static_cast<SDL_Window*>(window);
    const bool owned = win == nullptr;
    if (owned) {
        win = SDL_CreateWindow("Ascendancy rewrite (P5a)",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               kDisplayW, kDisplayH, SDL_WINDOW_SHOWN);
        if (!win) {
            std::printf("CreateWindow: %s\n", SDL_GetError());
            return 1;
        }
    } else {
        SDL_SetWindowTitle(win, "Ascendancy rewrite (P5a)");
    }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) {
        std::printf("CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        return 1;
    }
    applyLogicalSize(ren);  // t394 WM-scale fix (see helper for the law)
    // t398: chrome palette (game.pal) for every blitShape colour path.
    loadChromePalette(dataRoot);
    // Vendor .fnt faces (OQ-017 CLOSED; ui-runtime.md §3 swap rule). Hard
    // requirement, no silent TTF fallback: if the shipped faces fail to load
    // the data tree is broken and the run must say so.
    VendorText txt;
    {
        std::string ferr;
        if (!txt.load(ren, dataRoot, &ferr)) {
            std::printf("vendor font load failed: %s\n", ferr.c_str());
            releaseBlitCache();  // tPF6-CPU file-wide rule (no-op here)
            SDL_DestroyRenderer(ren);
            SDL_DestroyWindow(win);
            return 1;
        }
    }

    // t399: 3D field camera (cam3d.h; vendor affine+pinhole law cited there)
    // + the TOGLANES layer state (windows.txt ln342 control; default ON —
    // lanes are drawn, subject to the t192 visibility law).
    Camera3d cam;
    Uint32 lastPumpMs = 0, lastSysPumpMs = 0;  // t416 pump cadence
    cam.mapSize = 1024;  // MapConfig default (mapgen.h)
    bool lanesOn = kCtlDefaultLanes;
    // t425 TOGGLE LAYER STATE [verified msg map 0x26b34 + BUTTONSTATE
    // defaults in windows.txt ln360-414]: TOGSHIPS BS 1, TOGCOLONIES BS 1,
    // TOGEMPIRE BS 0 (the vendor's empire overlay starts OFF).
    bool shipsOn = kCtlDefaultShips, coloniesOn = kCtlDefaultColonies,
         empireOn = kCtlDefaultEmpire;
    // t425 RACE FILTER MASK (vendor byte[win+0xd8], init 0xff at 0x271b4;
    // msg 62 toggles bit (1<<slot); consumer 0x27258 skips a race's records
    // when its bit is clear). bit i == race slot i VISIBLE.
    unsigned raceVisibleMask = kRaceFilterInit;
    // tP19d-RACESLOT-RACEORDER (docs/re/_wip_tP18RACECTRL.md F12/F13/F14): the
    // per-slot race COLOUR BYTE (vendor race-row byte +2, the byte 0x32000 turns
    // into the slot's shapeframe via `20 + 5*byte`). The port's copy of the
    // writer is assignRaceColours() (menulaw.cpp, cited FUN_000232ec @0x232ec:
    // row0 = the player's picked chip, rows 1..count-1 = distinct rand()%7
    // draws, nothing written at all when count <= 1). Computed ONCE here from
    // the same seed the species screen uses (the seed value itself is a named
    // seam, title.cpp:275 — the LAW ports, not one save's permutation), so the
    // strip and the species rings can never disagree about a race's colour.
    unsigned char raceColour[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    {
        unsigned int colourLcg = 0x12e10u;
        assignRaceColours(0, camp.ownerCount(), &colourLcg, raceColour);
    }
    // The vendor's race-count word (word[state+0xd88]) bounds which slots get a
    // face at all (0x32000 loop bound); the port's analogue is the campaign's
    // owner count clamped to the 7 controls windows.txt declares.
    const int raceSlotCount =
        camp.ownerCount() < 0 ? 0 : (camp.ownerCount() > 7 ? 7 : camp.ownerCount());

    int selected = -1;
    // t402 PLANETS LIST screen state: scroll step + selected row (indices
    // into statusPlanets(); selection is PORT law — the vendor row click
    // opens the planet detail screen (state 17), which the port does not
    // have yet: the selection marker is shown and the seam printed).
    int statusScroll = 0;
    int statusSel = -1;
    // t406 PLANET VIEW (state 17) session state: the planet the list opened
    // (star + display name) and whether the PLBUILD->PLANLIST project list
    // is open (planet.txt info04: clicking the Project Display shows the
    // list; an order closes it).
    int planetStar = -1;
    std::string planetName;
    bool projectOpen = false;
    // tPF-2b PLANLIST SCROLL + HOVER state (refcap
    // original-planet-screen-build-list.png: 4 rows visible, framed
    // up/down arrows at the right edge, teal band on the row under the
    // cursor). PORT law (fleetlist t407 precedent): arrows scroll the
    // first-visible index, hover paints the band; click law unchanged.
    int projectFirst = 0;
    int projectHover = -1;
    // t418b SURFACE TILE GRID session state: the tile the player selected
    // (surface cell index into planetAt(planetStar); -1 = none). The vendor
    // PLSQUARE child (windows.txt ln1520) takes the cell click as the build
    // CELL selection feeding the fn 0x38840 cmd0 cell leg; the port's order
    // lands item-only (planetview.h), so the selection drives the F3
    // adjacency REPORT (orderCellBlock) + the tile outline.
    int planetCell = -1;
    // tPL-B1b TWO-STEP BUILD LOOP session state (msg 0x1c01 branch 0x3b3b6,
    // docs/re/_wip_tPLB1.md F1/F3): the PLANLIST pick (rec+0xb2 analog, -1
    // == 0xff). Step 1 (list row click) SETS this; step 2 (tile click)
    // runs placementBlock + orderProject and CLEARS it on both the accept
    // and the refuse leg (0x3b487/0x3b419). Tile click WITHOUT a pick keeps
    // the tile-select affordance (vendor does nothing for orders there).
    int planetPick = -1;
    int planetListShipLogged = -1;  // tPF-4 witness instrument (change-only)
    int planetListOptsLogged = -1;  // tPF-4 debug: list membership once
    int sysSunLogged = -2;  // tSYSSCR-7c witness: header sun record id,
                            // logged once per change (change-only law)
    // tPL-B2 INDICATOR POPUP session state (msg-50 arm 0x3d80b + builder
    // FUN_0x3db80, law ui/indpopups.h): the lines the builder queued for
    // the last panel click (empty = no popup) and the popup RECT (builder
    // 0x3dbe5..0x3dc34 law from the clicked widget origin). The vendor
    // queue-consumer (hold ticks) is unrecovered (SEAM named in the header)
    // — the port shows all lines until the next planet-screen click
    // dismisses (documented default; the witness read a persisting popup).
    std::vector<ascend::ui::PopupLine> planetPopup;
    Rect planetPopupRect{};
    // tPF-2d SQUARE POPUP BUTTON LAW (fn 0x3d397..0x3d67e; replaces the
    // tPF-2 "Build+Cancel iff buildable" approximation, which tPF-2c C6
    // REFUTED): the popup carries the vendor id array — empty cell: one 54
    // 'Build' per checker-legal item (skip 5); occupied: 53 'Abandon' (item
    // != 5) + 58 'Automate' (checker(35) leg, SEAM: the port has no
    // governor-set order, refused like sysview); 51 'Cancel' always last.
    // Geometry + labels via au::popupButtonRects/popupButtonText (single
    // button -> getter(30) 'OK', 0x3d684). Build arms the cell (planetCell-
    // Armed) so the list pick orders on that cell directly.
    std::vector<int> planetPopupIds;
    bool planetCellArmed = false;
    // t631-COLONIZE-EXEC: the SHIP the open square popup is about (the
    // vendor's popup widget word +0xab — 0x3b00e re-resolves the popup's cell
    // through 0x396cc at commit time). Index into camp.orbiters(); -1 when
    // the popup is not on a ship cell. Set at the popup build site, consumed
    // by the button dispatch (Create Colony / Leave Orbit / Refit).
    int planetPopupShipOrbiter = -1;
    // tPUSH7: a planetPopupShipFleet twin used to sit here (transit records
    // have no popup — the vendor's ship branch needs a cell). Both write
    // sites stored -1 and no code ever read it, so it is removed; the fresh
    // export build flagged it -Wunused-but-set-variable.
    // tPLN2-5 SHIP-DESIGN BINDING (D43 item 5; law docs/re/_wip_tPLN2-5.md
    // T6/T9): the vendor's row-pick tail 0x3b4ab sends msg 0x34 with the
    // ship-arm cell w+0xb0, and the handler 0x3b80d opens window NAME
    // "SHIPDESSCREEN" (windows.txt ln867, STATE 1 8) BOUND to the planet's
    // ship (0x39760 get/create). The port has no per-ship design model
    // (ships.md:80), so the binding is the STAR whose ship the window shows;
    // -1 = no window. Set on the arm (item 23 + checker-available, BEFORE
    // the order — the vendor opens on the ARM, not on order success),
    // cleared on Escape with the window.
    int designShipStar = -1;
    // tP10-SHIPNAME THE SHIP-NAME DIALOG (vendor stager 0x3c978 + modal
    // 0x55748; law block in ui/shipdesign.h). shipNameArmed is the port's
    // WORD[PLANETALLOC+0xb0] ship-arm cell: set when the design screen opens
    // from the PLANET screen (the vendor's row-pick/tile-arm writers
    // 0x3b4b8/0x3b36f both arm then send msg 0x34; the fleet-row msg-5 route
    // 0x51f5d does NOT arm). The stager consumes it when the PLANET window
    // reopens (msg-1 tail 0x3ab55): armed + design bound -> dialog; armed +
    // no design -> nothing (the vendor also cancels the order there, 0x3c9c0;
    // the port's arm only rides a successful arm path, so there is nothing to
    // cancel). shipNameAsk is the deferred ask: evaluated at design-screen
    // EXIT with the binding still alive (the vendor evaluates it against the
    // hidden window's [win+0xab]), fired on the next planet-screen frame.
    bool shipNameArmed = false;
    bool shipNameAsk = false;
    int shipNameStar = -1;  // binding captured at design-screen exit
    bool shipNameOpen = false;
    std::string shipNameBuf;  // the dialog buffer (vendor design record +0x34)
    // Selected tab message (windows.txt tab SENDMESSAGE). F9 (0x4dfb8 msg-1
    // init) MEASURED: at open, if no gizmo is selected the window SELECTS
    // CATEGORY 4 = GENERATOR = the ENERGY tab (msg 55) — the old "default
    // WEAPONS 51, opened-tab unrecovered" seam is CLOSED by 0x4dfb8.
    int designTabMsg = ascend::ui::kShipDesignTabs[5].sendMessage;  // ENERGY 55
    // tSHIPYARD-3 THE SELECTED GIZMO (vendor [win+0xbb], F8/F9: byte 3 of the
    // dword at [win+0xb8]). Writers: the rail select-change msg 0x1c01 arm
    // 0x4ddaf (writes [win+0xbb] = the rail row's gizmo id when it CHANGES,
    // then repaint) and the category selector 0x4e5e4 (resets to 0xff = none,
    // then auto-selects the rail's FIRST row when the rail is non-empty).
    // Reader: msg 4 place 0x4e42b `[ebp+0xb8]>>24` + the ghost paint 0x4e84e.
    // -1 == 0xff none.
    int designSelGizmo = -1;
    // tSHIPYARD-4b F4b THE RAIL CURSOR IS A *SECOND*, SEPARATE FIELD from the
    // selected gizmo above. The vendor keeps two: [win+0xbb] = the selected
    // GIZMO ID (auto-set to the rail's first row at open by 0x4e5e4, drives
    // placement) and [win+0x8cf] = the list's HIGHLIGHTED ROW INDEX, which the
    // TYPE-10 ctor initialises to 0xffff (0x325d5 / 0x326fd / 0x33135) and
    // which has exactly ONE writer in the whole image — the list click path
    // 0x3326a `mov word [esi+0x8cf], di`. The row painter's fill is gated on
    // THAT field (paint loop 0x32a81..0x32a97 ecx = (row != [win+0x8cf]) - 1,
    // then 0x4d6cc `test ecx,ecx / je` skips the 0x96 fill when ecx==0), so
    // the bar appears ONLY AFTER A RAIL CLICK — matching the witness: zero
    // palette-0x96 pixels in the GIZLIST rect across all twenty t253 screens
    // (all captured pre-click). -1 == never clicked, no bar.
    int designRailCursor = -1;
    // tSHIPYARD-3 THE CACHED HOVER CELL (vendor ds:0x6974, F9 click flow):
    // msg 8 hover (0x4deb8) runs the pick 0x4d748 and CACHES the cell ordinal
    // (-1 off-grid); the click arms (msg 4 0x4e3bb / msg 5 0x4e485) DO NOT
    // RE-PICK — they gate on this cached value. Port mirrors that: MOUSEMOTION
    // updates, the click arms read it.
    int designHoverCell = -1;
    // THE POPUP-UP FLAG (t631-PRODBOXPOPUP; formerly `planetSquarePopup`).
    // This is the port's analog of the vendor's window flags [win+0x35]/
    // [win+0x39], which msg 1 sets to -1 (0x3d3a1/0x3d3a7) and msg 2 clears
    // (0x3d75e/0x3d765): while they are set, PLSQUARE's mouse arms 0x3d7e0
    // (msg 4/5) and 0x3d7b5 (msg 6/7) repaint and RETURN -1 (consume), and
    // the parent's hover/click arm 0x3ac02 early-returns — so a click inside
    // the open popup can never reach the tile underneath. Set on both popup
    // kinds: the square popup composes an id array (0x3d3b7..0x3d5a4) and
    // every INDICATOR popup gets exactly ONE full-width "OK" (the key != 3
    // leg 0x3d6c1: rect 160..479 x 337..367, label getter(30), send-id 51).
    // docs/re/_wip_t631PRODBOXPOPUP.md W3/W8.
    bool planetPopupOpen = false;
    // tEVENTS-1 NOTICE MODAL (EVENTWIN law): the vendor queues build/free-pop
    // notices (FUN_00055a60 ring), and the EVENTWIN pump FUN_00055ae8 pops ONE
    // per pass gated on current-state==1 (galaxy map), rendering the help.txt
    // eventNN block (rect EVENTWIN 60,100-395,355 windows.txt; t245 vision
    // bbox [83,118,417,362]) with Go^to^Planet + OK buttons (SENDMESSAGE 50).
    // The port drains the model's star-bearing events into this queue; the
    // modal is top-priority modal input (selfplay close_eventwin law:
    // Escape closes; synthetic clicks on popups unreliable -> Escape first).
    // tP9-EVQREPLAY (docs/re/_wip_tP9EVQREPLAY.md F1-F6): the notice ring is
    // CAMPAIGN state, not loop state. The vendor ring lives on the game
    // object (cursors +0x475a/+0x475c, cleared ONLY by consumption at
    // 0x55d8a/0x55d93 — no eject/title clear site exists in the whole
    // payload), so the eject-to-title leg keeps undisplayed notices queued
    // and a fresh runCampaignUi on the SAME campaign must NOT re-queue the
    // history. The locals are references into camp.noticeQueue()/
    // noticeSeen(); a loaded campaign starts empty (camsave load reset, F5).
    auto& noticeQueue = camp.noticeQueue();
    size_t& noticeSeen = camp.noticeSeen();
    // t407 FLEET LIST (state 18) session state: scroll step + selected row
    // (index into fleetRows()). The vendor LEFT click jumps the camera to
    // the ship (help fleetwin + t253 live); the port SELECTS + logs instead
    // — named seam, no fake camera move. RIGHT click deselects per the
    // selfplay.md RIGHT-CLICK DESELECT law (user testimony + live witness
    // 2026-11-11: "right-click ... to clear the ship selection").
    int fleetScroll = 0;
    int fleetSel = -1;
    // tFLEETMAP: the vendor's white row is the HOVER row (the high word
    // [w+0x8cf] of the list record, written ONLY by the msg-8 mouse-move
    // road and cleared on mouse-leave; docs/re/flowmap-fleetlist.md F1), not
    // a persistent selection. fleetHover mirrors [w+0x8cf]; fleetSel stays
    // the port's map-click ship-order selection (no vendor analogue).
    int fleetHover = -1;
    // tFLEETLIST-R8 GUTTER HOLD-REPEAT (docs/re/_wip_tFLEETLISTR8.md F2/F3/
    // F7): the vendor arms a repeating timer at press (fn_0x56374, period 30
    // ticks, 0x333f2) and EVERY step shortens the next gap to
    // max(floor(2p/3)-1,0) (the step arm rewrites its own slot at
    // 0x327ca..0x327f5, the pump re-arms by adding the CURRENT period at
    // 0x5663b). It stops when the arming button's state CHANGES (the msg-0x193
    // subscription mask is per-button, fn_0x5669c ebx -> [entry+0x4614],
    // tested at 0x56826; the 0x193 arm 0x32786 tears both down) or the mouse
    // LEAVES the window (msg 6 arm 0x326d6/0x3270b clears [w+0x8e5] and calls
    // the same two teardowns).
    ascend::ui::FleetRepeat fleetRepeat;
    // t408 RESEARCH VIEW (state 20) session state: the tree-field pan
    // offsets (px). The four pan buttons are windows.txt children OUTSIDE
    // the RESWIN rect (msg 50..53); rotate pair pans X, move pair pans Y
    // (t252 pixel-diff). No clamp law exists in vendor data -> the offsets
    // are unbounded [labelled port choice]; nodes derive from them purely.
    int resPanX = 0, resPanY = 0;
    // tRS-V1c RESEARCH CAMERA (supersedes the t419 Camera3d reuse): the
    // vendor reswin camera law — basis yaw (win+0x11f) + position z dolly
    // (win+0xe3, rest -150), dat_764c4 bit-pair latches, pump +-3 deg / +-1
    // (docs/re/_wip_tRSV1.md P10/P11). resSel = the HOVER row (vendor word
    // win+0x9db; tPF-10: 0x47478 tracks the legal row under the cursor on
    // every msg — frame-2 blue + edge-0xf3 driver, NEVER a click latch).
    ResCam resCam;
    int resSel = -1;
    // tPF-7 HOLD TRACKER: which research control pair the LEFT button is
    // currently latched (0 none, 1 rot pair, 2 move pair). The vendor
    // framework delivers a button-release msg (0x38/0x39 -> handler 0x47d3b,
    // latch &= ~mask) when the mouse comes up; SDL gives us the same fact as
    // SDL_MOUSEBUTTONUP. Without this leg the port's latches stuck forever
    // (D28 item 17 "latch on when clicked once"). Cleared on screen exit too
    // (vendor window-init 0x47679 zeroes the whole latch word).
    int resHold = 0;
    // tSYSSCR-12 S6 NEW-BADGE EDGE (research.md S18 F2/F3 + _wip_tSYSSCR12
    // F1b): the vendor clears the local race's SEEN bytes (rec+0x4b, the
    // frame-3 NEW badge) when RESWIN receives msg 2 = the WINDOW-HIDE
    // message (arm 0x47721..0x4776a; msg 2 is the hide leg — msg 1 is init
    // 0x47679, msg 7 the show/child-create arm 0x47797). EDGE-triggered:
    // completions land while the map screen is up, so a LEVEL-triggered
    // "clear while away" would wipe every badge before the player returns.
    bool resWasOpen = false;
    Uint32 lastResPumpMs = 0;
    int resCenterLogged = -1;  // row of the last "ui research center" line
    int resCenterX = -1, resCenterY = -1;  // its centre (change-detector)
    // tRS-V2p witness instrument: last logged fill q per row (change-only
    // logging; cleared with resSel on screen re-entry, same law).
    std::map<int, int> resFillLogged;
    // t419 corner "Exit <ESC>" popup state (ui/exitpopup.h): the corner the
    // cursor currently probes into (None = hidden).
    ExitCorner exitCorner = ExitCorner::None;
    // tP19E-SHIFTSHAPE — the vendor's SHIFT-HELD CURSOR LATCH (ui/exitpopup.h
    // SHIFT-LATCH LAW; [core+0x24da4], fed by DS+0x484ac = INT 16h AH=2 shift
    // bits via fn 0x2a5f0). -1 while either SHIFT is held, 0 otherwise; the
    // TRANSITIONS are what matter (the latch itself is the edge detector).
    int shiftLatch = 0;
    ascend::formats::ShapeLibrary mouseLib;
    {
        std::string merr;
        if (!mouseLib.load(dataRoot + "/extracted/ascend01/data/mouse.shp",
                           &merr))
            std::printf("ui mouse lib refused: %s\n", merr.c_str());
    }
    // t434b: the PLAYER race's ship library DATA\SMSHIP<species>.SHP — the
    // ships-screen ROW ART, identity MEASURED live (blit stop 0x50d49: the
    // cache payload dump is byte-identical to smship19.shp for race 19;
    // fleetlist.h ROW-ART LAW). Refusal degrades to a bare art column.
    ascend::formats::ShapeLibrary smshipLib;
    {
        const int ps0 = camp.playerSpecies();
        char sname[40];
        std::snprintf(sname, sizeof(sname), "smship%02d.shp",
                      (ps0 >= 0 && ps0 < 21) ? ps0 : 0);
        std::string serr;
        if (!smshipLib.load(
                dataRoot + "/extracted/ascend01/data/" + sname, &serr))
            std::printf("ui smship lib refused %s: %s\n", sname,
                        serr.c_str());
    }
    // t409 ABILITY DIALOG session state: the SPECIALAB press opens the
    // ABILITYWIN modal (ui/abilitylaw.h — vendor msg-5 path 0x55ffb ->
    // 0x37b14: sprintf("abil%02d") of the PLAYER SPECIES into ABILITYWIN,
    // then WAIT). Modal: while open, clicks inside the full window rect are
    // the ABILBUTTON msg-50 dismiss (both buttons cover 60,100-395,355),
    // clicks outside are inert, Escape also dismisses.
    // tRES23 UPDATES THIS: a click on a DRAWN BUTTON FACE routes the
    // button's declared msg instead (Use^Ability msg 1 = FIRE,
    // Cancel/OK msg 0 = dismiss; handler 0x37b6c dispatch, abilitylaw.h
    // header law). abilityResult is the abresNN swap state: after a fire
    // the vendor replaces the panel with the result block (0x37cad's
    // sprintf("abres%02d") + 0x33f40), whose only button (OK msg 0)
    // dismisses.
    bool abilityOpen = false;
    bool abilityResult = false;  // tRES23: showing the abresNN panel
    // tABIL-USE-2 (docs/re/_wip_tABILUSE2.md W6): the vendor's COLLAPSED
    // state — the not-ready msg-1 leg (0x37bc5) hides the Use child
    // (WM 0x56ca4 mode 2) and relabels the survivor "OK" (static id 0x1e
    // into child[1]+0x20). Set by a not-ready Use press, CLEARED on every
    // open (the opener 0x37b14 rebuilds the children).
    bool abilityCollapsed = false;
    // t410 THE SCREEN STACK (ui/sysview.h): the chain the owner never found.
    // The map is the bottom level; a star click pushes the System Display
    // (state 16, t338-measured entry), a colonised-dot click pushes the
    // planet view (state 17, planet.txt info00 route 1); Escape pops ONE
    // level (t252 pixel-diff law). `systemCam` is the view's own camera over
    // kBatModeWnd (same vendor pinhole law as the galaxy field, cam3d.h);
    // `gridOn` is the TOGGRID state (port default ON — t244 wireframe
    // witness). Rail presses REPLACE the top level (the rail is only live
    // on states 1/7 anyway — the STATE lists say so).
    ScreenStack stack(kScreenMap);
    // `screen` stays the single read variable (every transition site below
    // updates BOTH it and the stack; a reference to topRef() would dangle
    // the first time push() resizes the vector).
    int screen = stack.top();
    // tSYS2-ROTATE HOLD LAW (BatModeWnd 0x1b3ab/0x1b513/0x1b578, docs/re/
    // _wip_tSYS2ROTATE.md): the rotate/zoom dials are HOLD, not latch — the
    // vendor state dword wnd+0x4f2f (bit0 rot-active/bit1 rot-dir, bit2
    // zoom-active/bit3 zoom-dir) is stepped by the interval-0 pump msg 58
    // every fire-loop pass and CLEARED by the release msg 59 the press
    // armed (0x1b4e6 -> queue 0x5669c). The right button does not arm the
    // release (help.txt batspin: right = continuous). sysHold mirrors
    // wnd+0x4f2f; sysHoldBtn = the axis mask the release clears (0 = button
    // not held). Dials: BATZOOMIN/OUT scale zs about the principal point;
    // BATROTLEFT/RIGHT spin the layout (yaw); RECENTER restores the
    // measured rest constants. Pump cadence kFireLoopMs 34 ms (tPF-7b).
    SysFieldCam systemCam;
    int sysHold = 0, sysHoldBtn = 0;
    // FIT LAW (pinned test_sysview_t410): at the DEFAULT zoom (zs=1) the
    // field is the measured t338 geometry (disc rows 253..440, chord 221 px
    // at y=346). Zoom is user-driven.
    bool gridOn = true;
    // tSYSSCR-1: TOGELEV is a TYPE 25 BUTTONSTATE 1 toggle (windows.txt) —
    // default ON like TOGGRID; the ON well is the maroon pal80 swap (F9 fit
    // 1.00 with swap / 0.00 raw on the t338 capture, where BOTH toggles read
    // ON). Elevation of the camera model itself = seam (tSYSSCR-2 camera);
    // the toggle STATE + well are what's measured.
    bool elevOn = true;
    // tSYSSCR-1 TWO-CLICK SELECT (planet.txt info01 + help batmode p2,
    // _wip_tSTARCLICK F10 seam 3): in the system display the FIRST planet
    // click SELECTS, the click AGAIN opens the planet screen. -1 = nothing
    // selected; reset on every entry into state 16. THE SELECTION MARKER IS
    // NOW CITED (tSYS2-A, docs/re/_wip_tSYS2A.md F3/F4b/F6 — supersedes the
    // uncited seam-S5 ring): a 25x24 1-px WHITE hollow rect centred on the
    // selected body's floating position, measured on the t9G-CRELL + t9E-VEGA
    // row-click witness pairs; the vendor BEFORE-frames have NO always-on
    // ring around any body, so the old colonised-dot ring is REMOVED (it
    // contradicted the measured entry frames).
    int sysSelDot = -1;
    // tSYS2-HOVER-PORT (D44 item 4; docs/re/_wip_tSYS2HOVER.md F1..F9): the
    // hovered system-field object. The vendor re-runs the painted-list
    // hit-test 0x1bdb4 + the text builder 0x1d7dc on EVERY hover message
    // (0x1bb1a) — the popup is bare anchored text redrawn per event, NOT a
    // window (windows.txt state 16 has no tooltip class). The port mirrors
    // this: SDL_MOUSEMOTION re-hits (change-only witness printf, the
    // research-hover-leg discipline) and the field painter draws the text
    // at the FIXED anchor kSysHoverTextAnchor (265,442). Reset on every
    // entry into state 16 (same sites as sysSelDot).
    SysHover sysHover{};
    // tSYS2-A (D43 item 2): the selected OBJECT-LIST row (systemRowList
    // index), -1 = none. The vendor row click selects via fn 0x16741's
    // mode-2 arm (0x16c0d mode-set, F4b); the port mirrors the SELECTION
    // (marker + row identity). The vendor's detail-panel repaint (header
    // object art + list->build-slots) is a NAMED SEAM pending its own
    // measurement — do not invent it.
    int sysSelRow = -1;
    // tP10-SHIPORDER (docs/re/_wip_tP10SHIPORDER.md F1/F2/F3): THE SELECTED
    // SHIP — the port's [win+0xaf] (the vendor keeps ONE selected object,
    // written by the three-tier clip lookup 0x1bdb4, and the highlight law
    // 0x1d662 `or byte[clip+0x33],1` fires for ANY clip whose record is that
    // object, ship clips included). Index into Campaign::fleet() (the
    // kind-4/5 vector — only a kind-4 ship has a clip at all, 0x1d6bb), -1 =
    // none. Set by a field click that resolves to a SELECTABLE ship
    // (sysShipSelectable: owner + kind-4, 0x1b9f6..0x1ba39), cleared by any
    // other field click (0x1b93d no-clip deselect / 0x1ba5e mode clear) and
    // at issue time (0x1bab3 `[win+0xaf] := -1`). Consumed by the map
    // order-issue affordance below. Reset on every entry into state 16 with
    // sysSelDot/sysSelRow.
    int sysSelShip = -1;
    // tP10-SHIPCMD-L4 POINT-ORDER ARM (D48 L4; docs/re/_wip_tP10SHIPL4.md
    // F1/F3/F7). THE VENDOR MODE WORD is [win+0xb7]: a ship-select click
    // sets mode 2 (0x1ba39), the FIRST empty-space click sets mode 3
    // (0x1b103) and computes the z from the cursor row (0x1bd80), the SECOND
    // empty-space click commits msg 0x326 action 5 (0x1b11d) and clears the
    // mode. The pending point triple [win+0x1d0a/0e/12] is updated by the
    // MOUSE-MOVE arm (mode 2: full triple via the hover projection 0x1bb70;
    // mode 3: ONLY the y slot via 0x1bd80 — x/z freeze at the first click,
    // F3). sysPointArmed IS mode 3; the triples are in the ship-record frame
    // (posX/posY/posZ, posY = the height/Yw axis, tQ11SHIPARMPORT W0).
    // sysPointValid mirrors the vendor's z-sentinel [win+0x1d0e] != 987654.375
    // (0x1b267 sets it when the cursor leaves the field bounds — the drag
    // aborts, F7 SENTINEL). Cleared on commit, on the right-click cancel
    // (msg-5 arm 0x1b20f clears the mode, F10), and at every state-16 entry.
    // sysPointMode MIRRORS [win+0xb7] (0 idle / 2 ship-selected / 3 z-drag
    // armed): the mode is NOT derived from sysSelShip because the commit arm
    // 0x1b11d keeps the selection while clearing the mode to 0, and a mode-0
    // empty click takes the 0x1b160 deselect relay — so after a commit the
    // NEXT empty click deselects (vendor-faithful), it does not re-arm.
    int sysPointMode = 0;
    bool sysPointValid = false;
    FieldPoint sysPointCursor{};  // the pending point (win+0x1d0a analog).
                                  // The FIRST click rewrites ONLY its y slot
                                  // (0x1bd80 writes [win+0x1d0e] alone), so
                                  // x/z stay frozen at the hover projection
                                  // while the drag moves y — the rubber band
                                  // is the VERTICAL foot->point dropline at
                                  // the frozen x/z (the D48 L4 "z line").
    // tP10-SHIPCMD-L2 (docs/re/_wip_tP10SHIPL2_F2.md F2/F4): the ship-context
    // pane state. THE VENDOR KEEPS TWO BYTES: [win+0xb9] pane mode (1 object
    // list / 2 SHIP detail / 3 planet detail / 4 OtherItems — writers
    // 0x158c0/0x15f35/0x15f25/0x158fe) and [win+0xba] the category-tab filter
    // (EXACTLY five writers: W 810->0 @0x16286, S 811->1 @0x15926, I
    // 812->4 @0x1594c, Z 813->5 @0x15972, plus the 0x15852 reset). The port
    // derives the mode from sysSelRow (>=0 + row.ship == mode 2), so only the
    // FILTER needs new state: 0=Weapons 1=Shields 4=Passive 5=Specials
    // (SysGizFilter, sysview.h). Default 0: the 0x15852 arm sets filter 0 on
    // pane entry. sysSelGizRow = the selected row WITHIN the filtered list
    // ([win+0xb0]/[win+0xb1] selected-system store, mode-2 click arm
    // 0x16076); sysArmedGiz = the gizmo idx whose row click ARMED the
    // awaiting-target block ([ship+0x62]=1 kind 5, 0x16094..0x1611b — the L6
    // precondition; the target-click leg is D48 L6, not this task). Reset at
    // every state-16 entry site with sysSelRow.
    int sysGizFilter = 0;
    int sysSelGizRow = -1;
    // THE TARGET-MODE ARM PAIR (tP10-SHIPCMD-L6, docs/re/_wip_tP10SHIPL6.md
    // F1): the vendor keeps [win+0xb0/b1] (selected-system store) on the RAIL
    // window and [win+0xb7]==1 (TARGET MODE) on the MAP window; the row click
    // 0x16076 stores the pair and, for a TARGETABLE gizmo (flags&0x40 CLEAR —
    // F1 correction), relays msg 0x51 (0x16147) which the map arm 0x1b7dd
    // turns into mode 1. The port keeps them as ONE consistent pair:
    // sysArmedGiz >= 0 == "system row selected AND map in target mode".
    // (The vendor lets the two skew — a NOTARGET (flags&0x40) row click
    // writes its fire-without-target block and CLEARS +0xb0/+0xb1 at 0x1611b
    // while the map stays mode 1, so the next field click posts a request
    // with a NULL row record into the 0x4a360 null deref — an unnamed vendor
    // edge the port refuses to reproduce: any non-targetable row click
    // disarms.)
    int sysArmedGiz = -1;
    // tP10-REPEAT-PORT (docs/re/_wip_tP10PANECTRLS.md F13b/F15/F16/F17):
    // the BatControlWnd LAST-COMMIT MEMORY [win+0xbf]/[win+0xc3]/[win+0xc4]
    // (writers: the 0x326 commit tail 0x15e08/0x15e0e/0x15e1b ONLY — census;
    // wipers: ctor 0x157fd, the 0x322-handler HEAD 0x15bb2 that every
    // target-mode click AND hover runs, and the OtherItems arm 0x162ce).
    // The Repeat button (msg 809, arm 0x15a8f) replays it; see
    // Campaign::repeatLastOrder for the predicates and the action dispatch.
    // WINDOW STATE, transient like sysPointMode (no save field, F17).
    ascend::game::Campaign::RepeatMemo sysRepeatMemo{};
    // tP10-OTHERITEMS (docs/re/_wip_tP10OTHERITEMS.md F1/F8): the vendor's
    // [win+0xb9] PANE MODE. 2/3 (ship/planet detail) stay DERIVED from
    // sysSelRow (tP10-SHIPCMD-L2); this variable only distinguishes the two
    // LIST flavours: 1 = My^Items (arm 0x158c0 store 1), 4 = Other^Items
    // (arm 0x158f3 store 4, the mode-4 painter 0x16c17 = the same two-loop
    // list with BOTH owner predicates INVERTED, F4). The CTOR SEED (F8,
    // 0x1582f..0x1584b + 72/72 save-ring measurement): [star+0x14] low7 ==
    // the star's colonised-owner mask, so the pane opens in mode 1 iff the
    // viewer COLONISES the viewed star, else mode 4 (seeded at every
    // state-16 entry site below).
    int sysPaneMode = 1;
    // tGIZMO-TARGETMODE F2/F3 (docs/re/_wip_tGIZMOTARGET.md): what the hover
    // leg resolved under the cursor WHILE sysArmedGiz >= 0 (the vendor's
    // [win+0xaf] hovered clip + the msg-0x322 verdict the leader-line colour
    // rides). Reset every motion event; only meaningful while armed.
    ascend::ui::SysTargetHover sysTargetHover{};
    // F1: ANY clip under the cursor (the vendor's +1 term tests [win+0xaf]
    // != 0 — sun/planet/lane/ship/decor all count, 0x1d39c clip list), which
    // is BROADEN than sysTargetHover.kind (targetable kinds only).
    bool sysTargetClipHovered = false;
    int played = 0;
    // tPF-1b: >0 when the harness turn cap ended the run; the final line
    // (after "ui ok: turn N") names it so it can never read like game-over.
    int capFired = 0;
    Uint32 nextAuto = autoplay ? SDL_GetTicks() + 250 : 0xFFFFFFFFu;
    // tPF-1 (D28 P7): NEXTTURNCONT continuous-advance latch. The vendor's
    // button (windows.txt ln556 msg 8, TYPE 25 BUTTONSTATE 0) advances time
    // continually until an attention event (help 1next2). A manual NEXT TURN
    // press cancels it (the vendor's one-day button is the stop control the
    // help text implies).
    // t631-ADVSPD (user notes General-5 "continuous advance too slow"): this
    // leg used to inherit the AUTOPLAY harness's 250 ms, which was never a
    // vendor number. The vendor cadence is MEASURED, not fitted — see
    // kContAdvanceTickMs (ui.h) for the two independent witnesses; the
    // autoplay leg keeps 250 ms because it is a harness instrument, not law.
    bool contMode = false;
    bool quit = false;
    // tPF-1d (D31): the SELF-DIAGNOSING quit. Every exit path names itself
    // here and prints "ui quit cause=... turn=N" before "ui ok" (the final
    // print below). Console-only; zero gameplay effect. std::string so the
    // victory leg can compose "victory:<ENUM>" without a dangling literal.
    std::string quitCause = "unknown";
    // tALTCHORDG-PORT — the Alt-G screenshot counter. The vendor keeps it in
    // DS+0x2b21e0: READ before the write (0x36048) and incremented AFTER the
    // write and the close (0x360cd/0x360d4), so the first press of a session
    // names scr000.gif and a FAILED write burns no number. Session-scoped here,
    // exactly as the vendor's word is session-scoped (it is RAM, never written
    // to ascend.cfg — the cfg is 12 bytes: three dwords, tALTCHORD-M F1-F3).
    unsigned altShotCounter = 0;
    // The Alt-G arm raises this and the paint tail services it (see the arm:
    // the grab must happen AFTER SDL_RenderPresent so the file holds the frame
    // the player just saw, not the previous one). Cleared by the tail whether
    // or not the write succeeded; the COUNTER only advances on success.
    bool altShotPending = false;
    // tESC-1 (D31 + vendor law, docs/re/_wip_tESC1.md): Escape at the
    // STACK BOTTOM does not exit the process — it returns to the TITLE
    // menu with the campaign alive in RAM. Vendor evidence: (1) the ESC
    // arm fn 0x54d18@0x54e96 only calls the pop FUN_00057020 — no exit
    // syscall anywhere in the chain; (2) t285 LIVE witness: one Escape at
    // the bare map ejected to the title menu while autosave kept writing
    // (in_game stayed True; work/r1/bank-t285-flip1255/); (3) 122/537
    // banked saves hold winmgr state 0 = title with a live campaign
    // (t337 census). Set ONLY by the escape legs (keyboard + corner
    // click); main.cpp re-enters the title loop when it comes back true.
    bool toTitle = false;

    // ---- t388: the campaign is a set of vendor SCREENS (state ids) -------
    // Screen law + citations: ui/statuslaw.h, docs/re/_wip_t388.md. Chrome
    // libraries load ONCE (files are 3-40 KB; per-frame reload would be
    // absurd). A screen whose lib refuses to load still draws frame + title
    // (honest degraded chrome, never a blank swap).
    // (t410: `screen` is the ScreenStack top reference, declared above.)
    // t402: planets.shp joins the set for the PLANETS LIST row spheres
    // (55 records = 11 groups x 5-size ladder 11/18/25/35/47, shp.md S23.3
    // — the group/size axes match the status row's type/size words; the
    // group law itself is a NAMED SEAM, see the row painter).
    // t427: suns.shp joins the set — THE ROW SUN (init 0x51954 resolves
    // "DATA\\suns.shp" into the row-paint slot global; selector = raw star
    // type, count 13 == the 13 starstat types; docs/re/_wip_t427.md F1/F2).
    // t406: 17np.shp joins the set — the PLANETALLOC backdrop candidate
    // (k0 639x479, decoded this session, docs/re/_wip_t406.md F6).
    // t410: 16battle.shp joins the set — the SYSTEM VIEW console faces
    // (TYPE-100 STATENUMBER 16 ln1140-1142; dims census _wip_t410 F3: the
    // lib has NO backdrop record, so backdropFor() declines it and only the
    // SHAPEFRAME-identified faces blit).
    // tRS-V1c: resring.shp joins at index 8 — the NODE RING sprites (4 x
    // 29x29 frames; law docs/re/_wip_tRSV1.md P3/P10). It is deliberately
    // OUTSIDE the libFor() 8-entry scan (screenShapeLib never names it).
    // tRS-V2p: restree.shp joins at index 9 — the 66-record PER-ROW disk
    // PICTURE library (record index == live row; every record bbox
    // (-25,-25) 24x24 measured this iteration; law research.md S9(a)).
    // tSYSSCR-1: 16battle.TMP joins at index 10 — the state-16 FULL-SCREEN
    // CHROME record (640x480 rec0; geometry EXACT vs the t338 capture at
    // frame/divider/console bezels, docs/re/_wip_tSYSSCR1.md F3/F4/F5).
    // Outside the libFor() scan (screenShapeLib never names a .tmp).
    const char* kLibFiles[11] = {"1starmap.shp", "10status.shp", "14intel.shp",
                                "20res.shp", "planets.shp", "17np.shp",
                                "16battle.shp", "suns.shp", "resring.shp",
                                "restree.shp", "16battle.tmp"};
    ascend::formats::ShapeLibrary kLibs[11];
    // tSYS2-BG (D43 item 6): the BACKGROUND STAR FIELD sprite library =
    // cos_star.shp ("STAR_SHAPES", windows.txt:208; 55 records, first 52 =
    // 13 star types x 4 distance classes of dots, docs/re/_wip_tSYS2BG.md
    // F7). Same file the new-game preview loads (title.cpp t200 law).
    ascend::formats::ShapeLibrary cosStarBgLib;
    {
        std::string serr;
        if (!cosStarBgLib.load(
                dataRoot + "/extracted/ascend01/data/cos_star.shp", &serr))
            std::printf("ui sysview cos_star refused: %s\n", serr.c_str());
        std::fflush(stdout);
    }
    // tSYS2-LANES-4 (D44 item 5 art half): lanes.shp is the vendor's LANE
    // MARKER library — batfx.txt line index 2, resolved to a shape-cache slot
    // by the system-view loader 0x1ad96..0x1ae5f (`mov word [esi+0x19c6],ax`)
    // and selected by the lane producer with class 2 (`mov ebx,2` 0x1d62a,
    // docs/re/_wip_tSYS2LANES-F20.md sec 3/4). Loaded as its own library (same
    // pattern as cosStarBgLib) rather than extending kLibFiles, whose libFor()
    // scan is bounded at 8 by the screenShapeLib name table.
    ascend::formats::ShapeLibrary lanesLib;
    {
        std::string serr;
        if (!lanesLib.load(
                dataRoot + "/extracted/ascend01/data/lanes.shp", &serr))
            std::printf("ui sysview lanes refused: %s\n", serr.c_str());
        std::fflush(stdout);
    }
    // tSYS2-BG2 (D44 item 7): nebulae.shp is the vendor's BACKGROUND PICTURE
    // library -- batfx.txt LINE 3, registered by the system-view loader
    // 0x1ad96..0x1ae4c into shape-cache slot 54 (measured 20/20 live saves via
    // the registry law ctx ds:0x9f10c + 0x7d0 + id*0x32), and selected by the
    // kind-4 item producer with CLASS 3 (`mov ebx,3` @0x1d74a). 9 records
    // (docs/re/_wip_tSYS2BG2.md F7: bbox-diff dims 56x70 .. 64x73, every bbox
    // centred on its anchor -- hotspot (-29,-35) of a 72x63 box in the library
    // metadata slot), so the blit is ANCHORED at scale 1.0 (the vendor writes
    // item+0xf = 0x10000 every frame, 0x1c349 -- never a depth scale).
    ascend::formats::ShapeLibrary nebulaeLib;
    {
        std::string serr;
        if (!nebulaeLib.load(
                dataRoot + "/extracted/ascend01/data/nebulae.shp", &serr))
            std::printf("ui sysview nebulae refused: %s\n", serr.c_str());
        std::fflush(stdout);
    }
    // tGIZMO-TARGETMODE F1 (docs/re/_wip_tGIZMOTARGET.md): MOUSE.SHP is the
    // CURSORSHAPE library — windows.txt attaches CURSORSHAPE 2 to exactly two
    // windows (BatModeWnd L1186 = the system map, cosmos L216), and the
    // chooser fn 0x1be10 indexes THIS library (already loaded above for the
    // exit-corner glyph) by base+mode-offset+hover. Measured record content
    // (validated r1_shp_unifiedlaw parse + game.pal): k2 green ramp (idle),
    // k3 blue+yellow ramp (idle over a clip), k10 the light-blue ring
    // {105..107,109..111,151} (target mode, nothing under the cursor), k11
    // the SAME ring plus reds {82,83} (target mode over a clip) — the D48a
    // witness "plain circle -> light-blue ring + red cross".
    // The currently-installed SDL cursor built from mouseLib (-2 = none
    // installed, -1 = installed default arrow). Rebuilt only when the
    // computed record id CHANGES (the vendor's chooser runs per hover msg
    // but SetCursor per-frame would churn the OS).
    int installedCursorRec = -2;
    SDL_Cursor* installedCursor = nullptr;
    for (int i = 0; i < 11; i++) {
        std::string lerr;
        if (!kLibs[i].load(dataRoot + "/extracted/ascend01/data/" + kLibFiles[i],
                           &lerr))
            std::printf("ui chrome lib refused %s: %s\n", kLibFiles[i],
                        lerr.c_str());
    }
    // t418b PLANET-VIEW ART libs: planalNN.shp (11 libs x 5 recs, dims
    // ladder 47/75/103/140/189 verified this session from the directories —
    // the size axis is cited, the terrainRow->lib axis is the [inferred] F4
    // seam) is THE PLANET PICTURE; planitem.shp (40 x ~33px, record index ==
    // itemIdx, shp.md S23.4 1:1 pixel-match law) is the structure art ON the
    // tiles. Refusal degrades to bare tiles (never a blank screen swap).
    ascend::formats::ShapeLibrary planalLibs[11];
    for (int i = 0; i < 11; i++) {
        char fname[32];
        std::snprintf(fname, sizeof(fname), "planal%02d.shp", i);
        std::string lerr;
        if (!planalLibs[i].load(dataRoot + "/extracted/ascend01/data/" + fname,
                                &lerr))
            std::printf("ui planal lib refused %s: %s\n", fname,
                        lerr.c_str());
    }
    ascend::formats::ShapeLibrary planitemLib;
    // tPLN2-5: 8shipdes.shp — the SHIPDESSCREEN tab tile library (windows.txt
    // TYPE-100 STATENUMBER 8 ln862-864 names DATA\8SHIPDES.SHP; records 1..7
    // widths 30/69/30/30/30/30/30 match the seven tab rects 485,7-632,76 in
    // FILE ORDER, the SHAPEFRAME n -> record n-1 family). REC 0 IS NOT
    // GARBAGE (t631-SHIPBUILD2-A corrects T10's "dims garbage, no backdrop"
    // call): the bbox-diff law (shp.cpp tA1, slot-N quad L,T,R,B =
    // -36,-18,37,18) decodes it as the 74x37 EMPTY-CELL DIAMOND the hull
    // grid blits (docs/re/_wip_t631SHIPBUILD2.md F2 — witness-measured on
    // the user's t631 screenshot). Refusal degrades to vector tab boxes.
    ascend::formats::ShapeLibrary shipdesLib;
    {
        std::string lerr;
        if (!shipdesLib.load(
                dataRoot + "/extracted/ascend01/data/8shipdes.shp", &lerr))
            std::printf("ui shipdes lib refused: %s\n", lerr.c_str());
    }
    // t631-SHIPBUILD2-A: 8shipdes.TMP — the state-8 FULL-SCREEN CHROME
    // record (N=1, rec0 dims 639x479 = 640x480 content; loader.md:87 lists
    // it among the loaded libs, datafiles.md:67 names referrer 0x5a305; the
    // 16battle.tmp precedent above). Decoded (docs/re/_wip_t631SHIPBUILD2.md
    // F3): outer border rows 0..3/473..478 cols 0..3/636..638, the
    // panel-divider horizontal rows 106..110, the rail divider vertical col
    // 480, the top-left status box, the top-centre viewport box and the 2x4
    // icon-pad grid — 5/5 long frame lines match the user's t631 original
    // screenshot within +-2 px at scale 1.283. THIS is the frame the port
    // drew as a vector rect (tPLN2-5 stand-in) until now.
    ascend::formats::ShapeLibrary shipdesTmpLib;
    {
        std::string lerr;
        if (!shipdesTmpLib.load(
                dataRoot + "/extracted/ascend01/data/8shipdes.tmp", &lerr))
            std::printf("ui shipdes tmp lib refused: %s\n", lerr.c_str());
    }
    // tSHIPYARD-4b F3: gizmos.shp — the GIZLIST row-ICON library. The row
    // painter 0x4d6e3 fetches cache 0x9f10c slot WORD [0x6fd7c]; slot 28 is
    // gizmos.shp in every banked save (tSHIPYARD1 F7 residency census) and
    // the loader 0x3155c fills the [ebx+0x6fd42] name/slot table. count=76 ==
    // the gizmo table rows, so the record index IS THE GIZMO ID (0-based).
    // Refusal degrades to text-only rows (the pre-4b posture).
    ascend::formats::ShapeLibrary gizmoLib;
    {
        std::string lerr;
        if (!gizmoLib.load(
                dataRoot + "/extracted/ascend01/data/gizmos.shp", &lerr))
            std::printf("ui gizmo lib refused: %s\n", lerr.c_str());
    }
    // tPF-4 SHIP ROW ART (docs/re/_wip_tPF4.md P4/P6): item 23 swaps the
    // shape word WORD[ds:0x6fd80] for WORD[ds:0x6fd60 + 2*INDEX].
    // tSYS2-SHIPART (2026-12-09): INDEX IS THE OWNER, NOT THE SPECIES.
    // Measured on 642 banked saves across TWO game lineages
    // (scripts/tSYS2SHIPART_owner_arbiter.py): the slot table's CONTENT is the
    // game's ROSTER — lineage A (owner->spec 19,2,11,0,9) holds
    // smship19/02/11/00/09, lineage B (20,4,18,0,9) holds smship20/04/18/00/09,
    // i.e. slot i = smship{species of owner i} (owner law yes 10 / no 0;
    // species law yes 0 / no 10). The tPF-4 "r = specnum" reading and the
    // kShipShapeFile "permutation" were lineage A's roster read as a constant,
    // so loading kShipShapeFile here baked ONE GAME'S ROSTER into every game.
    // Load per OWNER from the campaign's measured roster instead
    // (Campaign::speciesRoster, speciesRosterDraw / income-law S-TSYSSCR21);
    // refusal just falls back to the planitem icon for that owner, the
    // lib-refusal precedent. SEAM TPLV2-A CLOSED, then CORRECTED here.
    ascend::formats::ShapeLibrary smshipLibs[7];
    {
        const auto& roster = camp.speciesRoster();
        // Owners are 0..ownerCount-1 with ownerCount <= 7 (NUMCONTROLS 7,
        // campaign.h aiCount <= 6); clamp to the 7-slot array defensively.
        const int nOwner = std::max(1, std::min(7, camp.ownerCount()));
        for (int i = 0; i < nOwner; i++) {
            // Owner i's lib = smship{roster[i]}.shp (the measured slot law).
            // kShipShapeFile is the no-roster fallback ONLY (it is the banked
            // corpus's roster, not a vendor permutation).
            const int specFile =
                i < int(roster.size()) && roster[size_t(i)] >= 0 &&
                        roster[size_t(i)] < 21
                    ? roster[size_t(i)]
                    : kShipShapeFile[i];
            char fname[32];
            std::snprintf(fname, sizeof(fname), "smship%02d.shp", specFile);
            std::string lerr;
            if (!smshipLibs[i].load(
                    dataRoot + "/extracted/ascend01/data/" + fname, &lerr))
                std::printf("ui smship lib refused %s: %s\n", fname,
                            lerr.c_str());
        }
    }
    // t631-SHIPBUILD2-R1 DRYDOCK VIEWPORT (docs/re/_wip_t631SHIPBUILD2R1.md
    // F2..F7): dkshipNN.shp is the ship-design screen's 3D-viewport art —
    // 21 libs x 4 records x 315x223, record == HULL CLASS at a fixed camera
    // angle. The vendor loads it per OWNER: the paint at 0x4ea81 reads cache
    // slot WORD[0x6fd6e + 2*player-owner] (0x7458e = player owner index),
    // the same roster-keyed slot law tSYS2-SHIPART measured for the smship
    // WORD[0x6fd60+2*owner] family, and FUN_00023388 preloads the names per
    // race row (sprintf DATA\DKSHIP%02d.SHP from byte[row+7] = species lib
    // id). Load per OWNER like smshipLibs above; the player slot is all the
    // design screen ever reads. kShipShapeFile is the no-roster fallback
    // (same posture as smshipLibs).
    ascend::formats::ShapeLibrary dkshipLibs[7];
    {
        const auto& roster = camp.speciesRoster();
        const int nOwner = std::max(1, std::min(7, camp.ownerCount()));
        for (int i = 0; i < nOwner; i++) {
            const int specFile =
                i < int(roster.size()) && roster[size_t(i)] >= 0 &&
                        roster[size_t(i)] < ascend::ui::kDrydockLibCount
                    ? roster[size_t(i)]
                    : ascend::ui::kShipShapeFile[i];
            char fname[32];
            std::snprintf(fname, sizeof(fname), "dkship%02d.shp", specFile);
            std::string lerr;
            if (!dkshipLibs[i].load(
                    dataRoot + "/" + ascend::ui::kDrydockLibDir + "/" + fname,
                    &lerr))
                std::printf("ui dkship lib refused %s: %s\n", fname,
                            lerr.c_str());
        }
    }
    // t428: the three STRIP gauge libraries (planetstrip.h: each 21 x
    // 107x99, record == the compressed gauge level; the windows.txt
    // TYPE-29 rects are 108x100 so the record fills its panel). Refusal
    // just leaves that panel empty (the t427 row-lib precedent).
    ascend::formats::ShapeLibrary stripGaugeLibs[3];
    for (int i = 0; i < 3; i++) {
        std::string lerr;
        if (!stripGaugeLibs[i].load(
                dataRoot + "/extracted/ascend01/data/" + kStripGaugeLibs[i],
                &lerr))
            std::printf("ui strip lib refused %s: %s\n", kStripGaugeLibs[i],
                        lerr.c_str());
    }
    {
        std::string lerr;
        if (!planitemLib.load(dataRoot + "/extracted/ascend01/data/planitem.shp",
                              &lerr))
            std::printf("ui planitem lib refused: %s\n", lerr.c_str());
    }
    // t400: raceflag.shp (21 x 14x24 species flags for the Species rail
    // row; law ui/hudlayout.h). Refusal just drops the two flags.
    ascend::formats::ShapeLibrary raceflagLib;
    {
        std::string ferr;
        if (!raceflagLib.load(dataRoot + "/extracted/ascend01/data/raceflag.shp",
                              &ferr))
            std::printf("ui raceflag lib refused: %s\n", ferr.c_str());
    }
    // tSYSSCR-9j: shipicon.shp — the system-view SHIP-ROW pip column lib
    // (slot [0x6fd8a]=35; 12 records, rec 0 = 8x7 green-ramp pip glyph,
    // indices {16,17,19}; law ui/sysview.h + docs/re/_wip_tSYSSCR9j.md).
    ascend::formats::ShapeLibrary shipiconLib;
    {
        std::string ferr;
        if (!shipiconLib.load(
                dataRoot + "/extracted/ascend01/data/shipicon.shp", &ferr))
            std::printf("ui shipicon lib refused: %s\n", ferr.c_str());
    }
    // t436b SPECIES-SCREEN PORTRAIT ART [measured t252, _wip_t436.md F5/F7]:
    // the ringed home-star portraits are smrace<specnum> record 0 (49x49)
    // scaled 2x clipped to r49, ringed by racering k<colour idx> (53x53)
    // scaled 2x — the band r50..55 == the measured three-tone owner ring
    // (t423c2 ring-index law reconfirmed by the palette census F8: racering
    // palettes decode green/purple/gold/orange == the four measured rings).
    // Same refuse-once lazy-cache pattern as title.cpp's portraitFor.
    ascend::formats::ShapeLibrary raceringLib;
    {
        std::string rerr;
        if (!raceringLib.load(
                dataRoot + "/extracted/ascend01/data/racering.shp", &rerr))
            std::printf("ui species racering refused: %s\n", rerr.c_str());
    }
    // tPF5-A POPUP FRAME LIB (D28 item 9): ds:0x6fd8e == lib id 37 ==
    // 'data\help.shp' (live-RAM 60/60 saves, scripts/tPF5A_indlib.py); the
    // msg-50 builder blits record 0 at the widget origin (0x3dbb3..0x3dbd5).
    // Refusal falls back to the tPL-B2 dim backing (silent-degrade law).
    ascend::formats::ShapeLibrary indPopupFrameLib;
    {
        std::string herr;
        if (!indPopupFrameLib.load(
                dataRoot + "/extracted/ascend01/data/help.shp", &herr))
            std::printf("ui popup frame lib refused: %s\n", herr.c_str());
    }
    // t631-POPUPART: reuse the planitemLib loaded above (line ~598) for the
    // event01 completion popup's PROJECT ART slot (slot 30 == gwshare line
    // index 30, docs/re/_wip_t631POPUPART.md W9).
    std::vector<ascend::formats::ShapeLibrary> speciesPortraitLibs(21);
    std::vector<bool> spTried(21, false), spOk(21, false);
    const auto speciesPortraitFor = [&](int specnum)
        -> const ascend::formats::ShapeLibrary* {
        if (specnum < 0 || specnum > 20) return nullptr;
        if (!spTried[size_t(specnum)]) {
            spTried[size_t(specnum)] = true;
            std::string perr;
            spOk[size_t(specnum)] = speciesPortraitLibs[size_t(specnum)].load(
                dataRoot + "/extracted/ascend01/data/" +
                    portraitLibName(specnum),
                &perr);
            if (!spOk[size_t(specnum)])
                std::printf("ui species portrait refused: smrace%02d: %s\n",
                            specnum, perr.c_str());
            std::fflush(stdout);
        }
        return spOk[size_t(specnum)] ? &speciesPortraitLibs[size_t(specnum)]
                                     : nullptr;
    };
    // t409 ABILITY DIALOG panels (ui/abilitylaw.h): the help.txt abilNN
    // blocks that the vendor's msg-5 opener sprintf's into ABILITYWIN.
    // Refusal = the Special Ability press logs the seam and no-ops (never
    // a blank/garbled modal).
    std::vector<AbilityPanel> abilityPanels;
    // tRES23: the abresNN RESULT panels (the FIRE leg's swap target,
    // 0x37cad sprintf("abres%02d") + 0x33f40). 14 blocks, charged indices
    // only; refusal clears BOTH sets (a result panel without its abil
    // partner is meaningless).
    std::vector<AbilityPanel> abilityResultPanels;
    {
        std::string aerr;
        if (!loadAbilityPanels(dataRoot + "/extracted/ascend00/help.txt",
                               &abilityPanels, &aerr)) {
            std::printf("ui ability panels refused: %s\n", aerr.c_str());
            abilityPanels.clear();
        }
        if (!loadAbilityResultPanels(dataRoot + "/extracted/ascend00/help.txt",
                                     &abilityResultPanels, &aerr)) {
            std::printf("ui ability result panels refused: %s\n", aerr.c_str());
            abilityResultPanels.clear();
        }
    }
    // t400 FRAME TEXTURE (mapchrome.h law): one static texture over the
    // measured bands (alpha 0 elsewhere), built ONCE — 87k draw-points per
    // frame would be absurd. Deterministic per pixel (no rng_).
    SDL_Texture* frameTex = nullptr;
    {
        frameTex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                     SDL_TEXTUREACCESS_STATIC, kDisplayW,
                                     kDisplayH);
        if (frameTex) {
            std::vector<uint32_t> px(size_t(kDisplayW) * kDisplayH, 0u);
            for (int b = 0; b < kTextureBandCount; b++)
                for (int y = kTextureBands[b].y0; y <= kTextureBands[b].y1; y++)
                    for (int x = kTextureBands[b].x0; x <= kTextureBands[b].x1; x++) {
                        const RGB c = textureColourAt(x, y);
                        px[size_t(y) * kDisplayW + x] =
                            0xFF000000u | (uint32_t(c.r) << 16) |
                            (uint32_t(c.g) << 8) | c.b;
                    }
            SDL_UpdateTexture(frameTex, nullptr, px.data(),
                              kDisplayW * int(sizeof(uint32_t)));
        }
    }
    std::fflush(stdout);
    // t417b STATUS BACKDROP TEXTURES [measured law ui/statusbg.h]: the
    // status screen's perimeter bands (four edges, textureColourAt family)
    // and the header speckle band (per-pixel weighted census F5), each
    // built ONCE (18k+ draw-dots per frame would be absurd). Deterministic
    // per pixel; no engine rng_. Alpha 0 everywhere else.
    SDL_Texture* statusPerimTex = nullptr;
    SDL_Texture* statusSpeckleTex = nullptr;
    {
        statusPerimTex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                          SDL_TEXTUREACCESS_STATIC,
                                          kDisplayW, kDisplayH);
        if (statusPerimTex) {
            std::vector<uint32_t> px(size_t(kDisplayW) * kDisplayH, 0u);
            for (int b = 0; b < kStatusTextureBandCount; b++)
                for (int y = kStatusTextureBands[b].y0;
                     y <= kStatusTextureBands[b].y1; y++)
                    for (int x = kStatusTextureBands[b].x0;
                         x <= kStatusTextureBands[b].x1; x++) {
                        const RGB c = textureColourAt(x, y);
                        px[size_t(y) * kDisplayW + x] =
                            0xFF000000u | (uint32_t(c.r) << 16) |
                            (uint32_t(c.g) << 8) | c.b;
                    }
            SDL_UpdateTexture(statusPerimTex, nullptr, px.data(),
                              kDisplayW * int(sizeof(uint32_t)));
        }
        statusSpeckleTex = SDL_CreateTexture(
            ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC,
            kStatusSpeckleRect.x1 - kStatusSpeckleRect.x0 + 1,
            kStatusSpeckleRect.y1 - kStatusSpeckleRect.y0 + 1);
        if (statusSpeckleTex) {
            const int w = kStatusSpeckleRect.x1 - kStatusSpeckleRect.x0 + 1;
            std::vector<uint32_t> px(size_t(w) *
                                         (kStatusSpeckleRect.y1 -
                                          kStatusSpeckleRect.y0 + 1),
                                     0u);
            for (int y = kStatusSpeckleRect.y0; y <= kStatusSpeckleRect.y1;
                 y++)
                for (int x = kStatusSpeckleRect.x0; x <= kStatusSpeckleRect.x1;
                     x++) {
                    const RGB c = statusSpeckleAt(x, y);
                    px[size_t(y - kStatusSpeckleRect.y0) * w +
                       (x - kStatusSpeckleRect.x0)] =
                        0xFF000000u | (uint32_t(c.r) << 16) |
                        (uint32_t(c.g) << 8) | c.b;
                }
            SDL_UpdateTexture(statusSpeckleTex, nullptr, px.data(),
                              w * int(sizeof(uint32_t)));
        }
    }
    // tPF-11 RESEARCH CHROME TEXTURE [measured law ui/statusbg.h, D28 item
    // 22 "the mineral framing is missing from this screen"]: perimeter bands
    // + right-panel border/well in the textureColourAt family, built ONCE
    // over the six kResChromeBands (alpha 0 elsewhere).
    SDL_Texture* resChromeTex = nullptr;
    {
        resChromeTex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                        SDL_TEXTUREACCESS_STATIC,
                                        kDisplayW, kDisplayH);
        if (resChromeTex) {
            std::vector<uint32_t> px(size_t(kDisplayW) * kDisplayH, 0u);
            for (int y = 0; y < kDisplayH; y++)
                for (int x = 0; x < kDisplayW; x++) {
                    if (!resChromeBandAt(x, y)) continue;
                    const RGB c = textureColourAt(x, y);
                    px[size_t(y) * kDisplayW + x] =
                        0xFF000000u | (uint32_t(c.r) << 16) |
                        (uint32_t(c.g) << 8) | c.b;
                }
            SDL_UpdateTexture(resChromeTex, nullptr, px.data(),
                              kDisplayW * int(sizeof(uint32_t)));
        }
    }
    // t436b SPECIES-WELL TEXTURE (mapchrome.h speciesWellAt law): the state-7
    // header slot + the row slots of UNKNOWN species paint the dark-speckle
    // well [measured t252: header/slot4/5/6 = (8,12,16)~50-63% + (0,0,0)
    // ~26-47% + (8,28,49) families; populated slots are flat navy, NOT this
    // field]. Built once over the seven kRaceRows rects; populated slots are
    // OVERPAINTED flat navy by the content branch (the well under them is
    // never visible, so no per-frame knowledge check is needed here).
    SDL_Texture* speciesWellTex = nullptr;
    {
        speciesWellTex = SDL_CreateTexture(
            ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC,
            kDisplayW, kDisplayH);
        if (speciesWellTex) {
            std::vector<uint32_t> px(size_t(kDisplayW) * kDisplayH, 0u);
            for (int s = 0; s < 7; s++)
                for (int y = kRaceRows[s].y0; y <= kRaceRows[s].y1; y++)
                    for (int x = kRaceRows[s].x0; x <= kRaceRows[s].x1; x++) {
                        const RGB c = speciesWellAt(x, y);
                        px[size_t(y) * kDisplayW + x] =
                            0xFF000000u | (uint32_t(c.r) << 16) |
                            (uint32_t(c.g) << 8) | c.b;
                    }
            SDL_UpdateTexture(speciesWellTex, nullptr, px.data(),
                              kDisplayW * int(sizeof(uint32_t)));
        }
    }
    // t410 HOME-STAR DIAGNOSTIC (display-only, zero rng): the projected
    // home-star pixel under the DEFAULT camera, printed once so a witness
    // can click the map->system-view entry without guessing a pip.
    {
        const int hs = camp.homeStarFor(ag::kPlayer);
        if (hs >= 0 && hs < int(camp.galaxy().stars.size())) {
            const Pt hp = projectStar(cam, camp.galaxy().stars[size_t(hs)]);
            std::printf("ui home star %s at %d,%d\n",
                        camp.galaxy().stars[size_t(hs)].name.c_str(), hp.x,
                        hp.y);
            std::fflush(stdout);
        }
    }
    // Index into kLibs for a screen, or -1.
    auto libFor = [&](int s) -> int {
        const char* want = screenShapeLib(s);
        if (!want) return -1;
        for (int i = 0; i < 8; i++)
            if (std::string(kLibFiles[i]) == want) return i;
        return -1;
    };
    // FULL-BACKDROP test [measured t388]: the backdrop class (10status k0,
    // 4loadgam k0, 2savegam k0) is a single record at screen size (639x479);
    // 1starmap k0 (158x75), 14intel k0 (18x18) and 20res k0 (15x30) are
    // element art. Only the screen-size record is blitted full-frame;
    // element libs get frame+title chrome instead. Mechanical size test,
    // not a per-file whitelist.
    auto backdropFor = [&](int i) -> bool {
        if (i < 0 || kLibs[i].count() == 0) return false;
        const auto& r = kLibs[i].record(0);
        return r.width >= 600 && r.height >= 400;
    };

    // Advances one turn; plays bang01 iff a NEW "captured" event appeared
    // (sample names verbatim from soundfx.txt, docs/re/audio.md §5).
    auto advanceOnce = [&] {
        if (camp.over()) return;
        const size_t before = camp.events().size();
        camp.advance();
        ++played;
        if (audio) {
            const auto& ev = camp.events();
            for (size_t i = before; i < ev.size(); i++)
                if (const char* sfx = sfxForEvent(ev[i].text)) {
                    audio->play(sfx);  // t404: sfxForEvent law (audio.md §5)
                    break;
                }
        }
    };

    // t425: the Escape CHAIN factored out so the corner "Exit <ESC>" popup
    // click performs the SAME action the glyph names (t419 drew it; the D17
    // grade row: "corner popup drawn but INERT"). t409 modal precedence +
    // t410 one-level unwind + quit-at-bottom, verbatim.
    auto doEscape = [&](const char* escCause) {
        if (abilityOpen) {
            abilityOpen = false;
            abilityResult = false;  // tRES23: Escape == the generic dismiss
                                    // (0x33ff8), which tears the dialog down
                                    // including any swapped-in abresNN panel
            std::printf("ui ability dialog dismiss (esc)\n");
            std::fflush(stdout);
        } else if (screen == kScreenPlanet && projectOpen) {
            // PLANLIST msg 2 (0x3ad0e..0x3ad21): the project list closes and
            // the popup is untouched (the vendor tests PLANLIST's +0x35 flag
            // BEFORE PLSQUARE's).
            projectOpen = false;
            std::printf("ui planet project-list closed (esc)\n");
            std::fflush(stdout);
        } else if (screen == kScreenPlanet && planetPopupOpen) {
            // PLSQUARE msg 2 (0x3ad32..0x3ad42): the square popup tears down
            // — the same teardown the popup's OK button drives
            // (t631-PRODBOXPOPUP).
            planetPopup.clear();
            planetPopupIds.clear();
            planetPopupOpen = false;
            std::printf("ui planet popup dismissed (esc)\n");
            std::fflush(stdout);
        } else if (screen == kScreenPlanet) {
            // tP10-ESCPLANET (docs/re/_wip_tP10PLANETESC.md F12/F13). IDLE
            // planet screen + Escape POPS THE SCREEN 17 -> 16 — the SAME pop
            // every other screen takes. The tP10-PLANET-ESCAPE inert leg was
            // built on a mis-decoded jump table: the queue runner's dispatch
            // `0x55e86 jmp dword cs:[eax*4+0x215220]` (cmp dx,8 -> 9 cases)
            // resolves at payload base 0x215220-P0 = 0x55dd0, where ALL NINE
            // entries land on instruction boundaries of a linear walk of the
            // runner; the old base 0x55dd4 shifted the table one slot LEFT and
            // read case 4 (0x55fcb, the message-string builder) as case 3.
            // THE REAL case 3 is 0x55ead:
            //     mov edx,-1 / mov eax,ebp / call 0x57020 / jmp 0x56347
            // — the pop 0x57020 with the SAME edx=-1 the hotkey arm 0x54ebe
            // passes for every non-17 state, unguarded.
            // THE VENDOR LAW IS A DEFERRAL, NOT A SUPPRESSION (F13): the
            // hotkey arm 0x54e96 gates state 17 out of the IMMEDIATE pop and
            // returns -1 so the pump broadcasts msg 3 to the windows first;
            // PLANETALLOC's ESC arm 0x3ad05 closes the list (0x3ad0e) else the
            // popup (0x3ad32) — both DONE, no queue — and only the
            // nothing-open leg 0x3ad4c queues msg TYPE 3, which the runner
            // pops. Queue type 3 is the generic deferred screen-pop request:
            // 0x35715 / 0x36bbf / 0x52045 post it identically and the arm
            // reads none of the record's params (the zeroed scan code is an
            // unused parameter, not a re-dispatch trick).
            // Nothing else is cleared: the vendor msg-2 hide arm 0x30d63
            // touches only +0x39/+0x35/focus, so an armed tile pick and a
            // pending builder survive the hide, and the pop does not touch
            // them either (0x57020 only edits the level stack at core+0x4736
            // /+0x4756/+0x4758 and calls the set-state 0x56e10). The depth-0
            // guard 0x5702f (depth==0 -> return 0, no pop) is stack.escape()
            // returning false: nothing pops and nothing quits, so the arm must
            // not fall through to the bottom-of-stack title ejection.
            if (stack.escape()) {
                const int from = screen;
                screen = stack.top();
                std::printf("ui screen %s -> %s (esc)\n",
                            screenName(from), screenName(screen));
                std::fflush(stdout);
            }
        } else if (screen == kScreenShipDesign) {
            // tPLN2-5: SHIPDESSCREEN is a WINDOW, not a chain level — the
            // vendor ESC pops the state stack (t252 live: "fleet list <-
            // design screen") and the window closes WITH its level. The
            // binding dies with the window (msg-52 handler 0x3b80d binds a
            // fresh ship per open; no persistent window state survives).
            // tP10-SHIPNAME: leaving the design screen RE-OPENS the planet
            // window, and the PLANETALLOC msg-1 tail 0x3ab55 runs the name
            // stager 0x3c978 there — armed cell + bound design -> the name
            // dialog. Capture the binding NOW (it dies with designShipStar)
            // and fire the dialog on the next planet-screen frame; the arm is
            // CONSUMED either way (0x3ca6d clears w+0xb0 unconditionally).
            // The binding test inlines designOrbiterIdx()/pendingDesignSlotsAt
            // (defined later in this scope): orbiter for the star, else the
            // queue pair while a Ship build is pending.
            if (shipNameArmed) {
                bool designBound = false;
                for (const auto& o : camp.orbiters())
                    if (o.orbitStar == designShipStar) { designBound = true; break; }
                if (!designBound && designShipStar >= 0 &&
                    designShipStar < int(camp.galaxy().stars.size())) {
                    const auto& ps = camp.planetAt(designShipStar);
                    designBound = ps.pendingItem >= 0 &&
                                  ps.pendingItem == camp.itemByName("Ship");
                }
                if (ascend::ui::shipNameDialogOpens(true, designBound)) {
                    shipNameAsk = true;
                    shipNameStar = designShipStar;
                }
            }
            shipNameArmed = false;  // 0x3ca6d: the stager consumes the arm
            designShipStar = -1;  // the vendor closes the window
            stack.escape();
            screen = stack.top();
            std::printf("ui screen %s -> %s (esc)\n",
                        screenName(kScreenShipDesign), screenName(screen));
            std::fflush(stdout);
        } else if (stack.escape()) {
            const int from = screen;
            screen = stack.top();
            std::printf("ui screen %s -> %s (esc)\n",
                        screenName(from), screenName(screen));
            std::fflush(stdout);
        } else {
            // tESC-1 (D31): the bottom of the stack is NOT the end of the
            // process. Vendor ESC pops one level and never exits (fn
            // 0x54d18 ESC arm 0x54e96 -> FUN_00057020 pop; no exit path
            // anywhere in the chain), and at the map level the ejection
            // lands on the TITLE menu with the campaign alive in RAM —
            // t285 LIVE witness + state-0 census (citations: _wip_tESC1,
            // ui.cpp quitCause block). Port law: name the cause, set the
            // to-title flag, unwind out of the loop.
            quitCause = escCause;  // tPF-1d: which input hit the bottom
            toTitle = true;
            quit = true;
        }
    };

    // tPLN2-5 THE SHIP-ORDER -> SHIP-DESIGN OPEN (D43 item 5; the vendor's
    // msg-0x34 tail 0x3b4ab -> handler 0x3b80d opens window "SHIPDESSCREEN"
    // bound to the ordered cell's ship). Port: push state 8 (windows.txt
    // STATE "1 8") bound to the star; Escape pops it (t252 live: ESC unwinds
    // one level). The vendor binds a SHIP RECORD (0x39760 get/create on the
    // orbital cell); the port's ship record exists only after completion, so
    // the binding is the STAR (named seam: per-ship design state OQ-019).
    auto designGizmos = [&]() {
        std::vector<ag::Gizmo> gz;
        for (int gi = 0; gi < camp.gizmoCount(); ++gi)
            if (const auto* g = camp.gizmoAt(gi)) gz.push_back(*g);
        return gz;
    };
    // 0x4e5e4 TAIL (F9): after a category change (or at open), reset the
    // selection to NONE, then copy the rail's FIRST row into the selection
    // when the rail is non-empty (`WORD [[win+0xc5]+0x8c7] != 0` ->
    // `[win+0xbb] = 0x32f34(gizlist, 0)`).
    auto designAutoSelect = [&]() {
        designSelGizmo = -1;
        // tSHIPYARD-4b F4b: the rail REFILL 0x4dcb4 calls 0x32fdc, whose tail
        // 0x32fd0..0x33027 clears the item count AND writes [win+0x8cf] =
        // 0xffff — refilling the rail CLEARS THE LIST CURSOR. So switching
        // category selects a new gizmo for placement but shows NO bar.
        designRailCursor = -1;
        const auto rows = ascend::ui::shipDesignRailRows(
            designGizmos(), designTabMsg, camp.playerTechs());
        if (!rows.empty()) designSelGizmo = rows.front();
    };
    auto openShipDesign = [&](const char* why, bool armNameDialog) {
        designShipStar = planetStar;
        // tP10-SHIPNAME TRIGGER ARM (0x3b36f/0x3b4c9 arm WORD[w+0xb0] THEN
        // send msg 0x34 0x3b38b/0x3b4e9 -> handler 0x3b80d opens SHIPDESSCREEN):
        // only the PLANET-screen routes arm the cell; the fleet-row msg-5
        // route 0x51f5d opens the window WITHOUT arming, so leaving that route
        // shows no name dialog (0x3ab5c `cmp eax,0xffff / jge` skips the
        // stager). The arm is consumed on the design screen's exit.
        shipNameArmed = armNameDialog;
        shipNameAsk = false;
        // F9 (0x4dfb8 msg-1 init): opening with no gizmo selected SELECTS
        // CATEGORY 4 = Generator = the ENERGY tab (msg 55); the selector
        // 0x4e5e4 then auto-selects the rail's FIRST row when the rail is
        // non-empty. The old "default WEAPONS 51, opened-tab unrecovered"
        // seam is CLOSED by 0x4dfb8.
        designTabMsg = ascend::ui::kShipDesignTabs[5].sendMessage;  // ENERGY 55
        designSelGizmo = -1;
        designHoverCell = -1;
        stack.push(kScreenShipDesign);
        screen = kScreenShipDesign;
        std::printf("ui ship-design open (%s) star %d\n", why, planetStar);
        std::fflush(stdout);
        designAutoSelect();  // 0x4e5e4 auto-select first rail row (F9)
    };
    // tSHIPYARD-3 THE ORBITER RECORD THE WINDOW EDITS: the vendor binds a
    // ship record (0x39760 get/create on the orbital cell); the port's
    // binding is the STAR (tPLN2-5 named seam), so the record is the star's
    // orbiter. -1 when the star has no orbiter (placement is then a no-op).
    auto designOrbiterIdx = [&]() -> int {
        const auto& orbs = camp.orbiters();
        for (size_t i = 0; i < orbs.size(); ++i)
            if (orbs[i].orbitStar == designShipStar) return int(i);
        return -1;
    };
    // The hull class of the design under edit (vendor [design+0xa7]>>24; the
    // port's ShipInTransit::hullClass). -1 with no design subject -> grid
    // inert. t631-SHIPINPROG-A2: the window's SUBJECT is the record it binds
    // (0x3b837 get/create -> 0x3b860 -> 0x4da32 [win+0xab]) — the ORDER-TIME
    // kind-1 record while a ship is building, the kind-3 orbiter afterwards
    // (0x49c14 flips the same record's kind 1->3 at 0x49cd6; the vendor never
    // has a design-less window on a building ship). The port's record springs
    // into existence at completion, so with no orbiter the subject falls back
    // to the queue pair's pending design (pendingHullClassFor /
    // pendingDesignSlotsAt) — non-null only while a SHIP is queued, which is
    // exactly when the vendor's window has a kind-1 record to bind.
    auto designHullClass = [&]() -> int {
        const int idx = designOrbiterIdx();
        if (idx >= 0) return camp.orbiters()[size_t(idx)].hullClass;
        return camp.pendingHullClassFor(designShipStar);
    };
    // t631-SHIPINPROG-A2 THE SLOT VIEW: the slot array of whichever record
    // the window is bound to (orbiter slots, else the queue pair's pending
    // slots), plus the filled count. nullptr = no design subject.
    auto designSlotsView = [&]() -> std::pair<const std::array<uint8_t, 25>*,
                                              int> {
        const int idx = designOrbiterIdx();
        if (idx >= 0) {
            const auto& orb = camp.orbiters()[size_t(idx)];
            return {&orb.designSlots, orb.designFilled};
        }
        return {camp.pendingDesignSlotsAt(designShipStar),
                camp.pendingDesignFilledFor(designShipStar)};
    };
    // The bound record's NAME ([rec+0x34], 0x49534's class-name copy /
    // 0x49838's redesign re-copy). The pending design has no name field yet
    // (no rename UI exists — named residue S16), so it reports the class
    // name, which is exactly what the vendor's copy leaves on a record the
    // player never renamed (40608/43304 census rows, tSHIPYARD5 F3).
    auto designNameView = [&]() -> std::string {
        const int idx = designOrbiterIdx();
        if (idx >= 0) return camp.orbiters()[size_t(idx)].designName;
        // tP10-SHIPNAME: the pending design's record field [rec+0x34] is the
        // dialog's buffer (0x3c999 hands it over IN PLACE), so once the
        // player has named it the readout 0x4ebe5 prints THE TYPED NAME; an
        // unnamed design still shows the class name (0x49534's creation
        // stamp, ships.md S18 — 40608/4141 census rows carry it verbatim).
        if (designShipStar >= 0 &&
            designShipStar < int(camp.galaxy().stars.size())) {
            const auto& ps = camp.planetAt(size_t(designShipStar));
            if (ps.pendingDesignNamed) return ps.pendingDesignName;
        }
        const int hc = camp.pendingHullClassFor(designShipStar);
        return hc >= 0 && hc < 4 ? ascend::game::kHullClassNames[hc]
                                 : std::string();
    };
    // THE GRID HIT (msg 8 hover 0x4deb8 -> pick 0x4d748, F3/F6/F7). The
    // handler's click coords are ABSOLUTE (msg 4 clips ebx against the
    // manifest x0/x1 at [win+8]/[win+0x10] before calling), and the pick's
    // origins 0x94/0x16f are absolute too — the 55 cell centres land inside
    // the manifest rect 7,114..476,472 at X 43..439, Y 166..454. The msg-4
    // rect clip is applied here (0x4e3c6..0x4e3e8); the pick itself has no
    // rect test.
    auto designGridHit = [&](Pt p) -> int {
        const int hc = designHullClass();
        if (hc < 0) return -1;
        const auto& r = ascend::ui::kShipDesignPanel;
        if (p.x < r.x0 || p.x > r.x1 || p.y < r.y0 || p.y > r.y1) return -1;
        return ascend::ui::hullGridPick(hc, p.x, p.y);
    };
    // THE RAIL ROW HIT: GIZLIST rect 485,86..632,471 (windows.txt), rows are
    // RECTS of pitch 64 starting at Y0+1 = 87 (paint loop 0x32a48..0x32aa8,
    // pitch from init 0x4df95 — tSHIPYARD-4b F3; the tPLN2-5 band starts
    // 89/153/... were the TEXT tops). -1 outside.
    auto designRailRowHit = [&](Pt p) -> int {
        if (p.x < ascend::ui::kGizListX || p.x > 632) return -1;
        const int y = p.y - ascend::ui::kGizListRowTop;
        if (y < 0) return -1;
        const int row = y / ascend::ui::kGizListPitch;
        if (row >= ascend::ui::kGizListRowsVisible) return -1;
        return row;
    };

    // tP9-MUSICCYCLE-PORT: armed once per campaign ENTRY (not a function
    // static — a title->campaign->title->campaign round trip must re-arm;
    // see the law comment at the pump site below).
    bool musicArmed = false;
    while (!quit) {
        // tP10-SHIPNAME THE STAGER FIRES HERE (vendor PLANETALLOC msg-1 tail
        // 0x3ab55/0x3ab63: the stager 0x3c978 runs when the PLANET WINDOW
        // REOPENS after the design screen is left — the port's "returned to
        // the planet screen" frame). shipNameAsk/shipNameStar were captured at
        // the design screen's exit (the binding dies with designShipStar);
        // the dialog 0x55748 opens AFTER the planet window hides (0x3ab6a),
        // so it paints OVER the planet screen. Buffer PREFILL: 0x33c34 binds
        // the caller's buffer and `repne scasb` strlen's it — the field opens
        // showing the current name (the class name on a fresh design, 0x49534
        // stamp). ONE-SHOT: the ask is consumed here (0x3ca6d/0x3aba0 clear
        // both the arm and the staging global).
        if (shipNameAsk && screen == kScreenPlanet) {
            shipNameAsk = false;
            shipNameOpen = true;
            // Prefill = the bound record's name (0x3c999 hands the dialog
            // design+0x34 directly): orbiter name, else the pending design's
            // typed name, else the class name.
            shipNameBuf.clear();
            {
                const int sidx = shipNameStar;
                int oidx = -1;
                const auto& orbs = camp.orbiters();
                for (size_t i = 0; i < orbs.size(); ++i)
                    if (orbs[i].orbitStar == sidx) { oidx = int(i); break; }
                if (oidx >= 0) shipNameBuf = orbs[size_t(oidx)].designName;
                else if (sidx >= 0 && sidx < int(camp.galaxy().stars.size())) {
                    const auto& ps = camp.planetAt(sidx);
                    if (ps.pendingDesignNamed)
                        shipNameBuf = ps.pendingDesignName;
                    else {
                        const int hc = camp.pendingHullClassFor(sidx);
                        if (hc >= 0 && hc < 4)
                            shipNameBuf = ascend::game::kHullClassNames[hc];
                    }
                }
            }
            SDL_StartTextInput();  // the port's FIRST text-entry affordance
            std::printf("ui ship-name dialog open \"%s\"\n",
                        shipNameBuf.c_str());
            std::fflush(stdout);
        }
        // tPF6-CPU (D34 hover peg): EVENT COALESCING. WaitEventTimeout
        // sleeps when idle (autoplay/gates do not spin CPU), and the FIRST
        // event wakes the pass; the drain loop below then processes EVERY
        // already-queued event before the single paint of this pass. A real
        // mouse streams MotionNotify continuously, so without the drain
        // each queued motion event forced its own full repaint (measured:
        // flood 84% CPU, _wip_tPF6CPU P1-P3). The drain never DISCARDS an
        // event — the banked trap was a trailing PollEvent that CONSUMED
        // the next event unprocessed; here every drained event runs the
        // full chain below. The 16 ms wait paces passes at <= ~60/s even
        // mid-drain (a pass only paints once), and input is processed
        // BEFORE any wait decision, so no event ever stalls.
        SDL_Event ev;
        // tPF6-CPU PAINT PACING: with a saturated queue WaitEventTimeout
        // returns instantly, so the drain+paint pass would free-run (the
        // fire-loop-rate lesson, tPF-12: an interval-0 pump runs at the
        // loop rate). The wait is capped at the time remaining to the next
        // paint slot (~60 fps); a pass whose slot has not arrived drains
        // input and skips the paint.
        static Uint32 nextPaint = 0;
        const Uint32 nowT = SDL_GetTicks();
        // tP9-MUSICCYCLE-PORT — THE VENDOR'S MUSIC CYCLE (docs/re/audio.md
        // S9.1-S9.3, law + port shape docs/re/_wip_tP9MUSICPORT.md F1-F6).
        // The vendor re-picks a tune at every tune EOF with NO player input:
        // stream read()==0 (0x4faee) -> close 0x20a7c -> stop helper 0x4f9bc
        // -> re-arm store 0x4f9d2 (obj+0x227 = 0), then the pump's auto-pick
        // leg 0x54c33..0x54c74 plays (tick+mouseX) mod 5 over theme00..04
        // ((last+1) mod 5 on a repeat), measured 4/4 at the play edge 0x54c7c.
        // ARMED ONCE PER CAMPAIGN ENTRY (the vendor's 0x4f9d2 re-arm store has
        // no campaign-entry caller in the captures — this is the port's
        // entry-edge choice, named as residue in _wip F6; deliberately NOT a
        // function-static: title->campaign->title->campaign must re-arm every
        // entry, and the vendor's EOF arm can't fire while the title's
        // LOOPING theme00 is open). Every pass after that runs
        // pumpMusicCycle, which mirrors the vendor's block ORDER (pick block
        // 0x54ba8 before service block 0x54cbb) and re-arms only on EOF.
        // RESIDUES (named, not stubbed): the vendor suppresses the pick in
        // states 6/7/13 (0x54bd0/0x54bdc/0x54be2/0x54bee, screens unmapped in
        // the port), and the tick scale 98/s only sets the pick's PHASE
        // (_wip F6).
        if (audio && !musicArmed) { audio->beginCampaignMusic(); musicArmed = true; }
        if (audio) {
            int pmx = 0;
            SDL_GetMouseState(&pmx, nullptr);  // logical coords, same 0..639
                                               // space as the vendor's parked
                                               // 320 (DS 0x484ec, 100/100 saves)
            audio->pumpMusicCycle(AudioEngine::vendorTick(nowT), pmx);
        }

        const int waitMs = int(nextPaint > nowT ? nextPaint - nowT : 0);
        // tEVENTS-1: drain NEW model events (watermark) into the notice
        // queue EVERY pass (a timeout pass with no input still shows a
        // fresh notice); only star-bearing lines queue a modal (the vendor
        // ring entry carries the planet record for Go^to^Planet).
        {
            const auto& allEv = camp.events();
            // WATERMARK MUST ADVANCE for EVERY event; only star-bearing
            // lines queue a modal (the vendor ring entry carries the planet
            // record for Go^to^Planet). A conditional increment here spins
            // the loop forever on the first star-less line (war/declaration
            // events) — gate 4c-b caught it at 100% CPU 2026-11-29.
            while (noticeSeen < allEv.size()) {
                // tRESEARCH-EVENT: the vendor ring carries entries with NO
                // planet record too — event00 (research complete) posts
                // ebx=race/ecx=0 (0x46c8f) and the EVENTWIN pump displays it
                // anyway (topic-0 arm 0x55bae). Port: star>=0 (planet-record
                // notices) OR topic>=0 (vendor eventNN notice, tRESEARCH-EVENT
                // field) queues a modal; port-internal log lines (both -1)
                // never do. A conditional increment here spins the loop
                // forever on the first star-less line (war/declaration
                // events) — gate 4c-b caught it at 100% CPU 2026-11-29.
                if (allEv[noticeSeen].star >= 0 ||
                    allEv[noticeSeen].topic >= 0)
                    // t631-POPUPQUEUE RING CAP: the vendor post fn 0x55a60
                    // REFUSES at depth 32 (0x55a7f `cmp edx,0x20` -> return 0
                    // without storing), so the 33rd pending event is DROPPED,
                    // oldest kept. Now reachable: the pump gate below holds
                    // records while the player is off the map screen.
                    if (noticeQueue.size() <
                        size_t(ascend::ui::kEventRingCap))
                        noticeQueue.push_back(allEv[noticeSeen]);
                ++noticeSeen;
            }
        }
        // t631-POPUPQUEUE — THE EVENT-PUMP GATE (docs/re/_wip_t631POPUPQUEUE.md
        // W2/W2d, cited addresses there). The vendor hands out ONE ring record
        // per core-pump pass and ONLY while current-state == 1 (galaxy map) and
        // no modal pump is armed: call site 0x54b74 is guarded by ring-non-empty
        // (0x54b51), [core+0x4226]>>16 == 1 (0x54b64; the high u16 IS the state
        // id, core+0x4228, t337 S56 measured {0:122,1:236,16:5,17:174} over 537
        // saves) and [core+0x489e] == 0 (0x54b69). The popup itself RUNS inside
        // the pump call through the nested-pump runner 0x5526c -> 0x5558c, which
        // arms that flag -1 at 0x555ac (its only arming store; 0x5527d asserts
        // it clear on entry) — so "one popup at a time" and "the next popup
        // waits until the player is back on the galaxy screen" are the SAME
        // test, not two rules. It is a lambda re-evaluated at each use, so a
        // click that navigates mid-drain hides the notice the same pass, and a
        // dismissed-last queue can no longer leave a stale true here feeding
        // noticeQueue.front() in the paint below (front() of an empty vector).
        const auto noticeUp = [&] {
            return ascend::ui::eventPumpOpen(screen, !noticeQueue.empty(),
                                             abilityOpen);
        };
        // Witness instrument (change-only): the HOLD edge. The vendor's hold
        // is silent (the pump call is simply skipped at 0x54b64/0x54b69), so
        // this logs nothing the vendor does; it exists so a playcap can SEE
        // the deferral happen instead of inferring it. Latched so it prints
        // once per hold, not once per frame (~60/s otherwise).
        static bool noticeHoldLogged = false;
        if (!noticeQueue.empty() && !noticeUp()) {
            if (!noticeHoldLogged) {
                noticeHoldLogged = true;
                std::printf("ui notice held t%d pending=%zu screen=%d\n",
                            camp.turn(), noticeQueue.size(), screen);
                std::fflush(stdout);
            }
        } else if (noticeUp() || noticeQueue.empty()) {
            noticeHoldLogged = false;
        }
        bool have = SDL_WaitEventTimeout(&ev, waitMs) != 0;
        while (have) {
            if (ev.type == SDL_QUIT) {
                quitCause = "sdl-window-close";  // tPF-1d
                quit = true;
            }
            // tP10-SHIPNAME THE NAME DIALOG IS MODAL (vendor 0x55748 runs the
            // nested pump 0x541a8 -> 0x5526c -> 0x54250 — nothing else processes
            // while it is up; the branch chain below is inert exactly as the
            // notice/ability modals make it). INPUT (widget class 0xab, msg id
            // 0xc9 at 0x558ca; the keystroke filter inside the widget is named
            // seam N1 — port default: printable ASCII, cap 20):
            //   TEXTINPUT   append (0x33c34 binds the buffer in place, so the
            //               field edits design+0x34 live; the port stages in
            //               shipNameBuf and commits on OK)
            //   BACKSPACE   edit (no vendor leg measured; the widget's own
            //               erase is seam N1 — every text widget erases)
            //   OK button   msg 0 (0x5596d word[+0x45]=0) -> the pump returns
            //               and the buffer STAYS (in-place binding; there is
            //               no cancel button, 0x5586a builds ONE button)
            //   ESCAPE      tEVQESCAPE EP-6: the runner 0x5526c returns
            //               [core+0x48a2]=0 = the SAME value as OK — Escape
            //               commits, it does not cancel.
            else if (shipNameOpen) {
                const int gw = txt.width(ascend::ui::kShipNameOkLabel, false);
                const int aw = txt.width("A", false);
                const ascend::ui::Rect field =
                    ascend::ui::shipNameFieldRect(aw);
                const ascend::ui::Rect ok =
                    ascend::ui::shipNameOkRect(field, gw, aw);
                bool commit = false;
                if (ev.type == SDL_TEXTINPUT) {
                    if (ascend::ui::shipNameAcceptChar(
                            static_cast<unsigned char>(ev.text.text[0]),
                            shipNameBuf.size()))
                        shipNameBuf += ev.text.text[0];
                } else if (ev.type == SDL_KEYDOWN) {
                    const auto k = ev.key.keysym.sym;
                    if (k == SDLK_BACKSPACE || k == SDLK_DELETE) {
                        if (!shipNameBuf.empty()) shipNameBuf.pop_back();
                    } else if (k == SDLK_RETURN || k == SDLK_RETURN2 ||
                               k == SDLK_KP_ENTER || k == SDLK_ESCAPE) {
                        commit = true;  // EP-6: Escape == OK value
                    }
                } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                           ev.button.button == SDL_BUTTON_LEFT) {
                    if (ascend::ui::inRect(ok, Pt{ev.button.x, ev.button.y}))
                        commit = true;
                }
                if (commit) {
                    // THE COMMIT (0x55748's in-place buffer: OK simply tears
                    // the widgets down at 0x574a4; the buffer already holds
                    // what was typed). Route by the binding captured at open.
                    const int oidx = [&] {
                        const auto& orbs = camp.orbiters();
                        for (size_t i = 0; i < orbs.size(); ++i)
                            if (orbs[i].orbitStar == shipNameStar)
                                return int(i);
                        return -1;
                    }();
                    const bool ok2 = oidx >= 0
                        ? camp.setOrbiterDesignName(size_t(oidx), shipNameBuf)
                        : camp.setPendingDesignName(shipNameStar, shipNameBuf);
                    std::printf("ui ship-name commit \"%s\" (%s)\n",
                                shipNameBuf.c_str(), ok2 ? "bound" : "no binding");
                    shipNameOpen = false;
                    SDL_StopTextInput();
                    std::fflush(stdout);
                }
            }
            // tEVENTS-1 NOTICE MODAL input (vendor EVENTWIN: both buttons
            // SENDMESSAGE 50 = dismiss; Escape closes per the selfplay
            // close_eventwin law; while up it is MODAL — every other input
            // branch below is inert, mirroring the t409 ability-dialog
            // precedent). Button rects VERBATIM windows.txt via the t245
            // witness (ships.md:1338): EVENTBUTTON0 70,320-180,345
            // Go^to^Planet; EVENTBUTTON1 275,320-385,345 OK.
            else if (noticeUp() && ev.type == SDL_KEYDOWN &&
                     ev.key.keysym.sym == SDLK_ESCAPE) {
                noticeQueue.erase(noticeQueue.begin());
                std::printf("ui notice dismiss (esc)\n");
                std::fflush(stdout);
            } else if (noticeUp() && ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_LEFT) {
                const Pt np{ev.button.x, ev.button.y};
                // tEVENTBTN: the wells are BAND COLUMNS from noticeButtons()
                // (runtime rect 80,120 band 88..407 split by the 0x34b02 idiv),
                // NOT the dead windows.txt EVENTBUTTON rects — the hit rects
                // now come from the SAME source as the drawn wells, so paint
                // and hit can no longer disagree.
                const auto nbtns = noticeButtons(noticeQueue.front().topic);
                const Rect goRect = nbtns.size() > 1 ? nbtns[0].first
                                                     : Rect{0, 0, -1, -1};
                const Rect okRect = nbtns.back().first;
                if (inRect(goRect, np) && noticeGoto(noticeQueue.front().topic)) {
                    const auto front = noticeQueue.front();
                    noticeQueue.erase(noticeQueue.begin());
                    // tRES2-1 GOTO LAW (see noticeGoto above): the destination
                    // is the EVENTWIN pump's ARM, not the button's own choice.
                    // topic 0 (event00) AND topic 22 (event22 ruins-discovery
                    // grant) arm 0x14 = the RESEARCH screen (0x55bae /
                    // 0x55d12->0x55d69 je); topic 21 (event21 first-ship-ready)
                    // arms NOTHING (edi stays 0, 0x55d9c `test ebx,ebx / je`
                    // skips the goto) and its help block has no goto button at
                    // all; the planet-record topics arm 0x11 = PLANET view.
                    const int gotoState = noticeGoto(front.topic);
                    if (gotoState == kScreenResearch) {
                        stack.push(kScreenResearch);
                        screen = kScreenResearch;
                        std::printf("ui notice goto research\n");
                        std::fflush(stdout);
                    } else if (gotoState == kScreenPlanet) {
                    const int st = front.star;
                    if (st >= 0 && st < int(camp.galaxy().stars.size())) {
                        const auto& s = camp.galaxy().stars[size_t(st)];
                        planetStar = st;
                        // tSYSSCR-16: colonised-orbit record (0x239af
                        // home-orbit law), not always record 0.
                        const int oi = camp.colonisedOrbit(st);
                        planetName = oi < int(s.planets.size())
                                         ? s.planets[size_t(oi)].name : s.name;
                        projectOpen = false;
                        planetCell = -1;
                        planetPick = -1;
                        planetPopup.clear();
                        planetPopupOpen = false;
                        stack.push(kScreenPlanet);
                        screen = kScreenPlanet;
                    }
                    std::printf("ui notice goto planet %d\n", st);
                    std::fflush(stdout);
                    }
                } else if (inRect(okRect, np)) {
                    noticeQueue.erase(noticeQueue.begin());
                    std::printf("ui notice dismiss (ok)\n");
                    std::fflush(stdout);
                }
            } else if (noticeUp()) {
                // MODAL: swallow everything else (keys, motion, chords).
            }
            else if (ev.type == SDL_KEYDOWN && screen == kScreenMap &&
                     !abilityOpen &&  // t409: the modal waits (vendor CALL
                                       // 0x37b14 blocks; keys are inert)
                     (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE)) {
                std::printf("ui key next\n");
                advanceOnce();
            } else if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) {
                doEscape("escape-key-at-bottom");  // tPF-1d
            } else if (ev.type == SDL_KEYDOWN && screen == kScreenResearch &&
                       camp.researchTree() && !abilityOpen) {
                // tRESWINKEY-1 RESEARCH KEY ARMS (vendor msg-3 scancode tree
                // 0x47aa1, docs/re/_wip_tRESWINKEY.md F0/F2 — AT set-1 codes,
                // BIOS delivers 0x47/0x49/0x4f/0x51 for Kp7/Kp9/Kp1/Kp3 with
                // or without NumLock, so accept both SDL spellings):
                //   Kp7/HOME 0x47 + Kp9/PGUP 0x49 -> posY = -100.0 (0x47a53)
                //   Kp1/END 0x4f + Kp3/PGDN 0x51 -> posY = +1.0e6 (0x47a7a)
                //   '-' 0x0c -> pumpScale *= 0.8 while > 0.1 (0x479e1)
                //   '=' 0x0d -> pumpScale *= 1.25 while < 10.0 (0x47a1c)
                // The sentinels saturate through the per-paint clamp
                // (0x47ef1..0x47fbd, port resClampPosY) = scroll to top /
                // bottom of the frontier. The vendor runs paint ([w+0xa7]+0xc)
                // THEN the hover re-hit (0x47478) in every arm, and the clamp
                // lives inside the paint — so clamp here before re-hitting,
                // else one frame would hit-test against the raw sentinel.
                const SDL_Keycode k = ev.key.keysym.sym;
                const bool top = k == SDLK_HOME || k == SDLK_KP_7 ||
                                 k == SDLK_PAGEUP || k == SDLK_KP_9;
                const bool bottom = k == SDLK_END || k == SDLK_KP_1 ||
                                    k == SDLK_PAGEDOWN || k == SDLK_KP_3;
                // tALTCHORD-F: NO KMOD_ALT guard here, deliberately. The
                // vendor's ALT dispatcher 0x54d18 has no arm for scancode
                // 0x0c/0x0d, so it returns -1 = UNCLAIMED (0x5500b), and Gate
                // B's `cmp eax,-1 / jne` at 0x54956 does not jump — Alt+'-'
                // falls through into the SAME msg-3 broadcast as the bare key
                // and reaches the pump arms 0x479e1/0x47a1c, which read only
                // the global DS+0x9f108 (docs/re/_wip_tALTCHORDF.md F1-F4).
                const bool finer = k == SDLK_MINUS;
                const bool coarser = k == SDLK_EQUALS;
                if (top || bottom || finer || coarser) {
                    if (top || bottom) {
                        resCam.posY = top ? ResCam::kScrollToTop
                                          : ResCam::kScrollToBottom;
                        const auto g =
                            researchTreeGeometry(*camp.researchTree());
                        const auto nds =
                            researchNodes(camp, *camp.researchTree(),
                                          ag::kPlayer);
                        resCam.posY = resClampPosY(g, nds, resCam.posY);
                        int mx = 0, my = 0;
                        SDL_GetMouseState(&mx, &my);
                        const int hv = resHoverWord(
                            resSel, researchHit(*camp.researchTree(), nds,
                                                mx, my, resPanX, resPanY,
                                                resCam));
                        if (hv != resSel) {
                            resSel = hv;
                        }
                        std::printf("ui research key scroll %s posY %.1f\n",
                                    top ? "top" : "bottom", resCam.posY);
                        std::fflush(stdout);
                    } else {
                        pumpScale() = pumpScaleStep(pumpScale(), coarser);
                        std::printf("ui research key pump scale %.4f\n",
                                    pumpScale());
                        std::fflush(stdout);
                    }
                }
            } else if (ev.type == SDL_KEYDOWN && !abilityOpen &&
                       (screen == kScreenMap || screen == kScreenSystemView) &&
                       (ev.key.keysym.sym == SDLK_MINUS ||
                        ev.key.keysym.sym == SDLK_EQUALS)) {
                // tCOSPUMPSCALE-1 PUMP-SPEED KEYS on the two camera screens
                // (vendor: BatModeWnd msg-3 tree 0x1afe1 -> '-' 0x0c =
                // 0x1af85, '=' 0x0d = 0x1afb5; COSMOSWnd msg-3 tree 0x27614 ->
                // '-' 0x0c = 0x275b0, '=' 0x0d = 0x275e4). Both arms mutate the
                // SAME global f32 ds:0x9f108 the research window arms
                // (0x479e1/0x47a1c) mutate, with IDENTICAL measured constants
                // — HI 10.0 / MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8, guards
                // evaluated BEFORE the multiply (scripts/tCOSPUMPSCALE_f4.py,
                // 40/40 saves unanimous; docs/re/_wip_tCOSPUMPSCALE.md F1/F2/F3).
                // So one press of '-' anywhere among the three screens slows
                // ALL THREE pumps (research rot/scroll, system-view spin/zoom,
                // cosmos spin). Keypad +/- are NOT bound: AT set-1 Kp- = 0x4e
                // and Kp+ = 0x55 fall to the handlers' DEFAULT arms in both
                // trees (measured trees 0x1afe1/0x27614), same as the reswin
                // decision in tRESWINKEY-1. Window liveness: BatModeWnd is
                // STATE "1 16" (kScreenSystemView); COSMOSWnd is STATE
                // "4 1 3 7 13" — the port renders its camera on state 1
                // (kScreenMap) only, so the other three states are a named
                // seam rather than a guessed mapping.
                // tALTCHORD-F: this arm deliberately carries NO `!KMOD_ALT`
                // guard. Alt+'-' / Alt+'=' are UNCLAIMED by the vendor's ALT
                // table (no 0x0c/0x0d arm; dispatcher 0x54d18 falls to
                // `mov eax,-1 / ret` at 0x5500b) and Gate B's `cmp eax,-1 /
                // jne 0x5497b` therefore does NOT jump, so the chord reaches
                // the same msg-3 broadcast as the bare key and hits these very
                // arms (docs/re/_wip_tALTCHORDF.md F1-F4). The pump has always
                // scaled with ALT held; the guard was the port's invention.
                const bool coarser = ev.key.keysym.sym == SDLK_EQUALS;
                pumpScale() = pumpScaleStep(pumpScale(), coarser);
                std::printf("ui pump scale %s %.4f\n",
                            coarser ? "coarser" : "finer", pumpScale());
                std::fflush(stdout);
            } else if (ev.type == SDL_KEYDOWN && (ev.key.keysym.mod & KMOD_ALT) &&
                       !abilityOpen) {  // t409 modal: chords inert too
                // t388 PORT ADDITION (labelled): the title-screen D9 chords'
                // twins inside the campaign. windows.txt has NO save/load
                // control on the campaign rail (they are STATE "1 0" title
                // buttons), so this is convenience, not vendor law. Alt-L
                // reuses the t387 load window; Alt-S prints the seam — the
                // rewrite has no campaign-state writer (Observer is
                // read-only by contract, t382).
                const char letter = ev.key.keysym.sym >= SDLK_a &&
                                            ev.key.keysym.sym <= SDLK_z
                                        ? char('a' + (ev.key.keysym.sym - SDLK_a))
                                        : '?';
                // tALTCHORD-M Alt-M (music mute) — vendor ALT dispatcher
                // 0x54d18 arm 0x54d51 (scancode 0x32) -> 0x54e16 `not dword
                // [0x78863]`: a bare toggle of the AUDIO_OBJ music flag, no
                // state change, no window message (the arm returns 0 = claimed,
                // suppressing the msg-3 broadcast at 0x54956). Gate B (0x54939,
                // ALT held) is UPSTREAM of the whole tree, so the arm is live on
                // EVERY screen — that is why this arm sits ahead of the letter
                // routing rather than inside a screen branch. windows.txt has no
                // 'Alt-M' TEXTITEM (grep -ci 'alt-' == 3), so no label is drawn.
                // FIRST in the chain and an else-if, NOT a `continue`: this
                // event loop re-fetches at its TAIL (ui.cpp `have =
                // SDL_PollEvent(&ev)`), so skipping the rest of the body would
                // re-process the same event forever.
                if (letter == 'm') {
                    if (audio) audio->toggleMusicMuted();
                } else if (letter == 'g') {
                    // tALTCHORDG-PORT Alt-G (screenshot) — vendor arm 0x54e69:
                    // TRIGGER Gate B 0x54939 (ALT held, upstream of the whole
                    // chord tree, so live on EVERY screen) -> dispatcher
                    // 0x54d18 -> 0x54f90 `cmp ax,0x22 / je 0x2142b9`. Its
                    // RESOLVER fn 0x35ea8 WRITES `scr%03d.gif` (template
                    // DS+0x1b8f measured byte-for-byte; counter DS+0x2b21e0
                    // read at 0x36048, incremented at 0x360cd AFTER the write),
                    // gated by PREDICATE `cmp [obj+0x2ee8],0x9a6e8 / jl skip`
                    // at 0x35eb6 — surface allocated. Law + all addresses:
                    // docs/re/_wip_tALTCHORDG.md F1-F13 and ui.h
                    // altChordShotName. The arm itself carries NO predicate
                    // (like Alt-M above and Alt-X below), so this sits in the
                    // shared ALT chain — with the port's own !abilityOpen modal
                    // guard, the same named delta tALTCHORD-X documents.
                    // DEFERRED TO THE PAINT TAIL: the vendor dumps its video
                    // surface, which always holds the last presented frame;
                    // the port must read AFTER SDL_RenderPresent or it grabs
                    // the previous frame (SDL_render.h:1691-1693: rendering
                    // composes a backbuffer, and ReadPixels on the main target
                    // is defined for "after rendering and before
                    // SDL_RenderPresent" of the NEXT frame). So the arm raises
                    // a one-shot request and the paint tail services it.
                    altShotPending = true;
                } else if (letter == 'x') {
                    // tALTCHORD-X Alt-X (quit) — vendor ALT dispatcher fn
                    // 0x54d18 -> second-level dispatcher 0x54f7b `cmp ax,0x2d /
                    // je 0x214217`, arm 0x54dc7 `xor ecx,ecx; mov [0x24860c],ecx`
                    // = CLEARS THE PUMP LOOP GUARD. The pump's guard at 0x217d5
                    // (`cmp dword [0x24860c],-1 / je <back to the pump>`) then
                    // falls through to its exit tail: ascend.cfg save (0x59810
                    // @0x217e3), resume.gam write (0x53fe8 @0x217ef), file-blob
                    // close (0x20778 @0x217fb), ret -> caller 0x7b817 -> 0x780ba
                    // -> the fn-pointer table DS+0x9724/+0x9728 -> tail-jump
                    // 0x785d8 -> `mov ah,0x4c / int 0x21` at 0x785eb. That is
                    // the ONLY DOS terminate (int 21 with AX=4C) in the whole
                    // code span (census: 74 int-21 sites, 1 with a 0x4C loader —
                    // scripts/tALTCHORDX_exitscan.py), so the pump's return IS
                    // the process exit. LAW: Alt-X QUITS, it does not eject —
                    // `toTitle` stays FALSE here, which is the single bit that
                    // separates this from Escape (tESC-1: the vendor ESC arm
                    // 0x54e96 calls only the pop FUN_00057020, no exit syscall,
                    // and lands on the title with the campaign alive). Gate B
                    // 0x54939 (ALT held) is upstream of the whole chord tree, so
                    // the vendor's arm is live on EVERY screen — hence this arm
                    // sits in the shared ALT chain, not in a screen branch.
                    // Deltas named in ui.h altChordExit(): the vendor's arm has
                    // NO predicate (the [0x252ba0] gate some other arms carry is
                    // the DS+0x10ba0 nougat.lf DEBUG flag, not a modal), while
                    // this chain sits behind the port's !abilityOpen modal guard;
                    // and no resume.gam snapshot (the port has no cited writer for
                    // that format and does not invent one — ascend.cfg IS written,
                    // AudioCfgGuard covers this return).
                    quitCause = "alt-x-quit";  // tPF-1d: name the cause
                    quit = true;               // toTitle STAYS FALSE: exit, not eject
                } else if (letter == 'l') {
                    // tP10-LOAD (user ruling 2026-12-24): an accepted pick
                    // now LOADS. The old seam comment ("no campaign-state
                    // writer/reader, t382") died with tSHIPYARD-5-SAVE's
                    // importer; the pick names the slot via outLoadPath and
                    // unwinds the loop (quitCause names the cause, tPF-1d
                    // law). main() restores the slot and re-enters play on
                    // the RESTORED campaign — "when I load a save, it should
                    // go to the galaxy screen", no title detour mid-game.
                    const std::vector<SaveSlot> slots = listSaveSlots(savesDir);
                    const int pick = runLoadScreen(ren, txt, dataRoot, slots,
                                                   false, nullptr,
                                                   savesDir);  // tP10-LOAD
                    if (pick == kLoadQuit) {
                        quitCause = "load-screen-quit";  // tPF-1d
                        quit = true;
                    } else if (pick >= 0 && outLoadPath && !savesDir.empty()) {
                        // The load-pick leg rides the tESC-1 handoff: the
                        // window survives (handOff keys on toTitle) and main
                        // restores the named slot before re-entering play.
                        *outLoadPath = savesDir + "/" + slots[size_t(pick)].name;
                        quitCause = "load-pick";  // tPF-1d cause line
                        toTitle = true;
                        quit = true;
                    }
                } else if (letter == 's') {
                    // tSHIPYARD-5-SAVE (D40 "commission-save-writer"): the
                    // seam IS wired now. The in-campaign Alt-S opens the SAME
                    // save screen (windows.txt LOADSCREEN serves state 2) with
                    // a WRITER bound to the live campaign: a row pick writes
                    // <savesDir>/<slot> via game/camsave.h (port 'CSAV'
                    // format) and returns to the campaign — help savescr's
                    // "save the current game in that slot, and take you to
                    // the Galactic Display". A failed write prints the named
                    // reason and the screen stays open. An empty savesDir is
                    // refused with a named reason (the screen lists nothing;
                    // there is no slot to click — the vendor ring needs a
                    // target dir, --saves DIR, same law as Alt-L's list).
                    if (savesDir.empty()) {
                        std::printf("ui save refuse: no saves dir "
                                    "(supply --saves DIR)\n");
                        std::fflush(stdout);
                    } else {
                        // tLAUNCH-0ARGS (D47): saveSlotsFor pads an empty or
                        // missing dir to 10 virtual "%02d.sav" rows (vendor
                        // slot template 0x846f5, _wip_tSHIPYARD5SAVE F2), so
                        // the zero-switch launch's FIRST save has a row to
                        // click. The dir itself is created lazily HERE (in
                        // the writer, not at boot) per the D47 ruling.
                        const std::vector<SaveSlot> slots =
                            saveSlotsFor(savesDir);
                        const int pick = runLoadScreen(
                            ren, txt, dataRoot, slots, /*saveMode=*/true,
                            [&](int idx, std::string* err) {
                                std::error_code ec;
                                std::filesystem::create_directories(savesDir, ec);
                                const std::string path =
                                    savesDir + "/" + slots[size_t(idx)].name;
                                return ascend::game::writeCampaignSave(
                                    camp, path, err);
                            });
                        if (pick == kLoadQuit) {
                            quitCause = "save-screen-quit";  // tPF-1d law
                            quit = true;
                        }
                        // kLoadCancel or a completed write: back to the map,
                        // campaign untouched (a write never mutates state).
                    }
                }
            } else if (ev.type == SDL_MOUSEMOTION) {
                // tFLEETLIST-R8 F3: the vendor's MOUSE-LEAVE arm (msg 6 ->
                // fn_0x326d6) tears down BOTH the repeat timer and the
                // release subscription (0x32705/0x3270b fn_0x56730 +
                // fn_0x56434 with ebx=-1) and clears the latch [w+0x8e5] —
                // dragging out of the STATSHIPLST rect 7,46..632,472 stops
                // the repeat even while the button is still held. Done here
                // (not as a competing branch) so the hover clear below still
                // runs on the same event.
                if (fleetRepeat.armed &&
                    (ev.motion.x < kFleetListX0 ||
                     ev.motion.x > kFleetListX1 ||
                     ev.motion.y < kFleetListY0 ||
                     ev.motion.y > kFleetListY1))
                    fleetRepeatCancel(fleetRepeat, 0);  // 0 = any button
                // tPF-2b PLANLIST HOVER (refcap build-list: the row under
                // the cursor carries the teal band). Motion ONLY touches
                // the hover index — nothing else repaints differently, so
                // this stays cheap (tPF-6 CPU lesson).
                if (screen == kScreenPlanet && projectOpen) {
                    const auto r = projectRowFor(Pt{ev.motion.x, ev.motion.y},
                                                 projectFirst);
                    const int h = r.has_value() ? *r : -1;
                    if (h != projectHover) projectHover = h;
                } else if (projectHover != -1) {
                    projectHover = -1;
                }
                // tFLEETMAP FLEET HOVER (flowmap-fleetlist.md F1/R1): msg 8
                // (the pump's MOUSE-MOVE message, fn_0x56890 -> fn_0x56ca4)
                // writes the hover row [w+0x8cf] at 0x3326a and clears it to
                // -1 outside the row band (0x33132); msg 6 (mouse LEAVE,
                // fn_0x326d6) clears it too. The white row ink is the hover
                // flag (paint loop 0x32a81, painter 0x50d7e 0xf3). Mirror
                // that here: motion over the row rect sets the hover row,
                // anywhere else clears it.
                {
                    const int want = screen == kScreenFleet
                        ? fleetHoverRow(Pt{ev.motion.x, ev.motion.y},
                                        kFleetRowBandTop, fleetScroll,
                                        fleetRows(camp, ag::kPlayer).size())
                        : -1;
                    if (want != fleetHover) fleetHover = want;
                }
                if (screen == kScreenShipDesign) {
                    // tSHIPYARD-3 MSG-8 HOVER (0x4deb8): the pick runs on
                    // HOVER and its result is CACHED in ds:0x6974; the click
                    // arms read the cache, they do NOT re-pick (0x4e3bb /
                    // 0x4e485 read ds:0x6974 directly, F9). Mirror that: the
                    // motion leg caches, the click legs read designHoverCell.
                    const int c = designGridHit(Pt{ev.motion.x, ev.motion.y});
                    if (c != designHoverCell) designHoverCell = c;
                }
                // tPF-10 RESEARCH HOVER WORD (vendor 0x47478 VERBATIM,
                // docs/re/_wip_tPF10.md P1/P2): word[win+0x9db] is a HOVER
                // tracker, not a click latch — the select sub re-hits the
                // projected table from the MOUSE words on EVERY framework
                // msg (all switch arms + default 0x47b33) and stores the
                // legal row under the cursor, 0xffff when off any disk.
                // Frame 2 (bright blue resring k2, MEASURED P3) therefore
                // paints under the cursor (D28 item 20 "hover -> blue"), and
                // the edge 0xf3 arm (0x48314) reads the SAME word. Motion
                // legs re-run it here; camera-leg re-runs live in the pump
                // (nodes sliding under a still cursor).
                if (screen == kScreenResearch && camp.researchTree()) {
                    const auto nodes =
                        researchNodes(camp, *camp.researchTree(), ag::kPlayer);
                    const auto h = researchHit(*camp.researchTree(), nodes,
                                               ev.motion.x, ev.motion.y,
                                               resPanX, resPanY, resCam);
                    const int hv = resHoverWord(resSel, h);
                    if (hv != resSel) {
                        resSel = hv;
                        // Witness instrument (change-only, same discipline
                        // as "ui research center"): the hover leg's whole
                        // observable is this word.
                        std::printf("ui research hover %d\n", resSel);
                        std::fflush(stdout);
                    }
                }
                // tSYS2-HOVER-PORT (D44 item 4; docs/re/_wip_tSYS2HOVER.md
                // F1..F9): the SYSTEM-SCREEN HOVER POPUP. The vendor
                // BatModeWnd handler 0x1b91c re-hits the PAINTED display list
                // (0x1bdb4 -> 0x1a3b8, BACKWARD = topmost wins) on EVERY
                // hover msg and ALWAYS re-runs the text builder 0x1d7dc
                // (0x1bb1a) — bare anchored text at (win.x1-200, win.y1-30),
                // no tooltip window (windows.txt state 16 has none). The
                // port mirrors it: re-hit the painted field on motion
                // (change-only printf, the research-hover-leg discipline);
                // the draw leg below paints sysHoverText at the fixed
                // anchor. Hit priority = REVERSE paint order (planets > sun
                // > lanes); mouse coords are window coords like the vendor's
                // (0x1bb79/0x1bb99 subtract the window origin — the port's
                // SDL coords are already logical-window coords, same space
                // every other system-screen hit rect uses).
                if (screen == kScreenSystemView && selected >= 0) {
                    SysHover h;
                    if (inRect(kBatModeWnd, Pt{ev.motion.x, ev.motion.y})) {
                        // LOCAL NAME hdots: the starclick/sysview wiring
                        // pins anchor on the FIRST occurrence of the
                        // click-chain dots binding — keep this leg's copy
                        // lexically distinct so those pins keep matching the
                        // click chain they were written for.
                        const auto hdots = systemOrbits(camp, selected,
                                                        systemCam);
                        // The DRAWN sprite bbox per dot (blitShapeScaleF's
                        // dst law), so the hit shape IS the painted shape
                        // (the vendor's one-list law).
                        const double artScale =
                            sysFieldSpriteScale(systemCam.zs);
                        std::vector<SysHoverArt> arts(hdots.size());
                        if (kLibs[4].count() > 0)
                            for (size_t i = 0; i < hdots.size(); ++i) {
                                const int rec = camp.orbitArtRecord(
                                    selected, hdots[i].planetIndex);
                                if (rec < 0 || rec >= int(kLibs[4].count()))
                                    continue;  // no sprite -> fallback circle
                                const auto& r = kLibs[4].record(rec);
                                arts[i] = SysHoverArt{int(r.left), int(r.top),
                                                      int(r.width),
                                                      int(r.height)};
                            }
                        const Pt sunPt = fieldProject(
                            systemCam, 0.0, 0.0,
                            sysSunHeightCells(systemCam.zs));
                        // tSYS2-LANES-4: the lane HIT TARGET is the lane
                        // SPRITE's bbox (renderer RECT arm 0x1a44c against the
                        // display-list entry the kind-3 blit 0x1a6d8 pushes),
                        // so the hover test must see the same rec-0 bbox the
                        // draw leg blits. No lanes.shp -> w stays 0 and the
                        // declared +-4 px band fallback applies.
                        SysHoverArt laneArt;
                        if (lanesLib.count() > kLaneShapeRecord) {
                            const auto& lr =
                                lanesLib.record(kLaneShapeRecord);
                            laneArt = SysHoverArt{int(lr.left), int(lr.top),
                                                  int(lr.width),
                                                  int(lr.height)};
                        }
                        // tP10-SUNSIZE: the sun's HIT shape is the shape the
                        // draw leg paints — the suns.shp sprite bbox at the
                        // field sprite scale (docs/re/_wip_tP10SUNSIZE.md F6;
                        // the draw leg ui.cpp drawSun blits kLibs[7]
                        // [star sunType] at sysFieldSpriteScale). No suns.shp
                        // -> w stays 0 -> the drawn-disc fallback (r9).
                        SysHoverArt sunArt;
                        const int sunRecHit = statusSunSelector(
                            camp.galaxy().stars[size_t(selected)].type);
                        if (sunRecHit >= 0 && sunRecHit < int(kLibs[7].count())) {
                            const auto& sr = kLibs[7].record(sunRecHit);
                            sunArt = SysHoverArt{int(sr.left), int(sr.top),
                                                 int(sr.width), int(sr.height)};
                        }
                        h = sysHoverHit(hdots, arts, artScale, sunPt,
                                        systemLaneDrops(camp, selected,
                                                        systemCam),
                                        Pt{ev.motion.x, ev.motion.y},
                                        laneArt, artScale, sunArt, artScale);
                    }
                    if (h.kind != sysHover.kind || h.index != sysHover.index) {
                        sysHover = h;
                        std::printf("ui sysview hover %d\n", int(h.kind));
                        std::fflush(stdout);
                    }
                    // tP10-SHIPCMD-L4 THE PENDING-POINT HOVER ARM (vendor
                    // msg-8 arm 0x1b29f: ONLY while NO clip is hovered does
                    // the move arm drive the pending point — mode 2 calls
                    // the hover projection 0x1bb70 (full triple), mode 3
                    // calls 0x1bd80 (Y SLOT ONLY — x/z froze at the first
                    // click); the out-of-bounds arm 0x1b267 sets the
                    // 987654.375 sentinel. docs/re/_wip_tP10SHIPL4.md F3.)
                    if (sysPointMode == 3 &&
                        inRect(kBatModeWnd, Pt{ev.motion.x, ev.motion.y})) {
                        // MODE 3 (z-drag armed): only the Y SLOT updates
                        // (0x1b2cb -> 0x1bd80 writes [win+0x1d0e] alone;
                        // x/z froze at the first click).
                        sysPointCursor.y = sysPointHeightWorldYw(
                            systemCam, double(ev.motion.y));
                        sysPointValid = true;
                    } else if (sysPointMode == 2 && sysSelShip >= 0 &&
                               h.kind == SysHoverKind::None &&
                               inRect(kBatModeWnd,
                                      Pt{ev.motion.x, ev.motion.y})) {
                        // Mode 2 (ship selected, nothing hovered): the
                        // full triple. THE HOVER IS NOT A PLANE INTERSECTION
                        // (a ray from the camera lies IN its own height
                        // plane — intersecting the plane at 0.125*zoom is
                        // degenerate for most rows): the vendor's 0x1bb70
                        // derives the Y SLOT FROM THE CURSOR ROW (the same
                        // row->height law as the click arm 0x1bd80) and
                        // solves x/z from the ray AT that height. The port:
                        // y = the PLANE (0x1bb70 intersects the camera
                        // plane triple [win+0x1d1e]); x/z solve the ray at
                        // that height through the pinned 27/27 affine
                        // (round-trip verified 1px inside the field rect —
                        // scripts/tP10SHIPL4_unproj.py). fieldHoverPoint
                        // fails only above the horizon row (czm<=0 cull,
                        // the vendor's own 0x1c2da gate) — the sentinel
                        // then holds and the first click cannot arm (the
                        // [win+0xbc] ghost-projected gate, F8a).
                        sysPointValid = fieldHoverPoint(
                            systemCam, double(ev.motion.x),
                            double(ev.motion.y), sysPointCursor);
                    } else {
                        // The 0x1b267 out-of-bounds arm sets the sentinel;
                        // hovering a real clip is the OTHER no-pending state
                        // (the move arm only touches the point while NO clip
                        // is hovered, 0x1b29f).
                        sysPointValid = false;
                    }
                } else if (sysHover.kind != SysHoverKind::None) {
                    sysHover = SysHover{};
                }
                // tGIZMO-TARGETMODE F1/F2 (docs/re/_wip_tGIZMOTARGET.md):
                // while the gizmo row has ARMED map target mode (sysArmedGiz
                // >= 0 — the rail-row TRIGGER 0x16076/0x1b7dd leg already
                // landed in tP10-SHIPL6), the vendor's HOVER leg 0x1b2d9
                // re-runs the click's hit resolution EVERY motion event and
                // posts the SAME msg 0x322 validator, keeping only the
                // accept bit for the leader-line colour (0xf3 white / 0x6b
                // dark; help.txt batlw p2 "WHITE if you are IN RANGE, or
                // DARK if you are OUT of range"). The port mirrors that:
                // resolve the hovered clip with the click chain's OWN hit
                // helpers (one hit law, cannot diverge), query the const
                // predicate halves (NEVER the mutating request* — hovering
                // must not commit), and store the verdict for the paint leg.
                // NO clip hovered -> no line (the 0x1b25b out-of-bounds arm
                // clears [win+0xaf], F4).
                sysTargetHover = SysTargetHover{};
                sysTargetClipHovered = false;
                if (sysArmedGiz >= 0 && sysSelShip >= 0 &&
                    screen == kScreenSystemView && selected >= 0 &&
                    inRect(kBatModeWnd, Pt{ev.motion.x, ev.motion.y})) {
                    const auto tDots = systemOrbits(camp, selected, systemCam);
                    const auto tLanes =
                        systemLaneDrops(camp, selected, systemCam);
                    const auto tShips =
                        systemShipObjects(camp, selected, systemCam);
                    const Pt p{ev.motion.x, ev.motion.y};
                    const int tShipHit = sysShipHit(tShips, p);
                    // hitOrbitDot names a PLANET INDEX; vector access goes
                    // through sysDotVectorIndex (tP10-SHIPCMD F4b — the sort
                    // moved the dot).
                    const int tHit = hitOrbitDot(tDots, p);
                    const int tDotHit = sysDotVectorIndex(tDots, tHit);
                    const SysHover tH = sysHoverHit(
                        tDots, {}, 0.0,
                        fieldProject(systemCam, 0.0, 0.0,
                                     sysSunHeightCells(systemCam.zs)),
                        tLanes, p, SysHoverArt{}, 0.0, SysHoverArt{}, 0.0);
                    const bool tDotNearer = sysFieldPickPrefersDot(
                        tDotHit >= 0,
                        tDotHit >= 0 ? tDots[size_t(tDotHit)].depth : 0.0,
                        tShipHit >= 0,
                        tShipHit >= 0
                            ? tShips[size_t(tShipHit)].depth
                            : 0.0);
                    // THE CLIP UNDER THE CURSOR (the vendor's [win+0xaf]):
                    // the click arm's own hit set — ship > dot > lane, the
                    // depth tie-break the click uses (tP10-SHIPCMD F4).
                    SysTargetHover th;
                    // F1's +1 term is ANY clip under the cursor (the vendor
                    // tests [win+0xaf] != 0 — sun/planet/lane/ship/decor,
                    // 0x1d39c), BROADER than the targetable kinds below.
                    sysTargetClipHovered = tShipHit >= 0 || tDotHit >= 0 ||
                                           tH.kind != SysHoverKind::None;
                    // tP10-REPEAT-PORT (F15 item 2): EVERY target-mode
                    // hover posts msg 0x322 (hover leg 0x1b336), and the
                    // 0x322 handler's HEAD wipes the repeat memory at
                    // 0x15bb2 BEFORE validating. So hovering a clip while
                    // the crosshair is armed ERASES the last committed
                    // order — only a completed commit restores it (the
                    // 0x15e08 refill). The wipe is conditional on a clip
                    // being hovered because the hover leg skips the post
                    // when no clip is under the cursor (0x1b2e6/0x1b2ee).
                    if (sysTargetClipHovered) sysRepeatMemo = {};
                    if (!tDotNearer && tShipHit >= 0) {
                        th.kind = 2;
                        th.index = tShips[size_t(tShipHit)].fleetIndex;
                        th.tip = tShips[size_t(tShipHit)].pos;
                        th.accepted = camp.attackShipPredicate(
                            ag::kPlayer, sysSelShip, sysArmedGiz, th.index);
                    } else if (tDotHit >= 0) {
                        th.kind = 1;
                        th.index = tDots[size_t(tDotHit)].planetIndex;
                        th.tip = tDots[size_t(tDotHit)].pos;
                        th.accepted = camp.attackPlanetPredicate(
                            ag::kPlayer, sysSelShip, sysArmedGiz, selected,
                            th.index);
                    } else if (tH.kind == SysHoverKind::Lane) {
                        th.kind = 3;
                        th.index = tH.index;
                        // THE LINE'S ENDPOINT IS THE LANE'S STUB POINT (the
                        // clip's +0x25/+0x27 screen anchor, F2), i.e. the
                        // projected stub the lane dropline starts at.
                        for (const auto& ld : tLanes)
                            if (ld.lane == th.index) {
                                th.tip = ld.top;
                                break;
                            }
                        th.accepted = camp.attackLanePredicate(
                            ag::kPlayer, sysSelShip, sysArmedGiz, th.index);
                    }
                    sysTargetHover = th;
                }
            } else if (ev.type == SDL_MOUSEBUTTONUP &&
                       ev.button.button == SDL_BUTTON_LEFT &&
                       fleetRepeat.armed) {
                // tFLEETLIST-R8 F3: the vendor's repeat dies on the ARMING
                // BUTTON'S CHANGE, not on the pointer position — the press
                // subscribed to its own button's change flag (fn_0x5669c
                // ebx=1 -> [entry+0x4614] bit1 = LEFT changed, pump
                // fn_0x56798 0x56822/0x56826) and the delivered msg 0x193 arm
                // 0x32786 tears down the subscription (fn_0x56730) AND the
                // repeating timer (fn_0x56434 cx=-1 any-msg). Fires wherever
                // the pointer drifted.
                fleetRepeatCancel(fleetRepeat, 1);
            } else if (ev.type == SDL_MOUSEBUTTONUP &&
                       ev.button.button == SDL_BUTTON_RIGHT &&
                       fleetRepeat.armed) {
                fleetRepeatCancel(fleetRepeat, 2);  // mask bit2 (0x33434)
            } else if (ev.type == SDL_MOUSEBUTTONUP &&
                       ev.button.button == SDL_BUTTON_LEFT && sysHoldBtn) {
                // tSYS2-ROTATE RELEASE LEG (vendor msg-0x3b handler 0x1b578:
                // state &= ~axis-mask UNCONDITIONALLY, armed by the press at
                // 0x1b4e6 through the deferred queue 0x5669c — the slot
                // fires on the first frame the button is no longer held,
                // dispatcher 0x56798/0x567be input-state gate). The port
                // fires it on SDL_MOUSEBUTTONUP wherever the pointer
                // drifted (same grab-to-control law as the tPF-7 research
                // release leg below).
                sysHold = ascend::ui::sysHoldRelease(sysHold, sysHoldBtn);
                sysHoldBtn = 0;
                std::printf("ui sysview hold %d\n", sysHold);
                std::fflush(stdout);
            } else if (ev.type == SDL_MOUSEBUTTONUP &&
                       ev.button.button == SDL_BUTTON_LEFT && resHold) {
                // tPF-7 RELEASE LEG (vendor msg 0x38/0x39 handler 0x47d3b:
                // latch &= ~pair-mask). The framework routes the button
                // release to the control that holds the grab, so the release
                // applies wherever the pointer drifted. rot pair = bits2/3,
                // move pair = bits0/1 (windows.txt control->msg map).
                if (resHold == 1) resCam.releaseRot();
                else resCam.releaseMove();
                resHold = 0;
                std::printf("ui research latch %d %d\n",
                            resCam.latchRot, resCam.latchMove);
                std::fflush(stdout);
            } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                Pt p{ev.button.x, ev.button.y};
                if (abilityOpen) {
                    // t409 MODAL LAW + tRES23 FIRE LEG: a click on a DRAWN
                    // BUTTON FACE routes that button's declared msg (help.txt
                    // `Use^Ability` msg 1 / `Cancel`/`OK` msg 0); any OTHER
                    // click inside the full ABILITYWIN rect is the
                    // ABILBUTTON0/1 msg-50-param1-0 DISMISS (windows.txt
                    // ln2152-2185), outside is inert (handler 0x37b6c:
                    // msg 50 && p1==1 -> 0x37cad FIRE, else 0x33ff8 dismiss;
                    // docs/re/ability-fire-tres23.md F7). msg 1 = FIRE:
                    // Campaign::fireAbilityFor == the vendor's `edx=1 call
                    // 0x43b50` (cadence gate 0x43b7c, charge reset
                    // 0x441c9->0x4400a EVEN IF the body no-opped), then the
                    // panel SWAPS to the abresNN result (0x37cad's
                    // sprintf("abres%02d")+0x33f40) — the swap happens
                    // whether or not the body did anything (the confirm leg
                    // ignores the return value, F5/F7).
                    if (abilityDialogHit(p.x, p.y)) {
                        const int ai = int(camp.abilityOf(ag::kPlayer));
                        const AbilityPanel* shown =
                            abilityResult
                                ? panelForIndex(abilityResultPanels, ai)
                                : panelForIndex(abilityPanels, ai);
                        // t631-ABILCHARGE (docs/re/_wip_t631ABILCHARGE.md
                        // W8/W9): the collapse is computed AT OPEN (the
                        // realize path 0x5526c dispatches msg 1 -> readiness
                        // leg right after the block loader), so a charging
                        // dialog never offers the Use face — the hit law below
                        // sees one full-band "OK" (msg 0) and any press is the
                        // 0x33ff8 dismiss. The msg==1 branch below is
                        // therefore the READY-fire path only; it keeps the
                        // probe because the vendor's own fire leg re-probes
                        // (0x37cad -> 0x43b50 with edx=1).
                        const int msg = shown
                            ? abilityButtonHitGated(
                                  shown->buttons, abilityCollapsed,
                                  [&](const std::string& s) {
                                      return txt.width(s, false);
                                  },
                                  p.x, p.y)
                            : -1;
                        if (msg == 1 && shown == panelForIndex(abilityPanels, ai)) {
                            const bool ready = ascend::ui::abilityIsReady(
                                camp.chargeFor(ag::kPlayer),
                                ascend::game::abilityChargeTurns(
                                    camp.abilityOf(ag::kPlayer)));
                            if (!ready) {
                                // UNREACHABLE through the drawn faces (the Use
                                // child is hidden while charging); kept as the
                                // vendor's own guard: 0x43b50 with edx=1
                                // returns at 0x43b82 BEFORE touching the
                                // charge counter, so nothing is consumed.
                                abilityCollapsed = true;
                                std::printf("ui ability dialog collapse "
                                            "(abil%02d not ready)\n", ai);
                            } else {
                                // READY -> the vendor's fire path (msg 50 p1 1
                                // 0x37cad; the port routes the ready Use face
                                // to it — see the residual-seam note in
                                // abilitylaw.h). fireAbilityFor returns the
                                // body's verdict; the vendor swaps the panel
                                // either way.
                                const bool fired =
                                    camp.fireAbilityFor(ag::kPlayer);
                                std::printf("ui ability fire (abil%02d, %s)\n",
                                            ai, fired ? "charged" : "NOT charged");
                                if (!abilityResultPanels.empty() &&
                                    panelForIndex(abilityResultPanels, ai))
                                    abilityResult = true;  // 0x37cad panel swap
                                else
                                    abilityOpen = false;
                            }
                        } else {
                            // msg 0 / no-face inside click: dismiss (0x33ff8).
                            abilityOpen = false;
                            abilityResult = false;
                            std::printf("ui ability dialog dismiss\n");
                        }
                        std::fflush(stdout);
                    }
                } else if (exitCornerFor(p.x, p.y, kDisplayW, kDisplayH) != ExitCorner::None &&
                           !(SDL_GetModState() & KMOD_SHIFT) &&
                           inRect(exitPopupRect(exitCornerFor(p.x, p.y, kDisplayW, kDisplayH),
                                                kDisplayW, kDisplayH), p)) {
                    // t425 CORNER POPUP ACTIVATION (D17: "corner popup drawn
                    // but INERT (no action)"). The glyph literally names the
                    // action — "Exit <ESC>" — so the click performs the
                    // Escape chain verbatim (modal dismiss / one-level
                    // unwind / quit at the bottom).
                    // tP19E-CORNERCURSOR: the SHIFT gate is the vendor's, not
                    // a courtesy. The click leg 0x549de reads the STORED corner
                    // index [core+0x24da8] (`cmp edi,-1 / je 0x54a3f` — off a
                    // corner, no pop), and the shift-held latch 0x5470e FORCES
                    // that stored index to -1, so holding either SHIFT key
                    // suppresses the corner click as well as the glyph.
                    // SDL's KMOD_SHIFT is the OR of exactly the two BIOS
                    // shift bits fn_0x2a5f0 reads (0x2a611 / 0x2a61e).
                    std::printf("ui corner exit popup click\n");
                    std::fflush(stdout);
                    doEscape("corner-exit-click");  // tPF-1d
                } else if (screen == kScreenShipDesign) {
                    // tPLN2-5 (D43 item 5): the SHIPDESSCREEN tab tiles
                    // (windows.txt ln 897..1002 rects + SENDMESSAGE 51/50/52/
                    // 54/53/55/57). t253 LIVE measured a tab press REDRAWS
                    // the GIZLIST (ui-runtime.md 6c: "17.8k-185k px incl. the
                    // GIZLIST"), so the press switches the selected tab and
                    // the GIZLIST re-fills from the t264-pinned category map.
                    // HULL (msg 50) IS NOT A CATEGORY TAB (tSHIPYARD-2,
                    // docs/re/_wip_tSHIPYARD2.md F6): in the vendor handler
                    // 0x4dd50 the category selector 0x4e5e4 is called ONLY by
                    // msgs 51/52/53/54/55/57; the msg-50 arm 0x4de1a never
                    // calls it — it runs the HULL-SIZE CYCLE 0x4e63c instead
                    // (cycle the design's hull class 0->1->2->3->0, skipping
                    // classes the research gates close, then repaint). So a
                    // HULL press leaves the selected category and the GIZLIST
                    // exactly as they were.
                    if (const auto* tab = ascend::ui::shipDesignTabHit(p)) {
                        if (tab->sendMessage == 50) {
                            // THE HULL BUTTON (0x4de1a -> 0x4e63c). Gates are
                            // the research rows the vendor reads at
                            // ds:0x74d1c / ds:0x750a0 = restree rows 19/31
                            // (0x74d1c-0x7478b = 75*19, 0x750a0-0x7478b =
                            // 75*31, OQ-013 row-base law 0x7478b+0x4b*k with
                            // the ownership mask at byte +3). filled=0: the
                            // port has no gizmo inventory (OQ-019), so the
                            // redesign capacity refuse cannot fire.
                            const bool largeOn = camp.techRowOwnedFor(
                                ag::kPlayer, ascend::ui::kHullGateRowLarge);
                            const bool enormOn = camp.techRowOwnedFor(
                                ag::kPlayer, ascend::ui::kHullGateRowEnormous);
                            // The vendor binds a SHIP RECORD (0x39760
                            // get/create on the orbital cell, 0x4df1e
                            // init-if-null [win+0xab] = static design object
                            // 0x784d4). The port's binding is the STAR
                            // (tPLN2-5 named seam), so the record cycled is
                            // the star's orbiter. tSHIPYARD-3 F10: the cycle
                            // now carries the design's FILLED count so the
                            // redesign refuse (0x497da new_cap < filled) can
                            // fire, and a successful change COMPACTS the
                            // occupied slots (0x497ec sweep).
                            const int idx = designOrbiterIdx();
                            if (idx >= 0) {
                                const int cur =
                                    camp.orbiters()[size_t(idx)].hullClass;
                                const int filled =
                                    camp.orbiters()[size_t(idx)].designFilled;
                                const int nxt = ascend::ui::hullCycleNext(
                                    cur, largeOn, enormOn, filled);
                                if (nxt != cur &&
                                    camp.setOrbiterHullClass(size_t(idx),
                                                             nxt)) {
                                    std::printf(
                                        "ui ship-design hull cycle %d -> %d "
                                        "(large %d enormous %d filled %d)\n",
                                        cur, nxt, int(largeOn), int(enormOn),
                                        filled);
                                    std::fflush(stdout);
                                }
                            } else if (const int cur =
                                           camp.pendingHullClassFor(
                                               designShipStar);
                                       cur >= 0) {
                                // t631-SHIPINPROG (a) THE HULL BUTTON WHILE A
                                // SHIP IS STILL BUILDING. The vendor's design
                                // window binds the ORDER-TIME kind-1 record
                                // (open path 0x3b837 get/create -> 0x3b860
                                // 0x39760(planet, cell) -> 0x4da32 stores it at
                                // [win+0xab]), so pressing HULL on a planet
                                // with a ship under construction edits THAT
                                // record through the identical chain
                                // 0x4de1a -> 0x4e63c (cycle + the row-19/row-31
                                // research gates) -> 0x497a8 -> 0x4953a
                                // `mov [rec+0xaa],dl`. The port has no record
                                // yet (ShipInTransit is created at completion),
                                // so the cycle runs on the queue's class.
                                // t631-SHIPINPROG-A2: it runs with the
                                // queue's REAL filled count now that the
                                // pending design carries slots — the vendor's
                                // redesign 0x497da capacity refuse DOES fire
                                // on a kind-1 record whose grid is filled
                                // past the smaller hull's cap, and setPending
                                // HullClass enforces it. TRIGGER (HULL msg 50)
                                // -> PREDICATE (the two research rows + the
                                // cap refuse) -> RESOLVER (the queue's class
                                // + slot sweep) is the same chain, so this is
                                // a port, not an invention.
                                const int nxt = ascend::ui::hullCycleNext(
                                    cur, largeOn, enormOn,
                                    camp.pendingDesignFilledFor(
                                        designShipStar));
                                if (nxt != cur &&
                                    camp.setPendingHullClass(designShipStar,
                                                             nxt)) {
                                    std::printf(
                                        "ui ship-design hull cycle (pending) "
                                        "%d -> %d (large %d enormous %d)\n",
                                        cur, nxt, int(largeOn), int(enormOn));
                                    std::fflush(stdout);
                                }
                            }
                        } else {
                            // CATEGORY SELECT 0x4e5e4: set the category, then
                            // reset the selection and auto-select the rail's
                            // FIRST row when the rail is non-empty (F9).
                            designTabMsg = tab->sendMessage;
                            designAutoSelect();
                            std::printf("ui ship-design tab %s (%d)\n",
                                        tab->name, tab->sendMessage);
                            std::fflush(stdout);
                        }
                    } else if (const int row = designRailRowHit(p); row >= 0) {
                        // THE RAIL ROW CLICK (msg 0x1c02 arm 0x4dde5 + the
                        // select-change 0x1c01/0x4ddaf that the rail window
                        // sends alongside it): the selected gizmo becomes the
                        // row's gizmo id ([win+0xbb] = [gizlist+idx*8+0xcb],
                        // accessor 0x32f34) and the window repaints. THE LIST
                        // CURSOR MOVES TOO: the list's own click path 0x3326a
                        // `mov word [esi+0x8cf], di` sets the HIGHLIGHTED ROW
                        // INDEX (tSHIPYARD-4b F4b) — a separate field from the
                        // gizmo id, which is why the bar follows the CLICKED
                        // ROW, not the auto-selected first row.
                        const auto rows = ascend::ui::shipDesignRailRows(
                            designGizmos(), designTabMsg, camp.playerTechs());
                        if (row < int(rows.size())) {
                            designRailCursor = row;
                            if (designSelGizmo != rows[size_t(row)]) {
                                designSelGizmo = rows[size_t(row)];
                                std::printf(
                                    "ui ship-design select gizmo %d (%s)\n",
                                    designSelGizmo,
                                    camp.gizmoAt(designSelGizmo)
                                        ? camp.gizmoAt(designSelGizmo)
                                              ->name.c_str()
                                        : "?");
                                std::fflush(stdout);
                            }
                        }
                    } else if (designHoverCell >= 0 && designSelGizmo >= 0) {
                        // LEFT-CLICK PLACE (msg 4 arm 0x4e3bb -> 0x49698):
                        // gates on the CACHED hover cell (ds:0x6974, set by
                        // the msg-8 pick — the click does NOT re-pick) and on
                        // a selected gizmo ([win+0xb8]>>24). The write and its
                        // refuses are campaign-side (placeDesignGizmo).
                        const int cell = designHoverCell;
                        // t631-SHIPINPROG-A2: the place lands on whichever
                        // record the window is bound to — the star's orbiter,
                        // else the queue pair's pending design (the vendor's
                        // [win+0xab] kind-1 record; 0x49698 laws identical on
                        // both, campaign placePendingGizmo).
                        const int idx = designOrbiterIdx();
                        if (cell >= 0 && idx >= 0 &&
                            camp.placeDesignGizmo(size_t(idx), cell,
                                                  designSelGizmo))
                            std::printf("ui ship-design place gizmo %d cell %d\n",
                                        designSelGizmo, cell);
                        else if (cell >= 0 && idx < 0 &&
                                 camp.placePendingGizmo(designShipStar, cell,
                                                        designSelGizmo))
                            std::printf(
                                "ui ship-design place gizmo %d cell %d "
                                "(pending design)\n",
                                designSelGizmo, cell);
                        else
                            std::printf("ui ship-design place refused cell %d\n",
                                        cell);
                        std::fflush(stdout);
                    }
                } else {
                // t388: the rail is the screen switch. railButtonForScreen
                // honours the STATE id-list law, so on a non-map screen no
                // rail button hits at all (vendor: rail hidden inside
                // screens; Escape is the cited way back).
                const auto rb = railButtonForScreen(p, screen);
                if (rb.has_value()) {
                    // t437: rail presses play soundfx manifest[0] "button"
                    // (sfxForPress law, cited — audio.md §6.9).
                    if (const char* sfx = sfxForPress(UiPressSite::RailButton))
                        if (audio) audio->play(sfx);
                    const RailControl rc = railControl(*rb);
                    const int next =
                        screenAfterRailPress(screen, rc.sendMessage, rc.sendParam1);
                    if (next != screen) {
                        std::printf("ui screen %s -> %s (%s)\n",
                                    screenName(screen), screenName(next),
                                    kRailName[static_cast<int>(*rb)]);
                        std::fflush(stdout);
                        stack.push(next);  // t410: replaces the top level if
                        screen = next;     // already present (no duplicates)
                    } else if (rb == RailButton::SpecialAbility &&
                               rc.sendMessage == 5) {
                        // t409 msg 5 IS WIRED in the vendor (never a silent
                        // no-op): the winmgr path looks ABILITYWIN up by
                        // name and the opener fills it with the PLAYER
                        // SPECIES' help.txt abilNN panel, then waits
                        // (ui/abilitylaw.h, docs/re/_wip_t409.md F2).
                        const int abIdx = int(camp.abilityOf(ag::kPlayer));
                        if (abIdx >= 0 && panelForIndex(abilityPanels, abIdx)) {
                            abilityOpen = true;
                            abilityResult = false;  // tRES23: rail press opens
                                                    // the abilNN panel (the
                                                    // 0x37b14 opener always
                                                    // sprintf's "abil%02d")
                            // t631-ABILCHARGE (docs/re/_wip_t631ABILCHARGE.md
                            // W8/W10 — supersedes the tABIL-USE-2 "press
                            // collapses" reading): the vendor computes the
                            // collapse AT OPEN. The pump's open path calls the
                            // opener 0x37b14 (block loader) and then the window
                            // realize routine 0x5526c at 0x56029, which
                            // UNCONDITIONALLY dispatches msg 1 to the window's
                            // handler slot (0x553e5 `mov edx,1` /
                            // `call [win+0xa7+8]`); msg 1 is the handler's
                            // readiness leg 0x37bab -> probe 0x43b50 -> not
                            // ready 0x37bc5 hides child[0] and relabels
                            // child[1] "OK". So a charging dialog's FIRST paint
                            // already shows one centred OK — the user's
                            // screenshot. Recomputed every open (0x37b14
                            // rebuilds the children), never latched by a press.
                            abilityCollapsed =
                                ascend::ui::abilityCollapsedAtOpen(
                                    panelForIndex(abilityPanels, abIdx)->buttons,
                                    camp.chargeFor(ag::kPlayer),
                                    ascend::game::abilityChargeTurns(
                                        camp.abilityOf(ag::kPlayer)));
                            std::printf("ui ability dialog open (abil%02d, %s)\n",
                                        abIdx,
                                        abilityCollapsed ? "charging: collapsed"
                                                         : "ready");
                        } else {
                            // Human player (-1) or panels refused: the
                            // vendor always has a species row; the port
                            // says so instead of guessing a panel.
                            std::printf("ui ability dialog seam: no player "
                                        "species panel (ability %d)\n", abIdx);
                        }
                        std::fflush(stdout);
                    } else {
                        // Not a switch (SPECIALAB msg 5) or a target with no
                        // chrome: acknowledge, never guess.
                        std::printf("ui rail %s msg %d p1 %d (no screen change)\n",
                                    kRailName[static_cast<int>(*rb)], rc.sendMessage, rc.sendParam1);
                        std::fflush(stdout);
                    }
                } else if (screen == kScreenSpecies) {
                    // t409: a race-row press. The vendor sends msg 1 p1 13
                    // (NEGSCREEN); the port has no state-13 chrome, so the
                    // t388 known-set law makes it inert — but the press is
                    // LOGGED (witness surface), and an Extinct row prints
                    // the highlight-only law (help.txt:775, diplomacy.md
                    // §21.3).
                    const auto rows = speciesMenuRows(camp, roster);
                    for (size_t i = 0; i < rows.size() && i + 1 < 7; i++) {
                        const Rect& slot = kRaceRows[i + 1];
                        if (p.x >= slot.x0 && p.x <= slot.x1 &&
                            p.y >= slot.y0 && p.y <= slot.y1) {
                            std::printf("ui species row %s (%s)\n",
                                        rows[i].extinct ? "Extinct - highlight only"
                                                        : rows[i].name.c_str(),
                                        "NEGSCREEN state 13 seam");
                            std::fflush(stdout);
                            break;
                        }
                    }
                } else if (screen == kScreenStatus &&
                           statusHitFor(p, kStatusRowsTop).kind !=
                               StatusHit::None) {
                    // t405 UNIFIED HIT-MAP (statuslist.h): arrows own their
                    // measured art rects; the scrollbar column is inert
                    // (None); rows own the table left of x 619. Replaces the
                    // three-branch chain whose 566-wide arrows + unbounded
                    // row test swallowed every rail-position click (D13).
                    const auto h = statusHitFor(p, kStatusRowsTop);
                    if (h.kind == StatusHit::ArrowUp) {
                        statusScroll = std::max(0, statusScroll - 1);
                        std::printf("ui status scroll up %d\n", statusScroll);
                    } else if (h.kind == StatusHit::ArrowDown) {
                        ++statusScroll;  // statusWindow clamps
                        std::printf("ui status scroll down %d\n", statusScroll);
                    } else {
                        // tP10-SYSROW-DCLICK-B ROW PRESS (flow-map row
                        // STATPLANLST-row-press; docs/re/_wip_tP10SYSROW.md
                        // F13/F15/F18/F19, LIVE-witnessed runs
                        // dbg-tP10SYSROWW2/-W4/-W5). Vendor: fn 0x33320 HOVER
                        // GATE (no hover row -> NO post, 0x3334f) -> STATUSWND
                        // fn 0x51834 arm 0x51a67 -> 0x51a78 `cmp [DS
                        // 0x484ec],150 / jle`: X > 150 = PLANET branch (DAT
                        // 0x43508 + msg 0x11 -> screen 17), X <= 150 = STAR
                        // branch (DAT 0x43504 + msg 0x10 -> screen 16 the
                        // system view). Witness: x=300 -> ebx=0x11 axis
                        // 10->17; x=100 -> ebx=0x10 axis 10->16. NOT a click
                        // count (no timer on the path, clause (5)). This
                        // supersedes the tSTARCLICK sun-art-bbox split: the
                        // sun (centre x=80) sits inside the measured STAR
                        // half, so "click the star to see the system" still
                        // holds, but the boundary is the measured 150, not
                        // the art edge (145), and the whole right half of the
                        // row is now the PLANET half.
                        const auto all = statusPlanets(camp, ag::kPlayer);
                        const auto win = statusWindow(all, statusScroll);
                        // HOVER GATE (fn 0x3334f): no row hovered -> inert.
                        const auto hov = statusHoveredRow(p, kStatusRowsTop,
                                                          int(win.size()));
                        if (hov && *hov < int(win.size())) {
                            statusSel = statusScroll + *hov;
                            const auto& key = win[*hov];
                            const auto& s = camp.galaxy().stars[key.star];
                            if (statusRowBranch(p) == StatusRowBranch::Star) {
                                // STAR branch (0x51aa1..0x51ad1): DAT_43504
                                // analog = the session's selected star; msg
                                // 0x10 -> fn 0x56e10 -> SCREEN 16 (the
                                // star-system view, F18.3 screenshot).
                                selected = key.star;
                                stack.push(kScreenSystemView);
                                screen = kScreenSystemView;
                                sysSelDot = sysSelRow = sysSelShip = -1;  // fresh entry
                                sysGizFilter = 0; sysSelGizRow = -1;  // tP10-SHIPCMD-L2
                                sysArmedGiz = -1;                    // pane state
                                // tP10-OTHERITEMS F8 ctor seed (0x1582f):
                                // mode 1 iff the viewer colonises the star.
                                sysPaneMode = camp.starOwner(key.star) ==
                                                        ag::kPlayer ? 1 : 4;
                                sysPointMode = 0; sysPointValid = false;  // tP10-SHIPCMD-L4
                                sysHover = SysHover{};       // tSYS2-HOVER
                                std::printf("ui status star %s -> system view "
                                            "(state 16)\n", s.name.c_str());
                                std::fflush(stdout);
                            } else {
                                // PLANET branch (0x51a84..0x51a9a): DAT_43508
                                // analog = the row's planet; msg 0x11 ->
                                // fn 0x56e10 -> SCREEN 17 (PLANETALLOC, the
                                // allocation screen, F17.5 screenshot).
                            planetStar = key.star;
                            planetName = key.planetIndex < int(s.planets.size())
                                             ? s.planets[key.planetIndex].name
                                             : s.name;
                            projectOpen = false;
                            planetCell = -1;  // t418b: fresh tile selection
                            planetPick = -1;  // tPL-B1b: fresh pick
                            planetPopup.clear();  // tPL-B2: fresh popup
                            planetPopupOpen = false;  // tPF-2
                            stack.push(kScreenPlanet);  // t410: chain level
                            screen = kScreenPlanet;
                            // tPL-B1b WITNESS INSTRUMENT: the build-loop
                            // witness needs the home Colony-Base cell to
                            // pick an adjacent vs non-adjacent tile (the
                            // lattice law is in the census; the CB cell is
                            // rng-seeded port-side, so the app reports it).
                            for (size_t wi = 0; wi < camp.planetAt(key.star)
                                                              .items.size(); ++wi)
                                if (camp.planetAt(key.star).items[wi] == 5) {
                                    std::printf("ui planet home-cb cell %d "
                                                "size %d surf %d\n",
                                                camp.planetAt(key.star)
                                                    .itemCells[wi],
                                                ag::Campaign::sizeClassFor(
                                                    camp.planetAt(key.star)
                                                        .surfaceCells),
                                                camp.planetAt(key.star)
                                                    .surfaceCells);
                                    std::printf("ui planet classes");
                                    for (const int cc :
                                         camp.planetAt(key.star).cellClasses)
                                        std::printf(" %d", cc);
                                    std::printf("\n");
                                    std::fflush(stdout);
                                    break;
                                }
                            std::printf("ui status select %s -> planet view "
                                        "(state 17)\n", planetName.c_str());
                            }  // tP10-SYSROW x>150 planet / x<=150 star split
                        }
                    }
                } else if (screen == kScreenStatus) {
                    // t405: clicks the unified map rejects (outside the
                    // table, scroll column) are SILENT and inert — the
                    // D13 fall-through (rail-position clicks scrolling the
                    // list) is closed by the hit-map, not by a sound.
                } else if (screen == kScreenFleet &&
                           fleetHitFor(p, kFleetRowBandTop).kind !=
                               FleetHit::None) {
                    // t407 FLEET LIST hit-map (fleetlist.h): arrows own
                    // their measured boxes, the scroll column is inert, rows
                    // own x 7..605. Rejected points fall through silent —
                    // MapClick law (t404): the list interior is not a sound.
                    const auto h = fleetHitFor(p, kFleetRowBandTop);
                    if (h.kind == FleetHit::ArrowUp) {
                        // tFLEETLIST-R8 (0x333b4 gutter arm): the press steps
                        // ONE row now (the 0x333ef self-send of msg 0x191) and
                        // THEN arms the accelerating repeat (fn_0x56374,
                        // period 30 ticks at 0x333f2). The vendor clamps the
                        // step after the period rewrite (0x327ca..0x327f5
                        // precede the 0x327fa `test eax,eax; je`), so the
                        // timer keeps accelerating at a list end; the port
                        // clamps the same way.
                        fleetScroll = std::max(0, fleetScroll - 1);
                        fleetRepeatArm(fleetRepeat, -1, 1, SDL_GetTicks());
                        std::printf("ui fleet scroll up %d\n", fleetScroll);
                    } else if (h.kind == FleetHit::ArrowDown) {
                        ++fleetScroll;  // fleetWindow clamps
                        fleetRepeatArm(fleetRepeat, +1, 1, SDL_GetTicks());
                        std::printf("ui fleet scroll down %d\n", fleetScroll);
                    } else {
                        const auto all = fleetRows(camp, ag::kPlayer);
                        const auto win = fleetWindow(all, fleetScroll);
                        if (h.row < int(win.size())) {
                            fleetSel = fleetScroll + h.row;
                            // tFLEETROWCLICK KIND DISPATCH [MEASURED —
                            // docs/re/_wip_tFLEETROWCLICK.md F1..F6]: the
                            // vendor's FLEETWND msg-0x1c01 handler resolves
                            // the clicked row's SHIP RECORD (fn_0x51cc4
                            // 0x51f3b -> STATSHIPLST row array via fn_0x32fa4)
                            // and dispatches on the record's KIND BYTE
                            // [item+0x58] (0x52059, jump table MEASURED in
                            // save 41 at runtime 0x211100 = {0x51fb5 x3,
                            // 0x51ff6, 0x52037}): kind 3 (orbiting) -> planet
                            // datum + SET-STATE 17, kind 4 (in system) -> star
                            // datum + SET-STATE 16, kind 5 (in transit) ->
                            // RING CODE 3 = POP-STATE (fn_0x55ead ->
                            // fn_0x57020; NOT a screen id). The row click
                            // OPENS THE VIEW WHERE THE SHIP IS — the earlier
                            // "camera jump" seam comment was help.txt prose
                            // read from outside; the mechanism is a screen
                            // switch. The msg-5 SHIPDESSCREEN leg (0x51f5d)
                            // is NOT ported: its trigger is unmeasured (F5).
                            // tFLEETMAP FIX: the vendor resolves the row by
                            // ABSOLUTE index (fn_0x32fa4 indexes the full
                            // row array [w+0xc7] with the hover word, which
                            // the paint loop keeps scroll-offset at
                            // 0x32a48); h.row is the VISIBLE index, so the
                            // lookup must use fleetScroll + h.row — with a
                            // scrolled list the old all[h.row] opened the
                            // WRONG ship's view.
                            const auto key = all[size_t(fleetSel)];
                            const auto* sh = camp.fleetRowAt(key.fleetIndex,
                                                             key.orbitIndex);
                            if (!sh) {
                                fleetSel = -1;  // stale row (fleet changed)
                            } else {
                                switch (fleetRowKindAction(*sh)) {
                                case FleetRowAction::PlanetView: {
                                    // kind 3 (0x51fb5): DAT_43508 := the
                                    // PARENT PLANET record, ring code 1
                                    // param 17. The port models one
                                    // colonised world per star (t406), so
                                    // the orbiting record's star IS the
                                    // planet's star. Datum via
                                    // fleetRowDatumStar (the [item+0x59]
                                    // analog, pinned tFLEETROWCLICK P2).
                                    const int st =
                                        fleetRowDatumStar(*sh);
                                    if (st >= 0 &&
                                        st < int(camp.galaxy().stars.size())) {
                                        const auto& s = camp.galaxy().stars[size_t(st)];
                                        planetStar = st;
                                        planetName = !s.planets.empty()
                                                         ? s.planets[0].name
                                                         : s.name;
                                        projectOpen = false;
                                        planetCell = -1;  // fresh tile select
                                        planetPick = -1;
                                        planetPopup.clear();
                                        planetPopupOpen = false;
                                        stack.push(kScreenPlanet);
                                        screen = kScreenPlanet;
                                        std::printf(
                                            "ui fleet row %d orbiting -> "
                                            "planet view (state 17)\n",
                                            fleetSel);
                                    }
                                    break;
                                }
                                case FleetRowAction::SystemView: {
                                    // kind 4 (0x51ff6): DAT_43504 := the STAR
                                    // record, ring code 1 param 16. The
                                    // record's system is its `target` (the
                                    // leave-orbit law sets target = from,
                                    // campaign.cpp shipLeaveOrbit) — the
                                    // [item+0x59] analog, pinned P2.
                                    const int st =
                                        fleetRowDatumStar(*sh);
                                    if (st >= 0 &&
                                        st < int(camp.galaxy().stars.size())) {
                                        selected = st;
                                        stack.push(kScreenSystemView);
                                        screen = kScreenSystemView;
                                        sysSelDot = -1;  // fresh entry
                                        sysSelRow = -1;
                                        sysSelShip = -1;  // tP10-SHIPORDER
                                        sysGizFilter = 0;  // tP10-SHIPCMD-L2
                                        sysSelGizRow = -1;
                                        sysArmedGiz = -1;
                                        sysPaneMode = camp.starOwner(st) ==
                                                ag::kPlayer ? 1 : 4;  // F8
                                        sysPointMode = 0;  // tP10-SHIPCMD-L4
                                        sysPointValid = false;
                                        sysHover = SysHover{};
                                        std::printf(
                                            "ui fleet row %d in system %s -> "
                                            "system view (state 16)\n",
                                            fleetSel,
                                            camp.galaxy()
                                                .stars[size_t(st)]
                                                .name.c_str());
                                    }
                                    break;
                                }
                                case FleetRowAction::PopScreen:
                                    // kind 5 (0x52037): ring code 3 = POP one
                                    // screen level (fn_0x57020), NO datum and
                                    // no screen id. At the bottom of the stack
                                    // the vendor's pop is a no-op (0x5702f
                                    // depth==0 -> return 0), so the port's
                                    // escape()==false leaves the screen as-is.
                                    if (stack.escape()) {
                                        screen = stack.top();
                                        std::printf(
                                            "ui fleet row %d in transit -> "
                                            "pop screen (ring code 3)\n",
                                            fleetSel);
                                    } else {
                                        std::printf(
                                            "ui fleet row %d in transit -> "
                                            "pop refused at stack bottom "
                                            "(no-op, 0x5702f)\n",
                                            fleetSel);
                                    }
                                    break;
                                }
                                std::fflush(stdout);
                            }
                        }
                    }
                    std::fflush(stdout);
                } else if (screen == kScreenResearch && camp.researchTree() &&
                           researchHit(*camp.researchTree(),
                                       researchNodes(camp, *camp.researchTree(),
                                                     ag::kPlayer),
                                       p.x, p.y, resPanX, resPanY, resCam)
                                   .kind != ResHit::None) {
                    // t408/tRS-V1c RESEARCH hit-map (researchview.h): the
                    // four pan buttons (windows.txt msg 50..53, OUTSIDE the
                    // RESWIN rect) first, then the node grid (LEGAL rows
                    // only — the 0x46d3c scope). Click law = help reswin +
                    // the vendor SELECT chain: a click sets the SELECTION
                    // (win+0x9db) and commits ONLY for an Available row
                    // (setStudy); Owned = dossier read; Blocked rows are
                    // never hit at all (hit law gates 0x46d3c first).
                    const auto& tree = *camp.researchTree();
                    const auto nodes = researchNodes(camp, tree, ag::kPlayer);
                    const auto h = researchHit(tree, nodes, p.x, p.y,
                                               resPanX, resPanY, resCam);
                    bool panned = true;
                    switch (h.kind) {
                        // tRS-V1c SCROLL LAW (dat_764c4 bit pairs, msg 50..53
                        // = windows.txt SENDMESSAGE verbatim): the rotate
                        // pair latches basis yaw +-3 deg/tick; the move pair
                        // scrolls camera POSITION Y -1/+1 (tRS-SC: 0x47d03/
                        // 0x47d12 fadd into win+0xe3 = posY — the old "posZ
                        // dolly" reading was the D32-L4 zoom defect).
                        // tPF-7: the press also records WHICH PAIR the button
                        // holds, so SDL_MOUSEBUTTONUP applies the vendor
                        // release leg (0x47d3b) — motion runs only while the
                        // button is held (D28 item 17; help resmove).
                        case ResHit::RotLeft:
                            resCam.pressRot(false);
                            resHold = 1;
                            break;
                        case ResHit::RotRight:
                            resCam.pressRot(true);
                            resHold = 1;
                            break;
                        case ResHit::MoveUp:
                            resCam.pressMove(false);
                            resHold = 2;
                            break;
                        case ResHit::MoveDown:
                            resCam.pressMove(true);
                            resHold = 2;
                            break;
                        case ResHit::Node: {
                            panned = false;
                            // tPF-10: the vendor click msg ALSO re-runs
                            // 0x47478 (site 0x47da5), so the hover word
                            // equals the clicked row at click time — the
                            // assignment below is that re-hit, NOT a latch:
                            // the next motion off-disk clears it (0xffff).
                            resSel = resHoverWord(resSel, h);
                            const std::string tname = tree.all()[h.row].name;
                            if (setStudy(camp, tree, ag::kPlayer, h.row))
                                std::printf("ui research study %s\n",
                                            tname.c_str());
                            else if (camp.techRowOwnedFor(ag::kPlayer, h.row))
                                std::printf("ui research readout %s\n",
                                            tname.c_str());
                            break;
                        }
                        default: panned = false; break;
                    }
                    if (panned)
                        std::printf("ui research latch %d %d\n",
                                    resCam.latchRot, resCam.latchMove);
                    std::fflush(stdout);
                } else if (screen == kScreenPlanet && planetPopupOpen &&
                           !planetPopup.empty() && !projectOpen &&
                           !planetPanelFor(p)) {
                    // t631-PRODBOXPOPUP (b) THE OPEN POPUP CONSUMES THE CLICK.
                    // Three vendor legs, all measured (docs/re/
                    // _wip_t631PRODBOXPOPUP.md W7/W8):
                    //  * INSIDE the popup frame but not on its button: the
                    //    popup window's own mouse arms consume it — PLSQUARE
                    //    (class descriptor 0x88a00, msg slot 0x3d2fc) answers
                    //    msg 4/5 at 0x3d800 with an UNCONDITIONAL `eax=-1`
                    //    (consume) and msg 6/7 at 0x3d7e0/0x3d7b5 with a
                    //    repaint + `eax=-1` while the popup-up flags
                    //    [win+0x39]/[win+0x35]/[win+0x3d] are set (msg 1 sets
                    //    them 0x3d3a1/0x3d3a7, msg 2 clears them
                    //    0x3d75e/0x3d765). NOTHING is selected.
                    //  * ON the button band: the button child forwards its
                    //    send-id (0x2f326..0x2f32c), so the button dispatch
                    //    below runs (OK = id 51 -> 0x3daae reposts msg 50
                    //    param 10 -> the parent 0x3b554 posts msg 2 -> the
                    //    popup tears down).
                    //  * OUTSIDE the frame: the click reaches the parent
                    //    PLANETALLOC's click arm 0x3af0c, which tests the
                    //    popup-up flags (0x3af0f/0x3af1c/0x3af40), posts the
                    //    msg-2 teardown and jumps to the shared tail 0x3b36a —
                    //    a HOVER refresh, NOT the cell-select leg at 0x3af60.
                    //    So a click outside closes the popup and selects
                    //    NOTHING. A click on a production panel is the panel's
                    //    own SENDMESSAGE 50 (which is how clicking a different
                    //    box switches the popup), so panels fall through.
                    // Before this arm every click fell through to the
                    // tile-select arms below: that is the reported "clicking
                    // the empty space, while it does correctly close the
                    // popup, selects something on the planet screen under it".
                    const Rect popupFrame =
                        ascend::ui::indicatorPopupFrameRect(planetPopupRect);
                    const auto rects = ascend::ui::popupButtonRects(
                        int(planetPopupIds.size()));
                    bool onButton = false;
                    for (size_t i = 0; i < rects.size(); ++i)
                        if (inRect(rects[i], p)) onButton = true;
                    if (!onButton) {
                        if (inRect(popupFrame, p)) {
                            // Inside the frame, off the button: consumed,
                            // no state change (0x3d800 `eax = -1`).
                            std::printf("ui planet popup click consumed "
                                        "(inside frame, no button)\n");
                            std::fflush(stdout);
                        } else {
                            // Outside the frame: teardown only — the popup
                            // closes and the tile under the cursor is NOT
                            // selected (0x3af0c -> msg 2 -> 0x3b36a).
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                            std::printf("ui planet popup dismissed "
                                        "(nothing selected)\n");
                            std::fflush(stdout);
                        }
                    } else if (onButton) {
                    // tPF-2d POPUP BUTTON BAND (consumer 0x3d594..0x3d67e,
                    // cited docs/re/_wip_tPF2d.md D3/D5): buttons live at
                    // ABSOLUTE screen y 337..367, x spread from 160 to 479 —
                    // NOT relative to the text rect (the tPF-2 strip law was
                    // an eyeball, REFUTED by tPF-2c C6). Behaviour per id:
                    // 54 Build -> open PLANLIST with the cell ARMED (the
                    // next list pick orders on planetCell directly, step-2
                    // merged, msg-0x1c01 law; SEAM: the vendor's per-item
                    // 54 buttons presumably pre-filter PLANLIST to that
                    // item — unrecovered, the port opens the full list);
                    // 51 Cancel (or the n==1 getter(30) 'OK' special path)
                    // -> dismiss; 53 Abandon / 58 Automate -> REFUSED (no
                    // destruction / governor-set order model, sysview
                    // precedent) with a log line, popup stays.
                    for (size_t i = 0; i < rects.size(); ++i) {
                        if (!inRect(rects[i], p)) continue;
                        const int id = planetPopupIds[i];
                        if (id == ascend::ui::kPbBuild) {
                            projectOpen = true;
                            planetCellArmed = true;
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                            std::printf("ui planet popup build cell %d\n",
                                        planetCell);
                        } else if (id == ascend::ui::kPbAbandon) {
                            // tPLN2-1 ABANDON (D43 item 1): vendor msg-0x35
                            // handler 0x3d84c — call the destroy fn 0x38840
                            // mode 1 on the cell, THEN dismiss the popup
                            // UNCONDITIONALLY (parent msg 0x32 arg 0,
                            // 0x3d888). Refusal is SILENT: the cell simply
                            // does not change (no dialog, no log in the
                            // vendor; the printf here is port instrumentation
                            // only). Law docs/re/_wip_tPLN2-1.md P4/P5/P7.
                            const bool ok = camp.abandonCell(planetStar, planetCell);
                            std::printf("ui planet popup abandon %s cell %d %s\n",
                                        planetName.c_str(), planetCell,
                                        ok ? "destroyed" : "refused");
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                        } else if (id == ascend::ui::kPbAutomate) {
                            // tPLN2-6 AUTOMATE (D43 item 6): vendor msg-0x3a
                            // handler 0x3da8e — call fn 0x38840 MODE 2 on the
                            // cell, THEN dismiss the popup UNCONDITIONALLY
                            // (parent msg 0x32 arg 0, same tail as Abandon).
                            // Refusal is SILENT (0x38b92 recalc-return-0):
                            // the popup closes either way. The order QUEUES
                            // item 35 on the cell (queue pair +0x52/+0x54;
                            // the cell's item byte is NOT touched, 0x38b16)
                            // and the AUTOMATED flag lands at completion
                            // (0x3920d) — the popup's "Automated " prefix
                            // appears when the project finishes, not on
                            // click. Law docs/re/_wip_tPLN26.md A2/A3/A6/A8.
                            const bool ok = camp.automateCell(planetStar,
                                                              planetCell);
                            std::printf("ui planet popup automate %s cell %d %s\n",
                                        planetName.c_str(), planetCell,
                                        ok ? "queued" : "refused");
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                        } else if (id == ascend::ui::kPbCreateColony) {
                            // t631-COLONIZE-EXEC (D46) — TRIGGER, not arrival.
                            // Button 52's dispatch 0x3d828 sends parent msg
                            // 0x32 with param 0xc, which lands on the ARM leg
                            // 0x3b5cb: window +0xab := 5 (item 5 = Colony
                            // Base) while the popup's SHIP cell stays saved.
                            // The commit is the NEXT cell click (handler
                            // 0x3aa0a msg 4 -> commit leg 0x3aff0 =
                            // Campaign::createColony). So this button ARMS
                            // ONLY: it never claims anything by itself.
                            // PLANLIST never offers item 5 (0x3b76a, mirrored
                            // at planetview.cpp's `if (id == 5) continue`), so
                            // planetPick == 5 is reachable only from here.
                            planetPick = 5;  // 0x3b5cb +0xab := 5
                            planetCellArmed = false;  // the next click is the
                                                      // colony cell, not a
                                                      // build-cell arm
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                            std::printf(
                                "ui planet popup create-colony ARM star %d "
                                "ship orbiter %d (click a cell to commit)\n",
                                planetStar, planetPopupShipOrbiter);
                        } else if (id == ascend::ui::kPbLeaveOrbit ||
                                   id == ascend::ui::kPbRefit) {
                            // 55 LEAVE ORBIT and 56 REFIT share the vendor
                            // handler 0x3d8b0 (the builder pushes both ids and
                            // the dispatch funnels them to one leg). The
                            // leave-orbit leg is the cited 0x49d30 kind 3->4
                            // transition (port: Campaign::shipLeaveOrbit).
                            // SEAM (named, unrecovered): Refit's follow-on
                            // relay that opens the ship-design window for the
                            // existing ship — the port has no per-ship design
                            // editor bound to an existing hull (ships.md:80),
                            // so Refit performs the shared leg only.
                            const int oi = planetPopupShipOrbiter;
                            const bool ok = oi >= 0 &&
                                            camp.shipLeaveOrbit(size_t(oi));
                            std::printf("ui planet popup %s orbiter %d %s\n",
                                        id == ascend::ui::kPbRefit ? "refit"
                                                                   : "leave-orbit",
                                        oi, ok ? "left orbit" : "refused");
                            planetPopupShipOrbiter = -1;
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                        } else if (id == ascend::ui::kPbInvade) {
                            // 57 INVADE: the vendor's dispatch 0x3d93d opens a
                            // CONFIRM dialog whose resolution leg is
                            // UNRECOVERED (docs/re/_wip_t631COLONIZE.md "The
                            // EFFECT legs" — the invasion RESOLUTION lives in
                            // the combat/capture check 0x39a00, which the port
                            // has no model for). NAMED RESIDUE: the button is
                            // offered exactly as the vendor offers it, and
                            // pressing it does nothing but dismiss. It is NOT
                            // silently mapped onto the aggregate invasion
                            // model, which is a launch-time chooser, not a
                            // button commit.
                            std::printf(
                                "ui planet popup invade (named residue: the "
                                "confirm-dialog resolution 0x3d93d is "
                                "unrecovered; no state change)\n");
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                        } else if (planetPopupIds.size() == 1) {
                            // OK: dismiss the popup only (cell stays).
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                            std::printf("ui planet popup ok\n");
                        } else {
                            // 51 Cancel in a multi-button popup: clear cell.
                            planetCell = -1;
                            planetCellArmed = false;
                            planetPopup.clear();
                            planetPopupIds.clear();
                            planetPopupOpen = false;
                            std::printf("ui planet popup cancel\n");
                        }
                        break;
                    }
                    std::fflush(stdout);
                    }
                } else if (screen == kScreenPlanet && projectOpen &&
                           inRect(kProjectArrowUpRect, p)) {
                    // tPF-2b SCROLL ARROW (refcap up-triangle at the list
                    // top-right): one row up, clamped.
                    projectFirst = std::max(0, projectFirst - 1);
                    std::printf("ui planet project-list scroll up %d\n",
                                projectFirst);
                    std::fflush(stdout);
                } else if (screen == kScreenPlanet && projectOpen &&
                           inRect(kProjectArrowDownRect, p)) {
                    // tPF-2b SCROLL ARROW (refcap down-triangle bottom-
                    // right): one row down, clamped to keep a full page
                    // (or the whole list if shorter).
                    const int n = int(projectOptionsFor(
                                          camp, planetStar,
                                          planetCellArmed ? planetCell : -1)
                                          .size());
                    const int maxFirst =
                        std::max(0, n - kProjectVisibleRows);
                    projectFirst = std::min(maxFirst, projectFirst + 1);
                    std::printf("ui planet project-list scroll down %d\n",
                                projectFirst);
                    std::fflush(stdout);
                } else if (screen == kScreenPlanet && projectOpen &&
                           projectRowFor(p, projectFirst)) {
                    // tPL-B1b STEP 1 (msg 0x1c02 shape, branch 0x3b50e): a
                    // PLANLIST row click SETS the pick (rec+0xb2 analog) and
                    // closes the list — NO order lands yet (F1: the order is
                    // step 2, the tile click). Cell-less FLAG-bit1 items are
                    // the exception the vendor orders on the pick leg ONLY
                    // when no cell is pending (0x3b3d4 arm); the port's
                    // single-pick model orders them at the next tile click
                    // too, and orders them here when clicked on PLBUILD
                    // territory — honest simplification, pinned in the unit
                    // suite via ordersWithoutCell.
                    const int row = *projectRowFor(p, projectFirst);
                    const auto opts = projectOptionsFor(
                        camp, planetStar,
                        planetCellArmed ? planetCell : -1);
                    if (row >= 0 && row < int(opts.size())) {
                        planetPick = opts[row].item;
                        projectOpen = false;
                        // tPF-2 ARMED-CELL LEG (D28 P4 flow): the popup's
                        // Build button armed a cell, so the pick ORDERS on
                        // it directly — the msg-0x1c01 step-2 arms
                        // (checker 0x3830c + writer 0x38840 cmd2) run here
                        // instead of waiting for a second tile click.
                        if (planetCellArmed && planetCell >= 0 &&
                            (!ordersWithoutCell(camp, planetPick) ||
                             planetPick == 23)) {
                            // tPLN2-5: item 23 joins the ARMED leg (vendor
                            // 0x3b425 runs the cell-armed leg for EVERY item
                            // incl. the bit-1 Ship). The pick-leg CHECKER
                            // 0x3b43d runs for every item too — the bit-1
                            // skip is INSIDE the order writer 0x38840 at
                            // 0x38a5a, NOT here — so placementBlock gates
                            // Ship as well (rule C: item 23 <= 30 takes the
                            // surface/orbital XOR, orbital-only). The ARM
                            // (0x3b44a) fires iff checker == AVAILABLE AND
                            // item == 23; the open rides the ARM, not the
                            // order (0x3b487 tail sends msg 0x34 whenever
                            // w+0xb0 != 0xffff).
                            const auto blk = placementBlock(
                                camp, planetStar, planetPick, planetCell);
                            const bool avail =
                                blk == PlacementBlock::None &&
                                projectOrderable(camp, planetStar, planetPick);
                            const bool arm = ascend::ui::shipBuilderArm(
                                planetPick, avail);
                            const bool ok =
                                avail && camp.orderProject(planetStar,
                                                           planetPick,
                                                           planetCell);
                            const auto* pi = camp.planetItem(planetPick);
                            std::printf(
                                "ui planet project %s %s (%s armed cell %d "
                                "class %d)\n",
                                planetName.c_str(),
                                pi ? pi->name.c_str() : "?",
                                ok ? "ordered" : "rejected", planetCell,
                                planetCell >= 0 &&
                                        planetCell < int(camp.planetAt(planetStar)
                                                             .cellClasses
                                                             .size())
                                    ? camp.planetAt(planetStar)
                                          .cellClasses[planetCell]
                                    : -1);
                            std::fflush(stdout);
                            if (arm)
                                openShipDesign("row pick on armed cell", true);
                            planetPick = -1;   // 0x3b487 unconditional clear
                            planetCell = -1;   // rec+0xae := 0xffff
                            planetCellArmed = false;
                        } else {
                            planetCellArmed = false;
                            std::printf("ui planet pick %s (%s)\n",
                                        opts[row].name.c_str(),
                                        ordersWithoutCell(camp, planetPick)
                                            ? "no cell needed"
                                            : "click a tile");
                            std::fflush(stdout);
                        }
                    }
                } else if (screen == kScreenPlanet && !projectOpen &&
                           planetPanelFor(p) &&
                           *planetPanelFor(p) !=
                               ascend::ui::PlanetPanel::PlBuild &&
                           planetStar >= 0) {
                    // tPL-B2 MSG-50 ARM (0x3d80b: store key + repaint
                    // shows the builder's lines). A click on PLRES/PLIND/
                    // PLPRO/PLPOP opens that panel's info popup — even
                    // with a pick pending: the click belongs to the panel
                    // widget (SENDMESSAGE 50), not to PLSQUARE.
                    //
                    // t631-PRODBOXPOPUP (c) THE RECT IS PLSQUARE'S, NOT THE
                    // CLICKED PANEL'S. The paint slot 0x3db7c reads its rect
                    // from the window record it paints (0x3dbe5 [win+8]+0xa,
                    // 0x3dbf9 [win+0xc]+0xa, 0x3dc10 [win+8]+0x145, 0x3dc2a
                    // [win+0xc]+0xcf) and that window is PLSQUARE: the panel
                    // child's SENDMESSAGE 50 goes to the PARENT PLANETALLOC,
                    // which forwards msg 50 to PLSQUARE's window index
                    // (0x3b6a4 edx=[PLSQUARE+0x41]) and then posts msg 1
                    // (0x3b6d3) to make PLSQUARE repaint. Nothing in the
                    // builder reads the clicked panel's record, so the popup
                    // cannot move with the panel. PLSQUARE X0 152 Y0 120
                    // (windows.txt:1523) -> content 162,130..477,327, frame
                    // 152,120..487,375 == PLSQUARE's own rect == the help.shp
                    // k0 extents (tPF5A P4), and the ref caps measure the
                    // popup frame border at x 152..487 (scratchpad/original-
                    // planet-screen-*.png rows y 133/334/371 span exactly
                    // that x-range). docs/re/_wip_t631PRODBOXPOPUP.md W2/W7.
                    const auto panel = *planetPanelFor(p);
                    planetPopup = popupLinesFor(camp, planetStar, panel,
                                                planetName);
                    planetPopupRect = indicatorPopupRect(kPlSquareRect);
                    // t631-PRODBOXPOPUP (a) THE INDICATOR POPUP ALWAYS CARRIES
                    // ONE "OK". The msg-1 button leg 0x3d3ae tests the stored
                    // key and takes 0x3d6c1 for EVERY key != 3 (i.e. every
                    // indicator panel: PLRES 0, PLIND 1, PLPRO 2, PLPOP 4),
                    // which builds exactly ONE button with no predicate at all:
                    // rect x 160..479 y 337..367 (0x3d6c9/0x3d6d0/0x3d6da/
                    // 0x3d6e4), label getter(30) "OK" (0x3d6eb), send-id 51
                    // (0x3d71a). The old "no buttons here" was an invention.
                    // docs/re/_wip_t631PRODBOXPOPUP.md W3.
                    planetPopupIds = {ascend::ui::kPbCancel};
                    planetPopupOpen = true;
                    std::printf("ui planet popup %s (%zu lines)\n",
                                kPlanetPanels[int(panel)].helpIndex,
                                planetPopup.size());
                    std::fflush(stdout);
                } else if (screen == kScreenPlanet && !projectOpen &&
                           planetPick >= 0 &&
                           planetStar >= 0 &&
                           !inRect(kPlanetPanels[4].rect, p)) {
                    planetPopup.clear();  // tPL-B2 dismiss (documented
                                          // default: next click clears)
                    planetPopupOpen = false;  // tPF-2
                    // tPL-B1b STEP 2 (msg 0x1c01 branch 0x3b3b6): tile click
                    // WITH a pick. Hit-test the lattice first: a miss is the
                    // vendor's 0xffff leg — cell-less bit1 items order
                    // immediately (0x3b402), everything else refreshes with
                    // the pick PERSISTING (rec+0xb2 keeps its value).
                    const auto& ptt2 = camp.terrainTables();
                    const int sz2 = ag::Campaign::sizeClassFor(
                        camp.planetAt(planetStar).surfaceCells);
                    // tPL-V2: the orbital slot grid is a CELL too — the
                    // vendor's hover word (+0xac) shares one index space
                    // with the surface cells (FUN_0003a880 returns
                    // surface + k for the orbital rect, else the lattice
                    // leg). Hit the orbital rect FIRST (it cannot overlap
                    // the lattice: x <= 0x98 vs lattice x >= ~230).
                    int hit = orbitalSlotHitFor(
                        camp.planetAt(planetStar).surfaceCells, p);
                    if (hit < 0)
                        hit = sz2 >= 0
                                  ? tileHitFor(ptt2, sz2,
                                               camp.planetAt(planetStar)
                                                   .surfaceCells,
                                               p)
                                  : -1;
                    const int item = planetPick;
                    const auto* pi = camp.planetItem(item);
                    if (hit < 0) {
                        if (ordersWithoutCell(camp, item)) {
                            const bool ok = camp.orderProject(planetStar, item);
                            std::printf("ui planet project %s %s (%s)\n",
                                        planetName.c_str(),
                                        pi ? pi->name.c_str() : "?",
                                        ok ? "ordered" : "rejected");
                            if (ok) planetPick = -1;  // 0x3b419 accept-clear
                        }
                        // else: refresh-only leg 0x3b4ab, pick persists.
                        std::fflush(stdout);
                    } else {
                        // t631-COLONIZE-EXEC COMMIT LEG (D46, 0x3aff0): when
                        // the armed pending item is 5 (Colony Base) the click
                        // is the CREATE-COLONY COMMIT, not a build order.
                        // The ARM was button 52 (0x3d828 parent msg 0x32 p 0xc
                        // -> 0x3b5cb sets +0xab := 5 and keeps the popup's
                        // ship cell); the commit leg 0x3aff0 tests +0xab == 5
                        // FIRST (0x3affe jne 0x3b2f0 — the generic build leg
                        // below is exactly the 0x3b2f0 fall-through), so item
                        // 5 NEVER reaches orderProject. Item 5's FLAG byte is
                        // 0 (planitem row 5), so ordersWithoutCell is false
                        // and this branch is the only route for it.
                        if (item == 5) {
                            const int oi = planetPopupShipOrbiter;
                            const bool ok =
                                oi >= 0 && camp.createColony(
                                    ag::kPlayer, -1, oi, hit);
                            std::printf(
                                "ui planet create-colony star %d ship orbiter "
                                "%d cell %d %s\n",
                                planetStar, oi, hit,
                                ok ? "COLONISED" : "refused (silent, 0x3aff0)");
                            planetPick = -1;       // 0x3b487 unconditional clear
                            planetCell = -1;       // rec+0xae := 0xffff
                            planetPopupShipOrbiter = -1;
                            std::fflush(stdout);
                            continue;  // 0x3b0d6 tail: report, no build order
                        }
                        // CELL SELECTED leg 0x3b425: checker then writer.
                        // FLAG-bit1 items SKIP the checker (cmd2 gate
                        // 0x38a5a `and al,0x2`: jne straight to the writer,
                        // which stores +0x52=0xffff for them anyway).
                        const auto blk = ordersWithoutCell(camp, item)
                                             ? PlacementBlock::None
                                             : placementBlock(camp, planetStar,
                                                              item, hit);
                        // tPLACE-1: the clicked tile reaches +0x52 at order
                        // time (0x3b482 passes [widget+0xae] verbatim; the
                        // writer stores it for bit-0x2-clear items) so the
                        // structure lands on the square the player chose.
                        // tORBIT-CELL-B: the arm predicate reads the PRE-ORDER
                        // byte1 (vendor 0x3b2f0 tests the cell BEFORE its
                        // order 0x38840 writes byte1 at 0x38b1b), so the
                        // occupancy check runs BEFORE orderProject — after a
                        // successful order the cell is by definition occupied
                        // by the pending build (0x38b1b), which would veto
                        // every arming.
                        const bool cellFreePre =
                            camp.cellItemOccupied(planetStar, hit) < 0;
                        // THE AVAILABILITY PREDICATE IS PRE-ORDER STATE:
                        // projectOrderable tests pendingItemFor(star) >= 0
                        // (planetview.cpp 0x388e2 leg), and orderProject
                        // SETS pendingItem (0x38b26). Evaluating it inside
                        // the arm expression AFTER the order (the tPLN2-5
                        // original) made the arm ALWAYS false on a successful
                        // order — the design screen never opened on the
                        // tile-click path (t631-SHIPBUILD2-R1W witness,
                        // 2026-12-17: "Ship (ordered cell 46)" with no
                        // "ui ship-design open" line; the row-pick path at
                        // ~2303 always evaluated avail BEFORE ordering and
                        // opened fine). The vendor arms w+0xb0 at 0x3b2f0
                        // BEFORE the writer 0x38840 runs, so pre-order is
                        // ALSO the vendor-faithful reading.
                        const bool armAvail =
                            blk == PlacementBlock::None &&
                            projectOrderable(camp, planetStar, item);
                        const bool ok =
                            armAvail && camp.orderProject(planetStar, item, hit);
                        // tPLN2-5 TILE-CLICK ARM (vendor msg-4 leg 0x3b2f0:
                        // pending item 0x17 AND the clicked cell byte EMPTY
                        // -> w+0xb0 := cell; the order 0x38840 runs either
                        // way; the tail 0x3b36a opens the builder whenever
                        // w+0xb0 is armed). Port "cell empty" = no item
                        // occupies the cell; availability added so a refused
                        // order does not open an empty designer (named
                        // deviation: the vendor arms before its writer's
                        // internal gates).
                        if (ascend::ui::shipBuilderArm(
                                item,
                                // PRE-ORDER availability (armAvail, computed
                                // above BEFORE orderProject mutated
                                // pendingItem) + the PRE-ORDER cell test
                                // cellFreePre (tORBIT-CELL-B: the vendor
                                // 0x3b2f0 tests byte1 before its writer
                                // 0x38840 lands the 0x38b1b occupancy).
                                armAvail && cellFreePre))
                            openShipDesign("tile click with Ship pending", true);
                        // tPLACE-1: the cell AND its class byte are logged so a
                        // witness can grade that the completed structure sits on
                        // the clicked square, on the colour the user chose
                        // (class -> edge colour law, planets-ui.md S14).
                        std::printf(
                            "ui planet project %s %s (%s%s cell %d class %d)\n",
                            planetName.c_str(),
                            pi ? pi->name.c_str() : "?",
                            ok ? "ordered" : "rejected",
                            ok ? ""
                                       : blk == PlacementBlock::SurfaceVsRing
                                             ? ", cell refuses: surface/ring"
                                             : blk == PlacementBlock::RockMismatch
                                                   ? ", cell refuses: rock/dig mismatch"
                                                   : blk == PlacementBlock::TerraformSite
                                                         ? ", cell refuses: not barren+empty"
                                                         : blk == PlacementBlock::NoActiveNeighbour
                                                               ? ", cell refuses: no active neighbour"
                                                               : "",
                            hit,
                            hit >= 0 && hit < int(camp.planetAt(planetStar)
                                                      .cellClasses.size())
                                ? camp.planetAt(planetStar).cellClasses[hit]
                                : -1);
                        std::fflush(stdout);
                        planetPick = -1;  // 0x3b487 unconditional clear
                        planetCell = -1;  // rec+0xae := 0xffff (0x3b49a)
                    }
                } else if (screen == kScreenPlanet && !projectOpen &&
                           planetStar >= 0 && planetPick < 0 &&
                           !inRect(kPlanetPanels[4].rect, p)) {
                    planetPopup.clear();  // tPL-B2 dismiss (documented
                                          // default: next click clears)
                    planetPopupOpen = false;  // tPF-2 (re-armed below)
                    // t418b TILE SELECT (no pick pending): the PLSQUARE cell
                    // click the vendor answers with repaint-only (F1: "click
                    // does NOTHING" without a pending item — exactly the
                    // pre-tPL-B1b experience). The port keeps the outline
                    // affordance; the NEXT click with a pick orders (above).
                    const auto& ptt2 = camp.terrainTables();
                    const int sz2 = ag::Campaign::sizeClassFor(
                        camp.planetAt(planetStar).surfaceCells);
                    // tPL-V2: orbital slots share the cell-select space
                    // (same FUN_0003a880 index law as the order leg above).
                    int hit = orbitalSlotHitFor(
                        camp.planetAt(planetStar).surfaceCells, p);
                    if (hit < 0)
                        hit = sz2 >= 0
                                  ? tileHitFor(ptt2, sz2,
                                               camp.planetAt(planetStar)
                                                   .surfaceCells,
                                               p)
                                  : -1;
                    if (hit >= 0) {
                        planetCell = hit;
                        // tPF-2 SQUARE POPUP (D28 P3/P5): the tile click
                        // arms the msg-50 builder's key-3 case (widget
                        // +0xab = the cell). Content law squareInfoLines;
                        // Rect law: indicatorPopupRect of the CLICKED
                        // widget = PLSQUARE (windows.txt ln1519 X0 152
                        // Y0 120). BUTTONS (tPF-2d): the vendor id array
                        // 0x3d397..0x3d58e — cl = the cell's ITEM (0xff
                        // empty); the build-checker leg is the port's
                        // cited placementBlock (0x3830c), NOT the tPF-2
                        // adjacency approximation.
                        const auto si = squareInfoLines(camp, planetStar, hit);
                        planetPopup = si.lines;
                        const auto& pps = camp.planetAt(planetStar);
                        // tORBIT-CELL-B: the popup reads the slot's BYTE1
                        // (occupancy, 0x3df4c name branch / 0x3d506 button
                        // gate), which the order writes (0x38b1b) — so a cell
                        // whose build is still QUEUED names itself and offers
                        // Abandon (the 0x38a13 queue-cancel path).
                        (void)pps;
                        int cellItem = camp.cellItemOccupied(planetStar, hit) >= 0
                                           ? camp.cellItemOccupied(planetStar, hit)
                                           : 0xff;
                        // t631-COLONIZE-EXEC SHIP-CELL FACTS (builder
                        // 0x3d3e6..0x3d503 reads four facts beyond the cell
                        // byte; docs/re/_wip_t631COLONIZE.md). The cell's
                        // ship record resolves through the cell exactly like
                        // the vendor's 0x396cc cell->ship-index indirection
                        // (tPLN2-3: orbitalShipForCell is the port analog).
                        ascend::ui::ShipPopupFacts shipFacts;
                        // t631-SHIPINPROG (c) THE BRANCH GATE IS TWO READS.
                        // The vendor tests byte1 == 0x17 at 0x3d3c5 AND WORD
                        // [cell+0x2] bit0 (ACTIVE) at 0x3d3e7/0x3d3f5, and
                        // `je 0x3d506` sends a NOT-ACTIVE ship cell to the
                        // shared tail. byte1 is the OCCUPANCY byte the ORDER
                        // writes (0x38b1b) while bit0 lands only at completion
                        // (0x3917a), so a QUEUED ship cell is offered NO Leave
                        // Orbit and NO Refit — just the tail's 53 Abandon + 51
                        // Cancel. The port was passing cellItemOccupied (the
                        // byte1 view) alone, so a mid-build ship cell offered
                        // Leave Orbit/Refit whose legs resolve the cell's ship
                        // record (orbitalShipForCell == -1 mid-build, the
                        // port creates ShipInTransit only at completion) and
                        // silently refused — the player's one working button
                        // (Abandon, which DOES cancel the queue:
                        // abandonCell's 0x38a05 INACTIVE leg) sat under two
                        // dead ones. cellItem stays the OCCUPANCY view (the
                        // tail's `cmp cl,5` reads byte1); active is bit0.
                        const bool cellActive =
                            camp.cellItemAt(planetStar, hit) >= 0;
                        if (cellItem == 0x17) {
                            const int k = hit >= pps.surfaceCells
                                              ? hit - pps.surfaceCells : -1;
                            const int oi = k >= 0
                                              ? ascend::ui::orbitalShipForCell(
                                                    camp, planetStar, k)
                                              : -1;
                            if (oi >= 0) {
                                const auto& orb = camp.orbiters()[size_t(oi)];
                                shipFacts.carriesColonizer =
                                    ag::Campaign::shipCarriesColonizer(orb);
                                shipFacts.carriesInvasion =
                                    ag::Campaign::shipCarriesInvasionModule(orb);
                                // 0x3d437 planet owner == 0xff / 0x3d488 owner
                                // != current player (kPlayer is the port's
                                // local player).
                                shipFacts.planetUnowned =
                                    camp.starOwner(planetStar) < 0;
                                shipFacts.ownedByOther =
                                    camp.starOwner(planetStar) >= 0 &&
                                    camp.starOwner(planetStar) !=
                                        ag::kPlayer;
                                // 0x3d4a5 0x3958c(24): the FIRST cell whose
                                // byte1 == 24 (Orbital Docks), ACTIVE
                                // (word2&1 — the port's itemCells are the
                                // ACTIVE set), owned by the current player.
                                const int docks = camp.itemByName("Orbital Docks");
                                for (int c : pps.itemCells)
                                    if (docks >= 0 && camp.cellItemAt(planetStar, c) ==
                                                         docks &&
                                        camp.starOwner(planetStar) ==
                                            ag::kPlayer)
                                        shipFacts.activeOwnDocks = true;
                                // Remember WHICH ship this popup is about so
                                // the button dispatch can address it (the
                                // vendor keeps the popup's cell word +0xab
                                // and re-resolves it at commit 0x3b00e).
                                // Transit records get no popup (the vendor's
                                // ship branch needs a cell), so there is
                                // nothing else to remember: the fleet-index
                                // twin that used to be cleared beside this
                                // was READ BY NOTHING and is removed (tPUSH7
                                // fresh-clone build flagged it -Wunused-but-
                                // set-variable; an incremental build hides
                                // it, gate.sh builds per-file).
                                planetPopupShipOrbiter = oi;
                            }
                        } else {
                            planetPopupShipOrbiter = -1;
                        }
                        planetPopupIds = ascend::ui::popupButtonIds(
                            cellItem, [&](int item) {
                                // tPF-6b: the 54-loop 0x3d579 calls the FULL
                                // checker 0x3830c(item, cell) — legs A
                                // (REQUIRES) + B (free-pop) + C (placement).
                                // tPF-6a F6: leg B applies to item 23 TOO
                                // (the 0x38420 jne skips the 0x39a9c
                                // replacement on pop-FAIL — it REVOKES a
                                // passing ship row, never exempts a
                                // pop-short one), so 23 is NOT exempt here.
                                if (item != 0xff) {
                                    const auto* pi = camp.planetItem(item);
                                    // 0x383dd add-back (tPLN2-6).
                                    const int fp = int(camp.planetAt(
                                                           planetStar).pop) -
                                                   camp.usedPopFor(planetStar) +
                                                   (camp.pendingItemFor(
                                                        planetStar) == 35);
                                    if (!pi || fp < pi->upop) return false;
                                    if (!ascend::game::requiresAvailable(
                                            pi->reqByte,
                                            camp.techCountTotal(),
                                            camp.playerTechs()))
                                        return false;
                                    // tPF6-SHIP: 0x38429 runs the 0x39a9c
                                    // legs for item 23 after a pop PASS.
                                    if (item == 23 &&
                                        !ascend::ui::vendorShipLegAllowed(
                                            camp, planetStar))
                                        return false;
                                }
                                return placementBlock(camp, planetStar, item,
                                                      hit) ==
                                       PlacementBlock::None;
                            },
                            shipFacts, cellActive);
                        planetPopupOpen = !si.lines.empty();
                        planetPopupRect = indicatorPopupRect(
                            Rect{152, 120, 487, 375});
                        std::printf("ui planet tile %d selected (%s ids=",
                                    hit,
                                    planetPopup.empty()
                                        ? "no popup"
                                        : planetPopup[0].text.c_str());
                        for (size_t bi = 0; bi < planetPopupIds.size(); ++bi)
                            std::printf("%s%d", bi ? "," : "",
                                        planetPopupIds[bi]);
                        std::printf(")\n");
                        std::fflush(stdout);
                    }
                } else if (screen == kScreenPlanet &&
                           inRect(kPlanetPanels[4].rect, p)) {
                    // PLBUILD "Project Display" click opens the project list
                    // (planet.txt info04). No press sfx call here: the panel
                    // is a TYPE-29 window whose vendor press sound is
                    // manifest[0] "button" (t437 law), but the port only
                    // wires sfxForPress sites (rail/next-turn/title);
                    // PLBUILD is not one (t404 pin scope).
                    projectOpen = !projectOpen;
                    std::printf("ui planet project-list %s\n",
                                projectOpen ? "open" : "closed");
                } else if (screen == kScreenMap && inRect(kNextTurnBtn, p)) {
                    // NEXTTURN's STATE is "1 1" (map-only) — same gate.
                    // tHALT-1: does NOT touch the continuance latch (the
                    // vendor's code-7 advance path has no write to
                    // [core+0x24d9c] — instruction census, _wip_tHALT1 H4/L4;
                    // the tPF-1 cancel leg is SUPERSEDED).
                    std::printf("ui click next-turn\n");
                    if (const char* sfx = sfxForPress(UiPressSite::NextTurn))
                        if (audio) audio->play(sfx);
                    advanceOnce();
                } else if (screen == kScreenMap && inRect(kNextTurnCont, p)) {
                    // tHALT-1 (D37 item 2): NEXTTURNCONT TOGGLES the
                    // continuance latch — vendor ring-A case body 0x55fc0
                    // `NOT dword [EBP+0x24d9c]` VERBATIM (census: the ONLY
                    // toggle write; docs/re/_wip_tHALT1.md H4/L4). Press ON
                    // latches the frame pump; press again disarms. The
                    // tPF-1 "manual NEXT TURN cancels" leg is SUPERSEDED:
                    // no latch write exists anywhere in the code-7 (advance)
                    // path — the one-day button and the pump post the SAME
                    // ring-A command 7 (windows.txt NEXTTURN SENDMESSAGE 7,
                    // r1-savestate.md:115).
                    contMode = !contMode;
                    nextAuto = SDL_GetTicks();
                    std::printf("ui %s\n", contMode
                                     ? "click next-turn-cont (continuous advance)"
                                     : "cont advance cancelled");
                } else if (screen == kScreenMap && mapCtlFor(p)) {
                    // t416 DIAL LAW (D15 fix; cam3d.h citations): a dial
                    // press LATCHES continuous motion (vendor wnd+0xc0 bit
                    // pairs, handler chain 0x27da2..0x279eb) — click starts
                    // the spin, click again stops it, the opposite dial
                    // flips direction. The pump (vendor msg 0x3b @0x27a18;
                    // port SDL_GetTicks below) applies 2 DEG/tick about
                    // WORLD Y (spin pair) / WORLD X (tilt pair). Signs
                    // verbatim from the pump: ROTLEFT +2 / ROTRIGHT -2 /
                    // ROTUP -2 / ROTDOWN +2.
                    switch (*mapCtlFor(p)) {
                        case MapCtl::RotRight: cam.pressSpin(-1); break;
                        case MapCtl::RotLeft:  cam.pressSpin(+1); break;
                        case MapCtl::RotUp:    cam.pressTilt(-1); break;
                        case MapCtl::RotDown:  cam.pressTilt(+1); break;
                        case MapCtl::ZoomIn:   cam.pressZoom(+1); break;
                        case MapCtl::ZoomOut:  cam.pressZoom(-1); break;
                        case MapCtl::CenterHolo: cam.reset(); break;
                        case MapCtl::TogLanes: lanesOn = !lanesOn; break;
                        case MapCtl::TogEmpire:
                        case MapCtl::TogShips:
                        case MapCtl::TogColonies:
                            // t425 MSG MAP [verified, handler 0x26b34]:
                            // TOGEMPIRE(60)->toggle dword[win+0x58a];
                            // TOGSHIPS(58)->toggle dword[win+0xc8];
                            // TOGCOLONIES(61)->toggle dword[win+0xd0] AND
                            // dword[win+0xcc] (0x27b29/0x27d40/0x27cce
                            // sete/dec pairs). Init 0x2718c sets c8/cc/d0 =
                            // -1 (visible); 0x58a takes its default from
                            // BUTTONSTATE (windows.txt: EMPIRE 0, the other
                            // three 1). The port's overlay layers: SHIPS =
                            // the transit-fleet pips (campaign.fleet(), the
                            // port's entire ship state, campaign.h:284);
                            // COLONIES = star-owner tinting; EMPIRE = the
                            // lane web's owner colouring. Each toggle flips
                            // REAL state and repaints — no printed-only seam.
                            if (*mapCtlFor(p) == MapCtl::TogShips)
                                shipsOn = !shipsOn;
                            else if (*mapCtlFor(p) == MapCtl::TogColonies)
                                coloniesOn = !coloniesOn;
                            else
                                empireOn = !empireOn;
                            break;
                    }
                    std::printf("ui cam yaw %.2f pitch %.2f focal %.0f lanes %d ships %d colonies %d empire %d\n",
                                cam.yawLog(), cam.pitchLog(), cam.focal(),
                                lanesOn ? 1 : 0, shipsOn ? 1 : 0,
                                coloniesOn ? 1 : 0, empireOn ? 1 : 0);
                } else if (screen == kScreenMap && kRaceControlsFrame.x0 <= p.x &&
                           inRect(kRaceControlsFrame, p)) {
                    // t425 RACE FILTER LAW [verified]: RACECONTROLS sends
                    // msg 62 (windows.txt ln424); handler 0x27824 toggles
                    // byte[win+0xd8] bit dl, where dl is the RACE<N>CONTROL
                    // row's bit column (ln429-435: bits 1,2,4,8,16,32,64 ==
                    // 1<<slot). Consumer 0x27258..0x272ac skips every record
                    // of a race whose bit is clear. t425b S-f UPDATE: the
                    // vendor's per-race COLOUR is DATA-DRIVEN — the star
                    // paint site 0x29980 reads race-record byte +2 (row =
                    // 0x12e16 + 0x1ee*i, base VALIDATED by the +0 == i and
                    // diagonal-0 anchors, scripts/t425b_race_probe.py) and
                    // indexes a table with 0x10 + 4*byte; the byte census
                    // [0,1,6,2,1] is NON-INJECTIVE so byte+2 is NOT a colour
                    // permutation and the permutation stays UNRESOLVED
                    // (docs/re/_wip_t425.md F6, honest negative). The port's
                    // analog: slot i == owner index i (kOwnerRgb order), so a
                    // cleared slot hides that owner's star tint and fleet pips.
                    if (const auto slot = raceSlotFor(p)) {
                        raceVisibleMask ^= (1u << *slot);
                        std::printf("ui race filter slot %d mask 0x%02x\n",
                                    *slot + 1, raceVisibleMask);
                        std::fflush(stdout);
                    } else {
                        std::printf("ui click race-controls seam (slot %s)\n", "frame");
                    }
                } else if (screen == kScreenMap && inRect(kTurnCount, p)) {
                    // TURNCOUNT MOUSEFOCUS 0 (ln525): inert by the table.
                } else if (screen == kScreenMap && inRect(kCosmosWnd, p)) {
                    // COSMOSWnd's own STATE list excludes the opened screens,
                    // so map selection is inert inside a screen too.
                    // Right-click deselect (selfplay.md) will land HERE once
                    // selection widgets exist — no selection UI this row.
                    // t404 INPUT HYGIENE (D13): map clicks are SILENT. The
                    // laser01 here was an early placeholder that fired on
                    // EVERY click; MEASURED t437: the map surface is
                    // COSMOSWnd, whose runtime record carries +0x59 == -1
                    // (silent branch) in 20/20 saves, so a map click plays
                    // NOTHING; laser01 plays NOWHERE until combat UI exists
                    // (sfxForPress law, audio.md §6.9).
                    if (const char* sfx = sfxForPress(UiPressSite::MapClick))
                        if (audio) audio->play(sfx);
                    selected = hitStarCam(cam, camp.galaxy(), p);
                    std::printf("ui click map (%d,%d) -> %s\n", p.x, p.y,
                                selected >= 0 ? camp.galaxy().stars[selected].name.c_str()
                                              : "none");
                    // t631-SHIPORDER ORDER-ISSUE AFFORDANCE [LABELLED PORT
                    // CHOICE — the vendor's click road is UNRECOVERED: the
                    // BatModeWnd arming chain is unreachable by capture
                    // (ships.md S49 t323 activation-pinned, S51 t332 all legs
                    // zero, S53 t333 no global active-screen-state datum),
                    // and help.txt fleetwin 1657 documents the fleet ROW click
                    // as camera-only ("left-click on a ship's entry to go to
                    // its current location"). With a fleet row SELECTED, a
                    // map star click therefore ISSUES THE ORDER (campaign
                    // issueShipOrder — every semantic behind it is cited:
                    // leave-orbit 0x22127, one-hop re-issue 0x41adf..0x41b60,
                    // colonizer-gated claim 0x41cf9/0x41d64) INSTEAD of
                    // opening the system view; a REFUSED order (own star,
                    // unreachable, stale row) falls through to the t410 ENTRY
                    // LAW below, and with no selection that law is untouched.
                    // Silent like every map click (t404; COSMOSWnd
                    // SOUNDCHANNEL -1, t437).
                    bool orderIssued = false;
                    // tP10-SHIPORDER: the order subject may come from EITHER
                    // selection surface — the fleet-list row (fleetSel, the
                    // t631-SHIPORDER path) or the SYSTEM-FIELD ship selection
                    // (sysSelShip, set by the field click whose vendor chain is
                    // cited in docs/re/_wip_tP10SHIPORDER.md F1-F4: click the
                    // ship clip -> [win+0xaf] select 0x1b9f6..0x1ba39 -> click
                    // the destination -> publish 0x1baa7 -> command 0x11 ->
                    // executor 0x3ca60 burns order-kind 2 + target). The vendor
                    // keeps ONE selected object, so the field selection clears
                    // at the issue exactly like the row selection does
                    // (0x1bab3 `[win+0xaf] := -1`).
                    FleetRowKey subject{-1, -1};
                    if (selected >= 0 && fleetSel >= 0) {
                        const auto all = fleetRows(camp, ag::kPlayer);
                        if (fleetSel < int(all.size()))
                            subject = all[size_t(fleetSel)];
                        else
                            fleetSel = -1;  // stale row index (fleet changed)
                    } else if (selected >= 0 && sysSelShip >= 0) {
                        const auto all = fleetRows(camp, ag::kPlayer);
                        bool found = false;
                        for (const auto& k : all)
                            if (k.fleetIndex == sysSelShip) {
                                subject = k;
                                found = true;
                                break;
                            }
                        if (!found) sysSelShip = -1;  // stale (fleet changed)
                    }
                    if (selected >= 0 && (subject.fleetIndex >= 0 ||
                                          subject.orbitIndex >= 0)) {
                        const int idx = camp.issueShipOrder(
                            ag::kPlayer, subject.fleetIndex, subject.orbitIndex,
                            selected);
                        if (idx >= 0) {
                            orderIssued = true;
                            // The order rides the RECORD (the vendor's
                            // re-issue reads +0x5e, not the selection); BOTH
                            // selection surfaces clear at the issue (0x1bab3).
                            fleetSel = -1;
                            sysSelShip = -1;
                            std::printf("ui ship order row %d -> %s\n",
                                        subject.fleetIndex >= 0
                                            ? subject.fleetIndex
                                            : subject.orbitIndex,
                                        camp.galaxy().stars[selected].name.c_str());
                            std::fflush(stdout);
                        } else {
                            std::printf("ui ship order refused row %d -> %s\n",
                                        subject.fleetIndex >= 0
                                            ? subject.fleetIndex
                                            : subject.orbitIndex,
                                        camp.galaxy().stars[selected].name.c_str());
                            std::fflush(stdout);
                        }
                    }
                    if (selected >= 0 && !orderIssued) {
                        // t410 ENTRY LAW: the star click opens the System
                        // Display (state 16) — t338 MEASURED SET-STATE fn
                        // 0x56e10 edx=0x10 on exactly this click (the Icarus
                        // pip at (238,282)); planet.txt info00 names it route
                        // one to a planet. Silent like every map click (t404).
                        stack.push(kScreenSystemView);
                        screen = kScreenSystemView;
                        sysSelDot = -1;  // tSYSSCR-1: fresh entry, no dot
                                         // selected (two-click select law)
                        sysSelRow = -1;  // tSYS2-A: fresh entry, no row
                        sysSelShip = -1;  // tP10-SHIPORDER: fresh entry, no
                                          // field ship selected either
                        // tP10-REPEAT-PORT: the BatControlWnd CTOR arm
                        // 0x157fd wipes the repeat memory ([win+0xbf]:=0)
                        // on every window open — fresh system view, fresh
                        // memo (_wip_tP10PANECTRLS F15 item 2).
                        sysRepeatMemo = {};
                        // tP10-OTHERITEMS F8 ctor seed: mode 1 iff the
                        // viewer colonises the viewed star, else mode 4.
                        sysPaneMode =
                            camp.starOwner(selected) == ag::kPlayer ? 1 : 4;
                        sysGizFilter = 0;  // tP10-SHIPCMD-L2: pane state is
                        sysSelGizRow = -1; // per-entry (0x15852 filter-reset
                        sysArmedGiz = -1;  // arm runs on every pane entry)
                        sysPointMode = 0;  // tP10-SHIPCMD-L4: the mode word
                        sysPointValid = false;  // is per-entry too (0x15852
                                                // resets [win+0xb7] with it)
                        sysHover = SysHover{};  // tSYS2-HOVER-PORT: fresh
                                                // entry, nothing hovered
                        std::printf("ui system view %s (state 16)\n",
                                    camp.galaxy().stars[selected].name.c_str());
                    }
                } else if (screen == kScreenSystemView) {
                    // t410 state-16 CLICK CHAIN (ui/sysview.h): console
                    // buttons first (windows.txt file order), then the
                    // orbital dots (planet.txt info00/info05 + help batmode
                    // "view a selected planet by clicking it again").
                    // Everything else is inert + silent (MapClick law; t312
                    // measured vendor empty clicks do nothing here either).
                    const SysCtl ctl = sysCtlFor(p);
                    if (ctl != SysCtl::None) {
                        const SysCtlControl& cc =
                            kSysCtl[static_cast<int>(ctl)];
                        switch (ctl) {
                            case SysCtl::RotateLeft:
                            case SysCtl::RotateRight:
                            case SysCtl::ZoomIn:
                            case SysCtl::ZoomOut: {
                                // tSYS2-ROTATE HOLD LAW (BatModeWnd msg
                                // 50/51/54/55 handler 0x1b3ab, docs/re/
                                // _wip_tSYS2ROTATE.md F2/F3b): press sets the
                                // axis active+direction bits (same-direction
                                // press while active STOPS, opposite FLIPS);
                                // the interval-0 pump msg 58 (0x1b513) moves
                                // ONE STEP PER PASS while the bits are set,
                                // and the press arms a ONE-SHOT release msg
                                // 59 (0x1b4e6 -> queue 0x5669c) whose
                                // handler 0x1b578 CLEARS the axis pair when
                                // the button is no longer held. The port
                                // tracks the held axis (sysHoldBtn) so
                                // SDL_MOUSEBUTTONUP applies the release leg.
                                sysHold = sysHoldPress(sysHold,
                                                       kSysCtl[int(ctl)].sendMessage);
                                sysHoldBtn = (ctl == SysCtl::RotateLeft ||
                                              ctl == SysCtl::RotateRight)
                                                 ? kSysHoldRotMask
                                                 : kSysHoldZoomMask;
                                break;
                            }
                            case SysCtl::Recenter:
                                systemCam = SysFieldCam();
                                sysHold = 0; sysHoldBtn = 0;
                                break;
                            case SysCtl::TogGrid:     gridOn = !gridOn; break;
                            case SysCtl::TogElevation:
                                // tSYSSCR-1: TYPE 25 BUTTONSTATE 1 toggle
                                // (windows.txt) — the well swaps pal242->80
                                // with the state (t425c law, F9 fit 1.00);
                                // the camera-elevation EFFECT is tSYSSCR-2.
                                elevOn = !elevOn;
                                break;
                            case SysCtl::Abandon:
                                // REFUSED (header): msg 84 DESTROYS the planet
                                // (t369 live hazard). No sim mutation, ever.
                                std::printf("ui sysview abandon refused "
                                            "(no destruction model)\n");
                                break;
                            case SysCtl::W:
                            case SysCtl::S:
                            case SysCtl::Z:
                            case SysCtl::I: {
                                // tP10-SHIPCMD-L2 (D48 L2; docs/re/
                                // _wip_tP10SHIPL2_F2.md F2/F5): the four rail
                                // buttons ARE the ship-context pane's category
                                // tabs. fn 0x156d4 dispatch 0x156ec..0x15735:
                                // W 810=0x32A -> 0x16286 store [win+0xba]=0,
                                // S 811=0x32B -> 0x15926 store 1, I 812=0x32C
                                // -> 0x1594c store 4, Z 813=0x32D -> 0x15972
                                // store 5; each setter is `cmp [win+0xba],K;
                                // je skip; store; repaint 0x16754` (idempotent
                                // re-press = no-op). Vendor help texts name
                                // them Weapons / Shields / Additional
                                // (PASSIVE) Components / Special Components.
                                const int f = ascend::ui::sysGizFilterForCtl(
                                    cc.sendMessage);
                                if (f >= 0 && f != sysGizFilter) {
                                    sysGizFilter = f;
                                    // The vendor repaints the filtered list;
                                    // the selected-system store [win+0xb0/b1]
                                    // is NOT cleared by the tab setter
                                    // (0x15926/0x1594c/0x15972 touch only
                                    // +0xba), so sysSelGizRow (a GIZMO idx,
                                    // identity like the vendor's rowrec ptr)
                                    // survives a tab switch and only paints
                                    // the bar when present in the new list.
                                    std::printf("ui sysview gizmo filter %d\n",
                                                f);
                                }
                                break;
                            }
                            case SysCtl::MyItems:
                                // tP10-SHIPCMD-L2 EXIT (0x158c0, msg 804=
                                // 0x324): [win+0xb9] := 1 (object list) +
                                // repaint. The port's mode byte is derived
                                // from sysSelRow, so mode := 1 == drop the
                                // detail selection. 0x158c0 writes ONLY
                                // [win+0xb9] and repaints — it does NOT
                                // clear the selected object [win+0xaf], so
                                // the FIELD marker stays up (sysSelShip
                                // untouched); only the pane mode + gizmo
                                // selection drop.
                                sysPaneMode = 1;
                                sysSelRow = -1;
                                sysSelGizRow = -1;
                                sysArmedGiz = -1;
                                std::printf("ui sysview pane -> object list "
                                            "(My^Items 0x158c0)\n");
                                break;
                            case SysCtl::OtherItems: {
                                // tP10-OTHERITEMS (msg 805 = 0x325, arm
                                // 0x158f3; docs/re/_wip_tP10OTHERITEMS.md
                                // F1): byte-for-byte the My^Items shape
                                // with mode 4 — [win+0xb9] := 4, child
                                // enable redraw 0x16cf0 (mode-1/4 share the
                                // enable pattern, F2), generic repaint. The
                                // LIST difference lives in the painter
                                // fn 0x16754 jump-table slot 4 = 0x16c17,
                                // the owner-INVERTED two-loop list (F4/F9):
                                // foreign ships + every planet the viewer
                                // does not own, UNCOLONISED worlds included.
                                // Like My^Items it does NOT clear the
                                // selected object; only pane mode + gizmo
                                // selection drop.
                                sysPaneMode = 4;
                                sysSelRow = -1;
                                sysSelGizRow = -1;
                                sysArmedGiz = -1;
                                std::printf("ui sysview pane -> other-items "
                                            "list (Other^Items 0x158f3)\n");
                                break;
                            }
                            case SysCtl::Repeat: {
                                // tP10-REPEAT-PORT (D48; docs/re/
                                // _wip_tP10PANECTRLS.md F4/F15/F16/F17):
                                // the vendor arm 0x15a8f does NOT issue a
                                // new order — it REPLAYS THE LAST COMMITTED
                                // ONE (help.txt batrep: "If you have just
                                // ordered a ship to move to a location,
                                // pressing this button will cause it to
                                // continue its movement"). The memory is
                                // the [win+0xbf/c3/c4] trio, written ONLY
                                // by the 0x326 commit tail 0x15e08/0x15e0e/
                                // 0x15e1b (census F15.1) and wiped by the
                                // 0x322-handler head 0x15bb2 on every
                                // target-mode click/hover (F15.2) and by
                                // the ctor 0x157fd. Predicates (0x15a95..
                                // 0x15ac9: memo set; stored ship still
                                // kind 4; the ship's star == the VIEWED
                                // system — 0x15ac6 compares [ship+0x59]
                                // against [DS 0x43504] = the current-system
                                // star record per ships.md S297-A, NOT the
                                // actor) and the action dispatch (0x1632f:
                                // clear the order byte 0x1636a, then 5 =
                                // point / 4 = lane / 2 = engage-move / 3 =
                                // stop) live in Campaign::repeatLastOrder,
                                // cited there. THE TAIL 0x15e7c drops the
                                // pane to the object list ([win+0xb9]:=1)
                                // and clears the rail store ([win+0xb1]:=0
                                // at 0x15e9b; [win+0xb0] was zeroed by the
                                // arm itself at 0x15ad6) — the port's
                                // analogs sysSelRow/sysSelGizRow/
                                // sysArmedGiz. THE MEMO STANDS (the arm
                                // never clears it; the 0x15e08 self-refill
                                // re-stores the same values), so repeated
                                // presses keep replaying.
                                const int rr = camp.repeatLastOrder(
                                    ag::kPlayer, sysRepeatMemo, selected);
                                if (rr == 0) {
                                    sysSelRow = -1;    // 0x15e7e b9:=1
                                    sysSelGizRow = -1; // 0x15e9b b1:=0
                                    sysArmedGiz = -1;  // same store
                                    std::printf("ui sysview repeat %d: "
                                                "ship %d replayed (memo "
                                                "action %d, 0x15a8f)\n",
                                                cc.sendMessage,
                                                sysRepeatMemo.ship,
                                                sysRepeatMemo.action);
                                } else {
                                    // Predicate reject (0x15aa2 memo empty,
                                    // 0x15ab0 not kind 4, 0x15ac6 wrong
                                    // system): NOTHING mutates.
                                    std::printf("ui sysview repeat %d: no "
                                                "replayable last order "
                                                "(0x15aa2/0x15ab0/0x15ac9)\n",
                                                cc.sendMessage);
                                }
                                std::fflush(stdout);
                                break;
                            }
                            default:
                                std::printf("ui sysview seam %s (msg %d: no "
                                            "per-ship order model, t256c)\n",
                                            cc.name, cc.sendMessage);
                                break;
                        }
                        // t631-SYSZOOM: log the VENDOR zoom scalar
                        // ([win+0x4f16] analogue = 7051.6289/zs), not the old
                        // 722*zs magnification proxy — the clamp band is
                        // 726.295..7300.081 in these units (F2 of _wip_tSYSARTFLICKER).
                        std::printf("ui sysview cam yaw %.2f pitch %.2f focal %.0f grid %d\n",
                                    systemCam.yaw, 30.0,
                                    ascend::ui::sysZoomScalar(systemCam.zs),
                                    gridOn ? 1 : 0);
                        std::fflush(stdout);
                    } else if (const int row = sysRowHit(p); row >= 0) {
                      if (sysSelRow >= 0 && sysSelShip >= 0) {
                        // tP10-SHIPCMD-L2 (D48 L2; docs/re/
                        // _wip_tP10SHIPL2_F2.md F4): in SHIP-CONTEXT mode
                        // ([win+0xb9]==2) a BatListWnd row click runs the
                        // mode-2 ARM 0x15fed, NOT the object-list arm:
                        // 0x15fff validity (row beyond the filtered list ->
                        // ret -1, nothing happens), 0x16014 resolve the gizmo
                        // slot, then by the design flag word
                        //   0x1603e PASSIVE (0x80)    -> ret -1 (row NOT
                        //                             selectable)
                        //   0x16058 TOGGLEABLE (0x20) -> 0x49e78 toggle +
                        //                             repaint relay
                        //   else -> selected-system store [win+0xb0/b1], and
                        //         when NOTARGET (0x40) is CLEAR the
                        //         0x16094..0x1611b leg ARMS the ship's
                        //         target-request block ([ship+0x62]=1 kind 5)
                        //         = the L6 attack-order precondition.
                        const auto& sh = camp.fleet()[size_t(sysSelShip)];
                        int catOf[76], flgOf[76];
                        for (int gi = 0; gi < 76; gi++) {
                            const auto* gz = camp.gizmoAt(gi);
                            catOf[gi] = gz ? int(gz->cat) : 0;
                            flgOf[gi] = gz ? gz->flags : 0;
                        }
                        const auto grows = ascend::ui::sysShipPaneRows(
                            sh.designSlots,
                            static_cast<ascend::ui::SysGizFilter>(sysGizFilter),
                            catOf, flgOf);
                        if (row < int(grows.size())) {
                            const int g = grows[size_t(row)];
                            const auto* gz = camp.gizmoAt(g);
                            const auto kind =
                                ascend::ui::sysShipRowClickOf(gz ? gz->flags
                                                                 : 0x80);
                            // The list's own selection mark (0x3326a) rides
                            // the click — the 0x96 bar paints on it (painter
                            // 0x15250: ecx!=0 && mode==0).
                            sysSelGizRow = g;
                            sysArmedGiz = kind == ascend::ui::SysShipRowClick::
                                                    kSelectArmed
                                              ? g
                                              : -1;
                            std::printf("ui sysview gizmo row %d -> giz %d %s%s\n",
                                        row, g, gz ? gz->name.c_str() : "?",
                                        kind == ascend::ui::SysShipRowClick::
                                                    kToggle
                                            ? " (TOGGLEABLE: vendor 0x49e78 "
                                              "toggles the slot's active "
                                              "word; no per-slot active state "
                                              "in the port — OQ-019 owns it, "
                                              "seam)"
                                            : "");
                        }
                        std::fflush(stdout);
                      } else {
                        // tSYS2-A (D43 item 2) ROW CLICK SELECTS. Measured on
                        // the t9G-CRELL + t9E-VEGA witness pairs (docs/re/
                        // _wip_tSYS2A.md F4b): the click selects the row's
                        // object (vendor fn 0x16741 mode-2 arm; live chain
                        // fn_entry ebx=0x80000001 THEN mode_setter 0x16c0d),
                        // MARKS the body in the field (25x24 white hollow box,
                        // sysSelBox law) and repaints the panel into object-
                        // DETAIL mode (header object art + list -> build
                        // slots). The detail-mode repaint is a NAMED SEAM
                        // pending its own measurement (header art rect law);
                        // what IS ported here: the selection state + the
                        // measured field marker. A SHIP row selects too; its
                        // field marker rides sysSelShip (tP10-SHIPORDER, the
                        // kind-agnostic highlight 0x1d662).
                        const auto rows =
                            sysPaneMode == 4
                                ? ascend::ui::systemRowListOther(camp,
                                                                 selected,
                                                                 ag::kPlayer)
                                : systemRowList(camp, selected);
                        if (row < int(rows.size())) {
                            sysSelRow = row;
                            // tP10-SHIPORDER: one selected object (0x1bdb4).
                            sysSelShip = rows[size_t(row)].ship
                                             ? rows[size_t(row)].shipFleetIndex
                                             : -1;
                            sysSelDot = rows[size_t(row)].ship
                                            ? -1
                                            : rows[size_t(row)].planetIndex;
                            // tP10-SHIPCMD-L2: entering the SHIP-CONTEXT pane
                            // (0x15f35 mode := 2, 0x15f67 [win+0xac] = the row
                            // record) starts with NO gizmo row marked; the
                            // list rebuild (0x16754) drops the old selection.
                            sysSelGizRow = -1;
                            sysArmedGiz = -1;
                            std::printf("ui sysview row %d select %s%s\n", row,
                                        rows[size_t(row)].ship ? "ship"
                                                               : "planet",
                                        sysSelDot >= 0 ? " (marker)" : "");
                            std::fflush(stdout);
                        }
                      }
                    } else if (inRect(kBatModeWnd, p)) {
                        const auto dots = systemOrbits(camp, selected,
                                                       systemCam);
                        const int hit = hitOrbitDot(dots, p);
                        // tP10-SHIPCMD F2/F4 (docs/re/_wip_tP10SHIPCMD.md):
                        // hitOrbitDot returns the PLANET INDEX, while `dots`
                        // is sorted DESCENDING by depth (tP9SYSDEPTH-1), so
                        // the two are DIFFERENT orderings — the pre-fix code
                        // indexed dots[hit] as if they matched, which read
                        // some OTHER planet's position/colonised flag whenever
                        // the sort moved the hit dot. Resolve the vector index
                        // through planetIndex (sysSelDot itself stays a
                        // PLANET INDEX — the paint leg compares
                        // d.planetIndex == sysSelDot at the marker arm).
                        int dotIdx = sysDotVectorIndex(dots, hit);
                        // tP10-SHIPORDER (docs/re/_wip_tP10SHIPORDER.md
                        // F1/F2/F3): the vendor's field click resolves to a
                        // CLIP (0x1b070 bounds gate -> 0x1b91c dispatcher ->
                        // 0x1b9f6 kind test) and the SHIP clips (kind 2, one
                        // per kind-4 ship, 0x1d6bb/0x1d6e6) live in the SAME
                        // clip array as the planet clips (kind 1, 0x1d4c9) —
                        // so a field click can select a SHIP, and the
                        // highlight law 0x1d662 marks whichever clip's record
                        // is the selected object.
                        const auto shipObjs =
                            systemShipObjects(camp, selected, systemCam);
                        const int shipHit = sysShipHit(shipObjs, p);
                        // THE TIE-BREAK IS DEPTH, NOT SCREEN DISTANCE
                        // (tP10-SHIPCMD F4). The vendor hit-tests ONE
                        // depth-sorted display list BACKWARD (0x1d7dc sorts
                        // list OBJ at 0x1a39c with comparator 0x1a364 =
                        // DESCENDING by float [item+0x2f]; 0x1a3b8 walks it
                        // backward at 0x1a3da `dec edi`), so the winner of two
                        // overlapping items is the NEAREST-BY-DEPTH one — the
                        // same law sysHoverHit already implements for
                        // planets/sun/lanes (sysview.cpp:344-349). The port
                        // previously compared SCREEN DISTANCE with `<=`, so a
                        // dot and a ship at the same pixel always resolved to
                        // the DOT, and the arm it resolved into CLEARS the
                        // ship selection — the mechanism behind the D48
                        // witness "I am still unable to select a ship in the
                        // system view" once F2 stacked every dot on the sun's
                        // point. Depth is smaller-nearer: systemOrbits sorts
                        // DESCENDING and the painter walks forward = farthest
                        // first, so the backward hit-walk wants the MINIMUM
                        // depth. Ties (a ship parked exactly at a planet's
                        // depth, e.g. both at the star origin) go to the SHIP:
                        // the vendor's clip-array ORDER for equal depth is
                        // TRIGGER: UNKNOWN (t296 S6 — the clip hit-slot
                        // geometry was never traced), and D48 L1 makes the
                        // ship the required winner of an ambiguous click on
                        // itself. NAMED CHOICE, not a measured vendor law.
                        const bool dotNearer = sysFieldPickPrefersDot(
                            hit >= 0,
                            dotIdx >= 0 ? dots[size_t(dotIdx)].depth : 0.0,
                            shipHit >= 0,
                            shipHit >= 0
                                ? shipObjs[size_t(shipHit)].depth
                                : 0.0);
                        // The lane hover, hoisted above the click chain so
                        // the L6 target arm and the L3 lane-order arm share
                        // ONE hit computation (drawn-shape-is-hit-shape law
                        // 0x1a44c..0x1a4e3, lane sprite bbox when lanes.shp
                        // is loaded; planets > sun > lanes precedence).
                        const auto lanes = systemLaneDrops(
                            camp, selected, systemCam);
                        SysHoverArt laneArt;
                        if (lanesLib.count() > kLaneShapeRecord) {
                            const auto& lr =
                                lanesLib.record(kLaneShapeRecord);
                            laneArt = SysHoverArt{
                                int(lr.left), int(lr.top), int(lr.width),
                                int(lr.height)};
                        }
                        const double laneScale =
                            sysFieldSpriteScale(systemCam.zs);
                        const Pt sunPt = fieldProject(
                            systemCam, 0.0, 0.0,
                            sysSunHeightCells(systemCam.zs));
                        // The SUN's hit shape is passed too so the hit
                        // priority is the hover's exactly (planets > sun >
                        // lanes, the reverse-paint law): a lane drop that
                        // crosses the sun sprite must not silently win
                        // over, or steal from, the sun.
                        SysHoverArt sunArt;
                        const int sunRecHit = statusSunSelector(
                            camp.galaxy().stars[size_t(selected)].type);
                        if (sunRecHit >= 0 &&
                            sunRecHit < int(kLibs[7].count())) {
                            const auto& sr = kLibs[7].record(sunRecHit);
                            sunArt = SysHoverArt{int(sr.left), int(sr.top),
                                                 int(sr.width),
                                                 int(sr.height)};
                        }
                        const SysHover hh =
                            sysHoverHit(dots, {}, 0.0, sunPt, lanes, p,
                                        laneArt, laneScale, sunArt,
                                        laneScale);
                        // tP10-SHIPCMD-L6 TARGET MODE (docs/re/
                        // _wip_tP10SHIPL6.md F1/F2/F3/F7/F10). A TARGETABLE
                        // gizmo-row click arms the map into mode 1 (rail
                        // 0x16076 stores the row, 0x16147 relays msg 0x51,
                        // the map arm 0x1b7dd sets [win+0xb7]=1). While
                        // armed, the dispatcher's MODE-1 ARM 0x1b953 runs
                        // BEFORE the select arm 0x1b9ee and maps the clicked
                        // clip kind to an action (0x1b96a..0x1b984: SHIP
                        // clip -> 3, PLANET clip -> 2, LANE clip -> 4),
                        // posting msg 0x322; the rail consumer 0x15baa
                        // writes the request block 0x15c63 and the kick
                        // 0x49f28 -> 0x4a360 answers ACCEPT/REFUSE (tested
                        // at 0x15cd0). ACCEPTANCE (0x1b9ab == -1): the map
                        // LEAVES mode 1 (0x1b9b4) and posts the 0x326
                        // commit; the commit arm 0x1632f clears the ship's
                        // MOVEMENT order ([ship+0x5d]:=0 at 0x1636a — F11:
                        // firing CANCELS a pending move) and 0x15e7e drops
                        // the rail pane to the object list + clears the
                        // selected-system store (F10) while KEEPING the
                        // selected object ([win+0xaf] untouched). REFUSAL
                        // keeps the crosshair ARMED (F2 — click another
                        // target without re-clicking the system row). An
                        // EMPTY click in mode 1 does NOTHING: 0x1b0bd skips
                        // the dispatcher when no clip is hovered and the
                        // 0x1b160 tail `test ah,ah; jne ret` returns
                        // WITHOUT clearing the mode.
                        if (sysArmedGiz >= 0) {
                            const int attacker = sysSelShip;
                            if (attacker < 0) {
                                // 0x15bb8 `cmp bh,3` — the consumer drops
                                // the request unless a SHIP is selected in
                                // the rail. Unreachable through the UI (the
                                // row click needs the ship pane open, and
                                // every deselect path below disarms); the
                                // guard keeps the invariant honest.
                                std::printf("ui sysview target: no ship "
                                            "selected, request dropped "
                                            "(0x15bb8)\n");
                            } else if (!dotNearer && shipHit >= 0) {
                                // Kind-2 clip -> action 3 -> the ship-target
                                // validator 0x4b8e4 (Campaign::requestAttack
                                // carries the cited predicate chain).
                                const int tgt =
                                    shipObjs[size_t(shipHit)].fleetIndex;
                                if (camp.requestAttack(ag::kPlayer, attacker,
                                                       sysArmedGiz, tgt)) {
                                    std::printf(
                                        "ui sysview attack: ship %d fires "
                                        "giz %d at ship %d (request block "
                                        "0x15c63 accepted by 0x4b8e4; NO "
                                        "movement order — 0x15e23 skips it "
                                        "while a system row is selected)\n",
                                        attacker, sysArmedGiz, tgt);
                                    sysArmedGiz = -1;   // 0x1b9b4 mode := 0
                                    sysPointMode = 0;   // same mode byte
                                    sysPointValid = false;
                                    sysSelGizRow = -1;  // 0x15e91 clears
                                                        // [win+0xb1]
                                    sysSelRow = -1;     // 0x15e7e pane ->
                                                        // object list
                                    // [win+0xaf] (the selected OBJECT) is
                                    // NOT touched at 0x15e7e..0x15e9b — the
                                    // ship stays selected after the commit.
                                } else {
                                    // REFUSED: the crosshair stays armed
                                    // (the 0x1b9ab non-accept path).
                                    std::printf(
                                        "ui sysview attack refused: ship %d "
                                        "giz %d -> ship %d (0x4b8e4: both "
                                        "kind-4 + same star + TARGETSHIP "
                                        "flag + range; crosshair stays "
                                        "armed)\n",
                                        attacker, sysArmedGiz, tgt);
                                }
                            } else if (dotIdx >= 0) {
                                // Kind-1 clip -> action 2 -> validator
                                // 0x4c794 (PORTED tP10-SHIPL6-TARGETS:
                                // afford seam + max-range dist <= range<<5
                                // (range 0 unlimited) + TARGETORBIT|
                                // TARGETSURFACE flag gate; docs/re/
                                // _wip_tP10SHIPL6TARGETS.md F10/F16). The
                                // planet is in the VIEWED system and the
                                // attacker is a ship listed in it, so the
                                // system-local frames agree (named seam in
                                // Campaign::requestAttackPlanet).
                                if (camp.requestAttackPlanet(
                                        ag::kPlayer, attacker, sysArmedGiz,
                                        selected, dots[size_t(dotIdx)].planetIndex)) {
                                    std::printf(
                                        "ui sysview attack: ship %d fires "
                                        "giz %d at planet %d (0x4c794 accept; "
                                        "movement order cancelled 0x1636a)\n",
                                        attacker, sysArmedGiz,
                                        dots[size_t(dotIdx)].planetIndex);
                                    sysArmedGiz = -1;   // 0x1b9b4 mode := 0
                                    sysPointMode = 0;
                                    sysPointValid = false;
                                    sysSelGizRow = -1;  // 0x15e91
                                    sysSelRow = -1;     // 0x15e7e pane
                                } else {
                                    std::printf(
                                        "ui sysview attack refused: ship %d "
                                        "giz %d -> planet %d (0x4c794: "
                                        "orbit/surface flag + range; "
                                        "crosshair stays armed)\n",
                                        attacker, sysArmedGiz,
                                        dots[size_t(dotIdx)].planetIndex);
                                }
                            } else if (hh.kind == SysHoverKind::Lane) {
                                // Kind-3 clip -> action 4 -> validator
                                // 0x4ca50 (PORTED tP10-SHIPL6-TARGETS:
                                // TARGETLANE flag gate + max-range against
                                // the lane MOUTH stub unit(A-B)*(25/22*d +
                                // 2000), the end chosen by 0x4cad1; docs/re/
                                // _wip_tP10SHIPL6TARGETS.md F11/F16/F17).
                                // NOT the L3 move arm — the mode-1 arm runs
                                // BEFORE the move chain (0x1b953 before
                                // 0x1b9ee).
                                if (camp.requestAttackLane(
                                        ag::kPlayer, attacker, sysArmedGiz,
                                        hh.index)) {
                                    std::printf(
                                        "ui sysview attack: ship %d fires "
                                        "giz %d at lane %d (0x4ca50 accept; "
                                        "movement order cancelled 0x1636a)\n",
                                        attacker, sysArmedGiz, hh.index);
                                    sysArmedGiz = -1;   // 0x1b9b4 mode := 0
                                    sysPointMode = 0;
                                    sysPointValid = false;
                                    sysSelGizRow = -1;  // 0x15e91
                                    sysSelRow = -1;     // 0x15e7e pane
                                } else {
                                    std::printf(
                                        "ui sysview attack refused: ship %d "
                                        "giz %d -> lane %d (0x4ca50: "
                                        "TARGETLANE flag + mouth range; "
                                        "crosshair stays armed)\n",
                                        attacker, sysArmedGiz, hh.index);
                                }
                            } else {
                                std::printf("ui sysview target mode: empty "
                                            "click, crosshair stays armed "
                                            "(0x1b160)\n");
                            }
                            std::fflush(stdout);
                        } else if (!dotNearer && shipHit >= 0) {
                            // THE SHIP ARM (0x1b9f6..0x1ba39): select iff the
                            // record is MINE and kind-4; the vendor's third
                            // gate MOVES>0 ([ship+0x88]) has NO port field
                            // (named seam F5.3). The vendor keeps ONE selected
                            // object ([win+0xaf], three-tier lookup 0x1bdb4),
                            // so selecting a ship CLEARS the dot selection.
                            const int fi = shipObjs[size_t(shipHit)].fleetIndex;
                            const auto* sh = camp.fleetRowAt(fi, -1);
                            if (sh && sysShipSelectable(*sh, ag::kPlayer)) {
                                sysSelShip = fi;
                                sysSelDot = -1;
                                sysSelRow = -1;
                                // THE SHIP-SELECT MODE (0x1ba39: the select
                                // arm sets [win+0xb7] := 2 — mode 2 is the
                                // L4 arm precondition; tP10SHIPL4 F1).
                                sysPointMode = 2;
                                sysPointValid = false;
                                std::printf("ui system select ship %d\n", fi);
                            } else {
                                // 0x1b9fb: a non-selectable clip leaves the
                                // mode alone; the no-clip arm 0x1b93d clears.
                                sysSelShip = -1;
                                std::printf("ui system ship click %d not "
                                            "selectable (0x1b9f6 gate)\n", fi);
                            }
                            std::fflush(stdout);
                        } else if (dotIdx >= 0 &&
                                   dots[size_t(dotIdx)].colonised &&
                                   hit == sysSelDot) {
                            // tSYSSCR-1 TWO-CLICK SELECT [verified text law,
                            // planet.txt info01 + help batmode p2 verbatim]:
                            // the FIRST click SELECTS, the click AGAIN opens
                            // the planet screen. The port opens COLONISED
                            // dots only (one PlanetState per star, t406); an
                            // uncolonised dot selects but never opens (port
                            // data-model seam).
                            // tP10-SHIPCMD F4: the colonised flag is read off
                            // dots[dotIdx] (the VECTOR index) while the planet
                            // name is read off stars[hit] (the PLANET INDEX
                            // hitOrbitDot returns) — the two orderings differ
                            // once the depth sort moves the dots, and the
                            // pre-fix code used `hit` for both, so a
                            // second-click-to-open tested some OTHER planet's
                            // colonised flag.
                            const auto& s = camp.galaxy().stars[selected];
                            planetStar = selected;
                            planetName = hit < int(s.planets.size())
                                             ? s.planets[size_t(hit)].name
                                             : s.name;
                            projectOpen = false;
                            planetCell = -1;  // t418b: fresh tile selection
                            planetPick = -1;  // tPL-B1b: fresh pick
                            planetPopup.clear();  // tPL-B2: fresh popup
                            planetPopupOpen = false;  // tPF-2
                            stack.push(kScreenPlanet);
                            screen = kScreenPlanet;
                            std::printf("ui system planet %s -> planet view "
                                        "(state 17)\n", planetName.c_str());
                            std::fflush(stdout);
                        } else if (hit >= 0) {
                            // FIRST click SELECTS (tSYSSCR-1 two-click law).
                            // A bare body selects but can never open: the
                            // port models ONE PlanetState per star (t406) —
                            // opening state 17 there would show data that
                            // does not exist (port data-model seam).
                            sysSelDot = hit;
                            sysSelShip = -1;  // one selected object (0x1bdb4)
                            std::printf("ui system select dot %d%s\n", hit,
                                        dotIdx >= 0 &&
                                                dots[size_t(dotIdx)].colonised
                                            ? "" : " (bare body)");
                            std::fflush(stdout);
                        } else if (sysSelShip >= 0 || fleetSel >= 0) {
                            // D48 L3 (docs/re/_wip_tP10SHIPCMD.md F6): with
                            // a ship selected, a click on a STAR-LANE drop
                            // issues a MOVE ORDER to the lane's far endpoint.
                            // LABELLED PORT CHOICE at the TRIGGER, same
                            // precedence as the map-screen order leg above
                            // (t631-SHIPORDER): the vendor's BatModeWnd
                            // arming chain is unreachable by capture (ships.md
                            // S49 t323 activation-pinned, S51 t332), so the
                            // TRIGGER is UNKNOWN and the USER LAW governs;
                            // every PREDICATE/RESOLVER behind the call is
                            // cited in Campaign::issueShipOrder (one-hop march
                            // 0x41adf..0x41b60, cancel-at-destination 0x41a0b,
                            // leave-orbit 0x22127). THE LANE IS THE ORDER
                            // OBJECT: LaneDrop::farStar is the endpoint the
                            // hover text names (law 0x1dd66..0x1dd84), and
                            // the order target [rec+0x5e] is a STAR index —
                            // so a lane click orders the one hop the player
                            // pointed at. The hit test is the hover's own
                            // (sysHoverHit, drawn-shape-is-hit-shape law
                            // 0x1a44c..0x1a4e3, lane sprite bbox when
                            // lanes.shp is loaded), so the clickable lane IS
                            // the drawn lane. A REFUSED order (no path,
                            // already there) falls through to the deselect
                            // arm below, like the map leg falls through to
                            // its entry law. THE HOVER IS THE HOISTED `hh`
                            // computed above (one hit computation shared with
                            // the L6 target arm; drawn-shape-is-hit-shape law
                            // 0x1a44c..0x1a4e3, lane sprite bbox when
                            // lanes.shp is loaded, planets > sun > lanes).
                            FleetRowKey subject{-1, -1};
                            if (sysSelShip >= 0) {
                                for (const auto& k :
                                     fleetRows(camp, ag::kPlayer))
                                    if (k.fleetIndex == sysSelShip) {
                                        subject = k;
                                        break;
                                    }
                            } else {
                                const auto all =
                                    fleetRows(camp, ag::kPlayer);
                                if (fleetSel < int(all.size()))
                                    subject = all[size_t(fleetSel)];
                            }
                            if (hh.kind == SysHoverKind::Lane &&
                                hh.farStar >= 0 &&
                                (subject.fleetIndex >= 0 ||
                                 subject.orbitIndex >= 0)) {
                                const int idx = camp.issueShipOrder(
                                    ag::kPlayer, subject.fleetIndex,
                                    subject.orbitIndex, hh.farStar);
                                if (idx >= 0) {
                                    // The order rides the record, not the
                                    // selection (0x1bab3 clears on issue).
                                    sysSelShip = -1;
                                    sysSelDot = -1;
                                    sysSelRow = -1;
                                    fleetSel = -1;
                                    std::printf(
                                        "ui sysview lane order ship %d -> "
                                        "%s\n",
                                        subject.fleetIndex >= 0
                                            ? subject.fleetIndex
                                            : subject.orbitIndex,
                                        camp.galaxy()
                                            .stars[size_t(hh.farStar)]
                                            .name
                                            .c_str());
                                    std::fflush(stdout);
                                } else {
                                    std::printf(
                                        "ui sysview lane order refused -> "
                                        "%s\n",
                                        camp.galaxy()
                                            .stars[size_t(hh.farStar)]
                                            .name
                                            .c_str());
                                    std::fflush(stdout);
                                    sysSelShip = -1;
                                    sysPointMode = 0;  // selection gone ->
                                    sysPointValid = false;  // mode 2/3 dead
                                    }
                            } else if (hh.kind == SysHoverKind::None &&
                                       sysSelShip >= 0 &&
                                       sysPointMode == 3) {
                            // tP10-SHIPCMD-L4 SECOND EMPTY CLICK = COMMIT
                            // (msg-4 mode-3 arm 0x1b11d: posts msg 0x326
                            // action 5 with the pending point block
                            // [win+0x1d0a] and clears the mode 0x1b138 —
                            // the SELECTION SURVIVES the commit (contrast
                            // the lane-order arm 0x1bab3 which clears
                            // [win+0xaf]). Consumer 0x1638f: [ship+0x5d]:=7,
                            // [ship+0x5e]:=0, triple -> [ship+0x6a/6e/72].
                            // docs/re/_wip_tP10SHIPL4.md F1/F5b/F7.
                            const int idx = camp.issueShipPointOrder(
                                ag::kPlayer, sysSelShip,
                                float(sysPointCursor.x),
                                float(sysPointCursor.y),
                                float(sysPointCursor.z));
                            sysPointMode = 0;  // 0x1b138 mode := 0
                            sysPointValid = false;
                            if (idx >= 0) {
                                // tP10-REPEAT-PORT THE MEMO REFILL (the
                                // 0x15e08/0x15e0e/0x15e1b commit-tail
                                // store, gated 0x15dfb `test [ship+0x84],8`
                                // — the kick's bookkeeping-refusal flag,
                                // producer undecoded, named seam: the port
                                // refills on every ACCEPT). THE POINT-ORDER
                                // COMMIT IS THE PORT'S ONLY dh==0 COMMIT
                                // (F17): the weapon-commit arms take the
                                // 0x15e23 skip (rail system row selected)
                                // and never reach the tail, so action 5 is
                                // the only value the vendor's own write
                                // path ever parks in the memo — help.txt
                                // batrep corroborates ("continue its
                                // MOVEMENT"). The vendor stores a POINTER
                                // to the point block (re-read at replay
                                // 0x16397); the block is frozen once the
                                // commit clears the map mode (the hover arm
                                // 0x1b29f only updates it in modes 2/3),
                                // so storing the VALUE is equivalent.
                                sysRepeatMemo = {};
                                sysRepeatMemo.ship = idx;
                                sysRepeatMemo.stamp =
                                    camp.fleet()[size_t(idx)].birthTurn;
                                sysRepeatMemo.action = 5;
                                sysRepeatMemo.px = float(sysPointCursor.x);
                                sysRepeatMemo.py = float(sysPointCursor.y);
                                sysRepeatMemo.pz = float(sysPointCursor.z);
                                std::printf(
                                    "ui sysview point order ship %d -> "
                                    "(%.0f,%.0f,%.0f)\n",
                                    sysSelShip, sysPointCursor.x,
                                    sysPointCursor.y, sysPointCursor.z);
                                std::fflush(stdout);
                            } else {
                                // Refused (foreign/absent record — the
                                // state-7 gates 0x41c56/0x41c78): the mode
                                // still cleared (0x1b138 precedes the post).
                                std::printf("ui sysview point order refused "
                                            "ship %d\n",
                                            sysSelShip);
                                std::fflush(stdout);
                            }
                        } else if (hh.kind == SysHoverKind::None &&
                                   sysSelShip >= 0 && sysPointMode == 2 &&
                                   sysPointValid) {
                            // tP10-SHIPCMD-L4 FIRST EMPTY CLICK = ARM THE
                            // Z-DRAG (msg-4 mode-2 arm 0x1b0d6: the
                            // [win+0xbc] ghost-projected gate 0x1b0e3 — the
                            // hover must have painted at least once, the
                            // port's sysPointValid — then 0x1b103 mode := 3
                            // and 0x1bd80 recomputes the Y slot from the
                            // CLICK ROW; x/z stay the hover projection).
                            // No anchor field is needed: mode 3 updates
                            // ONLY cursor.y (0x1bd80 writes the y slot), so
                            // cursor.x/z remain the first-click anchor.
                            sysPointCursor.y = sysPointHeightWorldYw(
                                systemCam, double(p.y));
                            sysPointMode = 3;
                            std::printf("ui sysview point arm ship %d "
                                        "(%.0f,%.0f,%.0f)\n",
                                        sysSelShip, sysPointCursor.x,
                                        sysPointCursor.y, sysPointCursor.z);
                            std::fflush(stdout);
                        } else {
                            // tP10-SHIPORDER: a field click that resolves to
                            // NO clip deselects (0x1b93d test ecx -> 0x1ca38
                            // the deselect helper; the same helper the
                            // no-modifier selected-object click calls). The
                            // mode drops with the selection (0x1ba5e).
                            sysSelShip = -1;
                            sysPointMode = 0;
                            sysPointValid = false;
                            }
                        } else {
                            // tP10-SHIPORDER: a field click that resolves to
                            // NO clip deselects (0x1b93d test ecx -> 0x1ca38
                            // the deselect helper; the same helper the
                            // no-modifier selected-object click calls). The
                            // mode drops with the selection (0x1ba5e).
                            sysSelShip = -1;
                            sysPointMode = 0;
                            sysPointValid = false;
                        }
                    }
                }
                }  // t409 end: !abilityOpen left-click chain
            } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_RIGHT &&
                       screen == kScreenSystemView) {
                const Pt p{ev.button.x, ev.button.y};
                // tP10-SHIPCMD-L5 RIGHT-CLICK CANCEL (docs/re/
                // _wip_tP10SHIPL4.md F10, the msg-5 arm 0x1b89f -> 0x1b19a):
                // bounds-checked hit-test 0x1bdb4, THEN
                //   [win+0xaf] != 0 (a clip hovered) -> dispatcher ecx=0 ->
                //   0x1b93d test ecx -> 0x1ca38 THE DESELECT HELPER: right-
                //   click over ANY hovered clip DESELECTS it;
                //   else an armed state pending -> 0x1b20f [win+0xb7] := 0:
                //   the z-drag ARM (mode 3) is CANCELLED.
                // D48 L5's question ("cancels the order, or de-selects?")
                // resolves statically to BOTH, context-split by what is
                // under the cursor. An ALREADY-ISSUED point order is NOT
                // cancelled — the msg-5 arm touches only window state, never
                // the ship record (F10). The hit test reuses the hover state
                // the msg-8 arm recomputes on every motion (the vendor
                // re-hit-tests at 0x1b19a; the port's hover is fresh per
                // motion — labelled equivalence, D46 TRIGGER measured).
                if (inRect(kBatModeWnd, p)) {
                    const bool hovered =
                        sysSelShip >= 0 || sysSelDot >= 0 ||
                        sysHover.kind != SysHoverKind::None;
                    if (hovered) {
                        sysSelShip = -1;  // 0x1ca38 deselect helper
                        sysSelDot = -1;
                        sysSelRow = -1;
                        sysPointMode = 0;
                        sysPointValid = false;
                        std::printf("ui sysview right-click deselect\n");
                        std::fflush(stdout);
                    } else if (sysPointMode == 3) {
                        sysPointMode = 0;  // 0x1b20f mode := 0
                        sysPointValid = false;
                        std::printf("ui sysview point-order arm cancelled\n");
                        std::fflush(stdout);
                    }
                }
            } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_RIGHT &&
                       screen == kScreenShipDesign) {
                // tSHIPYARD-3 RIGHT-CLICK REMOVE (msg 5 arm 0x4e485 ->
                // 0x496e4): same gates as place minus the gizmo requirement —
                // the REMOVE reads only the cached cell ds:0x6974 (the msg-8
                // hover pick; the click itself does NOT re-pick); it clears
                // the slot to 0xff and decrements filled iff non-empty
                // (campaign removeDesignGizmo). Silent on an empty cell, like
                // the vendor's no-op return.
                const int cell = designHoverCell;
                const int idx = designOrbiterIdx();
                if (cell >= 0 && idx >= 0 &&
                    camp.removeDesignGizmo(size_t(idx), cell)) {
                    std::printf("ui ship-design remove cell %d\n", cell);
                    std::fflush(stdout);
                } else if (cell >= 0 && idx < 0 &&
                           // t631-SHIPINPROG-A2: same subject fallback as
                           // place — the vendor's 0x496e4 runs on whatever
                           // record is bound at [win+0xab], kind-1 included.
                           camp.removePendingGizmo(designShipStar, cell)) {
                    std::printf("ui ship-design remove cell %d (pending)\n",
                                cell);
                    std::fflush(stdout);
                }
            } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_RIGHT &&
                       screen == kScreenFleet) {
                // tMSG45GESTURE THE RIGHT PRESS IS msg 5 (docs/re/
                // _wip_tMSG45GESTURE.md F3/F6): the pump posts msg 5 exactly
                // on the right-button PRESS EDGE (0x54b23 gated on the
                // right-state changed-flag [ds:0x484e0]==-1 AND new state
                // down [ds:0x484d4]!=0; the state words are the 0x4f0 button
                // byte bits sampled by fn_0x650ec 0x65128..0x65198). Inside
                // the STATSHIPLST rect the msg-4/5 joint arm (fn_0x32664
                // 0x328e0) reaches fn_0x33320 UNCONDITIONALLY, so the right
                // press does what the left does per hit-zone, plus the
                // msg-5-only leg: row body WITH a selection opens
                // SHIPDESSCREEN bound to the SELECTED row (0x51f5d
                // fn_0x4da1c + ring code 1 param 8), the gutter pager fires
                // on the right press too (0x333b4 is msg-family independent),
                // and a row body with NO selection does NOTHING (the 0x3334d
                // gate returns before posting). OUTSIDE the list rect the
                // msg falls to the generic button handler fn_0x336b4; the
                // t407 DESELECT law (user testimony + live witness, taken in
                // the SYSTEM VIEW) stays as the fallback there — the port has
                // no right-press button law for the FLEET window's own
                // buttons (named residue, _wip_tMSG45GESTURE F6 item 3).
                const Pt p{ev.button.x, ev.button.y};
                const auto h = fleetHitFor(p, kFleetRowBandTop);
                // tFLEETMAP F1: the vendor's fn_0x33320 forwards the HOVER
                // word [w+0x8cd]>>16 (written by the msg-8 move road), NOT a
                // persistent selection; the 0x3334d gate is "cursor over a
                // row". A click's position always arrives with its msg-8 move
                // first, so the hovered row IS the row under the cursor.
                const int hoverRow =
                    fleetHoverRow(p, kFleetRowBandTop, fleetScroll,
                                  fleetRows(camp, ag::kPlayer).size());
                switch (fleetRightPressAction(h, hoverRow >= 0)) {
                case FleetRightPress::PageUp:
                    // tFLEETLIST-R8 F1/F8: the vendor's gutter arm 0x333b4 is
                    // MSG-FAMILY INDEPENDENT — msg 5 steps the same 0x191 and
                    // arms the SAME 30-tick period (0x333f2 `push 0x1e` runs
                    // before the 0x3342f button test, which only picks the
                    // msg-0x193 RELEASE-subscription mask: left press arms
                    // mask 1, right press mask 2 — fn_0x5669c ebx ->
                    // [entry+0x4614], tested against the input-change flags
                    // by pump fn_0x56798 0x56826). So the RIGHT press arms the
                    // repeat too, and only a RIGHT release cancels it.
                    fleetScroll = std::max(0, fleetScroll - 1);
                    fleetRepeatArm(fleetRepeat, -1, 2, SDL_GetTicks());
                    std::printf("ui fleet right-press pager up %d\n",
                                fleetScroll);
                    break;
                case FleetRightPress::PageDown:
                    ++fleetScroll;  // fleetWindow clamps
                    fleetRepeatArm(fleetRepeat, +1, 2, SDL_GetTicks());
                    std::printf("ui fleet right-press pager down %d\n",
                                fleetScroll);
                    break;
                case FleetRightPress::OpenDesign: {
                    // 0x51f5d binds THE HOVERED ROW (fn_0x33320 forwards
                    // [rec+0x8cd]>>16 at 0x3337c/0x33386 — the HOVER word per
                    // tFLEETMAP F1 — and FLEETWND re-resolves the record from
                    // it at 0x51f43). The port's design screen binds by star
                    // (designShipStar -> designOrbiterIdx), so bind the
                    // hovered row's star.
                    const auto all = fleetRows(camp, ag::kPlayer);
                    if (hoverRow >= 0 && hoverRow < int(all.size())) {
                        const auto key = all[size_t(hoverRow)];
                        const auto* sh = camp.fleetRowAt(key.fleetIndex,
                                                         key.orbitIndex);
                        if (sh) {
                            const int star = fleetRowDesignStar(*sh);
                            if (star >= 0 &&
                                star < int(camp.galaxy().stars.size())) {
                                openShipDesign("fleet row msg-5 right press "
                                               "(0x51f5d)",
                                               false);  // tP10-SHIPNAME: the
                                        // fleet route does NOT arm w+0xb0
                                        // (0x51f5d opens SHIPDESSCREEN
                                        // directly; PLANETALLOC never sees
                                        // msg 1, so no name dialog on exit)
                                designShipStar = star;  // bind AFTER open:
                                // openShipDesign binds planetStar (the
                                // planet-screen entry); the row's star is
                                // the record the vendor bound at [win+0xab].
                                std::printf("ui fleet right-press row %d -> "
                                            "design star %d (state 8)\n",
                                            hoverRow, star);
                            } else {
                                std::printf("ui fleet right-press row %d: no "
                                            "star anchor, inert (0x3334d "
                                            "shape)\n", hoverRow);
                            }
                        }
                    }
                    break;
                }
                case FleetRightPress::Deselect:
                    // t407 RIGHT-CLICK DESELECT (selfplay.md, user testimony
                    // + live witness 2026-11-11, witnessed in the SYSTEM
                    // VIEW): kept outside the list rect, where the vendor's
                    // msg 5 falls through to the generic button handler.
                    if (fleetSel >= 0) {
                        std::printf("ui fleet deselect (was row %d)\n",
                                    fleetSel);
                        fleetSel = -1;
                    }
                    break;
                case FleetRightPress::None:
                    // 0x3334d: no selection -> the emit road returns without
                    // posting; right-press on rows is SILENT (MapClick law).
                    break;
                }
            }
            std::fflush(stdout);
            // tPF6-CPU: continue draining every ALREADY-QUEUED event (each
            // is processed by the full chain above — none is discarded),
            // then fall through to the single paint of this pass.
            have = SDL_PollEvent(&ev) != 0;
        }
        // tPF6-CPU PAINT PACING (see loop head): a pass that arrives before
        // its paint slot handles all input it was woken for, then skips the
        // draw block and the (time-gated) pumps — the loop head's wait then
        // sleeps the remainder, so a saturated mouse queue costs ONE repaint
        // per ~16 ms instead of one per motion event. Skipping is bounded by
        // one slot (~16 ms) for the cap/victory checks and the autoplay/cont
        // pumps, all of which are SDL_GetTicks-gated anyway.
        const bool paintNow = SDL_GetTicks() >= nextPaint;
        // tFLEETLIST-R8 GUTTER HOLD-REPEAT PUMP (docs/re/_wip_tFLEETLISTR8.md
        // F7). Vendor: the press installs a repeating timer (fn_0x56374,
        // period 30 ticks) and the FRAME PUMP fn_0x56608 (called from
        // 0x5481e when [core+0x460e] != 0) fires it when [0xa2044] >=
        // [slot+0x12] (0x56666) and re-arms by ADDING THE CURRENT period
        // (0x5663b) — which the step arm has just shortened to
        // max(floor(2p/3)-1,0) (0x327ca..0x327f5). So the gap ramps
        // 317,201,116,63,32,11 ms then every pass (94.7 ticks/s banked,
        // docs/re/research.md TICK LAW) while the button is held. Ported on
        // the port's own pass cadence (~16 ms paint grid vs the vendor's
        // ~34 ms main-loop pass: the ramp SHAPE is the cited law, the floor
        // is this loop's rate — named, not hidden).
        if (fleetRepeat.armed && screen != kScreenFleet)
            fleetRepeatCancel(fleetRepeat, 0);  // the window is gone: msg 6
        if (fleetRepeat.armed && screen == kScreenFleet &&
            fleetRepeatFire(fleetRepeat, SDL_GetTicks())) {
            const int prevPeriod = fleetRepeat.periodTicks;
            if (fleetRepeat.dir < 0)
                fleetScroll = std::max(0, fleetScroll - 1);
            else
                ++fleetScroll;  // fleetWindow clamps at count-visible
            if (fleetRepeat.periodTicks != prevPeriod)
                std::printf("ui fleet repeat %d period %d ticks\n",
                            fleetScroll, fleetRepeat.periodTicks);
            std::fflush(stdout);
        }
        if (!paintNow) continue;
        nextPaint = SDL_GetTicks() + 16;
        // tP10-SHIPNAME: the name dialog runs a NESTED pump (0x541a8 ->
        // 0x5526c -> 0x54250), which SUSPENDS the outer frame pump — game
        // time does not advance while it is up. Same for the notice/ability
        // modals (tHALT-1 disarms contMode on a notice).
        if (autoplay && !shipNameOpen && SDL_GetTicks() >= nextAuto) {
            advanceOnce();
            nextAuto = SDL_GetTicks() + 250;
        }
        // tHALT-1 (D37 item 2): the pump IS the vendor frame-pump tail
        // (0x54b79..0x54ba3 verbatim): post command 7 (advance) IFF latch
        // armed AND the notice ring EMPTY AND no modal. Dismissing the last
        // notice empties the ring; the popup's own runner DISARMS the latch
        // (FUN_0005526c save-0/restore-unreachable, H4/L3) — modelled here:
        // when a drained notice brings the modal up, contMode disarms and the
        // player must press CONT again (the user's exact report: "I
        // continuous advance again, then it stops ... with another event").
        if (contMode && !noticeQueue.empty()) {
            contMode = false;  // 0x552a7: modal runner disarms the latch
            std::printf("ui cont advance halt t%d notice: %s\n", camp.turn(),
                        noticeQueue.front().text.c_str());
            std::fflush(stdout);
        }
        if (contMode && !autoplay && noticeQueue.empty() && !shipNameOpen &&
            SDL_GetTicks() >= nextAuto) {
            advanceOnce();
            // Witness instrument (change-only, contMode-gated; the banked
            // 1-line/tick law): the pump is otherwise silent mid-run.
            std::printf("ui cont advance t%d\n", camp.turn());
            std::fflush(stdout);
            // t631-ADVSPD: cadence = kContAdvanceTickMs (ui.h), the MEASURED
            // vendor pass period — the vendor posts one ring-A advance per
            // pump pass with NO pace term (0x54b79..0x54ba3), and the pass
            // period is 34.19 ms measured two independent ways
            // (docs/re/_wip_t631ADVSPD.md W4). The leg runs on the 16 ms
            // paint grid, so the threshold is the nearest grid slot, 32 ms
            // = 31.25 turns/s, inside the measured 23.5-34.8 burst band.
            // The old 250 ms was the AUTOPLAY harness cadence inherited
            // without a vendor citation (7.8x slow; user notes General-5).
            nextAuto = SDL_GetTicks() + kContAdvanceTickMs;
            // No text test here: the halt is the RING (a queued notice
            // drains at the loop head and disarms above), H4/L2.
            if (contMode && camp.over()) {
                contMode = false;
                std::printf("ui cont advance stop t%d game over\n",
                            camp.turn());
                std::fflush(stdout);
            }
        }
        if (turns > 0 && played >= turns) {
            // tPF-1 (D28 P7) + tPF-1b REPRO A/B (2026-11-26, MEASURED):
            // "the game exits after 20 days" is THIS cap firing on a launch
            // that passed --campaign 20. REPRO A (--ui --campaign 20,
            // Begin-built, 20 x NEXT TURN) exits 0 with the cap line; REPRO
            // B (--ui alone, 40 presses) is ALIVE with zero cap lines —
            // scripts/tPF1b_ab_repro.sh. The cap is a harness instrument,
            // never game law, so it must read that way: the in-loop print
            // was moved to the FINAL line of the run (after "ui ok: turn
            // N", which the gate greps and stays), prefixed with the
            // harness-cap marker (see the return site below).
            capFired = turns;
            quitCause = "harness-turn-cap";
            quit = true;
        }
        // tPF-1d: `if (!quit)` — a cap exit must never have its cause
        // overwritten by the victory check in the same iteration.
        if (camp.over() && !quit) {
            quitCause =
                std::string("victory:") + ag::victoryName(camp.victory());
            quit = true;
        }

        // ---- draw ----
        SDL_SetRenderDrawColor(ren, kBg.r, kBg.g, kBg.b, 255);
        SDL_RenderClear(ren);
        // t400: the map screen's frame texture (mapchrome.h law — measured
        // on the vendor map shot; opened screens have no texture witness,
        // so it is drawn on the map ONLY, honestly-degraded elsewhere.
        // t436b EXCEPTION [measured t252 species capture vs own baseline,
        // docs/re/_wip_t436.md F4]: the species screen (state 7) carries
        // the SAME chrome mottle in the right column — the dial/toggle
        // cluster zone y360..472 is 99.85% pixel-identical to the map.
        // COSMOSWnd STATE list "4 1 3 7 13" keeps the chrome alive there.)
        if (frameTex && (screen == kScreenMap || screen == kScreenSpecies))
            SDL_RenderCopy(ren, frameTex, nullptr, nullptr);
        // t436b: species-screen slot wells over the chrome (header +
        // unknown-species rows; populated rows overpaint flat navy below).
        if (speciesWellTex && screen == kScreenSpecies)
            SDL_RenderCopy(ren, speciesWellTex, nullptr, nullptr);
        // t388: screen chrome backdrop (see backdropFor for the measured
        // full-backdrop test; the luminance-ramp palette seam is documented
        // on blitShape). Map screen intentionally keeps its vector map (no
        // 1starmap backdrop: its k0 is 158x75 element art, not a backdrop).
        // t417b STATUS DECLINE [measured, docs/re/_wip_t417.md F1/F6]: the
        // vendor binds NO shape lib to state 10 (TYPE-100 census: states
        // 0,1,3,7,8,13,16,20,TESTDLG only) and 10status k0 registers 4.5%
        // exact on the t3 live capture (navy interior vs vendor black). The
        // full-frame k0 blit WAS the D15 defect; the status chrome is
        // code-drawn per ui/statusbg.h (painted below the clear).
        const int lib = screenPaintsShapeBackdrop(screen) &&
                                backdropFor(libFor(screen))
                            ? libFor(screen)
                            : -1;
        if (lib >= 0) blitShape(ren, kLibs[lib], 0, 0, 0);
        // tSYSSCR-1 STATE-16 BACKDROP [measured, docs/re/_wip_tSYSSCR1 F3/
        // F4/F5]: 16battle.TMP record 0 (640x480) IS the system-display
        // chrome — outer frame bands x0..6/x633..639/y0..6/y473..479, the
        // field/rail divider x466..473, console bezels y403..472: 10,090 px
        // geometry-exact vs the t338 live capture at three independent
        // regions, palette bit-replication-exact (F5). libFor() can never
        // return it (screenShapeLib names the .shp), so it is addressed by
        // index and painted ONLY on state 16; everything the .tmp leaves
        // unpainted (field, header, button rows, list interior) stays the
        // kBg clear, which the field law below overpaints BLACK.
        if (screen == kScreenSystemView && kLibs[10].count() > 0)
            blitShape(ren, kLibs[10], 0, 0, 0);
        // tSYS2-FRAME (D43 item 1 "Frame is missing around the buttons in the
        // upper right") [MEASURED, docs/re/_wip_tSYS2FRAME.md F2-F6]: the .tmp
        // backdrop paints ZERO px above y141 (per-y-band census of
        // 16battle.tmp rec0 over the rail x474..632: header y0..50 0/8109,
        // button row 1 y55..85 0/4929, gutter y86..102 0/2703, button row 2
        // y103..133 0/4929, gutter y134..141 0/1272; it DOES paint y395..472).
        // THE UPPER-RAIL CHROME IS 16battle.shp RECORD 10 BLIT AT (466,0):
        // exact-colour fit vs the t338 live capture 13756/14132 painted px =
        // 0.9734 with a SHARP +-1px optimum (13445 -> 5411/5365 one px off),
        // and the 376 mismatched + 194 unpainted live px are ALL inside the
        // dynamic header band y10..33 x482..629 (the pal19 name text, the
        // white class line, the sun disc, the emblem well) which paints OVER
        // the chrome. The two chrome records TILE the rail with ZERO overlap
        // (k10 rows y0..140, .tmp rows y141..478) and their UNION is
        // 3824/3824 = 1.0000 exact over the divider column x466..473, so
        // their relative order is unobservable; the observable order is
        // chrome UNDER the button faces and UNDER the header text, which is
        // where this blit sits. Record 10's bbox is left=0/top=0 (the tA1
        // bbox-diff law gives 174x142), so the anchor IS the content corner —
        // no bbox offset, unlike k7 (3,1)/k8 (2,1). k10 paints NO px inside
        // any of the five upper button rects (0 px in all five: the wells are
        // transparent), so the faces land on it unchanged.
        // tSYS2-DETAIL OBJECT-DETAIL MODE (docs/re/_wip_tSYS2DETAIL.md
        // F2/F3/F13): clicking a row sets mode byte [win+0xb9] (fn 0x16741
        // dispatcher; msg 2 -> b9=3 planet, msg 3 -> b9=2 ship at 0x15b48/
        // 0x15b1e) and fn 0x16420 REPAINTS the upper rail: black-fill, then
        // body art (0x164ee), then frame record k19 planet / k11 ship / k10
        // default (0x164d1/0x164e9/0x1646f). MEASURED: k19 fits both row-
        // click witnesses (81_row_after, 13_row_after) 1.0000 at (466,0)
        // (scripts/tSYS2D_framefit.py) and the after-frame row-1 button band
        // y55..85 is PURE BLACK except the disc (k19 paints 0 px there) —
        // the black fill behind the transparent wells is the measured law,
        // not an invention. Body art (planet arm fn 0x14bc0 ebx=-1 ->
        // 0x14bfe): planets.shp rec 5*terrain+size UNSCALED centred in rect
        // x474..632 y7..94: x = 474+(158-W)/2, y = 7+((87-H)>>1) ARITHMETIC
        // shift (H95->3, H96->2 both MEASURED on the two witnesses;
        // scripts/tSYS2D_headerfit.py + F7 save-RAM cross-check Crell
        // 5*7+4=39, Vega 5*8+4=44 = the fitted records).
        const bool sysDetail = (screen == kScreenSystemView) &&
                               (sysSelRow >= 0);
        // tP10-OTHERITEMS F6: the row-CLICK arm is SHARED between modes 1
        // and 4 (jump table 0x1d4b04: mode1 -> 0x15ef9, mode4 -> 0x15ef9 —
        // byte-identical), so sysSelRow indexes the CURRENT MODE's list;
        // the detail-mode derivation must resolve through the SAME list the
        // click ran against, else a mode-4 row index resolves into the
        // mode-1 list.
        const auto sysPaneRows =
            (screen == kScreenSystemView && selected >= 0 &&
             selected < int(camp.galaxy().stars.size()))
                ? (sysPaneMode == 4
                       ? ascend::ui::systemRowListOther(camp, selected,
                                                        ag::kPlayer)
                       : systemRowList(camp, selected))
                : std::vector<ascend::ui::SysRow>{};
        const bool sysDetailShip =
            sysDetail && sysSelRow < int(sysPaneRows.size()) &&
            sysPaneRows[size_t(sysSelRow)].ship;
        if (screen == kScreenSystemView && sysDetail) {
            SDL_Rect rail{466, 0, 174, 142};
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderFillRect(ren, &rail);
            if (!sysDetailShip) {
                // tP10-OTHERITEMS F9: a mode-4 row can be a FOREIGN or
                // UNCOLONISED orbit; the header art is the RECORD's own
                // terrain/size (orbitArtRecord, the tSYSSCR-18 per-orbit
                // table whose home/colony slot IS the PlanetState selector),
                // so foreign rows draw their own sphere instead of the
                // star-colony PlanetState.
                const int pidx = sysSelRow < int(sysPaneRows.size())
                                     ? sysPaneRows[size_t(sysSelRow)]
                                           .planetIndex
                                     : -1;
                const bool ownCol =
                    sysSelRow >= 0 && sysSelRow < int(sysPaneRows.size()) &&
                    sysPaneRows[size_t(sysSelRow)].planetOwner ==
                        ag::kPlayer;
                const int hdrec =
                    ownCol
                        ? statusPlanetSelector(
                              camp.planetAt(selected).terrainRow,
                              ag::Campaign::sizeClassFor(
                                  camp.planetAt(selected).surfaceCells))
                        : camp.orbitArtRecord(selected, pidx);
                if (hdrec >= 0 && hdrec < int(kLibs[4].count())) {
                    const auto& r = kLibs[4].record(hdrec);
                    blitShape(ren, kLibs[4], hdrec,
                              474 + (158 - int(r.width)) / 2,
                              7 + ((87 - int(r.height)) >> 1));
                }
            }
        }
        if (screen == kScreenSystemView && kLibs[6].count() > 10)
            blitShape(ren, kLibs[6],
                      sysDetail ? (sysDetailShip ? 11 : 19)
                                : kSysRailFrameRec,
                      kSysRailFrameX, kSysRailFrameY);
        // t417b STATUS CODE-DRAWN CHROME [measured law ui/statusbg.h]: black
        // interior (the vendor rows zone is p_black 0.925 outside art — the
        // kBg (16,16,24) clear is NOT it), perimeter texture bands, header
        // speckle, divider ramp y38..46, left border x7. NO row separator
        // lines (F4 hline scan: zero).
        if (screen == kScreenStatus) {
            SDL_Rect black{0, 0, kDisplayW, kDisplayH};
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderFillRect(ren, &black);
            if (statusPerimTex)
                SDL_RenderCopy(ren, statusPerimTex, nullptr, nullptr);
            if (statusSpeckleTex) {
                SDL_Rect dst{kStatusSpeckleRect.x0, kStatusSpeckleRect.y0,
                             kStatusSpeckleRect.x1 - kStatusSpeckleRect.x0 + 1,
                             kStatusSpeckleRect.y1 - kStatusSpeckleRect.y0 + 1};
                SDL_RenderCopy(ren, statusSpeckleTex, nullptr, &dst);
            }
            for (int y = 38; y <= 46; y++) {
                RGB c;
                if (!statusRampColourAt(y, &c)) continue;
                SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                SDL_RenderDrawLine(ren, 7, y, 631, y);
            }
            SDL_SetRenderDrawColor(ren, kStatusBorderRgb.r,
                                   kStatusBorderRgb.g, kStatusBorderRgb.b, 255);
            SDL_RenderDrawLine(ren, kStatusBorderX, kStatusBorderY0,
                               kStatusBorderX, kStatusBorderY1);
        }
        // tPF-11 RESEARCH CHROME [measured law ui/statusbg.h, D28 item 22]:
        // black interior + perimeter bands + header speckle + divider ramp
        // rows 38..45 (NO y46 tail, NO x7 line — both measured black on the
        // t252 capture) + the right-panel border/well texture. Replaces the
        // port's tan header box + gray interior rect (inventions; the vendor
        // tree field is flush-black to x7 / under the speckle header).
        if (screen == kScreenResearch) {
            SDL_Rect black{0, 0, kDisplayW, kDisplayH};
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderFillRect(ren, &black);
            if (resChromeTex)
                SDL_RenderCopy(ren, resChromeTex, nullptr, nullptr);
            if (statusSpeckleTex) {
                SDL_Rect dst{kStatusSpeckleRect.x0, kStatusSpeckleRect.y0,
                             kStatusSpeckleRect.x1 - kStatusSpeckleRect.x0 + 1,
                             kStatusSpeckleRect.y1 - kStatusSpeckleRect.y0 + 1};
                SDL_RenderCopy(ren, statusSpeckleTex, nullptr, &dst);
            }
            for (int y = 38; y <= 45; y++) {
                RGB c;
                if (!resRampColourAt(y, &c)) continue;
                SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                // The ramp LINE spans the tree field only (x8..476); the
                // panel-top band x477..639 rows 38..45 is texture (painted
                // by resChromeTex above).
                SDL_RenderDrawLine(ren, 8, y, 476, y);
            }
        }

        const bool mapVisible =
            screen == kScreenMap || screen == kScreenSpecies;  // COSMOSWnd
                                                               // "4 1 3 7 13"
        if (mapVisible) {
        // ---- t399: THE 3D FIELD (D11 headline). Every galaxy star renders
        // (count == galaxy count; the vendor builder adds stars
        // UNCONDITIONALLY, ships.md S23 L9 star side). Lanes follow the
        // CITED visibility law: an empire sees ONLY lanes incident to stars
        // it owns (t192 new-game witness; SA_KnowStarLanes widens through
        // laneVisibleTo) — at game start that is exactly the lanes leading
        // off the home systems. Projection law = cam3d.h (vendor affine
        // FUN_00053324 + pinhole FUN_00053374).
        {
            // cosmos frame + the field clip: zoomed-in stars beyond the
            // frame must not paint the rail. t426 BORDER LAW [measured,
            // docs/re/_wip_t426.md F1; supersedes the t411 two-line ramp]:
            // in the PALETTE-PURE refcap the chrome texture runs INTO the
            // window edge on all four sides (top rows 0..6 full-width
            // texture, left cols 0..6 texture, col 7+ pure black; right
            // col 466 texture; scratchpad bottom rows 473+ texture) and the
            // field interior is PURE BLACK to 7,7..465,472. The vendor has
            // NO bevel line at the edge — the old kBevelMid/kBevelIn rects
            // were the port defect (t411's "x7 (49,54,53)" scan was the
            // non-pure scratchpad; the pure refcap says col 7 is black).
            // Top/bottom texture bands are the frameTex extension below;
            // the in-band luminance GRADIENT toward the edge stays a named
            // seam (textureColourAt is a flat census mix).
            SDL_Rect field{kCosmosWnd.x0, kCosmosWnd.y0,
                           kCosmosWnd.x1 - kCosmosWnd.x0 + 1,
                           kCosmosWnd.y1 - kCosmosWnd.y0 + 1};
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderFillRect(ren, &field);
            SDL_RenderSetClipRect(ren, &field);
            // t426 PLAYER PLAQUE (upper-LEFT law, user verbatim 2026-11-17):
            // 15x25 idx19 outline + navy interior at (10,10), raceflag
            // k<player species> blitted at frame+(0,+2) — 100.0% exact
            // (322/322) against the pure refcap. Human (-1) has no flag
            // record (rail precedent): frame stays, slot honest-empty.
            {
                SDL_Rect pf{kPlaqueX, kPlaqueY, kPlaqueW, kPlaqueH};
                SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                SDL_RenderFillRect(ren, &pf);
                const uint32_t ga = chromePaletteArgb(kPlaqueFrameIdx);
                SDL_SetRenderDrawColor(ren, uint8_t((ga >> 16) & 0xff),
                                       uint8_t((ga >> 8) & 0xff),
                                       uint8_t(ga & 0xff), 255);
                SDL_RenderDrawRect(ren, &pf);
                const int ps = camp.playerSpecies();
                if (ps >= 0 && ps < int(raceflagLib.count()))
                    blitShape(ren, raceflagLib, ps, kPlaqueX, kPlaqueY);
            }
        }
        if (lanesOn) {
            for (size_t li = 0; li < camp.galaxy().lanes.size(); ++li) {
                if (!camp.laneVisibleTo(int(li), ag::kPlayer)) continue;
                const auto& ln = camp.galaxy().lanes[li];
                Pt a = projectStar(cam, camp.galaxy().stars[ln.a]);
                Pt b2 = projectStar(cam, camp.galaxy().stars[ln.b]);
                // tSYS2LANES-7 VENDOR LANE COLOUR LAW (cosmos renderer
                // 0x29bb0 kind-1 arm, 0x29c2f..0x29c92; docs/re/
                // _wip_tSYS2LANES7.md F1/F3): depth band c from the lane's
                // MIDPOINT depth (item+0xd = (zA+zB)*ds:0xfd4, MEASURED
                // ds:0xfd4 = 0.5f; band ladder 0x29bd5 on d + ds:0x105e =
                // -1500f, i.e. field-centred depth — port analogue
                // laneDepthBand over the endpoint midpoint), then mode
                // [obj+0x58a] == 0 (init default): idx = 0x68 + c (blue
                // depth ramp), OVERRIDDEN at 0x29c81 when lane+0x23 bit0
                // (the connector provenance bit, tSYS2LANES-6) -> idx =
                // 0x70 + (c>>1) RED ramp. Witness: the vendor strategic-map
                // capture scratchpad/galaxymap-original.png carries a pure
                // pal-0x70 (18,0,0) red line x224..269 y70..74 among the
                // lane lines (tSYS2LANES-7 F3). The old flat kLane grey was
                // the documented port default, superseded by the measured
                // ramp family.
                const double midZ =
                    (viewDepth(cam, camp.galaxy().stars[ln.a]) -
                     Camera3d::kStandoff +
                     viewDepth(cam, camp.galaxy().stars[ln.b]) -
                     Camera3d::kStandoff) / 2.0;
                const uint32_t argb = chromePaletteArgb(
                    laneRampIndex(ln.connector, laneDepthBand(midZ)));
                SDL_SetRenderDrawColor(ren, uint8_t((argb >> 16) & 0xff),
                                       uint8_t((argb >> 8) & 0xff),
                                       uint8_t(argb & 0xff), 255);
                SDL_RenderDrawLine(ren, a.x, a.y, b2.x, b2.y);
                // t425 EMPIRE LAYER (msg 60 TOGEMPIRE toggles dword
                // [win+0x58a]; BUTTONSTATE 0 = OFF by default, windows.txt
                // ln365). ON: a lane whose endpoints share one owner is
                // redrawn in that owner's colour (the vendor's empire
                // overlay reads the same scene param frame as the lanes —
                // paint snapshot 0x29514 copies +0x58a at offset +8).
                if (empireOn) {
                    const int oa = camp.starOwner(ln.a), ob = camp.starOwner(ln.b);
                    if (oa >= 0 && oa == ob &&
                        (raceVisibleMask & (1u << (oa % 7))) != 0) {
                        const RGB c = kOwnerRgb[oa % 7];
                        SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                        SDL_RenderDrawLine(ren, a.x, a.y, b2.x, b2.y);
                    }
                }
            }
        }
        {
            const int home = camp.homeStarFor(ag::kPlayer);
            // far pips first so nearer ones paint over them (depth order)
            std::vector<int> order(camp.galaxy().stars.size());
            for (size_t i = 0; i < order.size(); ++i) order[i] = int(i);
            std::sort(order.begin(), order.end(), [&](int a, int b) {
                return viewDepth(cam, camp.galaxy().stars[a]) >
                       viewDepth(cam, camp.galaxy().stars[b]);
            });
            for (int sid : order) {
                const auto& s = camp.galaxy().stars[sid];
                Pt q = projectStar(cam, s);
                const int o = camp.starOwner(s.id);
                // t425 RACE FILTER (vendor d8 consumer 0x27258): a cleared
                // slot hides that owner's records entirely. Slot i covers
                // owner index i (kOwnerRgb order; the vendor's 7 RACE rows
                // cover all seven playable races, the player among them).
                if (o >= 0 && (raceVisibleMask & (1u << (o % 7))) == 0)
                    continue;
                // t425 COLONIES LAYER (msg 61 toggles win+0xd0/+0xcc): with
                // the layer off, owned stars render as plain neutral points —
                // the ownership tinting IS the layer.
                const bool owned = coloniesOn && o >= 0;
                // t416: the ladder bands the TRANSFORMED depth (node+0xd =
                // transformed z, FUN_000284bc) — view-axis field depth, not
                // raw s.z. Identical at the rest basis (t399 pins hold).
                const int cls = depthClass(viewDepth(cam, s) -
                                           Camera3d::kStandoff);
                const int r = pipRadius(cls, owned);
                const int dim = pipDim256(cls);  // t411 depth dim
                if (owned) {
                    SDL_Color c = toSdl(kOwnerRgb[o]);
                    c.r = uint8_t(int(c.r) * dim / 256);
                    c.g = uint8_t(int(c.g) * dim / 256);
                    c.b = uint8_t(int(c.b) * dim / 256);
                    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                } else {
                    SDL_Color c = toSdl(neutralTint(s.type));
                    c.r = uint8_t(int(c.r) * dim / 256);
                    c.g = uint8_t(int(c.g) * dim / 256);
                    c.b = uint8_t(int(c.b) * dim / 256);
                    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                }
                filledCircle(ren, q.x, q.y, r);
                if (s.id == home) {
                    // t426 HOME MARKER LAW [measured 100.0% exact 322/322,
                    // docs/re/_wip_t426.md F3]: ONE white ring (game.pal
                    // idx15, ellipse rx 6 centred (starx, stary-2)) + the
                    // plaque frame + raceflag crest at (starx-7, stary+3).
                    // The user's "two rings" second ring is the lane-trace
                    // diamond (idx111/idx115), not a marker ring — the
                    // vendor paints no second ring (pure-refcap radius
                    // census). Replaces the t399 white-square seam.
                    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
                    for (int a = 0; a < 64; a++) {
                        const double th = a * 6.2831853 / 64.0;
                        const int rxp = q.x + int(0.5 + kCrestRingRx * std::cos(th));
                        const int ryp = q.y + kCrestRingDy +
                                        int(0.5 + (kCrestRingRx - 2) * std::sin(th));
                        SDL_RenderDrawPoint(ren, rxp, ryp);
                    }
                    SDL_Rect cf{q.x + kCrestDx, q.y + kCrestDy, kPlaqueW,
                                kPlaqueH};
                    SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                    SDL_RenderFillRect(ren, &cf);
                    const uint32_t ca = chromePaletteArgb(kPlaqueFrameIdx);
                    SDL_SetRenderDrawColor(ren, uint8_t((ca >> 16) & 0xff),
                                           uint8_t((ca >> 8) & 0xff),
                                           uint8_t(ca & 0xff), 255);
                    SDL_RenderDrawRect(ren, &cf);
                    const int ps = camp.playerSpecies();
                    if (ps >= 0 && ps < int(raceflagLib.count()))
                        blitShape(ren, raceflagLib, ps, cf.x, cf.y);
                }
                if (s.id == selected) {
                    SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
                    SDL_Rect sel{q.x - 6, q.y - 6, 13, 13};
                    SDL_RenderDrawRect(ren, &sel);
                }
            }
            // t436b/t441 SPECIES PORTRAITS (state 7 only; law ui/speciesmenu.h
            // + docs/re/_wip_t441.md T2/T6, superseding _wip_t436.md F5's
            // home-star reading): ONE RINGED PORTRAIT PER RACE TABLE ROW —
            // player included (row 0 = top slot), contact/elimination state
            // IRRELEVANT (the "Extinct" Minions row still wears its gold ring).
            // POSITION IS FIXED, not projected: slot k = cosmos centre + r170
            // at angle 90+90k (measured 89.7/180.3/269.9/0.0). RING INDEX =
            // the race colour byte (vendor row+8 / FUN_000232ec; t436-B CLOSED
            // — owner%7 put Ungooma's ring on the wrong hue). Content disc =
            // smrace<specnum> rec 0 scale 2 clip r49 (t436b, unchanged); the
            // human player (specnum -1) has NO smrace lib -> ring only.
            if (screen == kScreenSpecies) {
                static std::vector<int> printedPortraits;  // once per owner
                // Port-side colour table = the vendor default call (player
                // chip 0, seed 0x12e10) — the SAME call title.cpp runs at New
                // Game. SEAM (pre-existing t423c3): a chip click in the title
                // is not plumbed into runCampaignUi, so mid-session colour
                // edits do not reach this screen.
                unsigned char raceColours[8] = {0, 0, 0, 0, 0, 0, 0, 0};
                unsigned int colourLcg = 0x12e10u;
                assignRaceColours(0, camp.ownerCount(), &colourLcg, raceColours);
                const auto specnumOf = speciesSpecnumOfOwner(camp, roster);
                const int nslots = camp.ownerCount() < 2 ? 4 : camp.ownerCount();
                for (int o = 0; o < camp.ownerCount() && o < 7; ++o) {
                    const Pt ps = speciesPortraitSlot(kCosmosWnd, o, nslots);
                    if (std::find(printedPortraits.begin(),
                                  printedPortraits.end(), o) ==
                        printedPortraits.end()) {
                        printedPortraits.push_back(o);
                        std::printf("ui species portrait owner %d at %d,%d\n",
                                    o, ps.x, ps.y);
                        std::fflush(stdout);
                    }
                    const int spec =
                        o < int(specnumOf.size()) ? specnumOf[size_t(o)] : -1;
                    if (const auto* pl = speciesPortraitFor(spec)) {
                        // tA1 BBOX-DIFF LAW: smrace content 100x100 at
                        // (L,T)=(-50,-50); NATIVE native-size blit at the
                        // slot centre reproduces the measured t436 art disc
                        // (the old 2x was the port's dims misparse).
                        const auto& pr0 = pl->record(0);
                        blitShape(ren, *pl, 0, ps.x + pr0.left,
                                  ps.y + pr0.top);
                    }
                    const int ring = raceColours[o] < 7 ? raceColours[o] : 7;
                    if (raceringLib.count() > ring) {
                        const auto& rr = raceringLib.record(ring);
                        blitShape(ren, raceringLib, ring, ps.x + rr.left,
                                  ps.y + rr.top);
                    }
                }
            }
        }
        // t425 SHIPS LAYER (msg 58 TOGSHIPS toggles dword[win+0xc8]; init
        // -1 visible; COS_SHIP.SHP is the vendor's sprite lib). The port's
        // entire ship state is the transit vector (campaign.h:284), so the
        // layer draws one owner-coloured pip per ship in transit at the
        // from/target midpoint. shipsOn OFF hides them — a REAL state change.
        if (shipsOn) {
            for (const auto& sh : camp.fleet()) {
                if (sh.from < 0 || sh.from >= int(camp.galaxy().stars.size()) ||
                    sh.target < 0 || sh.target >= int(camp.galaxy().stars.size()))
                    continue;
                if ((raceVisibleMask & (1u << (sh.owner % 7))) == 0) continue;
                const Pt a = projectStar(cam, camp.galaxy().stars[sh.from]);
                const Pt b2 = projectStar(cam, camp.galaxy().stars[sh.target]);
                const RGB c = kOwnerRgb[sh.owner % 7];
                SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                const int mx = (a.x + b2.x) / 2, my = (a.y + b2.y) / 2;
                SDL_Rect pip{mx - 2, my - 2, 5, 5};
                SDL_RenderFillRect(ren, &pip);
            }
        }
        SDL_RenderSetClipRect(ren, nullptr);  // end field clip
        }  // cosmos (states 1, 7)

        // ---- t388 the rail (x-band 474; STATE id-lists decide activity) --
        // Vendor law: the rail's STATE list is "1 1" (Intelligence "1 7"),
        // so it draws ONLY on its active screen — inside an opened screen
        // there is no rail (t252: Escape returns to galaxy). No dimmed
        // ghosts: an inert button that looks live is the fakery this phase
        // bans. Icons per sidebarIcon (1starmap frames); text-only buttons
        // (RACES WINITEMS 1, Intelligence WINITEMS 0) get none.
        // tP16-HOTFACE-RAIL: the pointer at paint time (same read the map-ctl
        // and sysview legs use). TRIGGER = mouse-move into the rect (LIVE
        // witness scripts/tP16HOTRAIL_live.py: moving onto a row swaps its
        // fill navy->teal with NO click; moving off restores navy; one row
        // max). PRESENTATION = whole-rect fill pal 242 -> pal 150; label and
        // SHAPEITEM icon unchanged. Hover is UNIVERSAL (tP17-HOTFACE-INTEL:
        // the Intelligence row hovers teal on the species menu too — live
        // witness scripts/tP17INTEL_live.py); which screen a row draws on at
        // all is railActive's STATE-list job, not the hover predicate's.
        int rfmx = 0, rfmy = 0;
        SDL_GetMouseState(&rfmx, &rfmy);
        for (int i = 0; i < kRailButtonCount; i++) {
            const RailButton b = static_cast<RailButton>(i);
            if (!railActive(b, screen)) continue;
            const RailControl rc = kRail[i];
            SDL_Rect rr{rc.rect.x0, rc.rect.y0,
                        rc.rect.x1 - rc.rect.x0 + 1, rc.rect.y1 - rc.rect.y0 + 1};
            // t400: vendor rail fill MEASURED (12,32,48) == game.pal idx 242
            // (palette.md §4; the t398 witness's single outside colour was
            // this port's own (40,40,56)). The raceflag faces' dominant
            // colour is the same value — they blit seamlessly on it.
            // tP16: hot arm pal 150 (16,69,77) — hudlayout.h law.
            const RGB railFill = railFillColour(b, inRect(rc.rect, Pt{rfmx, rfmy}));
            SDL_SetRenderDrawColor(ren, railFill.r, railFill.g, railFill.b, 255);
            SDL_RenderFillRect(ren, &rr);
            SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
            SDL_RenderDrawRect(ren, &rr);
            const int tx = rr.x + kRailLabelDx;  // tA3 law (hudlayout.h)
            // Icons come from 1starmap.shp (the sidebar icon law) — load it
            // for the icon regardless of the screen's own library.
            const int iconLib = libFor(kScreenMap);
            // t400 PLACEMENT LAW (hudlayout.h): x = rect.x0 + dx(109) = RIGHT
            // of the label, native size, vertically centred. The old code
            // painted at rr.x+4 (LEFT) — the D11 "wrong side" defect. tA3:
            // the icon is RIGHT of the label, so it never displaces the
            // label (widest big label 71 px ends at x0+73 < x0+109).
            if (const auto icon = sidebarIcon(b); icon && iconLib >= 0) {
                const IconPos ip =
                    railIconPos(b, int(kLibs[iconLib].record(icon->frame).height));
                blitShape(ren, kLibs[iconLib], icon->frame, ip.x, ip.y);
            }
            txt.draw(ren, tx, rr.y + kRailLabelDy, railLabel(b), true,
                     kRailInk);
            // t400 SPECIES FLAGS (hudlayout.h law): RACES has no SHAPEITEM
            // yet the vendor shows two 14x24 raceflag faces right of the
            // label (measured runs x521..552). Left = player species
            // (-1 human -> no flag exists, slot stays empty honestly);
            // right = first AI specnum (0, skipping the player's).
            if (b == RailButton::Races && raceflagLib.count() > 0) {
                const int ps = camp.playerSpecies();
                int right = 0;
                if (right == ps) right = 1;
                if (ps >= 0 && ps < int(raceflagLib.count()))
                    blitShape(ren, raceflagLib, ps, kSpeciesFlagSlots[0].rect.x0,
                              kSpeciesFlagSlots[0].rect.y0);
                if (right < int(raceflagLib.count()))
                    blitShape(ren, raceflagLib, right, kSpeciesFlagSlots[1].rect.x0,
                              kSpeciesFlagSlots[1].rect.y0);
            }
        }

        if (screen == kScreenMap) {
        // ---- t394 VENDOR SIDEBAR CHROME (mapchrome.h; windows.txt state-1
        // records verbatim; rects MEASURED on the user-supplied original).
        // The old string dump ("Ascendancy P5a / turn|stars|score / events")
        // is REMOVED per D10: the vendor map screen has no stats string —
        // TURNCOUNT (TYPE 15, ln521) carries the turn as five LARGE DIGITS.
        // 1) TURNCOUNT panel 474,7-632,43 + five digit slots MEASURED at x
        //    482/513/544/575/606 (pitch 31, y10..39). t399 CLOSED the t394
        //    named seam: the DIGITFRAMES 55 faces 1starmap k55..k64 map
        //    IDENTITY to digits 0..9 — measured decode (scripts/
        //    t399_digit_faces.py): k56 is uniquely the narrow face (w=18 vs
        //    >=24) and reads as '1'. Faces render VENDOR ART through
        //    game.pal (t398), 1:1, clipped to the panel; the oval
        //    OUTLINES are GONE (D11: "green circles ... with smaller numbers
        //    inside" was the defect; original = large green numbers, dark
        //    box, thin border — external vision read of the supplied
        //    original). No lib: big VendorText face in green, never ovals.
        {
            SDL_Rect panel{kTurnCount.x0, kTurnCount.y0,
                           kTurnCount.x1 - kTurnCount.x0 + 1,
                           kTurnCount.y1 - kTurnCount.y0 + 1};
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderFillRect(ren, &panel);
            SDL_SetRenderDrawColor(ren, 0, 200, 80, 255);  // LED green frame
            SDL_RenderDrawRect(ren, &panel);
            const int turn = camp.turn();
            const int faceLib = libFor(kScreenMap);
            // faces are 33..35 px tall vs the 30 px slot: blit 1:1 centred
            // on the slot and CLIP to the panel (vendor faces never spill
            // over the box border; k64's descender is inside the panel).
            SDL_RenderSetClipRect(ren, &panel);
            for (int i = 0; i < 5; i++) {
                const OvalSlot& o = kOvalSlots[i];
                const int d = (turn / ipow10(4 - i)) % 10;  // right-aligned
                const int rec = kDigitFirstFrame + d;
                bool art = false;
                if (faceLib >= 0 && kLibs[faceLib].count() > rec) {
                    const auto& fr = kLibs[faceLib].record(rec);
                    const int ox = (o.x0 + o.x1 - int(fr.width)) / 2;
                    const int oy = (o.y0 + o.y1 - int(fr.height)) / 2;
                    art = blitShape(ren, kLibs[faceLib], rec, ox, oy);
                }
                if (!art) {
                    std::string ds(1, char('0' + d));
                    const int cx = (o.x0 + o.x1) / 2;
                    txt.draw(ren, cx - txt.width(ds, true) / 2, o.y0 + 1, ds,
                             true, SDL_Color{0, 230, 90, 255});
                }
            }
            SDL_RenderSetClipRect(ren, nullptr);
        }
        // 2) NEXTTURN / NEXTTURNCONT faces (SHAPEFRAME 65/66 verbatim;
        //    1starmap k65 74x30 / k66 75x30 EXACT size match of the rects).
        {
            const int iconLib = libFor(kScreenMap);
            const SDL_Rect a{kNextTurnBtn.x0, kNextTurnBtn.y0,
                             kNextTurnBtn.x1 - kNextTurnBtn.x0 + 1,
                             kNextTurnBtn.y1 - kNextTurnBtn.y0 + 1};
            const SDL_Rect b{kNextTurnCont.x0, kNextTurnCont.y0,
                             kNextTurnCont.x1 - kNextTurnCont.x0 + 1,
                             kNextTurnCont.y1 - kNextTurnCont.y0 + 1};
            if (iconLib >= 0 &&
                blitShape(ren, kLibs[iconLib], kNextTurnShape, a.x, a.y) &&
                blitShape(ren, kLibs[iconLib], kNextTurnContShape, b.x, b.y)) {
                // art-backed: faces carry the vendor label art
            } else {  // honest degraded chrome, same rects
                SDL_SetRenderDrawColor(ren, 24, 48, 96, 255);
                SDL_RenderFillRect(ren, &a);
                SDL_RenderFillRect(ren, &b);
                SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
                SDL_RenderDrawRect(ren, &a);
                SDL_RenderDrawRect(ren, &b);
                txt.draw(ren, a.x + 10, a.y + 8, "NEXT TURN", true, kText);
                txt.draw(ren, b.x + 6, b.y + 8, "END TURN", true, kText);
            }
        }
        // 3) spin/zoom/toggle cluster (COSMOSWnd children ln223-414,
        //    SHAPEFRAMEs 8..18 -> 1starmap; DRAW cited, pan/zoom BEHAVIOUR is
        //    the named seam — CosmosView has no scroll model to drive).
        //    t425c TOGGLE-STATE WELL LAW [measured 900/900 bit-exact x4,
        //    scripts/t425c_toggle_state_law.py]: the four layer toggles blit
        //    their SHAPEFRAME with well idx242 -> idx80 (game.pal raw
        //    (22,6,14) = conv (89,24,56) maroon) when their layer is ON, raw
        //    navy when OFF. The spin/zoom row is NOT state-painted (negative
        //    control: the same swap degrades it 74.6% -> 21.5%).
        {
            const int iconLib = libFor(kScreenMap);
            // tP15-HOTFACE-MAP: the pointer position for the hot-face test, read
            // at paint time exactly as the system-console leg (ui.cpp
            // tP14-HOTFACE) and the ship-design tab leg do — the vendor's
            // TRIGGER is the window-under-mouse global (DAT_0007d35e vs each
            // record's [win+0x41], dispatch 0x317d4), not any game state.
            int hfmx = 0, hfmy = 0;
            SDL_GetMouseState(&hfmx, &hfmy);
            for (int i = 0; i < kMapCtlCount; i++) {
                const MapControl& mc = kMapCtl[i];
                SDL_Rect r{mc.rect.x0, mc.rect.y0,
                           mc.rect.x1 - mc.rect.x0 + 1,
                           mc.rect.y1 - mc.rect.y0 + 1};
                bool on = false;
                switch (MapCtl(i)) {
                    case MapCtl::TogLanes: on = lanesOn; break;
                    case MapCtl::TogEmpire: on = empireOn; break;
                    case MapCtl::TogShips: on = shipsOn; break;
                    case MapCtl::TogColonies: on = coloniesOn; break;
                    default: on = false; break;
                }
                const bool isToggle = i >= int(MapCtl::TogLanes);
                // tP15-HOTFACE-MAP (_wip_tP15HOTMAP F13..F16): the control under
                // the pointer takes the hot well. TYPE-25 with its layer ON ->
                // 202 (witnessed on the console's TOGGRID, t338 f27/28, class
                // transfer); state OFF — the TYPE-25 OFF case AND the seven
                // TYPE-0 spin/zoom records, which have no BUTTONSTATE at all ->
                // 150 (OFF+hover DIRECTLY witnessed on TOGSHIPS, t434b f10:
                // maroon 708 -> teal 637 with the white arrow inside the rect).
                // mapCtlWellIdx holds the table so the pin tests the function.
                const bool hot = inRect(mc.rect, Pt{hfmx, hfmy});
                const int well = mapCtlWellIdx(isToggle && on, hot);
                const bool painted =
                    iconLib >= 0 &&
                    blitShapePalSwap(ren, kLibs[iconLib], mc.shapeFrame, r.x,
                                     r.y, kToggleWellIdx, well);
                if (!painted) {
                    SDL_SetRenderDrawColor(ren, 40, 40, 56, 255);
                    SDL_RenderFillRect(ren, &r);
                    SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
                    SDL_RenderDrawRect(ren, &r);
                }
            }
        }
        // 4) RACECONTROLS strip 474,442-632,472 (SHAPEFRAME 19 = 1starmap
        //    k19 158x30; MEASURED slot-1 square 479,448-495,465 == table).
        //    t425b: slots paint their OWN vendor FACE (family law
        //    mapchrome.h: visible = outlined member, filtered = grey member),
        //    coloured through game.pal by blitShape. The t425 "runtime ramp"
        //    seam was REFUTED (docs/re/_wip_t425.md F3): the faces decode fine
        //    in the static palette; cycle 1 had compared refcap pixels against
        //    the RAW 6-bit table and had measured the toggle-button row (the
        //    strip is at png rows 482..512, outside the 640x480 shot).
        {
            const int iconLib = libFor(kScreenMap);
            if (!(iconLib >= 0 && blitShape(ren, kLibs[iconLib],
                                            kRaceControlsShape,
                                            kRaceControlsFrame.x0,
                                            kRaceControlsFrame.y0))) {
                SDL_Rect f{kRaceControlsFrame.x0, kRaceControlsFrame.y0,
                           kRaceControlsFrame.x1 - kRaceControlsFrame.x0 + 1,
                           kRaceControlsFrame.y1 - kRaceControlsFrame.y0 + 1};
                SDL_SetRenderDrawColor(ren, 20, 20, 28, 255);
                SDL_RenderFillRect(ren, &f);
                SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
                SDL_RenderDrawRect(ren, &f);
            }
            for (int i = 0; i < 7; i++) {
                const RaceSlot& rs = kRaceSlots[i];
                SDL_Rect r{rs.rect.x0, rs.rect.y0,
                           rs.rect.x1 - rs.rect.x0 + 1,
                           rs.rect.y1 - rs.rect.y0 + 1};
                const bool visible = (raceVisibleMask & (1u << i)) != 0u;
                // tP19d-RACESLOT-RACEORDER (docs/re/_wip_tP18RACECTRL.md
                // F12/F13/F14): the family this slot paints is chosen by the
                // slot's race COLOUR BYTE, not by the slot index — vendor
                // 0x32000 stores control[i].shapeframe = 20 + 5*race_row(i)[+2]
                // (measured: row+2 = [0,1,6,2,2,0,0] with the count word 4, and
                // the live strip paints families [20,25,50,30] in slot order,
                // tP18 F6). Slots at or beyond the race count never get a frame
                // word written, so they render the +4 grey member — which is
                // byte-identical for all seven families, hence grey regardless.
                const int cbyte = i < raceSlotCount ? int(raceColour[i]) : -1;
                // tP18-HOTFACE-RACECONTROLS (docs/re/_wip_tP18RACECTRL.md F2/F4/
                // F5) + tP19f (docs/re/_wip_tP19FCLICK.md F5/F6): the vendor
                // swaps this slot's face to its family's BRIGHT member while the
                // pointer is inside the slot rect. tP19f CORRECTS the "and ONLY
                // for a visible slot" half: the vendor's hover bit (control bit1,
                // set by fn 0x31f30) is gated on bit0 = the slot being within the
                // RACE COUNT, and says nothing about the shown/hidden bit2, so a
                // FILTERED slot still brightens under the pointer (+1 instead of
                // +0). The +4 grey member belongs to bit0 CLEAR only, which no
                // click can produce. Read at paint time like the map-control and
                // system-console legs: the TRIGGER is the pointer.
                int hfx = 0, hfy = 0;
                SDL_GetMouseState(&hfx, &hfy);
                const bool hot = i < raceSlotCount && inRect(rs.rect, Pt{hfx, hfy});
                const int face = raceSlotFace(i, visible, hot, cbyte,
                                              raceSlotCount);
                if (iconLib >= 0 &&
                    blitShapeScaleF(ren, kLibs[iconLib], face, r.x, r.y, 1.0))
                    continue;
                // DEGRADED (data-less clone path, publish law): CVD-safe
                // kOwnerRgb fill. STILL keyed by SLOT index, deliberately:
                // kOwnerRgb is the port's own searched CVD-safe set indexed by
                // OWNER (layout.h), not the vendor's 0x10+4*colour-byte ramp, so
                // keying it by cbyte would mix two unrelated colour systems.
                // Mapping the port's owner palette through the vendor colour byte
                // is a separate question (it would move star tints and fleet pips
                // too) — named seam in docs/re/_wip_tP18RACECTRL.md F14(5b), NOT
                // done here. tP19f F6: the vendor's shown/hidden difference is the
                // 72-px white RING on the +2/+3 members, not a darkening, so a
                // filtered slot keeps its FULL owner colour here and only a race
                // outside the race count renders grey (the +4 member's idx0/idx6).
                RGB c = i < raceSlotCount ? kOwnerRgb[i] : RGB{0, 0, 0};
                SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                SDL_RenderFillRect(ren, &r);
                // The border carries the shown/hidden state, because that is what
                // the art carries: the shown members add 72 px of game.pal idx103
                // = (190,255,255) OUTSIDE the 17x17 rect, the hidden-but-dealt
                // members add nothing, and the out-of-count grey member is
                // idx0 (0,0,0) + idx6 (97,97,97). The port has no ±1 margin here,
                // so the ring is drawn ON the rect edge — an approximation of the
                // ring's presence, which is the signal, not its position.
                const RGB ring = visible
                    ? RGB{190, 255, 255}
                    : (i < raceSlotCount ? c : RGB{97, 97, 97});
                SDL_SetRenderDrawColor(ren, ring.r, ring.g, ring.b, 255);
                SDL_RenderDrawRect(ren, &r);
            }
        }
        // Selection info (PORT SEAM: the vendor shows a colony panel here,
        // unmapped; a single dim line inside the cosmos interior).
        if (selected >= 0) {
            const auto& s = camp.galaxy().stars[selected];
            std::string info = s.name + "  (" + std::to_string(s.planets.size()) + " planets)";
            int o = camp.starOwner(selected);
            info += o == ag::kPlayer ? "  [yours]" : (o > 0 ? "  [owner " + std::to_string(o) + "]" : "  [neutral]");
            txt.draw(ren, kCosmosWnd.x0 + 6, kCosmosWnd.y1 - 16, info, false, kDim);
        }
        if (camp.over()) {
            txt.draw(ren, kCosmosWnd.x0 + 6, kCosmosWnd.y1 - 34,
                     std::string("VICTORY: ") + ag::victoryName(camp.victory()),
                     true, kText);
        }
        } else {
            // ---- opened screen: cited frame + title, content = seams ----
            // Title strip geometry: STATUSWND/INTELSCREEN-family windows put
            // the header at y0..(interior y0 - 12); interior = the child
            // list rect. Ship it per screen (statuslaw.h rects).
            Rect hdr, interior;
            switch (screen) {
                case kScreenStatus: hdr = Rect{kStatusWnd.x0, kStatusWnd.y0, kStatusWnd.x1, 34};
                                    interior = kStatPlanLst; break;
                case kScreenIntel:  hdr = kIntelScreen; interior = kIntelList; break;
                case kScreenFleet:  hdr = Rect{kFleetWnd.x0, kFleetWnd.y0, kFleetWnd.x1, 34};
                                    interior = Rect{7, 46, 632, 472}; break;
                case kScreenResearch: hdr = Rect{kResWin.x0, kResWin.y0, kResWin.x1, 34};
                                      interior = kResWin; break;
                case kScreenPlanet:   hdr = Rect{};  // 17np k0 backdrop IS
                                       interior = kPlanetAllocRect; break;  // the frame
                case kScreenSystemView:  // t410: no TEXTITEM header (help
                    hdr = Rect{};          // batmode titles the screen
                    interior = kBatModeWnd;  // itself); the viewport frame is
                    break;                 // drawn by the content branch
                case kScreenShipDesign:
                    // tPLN2-5: SHIPDESSCREEN (windows.txt ln867-877) has NO
                    // TEXTITEM — the window IS the panel rect 7,114-476,472;
                    // the content branch draws the panel frame + the seven
                    // tab tiles, so no generic header/interior box.
                    hdr = Rect{};
                    interior = kShipDesignPanel;
                    break;
                case kScreenSpecies: hdr = Rect{};  // NO cited header: the
                                     interior = Rect{}; break;          // menu
                                                                        // is rows
                                                                        // over the
                                                                        // map
                default: hdr = Rect{7, 7, 632, 34}; interior = Rect{7, 46, 632, 472};
            }
            if (hdr.x1 > hdr.x0 && screen != kScreenStatus &&
                screen != kScreenResearch) {
                // t417b: the status header carries the CODE-DRAWN speckle +
                // ramp chrome painted above (statusbg.h law) — the vendor
                // shows NO tan header box there (t3 census: speckle + border
                // x7 only). tPF-11: the RESEARCH header is the same code-drawn
                // family (t252: speckle y8..36, no box, no rail title — the
                // header text is the species line drawn by the content arm).
                SDL_Rect hs{hdr.x0, hdr.y0, hdr.x1 - hdr.x0 + 1,
                            hdr.y1 - hdr.y0 + 1};
                SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
                SDL_RenderDrawRect(ren, &hs);
                // t402: on the status screen the HEADER is the static.txt
                // #151 string (t246/t249 law), drawn centred below — the
                // generic rail-label title would collide with it.
                if (screen != kScreenStatus && screen != kScreenResearch)
                    txt.draw(ren, hs.x + 8, hs.y + 6, screenTitle(screen), true,
                             kText);
            }
            if (screen != kScreenSpecies && screen != kScreenPlanet &&
                screen != kScreenSystemView && screen != kScreenStatus &&
                screen != kScreenResearch && screen != kScreenShipDesign) {
                // t406: the planet screen's frame IS the 17np k0 backdrop
                // (outer frame measured on the decode) — no vector overlay.
                // t410: the system view draws its own viewport frame.
                // t417b: the status screen's frame IS the code-drawn border
                // x7 (33,56,57) + perimeter bands (statusbg.h) — the grey
                // kLane box at 7,46-632,472 is the port's own invention.
                SDL_Rect is{interior.x0, interior.y0,
                            interior.x1 - interior.x0 + 1, interior.y1 - interior.y0 + 1};
                SDL_SetRenderDrawColor(ren, kLane.r, kLane.g, kLane.b, 255);
                SDL_RenderDrawRect(ren, &is);
            }
            // t409 SPECIES MENU (state 7) CONTENT (ui/speciesmenu.h law):
            // the slot-0 window is the static.txt #11 header ("3 of 3
            // Species Known" — t252 live), the six rows below it are the
            // KNOWN species: dip-header name in the owner colour + the
            // raceflag.shp face (specnum-indexed, t400 §2), or static.txt
            // #12 "Extinct" when the owner holds no stars (t252: extinct
            // rows highlight only). Rows are msg 1 p1 13 (NEGSCREEN) — no
            // chrome in the port, so clicks stay inert (t388 known-set law)
            // and the seam prints. The Intelligence item below (STATE "1 7")
            // is drawn by the rail loop.
            if (screen == kScreenSpecies) {
                const std::string hdr = speciesMenuHeader(camp);
                {
                    const int w = txt.width(hdr, false);
                    txt.draw(ren, kRaceRows[0].x0 +
                                 ((kRaceRows[0].x1 - kRaceRows[0].x0 + 1 - w) / 2),
                             kRaceRows[0].y0 + 8, hdr, false, kText);
                }
                const auto rows = speciesMenuRows(camp, roster);
                for (size_t i = 0; i < rows.size() && i + 1 < 7; i++) {
                    const Rect& slot = kRaceRows[i + 1];
                    // POPULATED-ROW FILL [measured t252 F4]: flat navy
                    // (8,32,49) at 91-94% of the slot — the well texture the
                    // backdrop painted under known rows is COVERED here
                    // (empty slots keep it; the vendor paints none there).
                    // The grey 1px SDL outline the port drew is DELETED —
                    // the vendor row has no outline (t252 census: the slot
                    // census is flat navy + ink, no grey family).
                    SDL_Rect rr{slot.x0, slot.y0, slot.x1 - slot.x0 + 1,
                                slot.y1 - slot.y0 + 1};
                    SDL_SetRenderDrawColor(ren, kStatusWellNavy.r,
                                           kStatusWellNavy.g,
                                           kStatusWellNavy.b, 255);
                    SDL_RenderFillRect(ren, &rr);
                    // flag face (raceflag.shp frame == specnum; refusal or
                    // human rows simply omit the face — honest). OFFSET
                    // [measured F7]: bbox x488..502 on every row == slot
                    // row-local (14,3), native 14x24.
                    const SpeciesRow& sr = rows[i];
                    if (sr.flagSpecnum >= 0 &&
                        sr.flagSpecnum < int(raceflagLib.count()))
                        blitShape(ren, raceflagLib, sr.flagSpecnum,
                                  slot.x0 + kSpeciesRowFlagDx,
                                  slot.y0 + kSpeciesRowFlagDy);
                    // NAME CENTRED [decisive F7]: bbox centre 553 ==
                    // (474+632)/2 for all three vendor rows (Orfa/Ungooma/
                    // Extinct); text rows y(rowTop+8)..(rowTop+17). The
                    // LEFT-aligned-after-flag reading was the port defect.
                    const std::string label =
                        sr.extinct ? std::string("Extinct")  // static #12
                                   : sr.name;
                    // ink: species colour per row; Extinct reads WHITE
                    // [measured F7: (255,255,255) on the extinct row].
                    SDL_Color c = sr.extinct ? kText
                                             : toSdl(kOwnerRgb[sr.owner % 7]);
                    const int w = txt.width(label, false);
                    txt.draw(ren, slot.x0 +
                                 ((slot.x1 - slot.x0 + 1 - w) / 2),
                             slot.y0 + 8, label, false, c);
                }
                if (rows.empty()) {
                    // no known species: the header well alone is the vendor
                    // reading; the dim line sits in slot 1's well.
                    txt.draw(ren, kRaceRows[1].x0 +
                                 ((kRaceRows[1].x1 - kRaceRows[1].x0 + 1 -
                                   txt.width("no species known", false)) / 2),
                             kRaceRows[1].y0 + 8, "no species known", false,
                             kDim);
                }
            } else if (screen == kScreenStatus) {
                // ---- t402 PLANETS LIST (D11 "wrong and unusable" FIXED).
                // Law: ui/statuslist.h (row assembly 0x50647..0x5091f cited
                // instruction-exact; word tables content-anchored; pitch 112
                // + three rows MEASURED on the t3 capture; membership t249).
                const auto all = statusPlanets(camp, ag::kPlayer);
                const auto win = statusWindow(all, statusScroll);
                // Header (static.txt #151 via planetwin; owner display name
                // from the species roster, fallback "Player").
                std::string owner = "Player";
                if (roster) {
                    const int ps = camp.playerSpecies();
                    if (ps >= 0 && ps < int(roster->size()) &&
                        !roster->at(size_t(ps)).dipName.empty())
                        owner = roster->at(size_t(ps)).dipName;
                }
                const auto hdr = statusHeaderFor(camp, ag::kPlayer);
                const std::string htxt =
                    formatPlanetHeader(owner, hdr.planets, hdr.systems);
                {
                    // t417b MEASURED (F2/F5): the vendor header title is
                    // GREEN (0,170,82) at text rows y20..26 — centred.
                    const int w = txt.width(htxt, true);
                    txt.draw(ren, kStatusWnd.x0 +
                                 ((kStatusWnd.x1 - kStatusWnd.x0 + 1 - w) / 2),
                             18, htxt, true, SDL_Color{0, 170, 82, 255});
                }
                // Scroll arrows (PORT triangles; the vendor arrow GLYPH art
                // is uncited — honest vector). Box rects t405-measured; the
                // well fill is the F4 navy (8,32,49), NOT the k0 idx-242
                // navy (12,32,48) — that colour is the fingerprint of the
                // never-painted backdrop record (F1).
                for (const auto& ar : {kStatusArrowUp, kStatusArrowDown}) {
                    SDL_Rect rr{ar.x0, ar.y0, ar.x1 - ar.x0 + 1,
                                ar.y1 - ar.y0 + 1};
                    SDL_SetRenderDrawColor(ren, kStatusWellNavy.r,
                                           kStatusWellNavy.g,
                                           kStatusWellNavy.b, 255);
                    SDL_RenderFillRect(ren, &rr);
                    SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);
                    const int cx = (ar.x0 + ar.x1) / 2, cy = (ar.y0 + ar.y1) / 2;
                    const bool up = (&ar == &kStatusArrowUp);
                    SDL_RenderDrawLine(ren, cx - 6, cy + (up ? 3 : -3),
                                       cx + 6, cy + (up ? 3 : -3));
                    SDL_RenderDrawLine(ren, cx, cy + (up ? -4 : 4),
                                       cx, cy + (up ? 3 : -3));
                }
                // Rows (pitch kStatusRowPitch from kStatusRowsTop).
                const int planetLibIdx = 4;  // planets.shp (kLibFiles order)
                const int sunLibIdx = 7;     // suns.shp (t427)
                for (size_t i = 0; i < win.size(); i++) {
                    const auto& key = win[i];
                    const auto& s = camp.galaxy().stars[key.star];
                    const int y = kStatusRowsTop + int(i) * kStatusRowPitch;
                    // t427 SELECTION LAW [measured]: the vendor marks the
                    // selected row by line-1 TEXT COLOUR (white vs green),
                    // NOT a marker rect — the t417b flat (255,0,0) capsule
                    // was fitted to the SUN ART's upper-left arc (rows 1/2
                    // red px below x185 = ZERO; docs/re/_wip_t427.md F6).
                    // Capsule DELETED.
                    // NO row frame [F4 measured]: the vendor interior is
                    // black with ZERO separator lines (hline scan y100..470
                    // = none). The t402 navy fill + outline painted over the
                    // never-painted k0 grid they were fitted to.
                    // t427 BLIT #1 SUN (row painter 0x50525..0x5053a: lib
                    // suns.shp, selector = raw star type; 2x scale per the
                    // measured 130-px drawn sun vs 61-px record; centre
                    // MEASURED x80 y=row+64).
                    if (sunLibIdx < 8 && kLibs[sunLibIdx].count() > 0) {
                        const int sel = statusSunSelector(s.type);
                        if (sel >= 0 && sel < int(kLibs[sunLibIdx].count())) {
                        // tA1: suns content dims ARE the measured drawn
                        // size (k1 bbox 130x127 == measured 130x126 sun);
                        // NATIVE blit at centre+(L,T), no 2x.
                        const auto& sr = kLibs[sunLibIdx].record(sel);
                        dimsCheck(("row" + std::to_string(i) + "-sun").c_str(),
                                  int(sr.width), int(sr.height),
                                  kStatusSunCx + int(sr.left),
                                  y + kStatusSunCy + int(sr.top));
                        blitShape(ren, kLibs[sunLibIdx], sel,
                                  kStatusSunCx + sr.left,
                                  y + kStatusSunCy + sr.top);
                        }
                    }
                    // t427 BLIT #3 FLAG (raceflag.shp, slot [0x6fd84]=32
                    // measured; vendor paints it for owned rows — our list
                    // membership is owner-law (t249), so EVERY row qualifies
                    // for the local player). Palette-ramp tint is seam
                    // T427-D; native record colours.
                    {
                        const int fps = camp.playerSpecies();
                        if (fps >= 0 && fps < int(raceflagLib.count()))
                            blitShape(ren, raceflagLib, fps,
                                      kStatusFlagX, y + kStatusFlagY);
                    }
                    // t427 BLIT #2 PLANET (0x50565..0x50592: planets.shp,
                    // selector 5*type + size — the same +0x16/+0x14 words
                    // the row string reads; 2x scale, centre MEASURED
                    // x215 y=row+53 on the t3 capture).
                    const auto& ps = camp.planetAt(key.star);
                    const int sizeIdx = ag::Campaign::sizeClassFor(ps.surfaceCells);
                    const int typeIdx = ps.terrainRow;
                    const int prec = statusPlanetSelector(typeIdx, sizeIdx);
                    if (planetLibIdx < 8 && kLibs[planetLibIdx].count() == 55 &&
                        prec >= 0) {
                        // tA1: content bbox == drawn size (k3 bbox 71x71 ==
                        // the measured ~70px Large planet); NATIVE, no 2x.
                        const auto& r = kLibs[planetLibIdx].record(prec);
                        dimsCheck(("row" + std::to_string(i) + "-planet").c_str(),
                                  int(r.width), int(r.height),
                                  kStatusPlanetCx + int(r.left),
                                  y + kStatusPlanetCy + int(r.top));
                        blitShape(ren, kLibs[planetLibIdx], prec,
                                  kStatusPlanetCx + r.left,
                                  y + kStatusPlanetCy + r.top);
                    }
                    // line 1 + line 2 (the cited assembly)
                    std::string pname = s.name;
                    if (key.planetIndex < int(s.planets.size()))
                        pname = s.planets[key.planetIndex].name;
                    const std::string l1 = statusLine1(pname, sizeIdx, typeIdx);
                    std::string l2;
                    const auto cw0 = camp.channelWordsFor(key.star);
                    const int pend = camp.pendingItemFor(key.star);
                    if (pend < 0) {
                        l2 = statusLine2NoProject(
                            int(camp.planetAt(key.star).pop) ==
                            camp.usedPopFor(key.star));
                    } else if (const auto* pi = camp.planetItem(pend)) {
                        // IND word = channelWordsFor().ind (the cited
                        // +0x44 analog, incl. the Hyperpower leg).
                        // tSYSSCR-14: the vendor status row 0x3dd8b calls
                        // FUN_0x394d8 with edx=[PL+0x52] (the pending slot),
                        // so the Automation x3 leg applies to the row's day
                        // count too.
                        l2 = statusLine2(pi->name,
                                         statusDays(ag::buildCostWord(
                                                        pi->cost, pend),
                                                    camp.buildAccFor(key.star),
                                                    cw0.ind),
                                         (pi->flags & 0x2) != 0);
                    } else {
                        l2 = "Building ???";  // refuse-not-crash
                    }
                    // t417b MEASURED (F5 row-0 column census): the vendor's
                    // planet-name text starts x288 (green cluster x288..341;
                    // the cyan x190..260 cluster is the SYSTEM name — the
                    // port folds system+planet into one line1). The old 200
                    // landed inside the system-name zone.
                    const int tx = 288;
                    // t427 SELECTION LAW [measured]: line1 WHITE on the
                    // selected row, GREEN (0,170,82) otherwise.
                    txt.draw(ren, tx, y + 14, l1, true,
                             statusScroll + int(i) == statusSel
                                 ? toSdl(kStatusLine1Sel)
                                 : toSdl(kStatusLine1Norm));
                    txt.draw(ren, tx, y + 40, l2, false, kDim);
                    // t427 POP PIP GRID [measured F6]: 10 cols x 4 rows,
                    // pitch 5 at x498, y = rowTop+50 (bands measured
                    // y107..124 on row 0 = row-rel 50..67), red family.
                    // Replaces the t417b 10-band strip at x428 (wrong
                    // column AND wrong shape).
                    const auto bands = camp.popBandsFor(key.star);
                    for (size_t b = 0; b < bands.size(); b++) {
                        int px0, py0;
                        if (!statusPipAt(int(b), y, px0, py0)) break;
                        const SDL_Color c = bands[b] == 1
                                              ? SDL_Color{200, 60, 60, 255}
                                              : bands[b] == 2
                                              ? SDL_Color{200, 180, 60, 255}
                                              : SDL_Color{60, 120, 90, 255};
                        SDL_Rect px{px0, py0, 2, 2};
                        SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                        SDL_RenderFillRect(ren, &px);
                    }
                    // gauges RES/IND/PRO selectors as numbers (content law;
                    // the dot-ladder art is the state-17 panel's, seam)
                    const auto cw = camp.channelWordsFor(key.star);
                    char gbuf[64];
                    std::snprintf(gbuf, sizeof(gbuf), "RES %d  IND %d  PRO %d",
                                  gaugeSelector(cw.res), gaugeSelector(cw.ind),
                                  prosSelector(cw.pros));
                    txt.draw(ren, tx, y + 84, gbuf, false, kDim);
                }
                if (win.empty())
                    txt.draw(ren, interior.x0 + 8, interior.y0 + 8,
                             "No planets owned", false, kDim);
            } else if (screen == kScreenPlanet) {
                // ---- t406 PLANET VIEW (state 17 PLANETALLOC) -------------
                // Composition cited windows.txt ln1486..1604 via planetwin.h;
                // readout law ui/planetview.h. The five TYPE-29 panels are
                // the windows.txt rects; PLBUILD is the PROJECT slot whose
                // click opens the PLANLIST (planet.txt info04).
                // tPL-V2: the planetViewFor debug readout is DELETED (it
                // overlapped orbital column 0); the strip block below paints
                // the vendor content instead.
                // ---- t428d FIELD STARFIELD (law ui/planetstrip.h) --------
                // Paint-body blit-1 [verified 0x3b9c0..0x3b9df]: 17np
                // record 4 (immediate selector $0x4) at screen (7,115) —
                // the 269-px navy/grey speckle UNDER everything else
                // (t428c registration 158/269 on witness B; the bright
                // mismatches are the strip/lattice overpaint). Painted
                // first so every later layer composes over it, matching
                // the vendor order (blit-1 precedes the grid loop and the
                // TYPE-29 child panels).
                if (kLibs[5].count() == 9)  // 17np.shp (kLibFiles order)
                    blitShape(ren, kLibs[5], kFieldRecord, kFieldBlitOrigin.x,
                              kFieldBlitOrigin.y);
                // ---- t428 STRIP ART (seed defect "top-row art missing") --
                // Law ui/planetstrip.h (docs/re/_wip_t428.md F5/F9): the
                // three gauge panels blit planres/planind/planpro record
                // selector[i] at the windows.txt rect origins (21 x 107x99
                // rect-fill census); PLPOP = the t263 pop-grid law at
                // (355,7); PLBUILD = project name + planitem k[item] thumb,
                // "No Project" when none. The grey-outline loop is DELETED
                // (the vendor strip is PHOTO ART, measured 1:1 on the t254
                // witness — witness B).
                {
                    const auto sp = stripPlanFor(camp, planetStar);
                    for (int gi = 0; gi < 3; gi++) {
                        const auto& gl = stripGaugeLibs[gi];
                        if (gl.count() == kStripGaugeRecords) {
                            // tPF-5 (D28 item 10): THE ANCHOR TERM. The vendor
                            // blit adds the record's signed bbox corner to the
                            // pushed screen x/y [verified raw bytes
                            // work/ascend_restored.bin FUN_0005caac
                            // 0x5cb61 dest_x=[entry+8]+x, 0x5cb6a
                            // dest_y=[entry+0xc]+y; entry = payload +
                            // [payload+8+8*sel] @0x5cb5b], so a caller that
                            // passes the windows.txt rect ORIGIN must add
                            // (L,T) itself — the same convention already used
                            // at the status-list sun/planet blits below
                            // (kStatusSunCx + sr.left) and ui.cpp:1748.
                            // planind is the first strip lib whose records are
                            // NOT full-bleed: bbox (0,T,107,99) with
                            // T in {23,20,11,5,1} by gauge level, so R/B pin
                            // the content to the rect's BOTTOM-RIGHT
                            // (x0+R=rect.x1, y0+T+H-1=rect.y1 for all 21).
                            // Dropping T painted every industry gauge 1..23 px
                            // too HIGH with a black band below — D28 item 10
                            // verbatim. planres/planpro are (0,0) so this term
                            // is a no-op there (scripts/tPF5_anchor_census.py).
                            const auto& gr = sp.gauges[gi];
                            const auto& grr = gl.record(gr.rec);
                            const Pt gp = stripGaugeBlitPos(gr.rect, grr.left,
                                                            grr.top);
                            // tPF-5 LAW LINE (once per (lib,rec) — witness
                            // cites the ANCHOR, not just the selector).
                            static std::set<std::pair<int, int>>
                                sLoggedStripAnchor;
                            if (!sLoggedStripAnchor.count(
                                    {gi, gr.rec})) {
                                sLoggedStripAnchor.insert({gi, gr.rec});
                                std::printf(
                                    "ui strip %s rec %d bbox(%d,%d) rect(%d,%d)"
                                    " blit(%d,%d)\n",
                                    kStripGaugeLibs[gi], gr.rec, grr.left,
                                    grr.top, gr.rect.x0, gr.rect.y0, gp.x,
                                    gp.y);
                                std::fflush(stdout);
                            }
                            blitShape(ren, gl, gr.rec, gp.x, gp.y);
                        }
                    }
                    // Pop grid: 17np k1/k2/k3 (index == selector, t254).
                    if (kLibs[5].count() == 9)  // 17np.shp (kLibFiles order)
                        for (const auto& pc : sp.popCells)
                            blitShape(ren, kLibs[5], pc.record, pc.pos.x,
                                      pc.pos.y);
                    // PLBUILD content — tPROJ-ETA (D38 item 2): the box law
                    // is ui/projbox.h (body 0x3cbb1..0x3d120): NAME always
                    // when ordered (0x3d096 name draw is UNGATED), PLUS the
                    // "%d day%s until completion" line (getter 38, plural
                    // pair 28/29) unless planitem FLAGS&0x20 (0x3cfc0 — the
                    // special one-shots only; this is what t428 witness B's
                    // "Scientist Takeover, no days line" frame actually was);
                    // "No Progress" on the IND<=0 sentinel; "Pick a Location"
                    // while a list pick awaits the tile click (0x3cf65);
                    // "No Project" idle. The planitem k[item] thumbnail stays
                    // (witness B). Vendor y-offsets of the two text lines are
                    // NOT statically resolved (F7) — name top / ETA bottom is
                    // a labelled port choice.
                    const Rect& pb = kPlanetPanels[4].rect;
                    const auto boxLines =
                        projectBoxLines(camp, planetStar, planetPick);
                    std::string pj = boxLines.empty() ? "?" : boxLines[0];
                    // tP9-SHOPART (playtest-9: box showed the Orbital Missile
                    // Base icon when project = Ship — planitem record 23 is
                    // NOT ship art). THE ITEM-23 SWAP AT THE BOX DRAW SITE
                    // (box body 0x3cbb1..0x3d120, docs/re/projbox.h law +
                    // _wip_t631SHIPLISTCAP3.md C10): helpers 0x3c84c/0x3c8b0
                    // swap the shape lib WORD[ds:0x6fd60 + 2*owner] for item
                    // 0x17 (rec 0 via the cell-less/item helper, hull class
                    // via the cell helper 0x3c968 BYTE[ship+0xaa]), and
                    // 0x3d08c/0x3d091 `cmp bl,0x17 / mov edi,0x8000` scale
                    // the 0x5d5a1 blit to 0.5 (SX/SY pair pushed 0x3d0e7/8;
                    // shp.md S29). Live witness: dbg-tSHIPLISTCAP3a1-
                    // 20261220-112517 stop scr15#0 (swapped lib magic "1.10"
                    // count 4, rec 0, scale word 0x8000, anchor law dest =
                    // rect + xoff + round(scale*L) verified to 0.5 px).
                    // EVIDENCE-ROLE: PRESENTATION only (box paint pass). The
                    // ARMED pick also draws art (0x3cf73 stores the armed
                    // item, 0x3cf51 leaves bx=0xffff -> item helper 0x3c84c).
                    // The box blit's own x/y push words (0x3d0fc/0x3d107)
                    // are NOT statically resolved — the centred placement
                    // below stays the labelled port choice; the SWAP +
                    // RECORD + SCALE are the measured law.
                    const auto bart =
                        ascend::ui::projectBoxArt(camp, planetStar,
                                                  planetPick);
                    const int boxOwner = camp.starOwner(planetStar);
                    const bool hullOk =
                        bart.hull && boxOwner >= 0 && boxOwner < 7 &&
                        smshipLibs[boxOwner].count() > 0 &&
                        bart.rec < smshipLibs[boxOwner].count();
                    if (hullOk) {
                        // 0.5-scale anchored blit of the OWNER's hull lib
                        // (tSYS2-SHIPART owner-keyed smshipLibs).
                        const auto& hr =
                            smshipLibs[boxOwner].record(bart.rec);
                        blitShapeScaleF(ren, smshipLibs[boxOwner], bart.rec,
                                        (pb.x0 + pb.x1) / 2 -
                                            int(hr.width * 0.5) / 2,
                                        pb.y0 + 30, 0.5);
                    } else if (planitemLib.count() == 40 && bart.rec >= 0 &&
                               bart.rec < 40) {
                        const auto& tr = planitemLib.record(bart.rec);
                        blitShape(ren, planitemLib, bart.rec,
                                  (pb.x0 + pb.x1) / 2 - int(tr.width) / 2,
                                  pb.y0 + 30);
                    }
                    txt.draw(ren,
                             (pb.x0 + pb.x1) / 2 - txt.width(pj, true) / 2,
                             pb.y0 + 10, pj, true, kText);
                    // tPROJ-NONE F9: line-2 anchor is CITED, not a guess —
                    // draw1 ebx=0x50 (armed/ordered, 0x3d133) or ebx=0x19
                    // (idle no-pop pair, 0x3d162), added to the rect y0 by
                    // 0x2f8a0's rect copy (0x2f935..0x2f94f). The vendor
                    // draws line 2 FIRST then line 1 (fall-through 0x3d186);
                    // order is irrelevant for opaque text.
                    if (boxLines.size() > 1) {
                        const std::string& ln2 = boxLines[1];
                        const int y2 =
                            projectBoxLine2Y(camp, planetStar, planetPick);
                        txt.draw(ren, (pb.x0 + pb.x1) / 2 -
                                           txt.width(ln2, true) / 2,
                                 pb.y0 + (y2 > 0 ? y2 : 80), ln2, true,
                                 kText);
                        // Witness line (once per rendered string).
                        static std::set<std::string> sLoggedEta;
                        if (!sLoggedEta.count(ln2)) {
                            sLoggedEta.insert(ln2);
                            std::printf("ui planet projectbox \"%s\"\n",
                                        ln2.c_str());
                            std::fflush(stdout);
                        }
                    }
                }

                // ---- t418b SURFACE TILE GRID (D15 "no planet visible") ---
                // Laws ui/planetview.h + docs/re/_wip_t418.md F1/F2/F3/F4/F5:
                // the disc = planal[terrainRow].record(sizeIdx) [inferred F4
                // seam, dims ladder cited], tiles = the 15-row diamond grid
                // (F1) at F2 positions, structure art = planitem k[item] (F5).
                const auto& psv = camp.planetAt(planetStar >= 0 ? planetStar : 0);
                const int psize = planetStar >= 0
                                      ? ag::Campaign::sizeClassFor(psv.surfaceCells)
                                      : -1;
                const auto& ptt = camp.terrainTables();
                if (planetStar >= 0 && psize >= 0) {
                    // Grid bbox centre (F2 lattice over the VALID cells).
                    int minx = 1 << 30, maxx = -(1 << 30), miny = 1 << 30,
                        maxy = -(1 << 30);
                    for (int row = 0; row < 15; row++)
                        for (int col = ptt.rowOffset[psize][row];
                             col < ptt.rowOffset[psize][row] +
                                   ptt.rowWidth[psize][row]; col++) {
                            const Pt c = tileCenter(psize, row, col);
                            minx = std::min(minx, c.x - 34);
                            maxx = std::max(maxx, c.x + 34);
                            miny = std::min(miny, c.y - 17);
                            maxy = std::max(maxy, c.y + 17);
                        }
                    const int gcx = (minx + maxx) / 2, gcy = (miny + maxy) / 2;
                    // THE PLANET PICTURE under the grid (F4 [inferred]:
                    // terrainRow picks the lib, sizeIdx the rung).
                    const int trow = psv.terrainRow;
                    // tGREY-1 DISC-SOURCE LAYER: the vendor overlay filler
                    // 0x62d15 maps the ACTUAL screen under the diamond
                    // (dst := TABLE[idx][dst], tPF-3e F15/F18). The port
                    // keeps the decoded disc record as that source: screen
                    // (px,py) == buffer (px-(bx+rec.left), py-(by+rec.top))
                    // per the blitShape anchor law; skipped/unwritten px and
                    // px outside the record read 0 (the field under the disc).
                    std::vector<uint8_t> discPix;
                    int dbx = 0, dby = 0, dLeft = 0, dTop = 0, dW = 0, dH = 0;
                    if (trow >= 0 && trow < 11 && planalLibs[trow].count() == 5) {
                        const auto& dr = planalLibs[trow].record(psize);
                        blitShape(ren, planalLibs[trow], psize,
                                  gcx - int(dr.width) / 2,
                                  gcy - int(dr.height) / 2);
                        dLeft = dr.left; dTop = dr.top;
                        dW = int(dr.width); dH = int(dr.height);
                        dbx = gcx - int(dr.width) / 2;
                        dby = gcy - int(dr.height) / 2;
                        discPix.assign(size_t(dr.width) * size_t(dr.height), 0);
                        planalLibs[trow].decode(psize, discPix);
                    }
                    // Tiles (F1 valid cells). tGREY-1: PASS 1 (per-cell
                    // filledDiamond pal-150) is DELETED — no per-cell fill
                    // exists in the vendor paint fn (see the filledDiamond
                    // retraction above; D37 item 3 "still grey around the
                    // non-adjacent tiles — should be seeing planet"). The
                    // planet picture above IS the tile field; the vendor
                    // paints ONLY the overlay diamond per cell (pass 3).
                    // PASS 2 DELETED (tPL-V1g, D34 "still drawing the larger
                    // grey squares around them, where it shouldn't be"). The
                    // tPF-3b F11 KEEP was a MISREAD of its own witness: the
                    // 28/28 full-boundary score ran on t254, a FULLY BUILT
                    // planet where every tile's structure sprite draws its own
                    // diamond base plate — plate edges coincide with the tile
                    // boundary, so that capture CANNOT separate a vector pass
                    // from sprite art (F11 itself concluded the lines "must
                    // come from elsewhere"). The discriminating witness is the
                    // user's vendor refcap scratchpad/planet-screen-iter-433-v-
                    // original.png (SPARSE planet): pip-only non-adjacent tiles
                    // score 0/196 pen px on the full-boundary path and 0/196 on
                    // the inset path (12 pip cells, lattice pitch 43.5x21.5 =
                    // 1.28x scale; scripts/tplv1g_refcap_probe.py). The paint
                    // fn has exactly three 0x5bf71 sites — inset 0x3bd1d, tiny
                    // 0x3be13, and the HOVER-only full diamond 0x3bec4 — so the
                    // vendor draws NO per-tile full-boundary vector line. The
                    // default class pen pal 12 = conv(202,202,202) GREY is what
                    // the user named. tileEdgePaletteIndex stays as the pass-3
                    // pen law (0x3bbd6..0x3bc52).
                    // PASS 3: tPF-3b/3c/3e THE TILE OVERLAY (D28 P2 "coloured
                    // squares when adjacent to a structure, SMALLER when not").
                    // The vendor's overlay pass calls the placement checker with
                    // ITEM ARG 0xff (mov edx,0xff @0x3c2c7) and picks the SIZE
                    // from the return: legal -> INSET 64x32 (0x3bc5b, half-
                    // extents 32,16), illegal -> TINY 12x6 (0x3bd4d, 6,3), lines
                    // in the class colour (pen EDI, F9 — NOT the grey ramp).
                    // FILL (tPF-3e F15..F18, supersedes the tPF-3c "tiny solid
                    // class colour" stopgap): the filler 0x62d15 TRANSLATES the
                    // pixels already under the polygon, dst[i] := TABLE[idx]
                    // [dst[i]] (interior 0x63015..0x63026), MAP = [ds:0x48c33]
                    // +idx*0x100 pushed as arg4 (0x3be31..0x3be4b). The seven
                    // 256-byte tables are byte-stable 60/60 banked saves (F16)
                    // and ride in ui/rampfill_law.h; the index is the LADDER
                    // over the cell class byte (tileOverlayFillIndex, F17),
                    // never the class colour, and never 0 — the fill-skip tests
                    // 0x3bd31/0x3be2a never fire here, class 0 included (its
                    // TABLE7 maps dark->dark). Port source set (F18): the
                    // overlay's own outline pixels (pen index) + the pass-1
                    // fill (pal 150) everywhere else — the diamond is strictly
                    // inside the cell and structure art blits AFTER. Class pens
                    // are FIXED POINTS of their own table (T7[0]=0, T8[117]=
                    // 117, T9[146]=146, T10[255]=255), which is why the vendor
                    // screen still shows crisp class-coloured lines after the
                    // map (F18); the line pass below redraws them. SEAM: the
                    // +0x18b bit0 gate (0x3bbc3) is always-on in the port —
                    // ctor 0x3a7cf sets it at construction (TPF3-A closed).
                    for (int row = 0; row < 15; row++)
                        for (int col = ptt.rowOffset[psize][row];
                             col < ptt.rowOffset[psize][row] +
                                   ptt.rowWidth[psize][row]; col++) {
                            const int cell = gridCellFor(ptt, psize, row, col);
                            if (cell < 0) continue;
                            const Pt c = tileCenter(psize, row, col);
                            const int cls = cell < int(psv.cellClasses.size())
                                                ? psv.cellClasses[cell] : 1;
                            const uint32_t ea = chromePaletteArgb(
                                tileEdgePaletteIndex(cls));
                            SDL_SetRenderDrawColor(
                                ren, (ea >> 16) & 0xFF, (ea >> 8) & 0xFF,
                                ea & 0xFF, 255);
                            const bool inset =
                                tileOverlayInset(camp, planetStar, cell);
                            const TileHalfExtents he =
                                tileOverlayHalfExtents(inset);
                            // VENDOR ORDER (0x3bd1d line loop, THEN 0x3be2a
                            // fill) as ONE pass (F19): the filler reads what
                            // the line loop drew, and every class pen is a
                            // FIXED POINT of its ladder table, so "draw pen,
                            // then map" == "edge pixels keep the pen colour,
                            // interior pixels take TABLE[idx][150]" (the
                            // pass-1 screen value; the diamond is strictly
                            // inside the cell, structure art blits AFTER).
                            // EDGE SET = the four diamond edges rasterised by
                            // OUR OWN Bresenham (deterministic; the vendor's
                            // raster may differ by 1 px mid-edge — named seam,
                            // 1-step ramp difference). No SDL line draw here:
                            // mapping the pen pixel back IS the line.
                            if (const uint8_t* rmap = rampFillRow(
                                    tileOverlayFillIndex(cls))) {
                                const int penIdx = tileEdgePaletteIndex(cls);
                                // Mark the edge pixels in a bbox-sized set.
                                const int w = 2 * he.left + 1;
                                const int hgt = he.top + he.bottom + 1;
                                std::vector<char> edge(
                                    size_t(w) * size_t(hgt), 0);
                                auto mark = [&](int ax, int ay, int bx,
                                                int by) {
                                    // Integer Bresenham, inclusive endpoints
                                    // (dx/dy in cell-relative coords).
                                    const int ddx = abs(bx - ax),
                                              ddy = -abs(by - ay);
                                    const int sx = ax < bx ? 1 : -1,
                                              sy = ay < by ? 1 : -1;
                                    int err = ddx + ddy;
                                    for (;;) {
                                        if (ax >= -he.left &&
                                            ax <= he.right &&
                                            ay >= -he.top &&
                                            ay <= he.bottom)
                                            edge[size_t(ay + he.top) *
                                                     size_t(w) +
                                                 size_t(ax + he.left)] = 1;
                                        if (ax == bx && ay == by) break;
                                        const int e2 = 2 * err;
                                        if (e2 >= ddy) { err += ddy; ax += sx; }
                                        if (e2 <= ddx) { err += ddx; ay += sy; }
                                    }
                                };
                                mark(0, -he.top, -he.left, 0);
                                mark(-he.left, 0, 0, he.bottom);
                                mark(0, he.bottom, he.right, 0);
                                mark(he.right, 0, 0, -he.top);
                                for (int y = c.y - he.top; y <= c.y + he.bottom;
                                     ++y) {
                                    const int dy =
                                        y < c.y ? c.y - y : y - c.y;
                                    const int span =
                                        he.left * (he.top - dy) / he.top;
                                    for (int x = c.x - span; x <= c.x + span;
                                         ++x) {
                                    // tGREY-1: the interior SOURCE is the
                                    // actual screen under the diamond = the
                                    // disc record pixel (vendor filler reads
                                    // the screen, tPF-3e F15; NOT the deleted
                                    // pass-1 constant 150).
                                    int dsrc = 0;
                                    const int sx = x - (dbx + dLeft);
                                    const int sy = y - (dby + dTop);
                                    if (sx >= 0 && sx < dW && sy >= 0 &&
                                        sy < dH)
                                        dsrc = discPix[size_t(sy) *
                                                           size_t(dW) +
                                                       size_t(sx)];
                                    const int src =
                                        edge[size_t(y - c.y + he.top) *
                                                 size_t(w) +
                                             size_t(x - c.x + he.left)]
                                            ? penIdx
                                            : dsrc;
                                        const uint32_t ma = chromePaletteArgb(
                                            rmap[src]);
                                        SDL_SetRenderDrawColor(
                                            ren, (ma >> 16) & 0xFF,
                                            (ma >> 8) & 0xFF, ma & 0xFF, 255);
                                        SDL_RenderDrawPoint(ren, x, y);
                                    }
                                }
                            }
                        }
                    // Structure art ON the tiles (F5: planitem record index
                    // == itemIdx, 1:1 pixel-match law shp.md S23.4).
                    // t631-GHOSTOUTLINE (t631 Planet note #2): the vendor's
                    // surface loop paints the cell's BYTE1 — the OCCUPANCY byte
                    // the order writes at 0x38b1b — so a QUEUED structure paints
                    // too: selector 0x3c8b0/0x3c8f6 resolves byte1 (queue
                    // included), the queue-cell gate 0x3bf34 then paints a
                    // flat-pen GHOST (0x3bff7) plus the real sprite CLIPPED to
                    // the bottom p rows of the cell (0x3c019 patches the blit
                    // descriptor's clip TOP to y_top + 0x22 - p, p = acc*34/cost
                    // 0x3bf67/0x3bf89) — the structure fills upward from the
                    // cell floor while the outline shows the rest. The port's
                    // ps.items is the ACTIVE set (the income law needs it), so
                    // the queued cell gets its own pass below the loop.
                    // docs/re/_wip_t631GHOSTOUTLINE.md F1/F3b/F3c.
                    if (planitemLib.count() == 40) {
                        int bmx = 0, bmy = 0;
                        SDL_GetMouseState(&bmx, &bmy);
                        const int hovCell =
                            tileHitFor(ptt, psize, psv.surfaceCells,
                                       Pt{bmx, bmy});
                        auto paintStructureArt = [&](int cell, int item) {
                            int row = 0, col = 0;
                            if (cell < 0 || !gridRowCol(ptt, psize,
                                                        psv.surfaceCells, cell,
                                                        &row, &col))
                                return;  // orbital ring: no surface tile
                            if (item < 0 || item >= 40) return;
                            const Pt c = tileCenter(psize, row, col);
                            const auto& sr = planitemLib.record(item);
                            // tPF-3b ANCHOR LAW (F4/F5 + tRSV1d S8(h)): the
                            // vendor passes the diamond TOP VERTEX (0x3c13e
                            // pushes esp+0x264 == V0 y; the centre is V0 y+17)
                            // and the blitter composes dest = anchor + record
                            // signed bbox. Measured planitem.shp bboxes are NOT
                            // symmetric (surface items 0..21 all left=-34, top
                            // in {-1..-18}; CB rec0 = -34,-9 H=43), so the old
                            // (w/2, h/2) centring sat 5 px LOW for the CB and
                            // wrong per-record for every tall item (D28 P7).
                            const Pt anchor{c.x, c.y - 17};
                            // THE BUILD ARM (0x3bf34 gate, 0x3bf4c..0x3c08b):
                            // ghost first (0x3bff7 precedes the clipped blit),
                            // pen 242 / 150 hovered (0x3bfa2/0x3bfa8), the real
                            // sprite at the SAME anchor clipped to rows >=
                            // cellTop + 34 - p (the anchor terms cancel exactly
                            // as S14/S15 proved for the orbital twin).
                            const int buildP =
                                ascend::ui::surfaceBuildProgressPx(
                                    camp, planetStar, cell);
                            if (buildP >= 0)
                                blitShapeFlatPen(ren, planitemLib, item,
                                                 anchor.x, anchor.y, 1.0,
                                                 ascend::ui::orbitalBuildPen(
                                                     hovCell == cell));
                            if (buildP >= 0) {
                                const Rect bc = ascend::ui::surfaceBuildClip(
                                    anchor.y, buildP);
                                const SDL_Rect cr{bc.x0, bc.y0,
                                                  bc.x1 - bc.x0 + 1,
                                                  bc.y1 - bc.y0 + 1};
                                SDL_RenderSetClipRect(ren, &cr);
                            }
                            const Pt d = structureBlitPos(c, sr.left, sr.top);
                            blitShape(ren, planitemLib, item, d.x, d.y);
                            if (buildP >= 0) SDL_RenderSetClipRect(ren, nullptr);
                        };
                        // t631-RUINART (t631 Planet note #3): ONE ASCENDING
                        // PER-CELL LOOP, not an item-list loop (F1/F4). The
                        // vendor iterates the cell slots 0..+0x1a in index
                        // order (0x3bb85 loop head, +4 per slot) and resolves
                        // the record PER CELL inside the loop, so sprites of
                        // neighbours (bbox -34..+33 = the full 68 px diamond
                        // width, F2) overlap in CELL order, not build order. Per-cell record = selector 0x3c8b0:
                        //   byte1 != 0xff  -> record = byte1 (the item);
                        //   byte1 == 0xff and byte0 & 8 -> RECORD 39 (0x3c910
                        //     `mov WORD[ecx],0x27`) = THE RUINS SPRITE, painted
                        //     every frame with no order, no item and no
                        //     research (PREDICATE 0x3bed1/0x3bee4, TRIGGER =
                        //     the per-frame repaint);
                        //   byte1 == 0xff and !bit3 -> NO ART (0x3beeb ->
                        //     0x3c148 is the hover branch, not art).
                        // byte1 here is the OCCUPANCY byte (order-time write
                        // 0x38b1b), which is the port's cellItemOccupied view:
                        // ACTIVE items UNION the pending pair, Automation 35
                        // excluded (0x38b16 je-skips its byte1 write). ps.items
                        // is the ACTIVE set only, so before this loop an empty
                        // RUINS cell drew NOTHING — the user's note #3 — and
                        // structures painted in build order instead of cell
                        // order. docs/re/_wip_t631RUINART.md F1..F7.
                        //
                        // This one loop also covers the t631-GHOSTOUTLINE
                        // queued cell (the byte1 view includes the pending
                        // pair, and the build gate 0x3bf34 keys on the CELL, so
                        // paintStructureArt adds the ghost + clipped fill for
                        // whichever cell holds the order): automating an
                        // OCCUPIED cell keeps the ACTIVE structure's byte1
                        // (0x38b16 skips the write), automating an EMPTY cell
                        // leaves byte1 0xff so the cell falls to the ruins leg
                        // exactly as the vendor's selector does, and a
                        // CELL-LESS order (pendingCell < 0: table FLAG bit 0x2,
                        // 0x38af5/0x38b0c — census docs/re/
                        // _wip_t631GHOSTOUTLINE.md F3) matches no cell, which is
                        // the "isn't ALWAYS displayed" half of that report.
                        for (int cell = 0; cell < psv.surfaceCells; ++cell) {
                            const int occ =
                                camp.cellItemOccupied(planetStar, cell);
                            const int cls =
                                cell < int(psv.cellClasses.size())
                                    ? psv.cellClasses[size_t(cell)]
                                    : 1;
                            const int rec =
                                ascend::ui::surfaceArtRecord(occ, cls);
                            if (rec >= 0) paintStructureArt(cell, rec);
                        }
                    }
                    // tPLN2-2: THE VENDOR HOVER LAW (replaces the t418b white
                    // click-diamond affordance). PLANETALLOC msg 7 (0x3ac02)
                    // tracks the mouse into widget +0xac; the paint fn 0x3b96c
                    // then draws on the HOVERED EMPTY cell (helper
                    // planetSurfaceHover = hit-test + empty gate + foreign-
                    // planet guard, docs/re/_wip_tPLN2-2.md T3..T7):
                    //  * NO pick pending (+0xab == 0xff): pal-150 OUTLINE at
                    //    the full cell corners (0x3be53, four 0x5bf71 lines
                    //    colour 0x96) + pal-150 FILL iff the checker says the
                    //    empty cell is buildable (0x3c2f3 gate
                    //    0x3830c(cell,0xff) == -1 == tileOverlayInset).
                    //    THE USER'S "hover greys the tile".
                    //  * Pick pending: the item's OWN planitem sprite blitted
                    //    PLAIN (0x3c176..0x3c1ab, no tint) at the cell-top
                    //    anchor iff placementBlock None — "a selected project
                    //    shows a greyed-out OUTLINE of the structure" (the
                    //    planitem glyphs ARE outline-style art over the dark
                    //    tile). Fill/outline and ghost are mutually exclusive
                    //    (gates +0xab==0xff vs !=0xff).
                    // Hover FROZEN while a popup/list is open (vendor +0x35
                    // gate at 0x3abb2: msg 7 defers while a child popup owns).
                    if (planetPopup.empty() && !projectOpen) {
                        int hmx = 0, hmy = 0;
                        SDL_GetMouseState(&hmx, &hmy);
                        const auto hov = ascend::ui::planetSurfaceHover(
                            camp, planetStar, Pt{hmx, hmy}, planetPick);
                        if (hov.cell >= 0) {
                            int hrow = 0, hcol = 0;
                            if (gridRowCol(ptt, psize, psv.surfaceCells,
                                           hov.cell, &hrow, &hcol)) {
                                const Pt hc = tileCenter(psize, hrow, hcol);
                                if (planetPick < 0) {
                                    const uint32_t ga =
                                        chromePaletteArgb(150);
                                    SDL_SetRenderDrawColor(
                                        ren, (ga >> 16) & 0xFF,
                                        (ga >> 8) & 0xFF, ga & 0xFF, 255);
                                    if (tileOverlayInset(camp, planetStar,
                                                         hov.cell)) {
                                        // Solid pal-150 diamond, full corners
                                        // (0x3c2f3 fill at esp+0x260..0x2b8,
                                        // colour word 0x960000 at 0x3c274).
                                        for (int dy = -17; dy <= 17; ++dy) {
                                            const int span =
                                                34 * (17 - std::abs(dy)) / 17;
                                            SDL_RenderDrawLine(
                                                ren, hc.x - span, hc.y + dy,
                                                hc.x + span, hc.y + dy);
                                        }
                                    }
                                    SDL_RenderDrawLine(ren, hc.x - 34, hc.y,
                                                       hc.x, hc.y - 17);
                                    SDL_RenderDrawLine(ren, hc.x, hc.y - 17,
                                                       hc.x + 34, hc.y);
                                    SDL_RenderDrawLine(ren, hc.x + 34, hc.y,
                                                       hc.x, hc.y + 17);
                                    SDL_RenderDrawLine(ren, hc.x, hc.y + 17,
                                                       hc.x - 34, hc.y);
                                }
                                if (hov.ghost && planetPick >= 0 &&
                                    planetPick < 40 &&
                                    planitemLib.count() == 40) {
                                    // Plain blit, same anchor law as the
                                    // placed-art pass above (0x3c13e pushes
                                    // the SAME V0 corner esp+0x264/0x260).
                                    const auto& gr =
                                        planitemLib.record(planetPick);
                                    const Pt gd = structureBlitPos(
                                        hc, gr.left, gr.top);
                                    blitShape(ren, planitemLib, planetPick,
                                              gd.x, gd.y);
                                }
                            }
                        }
                    }
                }
                // ---- tPL-V2 ORBITAL SLOTS (D26 "10 squares, five rows of
                // 2, LEFT of the planet, NOT isometric") ------------------
                // Law ui/planetview.h orbitalSlotOrigin (paint body
                // FUN_0003b96c loop 2, 0x3c33a seed X=13 Y=119, +70 pitch;
                // docs/re/_wip_tPLV2.md F1). Occupied slot (tPLN2-3 REWRITE
                // of the tPF-4 reading — docs/re/_wip_tPLN2-3.md T1/T2,
                // 0x3c8b0 re-read VERBATIM): the producer DOES have an
                // item-23 branch (0x3c91a): lib := WORD[ds:0x6fd60 +
                // 2*specnum] (the smship permutation, specnum =
                // [ship+0x54]>>16 via the cell's ship index 0x396cc) and
                // RECORD := BYTE[ship+0xaa] hull class (assert <4 at
                // 0x3c94e; smship*.shp hold exactly 4 records), drawn at
                // HALF scale (0x3c632 esi=0x8000). Non-ship items keep the
                // planitem default: selector == the cell's item byte for
                // every OCCUPIED cell (0x3c8ed reads the cell itself; the
                // tPF4-B "sub-table" reading was wrong — T2). The old "no
                // item-23 branch, planitem icon is correct vendor behaviour"
                // claim is REFUTED; D43 item 3 (orbital ship drew the
                // planitem record 23 icon) is the defect this closes.
                // Empty slot at rest: NOTHING (0x3c546 arm only paints
                // hover; witness t254: the eight empty slots are starfield).
                // HOVER NO-PICK (0x3c546..0x3c5d7): 69x69 box outline, pal
                // 150 — D26's "thin greyish box". HOVER GHOST (0x3c3c3 arm,
                // prologue gate 0x3ba72, tPLN2-3): pick pending + cell EMPTY
                // + checker pass -> 0x3c84c selector: item -> planitem
                // record item; item 23 -> smship{planet owner specnum}
                // RECORD 0 at HALF scale (0x3c88e indexes with the PLANET's
                // byte+0x57, 0x3c3ec scale). Arms are mutually exclusive on
                // +0xab (tPLN2-2 law, loop-2 twin 0x3c56a/0x3c3d4).
                if (planetStar >= 0) {
                    int mx = 0, my = 0;
                    SDL_GetMouseState(&mx, &my);
                    // tSYS2-SHIPART: smshipLibs is loaded OWNER-KEYED (slot i =
                    // smship{roster[i]}.shp — the measured WORD[ds:0x6fd60]
                    // slot law, scripts/tSYS2SHIPART_owner_arbiter.py), so every
                    // ship-art lookup takes the OWNER, never the species id.
                    // The previous specnum key ran off the end of the 7-slot
                    // array for any species >= 7 and fell through to planitem
                    // record 23 = the Orbital Missile Base icon (D44 item 8).
                    auto shipLibOk = [&](int owner) {
                        return owner >= 0 && owner < 7 &&
                               smshipLibs[owner].count() > 0;
                    };
                    const int planetOwner = camp.starOwner(planetStar);
                    const int planetSurf =
                        camp.planetAt(planetStar).surfaceCells;
                    for (int k = 0; k < kOrbitalSlots; k++) {
                        const Pt o = orbitalSlotOrigin(k);
                        // t631-SHIPINPROG-B2 ANCHOR LAW: both orbital blits
                        // pass the SLOT CENTRE as the blitter anchor (x-acc
                        // +0x23 seeded 0x3c3ad, y-acc +0x23 at 0x3c6d7/
                        // 0x3c77c; FUN_0005d5a1 adds scale*(L,T) itself —
                        // docs/re/_wip_t631SHIPINPROG.md S14/S15). The old
                        // o+(70-w*0.5)/2 DOUBLE-CENTRED: dest_left landed at
                        // o.x+35-w_scaled, sprite centre w_scaled/2 LEFT of
                        // the slot centre (worst for Enormous — the user's
                        // "drawn in the wrong place", t631 Planet note #5).
                        const Pt an = orbitalBlitAnchor(k);
                        const int item = orbitalSlotItem(camp, planetStar, k);
                        const int shipIdx = item == kShipItem
                                                ? orbitalShipForCell(
                                                      camp, planetStar, k)
                                                : -1;
                        // tORBIT-CELL-B MID-BUILD HULL: the vendor's paint arm
                        // 0x3c8f6 reads the slot's ITEM BYTE only (never word2
                        // bit0) and resolves the marker through 0x396cc to the
                        // KIND-1 (under-construction) record, drawing its hull
                        // BYTE[ship+0xaa] at half scale (0x3c91a..0x3c968) —
                        // the marker is stamped at ORDER time (0x3f87b; 440/440
                        // kind-1 records carry it, 240-save census). The port's
                        // record exists only from completion, so a queued ship
                        // (pendingItem/pendingCell) draws the OWNER's hull at
                        // the default class (design-at-order state is a named
                        // seam; docs/re/_wip_tORBITCELL.md F6b).
                        const bool midBuildShip =
                            shipIdx < 0 && item == kShipItem &&
                            orbitalPendingShip(camp, planetStar, k);
                        const auto& orbs = camp.orbiters();
                        // 0x3c936 indexes WORD[ds:0x6fd60 + 2*i] with
                        // i = [ship+0x54]>>16, which scripts/r1_slot.py:153
                        // reads as the OWNER field and the 642-save arbiter now
                        // confirms is the OWNER (slot content follows the
                        // roster across two lineages). OWNER, not specnum.
                        // tORBIT-CELL-B: the mid-build cell paints with the
                        // PLANET OWNER's lib (0x3c936 indexes by the record's
                        // owner; the queued ship is the planet owner's —
                        // 0x49c5e asserts planet owner == ship owner at
                        // completion, and the order path 0x3f84b creates the
                        // record for the planet's owner). The orbiter arm
                        // keeps the record's owner verbatim (tSYS2-SHIPART).
                        const int orbiterOwner =
                            shipIdx >= 0 ? orbs[size_t(shipIdx)].owner : -1;
                        const int shipOwner =
                            midBuildShip ? planetOwner : orbiterOwner;
                        if ((shipIdx >= 0 || midBuildShip) &&
                            shipLibOk(shipOwner)) {
                            // tPLN2-3 SHIP ART: smship{owner} record =
                            // hull class, HALF scale (0x3c936/0x3c968/
                            // 0x3c632), centred in the 70px slot like the
                            // planitem arm (t254 witness centring).
                            // t631-SHIPINPROG (a) THE MID-BUILD CLASS. The
                            // vendor's paint arm 0x3c968 `movsx ax,BYTE
                            // [esi+0xaa]` reads the class off the record
                            // 0x396cc(cell) resolves to, and for a cell under
                            // construction that record is the KIND-1 one the
                            // ORDER created (0x3f84b -> 0x40de0, kind stamped
                            // 0x40e9c, slot marker 0x3f87b) — the SAME record
                            // the design window binds at [win+0xab] (0x4da32)
                            // and the HULL button writes (0x4953a). So the
                            // vendor draws the class the player CHOSE, not a
                            // constant. The literal 3 this arm carried was
                            // justified by "the port's AI never queues item
                            // 23", which tORBIT-CELL-C C3 already made stale
                            // for the human (human kind-1 records span
                            // {1,2,3}: 5643/627/5445, so a constant is wrong
                            // for 40% of them). The queue now carries the
                            // class (PlanetState::pendingHullClass), written
                            // by the HULL button through the vendor's own
                            // cycle gates.
                            const int hull =
                                shipIdx >= 0
                                    ? orbs[size_t(shipIdx)].hullClass
                                    : camp.pendingHullClassFor(planetStar);
                            const int rec = hull >= 0 && hull < 4 ? hull : 3;
                            // t631-SHIPINPROG-B2 BUILD-CELL PAINT (law S12/
                            // S14/S15; build gate 0x3c649 WORD[PL+0x52]==cell):
                            // blit #1 = the FULL sprite through the flat pen
                            // table (0x76e30 fill pen 242 / 150 hovered +
                            // 0x5cf77 install, flags=1) = a SILHOUETTE at the
                            // anchor; blit #2 = the real sprite at the SAME
                            // anchor through a clip whose TOP is patched to
                            // Y_slot+70-p (0x3c71c, p = acc*70/cost) — so the
                            // hull rises keel-first out of the slot floor as
                            // the build accrues and the ghost shows the rest.
                            // Ghost first: 0x3c6c5 precedes the real blit
                            // 0x3c7b7/0x3c451. Ghost scale == real scale
                            // (esi 0x8000 feeds both pushes, 0x3c6c7/0x3c76a).
                            const int buildP =
                                orbitalBuildProgressPx(camp, planetStar, k);
                            const bool hov = orbitalSlotHitFor(planetSurf,
                                                               Pt{mx, my}) ==
                                             planetSurf + k;
                            if (buildP >= 0)
                                blitShapeFlatPen(ren, smshipLibs[shipOwner],
                                                 rec, an.x, an.y, 0.5,
                                                 orbitalBuildPen(hov));
                            if (buildP >= 0) {
                                const Rect c = orbitalBuildClip(o.y, buildP);
                                const SDL_Rect cr{c.x0, c.y0,
                                                  c.x1 - c.x0 + 1,
                                                  c.y1 - c.y0 + 1};
                                SDL_RenderSetClipRect(ren, &cr);
                            }
                            blitShapeScaleF(ren, smshipLibs[shipOwner], rec,
                                            an.x, an.y, 0.5);
                            if (buildP >= 0) SDL_RenderSetClipRect(ren, nullptr);
                        } else if (item >= 0 && planitemLib.count() == 40) {
                            const auto& sr = planitemLib.record(item);
                            // Witness t254: the col1-row0 blob spans
                            // x83..151 y127..183 inside box (83,119)+70x70
                            // => art CENTRED in the slot box (+-1 px).
                            // Ship cells with NO lib for the owner (no smship
                            // lib loaded) fall back here.
                            // t631-SHIPINPROG-B2: the SAME build-cell paint
                            // applies (0x3c649 gates on the CELL, not on the
                            // item — a queued structure ghosts and fills
                            // exactly like a queued ship; this closes t631
                            // Planet note #2 "a greyed-out structure outline
                            // isn't displayed when a project has been
                            // queued"). The top-left centring formula stays:
                            // for the anchor-centred planitem bboxes (t254
                            // witness L=-W/2) it is pixel-identical to the
                            // anchor law (S14).
                            const int buildP =
                                orbitalBuildProgressPx(camp, planetStar, k);
                            const bool hov = orbitalSlotHitFor(planetSurf,
                                                               Pt{mx, my}) ==
                                             planetSurf + k;
                            if (buildP >= 0)
                                blitShapeFlatPen(ren, planitemLib, item, an.x,
                                                 an.y, 1.0,
                                                 orbitalBuildPen(hov));
                            if (buildP >= 0) {
                                const Rect c = orbitalBuildClip(o.y, buildP);
                                const SDL_Rect cr{c.x0, c.y0,
                                                  c.x1 - c.x0 + 1,
                                                  c.y1 - c.y0 + 1};
                                SDL_RenderSetClipRect(ren, &cr);
                            }
                            blitShape(ren, planitemLib, item,
                                      o.x + (kOrbitalPitch - int(sr.width)) / 2,
                                      o.y + (kOrbitalPitch - int(sr.height)) / 2);
                            if (buildP >= 0) SDL_RenderSetClipRect(ren, nullptr);
                        } else if (item < 0 && planetPick >= 0 &&
                                   orbitalGhostVisible(camp, planetStar, k,
                                                       Pt{mx, my},
                                                       planetPick)) {
                            // tPLN2-3 GHOST ARM (0x3c3c3): the picked item's
                            // sprite plain at the slot centre; Ship -> race
                            // smship record 0 half scale (0x3c84c 0x3c88e
                            // indexes the PLANET owner's specnum, 0x3c3ec
                            // scale 0x8000), else planitem record item.
                            // t631-SHIPINPROG-B2: the ghost arm's blit passes
                            // the SAME anchor (0x3c414/0x3c420 `add 0x23`) —
                            // the ship leg's double-centring is the same defect
                            // as the occupied arm's; the planitem leg keeps its
                            // top-left formula (pixel-identical at scale 1 for
                            // the anchor-centred planitem bboxes, S14).
                            if (planetPick == kShipItem &&
                                shipLibOk(planetOwner)) {
                                blitShapeScaleF(ren, smshipLibs[planetOwner], 0,
                                                an.x, an.y, 0.5);
                            } else if (planetPick < 40 &&
                                       planitemLib.count() == 40) {
                                const auto& sr =
                                    planitemLib.record(planetPick);
                                blitShape(ren, planitemLib, planetPick,
                                          o.x + (kOrbitalPitch -
                                                 int(sr.width)) / 2,
                                          o.y + (kOrbitalPitch -
                                                 int(sr.height)) / 2);
                            }
                        } else if (item < 0 &&
                                   orbitalHoverOutline(camp, planetStar, k,
                                                       Pt{mx, my},
                                                       planetPick >= 0)) {
                            const uint32_t ga = chromePaletteArgb(150);
                            SDL_SetRenderDrawColor(ren, (ga >> 16) & 0xFF,
                                                   (ga >> 8) & 0xFF, ga & 0xFF,
                                                   255);
                            SDL_Rect box{o.x, o.y, kOrbitalPitch - 1,
                                         kOrbitalPitch - 1};  // 0x2fe04 rect
                            SDL_RenderDrawRect(ren, &box);
                        }
                    }
                }
                // tPL-V2: the t406 debug readout (title / Population /
                // RES-IND-PROS at x12 y118..170) is DELETED — it sat
                // exactly on orbital slot column 0 (x13.., y119..), and
                // every number it showed is now on the shipped strip art
                // (gauges + PLPOP grid + PLBUILD, t428d). The vendor paints
                // no text in the field (t428 F1/F2 witness).
                // The PROJECT slot affordance (the t428 strip block above
                // now paints the PLBUILD CONTENT: centred name + planitem
                // thumbnail / "No Project" per witnesses A/B). The vendor
                // panel shows NO days line (witness B: name only) — the
                // t406 "Project: X - N days" line is DELETED. tPF-9 (D28
                // item 13 USER RULING + vendor-cited): the IDLE "click: set
                // project" hint is DELETED — the string exists nowhere in
                // the vendor ship (ascend.exe/.cob strings negative), the
                // 433 composite vendor half shows no text under the
                // 'No Project' panel, and the vendor draw loop
                // 0x48165..0x485b5 has zero text-primitive callsites. The
                // TRANSIENT state feedback (list-open / picked) stays: the
                // user ruled on the idle label, and D28 separately demands
                // visible set-project feedback.
                {
                    const Rect& pb = kPlanetPanels[4].rect;  // PLBUILD
                    if (projectOpen || planetPick >= 0)
                        txt.draw(ren, pb.x0 + 6, pb.y1 - 14,
                                 projectOpen
                                     ? "list open: pick one"
                                     : (std::string("picked: ") +
                                        (camp.planetItem(planetPick)
                                             ? camp.planetItem(planetPick)->name
                                             : "?") +
                                        (ordersWithoutCell(camp, planetPick)
                                             ? " — no cell needed"
                                             : " — click a tile"))
                                               .c_str(),
                                 false, kDim);
                }
                if (projectOpen) {
                    // PLANLIST (120,120-520,420) over the field: the
                    // REQUIRES-gated options in table order.
                    // tPF-2b ROW ART (D28 build-list refcap MEASURED): each
                    // row = isometric ART thumb (planitemLib record == item,
                    // the t428 1:1 law) at LEFT + name text right, NO cost
                    // column; the row under the cursor carries a full-width
                    // TEAL band (measured rgb(16,69,77) over the navy field
                    // rgb(12,32,48)); framed up/down ARROWS own the right
                    // edge. Pitch 72 logical (60 px capture at 0.825 scale).
                    const auto& lr = kProjectListRect;
                    SDL_Rect lb{lr.x0, lr.y0, lr.x1 - lr.x0 + 1,
                                lr.y1 - lr.y0 + 1};
                    SDL_SetRenderDrawColor(ren, 8, 12, 20, 235);
                    SDL_RenderFillRect(ren, &lb);
                    // t631-POPUPFRAME (user note Planet-6 "framing missing"):
                    // the vendor TYPE-10 paint slot 0x32950 (class table imm
                    // 0x5c70, live-read from PLANLIST record +0xa7 in
                    // save-bank 41/55.sav) fills the rect with byte[win+0xc5]
                    // then draws the FOUR RECT EDGE LINES with
                    // byte[win+0xc4] via the clipped line fn 0x5bf71 (calls
                    // at 0x3299a/0x329b5/0x329d2/0x329ef, docs/re/
                    // _wip_t631POPUPFRAME.md W8b) — a real drawn frame at the
                    // windows.txt rect 120,120..520,420, NOT a plain stroke.
                    // Witness t631-ship-project-selection-rewrite-vs-original.
                    // png (left half, scale 1.284375 px/guest): LIGHT line
                    // (116,102,88) ON the rect edge and a DARK shadow line
                    // (67,58,49) one px OUTSIDE on all four sides (cols img
                    // 154/155 -> guest 120/121, 667 -> 519; rows img 153/154
                    // -> 119/120, 537/538 -> 419/420). The line colour byte
                    // byte[win+0xc4]=0x31 measures (36,56,60) in game.pal but
                    // the witness reads tan — the planet screen runs a
                    // different palette bank (NAMED RESIDUE W9; the tan is
                    // the measured truth, the index law is cited).
                    SDL_SetRenderDrawColor(ren, 67, 58, 49, 255);  // shadow
                    const SDL_Rect shadowLb{lr.x0 - 1, lr.y0 - 1,
                                            lr.x1 - lr.x0 + 3,
                                            lr.y1 - lr.y0 + 3};
                    SDL_RenderDrawRect(ren, &shadowLb);
                    SDL_SetRenderDrawColor(ren, 116, 102, 88, 255);  // edge
                    SDL_RenderDrawRect(ren, &lb);
                    const auto opts = projectOptionsFor(
                        camp, planetStar,
                        planetCellArmed ? planetCell : -1);
                    // tSYS2-SHIPART: the ship shape-table index is the OWNER
                    // (measured 642 saves / 2 lineages), so this site no longer
                    // needs the owner->specnum map; the roster map stays for
                    // the species rail only.
                    if (planetListOptsLogged != int(opts.size())) {
                        planetListOptsLogged = int(opts.size());
                        std::string ids;
                        for (const auto& op : opts)
                            ids += std::to_string(op.item) + ",";
                        std::printf("ui planlist opts n=%zu [%s]\n",
                                    opts.size(), ids.c_str());
                        std::fflush(stdout);
                    }
                    const int rowsX1 = kProjectArrowUpRect.x0;  // band width
                    for (int oi = projectFirst;
                         oi < int(opts.size()) &&
                         oi < projectFirst + kProjectVisibleRows; oi++) {
                        const int slot = oi - projectFirst;
                        const int ry = lr.y0 + 2 + slot * kProjectRowPitch;
                        // tLISTLABEL-1: NO orderability read here. The row set
                        // IS the law (projectOptionsFor == checker 0x3830c legs
                        // A+B, cell inert), and the vendor renders the bare
                        // name for every row it emits — the queue-empty gate
                        // 0x388e2 is an ORDER gate in fn 0x38840, silent on
                        // reject, never a row annotation.
                        // TEAL BAND: hover row (refcap) or the committed
                        // pick (the port keeps the pick visible too — the
                        // refcap's band IS on the row the cursor holds).
                        if (oi == projectHover ||
                            opts[oi].item == planetPick) {
                            SDL_Rect band{lr.x0 + 2, ry,
                                          rowsX1 - lr.x0 - 3,
                                          kProjectRowPitch};
                            SDL_SetRenderDrawColor(ren, 16, 69, 77, 255);
                            SDL_RenderFillRect(ren, &band);
                        }
                        // ART thumb: planitemLib record == itemIdx (1:1
                        // pixel-match law shp.md S23.4, premise now VERIFIED
                        // at bytes tPF-4 P4), vertically centred in the row,
                        // left inset. tPF-4 SHIP LEG (body F 0x3d06d calls
                        // producer 0x3c84c; item 23 swaps to the race smship
                        // lib record 0 AND scales 0x8000/0x10000 = 0.5,
                        // 0x3d08c..0x3d091 `cmp bl,0x17 / mov edi,0x8000`):
                        int nameX = lr.x0 + 10;
                        // tSYS2-SHIPART: smshipLibs is loaded OWNER-KEYED
                        // (slot i = smship{roster[i]}.shp — the measured
                        // WORD[ds:0x6fd60] slot law, 642 saves / 2 lineages,
                        // scripts/tSYS2SHIPART_owner_arbiter.py), so this site
                        // indexes by OWNER. The previous key was the SPECIES id:
                        // for the banked corpus's own roster the player is
                        // owner 0 with species 19, `rowSpec < 7` failed, the
                        // ship arm was skipped and the row fell through to
                        // planitem record 23 = the Orbital Missile Base icon
                        // (D44 item 8, reported twice). shipFile is the law's
                        // result (the smship FILE number) for the log line.
                        const int rowOwner =
                            planetStar >= 0 ? camp.starOwner(planetStar) : -1;
                        const int shipFile =
                            shipShapeFileNum(opts[oi].item, rowOwner, &camp);
                        if (shipFile >= 0 && rowOwner >= 0 && rowOwner < 7 &&
                            smshipLibs[rowOwner].count() > 0) {
                            if (planetListShipLogged != shipFile) {
                                planetListShipLogged = shipFile;
                                std::printf("ui planlist ship row file %d "
                                            "scale 0.5\n", shipFile);
                            }
                            const auto& sr = smshipLibs[rowOwner].record(0);
                            blitShapeScaleF(ren, smshipLibs[rowOwner], 0,
                                            lr.x0 + 12,
                                            ry + (kProjectRowPitch -
                                                  int(sr.height * 0.5)) / 2,
                                            0.5);
                            nameX = lr.x0 + 12 + int(sr.width * 0.5) + 14;
                        } else if (planitemLib.count() == 40 &&
                            opts[oi].item >= 0 &&
                            opts[oi].item < 40) {
                            const auto& sr = planitemLib.record(opts[oi].item);
                            blitShape(ren, planitemLib, opts[oi].item,
                                      lr.x0 + 12,
                                      ry + (kProjectRowPitch - int(sr.height)) / 2);
                            nameX = lr.x0 + 12 + int(sr.width) + 14;
                        }
                        // tPL-B1b (SUPERSEDED on the REPORT half by
                        // tLISTLABEL-1): the placement legs join at the TILE
                        // CLICK (step 2) — correct. The half that is dead:
                        // "the list reports the queue gates". It reports
                        // NOTHING; a queued planet's list is unchanged and the
                        // click refuses silently (0x388e2 is in fn 0x38840, not
                        // checker 0x3830c).
                        // tLISTLABEL-1 LABEL LAW: bare name, uniform colour
                        // (projectRowLabel — see planetview.h for the fill
                        // 0x3b6f3 citation + the pixel witness).
                        txt.draw(ren, nameX,
                                 ry + kProjectRowPitch / 2 - 5,
                                 ascend::ui::projectRowLabel(opts[oi].name)
                                     .c_str(),
                                 false, kText);
                    }
                    // SCROLL ARROWS (framed triangles, honest vector chrome
                    // per the t407 fleet-arrow precedent).
                    auto arrow = [&](const Rect& a, bool up) {
                        SDL_Rect ab{a.x0, a.y0, a.x1 - a.x0 + 1,
                                    a.y1 - a.y0 + 1};
                        SDL_SetRenderDrawColor(ren, 8, 12, 20, 255);
                        SDL_RenderFillRect(ren, &ab);
                        SDL_SetRenderDrawColor(ren, 125, 182, 182, 255);
                        SDL_RenderDrawRect(ren, &ab);
                        const int cx = (a.x0 + a.x1) / 2,
                                cy = (a.y0 + a.y1) / 2;
                        SDL_SetRenderDrawColor(ren, 168, 233, 255, 255);
                        // Triangle: NARROW at the pointed end. up -> narrow
                        // at TOP (y = cy-3, w=0) widening to cy+3; down the
                        // mirror. (tPF-2b witness caught an inverted sign
                        // here — both boxes drew v-shaped.)
                        for (int i = 0; i <= 6; ++i) {
                            const int dy = up ? (cy - 3 + i) : (cy + 3 - i);
                            const int w = i;
                            SDL_RenderDrawLine(ren, cx - w, dy, cx + w, dy);
                        }
                    };
                    arrow(kProjectArrowUpRect, true);
                    arrow(kProjectArrowDownRect, false);
                    if (opts.empty())
                        txt.draw(ren, lr.x0 + 8, lr.y0 + 6,
                                 "No projects available", false, kDim);
                }
                // ---- tPL-B2 INDICATOR POPUP (msg-50 builder lines) ------
                // Lines queued by the msg-50 arm render in the builder's
                // rect (wrec+10 origin, 0x145x0xcf size — indpopups.h).
                // The vendor queue consumer (hold ticks, text colour,
                // window art) is UNRECOVERED (SEAM in indpopups.h): the
                // port draws plain kText lines over a dim backing — the
                // backing shape is a port affordance, the TEXT is the law.
                if (!planetPopup.empty()) {
                    const Rect& pr = planetPopupRect;
                    // tPF5-A MINERAL FRAME (D28 item 9): the vendor builder
                    // blits help.shp k0 (ds:0x6fd8e id 37, record 0) 1:1 at
                    // the WIDGET ORIGIN (content origin - 10) before the key
                    // switch — tile and indicator popups share it. k0's rows
                    // 217..247 are transparent (the button-band cut-out,
                    // tPF-2d D8), so the teal band fill below still shows.
                    // Load failure keeps the tPL-B2 dim backing (the port
                    // affordance it always had).
                    const bool haveFrame = indPopupFrameLib.count() > 0;
                    if (haveFrame) {
                        const Rect fr = indicatorPopupFrameRect(pr);
                        blitShape(ren, indPopupFrameLib, 0, fr.x0, fr.y0);
                    } else {
                        SDL_Rect pb{pr.x0, pr.y0, pr.x1 - pr.x0 + 1,
                                    pr.y1 - pr.y0 + 1};
                        SDL_SetRenderDrawColor(ren, 8, 12, 20, 235);
                        SDL_RenderFillRect(ren, &pb);
                        SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
                        SDL_RenderDrawRect(ren, &pb);
                    }
                    // tPOPUPLAYOUT-1 (D37 item 4): CENTRED text, word-wrapped
                    // to the box at REAL ink width, pitch 12 — law
                    // FUN_0002fb38 (flags bit1; docs/re/ui-runtime.md POPUP
                    // TEXT LAYOUT LAW) + refcap pixel census (title ink top
                    // frameTop+44, body frameTop+101, pitch 12; content rect
                    // = frame +10 so the offsets below are pr.y0+34/+91).
                    // Box x-inset 15 per side = the EVENTWIN draw-struct law
                    // (0x5592b: box.x0 = win.x0+0xf, box.x1 = win.x1-0xf).
                    {
                        const int bx0 = pr.x0 + 15, bxW = (pr.x1 - 15) - bx0;
                        for (size_t li = 0; li < planetPopup.size(); ++li) {
                            // line 0 = TITLE band (pr.y0+34 = frameTop+44,
                            // refcap 136->164 logical); line 1+ = BODY band
                            // (pr.y0+91 = frameTop+101, refcap 184->222),
                            // stacked at pitch 12.
                            int ly = li == 0 ? pr.y0 + 34
                                             : pr.y0 + 91 +
                                                   int(li - 1) *
                                                       ascend::ui::
                                                           kPopupLinePitch;
                            for (const auto& s : ascend::ui::popupWrap(
                                     planetPopup[li].text, bxW,
                                     [&](const std::string& q) {
                                         return txt.width(q, true);
                                     })) {
                                // tP10-FONTS: BIG face — the vendor draws the
                                // popup family in bigfont, PIXEL-EXACT at
                                // IoU 1.000 on the t728 rewrite-vs-original
                                // witness (title/body/button labels, all four
                                // runs; docs/re/_wip_tP10FONTS.md F6). The
                                // smfont draw was playtest-10 General-1
                                // "fonts are too small". Caps of BOTH faces
                                // start at cell row 0, so the cited anchors
                                // (frameTop+44/+101) are face-invariant.
                                txt.draw(ren,
                                         ascend::ui::popupCentreX(
                                             bx0, bxW, txt.width(s, true)),
                                         ly, s, true, kText);
                                ly += ascend::ui::kPopupLinePitch;
                            }
                        }
                    }
                    // tPF-2d POPUP BUTTON BAND (consumer 0x3d594..0x3d67e,
                    // cited docs/re/_wip_tPF2d.md D2/D3/D5): ABSOLUTE band
                    // y 337..367, x spread 160..479 — one button per id in
                    // planetPopupIds, label = registry word (single-button
                    // popups read getter(30) "OK" per 0x3d684). Replaces the
                    // tPF-2 invented y1+2..+30 left-quarter strip (REFUTED).
                    // The vendor draws the label CENTRED in the button rect
                    // (refcap text-cluster centres match the rect centres,
                    // D5); the port centres with a char-width approximation
                    // (fnt.h has no text-metrics API — named seam).
                    if (planetPopupOpen) {
                        const auto rects = ascend::ui::popupButtonRects(
                            int(planetPopupIds.size()));
                        for (size_t i = 0; i < rects.size(); ++i) {
                            const Rect& b = rects[i];
                            SDL_Rect bar{b.x0, b.y0, b.x1 - b.x0 + 1,
                                         b.y1 - b.y0 + 1};
                            // Band bg = the MEASURED refcap button-band colour
                            // (12,32,48) — 362/480 samples on rows 338..366 of
                            // the adjacent-structure refcap (D8); the help.shp
                            // k0 frame art has a transparent cut-out exactly
                            // at y 337..367 that this fill stands in for.
                            SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                            SDL_RenderFillRect(ren, &bar);
                            SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
                            SDL_RenderDrawRect(ren, &bar);
                            const char* lab =
                                ascend::ui::popupButtonText(planetPopupIds,
                                                            int(i));
                            // tPOPUPLAYOUT-1: REAL ink metrics replace the
                            // 7px/char approximation (the tPF-2d named seam;
                            // advance == width, fnt.md). tP10-FONTS: BIG face
                            // + ink-top law INK TOP = band y0 + 8 (t728
                            // witness: vendor label ink guest rows 345..354 =
                            // band 337+8, 10-row big caps; docs/re/
                            // _wip_tP10FONTS.md F6/F10/F12 — the +11 sm draw
                            // sat 3 px low AND 3 rows short).
                            const int lw = txt.width(lab, true);
                            txt.draw(ren, b.x0 + (b.x1 - b.x0 + 1 - lw) / 2,
                                     b.y0 + 8, lab, true, kText);
                        }
                    }
                }
            } else if (screen == kScreenFleet) {
                // ---- t407 SHIPS LIST (D13 "ships screen is EMPTY") ------
                // Law ui/fleetlist.h: header #152 via the t276-pinned
                // formatShipHeader; rows = the campaign's ship census;
                // geometry MEASURED on work/screens/t253/fleet_open_game.png
                // (rows top 52, pitch 106, four rows, columns name/chevron/
                // spheres/location, arrow boxes x606..635). Chrome is
                // honestly-vector DECISIVE (t391: no 18*.shp exists).
                const auto all = fleetRows(camp, ag::kPlayer);
                const auto win = fleetWindow(all, fleetScroll);
                std::string owner = "Player";
                if (roster) {
                    const int ps = camp.playerSpecies();
                    if (ps >= 0 && ps < int(roster->size()) &&
                        !roster->at(size_t(ps)).dipName.empty())
                        owner = roster->at(size_t(ps)).dipName;
                }
                const std::string htxt =
                    fleetHeaderText(camp, ag::kPlayer, owner, int(all.size()));
                {
                    const int w = txt.width(htxt, true);
                    txt.draw(ren, kFleetWnd.x0 +
                                 ((kFleetWnd.x1 - kFleetWnd.x0 + 1 - w) / 2),
                             kFleetWnd.y0 + 6, htxt, true, kText);
                }
                // tFLEETLIST-R8: the arrow GLYPHS are decoration drawn by the
                // scrollbar painter (fn_0x32af8 shapes 0x96/0x98 at
                // 0x32b86/0x32bb5, blue-pixel bands x 606..635); the PRESS hit
                // map is NOT the glyphs — it is the whole gutter x >= 604 split
                // at the trough midpoint y 259 (fleetlist.h gutter law).
                for (const auto& ar : {kFleetArrowGlyphUp, kFleetArrowGlyphDown}) {
                    SDL_Rect rr{ar.x0, ar.y0, ar.x1 - ar.x0 + 1,
                                ar.y1 - ar.y0 + 1};
                    SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                    SDL_RenderFillRect(ren, &rr);
                    SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);
                    const int cx = (ar.x0 + ar.x1) / 2, cy = (ar.y0 + ar.y1) / 2;
                    const bool up = (&ar == &kFleetArrowGlyphUp);
                    SDL_RenderDrawLine(ren, cx - 6, cy + (up ? 3 : -3),
                                       cx + 6, cy + (up ? 3 : -3));
                    SDL_RenderDrawLine(ren, cx, cy + (up ? -4 : 4),
                                       cx, cy + (up ? 3 : -3));
                }
                const std::string shipName = fleetShipName(camp);
                // t434 INK/SELECTION LAW [verified fn 0x50d12 0x50d50..0x50d8d]:
                // name + LOCATION are drawn game.pal[racebyte*4+0x13], the
                // SELECTED row overrides to pal[243] white (law
                // fleetRowPalIndex; t253 witness: row 1 white 48 px, others
                // (0,170,82)). NO row frame, NO marker glyph (t253 census:
                // pure-black field between rows — the t407 navy frame and
                // green bar were port inventions).
                const int ps = camp.playerSpecies();
                const int raceByte =
                    (ps >= 0 && ps < 21) ? kIntroRaceBytes[ps] : 0;
                auto palInk = [](int idx) {
                    const uint32_t argb = chromePaletteArgb(idx);
                    return SDL_Color{uint8_t((argb >> 16) & 0xff),
                                     uint8_t((argb >> 8) & 0xff),
                                     uint8_t(argb & 0xff), 255};
                };
                for (size_t i = 0; i < win.size(); i++) {
                    // tSHIP-ORBIT: a row is EITHER a transit record
                    // (fleetIndex, LOCATION leg kind-2 #146 "In Starlane...")
                    // OR an orbiting record (orbitIndex, LOCATION leg kind-1
                    // #143 "Orbiting %s" — fn 0x50d12 0x50dc5; the orbiting
                    // ship's parent planet name is the vendor operand
                    // [rec+0x24], the port analog is the orbit star's
                    // colonised-planet name). The census gate 0x40f0c is
                    // kind-agnostic, so both kinds are rows.
                    const bool orbitRow = win[i].orbitIndex >= 0;
                    const auto& sh = orbitRow
                        ? camp.orbiters()[size_t(win[i].orbitIndex)]
                        : camp.fleet()[size_t(win[i].fleetIndex)];
                    const int y = kFleetRowsTop + int(i) * kFleetRowPitch;
                    // tFLEETMAP F1: the white ink tracks the HOVER row
                    // ([w+0x8cf], paint-loop flag 0x32a81 -> painter 0x50d7e
                    // 0xf3), not a persistent selection.
                    const bool sel = fleetHover == fleetScroll + int(i);
                    const SDL_Color ink =
                        palInk(fleetRowPalIndex(sel, raceByte));
                    // t434b/tFLEETROW-1 ROW ART [MEASURED]: the record index
                    // pushed by the vendor is BYTE3 of the ship record's
                    // design pointer == the HULL CLASS (fn 0x50d12
                    // 0x50d3b/0x50d43 `mov edx,[esi+0xa7]; sar edx,0x18;
                    // push edx`), so a class-2 ship draws record 2 and a
                    // class-3 ship record 3 — NOT the fixed class-1 record the
                    // port used to draw for every row (tORBIT-CELL-C C3: the
                    // human's records span classes 1/2/3, 5643/627/5445 of
                    // 11815, so 6072 rows drew the wrong hull). The origin is
                    // the ANCHOR plus the record's own signed bbox corner
                    // (0x5caac composes arg + struct + rec.L/T), which is why
                    // the class-1 witness 27/rowTop+19 must NOT be reused for
                    // other classes — see the fleetlist.h law block. Lib = the
                    // viewer's own race lib (slot 0x895c2, no owner keying).
                    const int rowRec = fleetRowArtRecord(sh.hullClass);
                    // record() is unchecked (records_[i]): a refused lib load
                    // (ui.cpp ~:376 prints and degrades) holds ZERO records,
                    // and the class clamp tops out at 3 while a truncated lib
                    // could hold fewer. Every vendor smship lib holds exactly
                    // 4 (tFLEETROW-1 F0, 21/21), so this only ever bites a
                    // damaged/missing file — degrade to no art, never OOB.
                    //
                    // tFLEETROW-2-CLIP: the vendor's blit takes its CLIP RECT
                    // from the dest struct (8,47)-(603,152) for row 0 —
                    // 5caac.c:33-49 clamps those four words and the row walk
                    // stops at clipY1; user screenshots of the original show
                    // Large/Enormous hulls cut flush at the frame's inner edge
                    // (docs/re/_wip_tFLEETROW2.md F1/F2). The composed origin
                    // puts class-2 art at x 7 and class-3 at x -4, so WITHOUT
                    // this clip the port painted over the window chrome — the
                    // defect. Origin math is UNCHANGED (no clamp/shift).
                    const Rect artClip = fleetRowArtClip(int(i));
                    SDL_Rect sdlClip{artClip.x0, artClip.y0,
                                     artClip.x1 - artClip.x0 + 1,
                                     artClip.y1 - artClip.y0 + 1};
                    SDL_RenderSetClipRect(ren, &sdlClip);
                    if (rowRec < smshipLib.count()) {
                        const auto& rowRecInfo = smshipLib.record(rowRec);
                        blitShape(ren, smshipLib, rowRec,
                                  kFleetArtAnchorX + rowRecInfo.left,
                                  y + kFleetArtAnchorDy + rowRecInfo.top);
                    }
                    SDL_RenderSetClipRect(ren, nullptr);
                    // NAME column at x159 (MEASURED); LOCATION at x389
                    // (MEASURED) — the #146 lane string, ETA default 1
                    // (the port's transit resolves at the next boundary).
                    // t434: the vendor draws BOTH lines in the same row ink
                    // (t253 location band census: (0,170,82) green, zero
                    // cyan px) — the previous fixed-cyan was a port defect.
                    txt.draw(ren, 159, y + 10, shipName, true, ink);
                    std::string loc;
                    if (orbitRow) {
                        // #143 "Orbiting %s" (kind-1 leg 0x50dc5): the parent
                        // planet name — the port's orbit star's colonised
                        // world (t406 one-colonised-world-per-star model).
                        const auto& gs = camp.galaxy().stars;
                        const int os = sh.orbitStar;
                        std::string pname;
                        if (os >= 0 && os < int(gs.size())) {
                            const int oi = camp.colonisedOrbit(os);
                            pname = oi >= 0 && oi < int(gs[os].planets.size())
                                        ? gs[size_t(os)].planets[size_t(oi)].name
                                        : gs[size_t(os)].name;
                        }
                        loc = fleetOrbitLocation(pname);
                    } else {
                        // t631-SHIPORDER: for an ORDERED ship the vendor's
                        // #146 destination is the order FOCUS ([rec+0x5e],
                        // the issuer's stored target — S11), not the interim
                        // hop, and the ETA counts the remaining lane hops
                        // (the vendor ETA = round(remaining/speed)+1
                        // 0x50fd4; the port's speed model is one hop per
                        // turn, so ETA = 1 + hops from the interim hop —
                        // labelled derivation, the fleetlist.h ETA default
                        // stands for unordered aggregate rows).
                        const int focus = sh.orderTarget >= 0
                                              ? sh.orderTarget : sh.target;
                        const int eta = sh.orderTarget >= 0
                                            ? 1 + camp.laneHops(sh.target,
                                                                sh.orderTarget,
                                                                sh.owner)
                                            : 1;
                        const auto& dest = camp.galaxy().stars[focus];
                        loc = fleetLaneLocation(dest.name, std::max(1, eta));
                    }
                    // multi-line draw: split on '\n' (the renderer draws one
                    // line per call; the vendor string IS multi-line)
                    int ly = y + 10;
                    size_t pos = 0;
                    while (pos <= loc.size()) {
                        const size_t nl = loc.find('\n', pos);
                        txt.draw(ren, 389, ly,
                                 loc.substr(pos, nl == std::string::npos
                                                     ? std::string::npos
                                                     : nl - pos),
                                 false, ink);
                        if (nl == std::string::npos) break;
                        pos = nl + 1;
                        ly += 14;
                    }
                }
                if (win.empty())
                    txt.draw(ren, interior.x0 + 8, interior.y0 + 8,
                             all.empty()
                                 ? "No ships in transit (the model holds no "
                                   "idle fleets — named seam)"
                                 : "Scrolled past the last ship",
                             false, kDim);
            } else if (screen == kScreenResearch) {
                // ---- t408 RESEARCH SCREEN (D13 "research is empty") ------
                // Law ui/researchview.h: header = static #130 first-%s join
                // centred (t252/t268 native grade: green "Chamachies
                // Knowledge" y~17); nodes = rings r30 at the derived layout
                // (depth x row; vendor positions = named seam); RIGHT PANEL
                // x484..632 is CODE-DRAWN (the STATE "1 20" census is RESWIN
                // + the four pan buttons ONLY). Chrome honestly-vector WITH
                // citation: 20res.shp holds the arrow faces only (t391).
                const auto* tree = camp.researchTree();
                if (tree) {
                    const auto nodes = researchNodes(camp, *tree, ag::kPlayer);
                    std::string owner = "Player";
                    if (roster) {
                        const int ps = camp.playerSpecies();
                        if (ps >= 0 && ps < int(roster->size()) &&
                            !roster->at(size_t(ps)).dipName.empty())
                            owner = roster->at(size_t(ps)).dipName;
                    }
                    const std::string htxt = researchHeaderText(owner);
                    {
                        const int w = txt.width(htxt, true);
                        txt.draw(ren, (640 - w) / 2, 14, htxt, true,
                                 SDL_Color{0, 230, 90, 255});
                    }
                    // t435 D2 FIX: PLAYER PLAQUE upper-left, same t426 law as
                    // the map screen (frame 15x25 idx19 outline at (10,10) +
                    // raceflag k<species>). CENSUS [measured this session]:
                    // EVERY banked vendor *_game.png (38 shots, t252/t253
                    // families) holds the green crest bbox x10..24 y10..34 ==
                    // the plaque at the SAME position on every screen.
                    {
                        SDL_Rect pf{kPlaqueX, kPlaqueY, kPlaqueW, kPlaqueH};
                        SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                        SDL_RenderFillRect(ren, &pf);
                        const uint32_t ga = chromePaletteArgb(kPlaqueFrameIdx);
                        SDL_SetRenderDrawColor(ren, uint8_t((ga >> 16) & 0xff),
                                               uint8_t((ga >> 8) & 0xff),
                                               uint8_t(ga & 0xff), 255);
                        SDL_RenderDrawRect(ren, &pf);
                        const int ps2 = camp.playerSpecies();
                        if (ps2 >= 0 && ps2 < int(raceflagLib.count()))
                            blitShape(ren, raceflagLib, ps2, kPlaqueX,
                                      kPlaqueY);
                    }
                    // Tree field: clip to the RESWIN interior so the huge
                    // vendor field never paints header or right panel.
                    SDL_Rect clip{7, 46, 470, 427};
                    SDL_RenderSetClipRect(ren, &clip);
                    // tRS-V1c: ONE geometry pass + ONE projected-centre pass
                    // per frame. THE VENDOR CHAIN (researchview.h): chain of
                    // circles -> 0x53324 affine -> 0x53374 pinhole. Scale
                    // ~7-9x: this IS a window onto the tree (t252).
                    const auto resGeom = researchTreeGeometry(*tree);
                    // tRS-SC: the vendor clamps camera posY to the DRAW
                    // SCOPE's Y-extent on every repaint (0x47ef1..0x47fc3
                    // inside draw fn 0x47eac) BEFORE projecting, so the
                    // up/down scroll is bounded by the frontier. Clamp the
                    // member here — the hit sub consumes the words this
                    // paint wrote (vendor hit law), so one clamp covers it.
                    resCam.posY = resClampPosY(resGeom, nodes, resCam.posY);
                    const auto centres = researchNodeScreen(
                        resGeom, nodes, resPanX, resPanY, resCam);
                    // Witness line (tRSB1 click re-derivation): log the
                    // FIRST Available centre the player can actually see —
                    // inside the RESWIN clip rect (the vendor field is a
                    // WINDOW; off-frame centres are unclickable). Re-logs
                    // whenever that row CHANGES (camera dolly/rotation, or
                    // a tech completing) — never per-frame spam.
                    {
                        int cw = -1, cx2 = -1, cy2 = -1;
                        for (size_t i = 0; i < nodes.size(); ++i)
                            if (nodes[i].state == TechNodeState::Available &&
                                centres[i].visible &&
                                centres[i].x >= 7 && centres[i].x <= 476 &&
                                centres[i].y >= 46 && centres[i].y <= 472) {
                                cw = nodes[i].row;
                                cx2 = centres[i].x;
                                cy2 = centres[i].y;
                                break;
                            }
                        // Re-log on (row,x,y) CHANGE — a dolly moves the
                        // same row's centre, and a witness must never click
                        // a stale coordinate. 1 line/tick worst case.
                        if (cw != resCenterLogged || cx2 != resCenterX ||
                            cy2 != resCenterY) {
                            std::printf("ui research center %d %d %d %s\n",
                                        cw, cx2, cy2,
                                        cw >= 0 ? "available" : "offframe");
                            std::fflush(stdout);
                            resCenterLogged = cw;
                            resCenterX = cx2;
                            resCenterY = cy2;
                        }
                    }
                    // PREREQ EDGES first (under the disks): the vendor edge
                    // loop 0x48275..0x48383 gates ONLY on the 0x46d3c draw
                    // scope — the current row at the outer loop (0x48566) and
                    // the PREREQ row per edge (0x48298, illegal -> 0x482ec
                    // skip-and-continue). There is NO on-screen visibility
                    // gate on either endpoint: an ancestor that has scrolled
                    // above the window STILL gets its line, and the line
                    // primitive 0x5bf71 clips it PER PIXEL to the window rect
                    // (0x5bf81..0x5c015: clamp to the rect, whole-segment bbox
                    // reject only at 0x5bffb, then Bresenham under the rect).
                    // The pre-tRES2-2 port skipped edges whose prereq was
                    // off-screen and passed UNSIGNED projected words (y=-555
                    // -> 64981), which is exactly D43 research item 2: lines
                    // vanishing on scroll + a stub running straight DOWN out
                    // of the top of a circle. Endpoints (tRS-V1b P11):
                    // (this.x, this.y-27) -> (prereq.x, prereq.y+27), SIGNED
                    // (0x48334/0x48353 operate on the sar-16 read-back);
                    // colour 0x6b - k z-shaded, prereq==hovered -> 0xf3.
                    for (size_t i = 0; i < nodes.size(); ++i) {
                        const auto& c = centres[i];
                        for (int pr : tree->all()[nodes[i].row].prereqs) {
                            if (pr < 0 || pr >= int(centres.size())) continue;
                            const auto& pc = centres[size_t(pr)];
                            const auto e = resPrereqEdge(c, pc);
                            if (!e.draw) continue;  // 0x48566 && 0x48298
                            const int idx = pr == resSel
                                ? 0xf3
                                : resEdgeColorIndex(c.z2, pc.z2, resCam.posZ);
                            const uint32_t argb = chromePaletteArgb(idx);
                            SDL_SetRenderDrawColor(
                                ren, uint8_t((argb >> 16) & 0xff),
                                uint8_t((argb >> 8) & 0xff),
                                uint8_t(argb & 0xff), 255);
                            SDL_RenderDrawLine(ren, e.x0, e.y0, e.x1, e.y1);
                        }
                    }
                    // NODES: resring.shp frames 0..3 blitted 1:1 at the
                    // VENDOR ANCHOR LAW (tRS-V1d, docs/re/_wip_tRSV1d.md
                    // P0-P2): the projected word goes to the blitter
                    // VERBATIM (0x4849f/0x484a5 pass word[win+0x5f1/0x6b9]
                    // sar 16 with NO centring arithmetic), and FUN_0005caac
                    // shifts the content by the record's signed bbox
                    // (0x5caac: dest = rec[+8/+0xc] + passed_x/y; 0x5cf96
                    // twin at 0x5d04b/0x5d057). resring bbox quads are
                    // MEASURED (-30,-30,29,29) => content centres on the
                    // anchor word BY CONSTRUCTION, so drawn-centre ==
                    // hit-centre. blitShape draws its rect top-left at the
                    // blit point, hence blit at (x + rec.left, y + rec.top).
                    // The old (x-14) was the dead 29x29 dims assumption —
                    // seam TRSV1c-E (+15,+15) CLOSED.
                    // Painter order far->near (z2 descending).
                    // Blocked rows are NOT DRAWN (vendor 0x48566 gate).
                    int queuedRow = -1;
                    for (const auto& nd : nodes)
                        if (nd.state == TechNodeState::Study) queuedRow = nd.row;
                    std::vector<size_t> order(nodes.size());
                    for (size_t i = 0; i < order.size(); ++i) order[i] = i;
                    std::sort(order.begin(), order.end(),
                              [&](size_t a, size_t b) {
                                  return centres[a].z2 > centres[b].z2;
                              });
                    const int resRingLib = 8;  // kLibFiles index (above)
                    // tSYSSCR-12 S6 WITNESS INSTRUMENT (change-only, same
                    // discipline as "ui research hover"): the frame-3 SEEN
                    // set as a sorted row list; one line per CHANGE. The
                    // open->away clear and a grant/completion both surface.
                    static std::vector<int> resBadgeRows;
                    {
                        std::vector<int> badges;
                        for (const auto& nd : nodes)
                            if (nd.seen) badges.push_back(nd.row);
                        if (badges != resBadgeRows) {
                            resBadgeRows = badges;
                            std::printf("ui research badges");
                            for (int r : badges) std::printf(" %d", r);
                            std::printf("\n");
                            // Witness leg: the FIRST visible badge row's
                            // projected centre (change-only, same rule).
                            for (size_t oi = 0; oi < order.size(); ++oi)
                                if (nodes[order[oi]].seen &&
                                    centres[order[oi]].visible) {
                                    std::printf("ui research badgepos %d %d %d\n",
                                                nodes[order[oi]].row,
                                                centres[order[oi]].x,
                                                centres[order[oi]].y);
                                    break;
                                }
                            std::fflush(stdout);
                        }
                    }
                    for (size_t oi = 0; oi < order.size(); ++oi) {
                        const auto& nd = nodes[order[oi]];
                        const auto& c = centres[order[oi]];
                        if (!c.visible) continue;
                        const int frame = resNodeFrame(
                            nd.row, nd.row == queuedRow,
                            nd.state == TechNodeState::Owned,
                            nd.seen, nd.row == resSel);
                        if (kLibs[resRingLib].count() > 0 &&
                            frame < int(kLibs[resRingLib].count())) {
                            const auto& rr =
                                kLibs[resRingLib].record(frame);
                            blitShape(ren, kLibs[resRingLib], frame,
                                      c.x + rr.left, c.y + rr.top);
                        } else {
                            // Silent-degrade: vector ring fallback ONLY if
                            // the lib refused (never a blank tree).
                            const uint32_t argb = chromePaletteArgb(
                                frame == 3 ? 0xf3 : 0x6b);
                            SDL_SetRenderDrawColor(
                                ren, uint8_t((argb >> 16) & 0xff),
                                uint8_t((argb >> 8) & 0xff),
                                uint8_t(argb & 0xff), 255);
                            SDL_Point pts[16];
                            int npts = 0;
                            for (int a = 0; a < 16 && npts < 16; ++a) {
                                const double th = a * (2.0 * 3.14159265 / 16.0);
                                pts[npts++] = {c.x + int(14 * std::cos(th)),
                                               c.y + int(14 * std::sin(th))};
                            }
                            SDL_RenderDrawPoints(ren, pts, npts);
                        }
                        // tRS-V2p DISK FILL (research.md S9): after the
                        // ring, the per-row PICTURE from restree.shp scaled
                        // q/20 about the node anchor. q==0 rows blit
                        // NOTHING (the empty disk the user law names);
                        // studied row = the queued topic (0x76492 word
                        // analog); progress = the campaign's accumulated
                        // progress for that topic. Blocked rows never
                        // reach here (not drawn at all, 0x48566 gate).
                        if (kLibs[9].count() > nd.row) {
                            const bool studied = nd.row == queuedRow;
                            const int q = resDiskQ(
                                nd.state == TechNodeState::Owned, studied,
                                studied ? int(camp.techProgressFor(ag::kPlayer))
                                        : 0,
                                tree->all()[size_t(nd.row)].runtimeCost());
                            if (q != 0)
                                blitShapeScaleF(ren, kLibs[9], nd.row, c.x,
                                                c.y, resDiskFill(q));
                            // Witness instrument (tRS-V2p): log q per row
                            // on CHANGE only (the center-log pattern) so a
                            // pixel census can assert the LAW value at
                            // each stage, not just "pixels appeared".
                            {
                                auto it = resFillLogged.find(nd.row);
                                if (it == resFillLogged.end() ||
                                    it->second != q) {
                                    std::printf("ui research fill %d %d\n",
                                                nd.row, q);
                                    std::fflush(stdout);
                                    resFillLogged[nd.row] = q;
                                }
                            }
                        }
                    }
                    SDL_RenderSetClipRect(ren, nullptr);
                    // t435 D1 FIX: pan-button faces = 20res.shp records
                    // SHAPEFRAME 0..3 blitted at the verbatim windows.txt
                    // rects (dims match per child exactly; faces carry their
                    // own (12,32,48) panel bg). Law docs/re/_wip_t435.md F5.
                    // Fallback stays vector ONLY if the lib refused.
                    const int resArt = libFor(kScreenResearch);
                    auto arrowFace = [&](const Rect& r, int frame, bool horiz,
                                         bool neg) {
                        if (resArt >= 0 &&
                            frame < int(kLibs[resArt].count()) &&
                            blitShape(ren, kLibs[resArt], frame, r.x0, r.y0))
                            return;
                        SDL_Rect rr{r.x0, r.y0, r.x1 - r.x0 + 1,
                                    r.y1 - r.y0 + 1};
                        SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                        SDL_RenderFillRect(ren, &rr);
                        SDL_SetRenderDrawColor(ren, 200, 60, 40, 255);
                        const int cx = (r.x0 + r.x1) / 2, cy = (r.y0 + r.y1) / 2;
                        if (horiz) {
                            SDL_RenderDrawLine(ren, cx - 8, cy, cx + 8, cy);
                            const int s = neg ? -1 : 1;
                            SDL_RenderDrawLine(ren, cx + 8 * s, cy,
                                               cx + 4 * s, cy - 4);
                            SDL_RenderDrawLine(ren, cx + 8 * s, cy,
                                               cx + 4 * s, cy + 4);
                        } else {
                            SDL_RenderDrawLine(ren, cx, cy - 8, cx, cy + 8);
                            const int s = neg ? -1 : 1;
                            SDL_RenderDrawLine(ren, cx, cy + 8 * s,
                                               cx - 4, cy + 4 * s);
                            SDL_RenderDrawLine(ren, cx, cy + 8 * s,
                                               cx + 4, cy + 4 * s);
                        }
                    };
                    arrowFace(kResRotLeft, 0, true, false);
                    arrowFace(kResRotRight, 1, true, true);
                    arrowFace(kResMoveUp, 2, false, true);
                    arrowFace(kResMoveDown, 3, false, false);
                    // RIGHT PANEL x 484..632. t631-RSART F4/F6/F7
                    // (docs/re/_wip_t631RSART.md): the vendor pane paints
                    // ART, not just text — restree.shp disc + resring frame
                    // over it, then name/days/'Allows' + per-entry item art
                    // (planitem.shp, race smship 0.5 for item 23, gizmos.shp,
                    // race hull rec 2/3 at rows 19/31). PANE ROW = HOVER ??
                    // STUDIED (live 0x4862b..0x4865f); header + days line
                    // draw ONLY when pane row == studied (0x486ab). Y
                    // positions MEASURED off work/screens/t252/
                    // research_open.png (scripts/t631RSART_witness2.py):
                    // header 57, disc anchor (558,104) [ring bbox 74..132],
                    // name 142 (+13/line), days 168, Allows 189, entry name
                    // 212 + art top +17. Entry pitch 72 = NAMED PORT CHOICE
                    // (single-entry witness; the vendor's esi cursor law is
                    // unresolved for N>1). No pane row at all -> BLANK.
                    // tPF-11: the panel border is the MEASURED texture band
                    // x477..484 (kResChromeBands, painted by resChromeTex) —
                    // the t408 gray SDL_RenderDrawRect at 484..632 was a port
                    // invention (t252: interior black to x485, no gray line).
                    const int panelCx = (484 + 632) / 2;  // witness 558.0
                    int queued = -1;
                    for (const auto& nd : nodes)
                        if (nd.state == TechNodeState::Study) queued = nd.row;
                    const int paneRow = resSel >= 0 ? resSel : queued;
                    if (paneRow >= 0) {
                        // tP10-FONTS: the vendor research pane is WITNESSED
                        // bigfont at 0.00 mismatch/char (DP-tile decode of
                        // "Current Project"/"(37 days)" on the restored
                        // turn-1086 capture, docs/re/_wip_tP9RSHOVERETA_Q12.md
                        // W2 — the tP9Q12B residual "the port's pane face is
                        // smfont where the vendor's was bigfont" CLOSED).
                        auto centred = [&](int y, const std::string& s,
                                           SDL_Color col) {
                            const int w = txt.width(s, true);
                            txt.draw(ren, panelCx - w / 2, y, s, true, col);
                        };
                        const SDL_Color grn{0, 230, 90, 255};
                        // TECH ART + RING (0x4871e art, 0x487a4 ring; the
                        // ring frame law is the SAME resNodeFrame the tree
                        // nodes use, re-derived live at 0x487bb..0x48840).
                        // blitShape draws ink top-left at (x,y); the vendor
                        // blit law dest = anchor + bbox(L,T) (0x5caac,
                        // tRS-V1d), so pass anchor + (L,T) directly.
                        bool paneOwned = false, paneSeen = false;
                        for (const auto& nd : nodes)
                            if (nd.row == paneRow) {
                                paneOwned = nd.state == TechNodeState::Owned;
                                paneSeen = nd.seen;
                            }
                        if (kLibs[9].count() > paneRow) {
                            const auto& ar = kLibs[9].record(paneRow);
                            blitShape(ren, kLibs[9], paneRow,
                                      panelCx + ar.left, 104 + ar.top);
                        }
                        const int pframe = resNodeFrame(
                            paneRow, paneRow == queued, paneOwned, paneSeen,
                            paneRow == resSel);
                        if (pframe >= 0 && kLibs[8].count() > pframe) {
                            const auto& rr = kLibs[8].record(pframe);
                            blitShape(ren, kLibs[8], pframe,
                                      panelCx + rr.left, 104 + rr.top);
                        }
                        if (paneRow == queued)
                            centred(57, "Current Project:", grn); // #122
                        const std::string tname = tree->all()[paneRow].name;
                        // naive wrap at ~18 chars (the witness wrapped
                        // "Accel Energy / Replenishment" onto two 13-px
                        // lines); wrap width = labelled port choice
                        std::string a = tname, b;
                        size_t sp = a.find(' ');
                        while (sp != std::string::npos &&
                               a.substr(0, sp).size() <= 17 &&
                               a.size() > 18) {
                            size_t sp2 = a.find(' ', sp + 1);
                            if (sp2 == std::string::npos ||
                                sp2 > 18) break;
                            sp = sp2;
                        }
                        if (a.size() > 18 && sp != std::string::npos) {
                            b = a.substr(sp + 1);
                            a = a.substr(0, sp);
                        }
                        centred(142, a, grn);
                        if (!b.empty()) centred(155, b, grn);
                        // tP9-RSHOVERETA: the vendor draws the days line for
                        // EVERY UNOWNED pane row, not only the studied one —
                        // the gate at 0x488ec is the row's OWNED bit (dword
                        // [row*75+0x2b678b]>>24 bit (1<<race), the same test
                        // the study-commit arm 0x47dd3 uses), NOT a
                        // pane==studied compare (that gate 0x486ab skips only
                        // the 'Current Project:' header). Hover a queued-or-
                        // not unowned circle -> its ETA shows. Rate = the
                        // 0x46de0 live law (researchRateForDisplay), NOT the
                        // t408 last-turn bucket; sentinel -> "(No Progress)".
                        if (!paneOwned) {
                            const int remain =
                                tree->all()[paneRow].runtimeCost() -
                                int(camp.techProgressFor(ag::kPlayer));
                            centred(168, researchDaysLine(
                                remain,
                                camp.researchRateForDisplay(ag::kPlayer)),
                                grn);
                        }
                        // ALLOWS ENTRIES (0x489bc planitems THEN 0x48b59
                        // gizmos — vendor code order; the ui-runtime 6d
                        // witness only fixed the WITHIN-table order). Each
                        // entry = NAME then ART centred under it. Item 23
                        // ("Ship") swaps planitem art for the OWNER's smship
                        // lib rec 0 at scale 0.5 with the static #126 name
                        // (0x7e live string, F4 step 7 — the SAME swap as
                        // the build list tPF-4); rows 19/31 append the
                        // static #127/#128 hull note + race hull rec 2/3 at
                        // 0.5 (0x48c84..0x48dc1).
                        auto spaced = [](std::string s) {
                            for (char& c : s) if (c == '^') c = ' ';
                            return s;
                        };
                        struct PaneEntry {
                            std::string name; int libKind; int rec;
                        };  // kind 0 planitem, 1 gizmo, 2 owner smship
                        std::vector<PaneEntry> ents;
                        const int nItem = camp.planItemCount();
                        for (int i = 0; i < nItem; ++i) {
                            const ag::PlanetItem* it = camp.planetItem(i);
                            if (it && it->reqByte == paneRow)
                                ents.push_back(
                                    {i == 23
                                         ? "Ships: Small and Medium Hulls"
                                         : spaced(it->name),
                                     i == 23 ? 2 : 0, i});
                        }
                        const int nGiz = camp.gizmoCount();
                        for (int i = 0; i < nGiz; ++i) {
                            const ag::Gizmo* g = camp.gizmoAt(i);
                            if (g && g->resReq == paneRow)
                                ents.push_back({spaced(g->name), 1, i});
                        }
                        if (paneRow == 19 || paneRow == 31)
                            ents.push_back(
                                {paneRow == 19 ? "Large Ship Hull"
                                               : "Gigantic Ship Hull",
                                 2, paneRow == 19 ? 2 : 3});
                        if (!ents.empty()) {
                            centred(189, "Allows", grn);   // static #125
                            int ey = 212;
                            for (const auto& e : ents) {
                                centred(ey, e.name, grn);
                                const int artTop = ey + 17;
                                if (e.libKind == 0 &&
                                    planitemLib.count() > e.rec) {
                                    const auto& ir =
                                        planitemLib.record(e.rec);
                                    blitShape(ren, planitemLib, e.rec,
                                              panelCx - int(ir.width) / 2,
                                              artTop);
                                } else if (e.libKind == 1 &&
                                           gizmoLib.count() > e.rec) {
                                    const auto& gr2 =
                                        gizmoLib.record(e.rec);
                                    blitShape(ren, gizmoLib, e.rec,
                                              panelCx - int(gr2.width) / 2,
                                              artTop);
                                } else if (e.libKind == 2 &&
                                           ag::kPlayer < 7 &&
                                           smshipLibs[ag::kPlayer].count() >
                                               e.rec) {
                                    auto& sl = smshipLibs[ag::kPlayer];
                                    const auto& sr = sl.record(e.rec);
                                    // blitShapeScaleF: (x,y) IS the anchor,
                                    // dest = anchor + scale*bbox — solve so
                                    // the scaled ink is centred at panelCx
                                    // with its top at artTop.
                                    blitShapeScaleF(
                                        ren, sl, e.rec,
                                        panelCx -
                                            (int(sr.width) / 2 + sr.left) / 2,
                                        artTop - sr.top / 2, 0.5);
                                }
                                ey += 72;
                            }
                        }
                    }
                }
            } else if (screen == kScreenSystemView) {
                // ---- t410 THE SYSTEM DISPLAY (state 16) ------------------
                // Law ui/sysview.h (STATE census + t338 entry + help batmode
                // verbatim). Blue wireframe plane + bodies (t244 dossier);
                // console rects verbatim; faces from 16battle.shp under the
                // SHAPEFRAME->record identity law (t394 parity 14/16, F3).
                if (selected < 0 || selected >= int(camp.galaxy().stars.size()))
                    txt.draw(ren, kBatModeWnd.x0 + 8, kBatModeWnd.y0 + 8,
                             "no system selected", false, kDim);
                {
                    // CLIP ONLY (tSYS2-FRAME): the t410 code also DREW a
                    // kLane(120,120,120) rect at x6..466 y6..473 here. That
                    // line is an INVENTION — measured on the t338 capture,
                    // ZERO (120,120,120) px exist on any of the four edges
                    // (x=6 top3 (36,56,60)/(48,48,48)/(40,65,69); x=466 top3
                    // (81,81,81)/(89,89,89)/(69,105,109); y=6 top3
                    // (28,28,28)/(12,12,16)/(24,48,40); y=473 top3
                    // (85,125,125)/(77,113,117)/(97,97,97) — the .tmp frame
                    // colours). Worse, its right edge x=466 sits ON the real
                    // divider chrome column, which k10 (y0..140) + the .tmp
                    // (y141..478) paint 3824/3824 EXACT (docs/re/
                    // _wip_tSYS2FRAME.md F6) — the grey line was overwriting
                    // measured vendor chrome. Clip stays (the field must not
                    // paint through the rail); the drawn rect is gone.
                    SDL_Rect vf{kBatModeWnd.x0 - 1, kBatModeWnd.y0 - 1,
                                kBatModeWnd.x1 - kBatModeWnd.x0 + 3,
                                kBatModeWnd.y1 - kBatModeWnd.y0 + 3};
                    SDL_RenderSetClipRect(ren, &vf);
                    // tSYSSCR-1 FIELD INTERIOR [measured, _wip_tSYSSCR1 F10/
                    // F13]: BatModeWnd BACKGRNDCOLOR 0 (windows.txt verbatim)
                    // verified in pixels — pure black 3608/3608 sampled non-
                    // art px of the t338 capture. The kBg (16,16,24) clear is
                    // NOT this screen's interior.
                    {
                        SDL_Rect bf{kBatModeWnd.x0, kBatModeWnd.y0,
                                    kBatModeWnd.x1 - kBatModeWnd.x0 + 1,
                                    kBatModeWnd.y1 - kBatModeWnd.y0 + 1};
                        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
                        SDL_RenderFillRect(ren, &bf);
                    }
                    // tSYS2-BG2 (D44 item 7; docs/re/_wip_tSYS2BG2.md
                    // F1..F14): THE BACKGROUND GALAXY/NEBULA PICTURES. The
                    // vendor's frame painter 0x1d85d draws DISPLAY LIST A
                    // FIRST (0x1d893) and list A is where the kind-4 nebula
                    // items are appended (0x1c350) -- i.e. BEHIND the star
                    // pass 0x1e698 (0x1d89a), behind list B (0x1d8a7) and
                    // behind the object list (0x1d92f). So this paints here,
                    // immediately after the BatModeWnd black fill and BEFORE
                    // the star field. Library = nebulae.shp (batfx.txt line 3,
                    // class 3 at producer 0x1d74a, cache slot 54 measured);
                    // record = the placement-table row index (byte 0 == row,
                    // F3); position = the ring point projected through the
                    // SAME pinhole/focal as the star field (0x53374 with
                    // [win+0x4e6e], F2/F4) with NO current-star subtract
                    // (0x1c299 raw triple vs the object path's 0x1c43d
                    // subtract) -- the ring is WORLD-ANCHORED, so it rotates
                    // with yaw and does not translate between systems; scale
                    // 1.0 always (item+0xf := 0x10000 every frame, 0x1c349)
                    // and the record's own centred bbox makes the blit
                    // CENTRE-anchored (hotspot (-29,-35) of a 72x63 box, the
                    // library metadata slot). Where the library is missing
                    // nothing is drawn -- no invented art.
                    if (nebulaeLib.count() > 0)
                        for (const auto& nb : systemNebulae(
                                 camp.scenarioSeed(), systemCam))
                            blitShapeScaleF(ren, nebulaeLib, nb.rec, nb.pos.x,
                                            nb.pos.y, 1.0);
                    // tSYS2-BG (D43 item 6; docs/re/_wip_tSYS2BG.md F1..F14):
                    // THE DECORATIVE BACKGROUND STAR FIELD. Vendor frame
                    // painter 0x1d85d calls the background pass 0x1e698 as
                    // LAYER 3 — after the fill, BEFORE the object lists — so
                    // it paints here, ahead of the grid/lanes/sun. Every
                    // OTHER galaxy star (no visibility test, F12) as a
                    // cos_star dot 4*type+class, rotated by yaw and NEVER
                    // scaled by zoom (the pass reads the yaw pair 0x4f20/
                    // 0x4f22 and zero times the zoom scalars — F5). Sprite
                    // art is the vendor's own STAR_SHAPES library; where a
                    // record is dims-zero (types 10..12, t200) the vendor
                    // blit walks zero rows = draws NOTHING, so we draw
                    // nothing there either; where the library is missing we
                    // fall back to the port's per-type tint dimmed by the
                    // distance class (no invented art).
                    for (const auto& bg : systemBackground(camp, selected,
                                                           systemCam)) {
                        if (bg.blips && cosStarBgLib.count() > bg.rec &&
                            blitShape(ren, cosStarBgLib, bg.rec, bg.pos.x - 1,
                                      bg.pos.y - 1))
                            continue;
                        if (!bg.blips) continue;   // dims-zero record: NOTHING
                        const RGB tint = neutralTint(bg.type);
                        const uint8_t dim = uint8_t(60 + 65 * bg.cls);
                        SDL_SetRenderDrawColor(ren, uint8_t(tint.r * dim / 255),
                                               uint8_t(tint.g * dim / 255),
                                               uint8_t(tint.b * dim / 255),
                                               255);
                        SDL_Rect dq{bg.pos.x - 1, bg.pos.y - 1, 2, 2};
                        SDL_RenderFillRect(ren, &dq);
                    }
                    if (gridOn) {
                        // tSYS2FOCAL-4 THE VENDOR GRID LATTICE (docs/re/
                        // _wip_tSYS2FOCAL4.md F1..F5, superseding the tSYSSCR-2
                        // fit-gauge drawing): FUN_0001df1c draws a WORLD-space
                        // square lattice (32-unit cells, majors every 5) on the
                        // plane y = zoom*0.125 through the window's own affine
                        // + pinhole (centre words (236,239), focal 726.2952271)
                        // as TWO chord families; at the record R = 4446.7402
                        // only the 27 MAJORS draw (minor gate ds:0x83202 =
                        // 960.0) and the ladder reproduces the t338 capture
                        // 27/27 rows EXACT (mean delta +0.000 px) — the record
                        // camera beats the old fit (F1 0.8374 vs 0.8121 on
                        // scripts/tSYSSCR2_fidelity.py's own metric). Colours:
                        // majors pal97 (20,93,142) (0x1e00b, tSYSSCR-1 F13),
                        // minors pal104 game.pal[104] (0x1dfe9) only while
                        // R < 960 (zs > 4.632 at the record zoom).
                        for (const auto& gl : fieldGridLines(systemCam)) {
                            if (gl.colour == 97)
                                SDL_SetRenderDrawColor(ren, 20, 93, 142, 255);
                            else {
                                const uint32_t ga = chromePaletteArgb(104);
                                SDL_SetRenderDrawColor(
                                    ren, uint8_t((ga >> 16) & 0xff),
                                    uint8_t((ga >> 8) & 0xff),
                                    uint8_t(ga & 0xff), 255);
                            }
                            SDL_RenderDrawLine(ren, gl.a.x, gl.a.y, gl.b.x,
                                               gl.b.y);
                        }
                    }
                    // tSYS2-LANES-P (D43 item 4; docs/re/_wip_tSYS2LANES.md
                    // F14/F15/F16): STAR-LANE DROPLINES. The vendor system
                    // view draws each visible lane of the current system as
                    // a VERTICAL line from a stub point (lane direction at
                    // a fixed radius, updater kind-3 arm 0x1c607 reading the
                    // lane record's cached triple) down to its foot on the
                    // camera plane (0x1c7b4: same x/z, y := plane), colour
                    // pal144 (211,255,8) when the stub is ABOVE the plane,
                    // pal114 (121,0,0) below (0x1c9a7 depth test, renderer
                    // 0x1a525/0x1a531). The t338 yellow streaks ARE these
                    // droplines (probe5: F9-camera inversion fits the two
                    // streaks as vertical droplines, top-end err 2.98/3.29
                    // px, both stubs above the plane = pal144 211,255,8 —
                    // the measured streak colour). Draw BEFORE the sun and
                    // stalks: the t338 streaks abut but never overpaint the
                    // sun glow bbox.
                    for (const auto& ld : systemLaneDrops(camp, selected,
                                                          systemCam)) {
                        if (ld.abovePlane) SDL_SetRenderDrawColor(ren, 211, 255, 8, 255);
                        else SDL_SetRenderDrawColor(ren, 121, 0, 0, 255);
                        SDL_RenderDrawLine(ren, ld.foot.x, ld.foot.y,
                                           ld.top.x, ld.top.y);
                        // tSYS2-LANES-4 (D44 item 5 art half; docs/re/
                        // _wip_tSYS2LANES-F21.md F22..F24): the vendor ALSO
                        // blits a sprite at the lane's PROJECTED STUB POINT —
                        // renderer kind-3 arm 0x1a6d8 pushes frame=[item+7],
                        // x=WORD[item+0x25]>>16, y=WORD[item+0x27]>>16 (the
                        // projected stub, F14) and scale DWORD[item+0xf], and
                        // NOTHING in the producer/updater range suppresses it
                        // for kind 3 (F21: item+0x33 bit2/bit3 are never set
                        // here, and the slot is TABLE[2] = lanes.shp, never
                        // 0xffff). MEASURED 664/664 EXACT palette-index match
                        // on BOTH visible streaks of the t338 capture:
                        // lanes.shp REC 0 at scale16 16100..16112 (0.2457),
                        // centre-anchored (bbox L-59 T-59 R58 B58 -> 29x29 px
                        // on screen), the disc's bottom row abutting the
                        // dropline's first pixel (disc y125..154, line from
                        // y155) — which is why the sprite was invisible to a
                        // probe aimed at probe5's (15 px low) streak top.
                        // Record selector law: lane+0x23 & 3 (producer
                        // 0x1d612..0x1d627). tSYS2LANES-7 CLOSED seam L1:
                        // the port's game::Lane now carries the flag
                        // (Lane::connector = lane+0x23 bit0, the group-pass
                        // provenance bit _wip_tSYS2LANES6 F3/F4), so the
                        // selector is (connector ? 1 : 0) — the MEASURED
                        // 56.sav census {0:50, 1:8} maps unflagged lanes to
                        // rec 0 (the 664/664-fit art above) and the eight
                        // flagged connectors to rec 1.
                        // Scale = sysFieldSpriteScale (the SAME item+0xf law
                        // the planets use, tSYS2PLANETART F11; measured
                        // 0.2457 vs the law's 0.25 at zoom==z, a 1.7% camera
                        // ratio difference, not a different law).
                        const int laneRec =
                            ld.connector ? kLaneShapeRecordFlagged
                                         : kLaneShapeRecord;
                        if (lanesLib.count() > laneRec)
                            blitShapeScaleF(ren, lanesLib, laneRec,
                                            ld.top.x, ld.top.y,
                                            sysFieldSpriteScale(systemCam.zs));
                    }
                    const auto dots = systemOrbits(camp, selected, systemCam);
                    // tP9SYSDEPTH-1 (docs/re/_wip_tP9SYSWITE1.md W11): `dots`
                    // is now SORTED DESCENDING by the vendor depth key
                    // item+0x2f (systemOrbits), matching the vendor's 0x1a39c
                    // sort of list OBJ before the renderer walks it forward
                    // (0x1d81c sort; 0x1a4f8 forward walk 0x1a850/0x1a868):
                    // FARTHEST PAINTED FIRST, nearer bodies overpaint them.
                    // The SUN IS AN ORDINARY ITEM IN THAT SAME SORTED LIST
                    // (0x1c404 forces its y to the camera plane, tSYSZOOM F5,
                    // so its depth key is exactly zoom), so the sun draws at
                    // ITS depth position: after bodies farther than it,
                    // before bodies nearer. The port's sun at
                    // z=sysSunHeightCells gives fieldDepth == zoom exactly
                    // (Yw cancels), the same key value.
                    const double sunDepth =
                        fieldDepth(systemCam, 0.0, 0.0,
                                   sysSunHeightCells(systemCam.zs));
                    bool sunDrawn = false;
                    // tSYSSCR-2 SUN [F8]: the sun floats ABOVE THE DISC
                    // CENTRE (stalk bottom (236,322) projects to plane
                    // (0,0); white core row 237.4 vs plane-centre row 321.7
                    // => lift 5.4 cells at the 30-deg gauge). Glow disc +
                    // white core (measured core (255,255,255) n=37, glow
                    // bbox x154..349 y197..247 — the port draws a compact
                    // core+glow, exact glow texture stays seam S2b).
                    auto drawSun = [&] {
                        sunDrawn = true;
                        // t631-SYSZOOM: the sun's height above the plane is
                        // the CAMERA HEIGHT 0.125*zoom world units (0x1c404
                        // forces bit-0x10 items' y to the camera plane while
                        // the grid plane sits 0.125*zoom BELOW it), so in the
                        // port's fixed-size cells it is kSunLiftCells/zs —
                        // which makes the sun's screen row the principal row
                        // 239 at EVERY zoom (docs/re/_wip_tSYSZOOM.md F5:
                        // user note System-2 "zoom-in focal point = THE SUN").
                        const Pt sun = fieldProject(
                            systemCam, 0.0, 0.0,
                            sysSunHeightCells(systemCam.zs));
                        // tSYS2-SUN (D43 item 3; docs/re/_wip_tSYS2SUN.md F1
                        // +F6, t338 capture column census x233..239 y230..330):
                        // the SUN IS AN OBJECT — it stands on the plane at the
                        // disc CENTRE (its stalk foot measures plane
                        // (-0.13,-0.11) through the tSYSSCR-2 F9 camera law)
                        // and carries its OWN 1-px pal144 (211,255,8) dropline
                        // from the disc down to that foot: 69 pure stalk px
                        // at x236 y248..322, neighbours x233..235/237..239
                        // hold only warm disc colours. Draw order: stalk
                        // UNDER the disc (first stalk px sits 10 px below the
                        // core row 237.4 — the disc overpaints the top).
                        // The port drew glow circles with NO stalk: fixed.
                        const Pt sunFoot = fieldProject(systemCam, 0.0, 0.0, 0.0);
                        SDL_SetRenderDrawColor(ren, 211, 255, 8, 255);
                        SDL_RenderDrawLine(ren, sunFoot.x, sunFoot.y, sun.x, sun.y);
                        if (sun.y >= kBatModeWnd.y0 && sun.y <= kBatModeWnd.y1) {
                            // tP10-SUNSIZE (docs/re/_wip_tP10SUNSIZE.md F1-F6):
                            // the field sun is the STAR's ART RECORD, not a
                            // glow circle. Three measured legs: (a) the field
                            // star item is built with CLASS 1 = suns.shp and
                            // RECORD = star type (_wip_tSYS2PLANETART F4 "the
                            // sun gets art by the same law",
                            // _wip_tSYS2LANES-F20 "CLASS 1 = suns.shp, RECORD =
                            // star type") and renderer 0x1a4f8's shape arm
                            // 0x1a6d8 blits [item+7] at scale [item+0xf];
                            // (b) the sun's measured index set (22 warm
                            // families, t338 capture) is EXACTLY suns.shp
                            // record [star sunType]'s warm set — no other
                            // record covers it (probe3/probe7);
                            // (c) its measured field extent is 18x19 px
                            // (palette-exact component, probe1) and rec 12's
                            // bbox-diff content 76x77 (tA1 law, span-exact for
                            // all 13 records, probe5) at the field sprite scale
                            // 0.25 (scale16 = round(16384*zoom/z),
                            // 0x1c5a3..0x1c77d) draws 19x19 — one px of the
                            // measurement. The old 12-px glow circles (25 px
                            // across) were wrong in BOTH size and substance;
                            // the "vendor sun is 195x50" premise was a
                            // scattered-family bbox over the sun PLUS two warm
                            // planets (_wip_tSYSSCR2 F1's orange predicate),
                            // NOT a sun extent — F1 refutes it.
                            // NAMED RESIDUAL (F5): the vendor blitter's
                            // sub-pixel step-delta lattice is unrecovered, so
                            // the port's nearest resample is not pixel-identical
                            // to the vendor's dither phase — the same
                            // limitation the header disc carries (tSYSSCR7
                            // F16's dest-origin note). Identity is not
                            // claimable offline; the record/scale/placement law
                            // is what is cited.
                            const int sunRec = selected >= 0 &&
                                    selected < int(camp.galaxy().stars.size())
                                ? statusSunSelector(
                                      camp.galaxy().stars[size_t(selected)].type)
                                : -1;
                            const double sunScale =
                                sysFieldSpriteScale(systemCam.zs);
                            bool artDrawn = false;
                            if (sunRec >= 0 && sunRec < int(kLibs[7].count()))
                                artDrawn = blitShapeScaleF(
                                    ren, kLibs[7], sunRec, sun.x, sun.y,
                                    sunScale);
                            if (!artDrawn) {
                                // NO-LIB FALLBACK (data-less harness): the
                                // old flat glow, now sized to the MEASURED
                                // 18x19 disc (radius 9) instead of 12.
                                SDL_SetRenderDrawColor(ren, 97, 36, 24, 255);
                                filledCircle(ren, sun.x, sun.y, 9);
                                SDL_SetRenderDrawColor(ren, 255, 158, 66, 255);
                                filledCircle(ren, sun.x, sun.y, 6);
                                SDL_SetRenderDrawColor(ren, 255, 255, 243, 255);
                                filledCircle(ren, sun.x, sun.y, 2);
                            }
                        }
                    };
                    // tP9-SHIPGONE-3 (docs/re/_wip_tP9SHIPGONE1.md S5g/S5i):
                    // state-4 ships at this star are FIELD OBJECTS — one
                    // kind-2 item per admitted ship (producer 0x1d39c ship
                    // loop, predicate 0x22304; orbited and lane-transit ships
                    // ABSENT), drawn in the SAME depth-sorted pass as the
                    // planets (measured item+0x2f depths 7817..8323 interleave
                    // with the planets' 6726..8013 and the sun's 7453 — one
                    // list, farthest first, tP9SYSDEPTH-1 sort law). Each
                    // draws its DROPLINE first (renderer 0x1a54d runs before
                    // the sprite gate for EVERY item; colour gate 0x1a525
                    // [item+0x1f]: pal144 above the plane, pal114 at it —
                    // measured 13/13), then the sprite: owner's smship lib
                    // (0x1d6f7 WORD[0x6fd60+2*owner], the tSYS2-SHIPART
                    // owner-index law — smshipLibs is already owner-keyed) at
                    // record = hull class (0x1d6f1 byte3, sysShipArtRec),
                    // scale 16384/65536 = 0.25 (measured on all 13 items at
                    // the record camera; the S5i-2 floor law max(0.25,
                    // 0.25*zoom/czm) evaluated at the item's OWN depth).
                    const auto shipObjs =
                        systemShipObjects(camp, selected, systemCam);
                    size_t shipIdx = 0;
                    auto drawShipObj = [&](const SysShipObj& so) {
                        // Sun slot check first (ships interleave with the sun
                        // by depth exactly like the dots below).
                        if (!sunDrawn && !(so.depth > sunDepth)) drawSun();
                        // DROPLINE first (0x1a54d precedes the sprite gate
                        // 0x1a575 for every item kind).
                        if (so.abovePlane)
                            SDL_SetRenderDrawColor(ren, 211, 255, 8, 255);
                        else
                            SDL_SetRenderDrawColor(ren, 121, 0, 0, 255);
                        SDL_RenderDrawLine(ren, so.foot.x, so.foot.y,
                                           so.pos.x, so.pos.y);
                        // tP10-SHIPORDER SELECTION MARKER ON A SELECTED SHIP.
                        // The vendor's highlight law is KIND-AGNOSTIC: clip
                        // rebuild 0x1d662 `or byte[clip+0x33],1` fires for ANY
                        // clip whose record == ds:0x43504 (the selected
                        // object), and the ship clips (kind 2, 0x1d6e6) are in
                        // the SAME clip array as the planet clips — so the
                        // selected SHIP gets the same marker the tSYS2-A
                        // witnesses measured for a planet: 25x24 1-px
                        // PURE-WHITE hollow rect centred on the floating
                        // position, painted UNDER the body art (VEGA's bottom
                        // border row 15/25 px white = the body overpaints it;
                        // same position in the dot loop's stalk -> marker ->
                        // body order). sysSelBox is that measured geometry.
                        if (sysSelShip >= 0 && so.fleetIndex == sysSelShip) {
                            const Rect m = sysSelBox(so.pos);
                            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
                            SDL_Rect r{m.x0, m.y0, m.x1 - m.x0 + 1,
                                       m.y1 - m.y0 + 1};
                            SDL_RenderDrawRect(ren, &r);
                        }
                        // SPRITE (0x1a6d8 blit arm): owner lib x hull-class
                        // record, anchored at the projected point (the
                        // item+0x25/+0x27 anchor law, same as the planets).
                        const int srec = so.artRec;
                        const int nob = int(sizeof(smshipLibs) /
                                            sizeof(smshipLibs[0]));
                        if (so.owner >= 0 && so.owner < nob && srec >= 0 &&
                            srec < int(smshipLibs[so.owner].count())) {
                            // Measured scale law (S5i-2, 18/18 items at the
                            // record camera): scale16 = max(16384,
                            // 16384*zoom/czm) — the floor 0.25 held for every
                            // item whose depth exceeded zoom (all 13 ships).
                            const double ssc = std::min(
                                kFieldSpriteMaxScale,
                                std::max(kFieldSpriteUnitScale,
                                         kFieldSpriteUnitScale *
                                             sysZoomScalar(systemCam.zs) /
                                             (so.depth > 0.0 ? so.depth : 1.0)));
                            blitShapeScaleF(ren, smshipLibs[so.owner], srec,
                                            so.pos.x, so.pos.y, ssc);
                        } else {
                            // HONEST DEGRADED CHROME (no lib for this owner /
                            // data-less harness): a 3-px owner-colour marker
                            // at the projected point, same posture as the
                            // planets' fallback disc.
                            SDL_Color c = so.owner >= 0
                                              ? toSdl(kOwnerRgb[so.owner % 7])
                                              : toSdl(kNeutralRgb);
                            SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                            filledCircle(ren, so.pos.x, so.pos.y, 3);
                        }
                    };
                    // Painter order: far plane rows first (descending depth
                    // = ascending row y); stalks are VERTICAL screen lines
                    // from the plane point UP to the body (F1: stalk bottoms
                    // = plane positions, tops = spheres).
                    for (const auto& d : dots) {
                        // tP9-SHIPGONE-3: ships interleave into the SAME
                        // depth-sorted pass (measured item+0x2f depths span
                        // the planets' range — one list, farthest first; the
                        // vendor renderer 0x1a4f8 walks ONE sorted pointer
                        // array, it does not paint ships in a second pass).
                        while (shipIdx < shipObjs.size() &&
                               shipObjs[shipIdx].depth >= d.depth)
                            drawShipObj(shipObjs[shipIdx++]);
                        // tP9SYSDEPTH-1: the sun slot in the sorted order
                        // (drawn BEFORE the first body nearer than it).
                        if (!sunDrawn && !(d.depth > sunDepth)) drawSun();
                        // stalk (t244 "bodies on yellow stalks"; tSYSSCR-1
                        // F13: measured pal144 (211,255,8) — replaces the
                        // invented (150,140,60)). VERTICAL, not radial: the
                        // vendor stalks hang from the sphere straight down to
                        // the plane point (F1: bottom ends 265..448 at the
                        // body plane coords).
                        SDL_SetRenderDrawColor(ren, 211, 255, 8, 255);
                        SDL_RenderDrawLine(ren, d.base.x, d.base.y,
                                           d.pos.x, d.pos.y);
                        // tSYS2-A SELECTION MARKER (D43 item 2; docs/re/
                        // _wip_tSYS2A.md F3/F4b/F6, witnesses t9G-CRELL 79->81
                        // + t9E-VEGA 11->13): the selected body gets a 25x24
                        // 1-px PURE-WHITE hollow rect CENTRED on its floating
                        // position (box centres on the lifted dot: CRELL
                        // blob-centre (292,214.5) vs box centre (291,215.5);
                        // VEGA (245,217) vs (243,214.5)); PAINTED UNDER the
                        // body art (VEGA's bottom border row reads 15/25 px
                        // white — the sphere overpaints it). The BEFORE
                        // frames have zero such px: no marker unless selected.
                        // This REPLACES the tSYSSCR-1 seam-S5 uncited
                        // colonised-dot ring (the witness entry frames show NO
                        // ring around colonised bodies — the old ring was an
                        // invention the measurement contradicts).
                        if (d.planetIndex == sysSelDot) {
                            const Rect m = sysSelBox(d.pos);
                            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
                            SDL_Rect r{m.x0, m.y0, m.x1 - m.x0 + 1,
                                       m.y1 - m.y0 + 1};
                            SDL_RenderDrawRect(ren, &r);
                        }
                        // tSYS2-PLANET-ART (D44 item 1 "The planets have no
                        // art"; docs/re/_wip_tSYS2PLANETART.md F2/F4/F9/F11/
                        // F12/F13): the field body is a SCALED planets.shp
                        // SPRITE, not a filled disc. Vendor renderer fn
                        // 0x1a4f8 shape arm 0x1a6d8..0x1a707 blits
                        // 0x5d5a1(surface, record table 0x1fc34(mgr 0x9f10c,
                        // slot), record, x, y, 0, 0x48c44, 0, SX=SY, 0) with
                        //   slot   = WORD[sysview_wnd + 0x19c6 + 2*slotfile],
                        //          slotfile = the batfx.txt NAME-TABLE index
                        //          of the shape file (entry 0 =
                        //          "data\planets.shp"; loader 0x1ad37..0x1aef6,
                        //          count [wnd+0x1a8e] @0x1ade9) — so EVERY
                        //          planet in the list shares ONE slot and
                        //          differs only by RECORD (F9);
                        //   record = 5*[planet+0x16] + [planet+0x14] with the
                        //          <55 bounds check at 0x1d4db (the library's
                        //          55 records = 11 terrain rows x 5 size
                        //          steps, F7) = orbitArtRecord();
                        //   scale  = 16384.0*zoom/z in 16.16 (updater 0x1c5a3
                        //          FMUL [0x83052]=16384.0, FSTP 0x1c5da, FISTP
                        //          0x1c76f -> DWORD[item+0xf] @0x1c77d), i.e.
                        //          0.25 at the DEFAULT camera (zoom == z),
                        //          MEASURED: rec39 (95x95 content, the Crell
                        //          II record 5*7+4) renders as a 23-24 px blob
                        //          — 39.8% exact-palette fit at scale 0.24 vs
                        //          21.3% for the best of the other 54 records
                        //          (F12). The 32768.0 immediate at 0x1c5f7 is
                        //          the value WRITTEN when the unreadable
                        //          float-pool trigger [0x4a2] says "too small",
                        //          NOT a bound the result must respect (F11b),
                        //          so the port clamps only the CEILING 2.0
                        //          (131072.0, cited twice: the 0x1c5a9 default
                        //          and the 0x1c755 clamp). FLOAT[item+0xb] =
                        //          1.0 for these items (0x1a281) so it drops
                        //          out; zoom maps to the port's camera zoom zs.
                        //   dest   = anchor + bbox(L,T)*scale (tA1 F2), which
                        //          is exactly blitShapeScaleF's anchor law; the
                        //          anchor is the item's projected point
                        //          (WORD[item+0x25]/[+0x27] >> 16) = d.pos.
                        // RESIDUE (named, not invented away): the fit is 39.8%
                        // exact, not the 0-mismatch the UNSCALED row sphere
                        // achieves (tSYSSCR-8 rec11 0/1175), so the vendor's
                        // sub-1.0 resampling (or the unread fn 0x5bf71, called
                        // once per kind arm at 0x1a56d/0x1a66c/0x1a6a5/0x1a6ce)
                        // is not nearest-on-content. The port uses nearest.
                        const int artRec =
                            camp.orbitArtRecord(selected, d.planetIndex);
                        const double artScale =
                            sysFieldSpriteScale(systemCam.zs);
                        if (artRec >= 0 && kLibs[4].count() > 0 &&
                            artRec < int(kLibs[4].count()) &&
                            blitShapeScaleF(ren, kLibs[4], artRec, d.pos.x,
                                            d.pos.y, artScale)) {
                            // Sprite drawn: the vendor draws NO owner-colour
                            // disc here. The flat owner disc is a CONDITIONAL
                            // overlay the renderer gates on fn 0x39a00 == -1
                            // (0x1a732), and 0x39a00 is the ACTIVE-BUILD gate
                            // (combat.md: build-slot array walk, F3) — i.e. it
                            // marks a planet WITH A BUILD IN PROGRESS, in the
                            // owner's ink 0x13 + 4*T18[owner] (0x1a756..0x1a778).
                            // Draw that marker here instead of blanket-painting
                            // every planet.
                            if (camp.pendingItemFor(selected) >= 0) {
                                // tP9SYSWITE-1 (playtest-9 "strange white
                                // circles over everything"): the vendor's
                                // marker INK is game.pal[0x13 + 4*T18[owner]]
                                // (0x1a756..0x1a778: al = BYTE[[item+1]+0x57],
                                // *0x1ee stride, T18 byte, *4 + 0x13) — the
                                // t9M census T18[race 0]=0 (622/622 saves)
                                // makes the player's marker pal 0x13 = dark
                                // green (0,42,20), NOT the CVD UI palette
                                // kOwnerRgb[0] = {255,255,255} the port drew
                                // (reproduced: scripts/tP9SYSWITE1_shot.sh
                                // --dbg-pending-build, pure-white r7/r4 discs
                                // over the art, pixel-diff exact). Unowned
                                // planets never reach the vendor gate (a
                                // build slot implies an owner, 0x39a00 walk);
                                // 0xf3 keeps this screen's hover-text non-law
                                // default for that unreachable branch.
                                const uint32_t markArgb = chromePaletteArgb(
                                    d.owner >= 0 ? 0x13 : 0xf3);
                                SDL_SetRenderDrawColor(
                                    ren, uint8_t((markArgb >> 16) & 0xff),
                                    uint8_t((markArgb >> 8) & 0xff),
                                    uint8_t(markArgb & 0xff), 255);
                                // tP9SYSWITE-1 RADIUS LAW (0x1a737..0x1a749 +
                                // the 0x5efb8 ellipse push): radius =
                                // WORD[item+0x17] (the bbox RIGHT half-extent,
                                // third 0x5e14d half-extent word, F4) times
                                // the SAME 16.16 scale_float the art blit uses
                                // (= artScale, 0x1a70f..0x1a721) plus the
                                // rounding constant ds:0x82f69, then fistp —
                                // the marker SCALES WITH THE BODY'S ART
                                // RECORD, replacing the invented fixed
                                // d.radius = colonised?7:4 (that fixed radius
                                // + white ink is exactly what the playtest
                                // photographed). WITNESS (run2->run3 pixel
                                // diff, --dbg-pending-build seed 5): the small
                                // body's marker moved 49px/r4 -> 81px/r5 once
                                // the radius tracked the record bbox; the big
                                // body's r7 disc kept its size (its record's
                                // right extent x artScale rounds to 7 at the
                                // witness camera zoom). The rounding constant
                                // is loader-patched (static image reads 0.0,
                                // the runtime value is unrecoverable
                                // statically — named residue); lround models
                                // the conventional +0.5-then-truncate. rx==ry
                                // at both pushes (0x1a77d sar16 twice) so the
                                // ellipse 0x5efb8 degenerates to a filled
                                // circle; r==0 takes its point branch.
                                const auto& mrec = kLibs[4].record(artRec);
                                const int mrad = int(std::lround(
                                    double(mrec.left + int(mrec.width) - 1) *
                                    artScale));
                                filledCircle(ren, d.pos.x, d.pos.y,
                                             mrad < 0 ? 0 : mrad);
                            }
                        } else {
                            // HONEST DEGRADED CHROME: no planets.shp (data-less
                            // harness) or an out-of-domain record (the vendor's
                            // 0xffff no-art slot, renderer gate 0x1a5a3 skips
                            // the blit). Keep the pre-tSYS2-PLANET-ART owner
                            // disc so the field never goes blank.
                            SDL_Color c = d.owner >= 0
                                              ? toSdl(kOwnerRgb[d.owner % 7])
                                              : toSdl(kNeutralRgb);
                            SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, 255);
                            filledCircle(ren, d.pos.x, d.pos.y, d.radius);
                        }
                    }
                    // tP9SYSDEPTH-1: every body farther than the sun
                    // (d.depth > sunDepth for all) -> the sun is the NEAREST
                    // item and paints LAST in the sorted order.
                    // tP9-SHIPGONE-3: flush the SHIPS nearer than every planet
                    // first (the vendor walks the one sorted list to its end;
                    // drawShipObj itself draws the sun first if a ship is
                    // nearer than the sun's depth slot).
                    for (; shipIdx < shipObjs.size(); ++shipIdx)
                        drawShipObj(shipObjs[shipIdx]);
                    if (!sunDrawn) drawSun();
                    // tP10-SHIPCMD-L4 THE RUBBER BAND (docs/re/
                    // _wip_tP10SHIPL4.md F5/F9): the vendor's pending-point
                    // GHOST is a KIND-6 CLIP in the same display list
                    // (stamped 0x1d3d8, projected by the 0x1c248 rebuild arm
                    // while mode 2/3 + no clip hovered + z != sentinel), and
                    // the SHARED clip painter draws it as a LINE through the
                    // 0x5bf71 drawer at 0x1a54d with the dropline palette
                    // gate [clip+0x1f]: pal 114 (below plane) / 144 (above),
                    // OVERRIDDEN to pal 0xf3 (243) exactly while
                    // clip==kind6 && mode==3 (0x1a536..0x1a548). The line
                    // runs the projected foot (frozen x/z at the plane) to
                    // the projected point — the vertical z-line the user
                    // drags. Painted LAST in the sorted pass: the ghost is
                    // appended after the bodies in the rebuild and the
                    // painter walks the sorted list; its exact interleave
                    // depth is UNMEASURED (named seam — the F9 read pins the
                    // colour law, not the sort slot).
                    if (sysPointValid && sysSelShip >= 0 &&
                        (sysPointMode == 2 || sysPointMode == 3)) {
                        // Endpoints in the RECORD frame: the point triple
                        // (frozen x/z, dragged y) and its PLANE FOOT (the
                        // same x/z at the plane height planeRatio*zoom —
                        // the foot the dropline convention draws, same as
                        // every ship/planet stalk above).
                        const double planeYw =
                            kFieldPlaneRatio * sysZoomScalar(systemCam.zs);
                        const Pt head = fieldProject(
                            systemCam, sysPointCursor.x / kFieldWorldPerCell,
                            sysPointCursor.z / kFieldWorldPerCell,
                            (planeYw - sysPointCursor.y) /
                                kFieldWorldPerCell);
                        const Pt foot = fieldProject(
                            systemCam, sysPointCursor.x / kFieldWorldPerCell,
                            sysPointCursor.z / kFieldWorldPerCell, 0.0);
                        // Palette (0x1a525 gate + the 0x1a536..0x1a548 kind-6
                        // override): 114 below the plane, 144 above, 243 for
                        // the WHOLE line while the z-drag is armed (mode 3).
                        const bool abovePlane =
                            sysPointCursor.y < planeYw;  // posY grows down
                        const int pal = sysPointMode == 3   ? 0xf3
                                        : abovePlane        ? 144
                                                            : 114;
                        const uint32_t argb = chromePaletteArgb(pal);
                        SDL_SetRenderDrawColor(
                            ren, uint8_t((argb >> 16) & 0xff),
                            uint8_t((argb >> 8) & 0xff),
                            uint8_t(argb & 0xff), 255);
                        SDL_RenderDrawLine(ren, foot.x, foot.y, head.x,
                                           head.y);
                    }
                    // tGIZMO-TARGETMODE F2 (docs/re/_wip_tGIZMOTARGET.md):
                    // THE TARGET LEADER LINE. The vendor's hover leg
                    // 0x1b2d9..0x1b384 draws a line from the ARMED clip
                    // ([win+0xb3] = the selected ship's clip; the click arm
                    // 0x1b9df stores it on arm) to the HOVERED clip
                    // ([win+0xaf]) — endpoints are the clips' +0x25/+0x27
                    // screen anchors read with sar 16 — through the 0x5bf71
                    // line drawer with the palette index in edi: 0xf3 WHITE
                    // when the msg-0x322 validator ACCEPTED the hovered pair
                    // (`cmp eax,-1`), 0x6b DARK otherwise (help.txt batlw p2:
                    // "WHITE if you are IN RANGE, or DARK if you are OUT of
                    // range"). THE PORT: the hover leg above resolved the
                    // hovered clip + ran the const predicate halves
                    // (attackShip/Planet/LanePredicate — the SAME bodies the
                    // click runs, no second predicate, no mutation); the line
                    // rides that verdict via sysTargetLineColor. THE ARMED
                    // CLIP is the selected ship's field marker (sysSelShip ->
                    // its SysShipObj pos); no ship marker on screen -> NO
                    // LINE (F3: the vendor derefs [win+0xb3] unguarded; the
                    // port guards — named seam). Hover nothing -> kind 0 ->
                    // no line (F4, the 0x1b25b clear). Drawn AFTER the bodies
                    // and the pending-move dropline, BEFORE the hover text —
                    // an overlay, never occluded by what it points at.
                    if (sysArmedGiz >= 0 && sysTargetHover.kind != 0 &&
                        sysSelShip >= 0) {
                        // Resolve BOTH endpoints from THIS frame's projected
                        // vectors (the vendor drawer reads the clips'
                        // +0x25/+0x27 slots, which the updater refreshes
                        // every frame — a moving camera drags the line's
                        // endpoints with the bodies; the hover only sets the
                        // clip IDENTITY, not its pixels).
                        Pt armed{}, tip{};
                        bool armedOk = false, tipOk = false;
                        for (const auto& so : shipObjs)
                            if (so.fleetIndex == sysSelShip) {
                                armed = so.pos;
                                armedOk = true;
                                break;
                            }
                        // BRACES ARE load-bearing (tPUSH12 pre-flight): without
                        // the block around each range-for, C++'s dangling-else
                        // rule binds `else if` to the INNER `if (match)` inside
                        // the loop body, so a kind==1 (planet) or kind==3 (lane)
                        // hover skipped the whole chain and drew no line.
                        // Measured: a kind==1 repro leaves the tip unset (see
                        // docs/re/_wip_tPUSH12.md F4).
                        if (sysTargetHover.kind == 2) {
                            for (const auto& so : shipObjs)
                                if (so.fleetIndex == sysTargetHover.index) {
                                    tip = so.pos;
                                    tipOk = true;
                                    break;
                                }
                        } else if (sysTargetHover.kind == 1) {
                            for (const auto& d : dots)
                                if (d.planetIndex == sysTargetHover.index) {
                                    tip = d.pos;
                                    tipOk = true;
                                    break;
                                }
                        } else if (sysTargetHover.kind == 3) {
                            for (const auto& ld :
                                 systemLaneDrops(camp, selected, systemCam))
                                if (ld.lane == sysTargetHover.index) {
                                    tip = ld.top;  // stub anchor (F2)
                                    tipOk = true;
                                    break;
                                }
                        }
                        if (armedOk && tipOk) {
                            const uint32_t largb = chromePaletteArgb(
                                ascend::ui::sysTargetLineColor(
                                    sysTargetHover.accepted));
                            SDL_SetRenderDrawColor(
                                ren, uint8_t((largb >> 16) & 0xff),
                                uint8_t((largb >> 8) & 0xff),
                                uint8_t(largb & 0xff), 255);
                            SDL_RenderDrawLine(ren, armed.x, armed.y, tip.x,
                                               tip.y);
                        }
                    }
                    // tGIZMO-TARGETMODE F1: THE TARGET-MODE CURSOR. The
                    // vendor's chooser fn 0x1be10 runs per hover msg and
                    // selects MOUSE.SHP record base(2) + (mode==1 ? 8 :
                    // mode 2/3 ? 6 : 0) + (clip under cursor ? 1 : 0) — in
                    // target mode: k10 (light-blue ring) over empty field,
                    // k11 (ring + red cross) over ANY clip. The port installs
                    // the decoded record as the OS cursor whenever the
                    // computed id changes, and restores the arrow the moment
                    // target mode disarms or the field is left. (The +1 term
                    // is ANY clip, F1's honest note — hence
                    // sysTargetClipHovered, not the targetable-only kind.)
                    // THE ACTIVE-WINDOW GATE 0x1be13 ([win+0x41] == active)
                    // maps to: only while the system view owns the screen;
                    // every other screen keeps the arrow (the restore branch
                    // below runs OUTSIDE the system-view paint branch for
                    // exactly this reason).
                    if (sysArmedGiz >= 0 && mouseLib.count() > 11 &&
                        exitCorner == ExitCorner::None && shiftLatch == 0) {
                        // tP19E-SHIFTSHAPE: `shiftLatch == 0` is the vendor's
                        // suppressor on THIS writer. The per-window chooser
                        // fn_0x1be10 reaches the shape slot through the
                        // SUPPRESSING setter 0x5a1e4 with `xor ecx,ecx`
                        // (0x1be50/0x1be54), and 0x5a1e4 returns without calling
                        // 0x30a60 whenever the latch is set and ecx != -1
                        // (0x5a1f0..0x5a1f7). So while SHIFT is held the chooser
                        // cannot write the slot and the latch's k1 stays up even
                        // over a target-mode clip. Same reason the corner glyph
                        // is suppressed (0x547a2/0x547a6).
                        // tP19E-CORNERCURSOR: `exitCorner == None` is the
                        // ONE-SHAPE-SLOT guard. The vendor keeps a single
                        // (cursor-object, shape-index) pair (globals
                        // 0x2e408c/0x2e4074, re-applied only on change at
                        // 0x64ec1..0x64ece), so whoever writes last wins; the
                        // corner glyph wins while a corner is active because at
                        // a corner pixel the pointer is OUTSIDE BatModeWnd
                        // (7,7,465,472) and the per-window chooser fn_0x1be10
                        // only re-asserts a window's own shape on hover
                        // messages that the window receives.
                        const int rec = ascend::ui::sysCursorShape(
                            ascend::ui::SysCursorMode::kTarget,
                            sysTargetClipHovered);
                        if (rec != installedCursorRec) {
                            SDL_Cursor* nc = makeShapeCursor(mouseLib, rec);
                            if (nc) {
                                SDL_SetCursor(nc);
                                if (installedCursor)
                                    SDL_FreeCursor(installedCursor);
                                installedCursor = nc;
                                installedCursorRec = rec;
                            }
                        }
                    }
                    // tSYS2-HOVER-PORT (D44 item 4; docs/re/_wip_tSYS2HOVER.md
                    // F4/F8): the vendor's system-field status text is BARE
                    // ANCHORED TEXT at (win.x1-200, win.y1-30) = (265,442)
                    // for BatModeWnd 7,7,465,472 (tail 0x1d9ab staging
                    // EDX=[win+0x10]-0xc8, EBX=[win+0x14]-0x1e; 0x2fb38 flags
                    // p1=0 = LEFT-aligned; NO frame/box is staged anywhere
                    // in the path), redrawn per hover event (0x1bb1a) and
                    // SKIPPED ENTIRELY with no hover (0x1d984 jmp 0x1d9e8).
                    // This REPLACES the invented '[yours]/[other]/[neutral]'
                    // star line — F8: that content has NO vendor counterpart
                    // at this anchor. Text law sysHoverText (static.txt ids
                    // 3/4/5/8/9/10 verbatim; unowned planet = NO second line
                    // 0x1db76; lane ' to <star>' gated on endpoint visibility
                    // 0x1dd9a; ink 0xf3 white except owned planet 0x13 =
                    // 0x13+4*T18[owner] at the census race-0 value, t9M).
                    // Line 2 rides +kPopupLinePitch (the 0x2fb38 newline
                    // split 0x2fbf8). SHIP hover = SEAM H2 (OQ-019 name gap):
                    // the port draws NOTHING for ships.
                    if (sysHover.kind != SysHoverKind::None) {
                        // Owner display name: the same roster dipName path
                        // the planet window header uses (ui.cpp:~3034); the
                        // vendor reads the stride-20 race-name table at
                        // 0x74590 indexed by the planet owner byte.
                        std::string hOwner;
                        if (sysHover.kind == SysHoverKind::Planet &&
                            sysHover.owned) {
                            const int ho = camp.starOwner(selected);
                            if (ho == ag::kPlayer) {
                                const int ps = camp.playerSpecies();
                                if (roster && ps >= 0 &&
                                    ps < int(roster->size()) &&
                                    !roster->at(size_t(ps)).dipName.empty())
                                    hOwner = roster->at(size_t(ps)).dipName;
                            } else {
                                hOwner = camp.ownerName(ho);
                            }
                        }
                        const SysHoverText ht =
                            sysHoverText(camp, selected, sysHover, hOwner);
                        if (!ht.line1.empty()) {
                            // Ink: game.pal index -> rgb (the chromePaletteArgb
                            // law used by every pal-indexed text in this
                            // screen; 0xf3 white, 0x13 pal19 green).
                            const uint32_t argb =
                                chromePaletteArgb(ht.inkPal);
                            SDL_Color ink{uint8_t((argb >> 16) & 0xff),
                                          uint8_t((argb >> 8) & 0xff),
                                          uint8_t(argb & 0xff), 255};
                            txt.draw(ren, kSysHoverTextAnchor.x,
                                     kSysHoverTextAnchor.y, ht.line1, false,
                                     ink);
                            if (!ht.line2.empty())
                                txt.draw(ren, kSysHoverTextAnchor.x,
                                         kSysHoverTextAnchor.y +
                                             ascend::ui::kPopupLinePitch,
                                         ht.line2, false, ink);
                        }
                    }
                    SDL_RenderSetClipRect(ren, nullptr);
                }
                // console: tSYSSCR-1 FACE LAW [measured exact-colour fit vs
                // the t338 capture, docs/re/_wip_tSYSSCR1 F9/F11/F13]: all 17
                // SHAPEFRAME identities CONFIRMED; content blits at
                // rect + record bbox (left/top) — k7 My^Items (3,1) and k8
                // ABANDON (2,1) fit 1.00 there (the t410 dims-parity refuse
                // is REFUTED). The two TYPE-25 toggles (TOGGRID k0, TOGELEV
                // k6, windows.txt BUTTONSTATE 1) render through the t425c
                // well swap 242->80 when ON (maroon (89,24,56)=pal80; raw
                // navy fit 0.00). OBJECT MODE (no ship selected — the port
                // has no ship model, t256c): the vendor paints the WIDE k7
                // (rect spans W+S) + k9 (spans Z+I) faces over the 103..133
                // row (F11 rect algebra), so the four 31x31 device faces
                // k12..k15 are NOT painted (device mode = seam S1); their
                // HIT rects stay (windows.txt file order, t264 last-match).
                const int batLib = libFor(kScreenSystemView);
                // tSYSSCR-1 WIDE-ROW COMPOSITE [measured composite exact
                // 0.849 (MyItems) / 0.902 (Abandon) vs the t338 capture]:
                // the vendor paints the k9 70x31 button FRAME at the rect
                // FIRST, then overlays the content record — k7 at its bbox
                // (3,1), k8 at (2,1). k7/k8 carry almost NO well pixels
                // (idx242: 14/6 of 759/1133) — the navy well comes from k9.
                // Residual mismatch = the dynamic My^Items emblem glyph
                // (help myitem: the list fills with the SELECTED object's
                // class; the port models no ships, t256c — seam S1).
                // tP14-HOTFACE: THE CONSOLE HOT-FACE LAW (docs/re/
                // _wip_tP14PANEPIC.md F9, 40-frame census of the t338 corpus
                // work/r1/dbg-t338-20261107-224027). The vendor paints the
                // console button UNDER THE POINTER through the palette-
                // TRANSLATION blitter so its well index 242 renders as
                // palette 150 (navy (12,32,48) -> teal (16,69,77)); every
                // other index in the face is byte-identical hot-vs-cold.
                // MEASURED (frame -> last click -> warm rect, one and only
                // one rect warm per frame): 13 (513,118) My^Items; 15
                // (591,118) Other^Items; 29 (486,418) BATROTLEFT; 31
                // (533,410) BATZOOMIN; 45/47/49 (500,70)/(604,70)/(552,70)
                // Pass/Auto/Repeat in turn; 27/28 (572,418) TOGGRID. The
                // face is NOT a pressed/mode face: frames 25-32/39-40/43-44
                // have the pointer OFF the pane and BOTH pane buttons COLD
                // while the pane mode is unchanged, and the momentary
                // hold-axis buttons (msg 50/54, no displayable state) go warm
                // too. EVIDENCE-ROLE: TRIGGER = the generic mouse-over
                // dispatch 0x317d4 (DAT_0007d35e == [win+0x41], the window
                // under the mouse — each console button is its own windows.txt
                // record, so exactly one is under the pointer); PRESENTATION =
                // 0x31a30's steady-slot remap blit FUN_0005cf77/0x5cf96 with
                // [pal_base+0xf2] = 0x96 -> idx 150; cold arm FUN_000317bc
                // plain blit FUN_0005caac. Same mechanism as the ship-design
                // tab hover (_wip_t631SHIPBUILD2R2 F4/F5) and the t425c
                // toggle-ON swap (242->80).
                // TYPE-25 TOGGLES take the other hot arm: TOGGRID is ON
                // (BUTTONSTATE 1) in every t338 frame and paints maroon idx 80
                // (89,24,56) 730 px COLD, but in the only two frames whose
                // pointer is inside its rect (27/28, 572,418) it is idx 202
                // (77,60,85) 660 px — 0x31a30's `[win+0xab] == -1` arm, which
                // remaps through [pal_base+0xf2] = 0xca. OFF+hover is
                // UNWITNESSED (both toggles were ON all session); the code's
                // else-arm says 242->150, ported as such — NAMED SEAM.
                // tP14-HOTFACE: the pointer position for the hot-face test.
                // The vendor's TRIGGER is the window-under-mouse global
                // (DAT_0007d35e vs each record's [win+0x41], dispatch 0x317d4),
                // so the port reads the pointer at paint time exactly as the
                // ship-design tab leg does (ui.cpp tab loop,
                // _wip_t631SHIPBUILD2R2 F5). Logical coords (SetLogicalSize),
                // the same 0..639 space as the kSysCtl rects.
                int hfmx = 0, hfmy = 0;
                SDL_GetMouseState(&hfmx, &hfmy);
                const auto sysCtlHot = [&](SysCtl c) {
                    return inRect(kSysCtl[int(c)].rect, Pt{hfmx, hfmy});
                };
                auto blitFace = [&](SysCtl ctl) {
                    const SysCtlControl& cc = kSysCtl[int(ctl)];
                    const int rec = sysCtlShapeRecord(ctl);
                    if (rec < 0 || batLib < 0) return;
                    const auto& fr = kLibs[batLib].record(rec);
                    const bool toggle = ctl == SysCtl::TogGrid ||
                                        ctl == SysCtl::TogElevation;
                    const bool on = ctl == SysCtl::TogGrid ? gridOn : elevOn;
                    // from == to is exactly blitShape (ui_internal.h), so the
                    // cold path is unchanged by construction.
                    const int well = toggle && on
                                         ? (sysCtlHot(ctl) ? kSysCtlWellOnHotIdx
                                                            : kToggleWellOnIdx)
                                         : (sysCtlHot(ctl) ? kSysCtlWellHotIdx
                                                           : kToggleWellIdx);
                    const bool painted = blitShapePalSwap(
                        ren, kLibs[batLib], rec, cc.rect.x0 + fr.left,
                        cc.rect.y0 + fr.top, kToggleWellIdx, well);
                    if (painted) return;
                    SDL_Rect rr{cc.rect.x0, cc.rect.y0,
                                cc.rect.x1 - cc.rect.x0 + 1,
                                cc.rect.y1 - cc.rect.y0 + 1};
                    SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
                    SDL_RenderFillRect(ren, &rr);
                    SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
                    SDL_RenderDrawRect(ren, &rr);
                    const std::string lbl(1, cc.name[0]);
                    txt.draw(ren, rr.x + 4, rr.y + 8, lbl, false, kText);
                };
                // tSYS2-DETAIL: in object-DETAIL mode the vendor paints NO
                // button faces (k19 fills row 2 y103..133 EXACT 5394/5394
                // with its own chrome and row 1 y55..85 reads pure black
                // under the disc — wip_tSYS2DETAIL F11, both witnesses).
                // tSYS2-ROWCLICK (D44 item 6, docs/re/_wip_tSYS2ROWCLICK.md
                // F2/F3/F5): that suppression is PARENT-BOUNDED, not
                // whole-rail. The vendor detail repaint (fn 0x16420 body rect
                // {466,0,639,94} + the k19 frame record, 174x141 at (466,0))
                // STRUCTURALLY CANNOT touch the bottom console rows: the
                // CRELL witness pair diff is 0 px changed in y403..433 and
                // y442..472 (5394 px of face art per band intact after the
                // row click), while the port's whole-rail gate blanked them to
                // backdrop. The discriminator is the windows.txt PARENT: the
                // BatControlWnd children (Pass/Repeat/Auto y55..85,
                // My^Items/Other^Items + W/S/Z/I y103..133) are the faces the
                // detail frame replaces; the BatModeWnd children
                // (rotate/zoom/grid/elevation y403..433, abandon/recenter
                // y442..472) belong to the FIELD window and paint in BOTH
                // modes. sysview.h sysCtlSuppressedInDetail carries the law.
                for (int i = 0; i < kSysCtlCount; i++) {
                    const SysCtl ctl = static_cast<SysCtl>(i);
                    // tP10-SHIPCMD-L2: in the SHIP-context pane the four
                    // CATEGORY TABS W/S/Z/I (windows.txt BatControlWnd
                    // children, msg 810/811/813/812 -> filter stores
                    // 0/1/5/4, fn 0x156d4 dispatch) are the pane's controls
                    // and paint. NAMED SEAM (F7): the vendor's child
                    // show/hide leg (msg 0x53 via 0x56ca4 at 0x15f6d) for
                    // which button-set is visible per pane mode was not
                    // decoded; windows.txt lists both sets as STATE-16
                    // BatControlWnd children and the planet-detail witness
                    // (tSYS2DETAIL F11) shows row 2 as BARE CHROME there, so
                    // the tabs are painted in SHIP detail only.
                    if (sysDetailShip && (ctl == SysCtl::W ||
                                          ctl == SysCtl::S ||
                                          ctl == SysCtl::Z ||
                                          ctl == SysCtl::I)) {
                        const SysCtlControl& cc = kSysCtl[i];
                        const int rec = kSysCtl[i].shapeFrame;
                        if (batLib >= 0 && rec >= 0 &&
                            rec < int(kLibs[batLib].count())) {
                            const auto& fr = kLibs[batLib].record(rec);
                            blitShape(ren, kLibs[batLib], rec,
                                      cc.rect.x0 + fr.left,
                                      cc.rect.y0 + fr.top);
                        }
                        continue;
                    }
                    if (sysDetail && sysCtlSuppressedInDetail(kSysCtl[i].parent))
                        continue;
                    if (ctl == SysCtl::W || ctl == SysCtl::S ||
                        ctl == SysCtl::Z || ctl == SysCtl::I)
                        continue;  // covered by the wide object-mode faces
                    if (ctl == SysCtl::MyItems || ctl == SysCtl::Abandon) {
                        // wide-row composite: k9 frame under the content.
                        // tP14-HOTFACE F9.3: when the pointer is inside this
                        // rect the FRAME record swaps too (cold navy 1476 px
                        // -> hot 0 navy / 1383 teal over the Other rect; the
                        // My rect's residual ~200 navy px sit inside the k7
                        // content bbox and are the dynamic emblem glyph,
                        // seam S1), so the frame blit takes the SAME swap.
                        const SysCtlControl& cc = kSysCtl[i];
                        if (batLib >= 0) {
                            const int frameRec =
                                kSysCtl[int(SysCtl::OtherItems)].shapeFrame;
                            if (sysCtlHot(ctl))
                                blitShapePalSwap(
                                    ren, kLibs[batLib], frameRec, cc.rect.x0,
                                    cc.rect.y0, kToggleWellIdx,
                                    kSysCtlWellHotIdx);
                            else
                                blitShape(ren, kLibs[batLib], frameRec,
                                          cc.rect.x0, cc.rect.y0);
                        }
                        blitFace(ctl);
                        continue;
                    }
                    blitFace(ctl);
                }
                // tSYSSCR-1 HEADER (rail y0..49; the .tmp backdrop paints
                // NOTHING there — code-drawn zone, F3/F12): star NAME green
                // pal19 (0,170,81) at (515,10), spectral CLASS white at
                // (515,19) (measured bands y10..18 / y19..31, x515; class
                // names static.txt slots 178..190 = starstat TYPE_0..12).
                // tSYSSCR-7c SUN DISC (S2b CLOSED BY MEASUREMENT, law
                // ui/sysview.h + docs/re/_wip_tSYSSCR7.md F13..F17): suns.shp
                // record [star sun-type] RAW at scale 0.2, canvas-anchor
                // placed at sysSunDiscAnchor() (screen (491,29)); the vendor
                // paints it AFTER the band fill + backdrop record and LAST
                // (BPLM chain fill(0)->backdrop(200)->blit(87) at the core
                // pixel), so it composites here BEFORE the name/class text
                // (text is at x515+, the disc ends x498 — order unobservable,
                // vendor order kept anyway). Owner emblem stays seam S2.
                if (selected >= 0 &&
                    selected < int(camp.galaxy().stars.size())) {
                    const auto& s = camp.galaxy().stars[selected];
                    const int owner = camp.starOwner(selected);
                    const int nink = sysHeaderNameInk(owner);
                    const SDL_Color nameCol = nink == 0x13
                        ? SDL_Color{0, 170, 81, 255}
                        : SDL_Color{0xff, 0xff, 0xff, 255};
                    if (sysDetail && !sysDetailShip) {
                        // tSYS2-DETAIL HEADER (docs/re/_wip_tSYS2DETAIL.md
                        // F12, both witnesses): the detail header shows the
                        // OBJECT at the LEFT anchor — emblem rec T17[owner]
                        // at (476,11) (raceflag rec19 fits (476,11) 375/375
                        // px EXACT on 81_row_after AND 13_row_after; the
                        // same rec at (615,10) on the before-frames), the
                        // ink-coloured BOX outline the record itself draws
                        // (181 exact-pal19 px outline x476..512 y11..35 =
                        // rec19's own painted px, 0 from k19), and the
                        // OBJECT NAME at (493,12) in the name ink (green
                        // band y14..21, x493 start on BOTH witnesses;
                        // widths 32/35 px = "Crell II"/"Vega II"). The star
                        // name/class/sun-disc are GONE in detail mode (the
                        // fn 0x16420 repaint covers the whole band).
                        const int erec = sysHeaderEmblemRec(owner);
                        if (erec >= 0 && erec < int(raceflagLib.count()))
                            blitShape(ren, raceflagLib, erec, 476, 11);
                        std::string objName = s.name;
                        // tP10-OTHERITEMS F6: resolve the selected row
                        // through the CURRENT pane mode's list (the click
                        // arm 0x15ef9 is shared by modes 1/4, so sysSelRow
                        // indexes whichever list was on screen).
                        const auto drows =
                            sysPaneMode == 4
                                ? ascend::ui::systemRowListOther(camp,
                                                                 selected,
                                                                 ag::kPlayer)
                                : systemRowList(camp, selected);
                        if (sysSelRow < int(drows.size())) {
                            const SysRow& sr = drows[size_t(sysSelRow)];
                            if (!sr.ship && sr.planetIndex >= 0 &&
                                sr.planetIndex < int(s.planets.size()))
                                objName = s.planets[size_t(sr.planetIndex)]
                                              .name;
                        }
                        txt.draw(ren, 493, 12, objName, false, nameCol);
                    } else if (sysDetailShip && sysSelShip >= 0 &&
                               sysSelShip < int(camp.fleet().size())) {
                        // tP10-SHIPCMD-L2 SHIP-CONTEXT HEADER (D48 L2;
                        // docs/re/_wip_tP10SHIPL2_F2.md F7): fn 0x16420's
                        // mode-2 arm 0x164c3 passes frame k11 + ebx=0 to the
                        // body painter 0x14bc0 — ebx>=0 selects the SHIP arm
                        // 0x14d07..0x14d84: smship[race] lib (word
                        // [race*2+0x6fd60]), record [rec+0xa7]>>24 = HULL
                        // CLASS (the tSYSSCR-9k law, same addresses), own-row
                        // team-block blit, CENTRED by 0x2fed0 in the rect the
                        // caller copies at 0x1648d — the SAME header rect the
                        // planet arm uses. The planet arm's geometry
                        // x474+(158-W)/2, y7+((87-H)>>1) is pixel-witnessed
                        // (tSYS2DETAIL F7); the ship-mode rect is NOT
                        // pixel-witnessed (named seam — same rect passed by
                        // 0x1648d for both arms, so the same centring is
                        // applied). Header emblem+name = the F12 object
                        // header law (emblem T17[owner] at (476,11), object
                        // name at (493,12)); the ship's name datum is the
                        // design name [rec+0x34] (tSHIPYARD-5), the port's
                        // designName. NAMED SEAM: both F12 header witnesses
                        // were PLANET rows; the ship-mode pair is the same
                        // tail of fn 0x16420 running with the ship record.
                        const auto& shp = camp.fleet()[size_t(sysSelShip)];
                        const int harec = sysShipArtRec(shp.hullClass);
                        if (harec >= 0 && shp.owner >= 0 &&
                            shp.owner < 7 &&
                            smshipLibs[shp.owner].count() > harec) {
                            const auto& hr =
                                smshipLibs[shp.owner].record(harec);
                            const int hcx = 474 + (158 - int(hr.width)) / 2;
                            const int hcy = 7 + ((87 - int(hr.height)) >> 1);
                            blitShapeIndexed(
                                ren, smshipLibs[shp.owner], harec,
                                hcx - hr.left, hcy - hr.top,
                                sysShipBlitBlockOffset(sysShipBlit(
                                    true, kSysShipWitnessC88,
                                    kSysShipWitnessC8c, kSysShipWitnessC98,
                                    sysShipT17(shp.owner))));
                        }
                        if (const int erec = sysHeaderEmblemRec(shp.owner);
                            erec >= 0 && erec < int(raceflagLib.count()))
                            blitShape(ren, raceflagLib, erec, 476, 11);
                        static const SDL_Color kShipNameGreen{0, 170, 81,
                                                              255};
                        txt.draw(ren, 493, 12, shp.designName, false,
                                 kShipNameGreen);
                    } else {
                    const int sunRec = statusSunSelector(s.type);
                    const int sunLib = 7;  // suns.shp (kLibFiles order, t427)
                    if (sunRec >= 0 && sunLib < 11 &&
                        kLibs[sunLib].count() > sunRec) {
                        const Pt an = sysSunDiscAnchor();
                        blitShapeScaleF(ren, kLibs[sunLib], sunRec, an.x,
                                        an.y, kSysSunScale);
                        if (sysSunLogged != sunRec) {
                            sysSunLogged = sunRec;
                            std::printf("ui sysview sun rec %d anchor %d,%d "
                                        "scale %g\n",
                                        sunRec, an.x, an.y, kSysSunScale);
                        }
                    }
                    static const SDL_Color kSysClassWhite{255, 255, 255, 255};
                    // tSYSSCR-10 OWNER EMBLEM (S2 CLOSED; law ui/sysview.h +
                    // docs/re/_wip_tSYSSCR10.md): fn 0x16420 tail 0x16672 ->
                    // 0x53dd8 -> raceflag.shp rec T17[owner] TRANSLATED blit
                    // at rect(474,7)+(X 0x8d, Y 3) = (615,10), BEFORE the
                    // name text (0x166c4). Owner loop 0x165b8: sole owner
                    // (mask==1<<r) or co-owner; NO owner -> NO EMBLEM and
                    // the name ink stays 0xf3 WHITE. Witness: raceflag rec19
                    // identity fits (615,10) 375/375 px EXACT
                    // (79_crell_after.png, scripts/tSYSSCR10_flagfit.py).
                    const int erec = sysHeaderEmblemRec(owner);
                    if (erec >= 0 && erec < int(raceflagLib.count())) {
                        blitShape(ren, raceflagLib, erec, kSysHeaderEmblemX,
                                  kSysHeaderEmblemY);
                        static int sysEmblemLogged = -2;
                        if (sysEmblemLogged != erec) {
                            sysEmblemLogged = erec;
                            std::printf("ui sysview emblem rec %d at %d,%d\n",
                                        erec, kSysHeaderEmblemX,
                                        kSysHeaderEmblemY);
                        }
                    }
                    // NAME INK LAW (0x165b8 default 0xf3, 0x16669 override
                    // 0x13+4*T18[owner]): owned = pal 0x13 green (race-0
                    // census value, t9M), unowned = WHITE 0xf3. (nink/nameCol
                    // hoisted to the shared header scope by tSYS2-DETAIL.)
                    txt.draw(ren, 515, 10, s.name, false, nameCol);
                    if (const char* cls = sysStarClass(s.type))
                        txt.draw(ren, 515, 19, cls, false, kSysClassWhite);
                    }
                }
                // BatListWnd (TYPE 10 474,142-632,394): interior BLACK (the
                // backdrop paints nothing inside it, F3; BACKGRNDCOLOR 0).
                // Rows = OWNED objects in this system (help myitem verbatim
                // "fill the list with ... you own"), name pal19 at (477,
                // 147 + 84*i) — measured text bands 147/231/315, pitch 84
                // (F12/F15). The port models ONE colonised world per star
                // (t406): exactly one row when the star is the player's.
                // Row sphere art = tSYSSCR-8/9 (ported); ROW-CLICK ROUTING =
                // tSYS2-A (ported: sysRowHit -> selection + field marker;
                // the detail-panel repaint stays seam S3-detail pending its
                // own measurement, docs/re/_wip_tSYS2A.md F4b).
                {
                    SDL_Rect bl{kBatListWnd.x0 + 1, kBatListWnd.y0 + 1,
                                kBatListWnd.x1 - kBatListWnd.x0 - 1,
                                kBatListWnd.y1 - kBatListWnd.y0 - 1};
                    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
                    SDL_RenderFillRect(ren, &bl);
                    static const SDL_Color kSysNameGreen{0, 170, 81, 255};
                    if (sysDetail && !sysDetailShip) {
                        // tSYS2-DETAIL BUILD-SLOT LIST (fn 0x16741 mode-2 arm
                        // 0x16b2b..0x16c12, wip_tSYS2DETAIL F5/F7/F8/F11):
                        // rows = the SELECTED PLANET's occupied build slots
                        // whose item carries planitem FLAG bit 0x4 (runtime
                        // FLAGS u16@+6 bit k == file FLAG-column value k —
                        // the port table's flags&4 census is exactly the four
                        // orbital specials, campaign.cpp:1197). WITNESS:
                        // Vega II (one flag&4 slot, item 28) shows EXACTLY
                        // ONE row "Orbital Missile Base" (green pal19 text
                        // band y145..151 x481..572); Crell II (no flag&4
                        // slot) shows an EMPTY list (border residue only) —
                        // both after-frames confirm. Row pitch 84 is the
                        // object-row pitch DEFAULT (one-row witness cannot
                        // measure it — named seam); text anchor (481,145)
                        // MEASURED. Item ART (VEGA band y158..210 x518..586)
                        // + grey cost cluster stay NAMED SEAMS (row renderer
                        // 0x33299 family not yet RE'd) — text-only rows.
                        const auto& ps = camp.planetAt(selected);
                        int drow = 0;
                        for (int it : ps.items) {
                            const auto* pi = camp.planetItem(it);
                            if (!pi || (pi->flags & 4) == 0) continue;
                            // tSYS2-DETAIL-2 ITEM ART LAW (fn 0x15428
                            // 0x1543d..0x154d3, docs/re/_wip_tSYS2DETAIL2_F3/
                            // F5): lib = planitem.shp, RECORD == ITEM ID
                            // (0x154b4 `mov al,[esi+1]` = the planitem index
                            // straight as the record arg), CENTRED in the row
                            // rect by the 0x2fed0 helper: content-topleft =
                            // rect.x0 + (rectW - bboxW)/2, rect.y0 +
                            // (rectH - bboxH)/2 (sar-rounded), then the blit
                            // adds the record's signed bbox offset back
                            // (blitShape anchor law) — so the ANCHOR passed
                            // is (cx - rec.left, cy - rec.top). Row rect =
                            // (BatListWnd.x0+1, y0+1+84*i) x
                            // ((x1-1)-(x0+1)) x 84; pitch 84 = installer
                            // `mov word [list+0x8c9],0x54` @0x16ac0.
                            // WITNESS (Vega II, dbg-tSYSSCR9eA-a1 13_row_
                            // after.png): item 28 rec28 bbox(-34,-25,34,28)
                            // 69x54 -> content (518,158), measured ink
                            // 518..586 x 158..210, exact-colour fit 1.0000
                            // vs runner-up 0.2175 (scripts/
                            // tSYS2D2_rowartfit.py). GREY rows (tinted blit
                            // 0x5cf96 + "(depleted)" string-table index 0,
                            // SAME green ink) need a per-cell payload model
                            // the port lacks — named seam, port rows are
                            // always built/full.
                            if (planitemLib.count() == 40) {
                                const auto& sr = planitemLib.record(it);
                                constexpr int kRowRectX = kBatListWnd.x0 + 1;
                                constexpr int kRowRectW =
                                    (kBatListWnd.x1 - 1) - kRowRectX;
                                const int cx = kRowRectX +
                                    (kRowRectW - int(sr.width)) / 2;
                                const int cy = kBatListWnd.y0 + 1 +
                                               84 * drow +
                                               (84 - int(sr.height)) / 2;
                                blitShape(ren, planitemLib, it,
                                          cx - sr.left, cy - sr.top);
                            }
                            txt.draw(ren, 481, 145 + 84 * drow, pi->name,
                                     false, kSysNameGreen);
                            ++drow;
                        }
                    } else if (sysDetailShip && sysSelShip >= 0 &&
                               sysSelShip < int(camp.fleet().size())) {
                        // tP10-SHIPCMD-L2 SHIP-CONTEXT ROW LIST (D48 L2;
                        // docs/re/_wip_tP10SHIPL2_F2.md F2-F7, USER LAW D48
                        // "selecting a ship shows its systems, weapon
                        // systems selectable there"). The vendor's mode-2 arm
                        // 0x168c6 installs painter 0x15218 (pitch 0x54=84 at
                        // 0x16900) over the ship's GIZMO RING (rec+0xab,
                        // stride 7) filtered by [win+0xba] (0x16a32..0x16a6d
                        // include law, ported in ui/sysview.h
                        // sysShipPaneRows). PAINTER 0x15218 per row:
                        //  1. 0x15250 selected && mode==0 -> SOLID 0x96 fill
                        //     of the row rect (0x5e940); grey rows never get
                        //     the bar.
                        //  2. 0x1522a/0x152a4 gizmos.shp (lib slot [DS
                        //     0x6fd7c]) record = THE GIZMO CIDX, centred in
                        //     the row rect by 0x2fed0; mode 2/3 rows blit
                        //     TINTED through block [DS 0x48c33]+0x700
                        //     (0x152bc/0x152df).
                        //  3. 0x152fe slot-active dword != 0: TOGGLEABLE
                        //     items get the row-rect OUTLINE in team ink
                        //     0x13+4*T18[race] (0x1535f call 0x2fe04) — help
                        //     batls "ACTIVE SHIELDS ARE INDICATED BY AN
                        //     OUTLINE"; then the NAME draws unconditionally
                        //     (0x15364): design record start, clip width 91,
                        //     same team ink, left x=rect.x0+2.
                        //  4. mode 2 -> string-table 0 "(depleted)", mode 3
                        //     -> 1 "(insufficient power)" at ebx=0xc, ink 0xf
                        //     (0x153d5..0x15419; the tSYS2DETAIL2 F5 save-RAM
                        //     string table).
                        // Port state: sysGizFilter (the W/S/Z/I tabs),
                        // sysSelGizRow (the click mark). The slot ACTIVE dword
                        // and per-day charges have NO port-side model
                        // (ShipInTransit models slot byte 0 only, GAP-ROW-16;
                        // OQ-019 owns the rest) — rows paint CHARGED/ACTIVE
                        // (mode 0, outline on toggleables), never grey: a
                        // NAMED seam, not an invented state.
                        const auto& shp = camp.fleet()[size_t(sysSelShip)];
                        int catOf[76], flgOf[76];
                        for (int gi = 0; gi < 76; gi++) {
                            const auto* gz = camp.gizmoAt(gi);
                            catOf[gi] = gz ? int(gz->cat) : 0;
                            flgOf[gi] = gz ? gz->flags : 0;
                        }
                        const auto grows = ascend::ui::sysShipPaneRows(
                            shp.designSlots,
                            static_cast<ascend::ui::SysGizFilter>(
                                sysGizFilter),
                            catOf, flgOf);
                        constexpr int kRowX = kBatListWnd.x0 + 1;
                        constexpr int kRowW =
                            (kBatListWnd.x1 - 1) - kRowX;
                        for (int r = 0; r < int(grows.size()) &&
                                      r < (kBatListWnd.y1 - kBatListWnd.y0) /
                                              kSysRowPitch;
                             r++) {
                            const int g = grows[size_t(r)];
                            const auto* gz = camp.gizmoAt(g);
                            if (!gz) continue;
                            const SDL_Rect rr{kRowX, kBatListWnd.y0 + 1 +
                                                              kSysRowPitch * r,
                                              kRowW, kSysRowPitch};
                            // 1. selection bar (0x15250, mode==0 only).
                            if (g == sysSelGizRow) {
                                const uint32_t ba =
                                    chromePaletteArgb(kGizSelBarPal);
                                SDL_SetRenderDrawColor(
                                    ren, uint8_t((ba >> 16) & 0xff),
                                    uint8_t((ba >> 8) & 0xff),
                                    uint8_t(ba & 0xff), 255);
                                SDL_RenderFillRect(ren, &rr);
                            }
                            // 2. the gizmo sprite, centred (0x2fed0 law).
                            if (g < int(gizmoLib.count())) {
                                const auto& gr = gizmoLib.record(g);
                                const int cx = kRowX + (kRowW - int(gr.width)) / 2;
                                const int cy = kBatListWnd.y0 + 1 +
                                               kSysRowPitch * r +
                                               (kSysRowPitch - int(gr.height)) / 2;
                                blitShape(ren, gizmoLib, g, cx - gr.left,
                                          cy - gr.top);
                            }
                            // 3. ACTIVE outline for TOGGLEABLE items
                            // (0x1535f; the port has no slot-active state so
                            // every toggleable row shows it — named seam) in
                            // team ink 0x13+4*T18[race] (tSYSSCR-9M/10 law).
                            const int tnk = sysHeaderNameInk(shp.owner);
                            const SDL_Color inkin = tnk == 0x13
                                ? SDL_Color{0, 170, 81, 255}
                                : SDL_Color{0xff, 0xff, 0xff, 255};
                            if ((gz->flags & 0x20) != 0) {
                                SDL_SetRenderDrawColor(ren, inkin.r, inkin.g,
                                                       inkin.b, 255);
                                SDL_RenderDrawRect(ren, &rr);
                            }
                            // 3b. name, x = rect.x0 + 2, CLIPPED to 91 px
                            // (0x1537a call 0x76c79 width 0x5b before the
                            // 0x2fb38 draw). Port clip = truncate the string
                            // at the vendor font's advance width (advance ==
                            // width law, ui_internal.h VendorText::width).
                            std::string nm = gz->name;
                            while (!nm.empty() &&
                                   txt.width(nm, false) > 91)
                                nm.pop_back();
                            txt.draw(ren, kRowX + 2,
                                     kBatListWnd.y0 + 1 + kSysRowPitch * r + 2,
                                     nm, false, inkin);
                        }
                    } else if (selected >= 0 &&
                        selected < int(camp.galaxy().stars.size())) {
                        const auto& s = camp.galaxy().stars[selected];
                        // tSYSSCR-9 ROW LIST (F46 LOOP A/B: own ships first,
                        // then own-race planets; sysview.h systemRowList —
                        // the t9G CRELL witness list [ship idx0, Crell II
                        // idx1]). t8's row-0 sphere drawing generalises to
                        // the planet rows; ship rows draw the SHIP ARM chrome.
                        // tP10-OTHERITEMS (F3/F4): the pane MODE picks the
                        // list — mode 4 (Other^Items, arm 0x158f3, painter
                        // 0x16c17) is the same two-loop list with BOTH owner
                        // predicates INVERTED (systemRowListOther); the
                        // vendor's mode-1 list at an unowned star is EMPTY,
                        // which is why the ctor seeds mode 4 there (F8), so
                        // dropping the old starOwner==kPlayer paint gate is
                        // mode-1-equivalent AND lets mode 4 draw.
                        const bool otherPane = (sysPaneMode == 4);
                        const auto rows = otherPane
                            ? ascend::ui::systemRowListOther(camp, selected,
                                                             ag::kPlayer)
                            : systemRowList(camp, selected);
                        int row = 0;
                        for (const auto& sr : rows) {
                            if (sr.ship) {
                                // tSYSSCR-9 SHIP ARM (sysview.h S3b law,
                                // witnesses dbg-tSYSSCR9gA/B-a1 2/2): art =
                                // smship{kShipShapeFile[race]} rec
                                // sysShipArtRec(sr.shipHull) — tSYSSCR-9k:
                                // the recidx IS the hull size class, byte3
                                // of [rec+0xa7] (0x14d7a mov + 0x14d84 sar
                                // 0x18 -> 0x2fed0 recidx arg; cap law 780/780
                                // + AI-name law 360/360 across 5 banks,
                                // docs/re/_wip_tSYSSCR9k.md F4-F7; smship
                                // libs hold exactly 4 records, dims grow
                                // with class). Witness rec33 hull 3 -> rec 3.
                                // dest = the SAME
                                // 0x2fed0 centering law as the planet row
                                // (witness: smship19 rec3 145x65 at
                                // (471,320) row 2, left edge EXACT).
                                // t9i TEAM-BLOCK TRANSLATION (was the t9H
                                // "runtime heap" seam, now REFUTED): the
                                // vendor own-row path installs the
                                // [ds:0x48c33] block its selector picks
                                // (0x14dbb..0x14ecc) into ds:0x8308 (0x5cf77)
                                // and blits through 0x5cf96, whose inner loop
                                // reads screen := TABLE[src] (0x5d1c1). The
                                // blocks are measured law data
                                // (ui/teamblock_law.h, byte-identical across
                                // 30 run dirs / 602 saves); rec33's arm
                                // (+0x600) reproduces 0.7579 of the vendor
                                // ship-row pixels vs 0.0427 raw, 0.9455 with
                                // the post-blit painters masked
                                // (docs/re/_wip_tSYSSCR9i.md F2/F4). The
                                // selector ARGS are the witness record values
                                // (c88=1, c8c=c98=0x28, t9G offline-verified)
                                // — the port's ShipInTransit carries no
                                // per-ship damage/fuel state (GAP-ROW-16), so
                                // the record fields are the named seam, NOT
                                // the table. The shipicon pip column stays
                                // seamed-not-drawn (x-form built inside
                                // 0x53e58, rec 0x11 not in the extracted lib).
                                const int owner = sr.shipOwner;
                                // tP10-OTHERITEMS F7 (row painter 0x14bc0
                                // ship arm, runtime bytes 0x14d4e..0x14fba):
                                // the PAINT-STYLE sentinel is -1 (own-row
                                // paint) iff owner == actor; a FOREIGN row
                                // takes branch 0x14f07 = the PLAIN blit
                                // 0x5caac with NO team-colour block, then
                                // the COMMON tail: flag 0x53dd8(rec,owner,
                                // 4,2) and the name in white both draw for
                                // foreign rows too, while the pip loop at
                                // 0x14fa9 is GATED on the sentinel (`je
                                // 0x14fe4` skips it when != -1). The
                                // 0x4aa84 upgrade clause (a category-3 gizmo
                                // range/capacity probe that promotes some
                                // foreign rows to own-paint) is a NAMED
                                // SEAM (F7) — the port draws every foreign
                                // row on the plain path, never guessing.
                                const bool ownRow = (owner == ag::kPlayer);
                                const int arec = sysShipArtRec(sr.shipHull);
                                const bool have =
                                    owner >= 0 && owner < 7 && arec >= 0 &&
                                    smshipLibs[owner].count() > arec;
                                if (have) {
                                    const auto& ar =
                                        smshipLibs[owner].record(arec);
                                    const Pt d = sysShipRowDest(
                                        int(ar.width), int(ar.height), row);
                                    // F7: !ownRow -> SysShipBlit::Raw ->
                                    // blockOffset 0 -> blitShapeIndexed draws
                                    // UNTRANSLATED, exactly the vendor's
                                    // 0x14f07 -> 0x5caac plain-blit branch.
                                    const SysShipBlit arm = sysShipBlit(
                                        ownRow, kSysShipWitnessC88,
                                        kSysShipWitnessC8c,
                                        kSysShipWitnessC98,
                                        sysShipT17(owner));
                                    const int blockOff =
                                        sysShipBlitBlockOffset(arm);
                                    blitShapeIndexed(ren, smshipLibs[owner],
                                                     arec, d.x,
                                                     d.y, blockOff);
                                    // tSYSSCR-9j OWNER FLAG (0x14f30 ->
                                    // 0x53dd8; ship arm paints flag AFTER
                                    // the art, BEFORE the name text):
                                    // raceflag.shp rec T17[race] RAW at
                                    // (477, 147+84*row) — rec19 fit 375/375
                                    // = 1.000 at all three witness rows
                                    // (docs/re/_wip_tSYSSCR9j.md F11). T17
                                    // 255/254/205 = non-human slots: draw
                                    // nothing (out of domain, named seam).
                                    const int frec = sysShipT17(owner);
                                    if (frec >= 0 &&
                                        frec < int(raceflagLib.count()))
                                        blitShape(ren, raceflagLib, frec,
                                                  kSysShipFlagX,
                                                  147 + kSysRowPitch * row);
                                    static int shipRowLogged = -1;
                                    if (shipRowLogged != row) {
                                        shipRowLogged = row;
                                        std::printf(
                                            "ui sysview row%d ship art "
                                            "smship%02d rec %d dest %d,%d "
                                            "%dx%d (team block 0x%x)\n",
                                            row,
                                            camp.speciesRoster().size() >
                                                size_t(owner)
                                                ? camp.speciesRoster()[
                                                      size_t(owner)]
                                                : -1,
                                            arec, d.x, d.y,
                                            int(ar.width), int(ar.height),
                                            blockOff);
                                    }
                                }
                                // Ship name band (vendor 0x14f51..0x14f7c):
                                // 0x2fb38 draws rec+0x34 UNCONDITIONALLY in
                                // ink 0xf = WHITE (witness row2 'Escutcheon
                                // B' white y318..324 x494..557; planet rows
                                // draw rec+0x24 in race-ramp ink 0x13+4*T18
                                // = green). LAW CLOSED tSYSSCR-9L (docs/re/
                                // _wip_tSYSSCR9l.md F2-F7): x = box.x0+18
                                // (=494), y = box.y0+7 (=rowbase+3), wrap
                                // box width, pitch fh+2. The port's
                                // ShipInTransit carries NO name datum (t256c
                                // GAP ROW 16) and the corpus REFUTES any
                                // name-less default (13,395-row census:
                                // player ships ALWAYS custom-named) — band
                                // left empty, named seam, OQ-019 owns the
                                // name datum.
                                // tSYSSCR-9j SHIP-COLUMN PIPS (0x14fba loop,
                                // OWN rows only, painted LAST after the name
                                // text): shipicon.shp rec 0 (8x7, indices
                                // {16,17,19}) at (492 + 5*i, 160 + 84*row),
                                // count = clamp((turn - birth)/100, 0, 10)
                                // (0x4a96c; WITNESSED age 116 -> 1 pip at
                                // x=492, pitch slot x=497 EMPTY — witness fit
                                // 0.824 at row 2, 0.000 all other rows;
                                // docs/re/_wip_tSYSSCR9j.md F11). RAW paint:
                                // the helper's ramp template is IDENTITY at
                                // this call site (F5/F10b — the 0x11 arg is
                                // the Y coordinate, the race arg is dead).
                                const int npips = sysShipPipCount(
                                    camp.turn(), sr.shipBirth);
                                if (npips > 0 && ownRow &&
                                    shipiconLib.count() > 0) {
                                    for (int pi = 0; pi < npips; pi++)
                                        blitShape(ren, shipiconLib, 0,
                                                  kSysShipPipX0 +
                                                      kSysShipPipPitch * pi,
                                                  147 + kSysRowPitch * row +
                                                      13);
                                    static int pipLogged = -1;
                                    if (pipLogged != row) {
                                        pipLogged = row;
                                        std::printf(
                                            "ui sysview row%d ship pips %d "
                                            "at %d,%d pitch %d\n",
                                            row, npips, kSysShipPipX0,
                                            147 + kSysRowPitch * row + 13,
                                            kSysShipPipPitch);
                                    }
                                }
                            } else {
                                // tSYSSCR-8 S3 SPHERE (law sysview.h +
                                // docs/re/_wip_tSYSSCR8.md F7..F13):
                                // planets.shp rec 5*terrain+size UNSCALED,
                                // content top-left = (525+off(W),
                                // 166+84*i+off(H)), off = vendor arith halve
                                // of (37 - dim). Vendor fn 0x14bc0 order:
                                // fill -> sphere -> name (sphere BEFORE
                                // text). Witness: t338 row 0 rec11 0/1175 px,
                                // row 2 rec31 0/1119.
                                // tP10-OTHERITEMS F9/F10: a mode-4 row may be
                                // a FOREIGN or UNCOLONISED orbit (the vendor's
                                // LOOP-B array is the star's FULL planet
                                // array, owner byte [pl+0x57] per RECORD).
                                // The vendor draws the RECORD's own
                                // terrain/size art; the port's per-orbit art
                                // table orbitArtRecord (tSYSSCR-18) is that
                                // record, so non-own orbits draw their own
                                // sphere while the player's colony keeps the
                                // witnessed PlanetState selector.
                                const bool ownOrbitRow =
                                    sr.planetOwner == ag::kPlayer &&
                                    sr.planetIndex ==
                                        camp.colonisedOrbit(selected);
                                const int srec = ownOrbitRow
                                    ? statusPlanetSelector(
                                          camp.planetAt(selected).terrainRow,
                                          ag::Campaign::sizeClassFor(camp
                                                              .planetAt(
                                                                  selected)
                                                              .surfaceCells))
                                    : camp.orbitArtRecord(selected,
                                                          sr.planetIndex);
                                if (srec >= 0 && kLibs[4].count() == 55) {
                                    const auto& r = kLibs[4].record(srec);
                                    blitShape(ren, kLibs[4], srec,
                                              kSysRowRectX0 +
                                                  sysRowCenterOff(
                                                      int(r.width)),
                                              kSysRowRectY0 +
                                                  kSysRowPitch * row +
                                                  sysRowCenterOff(
                                                      int(r.height)));
                                    // tSYSSCR-9j OWNER FLAG on PLANET rows
                                    // too (planet arm 0x14c97 calls the SAME
                                    // 0x53dd8 helper, gate [pl+0x57]!=0xff =
                                    // has-owner): raceflag rec T17[owner]
                                    // RAW at (477, 147+84*row), BEFORE the
                                    // name text (0x14c97 < 0x14cf8). Witness:
                                    // rec19 fits 1.000 at (477,147) and
                                    // (477,231) — the t8 grab rows
                                    // (_wip_tSYSSCR9j.md F11). tP10-OTHERITEMS
                                    // F10: the gate is the row's OWNER BYTE —
                                    // an UNCOLONISED mode-4 row (owner 0xFF,
                                    // the port's -1) draws NO flag (0x14c81
                                    // `je 0x14cc3` skips both flag and ramp).
                                    if (sr.planetOwner >= 0) {
                                        const int pfrec =
                                            sysShipT17(sr.planetOwner);
                                        if (pfrec >= 0 &&
                                            pfrec < int(raceflagLib.count()))
                                            blitShape(ren, raceflagLib, pfrec,
                                                      kSysShipFlagX,
                                                      147 + kSysRowPitch *
                                                                  row);
                                    }
                                    static int sysRowLogged = -1;
                                    if (sysRowLogged != srec) {
                                        sysRowLogged = srec;
                                        std::printf("ui sysview row%d sphere "
                                                    "rec %d dest %d,%d "
                                                    "size %dx%d\n",
                                                    row, srec,
                                                    kSysRowRectX0 +
                                                        sysRowCenterOff(
                                                            int(r.width)),
                                                    kSysRowRectY0 +
                                                        kSysRowPitch * row +
                                                        sysRowCenterOff(
                                                            int(r.height)),
                                                    int(r.width),
                                                    int(r.height));
                                    }
                                }
                                if (!s.planets.empty() &&
                                    sr.planetIndex < int(s.planets.size())) {
                                    // tP10-OTHERITEMS F10 NAME INK (planet
                                    // arm 0x14c6b..0x14cbf): default ink
                                    // 0xf3 WHITE; a row WITH an owner gets
                                    // 0x13 + 4*T18[owner] (measured T18 =
                                    // {0,1,6,2,2,...} unanimous across saves
                                    // 54/55/56 — owner 0 -> 0x13 = pal19
                                    // green, exactly the mode-1 own-row ink
                                    // the port already drew). An UNCOLONISED
                                    // row never indexes T18 (0x14c81 je), so
                                    // it draws WHITE.
                                    const int pink = ascend::ui::
                                        sysPlanetNameInk(sr.planetOwner);
                                    const uint32_t pa = chromePaletteArgb(
                                        pink);
                                    const SDL_Color pc{
                                        uint8_t((pa >> 16) & 0xff),
                                        uint8_t((pa >> 8) & 0xff),
                                        uint8_t(pa & 0xff), 255};
                                    txt.draw(ren, 494, 147 + kSysRowPitch * row,
                                             s.planets[sr.planetIndex].name,
                                             false, pc);
                                }
                            }
                            ++row;
                        }
                    }
                }
            } else if (screen == kScreenShipDesign) {
                // tPLN2-5 SHIPDESSCREEN (D43 item 5, windows.txt ln 862-1002;
                // law docs/re/_wip_tPLN2-5.md T6/T9/T10). LAYOUT (measured):
                // panel rect 7,114-476,472 (ln 871-874); t631-SHIPBUILD2-A:
                // the FRAME IS NOW THE VENDOR'S — 8shipdes.tmp rec0 (640x480
                // full-screen chrome, docs/re/_wip_t631SHIPBUILD2.md F3,
                // 5/5 frame lines matched to the user screenshot) blits at
                // (0,0) under everything on this screen; the vector rect the
                // tPLN2-5 stand-in drew is REMOVED (the backdrop's divider
                // lines replace it; the rect math kShipDesignPanel stays for
                // hit-testing). THE SEVEN TAB TILES at the
                // windows.txt rects with 8shipdes.shp records 1..7 (rec width
                // 30/69/30/30/30/30/30 matches the rect widths FILE-ORDER,
                // T10 — the SHAPEFRAME n -> record n-1 family); GIZLIST
                // 485,86-632,471 rows at y 89 pitch 64 (t253 witness band
                // census), rows = the t264-pinned category list for the
                // selected tab. NAMED SEAMS: per-row gizmo ICON art (record
                // indices unmeasured — names only), the equipped-slot column
                // and cargo band (t253 geometric id only), per-ship design
                // STATE (OQ-019 — the port has no design model; the panel
                // shows the tab's AVAILABLE gizmo list, the same list law the
                // research ALLOWS join uses).
                SDL_Rect dp{kShipDesignPanel.x0, kShipDesignPanel.y0,
                            kShipDesignPanel.x1 - kShipDesignPanel.x0 + 1,
                            kShipDesignPanel.y1 - kShipDesignPanel.y0 + 1};
                // t631-SHIPBUILD2-A: the vendor's frame replaces the vector
                // rect (8shipdes.tmp rec0, full-screen chrome, blit FIRST so
                // every content layer paints over it — the tSYSSCR-1
                // 16battle.tmp precedent). The vector rect survives ONLY as
                // the fallback when the lib refused to load.
                if (shipdesTmpLib.count() > 0)
                    blitShape(ren, shipdesTmpLib, 0, 0, 0);
                else {
                    SDL_SetRenderDrawColor(ren, kLane.r, kLane.g, kLane.b,
                                           255);
                    SDL_RenderDrawRect(ren, &dp);
                }
                // tP10-SHIPBGR (docs/re/_wip_tP10SHIPBGR.md F2/F3/F6): the
                // GIZLIST paints ITS OWN background and frame — the TYPE-10
                // list window class prologue 0x32950 fills the whole window
                // rect 485,86-632,471 with the window's background byte
                // [win+0xc5] = 0xf2 (ctor 0x32596) via 0x5e940, then draws the
                // four rect edges in the border byte [win+0xc4] = 0x31 (ctor
                // 0x32589) with five 0x5bf71 line calls. The port never
                // ported that prologue, so the rail showed the app backdrop
                // (16,16,24) through the 8shipdes.tmp chrome — the chrome
                // record writes ZERO pixels inside the rail rect (F4).
                // WITNESS: t253 design2_defenses_game.png rail interior
                // 43788/57128 px = palette 0xf2, and all 1060 perimeter
                // samples of the rect are palette 0x31; navy extent exactly
                // x 486..631 / y 87..470 = the rect inset by the 1-px frame.
                // EVIDENCE ROLE: PRESENTATION only (D46). The rect overlaps
                // neither the tab pad (ends y 76) nor the two black fills
                // below (x <= 476), so its position in the pass order is
                // not load-bearing here.
                {
                    const SDL_Rect railFill{
                        kGizListRect.x0, kGizListRect.y0,
                        kGizListRect.x1 - kGizListRect.x0 + 1,
                        kGizListRect.y1 - kGizListRect.y0 + 1};
                    const uint32_t bg = chromePaletteArgb(kGizListBgPal);
                    SDL_SetRenderDrawColor(
                        ren, uint8_t((bg >> 16) & 0xff),
                        uint8_t((bg >> 8) & 0xff), uint8_t(bg & 0xff), 255);
                    SDL_RenderFillRect(ren, &railFill);
                    const uint32_t bd = chromePaletteArgb(kGizListBorderPal);
                    SDL_SetRenderDrawColor(
                        ren, uint8_t((bd >> 16) & 0xff),
                        uint8_t((bd >> 8) & 0xff), uint8_t(bd & 0xff), 255);
                    // The 0x5bf71 rect frame: four edge lines on the rect
                    // boundary itself (witness: full-height columns at x0 and
                    // x1, full-width rows at y0 and y1).
                    SDL_RenderDrawRect(ren, &railFill);
                }
                // tP9-SHIPBUILD-B3 (docs/re/_wip_tP9SHIPB3.md W2/W9): the
                // vendor's paint fn OPENS with two palette-0 (black) fills
                // before anything else (0x4e745 and 0x4e787, both
                // `push 0; call 0x5e940` — the fill helper's stack arg is
                // the palette INDEX, game.pal[0] = (0,0,0)): the RIGHT
                // COLUMN {330,114..476,472} and the HULL-CELL BOX
                // {7,345..329,472}. They paint OVER the full-screen chrome
                // art (the t253 native witness measures 83% palette-0 black
                // in both regions of the original; the rewrite showed the
                // 8shipdes.tmp backdrop navy through). Painted FIRST, so the
                // grid diamonds and everything later layer over them exactly
                // as in the vendor pass order.
                {
                    const SDL_Rect rcFill{
                        kDesignRightColBox.x0, kDesignRightColBox.y0,
                        kDesignRightColBox.x1 - kDesignRightColBox.x0 + 1,
                        kDesignRightColBox.y1 - kDesignRightColBox.y0 + 1};
                    const SDL_Rect hbFill{
                        kDesignHullBox.x0, kDesignHullBox.y0,
                        kDesignHullBox.x1 - kDesignHullBox.x0 + 1,
                        kDesignHullBox.y1 - kDesignHullBox.y0 + 1};
                    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
                    SDL_RenderFillRect(ren, &rcFill);
                    SDL_RenderFillRect(ren, &hbFill);
                }
                for (int t = 0; t < 7; ++t) {
                    const auto& tb = kShipDesignTabs[t];
                    SDL_Rect tr{tb.rect.x0, tb.rect.y0,
                                tb.rect.x1 - tb.rect.x0 + 1,
                                tb.rect.y1 - tb.rect.y0 + 1};
                    // t631-SHIPBUILD2-R2 F2/F6: the tab FACE is SHAPEFRAME
                    // record n (WEAPONS SF2 -> rec2 ... SPECIAL SF8 ->
                    // rec8), NOT t+1 (the tPLN2-5 T10 n-1 mapping was a
                    // pre-tA1-dims artefact; rec1 is the hull-grid HOVER
                    // FRAME and rec0 the EMPTY diamond, 0x4e886/0x4e903).
                    // MEASURED: every inactive tab is pixel-exact vs its
                    // record (t253 corpus, 21/21 states); the tab UNDER THE
                    // MOUSE re-blits through the translated blitter with
                    // palette slot 242 -> 150 (navy well -> teal):
                    // TRIGGER mouse-over dispatch 0x317d4 (DAT_0007d35e ==
                    // win+0x41), hot paint FUN_00031a30 remap arm
                    // FUN_0005cf77/0x5cf96 with steady [pal+0xf2]=0x96;
                    // cold arm = plain blit 0x31899/0x3189f. NO selection
                    // marker on the face (reopen_game: ENERGY selected,
                    // mouse off-pad -> RAW face, pixel-identical to the
                    // hovered-tab shot's other tabs) — the old
                    // SDL_RenderDrawRect selection box had no vendor
                    // counterpart and is REMOVED. docs/re/
                    // _wip_t631SHIPBUILD2R2.md F2/F4/F5.
                    const int faceRec = t + 2;
                    if (faceRec < int(shipdesLib.count())) {
                        int mx = 0, my = 0;
                        SDL_GetMouseState(&mx, &my);
                        if (inRect(tb.rect, Pt{mx, my}))
                            blitShapePalSwap(ren, shipdesLib, faceRec,
                                             tb.rect.x0, tb.rect.y0,
                                             kTabWellIdx, kTabWellHoverIdx);
                        else
                            blitShape(ren, shipdesLib, faceRec, tb.rect.x0,
                                      tb.rect.y0);
                    } else
                        SDL_RenderDrawRect(ren, &tr);
                }
                // GIZLIST rows for the selected tab (t264 category law +
                // tSHIPYARD-3 F9 research gate 0x4dcb4: the rail lists ONLY
                // research-owned gizmos of the category — entry[+0x3]==0xff or
                // the owner bit on restree row entry[+0x3]). THE ROW LAW IS
                // THE VENDOR'S (tSHIPYARD-4b F2..F4, row painter 0x4d6c4
                // installed by the design init 0x4df8a over the generic
                // 0x1d8e8): row rect top = Y0+1 = 87 pitch 64 (0x32a48 loop +
                // init 0x4df95); per row the ICON blits FIRST — gizmos.shp
                // RECORD == GIZMO ID at anchor (X0+1+0x3f, rowTop+0x2d) plus
                // the record's signed bbox (0x4d704..0x4d70b; witness: icon
                // ink 516..583 = the 68px record centred on 549.5, y rowTop+9
                // ..+60) — THEN the NAME in pen game.pal 0xf3 (0x2fb8f straddle
                // leg writes 0xf3, not 0xff) with NO background fill, glyph
                // band at rowTop+2 and CENTRED ON THE ANCHOR COLUMN x=549
                // (witness: six names 43..90 px wide, centres 548.5..549.5);
                // and the SELECTED row gets a SOLID palette-0x96 bar over the
                // whole row rect (0x4d6cc -> 0x5e940 rep-stos of the byte
                // replicated 4x), gated on the LIST CURSOR [win+0x8cf] — a
                // field distinct from the selected gizmo [win+0xbb]: it inits
                // 0xffff, is written ONLY by the row click 0x3326a, and is
                // cleared by every rail refill (0x32fdc tail), so a fresh-
                // open or just-tab-switched rail shows NO bar (t253 witness:
                // zero 0x96 px in the rail on all twenty screens).
                const auto rows = ascend::ui::shipDesignRailRows(
                    designGizmos(), designTabMsg, camp.playerTechs());
                for (int r = 0; r < int(rows.size()) &&
                                r < kGizListRowsVisible; ++r) {
                    const auto* g = camp.gizmoAt(rows[size_t(r)]);
                    if (!g) continue;
                    std::string nm = g->name;
                    for (auto& c : nm)
                        if (c == '^') c = ' ';  // loader display law
                    const auto g2 = ascend::ui::gizRowGeom(
                        r, txt.width(nm, false));
                    const int rowTop = g2.rowTop;
                    if (r == designRailCursor) {
                        // 0x5e940 clips the row rect to [x0+1 .. x1-1]
                        // (paint loop 0x32a0b..0x32a42 builds exactly that).
                        const uint32_t ba =
                            chromePaletteArgb(kGizSelBarPal);
                        SDL_SetRenderDrawColor(
                            ren, uint8_t((ba >> 16) & 0xff),
                            uint8_t((ba >> 8) & 0xff), uint8_t(ba & 0xff),
                            255);
                        const SDL_Rect bar{kGizListX + 1, rowTop,
                                           632 - kGizListX - 1,
                                           kGizListPitch};
                        SDL_RenderFillRect(ren, &bar);
                    }
                    // ICON FIRST (text overdraws it on overlap, 0x4d70b then
                    // 0x4d740). 0x5caac places the record at the ANCHOR plus
                    // the record's signed bbox (rec+8/+0xc), so the anchor
                    // (X0+1+0x3f, rowTop+0x2d) gets the bbox offsets added
                    // explicitly — blitShape takes a TOP-LEFT, unlike
                    // blitShapeScaleF (the same +rec.left/+rec.top form the
                    // other call sites use). Witness: anchor (549, rowTop+45)
                    // with L=-33/R=+34 puts ink at 516..583 (measured 516..583)
                    // and T=-36/B=+15 at rowTop+9..rowTop+60 (measured).
                    if (rows[size_t(r)] >= 0 &&
                        rows[size_t(r)] < int(gizmoLib.count())) {
                        const auto& gr = gizmoLib.record(rows[size_t(r)]);
                        blitShape(ren, gizmoLib, rows[size_t(r)],
                                  g2.anchorX + gr.left,
                                  rowTop + g2.iconDy + gr.top);
                    }
                    const uint32_t ta = chromePaletteArgb(0xf3);
                    const SDL_Color pen{uint8_t((ta >> 16) & 0xff),
                                        uint8_t((ta >> 8) & 0xff),
                                        uint8_t(ta & 0xff), 255};
                    txt.draw(ren, g2.textX, g2.textY, nm, false, pen);
                }
                // THE DESIGN-SCREEN READOUT (tSHIPYARD-5 repaint 0x4ebe5..
                // 0x4ec30 + tSHIPYARD-6 F1..F3 docs/re/_wip_tSHIPYARD6.md,
                // tROSTERREADOUT docs/re/_wip_tROSTERREADOUT.md):
                // sprintf(pool[0x281e] == `%s "%s"%s`, RACE, name, suffix) —
                // designReadout() is that format verbatim.
                // arg1 (tROSTERREADOUT, CLOSED): 0x4ebf7..0x4ec1f indexes the
                // stride-20 name table DAT 0x74590 with byte +1 of the
                // PLAYER's diplomacy row (0x12e16 + 0x1ee*r + 1), which the
                // roster writer 0x3e6bc fills with the row's SPECNUM. The
                // table is the 21-race SPECNUM table (Minions..Nimbuloids),
                // byte-constant across 81/81 distinct save combos and equal
                // to static.txt's race block lines 302-323
                // (scripts/tROSTERREADOUT_names.py RC=0) — so arg1 ==
                // kRaceNames[speciesRoster()[0]] (tSYSSCR-21: roster index 0
                // IS the player's specnum). The earlier "Campaign carries no
                // species roster" blocker was STALE twice over: the accessor
                // exists (campaign.h speciesRoster) and the suffix arg3 was
                // already closed by tSHIPYARD-6, so the WHOLE format ships.
                // arg2 == [[win+0xab]+0x34] = the design NAME (0x4ebec/
                // 0x4ebf4), which the corpus shows defaults to the HULL-CLASS
                // NAME (40608 live rows carry "Small"/"Medium"/"Large"/
                // "Enormous" verbatim; scripts/tSHIPYARD5_hullname.py, 4141
                // saves) and which redesign 0x49838 re-copies unconditionally
                // on every hull change.
                // arg3 IS MEASURED (tSHIPYARD-6 F1/F3): a BUILD-TIME
                // ESTIMATE, not a title. pool[0x87] == " (%d Day%s)" with the
                // plural pool[0x1c] "" / pool[0x1d] "s" chosen by cmp days,1
                // (0x4ebb6..0x4ebc2); days = 0x47010(cost, IND, acc) at
                // 0x4eb98..0x4eba8 from the ORDER DESTINATION's industry
                // ([dest+0x44]) and production bank ([dest+0x50]) — the port's
                // buildAccFor/channelWordsFor pair for the star the design
                // screen was opened from, and statusDays IS 0x47010 (already
                // pinned in statuslist.h). The cost is 0x4a41c: the per-hull
                // table {70,170,240,410} at obj1 0x687c (one distinct value in
                // 4141/4141 saves) plus the gizmo Industry column over the
                // OCCUPIED slots below cap (0x4a3ec bound is EXCLUSIVE, so the
                // phantom slot at index == cap costs nothing).
                // 0x4ebaf `cmp eax,0xffff / je 0x4ebe5` skips ONLY the suffix:
                // 0x4ebe5 (the name sprintf) is the jump TARGET, so with no
                // estimate the name still paints. tSHIPYARD-5 F3/F5 read that
                // compare as -1 and the jump as skipping the whole readout —
                // both corrected in F3.
                // REMAINING SEAM (draw POSITION only): the style block is
                // copied from DAT 0x6978 (0x4eb46 `mov esi, 0x6978; mov ecx,
                // 0xc; rep movsd`), which is RUNTIME state (all-zero in every
                // banked save), so the pixel anchor needs live RAM — D41 is
                // unanswered, so the port keeps drawing at the panel's
                // top-left.
                // tP9-SHIPBUILD-B3 (docs/re/_wip_tP9SHIPB3.md W2/W4/W8):
                // the vendor's [win+0xbd] leg (0x4eae3..0x4ec84) FIRST fills
                // the NAME BOX {7,7..304,102} palette 0 black (0x4eb1f),
                // THEN blits the race flag (0x4eb39 -> 0x53dd8: raceflag.shp
                // record = the player's race byte ds:0x7458e -- the same
                // index the t426 plaque uses at ui.cpp's kPlaqueX site -- at
                // rect+(3,3) = (10,10); rec0 decoded with the port's shp.h
                // law is 15x25 bbox (0,0) with its OWN pal-19 outline + 0xf2
                // interior + pal 10..13 glyph, matching the native t253
                // witness columns x 10/24 rows y 10/34 exactly), and only
                // THEN draws the readout name + stat bars below. The dirty
                // flag needs no port state (this screen repaints wholesale).
                // The rewrite previously let the navy backdrop show through
                // with no flag at all (t688 witness: 91% navy-ish vs the
                // original's 93% palette-0 black + flag ink at 10..24).
                {
                    const SDL_Rect nb{kDesignNameBox.x0, kDesignNameBox.y0,
                                      kDesignNameBox.x1 - kDesignNameBox.x0 + 1,
                                      kDesignNameBox.y1 - kDesignNameBox.y0 + 1};
                    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  // palette 0
                    SDL_RenderFillRect(ren, &nb);
                    const int psFlag = camp.playerSpecies();
                    if (psFlag >= 0 && psFlag < int(raceflagLib.count()))
                        blitShape(ren, raceflagLib, psFlag, kDesignFlagX,
                                  kDesignFlagY);
                }
                if (const auto sv = designSlotsView(); sv.first != nullptr) {
                    // t631-SHIPINPROG-A2: the readout reads the BOUND record
                    // (vendor 0x4a41c runs on [win+0xab], kind-1 mid-build
                    // included) — orbiter slots else the queue's pending
                    // slots; hull class likewise.
                    const int hc = designHullClass();
                    const int cap = ascend::ui::kHullCapTable[hc];
                    std::vector<int> modCost;
                    for (int s = 0; s < cap && s < 25; ++s) {  // EXCLUSIVE cap
                        const int gid = (*sv.first)[size_t(s)];
                        if (gid == 0xff) continue;  // 0x4a3f5
                        if (const auto* g = camp.gizmoAt(gid))
                            modCost.push_back(g->industry);  // gizmo +0x46
                    }
                    const int cost = ascend::ui::designBuildCost(hc, modCost);
                    const int ind = designShipStar >= 0
                                        ? camp.channelWordsFor(designShipStar).ind
                                        : 0;
                    const int acc = designShipStar >= 0
                                        ? camp.buildAccFor(designShipStar)
                                        : 0;
                    // arg1: the player's race name from the measured 21-race
                    // table (0x74590 == kRaceNames), indexed by the player's
                    // specnum == speciesRoster()[0] (the dip-row +1 law).
                    const auto& ros = camp.speciesRoster();
                    const int pspec = ros.empty() ? camp.playerSpecies()
                                                  : ros[0];
                    const char* raceName =
                        pspec >= 0 && pspec < 21
                            ? ascend::game::kRaceNames[pspec]
                            : "";  // out-of-domain: no prefix (never seen:
                                   // 81/81 combos resolve in-domain)
                    const std::string nm = ascend::ui::designReadout(
                        raceName, designNameView(),
                        statusDays(cost, acc, ind));
                    // DRAW POSITION tSTYLEBLOCK (docs/re/_wip_tSTYLEBLOCK.md):
                    // the vendor draws this line into the TOP-LEFT status
                    // panel box {x0=7,y0=7,x1=0x130,y1=0x66} — the 5-dword
                    // draw struct written at 0x4eb0c..0x4eb1c (handle
                    // 0x484f8, esi=7, 0x130, 0x66) and copied to 0x7d3aa at
                    // 0x4ec7a. FUN_0002fb38 ARGS at 0x4ec56..0x4ec7f: pushed
                    // FLAGS = 2 (the tPOPUPLAYOUT CENTRE family: x = x0 +
                    // (x1-x0-w)/2), ink = 0x13 + 4*T18[race] computed
                    // 0x4ec35..0x4ec5e (race-0 census T18=0 -> pal 0x13),
                    // point arg ebx=3, text = the sprintf'd readout. BIG
                    // face. WITNESS
                    // work/screens/t253/design2_defenses_game.png (640x480
                    // native): ink x 85..226 CENTRE 155.5 == 7 + 297/2
                    // EXACTLY (predicted left 84.5 vs measured 85, +-1px
                    // rounding unresolved), ink rows 10..20 = 11 px =
                    // bigfont height (fnt.md h=11) i.e. y = box y0 + 3, ink
                    // (0,170,82) == game.pal[0x13] scaled. The
                    // old dp.x+8/dp.y+6 small white line was the tSHIPYARD-6
                    // placeholder ("anchor needs live RAM") — the anchor was
                    // static all along: 0x6978 is a FIXUP SITE whose runtime
                    // target is the orbiter state-name string pool, not a
                    // style block.
                    txt.draw(ren, 7 + (297 - txt.width(nm, true)) / 2, 10, nm,
                             true, SDL_Color{0, 170, 81, 255});
                }
                // THE FIVE STAT BARS (tSHIPYARD-6b, paint 0x4ecf7..0x4ed78,
                // docs/re/_wip_tSHIPYARD6b.md F3): bar i (WEAPONS, SHIELDS,
                // DRIVES, SENSORS, POWER) draws shipicon.shp record 7+i at
                // SCREEN (47+14j, 27+14i) — the clip rect's d1/d2 (7,7) are
                // SCREEN-absolute (witness t253 design2_defenses_game.png:
                // red cells ink x 47..81 y 26..38 = three 12-px cells at
                // pitch 14 from x=47). Cell j (j=0..14) is visible iff
                // stat >= 4j+1 (clip x1 = 46 + (stat*14)>>2; the boundary
                // cell clips mid-sprite). Stat values are the design
                // record's gizmo sums (save census, 5-6 rows per category
                // exact): Level col over weapon/shield/drive/scanner rows,
                // POWER col over generator rows; hull drive base [rec+0x14]
                // is 0 in 70791/70791 banked ship rows so it drops out.
                if (const auto sv = designSlotsView();
                    sv.first != nullptr && shipiconLib.count() > 11) {
                    // t631-SHIPINPROG-A2: the stat bars sum the BOUND
                    // record's slots (0x49acc recalc runs on the kind-1
                    // record too, so a mid-build design shows its real
                    // weapon/shield/drive/scanner/power bars).
                    const int cap =
                        ascend::ui::kHullCapTable[designHullClass()];
                    int stats[5] = {0, 0, 0, 0, 0};  // W,S,D,Sn,P
                    for (int s = 0; s < cap && s < 25; ++s) {
                        const int gid = (*sv.first)[size_t(s)];
                        if (gid == 0xff) continue;
                        const auto* g = camp.gizmoAt(gid);
                        if (!g) continue;
                        switch (g->cat) {
                            case ascend::game::GizmoCat::Weapon:
                                stats[0] += g->level; break;
                            case ascend::game::GizmoCat::Shield:
                                stats[1] += g->level; break;
                            case ascend::game::GizmoCat::Drive:
                                stats[2] += g->level; break;
                            case ascend::game::GizmoCat::Scanner:
                                stats[3] += g->level; break;
                            case ascend::game::GizmoCat::Generator:
                                stats[4] += g->power; break;
                            default: break;  // Special rows never sum
                                            // (census: +0x5a never summed)
                        }
                    }
                    for (int i = 0; i < 5; i++) {
                        const int n = ascend::ui::designStatBarCells(stats[i]);
                        for (int j = 0; j < n; j++)
                            blitShape(ren, shipiconLib, 7 + i, 47 + 14 * j,
                                      27 + 14 * i);
                    }
                }
                // THE HULL GRID (tSHIPYARD-3 geometry + tSHIPYARD-4c SPRITE
                // LAW): every VALID cell of the hull's silhouette
                // (kHullGridMask) blits a sprite at its measured centre
                // (0x4e7e4/0x4e7ed +0x12/+0x24 advance) plus the record's
                // signed bbox — the 0x5caac anchor idiom. The four paint
                // legs (paint 0x4e6f8 0x4e832..0x4e928, docs/re/
                // _wip_tSHIPYARD4c.md F8): hover cell + selected gizmo ->
                // the SELECTED gizmo's gizmos.shp sprite at FULL OPACITY
                // (0x4e841; no translucency arg exists in the blit call
                // shape) REPLACING the occupant; hover cell + no selection ->
                // 8shipdes.shp rec1 frame (0x4e886, lib [win+0x18] = the
                // window's SHAPEFILE per the 0x57cdc ctor writer); occupied
                // slot -> gizmos.shp record == gizmo id (0x4e8b2, the same
                // lib the rail rows use); empty slot -> the vendor blits
                // 8shipdes rec0 whose file header carries no bbox (named
                // seam) and the t253 witness shows empty cells PURE BLACK,
                // so the port draws nothing. The grey 5x5 box and "gNN" text
                // stand-ins this replaces were never vendor art.
                if (const auto sv = designSlotsView(); sv.first != nullptr) {
                    // t631-SHIPINPROG-A2: the grid paints the BOUND record —
                    // the vendor's window paints [win+0xab]'s slots, which is
                    // the kind-1 record while the ship builds (0x4e8b2's slot
                    // read has no kind test). The silhouette class likewise
                    // falls back to the queue's class, so a mid-build hull
                    // change repaints the silhouette immediately.
                    const auto& slots = *sv.first;
                    const int hc = designHullClass();
                    int cell = 0;
                    for (int row = 0; row < kHullGridRows; ++row)
                        for (int bit = 0; bit < kHullGridWidth[row]; ++bit) {
                            if (((kHullGridMask[hc][row] >> bit) & 1) == 0)
                                continue;
                            const Pt c =
                                ascend::ui::hullGridCellCentre(hc, row, bit);
                            const int gid = cell < 25
                                ? slots[size_t(cell)]
                                : ascend::ui::kHullSlotEmpty;
                            const bool hover = cell == designHoverCell;
                            switch (ascend::ui::hullCellSprite(
                                gid, hover, designSelGizmo >= 0)) {
                            case ascend::ui::HullCellSprite::Ghost:
                                if (designSelGizmo >= 0 &&
                                    designSelGizmo <
                                        int(gizmoLib.count())) {
                                    const auto& gr = gizmoLib.record(
                                        designSelGizmo);
                                    blitShape(ren, gizmoLib, designSelGizmo,
                                              c.x + gr.left, c.y + gr.top);
                                }
                                break;
                            case ascend::ui::HullCellSprite::HoverFrame:
                                if (ascend::ui::kHullHoverFrameRec <
                                    int(shipdesLib.count())) {
                                    const auto& fr = shipdesLib.record(
                                        ascend::ui::kHullHoverFrameRec);
                                    blitShape(ren, shipdesLib,
                                              ascend::ui::kHullHoverFrameRec,
                                              c.x + fr.left, c.y + fr.top);
                                }
                                break;
                            case ascend::ui::HullCellSprite::Occupied:
                                if (gid < int(gizmoLib.count())) {
                                    const auto& gr =
                                        gizmoLib.record(gid);
                                    blitShape(ren, gizmoLib, gid,
                                              c.x + gr.left, c.y + gr.top);
                                }
                                break;
                            case ascend::ui::HullCellSprite::Empty:
                                // t631-SHIPBUILD2-A F2 (REFUTES the tSHIPYARD-
                                // 4c F8-D "empty cells are black" reading):
                                // leg D (0x4e903) blits shipdesLib record 0
                                // at the cell centre through the SAME 0x5caac
                                // anchor as the other legs. rec0 decodes via
                                // the port's own bbox-diff law to the 74x37
                                // HOLLOW DIAMOND (bbox (-36,-18), fill
                                // (12,32,48), edge (68,108,160)) — measured
                                // on the user's t631 original screenshot at
                                // all 5 class-0 cell centres (403,166)
                                // (367,292) (439,436) (151,400) (43,454),
                                // +-2 px, negative controls clean. The old
                                // 17x17 centre patch could not see an
                                // outline that runs 36 px left/right of the
                                // centre.
                                if (shipdesLib.count() > 0) {
                                    const auto& er = shipdesLib.record(0);
                                    blitShape(ren, shipdesLib, 0, c.x + er.left,
                                              c.y + er.top);
                                }
                                break;
                            }
                            ++cell;
                        }
                }
                // tP9-SHIPBUILD-B2 THE SELECTED-DEVICE BOX (paint block
                // 0x4e940..0x4ea3c of FUN_0004e6fc; law docs/re/
                // _wip_tP9SHIPB2.md W2/W4/W5/W6). PAINT ORDER MATCHES THE
                // VENDOR: grid loop, THEN this leg, THEN the drydock viewport
                // at 0x4ea3f. TRIGGER: the rail's select-change msg 0x1c01 ->
                // 0x4ddaf writes [win+0xbb] (tSHIPYARD-3 F8/F9) — the port's
                // designSelGizmo, set by designAutoSelect() on open (0x4dfb8
                // opens category 4 = ENERGY, whose first rail row auto-selects)
                // and by the rail row click. PREDICATE 0x4e95d: [win+0xbb] ==
                // 0xff skips the WHOLE body (fill, icon and name alike).
                // THE BOX 0x4e96a: rect {0x13b,7,0x1dc,0x69} = 315,7..476,105
                // filled with palette 0xf2 (0x4e983 `push 0xf2; call 0x5e940`;
                // game.pal[0xf2] = (3,8,12) raw = (12,32,48), and the t688
                // witness's box fill measures (12,32,48) over 81.4% of the
                // rect). THE ICON 0x4e9a0..0x4e9da: gizmos.shp (WORD
                // [0x6fd7c] = slot 28, the same lib as the grid icons) record =
                // [win+0xb8]>>24 = the selected gizmo id, anchor
                // (x0 + ((x1-x0)>>1), y0 + 0x3a) = (395, 65) plus the record's
                // signed bbox, clipped to the rect (0x55208 sets the clip at
                // the leg's entry, 0x55240 restores at 0x4ea37). THE NAME
                // 0x4e9e7..0x4ea2a: sprintf("%s") of the gizmo-table row's +0
                // name (0x7650c + id*0x6a), drawn through the SMALL-face text
                // object 0x7d382 in pen 0xf3, flags 0x42 — no leg of 0x2fb38
                // tests bit 0x40 (flag census 0x80/0x10/0x1/0x4/0x8/0x2/0x20),
                // so the placement legs are the tSTYLEBLOCK-calibrated pair:
                // x = x0 + (x1-x0-w)/2, y = y0 + ebx(3). Witness: name ink
                // 8 px tall (smfont h=8) centred at x 397.5 vs box centre
                // 395.5, top y 9.4 (predicted 10).
                if (designSelGizmo >= 0 && designSelGizmo < int(gizmoLib.count())) {
                    const SDL_Rect box{ascend::ui::kSelDeviceBox.x0,
                                       ascend::ui::kSelDeviceBox.y0,
                                       ascend::ui::kSelDeviceBox.x1 -
                                           ascend::ui::kSelDeviceBox.x0 + 1,
                                       ascend::ui::kSelDeviceBox.y1 -
                                           ascend::ui::kSelDeviceBox.y0 + 1};
                    const uint32_t fillArgb = chromePaletteArgb(
                        ascend::ui::kSelDeviceFillPal);
                    SDL_SetRenderDrawColor(
                        ren, uint8_t((fillArgb >> 16) & 0xff),
                        uint8_t((fillArgb >> 8) & 0xff),
                        uint8_t(fillArgb & 0xff), 255);
                    SDL_RenderFillRect(ren, &box);
                    SDL_RenderSetClipRect(ren, &box);
                    const auto& sr = gizmoLib.record(designSelGizmo);
                    blitShape(ren, gizmoLib, designSelGizmo,
                              ascend::ui::kSelDeviceBox.x0 +
                                  ascend::ui::kSelDeviceIconDx + sr.left,
                              ascend::ui::kSelDeviceBox.y0 +
                                  ascend::ui::kSelDeviceIconDy + sr.top);
                    if (const auto* g = camp.gizmoAt(designSelGizmo)) {
                        const std::string nm = g->name;
                        const uint32_t ta = chromePaletteArgb(0xf3);
                        const SDL_Color pen{uint8_t((ta >> 16) & 0xff),
                                            uint8_t((ta >> 8) & 0xff),
                                            uint8_t(ta & 0xff), 255};
                        txt.draw(ren,
                                 ascend::ui::selDeviceNameX(
                                     txt.width(nm, false)),
                                 ascend::ui::kSelDeviceNameY, nm, false, pen);
                    }
                    SDL_RenderSetClipRect(ren, nullptr);
                }
                // t631-SHIPBUILD2-R1 THE DRYDOCK VIEWPORT (law block in
                // shipdesign.h; docs/re/_wip_t631SHIPBUILD2R1.md F2..F7).
                // PAINT ORDER MATCHES THE VENDOR: FUN_0004e6fc runs the grid
                // loop (0x4e7cd..0x4e93b), then the name-strip leg (0x4e940,
                // win+0xbb), THEN this leg at 0x4ea3f (predicate win+0xc1
                // dirty, set by the window-open msg 1 arm 0x4df31 and by the
                // HULL-button msg 0x32 arm 0x4de2e): clear rect {7,114,321,
                // 336} and blit dkship{species} record == hull class at
                // rect-corner + record bbox. TRIGGER: the port repaints the
                // screen wholesale each frame, so the vendor's one-shot flag
                // needs no port state. Record index = the hull-class byte
                // [design+0xaa] — the SAME byte hullCycleNext writes; design
                // = orbiter else the pending build queue (t631-SHIPINPROG
                // S4/S9 binding: the vendor's design record exists from
                // ORDER time, so the viewport shows the hull a building ship
                // is born with). No design target -> no blit (the vendor
                // debug-aborts on a null design at 0x4e717 — the honest
                // degrade is the empty backdrop box).
                if (dkshipLibs[ag::kPlayer].count() > 0) {
                    int hcDk = designHullClass();
                    if (hcDk < 0)
                        hcDk = camp.pendingHullClassFor(designShipStar);
                    if (hcDk >= 0) {
                        // Clamp to the LIB's record count (record() is
                        // unchecked; all 21 shipped libs hold exactly 4, so
                        // this only bites a damaged file — the fleet-row
                        // precedent ui.cpp ~5008).
                        const int n = dkshipLibs[ag::kPlayer].count();
                        const int rec = hcDk < n ? hcDk : n - 1;
                        const auto& vr =
                            dkshipLibs[ag::kPlayer].record(rec);
                        blitShape(ren, dkshipLibs[ag::kPlayer], rec,
                                  ascend::ui::kDrydockX0 + vr.left,
                                  ascend::ui::kDrydockY0 + vr.top);
                    }
                }
            } else {
                txt.draw(ren, interior.x0 + 8, interior.y0 + 8,
                         "frame + title only: content law seam", false, kDim);
            }
            // tPF-9 (D28 item 13 USER RULING + vendor-cited): the
            // "Esc: return to galaxy" chrome label is DELETED for ALL
            // screens — the string exists nowhere in the vendor ship, the
            // 433 composite vendor half has no lower-left text, and the
            // draw loop 0x48165..0x485b5 has zero text-primitive callsites.
            // The Escape ROUTING behaviour (t252-cited) is untouched.
        }
        // ---- t409 ABILITY DIALOG (ABILITYWIN) — drawn LAST over the
        // current screen: the vendor path (0x55ffb -> CALL 0x37b14) opens
        // the modal over whatever state is showing and waits. windows.txt
        // ln2136: rect 60,100-395,355, SHAPEFRAME -1 => CODE-DRAWN (no art
        // cited). Text layout uses the FIRST cited geometry in the block:
        // pos 10 50 (title) / 10 125 (body) / 10 160 (charge line),
        // WINDOW-RELATIVE. Button faces: the block's `title` strings; the
        // per-button split of the full-rect hit law is unmapped (S1 seam) —
        // the DRAWN face is the hit target (abilityButtonHit), any other
        // inside click is the msg-50-param1-0 dismiss.
        // tRES23: after a FIRE the panel shown is the abresNN RESULT block
        // (0x37cad swaps it via sprintf("abres%02d")+0x33f40): title + body
        // ("Done.  Your research will be complete in one day." for Chamachies)
        // + ONE OK button; result blocks carry NO charge line (14/14 have
        // exactly two text blocks — loadAbilityResultPanels census).
        if (abilityOpen) {
            const int ai = int(camp.abilityOf(ag::kPlayer));
            const AbilityPanel* ap =
                abilityResult ? panelForIndex(abilityResultPanels, ai)
                              : panelForIndex(abilityPanels, ai);
            if (ap) {
                SDL_Rect win{kAbilityWin.x0, kAbilityWin.y0,
                             kAbilityWin.x1 - kAbilityWin.x0 + 1,
                             kAbilityWin.y1 - kAbilityWin.y0 + 1};
                // t631-POPUPFRAME (user note General-1): ABILITYWIN's paint
                // slot 0x37cf8 (class table imm 0x5d84, live-read from the
                // save record +0xa7) STARTS `call 0x34a04` — the SAME
                // generic-dialog fill+frame leg as the notice dialog above
                // (fill palette 0xf2, then help.shp k0 blit at the rect
                // origin; composer 0x34148 via opener 0x33f40@0x37b5e). The
                // two EXTRA race-art blits 0x37d04..0x37d65 are the
                // t631-POPUPART-kin art row, NOT the frame — out of scope.
                SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);  // palette 0xf2
                SDL_RenderFillRect(ren, &win);
                if (indPopupFrameLib.count() > 0)
                    blitShape(ren, indPopupFrameLib, 0, kAbilityWin.x0,
                              kAbilityWin.y0);
                else {
                    SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
                    SDL_RenderDrawRect(ren, &win);
                }
                const SDL_Color grn{0, 230, 90, 255};
                // tPOPUPLAYOUT-1 (D37 item 4): popup family = CENTRED at
                // real ink width (FUN_0002fb38 flag bit1; the user's law
                // "holds for all of the popups in general"). Bands are the
                // help.txt anchors: title `pos 10 50`, body `pos 10 125`
                // (window-relative), pitch 12; box x-inset 15 per side.
                const int abx0 = kAbilityWin.x0 + 15,
                         abW = (kAbilityWin.x1 - 15) - abx0;
                // tP10-FONTS: the ability popup is the SAME 0x2fb38 popup
                // family as the planet popup (help.txt pos anchors, pitch
                // kPopupLinePitch) whose face is MEASURED bigfont at IoU
                // 1.000 (docs/re/_wip_tP10FONTS.md F6) and whose notice twin
                // is witnessed big at scale 1.0 (F10). Face flipped; anchors
                // untouched (caps start at cell row 0 in both faces).
                txt.draw(ren,
                         ascend::ui::popupCentreX(
                             abx0, abW, txt.width(ap->title, true)),
                         kAbilityWin.y0 + 50, ap->title, true, grn);
                int y = kAbilityWin.y0 + 125;
                for (const auto& ln : ascend::ui::popupWrap(
                         ap->body, abW, [&](const std::string& q) {
                             return txt.width(q, true);
                         })) {
                    txt.draw(ren,
                             ascend::ui::popupCentreX(
                                 abx0, abW, txt.width(ln, true)),
                             y, ln, true, kText);
                    y += ascend::ui::kPopupLinePitch;
                }
                if (!ap->chargeLine.empty()) {
                    const int cad = ascend::game::abilityChargeTurns(
                        camp.abilityOf(ag::kPlayer));
                    const int rem = cad - camp.chargeFor(ag::kPlayer);
                    // tRES23 QUERY-LEG LAW (0x37bab/0x37bc5): the handler
                    // rebuilds the "%d day%s" line ONLY on the NOT-READY leg
                    // (probe eax==0); the READY leg (0x37bb9) sets window
                    // state byte +0xccb=2 and repaints WITHOUT touching the
                    // text. SEAM S5 IS NOW MEASURED (tABIL-USE W4): +0xccb is
                    // records[2].TYPE and the dialog painter 0x34cce draws
                    // NOTHING for record type 2 — so "omit the line once
                    // ready" was the vendor law, not a guess.
                    if (rem > 0)
                        txt.draw(ren, kAbilityWin.x0 + 10, kAbilityWin.y0 + 160,
                                 formatChargeLine(ap->chargeLine, rem), true,
                                 kDim);
                }
                // tABIL-USE-2 + t631-ABILCHARGE (docs/re/_wip_tABILUSE2.md
                // W1..W6 superseded by docs/re/_wip_t631ABILCHARGE.md W8/W9):
                // the vendor's charging state. The realize path 0x5526c
                // dispatches msg 1 to the window handler right after the block
                // loader runs (0x56010 opener -> 0x56029 realize -> 0x553e5
                // `mov edx,1` / `call [win+0xa7+8]`), and msg 1 is the
                // readiness leg 0x37bab: NOT ready -> the WM hides the Use
                // CHILD (0x56ca4 mode 2 on child[0]+0x41) and strcpy's static
                // id 0x1e "OK" into the SURVIVOR's title slot child[1]+0x20 —
                // so the FIRST paint already shows one bar reading OK, the
                // user's screenshot (formatted "23 days" + one OK bar; the
                // countdown template is only ever formatted by that leg).
                // tABILS1 (docs/re/_wip_tABILS1.md W2/W5/W6) gives the
                // geometry: the layout pass 0x34a04 (called from the ABILITYWIN
                // paint proc 0x37cf8 at 0x37cff) gives every child whose layout
                // slot [child+0x35] is -1 an EQUAL-WIDTH column of the band
                // x = X0+8 .. X0+0x147, y = Y0+0xd9 .. Y0+0xf7 (0x34aad..
                // 0x34b1d, signed idiv at 0x34b02). Hiding a child DISARMS its
                // slot (msg 2 -> 0x30d63 `mov [w+0x35],0`), so the collapsed
                // survivor takes the WHOLE BAND. abilitylaw.h holds the law;
                // draw and hit both go through it so they cannot drift.
                const bool abilCollapsed = abilityCollapsed && !abilityResult;
                int abilVisible = 0;
                for (const auto& b : ap->buttons)
                    if (ascend::ui::abilityFaceVisible(b, abilCollapsed))
                        ++abilVisible;
                const std::vector<int> abilEdges =
                    ascend::ui::abilityButtonEdges(abilVisible);
                int abilCol = 0;
                for (const auto& b : ap->buttons) {
                    if (!ascend::ui::abilityFaceVisible(b, abilCollapsed))
                        continue;  // hidden child takes no column (0x30d63)
                    const std::string label =
                        ascend::ui::abilityFaceLabel(b, abilCollapsed);
                    const int x0 = abilEdges[abilCol];
                    const int x1 = abilEdges[abilCol + 1];
                    SDL_Rect br{x0, ascend::ui::abilityButtonBandY0(),
                                x1 - x0 + 1,
                                ascend::ui::abilityButtonBandY1() -
                                    ascend::ui::abilityButtonBandY0() + 1};
                    SDL_SetRenderDrawColor(ren, 24, 48, 96, 255);
                    SDL_RenderFillRect(ren, &br);
                    SDL_SetRenderDrawColor(ren, kText.r, kText.g, kText.b, 255);
                    SDL_RenderDrawRect(ren, &br);
                    // Label centred in its column (the vendor centres the
                    // child's TITLE in the rect it just assigned; the split
                    // itself is text-independent — 0x34b02 idiv).
                    const int lw = txt.width(label, false);
                    int lx = br.x + (br.w - lw) / 2;
                    if (lx < br.x) lx = br.x;
                    txt.draw(ren, lx, br.y + 5, label, false, kText);
                    ++abilCol;
                }
            }
        }
        // t416 PUMP (vendor msg 0x3b handler 0x27a18) + tPF-7b CADENCE: the
        // vendor self-registers msg 0x3b on an INTERVAL-0 slot (poster
        // 0x26c66 -> 0x56374) and the fire-loop 0x56608 fires it EVERY pass,
        // so the dial applies 2 deg every fire-loop period (kFireLoopMs=34,
        // derived _wip_tPF7b.md P2 — the retired 1000 ms constant was the t302
        // poll-limited misread, 29x slow). Only a MOVING camera pumps beyond
        // the event-driven frame (idle cost unchanged — gates/autoplay law).
        {
            const Uint32 nowMs = SDL_GetTicks();
            if (cam.moving() && nowMs - lastPumpMs >= (Uint32)Camera3d::kFireLoopMs) {
                // t631-RSSCROLL: catch-up delivery of the pinned period (see
                // ui.h pumpTicks). The gate above is only TESTED on paint
                // passes, so a bare single tick quantizes 34 ms up to the
                // paint grid (measured 50.5 ms = 19.8/s, _wip_t631RSSCROLL
                // W4); n ticks + advancing last by n*period restores the
                // MEASURED 29.25 passes/s average.
                const int n = pumpTicks(nowMs, &lastPumpMs,
                                        Camera3d::kFireLoopMs);
                for (int i = 0; i < n; ++i) cam.tick();
                // tPF-7b witness instrument (change-only: fires only while a
                // dial latch is latched): the pump cadence census counts these.
                // fflush REQUIRED (tPF-5 block-buffer trap: without it the
                // lines sit in the 4 KB buffer and a live census sees bursts).
                std::printf("ui cosmos pump yaw %.3f\n", cam.yawLog());
                std::fflush(stdout);
            }
            const int sysSpinDir = ascend::ui::sysHoldSpinDir(sysHold);
            // tCOSPUMPSCALE-1: the speed argument IS the one global pump
            // scale f32 ds:0x9f108 (docs/re/_wip_tCOSPUMPSCALE.md F1/F2:
            // fn 0x1ca00 `fild edx; fmul [0x9f108]` for the spin delta and
            // fn 0x1ceae `fmul [0x9f108]` inside the zoom factor — the seam
            // note that called it "game-speed, not modelled" is now closed:
            // the ONLY writers are the six '-'/'=' key arms + the init, so
            // it is the player-set pump-speed scale, shared with the
            // research window and the cosmos map). Measured 1.0 in 40/40
            // saves, so the shipped pace is unchanged.
            const double sysPumpScale = ascend::ui::pumpScale();
            const double sysZoomF =
                ascend::ui::sysHoldZoomFactor(sysHold, sysPumpScale);
            if ((sysSpinDir != 0 || sysZoomF != 1.0) &&
                nowMs - lastSysPumpMs >= (Uint32)Camera3d::kFireLoopMs) {
                // tSYS2-ROTATE PUMP (vendor msg 0x3a handler 0x1b513, the
                // interval-0 pump registered at window init 0x1b041 — one
                // step EVERY fire-loop pass, kFireLoopMs 34 ms tPF-7b):
                // spin = +-2 deg/pass (fn 0x1ca00 fild edx x speed scalar
                // ds:0x9f108 init 1.0; port keeps the tSYSSCR-2 yaw sign
                // mapping, seam G2); zoom factor 1 +- 0.1 (fn 0x1ce68: raw
                // edx +-10 clamped [-50,50] x 0.01 x speed) applied to the
                // vendor DISTANCE scalar -> zs *= 1/factor (screen-scale
                // inverse; NOT the cosmos FOV step (tCOSFOV-1: the cosmos zoom leg is an
                // additive FOV accumulator, not a focal factor) — different camera,
                // different law). Motion runs ONLY while the hold bits are
                // set: the release leg (msg-0x3b law) clears them.
                // t631-RSSCROLL: catch-up delivery (ui.h pumpTicks) — the
                // gate is only TESTED on paint passes, so one tick per gate
                // quantizes the 34 ms period up to the paint grid (measured
                // 50.5 ms on the research screen, _wip_t631RSSCROLL W4).
                // The vendor's clamp runs per pump pass (0x1ce68 tail
                // 0x1ced2), so the clamp stays INSIDE the tick loop; limits
                // in F5 of _wip_tSYSARTFLICKER.md.
                const int n = pumpTicks(nowMs, &lastSysPumpMs,
                                        Camera3d::kFireLoopMs);
                for (int i = 0; i < n; ++i) {
                    if (sysSpinDir != 0)
                        // tCOSPUMPSCALE-1: fn 0x1ca00 = fild edx; fmul
                        // [0x9f108] -> the +-2 deg spin delta carries the
                        // one global pump scale (0x1ca0b).
                        systemCam.yaw += sysSpinDir * Camera3d::kRotStepDeg *
                                         sysPumpScale *
                                         (3.14159265358979 / 180.0);
                    if (sysZoomF != 1.0)
                        systemCam.zs = ascend::ui::sysZoomClampZs(
                            systemCam.zs * 1.0 / sysZoomF);
                }
                std::printf("ui sysview pump yaw %.3f\n", systemCam.yaw);
                std::fflush(stdout);
            }
            // tPF-7 RESEARCH PUMP: fires at the framework fire-loop period
            // (ResCam::kPumpMs=34, derived _wip_tPF7.md P6) — reuse of the
            // retired 1000 ms constant was a t302 misread, 29x slow.
            if (screen != kScreenResearch) {
                // Vendor window-init law (P1a): re-entry clears the
                // selection word win+0x9db (and the witness row). tPF-7:
                // also zero the latch word + hold tracker — window init
                // 0x47679 `mov [0x764c4], ecx` (ecx=0) runs on every reswin
                // open, so a latch never survives a screen round-trip.
                resSel = -1;
                resCenterLogged = -1;
                resFillLogged.clear();
                resCam.latchRot = resCam.latchMove = 0;
                resHold = 0;
                // tSYSSCR-12 S6: the msg-2 HIDE EDGE (open -> away exactly
                // once) clears the player's SEEN bytes = the frame-3 NEW
                // badges (0x47721..0x4776a and~(1<<race) over all rows).
                // NOT level-triggered: badges acquired while AWAY (turn
                // completion) must survive until the next visit.
                if (resWasOpen) {
                    camp.clearSeenTechFor(ag::kPlayer);
                    resWasOpen = false;
                }
            } else {
                resWasOpen = true;
            }
            if (resCam.moving() &&
                nowMs - lastResPumpMs >= (Uint32)ResCam::kPumpMs) {
                // t631-RSSCROLL (user notes Research-3 "up/down scroll too
                // slow", MEASURED 19.8 pumps/s vs the pinned 34.19 ms law =
                // docs/re/_wip_t631RSSCROLL.md W4): this block runs inside
                // the paint block, so the threshold is only TESTED once per
                // paint pass (~25 ms here) and a single tick per gate fires
                // every SECOND pass (50.5 ms measured median gap). The vendor
                // fires msg 0x3a on EVERY fire-loop pass (interval-0 slot,
                // fire loop 0x56608, sole caller 0x5481e — t631-ADVSPD W4),
                // i.e. its rate IS the period. Catch-up delivery (ui.h
                // pumpTicks): run floor(elapsed/period) ticks (cap 2 — the
                // vendor never catches up after a stall, so an unbounded
                // catch-up would teleport) and advance the stamp by n*period
                // so the remainder carries. The LAW constants are untouched.
                const int n = pumpTicks(nowMs, &lastResPumpMs,
                                        ResCam::kPumpMs);
                for (int i = 0; i < n; ++i) resCam.tick();
                // tPF-10: the vendor pump msg 0x3a arm falls through to
                // 0x47478 (site 0x47b33), so the hover word re-hits EVERY
                // fire-loop pass — a still cursor over sliding disks keeps
                // frame 2 glued to the row actually under it.
                if (screen == kScreenResearch && camp.researchTree()) {
                    int mx = 0, my = 0;
                    SDL_GetMouseState(&mx, &my);
                    const auto nodes = researchNodes(
                        camp, *camp.researchTree(), ag::kPlayer);
                    const auto h = researchHit(*camp.researchTree(), nodes,
                                               mx, my, resPanX, resPanY,
                                               resCam);
                    const int hv = resHoverWord(resSel, h);
                    if (hv != resSel) {
                        resSel = hv;
                        std::printf("ui research hover %d\n", resSel);
                        std::fflush(stdout);
                    }
                }
            }
        }
        // tP19E-CORNERCURSOR — THE CORNER AFFORDANCE IS A CURSOR SHAPE, NOT A
        // PAINT (ui/exitpopup.h law block; docs/re/_wip_tP19E_CORNERTRIG.md
        // F1-F3 + docs/re/_wip_tP19E_SUPPRESSOR.md F1..F8). The t419 painted
        // overlay is RETIRED: the vendor paints nothing at the corner — the
        // pump's corner-index CHANGE EDGE (0x54788 `cmp eax,[core+0x24da8] /
        // je 0x547ab`) calls fn_0x5a1e4 -> fn_0x30a60 -> fn_0x64ea9, which sets
        // the OS cursor shape to mouse.shp record corner+4 (0x5479d
        // `lea edx,[eax+4]`) and re-applies only when the (object,shape) pair
        // CHANGES (0x64ec1..0x64ece). The four records are one 78x47 picture at
        // four anchors (decoded planes byte-identical, md5 232964623470c651 x4)
        // whose hotspot (-left,-top) hangs it inside the screen from the corner
        // pixel — the same rect exitPopupRect computes, so this swap is
        // placement-neutral at the corner pixel and removes 78x47 of pixels the
        // original never drew.
        // SUPPRESSOR (the thing that gated this port): [core+0x24da4] is the
        // SHIFT-HELD CURSOR LATCH — its input DS+0x484ac is written by
        // fn_0x2a5f0, INT 16h AH=2 keyboard shift flags (bit0 right / bit1
        // left -> -1, else 0; 0x2a611/0x2a61e/0x2a629/0x2a635), and while the
        // latch is set the pump forces the corner index to -1 (0x5470e). SDL's
        // KMOD_SHIFT is the OR of exactly those two BIOS bits.
        // ONE SHAPE SLOT, LAST WRITER WINS (vendor globals 0x2e408c/0x2e4074):
        // this writer and the tGIZMO-TARGETMODE writer below share
        // installedCursorRec, and the corner wins WHILE a corner is active
        // because at a corner pixel the pointer is outside BatModeWnd
        // (7,7,465,472) so the vendor's per-window chooser fn_0x1be10 gets no
        // hover message there; leaving the corner restores the arrow, which
        // re-arms the target-mode writer on the next frame.
        // tP19E-SHIFTSHAPE — THE SHIFT-HELD CURSOR LATCH (ui/exitpopup.h
        // SHIFT-LATCH LAW; docs/re/_wip_tP19E_SHIFTSHAPE.md F1..F5). This block
        // runs BEFORE the corner block below because the vendor's pump runs the
        // latch legs (0x54673..0x54709) BEFORE the corner edge (0x5470e..0x547ab)
        // inside one pass — the order is what makes releasing SHIFT over a
        // corner pixel land the GLYPH rather than the k0 arrow the EXIT leg just
        // wrote: W2 writes shape 0 (0x546d6), then the corner edge, now unblocked,
        // writes corner+4 (0x547a6). Net on that pass = the glyph.
        //   ENTER  0x54687..0x546af: latch==0 && shift held (and no nested modal
        //   pump, named-unported delta (iv)-family) -> latch := -1 AND apply
        //   shape 1 = mouse.shp k1. THE WRITE LANDS because 0x546af calls the
        //   INNER setter 0x30a60 directly — a byte-scan of the runtime code span
        //   finds exactly three callers of 0x30a60 (0x546af, 0x546d6, 0x5a1fe),
        //   so the ENTER leg never passes the suppressing setter 0x5a1e4. That
        //   is the measurement that retires named delta (ii).
        //   EXIT   0x546b6..0x546d6: latch set && shift released -> latch := 0
        //   FIRST, then apply shape 0 = mouse.shp k0 through 0x5a1e4 (whose gate
        //   the just-cleared latch now passes).
        {
            const bool shiftHeld = (SDL_GetModState() & KMOD_SHIFT) != 0;
            if (shiftHeld && shiftLatch == 0) {
                shiftLatch = -1;  // 0x546a5 `mov dword [esi+0x24da4], -1`
                if (installMouseShape(mouseLib, ascend::ui::kShiftShapeOn,
                                      installedCursor, installedCursorRec))
                    std::printf("ui shift latch ENTER shape %d\n",
                                ascend::ui::kShiftShapeOn);
                std::fflush(stdout);
            } else if (!shiftHeld && shiftLatch != 0) {
                shiftLatch = 0;  // 0x546d0, BEFORE the shape write (0x546d6)
                setRestCursor(mouseLib, installedCursor, installedCursorRec);
                std::printf("ui shift latch EXIT shape %d\n",
                            ascend::ui::kShiftShapeOff);
                std::fflush(stdout);
            }
        }
        {
            int mx = 0, my = 0;
            SDL_GetMouseState(&mx, &my);
            ExitCorner c = exitCornerFor(mx, my, kDisplayW, kDisplayH);
            // The latch: shift held => the vendor forces the corner index to
            // -1 (0x5470e `test edi,edi / jne 0x54788` with eax preset -1).
            if (SDL_GetModState() & KMOD_SHIFT) c = ExitCorner::None;
            if (c != exitCorner) {
                exitCorner = c;
                if (c != ExitCorner::None)
                    std::printf("ui corner cursor shape %d\n", exitCursorRec(c));
                else
                    std::printf("ui corner cursor released\n");
                std::fflush(stdout);
                // The edge is the ONLY place the shape is set (0x5478e's
                // `je` skips the set entirely when the index is unchanged).
                // THE SUPPRESSOR APPLIES TO THE WRITE, NOT TO THE INDEX: the
                // vendor stores the forced -1 into [core+0x24da8] at 0x54792 and
                // THEN calls the suppressing setter 0x5a1e4 at 0x547a6 with
                // ecx = 0 (0x547a2 `xor ecx,ecx`), and 0x5a1e4 returns WITHOUT
                // calling 0x30a60 while the latch is set (0x5a1f0..0x5a1f7, the
                // `cmp ecx,-1` bypass never applies). So pressing SHIFT while
                // parked on a corner updates the index (killing the corner
                // CLICK) but leaves the latch's k1 in the shape slot. Hence the
                // index update above is ungated and the shape write below is not.
                const int rec = exitCursorRec(c);
                if (shiftLatch != 0) {
                    // Index updated, shape slot untouched — the vendor's
                    // suppressed edge (0x5a1e4 returns before 0x30a60).
                } else if (rec < 0) {
                    // The corner edge's else-branch 0x54790 `xor edx,edx` /
                    // 0x54798 `cmp eax,-1` / je 0x547a0 leaves edx = 0, so
                    // LEAVING a corner writes shape 0 = mouse.shp k0 through
                    // the same setter — the vendor's rest arrow, not SDL's.
                    setRestCursor(mouseLib, installedCursor,
                                  installedCursorRec);
                } else if (mouseLib.count() > rec) {
                    SDL_Cursor* nc = makeShapeCursor(mouseLib, rec);
                    if (nc) {
                        SDL_SetCursor(nc);
                        if (installedCursor) SDL_FreeCursor(installedCursor);
                        installedCursor = nc;
                        installedCursorRec = rec;
                    }
                }
            }
        }
        // tEVENTS-1 NOTICE MODAL paint (drawn over everything: the vendor
        // EVENTWIN is a top window; help event01/event15 blocks: pos 10 120
        // inside the window, two shapes, buttons Go^to^Planet + OK). Window
        // rect VERBATIM windows.txt EVENTWIN 60,100-395,355 (ships.md:1338).
        // Honest vector frame (the EVENTWIN lib record is uncited — same
        // ruling class as the t417b well fills), kText text, button wells +
        // CENTRED labels per the tPF-2d band law.
        // tP10-SHIPNAME THE NAME DIALOG PAINT (vendor 0x55748 draws THREE
        // widgets: widget 1 class 0xab carries the title string + the field
        // rect, widget 2 is the OK button, widget 3 EDITWND class 0xc1 is the
        // text field itself — NO frame widget exists, so the port paints
        // exactly the measured rects, no invented chrome). Geometry from
        // shipdesign.h: field x (640-155)/2..+155 (0x557c2), band y centred
        // with h = 4*w("A")+5 (0x55767 measure), EDITWND inset x+15
        // (0x5592b/0x55934) at y = field.y0 + w("A") + 8 (0x5593e..0x55956),
        // OK button at field.x1-okw-10..field.x1-3 / field.y1-w("A")-5..-2
        // (0x55886..0x558ac). Painted LAST (after the notice block) because
        // the vendor's dialog runs a NESTED pump — it is always on top.
        if (shipNameOpen) {
            const int aw = txt.width("A", false);
            const int gw = txt.width(ascend::ui::kShipNameOkLabel, false);
            const ascend::ui::Rect field = ascend::ui::shipNameFieldRect(aw);
            const ascend::ui::Rect ok =
                ascend::ui::shipNameOkRect(field, gw, aw);
            // The band background: the port has no widget-class 0xab paint,
            // so the field/OK rects get the popup navy fill (palette 0xf2,
            // the generic-dialog fill 0x34a13 the other popups use) so the
            // text is legible over the planet screen behind.
            SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
            const SDL_Rect band{field.x0 - 8, field.y0 - aw - 6,
                                (field.x1 + 8) - (field.x0 - 8),
                                (field.y1 + 8) - (field.y0 - aw - 6)};
            SDL_RenderFillRect(ren, &band);
            // Title: getter(34) "Name Your Ship" (0x3c9a1), centred over the
            // band (widget 1's 0x2f824 measure centres the title width).
            const std::string title = ascend::ui::kShipNameTitle;
            txt.draw(ren, field.x0 + (ascend::ui::kShipNameBandW -
                                      txt.width(title, false)) / 2,
                     field.y0, title, false, kText);
            // The EDITWND rect + the buffer text (the field edits the buffer
            // in place — 0x33c34; the caret is seam N1, port draws a static
            // underscore after the text).
            const ascend::ui::Rect edit{field.x0 + 15, field.y0 + aw + 8,
                                        field.x1 - 15,
                                        field.y0 + aw + 8 + aw + 8};
            SDL_Rect eb{edit.x0, edit.y0, edit.x1 - edit.x0,
                        edit.y1 - edit.y0};
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  // field ground
            SDL_RenderFillRect(ren, &eb);
            SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
            SDL_RenderDrawRect(ren, &eb);
            txt.draw(ren, edit.x0 + 3, edit.y0 + 2, shipNameBuf + "_", false,
                     kText);
            // OK button (widget 2, label getter(30), msg id 0 at 0x5596d).
            SDL_Rect ob{ok.x0, ok.y0, ok.x1 - ok.x0, ok.y1 - ok.y0};
            SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);
            SDL_RenderFillRect(ren, &ob);
            SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
            SDL_RenderDrawRect(ren, &ob);
            txt.draw(ren, ok.x0 + (ok.x1 - ok.x0 + 1 - gw) / 2, ok.y0 + 2,
                     ascend::ui::kShipNameOkLabel, false,
                     SDL_Color{255, 255, 255, 255});
        }
        if (noticeUp()) {
            // tEVENTBTN: the RUNTIME rect the vendor's help-dialog opener
            // 0x33f40 writes (0x33fa6..0x33fef), NOT the windows.txt row
            // 60,100-395,355 — pixel-verified on the vendor EVENTWIN grab
            // (frame lines at guest 80.5/408.5 x 120.5/369.5, and the title
            // ink top lands at guest y 152 = y0+~30, 22 px off under the
            // table row): docs/re/_wip_tEVENTBTN.md W10.
            const Rect nw = kHelpDialogWin;
            SDL_Rect fb{nw.x0, nw.y0, nw.x1 - nw.x0 + 1, nw.y1 - nw.y0 + 1};
            // t631-POPUPFRAME (user note General-1 "framing around special
            // ability and event popups missing"): the vendor generic-dialog
            // paint slot 0x34a04 (EVENTWIN's slot 0x2b3b4 is a bare jmp to it;
            // ABILITYWIN's 0x37cf8 CALLS it first) fills the window rect with
            // palette 0xf2 (0x34a13 push 0xf2 / call 0x5e940) THEN blits the
            // frame: word[win+0x18] != -1 -> lib = slot-table[lo] (identity
            // for 37), rec = hiword[win+0x1c], 0x1fc34 join -> 0x5caac AT THE
            // RECT ORIGIN (0x34a24..0x34a5b). The composer 0x34148 (opener
            // 0x33f40 at 0x33fa1) writes [win+0x18]=word[ds:0x6fd8e]=37,
            // [win+0x1e]=0 — ds:0x6fd8e==37=='data\help.shp' live-RAM
            // (tPF5-A, re-verified this iteration in playcap saves 41/55.sav);
            // help.shp rec0 is 335x255 = kHelpDialogWin minus one (tPF-2d D8
            // parity). Palette 0xf2 == (12,32,48) game.pal — replaces the
            // (8,12,20) placeholder fill. docs/re/_wip_t631POPUPFRAME.md W1-W9.
            SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(ren, 12, 32, 48, 255);  // palette 0xf2
            SDL_RenderFillRect(ren, &fb);
            if (indPopupFrameLib.count() > 0)
                blitShape(ren, indPopupFrameLib, 0, nw.x0, nw.y0);
            else {
                SDL_SetRenderDrawColor(ren, 150, 130, 110, 255);
                SDL_RenderDrawRect(ren, &fb);
            }
            const std::string& ntext = noticeQueue.front().text;
            // tPOPUPLAYOUT-1 (D37 item 4): the vendor draws the event body
            // through FUN_0002fb38 with JUSTIFY=CENTER (flag bit1 — the
            // popup family's value at all 27 sites) and WORD WRAP at real
            // ink width (0x2fbd4..0x2fc35); the draw box is win.x0+0xf ..
            // win.x1-0xf (0x5592b/0x55934), body band win.y0+125 (help.txt
            // `pos 10 120` + window origin 60,100 => 70,220 screen; the
            // header `pos 10 120` is the SAME anchor — event blocks carry
            // ONE text block). DSL '@' -> newline BEFORE layout
            // (0x2bbf7; campaign stores the free-pop para joined, the
            // port's event text carries no '@' — transform kept for law).
            {
                const int bx0 = nw.x0 + 0xf, bxW = (nw.x1 - 0xf) - bx0;
                // tEVENTBTN: the anchor is WINDOW-RELATIVE — the vendor draws
                // the body at win.y0+120, and win is the RUNTIME rect
                // (y0 = 120), so the ink top sits at guest y ~240-250
                // (measured 250..272 first body line in the witness; the hard
                // 220 this line used to carry was 100+120 off the dead
                // windows.txt row).
                // tP10-FONTS: face BIG + ink-top law MEASURED AT SCALE 1.0
                // (banked witness work/r1/t298-run2-swallowed-popup/
                // _raw_11_popup.png, guest = img-(80,100): body ink tops at
                // guest y 250/263/289 = win.y0(120) + 130, pitch 13; band
                // heights 10-11 rows = bigfont caps+descenders). The +120
                // anchor sat 10 px HIGH against that witness — the seam
                // tP9-POPUPCHROME named ("dialog BODY ink sits at win.y0+130
                // vs the port's +120") is CLOSED here. docs/re/
                // _wip_tP10FONTS.md F10.
                int ly = nw.y0 + 130;
                for (const auto& s : ascend::ui::popupWrap(
                         ascend::ui::popupDslTransform(ntext), bxW,
                         [&](const std::string& q) {
                             return txt.width(q, true);
                         })) {
                    txt.draw(ren,
                             ascend::ui::popupCentreX(bx0, bxW,
                                                      txt.width(s, true)),
                             ly, s, true, kText);
                    ly += ascend::ui::kPopupLinePitch;
                }
            }
            // t631-POPUPART (docs/re/_wip_t631POPUPART.md W9/W11b): the
            // topic-1 handler 0x2acfa writes the two help.txt `shape` lines
            // (80,50) and (240,60) INSIDE the inset rect (win+10) — records[1]
            // = planitem.shp (slot 30) rec = item id, records[2] = planets.shp
            // (slot 29) rec = 5*terrain+size — and the painter 0x34a04 blits
            // them at rect origin + record x/y + record bbox (0x5cb61). Draw
            // AFTER the text (record order: text rec0 first, shapes second).
            {
                const auto& nev = noticeQueue.front();
                if (nev.topic == 1 && nev.star >= 0) {
                    if (planitemLib.count() > 0 && nev.item >= 0 &&
                        nev.item < planitemLib.count()) {
                        const auto& r = planitemLib.record(nev.item);
                        blitShape(ren, planitemLib, nev.item,
                                  nw.x0 + 10 + 80 + int(r.left),
                                  nw.y0 + 10 + 50 + int(r.top));
                    }
                    if (nev.star < int(camp.galaxy().stars.size())) {
                        const auto& ps = camp.planetAt(nev.star);
                        const int prec = statusPlanetSelector(
                            ps.terrainRow,
                            ag::Campaign::sizeClassFor(ps.surfaceCells));
                        if (kLibs[4].count() == 55 && prec >= 0) {
                            const auto& r = kLibs[4].record(prec);
                            blitShape(ren, kLibs[4], prec,
                                      nw.x0 + 10 + 240 + int(r.left),
                                      nw.y0 + 10 + 60 + int(r.top));
                        }
                    }
                }
                // tP9-NOBUILDPOPUP (docs/re/_wip_tP9NOBUILDPOPUP.md W6): the
                // topic-17 handler 0x2ad76 writes the SAME two help.txt shape
                // slots (event17's `shape 0 0 80 50` + `shape 0 0 240 60`) but
                // the FIRST slot is the SHIP, not the planitem icon:
                // records[1]+1 := 0x0E + player race (0x2adad/0x2adbc; the
                // slot table word[0x6fd44+2i] is IDENTITY — measured 45/45 on
                // runtime save bytes — so slot 14+race is the owner-keyed
                // smship family, tSYS2-SHIPART), records[1]+3 := hull class
                // BYTE[ship+0xaa] (0x2adc0; every smship lib holds 4 records,
                // tSYSSCR-9k). records[2] = the same planets.shp sprite as
                // topic 1 (0x2adcc/0x2ade3, 5*terrain+size).
                if (nev.topic == 17 && nev.star >= 0) {
                    const int owner = ag::kPlayer;  // 0x49c8c player-gate
                    const auto& lib = smshipLibs[owner];
                    if (lib.count() > 0 && nev.shipClass >= 0 &&
                        nev.shipClass < lib.count()) {
                        const auto& r = lib.record(nev.shipClass);
                        blitShape(ren, lib, nev.shipClass,
                                  nw.x0 + 10 + 80 + int(r.left),
                                  nw.y0 + 10 + 50 + int(r.top));
                    }
                    if (nev.star < int(camp.galaxy().stars.size())) {
                        const auto& ps = camp.planetAt(nev.star);
                        const int prec = statusPlanetSelector(
                            ps.terrainRow,
                            ag::Campaign::sizeClassFor(ps.surfaceCells));
                        if (kLibs[4].count() == 55 && prec >= 0) {
                            const auto& r = kLibs[4].record(prec);
                            blitShape(ren, kLibs[4], prec,
                                      nw.x0 + 10 + 240 + int(r.left),
                                      nw.y0 + 10 + 60 + int(r.top));
                        }
                    }
                }
            }
            for (const auto& [br, label] :
                 noticeButtons(noticeQueue.front().topic)) {
                // tP9-POPUPCHROME (docs/re/_wip_tP9POPUPCHROME.md W2/W5): the
                // vendor paints an EVENTWIN button through the TYPE-0 class
                // paint slot 0x30fb4: fill 0xf2 — the SAME colour as the
                // dialog face (0x31053 push 0xf2 / call 0x5e940), so the well
                // is INVISIBLE against the face — and the four bevel lines
                // (0x310d0..0x31175) are gated on dword[win+0x5f] == -1
                // (0x310c6): the window field-init 0x30bc0 writes 0 and the
                // resyncing whole-image census finds the ONLY -1 writer at
                // 0x558c3 (the dynamic 0x557xx bottom-right button family,
                // not windows.txt EVENTBUTTON0/1). Witness
                // _raw_11_popup.png: the whole band guest y337..367 x88..406
                // is uniform palette 0xf2, zero outline pixels. The port's
                // darker fill + 1-px outline were INVENTED chrome — deleted.
                const int w = txt.width(label, true);
                // Label pen 0xf3 = game.pal (63,63,63)*4 = pure white
                // (default-pen leg 0x2fb8f; witness label ink (255,255,255)
                // EXACT), and the ink TOP sits at band y0 + 8 (witness rows
                // 345..354 vs band top 337; the 0x2fb38 vertical-leg
                // selection for the button's flags=3 is the named residue
                // W5a). X stays centred per flags bit0 (0x2fc71, tEVENTBTN
                // W7 witness-verified to 0.75 px). tP10-FONTS: the witness
                // ink bands are 10 ROWS = bigfont caps (smfont caps are 7),
                // so the face is BIG — the sm draw put 7-row glyphs at the
                // 10-row ink-top anchor.
                txt.draw(ren, br.x0 + (br.x1 - br.x0 + 1 - w) / 2,
                         br.y0 + 8, label, true,
                         SDL_Color{255, 255, 255, 255});
            }
        }
        // tGIZMO-TARGETMODE F1 RESTORE BRANCH (fn 0x1be13's active-window
        // gate, ported): the target-mode cursor is installed ONLY while the
        // system view paints with target mode armed; ANY other frame (screen
        // change, disarm, mouse leave) restores the arrow. Runs OUTSIDE the
        // system-view paint branch on purpose — the install branch above only
        // runs there, so this is the single restore point every frame.
        // tP19E-CORNERCURSOR: `exitCorner == None` was ADDED to this guard.
        // This branch runs AFTER the corner install block, so without it a
        // corner cursor installed this frame was immediately freed and replaced
        // by the arrow on every frame the system view was not arming target
        // mode — i.e. the corner glyph could never be seen. The vendor has one
        // shape slot and no such restore at all (fn_0x64ea9 re-applies only on
        // change, globals 0x2e408c/0x2e4074), so the corner shape simply
        // persists while the pointer is parked on a corner pixel.
        // tP19E-SHIFTSHAPE: `shiftLatch == 0` is the suppressor again — while
        // the latch is set the vendor's chooser path cannot write the shape slot
        // (0x5a1e4 returns before 0x30a60 when ecx != -1), so this restore must
        // not run either or it would erase the latch's k1 every frame. And the
        // REST SHAPE is now mouse.shp k0 (the vendor's shape-0 restore at
        // 0x546d6 / 0x54790 `xor edx,edx`), not SDL's default arrow — named
        // delta (iii) retired; setRestCursor falls back to SDL's arrow only when
        // mouse.shp failed to load.
        if (!(sysArmedGiz >= 0 && screen == kScreenSystemView &&
              mouseLib.count() > 11) &&
            exitCorner == ExitCorner::None && shiftLatch == 0 &&
            installedCursorRec != ascend::ui::kShiftShapeOff) {
            setRestCursor(mouseLib, installedCursor, installedCursorRec);
        }
        // tALTCHORDG-PORT — THE ALT-G SHOT IS TAKEN HERE, once per paint pass,
        // AFTER all drawing for the frame is composed and immediately BEFORE
        // the present. That is SDL's documented placement for reading the main
        // target ("called after rendering and before SDL_RenderPresent",
        // SDL_render.h:1691-1693); reading AFTER a swap is undefined for a
        // double-buffered accelerated target, and the content is the same frame
        // either way, so the documented side of the swap is the correct one.
        // The vendor has no equivalent problem: it dumps its video surface,
        // which always holds the last frame it drew.
        // The vendor's PREDICATE `cmp [obj+0x2ee8],0x9a6e8 / jl skip` (0x35eb6)
        // asks "is a real frame buffer allocated"; the port's equivalent is
        // "the grab succeeded", which is what grabPresentedFrame reports.
        // The counter advances ONLY on a successful write (vendor: read at
        // 0x36048, `inc` at 0x360cd after the write+close pair), so a refused
        // write leaves the next press on the same number.
        if (altShotPending) {
            altShotPending = false;
            std::string serr;
            std::string path;
            const bool wrote =
                !savesDir.empty() &&
                writeScreenshot(ren, savesDir + "/", altShotCounter, &path,
                                &serr);
            altShotCounter = altChordShotAdvance(wrote, altShotCounter);
            std::printf("ui alt-g shot %s (%s)\n",
                        wrote ? path.c_str() : serr.c_str(),
                        wrote ? "written" : "refused, counter not burned");
            std::fflush(stdout);
        }
        SDL_RenderPresent(ren);
    }

    // tPF-1d (D31, user-refuted-closure law): the run must never end
    // silently. The CAUSE line prints BEFORE "ui ok: turn N" so a console
    // tail shows which exit path fired (victory:<ENUM> / harness-turn-cap /
    // sdl-window-close / escape-key-at-bottom / corner-exit-click /
    // load-screen-quit / unknown).
    std::printf("ui quit cause=%s turn=%d\n", quitCause.c_str(),
                camp.turn());
    // tESC-1: the escape legs leave the PROCESS alive and hand control
    // back to the title loop (vendor ejection law). The line is the pin
    // witness; outToTitle is the machine handoff to main().
    if (toTitle) std::printf("ui to title\n");
    std::printf("ui ok: turn %d\n", camp.turn());
    // tPF-1b (2026-11-26 REPRO A/B): the cap announcement is the LAST line
    // and carries the harness-cap prefix, so a capped run's tail can never
    // be misread as the game ending on its own (D28 P7 testimony: "the game
    // exits after 20 days" came from a launcher that passed --campaign 20).
    if (capFired > 0)
        std::printf("HARNESS-CAP: turn cap %d reached (harness instrument, "
                    "not game law; play = --ui without --campaign)\n",
                    capFired);
    std::fflush(stdout);
    txt.release();  // atlases before their renderer (destructor is idempotent)
    releaseBlitCache();  // tPF6-CPU: cached shape textures before their
                         // renderer (the eject loop creates a NEW renderer
                         // for the title visit; owner-check is the backstop)
    SDL_DestroyRenderer(ren);
    // tESC-1 handoff: on the eject leg the window survives and is handed
    // back for the title loop to reuse (t385 single-window law). Every
    // other leg keeps the standing destroy discipline.
    const bool handOff = toTitle && windowOut != nullptr;
    if (owned && !handOff) SDL_DestroyWindow(win);
    if (handOff) *windowOut = win;
    if (outToTitle) *outToTitle = toTitle;
    return 0;
}

int playIntro(const std::string& flicPath, int maxFrames, AudioEngine* audio) {
    namespace afl = ascend::formats;
    afl::Flic f;
    std::string err;
    if (!f.load(flicPath, &err)) {
        std::printf("intro: %s\n", err.c_str());
        return 1;
    }
    // SUBTITLE.TXT cue table (the vendor subtitle script for this movie;
    // law + addresses docs/re/audio.md §6). DIGITALMUSIC lines carry vendor
    // TUNEIDs 6/7 — ZERO-BASED into the vendor's 29-entry music.txt table
    // (measured t440, audio.md §6.3a: 6=intro00, 7=intro01). Since
    // tP9-MUSICCYCLE-PORT the port's trackNames() table is INDEX-ALIGNED to
    // the vendor's TUNEID space (theme00..04, victory, intro00, intro01), so
    // the cues use the vendor's own ids directly — no translation.
    struct Cue {
        int frame;   // FRAMENUMBER verbatim from subtitle.txt
        int tune;    // playTune index, or -1 = none
        int volume;  // vendor 0..127 scale, or -1 = none
    };
    static const Cue kCues[] = {
        {20, 6, -1},    // DIGITALMUSIC TUNEID 6  -> intro00 (bulk of movie)
        {966, -1, 100}, // FADEMUSIC VOLUME ramp (CHANNEL 0): fade tune 6 out
        {971, -1, 80},
        {976, -1, 60},
        {981, -1, 30},
        {988, -1, 127}, // VOLUME 127 restore — same frame as...
        {988, 7, -1},   // DIGITALMUSIC TUNEID 7  -> intro01 (movie tail)
    };
    SDL_Window* win = SDL_CreateWindow("Ascendancy", SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED, f.width(),
                                       f.height(), SDL_WINDOW_SHOWN);
    if (!win) {
        std::printf("intro CreateWindow: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STREAMING,
                                         f.width(), f.height());
    if (!ren || !tex) {
        std::printf("intro render setup: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        return 1;
    }
    std::vector<uint32_t> argb(static_cast<size_t>(f.width()) * f.height());
    int shown = 0, aborted = 0;
    const uint32_t baseSpeed = f.speedMs() ? f.speedMs() : 71;
    f.replay(
        [&](int i, const uint8_t* px, const uint8_t* pal) {
            const size_t n = argb.size();
            for (size_t k = 0; k < n; ++k) {
                const uint8_t idx = px[k];
                argb[k] = 0xFF000000u | (pal[idx * 3] << 16) |
                          (pal[idx * 3 + 1] << 8) | pal[idx * 3 + 2];
            }
            SDL_UpdateTexture(tex, nullptr, argb.data(),
                              f.width() * static_cast<int>(sizeof(uint32_t)));
            SDL_RenderClear(ren);
            SDL_RenderCopy(ren, tex, nullptr, nullptr);
            SDL_RenderPresent(ren);
            ++shown;
            // Pacing uses the per-frame delay when set (flc.md §2). replay()
            // does not hand us the Chunk, so pace off header speed; the
            // gate/dummy runs stay fast because they never reach here with
            // interactive timing expectations.
            SDL_Delay(baseSpeed);
            // Cue firing uses the frame JUST SHOWN (1-based: replay() hands
            // 0-based indices, subtitle.txt FRAMENUMBER counts from 1).
            if (audio) {
                const int shown1 = i + 1;
                for (const Cue& c : kCues) {
                    if (c.frame != shown1) continue;
                    if (c.tune >= 0) audio->playTune(c.tune);
                    if (c.volume >= 0) audio->setMusicVolume(c.volume);
                }
            }
            SDL_Event ev;
            while (SDL_PollEvent(&ev))
                if (ev.type == SDL_QUIT || ev.type == SDL_KEYDOWN) ++aborted;
        },
        &err, nullptr, maxFrames);
    std::printf("intro ok: %s frames %d shown, aborted %s\n",
                SDL_GetCurrentVideoDriver() ? SDL_GetCurrentVideoDriver() : "?",
                shown, aborted ? "yes" : "no");
    SDL_DestroyTexture(tex);
    releaseBlitCache();  // tPF6-CPU: keeps the file-wide rule absolute (no
                         // renderer dies with cached textures alive; the
                         // intro itself never blits, so this is a no-op
                         // today — the pin refuses per-site exceptions)
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    return 0;
}

}  // namespace ascend::ui
