# _wip_tPUSH — 2026-11-29 (push of D36/D37-landed HEAD to the public repo)

## P0 — Assignment
STATE.md NEXT ACTION = PUSH. HEAD (c70347c, tPLB-R2) gate-green; D36 items 1+3
and D37 items 1..6 all landed. Push via the documented sanitized-export route.

## P1 — Divergence shape (MEASURED, expected, not an incident)
- `git merge-base FETCH_HEAD HEAD` = EMPTY: local main (845 commits) and remote
  main (833 commits) share NO history — the public history is the
  filter-branch-rewritten lineage (privacy scrub t383/t396 changes every
  commit's committer/date, so SHAs diverge from the private tree by
  construction). Precedent verbatim in STATE.md ~5829 (t396: "the row's
  fast-forward expected premise FAILED because the privacy rewrite diverged
  history by construction — force-with-lease pinned to the FETCHED tip is the
  correct shape").
- Remote tip b597ba8b "harness: RUN_BUDGET 10800->21600" (2026-11-29 00:59),
  author uniform Weyland Smith noreply. Subjects-only-on-remote = 1 (the t383
  RE-EXPORT row, whose local twin carries the un-scrubbed ISP token — same
  commit, scrubbed differently). ZERO foreign/user commits to preserve.
- `git diff --diff-filter=D --name-only FETCH_HEAD main` = 0 files: the export
  tree deletes nothing that exists on the remote (content-only superset).

## P2 — THE REAL WORK: data-less suite was RED (17 failed), fixed GREEN
Fresh-clone verification (tar of export, no build dir, no vendor data) of the
FIRST export: `672 tests, 330 skipped, 17 failed`. Root cause: 11 TEST bodies
read vendor paths with no REQUIRE_DATA():
  test_indframe_tpf5a.cpp helpShpK0_dimsAre336x256_tPF5A (lib.load extracted/help.shp)
  test_rowart_tpf4.cpp    ship_shape_corpus_files_tpf4  (ifstream smship*.shp existence)
  test_planetview_tplv2.cpp orbital_hover_outline_tPLV2 (loadCampaign has_value)
  test_squarepopup_tpf2.cpp square_popup_{content,button}_law_tpf2 (loadCampaign)
  test_researchgeom_trsvc.cpp x5 (researchTree mainCount()==66 on empty tree)
  test_researchanchor_tRSV1d.cpp researchanchor_hit_and_draw_share_the_word_tRSV1d
Guards were NEVER written for these files (git show of the creation commit:
0 REQUIRE_DATA). This is exactly the class banked in the
publish-sanitized-repo skill ("every NEW data-reading test re-introduces the
crash class; the guard census is NOT one-time") — and it shipped silently in
prior pushes because gate.sh runs WITH data (guards are no-ops there).
FIX: REQUIRE_DATA() as first statement in exactly the 11 measured-failing
bodies. Decision on scope: the regex census (scripts/tGUARD_census.py) flags
60 files / ~300 more tests as "data-reading", but they PASS data-less (they
only cite paths in comments/strings without reading); blanket-guarding them
would gut the data-less signal (a stranger's run would skip half the suite).
Census kept as an INFORMATIONAL drift alarm, not a gate.
POST-FIX MEASURED:
  with data (working repo): 672 tests, 0 skipped, 0 failed
  data-less clone:          672 tests, 341 skipped, 0 failed
Commit 30aa5da0 (tests x6 + scripts/tGUARD_census.py).

## P3 — Verify legs (all on HEAD incl. the guard fix)
- HEAD gate (pre-guard-commit c70347c): "ALL CHECKS PASS (milestone=6)" —
  /tmp/tPUSH_gate_head.log.
- Export 2 (/tmp/pubpush-tpush2, publish_public.sh, GITHUB_USER set BEFORE —
  identity-skip pitfall honoured): vendor-free gate 0 objects, blob-scan gate
  pass, keep-list pass; identity census 846/846 noreply (see P4).
- Data-less build+test of the fixed tree: 672/341/0 (above).

## P4 — Push mechanics
- Export dir origin points at the LOCAL SRC clone (banked trap) —
  `git remote set-url origin https://github.com/weylandsmith/ascendancy-rewrite.git`
  BEFORE the deciding fetch (t389 law).
- Lease: `--force-with-lease=main:b597ba8b234f903e4ad60197655b43226288c5fa`
  (SHA fetched THIS session).
- Credential: GIT_ASKPASS helper reading ~/.config/gh-pub-token (mode 600,
  token never in argv/URL/config); helper DELETED after push, verify absent.
- Post-push: `git ls-remote ... main` must print the pushed tip SHA.
