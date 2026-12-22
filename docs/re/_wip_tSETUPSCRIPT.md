# tSETUP-SCRIPT — the one-command data importer (2026-12-21)

Task (STATE queue Q12): one `scripts/setup_data.sh` that ASKS for the folder
holding the original game files, unpacks the three `.cob` archives into the
D47 launch layout, verifies counts, prints the launch command, is idempotent,
and never writes into the source. Close bar: a run against a SCRATCH copy of
the vendor dir must produce a tree the REAL binary boots from with zero
switches. The destination layout itself was already proven sufficient by
`scripts/tDATACOB1_witness.sh` (tDATA-COB-OPTIONAL, docs/re/_wip_tDATACOB1.md);
this row's new proof is the SCRIPT producing it.

## F1 The importer (scripts/setup_data.sh, new)

- Source discovery: arg `$1`, else `$ASCENDANCY_DATA`, else an interactive
  prompt (only when stdin is a tty — non-interactive with no source FAILS FAST
  with a named remedy instead of hanging on `read`; witness leg G). Archives
  are looked for at `SRC/ascendNN.cob` then `SRC/game/ascendNN.cob` (the DOS
  install-tree shape; witness leg H), and all three must sit in ONE folder.
- Destination: `TARGET/data/extracted/ascendNN/` (TARGET default `$PWD`,
  `-d` overrides) — exactly the D47 launch-dir layout the binary already
  resolves first (rewrite/src/game/launchpaths.cpp candidate 1
  `launchDir/data`, `dataRootUsable` = `extracted/ascend00` is a directory;
  NO rewrite/src change was needed or made).
- Extraction reuses `scripts/cob.py extract` verbatim (the same importer
  README §Supply your own data documents and gate 3b asserts); no new decoder.
- NEVER writes into the source: any overlap between source and target
  (target==source, target inside source, source inside target) is a hard
  refusal BEFORE any write (witness legs C/G). Extraction lands in a staging
  dir `TARGET/data/.extracted.tmp.$$` and is verified (54/328/89 file counts)
  BEFORE being moved into place, so a truncated archive or a full disk cannot
  leave a half-written `extracted/` — the previous tree is swapped out only
  once the new one is complete (re-run = refresh, never merge; leftovers are
  trap-cleaned).
- Exit contract: progress lines to stdout, errors to stderr with `setup_data:`
  prefix, final machine-readable line `SETUP_DATA_OK target=... source=...
  counts=54/328/89` on success only.

## F2 WITNESS scripts/tSETUPSCRIPT_witness.sh — PASS 2026-12-21 (all legs)

Scratch source `/tmp/tsetupscript/src` = copies of the three vendor `.cob`s +
a decoy `README-user.txt`, md5-manifested before and after:
- B: import exits 0, `SETUP_DATA_OK`, produced tree counts 54/328/89 exact.
- C: source folder byte-unchanged (manifest diff empty, decoy intact).
- D: produced tree holds extracted/ ONLY — zero `.cob` files copied, no
  `game/` subtree, nested members extract too (`ascend02/data/intro65a.flc`,
  the N-vs-N+1 last-entry regression file, present).
- E: ZERO-ARG launch of the real binary with cwd=produced dir reaches the
  title: `launch: data /tmp/tsetupscript/launch/data  saves
  /tmp/tsetupscript/launch/savegames  archives none (optional, cross-check
  skipped)  ui default-on`, then `archives: SKIPPED 3 of 3`, `ui window
  640x480`, `ui title art ok`, zero `data load FAILED` — the D47 launch-dir
  candidate picks the produced tree with no switches.
- F: re-run idempotent — byte-identical produced tree (md5 manifest), no
  `.extracted.tmp`/`.old` leftovers.
- G: refusals — source with no archives (names `ascend00.cob not found`,
  writes nothing), target==source and target-inside-source (explicit refusal),
  non-interactive no-source (`timeout 10` + `</dev/null`: fails fast, names
  the remedy, never hangs).
- H: DOS install-tree shape (archives under `SRC/game/`) is found; the report
  names the subdir it came from; counts exact; source manifest unchanged.
- Prompt path (interactive): run under `script -qec` pty with the path fed on
  stdin — prompts, accepts, exits 0, 54/328/89 (same scratch copy,
  /tmp/tsetup_prompt). The `read` leg is real, not dead code.

## F3 Gate stage 4b-3 (scripts/gate.sh)

Vendor-gated stage: runs `scripts/setup_data.sh "$ROOT/game" -d /tmp/gate_setup_data -q`,
requires exit 0 + `SETUP_DATA_OK` + counts 54/328/89 + zero copied `.cob` in
the produced tree. Source-untouched is already guarded gate-wide by the P0
bidirectional checksum of `game/`, so the stage does not re-hash it. Boot of
the produced tree is NOT re-run here — 4b-2 already boots an extracted-only
tree and the witness leg E covers this script's output specifically.
MUTATION CHECKS (run with the script's OWN verify calls neutered, so only the
gate's independent assertions could catch it): ascend01 extraction skipped ->
gate fails "produced ascend01 with 0 files, expected 328"; a `.cob` copied
into the target -> gate fails "copied a .cob container into the produced
tree"; unmutated script -> stage passes. Both gate legs bite independently of
the script's self-checks.

## F4 Notes / non-findings

- `cob.py extract` of all three archives takes ~1 s wall (ascend02 60 MB
  dominant) — cheap enough for a gate stage.
- The script prints the launch line with the repo-built binary path; copying
  `rewrite/build/ascendancy` into TARGET also works because the launch search
  checks the exe-dir's `data/` second (launchpaths.cpp candidate 2).
- No rewrite/src change; no vendor claim anywhere (user-ruling tooling, same
  class as tLAUNCH-0ARGS / tDATA-COB-OPTIONAL).
