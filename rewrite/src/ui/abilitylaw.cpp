// SPDX-License-Identifier: GPL-3.0-or-later
// t409 ability-dialog law implementation. Parsing is deliberately dumb
// (line walk, no regex): the block grammar is fixed vendor text and the
// failure mode must be a refusal, never a silently-wrong panel.
#include "ui/abilitylaw.h"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <sstream>

#include "game/starstat.h"  // cp437ToUtf8 (single shared decoder)

namespace ascend::ui {

// tEVENTBTN: this is the windows.txt ln2136 row (60,100-395,355) but the game
// NEVER shows it there: the generic help-dialog opener 0x33f40 (called by the
// ABILITYWIN opener 0x37b14 at 0x37b5e) UNCONDITIONALLY overwrites the rect at
// 0x33fa6..0x33fef with X0=0x50 (map-screen mode class {0,1,7,8,0x10,0x14};
// else 0x98), Y0=0x78, X1=X0+0x14f, Y1=Y0+0xff, and nothing between 0x37b5e
// and the paint proc rewrites those four fields (measured: 0 writes).
// Pixel-verified on the vendor EVENTWIN witness (same opener): frame at guest
// 80.5/408.5 x 120.5/369.5 — docs/re/_wip_tEVENTBTN.md W10.
const Rect kAbilityWin{80, 120, 80 + 0x14f, 120 + 0xff};

namespace {
std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Shared block walker for the two help.txt ability families (tRES23):
// `help abilNN` (the panel the rail press opens) and `help abresNN` (the
// result panel the FIRE leg swaps in). Same grammar: text blocks in order,
// then `button` / `title` / `msg` triples. prefix is "help abil" or
// "help abres"; the index is the digits after the prefix.
bool parseAbilityBlocks(const std::string& helpTxtPath,
                        const std::string& prefix,
                        std::vector<AbilityPanel>* out, std::string* err) {
    std::ifstream f(helpTxtPath, std::ios::binary);
    if (!f) {
        if (err) *err = helpTxtPath + ": cannot open";
        return false;
    }
    std::vector<std::string> raw;
    std::string line;
    while (std::getline(f, line)) raw.push_back(line);

    out->clear();
    size_t i = 0;
    while (i < raw.size()) {
        const std::string t = trim(raw[i]);
        if (t.rfind(prefix, 0) != 0) { ++i; continue; }
        AbilityPanel p;
        try {
            p.index = std::stoi(t.substr(prefix.size()));
        } catch (...) {
            if (err) *err = "help.txt: malformed " + prefix + " header '" + t + "'";
            return false;
        }
        ++i;
        // Walk until the next `help ` header: collect text blocks (in order)
        // and buttons. The FIRST text block is the title, the SECOND the
        // body, an optional THIRD the charge line (the pos lines confirm
        // 50/125/160 but the ORDER is the law).
        std::vector<std::string> texts;
        bool inText = false;
        std::string cur;
        for (; i < raw.size(); i++) {
            const std::string s = trim(raw[i]);
            if (s.rfind("help ", 0) == 0) break;  // next block (any kind)
            if (s == "text") { inText = true; cur.clear(); continue; }
            if (inText && s == "endtext") {
                inText = false;
                texts.push_back(cur);
                continue;
            }
            if (inText) { cur += (cur.empty() ? "" : "\n") + s; continue; }
            if (s == "button") {
                AbilityButton b;
                for (; i + 1 < raw.size(); i++) {
                    const std::string n = trim(raw[i + 1]);
                    if (n.rfind("title ", 0) == 0)
                        b.title = n.substr(6);
                    else if (n.rfind("msg ", 0) == 0)
                        b.msg = std::atoi(n.c_str() + 4);
                    else if (n == "button" || n.rfind("help ", 0) == 0 ||
                             n.empty())
                        break;
                }
                // '^' word-join (windows.txt TEXTITEM convention).
                for (auto& c : b.title)
                    if (c == '^') c = ' ';
                p.buttons.push_back(b);
                continue;
            }
        }
        if (texts.empty()) {
            if (err) *err = "help.txt: " + prefix + std::to_string(p.index) +
                            " has no text block";
            return false;
        }
        p.title = texts[0];
        if (texts.size() > 1) p.body = texts[1];
        if (texts.size() > 2) p.chargeLine = texts[2];
        // cp437 -> utf8 exactly like every other vendor-text reader.
        p.title = ascend::game::cp437ToUtf8(p.title);
        p.body = ascend::game::cp437ToUtf8(p.body);
        p.chargeLine = ascend::game::cp437ToUtf8(p.chargeLine);
        out->push_back(std::move(p));
    }
    return true;
}
}  // namespace

bool loadAbilityPanels(const std::string& helpTxtPath,
                       std::vector<AbilityPanel>* out, std::string* err) {
    if (!parseAbilityBlocks(helpTxtPath, "help abil", out, err)) return false;
    // Census law: exactly 21 blocks, indices 0..20 contiguous (gate 3m
    // ability_probe.py asserts the same over the raw file).
    if (out->size() != 21) {
        if (err) *err = "help.txt: expected 21 abil blocks, found " +
                        std::to_string(out->size());
        return false;
    }
    for (int k = 0; k < 21; k++)
        if ((*out)[size_t(k)].index != k) {
            if (err) *err = "help.txt: abil block order not 0..20 at " +
                            std::to_string(k);
            return false;
        }
    return true;
}

bool loadAbilityResultPanels(const std::string& helpTxtPath,
                             std::vector<AbilityPanel>* out, std::string* err) {
    std::vector<AbilityPanel> parsed;
    // "help abil" is NOT a prefix of "help abres", so the two walks are
    // disjoint by construction (verified: abilNN and abresNN never share a
    // header prefix).
    if (!parseAbilityBlocks(helpTxtPath, "help abres", &parsed, err))
        return false;
    // CENSUS LAW (tRES23, help.txt grep): exactly 14 result blocks, at the
    // CHARGED indices {5..14,16,17,19,20} — the passive abilities have no
    // result panel because they have no Use^Ability button to swap it in.
    // The OUT vector is normalised to 21 slots (absent index -> index -1)
    // so panelForIndex() works uniformly across both panel vectors.
    if (parsed.size() != 14) {
        if (err) *err = "help.txt: expected 14 abres blocks, found " +
                        std::to_string(parsed.size());
        return false;
    }
    out->assign(21, AbilityPanel{});
    for (auto& p : parsed) {
        if (p.index < 0 || p.index > 20 || (*out)[p.index].index != -1) {
            if (err) *err = "help.txt: abres block index out of domain/dup " +
                            std::to_string(p.index);
            return false;
        }
        (*out)[p.index] = std::move(p);
    }
    for (int k = 0; k < 21; k++) {
        const bool expect = (k >= 5 && k <= 14) || k == 16 || k == 17 ||
                            k == 19 || k == 20;
        const bool present = (*out)[k].index == k;
        if (expect != present) {
            if (err) *err = "help.txt: abres block set mismatch at index " +
                            std::to_string(k);
            return false;
        }
    }
    return true;
}

const AbilityPanel* panelForIndex(const std::vector<AbilityPanel>& panels,
                                  int idx) {
    if (idx < 0 || idx >= int(panels.size())) return nullptr;
    const auto& p = panels[size_t(idx)];
    return p.index == idx ? &p : nullptr;
}

bool abilityDialogHit(int x, int y) {
    return x >= kAbilityWin.x0 && x <= kAbilityWin.x1 &&
           y >= kAbilityWin.y0 && y <= kAbilityWin.y1;
}

std::string formatChargeLine(const std::string& tmpl, int remaining) {
    if (remaining < 0) remaining = 0;
    const std::string days = std::to_string(remaining);
    const std::string plural = remaining == 1 ? "" : "s";
    std::string out;
    size_t pos = 0;
    while (pos < tmpl.size()) {
        if (tmpl[pos] == '%' && pos + 1 < tmpl.size()) {
            if (tmpl[pos + 1] == 'd') { out += days; pos += 2; continue; }
            if (tmpl[pos + 1] == 's') { out += plural; pos += 2; continue; }
        }
        out += tmpl[pos++];
    }
    return out;
}

std::vector<std::string> wrapBody(const std::string& text, int maxChars) {
    std::vector<std::string> out;
    // The parser joined vendor lines with '\n'; each run is a soft-broken
    // sentence block. Re-flow per run.
    std::istringstream lines(text);
    std::string run;
    while (std::getline(lines, run)) {
        std::istringstream ws(run);
        std::string word, cur;
        while (ws >> word) {
            if (!cur.empty() && int(cur.size() + 1 + word.size()) > maxChars) {
                out.push_back(cur);
                cur.clear();
            }
            if (!cur.empty()) cur += ' ';
            cur += word;
        }
        if (!cur.empty()) out.push_back(cur);
        else if (run.empty()) out.push_back("");  // keep blank separator
    }
    return out;
}

}  // namespace ascend::ui
