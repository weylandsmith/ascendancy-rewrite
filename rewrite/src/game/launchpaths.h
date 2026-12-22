// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// tLAUNCH-0ARGS (D47 user ruling 2026-12-18/19, docs/DECISIONS.md): the
// ZERO-SWITCH LAUNCH path law. "I want to be able to launch it with no
// command-line switches and have it just work - pick up the data files ...
// launch with the UI by default ... I shouldn't have to specify any
// command-line options in order to be able to save a game." Plus the
// placement ruling: "let's have the executable first search ./data/ off of
// the folder that the game was launched from. Saves should be saved to
// either the folder that the game was launched from, or to ./savegames/ off
// of the folder that the game was launched from."
//
// This is a PORT-side placement law (USER-RULING evidence role) — it makes
// no vendor claim. The rules it encodes:
//   DATA precedence (first USABLE candidate wins):
//     1. <launch dir>/data        (the D47 documented layout: the .cob
//                                  archives AND extracted/ as siblings)
//     2. <exe dir>/data           (desktop double-click lands here)
//     3. $ASCENDANCY_DATA         (the env var gate.sh --portable already
//                                  uses; usable = same rule)
//     4. the compiled-in repo root (ASCENDANCY_SOURCE_DIR — dev checkouts)
//   USABLE(dir) = dir/extracted/ascend00 exists. tDATA-COB-OPTIONAL
//   (2026-12-21) DROPPED the old second half (an ascend00.cob at the root or
//   under game/): every reader in the port — buildCampaign's tables, the
//   title/UI shape libraries, audio's manifests, the media smokes — opens
//   dataRoot/extracted/..., and the ONLY reader of the archives themselves is
//   loadGameData's boot-time .bin cross-check (census: CobArchive has no
//   consumer outside formats/cob.* and main.cpp's GameData, whose `archives`
//   member is read only by the boot report line). So the extracted tree is
//   the hard requirement and the containers are OPTIONAL; a data dir the user
//   unpacked themselves is a complete data dir. The archive location is still
//   RESOLVED and reported (LaunchPaths::archives) so the boot line can name
//   what was skipped rather than refuse to start. A candidate missing
//   extracted/ascend00 is RECORDED with its reason so the failure message
//   names every path searched (D47 requirement (2)).
//   The degrade is NOT symmetric: an archive with no extracted/ascend00 next
//   to it is still unusable (the containers are not read at play time).
//   --data DIR overrides the whole search.
//   SAVES precedence: --saves DIR override; else <launch dir>/savegames
//   when it exists or the launch dir is writable (created LAZILY by the
//   save writer, never at boot); else the launch dir itself (the user's
//   other named option). NEVER inside a data dir's game/ subtree
//   (supply-your-own law, t387).
//   UI DEFAULT: a launch with ZERO mode-switches opens the UI; any of
//   --headless/--turns/--campaign(without --ui)/--flic/--fonts/--intro/--save
//   keeps the old non-UI path, so every existing harness invocation behaves
//   identically (census docs/re/_wip_tLAUNCH0ARGS.md F1).
#include <string>
#include <vector>

namespace ascend {
namespace game {

struct LaunchPaths {
    std::string dataRoot;   // empty = nothing usable found
    std::vector<std::string> searched;  // "path: reason" per candidate tried
    std::string savesDir;   // candidate dir; may NOT exist yet (lazy create)
    // tDATA-COB-OPTIONAL: the directory holding the ascend00.cob container
    // for the chosen dataRoot (the root itself, or its game/ subdir), or
    // EMPTY when no container is present — the containers are optional and
    // loadGameData names each one it skips instead of refusing to start.
    std::string archives;
};

// True iff `dir` holds extracted/ascend00 (the tDATA-COB-OPTIONAL rule: the
// extracted tree is the only hard requirement; see the law above).
bool dataRootUsable(const std::string& dir);

// The directory holding the .cob containers for `dir`: `dir` itself when a
// container (ascend00/01/02.cob) sits there, `dir/game` when they sit in the
// dev-checkout layout, else "" (no containers — an optional degrade, not a
// refusal). Any one of the three counts: the .bin cross-check lives in
// ascend02.cob, and loadGameData reports each missing archive by name.
std::string dataArchiveDir(const std::string& dir);

// Full resolution per the law above. Empty `dataOverride`/`savesOverride`
// mean "no --data/--saves flag". `launchDir` is the process cwd at start,
// `exeDir` the executable's own directory, `envData` $ASCENDANCY_DATA (may
// be empty), `compiledIn` ASCENDANCY_SOURCE_DIR.
LaunchPaths resolveLaunchPaths(const std::string& launchDir,
                               const std::string& exeDir,
                               const std::string& envData,
                               const std::string& compiledIn,
                               const std::string& dataOverride,
                               const std::string& savesOverride);

// The UI-default rule as a pure function (pinned by
// test_launchpaths_tlaunch0args): bare launch => UI; any explicit mode
// switch => the harness path it always was.
bool uiDefaultFor(bool uiExplicit, bool headless, int turns, int campaign,
                  bool flic, bool fonts, bool introRequested, bool saveBoot);

}  // namespace game
}  // namespace ascend
