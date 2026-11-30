# WIP tTITLE-WITNESS (started 2026-11-30, second session on the D34 residual)

Assignment (docs/STATE.md NEXT ACTION): decide what the VENDOR paints behind the
cited LOADSCREEN/LOADLIST chrome for state 2 (save) and state 4 (load), using
the r1_adcapture BOOT-phase click channel — the one input path proven to work
at the title screen. If that channel is deaf too: bank the negative and STOP
(no fourth rig).

Pre-flight: live-timeline.jsonl unchanged (mtime 2026-11-26) => no new sitting,
r1_t85g_sitting.py NOT run.

## W1 CONTROL-PLANE FIX: the "teal band steady 240..270" was never hover [measured]
The previous iteration read the steady teal census at ROOT rows 240..270 as
"title screen up" and clicked 250,295 as "the New Game row". Measured on a
fresh 640x480 boot (work/r1/tTITLE-w-20261130-061217/poll80.png, full-root
scan): the teal band sits at ROOT = emu rows 240..270, which is EXACTLY the
windows.txt PLAYTUTORIAL rect (240-270). It is the idle/default-highlight band,
present WITHOUT any pointer interaction. Consequences:
 - "teal steady 240..270" is a valid title-UP indicator, but says nothing about
   whether input lands (F6's phrasing "band steady the whole run" only proved
   the game kept painting the title, which the 0-px diff had already said).
 - The F6 rigs clicked (250,295) window coords = emu row 295 = FRESHGAME. That
   part was right (x 250 is inside 159..477). The LOAD/SAVE rows in the earlier
   RFB sessions were clicked at window y 375/415 — also correct per windows.txt.
   So the geometry was NOT the F6 failure. [inferred] the failure was timing or
   channel, which is what this session discriminates.

## W2 The working driver's click SHAPE differs from the F6 rigs [verified, code]
scripts/r1_adcapture.sh fires the title click only at wall-clock t>=75 (its
default SCHEDULE 75:318:293), RE-FIRES every 11 s, and keeps dosbox-x alive
under `timeout -s KILL $((BOOT+40))` with plain `-time-limit`. The F6 rigs
fired single shots starting ~40 s after launch at the 800x600 geometry (root
offset +80,+100) or 640x480. This session therefore: same conf shape VERBATIM,
scratch copy work/r1/game-w2 (cp -a of work/r1/game), Xvfb 640x480x24, waits
for title-up, SETTLES to t>=80 s wall clock, then fires each row 3x spaced 4 s.
Session: scripts/tTITLE_witness_session.py -> work/r1/tTITLE-w-<ts>/.

## W3 CHANNEL IS LIVE — THE F6 DRIFT IS NOT REPRODUCED [measured, run tTITLE-w-20261130-061828]
Production /usr/bin/dosbox-x + scratch game-w2 + Xvfb 640x480x24 + tools/xsend:
 - LOAD row (318,375) x3: repaint 255051/256000 px vs the title baseline
   (full-frame); Escape returned to the title with the LOAD row teal band at
   emu 360..390 = EXACTLY the windows.txt LOAD rect (hover law corroborated).
 - SAVE row (318,415) x3: repaint 222357 px.
 -dosbox-x log shows the window mode 640x400 -> 640x480 on entering the screen
   (the save/load screen runs at 640x480, the title at 640x400).
So the previous iteration's "both channels deaf" is NOT a property of the
channel; something about that day's rigs. The discriminating variables this
session changed together (cannot separate them from one run): 640x480 geometry
+ settle to t>=80 s + 3x re-fire shape + fresh scratch copy. [inferred] most
likely the settle/timing (the working driver never clicks before t=75).

## W4 THE SAVE SCREEN IS NOT THE 2savegam ART [measured — THE ANSWER]
work/r1/tTITLE-w-20261130-061828/20_save.png (640x480, vision + pixel census):
the vendor SAVE screen shows a RED header band with the text "Save Game" and a
FULL-WIDTH per-slot SUMMARY ROW per save: index "1."-"5.", race emblem, race
name "Chamachies", "Day 1066", file date/time "10/21/26 1:09 am", a race
PORTRAIT circle, a "Fleet" triangle-icon grid, a "Colonies" icon grid, a
"Discoveries" icon grid, plus tech/race glyphs at right. Background of the
body = flat dark navy (sampled ~RGB(12,32,48) / (0,170,81) icon greens),
NOT artwork.
 - The RESTORED 2savegam/4loadgam rec0 PNGs (work/r1/shp_png/) are a
   "LOAD GAME"-titled red band + a narrow FILE list panel (ASCEND02.SAV rows)
   over black — i.e. a DIFFERENT layout from what the engine actually paints.
   [inferred] they are an early/unused variant (consistent with the D1
   "historical curiosity" ruling and with F7: no cited load route).
 - The summary row content (Day, date/time, portrait, fleet/colonies/discovery
   grids) is DYNAMIC per-slot data, so the engine must paint it from the save
   headers — a backdrop .shp could not carry it.
=> Vendor law MEASURED: state-2 save screen paints chrome + dynamic summary
   rows over a flat dark-navy body; NO 2savegam.shp/4loadgam.shp artwork.
   The port's named-seam decision (no backdrop blit) is now MEASURED-CORRECT,
   not just uncited.

## W5 LOAD leg over-fired — the state-4 screen itself was never framed [measured]
The 3x LOAD click sequence went past the open screen: by the 8 s grab the game
had PICKED a slot (click 2/3 landed on a slot row) and loaded the campaign
(10_load.png = the GALACTIC MAP, turn counter 01254). Escape from there
returned to the TITLE with LOAD highlighted (15_escape.png). So state-4's body
is still unwitnessed. Follow-up mini-session: ONE click, grab fast, Escape.
[unverified hypothesis from the save-screen law] the load screen is the same
summary layout with a "Load Game" band.

STATUS: W4 closes the assignment's core question for SAVE; W5 pending.

## W6 THE LOAD SCREEN IS FRAMED — STATE-4 LAW MEASURED [run tTITLE-wl-20261130-063600]
One click, first grab at +1 s: 10_load_t1.png = "Load Game" on a SOLID GREEN
header RGB(0,85,40); body identical to the save screen: FLAT navy RGB(12,32,48)
(mode colour over 2659/2700 sampled px in the right gap, 1929/1930 at left) +
the SAME dynamic per-slot summary rows (index, emblem, race name, Day, date/
time, portrait, Fleet/Colonies/Discoveries grids, glyphs). load-vs-save diff
24511 px bbox (7,47)-(633,480) — band colour + caption + per-slot dates only.
The RESTORED 4loadgam rec0 art ("LOAD GAME" band + narrow FILE panel over
black, header colours (121,0,0)/(153,4,0) mottled) matches NEITHER screen;
2savegam rec0's header is GREEN (16,165,36) at y8 — i.e. the art family's
band/mode mapping doesn't even agree with the live screens (live SAVE is RED,
live LOAD is GREEN; ART2 is green, ART4 is red = INVERTED, another tell the
art predates/diverges from the shipped screens).
=> FINAL LAW (distilled to docs/re/boot.md tTITLE section): state-2/4 paint
   flat navy + mode-coloured band + dynamic summary rows; NO .shp backdrop;
   the 2savegam/4loadgam family is confirmed UNUSED (dynamic witness added to
   the F7 static negative). Port's no-backdrop named seam = measured-correct.

## W7 channel/drift resolution for the harness
Deafness did NOT reproduce with: 640x480x24, settle t>=80 s, 3x re-fire, fresh
scratch game-w2. Also banked: the title's steady teal band is the PLAYTUTORIAL
rect (idle highlight, not hover); after a LOAD-row click the band moves to emu
360..390 = the windows.txt LOAD rect (hover law corroborated); the save/load
screen runs 640x480 so the title's root +40 offset does NOT apply there;
over-firing LOAD (3 clicks) PICKS a slot and loads the campaign — one click is
the right shape for that row.
