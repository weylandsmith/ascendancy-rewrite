// SPDX-License-Identifier: GPL-3.0-or-later
// t387 pure menu-law tables + slot listing. No SDL, no filesystem beyond
// listSaveSlots (the one place the law touches disk; unit tests build real
// files in a temp dir — torn-tolerance law t366/t369).
#include "ui/menulaw.h"

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>

#include "game/camsave.h"  // tP10-LOAD: readCampaignSaveHeader (loadable test)
#include "game/observer.h"

namespace ascend::ui {
namespace fs = std::filesystem;

// windows.txt L596-673 verbatim (block order GALAXY_MORE, PLAYERS_MORE,
// DIFFICULTYMORE; messages 501/503/505, SENDPARAM1/2 all 0).
const NewgameControl kNewgameControls[kNewgameControlCount] = {
    {"GALAXY_MORE", {7, 381, 122, 472}, 501, "Star Density"},
    {"PLAYERS_MORE", {131, 381, 246, 472}, 503, "Species"},
    {"DIFFICULTYMORE", {255, 381, 370, 472}, 505, "Atmosphere"},
};

namespace {
bool inside(Rect r, Pt p) {
    return p.x >= r.x0 && p.x <= r.x1 && p.y >= r.y0 && p.y <= r.y1;
}
}  // namespace

int newgameControlAt(Pt p) {
    // Disjoint rects [verified — equal 115-px widths, 9-px gutters], so the
    // scan order cannot change the answer; first match keeps it simple.
    for (int i = 0; i < kNewgameControlCount; i++)
        if (inside(kNewgameControls[i].rect, p)) return i;
    return -1;
}

int newgameChipAt(Pt p) {
    // Vendor zone [verified 0x529d2]: 379 <= x <= 493 (0x17b/0x1ed),
    // 420 <= y <= 472 (0x1a4/0x1d8); idx = (x - 0x17b) >> 4 verbatim —
    // inclusive edges, no clamp (a click at x493 lands on idx 7).
    if (p.x < 379 || p.x > 493 || p.y < 420 || p.y > 472) return -1;
    return (p.x - 0x17b) >> 4;
}

void assignRaceColours(int clicked, int count, unsigned int* lcgState,
                       unsigned char* out) {
    // FUN_000232ec [verified capstone 0x232ec..0x23385]: guard is
    // `1 < word[base+0xd88]`, so count <= 1 writes nothing at all (not
    // even slot 0). Slot 0 = clicked verbatim (byte store, dl). Slots
    // 1..count-1: cand = rand()%7 (signed idiv — LCG value is
    // (state>>16)&0x7fff, always >= 0, so the C++ % matches); re-draw
    // while cand equals ANY written out[j], j < i (scan bound cmp ax,cx
    // at 0x23360 = i, not count).
    if (count <= 1 || out == nullptr || lcgState == nullptr) return;
    out[0] = static_cast<unsigned char>(clicked);
    for (int i = 1; i < count; i++) {
        unsigned char cand;
        do {
            *lcgState = *lcgState * 0x41C64E6Du + 0x3039u;
            cand = static_cast<unsigned char>((*lcgState >> 16) & 0x7fffu) %
                   7u;
            for (int j = 0; j < i; j++)
                if (out[j] == cand) {
                    cand = 0xFF;  // collision sentinel: never a real value
                    break;
                }
        } while (cand == 0xFF);
        out[i] = cand;
    }
}

// ---- t393 New Game full-screen law ----------------------------------------
int newgameRowAt(Pt p) {
    if (!inside(kRaceList, p)) return -1;
    for (int i = 0; i < kRaceSlotCount; i++) {
        Rect slot{kRaceList.x0, kRaceSlotTop + i * kRaceSlotPitch,
                  kRaceList.x1, kRaceSlotTop + i * kRaceSlotPitch + kRaceSlotH - 1};
        if (inside(slot, p)) return i;
    }
    return -1;  // gutters dead
}

int newgameArrowAt(Pt p) {
    if (inside(kRaceArrowUp, p)) return 0;
    if (inside(kRaceArrowDown, p)) return 1;
    return -1;
}

// tNG-F2 SCROLL-ARROW GLYPH LAW (see menulaw.h). Grids are the refcap
// per-pixel family map, x616..631, UP rows y47..63, DOWN rows y356..372
// (dumped by scripts/tNGF_arrow_map.py; families N/D/M/C/B/W = the exact
// colours in arrowGlyphColourAt below). '?' family-unknown px were
// nearest-mapped at dump time (none remain).
namespace {
const char* const kArrowUpGlyph[17] = {
    "NNNNNNNNNNNNNNNN",
    "NDDDDDDDDDDDDDDD",
    "NWCCCCCCBCCCCCBW",
    "NBNNNNNNCNNNNNMW",
    "NBNNNNDMBMNNNNMW",
    "NBNNNNDCWMNNNNMW",
    "NBNNNNMBBCNNNNMW",
    "NBNNNNCWMBMDNNMW",
    "NBNNNDBBMBCMNNMW",
    "NBNNNDBBMBBMNNMW",
    "NBNNNMBCMCWMNNMW",
    "NBNNNCBCCCWBDNMW",
    "NBNNMWBCCCBBMNMW",
    "NBNNMWBBBBBWCNMW",
    "NBNNMCCCCCCCMNMW",
    "NWCCCCCCCCCCCCBW",
    "NDDDDDDDDDDDDDDD",
};
const char* const kArrowDownGlyph[17] = {
    "NNNNNNNNNNNNNNNN",
    "NMMMMMMMMMMMMMMM",
    "NBMMMMMMMMMMMMCW",
    "NBNNCBBBBBBBCNMW",
    "NBNNCWWWWWWWCNMW",
    "NBNNMBBCCCBBMNMW",
    "NBNNNCBCCCWCDNMW",
    "NBNNNCBMMCWCNNMW",
    "NBNNNDBBMBWMNNMW",
    "NBNNNDCBMBCDNNMW",
    "NBNNNNMWCBDDNNMW",
    "NBNNNNMWCBNNNNMW",
    "NBNNNNMCWCNNNNMW",
    "NBNNNNDMBMNNNNMW",
    "NBNNNNNNCNNNNNMW",
    "NBNNNNNNMNNNNNMW",
    "NBBBBBBBBBBBBBBB",
};
}  // namespace

bool arrowGlyphCovers(bool up, int x, int y) {
    if (x < kRaceArrowUp.x0 || x > kRaceArrowUp.x1) return false;
    const int y0 = up ? 47 : 356;   // measured paint top (hit rects differ)
    return y >= y0 && y <= y0 + 16;
}

RGB arrowGlyphColourAt(bool up, int x, int y) {
    if (!arrowGlyphCovers(up, x, y)) return RGB{0, 0, 0};
    const char* row =
        (up ? kArrowUpGlyph : kArrowDownGlyph)[y - (up ? 47 : 356)];
    switch (row[x - kRaceArrowUp.x0]) {
        case 'N': return RGB{12, 32, 48};     // navy well
        case 'D': return RGB{34, 60, 74};     // dark-slate frame
        case 'M': return RGB{79, 116, 126};   // mid slate
        case 'C': return RGB{123, 171, 177};  // cyan body
        case 'B': return RGB{168, 227, 229};  // bright cyan
        case 'W': return RGB{190, 255, 255};  // highlight
    }
    return RGB{0, 0, 0};
}

// static.txt //155-159 verbatim; star counts = the t78 MEASURED cycle
// (docs/re/mapgen.md OQ-012(a): Average 50 measured 5/5, Dense 75, Very
// Dense 100, Vacuous 15, Sparse 25; cycle order Average->Dense->Very
// Dense->Vacuous->Sparse->wrap, live-rung witness r1size-* captures).
const char* const kDensityWords[kDensityCycleCount] = {
    "Average", "Dense", "Very Dense", "Vacuous", "Sparse"};
const int kDensityStarCounts[kDensityCycleCount] = {50, 75, 100, 15, 25};

const char* densityWord(int starCount) {
    for (int i = 0; i < kDensityCycleCount; i++)
        if (kDensityStarCounts[i] == starCount) return kDensityWords[i];
    return nullptr;  // off the measured ladder: no word is cited, say so
}

// tNG-B B1 star-count law (see menulaw.h): cycle-order ladder rung; the
// vendor's sorted-table straddle read yields the same count (the pin
// test_newgame_behavior_tNGB emulates the byte read and checks equality).
int densityStarCount(int rank) {
    return kDensityStarCounts[rank >= 0 && rank < kDensityCycleCount
                                  ? rank
                                  : 0];
}

const char* speciesCountWord(int n) {  // static.txt //163-167
    static const char* const kWords[5] = {"Three", "Four", "Five", "Six",
                                          "Seven"};
    return n >= 3 && n <= 7 ? kWords[n - 3] : nullptr;
}

const char* atmosphereWord(int v) {  // static.txt //160-162
    static const char* const kWords[3] = {"Peaceful", "Neutral", "Hostile"};
    return v >= 0 && v <= 2 ? kWords[v] : nullptr;
}

void newgameSummary(int starCount, int speciesCount, int atmosphere,
                    std::vector<std::string>* out) {
    // Template static.txt //168 "%s Star Cluster\n%s Species\n%s Atmosphere".
    // An uncited word degrades to the bare noun — the line still says what
    // it is about, it just stops claiming a value it cannot cite.
    const char* d = densityWord(starCount);
    const char* s = speciesCountWord(speciesCount);
    const char* a = atmosphereWord(atmosphere);
    out->clear();
    out->push_back(std::string(d ? d : "") + (d ? " " : "") + "Star Cluster");
    out->push_back(std::string(s ? s : "") + (s ? " " : "") + "Species");
    out->push_back(std::string(a ? a : "") + (a ? " " : "") + "Atmosphere");
}

bool loadNewgameLore(const std::string& path, std::vector<std::string>* out,
                     std::string* err) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        if (err) *err = "newgame.txt: cannot open " + path;
        return false;
    }
    out->clear();
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "\x1a") break;  // vendor EOF marker after line 22
        if (line.empty()) continue;  // blank padding lines 22-23
        out->push_back(line);
    }
    if (out->size() != 21) {
        if (err)
            *err = "newgame.txt: expected 21 species fragments, got " +
                   std::to_string(out->size());
        return false;
    }
    return true;
}

std::string loreSentence(const std::string& name, const std::string& frag) {
    return "The " + name + " " + frag;  // static.txt //154 "The %s %s"
}

std::vector<std::string> wrapToWidth(
    const std::string& text, int maxW,
    const std::function<int(const std::string&)>& widthOf) {
    std::vector<std::string> lines;
    std::string cur;
    std::istringstream words(text);
    std::string w;
    while (words >> w) {
        const std::string cand = cur.empty() ? w : cur + " " + w;
        if (cur.empty() || widthOf(cand) <= maxW)
            cur = cand;
        else {
            lines.push_back(cur);
            cur = w;
        }
    }
    if (!cur.empty()) lines.push_back(cur);
    return lines;
}

std::vector<SaveSlot> listSaveSlots(const std::string& dir) {
    std::vector<SaveSlot> out;
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return out;  // honest zero
    for (const auto& e : fs::directory_iterator(dir, ec)) {
        if (ec) break;
        if (!e.is_regular_file(ec)) continue;
        std::string ext = e.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (ext != ".sav") continue;
        SaveSlot s;
        s.name = e.path().filename().string();
        std::ifstream f(e.path(), std::ios::binary);
        if (!f) { s.torn = true; out.push_back(s); continue; }
        std::vector<uint8_t> buf(4);
        f.read(reinterpret_cast<char*>(buf.data()), 4);
        if (f.gcount() < 4) {
            s.torn = true;  // autosave-in-progress artifact: listed, marked
        } else {
            s.day = ascend::game::Observer::rawDay(buf);  // u32@0 law, one impl
        }
        out.push_back(s);
    }
    std::sort(out.begin(), out.end(),
              [](const SaveSlot& a, const SaveSlot& b) { return a.name < b.name; });
    return out;
}

std::vector<SaveSlot> saveSlotsFor(const std::string& dir) {
    // tLAUNCH-0ARGS (D47): SAVE-mode padding. Real .sav rows first (the
    // listSaveSlots name order), then virtual "%02d.sav" rows (the vendor's
    // own slot template string, payload 0x846f5 — see _wip_tSHIPYARD5SAVE
    // F2) up to the LOADLIST frame capacity. A virtual row is a
    // WRITE TARGET, not a claim that a file exists: picking it runs the
    // tSHIPYARD-5-SAVE writer, which creates the dir (lazily) and the file.
    // Cap = kLoadRowCap, the frame capacity of LOADLIST (7,46)-(632,472) at
    // the MEASURED row pitch 86 (tP9-SAVETITLE W5/W7: five rows visible in
    // the vendor save screen; the old pitch-39 reading of 10 was the
    // [inferred] RACE-census law) — NOT a measured vendor slot count
    // (OQ-SAVESLOTS stays open).
    std::vector<SaveSlot> out = listSaveSlots(dir);
    constexpr int kFrameRows = kLoadRowCap;
    for (int n = 1; int(out.size()) < kFrameRows; ++n) {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%02d.sav", n);
        const std::string name = buf;
        bool taken = false;
        for (const auto& s : out)
            if (s.name == name) { taken = true; break; }
        if (taken) continue;
        SaveSlot v;
        v.name = name;
        v.emptySlot = true;
        out.push_back(v);
    }
    std::sort(out.begin(), out.end(),
              [](const SaveSlot& a, const SaveSlot& b) { return a.name < b.name; });
    return out;
}

int loadRowAt(Pt p, int slotCount) {
    // tP9-SAVETITLE MEASURED ROW LAW (docs/re/_wip_tP9SAVETITLE.md W5): the
    // list paints at kLoadRowTop (= LOADLIST.y0 + the measured +40 paint
    // offset of this screen) with rows kLoadRowH tall on pitch kLoadRowPitch
    // (content bands 88..153, 174..238, 260..314, 347..408, 432..479 of the
    // banked vendor shot); gutters between rows stay dead space, and a point
    // past the last row is no row (the old law's shape, kept honest — the
    // vendor's click behaviour BELOW the visible 5 rows was never witnessed).
    if (p.x < kLoadList.x0 || p.x > kLoadList.x1 || p.y > kLoadList.y1 ||
        slotCount <= 0)
        return -1;
    const int rel = p.y - kLoadRowTop;
    if (rel < 0) return -1;
    const int idx = rel / kLoadRowPitch;
    if (idx >= slotCount) return -1;
    if (rel - idx * kLoadRowPitch >= kLoadRowH) return -1;
    return idx;
}

bool loadPickAccepts(const std::vector<SaveSlot>& slots, int index,
                     std::string* why) {
    if (index < 0 || index >= int(slots.size())) {
        if (why) *why = "no such slot";
        return false;  // never clamp to nearest
    }
    if (slots[size_t(index)].torn) {
        if (why) *why = "slot is torn (partial autosave)";
        return false;
    }
    return true;
}

// tP10-LOAD (user ruling 2026-12-24): newest-first scan of dir for a slot
// the PORT READER can actually open — readCampaignSaveHeader is the single
// arbiter (>= header size, CSAV magic at offset 4, current version), so a
// foreign file (vendor ZIP "PK\x03\x04", a 4-byte autosave stub from the
// capture ring) is skipped, not offered. Returns "" when nothing loads.
std::string newestLoadableSave(const std::string& dir) {
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return {};
    // file_time_type is directly comparable (libstdc++'s clock has no
    // to_time_t before C++20), so sort on it instead of converting.
    std::vector<std::pair<fs::file_time_type, std::string>> found;
    for (const auto& e : fs::directory_iterator(dir, ec)) {
        if (ec) break;
        if (!e.is_regular_file(ec)) continue;
        std::string ext = e.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (ext != ".sav") continue;
        std::ifstream f(e.path(), std::ios::binary);
        if (!f) continue;
        std::vector<uint8_t> buf;
        f.seekg(0, std::ios::end);
        const std::streamsize n = f.tellg();
        if (n < 4) continue;  // torn (t366 law) — not a resume candidate
        buf.resize(size_t(n));
        f.seekg(0);
        f.read(reinterpret_cast<char*>(buf.data()), n);
        if (f.gcount() != n) continue;
        uint32_t day = 0;
        std::string herr;
        if (!ascend::game::readCampaignSaveHeader(buf, &day, &herr)) continue;
        fs::file_time_type mt{};
        const auto ftime = fs::last_write_time(e.path(), ec);
        if (!ec) mt = ftime;
        found.emplace_back(mt, e.path().string());
    }
    // Newest first; ties broken by name DESCENDING so the higher-numbered
    // ring slot wins a same-second tie (the vendor ring names 01..99).
    std::sort(found.begin(), found.end(),
              [](const std::pair<fs::file_time_type, std::string>& a,
                 const std::pair<fs::file_time_type, std::string>& b) {
                  if (a.first != b.first) return a.first > b.first;
                  return a.second > b.second;
              });
    return found.empty() ? std::string() : found.front().second;
}

// ---- t401 NEW GAME ART LAW (header docblock carries the citations) --------
// Page-texture bands on the New Game screen [measured on the user original;
// docs/re/t401-newgame-art.md S8/S10 — same t400 §4 texture class, different band
// extents because the starfield runs to ~x493 here].
const Rect kNewgameTextureBands[2] = {
    {0, 0, 6, 479},       // left margin (t400 §4 band, same extent)
    {494, 0, 639, 479},   // right side (texture columns measured at y=200)
};

int newgameWheelFrame(int control, int value) {
    switch (control) {
        case 0: {  // Star Density: rank in the sorted ladder -> k0..k4
                   // (t414 bijection; was k0..k3,k3).
            // Sorted copy of the t78 ladder rungs {50,75,100,15,25}.
            int ladder[5] = {kDensityStarCounts[0], kDensityStarCounts[1],
                             kDensityStarCounts[2], kDensityStarCounts[3],
                             kDensityStarCounts[4]};
            for (int i = 0; i < 4; i++)
                for (int j = i + 1; j < 5; j++)
                    if (ladder[j] < ladder[i]) std::swap(ladder[i], ladder[j]);
            int rank = -1;
            for (int i = 0; i < 5; i++)
                if (ladder[i] == value) rank = i;
            if (rank < 0) return -1;  // off-ladder: refuse, never clamp
            return rank;
        }
        case 1:  // Species: k(2+n), 3..Seven (anchor k7 @ Five, measured).
            if (value < 3 || value > 7) return -1;
            return 2 + value;
        case 2:  // Atmosphere: orbs k(10+v) — t414 bijection (was 0/1->k10).
            if (value < 0 || value > 2) return -1;
            return 10 + value;
        default:
            return -1;
    }
}

// kPlayerChipRgb REMOVED (tNG-C chip law): chips are raceflag ramp blits,
// not solid swatches. See menulaw.h + docs/re/_wip_tNGC.md F10/F13.

std::string portraitLibName(int specnum) {
    if (specnum < 0 || specnum > 20) return std::string();  // refuse
    char buf[32];
    std::snprintf(buf, sizeof(buf), "smrace%02d.shp", specnum);
    return std::string(buf);
}

}  // namespace ascend::ui
