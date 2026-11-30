# _wip_tGREY1 — D37 ITEM 3 GREY TILES REOPENED (WIP)

Task (STATE.md NEXT ACTION tGREY-1): "Still grey around the non-adjacent
tiles — should be seeing planet outside what I believe you are calling the
'pips'" (D37 verbatim). D34's tPL-V1g close (pass-2 deletion) is VOID.
Re-derive which record paints what; grade with a grey-pixel pixel census
ours vs vendor.

## P0 PREFLIGHT
- Sitting check: live-timeline.jsonl mtime 2026-11-26 00:30 predates the last
  iteration (tPOPUPLAYOUT-2) — assignment stands, r1_t85g_sitting.py not run.
- No ruling block (grep 'ADJ OQ-|ADJ D3|USER:' latest = 2026-11-09 D1 batch).
- Route not refuted (grep grey/tile overlay in REFUTED-ROUTES: zero hits).

## P1 THE SURVIVING-DEFECT MECHANISM (static, bytes re-read this session)
The D37 build (b597ba8, user's clone; not an object here) already carries the
tPL-V1g pass-2 deletion. What still paints opaque over planet art is PASS 1:
ui.cpp filledDiamond at FULL (34,17) extent in conv(pal 150) teal for EVERY
valid cell. Its citation is a MISREAD of the same bytes t421 relied on:
- 0x3c274 `mov eax,0x960000` + four stores at 0x3c280..0x3c295 write
  esp+0x268/0x280/0x298/0x2b0 — these are the COLOR SLOTS of the four vertex
  records of the full-diamond VERTEX TABLE (stride 0x18: coord,coord,color —
  the hover leg 0x3bea5..0x3bec4 pushes exactly (pal 0x96, 0, y, x, x) onto
  esp+0x264..0x274 slots of the SAME table, so the table entries carry a pen
  colour word, and 0x5bf71 consumes the colour from the table).
- The ONLY polygon fill in the paint fn is the OVERLAY filler 0x62d15 (two
  callsites 0x3bd3a-region inset / 0x3be4b tiny). There is NO full-diamond
  polygon-fill call anywhere in 0x3bb19..0x3c335.
=> The vendor NEVER fills the tile cell with pal 150. The teal field seen in
t254 (dense planet) is STRUCTURE-ART BASE-PLATE pixels (the tPL-V1g finding:
plates draw the boundary), and the SPARSE vendor half of the 433 composite
shows textured planet art with tiny pips — exactly the user's law.
Port pass 1 = invented opaque fill = the surviving "grey around the tiles".

## P2 SECOND DEFECT (same pass, law-internal)
The port's overlay fill assumes the source under the diamond is ALWAYS pal 150
(interior) — a consequence of pass 1. Vendor filler law (tPF-3e F15/F18):
dst[i] := TABLE[idx][dst[i]] reads the ACTUAL screen (planet art / plate art).
Once pass 1 goes, the overlay must map the real underlying pixel, not 150.

## P2b VENDOR PIXEL WITNESS (measured this session)
Right (vendor) half of the 433 composite, at the 12 pip-lattice cell
midpoints (neighbour offsets dx=+-43.5, dy=+-21.5 and 2-step axes, 3x3
patches, conv(150) +-4): **0/72 flat-teal patches** — every sampled cell
interior is textured planet art / dark disc rim (sample px e.g. (16,37,45),
(25,25,25), (21,45,20)). Vision on the 1.6x crop confirms: disc art fills
the whole grid area, tiny pips ride on it, and the ONLY large coloured
diamonds are the structure-ADJACENT inset overlays (textured blue =
TABLE-map of the art, the tPF-3e F15 mechanism). The port's LEFT half shows
the flat teal field (34,346 exact conv-150 px). => the vendor draws no
per-cell fill; the port's pass 1 is the "grey" the user still sees.

## P2c WHY t421 MISREAD IT (attribution, banked)
t421 F5 "uniform pal[150] fill IS the cited vendor law" read the four
0x960000 stores (0x3c280..0x3c295) as a fill. They are the COLOR WORDS of
the four vertex records of the 24B-stride VERTEX TABLE (coord,coord,color):
the hover leg 0x3bea5..0x3bec4 pushes (pal 0x96, 0, y, x, x) from the SAME
table slots 0x264..0x274 into 0x5bf71 (a LINE primitive, 6 args), and the
inset/tint legs 0x3bcd5..0x3bd28 / 0x3bdcb..0x3be1e push the colour word
`mov ax,di` (class pen) separately — proving slot+8 is a per-call colour
argument, NOT a fill spec. The full-diamond vertex table's only consumers
are: line calls (hover), the clip-bounds fn 0x61770 (0x3bf5b), and the
structure-blit anchor (0x3c13e pushes esp+0x264). The ONLY polygon fill in
0x3bb19..0x3c335 is the overlay filler 0x62d15 (0x3be4b + inset twin).
t421's refutation of the 0x892ac per-class TABLE stands; its F5 fill
POSITIVE is retracted (planets-ui.md S12 amended).

## P3 FIX + WITNESS PLAN (grey-pixel census, per the assignment)
FIX: delete pass 1 (per-cell filledDiamond pal-150) + dead pen setup; the
overlay interior maps the ACTUAL screen source = the planet-art record
pixel under the diamond (vendor fill reads the screen; disc backdrops blit
BEFORE the tile loop per t428c, structure art AFTER), 0 (black) outside the
disc. Pins: per-cell fill absent; interior samples the decoded disc layer;
map call survives (anti-vacuity). Mutation M1 re-add fill, M2 interior back
to constant 150, M3 drop the map. Witness scripts/tGREY1_census.py: ours
(seed 5, species 0, RESUME->STATUS->row 0) flat-conv150 fraction inside the
disc bbox -> expect ~0 post-fix (pre-fix it is the whole field), pip pen px
still > 0; vendor half control 0/72 (P2b).

## P3b MEASUREMENT PLAN (grey-pixel census, per the assignment)
1. Vendor half of scratchpad/planet-screen-iter-433-v-original.png (x>=821):
   inside the lattice bbox, count flat pal-150 px vs textured (non-flat) px.
   [in-progress]
2. Ours (seed 5 scratch, --species 0, TWO-pop escape chain per
   tPOPUPLAYOUT_witness.sh): same census on the planet view; PASS iff the
   pip-only cells show disc art (non-flat) and flat-fill coverage ~0.

## P4 SHIP + VERIFICATION (2026-11-29)
- CODE (ui.cpp): (1) filledDiamond + PASS 1 per-cell fill DELETED (retraction
  comment at the old site cites P2c); (2) the planet-picture blit now ALSO
  decodes the disc record into discPix (screen->buffer via the anchor law)
  and the overlay interior samples dsrc = discPix[...] (0 outside the record)
  instead of the constant 150.
- PINS: test_tileoverlay_tpf3b — wiring pin += 'filledDiamond(' absent; NEW
  TEST disc_source_fill_tgrey1 (statement-anchored: dsrc read, ternary arm,
  decode call, painter-window cell-line count == 1 = affordance only,
  rmap[src] anti-vacuity, ': 150;' gone). test_rampfill_tpf3e
  rampfill_paint_wiring pin re-anchored (interior arm dsrc, ': 150;' now
  NEGATIVELY pinned). SUITE 671 -> 672/0/0.
- MUTATION scripts/tGREY1_mutate.sh (BACKGROUND + notify, P6 honoured):
  M1 re-add inlined per-cell fill CAUGHT (1 fail); M2 interior back to
  constant 150 CAUGHT (4 fails); M3 drop the disc decode CAUGHT (1 fail);
  restore md5 dcb4c611 x3; AFTER-RESTORE rebuild 672/0 (tESC-1 stale-binary
  trap honoured). work/r1/tGREY1_mutations.out.
- RUNTIME WITNESS scripts/tGREY1_witness.sh (seed 5, --species 0, RESUME ->
  STATUS -> row 0): scripts/tGREY1_census.py box (250,150)-(580,420):
  flat conv150 px = 1, frac 0.0000 (max 0.05) — pre-fix the field was ~34k
  flat px (433 LEFT half); class-pen px 347 (overlay survives); VERDICT PASS.
  Vision on the shot: textured disc art visible across the whole grid with
  pips riding on it; inset overlays near the structures read as ramp-mapped
  art (the F15 mechanism), matching the user's law "should be seeing planet
  outside the pips".
- LEDGER: no OQ row touched (D37 item 3 is the playtest defect queue);
  honest note: the t421 F5 fill POSITIVE is RETRACTED (its 0x892ac-table
  refutation stands); planets-ui.md S12 amended.
