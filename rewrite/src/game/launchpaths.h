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
//   USABLE(dir) = dir/extracted/ascend00 exists AND (dir/ascend00.cob OR
//   dir/game/ascend00.cob) — the two things loadGameData and every table
//   reader need; a candidate missing either is RECORDED with its reason so
//   the failure message names every path searched (D47 requirement (2)).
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
};

// True iff `dir` holds extracted/ascend00 AND ascend00.cob at its root or
// under game/ (the D47 usable rule above).
bool dataRootUsable(const std::string& dir);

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
