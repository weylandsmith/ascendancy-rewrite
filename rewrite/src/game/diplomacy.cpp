// SPDX-License-Identifier: GPL-3.0-or-later

#include "game/diplomacy.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>

#include "game/starstat.h"  // cp437ToUtf8

namespace ascend::game {
namespace {

// .dip files are CP437 with CRLF and a 0x1A EOF marker (same container
// conventions as the other ascend00 text; docs/re/text.md).
std::vector<std::string> dipLines(const std::string& decoded) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : decoded) {
        if (c == '\x1A') break;
        if (c == '\r') continue;
        if (c == '\n') { out.push_back(cur); cur.clear(); }
        else cur += c;
    }
    out.push_back(cur);
    return out;
}

bool isSignedInt(const std::string& s, int* v) {
    if (s.empty()) return false;
    size_t i = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (i == s.size()) return false;
    for (; i < s.size(); ++i)
        if (s[i] < '0' || s[i] > '9') return false;
    try { *v = std::stoi(s); } catch (...) { return false; }
    return true;
}

// key -> member. NOTE: vendor spelling "BIO_MAXPOSITVE" (sic) preserved —
// docs/re/diplomacy.md §1.
bool setKey(DipValues* v, const std::string& key, int val) {
    auto put = [&](const std::string& name, int& field) {
        if (key == name) { field = val; return true; }
        return false;
    };
    if (put("ACCEPT_ALLIANCE", v->acceptAlliance)) return true;
    if (put("ACCEPT_PEACE", v->acceptPeace)) return true;
    if (put("BREAK_ALLIANCE", v->breakAlliance)) return true;
    if (put("DECLARE_WAR", v->declareWar)) return true;
    if (put("PROPOSE_ALLIANCE", v->proposeAlliance)) return true;
    if (put("PROPOSE_PEACE", v->proposePeace)) return true;
    if (put("SHIP_PATIENCE", v->shipPatience)) return true;
    if (put("START_ATTITUDE", v->startAttitude)) return true;
    if (put("BIO_MAXNEGATIVE", v->bioMaxNegative)) { v->hasOscillation = true; return true; }
    if (put("BIO_MAXPOSITVE", v->bioMaxPositive)) { v->hasOscillation = true; return true; }
    if (put("BIO_PERIOD", v->bioPeriod)) { v->hasOscillation = true; return true; }
    if (put("BIO_SIN_X", v->bioSinX)) { v->hasOscillation = true; return true; }
    if (put("BIO_SIN_HALF_X", v->bioSinHalfX)) { v->hasOscillation = true; return true; }
    if (put("BIO_SIN_TWICE_X", v->bioSinTwiceX)) { v->hasOscillation = true; return true; }
    if (put("NEG_PLAYER_TURNS", v->negPlayerTurns)) return true;
    return false;  // unknown key
}

}  // namespace

bool DipValues::parse(const std::string& text, DipValues* out, std::string* err) {
    *out = DipValues{};
    auto lines = dipLines(text);
    size_t start = -1;
    for (size_t i = 0; i < lines.size(); ++i)
        if (lines[i] == "DIPVALUES") { start = i; break; }
    if (start == static_cast<size_t>(-1)) { *err = ".dip: no DIPVALUES line"; return false; }
    int seen = 0;
    for (size_t i = start + 1; i < lines.size(); ++i) {
        if (lines[i] == "ACTIONS") break;
        if (lines[i].empty()) continue;
        std::istringstream ss(lines[i]);
        std::string key, valTok;
        if (!(ss >> key >> valTok)) { *err = ".dip:" + std::to_string(i + 1) + ": malformed DIPVALUES row"; return false; }
        int val;
        // Negative values are legal and significant (BIO_MAXNEGATIVE is
        // negative in all 21 races) — an isdigit-style test silently drops
        // them; use signed parse (docs/re/diplomacy.md §1 parse trap).
        if (!isSignedInt(valTok, &val)) { *err = ".dip:" + std::to_string(i + 1) + ": non-integer value '" + valTok + "'"; return false; }
        if (!setKey(out, key, val)) { *err = ".dip:" + std::to_string(i + 1) + ": unknown key '" + key + "'"; return false; }
        ++seen;
    }
    // No fixed key count is required by the data: player.dip has 8, raceNN
    // have 15 (docs/re/diplomacy.md §1). Any unknown key is still an error.
    if (seen < 1) { *err = ".dip: DIPVALUES block empty"; return false; }
    return true;
}

bool DipValues::loadFromFile(const std::string& path, DipValues* out, std::string* err) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { *err = path + ": cannot open"; return false; }
    std::stringstream buf;
    buf << f.rdbuf();
    // DIPVALUES keys/values are ASCII; decode CP437 for uniformity anyway.
    return parse(cp437ToUtf8(buf.str()), out, err);
}

bool DipFile::loadFromFile(const std::string& path, std::string* err) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { *err = path + ": cannot open"; return false; }
    std::stringstream buf;
    buf << f.rdbuf();
    std::string text = buf.str();
    if (!DipValues::parse(text, &values, err)) return false;
    auto lines = dipLines(text);
    // header comment: "Diplomacy text for <NAME> - SA_<Ability>."
    for (size_t i = 0; i < std::min<size_t>(3, lines.size()); ++i) {
        const std::string& h = lines[i];
        auto forPos = h.find("for ");
        auto saPos = h.find("SA_");
        if (forPos != std::string::npos) {
            // Tokenless headers exist: race02.dip is "Diplomacy text for
            // Orfa." with no SA_ token [verified]; displayName parses either
            // shape, abilityToken stays "" when absent (resolved by
            // game/species.cpp against help.txt help-abil02 title "Orfa").
            const size_t nameEnd = (saPos != std::string::npos && saPos > forPos)
                                       ? saPos : h.size();
            displayName = h.substr(forPos + 4, nameEnd - forPos - 4);
            while (!displayName.empty() && (displayName.back() == '-' || displayName.back() == ' ' || displayName.back() == '.'))
                displayName.pop_back();
            if (saPos != std::string::npos && saPos > forPos) {
                abilityToken = h.substr(saPos);
                size_t end = 0;
                while (end < abilityToken.size() &&
                       (isalnum(abilityToken[end]) || abilityToken[end] == '_')) ++end;
                abilityToken.resize(end);
            }
            break;
        }
    }
    // DA_ blocks: "DA_Key" line, body lines until blank line (verified
    // structure of the 15 DA_ keys in race00.dip).
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].rfind("DA_", 0) != 0) continue;
        std::string body;
        size_t j = i + 1;
        for (; j < lines.size() && !lines[j].empty(); ++j) {
            if (!body.empty()) body += " ";
            body += lines[j];
        }
        dialogue[lines[i]] = body;
        i = j - 1;
    }
    return true;
}

AttitudeModel::AttitudeModel(const DipValues& v) : v_(v) {}

double AttitudeModel::mood(int turn) const {
    // §23.3 BLEND (0x3ef93..0x3f000): raw coefficient-weighted sines, NO
    // normalisation (the pre-§23 port divided by the |coefficient| sum —
    // §23.4 error (b), deleted). theta uses the idiv REMAINDER (§23.3 PHASE:
    // turn mod BIO_PERIOD), which for turn < period equals the plain phase.
    if (!v_.hasOscillation || v_.bioPeriod <= 0) return 0.0;
    const int phase = ((turn % v_.bioPeriod) + v_.bioPeriod) % v_.bioPeriod;
    const double x = 2.0 * M_PI * static_cast<double>(phase) / v_.bioPeriod;
    return v_.bioSinX * std::sin(x) + v_.bioSinHalfX * std::sin(x / 2.0) +
           v_.bioSinTwiceX * std::sin(2.0 * x);
}

int AttitudeModel::driftDelta(int turn, int govByte) const {
    // §23.3 CADENCE (0x3ef35): mov eax,ds:0x12e10 / idiv 0xa / test edx,edx
    // / jne epilogue — the drift step applies ONLY on turn % 10 == 0.
    if (turn % 10 != 0) return 0;
    double d = mood(turn);
    // ROUND BIAS (0x3f004..): blend < 0 -> add ds:0x200c = -0.5, else add
    // ds:0x2004 = +0.5. NOT symmetric rounding of the raw blend.
    d += (d < 0.0) ? -0.5 : +0.5;
    // CLAMP (0x3f004..0x3f061): above by fild WORD[+0x1d9] BIO_MAXPOSITVE,
    // below by fild WORD[+0x1db] BIO_MAXNEGATIVE.
    if (d > v_.bioMaxPositive) d = v_.bioMaxPositive;
    if (d < v_.bioMaxNegative) d = v_.bioMaxNegative;
    // GOV TERM AFTER THE CLAMP (0x3f086..0x3f0b3, byte ds:0x13bc4):
    // ==2 -> +ds:0x2010 = -2.0; ==0 -> +ds:0x2008 = +2.0; else fld1 = +1.0.
    d += (govByte == 2) ? -2.0 : (govByte == 0) ? 2.0 : 1.0;
    // WRITE-BACK rounds to nearest (0x76e08 frndint + fistp, income-law:52).
    return static_cast<int>(std::lround(d));
}

std::string renderDialogue(const std::string& body, const std::string& me,
                           const std::string& you, const std::string& star,
                           const std::string& third) {
    std::string out;
    out.reserve(body.size());
    for (size_t i = 0; i < body.size(); ++i) {
        if (body[i] != '%' || i + 1 >= body.size()) { out += body[i]; continue; }
        char t = body[i + 1];
        const std::string* rep = nullptr;
        switch (t) {
            case 'm': rep = &me; break;
            case 'y': rep = &you; break;
            case 's': rep = &star; break;
            case 't': rep = &third; break;
            default: break;
        }
        if (rep) { out += *rep; ++i; }
        else out += body[i];  // unknown token stays literal (documented default)
    }
    return out;
}

const char* dipActionName(DipAction a) {
    switch (a) {
        case DipAction::None: return "None";
        case DipAction::ProposePeace: return "ProposePeace";
        case DipAction::ProposeAlliance: return "ProposeAlliance";
        case DipAction::AcceptPeace: return "AcceptPeace";
        case DipAction::AcceptAlliance: return "AcceptAlliance";
        case DipAction::BreakAlliance: return "BreakAlliance";
        case DipAction::DeclareWar: return "DeclareWar";
    }
    return "?";
}

DipAction decideDipAction(const DipValues& v, const AttitudeModel& mood,
                          int turn, DipPolicyState* st,
                          bool contacted, int govByte) {
    // §23.3 WRITE-BACK loop (0x3f0d4..0x3f114) SKIPS cells with relation
    // state byte 0 (NO CONTACT): an un-contacted pair has no attitude cell in
    // play at all (the baseline is seeded AT the 0->1 transition, §20.3), so
    // there is nothing to evaluate and nothing to write.
    if (!contacted) return DipAction::None;
    // THE CITED ATTITUDE FEED (§23.3/§23.5): exactly one cumulative add per
    // cadence tick (turn % 10 == 0), raw blend + round bias, clamped, plus
    // the gov term. The pre-§23 channel (fold-every-turn + normalisation +
    // m*2 doubling) is DELETED — §23.4 adjudicated it a divergence (a secular
    // walk that declares war on the player at t143 with no grievance; the
    // vendor at the measured gov byte drifts UP).
    st->attitude += mood.driftDelta(turn, govByte);

    // MEASURED chooser (docs/re/diplomacy.md §7 FUN_00044a44 + §8 field
    // map): thresholds are the vendor DIPVALUES weights, loaded POSITIONALLY
    // from raceNN.dip (loader FUN_00044290; DECLARE_WAR->+0x1c9 ...
    // PROPOSE_ALLIANCE->+0x1d3, ascending-enforced). Original comparisons
    // are STRICT: declare-war iff att < DECLARE_WAR; propose-alliance iff
    // PROPOSE_ALLIANCE < att; break-alliance iff att < BREAK_ALLIANCE;
    // offer-peace iff PROPOSE_PEACE < att.
    // §9 (t14): the original ALSO emits trade messages (DA idx 4/5/6) on a
    // turn % NEG_PLAYER_TURNS cadence behind share/multiple floors
    // (0.9/2.0, 0.9/1.6, 0.85/1.7; min counts 5/3/5) and third-party
    // messages (10/7/9, roll<80). The rewrite's dialogue AI has no
    // trade/third-party offer engine — §9 preserves the measured law for
    // future wiring; decideDipAction stays the threshold-exact two-party
    // main-branch model (scope decision, not a silent stub).
    int att = st->attitude;

    DipAction act = DipAction::None;
    if (!st->atWar && !st->allied) {
        // strict > per §7 (state1: PROPOSE_ALLIANCE < att -> DA idx 3)
        if (att > v.proposeAlliance) act = DipAction::ProposeAlliance;
        // original ALSO gates declare-war on per-race tech level
        // (DAT_00013b9c word hi > 2) — DipPolicyState has no tech field;
        // documented extension, not copied (§8).
        else if (att < v.declareWar) act = DipAction::DeclareWar;
    } else if (st->allied) {
        // §7 state3: att < BREAK_ALLIANCE -> DA idx 8
        if (att < v.breakAlliance) act = DipAction::BreakAlliance;
    } else {  // at war
        // §7 state3: PROPOSE_PEACE < att -> DA idx 13 (strict)
        if (att > v.proposePeace) act = DipAction::ProposePeace;
    }

    switch (act) {
        case DipAction::DeclareWar: st->atWar = true; att -= v.negPlayerTurns / 4; break;
        case DipAction::BreakAlliance: st->allied = false; att -= v.negPlayerTurns / 4; break;
        case DipAction::ProposeAlliance: break;  // state changes only on accept
        case DipAction::ProposePeace: break;
        default: break;
    }
    st->attitude = att;
    return act;
}

bool applyAttackDipCost(const DipValues& v, bool victimAtWar, bool victimAllied,
                        int govByte, int* attitude) {
    // 0x43a90: byte[obj+dx+0x1c0]==2 (AT WAR) -> xor eax,eax; ret — the ONLY
    // no-write path (attacking an existing war costs nothing).
    if (victimAtWar) return false;
    // 0x43a99..0x43aa2: d = 10*(sign-extended byte[0x13bc4] + 1).
    int d = 10 * (govByte + 1);
    // 0x43aa5..0x43aae: state==3 (ALLIANCE) -> add edx,edx (double).
    if (victimAllied) d += d;
    // 0x43abc..0x43ac5: attitude -= d (original stores an i16; the rewrite
    // keeps a wider int — wrap only differs below -32768, unreachable from
    // DIPVALUES-scale attitudes 310..620 minus repeated 20/40 hits).
    *attitude -= d;
    // 0x43acc..0x43ae7 CEILING (state==3 only): cmp new,bx; JLE skip ->
    // ceiling applies iff new > breakAlliance(+0x1cf); new := break-10.
    if (victimAllied && *attitude > v.breakAlliance)
        *attitude = v.breakAlliance - 10;
    // 0x43aee..0x43b00: bitmap OR + return -1 (caller sets victim's bit in
    // the global attacked byte; Campaign::attackedMarks() mirrors it).
    return true;
}

void guaranteeWarOnInvasion(const DipValues& v, bool victimAtWar, int* attitude) {
    // t207 GUARANTEE-WAR LAW — FUN_0003a174's post-handler clamp, verbatim
    // 0x3a25a..0x3a291 (docs/re/_wip_t207.md S7b). After the invasion path
    // pays the handler 0x43a4c at 0x3a255, the -1 return (== victim NOT
    // already at war; the WAR guard 0x43a97 is the only 0-path) triggers:
    //   di = WORD row(v)+0x1c9 (DECLARE_WAR, §8 map);
    //   cmp di, WORD[row(v)+0x1b2+2a]  (the attitude cell attacker->victim);
    //   jge skip; else  WORD[...] := DECLARE_WAR - 10.
    // Operand identities MEASURED 20/20 playcap saves (scripts/
    // r207_opinion_census.py): the scale-2 disp [eax*2+0x12fb3] with
    // eax=247*a is diplo-row(a)+0x19d (ability byte distribution
    // {0,2,11,19} == the t202 census); 0x12fdf+494v = row(v)+0x1c9; 0x12fc8
    // +494v+2a = the SAME attitude cell the handler just penalized (200/200
    // non-war pairs sit above their DECLARE line, so in fresh campaigns the
    // slam always fires). The t180 chooser (att < row+0x1c9 -> DA_DeclareWar)
    // then fires: invading a non-at-war owner GUARANTEES war. Same
    // line-10 CEILING shape as the t204 BREAK_ALLIANCE clamp.
    if (victimAtWar) return;  // 0x3a25d: no clamp when the handler returned 0
    if (*attitude > v.declareWar) *attitude = v.declareWar - 10;
}

}  // namespace ascend::game
