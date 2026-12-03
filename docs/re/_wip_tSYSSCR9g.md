# tSYSSCR-9G WIP — fire the ship-row arm at the CRELL system view

Task (STATE.md NEXT ACTION, F49 follow-on): the player race owns EXACTLY ONE
kind-4 ship record (rec33 @0x3ce37, system ptr 0x256945 = star Crell, F49
census). LOOP A is owner-gated, so the ship arm 0x14d07 is only reachable in
the CRELL system view. Rig = scripts/tSYSSCR9f_session.py reused/minimally
edited; legs fn_entry 0x14bc0 / ship_arm 0x14d07 / mode_setter 0x32ee0.

## F50 — pip identification is solvable OFFLINE (pre-run, 2026-12-03)
The t9G assignment says "try candidates until the oracle says Crell, max ~6
clicks" — but star_candidates is DETERMINISTIC (green-annulus flood on the
pre-entry map grab), so the candidate ORDER is reproducible from the t9F run's
own screenshot work/r1/dbg-tSYSSCR9fA-a3-20261203-002000/10_map_pre.png.
Recomputed offline: 24 candidates, nearest-first (d_ic, x, y, px):
  0 (6.1,237,288) 1 (56.0,182,284) 2 (65.9,299,257) 3 (79.6,274,353)
  4 (106.4,337,243) 5 (113.5,346,317) 6 (119.2,231,401) 7 (120.2,154,368)
  8 (135.4,345,199) 9 (141.2,324,170) 10 (142.2,365,218) 11 (143.3,257,424)
  12 (143.8,379,310) 13 (157.9,389,328) 14 (168.2,367,174) 15 (169.0,337,145)
  16 (183.5,421,269) 17 (190.3,52,242) 18 (192.1,428,310) 19 (199.5,302,93)
  20 (210.4,377,124) 21 (213.5,451,268) 22 (221.3,298,69) 23 (250.8,397,88)
Candidate 0 (237,288) is the 6px-away annulus the t308b exclusion radius was
built for (Icarus pip 238,282). If Crell is not in the first ~6 candidates,
blind clicking cannot reach it in budget -> pip must be IDENTIFIED.

F50a (MEASURED, offline): PROJECTION IDENTIFICATION REFUTED. Rest-camera
pinhole (t416 rest law sx=cx+35x/(1500-z), sy=cy-35y/(1500-z), standoff 1500
zoom 35 verified immediates) maps only 1/24 candidates to its nearest star
(Tonklinus @ (237,288) d=2.4px); the two VERIFIED pip<->star pairs (t308:
(182,284)->Vega k0; (238,282)->Icarus k33) are both off the rest model by
tens of px -> the RESUME.GAM camera basis is NOT at rest (or origins/zoom
differ at runtime). Fitting a 5-DoF camera from 2 pairs is underdetermined.
Projection route ABANDONED for this task (would need the runtime camera
matrix read out of the save — COSMOSWnd +0x102/+0x14e/+0x574 unlocated).

F50b (MEASURED, offline): F49 census RE-VERIFIED verbatim on a3 46.sav with
the documented ship_array_law (scripts/r1_slot.py SHIP: base=B+0x82bb0+
0x3a095, stride 0x162, n=[B+0x82bb0+0x43489]>>16=30): rec1 owner1 kind4 @
Vernunft 0x256045; rec13 owner1 kind4 @Atropos 0x255c85; rec33 owner0 kind4
@ 0x256945 = CRELL star-record ptr (star k=36, member name 'Crell', planets
Crell I 0x270159 + Crell II 0x2701d4 both owner byte 0). CRELL IS THE PLAYER
HOME SYSTEM (income-law.md: "player home Crell III") -> discovered/visible
on the map by the t192 lane law; clicking its pip enters the view.

F50c (DESIGN, t9G rig): pip identification by ORACLE SCAN, leg-free phase 1:
click candidates (fresh star_candidates() from the session's own map grab,
same deterministic law — F50 list above), wait for the NEXT autosave slot
(autosave=10s cadence; read DAT_43504 via sel_oracle = newest .sav Memory
member+0x88+0x43504, name via star_name_at); name change = entered a system
-> record (pip -> star name), escape_to_map (verified ladder, no blind
Escape), next candidate. ~13s/candidate, 24 candidates worst case ~6 min,
leg-free = no freeze exposure. Phase 2 (armed, legs fn_entry/ship_arm/
mode_setter): click Crell's pip, bank windows, then row clicks (543,250) +
(543,292) pulses (t9F choreography). FALLBACK PHASE 3 (same run, not the
refuted route — the F48 SECOND-WRITER question is explicitly NOT refuted):
escape to map, Icarus pip (238,282) direct entry, row-0 click (fires the
0x16c0d build-slot mode-0 writer per F48), THEN an extra repaint click and
watch ship_arm for the mode-0 slot-row painter.
