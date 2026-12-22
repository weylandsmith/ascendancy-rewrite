// SPDX-License-Identifier: GPL-3.0-or-later
// tDATA-COB-OPTIONAL pins (2026-12-21, queue row Q11 in docs/STATE.md; law +
// measurement docs/re/_wip_tDATACOB1.md). USER-RULING / PORT-SIDE evidence
// role, same class as tLAUNCH-0ARGS D47: this is the port's own data-directory
// acceptance rule, not a vendor claim.
//
// THE LAW PINNED HERE:
//   USABLE(dir) == dir/extracted/ascend00 exists — and nothing else.
//   The .cob containers are OPTIONAL because nothing reads them after boot:
//   GameData::archives (main.cpp) is consumed only by the boot report line,
//   and every play-time reader opens dataRoot/extracted/... (census
//   _wip_tDATACOB1.md F1). The container location is still RESOLVED and
//   reported (LaunchPaths::archives) so the boot line can name what was
//   skipped instead of refusing to start.
//   The degrade is NOT symmetric: containers with no extracted/ tree are
//   still refused — the containers are never a substitute for the tables.
#include <filesystem>
#include <fstream>
#include <string>

#include "harness.h"
#include "game/launchpaths.h"

namespace ag = ascend::game;
namespace fs = std::filesystem;

namespace {

void mk(const fs::path& p) {
    std::error_code ec;
    fs::create_directories(p, ec);
}

void stubFile(const fs::path& p) {
    std::ofstream(p, std::ios::binary) << "stub";
}

struct Scratch {
    fs::path root;
    Scratch() {
        std::error_code ec;
        root = fs::temp_directory_path(ec) / "tdatacob1_pins";
        fs::remove_all(root, ec);
        fs::create_directories(root, ec);
    }
    ~Scratch() {
        std::error_code ec;
        fs::remove_all(root, ec);
    }
};

}  // namespace

TEST(extracted_only_dir_is_a_usable_data_root_tdatacob1) {
    Scratch s;
    // THE headline: an extracted-only data dir (what `scripts/cob.py extract`
    // leaves behind, with the containers thrown away) is a complete data root.
    mk(s.root / "data" / "extracted" / "ascend00");
    CHECK(ag::dataRootUsable((s.root / "data").string()));
    // ...and it resolves through the normal search, reporting NO container.
    mk(s.root / "launch" / "data" / "extracted" / "ascend00");
    const auto lp2 = ag::resolveLaunchPaths((s.root / "launch").string(), "",
                                            "", "", "", "");
    CHECK(lp2.dataRoot == (s.root / "launch" / "data").string());
    CHECK(lp2.archives.empty());  // no container: reported, not refused
    // The dev-checkout layout (extracted/ + game/ siblings) works the same way
    // with no containers at all: candidate = <dir> itself or <dir>/data.
    mk(s.root / "g" / "game");
    mk(s.root / "g" / "extracted" / "ascend00");
    CHECK(ag::dataRootUsable((s.root / "g").string()));
    const auto lp3 = ag::resolveLaunchPaths("", (s.root / "g").string(), "", "",
                                            "", "");
    // exe-dir candidate is <exeDir>/data, which does not exist here, so the
    // search must fall through to nothing rather than accept g/ implicitly.
    CHECK(lp3.dataRoot.empty());
}

TEST(archive_dir_is_reported_not_required_tdatacob1) {
    Scratch s;
    // Container at the data root -> archives names the root itself.
    mk(s.root / "root" / "extracted" / "ascend00");
    stubFile(s.root / "root" / "ascend00.cob");
    CHECK(ag::dataArchiveDir((s.root / "root").string()) ==
          (s.root / "root").string());
    // Container under game/ (the dev-checkout layout) -> archives names game/.
    mk(s.root / "dev" / "game");
    mk(s.root / "dev" / "extracted" / "ascend00");
    stubFile(s.root / "dev" / "game" / "ascend02.cob");
    CHECK(ag::dataArchiveDir((s.root / "dev").string()) ==
          (s.root / "dev" / "game").string());
    // No container at all -> empty string (an optional degrade, NOT a refusal:
    // dataRootUsable above is what decides usability).
    mk(s.root / "bare" / "extracted" / "ascend00");
    CHECK(ag::dataArchiveDir((s.root / "bare").string()).empty());
    // ascend02.cob ALONE counts: the seven .bin tables the boot cross-check
    // parses live only in ascend02.cob (scripts/cob.py list, 2026-12-21), so
    // a tree holding just that container still has cross-check work to do.
    mk(s.root / "only02" / "extracted" / "ascend00");
    stubFile(s.root / "only02" / "ascend02.cob");
    CHECK(ag::dataArchiveDir((s.root / "only02").string()) ==
          (s.root / "only02").string());
    // The resolver carries the field through for both the search leg and the
    // --data override leg.
    const auto lp = ag::resolveLaunchPaths((s.root / "launch").string(), "", "",
                                           "", (s.root / "root").string(), "");
    CHECK(lp.dataRoot == (s.root / "root").string());
    CHECK(lp.archives == (s.root / "root").string());
    const auto lp2 = ag::resolveLaunchPaths((s.root / "launch").string(), "", "",
                                            "", (s.root / "bare").string(), "");
    CHECK(lp2.dataRoot == (s.root / "bare").string());
    CHECK(lp2.archives.empty());
}

TEST(containers_alone_are_still_refused_tdatacob1) {
    Scratch s;
    // NOT symmetric: a dir with every container and no extracted/ascend00 is
    // unusable — the containers are not a substitute for the extracted tables
    // (every play-time reader opens dataRoot/extracted/..., census
    // _wip_tDATACOB1.md F1), so refusing it is the honest answer.
    mk(s.root / "launch" / "data");
    for (const char* n : {"ascend00.cob", "ascend01.cob", "ascend02.cob"})
        stubFile(s.root / "launch" / "data" / n);
    CHECK(!ag::dataRootUsable((s.root / "launch" / "data").string()));
    const auto lp = ag::resolveLaunchPaths((s.root / "launch").string(), "", "",
                                           "", "", "");
    CHECK(lp.dataRoot.empty());
    CHECK(lp.searched.size() == 1);
    // ...and the refusal reason names extracted/ascend00, NOT the containers
    // (the pre-tDATA-COB-OPTIONAL text blamed both, which would send a user to
    // unpack archives they already have).
    CHECK(lp.searched[0].find("needs extracted/ascend00") != std::string::npos);
    CHECK(lp.searched[0].find("ascend00.cob") == std::string::npos);
    // An empty dir is refused the same way.
    mk(s.root / "empty");
    CHECK(!ag::dataRootUsable((s.root / "empty").string()));
    // A non-existent dir is refused and named "absent".
    const auto lp2 = ag::resolveLaunchPaths((s.root / "nope").string(), "", "",
                                            "", "", "");
    CHECK(lp2.dataRoot.empty());
    CHECK(lp2.searched.size() == 1);
    CHECK(lp2.searched[0].find("absent") != std::string::npos);
}

TEST(precedence_and_saves_are_untouched_tdatacob1) {
    Scratch s;
    // The tLAUNCH-0ARGS precedence law must survive the loosening: with an
    // extracted-only launch-dir ./data and a FULL exe-dir ./data, the
    // launch-dir candidate still wins (usability is a gate, not a ranking).
    mk(s.root / "launch" / "data" / "extracted" / "ascend00");
    mk(s.root / "exe" / "data" / "extracted" / "ascend00");
    stubFile(s.root / "exe" / "data" / "ascend00.cob");
    mk(s.root / "envdata" / "extracted" / "ascend00");
    mk(s.root / "repo" / "extracted" / "ascend00");
    const auto lp = ag::resolveLaunchPaths((s.root / "launch").string(),
                                           (s.root / "exe").string(),
                                           (s.root / "envdata").string(),
                                           (s.root / "repo").string(), "", "");
    CHECK(lp.dataRoot == (s.root / "launch" / "data").string());
    CHECK(lp.searched.size() == 1);  // first usable wins, search stops
    CHECK(lp.archives.empty());      // the winner has no container: fine
    // An extracted-only launch dir still beats a container-bearing env dir —
    // the ranking did NOT become "prefer the richest candidate".
    const auto lp2 = ag::resolveLaunchPaths((s.root / "launch").string(), "",
                                            (s.root / "envdata").string(), "",
                                            "", "");
    CHECK(lp2.dataRoot == (s.root / "launch" / "data").string());
    // Saves law untouched (tLAUNCH-0ARGS).
    mk(s.root / "launch" / "savegames");
    const auto lp3 = ag::resolveLaunchPaths((s.root / "launch").string(), "", "",
                                            "", "", "");
    CHECK(lp3.savesDir == (s.root / "launch" / "savegames").string());
}
