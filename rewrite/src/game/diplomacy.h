// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// Diplomacy: .dip parameter files + attitude model + dialogue templates.
// Spec: docs/re/diplomacy.md — chooser law §7 (t12), DIPVALUES field map §8
// (t13), trade/share gates + cadence §9 (t14) are MEASURED; the nonzero
// relation-state ENUM semantics are capture-gated (§10, t77b). Decision
// logic below mirrors §7 for the two-party main branch only.
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace ascend::game {

// One race's DIPVALUES block (15 signed keys; player.dip carries the 8-key
// subset — missing oscillation keys mean "no oscillation").
struct DipValues {
    int acceptAlliance = 0, acceptPeace = 0, breakAlliance = 0;
    int declareWar = 0, proposeAlliance = 0, proposePeace = 0;
    int shipPatience = 0, startAttitude = 0;
    // oscillation (absent -> hasOscillation false, all zero)
    bool hasOscillation = false;
    int bioMaxNegative = 0, bioMaxPositive = 0, bioPeriod = 0;
    int bioSinX = 0, bioSinHalfX = 0, bioSinTwiceX = 0;
    int negPlayerTurns = 0;

    // Parse `DIPVALUES ... ACTIONS` from a .dip text (CP437 already decoded).
    // Returns false with err set on missing/empty block or unknown shape.
    static bool parse(const std::string& text, DipValues* out, std::string* err);
    static bool loadFromFile(const std::string& path, DipValues* out, std::string* err);
};

// A race's full .dip: values + DA_<key> dialogue bodies (vendor comment
// stripped; tokens %m %y %s %t left raw for renderDialogue).
struct DipFile {
    DipValues values;
    std::map<std::string, std::string> dialogue;  // "DA_Discover" -> body
    std::string displayName;                      // from header comment
    std::string abilityToken;                     // SA_<Name> or ""
    bool loadFromFile(const std::string& path, std::string* err);
};

// Live-measured scenario value of the subtrahend key byte [0x13bc4]
// (20/20 saves in work/r1/playcap/save, pointer law, t204 S3). Declared
// BEFORE AttitudeModel (tAI-DIPFIX-R2): driftDelta's govByte default uses it.
constexpr int kAttackDipGovByte = 1;

// THE CITED MOOD BLEND (docs/re/diplomacy.md §23.3, FUN_0003ef2c):
// theta = 2*PI*(turn mod BIO_PERIOD)/BIO_PERIOD (idiv-remainder leg
// 0x3ef4e..0x3ef63); blend = BIO_SIN_X*sin(theta) +
// BIO_SIN_HALF_X*sin(theta/2) + BIO_SIN_TWICE_X*sin(2*theta)
// (0x3ef93..0x3f000). NO coefficient normalisation anywhere (the pre-§23
// port divided by |SX|+|SH|+|ST|; the vendor does not — §23.4 error (b)).
class AttitudeModel {
public:
    explicit AttitudeModel(const DipValues& v);
    // Raw blend at `turn` (no clamp, no bias, no gov term — legs 2 only).
    // Races without oscillation keys return 0 for all t.
    double mood(int turn) const;
    // The FULL per-cadence-tick drift step (legs 1-4 of §23.5): 0 unless
    // turn % 10 == 0 (cadence 0x3ef35); else d = blend + (blend<0 ? -0.5 :
    // +0.5) (round bias ds:0x200c/0x2004), clamped ABOVE by bioMaxPositive
    // and BELOW by bioMaxNegative (0x3f004..0x3f061), THEN the government
    // term (0x3f086..0x3f0b3, order read off the section addresses: the
    // clamp PRECEDES gov): gov==2 -> d-2, gov==0 -> d+2, else d+1. Rounded
    // to nearest (fistp semantics, 0x76e08 frndint).
    int driftDelta(int turn, int govByte = kAttackDipGovByte) const;

private:
    DipValues v_;
};

// Dialogue rendering: replace %m %y %s %t; any OTHER %x stays literal
// (documented default, docs/re/diplomacy.md §2).
std::string renderDialogue(const std::string& body, const std::string& me,
                           const std::string& you, const std::string& star,
                           const std::string& third);

// Two-party policy engine mirroring the MEASURED chooser §7/§8 (thresholds
// are vendor DIPVALUES, strict comparisons); trade/third-party rungs of §9
// are intentionally NOT modelled here (W-B ownership-model gate, OQ-023).
// Scale is the original 0..1000-ish attitude implied by START_ATTITUDE
// 310..620 and DECLARE_WAR 130..450 in docs/re/diplomacy.md §1.
enum class DipAction { None, ProposePeace, ProposeAlliance, AcceptPeace,
                       AcceptAlliance, BreakAlliance, DeclareWar };
const char* dipActionName(DipAction a);

struct DipPolicyState {
    bool atWar = false;
    bool allied = false;
    int attitude = 0;  // running relationship score
};
// Evaluate one turn: adjusts state, returns the action to communicate.
// `contacted` (§23.5 leg 4/§20.3): the vendor's drift loop SKIPS cells whose
// relation state byte is 0 (NO CONTACT, 0x3f0d4..0x3f114), and the attitude
// baseline is seeded at the 0->1 contact transition, not at game start — so
// an un-contacted cell must not drift at all. `govByte` feeds the drift's
// government term (0x3f086).
DipAction decideDipAction(const DipValues& v, const AttitudeModel& mood,
                          int turn, DipPolicyState* st,
                          bool contacted = true,
                          int govByte = kAttackDipGovByte);

// t204 DIPLOMACY-ON-ATTACK hostility cost — FUN_00043a4c verbatim
// (0x43a4c..0x43b0e, restored image; callers 0x4b875 damage-apply,
// 0x39fba/0x3a255 planet-event; docs/re/_wip_t204.md S1..S4, gap map row 13).
// The VICTIM's attitude toward the attacker pays 10*(govByte+1), DOUBLED if
// the relation state was 3 (ALLIANCE, t189b identity). Guard: state==2 (AT
// WAR) pays nothing (0x43a90 -> 0x43b09, the handler's only no-write path).
// Alliance-violation CEILING (0x43acc..0x43ae7, a ceiling NOT a floor): iff
// allied AND the post-subtraction attitude is STILL strictly above the
// victim's own BREAK_ALLIANCE line (+0x1cf, diplomacy.md §8 positional map),
// slam it to breakAlliance-10 — guarantees the alliance dies. Returns true
// iff the hostility mark was written (original's -1 path at 0x43b00; the
// caller-visible meaning: this attack is an act of hostility, set the global
// attacked-bitmap bit for the victim race; false iff the at-war early return).
// govByte is the LIVE byte at [0x13bc4] (censused ==1 in 20/20 playcap saves;
// kept a parameter so pins cover the {0,1,2} ladder). NO rng draws (S5/D5).
bool applyAttackDipCost(const DipValues& v, bool victimAtWar, bool victimAllied,
                        int govByte, int* attitude);

// t207 GUARANTEE-WAR clamp — FUN_0003a174's post-handler site 0x3a25a..
// 0x3a291: after an INVASION pays applyAttackDipCost, iff that call took
// the non-war (-1) path and the victim's attitude cell is STILL strictly
// above the victim's DECLARE_WAR line (+0x1c9), slam it to declareWar-10 —
// the t180 chooser (att < +0x1c9 -> DA_DeclareWar) then guarantees war.
// No-op on the at-war path (the original skips on the handler's 0 return).
void guaranteeWarOnInvasion(const DipValues& v, bool victimAtWar, int* attitude);

}  // namespace ascend::game
