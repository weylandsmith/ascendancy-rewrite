// SPDX-License-Identifier: GPL-3.0-or-later

#include "game/campaign.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>

#include "game/aggregate_oracle.h"
#include "game/campaign_fleet_bridge.h"

namespace ascend::game {

// t365 PIN SURFACE (engine flip).
const class CampaignFleetBridge* Campaign::fleetSim() const {
    return fleetSim_.get();
}
namespace {

// tHUMANBUILD-1 (D37 item 1, 2026-11-29): the kBuildOrder stand-in pick
// policy is DELETED. It previously ran for the HUMAN player in the selector
// region below and auto-queued Factory/Lab/Agriplot/Shipyard without any
// click — a double violation: (a) the MEASURED vendor law (FUN_0003ea54
// gates the selector caller on planet-record +0x5a != 0 for the LOCAL race;
// all owned human planets read 0 — income-law.md S-T341/S-T342,
// planets-ui.md:772, retractions.md:78: 144,302 pending owner-0 corpus rows
// over 3,324 saves, ZERO complete-then-requeue transitions, AI control 180)
// and (b) the user gameplay law "it shouldn't auto-build for the human
// player" (D37 playtest 4). The human queue arms ONLY via Campaign::
// orderProject (fn 0x38840 cmd0, the UI build rows). AI pick policy is the
// cited selector below (t201/t202b/tAI-LAUNCH), never this table.

// Colony income channels, MEASURED law (docs/re/income-law.md S6/t18b +
// t19/t20 battery r1_income_channels.py 138/139/136): the original stores
// per planet  IND->rec+0x44, RES->+0x46, PROS->+0x48  as
//   acc == 0            -> scenario grant (captured value 1: FUN_00025d30
//                          colonization +1 on both linked home records)
//   otherwise           -> trunc((dbl(acc, f) + 1) ^ 0.85)   [IND, PROS]
//                          dbl(acc) + 1 - 1                   [RES: linear,
//                            never pow-compressed; the +1/-1 keeps the same
//                            shape — stored value is the accumulator]
// dbl(v, f) = v + (v >> 1) when the FIRST table slot k is occupied+ACTIVE
// (FUN_0003958c + bit-test @0x38d4b/0x38d90/0x38db5): k=12 Hyperpower Plant
// doubles IND, k=13 Fertilization Plant doubles PROS, k=14 Internet doubles
// RES. The rewrite has no per-slot terrain model, so the cls==2/3/4 +1
// accumulation bonuses are absent [documented gap], and no planet upkeep
// field exists to carry the PROS -= upkeep/4 penalty (growth-counter law
// still open, income-law.md S6b) — PROS here is the pre-penalty stored
// value.
constexpr double kColonyIncomeGrant = 1.0;

}  // namespace

// tRS-V2w RESEARCH APPLY LAW (cited FUN_00046aec 0x46bcd..0x46c1b,
// work/tRSV2w_46aec.asm; call site 0x2502f eax=0x74744): the per-turn RES
// bucket adds NOTHING when 0 (je 0x46c02); otherwise progress +=
// TRUNC((bucket+1)^0.85) — push 0x3feb3333:0x33333333 (double 0.85), pow
// 0x78a90, frndint-chop 0x76e08, fistp. The SAME (v+1)^0.85 floor shape as
// the IND display law (income-law.md T34). The port's old RAW add
// (techProgress += res) over-accrued for every bucket >= 2 — the tRS-V2p
// "income defect" diagnosis resolves as: accrual was near-ZERO (home RES
// channel 0 by T34 law, freeloader gov-gated off), and where nonzero the
// port was too FAST. Pure fn so the pin is mutation-testable.
int researchProgressAdd(double resBucket) {
    if (resBucket <= 0.0) return 0;  // je 0x46c02: zero adds nothing
    return static_cast<int>(std::floor(std::pow(resBucket + 1.0, 0.85)));
}

// tP9-RSHOVERETA DISPLAY-RATE LAW (FUN_00046de0 0x46de0..0x46e83, live save
// 49.sav decode; docs/re/_wip_tP9RSHOVERETA.md F7). After summing the owner's
// planet RES words: 0x46e4c sum==0 -> return 0 (je 0x46e79 with eax preset 0);
// else 0x46e50 lea eax,[ebx+1]; pushes 0x3feb3333:0x33333333 (double 0.85,
// struct-verified); fild; call 0x78a90 -> 0x78954 (Borland x87 pow, the SAME
// helper the apply law 0x46bdb calls); 0x76e08 sets FPU RC=toward-zero +
// fistp -> TRUNC((sum+1)^0.85). The 0.85 + trunc shape is identical to
// researchProgressAdd above — the DISPLAY rate IS the per-turn add.
int researchRateFromResSum(int resSum) {
    if (resSum <= 0) return 0;  // 0x46e4c test ebx,ebx / je 0x46e79
    return static_cast<int>(std::pow(static_cast<double>(resSum) + 1.0, 0.85));
}

// tRS-V2w FRELOADER TERM (cited 0x46b5b..0x46b77): per planet NOT owned by
// the current-turn player, +1 into that owner's RES bucket iff the
// government byte == 2 AND the planet's stored RES word < 15 (gate reads
// word[+0x46] BEFORE the sum; 0 < 15 passes). Live byte[0x13bc4] == 1 in
// 20/20 playcap saves (combat.md S278) => DEAD in the shipped scenario;
// modelled so a New-Game gov override drives it like the vendor.
int resFreeloaderAdd(int storedResWord, int govByte) {
    return (govByte == 2 && storedResWord < 15) ? 1 : 0;
}

// tSYSSCR-14 AUTOMATION x3 COST (FUN_000394d8, cited in campaign.h). Verbatim
// shape of the resolver's tail 0x39545..0x39550:
//     cmp bl,0x23 / jne 0x39553 / cmp si,WORD [ecx+0x52] / jne 0x39553 /
//     imul eax,eax,0x3
// where bl = the item id at the priced slot (0x394f4 mov bl,[slotbase+idx*4+1])
// and eax = the item-table COST word. The slot-equality guard holds at all six
// call sites (campaign.h note), so `item` IS the guard in the port: the caller
// passes the PENDING item id. Item 23 Ship never reaches the leg (its cost
// comes from the separate 0x394fd cmp bl,0x17 design branch).
int buildCostWord(int tableCost, int item) {
    return item == kAutomationItem ? tableCost * 3 : tableCost;
}

double colonyChannel(int acc, bool firstDoubleActive, bool compress) {
    if (acc == 0 && compress) return kColonyIncomeGrant;  // IND-only grant
    // (t19; IND-at-acc-0 is UNOBSERVABLE in captures — no owned planet ever
    // has zero items — so the grant survives for the compressed channel.
    // The uncompressed RES channel has NO grant: home worlds have acc 0 and
    // +0x46 == 0 on 157/157 homes, t40 census; T34's raw-accumulator law
    // 2720/2720 already implies this — the old grant here was a v1 default
    // the battery never discriminated because its records all had items.)
    int v = acc + (firstDoubleActive ? acc >> 1 : 0);
    if (!compress) return static_cast<double>(v);
    return std::floor(std::pow(static_cast<double>(v + 1), 0.85));
}

namespace {

// Planet SIZE classes map onto grid-C surface-cell counts {7,11,23,45,73};
// the rewrite's mapgen does not yet assign per-star size classes (parking
// lot, STATE.md), so builds are capped with the MEASURED class-2 default.
// (kDefaultSizeClass retired t29: every star now carries its OWN seeded
// surfaceCells + capBase per the world-gen seed law, income-law.md S10.)

// (member impl below) — see Campaign::driveHopsFor

}  // namespace

const char* victoryName(Victory v) {
    switch (v) {
        case Victory::None: return "None";
        case Victory::Control: return "Control";
        case Victory::Captured: return "Captured";
        case Victory::Unification: return "Unification";
        case Victory::Extinct: return "Extinct";
        case Victory::LastAlive: return "LastAlive";
    }
    return "?";
}

const char* victoryConditionFile(Victory v) {
    switch (v) {
        case Victory::Control: return "end-ctrl";   // "over half the galaxy"
        case Victory::Captured: return "end-capt";  // "captured all home worlds"
        case Victory::Unification: return "end-unit"; // "one alliance, player alive"
        case Victory::Extinct: return "end-xtnc";   // "Player extinct"
        case Victory::LastAlive: return "end-dest"; // "destroyed other races"
        case Victory::None: return "";
    }
    return "";
}

Campaign::Campaign(const CampaignConfig& cfg, Galaxy galaxy, const ResearchTree* tree,
                   const std::vector<PlanetItem>& items, const std::vector<Gizmo>& gizmos,
                   std::vector<DipFile> aiDip, std::string* errOut)
    : Campaign(cfg, std::move(galaxy), tree, items, gizmos, std::move(aiDip), {}, errOut) {}

Campaign::Campaign(const CampaignConfig& cfg, Galaxy galaxy, const ResearchTree* tree,
                   const std::vector<PlanetItem>& items, const std::vector<Gizmo>& gizmos,
                   std::vector<DipFile> aiDip, std::vector<SpeciesAbility> abilities,
                   std::string* errOut)
    : cfg_(cfg), galaxy_(std::move(galaxy)), tree_(tree), items_(&items),
      gizmos_(&gizmos), aiDip_(std::move(aiDip)), rng_(cfg.seed) {
    if (cfg_.aiCount < 0 || cfg_.aiCount > static_cast<int>(aiDip_.size())) {
        *errOut = "campaign: aiCount " + std::to_string(cfg_.aiCount) +
                  " exceeds supplied dip files " + std::to_string(aiDip_.size());
        cfg_.aiCount = static_cast<int>(aiDip_.size());
    }
    if (cfg_.aiCount > 6) {  // NUMCONTROLS 7 [verified windows.txt]
        *errOut = "campaign: aiCount clamped to 6 (NUMCONTROLS 7, turnloop.md §2)";
        cfg_.aiCount = 6;
    }
    const int n = static_cast<int>(galaxy_.stars.size());
    owner_.assign(n, -1);
    planets_.resize(n);
    // WORLD-GEN TERRAIN LAW (income-law.md S10 + T36): per planet the
    // original draws size = rng%5 (call-site 0x23a86 IDIV 5) and weight row
    // = rng%11 (0x23a97 IDIV 11; special scenario mode 0x23aaa..0x23ac2
    // overwrites BOTH from the 21-dword tables — normal mode is the law).
    // 0x37d80 header: size clamp min(,4) @0x37dcd, surfaceCells = sum of
    // 15 table bytes 0x744a8[15*size..] @0x37de3, +0x1a = +0x18+10
    // @0x37e23, row clamp >=0xb -> 2 @0x37e39. Class draw loop
    // @0x37eb7..0x37f24 per surface cell: rng (0..32767, FUN_0007824f) is
    // scaled ONCE w -> (w*32768-w)/100 (@0x37e55 SHL 0xF; SUB; DIV 100);
    // cumulative chain rng<s1 -> 2, <s2 -> 3, <s3 -> 4, else 1; then
    // rng<s0 -> 0 BARREN @0x37f22/24 (0x37ec0 sets 2 BEFORE that test, so
    // barren overrides class 2). Orbital cells i >= surfaceCells take
    // class 1 @0x37f12 WITHOUT drawing (rng survives). Row histogram on
    // all 11 measured rows matches these shares within sampling noise
    // (T36 battery, first saves 77k surface cells). Seed word
    // capBase = nonbarren/3 + 5 into +0x55/+0x4a @0x37f84..0x37f9e.
    // banked LCG (FUN_0007824f, income-law.md S10 t29b): state =
    // state*0x41C64E6D + 0x3039; value = (state >> 16) & 0x7fff. ONE stream
    // (member worldLcg_, advanced by worldNext()) serves the terrain draw,
    // the t40 home-CB placement AND the t41 colonised-planet CB grant; it
    // never touches the campaign rng_ sequence (REFUTED-ROUTES RNG
    // discipline). Initial state := cfg.seed [inferred; the original's
    // seed-injection path is unmeasured].
    worldLcg_ = static_cast<uint32_t>(cfg.seed);
    // t295: isolated home-draw stream (same form, different seed salt so the
    // streams never alias; pickHomeStars is the SOLE consumer).
    homeLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0x295u;
    // tSYSSCR-18: isolated per-ORBIT terrain stream (seedColonisationOrbits
    // is the SOLE consumer; worldLcg_ keeps its one-planet-per-star shape so
    // gate 3l trajectories stay byte-identical — draw LAW ported, stream
    // POSITION named non-port per the t295 precedent).
    colonLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0xc012u;
    // tSYS2-PLANET-ART: isolated per-orbit ART SELECTOR stream (seedOrbitArt
    // is the SOLE consumer; same discipline as colonLcg_, own salt).
    orbitArtLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0x0a21u;
    // tQ11-SHIPARM-PORT: isolated arrival-placement stream (seedShipFieldPos
    // is the SOLE consumer; salt named non-port per the colonLcg_ precedent —
    // the DRAW SHAPE %200 twice is the ported 0x21feb/0x2200c law, the stream
    // position is not a vendor claim).
    shipPosLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0x9e51u;
    // tP10-SHIPORDER-G: orbit-slot azimuth stream (seedOrbitSlotPos sole
    // consumer); salt named non-port, isolated from shipPosLcg_ so the
    // arrival-seed stream and its pins are untouched.
    orbitPosLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0x0b71u;
    // tPL-D1: homes must exist BEFORE the terrain loop so the per-spec home
    // TABLE can feed size/row (law block at the terrain loop below).
    pickHomeStars();
    // tSYSSCR-21 ROSTER LAW PORT (vendor fn 0x22ce4 tail 0x22f6c..0x22ff6,
    // docs/re/income-law.md S-TSYSSCR21 + _wip_tSYSSCR20.md F1-F6): the
    // owner->specnum roster is a REJECTION SAMPLE on the FUN_0007824f LCG
    // form, NOT the ascending stand-in this ctor used to build. owner 0 =
    // player species NO DRAW (0x22f8d); owners r=1..N-1 draw rng()%21
    // (modulus stays 21 incl. the player spec — excluded by the collision
    // scan vs rows 0..r-1 at 0x22fd8..0x22feb; collision REDRAWS the same
    // owner, 0x22ff4). Seed: the vendor seeds from the DOS clock and
    // RE-SEEDED at every load (0x213fc<-0x7821c, 0x59aa9) — vendor-parity
    // seeds are IMPOSSIBLE (tSYSSCR-20 corpus replay: proven negative);
    // the portable object is LAW + DISTRIBUTION, drawn here on the ISOLATED
    // rosterLcg_ stream (t295 precedent: homeLcg_ ^0x295, colonLcg_ ^0xc012
    // — worldLcg_ stays byte-identical, gate 3l trajectories untouched; the
    // salt value itself is a named non-port). main.cpp loads the raceNN.dip
    // files + abilities IN ROSTER ORDER (owner i+1 -> aiDip_[i]) mirroring
    // the vendor's 0x44290 parameter-load hook keyed on row+1 (specnum).
    specOf_ = speciesRosterDraw(static_cast<uint32_t>(cfg.seed),
                                cfg_.aiCount + 1, cfg_.playerSpecies);
    const std::vector<int>& specOf = specOf_;
    auto next = [this]() { return worldNext(); };
    {
        // t294 (OQ-016 residue 3 CLOSED): the rows below are NO LONGER a
        // hardcoded vendor constant — cfg_.terrain comes from
        // loadTerrainTables(planitem.txt) where data is available (the
        // original's ONLY source: 0x744f4 is past the initialised data
        // segment and the loader @0x3805f is the image's sole writer). The
        // CampaignConfig default remains the measured vendor table so
        // no-data harnesses keep identical behaviour.
        const int (&kRows)[11][4] = cfg_.terrain.weights;  // 0x744f4 analog
        // +0x18 surface counts per size class: grid C row SUMS (file values
        // per-byte MEASURED t294; the original sums 15 bytes @0x37de3).
        const int (&kSurfaceBySize)[5] = cfg_.terrain.surfaceBySize;
        // tPL-D1 HOME TABLE LAW (docs/re/income-law.md S10 tPL-D1 block):
        // the two 21-dword static tables at payload 0x88f90 / 0x88fe4 give
        // the HOME planet's size-class index and terrain weight row keyed by
        // SPECNUM — MEASURED 85/85 home worlds across 26 independent fresh
        // lineages (scripts/tpld1_spec_home.py): T1[spec]==home size idx and
        // T2[spec]==home +0x16, every home, every lineage; non-home planets
        // span the full rng distribution. Chamachies (spec 19) is ALWAYS 45
        // cells (size idx 3) row 7; Minions always 73. The cell-class DRAWS
        // and the rock event stay rng (home nb varies run to run).
        static const int kHomeSizeIdx[21] = {4,4,3,4,3,4,3,3,4,3,3,3,4,4,4,3,4,3,2,3,3};
        static const int kHomeTerrainRow[21] = {5,1,1,6,3,2,8,6,4,4,10,2,7,8,9,7,3,5,3,7,9};
        for (int s = 0; s < n; ++s) {
            int size = next() % 5;  // rng%5 @0x23a86/95
            int row = next() % 11;  // rng%11 @0x23a97/aa8
            const int ho = owner_[s];
            if (ho >= 0 && ho < int(specOf.size()) && specOf[ho] >= 0 &&
                specOf[ho] < 21) {
                // tPL-D1: home world of a species -> table values. The rng
                // draws above still fire (stream shape preserved; the
                // interleave is unmeasured — t30 banked).
                size = kHomeSizeIdx[specOf[ho]];
                row = kHomeTerrainRow[specOf[ho]];
            }
            planets_[s].terrainRow = row;  // +0x16 analog (t281: read by the
                                           // SA_Cornucopia skip; see PlanetState)
            const int cells = kSurfaceBySize[size];  // +0x18 analog
            planets_[s].surfaceCells = cells;
            auto scaled = [](int w) { return (w * 32768 - w) / 100; };
            const int lim[4] = {scaled(kRows[row][0]), scaled(kRows[row][1]),
                                scaled(kRows[row][2]), scaled(kRows[row][3])};
            const int s1 = lim[0] + lim[1], s2 = s1 + lim[2], s3 = s2 + lim[3];
            auto& cls = planets_[s].cellClasses;
            cls.assign(cells + 10, 1);  // orbital ring is class 1, no draw
            // tPLN2-6: cell state word bit1 (AUTOMATED) parallel vector,
            // same sizing as cellClasses; only writer is the completion leg
            // 0x3920d (set), abandon 0x38a09 word2:=0 clears it.
            planets_[s].cellAutomated.assign(cells + 10, 0);
            int nonbarren = 0;
            for (int c = 0; c < cells; ++c) {
                const int r = next();  // one draw per SURFACE cell
                // Equivalent mapping to the original's execution order
                // (rng -> barren pre-test @0x37f20 -> chain @0x37eb7 on
                // JGE; addresses run out of order): chain picks 2/3/4/1,
                // and r < lim[0] forces the barren store 0 @0x37f24 —
                // exactly what the original's pre-test yields, incl. the
                // non-barren count (barren path skips INC ECX @0x37ebb).
                int k = r < s1 ? 2 : (r < s2 ? 3 : (r < s3 ? 4 : 1));
                if (r < lim[0]) k = 0;
                cls[c] = k;
                if (k) ++nonbarren;
            }
            // ROCK EVENT @0x37f4d [verified disasm, banked S10; ORDER is
            // after the draw loop, before the seed word @0x37f84]: one
            // rng%7 draw per PLANET (income-law.md T38: 1-rock on
            // 12244/12264 rock planets = 99.8%, rock planets 16.9% ~ 1/7
            // — per-cell draws would give ~99.9% multi-rock). If it hits,
            // cls[rng % surfaceCells] |= 8 and planet flag +0x66 |= 2.
            // Rock semantics [verified T38]: items NEVER occupy a |8 slot
            // (0 of 3192 active slots corpus-wide); builds SKIP rock cells
            // (350 mid-game-event holes below the build prefix + zero |8
            // item bytes ever); strict class equality in FUN_00038ba4
            // (~0x38bf0: CMP 2/3/4) means a |8 byte forfeits the class
            // bonus; +0x1c = empty NON-rock surface count (71762/72066).
            // capBase is NOT recomputed after the rock mark (the draw
            // loop's nonbarren counter predates it @0x37ebb) [verified by
            // the T36 first-save seed law holding with |8-stripped count].
            if (next() % 7 == 0) {  // [ESP+rng] idiv 7, test EDX @0x37f5c
                cls[next() % cells] |= 8;  // +0x66 |= 2 [t201: IS consumed —
                                           // emergency chain A (0x3fc57) buys
                                           // the Xeno dig off this bit;
                                           // digQueuedOrDone is the model]
                planets_[s].digQueuedOrDone = 1;
            }
            planets_[s].capBase = nonbarren / 3 + 5;  // @0x37f8b..0x37f9e
        }
    }
    const int owners = cfg_.aiCount + 1;
    ownedTech.resize(owners);
    for (auto& o : ownedTech) o.assign(tree_->all().size(), false);
    // tSYSSCR-12 S6: SEEN starts zeroed exactly like the vendor mask —
    // BOOT LAW 872/872 turn<=1 saves have the rec+0x4b mask ALL ZERO
    // (research.md S18 F4(i)); the port's zero-seed is measured-correct.
    seenTech.resize(owners);
    for (auto& o : seenTech) o.assign(tree_->all().size(), false);
    res.assign(owners, 0.0);
    ind_.assign(owners, 0.0);  // IND accumulates as a stockpile (§3)
    queuedTech.assign(owners, -1);
    techProgress.assign(owners, 0.0);
    techRate_.assign(owners, 0.0);  // t408 ETA denominator (display-only)
    dipState_.assign(cfg_.aiCount, DipPolicyState{});
    // tAI-DIPFIX-R2 (§23.5 leg 4, §20.3 measured 34/34): the attitude
    // baseline is seeded at the 0->1 CONTACT transition (seedContactAttitude),
    // NOT at game start. The old t1 seed loop is DELETED — pre-contact drift
    // against a START-seeded cell was §23.4 error (e).
    Nowner_ = cfg_.aiCount + 1;
    war_.assign(Nowner_ * Nowner_, 0);
    fortify_.assign(galaxy_.stars.size(), 0);
    invModules_.assign(owners, 0);  // tD34: modules start at zero (D33-L1 law)
    attacked_.assign(galaxy_.stars.size(), 0);  // [0x48304] per-star array (t205)
    // Species ability assignment (docs/re/abilities.md §1): explicit vector
    // wins; otherwise derive from dip header tokens (race02 stays Unknown —
    // its header has no token, and the help.txt cross-check lives in
    // loadAbilities, callers that care pass abilities explicitly).
    ability_.assign(Nowner_, SpeciesAbility::Unknown);
    if (!abilities.empty()) {
        if (abilities.size() != aiDip_.size())
            *errOut = "campaign: abilities vector size " + std::to_string(abilities.size()) +
                      " != dip files " + std::to_string(aiDip_.size());
        for (size_t i = 0; i < abilities.size() && i < aiDip_.size() && int(i) < cfg_.aiCount; ++i)
            ability_[i + 1] = abilities[i];
    } else {
        for (size_t i = 0; i < aiDip_.size() && int(i) < cfg_.aiCount; ++i)
            ability_[i + 1] = abilityFromToken(aiDip_[i].abilityToken);
    }
    if (cfg_.playerSpecies >= 0 && cfg_.playerSpecies < static_cast<int>(SpeciesAbility::kCount))
        ability_[kPlayer] = static_cast<SpeciesAbility>(cfg_.playerSpecies);
    charge_.assign(Nowner_, 0);  // count-up == original row+0x19e (t100):
    // scenario init counter 0, first fire exactly cadence word turns in.
    // (Old t30 model pre-loaded a full countdown — replaced by the measured
    // cadence law, docs/re/aicode.md §6.4.)
    doublePower_.assign(Nowner_, 0);
    sapActive_.assign(Nowner_, 0);
    fleetDamage_.assign(Nowner_, 0);
    invincible_.assign(galaxy_.stars.size(), 0);
    laneBlock_.assign(galaxy_.stars.size(), 0);
    if (cfg_.freeForAll)  // arcade default; turnloop.md §5
        for (int x = 0; x < Nowner_; ++x)
            for (int y = 0; y < Nowner_; ++y)
                if (x != y) war_[x * Nowner_ + y] = 1;
    // tPL-D1: pickHomeStars() moved ABOVE the terrain loop (home size/row
    // table law); it still runs before seedVisibility() and the CB seeding.
    // OQ-026 visibility seed (after homes exist; masks per ships.md S23 L5
    // + L9, seeding law per L6/L7 witnesses — see seedVisibility()).
    laneVis_.assign(galaxy_.lanes.size(), 0);   // rec+0x20 analog, zeroed
                                                // like pool-create 0x248ab
    laneClosed_.assign(galaxy_.lanes.size(), 0);  // [lane+0x23] bit1 analog,
                                                // zeroed like pool-create
                                                // 0x248ab memset (tP10-
                                                // LANEBLOCK-PORT)
    starLaneVis_.assign(galaxy_.stars.size(), 0);
    starSelVis_.assign(galaxy_.stars.size(), 0);
    contacted_.assign(Nowner_ * Nowner_, 0);
    // tHANS-1 SA_KnowRaces DISCOVERED-FROM-START LAW (docs/re/_wip_tHANS1.md
    // S2b/S3, MEASURED): vendor scenario init FUN_00022ce4 final ability loop,
    // branch ability==4 (NO player gate — an AI Hanshak seeds too): every pair
    // touching the ability-4 race gets BOTH state bytes := 1 and BOTH attitudes
    // := the OWNER-OF-ROW's own START_ATTITUDE (the t180 contact-transition
    // seeding applied at t0). Verified 4/4 fresh vendor campaigns (state 1 on
    // 20/20 touching pairs across 19 early saves; zero nonzero on 207 saves
    // without an ability-4 race) + ck001 attitude arithmetic (each row's own
    // START_ATTITUDE lands on its cell vs the Hanshak: 340/440/310/320 and
    // 440x4 on the Hanshak row). Port mapping: contacted_ row 0 IS the
    // relation state (firstContactPhase header); dipState_[ai].attitude
    // carries the AI-row cell via seedContactAttitude (the player-side
    // attitude cell has no port home — dipState_ is AI->player; banked
    // residue). freeForAll untouched: war and contact are separate bytes
    // vendor-side. Placement law: AFTER the contacted_ zeroing above, BEFORE
    // seedVisibility() (the vendor seeds after the row reset 0x3e648 chain).
    for (int h = 0; h < Nowner_; ++h) {
        if (ability_[h] != SpeciesAbility::KnowRaces) continue;
        for (int o = 0; o < Nowner_; ++o) {
            if (o == h) continue;
            contacted_[h * Nowner_ + o] = 1;
            contacted_[o * Nowner_ + h] = 1;
            // Attitude leg ONLY when the ability-4 race IS the player: the
            // vendor writes row(o)'s cell toward h := o's own START, and
            // dipState_[o-1] carries the o->PLAYER cell — identical only for
            // h == kPlayer. With an AI Hanshak both attitude cells sit on
            // rows with no port-side home (dipState_ is AI->player only).
            if (h == kPlayer && o >= 1) seedContactAttitude(o);
        }
    }
    noticeStar_.assign(galaxy_.stars.size(), 0);
    visLcg_ = static_cast<uint32_t>(cfg.seed) ^ 0x5eedu;  // own stream; the
                                    // original's share-rng identity is
                                    // unmapped [unverified], so it provably
                                    // cannot perturb campaign rng_ draws
    seedVisibility();
    // tSYSSCR-18: per-orbit terrain for the colonised-orbit argmax (needs
    // homeStar_ from pickHomeStars; the trait leg reads ability_, which is
    // final by here; display-only — PlanetState/worldLcg_ untouched, so the
    // gate-3l campaign trajectory stays byte-identical).
    seedColonisationOrbits();
    // tSYS2-PLANET-ART: the per-orbit art selector table (display-only; needs
    // homeStar_/homeOrbit_ + PlanetState, all final by here).
    seedOrbitArt();
    for (int s = 0; s < n; ++s) {
        if (owner_[s] >= 0) planets_[s].pop = cfg_.initialPop;
    }
    // Opening position on every home: COLONY BASE ONLY, pop 2, CB UNIFORM
    // over the planet's NON-ROCK surface cells (barren INCLUDED). LAW CLOSED
    // t42 by raw disasm + census (income-law.md T42): home seed
    // FUN_000238e8 @0x23ca2 calls FUN_00038818 with EBX=0xffff (no slot) ->
    // picker FUN_0003875c (collect checker-legal empty slots, ONE rng %
    // count). Checker FUN_0003830c never zeroes legality for item 5 on a
    // surface non-rock cell (rule B's barren path enters rule C, which
    // SKIPS zeroing for item 5; only rock and orbital placement zero).
    // Census scripts/r1_cell_choice_census.py + r1_cb_rank_final.py: 19/72
    // (26%) turn<=1 home CBs on barren ~ terrain barren rate; zero CB on
    // rock in 2810 corpus CB cells; KS PASS uniform (D=0.085, crit 0.192).
    // t40's barren-exclusion is SUPERSEDED by the rule chain; the t40
    // rank>=2 floor is NOT refuted by data (rank<2 0/72, uniform-expected
    // 2.6, p~0.07) but has NO code counterpart — uniform draw per disasm.
    // Factory/Lab/Shipyard never on a first-save home (t40) — v1 seeding
    // stays RETIRED. The CB cell class feeds the channel words (T40).
    for (int s = 0; s < n; ++s) {
        if (owner_[s] < 0) continue;
        int b = itemId("Colony Base");
        if (b < 0) continue;
        auto& ps = planets_[s];
        ps.items.push_back(b);
        ps.itemCells.push_back(drawCbCell(ps));
    }
    // tPF-8 OPENING-RESEARCH LAW: the vendor starts EVERY race with ZERO
    // known techs. MEASURED: mask byte ds:0x7478e + 0x4b*i (the field the
    // legality predicate 0x46d3c reads via dword[rec+0x47]>>24) is 0x00 for
    // all 66 rows x 8 races in 72/72 boot captures (scripts/
    // tPF8_startmask_census.py; progress words ds:0x764a0 all 0, studied
    // words ds:0x76492 = 0xffff sentinel). The old rows-0/1/2 grant was an
    // uncited pre-t45 default ("banked open" comment) and caused D28 item
    // 21: the roots rendered owned, the frontier sat off-frame, and the
    // start screen showed lines the vendor never paints (edge law 0x48275
    // gates BOTH endpoints on 0x46d3c; docs/re/_wip_tPF8.md P1-P3).
}

int Campaign::itemId(const std::string& name) const {
    for (size_t i = 0; i < items_->size(); ++i)
        if ((*items_)[i].name == name) return static_cast<int>(i);
    return -1;
}

void Campaign::pickHomeStars() {
    // HOME-STAR DRAW LAW t295 (OQ-016 residue 2 CLOSED; docs/re/income-law.md
    // S-T295, disasm FUN_00022ce4): per race r = 0..races-1 IN RACE ORDER,
    // loop { ONE rng draw; k = draw % T } until star k is unclaimed
    // (byte[entry+0x14]==0 gate 0x22ee0), then store row_r+0xd = entry(k)
    // (0x22edd) and mark entry+0x14 := 0x80|(1<<r). UNIFORM rejection
    // sampling over ALL T stars -> distinct by construction; NO spread
    // geometry (the deterministic max-min BFS this replaces was a
    // documented MISMATCH, never measured). Census scripts/r295_home_draw.py:
    // exact-equal marker 30/30 at turn<=2, distinct 36/36 lineages, index
    // chi2=31.0 (df=49, crit 74.9) NOT rejecting uniformity.
    // Draw stream: ONE dedicated LCG (homeLcg_, same FUN_0x7824f form) per
    // attempt. The vendor's setup draws ride its world-generation stream and
    // 0x22ce4 runs BEFORE 0x238e8 in the setup chain 0x2142e/0x21438 (homes
    // first), but the exact interleave/seed-injection is UNMEASURED, so the
    // rewrite keeps an isolated stream (t195 visLcg_ precedent: it provably
    // cannot perturb the terrain worldLcg_ or campaign rng_ sequences). The
    // closed law is the DISTRIBUTION (uniform, race-ordered, distinct), not
    // the stream position.
    const int n = static_cast<int>(galaxy_.stars.size());
    const int owners = cfg_.aiCount + 1;
    std::vector<char> taken(n, 0);
    std::vector<int> assigned;
    assigned.reserve(owners);
    for (int o = 0; o < owners; ++o) {
        int k;
        do {
            k = homeNext() % n;    // draw % T @0x22ec7 (idiv remainder)
        } while (taken[k]);        // rejection gate @0x22ee0 (owner byte != 0)
        taken[k] = 1;
        owner_[k] = o;             // entry+0x14 |= (1<<r) analog
        assigned.push_back(k);
    }
    homeStar_ = assigned;  // fixed at setup; Captured tests these ids (§1)
    pickHomeOrbits();      // tSYSSCR-16: home ORBIT draw right after the stars
}

void Campaign::pickHomeOrbits() {
    // HOME-ORBIT LAW tSYSSCR-16 (0x239af, docs/re/income-law.md S-TSYSSCR16):
    // in the vendor per-star-record loop, a star that IS some race's home
    // (join `cmp ecx,[eax+0xd]` 0x23970) draws k = rng % nplanets (call
    // 0x239af, idiv esi=n drawn at 0x23da4; the draw is GATED — `test
    // ecx,ecx / jl 0x239c9` — non-home stars consume NO draw). The k-th
    // planet record of the home star is the home world: the consumer
    // 0x23aaa..0x23af1 compares k against the sub-loop orbit index and gives
    // the MATCHING record the spec home size/row tables (0x88f90/0x88fe4
    // indexed by specnum — the tPL-D1 tables, 85/85 measured; this site is
    // their consumer). So the home world is NAMED "X <roman(k+1)>", uniform
    // over the star's planets (measured chi2 1.7 < 13.28, n=29,
    // scripts/tSYSSCR13_homeorbit.py) — NOT always "X I" (the old port
    // default, planets[0]).
    // Stream: ONE homeNext() draw per owner on the isolated homeLcg_ stream,
    // drawn AFTER the pickHomeStars rejections (same t295 precedent: the
    // vendor's interleave across the setup chain is UNMEASURED, so the ported
    // law is the DRAW LAW — one draw per home star, modulus = that star's
    // planet count, uniform remainder — not the stream position). The vendor
    // draws in star-record order; on an isolated stream owner order yields the
    // identical distribution (named non-port: stream position only).
    homeOrbit_.assign(homeStar_.size(), 0);
    for (size_t o = 0; o < homeStar_.size(); ++o) {
        const int s = homeStar_[o];
        if (s < 0 || s >= static_cast<int>(galaxy_.stars.size())) continue;
        const int n = static_cast<int>(galaxy_.stars[size_t(s)].planets.size());
        if (n <= 0) continue;  // vacuous (mapgen always >= 1)
        homeOrbit_[o] = homeNext() % n;  // k = rng % nplanets @0x239af/0x23c0
    }
}

// ---------------------------------------------------------------------------
// OQ-026 PER-EMPIRE VISIBILITY LAYER.
// Law source: docs/re/ships.md S23 — L5 (t191: lane rec+0x20 is a per-empire
// bitmask, OR-only, no lane-pool-scoped clear), L6 (t192: FUN_00046354 share
// shape + N law + caller sites), L7 (t193: mid-game multi-bit witnesses),
// L9 (t194: the CONSUMER — cosmos list builder FUN_00028fc0 lane filter
// rec+0x20 & DAT_00089324; viewer setter FUN_00021a84; star-click
// FUN_00028e70 gates on obj +0x17/+0x16).
// The layer is a DISPLAY/INTERACTION surface exactly as measured: no sim rule
// consults it (there is no cited law that fog gates the AI's moves).
// ---------------------------------------------------------------------------

int Campaign::visNext() {
    // Same FUN_0007824f form as worldNext() (income-law.md S10 t29b) on its
    // OWN state: state = state*0x41C64E6D + 0x3039, value = (state>>16)&0x7fff.
    visLcg_ = visLcg_ * 0x41C64E6Du + 0x3039u;
    return static_cast<int>((visLcg_ >> 16) & 0x7fff);
}

bool Campaign::contactSeen(int a, int b) const {
    // Rewrite-side trigger condition for the receive leg (documented default:
    // the original's per-race event loop 0x55f1b..0x55f2e has no rewrite
    // counterpart). Two empires are "in contact" when a starlane joins a star
    // each of them holds.
    for (const Lane& l : galaxy_.lanes)
        if ((owner_[l.a] == a && owner_[l.b] == b) ||
            (owner_[l.a] == b && owner_[l.b] == a))
            return true;
    return false;
}

void Campaign::seedVisibility() {
    const int nl = static_cast<int>(galaxy_.lanes.size());
    for (int o = 0; o < Nowner_; ++o) {
        const int bit = viewerMaskFor(o);
        // Own claimed stars: interaction is impossible without them (the
        // click handler would refuse to select the player's own system).
        for (size_t s = 0; s < galaxy_.stars.size(); ++s)
            if (owner_[s] == o) { starLaneVis_[s] |= bit; starSelVis_[s] |= bit; }
        // Lanes of the empire's own claim (t192 new-game law: race r's list ==
        // EXACTLY {mask == 1<<r}; t193 re-read: the list is the race's OWN
        // claimed lanes).
        for (int i = 0; i < nl; ++i)
            if (owner_[galaxy_.lanes[i].a] == o || owner_[galaxy_.lanes[i].b] == o)
                laneVis_[i] |= bit;
    }
    // SPECIES ABILITIES wired into the same mask surface the UI filter reads.
    // [documented model: the vendor's internal consumer of the two ability
    // flags is unmapped; help.txt is the effect law.]
    for (int o = 0; o < Nowner_; ++o) {
        const int bit = viewerMaskFor(o);
        if (ability_[o] == SpeciesAbility::KnowStarLanes)   // L2295 "see all star lanes"
            for (int i = 0; i < nl; ++i) laneVis_[i] |= bit;
        if (ability_[o] == SpeciesAbility::KnowHomeWorlds)  // L1783 "see all alien home stars"
            for (int e = 0; e < Nowner_; ++e)
                if (e != o && homeStar_[e] >= 0) {
                    starLaneVis_[homeStar_[e]] |= bit;
                    starSelVis_[homeStar_[e]] |= bit;
                }
    }
}

int Campaign::shareLaneVision(int a, int b, bool bidirectional, bool allied) {
    // FUN_00046354 shape (S23 L6): __regparm3 EAX=diplo row of party-1,
    // EDX=party-2 index, EBX=mode. RNG modulus 6 iff relation state == 3
    // (ALLIANCE) else 3; N = rand%mod + 1 grants per call, counters per-call.
    const int mod = allied ? 6 : 3;
    const int N = visNext() % mod + 1;
    const int maskA = viewerMaskFor(a), maskB = viewerMaskFor(b);
    const int nl = static_cast<int>(galaxy_.lanes.size());
    int n = 0;
    // Receive leg (EBX != 0 shape 0x46402): party-1 takes lanes party-2 sees.
    for (int i = 0; i < nl && n < N; ++i)
        if ((laneVis_[i] & maskB) && !(laneVis_[i] & maskA)) { laneVis_[i] |= maskA; ++n; }
    if (bidirectional) {
        // Mirrored lend leg (0x46408/0x4641c -> OR rec+0x20, DL): party-2 takes
        // lanes party-1 sees, on its OWN per-call counter.
        int m = 0;
        for (int i = 0; i < nl && m < N; ++i)
            if ((laneVis_[i] & maskA) && !(laneVis_[i] & maskB)) { laneVis_[i] |= maskB; ++m; }
        n += m;
    }
    return n;
}

void Campaign::shareStarVision(int a, int b, bool bidirectional, bool allied) {
    // FUN_00046524 (S23 L6 "star twin ... same shape", modulus 4 if state==3
    // else 2). Each twin byte is shared with its own draw [inferred].
    const int mod = allied ? 4 : 2;
    const int maskA = viewerMaskFor(a), maskB = viewerMaskFor(b);
    const int ns = static_cast<int>(galaxy_.stars.size());
    for (int which = 0; which < 2; ++which) {
        std::vector<char>& v = which ? starSelVis_ : starLaneVis_;
        const int N = visNext() % mod + 1;
        int n = 0;
        for (int i = 0; i < ns && n < N; ++i)
            if ((v[i] & maskB) && !(v[i] & maskA)) { v[i] |= maskA; ++n; }
        if (bidirectional) {
            int m = 0;
            for (int i = 0; i < ns && m < N; ++i)
                if ((v[i] & maskA) && !(v[i] & maskB)) { v[i] |= maskB; ++m; }
        }
    }
}

bool Campaign::laneVisibleTo(int lane, int viewer) const {
    if (lane < 0 || lane >= static_cast<int>(laneVis_.size())) return false;
    return (laneVis_[lane] & viewerMaskFor(viewer)) != 0;   // filter 0x2914e
}
bool Campaign::starSelectableBy(int star, int viewer) const {
    if (star < 0 || star >= static_cast<int>(starSelVis_.size())) return false;
    return (starSelVis_[star] & viewerMaskFor(viewer)) != 0; // FUN_00028e70 select
}
bool Campaign::starLaneFollowableBy(int star, int viewer) const {
    if (star < 0 || star >= static_cast<int>(starLaneVis_.size())) return false;
    return (starLaneVis_[star] & viewerMaskFor(viewer)) != 0; // FUN_00028e70 follow
}
int Campaign::visibleLaneCountFor(int viewer) const {
    int n = 0;
    for (size_t i = 0; i < laneVis_.size(); ++i)
        if (laneVisibleTo(static_cast<int>(i), viewer)) ++n;
    return n;
}
std::vector<int> Campaign::cosmosLanesFor(int viewer) const {
    // Builder lane loop: bound word[0x177d3] = nlanes, index order, kind=1
    // entry ONLY when the mask admits it (S23 L9).
    std::vector<int> out;
    for (size_t i = 0; i < laneVis_.size(); ++i)
        if (laneVisibleTo(static_cast<int>(i), viewer)) out.push_back(static_cast<int>(i));
    return out;
}
std::vector<int> Campaign::cosmosStarsFor(int viewer) const {
    // HONEST NEGATIVE (S23 L9): the builder's kind-0 star entries are added
    // UNCONDITIONALLY — the star masks are not consumed there. Every star is
    // always drawn; visibility gates CLICKS, not star drawing.
    (void)viewer;
    std::vector<int> out(galaxy_.stars.size());
    for (size_t i = 0; i < out.size(); ++i) out[i] = static_cast<int>(i);
    return out;
}

int Campaign::popCapFor(int star) const {
    // +0x4a public accessor — now the MEASURED seed law (S10 t29), not the
    // old cfg_.popCap default. cfg_.popCap remains only as a legacy field.
    return storedCapFor(star);
}

Campaign::ChannelAcc Campaign::channelAccFor(int star) const {
    // BATTERY LAW accumulator (scripts/r1_income_channels.py 173/173/173,
    // income-law.md T35): per ACTIVE filled slot add the item's channel
    // field, plus +1 class-cell bonus ONLY when that field is non-zero
    // (the +1 nests inside the field test in FUN_00038ba4 — RES proof:
    // 49 cls-4-on-res-0 slots == 49 records == 49 pre-fix failures).
    // Cell lookup from T36b PLACEMENT + T38 ROCK-SKIP [verified]: items
    // are prefix-packed over NON-ROCK surface cells in slot order
    // (surface contiguous 17980/18620; every one of the 640 holed
    // records has rock cells explaining its holes OR 1-2 item preset
    // rows; zero |8 item bytes ever in 3192 active slots), orbital
    // prefix-packed 18620/18620, items on barren at exactly terrain rate
    // (263/892 = 29.5% vs 31.6%) — so the k-th surface item occupies the
    // k-th cell WITHOUT bit 3, and orbital items read ring cells
    // (always class 1 => never bonus-eligible: e.g. Shipyard ind=1 gets
    // no IND bonus on the ring).
    ChannelAcc a;
    const auto& ps = planets_[star];
    int si = 0, oi = 0;
    // T40: when the planet carries EXPLICIT cell assignments (home CB drawn
    // to a random buildable cell; buildPhase assigns the lowest free cell on
    // completion), the class comes from that cell. The positional walk below
    // remains only as a fallback for items added without assignment.
    const bool explicitCells = ps.itemCells.size() == ps.items.size();
    const int idHyper = itemId("Hyperpower Plant");       // IND doubler (12)
    const int idPros = itemId("Fertilization Plant");     // PROS doubler (13)
    const int idNet = itemId("Internet");                 // RES doubler (14)
    for (size_t ix = 0; ix < ps.items.size(); ++ix) {
        const int it = ps.items[ix];
        const PlanetItem& pi = (*items_)[it];
        int cls = 1;
        if (explicitCells && ps.itemCells[ix] >= 0 &&
            ps.itemCells[ix] < static_cast<int>(ps.cellClasses.size())) {
            cls = ps.cellClasses[ps.itemCells[ix]];
        } else if (itemIsSurface(it)) {
            // advance si past rocky cells (builds skip them, T38)
            while (si < ps.surfaceCells && (ps.cellClasses[si] & 8)) ++si;
            if (si < ps.surfaceCells) cls = ps.cellClasses[si];
            ++si;
        } else if (it < kPlanitemSurfaceCount + kPlanitemOrbitalCount) {
            if (oi < 10) cls = ps.cellClasses[ps.surfaceCells + oi];
            ++oi;
        } else {
            // specials exempt from the XOR law; occupy the non-rock
            // surface stream [placement of specials unmeasured — they add
            // 0 to every channel, so this only shifts later items' bonus]
            while (si < ps.surfaceCells && (ps.cellClasses[si] & 8)) ++si;
            ++si;
        }
        if (pi.ind) a.ind += pi.ind + (cls == 2 ? 1 : 0);
        if (pi.pros) a.pros += pi.pros + (cls == 3 ? 1 : 0);
        if (pi.res) a.res += pi.res + (cls == 4 ? 1 : 0);
        if (it == idHyper) a.dblI = true;
        if (it == idPros) a.dblP = true;
        if (it == idNet) a.dblR = true;
    }
    return a;
}

int Campaign::worldNext() {
    // banked LCG FUN_0007824f: state = state*0x41C64E6D + 0x3039;
    // value = (state >> 16) & 0x7fff (income-law.md S10 t29b).
    worldLcg_ = worldLcg_ * 0x41C64E6Du + 0x3039u;
    return static_cast<int>((worldLcg_ >> 16) & 0x7fffu);
}

int Campaign::homeNext() {
    // t295: same FUN_0007824f form on the isolated homeLcg_ stream.
    homeLcg_ = homeLcg_ * 0x41C64E6Du + 0x3039u;
    return static_cast<int>((homeLcg_ >> 16) & 0x7fffu);
}

int Campaign::colonNext() {
    // tSYSSCR-18: same FUN_0007824f form on the isolated colonLcg_ stream.
    colonLcg_ = colonLcg_ * 0x41C64E6Du + 0x3039u;
    return static_cast<int>((colonLcg_ >> 16) & 0x7fffu);
}

// tSYS2-PLANET-ART: same FUN_0007824f form (state = state*0x41C64E6D + 0x3039,
// value = (state>>16)&0x7fff) on its OWN stream, so the art-selector draw cannot
// perturb worldLcg_/colonLcg_/rng_ (gate 3l byte-identity law holds by
// construction; t295/tSYSSCR-18 precedent).
int Campaign::orbitArtNext() {
    orbitArtLcg_ = orbitArtLcg_ * 0x41C64E6Du + 0x3039u;
    return static_cast<int>((orbitArtLcg_ >> 16) & 0x7fffu);
}

// tQ11-SHIPARM-PORT (docs/re/_wip_tQ11SHIPARMPORT.md W2/W5): the arrival
// placement tail FUN_00021f58 0x21f77..0x2202f seeds the record's +0x9e
// triple when the ship leaves a lane (state 5 -> 4):
//   Y += [0x242aee] = -200.0 exactly (0x21fdd fld / 0x21fe1 fadd / 0x21fe7
//       fstp, the constant read back EXACT -200.0 from the save's runtime
//       code bytes — scripts/tQ11SHIPARMPORT_jittersign.py);
//   Z += LCG()%200 (0x21feb call 0x7824f, 0x21ff7 `sar edx,0x1f` fills 0 for
//       the NON-NEGATIVE draw (state>>16)&0x7fff, 0x21ffa idiv ebx=0xc8 ->
//       remainder in [0,199]; the dividend sign makes it NON-NEGATIVE — the
//       jitter is ONE-QUADRANT [0,200), not +-(200,200));
//   X += LCG()%200 (second identical leg 0x2200c..0x2201c);
//   0x2202a call 0x49aa8 = the S68 QUANTIZING STORE (q = ties-away-from-zero
//   snap to 32, ships.md S68 banked tie semantics — the same shape as
//   shipsim.cpp snapGrid, duplicated here as a file-local copy of the law),
//   then 0x2202f BYTE[+0x58] := 4.
// Through the quantizer the band is x,z in {0,32,...,192} and y EXACTLY -192.
// The endpoint triple's FRAME is UNMEASURED (residue W4(a)), so the port
// seeds at the STAR ORIGIN (W3: the field frame's origin IS the viewed star;
// the affine applies no target subtract to the kind-2 arm). The LCG stream
// is the port's OWN isolated shipPosLcg_ (salt named non-port, colonLcg_
// precedent): the DRAW SHAPE (%200 twice) is the ported law, not the stream
// position.
float shipPosQuantize(float v) {
    // S68 tie semantics: q = trunc(round(v + 16*sign(v))/32)*32 — ties go
    // AWAY FROM ZERO, identical to shipsim.cpp snapGrid (std::round(a/g)*g).
    return std::round(v / 32.0f) * 32.0f;
}

int Campaign::shipPosNext() {
    shipPosLcg_ = shipPosLcg_ * 0x41C64E6Du + 0x3039u;
    return static_cast<int>((shipPosLcg_ >> 16) & 0x7fffu);
}

// tP10-SHIPORDER-G orbit-slot seed (docs/re/_wip_tP10SHIPORDERG.md F1-F5).
// MEASURED LAW (census 420/420 + 309/309 kind-3 save rows, scripts/
// tP10SHIPORDERG_census.py / _orbit.py / _wide.py): every ORBITING ship's
// record triple rec+0x9e/+0xa2/+0xa6 is y == 0 EXACT, x/z 32-aligned, at a
// RADIUS FROM THE STAR equal to its parent planet's field radius (residual
// <= 10.5 units = the 32-grid quantiser), at a per-SHIP azimuth (F5: deltas
// vs the parent planet's azimuth span the full circle, so NOT a shared slot
// and NOT a fixed offset). The triple is STABLE across turns (0/128 keys
// drift) — a creation-time stamp. Leave-orbit 0x22127 writes kind + parent
// ONLY (re-verified in runtime code bytes this iteration), so the triple a
// just-launched ship shows IS this stamp; the stamping write site itself is
// TRIGGER: UNKNOWN (D46), hence the invariant is what is ported, not a call
// site. The azimuth draw is the port's OWN isolated stream (orbitPosLcg_,
// salt a named non-port per the colonLcg_ precedent — separate from
// shipPosLcg_ so the arrival-seed stream position, and every existing pin on
// it, is untouched; rng_/worldLcg_ are untouched so gate 3l byte-identity
// holds). Radius/azimuth SOURCE is the parent planet's Planet::fx/fz, the
// tQ11-PLANETPOS measured table, so the orbiter sits ON the planet's orbit
// circle exactly as measured.
void Campaign::seedOrbitSlotPos(ShipInTransit& sh, int star, int planetIndex) {
    const int n = static_cast<int>(galaxy_.stars.size());
    if (star < 0 || star >= n) return;
    const auto& pls = galaxy_.stars[size_t(star)].planets;
    if (planetIndex < 0 || planetIndex >= int(pls.size())) return;
    const auto& pl = pls[size_t(planetIndex)];
    const double r = std::sqrt(pl.fx * pl.fx + pl.fz * pl.fz);
    // One draw per orbit entry over the full circle (F5: per-ship azimuth,
    // full-circle spread). 15-bit LCG draw -> [0, 2pi).
    orbitPosLcg_ = orbitPosLcg_ * 0x41C64E6Du + 0x3039u;
    const double a = double((orbitPosLcg_ >> 16) & 0x7fffu) / 32768.0 * 2.0 *
                     3.14159265358979323846;
    sh.posX = shipPosQuantize(float(r * std::cos(a)));
    sh.posY = 0.0f;  // MEASURED y == 0 on every kind-3 row (F2/F4c)
    sh.posZ = shipPosQuantize(float(r * std::sin(a)));
}

void Campaign::seedShipFieldPos(ShipInTransit& sh, int srcStar, int dstStar) {
    // The 0x21f77 GUARD (cmp ah,[esi+0x58]; cmp 5 — ONLY lane-transit ->
    // in-system seeds): the caller reaches here on the march ARRIVAL leg,
    // the port's state-5 -> state-4 transition. Leave-orbit (0x22127,
    // shipLeaveOrbit) re-points the parent only and must NOT seed.
    // THE ENDPOINT (tP10-SHIPORDER-F F3/F4, docs/re/_wip_tP10SHIPORDERF.md):
    // the vendor seeds at the EXIT-END stub vector [lane+0x08]/[lane+0x14],
    // which measures as unit(srcStar - dstStar) * (25/22*d + 2000) in the
    // system-field frame (F2b: |T| law exact to 0.1 units, parallel to the
    // star delta within 0.5, on bank-t261-t1255 lanes; the pair is the
    // system-view stub pair the lane drawer projects, tSYS2LANES F1). Port
    // axes: the ship triple stores VENDOR axes (posY = the height axis the
    // field affine consumes as Yw, tQ11SHIPARM-PORT W0); the star triple
    // stores (x,y) plane + z height (tP10LANEFRAME F1), so vendor y (height)
    // = star .z and vendor z = star .y. The -200.0 offset (0x21fdd fadd
    // [0x242aee], EXACT) applies to the endpoint's OWN y = the height axis,
    // and NO jitter is added to y (0x21fdd..0x21fe7 mutate [esp+4] once, the
    // two idiv legs add to [esp+8]=Z first at 0x22004 and [esp]=X second at
    // 0x22022 — the DRAW ORDER is z-then-x).
    float mx = 0.f, my = 0.f, mz = 0.f;  // the mouth vector, vendor axes
    const int n = static_cast<int>(galaxy_.stars.size());
    if (srcStar >= 0 && dstStar >= 0 && srcStar != dstStar &&
        srcStar < n && dstStar < n) {
        const auto& a = galaxy_.stars[size_t(srcStar)];
        const auto& b = galaxy_.stars[size_t(dstStar)];
        const double dx = double(a.x) - b.x;
        const double dy = double(a.y) - b.y;  // vendor z (plane)
        const double dz = double(a.z) - b.z;  // vendor y (height)
        const double d = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (d > 1e-9) {
            const double s = (25.0 / 22.0 * d + 2000.0) / d;  // |T|/|d|
            mx = float(dx * s);
            mz = float(dy * s);
            my = float(dz * s);
        }
    }
    // Degenerate (no lane / same star / bad index): the origin + jitter —
    // the pre-F placeholder, kept ONLY for the no-lane case the vendor's
    // exit-end selector never faces (its caller always holds a lane record).
    const float jz = static_cast<float>(shipPosNext() % 200);  // 0x21feb leg
    const float jx = static_cast<float>(shipPosNext() % 200);  // 0x2200c leg
    sh.posX = shipPosQuantize(mx + jx);
    sh.posY = shipPosQuantize(my - 200.0f);  // 0x242aee = -200.0 EXACT
    sh.posZ = shipPosQuantize(mz + jz);
}

// tSYS2-PLANET-ART (D44 item 1; docs/re/_wip_tSYS2PLANETART.md F4/F7/F13): seed
// the per-orbit ART SELECTOR pair for every star. The vendor's system-view
// producer builds a display item for EVERY planet record of the system
// (fn 0x1d4fa..0x1d4f5: KIND 1, parent = the planet record, record =
// 5*WORD[planet+0x16] + WORD[planet+0x14], bounds-checked < 55 at 0x1d4db), and
// the two words are the world-gen terrain draw run PER PLANET RECORD inside the
// star sub-loop (0x23a2a..0x23a97: size = rng%5 @0x23a86, then row = rng%11
// @0x23a97 — income-law.md S10). The HOME record's pair is OVERWRITTEN from the
// per-spec home tables WITHOUT consuming draws (0x23ab4..0x23af1, tPL-D1:
// T1[spec] = size index, T2[spec] = row), which is exactly the pair the
// world-gen loop stores in PlanetState — so the home orbit reads PlanetState and
// every OTHER orbit of that star still gets its own drawn pair (the tSYSSCR-18
// colonTerrain_ table skips home stars entirely, which is why it cannot serve
// as the art source).
// DISPLAY-ONLY: no gameplay state reads orbitArtRecord(); the stream salt is a
// named non-port like colonLcg_'s.
void Campaign::seedOrbitArt() {
    const int n = static_cast<int>(galaxy_.stars.size());
    orbitArt_.assign(n, {});
    for (int s = 0; s < n; ++s) {
        const int np = static_cast<int>(galaxy_.stars[size_t(s)].planets.size());
        auto& v = orbitArt_[size_t(s)];
        v.reserve(np);
        for (int k = 0; k < np; ++k) {
            const int size = orbitArtNext() % 5;   // 0x23a86 per RECORD
            const int row = orbitArtNext() % 11;   // 0x23a97 per RECORD
            v.push_back((row << 8) | (size < 0 ? 0 : (size > 4 ? 4 : size)));
        }
    }
    // The home override (0x23ab4..0x23af1): no draws consumed, and it lands on
    // the OWNER's drawn home orbit (homeOrbit_, law 0x239af), not on orbit 0.
    for (size_t o = 0; o < homeStar_.size(); ++o) {
        const int s = homeStar_[o];
        if (s < 0 || s >= n) continue;
        const int k = homeOrbit_[o];
        auto& v = orbitArt_[size_t(s)];
        if (k < 0 || k >= int(v.size())) continue;
        const int row = planets_[size_t(s)].terrainRow;   // tPL-D1 T2[spec]
        const int sz = sizeClassFor(planets_[size_t(s)].surfaceCells);
        v[size_t(k)] = ((row < 0 ? 0 : row) << 8) | (sz < 0 ? 0 : sz);
    }
}

std::vector<int> speciesRosterDraw(uint32_t seed, int ownerCount,
                                   int playerSpecies) {
    // tSYSSCR-21 ROSTER LAW, vendor fn 0x22ce4 tail 0x22f6c..0x22ff6
    // (docs/re/income-law.md S-TSYSSCR20/21, disasm work/r331_disasm.txt):
    //   0x22f6c bx = race count N; ecx = r = 0
    //   0x22f8d r==0 -> bl = [esp+0x10] = the PLAYER SPECIES, NO DRAW
    //   0x22fba r>=1 -> call rng 0x7824f; idiv 21 -> bl = out % 21
    //   0x22fd8 scan i=0..r-1: bl == row[i].specnum -> collision
    //   0x22ff4 collision -> jmp 0x22fba REDRAW (same owner, r++ pending)
    //   accept -> row r (writer 0x3e6bc: row+0 = r, row+1 = specnum)
    // ROW 0 IS NOT AN EXCLUSION during the scan: the loop writes the player
    // species into row 0 (0x22f8d), but the NEW-GAME CALLER overwrites
    // row+1 = 0 AFTER the loop (0x52ccc `mov BYTE ds:0x12e17, dl` with dl=0,
    // corpus owner0==spec0 28/28) — so AI rows scan against a row 0 the
    // caller later replaces, and spec 0 is ELIGIBLE for AI rows. Corpus
    // arbitration (income-law.md S-TSYSSCR20 item 3): AI rows never hold
    // spec 0 across ~140 draws (p~8e-4 if eligible) while spec 9 appears
    // 5/28 — the observed exclusion is the CALLER's row-0 value at scan
    // time, i.e. the scan-time row 0 held the picked species. The port
    // models the caller-forced reading: scan against playerSpecies (the
    // value the loop itself wrote at 0x22f8d), which reproduces the corpus
    // (AI rows never hold the player's spec) while row 0 keeps the player.
    // Domain stays 0..20 for every draw (modulus NEVER shrinks — L1
    // Fisher-Yates / L3 shuffle-all REFUTED by construction); the idiv-21
    // bias over 0..32767 (32768 % 21 = 8) is FAITHFUL.
    // Isolated stream: state := seed ^ kRosterStreamSalt, FUN_0007824f form
    // (t295 precedent; the vendor stream is clock-seeded and re-seeded at
    // every load, tSYSSCR-20 F4/F5 — parity seed reproduction is a proven
    // negative, so only LAW + DISTRIBUTION port).
    std::vector<int> row(size_t(ownerCount < 0 ? 0 : ownerCount), -1);
    if (row.empty()) return row;
    row[0] = playerSpecies;  // NO DRAW (0x22f8d)
    uint32_t s = seed ^ kRosterStreamSalt;
    for (int r = 1; r < int(row.size()); ++r) {
        for (;;) {
            s = s * 0x41C64E6Du + 0x3039u;
            const int v = int((s >> 16) & 0x7fffu) % 21;  // idiv 21 @0x22fba
            bool collision = false;
            for (int i = 0; i < r; ++i)
                if (row[size_t(i)] == v) { collision = true; break; }
            if (!collision) { row[size_t(r)] = v; break; }
        }
    }
    return row;
}

void Campaign::seedColonisationOrbits() {
    // tSYSSCR-18 PER-ORBIT TERRAIN SEED for the colonisation argmax
    // (docs/re/income-law.md S-TSYSSCR17/18, law docs/re/_wip_tSYSSCR17.md
    // F0/F4/F6/F7). The vendor draws size = rng%5 (0x23a86/95) and row =
    // rng%11 (0x23a97/aa8) PER PLANET RECORD inside the star sub-loop (the
    // sub-loop index esp+0x114 counts against ebx = nplanets, verified in the
    // banked disasm 0x23a2a..0x23a97); the HOME record's size/row are
    // OVERRIDDEN from the spec tables 0x88f90/0x88fe4 at 0x23ab4..0x23af1
    // WITHOUT consuming draws. The port's worldLcg_ terrain loop models ONE
    // PlanetState per star (the colonised record) — the per-record shape is
    // needed ONLY for the colonised-orbit argmax, so it runs on the isolated
    // colonLcg_ stream: the DRAW LAW (size%5, row%11, one class draw per
    // surface cell, rock rng%7 — same 0x37d80 chain as the main terrain loop)
    // is ported; the stream POSITION is a named non-port (t295 precedent).
    // Home stars are SKIPPED (their display record is the drawn homeOrbit_,
    // law 0x239af, tSYSSCR-16 — no argmax runs there).
    const int (&kRows)[11][4] = cfg_.terrain.weights;
    const int (&kSurfaceBySize)[5] = cfg_.terrain.surfaceBySize;
    const int n = static_cast<int>(galaxy_.stars.size());
    colonTerrain_.assign(n, {});
    colonOrbit_.assign(n, 0);
    colonOrbitSet_.assign(n, 0);
    for (int s = 0; s < n; ++s) {
        bool home = false;
        for (int hs : homeStar_)
            if (hs == s) { home = true; break; }
        if (home) continue;  // drawn-orbit star: 0x239af law owns the record
        const int np = static_cast<int>(galaxy_.stars[size_t(s)].planets.size());
        if (np <= 0) continue;
        auto& ter = colonTerrain_[size_t(s)];
        ter.reserve(np);
        for (int k = 0; k < np; ++k) {
            const int size = colonNext() % 5;   // 0x23a86/95 per RECORD
            const int row = colonNext() % 11;   // 0x23a97/aa8 per RECORD
            const int cells = kSurfaceBySize[size < 0 ? 0 : (size > 4 ? 4 : size)];
            auto scaled = [](int w) { return (w * 32768 - w) / 100; };
            const int lim[4] = {scaled(kRows[row][0]), scaled(kRows[row][1]),
                                scaled(kRows[row][2]), scaled(kRows[row][3])};
            const int s1 = lim[0] + lim[1], s2 = s1 + lim[2], s3 = s2 + lim[3];
            OrbitTerrain t;
            std::vector<int> cls(cells, 1);
            for (int c = 0; c < cells; ++c) {
                const int r = colonNext();
                int k = r < s1 ? 2 : (r < s2 ? 3 : (r < s3 ? 4 : 1));
                if (r < lim[0]) k = 0;  // barren overrides class 2 (0x37f24)
                cls[c] = k;
            }
            // Rock event (0x37f4d, income-law T38): rng%7 per record, a hit
            // ORs bit 3 into cls[rng%cells]. The score reads the RAW byte0
            // (`mov cl,[edx]` / `cmp ecx,2` at 0x39b5d/0x39b5f, ZERO-extended),
            // so a rock cell scores +2 whatever its class — including class
            // 1|8 == 9, which the score's `test cl,cl` never even reaches.
            // (Contrast FUN_00038ba4, which uses strict CMP 2/3/4 and so
            // forfeits the channel bonus on a |8 byte — different function,
            // different comparison; income-law T38.)
            if (cells > 0 && colonNext() % 7 == 0)
                cls[size_t(colonNext() % cells)] |= 8;
            for (int c = 0; c < cells; ++c) {
                const int k = cls[c];
                if (k >= 2) ++t.rich;
                else if (k == 1) ++t.temperate;
                else ++t.barren;
            }
            ter.push_back(t);
        }
    }
}

void Campaign::seedColonyBaseColony(int star) {
    // Seed a freshly-claimed planet (COLONISED-PLANET LAW, t41 + t42
    // upgrade, docs/re/income-law.md T41/T42): ownership flip arrives with
    // EXACTLY one ACTIVE Colony Base, pop := 2 (income-law.md S6e); cap ==
    // seed + 2 follows from the closed recalc law (CB MPOP 2), observed
    // exact. Original paths (t42 raw disasm): the EVENT handler
    // FUN_0003aa0a @0x3b0bd..0x3b0d1 runs the ACTIVATOR FUN_00038840 mode 0
    // with the cargo slot record (+0xae); FUN_00041d64..0x41d7b runs pop
    // :=2 + the PICKER FUN_00038818 (uniform among checker-legal empty
    // cells). Cargo-slot chooser upstream of +0xae unrecovered [open]; the
    // rewrite uses the picker draw for arrivals (ranks 4/40 observed are
    // consistent). Cell = drawCbCell: ONE worldLcg_ draw over non-rock
    // cells, same stream as terrain and the home draw (REFUTED-ROUTES RNG
    // discipline).
    PlanetState& ps = planets_[star];
    ps.pop = 2;
    const int b = itemId("Colony Base");
    if (b < 0) return;
    ps.items.push_back(b);
    ps.itemCells.push_back(drawCbCell(ps));
}

int Campaign::drawCbCell(const PlanetState& ps) {
    // Uniform over the planet's picker-legal EMPTY cells for Colony Base =
    // ALL NON-ROCK SURFACE CELLS, BARREN INCLUDED. Disasm law (raw listing
    // of checker FUN_0003830c, income-law.md T42): legality = EDI!=0 &&
    // EBP!=0, EDI starts -1 (legal) and every rule only SETS it. For item
    // 5 (RAM flags word +6 == 0x0001, table dump t42): rule A (0x38446)
    // fires on item flags bit0 -> EDI:=-1; rule B (0x38493) NEVER zeroes
    // (barren branch only adds legality); rule C (0x384db) zeroes for
    // orbital placement (item 5 surface-bound); rule D (0x38519) zeroes on
    // ROCK (only exemption item 38); rule G adjacency is SKIPPED for items
    // 5/35 (0x385f6 CMP DL,5; JZ end). Net: CB legal on every non-rock
    // cell, barren included — census agrees (39/162 first-save CBs barren
    // ~ terrain rate; ZERO CB on rock in 2810 corpus CB cells; KS PASS on
    // turn<=1 homes: D=0.085 vs crit 0.192, z=+0.49, n=72 — scripts
    // r1_cb_rank_final.py). Picker FUN_0003875c: ONE rng % count (uniform).
    // ONE worldNext() draw here; returns -1 iff no non-rock cell (original:
    // picker yields 0xffff, FUN_00038718 no-ops, no CB placed).
    int nb = 0;
    for (int c = 0; c < ps.surfaceCells; ++c)
        if (!(ps.cellClasses[c] & 8)) ++nb;
    if (nb == 0) return -1;
    const int pick = worldNext() % nb;
    int seen = -1;
    for (int c = 0; c < ps.surfaceCells; ++c) {
        if (ps.cellClasses[c] & 8) continue;
        if (++seen == pick) return c;
    }
    return -1;
}

// SURFACE GRID GEOMETRY (runtime tables read byte-for-byte from guest RAM,
// kRows-anchored at (terrain weight rows - 152 / - 76; verified identical
// across 484 saves, row sums == live +0x18 per type). Planet-type index
// 0..4 (== surfaceCells 7/11/23/45/73 1:1): ROW_START[r] is the continuous-x
// origin of row r, row width kRowW[type][r]; cell index within surface =
// cumulative width + (x - start). This is FUN_0003965c (row/col from slot)
// and FUN_000395c4 (slot from row/col) rolled into one table walk.
static const int kRowStart[5][15] = {
    {0, 0, 0, 0, 4, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 4, 3, 4, 5, 6, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 3, 2, 3, 3, 4, 5, 7, 0, 0, 0, 0, 0, 0},
    {0, 2, 1, 1, 2, 2, 3, 4, 5, 7, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 1, 1, 2, 3, 4, 5, 7, 0, 0, 0, 0},
};
static const int kRowW[5][15] = {
    {0, 0, 0, 0, 2, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 3, 3, 3, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 4, 4, 5, 4, 4, 1, 0, 0, 0, 0, 0, 0},
    {0, 2, 5, 6, 6, 7, 6, 6, 5, 2, 0, 0, 0, 0, 0},
    {3, 6, 7, 8, 8, 9, 8, 8, 7, 6, 3, 0, 0, 0, 0},
};

int Campaign::sizeClassFor(int surfaceCells) {
    for (int t = 0; t < 5; ++t) {
        int sum = 0;
        for (int r = 0; r < 15; ++r) sum += kRowW[t][r];
        if (sum == surfaceCells) return t;  // 7/11/23/45/73, distinct
    }
    return -1;
}

bool Campaign::cellActiveNeighbour(const std::vector<char>& active,
                                   int sizeClass, int surfaceCells, int cell) {
    if (sizeClass < 0 || cell < 0 || cell >= surfaceCells) return false;
    const int* ws = kRowW[sizeClass];
    const int* w0 = kRowStart[sizeClass];
    int cum = 0, row = -1, col = 0;
    for (int r = 0; r < 15; ++r) {
        if (!ws[r]) continue;
        if (cell < cum + ws[r]) {
            row = r;
            col = w0[r] + (cell - cum);
            break;
        }
        cum += ws[r];
    }
    if (row < 0) return false;
    for (int d = 0; d < 4; ++d) {
        const int nr = row + (d < 2 ? (d ? 1 : -1) : 0);
        const int nx = col + (d < 2 ? 0 : (d == 2 ? -1 : 1));
        if (nr < 0 || nr >= 15 || !ws[nr]) continue;
        if (nx < w0[nr] || nx >= w0[nr] + ws[nr]) continue;
        // rowStart is NOT an independent table: a neighbour cell exists only
        // when within the neighbour row's span; its surface index:
        int nsum = 0;
        for (int r = 0; r < nr; ++r) nsum += ws[r];
        const int ncell = nsum + nx - w0[nr];
        if (ncell >= 0 && ncell < surfaceCells && active[ncell]) return true;
    }
    return false;
}

int Campaign::drawItemCell(const PlanetState& ps) {
    // t43 BUILT-ITEM cell law (income-law.md S13): ONE worldNext() draw over
    // the EMPTY, NON-ROCK, rule-G-legal (active-neighbour) surface cells.
    // Picker FUN_0003875c collects checker-legal empties then ONE rng%count
    // — and the picker IGNORES the caller's slot register (59-instr listing:
    // item stashed @0x38769, no re-read of pushed EBX), so all 16 build
    // sites passing EBX=0 are picker draws too (refutes T40(6)
    // prefix-from-0 for the second time). Rule G adjacency from the same
    // checker @0x385b7 (CB exempt 0x385f9). Census r1_built_cell_law.py:
    // 213 worlds, 0/362 active Factories w/o active neighbour, 0
    // transitional anomalies. -1 = no legal empty cell.
    std::vector<char> active(ps.surfaceCells, 0);
    std::vector<char> used(ps.surfaceCells, 0);
    const int szc = sizeClassFor(ps.surfaceCells);
    for (size_t k = 0; k < ps.items.size() && k < ps.itemCells.size(); ++k) {
        const int c = ps.itemCells[k];
        if (c >= 0 && c < ps.surfaceCells) {
            used[c] = 1;
            if (itemIsSurface(ps.items[k])) active[c] = 1;
        }
    }
    // t203 RULE-D EXEMPTION (checker FUN_0003830c 0x38533..0x38552 verbatim:
    // legal iff (slot byte0 & 8) == (itemIdx == 0x26), rule-D block UNbounded
    // by the itemIdx<=30 XOR guard at 0x384e0): rock cells are legal EXACTLY
    // for item 38 Xeno Archeological Dig — dig requires rock, every other
    // item requires non-rock. Rule G adjacency applies to the dig too (the
    // exemptions at 0x385f6/0x385ff are items 5 and 35 only). The
    // completion-tail free-tech grant (FUN_00046e84 @0x39173) reads that rock
    // bit, so the dig draw must reach rock cells or the grant channel is dead.
    const bool digDraw = (ps.pendingItem == 38);
    // tSYSSCR-13 TERRAFORM DRAW (checker 0x38554, cited in planetview.cpp:
    // item 36 is legal ONLY on an EMPTY BARREN SURFACE cell). The picker's
    // legality set follows the checker: for item 36 the legal empties are
    // class-0 cells (barren; bit 8 clear by definition) with rule-G
    // adjacency (the 0x385f6/0x385ff exemptions are items 5/35 only).
    const bool tfDraw = (ps.pendingItem == 36);
    std::vector<int> legal;
    for (int c = 0; c < ps.surfaceCells; ++c) {
        if (used[c]) continue;
        if (tfDraw) {
            if (ps.cellClasses[c] != 0) continue;  // barren-only (0x38554)
        } else if (digDraw ? !(ps.cellClasses[c] & 8) : (ps.cellClasses[c] & 8))
            continue;
        if (szc >= 0 && !cellActiveNeighbour(active, szc, ps.surfaceCells, c))
            continue;
        legal.push_back(c);
    }
    if (legal.empty()) return -1;
    return legal[worldNext() % legal.size()];
}

int Campaign::freeTechGrantFor(int owner, int digStar) {
    // FREE-TECH GRANT LAW, FUN_00046e84 verbatim 0x46e84..0x46f9d (t203,
    // docs/re/_wip_t203.md S1/S3). Candidate loop 0x46ec7..0x46f1a over rows
    // 0..word[base] (the 66-row live count, OQ-013) skipping (a) the owner's
    // research TARGET row (0x46ee6 [base+race*2+0x1d4e] == DAT_00076492, t91
    // field identity) and (b) rows already owned ([row+0x47]>>0x18 &
    // (1<<race) @0x46eff..0x46f0e). NO prereq legality call exists in the
    // function (calls are 0x46ec2 assert, 0x46f23 rng, 0x46f8c event) —
    // CORRECTS aicode.md §3b "legality = FUN_00046d3c" for this grant path:
    // a granted tech can land DEEP in the tree, prereqs unmet. Empty-guard
    // 0x46f1c precedes the rng draw (no draw when count==0). Uniform pick
    // rng % count @0x46f23..0x46f34 (rng 0x7824f = 15-bit LCG, always >= 0,
    // idiv at 0x46f2b never negative). Mark 0x46f4f..0x46f64: owned bits
    // +0x4a/+0x4b |= 1<<race (rewrite ownedTech bool). The TARGET SLOT IS
    // NEVER TOUCHED: the sole +0x1d4e reference is the candidate-loop read.
    // RNG stream: campaign rng_ (mid-turn consumer; worldLcg_ is reserved to
    // the worldgen law set per REFUTED-ROUTES RNG discipline; the original's
    // single-stream draw ORDER inside the completion tail is unrecoverable
    // [documented default]).
    std::vector<int> cand;
    for (int r : tree_->mainIndices()) {
        if (ownedTech[owner][r]) continue;
        if (queuedTech[owner] == r) continue;  // 0x46ee6 target exclusion
        cand.push_back(r);
    }
    if (cand.empty()) return -1;  // 0x46f1c
    const int pick = cand[static_cast<size_t>(rng_() % cand.size())];  // 0x46f23
    ownedTech[owner][pick] = true;  // 0x46f4f..0x46f64 (+0x4a AND +0x4b)
    seenTech[owner][pick] = true;   // tSYSSCR-12 S6: the grant sets BOTH
                            // bytes (0x46f55/0x46f5d read-modify-write pair)
    if (owner == kPlayer) {  // 0x46f77 cmp eax,ds:0x7458e — PLAYER ONLY
        // tRES2-1 (was: "vendor event text unrecovered" — REFUTED). The grant
        // posts RING TOPIC 0x16 at 0x46f8e (eax=0x7a35c, ebx=picked row,
        // ecx=the dig planet record the caller stashed at 0x39162). Text VERBATIM
        // help.txt event22 (extracted/ascend00/help.txt 2533..2551):
        //   "%s Science Report: Excavation and analysis of ruins on %s has led
        //    to the discovery of %s!"  buttons Go^to^Research (msg 1) + OK (0).
        // t631-POPUPTEXT: arg1 IS THE RACE NAME — topic-22 handler 0x2ac80
        // pushes (race-name 0x74590+20*specnum, planet name arg3+0x24, tech
        // name 0x74746+75*row) in help.txt order (0x2ac82..0x2acae chain,
        // docs/re/_wip_t631POPUPTEXT.md F2). star = the dig's star so the
        // modal names the planet; the pump arms the RESEARCH screen for
        // topic 22 (0x55d12 je leg -> 0x55bae edi=0x14), NOT the planet view.
        std::string pname;
        if (digStar >= 0 && digStar < int(galaxy_.stars.size())) {
            const auto& srec = galaxy_.stars[size_t(digStar)];
            const int oi = colonisedOrbit(digStar);
            pname = oi < int(srec.planets.size()) ? srec.planets[size_t(oi)].name
                                                  : srec.name;
        }
        events_.push_back({turn_,
            std::string(playerRaceName()) +
                " Science Report: Excavation and analysis of" +
                " ruins on " + (pname.empty() ? "a world" : pname) +
                " has led to the discovery of " + tree_->all()[pick].name + "!",
            digStar, 22});
    }
    // tRES2-1 FIRST-SHIP-READY CHECK (0x46c96 calls 0x46cac after EVERY
    // completion; the GRANT path 0x46f84 does NOT call it — verified: 0x46e84
    // ..0x46f9d contains one 0x55a60 call at 0x46f8e and no call to 0x46cac).
    return pick;
}

// tRES2-1 FUN_0x46cac (0x46cac..0x46ced) verbatim: a ONCE-EVER latch on the
// state dword at +0x1d6e; if clear and FUN_0x46cf0 says the player owns ALL
// FOUR of restree rows 0..3, post RING TOPIC 0x15 (help.txt event21, ONE
// button "OK", pump arms NO goto) and set the latch to 0xffffffff.
// FUN_0x46cf0 (0x46cf0..0x46d38) tests [rec+0x47], +0x92, +0xdd, +0x128 (each
// `sar 0x18` then bit 1<<race) and returns -1 only when ALL FOUR are set —
// restree stride 0x4b, so rows 0,1,2,3 = Orbital^Structures,
// Interplanetary^Exploration, Tonklin^Diary, Spacetime^Surfing: exactly the
// "generators, engines, and star lane drives" set event21's text names.
void Campaign::maybePostFirstShipNotice(int owner) {
    if (firstShipNoticeDone_) return;  // 0x46cb2 test / 0x46cdf latch
    // 0x46cbc reads BYTE ds:0x7458e (the player race). The CALLER site 0x46c96
    // is already inside the player-only leg (0x46c80 `jne 0x46b99` skips both
    // the event00 post and this call for AI races), so the latch can only
    // ever be set by the player — mirror that by checking BEFORE the latch.
    if (owner != kPlayer) return;
    for (int row : kFirstShipRows)
        if (row >= int(ownedTech[owner].size()) || !ownedTech[owner][row])
            return;  // 0x46d34 return 0 (not all four owned)
    firstShipNoticeDone_ = true;  // 0x46cdf: set ONLY after the notice fires
    // 0x46cda: eax=0x7a35c, edx=0x15, ebx=ecx=0 (no planet payload). Text
    // VERBATIM help.txt event21 (2935..2950), two paragraphs (the vendor's
    // second block is a `newpage` — '@' is the port's paragraph break).
    // t631-POPUPTEXT: the single %s is the RACE NAME — topic-21 handler
    // 0x2b2c0 pushes ONLY 0x74590 + 20*specnum (0x2b2c2..0x2b2e9,
    // docs/re/_wip_t631POPUPTEXT.md F2).
    events_.push_back({turn_,
        std::string(playerRaceName()) + " Scientist Report: We now have all technology" +
            " needed to build our first ship to explore other stars. This" +
            " includes generators, engines, and star lane drives.@@Generators" +
            " provide power for all components on a ship, engines provide" +
            " movement within star systems, and star drives provide movement" +
            " through star lanes.@@With continued research we'll be able to" +
            " improve these.@@Ships can be built by clicking on an empty" +
            " orbital square on a planet that has a Shipyard.",
        -1, 21});
}

int Campaign::storedIndFor(int star) const {
    // S6 recalc IND channel (income-law.md §6 + T35 gating): IND
    // accumulator + class bonuses + Hyperpower doubling (v + v>>1),
    // compressed trunc((v+1)^0.85); grant 1 at acc 0 (t19).
    const ChannelAcc a = channelAccFor(star);
    return static_cast<int>(colonyChannel(a.ind, a.dblI, /*compress=*/true));
}

int Campaign::storedResFor(int star) const {
    // RES channel: raw accumulator (+ T35 class bonuses) + Internet
    // doubling, never compressed (S6). GOVERNOR BRANCH (S14 t45,
    // FUN_00038ba4): @0x38df6 EAX = [ESP+0x28]>>2 (IND accumulator AFTER
    // the Hyperpower x1.5 block @0x38d6a, BEFORE both pow blocks), then
    // @0x38e10 (DL==0x22 Scientist Takeover) ADDs it to the RES acc. The
    // branch is after the Internet doubler @0x38dbc, so the bonus is NOT
    // itself doubled; RES is never compressed (T34 +0x46 raw), so word =
    // dbl(acc) + bonus. Governor is -1 on 2810/2810 corpus records
    // (r1_governor_census.py) — inert on all measured state, wired for
    // law completeness, pinned by campaign_governor_law_t45.
    const PlanetState& ps = planets_[star];
    const ChannelAcc a = channelAccFor(star);
    const int bonus = ps.governor == 34 ? (a.ind + (a.dblI ? a.ind >> 1 : 0)) >> 2 : 0;
    return static_cast<int>(colonyChannel(a.res, a.dblR, /*compress=*/false)) + bonus;
}

int Campaign::storedProsFor(int star) const {
    // +0x48 DISPLAY-WORD analog (income-law.md T34, 2720 stored samples):
    // max(1, PROS accumulator (class bonuses gated per T35) -
    // pop>>2-floor). The grant floor-1 and the pop deduction are MEASURED
    // (0-clamp scores 40.99% vs 94.82%; gov switch at +0x54 dead — queue
    // id). T37b: this WORD is also the GROWTH-COUNTER INPUT (corpus
    // battery scripts/r1_pros_growth.py VERDICT disp, raw/gated
    // eliminated 3/5) — incomeAndGrow charges it directly, matching
    // FUN_00038f68 @0x39302, and needClassFor (FUN_0003fec4 reads the
    // +0x48 WORD) sees the same value the original's selector saw.
    // GOVERNOR BRANCH (S14 t45, FUN_00038ba4 @0x38df0): DL==0x21 (Endless
    // Party) adds IND acc >>2 to the PROS acc — BEFORE the pow block
    // (@0x38e62), so the word is max(1, round((dbl(pros+bonus)+1)^0.85));
    // the >>2 operand is post-Hyperpower (@0x38d6a). Governor is -1 on
    // 2810/2810 corpus records (r1_governor_census.py) — inert on all measured
    // state, wired for law completeness, pinned by campaign_governor_law_t45.
    // (The old `richPros` join is DELETED t281: SA_Cornucopia's real PROS
    // contribution arrives via the T35 class-cell bonuses in channelAccFor
    // once the body repaints cells — docs/re/_wip_t281.md.)
    const int govBonus = planets_[star].governor == 33 ? rawIndAccFor(star) >> 2 : 0;
    double pros = channelAccFor(star).pros + govBonus;
    pros -= static_cast<int>(planets_[star].pop) >> 2;
    return pros < 1.0 ? 1 : static_cast<int>(pros);
}

int Campaign::storedCapFor(int star) const {
    // +0x4a law = clamp(0..100, capBase + MPOP sum) over ALL active items
    // (income-law.md S10 t33). The t31/t32 "skip Colony Base" default and the
    // +2 residual were BOTH artefacts of a harness bug: the slot-array pointer
    // at planet+0x10 is the heap OBJECT address and the member array starts at
    // object+0x88 (pointer law, r1-savestate.md:188). With the corrected array
    // the disasm-exact model (add MPOP for every fl&1 slot; Colony Base IS
    // included; flags&4 adds nothing since all four rows 17/28/29/30 carry
    // mpop=0) is 72066/72066 exact across 466 saves. Orbital-slot items need
    // no special case in the rewrite: planets_[s].items holds ACTIVE items
    // only, so no orbital row can enter the sum here.
    // (t280: SA_MoreMaxPop feeds THIS equation via capBase (+2 per fire,
    // body 0x4402a) — the old post-clamp capBonus term is deleted.)
    const PlanetState& ps = planets_[star];
    int mpopSum = 0;
    for (int it : ps.items) {
        mpopSum += (*items_)[it].mpop;
    }
    int cap = ps.capBase + mpopSum;
    if (cap < 0) cap = 0;
    if (cap > 100) cap = 100;
    return cap;
}

// ---------------------------------------------------------------------------
// t201 EMERGENCY CHAIN — FUN_0003fc4c verbatim control flow (banked with
// addresses in docs/re/_wip_t201.md S1d/S2; raw listing
// work/t201_fc4c.txt). NOTE the original's distinctive shapes:
//  * chain-B PRECONDITION failures (IND<4, PROS==0, no Shipyard,
//    freeCells<3) EXIT the evaluator entirely (jl/je 0x3feb9 -> ret 0):
//    a planet failing them gets neither the Cloaker chain nor the
//    fallback template. threat>=6 and an ILLEGAL Surface Shield instead
//    SKIP to chain D (je/jge 0x3fde0).
//  * chain C (Mega Shield) is reached ONLY when item 18 is legal AND
//    already PRESENT (0x3fd0e jne 0x3fd30); ratio fires (unsigned
//    DIV @0x3fda1, jbe 0x3fde0 else) -> buy 19 if legal, buy 18 AGAIN
//    (0x3fdbf je 0x3fd15 shared buy block, no absence test).
//  * chain D present-cloaker skips WITHOUT buying (jne 0x3fe5e).
// Returns the FORCED item id (a buy was queued at the original site) or
// -1 == "none forced" (original ret 0 @0x3feb9; sole caller 0x3f4d5 tests
// only eax==-1 @0x3f4da).
// ---------------------------------------------------------------------------
int Campaign::emergencyChainPick(int ind, int pros, int freeCells,
                                 int shields, int owner,
                                 unsigned deltaDays, unsigned period,
                                 const EmergencyGate& g, int rngPct) {
    // A (0x3fc57): bit1 armed -> attempt the Xeno dig buy (the original's
    // 0x38818 does legality internally; failure falls through with the bit
    // STILL armed; success clears bit1 @0x3fc78).
    if (g.digArmed && g.digLegal && g.digAbsent) return 38;
    // B (0x3fc86..0x3fcd5): every precondition failure is a hard exit.
    if (ind < 4) return -1;
    if (pros == 0) return -1;
    if (!g.shipyard) return -1;
    if (freeCells < 3) return -1;
    if (shields < 6 && g.shieldLegal) {
        if (!g.shieldPresent) return 18;       // 0x3fd0e fallthrough buy
        // C (0x3fd30): UNSIGNED ratio fire.
        if (deltaDays / period > static_cast<unsigned>(shields))
            return g.megaLegal ? 19 : 18;          // illegal mega -> 18 again
    }
    // D (0x3fde0): odd owner, IND STRICTLY > 20 (cmp 0x14 jle @0x3fdfb —
    // t28's ">=20" corrected), rng%100 < 4 (0x3fe11), legal + ABSENT.
    if ((owner & 1) && ind > 20 && rngPct < 4 &&
        g.cloakLegal && g.cloakAbsent) return 11;
    // E (0x3fe5e): template MEASURED live {12,13,14,15,37}; first legal +
    // absent buys.
    static const int kTemplate[5] = {12, 13, 14, 15, 37};
    for (int i = 0; i < 5; ++i)
        if (g.templateLegal[i] && g.templateAbsent[i]) return kTemplate[i];
    return -1;
}

// Threat counters (recalc FUN_00038ba4 law, docs/re/_wip_t201.md S1e —
// MEASURED 2880/2900 (+0x58; the 20 misses are the evaluator self-init
// 0x3fb3e) and 2900/2900 (+0x59) over 2900 corpus records via
// scripts/r201_threat_law_verify.py). The rewrite stores no INACTIVE
// slots, so ACTIVE-count == items-count by construction.
int Campaign::shieldThreatFor(int star) const {
    int n = 0;
    for (int it : planets_[star].items)
        if ((*items_)[it].flags & 8) ++n;
    return n;
}
int Campaign::orbitalThreatFor(int star) const {
    int n = 0;
    for (int it : planets_[star].items)
        if ((*items_)[it].flags & 4) ++n;
    return n;
}

// tADJ-AI-BUILD (docs/re/_wip_tADJAI.md W1): BFS hop distance from the
// owner's home star to `star` over Galaxy::lanes — the port analog of the
// vendor lane matrix BYTE[ds:0x45beb + home*100 + star], MEASURED to be
// exactly the BFS hop grid over the lane pool (5000/5000 cells across two
// banked saves, scripts/tADJAI_lanetable.py; self=0, lane pair=1,
// unreachable 0xFF). -1 = unreachable (vendor 0xFF fails the v<3 test ->
// adj 0 either way).
int Campaign::laneHopsFromHome(int owner, int star) const {
    const int n = static_cast<int>(galaxy_.stars.size());
    const int home = homeStarFor(owner);
    if (home < 0 || home >= n || star < 0 || star >= n) return -1;
    if (home == star) return 0;
    std::vector<int> dist(n, -1);
    std::vector<int> frontier;
    frontier.push_back(home);
    dist[home] = 0;
    for (size_t fi = 0; fi < frontier.size(); ++fi) {
        const int cur = frontier[fi];
        for (int nb : galaxy_.neighbours(cur))
            if (nb >= 0 && nb < n && dist[nb] < 0) {
                dist[nb] = dist[cur] + 1;
                frontier.push_back(nb);
            }
    }
    return dist[star];
}

// tADJ-AI-BUILD: FUN_0003f758 ORBITAL ARMS 0x3f88e..0x3fc40 (full read
// W0, corrections W2 — docs/re/_wip_tADJAI.md). Returns the item id the
// vendor queues via 0x38818, or -1 (0x3fc40, selector continues).
// NAMED DIVERGENCES (ai-dossier S12 standing): branches a/b (items 25
// Orbital Cloaker / 24 Orbital Docks, per-turn rng%100 draws) and branch
// 2 (AI ship-item 0x17 placement via 0x40de0/0x40358/0x39760) are NOT
// ported — none gates launches, and a/b's unconditional rng draws would
// shift every downstream stream draw.
int Campaign::aiOrbitalBuildPick(int owner, int star) {
    // Corpus-CONSTANT arm thresholds (row+0x1aa / row+0x1ac, 5444/5444
    // rows across 62 lineages — tSYSSCR-23 W4; no per-race field).
    constexpr int kOrbitalShieldThreshold = 18;  // arm A, 0x3fa58 sar16
    constexpr int kOrbitalWeaponThreshold = 22;  // arm B, 0x3fb60 sar16
    PlanetState& ps = planets_[star];
    // 0x3f9aa PRE-ARM GATE: WORD[+0x1e] EMPTY ORBITAL RING SLOTS >= 2
    // (jl 0x3fc40; income-law.md S6: +0x1e counts EMPTY slots with index
    // >= +0x18 surfaceCells; ring = [surfaceCells, surfaceCells+10)).
    int occupiedRing = 0;
    if (ps.itemCells.size() == ps.items.size()) {
        for (size_t k = 0; k < ps.items.size(); ++k)
            if (ps.itemCells[k] >= ps.surfaceCells) ++occupiedRing;
    } else {
        // Positional fallback (same dual mode as channelAccFor T40): count
        // non-surface items in slot order.
        for (int it : ps.items)
            if (!itemIsSurface(it)) ++occupiedRing;
    }
    if (10 - occupiedRing < 2) return -1;
    // 0x3f9cf..0x3fa28 lane adjustment (same value for BOTH arms).
    const int adj = orbitalLaneAdjustForHops(laneHopsFromHome(owner, star));
    const int techCount = static_cast<int>(tree_->all().size());
    const int indRes = storedIndFor(star) + storedResFor(star);  // 0x3fa3e..48
    for (int arm = 0; arm < 2; ++arm) {
        // Arm lists VERBATIM from payload 0x89360 / ds:0x67b4 (W0/W6):
        // A = {Orbital Shield, Orbital Mega Shield} CAP 2 (0x3fa76 cmp 2 —
        // the third list byte is NEVER read); B = {Orbital Missile Base,
        // Short Range Orbital Whopper, Long Range Orbital Whopper} CAP 3.
        static const char* const kArmA[2] = {"Orbital Shield",
                                             "Orbital Mega Shield"};
        static const char* const kArmB[3] = {"Orbital Missile Base",
                                             "Short Range Orbital Whopper",
                                             "Long Range Orbital Whopper"};
        // FIRE TEST 0x3fa36..68: BYTE[+0x59]/[+0x58] store-1-if-zero is a
        // divide guard -> q = (IND+RES)/max(1,threat); q <= T-adj -> next
        // arm (0x3fa68 jle / arm-B twin). +0x59 = shieldThreatFor (flags
        // bit 0x8), +0x58 = orbitalThreatFor (flags bit 0x4).
        const int threat = arm == 0 ? shieldThreatFor(star)
                                    : orbitalThreatFor(star);
        const int thresh = (arm == 0 ? kOrbitalShieldThreshold
                                     : kOrbitalWeaponThreshold) - adj;
        if (indRes / std::max(1, threat) <= thresh) continue;
        // FILTER 0x3fa73/0x3fb7b: keep item iff its REQUIRES row is OWNED
        // (planitem[+5] row, owned-bit (1<<race) — tSYSSCR-11 byte-A test
        // == requiresAvailable, economy.h).
        const int cap = arm == 0 ? 2 : 3;
        std::vector<int> kept;
        for (int k = 0; k < cap; ++k) {
            const int id = itemId(arm == 0 ? kArmA[k] : kArmB[k]);
            if (id < 0) continue;
            if (requiresAvailable((*items_)[id].reqByte, techCount,
                                  ownedTech[owner]))
                kept.push_back(id);
        }
        if (kept.empty()) continue;  // 0x3fab6 kept==0 -> next arm
        // QUEUE LEG: first kept item NOT in the slot array (0x3958c item ==
        // 0xffff) queues; if ALL kept are already in slots, rng()%kept
        // queues one ANYWAY (0x3fb03/0x3fc10 — the ONLY rng draws in the
        // arms; 0x38818 tolerates a duplicate order).
        for (int id : kept) {
            bool inSlots = false;
            for (int it : ps.items)
                if (it == id) { inSlots = true; break; }
            if (!inSlots) return id;
        }
        return kept[static_cast<size_t>(rng_() % kept.size())];
    }
    return -1;  // 0x3fc40
}

int Campaign::needClassFor(int star) const {
    // FUN_0003fec4 verbatim (income-law.md S9 t28). EAX field analogues:
    // +0x44 IND, +0x46 RES, +0x48 PROS, +0x42 pop, +0x4a cap, +0x4c USED-POP
    // (item-UPOP sum per t202b — the t28 "pending" label is superseded; the
    // pending term measures 0 on 2900/2900 corpus records).
    const PlanetState& ps = planets_[star];
    const int ind = storedIndFor(star);
    const int res = storedResFor(star);
    const int pros = storedProsFor(star);
    const int capMinusPop = storedCapFor(star) - static_cast<int>(ps.pop);
    // +0x4c analog = usedPopFor (item-UPOP sum + governor Automation
    // bonus, t202b upgrade of the pending-UPOP reading).
    const int popMinusPend = static_cast<int>(ps.pop) - usedPopFor(star);
    if (capMinusPop < 2 && popMinusPend < 2) return 3;  // 0x3fedc
    if (pros < 2) return 2;                              // 0x3fef2
    if (ind < 2) return 1;                               // 0x3ff0f
    if (ind >= 4 && pros >= 2) {
        // 0x3ff49: if 50/PROS > 15 (PROS < 4 impossible here since PROS>=2;
        // PROS==3 -> 16 > 15) AND cap-pop > 3 AND pop-pending != 1 -> 2.
        if (pros > 0 && 50 / pros > 15 && capMinusPop > 3 && popMinusPend != 1)
            return 2;                                    // 0x3ff80
        // 0x3ffba race-mask gate skipped (tail byte == 0 in every capture,
        // S9): item12(Hyperpower) slot -> RES-side += IND>>1; item14
        // (Internet) slot -> IND-side += RES>>1; pick the bigger side.
        int indSide = ind, resSide = res;
        const int h = itemId("Hyperpower Plant"), n = itemId("Internet");
        for (int it : ps.items) {
            if (it == h) resSide += ind >> 1;
            if (it == n) indSide += res >> 1;
        }
        return indSide > resSide ? 1 : 0;                // 0x40002/0x40006
    }
    return 0;
}

bool Campaign::lanePassable(int owner, int target) const {
    // SA_BlockStarLanes (help.txt L2314 "block all star lanes entering your
    // colonized systems"): lanes into a star blocked THIS turn admit no
    // launches or invasions by anyone but the blocker itself. [inferred
    // duration: one turn; vendor gives no number — abilities.md §3]
    if (laneBlock_[target] && owner_[target] != owner) return false;
    return true;
}

void Campaign::incomeAndGrow() {
    std::vector<double> income(res.size(), 0.0);
    for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
        int o = owner_[s];
        if (o < 0) continue;
        // Per-planet stored channels under the MEASURED battery law
        // (channelAccFor: T35 gating + T36b placement; income-law.md).
        // The original charges the COMPRESSED stored value into the
        // empire budget each turn (turn tick FUN_00038f68 sums
        // +0x44/+0x46 across owned planets; income accumulation site
        // banked with the channel battery).
        const ChannelAcc a = channelAccFor(static_cast<int>(s));
        income[o] += colonyChannel(a.ind, a.dblI, /*compress=*/true);
        res[o] += colonyChannel(a.res, a.dblR, /*compress=*/false);
        // tRS-V2w FRELOADER TERM (cited FUN_00046aec 0x46b5b..0x46b77):
        // +1 per planet whose owner != the current-turn player (the port's
        // o != kPlayer reading, same as the growth law's alien term) iff
        // gov byte == 2 AND the stored RES word < 15. The stored word here
        // IS the raw channel (T34: +0x46 = accumulator, no compression).
        // Live gov == 1 (20/20 saves) => DEAD in the shipped scenario;
        // wired so a New-Game gov override drives it like the vendor.
        if (o != kPlayer)
            res[o] += resFreeloaderAdd(
                static_cast<int>(colonyChannel(a.res, a.dblR, false)),
                cfg_.govByte);
        // PROS channel for GROWTH: the STORED +0x48 WORD (storedProsFor),
        // NOT the raw item sum (T37b correction, docs/re/income-law.md):
        // corpus battery scripts/r1_pros_growth.py over 13 runs — of the
        // counter-moving transitions, `disp` never loses a divergent
        // comparison while `raw` loses 3 (Feculon II: raw=1, alien boost
        // caps at +1, observed +3 EXCLUDES raw) and `gated` loses 5
        // (Delphinius II / Tensoric I rich worlds: raw=gated=1, stored
        // disp=2, observed +3 matches disp alone; gated never wins where
        // disp fails). The t24 "+3 == raw" reading was a TIE capture
        // (raw=gated=disp=3 there — non-discriminating). Disasm agrees
        // all along: FUN_00038f68 @0x39302 counter += stored PROS +0x48.
        double pros = storedProsFor(static_cast<int>(s));
        // POP GROWTH — MEASURED counter law (docs/re/income-law.md S6c+S6e;
        // decisive capture r1deep-20261007-224831 slots 45->46: counter
        // 48 -> wrap -> 0 with pop +1 on four AI colonies simultaneously).
        // FUN_00038f68 @0x392f4: gate upkeep < cap (else counter reset);
        // @0x39302: counter += stored PROS; @0x39319: +1 more when owner !=
        // current-turn player AND PROS < 4 (unmeasured [verified disasm,
        // @0x3933b: at counter >= 50 (DAT_000066e4) pop += 1,
        // counter := 0. The +1-extra bonus is an ACTIVE CLONING PLANT
        // (CORRECTED t27: raw disasm 0x393ad MOV EDX,0xf = item 15, slot
        // finder FUN_0003958c takes itemIdx in EDX — the old "Hyperpower"
        // reading used the wrong literal; income-law.md S6b/S8). The
        // rewrite's item list has no slot order, so active-ness maps to
        // "item is built" [inferred mapping].
        bool hasClone = false;
        for (int it : planets_[s].items)
            if (it == itemId("Cloning Plant")) hasClone = true;
        PlanetState& ps = planets_[s];
        const int cap = storedCapFor(s);  // clamp(capBase + MPOP)
        if (ps.pop < cap) {
            ps.growthCounter += static_cast<int>(pros);
            if (o != kPlayer && pros < 4) ps.growthCounter += 1;
            if (ps.growthCounter >= cfg_.terrain.popGrowth) {  // DAT_000066e4
                // tEVENTS-1 EDGE TEST (vendor 0x3935f: pop(+0x42) == used(+0x4c)
                // BEFORE the increment — the step is about to create the FIRST
                // free pop; a LEVEL test would re-notify every step). Owner-
                // FREE here: the vendor tests the owner only at the fire site
                // (0x39343, buildPhase's fireEdgeNotice — single definition).
                ps.freePopEdge =
                    static_cast<int>(ps.pop) == usedPopFor(static_cast<int>(s))
                        ? 1 : 0;
                // [verified value 50; t294 SOURCE cited: first integer after
                // planitem.txt '#', stored by the loader @0x3802c — file ==
                // live scalar, so a modded file drives the wrap like the
                // original]
                ps.pop += 1 + (hasClone ? 1 : 0);
                if (ps.pop > cap) ps.pop = cap;
                ps.growthCounter = 0;
            }
        } else {
            ps.growthCounter = 0;  // upkeep >= cap resets @0x393f9
        }
    }
    for (size_t i = 0; i < income.size(); ++i) ind_[i] += income[i];  // stockpile
    // SCALE NOTE (t24): pop fields now carry ORIGINAL dot units (colonise
    // :=2, cap 13..28 — income-law.md S6e). The combat read sites below
    // (pop/10 fleet + local defense) were calibrated on the v1 0..100
    // logistic; original combat scaling is its own open item (OQ-017
    // family), so the divisor stays a documented default rather than a
    // silently re-fudged constant.
    // Fleet "power" regens at 5/turn once sapped [documented default,
    // abilities.md §3 — no data exposes a repair rate or its precondition].
    for (int o = 0; o < Nowner_; ++o) {
        if (fleetDamage_[o] <= 0) continue;
        fleetDamage_[o] = std::max(0, fleetDamage_[o] - 5);
    }
}

void Campaign::buildPhase() {
    // BUILD-QUEUE + SELECTOR LAW (income-law.md S8 + S9 t28), replacing the
    // v1 instant-buy-from-stockpile default. Mechanics, each cited:
    //  * Queue capacity 1 per planet (+0x52/+0x54 single pair). The per-turn
    //    tick pays stored IND into the accumulator ONLY while pending
    //    (FUN_00038f68 0x39005: +0x54==0xFF jumps the accumulator block);
    //    completion at acc >= COST(item) (0x390a3 call 0x394d8 / JA 0x392a2),
    //    then +0x50 resets (0x3929a). LIVE WITNESS t340 (income-law.md
    //    S-T340): sole per-turn mover while pending is the acc word; at the
    //    completion turn the handler sets slot word2 |= 0x0f01 (0x3928b,
    //    gate: item flag word bit 8 + slot >= cells) then resets
    //    +0x52=0xffff/+0x54=0xff/+0x50=0 (0x39290..0x3929a) — acc law and
    //    reset confirmed verbatim.
    //  * The AI selector (FUN_0003f130) runs ONLY on planets with no pending
    //    item (caller law 0x3ead6) and requires stored IND > 0 (0x3f146).
    //  * Candidates: surface rows 0..21, Colony Base row 5 excluded,
    //    research-gated per S4, UPOP gate popCap - pendingUPOP >= UPOP(new)
    //    (0x3f574/0x3f587) AND buy legality pop - pendingUPOP >= UPOP(new)
    //    (cmd0 0x388f7..0x38922).
    //  * Pick law (0x3f672..0x3f733): first candidate NOT already built wins
    //    IMMEDIATELY, unless COST/storedIND >= 70, which ABORTS the scan
    //    keeping the best already-built candidate (score = need-class column
    //    FUN_0003fec4, 65% full-sum / 35% primary roll @0x3f6fb).
    // Planet builds never touch the empire IND stockpile (payment is the
    // per-planet accumulator, S8); ind_ remains the ship-launch budget only.
    // Player planets: the original is UI-driven (no auto selector) — MEASURED
    // t341 (income-law.md S-T341): selector caller FUN_0003ea54 gates the
    // LOCAL race's planets on [p+0x5a]!=0 (all owned planets read 0) and 13
    // empty human queues stayed empty across 7 turns while AI empires
    // re-queued; the "human auto-reserve" t340 lead was an owner-1 planet
    // (misattribution). WITNESSED CORPUS-WIDE t342 (income-law.md S-T342):
    // 144,302 pending owner-0 rows over 3,324 saves, 0 complete-then-
    // requeue transitions (AI positive control fires 180), every row a
    // UI-order / governor / frozen-ship class. LANDED tHUMANBUILD-1
    // (D37 item 1): the rewrite now follows the law — the kBuildOrder
    // stand-in that auto-picked for the human player is deleted; human
    // planets arm pendingItem ONLY via orderProject (UI build rows).
    for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
        int o = owner_[s];
        if (o < 0) continue;
        PlanetState& ps = planets_[s];
        const PlanetItem* pend = ps.pendingItem >= 0 ? &(*items_)[ps.pendingItem] : nullptr;
        // tEVENTS-1: the vendor's completion-wins latch (0x39131 set /
        // 0x39365 test): the event01 leg ran FIRST inside the same per-
        // planet call, so the growth leg is gated on "no event01 this
        // tick". One local per planet per tick — the vendor latch is a
        // register, not state (S3: it does not persist a wrap across turns).
        bool completionNotice = false;
        // tEVENTS-1 FREE-POP NOTICE (help.txt event15 text 2817, fire 0x393a4
        // in the growth branch of FUN_00038f68). The edge flag was set by
        // incomeAndGrow's wrap (0x3935f pop==used test). Gates (S3): player-
        // owned; completion this tick suppresses (0x39131/0x39365 latch);
        // a pending project suppresses UNLESS its FLAGS carry bit 0x20 (the
        // four UPOP-0 party items — Alien Hospitality/Interstellar Trucking/
        // Endless Party/Scientist Takeover — 0x39375..0x39394; the EXEMPTION
        // half is unreachable-by-proof per S5: COST-1 items complete the
        // same tick, so no party item is ever pending-incomplete at a wrap).
        // The flag is CONSUMED here either way — the vendor's latch does not
        // persist a wrap across turns. ONE definition (mutation anchor);
        // called from both the pending path (before its continue) and the
        // no-queue path (before the selector).
        auto fireEdgeNotice = [&] {
            if (!ps.freePopEdge) return;
            ps.freePopEdge = 0;
            const bool suppress = completionNotice ||
                (ps.pendingItem >= 0 &&
                 !((*items_)[ps.pendingItem].flags & 0x20));
            if (o == kPlayer && !suppress) {
                // tSYSSCR-16: the named planet is the star's COLONISED orbit
                // record (home orbit on the home star — law 0x239af), not
                // always record 0.
                const auto& srec = galaxy_.stars[s];
                const int oi = colonisedOrbit(int(s));
                const auto& pl =
                    oi < static_cast<int>(srec.planets.size())
                        ? &srec.planets[size_t(oi)] : nullptr;
                events_.push_back({turn_, "Colony " +
                    (pl ? pl->name : srec.name) +
                    " has free population.", static_cast<int>(s)});
            }
        };
        // --- tick (FUN_00038f68 0x3907b) ---
        if (pend) {
            ps.buildAcc += storedIndFor(s);
            // tSYSSCR-14 + tPLN2-6 A12: the vendor gate 0x390a3 compares the
            // ACCUMULATOR against FUN_000394d8's RESULT — and 0x394d8 PRICES
            // THE CELL'S ITEM BYTE (0x394f1 bl = BYTE[world+0x10+4*[+0x52]+1]),
            // tripling ONLY when that byte == 35 (0x39545/0x39550). A mode-0
            // item-35 build writes byte1 := 35 at order time (0x38948) so it
            // costs 3x; a popup Automate leaves the STRUCTURE's byte in place
            // (0x38b16 skip) so it costs the structure's table COST. The
            // pending-item-keyed buildCostWord stands for cell-less queues
            // (the vendor returns 0xffff there — seam S4, _wip_tPLN26 A13).
            if (ps.buildAcc >= pendingCostFor(int(s))) {
                // tPLN2-6 AUTOMATION COMPLETION (0x391fe..0x3920d): item 35
                // sets the QUEUE CELL's state bit1 (`or BYTE[+2],0x2` — the
                // ONLY bit-1 writer image-wide), adds NO item, picks NO cell,
                // then the standard 0x39290 queue reset. The structure stays
                // where it is; the flag is display + refusal only (A14: zero
                // bit-1 reads in the recalc 0x38ba4..0x38f70).
                if (ps.pendingItem == kAutomationItem) {
                    const int acell = ps.pendingCell;
                    if (acell >= 0 && acell < int(ps.cellAutomated.size()))
                        ps.cellAutomated[size_t(acell)] = 1;  // 0x3920d
                    // EVENT01 fires for item 35 too: the vendor's notice
                    // gate 0x39117 skips ONLY item 23 (`cmp BYTE[+0x54],0x17
                    // je 0x3913b`), so "Construction of Automation is
                    // complete on <planet>." is emitted before the item-35
                    // effect leg 0x391fe (player-owned only, 0x390b2).
                    if (o == kPlayer) {
                        const auto& srec = galaxy_.stars[s];
                        const int oi = colonisedOrbit(int(s));
                        const auto& pl =
                            oi < static_cast<int>(srec.planets.size())
                                ? &srec.planets[size_t(oi)] : nullptr;
                        events_.push_back(
                            {turn_,
                             "Construction of " +
                                 (*items_)[kAutomationItem].name +
                                 " is complete on " +
                                 (pl ? pl->name : srec.name) + ".",
                             static_cast<int>(s)});
                        completionNotice = true;  // 0x39131 latch
                    }
                    ps.pendingItem = -1;
                    ps.pendingCell = -1;  // 0x39290 +0x52 := 0xffff
                    ps.buildAcc = 0;      // 0x3929a +0x50 := 0
                    fireEdgeNotice();
                    continue;             // 0x392a2 tail: no item, no picker
                }
                ps.items.push_back(ps.pendingItem);
                // CELL ASSIGNMENT on completion — LAW CLOSED t43
                // (income-law.md S13): the original routes EVERY build
                // completion through the picker (FUN_0003875c ignores the
                // caller's slot register; the 16 sites passing EBX=0 are
                // draws too) = uniform among EMPTY non-rock cells with an
                // ACTIVE neighbour (checker rule G @0x385b7; CB exempt
                // @0x385f9). Census scripts/r1_built_cell_law.py: 0/362
                // active Factories w/o active neighbour across 213 worlds.
                // Degenerate fallback when NO rule-G-legal empty exists
                // (selector gate is capacity-based so the original CAN
                // queue into one): lowest free non-rock — keeps
                // itemCells/channelAccFor in sync [documented default,
                // degenerate case only].
                // tPLACE-1: the vendor's completion tail reads +0x52 (0x3913d)
                // and activates/resets THAT slot (0x3917a / 0x39156..0x39164);
                // the picker (FUN_0003875c) is only reached when the order left
                // +0x52 == 0xffff (cell-less items, selector/gift arms). So a
                // human-ordered cell WINS and is used verbatim; the t43 picker
                // law below governs the fallback.
                const int ordered = ps.pendingCell;
                const bool orderedOk = ordered >= 0 &&
                                       ordered < int(ps.cellClasses.size()) &&
                                       (itemIsSurface(ps.pendingItem)
                                            ? (ordered < ps.surfaceCells)
                                            : true);
                if (ps.pendingItem == 38) {
                    // t203 DIG COMPLETION (completion tail 0x3913b..0x3917a
                    // verbatim + checker rule D 0x38533): the dig PLACES on a
                    // rock cell ((byte0&8) == (idx==0x26)). Completion on a
                    // rock slot: clear the rock bit (0x39156 and 0xF7), free
                    // the slot (0x39164 byte1 := 0xFF — the dig CONSUMES
                    // itself; banked T38 "zero |8 item bytes ever" is exactly
                    // this store), then call FUN_00046e84 = FREE-TECH GRANT
                    // (0x39173). Picker yields no legal rock (drawItemCell
                    // -1, or the drawn slot already lost its bit): the
                    // activator reads non-rock -> normal activation tail
                    // 0x3917a, item STANDS, no grant [faithful: slot view].
                    const int cell = orderedOk ? ordered : drawItemCell(ps);
                    if (cell >= 0 && (ps.cellClasses[cell] & 8)) {
                        ps.cellClasses[cell] &= ~8;      // 0x39156
                        ps.items.pop_back();             // 0x39164 slot freed
                        freeTechGrantFor(o, int(s));       // 0x39173
                    } else {
                        ps.itemCells.push_back(cell);    // 0xffff = unplaced
                    }                        // view keeps items/itemCells 1:1
                } else if (ps.pendingItem == 36) {
                    // tSYSSCR-13 TERRAFORMING COMPLETION (T39b branch table,
                    // FUN_00038f68 completion chain, income-law.md T39b:
                    // item '$'=36 -> word2:=0, byte1:=0xFF, byte0:=1 — the
                    // slot STAYS EMPTY (nothing built) and the cell's CLASS
                    // becomes 1; exactly the S10 banked terrain-mutation
                    // observation, site now pinned). REOPEN CONDITION (a) of
                    // REFUTED-ROUTES t271 is satisfied: the human build-order
                    // UI shipped (t406 PROJECT SET + tPLACE-1 cell click,
                    // ui.cpp orderProject), so the branch table is wired
                    // verbatim. Cell = ordered +0x52 else picker (checker
                    // 0x38554: barren surface only — drawItemCell tfDraw).
                    // No legal cell (picker -1): the vendor's slot write
                    // targets slot 0xffff = no-op (FUN_00038718 no-op, t42
                    // CB precedent) — build consumed, nothing mutated
                    // [documented default for the degenerate case].
                    const int cell =
                        (ordered >= 0 && ordered < ps.surfaceCells)
                            ? ordered : drawItemCell(ps);
                    ps.items.pop_back();  // byte1 := 0xFF (slot freed)
                    if (cell >= 0 && cell < int(ps.cellClasses.size()) &&
                        ps.cellClasses[cell] == 0)
                        ps.cellClasses[cell] = 1;  // byte0 := 1 (barren->1)
                } else if (itemIsSurface(ps.pendingItem)) {
                    int cell = orderedOk ? ordered : drawItemCell(ps);
                    if (cell < 0) {
                        std::vector<char> used(ps.surfaceCells, 0);
                        for (size_t k = 0; k < ps.items.size() - 1; ++k)
                            if (k < ps.itemCells.size() && ps.itemCells[k] >= 0 &&
                                ps.itemCells[k] < ps.surfaceCells)
                                used[ps.itemCells[k]] = 1;
                        int c = 0;
                        while (c < ps.surfaceCells && (ps.cellClasses[c] & 8 || used[c])) ++c;
                        cell = c < ps.surfaceCells ? c : -1;
                    }
                    ps.itemCells.push_back(cell);
                } else if (orderedOk && ordered >= ps.surfaceCells) {
                    // tORBIT-CELL-B: the vendor activates THE ORDERED CELL at
                    // completion (0x3913d reads +0x52, 0x3917a sets bit0 on
                    // THAT slot) — the ring picker 0x3875c ran at ORDER time
                    // (0x3f82e -> 0x38818 allocates the cell when the ship is
                    // ordered, F6 W2), never at completion. The port records
                    // the ordered cell in pendingCell (tPLACE-1 0x38b12), so
                    // completion takes it verbatim; the lowest-free picker
                    // below stays the cell-less fallback (AI orders arm
                    // pendingItem with pendingCell -1, no allocation call).
                    ps.itemCells.push_back(ordered);
                } else {
                    int ring = ps.surfaceCells;
                    std::vector<char> usedo(10, 0);
                    for (size_t k = 0; k < ps.items.size() - 1; ++k)
                        if (k < ps.itemCells.size() && ps.itemCells[k] >= ps.surfaceCells)
                            usedo[ps.itemCells[k] - ps.surfaceCells] = 1;
                    while (ring < ps.surfaceCells + 10 && usedo[ring - ps.surfaceCells]) ++ring;
                    ps.itemCells.push_back(ring);
                }
                // LUSH GROWTH BOMB completion (income-law.md S10): governor
                // byte == item 37 && !(+0x66&1) -> capBase += 10 once, flag
                // set (@0x39212..0x39229).
                if (ps.pendingItem == itemId("Lush Growth Bomb") && !ps.growthBoom) {
                    ps.capBase += 10;
                    ps.growthBoom = 1;
                }
                // tEVENTS-1 COMPLETION NOTICES (help.txt event01 text 2556 +
                // event25 text 2998-2999; fire sites 0x39136 / 0x390f7 inside
                // FUN_00038f68's completion tail — gates MEASURED
                // docs/re/_wip_tEVENTS.md S3). Vendor gate: PLAYER-owned
                // planets only (0x390b2/0x39102 owner==[0x7458e] both legs);
                // AI completions queue nothing. The ship-kind exclusion
                // (0x39117 byte[+0x54]!=0x17) is INHERENT here: the rewrite
                // never queues item 23 as a planet project. The second @@
                // para ("%s has %d free population...") is NOT appended —
                // the t245 vision witness (ships.md:1337) read line one only
                // on a zero-free-pop planet; the fill rule for the pair is
                // named residue in _wip_tEVENTS.md, NOT invented.
                if (o == kPlayer) {
                    // tSYSSCR-16: colonised-orbit record (0x239af home-orbit
                    // law), not always record 0.
                    const auto& srec = galaxy_.stars[s];
                    const int oi = colonisedOrbit(int(s));
                    const auto& pl =
                        oi < static_cast<int>(srec.planets.size())
                            ? &srec.planets[size_t(oi)] : nullptr;
                    const std::string pname =
                        pl ? pl->name : srec.name;
                    if (ps.pendingItem == itemId("Laboratory") &&
                        !labNoticeSeen_) {
                        // 0x390bd item==2 leg: first lab ever (u16 player
                        // slot 0xffff) && FUN_00046de0==0 (no lab anywhere).
                        // [inferred mapping] first Laboratory completion.
                        // The vendor FALLS THROUGH to event01 too.
                        labNoticeSeen_ = 1;
                        // t631-POPUPTEXT: the single %s is the RACE NAME —
                        // topic-25 handler 0x2b321 pushes ONLY
                        // 0x74590 + 20*specnum (0x2b323..0x2b34a,
                        // docs/re/_wip_t631POPUPTEXT.md F2).
                        events_.push_back({turn_,
                            std::string(playerRaceName()) +
                            " Scientist Report: A laboratory" +
                            " has been constructed and we are ready to begin" +
                            " researching new technologies.  Research topics" +
                            " are chosen in the Research screen.",
                            static_cast<int>(s)});
                    }
                    const std::string iname =
                        ps.pendingItem >= 0 &&
                                ps.pendingItem < int(items_->size())
                            ? (*items_)[ps.pendingItem].name : std::string();
                    // tSHIP-ORBIT: the 0x39117 gate `cmp BYTE [planet+0x54],
                    // 0x17 / je 0x3913b` SKIPS event01 when the completed
                    // item is 23 SHIP (the ship's own notice is the 0x49c9d/
                    // 0x49cc2 new-ship event instead — PORTED tP9-NOBUILDPOPUP,
                    // docs/re/_wip_tP9NOBUILDPOPUP.md: topic 0x11 posted right
                    // after the orbiters_ push below, help.txt event17 text,
                    // topic-17 handler 0x2ad76 shape slots). The old comment
                    // claimed the skip was INHERENT ("the rewrite never queues
                    // item 23"); the planet-view project list DOES offer item
                    // 23 (planetview vendorShipLegAllowed), so the gate is
                    // explicit.
                    if (ps.pendingItem != itemId("Ship")) {
                    // t631-POPUPART (docs/re/_wip_t631POPUPART.md W9): the
                    // vendor topic-1 handler 0x2acfa sprintfs the help.txt
                    // event01 DSL WITH the second paragraph UNCONDITIONALLY
                    // (0x2ad06 computes WORD[planet+0x42]-WORD[+0x4c] and
                    // pushes it for the %d every time — the t245 "line one
                    // only" vision note is REFUTED by the handler bytes),
                    // and records the ITEM ID as the popup's first shape
                    // record (0x2ad3f/0x2ad4c records[1]+1=0x1e planitem.shp,
                    // +3=item) and the PLANET sprite as the second
                    // (0x2adcc/0x2ade3 records[2] = 0x1d planets.shp,
                    // 5*terrain+size). The event carries topic=1 + item so
                    // the popup painter can reproduce both shape slots.
                    const int freePop =
                        int(ps.pop) - usedPopFor(int(s));  // +0x42 - +0x4c
                    events_.push_back({turn_,
                        "Construction of " + iname +
                        " is complete on " + pname + ".@@" + pname +
                        " has " + std::to_string(freePop) +
                        " free population for additional projects.",
                        static_cast<int>(s), 1, ps.pendingItem});
                    completionNotice = true;  // 0x39131: event01 ran this tick
                    }
                }
                // tPLACE-1 witness hook: name the cell the build ACTUALLY took
                // (0x3913d reads +0x52; -1 = the picker path for cell-less
                // orders). Console-only, zero gameplay effect.
                // tADJ-AI-CORPUS: owner attribution appended (grep needle
                // "build complete star" prefix unchanged) so headless-campaign
                // build streams can be bucketed player-vs-AI against the
                // vendor-save arm census (scripts/tADJAI_corpus_census.py).
                std::printf("build complete star %d item %d cell %d owner %d\n",
                            static_cast<int>(s),
                            ps.pendingItem, ps.itemCells.empty()
                                ? -2
                                : ps.itemCells[ps.itemCells.size() - 1],
                            o);
                std::fflush(stdout);
                // tSHIP-ORBIT (D43 SHIPS-MODEL; docs/re/_wip_tSHIPORBIT.md
                // W1.1): the vendor's build-completion tail 0x3917e tests
                // pending item == 0x17 (Ship) and calls 0x49c14 on the ship
                // record resolved from the build slot (0x396cc), which sets
                // BYTE [+0x58] := 3 (ORBIT kind, 0x49cd6) with [+0x59] = the
                // BUILD PLANET record (read at 0x49cd3; 0x49c5e asserts the
                // planet owner == the ship owner), stamps the birth day
                // [+0x52] := turn for the kind-1 arm (0x49c7c), and only
                // ORs the owner's visibility bits into the parent's STAR and
                // lane ends (0x21f58 kind-3 leg skips the placement jitter).
                // A newly built ship therefore STAYS IN ORBIT around the
                // planet it was built on — the user law is the vendor law.
                // The port creates the record HERE rather than at order
                // time (named seam W2(a)); orbitStar >= 0 is the kind-3
                // analog and keeps it out of fleet_ (the kind-4/5 vector),
                // which is what the system-screen filter 0x1d6bb needs.
                if (ps.pendingItem == itemId("Ship")) {
                    ShipInTransit sh;
                    sh.owner = o;
                    sh.from = static_cast<int>(s);
                    sh.target = static_cast<int>(s);  // no destination: in orbit
                    sh.birthTurn = turn_;             // 0x49c7c [+0x52] stamp
                    sh.orbitStar = static_cast<int>(s);  // 0x49cd6 kind 3
                    // tORBIT-CELL-C HULL CLASS AT CREATION (0x40358 -> 0x49534
                    // 0x4953a `mov [rec+0xaa],dl`; MEASURED 9811/9811 AI
                    // records carry class 1 = "Medium", 0 records carry class 0,
                    // docs/re/_wip_tORBITCELLC.md C3/C5). The human keeps the
                    // tSYSSCR-9k witness default 3 (the design screen's
                    // setOrbiterHullClass owns the human's class); an AI-owned
                    // record is created at MEDIUM, and 0x49534's name copy
                    // (0x4956f SKIPS it only when the owner IS the player race,
                    // DAT_0x7458e) gives it the class name — measured
                    // rec+0x34 == "Medium" on all 9811 AI rows.
                    if (o != kPlayer) {
                        sh.hullClass = ShipInTransit::kVendorAiHullClass;
                        sh.designName = kHullClassNames[sh.hullClass];
                    } else {
                        // t631-SHIPINPROG (a): the HUMAN's ship is born with
                        // the class its design carried WHILE BUILDING. The
                        // vendor needs no such hand-off — the design window
                        // edits the kind-1 record itself (0x3b837 get/create,
                        // 0x4da32 binds it at [win+0xab]; HULL writer 0x4953a
                        // `mov [rec+0xaa],dl`) and completion 0x49c14 flips
                        // that SAME record's kind 1->3 (0x49cd6) without
                        // touching [rec+0xaa]. The port's record springs into
                        // existence HERE, so the queue's class is what the new
                        // record must carry, or a Large the player chose would
                        // silently become Enormous at completion.
                        sh.hullClass = ps.pendingHullClass;
                        if (sh.hullClass < 0 || sh.hullClass > 3)
                            sh.hullClass = 3;  // 0x49540 assert domain
                        // t631-SHIPINPROG-A2 THE DESIGN MOVES WITH THE RECORD.
                        // The vendor's completion 0x49c14 flips the SAME kind-1
                        // record to kind 3 (0x49cd6) — its slot array
                        // [rec+0xab stride 7], filled counter [rec+0x15e] and
                        // name [rec+0x34] need no hand-off because nothing
                        // moves. The port's record springs into existence HERE,
                        // so the grid the player filled mid-build has to be
                        // MOVED onto the born ship or every gizmo placed while
                        // building would silently evaporate at completion
                        // (0x49acc's recalc feeds build cost + combat stats
                        // from those slots, so the cost paid would buy nothing).
                        sh.designSlots = ps.pendingDesignSlots;
                        sh.designFilled = ps.pendingDesignFilled;
                        // tP10-SHIPNAME THE NAME HANDS OVER WITH THE DESIGN.
                        // The vendor's completion 0x49c14 flips the SAME
                        // kind-1 record to kind 3 (0x49cd6), so the name the
                        // dialog wrote at [rec+0x34] needs no move. The port's
                        // record springs into existence HERE, so the typed
                        // name must be MOVED or it evaporates at completion
                        // (the named-residue S16 note this closes). An
                        // unnamed design keeps the class-name display —
                        // 0x49534's creation stamp, ships.md S18.
                        sh.designName = ps.pendingDesignNamed
                                            ? ps.pendingDesignName
                                            : kHullClassNames[sh.hullClass];
                    }
                    // tPLN2-3: the vendor hangs the ship record on the BUILD
                    // CELL (0x396cc resolves the orbital-slot art through the
                    // cell's word+2 ship index); the port stores the cell
                    // number (ps.itemCells.back() == the ring slot the
                    // completion tail just pushed at 0x3917a).
                    sh.orbitCell = ps.itemCells.empty()
                                       ? -1
                                       : ps.itemCells.back();
                    // tP10-SHIPORDER-G (docs/re/_wip_tP10SHIPORDERG.md
                    // F1-F5): the ORBIT-SLOT stamp. A kind-3 (orbiting)
                    // record carries y == 0 EXACT at the parent planet's
                    // orbit radius, 32-aligned, per-ship azimuth (census
                    // 420/420 + 309/309; the stamping write site is
                    // TRIGGER: UNKNOWN, the invariant is the ported law).
                    // Without this the record carries the (0,0,0) default
                    // and a just-launched ship draws ON THE SUN — the
                    // playtest-10 item-5 complaint. The port's parent planet
                    // is the star's colonised orbit (t406 one-PlanetState
                    // model); its fx/fz is the tQ11-PLANETPOS measured field
                    // position.
                    seedOrbitSlotPos(sh, static_cast<int>(s),
                                     colonisedOrbit(static_cast<int>(s)));
                    orbiters_.push_back(sh);
                    // tP9-NOBUILDPOPUP (docs/re/_wip_tP9NOBUILDPOPUP.md W1):
                    // the vendor posts the REPLACEMENT new-ship notice here —
                    // 0x49c14 (called from the item-23 completion tail 0x391ba,
                    // right after the 0x39117 gate skipped event01) reads kind
                    // == 1, stamps the birth day (0x49c7c, ported above), then
                    // 0x49c8c gates on owner == player race (0x7458e) and
                    // 0x49c9d posts ring topic 0x11 (ebx = the ship record,
                    // ecx = the build planet from 0x49c4e) via 0x55a60. The
                    // topic-17 handler 0x2ad76 formats help.txt event17
                    // "Construction of ship \"%s\" is complete on %s." + the
                    // @@ free-pop paragraph from (ship name rec+0x34, planet
                    // name +0x24, +0x24, free pop +0x42-+0x4c) — the same
                    // four-arg shape event01's handler 0x2acfa uses. The ship
                    // name at +0x34 is the hull-class NAME (the 0x49534 copy,
                    // kHullClassNames), so the vendor prints e.g.
                    // Construction of ship "Small" is complete on Chamachies.
                    // The 0x49c98 mode gate (drop while the planet view is
                    // open) is the same named residue event01/event15 carry.
                    // REFIT (kind 2 -> topic 0x12, 0x49cc2) has no port-side
                    // completion pipeline (the Refit button is the shared-leg
                    // no-op, ui.cpp named seam) — nothing posts 18.
                    if (o == kPlayer) {
                        const auto& srec17 = galaxy_.stars[s];
                        const int oi17 = colonisedOrbit(int(s));
                        const std::string pname17 =
                            oi17 < static_cast<int>(srec17.planets.size())
                                ? srec17.planets[size_t(oi17)].name
                                : srec17.name;
                        const int freePop17 =
                            int(ps.pop) - usedPopFor(int(s));
                        events_.push_back({turn_,
                            "Construction of ship \"" + sh.designName +
                            "\" is complete on " + pname17 + ".@@" +
                            pname17 + " has " +
                            std::to_string(freePop17) +
                            " free population for additional projects.",
                            static_cast<int>(s), 17, -1, sh.hullClass});
                    }
                }
                ps.pendingItem = -1;
                ps.pendingCell = -1;  // 0x39290 +0x52 := 0xffff
                ps.buildAcc = 0;
            }
            // tEVENTS-1: the edge gate runs on the pending path too
            // (vendor gates run in-order inside the same per-planet call).
            fireEdgeNotice();
            continue;  // selector never runs on a planet with a queue
        }
        fireEdgeNotice();
        // --- selector (FUN_0003f130) ---
        int ind0 = storedIndFor(s);
        if (ind0 <= 0) continue;  // 0x3f146
        int usedPop = usedPopFor(s);  // +0x4c analogue: item-UPOP sum (t202b)
        const bool aiPick = (o != kPlayer);
        // tAI-LAUNCH: FUN_0003f758 BRANCH 1 — THE AI SHIPYARD CHANNEL
        // (sole caller 0x3f159, verbatim at the TOP of the selector right
        // after the IND gate, BEFORE the demolish channels; return 1 ->
        // caller returns, i.e. the channel CONSUMES the selector turn).
        // The need-class scorer loop is bound at [0x73e3c]==22 (T271 item
        // 3, live-measured), so item 22 Shipyard can ONLY enter an AI queue
        // here — without this branch the AI never builds a yard, never
        // passes the expansionPhase launch gate (ships.md S5), and sits at
        // one star forever (measured 2026-11-28: 0 AI launches over 1600t
        // x4 seeds). Gates verbatim (docs/re/_wip_tAI-launch.md S2/S3):
        //  (a) 0x3f766: no Shipyard in the slot array (FUN_0003958c(22)
        //      == 0xffff);
        //  (b) 0x3f784: IND>=4 skips the vacancy test; IND<4 requires the
        //      empty NON-rock NON-barren vacancy (+0x1c - +0x20 analog)
        //      < 5 (roomy low-IND worlds defer to the scorer);
        //  (c) 0x3f7a0: turn>0xaa OR gov==2 (gov byte ds:0x13bc4 measured
        //      ==1 in 2108/2108 saves -> shipped-scenario path is the
        //      turn>170 leg);
        //  (d) 0x3f7b9: owner must have RESEARCHED tech row ds:0x741b5,
        //      measured ==0 ("Orbital Structures", restree row 0) in
        //      2108/2108 saves;
        //  effect 0x3f7eb: queue item 22 (writer chain 0x38818; the cmd-2
        //      activator free-pop leg is UNMAPPED, so no extra gate is
        //      invented here) and consume the turn. Even a placement
        //      failure consumes it (0x3875c returning 0xffff still yields
        //      eax=1 at 0x3f7f9) — the rewrite queues at completion time,
        //      same shape. AI-only: the selector never runs on human
        //      planets (t341 [p+0x5a]==0 exclusion law). ZERO rng draws.
        if (aiPick) {
            const int yardId = itemId("Shipyard");
            bool yardAbsent = yardId >= 0;
            if (yardId >= 0)
                for (int it : ps.items)
                    if (it == yardId) { yardAbsent = false; break; }
            if (yardAbsent) {
                bool gateB = ind0 >= 4;
                if (!gateB) {
                    int vac = 0;  // (+0x1c)-(+0x20) analog (recalc law,
                                  // income-law.md S6/T36 accounting)
                    for (int c = 0; c < ps.surfaceCells; ++c) {
                        if (ps.cellClasses[c] & 8 || ps.cellClasses[c] == 0)
                            continue;
                        bool occ = false;
                        for (size_t k = 0; k < ps.items.size(); ++k)
                            if (k < ps.itemCells.size() && ps.itemCells[k] == c)
                                { occ = true; break; }
                        if (!occ) ++vac;
                        if (vac >= 5) break;
                    }
                    gateB = vac < 5;
                }
                const bool gateC = turn_ > 0xaa || cfg_.govByte == 2;
                const bool gateD = !tree_->all().empty() && ownedTech[o][0];
                if (gateB && gateC && gateD) {
                    ps.pendingItem = yardId;
                    ps.buildAcc = 0;
                    continue;  // 0x3f162: channel return consumes the turn
                }
            }
            // tADJ-AI-BUILD: FUN_0003f758 ORBITAL ARMS (0x3f88e..0x3fc40)
            // run in the SAME selector call when the yard channel did not
            // consume (yard present, or any queue-22 gate failed — every
            // failure jumps to 0x3f80b; W2(b)). Return >= 0 = the vendor
            // queued via 0x38818 and consumed the turn (ret 1).
            if (const int pick = aiOrbitalBuildPick(o, s); pick >= 0) {
                ps.pendingItem = pick;
                ps.buildAcc = 0;
                continue;  // 0x3f162 twin
            }
        }
        // ------------------------------------------------------------------
        // t202b DEMOLISH CHANNEL — original order inside FUN_0003f130:
        // over-cap 0x3f178 -> no-free-pop 0x3f220 -> pre-triage gate 0x3f252
        // -> min-requires sweep 0x3f354 -> shared gate 0x3f41e -> emergency
        // chain 0x3f4d5 -> scorer 0x3f4ec (docs/re/_wip_t202.md S13 FINAL;
        // corpus fire-rates: over-cap LIVE 220/2900, always used==pop==cap).
        if (aiPick) {
            // Slot-order parallel arrays for the pickers. The original walks
            // the slot pointer +4i in CELL order (0xff empties skipped), so
            // ties ("first cell") mean lowest cell index — sort the rewrite's
            // push-ordered items by their assigned cell first.
            auto cellOf = [&](size_t k) {
                return k < ps.itemCells.size() ? ps.itemCells[k] : -1;
            };
            std::vector<size_t> order(ps.items.size());
            for (size_t k = 0; k < order.size(); ++k) order[k] = k;
            std::stable_sort(order.begin(), order.end(),
                             [&](size_t a, size_t b) {
                                 const int ca = cellOf(a), cb = cellOf(b);
                                 if (ca < 0 || cb < 0) return ca >= 0 && cb < 0;
                                 return ca < cb;
                             });
            std::vector<int> slotItems, slotMpop, slotUpop, slotReq;
            slotItems.reserve(order.size());
            for (size_t j : order) {
                const PlanetItem& pi = (*items_)[ps.items[j]];
                slotItems.push_back(ps.items[j]);
                slotMpop.push_back(pi.mpop);
                slotUpop.push_back(pi.upop);
                slotReq.push_back(pi.reqByte);
            }
            auto demolishAt = [&](size_t j) {
                const size_t k = order[j];
                ps.items.erase(ps.items.begin() + k);
                if (k < ps.itemCells.size()) ps.itemCells.erase(ps.itemCells.begin() + k);
                order.erase(order.begin() + j);
                // `order` entries are raw indices into ps.items: after the
                // erase, every survivor with a higher original index shifts
                // down by one (over-cap + sweep can BOTH fire in one turn —
                // 0x3f22f fallthrough — so a stale index would delete the
                // wrong item's cell on the second demolish).
                for (size_t& e : order)
                    if (e > k) --e;
                slotItems.erase(slotItems.begin() + j);
                slotMpop.erase(slotMpop.begin() + j);
                slotUpop.erase(slotUpop.begin() + j);
                slotReq.erase(slotReq.begin() + j);
            };
            // Empty-cell figures per the recalc law (income-law.md S6/T36):
            // eNR = empty NON-rock surface cells (+0x1c analog), eB = the
            // empty class-0/barren subset (+0x20 analog).
            auto emptyCells = [&](int& eNR, int& eB) {
                eNR = 0; eB = 0;
                for (int c = 0; c < ps.surfaceCells; ++c) {
                    bool occ = false;
                    for (size_t k = 0; k < ps.items.size(); ++k)
                        if (cellOf(k) == c) { occ = true; break; }
                    if (occ) continue;
                    if (ps.cellClasses[c] & 8) continue;  // rock: not countable
                    ++eNR;
                    if (ps.cellClasses[c] == 0) ++eB;
                }
            };
            const int pop = static_cast<int>(ps.pop);
            const int cap = storedCapFor(s);
            bool skipSelector = false;
            if (usedPop >= cap) {
                // 0x3f178 OVER-CAP EMERGENCY: victim = LARGEST UPOP among
                // MPOP==0 non-Colony-Base cells; NO candidate -> the original
                // takes the assert/recalc path 0x3f20b and RETURNS (rewrite
                // recomputes everything per turn -> skip selector outright).
                const int v = overCapDemolishPick(slotItems, slotMpop, slotUpop);
                if (v < 0) skipSelector = true;
                else {
                    demolishAt(static_cast<size_t>(v));
                    usedPop = usedPopFor(s);  // recheck 0x3f1fb re-reads +0x4c
                    if (usedPop >= pop) skipSelector = true;  // 0x3f203
                }
            } else if (usedPop >= pop) {
                skipSelector = true;  // 0x3f220 no-free-pop-no-build law
            }
            if (!skipSelector) {
                // 0x3f252 PRE-TRIAGE GATE (S2/S5 FINAL): triage RUNS iff
                // eNR<2 OR (eNR==eB AND ability != SA_BuildOnBlack) — the
                // emergency vacancy channel; healthy planets NEVER triage
                // (ability byte = diplo row +0x19d, census {0:19,1:2,2:11,
                // 3:0,4:8} over 60.sav; BuildOnBlack == 2).
                int eNR = 0, eB = 0;
                emptyCells(eNR, eB);
                const bool bb = abilityOf(o) == SpeciesAbility::BuildOnBlack;
                if (eNR < 2 || (eNR == eB && !bb)) {
                    // Tubes leg 0x3f2c8 DEAD CODE in the shipped scenario:
                    // research-mask bytes [0x743e5..0x7478b tail] measured
                    // all-zero 26 slots x 13 captures (t28) -> straight to
                    // the 0x3f354 min-REQUIRES sweep.
                    const int v = minRequiresDemolishPick(
                        slotItems, slotMpop, slotReq, cap - pop);
                    if (v >= 0) {
                        demolishAt(static_cast<size_t>(v));
                        usedPop = usedPopFor(s);
                        // Post-demolish free-pop recheck 0x3f414 provably
                        // unreachable (S13: pre-guard guarantees used<pop and
                        // demolish only lowers used).
                    }
                }
                // 0x3f41e SHARED GATE on post-demolish facts: eNR==0 ->
                // RETURN; eB==eNR && !BuildOnBlack -> RETURN (no scoring at
                // all; the ability-2 race can score on barren-only vacancy).
                emptyCells(eNR, eB);
                if (eNR == 0 || (eB == eNR && !bb)) skipSelector = true;
            }
            if (skipSelector) continue;  // consumes the selector turn only;
                                         // queue/tick effects above stand.
        }
        // tHUMANBUILD-1 (D37 item 1): the human player NEVER auto-picks.
        // Vendor law: FUN_0003ea54 gates the selector on planet-record
        // +0x5a != 0 for the LOCAL race (all owned human planets read 0 —
        // income-law.md S-T341/S-T342), so the selector is never entered on
        // human planets at all; the human queue arms ONLY via orderProject
        // (fn 0x38840 cmd0, the UI build rows). The removed stand-in
        // (kBuildOrder) auto-queued structures with no player click — see
        // the deletion note at the top of this file.
        if (!aiPick) continue;
        int pick = -1;
        {
            // t201 EMERGENCY CHAIN (FUN_0003fc4c, called at 0x3f4d5 BEFORE
            // the need-class scorer at 0x3f4ec; ret -1 skips scoring —
            // 0x3f4da cmp eax,-1; je 0x3f74c). Gates measured this session;
            // threat counters derived per recalc law (S1e). RNG note: the
            // original draws only at 0x3fe00 (chain D); here one pct draw
            // happens whenever owner is odd && IND>20 — stream DETERMINISM
            // kept, exact draw TIMING differs [documented default].
            {
                EmergencyGate g;
                g.digArmed = ps.digQueuedOrDone != 0;
                auto legal = [&](int id) {
                    return id >= 0 && id < static_cast<int>(items_->size()) &&
                           requiresAvailable((*items_)[id].reqByte,
                                             static_cast<int>(tree_->all().size()),
                                             ownedTech[o]);
                };
                auto absent = [&](int id) {
                    for (int it : ps.items)
                        if (it == id) return false;
                    return true;
                };
                g.digLegal = legal(38);      g.digAbsent = absent(38);
                g.shieldLegal = legal(18);   g.shieldPresent = !absent(18);
                g.megaLegal = legal(19);
                g.cloakLegal = legal(11);    g.cloakAbsent = absent(11);
                g.shipyard = !absent(22);
                static const int kTpl[5] = {12, 13, 14, 15, 37};
                for (int i = 0; i < 5; ++i) {
                    g.templateLegal[i] = legal(kTpl[i]);
                    g.templateAbsent[i] = absent(kTpl[i]);
                }
                int freeCells = 0;  // (+0x1c)-(+0x20): empty, non-rock, non-
                                    // class-0 surface cells (recalc loop law,
                                    // income-law.md S6/T36 accounting)
                for (int c = 0; c < ps.surfaceCells; ++c) {
                    if (ps.cellClasses[c] & 8 || ps.cellClasses[c] == 0) continue;
                    bool usedc = false;
                    for (size_t k = 0; k < ps.items.size(); ++k)
                        if (k < ps.itemCells.size() && ps.itemCells[k] == c)
                            usedc = true;
                    if (!usedc) ++freeCells;
                }
                // Hop = lane BFS to nearest OTHER owner's star; none/no
                // enemies -> 4 (tier 400; unreachable rows read 0xff>=4 in
                // the original) [documented default — the original's row
                // operand [ctx+7]->[+2]>>16 identity is UNVERIFIED].
                int hop = 4;
                {
                    std::vector<int> dist(galaxy_.stars.size(), -1);
                    std::vector<int> q{static_cast<int>(s)};
                    dist[s] = 0;
                    for (size_t h = 0; h < q.size() && hop == 4; ++h) {
                        for (int nb : galaxy_.neighbours(q[h])) {
                            if (dist[nb] >= 0) continue;
                            dist[nb] = dist[q[h]] + 1;
                            if (owner_[nb] >= 0 && owner_[nb] != o) {
                                hop = dist[nb];
                                break;
                            }
                            q.push_back(nb);
                        }
                    }
                }
                int rngPct = 100;
                if ((o & 1) && storedIndFor(s) > 20) {
                    std::uniform_int_distribution<int> pct(0, 99);
                    rngPct = pct(rng_);
                }
                pick = emergencyChainPick(storedIndFor(s), storedProsFor(s),
                                          freeCells, shieldThreatFor(s),
                                          static_cast<int>(o),
                                          static_cast<unsigned>(turn_ > ps.emergencyStamp
                                               ? turn_ - ps.emergencyStamp : 0),
                                          emergencyPeriodFor(hop), g, rngPct);
                if (pick == 38) ps.digQueuedOrDone = 0;  // bit1 clear 0x3fc78
                if (pick == 19) ps.emergencyStamp = turn_;  // stamp default
            }
            if (pick < 0) {
            const int needClass = needClassFor(s);
            int bestScore = 0, bestItem = -1;
            // roll law 0x3f6fb: rng%100 > 65 -> full-sum score, else primary
            std::uniform_int_distribution<int> pct(0, 99);
            const bool useSum = pct(rng_) > 65;
            for (int id = 0; id < 22 && id < static_cast<int>(items_->size()); ++id) {
                if (id == 5) continue;  // Colony Base excluded 0x3f52d
                const PlanetItem& pi = (*items_)[id];
                if (!requiresAvailable(pi.reqByte, static_cast<int>(tree_->all().size()),
                                       ownedTech[o]))
                    continue;  // S4 research law
                if (pi.upop > storedCapFor(s) - usedPop) continue;  // 0x3f587
                bool built = false;
                for (int it : ps.items)
                    if (it == id) { built = true; break; }
                if (!built) {
                    if (pi.cost >= 70 * ind0) break;  // ABORT scan 0x3f6ee
                    pick = id;                        // immediate pick 0x3f6f0
                    break;
                }
                int col = 0;
                switch (needClass) {  // stub columns (income-law.md S9)
                    case 0: col = pi.ind; break;
                    case 1: col = pi.res; break;
                    case 2: col = pi.pros; break;
                    default: col = pi.mpop; break;
                }
                int score = useSum ? (pi.ind + pi.res + pi.pros + pi.mpop) : col;
                if (score > bestScore) {  // strict > 0x3f713 (jle keeps first)
                    bestScore = score;
                    bestItem = id;
                }
            }
            if (pick < 0 && bestItem >= 0) pick = bestItem;  // scan end w/ built-best
            }  // t201: normal-scorer guard (chain pick skips scoring entirely)
        }
        if (pick < 0) continue;
        if (itemIsSurface(pick)) {
            int surface = 0;
            for (int it : ps.items)
                if (itemIsSurface(it)) ++surface;
            // T38 ROCK-SKIP [verified]: builds prefix-pack over NON-ROCK
            // cells (zero |8 item bytes ever; 350 mid-event rock holes
            // below the prefix) — effective capacity is the buildable
            // cell count, the +0x1c analog (empty NON-rock count,
            // 71762/72066 recs).
            int buildable = 0;
            for (int k = 0; k < ps.surfaceCells; ++k)
                if (!(ps.cellClasses[k] & 8)) ++buildable;
            if (surface >= buildable) continue;  // +0x18 seeded per S10
        }
        ps.pendingItem = pick;
        ps.buildAcc = 0;
    }
}

bool Campaign::orderProject(int star, int item, int cell) {
    // t406 PROJECT SET — fn 0x38840 cmd2 gates, verbatim order (see header;
    // citations docs/re/_wip_t406.md F3 + P2/P5). Silent reject = the vendor
    // shape (recalc + return; SOUNDCHANNEL 0 on every PLANETALLOC child).
    if (star < 0 || star >= int(planets_.size())) return false;
    if (item < 0 || item >= 39) return false;                       // 0x388ec
    PlanetState& ps = planets_[star];
    if (ps.pendingItem >= 0) return false;                          // 0x388e2
    // tORBIT-CELL-B ORDER-TIME CELL VETO (0x38a72 cmd-2 leg): an ACTIVE cell
    // (slot word2 bit0 set) refuses a new order — 0x38b92 recalc-and-return-0
    // — UNLESS the item is 35 Automation on a cell NOT yet automated
    // (0x38a81 `cmp item,0x23 jne refuse`, 0x38a99 bit1 set refuse). An
    // INACTIVE cell (empty, or a cell whose build is merely QUEUED — byte1
    // written by 0x38b1b, bit0 clear) always proceeds past this gate (0x38a7f
    // je 0x38a9f); re-ordering a queued planet is blocked by the queue-busy
    // gate above. Without this veto the completion tail's ordered-cell branch
    // (0x3913d) would double-fill a slot the vendor refuses to stack. NOTE
    // the checker 0x3830c EXITS LEGAL on an own-active cell (rule G 0x385ee
    // jne-exit) — the vendor UI offers Build there and the WRITER silently
    // refuses; placementBlock models the checker, this gate models the writer.
    if (cell >= 0) {
        const int occ = cellItemAt(star, cell);
        if (occ >= 0 && (item != kAutomationItem ||
                         cellIsAutomated(star, cell)))
            return false;  // 0x38a7f/0x38a86/0x38a99 -> 0x38b92
    }
    const PlanetItem* pi = planetItem(item);
    if (!pi) return false;
    const int freePop = static_cast<int>(ps.pop) - usedPopFor(star); // 0x388f7
    if (freePop < pi->upop) return false;                           // 0x38922
    // 0x38b26: +0x54 := item; the acc word is untouched (resets 0x39290).
    // tPLACE-1 +0x52 LAW (0x38af5 clears, 0x38b12 stores the cell ONLY when
    // table flag bit 0x2 is clear): the human click's cell is RECORDED AT
    // ORDER TIME. Cell-less items (flags & 0x2) keep -1 (== 0xffff) and take
    // the picker at completion; a surface item ordered with no cell (-1) also
    // falls back to the picker [port default — the vendor UI always supplies
    // one for bit-0x2-clear items, checker 0x3830c runs first at 0x3b43d].
    ps.pendingItem = item;
    ps.pendingCell = (pi->flags & 0x2) ? -1 : cell;
    // tP9-SHIPBUILD-B1 (docs/re/_wip_tP9SHIPB1.md W6): every NEW ship order
    // starts at class 0 "Small" — the vendor's MEASURED creation seed. The
    // creation chain 0x40de0 -> 0x24918 (slot scan zeroes edx, 0x24965/
    // 0x24985) -> 0x4904c -> 0x49534 writes [rec+0xaa] := 0 with cap 5
    // (0x49556 cap_table[0]) and stamps the class NAME "Small" (0x4958b copy
    // runs because 0x4929c zeroed the name byte, failing the player-skip at
    // 0x49577). The old default 3 was the tORBITCELLC C3 outcome MODE, not
    // the seed; the vendor's fresh design shows Small with five grid cells
    // (user screenshot, _wip_t631SHIPBUILD2 F1). Per-order like before: a
    // class chosen for a cancelled project cannot leak forward.
    ps.pendingHullClass = 0;
    // t631-SHIPINPROG-A2: a NEW order starts a NEW record — the vendor's
    // 0x40de0 get/create hands the design window a record whose slot array
    // is all-0xff and [rec+0x15e] == 0 (recalc 0x49acc zeroes the stat block
    // on the created record). Slots are per-order like the class: what a
    // cancelled project's grid held cannot leak into the next ship.
    ps.pendingDesignSlots.fill(0xff);
    ps.pendingDesignFilled = 0;
    // tP10-SHIPNAME: a new order is a new record, so the NAME resets too —
    // the vendor's 0x49534 creation stamp re-stamps the class name because
    // 0x4929c zeroed the name byte (player-skip gate 0x49577 fails, ships.md
    // S18). The port's equivalent: unnamed until the dialog commits.
    ps.pendingDesignNamed = false;
    ps.pendingDesignName.clear();
    return true;
}

// tPLN2-6 ACCESSORS (vendor cell-record view; docs/re/_wip_tPLN26.md A6/A8).
// tORBIT-CELL-B: THIS IS THE ACTIVE VIEW (slot word2 bit0), NOT the byte1
// occupancy view. The vendor's slot byte1 is written AT ORDER TIME (fn 0x38840
// cmd-2 leg 0x38b1b `mov BYTE [edi+1],dl` — every item except Automation 35,
// which 0x38b16 je-skips; docs/re/_wip_tORBITCELL.md F6b), while word2 bit0
// (ACTIVE) is set only at completion 0x3917a. ps.items mirrors the ACTIVE set
// (the recalc 0x38ba4 gates every income contribution on bit0, 0x38ca4/
// 0x38cb8 `and edi,1; je 0x38c07`, and skips item 0x17 outright at 0x38c07 —
// so a queued build contributes NOTHING until completion).
int Campaign::cellItemAt(int star, int cell) const {
    if (star < 0 || star >= int(planets_.size())) return -1;
    const PlanetState& ps = planets_[size_t(star)];
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
        if (ps.itemCells[i] == cell) return ps.items[i];
    return -1;  // vendor slot byte1 == 0xff (empty)
}

// tORBIT-CELL-B OCCUPANCY VIEW (slot byte1, 0x38b1b order-time write). The
// vendor PAINT arm 0x3c8f6 reads the slot's ITEM BYTE only — never word2
// bit0 — so a QUEUED build paints in its cell for the whole construction
// window (F3/F6b; measured: 440/440 kind-1 under-construction ship records
// already carry the slot marker, scripts/tORBITCELL1_vendor_binding.py 240
// saves). The port models the queue as (pendingItem, pendingCell) instead of
// a slot entry (ps.items stays the ACTIVE set, which the recalc's bit0 gate
// requires), so the occupancy view = ACTIVE items UNION the pending pair.
// Item 35 excluded: 0x38b16 `cmp dl,0x23 / je` skips the byte1 write for
// Automation, so automating a cell keeps the STRUCTURE's byte1 (the ACTIVE
// loop above returns it; automating an EMPTY cell leaves byte1 0xff).
int Campaign::cellItemOccupied(int star, int cell) const {
    if (star < 0 || star >= int(planets_.size())) return -1;
    const PlanetState& ps = planets_[size_t(star)];
    const int active = cellItemAt(star, cell);
    if (active >= 0) return active;
    if (ps.pendingItem >= 0 && ps.pendingItem != kAutomationItem &&
        ps.pendingCell == cell)
        return ps.pendingItem;
    return -1;
}

bool Campaign::cellIsAutomated(int star, int cell) const {
    if (star < 0 || star >= int(planets_.size())) return false;
    const PlanetState& ps = planets_[size_t(star)];
    return cell >= 0 && cell < int(ps.cellAutomated.size()) &&
           ps.cellAutomated[size_t(cell)] != 0;
}

// tPLN2-6 COST OPERAND (fn 0x394d8 verbatim, A8/A12): price the queue from
// THE CELL'S item byte; triple ONLY when that byte == 35 AND the priced cell
// is the queue cell (the 0x3954a cmp si,[+0x52] is tautological at every
// production call site — tSYSSCR-14 F2). Cell-less queue: the vendor returns
// 0xffff (never completes, A13 seam S4); the port keeps the tSYSSCR-14
// pending-item law there.
int Campaign::pendingCostFor(int star) const {
    if (star < 0 || star >= int(planets_.size())) return 0;
    const PlanetState& ps = planets_[size_t(star)];
    if (ps.pendingItem < 0) return 0;
    // t631-SHIPINPROG-A2 THE SHIP LEG 0x394fd: item 0x17 does NOT price from
    // the planitem table — 0x394fd `cmp bl,0x17 / jne 0x3952c` branches to
    // 0x39502, which resolves the record on the queue cell via 0x396cc and
    // calls 0x4a41c ON THAT RECORD (hull table {70,170,240,410} indexed by
    // [rec+0xa7]>>24 + FUN_0004a3d4's per-slot sum of gizmo +0x46 Industry
    // over slots [0, cap) EXCLUSIVE). The record mid-build IS the kind-1
    // design the window edits (0x4da32 binds it), so gizmos placed on the
    // grid while building RAISE the price the accumulator is measured
    // against. The port's record springs into existence at completion, so
    // the price is computed from the queue pair's pending design here.
    // (The old table-cost path gave Ship's planitem COST 20 — the LAUNCH
    // cost, not the build cost.)
    if (ps.pendingItem == itemId("Ship")) {
        static const int kHullCost[4] = {70, 170, 240, 410};  // obj1 0x687c
        static const int kCap[4] = {5, 10, 15, 25};  // 0x6842 u16 stride 2
        const int hc = ps.pendingHullClass;
        const int hull = (hc >= 0 && hc < 4) ? kHullCost[hc] : 0;
        int mods = 0;
        const int cap = (hc >= 0 && hc < 4) ? kCap[hc] : 0;
        for (int s = 0; s < cap && s < 25; ++s) {  // 0x4a3ec EXCLUSIVE bound
            const int gid = ps.pendingDesignSlots[size_t(s)];
            if (gid == 0xff) continue;  // 0x4a3f5
            if (const Gizmo* g = gizmoAt(gid)) mods += g->industry;  // +0x46
        }
        return hull + mods;
    }
    if (ps.pendingItem != kAutomationItem)
        return buildCostWord((*items_)[ps.pendingItem].cost, ps.pendingItem);
    // MODE-2 AUTOMATE queue (pendingItem == 35): the vendor prices from the
    // QUEUE CELL'S item byte (0x394f1) — the structure being automated —
    // tripling ONLY when THAT byte is 35 (0x39545). Automating a cell that
    // literally carries item 35 (the mode-0 build of 35, 0x38948 wrote it)
    // costs 3xCOST(35); automating a normal structure costs ITS table COST
    // (A12). An empty priced cell (port defers the mode-0 byte1 write to
    // completion; the vendor prices the ALREADY-WRITTEN byte) prices the
    // pending item — buildCostWord's x3-on-35 is exactly the vendor's byte-
    // 35 x3 there (tSYSSCR-14 P2/P3). Cell-less queue: same path (the
    // vendor returns 0xffff and never completes — seam S4, A13).
    const int cellItem = ps.pendingCell >= 0 ? cellItemAt(star, ps.pendingCell)
                                             : -1;
    const int priced = cellItem >= 0 ? cellItem : ps.pendingItem;
    const int base = (*items_)[size_t(priced)].cost;
    return priced == kAutomationItem ? base * 3 : base;
}

bool Campaign::automateCell(int star, int cell) {
    // tPLN2-6 AUTOMATE LAW (fn 0x38840 MODE 2 0x38a38..0x38b89 + completion
    // 0x391fe..0x3920d; popup msg-0x3a handler 0x3da8e; law block + citations
    // on the declaration in campaign.h; measurement docs/re/_wip_tPLN26.md
    // A2/A3/A6/A8/A11/A12). Silent refusal (0x38b92 recalc-return-0; the
    // popup dismisses either way, 0x3da8e parent msg 0x32).
    if (star < 0 || star >= int(planets_.size())) return false;
    PlanetState& ps = planets_[size_t(star)];
    // GATE 1 — checker 0x3830c(world, cell, 35) (0x38a65 je-refuse). The
    // popup composes the button under the SAME call (0x3d533), so button
    // visibility and order legality are ONE predicate. Legs (rule letters
    // per _wip_tPLN24/A5): REQUIRES row 51; pop headroom pop - used >=
    // UPOP(35) = 1 with the QUEUED project's UPOP given BACK (0x383dd);
    // rule D ruins refusal; RULE F 0x38576 (item 35 only): cell ACTIVE,
    // cell item != Ship, NOT already automated. Rule G adjacency is a no-op
    // for item 35 (0x385ff skip) — placementBlock exempts it.
    const int surf = ps.surfaceCells;
    if (cell < 0 || cell >= surf + 10) return false;  // 0x3843a slot cap
    if (!(ps.cellClasses.size() > size_t(cell) &&
          !(ps.cellClasses[size_t(cell)] & 8)))
        return false;  // rule D 0x38519: ruins XOR non-dig -> veto
    const int cellItem = cellItemAt(star, cell);
    if (cellItem < 0) return false;      // 0x3859c: cell not ACTIVE
    if (cellItem == itemId("Ship")) return false;  // 0x385a0
    if (cellIsAutomated(star, cell)) return false;  // 0x385a6/0x38a8c
    const PlanetItem* pi = planetItem(kAutomationItem);
    if (!pi) return false;
    // LEG A REQUIRES (0x38364..0x383ad): restree row 51 owned by this race,
    // else the checker exits ILLEGAL (ebp == 0) before rule F.
    if (!requiresAvailable(pi->reqByte, techCountTotal(), playerTechs()))
        return false;
    // Pop headroom 0x383b3..0x3841d: pop - WORD[+0x4c] + UPOP(BYTE[+0x54])
    // >= UPOP(35). The vendor's +0x4c INCLUDES the queued item's UPOP (the
    // 0x38e16 leg charges UPOP(35) while +0x54==35 — now also modelled in
    // usedPopFor) and the checker ADDS IT BACK here. The port's usedPopFor
    // charges only a QUEUED 35 (active items + governor35 + pending-35), so
    // the add-back cancels exactly that charge: headroom = pop - used +
    // (pending==35 ? UPOP(35) : 0).
    int used = usedPopFor(star);
    if (ps.pendingItem == kAutomationItem) used -= pi->upop;  // 0x383dd
    if (int(ps.pop) - used < pi->upop) return false;
    // GATE 2 PASSES. TAIL 0x38a9f: DISPLACE the current queue (the vendor
    // scuttles a queued ship 0x38ab0 and erases an inactive old queue cell's
    // item byte 0x38ae2; the port keeps pending items OFF cells until
    // completion, so both collapse to the queue replace — seam S2), then
    // queue (cell, 35) WITHOUT touching the cell's item byte (0x38b16).
    ps.pendingItem = kAutomationItem;  // 0x38b26 BYTE[+0x54] := 35
    ps.pendingCell = cell;             // 0x38b12 WORD[+0x52] := cell
    return true;  // 0x38b75 ebp := -1 after the 0x38ba4 recalc
}

bool Campaign::abandonCell(int star, int cell) {
    // tPLN2-1 ABANDON LAW (fn 0x38840 mode 1, 0x389be..0x38a37; popup msg
    // 0x35 handler 0x3d84c). Citations docs/re/_wip_tPLN2-1.md P4/P5/P7.
    if (star < 0 || star >= int(planets_.size())) return false;
    PlanetState& ps = planets_[star];
    // Locate the cell's item (port analog of the slot record BYTE[edi+1]:
    // items/itemCells hold ACTIVE slots only; an unlisted cell is EMPTY).
    int idx = -1;
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
        if (ps.itemCells[i] == cell) { idx = int(i); break; }
    if (idx < 0) {
        // 0x389c1: BYTE[edi+1] == 0xff -> 0x38b92 recalc, return 0. But
        // byte1 is the OCCUPANCY byte written AT ORDER TIME (0x38b1b,
        // tORBIT-CELL-B F6b): a QUEUED build's cell carries its item byte
        // with word2 bit0 CLEAR, and abandoning it takes the vendor's
        // INACTIVE leg — 0x38a05 frees byte1 (the MPOP refusal at 0x389f2
        // fires only when bit0 is SET, so a queued cell is never refused),
        // and 0x38a13 cancels the queue when +0x52 names this cell. The
        // popup's ship leg 0x3d867 kills the cell's kind-1 record via
        // 0x49d2c; the port creates the ShipInTransit only at completion
        // (named seam W2(a)), so mid-build there is no record to kill.
        // Item 35 excluded: 0x38b16 never writes its byte1, so automating
        // an EMPTY cell leaves byte1 0xff -> the vendor refuses (0x389c1).
        if (ps.pendingItem >= 0 && ps.pendingItem != kAutomationItem &&
            ps.pendingCell == cell) {
            ps.pendingItem = -1;  // 0x38a1f +0x54 := 0xff
            ps.pendingCell = -1;  // 0x38a19 +0x52 := 0xffff
            return true;          // 0x38a23 success
        }
        return false;
    }
    const int item = ps.items[idx];
    // Ship leg (0x3d84c: cell item == 0x17 -> 0x396cc -> 0x49d2c death
    // handler BEFORE the general destroy leg). The vendor resolves THE
    // CELL'S OWN SHIP — 0x3d856 `mov dx,WORD [win+0xab]` (the hovered cell)
    // then 0x3d862 call 0x396cc(planet, cell), whose return is the ship whose
    // marker is in THAT cell (word2 high byte) — and kills THAT record.
    // tORBIT-CELL (docs/re/_wip_tORBITCELL.md F4): the port's previous
    // first-orbiter-at-this-star erase killed a DIFFERENT ship whenever the
    // planet hosted more than one orbiter — measured real on the user's
    // turn-1086 save (work/r1/playcap/save/41.sav planet member 0x26f095,
    // three orbiters at cells 73/75/76). Cell-keyed, like the vendor.
    if (item == itemId("Ship")) {
        for (size_t i = 0; i < orbiters_.size(); ++i)
            if (orbiters_[i].orbitStar == star &&
                orbiters_[i].orbitCell == cell) {
                orbiters_.erase(orbiters_.begin() + i);
                break;
            }
    }
    // REFUSAL GATE (0x389e1..0x389ff, SILENT): signext(MPOP) > cap - pop.
    // The port vector holds ACTIVE slots only, so the vendor's active-bit
    // conjunct is always true here.
    if (item >= 0 && item < int(items_->size())) {
        const int mpop = (*items_)[item].mpop;   // item row byte +3 (P7)
        const int capMinusPop = storedCapFor(star) - static_cast<int>(ps.pop);
        if (mpop > capMinusPop) return false;    // 0x38b92: recalc, return 0
    }
    // DESTROY (0x38a05/0x38a09): slot byte := 0xff, word := 0 — word2 := 0
    // ALSO CLEARS the AUTOMATED bit1 (tPLN2-6: an abandoned-then-rebuilt
    // cell is NOT automated; the only bit-1 writer is completion 0x3920d).
    ps.items.erase(ps.items.begin() + idx);
    if (idx < int(ps.itemCells.size()))
        ps.itemCells.erase(ps.itemCells.begin() + idx);
    if (cell >= 0 && cell < int(ps.cellAutomated.size()))
        ps.cellAutomated[size_t(cell)] = 0;  // 0x38a09 word2 := 0
    // BUILD-QUEUE CANCEL (0x38a13: cmp cx, WORD[esi+0x52]) — the queued
    // project is keyed BY CELL and dies with it: +0x52 := 0xffff AND
    // +0x54 := 0xff (pendingCell + pendingItem).
    if (ps.pendingCell == cell) {
        ps.pendingCell = -1;
        ps.pendingItem = -1;
    }
    return true;  // 0x38a23: ebp := -1 -> return -1 (SUCCESS) after recalc
}

// t631-COLONIZE-EXEC — THE HUMAN COLONIZE COMMIT LEG (D46).
// Full TRIGGER->PREDICATE->RESOLVER chain with roles: docs/re/
// _wip_t631COLONIZE.md "THE COMMIT LEG FULLY DECODED". objdump-verified
// order in the planet-window click handler 0x3aa0a msg-4 leg:
//   0x3affe  PREDICATE window+0xab == 5 (the armed Create-Colony mode; the
//            ARM is button 52's parent msg 0x32 param 0xc -> 0x3b5cb)
//   0x3b00e  RESOLVER-fetch ship = 0x396cc(planet, popup+0xab ship cell)
//   0x3b01a  PREDICATE colonizer gizmo slot 0x49768(ship, 0x47)
//   0x3b02c  RESOLVER consume 0x496e4(ship, slot)  <-- SPENT FIRST
//   0x3b052  PREDICATE planet owner == 0xff; owned -> error string 0x1ea2
//            via 0x2a428 and the handler FALLS THROUGH (0x3b068 -> 0x3b06d,
//            no return), so the vendor's own guard is a non-returning error
//            report and the EFFECTIVE gate is the button predicate 0x3d444
//            (which hides 52 whenever the planet is owned). The port REFUSES
//            outright: identical observable behaviour for every state the
//            vendor can actually reach, and it never spends a gizmo on a
//            planet the button would not have offered.
//   0x3b091  RESOLVER planet.owner := [ship+0x56] (the ship's owner)
//   0x3b0a3  star visibility byte |= 1<<owner (the t192 claim-visibility
//            pair extends it to both star mask bytes, as the arrival path does)
//   0x3b0a6  RESOLVER pop := 2 (income-law.md S6e)
//   0x3b0b3  day stamp [planet+0x67] := ds:0x12e10 (the Surface-Mega-Shield
//            chain's stamp field, income-law.md S14 — the port's analog is
//            PlanetState::emergencyStamp; NOT modelled here, named residue)
//   0x3b0bd  RESOLVER activator 0x38840 mode 0 with item = +0xab (5 = Colony
//            Base) and cell = +0xae WORD = THE CELL THE PLAYER CLICKED.
//            NO RNG: the picker 0x38818 belongs to the AI arrival chooser
//            0x41d7b, not to this leg.
//   0x3b0d6  PRESENTATION the Colony Report notice (string 0x1c -> help.txt
//            :3032) — the port's "colonised" event line.
bool Campaign::createColony(int owner, int fleetIdx, int orbiterIdx,
                            int cell) {
    // PREDICATE 0x3b00e: the commit operates on THE POPUP'S SHIP, addressed
    // by the caller's fleetRows() key. Only an ORBITING ship has a popup cell
    // (the builder 0x3d3e6 is the cell-byte-0x17 branch), so a transit record
    // is not a legal subject here.
    const ShipInTransit* probe = fleetRowAt(fleetIdx, orbiterIdx);
    if (!probe) return false;
    if (probe->orbitStar < 0) return false;  // no orbit cell -> no popup
    if (probe->owner != owner) return false;  // the popup belongs to the owner
    const int star = probe->orbitStar;
    if (star < 0 || star >= int(planets_.size())) return false;
    // PREDICATE 0x3b01a: a Colonizer gizmo (cidx 0x47) must be aboard.
    if (!shipCarriesColonizer(*probe)) return false;
    // PREDICATE 0x3b052: the planet must be UNOWNED (the port's owner_ uses
    // -1 where the vendor stores 0xff).
    if (owner_[star] >= 0) return false;
    // PREDICATE: the CLICKED CELL must admit item 5 (Colony Base). The
    // checker 0x3830c legs for item 5 (docs/re/income-law.md T42 +
    // planetview.cpp placementBlock): rule A 0x38446 grants via item flags
    // bit0; the item<31 XOR 0x384e0/0x38515 requires a SURFACE cell (item 5
    // is a surface row, kSurfaceItemCount > 5); rule D 0x38519 vetoes ROCK;
    // adjacency is SKIPPED for item 5 at 0x385f6. The activator additionally
    // refuses an OCCUPIED cell (0x38840 mode 0 will not overwrite a slot).
    const PlanetState& psCheck = planets_[size_t(star)];
    if (cell < 0 || cell >= psCheck.surfaceCells) return false;
    if (cell < int(psCheck.cellClasses.size()) &&
        (psCheck.cellClasses[size_t(cell)] & 8))
        return false;  // 0x38519 rule D: rock vetoes Colony Base (FLAG byte 0)
    for (int c : psCheck.itemCells)
        if (c == cell) return false;  // activator occupied-refuse
    // ---- RESOLVERS, in the vendor's order (0x3b02c first) ----
    // 0x3b02c CONSUME ONE colonizer (0x496e4 = the gizmo REMOVE fn ported as
    // removeDesignGizmo: clear the slot, --filled). The subject is THE ONE
    // SHIP the popup named (0x396cc resolves the popup's cell to a single
    // record), so the consume runs on that record's index, not on "any ship
    // at the star". Refusals above mutated nothing.
    bool consumed = false;
    if (orbiterIdx >= 0 && orbiterIdx < int(orbiters_.size())) {
        for (int slot = 0; slot < 25 && !consumed; ++slot) {
            if (int(orbiters_[size_t(orbiterIdx)].designSlots[size_t(slot)]) ==
                int(kCidxColonizer))
                consumed = removeDesignGizmo(size_t(orbiterIdx), slot);  // 0x496e4
        }
    }
    if (!consumed) return false;
    // 0x3b09c owner := the SHIP's owner byte.
    owner_[star] = owner;
    // 0x3b0a3 star visibility bits (both mask bytes, t192/t284 pair).
    starLaneVis_[star] |= static_cast<char>(viewerMaskFor(owner));
    starSelVis_[star] |= static_cast<char>(viewerMaskFor(owner));
    // 0x3b0a6 pop := 2 (income-law.md S6e; NOT capBase — the vendor does not
    // re-seed +0x55 here, so the t41 seedColonyBaseColony RNG path is the AI
    // ARRIVAL path's shape, not this one).
    PlanetState& ps = planets_[size_t(star)];
    ps.pop = 2;
    // 0x3b0bd activator mode 0: Colony Base at THE CLICKED CELL (no RNG).
    const int cb = itemId("Colony Base");
    if (cb >= 0) {
        ps.items.push_back(cb);
        ps.itemCells.push_back(cell);
    }
    // 0x3b0d6 the Colony Report notice (help.txt:3032) — the port's event
    // line, same shape the aggregate arrival path emits.
    events_.push_back({turn_,
                       "owner " + std::to_string(owner) + " colonised " +
                           galaxy_.stars[star].name,
                       star});
    return true;
}

bool Campaign::shipLeaveOrbit(size_t idx) {
    // LEAVE-ORBIT LAW (0x49d30 fn 0x49db9..0x49de5 + FUN_000220a8
    // 0x22112..0x22130, docs/re/_wip_tSHIPORBIT.md W1.3): kind byte +0x58
    // goes 3 -> 4 and the parent pointer +0x59 RE-POINTS from the PLANET
    // record to that planet's STAR record ([parent+0xa]>>16 -> star base
    // 0x13bc5), then the planet's item-23 slot is FREED (0x49de0: slot
    // byte1 := 0xFF, word2 := 0xffff via 0x396cc(planet, +0x52)). Port
    // analog: move the record out of orbiters_ into fleet_ (kind-4 analog),
    // clear orbitStar, and free the build planet's Ship item slot. The
    // record's star (its `from`) IS the system — the port's star analog of
    // the star-record re-point.
    if (idx >= orbiters_.size()) return false;
    ShipInTransit sh = orbiters_[idx];
    orbiters_.erase(orbiters_.begin() + idx);
    sh.orbitStar = -1;
    sh.target = sh.from;  // kind-4 analog: the record's system (no lane)
    fleet_.push_back(sh);
    // tORBIT-CELL 0x49de0 SLOT-FREE LEG IS CELL-KEYED, NOT FIRST-MATCH
    // (docs/re/_wip_tORBITCELL.md F4). The vendor's leave-orbit reads the
    // CELL NUMBER off the planet (0x49d6a dx = [planet+0x52]), ASSERTS the
    // cell resolves back to this very ship (0x49d8d call 0x396cc, 0x49d92
    // `cmp eax,ecx` / je, reporter msg 0x297 at 0x8517f), and only then frees
    // THAT cell: 0x49de0 `BYTE [[planet+0x10] + cell*4 + 1] := 0xff`. The
    // cell -> ship binding is the slot's word2 HIGH BYTE (setter 0x39760
    // 0x397fa/0x39806 `word2 = (word2 & 0xff) | (shipIdx << 8)`), measured on
    // 220 saves: every one of 1280 kind-3 ships is named by its parent
    // planet's item-23 slot marker, and 0 item-23 slots anywhere lack a
    // marker (scripts/tORBITCELL1_vendor_binding.py).
    // THE PORT'S BUG: freeing the FIRST item-23 entry frees a DIFFERENT
    // SHIP'S CELL whenever a planet hosts more than one orbiter — measured
    // real on the user's own turn-1086 save (work/r1/playcap/save/41.sav
    // planet member 0x26f095 hosts orbiters at cells 73/75/76, markers
    // 25/3/31). Freeing the wrong cell leaves the DEPARTED ship's cell
    // holding item 23 with no orbiter behind it, which is exactly the
    // fall-through that draws planitem record 23 = the Orbital Missile Base
    // icon in the planet view (ui.cpp's orbital arm), i.e. D44 item 8 by a
    // route the tSYS2-SHIPART owner-key fix could not explain.
    // Vendor parity: free the cell named by the ship's binding
    // (orbitCell == the vendor slot marker); if it names no item-23 entry,
    // free NOTHING — the vendor asserts rather than freeing a stranger's slot.
    if (sh.from >= 0 && sh.from < int(planets_.size()) && sh.orbitCell >= 0) {
        PlanetState& ps = planets_[size_t(sh.from)];
        for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
            if (ps.items[i] == itemId("Ship") && ps.itemCells[i] == sh.orbitCell) {
                ps.items.erase(ps.items.begin() + i);
                ps.itemCells.erase(ps.itemCells.begin() + i);
                break;
            }
    }
    return true;
}

void Campaign::researchPhase() {
    for (size_t o = 0; o < ownedTech.size(); ++o) {
        // OQ-013 CLOSED (research.md §7): the original loads only the 66
        // main-tree rows, so variants are not in play -> includeVariants=false.
        auto avail = tree_->available(ownedTech[o], /*includeVariants=*/false);
        if (queuedTech[o] < 0 || ownedTech[o][queuedTech[o]]) {
            // tRESEARCH-EVENT PICK GATE (D38 item 5; fn 0x3ea54
            // 0x3eaef..0x3eb1d, docs/re/_wip_tRESEVENT.md F1/F4): the picker
            // 0x40018 runs for a row whose target word (DAT_0x76492) is
            // 0xffff, and for the PLAYER row ONLY when the SELF-MANAGED
            // toggle DAT_0x764ae == -1. The shipped scenario MEASURES the
            // toggle at 0 (bank-t1086-preplay/50.sav pointer-law read,
            // cadence control exact) => the HUMAN queue stays IDLE until the
            // research-window picker writes the target (0x47e34). The old
            // kPlayer cheapest-available auto-pick was a PORT DEFAULT with NO
            // vendor counterpart (the tLISTLABEL-1 note's build-side twin).
            // IDLE leg is the vendor's own: 0x46bb9/0x46bcb target==0xffff ->
            // progress := 0 (0x46b90) and NO accrual; the RES bucket is a
            // per-turn REBUILD (0x46af5 zeroes it every turn), so an idle
            // turn CONSUMES the bucket — res[o] = 0 below, no carry-over.
            const bool mayPick = (o != static_cast<size_t>(kPlayer)) ||
                                 autoResearch_;
            if (!mayPick) {
                queuedTech[o] = -1;
                techProgress[o] = 0;
                res[o] = 0;  // bucket rebuild consumed (0x46af5..0x46b22)
                continue;
            }
            if (avail.empty()) {
                // Vendor 0x40093 count==0 -> the picker returns WITHOUT
                // writing the target word (0x4016c), and the apply loop's
                // bucket is a per-turn REBUILD consumed regardless
                // (0x46af5 zeroes it every turn) — so the stockpile zeroes
                // too, and a previously-stale queue is NOT cleared here.
                res[o] = 0;
                continue;
            }
            {
                // t93 (OQ-016): AI PICK LAW = FUN_00040018 (body
                // 0x40018..0x40175, disassembly re-verified t93 —
                // docs/re/aicode.md §3c/§3d). Replaces the UNCITED
                // uniform-random pick. Tiers:
                //  1. Candidates: avail above IS the 0x4002e..0x40083
                //     build (row order, skip owned, prereq-chain legality
                //     == FUN_00046d3c), truncated to the vendor cap 0x20
                //     (cmp edi,0x20 @0x40044).
                //  2. Sentinel (0x400b3..0x400da): DAT_00074902 bit —
                //     live-measured 0x0f, EVERY shipped-scenario AI (t92).
                //     rng%100 < 45 (idiv 0x400d3, cmp edx,0x2d) sets
                //     chosen=-2, which exits the preferred scan at guard
                //     0x400fb. The uniform leg 0x40134 tests chosen>=0,
                //     so -2 is OVERWRITTEN, never stored: the sentinel
                //     skips the PREFERRED BIAS, not the pick (§3d — this
                //     corrects §3c's "no pick this turn" note). Modelled
                //     as aiResearchPreferred(sentinelHit) + fallback
                //     below; one rng draw per pick opportunity mirrors
                //     0x400c4, the fallback draw mirrors 0x4013f.
                //  3. Preferred scan (0x400e1..0x40134): first candidate
                //     (lowest row index) that is a member of the 23-word
                //     static list 0x67be wins — membership degenerates to
                //     {1,47} on the live 66-row table (§3c math); match
                //     stores once (re-guards 0x400fb/0x4010d).
                //  4. Fallback (0x4013f): uniform rng % candidate-count.
                const size_t ncand = std::min<size_t>(avail.size(), 32);  // cap 0x20 @0x40044
                const bool sentinelHit = (rng_() % 100) < 45;  // 0x400c4..0x400d8
                int chosen = aiResearchPreferred(
                    std::vector<int>(avail.begin(), avail.begin() + ncand), sentinelHit);
                if (chosen < 0) {
                    std::uniform_int_distribution<size_t> pick(0, ncand - 1);
                    chosen = avail[pick(rng_)];  // 0x4013f
                }
                queuedTech[o] = chosen;
            }
        }
        const Tech& tq = tree_->all()[queuedTech[o]];
        // tRS-V2w APPLY LAW (cited, see researchProgressAdd header): the
        // vendor adds TRUNC((bucket+1)^0.85), not the raw stockpile. Zero
        // adds nothing; the stockpile is CONSUMED either way (the vendor
        // zeroes the bucket race-wide each turn — 0x46b0d/0x46b24 rebuild).
        const double add = researchProgressAdd(res[o]);
        const int bucket = static_cast<int>(res[o]);  // dbg: pre-consume
        techProgress[o] += add;
        techRate_[o] = res[o];      // t408 display-only ETA denominator
        res[o] = 0;
        if (dbgRes_)  // tRS-V2w instrument: one line/owner/turn
            std::printf("dbg-res t%d owner %d bucket %d add %d prog %.0f cost %d\n",
                        turn_, static_cast<int>(o), bucket,
                        static_cast<int>(add), techProgress[o], tq.runtimeCost());
        if (techProgress[o] >= tq.runtimeCost()) {
            ownedTech[o][queuedTech[o]] = true;
            seenTech[o][queuedTech[o]] = true;  // tSYSSCR-12 S6: completion
                            // sets BOTH bytes (0x46c4d + 0x46c5d)
            events_.push_back({turn_, "owner " + std::to_string(o) + " researched " + tq.name});
            // tRESEARCH-EVENT (D38 item 5) event00 NOTICE: FUN_0x46aec
            // completion tail posts ring topic 0 (0x55a60, eax=0x7a35c,
            // edx=ecx=0) ONLY when the completing race is the player
            // (gate 0x46c70 cmp byte[0x7458e]); AI completions post NOTHING.
            // Text VERBATIM help.txt event00 (extracted/ascend00/help.txt
            // lines 2513-2528): "%s Science Report: Our researchers have
            // discovered %s." (race, tech). t631-POPUPTEXT: arg1 IS THE
            // RACE NAME — topic-0 handler 0x2ac25 pushes the pointer
            // 0x74590 + 20*specnum (specnum = byte[0x12e17 + 494*byte[0x7458e]],
            // the player dip row's species byte) as the FIRST %s; arg2 is the
            // restree tech name (the dispatcher's 0x74746+75*row pointer,
            // pushed at 0x2ac2d). docs/re/_wip_t631POPUPTEXT.md F1.
            if (o == static_cast<size_t>(kPlayer)) {
                events_.push_back({turn_,
                    std::string(playerRaceName()) +
                        " Science Report: Our researchers have" +
                        " discovered " + tq.name + ".",
                    -1, 0});
                // tRES2-1: the vendor runs FUN_0x46cac at 0x46c96 IMMEDIATELY
                // after the event00 post (inside the player-only leg — the
                // jne at 0x46c80 skips both for AI races).
                maybePostFirstShipNotice(int(o));
            }
            queuedTech[o] = -1;  // 0x46c67 target := 0xffff (IDLE until the
            techProgress[o] = 0; // player clicks a disk, 0x47e34 — NO re-pick)
        }
    }
}

void Campaign::shipOrderMarchPhase() {
    // t631-SHIPORDER MARCH PASS (advance() runs this BEFORE firstContactPhase
    // so an arrival notifies the entered system the SAME turn — the vendor
    // fires the notice at the march endpoint before combat resolution,
    // FUN_0004a74c 0x4a8c2 / tFIRSTCONTACT ordering note).
    // Ordered ships (orderTarget >= 0, set only by issueShipOrder — the
    // human order path, the vendor's ONLY way a human ship moves per
    // FUN_00040178's HOLD leg) walk ONE lane hop per turn toward the focus:
    // the vendor's issuer re-issues one gradient hop per mover pass (S11
    // one-hop law 0x41adf..0x41b60 + T4 round-robin "one sub-turn per day
    // until the ship arrives", ships.md S16/S17). Arrival resolves in the
    // SAME pass the final hop lands (the move-completion hook FUN_00049880
    // fires when walk == d, ships.md T1):
    //   UNOWNED + the ship carries a COLONIZER -> LANDS ONLY (t631-
    //     COLONIZE-EXEC, D46). The 0x41cf9 transport trio (pop := 2 0x41d5e,
    //     owner store 0x41d64, CB picker 0x41d7b) is the AI/aggregate
    //     chooser's SETTLEMENT RESOLVER, not a human trigger — the human
    //     colonizes through the Create Colony button commit leg 0x3aff0
    //     (Campaign::createColony). docs/re/_wip_t631COLONIZE.md.
    //   UNOWNED without a colonizer -> LAND, NO CLAIM (the user's General-4
    //     law; the vendor's landing gate FUN_00039810 requires the capture
    //     check for non-transports and an unowned planet admits no capture).
    //   OWNED (by anyone) -> LAND at the star (invasion of inhabited worlds
    //     is the combat/capture check FUN_00039a00, OUT OF SCOPE here —
    //     named residue; the port parks the ship in orbit, it does not
    //     invent a resolution).
    // NAMED RESIDUES: per-ship POWER budget (+0x88 multi-turn fuel) is not
    // modelled (one hop per turn is the cadence ceiling, ships.md T4); the
    // vendor's no-landing scatter (FUN_00049880 step 3, RNG jitter then
    // vanish) has no port analog — landed ships stay in orbit visibly.
    // ARRIVAL RESOLUTION deliberately lives in expansionPhase's claim loop,
    // NOT here: the aggregate model's pinned shape (test_firstcontact_-
    // alien_arrival_event08) is ship-at-target for one boundary ->
    // firstContactPhase notifies -> expansionPhase claims. An ordered ship
    // whose hop lands ON the focus simply stops moving (target ==
    // orderTarget) and is claimed/landed/cleared by that same loop, so the
    // arrival star notifies through the SAME contact path as an aggregate
    // launch (vendor: contact fires at the march endpoint, FUN_0004a74c
    // 0x4a8c2).
    for (auto& sh : fleet_) {
        // tP10-SHIPCMD-L4 POINT-ORDER MARCH (docs/re/_wip_tP10SHIPL4.md
        // F8c): the vendor's turn-engine case-7 arm 0x41c56 re-posts the
        // ship as queue-entry kind 3 ("march to point") every turn while
        // [+0x62]==0; the STEP MATH lives in that queue consumer and is NOT
        // yet decoded (named residue). The port steps toward the point at a
        // LABELLED rate kPointMarchStep: the exit-stub lane-mouth length
        // |T| = 25/22*d + 2000 world units (tP10SHIPORDER-F F3) at a
        // representative lane d, so a point order moves at roughly the
        // SPEED a lane order does (one lane hop per turn, S11). Arrival =
        // within one step of the point: snap and clear. TRANSIENT BY DESIGN:
        // the order never serialises (campaign.h pointOrder note). THE
        // INTERLOCK (0x41ca1: a pending target request clears [+0x5d]): a
        // LANE order issued after a point order wins and the point order
        // dies — checked first so the lane march below runs instead.
        if (sh.pointOrder && sh.orderTarget >= 0) sh.pointOrder = false;
        if (sh.pointOrder) {
            constexpr float kPointMarchStep = 2600.f;  // see note above
            const float dx = sh.orderX - sh.posX,
                        dy = sh.orderY - sh.posY,
                        dz = sh.orderZ - sh.posZ;
            const float d2 = dx * dx + dy * dy + dz * dz;
            if (d2 <= kPointMarchStep * kPointMarchStep) {
                sh.posX = sh.orderX;
                sh.posY = sh.orderY;
                sh.posZ = sh.orderZ;
                sh.pointOrder = false;
            } else {
                const float d = std::sqrt(d2);
                const float s = kPointMarchStep / d;
                sh.posX += dx * s;
                sh.posY += dy * s;
                sh.posZ += dz * s;
            }
            continue;  // a point-ordered ship holds its lane state (the
                       // vendor's kind-7 ship is an IN-SYSTEM field ship —
                       // kind gate 0x41c78 — it never hops a lane)
        }
        if (sh.orderTarget < 0) continue;  // aggregate launch: claim loop
        if (sh.target == sh.orderTarget) continue;  // arrived, pending claim
        const int next = laneHopFrom(sh.target, sh.orderTarget, sh.owner);
        if (next < 0) continue;  // path blocked (SA_BlockStarLanes this
                                 // turn): the order stands, the ship holds
                                 // position (vendor: no gradient -> no move)
        sh.from = sh.target;
        sh.target = next;
        // tQ11-SHIPARM-PORT ARRIVAL PLACEMENT (0x21f77 guard: seeds ONLY on
        // the lane-transit -> in-system transition, i.e. the FINAL hop that
        // lands the ship in the destination system). The vendor's placement
        // tail 0x21f77..0x2202f writes the +0x9e triple exactly when BYTE
        // [+0x58] flips 5 -> 4; mid-lane hops keep the lane-local march
        // fields and never touch +0x9e (ships.md S68 RUNTIME: the march never
        // writes galactic +0x9e). So the seed fires when the hop LANDS.
        // tP10-SHIPORDER-F: the seed takes the HOP's src/dst stars so it can
        // be placed at the destination's LANE MOUTH (unit(src-dst) *
        // (25/22*d+2000) + jitter, the measured exit-end stub vector —
        // docs/re/_wip_tP10SHIPORDERF.md F2b/F3/F4), not the star origin.
        if (sh.target == sh.orderTarget)
            seedShipFieldPos(sh, sh.from, sh.target);
    }
}

void Campaign::expansionPhase() {
    // Arrivals claim targets first (one lane per turn [inferred]).
    // t631-SHIPORDER: HUMAN-ORDERED ships (orderTarget >= 0, set only by
    // issueShipOrder) resolve HERE with the colonizer gate:
    //   UNOWNED + shipCarriesColonizer (cidx 0x47 in the design ring — the
    //     transport predicate: recalc 0x49b9b sets targetSlot +0x28 := -1
    //     exactly for colonizer-carriers, shipsim.h kCidxColonizer; the
    //     colonise-target chooser FUN_0x4105c is fed that carrier at
    //     0x40228, _wip_tSYSSCR17) -> the transport-arrival trio 0x41cf9:
    //     pop := 2 (0x41d5e) + owner store (0x41d64) + CB picker (0x41d7b),
    //     the same trio the aggregate branch below applies. User law
    //     General-4: "colonized only by visiting an empty planet with a
    //     ship that is equipped with a colonizer module".
    //   UNOWNED without a colonizer -> LAND, NO CLAIM (the landing gate
    //     FUN_00039810 requires the capture check FUN_00039a00 for
    //     non-transports; an unowned planet admits no capture).
    //   OWNED (by anyone) -> LAND at the star; invading an inhabited world
    //     is the capture check FUN_00039a00, OUT OF SCOPE (named residue —
    //     the port parks the ship in orbit, it invents no resolution).
    // Landing = FUN_00039810's kind-3 store (+0x58 := 3, +0x59 := planet
    // record, ring slot item-23): the port analog is orbiters_ with
    // orbitStar set; orbitCell -1 — a landed transport takes a free ring
    // SLOT, not a build cell (the port's orbitCell is the tORBIT-CELL build
    // binding; named residue). Ordered ships never take the aggregate
    // branch below: that loop is the AI auto-launch model, where the launch
    // itself is the chooser FUN_0x4105c's product (colonizer implied by
    // construction).
    // NAMED RESIDUES: per-ship POWER budget (+0x88 multi-turn fuel) is not
    // modelled (one hop per turn is the cadence ceiling, ships.md T4); the
    // vendor's no-landing scatter (FUN_00049880 step 3, RNG jitter then
    // vanish) has no port analog — landed ships stay in orbit visibly.
    for (ShipInTransit& sh : fleet_) {
        if (sh.orderTarget < 0 || sh.target != sh.orderTarget) continue;
        const int t = sh.target;
        if (t < 0 || t >= int(galaxy_.stars.size())) continue;
        // t631-COLONIZE-EXEC (D46 — THE HUMAN ARRIVAL CLAIMS NOTHING).
        // The previous block here claimed an unowned arrival that carried a
        // Colonizer (owner_ store + seedColonyBaseColony + "colonised"
        // event, the 0x41cf9/0x41d5e/0x41d64/0x41d7b trio). That was a
        // ROLE ERROR, not a disassembly error: the trio is the AI/aggregate
        // chooser's SETTLEMENT RESOLVER (chooser 0x4105c is fed the carrier
        // at 0x40228 — the launch itself implies the colonizer), and the
        // HUMAN trigger is the Create Colony BUTTON (static string id 52,
        // builder push 0x3d44b, dispatch 0x3d828 -> ARM 0x3b5cb -> commit leg
        // 0x3aff0 = Campaign::createColony). EVIDENCE-ROLE LAW D46: a
        // RESOLVER never licenses an automatic TRIGGER. Full chain:
        // docs/re/_wip_t631COLONIZE.md. An ordered (human) arrival therefore
        // LANDS ONLY, below.
        // LAND (FUN_00039810 kind-3 store +0x58:=3 / +0x59:=planet; the port
        // analog is the orbiters_ move below). t631-COLONIZE-EXEC also ports
        // the landing's RING-SLOT BINDING: 0x39810 writes the first EMPTY
        // ring slot's byte1 := 0x17 and hangs the record on that slot, so a
        // landed ship OCCUPIES a ring cell exactly like a built one (the
        // planet view then draws it through the cell -> ship-index
        // resolution 0x396cc, tPLN2-3). No free slot -> no binding
        // (orbitCell -1); the vendor's no-landing scatter stays the named
        // residue.
        sh.orbitStar = t;
        {
            // 0x39810 first-empty-ring-slot binding (surfaceCells..+10, the
            // same slot space the build-completion tail uses at 0x3917a).
            int slot = -1;
            if (t < int(planets_.size())) {
                PlanetState& lps = planets_[size_t(t)];
                std::vector<char> used(10, 0);
                for (size_t k = 0; k < lps.items.size() &&
                                    k < lps.itemCells.size(); ++k)
                    if (lps.itemCells[k] >= lps.surfaceCells &&
                        lps.itemCells[k] < lps.surfaceCells + 10)
                        used[size_t(lps.itemCells[k] - lps.surfaceCells)] = 1;
                int r = 0;
                while (r < 10 && used[size_t(r)]) ++r;
                if (r < 10) {
                    slot = lps.surfaceCells + r;
                    // Hang the record on the slot like a built ship (the
                    // byte1 := 0x17 write; ps.items is the ACTIVE set the
                    // recalc's 0x38c07 item-23 skip makes inert for income).
                    lps.items.push_back(itemId("Ship"));
                    lps.itemCells.push_back(slot);
                }
            }
            sh.orbitCell = slot;
        }
        sh.orderTarget = -1;  // order consumed at the focus (the vendor's
                              // cancel-at-destination 0x41a0b..0x41a4a)
    }
    // Drop LANDED ordered ships out of the transit vector into orbiters_
    // (the kind 4 -> 3 move, +0x58 store law tSHIP-ORBIT W1).
    for (auto it = fleet_.begin(); it != fleet_.end();) {
        if (it->orbitStar >= 0) {
            // tP10-SHIPORDER-G: kind 3 means the ORBIT-SLOT triple (y == 0
            // EXACT at the parent planet's orbit radius — census 420/420
            // kind-3 rows carry NO trace of the arrival seed's y = -192
            // plane, docs/re/_wip_tP10SHIPORDERG.md F2/F4c). The vendor's
            // 4->3 leg's stamping site is TRIGGER: UNKNOWN; the invariant is
            // the ported law, so re-stamp here exactly as at build
            // completion. Without this an arriving ship orbits at the
            // arrival-seed height below the field plane.
            seedOrbitSlotPos(*it, it->orbitStar,
                             colonisedOrbit(it->orbitStar));
            orbiters_.push_back(*it);
            it = fleet_.erase(it);
        } else {
            ++it;
        }
    }
    for (const ShipInTransit& sh : fleet_) {
        if (sh.orderTarget >= 0) continue;  // ordered ships resolved above
        // THE HOLD LAW (FUN_00040178 0x401ae..0x401c8, cited at the march
        // loop above): the mover forces the LOCAL PLAYER's idle ships to
        // HOLD — the auto chooser 0x402c4 is AI/autoplay-only and the
        // autoplay flag ds:0x10ba4 == 0 in 317/317 banked saves. So a
        // human record sitting in fleet_ with NO order neither moves nor
        // claims: it holds in system. This matters now that the Leave Orbit
        // button (0x3d8b0, ported t631-COLONIZE-EXEC) can put a human ship
        // into exactly that state — without this guard the aggregate claim
        // below would hand the player a COLONY for pressing Leave Orbit
        // (the D46 violation returning through a different door) and the
        // erase would then delete the ship. The AI keeps the aggregate
        // claim: its launch IS the chooser 0x4105c's product, launch-implied.
        if (sh.owner == kPlayer) continue;  // HOLD: no claim, no erase
        if (owner_[sh.target] < 0) {
            owner_[sh.target] = sh.owner;
            // CLAIM-VISIBILITY PAIR [documented default, t192 law extended]:
            // a claimed star carries the claimant's bits in BOTH star mask
            // bytes (+0x16/+0x17 analogs). seedVisibility() states the premise
            // (the click handler refuses to select a star without the bit);
            // t284 adds the producer consequence — FUN_00024274 tests the FAR
            // star's +0x17, so a colony without its owner's bit would prune
            // its own subtree out of the CONTROLLED count.
            starLaneVis_[sh.target] |= static_cast<char>(viewerMaskFor(sh.owner));
            starSelVis_[sh.target] |= static_cast<char>(viewerMaskFor(sh.owner));
            // settlement :=2 MEASURED (income-law.md S6e) + COLONY BASE
            // grant MEASURED t41 (r1_colony_items.py: 2720/2720 owned
            // records carry an active CB; every in-run colonisation
            // observation is CB-only pop 2 cap==seed+2).
            seedColonyBaseColony(sh.target);
            events_.push_back({turn_, "owner " + std::to_string(sh.owner) + " colonised " +
                                  galaxy_.stars[sh.target].name});
        }
    }
    // The aggregate model resolves a launch at the NEXT boundary regardless
    // of hop distance (one-shot BFS), so UNORDERED AI ships clear here.
    // t631-COLONIZE-EXEC: the HUMAN unordered record is KEPT — it is the
    // HOLD state (FUN_00040178 0x401ae..0x401c8 forces the local player's
    // idle ships to hold; the auto chooser 0x402c4 is AI/autoplay-only,
    // autoplay flag 0 in 317/317 saves). Erasing it would DELETE a ship that
    // just pressed Leave Orbit (0x3d8b0), and the claim loop above already
    // refuses to resolve it. An ordered ship mid-march (orderTarget >= 0,
    // not yet at the focus) likewise SURVIVES — it walks one lane per turn.
    fleet_.erase(std::remove_if(fleet_.begin(), fleet_.end(),
                                [](const ShipInTransit& s) {
                                    return s.orderTarget < 0 &&
                                           s.owner != kPlayer;
                                }),
                 fleet_.end());
    // Launch (docs/re/ships.md §5): precondition = the source star HAS a
    // Shipyard (vendor tutorial: it "makes building ships possible") and
    // the target is within the owner's researched drive range (§3). Hull
    // industry cost 20 [verified planitem row] charged per launch.
    const int shipCost = [&] {
        int id = itemId("Ship");
        return id < 0 ? 20 : (*items_)[id].cost;
    }();
    const int shipyardId = itemId("Shipyard");
    const int owners = cfg_.aiCount + 1;
    for (int o = 0; o < owners; ++o) {
        // t631-FREEPLANET (user defect General-4, docs/re/_wip_t631FREEPLANET.md
        // F2/F4): THE HUMAN NEVER AUTO-LAUNCHES. Vendor FUN_00040178
        // (0x40178, work/ascend_restored.bin, verbatim this iteration) runs the
        // per-ship auto-order pass every turn and, for a ship whose owner word
        // [rec+0x54]>>16 EQUALS the local player's race byte ds:0x7458e
        // (0x401ae cmp / 0x401b0 jne), takes the HOLD leg: order byte
        // [rec+0x5d] := 0 and target [rec+0x5e] := 0 (0x401c4/0x401c8) — the
        // auto-target chooser at 0x401d3 (FUN_0x4105c colonise-target argmax,
        // ships.md §11 AUTO-ORDER LAW) is reached ONLY for a non-player owner
        // (0x402c4) or when the autoplay/netplay flag ds:0x10ba4 is set
        // (0x401bc test / 0x401be jne — MEASURED 0 in 317/317 banked saves,
        // scripts/tRES21_eventflag.py, abilities.md:35). So in the vendor a
        // human ship never issues a colonise order on its own: planet
        // ownership changes ONLY at a transport ARRIVAL (owner store 0x41d64,
        // tSYSSCR-17) or by conquest — NEVER by research.
        // Before this gate the loop iterated kPlayer too, so completing the
        // tech that flips driveHopsFor(0) 0->1 (gizmos.txt "Ion^Banger" cat 2
        // level 4, resReq restree row 10 = Advanced^Chemistry) made the sim
        // synthesise coloniser launches from the human's shipyard stars and
        // the arrival claim below granted the planets — the reported
        // "two free planets after researching Advanced Chemistry / Spacetime
        // Surfing" (reproduced headless seed 7: t343 researched Advanced
        // Chemistry -> t344/t345 colonised Bodkin + Nougat; that pair is an AI
        // owner, where the vendor DOES auto-order — the human leg is the bug).
        // The AI leg is untouched: auto-order is the vendor's own law for
        // non-player races (0x402c4 -> 0x401d3), and this loop's nearest-first
        // BFS vs the vendor's FUN_0x4105c argmax stays DIVERGENT BY DESIGN
        // (ai-dossier.md #8). The ARRIVAL claim loop above stays
        // owner-agnostic: a future player ship-ORDER path feeds it, and the
        // Extinct fleetPending wait reads fleet_/orbiters_ regardless.
        if (o == kPlayer) continue;
        const int hops = driveHopsFor(o);
        if (hops <= 0) continue;  // no researched drive -> nothing flies (§3)
        for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
            if (owner_[s] != o) continue;
            if (ind_[o] < shipCost) break;  // economy can't spare it
            bool hasYard = shipyardId < 0;
            if (shipyardId >= 0)
                for (int it : planets_[s].items)
                    if (it == shipyardId) { hasYard = true; break; }
            if (!hasYard) continue;  // docs/re/ships.md §1
            // BFS frontier up to `hops`, nearest-first. Knowledge gate
            // (starKnown: own star or adjacent-to-own. SA_KnowStarLanes is
            // NOT a sim-side expansion cheat: since t195 its real effect is
            // the COSMOS-VISIBILITY layer (seedVisibility ORs the owner bit
            // into every lane mask — ships.md S23 L6/L9), a UI surface; this
            // AI targeting law stays as measured for the sim.) The frontier
            // gate itself and the SA_BlockStarLanes gate are unchanged.
            std::vector<int> frontier = galaxy_.neighbours(static_cast<int>(s));
            std::vector<char> seen(galaxy_.stars.size(), 0);
            seen[s] = 1;
            for (int d = 1; d <= hops; ++d) {
                bool launched = false;
                std::vector<int> next;
                for (int nb : frontier) {
                    if (nb < 0 || nb >= (int)seen.size() || seen[nb]) continue;
                    seen[nb] = 1;
                    bool taken = owner_[nb] >= 0;
                    if (!taken)
                        taken = std::any_of(fleet_.begin(), fleet_.end(),
                                            [&](const ShipInTransit& x) { return x.target == nb; });
                    if (taken) { next.push_back(nb); continue; }
                    if (!lanePassable(o, nb)) {
                        next.push_back(nb);  // SA_BlockStarLanes: can't target it
                        continue;
                    }
                    ind_[o] -= shipCost;
                    // tSYSSCR-9j: birth day = launch turn (vendor [rec+0x52]
                    // analogue; the pip-count law 0x4a96c reads ONLY this
                    // field; aggregate init would leave 0 = wrong for
                    // mid-game launches).
                    // tORBIT-CELL-C: the vendor stamps the hull class at
                    // record creation (0x49534 `mov [rec+0xaa],dl`, the class
                    // 0x40358 derives from the scenario tier masks) and MEASURED
                    // every AI-owned record carries class 1 "Medium"
                    // (9811/9811 records, 3 rosters, kinds 1/4/5 — docs/re/
                    // _wip_tORBITCELLC.md C3). The human keeps the witnessed
                    // default 3; aggregate init left BOTH owners at 3, which
                    // painted AI ships at the Enormous record.
                    ShipInTransit sh;
                    sh.owner = o;
                    sh.from = static_cast<int>(s);
                    sh.target = nb;
                    sh.birthTurn = turn_;
                    if (o != kPlayer) {
                        sh.hullClass = ShipInTransit::kVendorAiHullClass;
                        sh.designName = kHullClassNames[sh.hullClass];
                    }
                    fleet_.push_back(std::move(sh));
                    launched = true;
                    break;
                }
                if (launched || d == hops) break;
                std::vector<int> expand;
                for (int e : next)
                    for (int nb2 : galaxy_.neighbours(e)) expand.push_back(nb2);
                frontier.swap(expand);
            }
        }
    }
    // tD34 (D33-L1) INVASION-MODULE PRODUCER. The vendor builds Invasion
    // Modules (gizmos.txt row 73, cidx 0x49, resReq byte 8 == "Spectral
    // Analysis") into carrier rings; the AI's build cadence is uncited
    // residue, so this is a DOCUMENTED DEFAULT whose ONLY gate is the cited
    // one: the row must be research-legal (requiresAvailable, OQ-014 CLOSED
    // law). Rate +1 per turn, cap 6 = the widest ring census (Ignatz SIX
    // cidx-73 slots, ships.md S69(a)). A Shipyard-star gate was tried FIRST
    // and MEASURED-STALLED the campaign (seed 2024: ZERO capture events in
    // 6000 turns, no victory; same build minus the gate: 48 captures,
    // victory t1436) — some AI empires never complete a Shipyard under the
    // pick policy in force at that measurement (pre-tHUMANBUILD-1), and no
    // cited law gates gizmo build on a planet
    // Shipyard. The day-20
    // impossibility (user law L1) holds by construction regardless: modules
    // start 0 and Spectral Analysis is mid-game tech (this build's seed-2024
    // runs: first research t287/t336; "still building their first structure"
    // at t20).
    // docs/re/_wip_tD34.md S3b/S4.
    if (gizmos_) {
        const int techCount = static_cast<int>(tree_->all().size());
        for (int o = 0; o < owners; ++o) {
            if (invModules_[o] >= 6) continue;
            bool moduleLegal = false;
            for (const Gizmo& g : *gizmos_)
                if (g.name == "Invasion Module" &&
                    requiresAvailable(g.resReq, techCount, ownedTech[o]))
                    { moduleLegal = true; break; }
            if (!moduleLegal) continue;
            ++invModules_[o];
        }
    }
}

int Campaign::driveHopsFor(int owner) const {
    // docs/re/ships.md §3: launch range = best RESEARCHED drive Level / 2
    // lane hops, clamped [1,3] (sugar-cube scale = documented default;
    // drive (level, gate) pairs verified in ships.md §3).
    int lvl = 0;
    if (gizmos_ && owner >= 0 && owner < int(ownedTech.size())) {
        for (const Gizmo& g : *gizmos_) {
            if (g.cat != GizmoCat::Drive) continue;
            if (!requiresAvailable(g.resReq, static_cast<int>(tree_->all().size()),
                                   ownedTech[owner]))
                continue;  // OQ-014 gate law (economy.h)
            if (g.level > lvl) lvl = g.level;
        }
    }
    if (lvl <= 0) return 0;
    int hops = lvl / 2;
    // SA_FastLaneTravel (help.txt L2409-2410 "move quickly through star
    // lanes"): +1 lane hop [documented mapping, abilities.md §2 — the vendor
    // gives no numeric speed; hop scale itself is OQ-019]. Applied to the
    // HOP count before the clamp — an earlier cut did ++lvl before lvl/2,
    // which silently did nothing at odd quotients (lvl 2 -> 1 hop, lvl 3 ->
    // 1 hop; self-caught while planning the end-capt reachability test).
    if (ability_[owner] == SpeciesAbility::FastLaneTravel) ++hops;
    return std::max(1, std::min(3, hops));
}

int Campaign::laneHops(int from, int to, int owner) const {
    // t631-SHIPORDER BFS over the lane graph (port analog of the vendor's
    // planet-to-planet LANE DISTANCE grid DAT_00045beb, ships.md S11: the
    // issuer picks the neighbour whose grid distance is D0-1, i.e. exactly
    // the BFS-gradient hop; SA_BlockStarLanes stars are impassable for
    // non-owners, same filter the aggregate launch BFS applies).
    const int n = static_cast<int>(galaxy_.stars.size());
    if (from < 0 || from >= n || to < 0 || to >= n) return -1;
    if (from == to) return 0;
    std::vector<int> dist(size_t(n), -1);
    std::vector<int> frontier{from};
    dist[size_t(from)] = 0;
    for (int d = 1; d <= n; ++d) {
        std::vector<int> next;
        for (int s : frontier)
            for (int nb : galaxy_.neighbours(s)) {
                if (nb < 0 || nb >= n || dist[size_t(nb)] >= 0) continue;
                if (!lanePassable(owner, nb)) continue;
                dist[size_t(nb)] = d;
                next.push_back(nb);
            }
        if (dist[size_t(to)] >= 0) return dist[size_t(to)];
        frontier.swap(next);
        if (frontier.empty()) break;
    }
    return -1;  // no lane path (the vendor's failed gradient scan asserts;
                // the port REFUSES the order instead — labelled divergence)
}

int Campaign::laneHopFrom(int from, int to, int owner) const {
    // The issuer's one-hop payload: among passable neighbours of `from`, the
    // one whose remaining distance to `to` is EXACTLY one less (the vendor's
    // strict-gradient test MAT[A][N] == D0-1, 0x41b03). Ties break on the
    // neighbour iteration order (galaxy order — the vendor scans the target's
    // lane list; tie-break is an UNMEASURED seam, labelled).
    // tP10-LANEBLOCK-PORT: a lane whose [lane+0x23] bit-1 marker is SET is
    // IMPASSABLE here — the vendor's admission gate FUN_000499f8 0x49a21
    // `test byte [lane+0x23],2; jne -> DENIED` refuses arrival through a
    // blocked lane (already ported sim-side as ShipSim::starArrivalComplete
    // `l->closed`, shipsim.h:68 pinned test_shipsim_t363). The port marches
    // one whole hop per turn (no mid-lane dwell state), so the arrival deny
    // lands at the hop boundary: the hop is simply not offered, the order
    // stands and the ship holds position — the march loop's existing
    // path-blocked shape (campaign.cpp march comment). GRANULARITY SEAM
    // (labelled): the vendor denies mid-lane at arrival; the port denies at
    // entry. The vendor's ISSUER leg 0x41b42 responds to a blocked chosen
    // hop by ARMING the ship against that lane (kind-3 lane-target order,
    // 0x41b5e/0x41b61) instead of moving — NAMED UNPORTED, no player trigger
    // mapped (D46; docs/re/_wip_tP10LANEBLOCKPORT.md F6). The gradient BFS
    // (laneHops, the DAT_00045beb analog) is deliberately NOT filtered: the
    // vendor's distance grid knows nothing about the marker; only the hop
    // pick and the arrival gate consult the byte.
    const int d0 = laneHops(from, to, owner);
    if (d0 <= 0) return -1;  // already there / unreachable
    for (int nb : galaxy_.neighbours(from)) {
        if (!lanePassable(owner, nb)) continue;
        const int li = laneBetween(from, nb);
        if (li >= 0 && laneMarkerClosed(li)) continue;  // 0x49a21 deny
        if (laneHops(nb, to, owner) == d0 - 1) return nb;
    }
    return -1;
}

int Campaign::issueShipOrder(int owner, int fleetIdx, int orbiterIdx,
                             int targetStar) {
    // t631-SHIPORDER (user defect General-4; docs/re/_wip_t631SHIPORDER.md).
    // THE VENDOR LAW this implements (all previously cited, no new vendor
    // measurement): human ships move ONLY on issued orders (FUN_00040178
    // 0x401ae/0x401b0 forces the local player's idle ships to HOLD, the
    // auto chooser 0x402c4 is AI/autoplay-only); the issuer FUN_00041260
    // case-1 (0x41adf..0x41b60) issues ONE LANE HOP toward the focus and
    // RE-ISSUES each pass until the cancel-at-destination branch
    // (0x41a0b..0x41a4a) clears the order when +0x5e == focus; NO range
    // reject exists on the issue path (S11 SCALE STATUS — drive Level never
    // appears in an issue/completion distance compare); an orbiting ship
    // FIRST leaves orbit (0x22127 kind 3->4, item-23 cell freed — already
    // ported as shipLeaveOrbit); the CLAIM at an unowned arrival is the
    // transport branch 0x41cf9 (pop:=2 0x41d5e, owner store 0x41d64, CB
    // picker 0x41d7b) and the transport predicate is the CARRIED COLONIZER
    // (recalc 0x49b9b sets targetSlot +0x28 := -1 iff a Colonizer cidx 0x47
    // is in the gizmo ring, shipsim.h kCidxColonizer; the colonise-target
    // chooser 0x4105c is fed that carrier at 0x40228, _wip_tSYSSCR17).
    // Refusals (-1): unknown row, foreign owner (only the owner issues —
    // HOLD law), bad target star, target == current star, no lane path.
    const ShipInTransit* rec = fleetRowAt(fleetIdx, orbiterIdx);
    if (!rec || rec->owner != owner) return -1;
    const int n = static_cast<int>(galaxy_.stars.size());
    if (targetStar < 0 || targetStar >= n) return -1;
    const int cur = rec->orbitStar >= 0 ? rec->orbitStar : rec->target;
    if (targetStar == cur) return -1;
    if (laneHops(cur, targetStar, owner) < 0) return -1;
    int idx;
    if (orbiterIdx >= 0) {
        // The cited leave-orbit law FIRST (kind 3 -> 4 + cell free), which
        // appends the record to fleet_; the order then rides the new record.
        if (!shipLeaveOrbit(size_t(orbiterIdx))) return -1;
        idx = int(fleet_.size()) - 1;
    } else {
        idx = fleetIdx;  // in-transit re-target: the issuer just re-points
                         // +0x5e (cancel-at-destination re-issue, 0x41a0b)
    }
    ShipInTransit& sh = fleet_[size_t(idx)];
    sh.orderTarget = targetStar;
    // NO issue-time hop: the vendor issuer queues the order and the per-turn
    // mover walks ONE step per turn (T4 round-robin sweep, ships.md S17 —
    // "one sub-turn per day until the ship arrives"). The march pass at the
    // NEXT expansionPhase takes the first hop (and resolves arrival in the
    // same pass when the hop lands on the focus), which keeps the port's
    // cadence at exactly one lane per turn boundary.
    return idx;
}

// OQ-026 receive-leg sweep. Cited shape (ships.md S23 L6): caller 0x55f6e
// calls FUN_00046354 with EBX=-1 (receive-only) inside the per-race event
// loop 0x55f1b..0x55f2e, party-1 always the CURRENT player row ([0x7458e]
// set 0x55f35/0x55f55) => "the PLAYER receives lanes from each race in turn".
// Rewrite trigger: FIRST turn the player's holdings are lane-adjacent to that
// empire's holdings (one-shot per pair; the original's loop cadence is not
// recovered, so repeating the call every turn would over-grant against the
// t193 witness "masks md5-STATIC across a window with no alliance
// transition").
void Campaign::seedContactAttitude(int ai) {
    if (ai < 1 || ai > cfg_.aiCount) return;
    dipState_[ai - 1].attitude = aiDip_[ai - 1].values.startAttitude;
}

void Campaign::firstContactPhase() {
    // tFIRSTCONTACT (D34) — the vendor's ARRIVAL NOTIFICATION, cited law
    // docs/re/_wip_tFIRSTCONTACT.md S8. Dispatch FUN_0004a74c 0x4a8c2..0x4a937
    // runs ONLY at the lane-progress==endpoint point (0x4a8b5/0x4a8c2 fcomp
    // [esi+0x9e]) — travel is silent, arrival is not — and picks the leg by the
    // ship's owner: owner == viewer -> FUN_00045e48 (my ship arrived), else iff
    // star vision ((byte[star+0x15]|byte[star+0x14]) & (1<<viewer), 0x4a911) ->
    // FUN_00046144. Both legs FIRST test the STAR latch byte [star]+0x48304
    // bit 0 (0x45e8d/0x45e9b return; 0x46213) — set after queueing (0x4611c /
    // 0x4623e), cleared ONLY by the scenario sweep 0x24e39. Leg A then scans
    // empires r with relation state 0 (row(viewer)+0x1c0+r == 0, 0x45ed7) that
    // the star's vision bytes name (0x45ee2..0x45f08), FIRST match breaks
    // (0x45f0a), and the EP_FINDRACE body 0x45f0f..0x45f52 IS the contact:
    // state := 1, attitude := START_ATTITUDE, pair latch := 1. Leg B: relation
    // 0 -> event08 + the same bookkeeping (0x461a8); relation 2 (WAR) ->
    // event09 (0x461fe); else silent.
    //
    // PORT READING (documented, not the cited law): no per-ship state (gap row
    // 16, ai-dossier S11) and no per-race star-vision bytes, so
    //   * "arrival" = this turn's fleet_ entries (advance() runs this phase
    //     BEFORE expansionPhase claims/clears them);
    //   * "seen at the arrival star" = that empire owns the star or a
    //     lane-adjacent star (the OQ-026 receive-leg presence proxy);
    //   * noticeStar_ carries the per-STAR latch verbatim (one notice per star
    //     per game — a SECOND unknown race at an already-notified star stays
    //     silent, exactly the vendor bit);
    //   * contacted_ (row 0) carries the relation STATE. The fire flips it, so
    //     the pair never re-notifies either (both vendor guards exist here).
    //     The reciprocal cell (row e) is written for shape fidelity to the
    //     vendor's per-AI pass 0x3e98c; the port has NO consumer of AI-side
    //     rows (dipState_ is its own AI->player channel), so that write is
    //     unobservable-by-construction, not pinned.
    // INTERACTION, stated: the vendor pays contact inside the notice body, so a
    // pair first met by ARRIVAL is already state-1 when the OQ-026 adjacency
    // receive leg runs the same turn — the vision-share grant then skips that
    // pair. That is the vendor ordering (contact is the notice's own bookkeep-
    // ing); the rewrite previously granted on adjacency alone. The phase body
    // itself adds ZERO rng draws, BUT the skipped adjacency leg consumes
    // visNext() draws (shareLaneVision/shareStarVision N=rand%mod+1), so a
    // contact-by-arrival SHIFTS THE VISIBILITY STREAM for the rest of the run:
    // measured seed 23 Control t1582 -> t1639 (finite, not a stall; recorded
    // in scripts/record_playthrough.sh's run-B budget note). Documented
    // delta. WITNESS (tFIRSTCONTACT-VERIFY, headless, restored binary):
    // event04 fires VERBATIM and EXACTLY ONCE on live runs -- seed 2 t534
    // (Menthol), seed 4 t535 (Millitrin), 12-seed census 1..5 fires per run
    // with never a repeat at one star. LEG B (event08/09) was UNREACHABLE
    // when this comment was first written (the AI never launched: 0 launches
    // in 1600 turns x seeds 2/13/23/777 -- FC_DEBUG census, cause = the
    // missing FUN_0003f758 Shipyard channel). tAI-LAUNCH fixed that channel
    // and RE-WITNESSED leg B LIVE: event08 fires on seeds 2 and 13, event09
    // on seeds 2 and 23 (--campaign 1600, headless; docs/re/_wip_tAI-launch.md
    // S4). Unit pins (test_firstcontact_alien_arrival_event08_verbatim)
    // stand alongside the live witness.
    // The phase adds ZERO rng draws and touches nothing else.
    //
    // SA_KnowRaces (Hanshak): the ability is NOT a consumer inside THIS phase
    // — tHANS-1 measured the vendor seeder at scenario init (FUN_00022ce4
    // final loop; docs/re/_wip_tHANS1.md S3, wired in the Campaign ctor).
    // The pairs are state-1 BEFORE the first arrival, so the state!=0 gates
    // above (1945/2001 region) correctly SUPPRESS event04 for the Hanshak —
    // the vendor's EP_FINDRACE 0->1-only law (§18), now with the missing t0
    // seed restored. (The old "three sweeps found zero consumers, help.txt
    // L1803 is text/data only" note was WRONG: the sweeps covered the ability
    // dispatcher 0x43b10 and the chooser, not FUN_00022ce4.)
    for (const ShipInTransit& sh : fleet_) {
        const int a = sh.owner;
        const int s = sh.target;
        if (s < 0 || s >= (int)galaxy_.stars.size()) continue;
        if (noticeStar_[s]) continue;                      // 0x45e9b gate
        const std::string& star = galaxy_.stars[size_t(s)].name;
        if (a == kPlayer) {
            for (int e = 1; e < Nowner_; ++e) {
                if (contacted_[kPlayer * Nowner_ + e]) continue;  // state != 0
                bool seen = (owner_[s] == e);
                for (int nb : galaxy_.neighbours(s))
                    if (owner_[nb] == e) seen = true;
                if (!seen) continue;
                contacted_[kPlayer * Nowner_ + e] = 1;            // 0x45f13
                contacted_[e * Nowner_ + kPlayer] = 1;            // 0x3e98c shape
                seedContactAttitude(e);                           // §20.3 att := START
                noticeStar_[s] = 1;                               // 0x4611c
                // help.txt `help event04` (EP_FINDRACE), text 2615-2616,
                // verbatim across the vendor wrap. The first operand (vendor
                // prints the race display name, e.g. "Chamachies:") is
                // [unverified] in the port — Campaign holds no species roster —
                // so the port prints its established "player" token, the same
                // operand the diplomacy lines use. tHALT-1 (2026-11-29): the
                // halt/modal consumer is the notice QUEUE (the ring-B
                // analogue) — star-bearing lines queue the EVENTWIN; this
                // line (star -1) never halts, matching the vendor: the
                // event04 arrival text prints through the notice ring ONLY
                // when queued via 0x4612a (star-vision gated, tFIRSTCONTACT).
                events_.push_back({turn_, std::string("player: We've entered the ") +
                    star + " system and we're receiving a transmission from an "
                    "unknown species."});
                break;                                        // 0x45f0a
            }
            continue;
        }
        // Leg B: viewer-vision gate 0x4a911 — proxy: the player owns the
        // arrival star or a lane-adjacent star.
        bool vis = (owner_[s] == kPlayer);
        for (int nb : galaxy_.neighbours(s))
            if (owner_[nb] == kPlayer) vis = true;
        if (!vis) continue;
        if (!contacted_[kPlayer * Nowner_ + a]) {
            contacted_[kPlayer * Nowner_ + a] = 1;                // 0x461a8
            contacted_[a * Nowner_ + kPlayer] = 1;
            seedContactAttitude(a);                               // §20.3 att := START
            noticeStar_[s] = 1;                                   // 0x4623e
            // help.txt `help event08` (EP_RACEFINDUS), text 2702-2703 verbatim.
            events_.push_back({turn_, "An unidentified ship has entered the " +
                star + " system which we occupy.  They seem to be contacting "
                "us."});
        } else if (war_[a * Nowner_ + kPlayer] || war_[kPlayer * Nowner_ + a]) {
            // relation 2 (WAR) -> event09 (0x461fe). help.txt `help event09`
            // (EP_BADSHIPENTERS) text 2726 verbatim (block header 2723; 2744
            // is event10 "The %s have become extinct"); the race operand is the
            // dip-header display name (ownerName, the port's cited AI-owner
            // name surface).
            noticeStar_[s] = 1;
            events_.push_back({turn_, "A hostile ship belonging to the " +
                ownerName(a) + " has just entered the " + star + " system."});
        }
    }
}
void Campaign::visibilityPhase() {
    for (int e = 1; e < Nowner_; ++e) {
        if (contacted_[kPlayer * Nowner_ + e]) continue;
        if (!contactSeen(kPlayer, e)) continue;
        contacted_[kPlayer * Nowner_ + e] = 1;
        seedContactAttitude(e);   // §20.3: the 0->1 transition seeds the cell
        const int allied = dipState_[e - 1].allied ? true : false;
        const int n = shareLaneVision(kPlayer, e, /*bidirectional=*/false, allied);
        shareStarVision(kPlayer, e, /*bidirectional=*/false, allied);
        if (n > 0 && e - 1 < static_cast<int>(aiDip_.size()))
            events_.push_back({turn_, "Shared star-lane intelligence with " +
                                          aiDip_[e - 1].displayName + " (" +
                                          std::to_string(n) + " lanes)"});
    }
}

void Campaign::diplomacyPhase() {
    for (int i = 0; i < cfg_.aiCount; ++i) {
        const DipValues& v = aiDip_[i].values;
        AttitudeModel mood(v);
        DipPolicyState& st = dipState_[i];
        // §23.3/§23.5: drift applies only to CONTACTED cells (state byte != 0
        // skip at 0x3f0d4), and the gov term reads the live government byte
        // ds:0x13bc4 (cfg_.govByte, measured ==1 in 20/20 playcap saves).
        DipAction act = decideDipAction(v, mood, turn_, &st,
                                        contacted_[kPlayer * Nowner_ + (i + 1)] != 0,
                                        cfg_.govByte);
        const int owner = i + 1;
        if (act == DipAction::DeclareWar && !war_[owner * Nowner_ + kPlayer]) {
            setWar(owner, kPlayer, true);
            events_.push_back({turn_, aiDip_[i].displayName + " declared war on the player"});
        } else if (act == DipAction::ProposePeace && war_[owner * Nowner_ + kPlayer]) {
            // Player accepts, always [inferred from verified numbers,
            // docs/re/diplomacy.md §1]: a proposal only fires at
            // attitude >= PROPOSE_PEACE (race range 200..530), and the
            // player's ACCEPT_PEACE is 100 — strictly below the minimum
            // proposal threshold, so any state that can propose can also
            // accept. An earlier cut proposed into the void (dead branch,
            // self-caught while wiring end-unit reachability).
            setWar(owner, kPlayer, false);
            st.atWar = false;
            events_.push_back({turn_, aiDip_[i].displayName +
                                  " proposed peace; accepted"});
        } else if (act == DipAction::BreakAlliance && war_[owner * Nowner_ + kPlayer]) {
            // already at war; nothing to break (alliance bookkeeping R1-blocked)
        } else if (act == DipAction::ProposeAlliance && !st.allied) {
            st.allied = true;
            // LANE SHARE fires WHEN AN ALLIANCE IS MADE — cited caller 0x45778
            // (EBX=0 bidirectional, inside the alliance-formation handler that
            // writes row+0x1c0 state and the +10/+5 attitude bumps; ships.md
            // S23 L6). allied=true -> modulus 6 (lane budget doubles).
            shareLaneVision(kPlayer, owner, /*bidirectional=*/true, /*allied=*/true);
            shareStarVision(kPlayer, owner, /*bidirectional=*/true, /*allied=*/true);
            events_.push_back({turn_, aiDip_[i].displayName + " allied with the player"});
        }
    }
}

void Campaign::abilityPhase() {
    // Turn-boundary: clear one-shot flags (vendor texts are all "this turn"
    // scoped: DoublePower "for the rest of this turn" L1945-1946, Shield
    // "invincible" + lanes until next amass; abilities.md §3 [inferred]).
    std::fill(doublePower_.begin(), doublePower_.end(), 0);
    std::fill(sapActive_.begin(), sapActive_.end(), 0);
    std::fill(invincible_.begin(), invincible_.end(), 0);
    std::fill(laneBlock_.begin(), laneBlock_.end(), 0);

    for (int o = 0; o < Nowner_; ++o) {
        const SpeciesAbility ab = ability_[o];
        if (ab == SpeciesAbility::Unknown) continue;  // 0x3e7c0 [+0x14]&0x80 gate
        if (abilityIsCharged(ab)) {
            // MEASURED CADENCE LAW (t100, docs/re/aicode.md §6.4 + _wip_t99
            // F7/F9): charge_ == original row+0x19e COUNT-UP. The turn tail
            // 0x3e7cf/0x3e7db/0x3e7df bumps it +1 EVERY ability row EACH
            // TURN — the PLAYER ROW INCLUDED (tRES23 F6; the increment is
            // gated only by the has-ability bit, not by row identity).
            // FUN_0x43b50 fires iff counter >= cadence word (gate 0x43b82
            // `cmp cad,counter / jg` returns WITHOUT touching the counter
            // when cad > counter). Reset-on-fire == 0x441c9 pre-stores
            // temp=0 -> exit T1 0x4400a stores row+0x19e := 0. The T2 variant
            // (0x43fe5, profile 13 ShieldPlanets: counter := cad - counter)
            // also stores 0 at the equality point — under the cited law it
            // only preserves phase on the not-due leg, so one reset models
            // both.
            ++charge_[o];
            if (o == kPlayer) {
                // tRES23 F6/F8 (CITED, replaces the documented auto-fire
                // default): the turn loop fires the body for AI rows only —
                // 0x3eb22 `cmp dh,[0x7458e]` skips the player row unless the
                // autoplay toggle dword [0x10ba4] == -1, and tRES2-1
                // MEASURED that toggle 0 in 317/317 banked saves
                // (scripts/tRES21_eventflag.py). What the player's row DOES
                // get at EXACT equality (0x3e803 `cmp cad,ebx / jne skip`)
                // is ring event TOPIC 24 (0x3e807 call 0x55a60, edx=0x18):
                // help.txt event24 2982..2991 "Your species has amassed
                // enough energy to use its special ability." (ONE button OK
                // msg 0, no goto) — the readiness NOTICE. Exact-equality
                // means it posts ONCE per charge cycle, and the human fires
                // the ability from the ABILITYWIN dialog (fireAbilityFor,
                // 0x37cad FIRE leg) — never the turn loop.
                if (charge_[o] == abilityChargeTurns(ab))
                    events_.push_back({turn_,
                        std::string("Your species has amassed enough energy") +
                            " to use its special ability.", -1, 24});
                continue;  // 0x3e7e7 jne 0x3e81a: the player row NEVER auto-fires
            }
            if (charge_[o] < abilityChargeTurns(ab)) continue;  // 0x43b82 gate
            charge_[o] = 0;  // 0x441c9/0x4400a reset-on-fire
        }
        abilityBodyFor(o);
    }
}

// tRES23 THE HUMAN FIRE PATH (docs/re/ability-fire-tres23.md F2/F5/F7). The vendor's
// only human route to FUN_00043b50 is the ABILITYWIN dialog's confirm leg:
// handler 0x37b6c, `msg == 50 && param1 == 1` -> 0x37cad `edx=1; eax = the
// PLAYER row; call 0x43b50`. THE GATE IS THE BODY'S OWN: 0x43b7c
// `mov eax,WORD[0x6780+2*ab] ; cmp eax,[row+0x19e] ; jg 0x44017` — NOT ready
// returns 0 and touches NOTHING (no effect, no counter write); ready runs the
// effect switch and the exit at 0x4400a stores row+0x19e := [esp+0x6c8],
// which the edx==1 leg pre-set to 0 at 0x441c9 — SO A FIRE CONSUMES THE
// CHARGE EVEN WHEN THE BODY DOES NOTHING (F5: FreeResearch with an empty
// queue takes `cmp edx,0xffff / je 0x4400a`, still resets). The confirm leg
// IGNORES the return value (0x37cb1..0x37cef: fire, then swap the panel to
// the abresNN result, repaint) — the "not ready" feedback is the QUERY leg's
// remaining-days text, not a refusal of the click.
bool Campaign::fireAbilityFor(int owner) {
    const SpeciesAbility ab = ability_[owner];
    if (ab == SpeciesAbility::Unknown) return false;   // no row, no fire
    const int cad = abilityChargeTurns(ab);
    if (cad > charge_[owner]) return false;            // 0x43b7c/0x43b82
    abilityBodyFor(owner);                             // 0x441c1 switch
    charge_[owner] = 0;                                // 0x441c9 -> 0x4400a
    return true;
}

// tRES23: the FUN_0x43b50 EFFECT BODY (edx==1 leg, jump table 0x2ef60 ->
// file 0x43b10, cases 0x43baf..0x4418e — the same switch abilityPhase used
// inline before this extraction; bodies and citations unchanged). Reached by
// the AI turn-loop fire (0x3eb3c, edx=1) and by the HUMAN dialog fire
// (fireAbilityFor, 0x37cad, edx=1). Passives index no-op exits (0x4400a) —
// the switch itself has no cadence gate; the CALLER owns it (0x43b7c).
void Campaign::abilityBodyFor(int o) {
    {
        const SpeciesAbility ab = ability_[o];
        const std::string who = std::string(abilityName(ab)) + " (owner " +
                                std::to_string(o) + "): ";
        switch (ab) {
            case SpeciesAbility::SuperMarines:
            case SpeciesAbility::KnowHomeWorlds:
            case SpeciesAbility::KnowRaces:
            case SpeciesAbility::BuildOnBlack:
                break;  // passives applied at their hook sites / filed no-ops
            case SpeciesAbility::DoubleHull:
                break;  // passive: halved hull damage in combatPhase
            case SpeciesAbility::HealShips:  // help.txt L1824 "repair all damage to your ships"
                fleetDamage_[o] = 0;
                events_.push_back({turn_, who + "repaired all ships"});
                break;
            case SpeciesAbility::ForcePeace: {  // L1870-1871 "force all aliens to make peace"
                // t280 ERRATUM note (aicode.md amendment E2): the vendor body
                // 0x43bf0 does NOT end wars — for every other row x it FLOORS
                // word[row(x)+0x1b2+2*self] == att[x->self] at PP(x)+20 (x's
                // own PROPOSE_PEACE + 20), arming x's chooser rung `att >
                // proposePeace` (diplomacy.cpp:239) so x proposes peace to
                // self on a later turn — peace via the chooser chain, not
                // instantly. The rewrite keeps its end-the-wars abstraction:
                // DIVERGENCE banked (arrival-via-chooser vs same-turn clear);
                // wiring the floor for the player-holder case needs player->
                // AI attitudes, which the state does not carry (dipState_ is
                // AI->player). Pinned unchanged by
                // species_force_peace_ends_the_owner_wars.
                int n = 0;
                for (int e = 0; e < Nowner_; ++e)
                    if (e != o && war_[o * Nowner_ + e]) { setWar(o, e, false); ++n; }
                events_.push_back({turn_, who + (n ? "forced peace on " + std::to_string(n) + " enemies"
                                                   : "no enemies to force peace")});
                break;
            }
            case SpeciesAbility::DoublePower:  // L1917-1918 "double the power of all your ships"
                doublePower_[o] = 1;
                events_.push_back({turn_, who + "ships at double power this turn"});
                break;
            case SpeciesAbility::RepelAlienShips: {  // L1965-1966 "warp alien ships out of your colonies' stars"
                const size_t before = fleet_.size();
                fleet_.erase(std::remove_if(fleet_.begin(), fleet_.end(),
                                            [&](const ShipInTransit& sh) {
                                                return sh.owner != o && owner_[sh.target] == o;
                                            }),
                             fleet_.end());
                events_.push_back({turn_, who + "warped " + std::to_string(before - fleet_.size()) +
                                      " alien ships from colony stars"});
                break;
            }
            case SpeciesAbility::SapAlienPower:  // L2012-2013 "wipe out the power of all alien ships in systems you occupy"
                sapActive_[o] = 1;
                events_.push_back({turn_, who + "sapping alien hulls in occupied systems"});
                break;
            case SpeciesAbility::Cornucopia: {  // L2059-2060 "turn your least populated colony into a rich world"
                // CITED BODY LAW SA_Cornucopia 0x43de4 (aicode.md §6.3 t99,
                // re-read raw t281 work/t280_bodies.txt:152; docs/re/_wip_t281).
                // SELECT: pool scan, owner byte == self, SKIP WORD[rec+0x16]
                // ==10 (the zero-barren terrain row — measured r1_t281_w16_-
                // census.py: +0x16 is the stored weight-row index, NOT a
                // homeworld marker), MIN WORD[rec+0x42] strictly-less wins,
                // first record wins ties, none owned = no-op exit.
                // REPAINT: slot array [rec+0x10], bound WORD[rec+0x18] ==
                // SURFACE cells ONLY (the orbital ring is never touched),
                // raw class byte in {0,1} -> uniform pick {2,3,4} (pool
                // 0x6838, rng 0x7824f idiv 3). No occupied-slot gate: a cell
                // under a built item is repainted too — its income then rides
                // the T35 class-cell bonus in channelAccFor (the real channel
                // the old richPros+=2 stand-in approximated; field deleted).
                // RNG: worldLcg_ — terrain-mutation family (world-gen draw +
                // rock event precedent); the rng_ trajectories are untouched
                // [inferred stream choice, pick MEMBERSHIP {2,3,4} is cited].
                int best = -1;
                int bestPop = 0xffff;  // cx init @0x43de9
                for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
                    if (owner_[s] != o) continue;                    // [rec+0x57]
                    if (planets_[s].terrainRow == 10) continue;      // [rec+0x16]
                    const int pop = static_cast<int>(planets_[s].pop);  // [rec+0x42]
                    if (pop >= bestPop) continue;                    // jbe prune @0x43e24
                    best = static_cast<int>(s);
                    bestPop = pop;
                }
                if (best < 0) break;  // 0x43e3a null-exit (no eligible colony)
                int painted = 0;
                auto& cls = planets_[best].cellClasses;
                const int bound = std::min(planets_[best].surfaceCells,
                                           static_cast<int>(cls.size()));  // [rec+0x18]
                for (int c = 0; c < bound; ++c) {
                    const int v = cls[c];  // RAW byte incl. rock bit: 8/9 fail
                                           // the {0,1} test exactly as the vendor's
                    if (v != 0 && v != 1) continue;
                    cls[c] = 2 + worldNext() % 3;  // pool 0x6838 {2,3,4} idiv 3
                    ++painted;
                }
                events_.push_back({turn_, who + "made " + galaxy_.stars[best].name +
                                      " a rich world (" + std::to_string(painted) +
                                      " cells repainted)"});
                break;
            }
            case SpeciesAbility::BumpShipsInLanes: {  // L2106-2107 "bump all ships in star lanes backward to their stars of origin"
                const size_t bumped = fleet_.size();
                fleet_.clear();  // returned ships = no longer in transit (model has no idle fleets)
                events_.push_back({turn_, who + "bumped " + std::to_string(bumped) +
                                      " ships out of the lanes"});
                break;
            }
            case SpeciesAbility::StealResearch: {  // L2154-2155 "steal any technology known by at least two other races"
                // CITED BODY LAW SA_StealTech 0x43eec (aicode.md §6.3 t99):
                // for each research row, the per-race OWNERSHIP bitmask is
                // ORed in iff popcount(mask) >= 2 (the "known by at least two
                // other races" rule the vendor text states), AND — the leg the
                // rewrite was missing until t256 — if the stolen row IS this
                // race's own research target (0x76492[2*self] == i) the target
                // is set to 0xffff so it re-picks next turn. queuedTech -1 is
                // that sentinel here.
                int n = 0;
                const int target = queuedTech[o];
                bool targetStolen = false;
                for (size_t t = 0; t < tree_->all().size(); ++t) {
                    if (ownedTech[o][t]) continue;
                    int holders = 0;
                    for (int e = 0; e < Nowner_; ++e)
                        if (e != o && ownedTech[e][t]) ++holders;
                    if (holders >= 2) {
                        ownedTech[o][t] = true;
                        ++n;
                        if (static_cast<int>(t) == target) targetStolen = true;
                    }
                }
                if (targetStolen) { queuedTech[o] = -1; techProgress[o] = 0; }
                events_.push_back({turn_, who + "stole " + std::to_string(n) +
                                      " shared technologies"});
                break;
            }
            case SpeciesAbility::ShieldPlanets: {  // L2201-2202 "all your colonies invincible for one day"
                int n = 0;
                for (size_t s = 0; s < galaxy_.stars.size(); ++s)
                    if (owner_[s] == o) { invincible_[s] = 1; ++n; }
                events_.push_back({turn_, who + std::to_string(n) + " colonies invincible"});
                break;
            }
            case SpeciesAbility::MoreMaxPop: {  // L2248-2249 "increase the maximum population of all your colonies"
                // CITED BODY LAW SA_MoreMaxPop 0x4402a (t280 — the body
                // aicode.md §6.3 never documented; jump-table case al=9 at
                // restored FILE 0x43b10+9*4, raw listing work/t280_bodies.txt):
                // scan the static planet pool 0x2b057 stride 0x7b (bound
                // u16@0x3a093), match owner byte [rec+0x57] == self, and for
                // EVERY match `WORD [rec+0x55] += 2` then per-planet recalc
                // 0x38ba4. Operand = the PRE-CLAMP cap seed word (capBase,
                // income-law.md S10), delta +2 — NOT a post-clamp +25 bonus
                // (the t280-removed capBonus field), and there is NO
                // pending-item gate (contrast IndustryBoost) and NO
                // [rec+0x16]==10 skip (contrast Cornucopia). income-law.md
                // S10 had already measured this exact site from the corpus
                // side ("+2: scan 0x4402a ... adds 2 to EVERY owned planet's
                // +0x55 then recalcs; no in-code caller found"); the caller IS
                // the ability dispatcher 0x441d8.
                int n = 0;
                for (size_t s = 0; s < galaxy_.stars.size(); ++s)
                    if (owner_[s] == o) { planets_[s].capBase += 2; ++n; }
                events_.push_back({turn_, who + "raised " + std::to_string(n) +
                                      " colony pop caps (+2 seed each)"});
                break;
            }
            case SpeciesAbility::KnowStarLanes:
                break;  // PASSIVE (no amass line, L2295 block; cadence word 0).
                        // REAL EFFECT since t195: wired at scenario init in
                        // seedVisibility() (owner bit ORed into every lane
                        // mask; ships.md S23 L6/L9) — not a no-op any more.
            case SpeciesAbility::BlockStarLanes: {  // L2314-2315 "block all star lanes entering your colonized systems"
                int n = 0;
                for (size_t s = 0; s < galaxy_.stars.size(); ++s)
                    if (owner_[s] == o) { laneBlock_[s] = 1; ++n; }
                events_.push_back({turn_, who + "blocked lanes into " + std::to_string(n) + " stars"});
                break;
            }
            case SpeciesAbility::CauseWar: {  // L2361-2362 "alien species to strongly dislike any species at war with you"
                // *** t280 ERRATUM against aicode.md §6.3 (and therefore
                // against t256's wiring, which mirrored it). Raw re-read of
                // 0x440b5..0x4414c (work/t280_bodies.txt; aicode.md t280
                // amendment E3): OUTER loop k != self over self's state
                // window byte[row(self)+0x1c0+k] == 2 (at war) — §6.3 right;
                // INNER loop x != self, x != k operates cell word[row(x) +
                // 0x1b2 + 2*k]. Cell law (row = HOLDER, col = TARGET; three
                // witnesses: §13.2, t207 §19, watcher relation() docstring):
                // that cell is att[x -> k] — the THIRD PARTY's attitude
                // toward the ENEMY — ceilinged at word[row(x)+0x1c9] ==
                // DECLARE_WAR(x), the third party's OWN line (help.txt
                // L2361: onlookers come to dislike your enemies). §6.3's
                // "[x toward self +0x1b2] > [r+0x1c9]" mislabeled both.
                // CONSEQUENCE for the rewrite: every cell the vendor law
                // touches has holder x != self AND target k != self, i.e.
                // AI->AI attitudes — the row-12 absent state (t256b census:
                // dipState_ carries AI->PLAYER only). The t256
                // Campaign::hatredClamp mutation clamped att[x->self] at
                // DW(r), which the vendor never does, so it is RETIRED
                // (campaign.h; pin species_cause_war_hatred_ceiling_t256
                // replaced by species_cause_war_two_party_boundary_t280).
                // Announce-only under EVERY owner, honestly labelled (blast
                // radius of the retirement measured nil on gate seeds —
                // CauseWar = specnum 17 never occupies default AI slots
                // 0..5, t256).
                events_.push_back({turn_, who +
                                      "stoked the aliens' rivalries (AI->AI "
                                      "attitudes unmodelled: no rewrite state)"});
                break;
            }
            case SpeciesAbility::FastLaneTravel:
                break;  // passive: +1 launch hop in driveHopsFor
            case SpeciesAbility::FreeResearch: {  // L2429-2430 "immediately achieve any discovery you are pursuing"
                // CITED BODY LAW SA_FreeResearch 0x4414e, FULL BODY re-read
                // tABILEVENT (docs/re/_wip_tABILEVENT.md W1; supersedes the
                // t256 "completes at the fire site" reading and the tSYSSCR-12
                // S6 note that put a seen-byte writer here). The body is
                // EIGHT instructions and writes EXACTLY ONE WORD:
                //   0x4414e mov bl,[ebp] / add ebx,ebx      ; 2*race
                //   0x44155 mov ax,[ebx+0x76492]            ; target word
                //   0x4415f cmp edx,0xffff / 0x44165 jz 0x4400a   ; no target
                //   0x4416b..0x44179 75*t -> restree rec+62      ; RUNTIME cost
                //   0x44182 mov [ebx+0x764a0],ax            ; PROGRESS := cost
                //   0x44189 jmp 0x4400a                     ; charge reset
                // NO owned byte, NO seen byte, NO target clear, NO event post.
                // 0x764a0/0x76492 are the research tick's OWN progress/target
                // words (0x74744+0x1d5c / +0x1d4e — the same two the tick
                // accrues at 0x46c0d and reads at 0x46bb9), so the ability
                // only FILLS THE ACCUMULATOR and the ordinary tick
                // FUN_00046aec does the completion on its NEXT run:
                // 0x46c4d owned |= 1<<race, 0x46c5d seen |= 1<<race, 0x46c67
                // target := 0xffff, 0x46c75 progress := 0, and — player row
                // only, gate 0x46c7e — 0x46c8f posts ring topic 0 == help.txt
                // event00 "Science Report: Our researchers have discovered".
                // THAT IS D44 ITEM 2: completing here instead meant the
                // notice leg never ran, so the human got the abres19 "Done.
                // Your research will be complete in one day." panel and then
                // silence. The vendor's notice arrives the next day because
                // the tick is what delivers it.
                const int t = queuedTech[o];
                if (t >= 0) techProgress[o] = tree_->all()[t].runtimeCost();
                events_.push_back({turn_, who + (t >= 0
                        ? "set research progress to full (completes on the next research tick)"
                        : "nothing pending to complete")});
                // 0x44165 empty-target leg jumps to the SAME exit: no target
                // clear, no progress write, and the charge is still consumed.
                break;
            }
            case SpeciesAbility::IndustryBoost: {  // L2476-2477 "boost the progress on all your colonies' projects"
                // CITED BODY LAW SA_IndustryBoost 0x4418e (aicode.md §6.3
                // t99): for every own planet with a pending project
                // ([p+0x54] != 0xff), `WORD [p+0x50] += 100` — the PER-PLANET
                // build accumulator, NOT an empire stockpile, and gated to
                // planets that actually have a project (income-law.md S8:
                // +0x54 == 0xFF means the queue is empty). The earlier
                // rewrite cut added 20 to ind_[owner], which is the
                // ship-launch budget (buildPhase never pays ind_ into a
                // planet queue) — wrong operand AND wrong magnitude (t256).
                int n = 0;
                for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
                    if (owner_[s] != o) continue;
                    PlanetState& ps = planets_[s];
                    if (ps.pendingItem < 0) continue;  // [p+0x54]==0xff gate
                    ps.buildAcc += 100;
                    ++n;
                }
                events_.push_back({turn_, who + "boosted " + std::to_string(n) +
                                      " colony projects (+100 IND each)"});
                break;
            }
            case SpeciesAbility::kCount:
            case SpeciesAbility::Unknown:
                break;
        }
    }
}

// Incomplete-type plumbing (t365): defined where CampaignFleetBridge is.
Campaign::~Campaign() = default;
Campaign::Campaign(Campaign&&) = default;

int Campaign::attackScore(int owner) const {
    // t365 DEMOTION (ruling D2=(b)): the body moved VERBATIM to
    // game/aggregate_oracle.cpp (aggregateVolley + weaponLevelSum); this is
    // the pinned-test surface (test_campaign campaign_combat_law_oq010 reads
    // the volley delta / sum pins through attackScoreFor). PRODUCTION no
    // longer calls it — combatPhase resolves per-ship since t365.
    return aggregateVolley(ownedPopFor(owner),
                           weaponLevelSum(*gizmos_,
                                          static_cast<int>(tree_->all().size()),
                                          ownedTech[owner]),
                           fleetDamage_[owner]);
}

double Campaign::ownedPopFor(int owner) const {
    double pop = 0;
    for (size_t s = 0; s < galaxy_.stars.size(); ++s)
        if (owner_[s] == owner) pop += planets_[s].pop;
    return pop;
}

int Campaign::defenseScore(int owner, int star) const {
    // t365 DEMOTION: body moved VERBATIM to game/aggregate_oracle.cpp
    // (aggregateHullDefense); pinned-test surface only — since t365 the
    // per-ship garrison hull (bridge S1) IS seeded from this formula and the
    // capture verdict is the sim's death check.
    (void)owner;  // the hull layer never folded owner state in (t89)
    return aggregateHullDefense(planets_[star].pop);
}

int Campaign::shieldChargesFor(int owner) const {
    // SUM of researched CAT==1 (Shield) gizmo Levels == the original's
    // shield-charge law 0x49f15 (ship+0x90 += design[+0x56], +0x56 == file
    // Level for shields, S2d/S2f; 6 shipped shield rows, Levels 1..5
    // [verified gizmos.md]). The rewrite has no per-ship slot inventory
    // (S2i), so this is the empire-level aggregate analogue.
    int charges = 0;
    if (gizmos_) {
        for (const Gizmo& g : *gizmos_) {
            if (g.cat != GizmoCat::Shield) continue;
            if (requiresAvailable(g.resReq, static_cast<int>(tree_->all().size()),
                                  ownedTech[owner]))
                charges += g.level;
        }
    }
    return charges;
}

void Campaign::setAllTechs(int owner, bool owned) {
    if (owner < 0 || owner >= static_cast<int>(ownedTech.size())) return;
    // NOTE: vector<bool>::reference proxy — no `for (bool& b : ...)` here.
    auto& v = ownedTech[owner];
    for (size_t i = 0; i < v.size(); ++i) v[i] = owned;
}

void Campaign::setWar(int a, int b, bool on) {
    war_[a * Nowner_ + b] = on ? 1 : 0;
    war_[b * Nowner_ + a] = on ? 1 : 0;
}

void Campaign::combatPhase() {
    // t365 ENGINE FLIP (ruling D2=(b), docs/re/_wip_t365.md): the per-ship
    // engine IS the combat engine. One boundary step of the cited turn frame
    // (status zero, t101 refill, slot refresh, march, upkeep — shipsim.cpp
    // advanceBoundary verbatim), then every border engagement below runs as
    // a per-ship resolution (CampaignFleetBridge::resolveEngagement). The
    // aggregate score code lives in game/aggregate_oracle.{h,cpp} and is
    // consumed by the pinned tests only; the bridge's census is the seed-
    // comparison evidence (P2/P5, rewrite/tests/test_campaign_fleet_t365).
    if (!fleetSim_) fleetSim_ = std::make_unique<CampaignFleetBridge>(cfg_.seed);
    fleetSim_->setTurn(turn_);
    fleetSim_->advanceBoundary();
    const int techCount = static_cast<int>(tree_->all().size());
    // Fortify protects CAPTURED stars (a captured star cannot be attacked for
    // 2 turns — prevents instant ping-pong; a first cut checked the ATTACKER
    // star instead and produced 5k oscillating captures with a frozen front,
    // caught by the no-victory test).
    for (int& f : fortify_) if (f > 0) --f;
    // SA_SapAlienPower (help.txt L2012 "wipe out the power of all alien ships
    // in systems you occupy"): enemies owning stars adjacent to the Shevar's
    // stars take a power hit this combat — THE ONLY fleetDamage source (a
    // generic capture-damage channel was tried first and self-caught: it
    // starved every non-healing empire into death spirals and turned all
    // eight checked PLAYTHROUGH seeds Extinct; the vendor has no empire-wide
    // hull-damage pool — docs/re/abilities.md §2). Magnitude 15 is a
    // documented default (abilities.md §3); SA_DoubleHull ("double-strength
    // hulls", L1743) halves it.
    for (int o = 0; o < Nowner_; ++o) {
        if (!sapActive_[o]) continue;
        for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
            if (owner_[s] != o) continue;
            for (int nb : galaxy_.neighbours(static_cast<int>(s))) {
                const int e = owner_[nb];
                if (e >= 0 && e != o && war_[o * Nowner_ + e]) {
                    const int amt = ability_[e] == SpeciesAbility::DoubleHull ? 8 : 15;
                    fleetDamage_[e] += amt;
                }
            }
        }
    }
    // SA_SuperMarines: "your planetary invasions will always succeed"
    // (L1723) — an ATTEMPT guarantee, not a multi-capture per turn, and an
    // attempt still means ships: invasions charge the hull cost (planitem
    // Ship 20, ships.md §1) and skip when the economy can't spare it.
    // Without that gate the Minions took one free star per border per turn
    // and exterminated every race by ~t170 on all eight checked seeds
    // (self-caught: PLAYTHROUGH Control runs vanished). Cap: one always-
    // success invasion per owner per turn. [documented default, abilities.md §2]
    const int shipCostC = [&] {
        int id = itemId("Ship");
        return id < 0 ? 20 : (*items_)[id].cost;
    }();
    std::vector<char> superUsed(Nowner_, 0);
    for (size_t s = 0; s < galaxy_.stars.size(); ++s) {
        const int a = owner_[s];
        if (a < 0) continue;
        for (int nb : galaxy_.neighbours(static_cast<int>(s))) {
            const int b = owner_[nb];
            if (b < 0 || b == a || !war_[a * Nowner_ + b]) continue;
            if (invincible_[nb]) continue;             // SA_ShieldPlanets (L2201)
            if (!lanePassable(a, nb)) continue;        // SA_BlockStarLanes (L2314)
            if (fortify_[nb] > 0) continue;
            if (invadesAlwaysSucceeds(a) && (superUsed[a] || ind_[a] < shipCostC))
                continue;
            // t365 ENGINE FLIP: the engagement resolves in the PER-SHIP
            // engine (bridge doc header carries the surrogate ledger; cited
            // law executes inside ShipSim). DETERMINISTIC COMBAT LAW is
            // preserved: the original has NO hit roll (combat.md S2g
            // measured-negative) and the sim draws from its OWN isolated LCG
            // (S9) — zero campaign rng_ draws added or skipped here.
            // Pop operands are recomputed PER ENGAGEMENT exactly as the
            // pre-t362 attackScore/defenseScore calls did (owner_ mutates
            // mid-loop on captures — snapshotting would be a delta).
            double popA = 0;
            for (size_t q = 0; q < galaxy_.stars.size(); ++q)
                if (owner_[q] == a) popA += planets_[q].pop;
            // D33 capture verdict is the module/shield law below
            // (FUN_0003a174 0x3a45c), NOT out.captured — the call runs
            // for its fleet-damage side effects only (t418 build
            // warning: 'out' set but not used).
            fleetSim_->resolveEngagement(
                a, b, static_cast<int>(nb), popA, planets_[nb].pop,
                fleetDamage_[a], doublePower_[a] != 0, *gizmos_, techCount,
                ownedTech[a], ownedTech[b]);
            // DETERMINISTIC COMBAT LAW (t89, OQ-010) — preserved through the
            // flip: the original has NO hit roll (combat.md S2g measured-
            // negative; zero rng edges in [0x4a360,0x4f097)), and the sim's
            // absorb is the cited TWO-LAYER CLAMPED SPLIT run PER SHOT
            // (0x4b7c4..0x4b8a6 sequential, telescoping to the aggregate
            // min/split for one garrison target — bridge P2 pin). The CAPTURE
            // VERDICT is the sim's: garrison hull < 1 (death finalizer C4).
            // S1 seeds that hull at defenseScore+1, so for fleetDamage == 0
            // the verdict EQUALS the pre-t362 comparison hullHit >
            // defenseScore engagement-for-engagement (P5 census census-
            // measured over seed 2024); the ONLY divergence class is a
            // partially-sapped attacker firing FULL row damage (bridge S3,
            // census-flagged, help.txt L2012 semantics). SA_ShieldPlanets is
            // the guard above — it skips the engagement (aggregate stand-in
            // for the +0x9c 0x10 null-shield bit; the sim's garrison carries
            // the cited per-ship shield layer, bridge S8).
            // tD34 CAPTURE LAW (D33-L1; FUN_0003a174 0x3a45c verbatim,
            // docs/re/_wip_tD34.md S2): an invasion ATTEMPT exists only when
            // the resolver runs with modules at the objective (carrier
            // selection gate 0x42d47 requires a cidx-0x49 slot; port operand
            // = the per-owner invModules_ ledger); SUCCESS iff
            //   count > active shields  OR  attacker ability byte == 0
            // (SA_SuperMarines forced leg, need := 1). The garrison's death
            // is NOT the verdict — pop/firepower NEVER enters 0x3a45c (its
            // three operands are count, shields, ability). The pre-tD34
            // decider (out.captured, bridge C4 garrison death) let a pop-rich
            // empire take any adjacent at-war star with zero fleet — the
            // illegal t20 home capture class the user's impossibility law
            // (D33: "every player should start out with an empty planet")
            // rules out. NEED/CONSUME (0x3a2a2..0x3a38b, min-form per
            // ships.md S69(b)): need = min(count, shields+1), forced 1;
            // the shield-item DISPLACEMENT legs 0x3a39d..0x3a45a stay
            // UNMODELLED (semantics unread; named divergence).
            const int modules = invModules_[a];
            int shields = 0;   // ACTIVE planet items 18/19 (resolver deficit
                               // walk 0x3a2c9..0x3a325: +1 Surface Shield,
                               // +2 Mega Shield; income-law.md :565 ids)
            for (int it : planets_[nb].items) {
                const std::string nm = (*items_)[it].name;
                if (nm == "Surface Shield") shields += 1;
                else if (nm == "Surface Mega Shield") shields += 2;
            }
            const bool forced = invadesAlwaysSucceeds(a);   // ability byte 0
            // Leg A (carrier) needs NO firepower (0x42d09 selects on the
            // cidx-0x49 slot alone; the S3 power gate is Leg B only) — so
            // the attempt exists iff modules are at the objective.
            const bool invasionAttempt = modules > 0;
            const bool captured =
                invasionAttempt && (modules > shields || forced);
            fleetSim_->recordDecider(captured, forced);
            // t204 DIPLOMACY-ON-ATTACK — FUN_00043a4c AT ITS CITED CALL SITE
            // 0x4b875: the hostility cost lands BEFORE the shield/hull
            // subtraction (0x4b87a/0x4b888) — the price of FIRING, not of
            // capturing; a repelled attack still pays. Fires per engagement
            // resolution. t210 STACKING LAW (docs/re/_wip_t210.md S6): the
            // original charges once per COMMITTED weapon/victim (mode==1
            // gate 0x4b7f1; volley loop 0x4a5c1 is mode-0 cost-free; commit
            // loop 0x2550c one arm per matched gizmo; cat-5 splash loops
            // 0x4d0a5/0x4d2ab per victim) — this per-engagement charge is
            // the DOCUMENTED UNDER-MODEL (per-commit conversion crosses the
            // OQ-019 per-ship boundary; NO semantic change). Two-
            // party projection (gap row 12): dipState_ rows are AI->PLAYER,
            // the original's cell is victim->attacker, so the cell exists
            // exactly when the attacker is the player; AI-AI engagements
            // have NO attitude cell to charge (banked residue, _wip_t204 D2).
            // State proxy: dipState_.atWar/.allied == the row's state byte
            // 0x1c0 (2=WAR t85b / 3=ALLIANCE t189b).
            if (a == kPlayer && b >= 1 && b - 1 < static_cast<int>(dipState_.size())) {
                DipPolicyState& vst = dipState_[b - 1];
                if (applyAttackDipCost(aiDip_[b - 1].values, vst.atWar, vst.allied,
                                       cfg_.govByte, &vst.attitude)) {
                    // t205 INDEX CORRECTION: original 0x43afa ORs into
                    // byte[0x48304 + star_index] where the star is the
                    // ENGAGEMENT LOCATION (the handler's EDX is a STAR record
                    // built from the ship's +0x59 star pointer — 0x4b82c; the
                    // index is dword[star_record+2]>>16 == the star's own
                    // index). Not a per-race global byte as t204 mirrored.
                    attacked_[nb] |= static_cast<unsigned char>(1 << b);
                }
            }
            if (!invasionAttempt)
                continue;                              // no carrier: no resolver
            if (invadesAlwaysSucceeds(a)) {            // SA_SuperMarines (L1723 always succeed)
                ind_[a] -= shipCostC;                  // the invasion ships
                superUsed[a] = 1;
            }
            // tD34 CONSUME (0x3a360..0x3a38b runs BEFORE the 0x3a45c success
            // gate — a repelled invasion still burns its modules): need =
            // min(count, shields+1), forced 1 (0x3a34e).
            invModules_[a] -= forced ? 1 : std::min(modules, shields + 1);
            // t207 GUARANTEE-WAR CLAMP (FUN_0003a174 post-handler site
            // 0x3a25a..0x3a291, cited docs/re/_wip_t207.md S7b): the
            // INVASION path pays the t204 handler at 0x3a255 and on the -1
            // (not-at-war) return re-reads the cell and, while STILL
            // strictly above the victim's DECLARE_WAR line, slams it to
            // declareWar-10 — the t180 chooser then GUARANTEES war.
            // tD34 WIRING-SITE CORRECTION: the clamp sits below the
            // !invasionAttempt continue, i.e. it fires per ATTEMPT (modules
            // at the objective), exactly where the vendor runs it — the
            // resolver is only entered via a carrier (0x42d09), and t209's
            // ATTEMPT-TIME position law says a repelled invasion pays it too
            // (previously wired at the capture branch = documented
            // under-fire; tD34 made the attempt operand exist so the
            // under-fire is closed for the module-gated path). The gun
            // bombard caller 0x39f00 still pays NO clamp (t207 S7c) — the
            // per-ship channel is OQ-019 boundary (BLOCKED-USER).
            if (a == kPlayer && b >= 1 && b - 1 < static_cast<int>(dipState_.size())) {
                DipPolicyState& vst = dipState_[b - 1];
                guaranteeWarOnInvasion(aiDip_[b - 1].values, vst.atWar, &vst.attitude);
            }
            if (!captured) continue;                   // 0x3a46a fail tail
            owner_[nb] = a;
            planets_[nb].pop = 2;  // settlement seed :=2 MEASURED (income-law.md S6e)
            fortify_[nb] = 2;
            events_.push_back({turn_, "owner " + std::to_string(a) + " captured " +
                                  galaxy_.stars[nb].name});
            break;
        }
    }
}

Victory Campaign::checkVictory() const {
    const int total = static_cast<int>(galaxy_.stars.size());
    const int mine = starsOwned(kPlayer);
    const bool fleetPending = std::any_of(fleet_.begin(), fleet_.end(),
                                          [&](const ShipInTransit& x) { return x.owner == kPlayer; }) ||
                              std::any_of(orbiters_.begin(), orbiters_.end(),
                                          [&](const ShipInTransit& x) { return x.owner == kPlayer; });
    if (mine == 0 && turn_ > 0 && !fleetPending) return Victory::Extinct;  // end-xtnc
    // ORDER [documented choice, turnloop.md §1 — vendor priority unknown]:
    // Extinct (with its fleetPending wait, above) > LastAlive > Captured >
    // Unification > Control; each earlier condition is strictly more
    // specific. Do NOT re-add a mine==0 Extinct check below: while a player
    // colony ship is still in transit it can colonise next turn (that is
    // what the fleetPending wait above exists for; self-caught).
    int alive = 0, last = -1, aliveAi = 0, aiAllied = 0;
    for (int o = 0; o < Nowner_; ++o) {
        if (starsOwned(o) <= 0) continue;
        ++alive; last = o;
        if (o != kPlayer) {
            ++aliveAi;
            if (dipState_[o - 1].allied) ++aiAllied;
        }
    }
    if (alive == 1 && last == kPlayer) return Victory::LastAlive;           // end-dest
    // end-capt: "Player captured all home worlds" [verified comment]. The
    // home world is the star fixed at setup (homeStar_), not "any star the
    // race ever owned".
    bool allHomesMine = cfg_.aiCount > 0 && mine > 0;
    for (size_t o = 1; allHomesMine && o < homeStar_.size(); ++o)
        if (homeStar_[o] >= 0 && owner_[homeStar_[o]] != kPlayer) allHomesMine = false;
    if (allHomesMine) return Victory::Captured;
    // end-unit: "Galaxy under one alliance, player alive" [verified
    // comment]. Player-relative reading [documented, turnloop.md §1]: every
    // live AI allied to the player and no player-AI war bit. AI-vs-AI wars
    // are deliberately NOT part of the test — the diplomacy model has no
    // AI-AI relations at all (OQ-020/abilities.md), so only player-relative
    // "one alliance" is internally expressible. (tXT-1: the FFA arcade
    // default is retired — fresh campaigns start at peace, diplomacy.md §19.)
    bool playerAtWar = false;
    for (int o = 1; o < Nowner_ && !playerAtWar; ++o)
        if (starsOwned(o) > 0 && war_[kPlayer * Nowner_ + o]) playerAtWar = true;
    if (aliveAi > 0 && aiAllied == aliveAi && !playerAtWar)
        return Victory::Unification;
    // t291 UPGRADE to the CITED vendor comparator (docs/re/_wip_t290.md S1,
    // evaluator FUN_00024a34 file 0x24b9c..0x24bbe, read verbatim):
    //     eax = floor(2*T/3) + 1 ; cmp eax, V ; jg skip ; -> Control
    // i.e. Control iff V >= floor(2T/3)+1  <=>  V > 2T/3 (integer-exact).
    // Operands: V = DAT_000482fb = scoreStars_ (the PRODUCED controlled-system
    // count from the pruned flood, score.md S17/S18) and T = DAT_00016143 ==
    // total stars (score.md S3, the same field the 'c' overlay disproducer
    // reads). The arm is therefore NOT starsOwned-based: the previous
    // `mine * 2 > total` default (the end-ctrl.txt header comment "over half")
    // is MEASURED-WRONG on both the operand and the threshold -- the prose in
    // enddesc/congrat ("over two-thirds", "more than two-thirds of the stars")
    // matches the code, and the code wins. (2*total)/3 truncates toward zero ==
    // floor for total >= 0, so this is the vendor's idiv pair exactly.
    const int ctrlThreshold = (2 * total) / 3 + 1;
    if (scoreStars_ >= ctrlThreshold) return Victory::Control;  // end-ctrl (OQ-021, t291 cited law)
    return Victory::None;
}

Victory Campaign::advance() {
    if (over()) return victory_;
    ++turn_;
    abilityPhase();  // species abilities fire first (docs/re/abilities.md §3)
    incomeAndGrow();
    buildPhase();
    researchPhase();
    // t631-SHIPORDER: the human ship-order MARCH runs before the notice
    // phase so an arrival this turn notifies the entered system THIS turn
    // (vendor: contact fires at the march endpoint before combat,
    // FUN_0004a74c 0x4a8c2 / tFIRSTCONTACT ordering note below).
    shipOrderMarchPhase();
    // tFIRSTCONTACT: the vendor fires the notice at the lane-progress==endpoint
    // point DURING MARCH (FUN_0004a74c 0x4a8c2), i.e. before that turn's combat
    // resolution — an arriving ship notifies, then fights. So this runs BEFORE
    // combatPhase. fleet_ at this point = last turn's launches: the AI's own
    // launches were appended in expansionPhase last turn; combat may still
    // destroy them afterwards, but the notice already fired (vendor order).
    firstContactPhase();
    combatPhase();
    expansionPhase();
    visibilityPhase();
    diplomacyPhase();
    // t284 cadence law: the producer runs in the END-OF-TURN pass only
    // (FUN_00024f24 tail, after the per-race loop, just before the turn
    // increment). Placed after diplomacy so an alliance formed THIS turn
    // already counts in the allied mask, as in the original (the pass reads
    // live relation cells).
    recomputeScoreStars();
    victory_ = checkVictory();
    if (victory_ != Victory::None) {
        events_.push_back({turn_, std::string("VICTORY: ") + victoryName(victory_) +
                                  " (" + victoryConditionFile(victory_) + ".txt)"});
    }
    return victory_;
}

int Campaign::starsOwned(int owner) const {
    return static_cast<int>(std::count(owner_.begin(), owner_.end(), owner));
}

int Campaign::techsOwned(int owner) const {
    int n = 0;
    for (bool b : ownedTech[owner]) n += b ? 1 : 0;
    return n;
}

double Campaign::resources(int owner) const { return res[owner]; }

int Campaign::playerScorePct() const {
    // t284 UPGRADE to the cited disproducer law (docs/re/score.md S2, raw bytes
    // 0x280be..0x280e5): displayed percent = TRUNC(100 * DAT_000482fb / T) with
    // T = total stars (u32 DAT_00016143 >> 16). The idiv at 0x280e3 TRUNCATES,
    // so no +0.5 here (the pre-t284 rounding of an owned-star share was a
    // documented default; the numerator AND the rounding are both replaced).
    const int total = static_cast<int>(galaxy_.stars.size());
    return total ? (100 * scoreStars_) / total : 0;
}

// t284 — replay of the witnessed producer FUN_00024274 (payload file
// 0x24274..0x243fc; Ghidra decompile cross-checked instruction-for-instruction
// against objdump of work/ascend_payload.bin; full law + corpus validation in
// docs/re/_wip_t284.md). One flood step: walk `star`'s lane list, admit a lane
// only if its far star passes visibility + presence and the lane is uncontested,
// then recurse INTO the far star (a failing lane prunes that whole subtree —
// this is what makes V jump by whole branches, e.g. t912 11->22 with zero
// systems change, and fall 23->14 in one combat sprint).
void Campaign::floodControlled(int star, std::vector<char>& laneDone,
                               unsigned allowedMask, int& count) const {
    if (star < 0 || star >= static_cast<int>(galaxy_.stars.size())) return;
    for (size_t li = 0; li < galaxy_.lanes.size(); ++li) {
        if (laneDone[li]) continue;
        const Lane& ln = galaxy_.lanes[li];
        if (ln.a != star && ln.b != star) continue;
        const int far = (ln.a == star) ? ln.b : ln.b == star ? ln.a : -1;
        if (far < 0) continue;
        // (a) visibility: original tests the far star's +0x17 (SELECT mask,
        // starSelVis_ analog) against 1<<(playerIdx&0x1f) ONLY — allied bits
        // do NOT satisfy it (the presence test below is where allies are
        // forgiven). Star reveal law: debugflags.md STAR REVEAL.
        if (!(starSelVis_[far] & viewerMaskFor(kPlayer))) continue;
        // (b) presence: original rejects the lane iff
        //     (far+0x14 | far+0x15) & ~(allied | 1<<player) & 0x7f  != 0.
        // The mask pair measured == races owning a planet at that star
        // (48/50 on the production save; the 2 exceptions are partial/multi-
        // owner presence the rewrite cannot express — owner_ is ONE owner per
        // star, so a contested star reads as its owner here [documented]).
        const int fo = owner_[far];
        if (fo != kPlayer && fo >= 0 && !((allowedMask >> fo) & 1u)) continue;
        // (c) contest: the original breaks the lane scan on any live ship with
        //     +0x59 == this lane pointer, owner != player, relation != 3
        //     (ALLIANCE, OQ-023). MEASURED: kind-5 (lane) orders really do hold
        //     lane-pool pointers (scripts/r284_contest_census.py re-read under
        //     the pointer law), so the rewrite's transit crossing this lane is
        //     the faithful analog.
        bool contested = false;
        for (const ShipInTransit& sh : fleet_) {
            if (sh.owner == kPlayer || sh.owner < 0) continue;
            if ((allowedMask >> sh.owner) & 1u) continue;   // allied traffic is free
            if ((sh.from == ln.a && sh.target == ln.b) ||
                (sh.from == ln.b && sh.target == ln.a)) { contested = true; break; }
        }
        if (contested) continue;
        laneDone[li] = 1;      // the original's lane rec+0x21 mark (per-pass)
        ++count;               // state->[+0x354eb] += 1
        floodControlled(far, laneDone, allowedMask, count);
    }
}

// t284 — the FUN_00024f24 TAIL: clear marks, seed from home presence, flood.
// Cadence is the law: this runs ONLY in the end-of-turn pass, which is why
// every banked post-load slot reads V==0 (score.md S10 #2) and why t283's
// watchpoint fired +3.1-3.3 s after NEXTTURN and never on idle.
void Campaign::recomputeScoreStars() {
    std::vector<char> laneDone(galaxy_.lanes.size(), 0);   // mark clear
    const int home = (kPlayer < static_cast<int>(homeStar_.size())) ? homeStar_[kPlayer] : -1;
    // Original gate: home star +0x14 bit for the player. owner_ proxy [as (b)].
    if (home < 0 || owner_[home] != kPlayer) { scoreStars_ = 0; return; }
    unsigned allowed = 1u << kPlayer;
    for (int o = 1; o < Nowner_; ++o)
        if (dipState_[o - 1].allied) allowed |= 1u << o;    // relation cell == 3
    int count = 1;             // the home system itself counts as 1
    floodControlled(home, laneDone, allowed, count);
    scoreStars_ = count;
}

std::string Campaign::traceLine() const {
    char buf[192];
    std::snprintf(buf, sizeof(buf),
                  "turn %3d | player stars %2d score %3d%% techs %2d | ai stars",
                  turn_, starsOwned(kPlayer), playerScorePct(), techsOwned(kPlayer));
    std::string out(buf);
    for (int o = 1; o <= cfg_.aiCount; ++o)
        out += " " + std::to_string(starsOwned(o));
    if (ability_[kPlayer] != SpeciesAbility::Unknown)
        out += std::string(" | SA ") + abilityName(ability_[kPlayer]);
    return out;
}

}  // namespace ascend::game
