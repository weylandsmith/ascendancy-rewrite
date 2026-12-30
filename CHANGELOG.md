# Changelog

Player-visible changes to the Ascendancy rewrite, newest first. This file lists
what the game now does differently; the commit log holds the reverse-engineering
evidence behind each change (cited addresses, measurements, pin tests).

## 2026-12-29
- The targeting leader line now reaches planets and lane mouths, not just ships.
  When a weapon or special is armed and you hover a valid target, the line from
  your ship to the thing under the cursor now appears for all three target kinds
  — enemy ship, planet, lane mouth — white when the shot would be accepted,
  dark when refused. It previously appeared for ships only: the planet and lane
  arms of the hover were dead code (a brace-less branch bound the wrong way),
  so hovering a planet or a lane gave you the crosshair with no line.
- Holding either Shift key now swaps the mouse pointer to the original's
  arrow-plus-mark shape, and releasing it puts the plain arrow back. The arrow
  you see the rest of the time is also now the original's own 12x16 arrow from
  the game's mouse shape file instead of SDL's default arrow, and the swap keeps
  the same hotspot so the pointer never jumps. At a screen corner the corner
  glyph still wins: holding Shift there shows the arrow-plus-mark (the original
  suppresses the corner glyph while Shift is held) and releasing it brings the
  corner glyph straight back.
- The "Exit <ESC>" corner hint is now the mouse pointer itself, not a box
  painted on the screen. Putting the pointer on one of the four exact screen
  corners swaps it to the original's 78x47 corner glyph, anchored so it hangs
  into the screen from that corner, and taking it off the corner puts the arrow
  back; holding either Shift key suppresses it (and suppresses the corner's
  click too), exactly as the original does. The click action is unchanged. The
  old painted overlay drew pixels the original never drew, so it is gone.
- The pump-speed keys now work with Alt held down, like the original. The '-' and
  '=' keys slow down and speed up the three animation pumps (research tree
  scroll/rotation, system-view spin/zoom, star map spin). Holding Alt used to make
  them do nothing; in the original the Alt chord table has no entry for those two
  keys, so they fall through to exactly the same handler as the bare keys and still
  scale the pump. All three pumps share one speed setting, so one press slows all
  three, and the speed stays inside the original's bounds (0.1 to 10.0).
- Alt-G saves a picture of the screen. The original has a built-in screenshot key:
  pressing Alt-G writes `scr000.gif`, and each further press the next number up,
  beside the game. The rewrite now does the same, into your saves folder, as a
  plain GIF you can open anywhere. The first picture is `scr000.gif`, and if a
  write fails (say the folder is read-only) the number is not used up, so you
  never get a gap in the sequence. Like the original, the key works on every
  screen and does nothing else. Colours are the rewrite's own choice rather than
  the original's, because the original saved whatever palette its video mode
  happened to be using and the rewrite has no equivalent to copy.
- Alt-X now quits the game from anywhere in a campaign, not just from the title
  menu. In the original the chord clears the main loop's running flag, which
  makes the game save its settings, save its resume snapshot, and then hand
  itself back to the operating system — it is a real exit, and it works on every
  screen. Escape keeps doing something different, exactly as in the original: it
  steps back out to the title menu with your game still loaded. So the two keys
  now differ in the one way they are supposed to — one leaves the game, the
  other leaves the map.
- Alt-M now mutes and unmutes the music, and the game remembers which way you
  left it — including on a machine with no working sound device. The setting is
  kept in a small settings file beside your saves and is read once when the game
  starts and written once when it quits, like the original, which stores it in
  `ascend.cfg` and never writes it when you press the key. A session that ended
  quiet starts quiet. Muting stops the tune that is playing; unmuting lets the
  music pick a new tune on its next turn rather than restarting the old one.

## 2026-12-28
- The race-filter buttons now show each species in the colour that species was
  actually dealt this game, instead of always showing the same colour in the
  same slot. The original picks a different colour per race when the game is
  set up and paints each button from that race's colour; the buttons are now
  the same set of colours in a per-game order, and a button beyond the number
  of races in play stays grey.
- Clicking a race-filter button now hides that race on the map without greying
  the button: the species keeps its colour and only its thin pale outline goes,
  exactly as in the original. Clicking it again brings the outline back. A
  button for a hidden race still brightens when you move the mouse over it, and
  a button for a race that isn't in the game stays grey.
- Each race-filter button's thin pale outline now sits one pixel outside the
  button, where the original draws it. It used to be drawn one pixel down and
  to the right, which dragged 33 pale pixels of outline across the face of the
  species portrait inside the button.
- The "Exit <ESC>" corner popup no longer swallows the right-hand race-filter
  button. It used to appear whenever the mouse came within 24 pixels of a
  screen corner — a guess, labelled as one — and that 24x24 corner zone
  overlaps the lower-right of the rightmost race-filter button on the
  strategic map: clicking there exited the screen instead of filtering, and
  while shown the popup's 78x47 art lay across the three right-hand buttons.
  The original triggers only when the pointer is ON the corner pixel itself
  (measured: its corner flag is set at exactly four screen pixels and reads
  "not in a corner" one pixel in from any edge), and the popup now behaves the
  same way.
- The race-filter buttons along the bottom of the strategic map now brighten
  under the mouse, in their own race colour, like the original: hovering a
  species whose colour is shown lights that one button to its brighter shade and
  it dims again when the pointer leaves. A species you have filtered out stays
  grey — hovering it does nothing, which is what the original does too
  (measured, not assumed).
- The right-hand rail buttons (Planets, Ships, Research, Special Ability,
  Species) now light up teal under the mouse, exactly like the original: the
  whole button fill turns teal while hovered and returns to navy when the
  pointer leaves. The Intelligence button lights up the same way on the
  Species screen, where it lives (measured on the original this time, not
  assumed).
- Strategic-map buttons now light up under the mouse too: the map control row
  (rotate, zoom, centre, and the four layer toggles) turns teal when hovered,
  or purple when a layer that is ON is hovered, exactly like the original.
- System-view buttons now light up under the mouse, like the original. Hovering
  My^Items, Other^Items, Pass, Repeat, Auto, the rotate/zoom buttons or a
  grid/elevation toggle turns that one button's navy well teal (a toggle that
  is already on turns purple instead), and it goes back to navy the moment the
  pointer leaves. Not a pressed-state effect: the original lights whichever
  button the pointer is resting on, and keeps it lit long after the click —
  both pane buttons stay dark while the pointer is elsewhere, whatever list is
  showing.

## 2026-12-27
- The system view's Other^Items button works. In another empire's (or an
  uncolonised) system the pane now opens on that system's FOREIGN items list —
  other empires' ships plus every world you don't own, uncolonised worlds
  included — and the button switches between it and your own My^Items list.
  Foreign rows paint differently, as the original does: ship art without team
  colours and no experience pips, uncolonised worlds named in white with no
  race flag. Clicking a foreign row selects and inspects it; you still cannot
  order another empire's ship anywhere.
- The system view's Repeat button works. After you give a ship a move order,
  pressing Repeat sends it on its way again — the button replays the last
  order you committed for that ship rather than asking for a new target
  (the original's "Repeat Move: if you have just ordered a ship to move to a
  location, pressing this button will cause it to continue its movement").
  Like the original, arming a weapon target wipes that memory (the original
  clears it even when you merely hover a target with a weapon selected), so
  Repeat after targeting does nothing until the next order; it also does
  nothing if the ship has left the system you're looking at, and it never
  re-fires a weapon.
- Targeting now looks like the original: with a weapon or special row armed
  in the system view, the cursor becomes the light-blue reticle ring and
  gains the red cross while it hovers a targetable object, and a leader line
  is drawn from your ship to whatever is under the cursor — WHITE when the
  shot would be accepted (in range, valid target), DARK when it would be
  refused. Hovering never fires anything; the line is the same accept/refuse
  answer the click gives, drawn before you click.
- Firing a Lane Blocker at a star lane now CLOSES it: ships can no longer
  march through that lane, and the lane stays closed until someone fires a
  Level 2+ weapon down the same lane, which sweeps the block clear (the
  original's block-and-sweep pair). Firing a Level 1 weapon or a non-blocker
  special changes nothing. A Lane Endoscope shot instead reveals the far end
  of the lane it was fired along.
- A lane weapon's range is now measured as a MAXIMUM, not a minimum: the jump
  gate accepted targets beyond its range and refused ones within it, so a
  short-hop magnetron jump was refused while an unreachable one was allowed.
  (Sim-side only for now — no in-game button fires a lane gizmo yet, so you
  will not see this change on screen until the ability button lands.)
- With a weapon row armed in the system view, you can now click a PLANET or
  a LANE to order an attack on it, not just an enemy ship. Each weapon
  strikes what its target flags allow (orbital/surface weapons hit planets,
  lane-capable weapons hit lane mouths), within its range measured from the
  ship to the target — a lane weapon aims at the mouth of the lane nearest
  the far end, as in the original. A refused shot keeps the crosshair armed,
  and an accepted shot cancels the ship's pending move order, same as the
  ship-target rule.

## 2026-12-26
- A debug launch flag `--dbg-attack-demo` now stages a two-ship combat scene
  (your ship with a fitted Mass Barrage Gun, plus an enemy ship in the same
  star) so the new ship-attack flow can be exercised without playing to an
  encounter. Witness instrumentation only — no game rules change; ordinary
  games are untouched.
- In the system view, click one of your ships, click a WEAPON row in its
  SYSTEMS pane, then click an enemy ship: the attack is ordered. The weapon
  must be in range and both ships must be in the same star system; a refused
  shot keeps the crosshair armed so you can click another target without
  re-picking the weapon. Firing never moves your ship — but an accepted
  shot cancels whatever move order it was carrying, exactly as the original
  does. Clicking an enemy with no weapon row selected still issues the old
  move-to-target order.
- Select a ship in the system view, then left-click empty space: a line
  appears at the cursor and dragging the mouse up/down raises or lowers it —
  the second click issues a 3-D move order to that point, and the ship
  marches there over the following turns. Right-click cancels the pending
  line; right-click over a ship or planet deselects it (the original's
  two-context right button). Clicking a lane still orders a hop, and a lane
  order overtakes a pending point order, as in the original.
- Clicking your ship in the system view now opens its SYSTEMS pane: the
  right-hand list switches to the ship's fitted gizmos, and the W / S / I / Z
  rail buttons filter it to Weapons / Shields / Additional (passive) /
  Special components — the same four tabs the original uses, with the same
  partition of all 76 gizmos. Clicking a weapon row selects it (solid bar);
  shields toggle, passive rows are inert, exactly as the original's row
  handler decides from each gizmo's flags. Clicking My^Items returns to the
  object list.
- Ships in a loaded game can be selected in the system view again. Saving
  lost each planet's position in the system display, so after loading every
  planet sat on top of the sun — and a click there always hit the planet,
  never your ship. Loaded games now regenerate the positions exactly as the
  original does, and a click where a ship overlaps a planet now picks the
  nearer one in depth, like the original's draw order. (Found from the
  playtest-12 save: on load, every planet's field position came back as 0,0.)
- Clicking a star lane in the system view now sends your selected ship along
  that lane to the star it leads to. Select the ship (click it in the field
  or its row in the list), then click the lane marker; the ship leaves orbit
  or re-points and marches one jump per turn. (The order follows the same
  rules the map-screen order used.)
- A ship that finishes building in orbit — or finishes a jump and lands — now
  sits on its planet's orbit circle, not on top of the sun. Leaving orbit
  starts it from there, so it departs near the planet it left (playtest-10
  item 5). (Measured from the original's save files: every orbiting ship sits
  at its planet's orbit radius, on the planet plane, at its own angle; the
  port was leaving the position at the default origin.)
- The star in the system view is now drawn from the original's sun art
  library at the field scale — the real dithered sun picture for that star
  class — instead of a flat 25-pixel glow disc. Hovering the sun now hits the
  picture you see. (Record chosen by the star's sun type, the same selector
  the header disc uses; measured 18x19 px on a captured original frame.)

## 2026-12-25
- Escape leaves the planet screen when nothing is open; popups still close one
  at a time. (The previous fix over-applied the original's rule: the original
  defers Escape by one step so an open project list or production popup closes
  first, and only pops the screen when nothing is open — the deferred pop was
  missed because a dispatch-table read was off by one slot.)
- A ship that finishes its final jump now arrives at the mouth of the lane it
  travelled, out beside the destination's lane stub, instead of materialising
  on top of the sun. (The original seeds arriving ships at the lane-end stub
  vector — unit(src-destination) * (25/22*distance + 2000) field units — then
  adds its one-quadrant jitter; measured on 20/20 lane endpoints of a captured
  bank and pinned in the test suite.)
- Text in popups, dialog boxes, the current-project box, and the research
  detail pane is now the original's BIG font — the same complaint as
  playtest-10's "fonts are too small" had one measured cause: the game drew
  the small 8-pixel face where the original draws its 11-pixel face (the
  original's own pixels matched the big face exactly, pixel for pixel, on
  every string measured). Button labels and dialog body lines also moved up
  to the original's measured ink lines, and multi-line popup text now uses
  the original's 13-pixel line pitch (the old 12 came from a scaled-down
  screenshot that couldn't tell 12 from 13).
- Clicking a planet row on the Planets (status) screen now follows the
  original's left/right rule: press the LEFT half of a row (x <= 150, where
  the star's sun art sits) and you get that star's system view; press the
  RIGHT half and you get the planet screen. The split is the original's own
  mouse-x test, and a press with no row under the cursor now does nothing,
  as in the original.
- The ship design screen's right-hand component rail is now the vendor's
  framed navy panel (dark navy interior with a teal frame) instead of the
  flat black backdrop showing through it.

## 2026-12-24
- Leaving the ship design screen after ordering a ship now asks you to name
  it: a "Name Your Ship" text box (up to 20 characters; OK or Enter commits,
  Escape commits like the vendor) appears when you return to the planet
  screen, and the typed name rides the build to completion and is what the
  system view and the completion notice show. Opening the designer from a
  fleet row does not ask (the vendor only asks on the planet route), and
  changing the hull size resets the name to the class name, as in the
  original.


## 2026-12-24
- Escape on the planet screen now closes just what's open: the project list
  first, then the square info popup, and nothing at all when the screen is
  idle — it no longer dumps you back to the system view. This matches the
  original, where Escape on the planet screen never leaves the screen (its
  exits are the star and row clicks).
- Ships in the system view are now selectable, and a selected ship takes a
  move order when you click a destination star. Clicking a ship in the field
  (or its fleet-list row) marks it with the original's white hollow-rect
  selection marker; only one object is selected at a time, and clicking
  empty space deselects. Enemy, orbiting, and already-ordered ships can't be
  selected, matching the original's click predicate.
- Star lanes no longer cut through the sun in the system view. Stars are now
  placed on their shell sphere the way the original does (the original's star
  coordinates lie exactly on the shell sphere; the rewrite placed them on a
  cylinder, which made some lanes run almost straight "up" and drop their
  marker line right through the sun's screen column — the playtest-10
  "sun art superimposed over red link art" complaint). Existing saves keep
  their old star positions; new games are affected.
- Loading a save now puts you in the game. Picking a save on the title
  screen's Load list (or Alt-L in play) restores that game and shows the
  galaxy view at the saved day, instead of dropping back to the title;
  "Return to Current Game" on a fresh start resumes your most recent save
  rather than opening an empty day-0 game. Unreadable or foreign save files
  are refused by name and change nothing.

## 2026-12-23
- Ships in the system view now stand at their recorded positions instead of a
  decorative spiral. Each ship record carries a measured 3-D position (the
  original's ship-record position field, reproduced to the pixel against the
  captured screen: 3 witness ships land within 1 pixel and their depth-sort
  keys match exactly), arriving ships are placed at their destination star
  with the original's arrival scatter (a one-sided jitter snapped to the
  32-unit grid, 0..192 units), and the old golden-angle scatter with its
  1.4x lift rule is gone — the witness ships' lift ratios were never a
  constant, so no lift rule could have matched them.
- Planets in the system view float at the camera's own height, and the code now
  says so in one place only: the old fixed "planets hover 2.5 cells above the
  grid" constant is gone (measured against the original's own painted planet
  rows, it would have dropped every planet 41-49 pixels below where the
  original draws it). No visible change this time — the renderer was already
  doing the right thing; what shipped is the dead constant's removal, three
  tests re-pinned to the measured rows, and the refuted law struck out.
- Planets in the system view now sit where the original put them. Measured from
  332 saved games, the original places a system's planets from a fixed table of
  45 layouts (three sets, one set per game; each set holds one radius ladder
  and one bearing fan per planet count). One set spreads the planets on even
  compass bearings — a 5-planet system at 0/-72/-145/+144/+72 degrees — and the
  other two are irregular. The port used a golden-angle spiral for every
  system, which wound planets around each other at 137.5-degree steps.

## 2026-12-22
- Finishing a ship now tells you: the build-complete popup returns for ships
  with the original's "Construction of ship "Small" is complete on <planet>"
  notice (plus the free-population line), showing the ship's own art and the
  planet, and its Go to Planet button opens the build world — the original
  swaps the building popup for this one; the port had only the swap-out.
- Ships in transit now appear in the system view as sprites above the
  starfield — every owner's ships, each with the dropline its height needs,
  drawn in the same depth order as the planets (like the original).
- A testing switch (--dbg-res-items N) now seeds N Research Campuses on your
  home world at launch, so the research pane's "(N days)" estimate can be
  exercised from a fresh game (witness for the rate law; no effect without
  the switch).

## 2026-12-21
- Setting up your own game data is one command now:
  `scripts/setup_data.sh /path/to/ascendancy` asks for the folder holding your
  `.cob` archives, unpacks them into `./data/` (the folder you launch from),
  checks the file counts, and prints the bare run command; it never writes
  into your source folder, and re-running refreshes in place.
- The game now starts from an unpacked data folder alone: the `.cob` archives
  are optional. Point `--data` (or `./data`) at a folder holding just
  `extracted/` and it boots and plays as before; a folder without
  `extracted/ascend00` is still refused, and the message now names only that
  requirement instead of blaming the archives. Keep the archives and boot
  still runs its container cross-check (the seven `.bin` tables inside
  `ascend02.cob`); leave them out and boot prints
  `archives: SKIPPED 3 of 3 (...)` naming each one, plus
  `launch: ... archives none (optional, cross-check skipped)`, and carries on.
- The research screen now shows a tech's time-to-research whenever you hover
  its circle, not just for the project you queued, and a stalled project
  reads "(No Progress)" instead of "(0 days)". The original draws the days
  line on any un-researched row (its own gate is the row's owned bit), counts
  days as ceil((cost - progress) / rate) clamped to at least 1, and derives
  the rate live from your empire's research output — trunc((sum of your
  planets' research output + 1) ^ 0.85) — so the number appears the moment
  you hover, before the first turn ticks. The same rate law now feeds the
  planet indicator's research popup.
- The in-game music now changes tunes, like the original: each song plays
  once to its end and the next one is picked from the five campaign themes
  (the original picks by (game clock + mouse X) mod 5 and never repeats the
  same song twice in a row). The title screen still loops theme00; the first
  song restarts once when you enter the campaign, then cycles at each song's
  end.
- Saving from the title screen now works while a game is in progress: press
  ESC in a game to return to the title, choose Save, pick a slot, and your
  campaign is written to that slot and the game resumes where you left it.
  With no game in progress the Save screen still lists your existing saves
  but refuses a pick with an on-screen reason instead of silently doing
  nothing. The save and load screens now also wear the original's chrome: a
  red mode band for Save, green for Load, navy body, and the same textured
  margins as the map.
- The ship design screen's empty panels are now black, like the original, and
  the top-left box carries your race's flag emblem. The original paints the
  right-hand column, the hull-cell area below the drydock, and the design-name
  box with solid black before drawing anything else on them, and stamps the
  player's race flag (the same 15x25 emblem plaque used elsewhere) in the
  top-left corner of the name box at (10,10); the rewrite let the frame
  art's navy show through those panels and never drew the flag there.

## 2026-12-20
- The ship design screen now shows the device you have selected in the box at
  the top middle: its art and its name (for example a Subatomic Scoop icon
  above the words "Subatomic Scoop"). The original paints that box whenever a
  device is picked from the right-hand list — a dark navy panel, the device's
  icon in it, and the device's name along the top — and leaves it empty when
  nothing is selected; the rewrite drew an empty panel. Opening the screen
  selects the first Energy device, exactly as the original does, so the box is
  filled from the moment you arrive (playtest-9 "the currently-selected device
  should be shown (text and art) in the middle top box").
- A freshly ordered ship now starts its design as a Small hull with five
  grid cells, like the original. The original's record creator stamps every
  new ship design class 0 "Small" (cap 5 cells, name "Small"); you then pick
  a bigger hull with the HULL button once the research unlocks it. The
  rewrite had been starting fresh designs at Enormous, which the original
  only ever shows after you cycle to it (playtest-9 "new design defaults to
  Enormous before the research exists").
- The event popup's buttons no longer sit in dark grey-outlined boxes: the
  original draws its notice buttons as invisible wells with a pure-white,
  vertically centred label (measured: the whole button band is one flat
  panel colour, zero outline pixels; the label ink is pure white at band-top
  +8), so the popup now reads like the original instead of a boxed-up form
  (playtest-9 "button wells draw as single-pixel outlines and the text is
  not vertically centred").
- Returning to the game from the title menu no longer replays every event
  popup you already dismissed. Pending notices now travel with the saved
  game's own lifetime (the original clears its notice queue on a save, and
  keeps undelivered ones queued while you sit in the title menu), so re-enter
  a campaign picks up where the popups left off (playtest-9 "returning from
  title replays ALL past popups").
- The planet screen's Current Project box now shows your race's ship hull
  (at half size) when the queued project is a Ship, instead of the Orbital
  Missile Base icon (playtest-9 "the project box shows the wrong art"). The
  hull class follows the design you picked for the queued ship.
- The build-in-progress marker on a planet in the system view is now the
  original's small dark-green disc sized to the planet's art, instead of a
  big pure-white ball covering it (playtest-9 "strange white circles over
  everything"). The marker only appears while that star actually has a build
  queued, as before.
- Planets in the system view now overlap in the original's depth order:
  bodies farther from the camera are drawn first, so a near planet covers a
  far one (and the sun paints at its own depth among them), matching the
  original's far-to-near painter's order.

## 2026-12-19
- Building with optimisation on (`-DCMAKE_BUILD_TYPE=Release`) is now
  warning-free: the save reader's guard lines were reformatted so each
  `return false` sits on its own line (same behaviour, clearer code), and a
  test's colour buffers start zeroed instead of uninitialised.
- The game now launches with no command-line options: a bare
  `./build/ascendancy` opens the title screen, finds the game data under
  `./data/` next to the folder you launched from (then `data/` next to the
  executable, then `$ASCENDANCY_DATA`, then the build tree — and names every
  path it searched if none has the data), and your saves go to `./savegames/`
  there, created the first time you save. Alt-S in play now offers ten slot
  rows even in a fresh saves folder, and clicking one writes it. Every old
  flag (`--data`, `--saves`, `--headless`, `--campaign`, ...) still overrides.
- Saving a game works: while playing, Alt-S opens the save screen and
  clicking a slot writes your campaign to it and drops you back on the map
  (the old seam just printed a refusal). Saves are the port's own format, one
  file per slot in the saves dir (--saves DIR, or <data>/saves when it
  exists); a failed write tells you why and keeps the screen open. The title
  screen's Save button still refuses — it has no live campaign to save.
- A clone without the game data is clean to build and test again: the test
  suite now SKIPS the one colony-command test that used to abort the whole run
  when the vendor tables aren't present (it skipped its siblings but not
  itself), and the build is warning-free from scratch — a write-only popup
  variable that an incremental build never recompiled has been removed.
  Found by the pre-push export build, which is the only warning-clean oracle.

## 2026-12-18
- The galaxy map's zoom dial now works like the original: each pump tick moves
  the field of view by one degree (times the pump speed) between 20 and 60
  degrees, and the view magnification is derived from that angle, instead of
  multiplying the magnification by 1.25 per tick with made-up limits. The
  resting map is a shade larger (the original's 35-degree field at its
  229-pixel half-width), and when the zoom runs off the end of its range the
  dial stops itself instead of grinding against an invisible clamp.
- The minus/equals pump-speed keys now work on the galaxy map and the system
  view too, and they set ONE shared speed: pressing '-' in the research tree
  also slows the map and system-view rotation, exactly as in the original,
  where all three screens arm the same game-wide speed variable (bounds 0.1
  to 10.0, x0.8 per '-' and x1.25 per '=' press).
- The research tree now answers the keyboard like the original: Home/Kp7 and
  PgUp/Kp9 jump the view to the top of the research tree, End/Kp1 and
  PgDn/Kp3 to the bottom, and the minus/equals keys slow down or speed up
  the scroll and rotate dials (the original's pump-speed control; its two
  keys are '-' and '=', not Z/X as an earlier note guessed).
- Hovering and clicking the fleet list now register from the very top of each
  row: the top 5 pixels of every row used to be dead (the hit area started at
  the text line instead of the row band). The original's row band starts 5 px
  above the name text, confirmed from its row-band walk and the original's
  own screenshot.
- Holding a fleet-list scroll arrow now scrolls repeatedly and speeds up the
  longer you hold (the original's 30→19→11→6→3→1-tick ramp), stopping when
  you let go or drag off the list; the whole scrollbar strip responds to
  clicks on either half, not just the arrow glyphs.
- Clicking a ship in the fleet list now opens the view where that ship
  actually is: a ship in orbit opens its planet, a ship in its home system
  opens the system view, and a ship out in transit backs the screen out one
  level instead of doing nothing.
- Right-clicking a selected ship in the fleet list now opens that ship's
  design screen, and right-clicking the list's scroll arrows scrolls it —
  matching the original, where the right button is its own message that the
  ship list answers differently from the left. Right-click outside the list
  still clears the selection.
- The fleet list now highlights the row under the mouse, like the original
  (it followed the last click before), right-clicking a row opens the design
  screen of the row under the cursor, and clicking a row in a scrolled list
  opens the ship you actually clicked instead of the one at the same screen
  position in the unscrolled list.

## 2026-12-17
- The research screen's up/down scroll and the rotate arrows now move
  about 1.6x faster, at the original's measured pace (~29 steps/s instead
  of ~20): the pump was being polled once per drawn frame, so its timer
  quietly rounded up to the frame grid. Same fix speeds the galaxy-map
  and system-view drag dials.
- Continuous advance (the second Next-Turn button) now runs about eight times
  faster: it advances roughly 31 days per second, matching the original's
  measured pace (~29-35 turns/s on this hardware), instead of the old 4/s
  pace that made long turns crawl. The halt-on-event behaviour is unchanged.
- The ship design screen now works while a ship is still building: you can
  click grid cells to fit modules onto the hull under construction, right-
  click to remove them, and the fitted modules travel with the ship when it
  finishes. Before this the grid was dead until the ship existed.
- A ship under construction now costs its design (hull size plus the Industry
  of everything you fitted), like the original; it used to cost a flat 20 no
  matter what you put on it, so an Enormous cruiser finished in a couple of
  turns. A Small hull with nothing fitted costs 70.
- The design screen's cost readout and stat bars now show the mid-build
  design too, instead of going blank while the ship is on the ways.
- The ship design screen's category tabs now light up teal under the mouse
  and draw the original's icon art, fixing the tabs showing the wrong icon
  (Weapons showed a diamond, Special showed Energy's icon).
- Ordering a Ship by clicking the tile opens the ship design screen, the way
  ordering it from the project list already did.
- The ship design screen now shows your hull in the drydock: the top-centre
  viewport paints the original's pre-rendered drydock art for the hull class
  you are designing (and for a ship under construction), instead of an empty
  box.
- The ship design screen now wears the original's full-screen frame and the
  empty hull slots show the original's diamond outlines. Before this the
  screen floated on a plain rectangle and empty cells were black, one of the
  reasons the screen read as "mostly wrong" next to the original.
- Zooming the system view now pushes the world away in depth like the
  original: the sun stays centred at every zoom level, and the field spreads
  or tightens around it instead of every row scaling off a pivot above the
  panel. The planet art no longer vanishes when you zoom far in.
- The system view's zoom is now bounded like the original's, so zooming out
  no longer shrinks the planet field away; zooming back always brings
  everything home.
- Xeno-archaeological ruins now draw their ruin sprite on the planet surface.
  Before this, a ruins tile sat empty until you built the Xeno Dig on it. The
  surface is also painted in tile order like the original, so tall structures
  overlap their neighbours the same way the original does.
- The research screen's right-hand pane now shows art, like the original: the
  selected tech's disc with its status ring over it, and a small picture
  under each "Allows" entry (the ship entry draws your race's small-ship
  hull at half size). The pane also follows the mouse: hovering a tech disk
  shows that tech's art and name without disturbing your current project.

## 2026-12-15
- A structure now shows its greyed-out outline on the tile it is being built
  on, and fills up from the tile floor as it nears completion. Before this a
  queued surface project was invisible: the tile stayed empty until the build
  finished. Items that take no tile (the four ability projects and the Lush
  Growth Bomb) still show no outline, which is what the original does too.
- Clicking a production box on the planet screen now opens the same popup the
  original does: centred on the planet panel instead of drifting to whichever
  box you clicked, and always carrying an "OK" button. While that popup is up
  it swallows your clicks — clicking its empty space, or anywhere outside it,
  closes it without selecting the tile underneath.
- The special-ability screen no longer offers "Use Ability" while the ability
  is still charging. Opening it during the charge now shows the countdown line
  and a single centred "OK" spanning the dialog, the way the original does;
  previously both buttons were drawn and pressing "Use Ability" on a charging
  ability just collapsed the dialog. Opening it once the charge is complete
  still shows "Use Ability" and "Cancel" with no countdown line.
- Event popups now wait their turn. When several things happen on the same
  day you get ONE popup, and the next one does not appear until you are back
  on the galaxy map: clicking "Go to Planet" used to have the research popup
  paint on top of the planet screen, and dismissing the last popup with a
  click left the frame reading a popup that was already gone. A queue of
  pending notices is now capped at 32, the same limit the original enforces
  when it has nowhere to show them.
- Event popups now speak as your own race. The research-complete notice reads
  "Chamachies Science Report: Our researchers have discovered ...", matching
  the original, whose popup fills its first blank with the player's species
  name. Previously every notice said "player Science Report". The same fix
  covers the ruins-discovery, first-ship-ready and laboratory notices; a
  species-less (human) game keeps the old wording, which the original never
  had to render.
- Ships and structures being built in orbit now look like the original: a grey
  silhouette of the whole thing fills the slot, and the real, coloured hull
  rises out of the slot floor from the bottom up as the project's production
  accumulates. Before this, a ship in progress painted as a full-colour
  finished ship, and a queued structure showed no outline at all.
- Orbital sprites now sit centred in their slot. The ship art was previously
  drawn too far left — off by half the scaled hull width, worst for the
  Enormous hull (the "drawn in the wrong place" report).
- A ship you are building now wears the hull you chose, not always Enormous.
  Pressing HULL in the ship design window while the ship is still on the
  building queue sets the hull it is launched with, and the orbital slot
  paints that hull while it is under construction.
- Clicking a square that holds a ship under construction no longer offers
  "Leave Orbit" and "Refit" for a ship that does not exist yet. The popup now
  offers Abandon (which cancels the project) and Cancel, like the original:
  the original only offers the ship buttons once the ship is actually in
  orbit.

## 2026-12-14
- Colonizing a planet is now a command you give, not something that happens to
  you. A colonizer-carrying ship that arrives at an unowned star just goes into
  orbit; click the ship in orbit and choose "Create Colony", then click the
  surface square the colony goes on. The colonizer is spent whether or not the
  colony is allowed, exactly as the original does it.
- Ships in orbit now have their own popup: Create Colony, Leave Orbit, Refit
  (only over your own planet with Orbital Docks) and Invade, each offered only
  when it can actually be used.
- A ship you order out of orbit now holds where it is instead of silently
  claiming the star beneath it and vanishing from the map.
- The "construction complete" popup now shows art and the full message: the
  completed project's icon on the left, your planet's sphere on the right, and
  the second line "[planet] has N free population for additional projects."
  (the original always prints that line, even when N is 0).
- Your ships now move on your orders. Select a ship in the fleet list and
  click a star on the galaxy map: the ship leaves orbit and marches one
  starlane per turn toward the target, showing its destination and remaining
  hops in the fleet list. A ship carrying a Colonizer module settles an
  unclaimed planet when it arrives; without one it just arrives and waits —
  the original's rule that planets are colonized only by a visiting ship
  equipped with a colonizer.
- Popups now wear their frames. The event/notice dialog and the special-ability
  dialog draw the original's cyan panel frame (the help-panel shape blitted at
  the dialog's runtime rect, exactly as the original's shared dialog painter
  does), and the orbital project-selection list draws the original's thin
  two-tone border at its exact panel rect instead of a plain outline. Before,
  all three floated frameless.
- Research no longer hands you planets. Finishing the tech that unlocks
  interstellar travel used to make your empire silently colonise unclaimed
  neighbouring systems on its own two turns later — the original never does
  this: its per-ship auto-order pass explicitly HOLDS the human's ships
  (order byte zeroed unless the autoplay/netplay flag is set, and that flag
  is 0 in all 317 banked saves), so a planet only ever changes owner when one
  of YOUR ships arrives with a colonizer or an invasion succeeds. The
  sim-side auto-launch that granted them is now AI-only, matching the
  original. (Note: the original moves your ships by giving them orders; the
  port's ship-order UI is a separate queued item, so for now human expansion
  waits on that.)

## 2026-12-13
- The ship design screen's readout line ("Chamachies \"Small\" (7 Days)") now
  sits where the original puts it: centred in the top-left status strip at the
  box (7,7)-(304,102), in the big font and the race-green colour, instead of
  small white text pinned to the design panel's top-left corner. The old
  position was a placeholder from an earlier pass whose "needs live RAM"
  premise turned out to rest on reading the wrong memory address.
- The ship design screen's readout now names your race first, exactly like the
  original: "Chamachies \"Small\" (7 Days)" instead of just `"Small" (7 Days)`.
  The race name comes from the original's own 21-race name table (the same
  spellings the original's diplomacy uses), picked by your chosen species.
- The special-ability dialog's buttons now sit where the original puts them:
  two buttons split the bottom band into equal halves (left = Use Ability,
  right = Cancel), and once you press Use while the ability is still charging,
  the surviving OK bar takes the WHOLE band instead of staying parked in one
  half. The old port sized each button to its label width, which moved the
  clickable boundary with the text.
- Event popups (research complete, ship ready, ruin found) now appear and
  button up where the original puts them: the dialog sits at the original's
  on-screen position, its buttons fill the bottom band as equal halves you can
  click where you see them, and a popup with a single OK button gives that
  button the whole band instead of parking it off-centre.

## 2026-12-12
- Large and Enormous ships on the Ships screen no longer spill over the
  window's left frame: each row's ship art is trimmed at the row band's edges,
  exactly as the original cuts it.
- A project you ordered now occupies the cell you picked from the moment you
  order it: the planet view shows the ship hull in its orbit slot while the
  ship is still being built, clicking the cell names the queued project and
  lets you Abandon (cancel) it mid-build, and the finished project lands in
  the cell you chose instead of a machine-picked one. Ordering onto a cell
  that already holds a built facility is now refused, as in the original.
- The orbital ship art and its mid-build hull arm follow the same rule.
- Other races' ships now draw the hull size the original gives them. Every
  ship an AI race builds is a Medium hull, so its orbital and fleet art uses
  the medium hull record; the rewrite was drawing the player's largest hull
  for them. Your own ships are unchanged (they keep the hull you design).
- The Ships screen now draws each row's ship at its own hull size. Every row
  used to paint the same medium-hull picture at the same spot; now a Large or
  Enormous hull draws its own, larger art, positioned the way the original
  positions it (each hull picture carries its own offset from the row's art
  anchor, so bigger hulls grow outward instead of piling up at the same
  corner).

## 2026-12-11
- Abandoning an orbital ship slot now gets rid of the ship in THAT slot. On a
  planet with more than one ship in orbit, Abandon used to erase a different
  ship from your fleet and leave the ship in the abandoned slot sitting there;
  the original keys the release on the slot itself, and so does the rewrite
  now.
- The system view's ground grid is now the original's own grid, drawn the way
  the original draws it. The rewrite used to draw a fitted approximation; it
  now walks the original's world-space lattice — 32-unit cells, a heavier
  line every fifth cell, the lattice sitting half a cell off the view axis —
  and projects it through the original's camera record (the one saved in your
  savegames). The 27 grid rows land on exactly the pixel rows the original's
  screenshot shows.
- The system view's nebula ring is now generated the way the original
  generates it. The rewrite used to invent its own ring of nine nebulae; it
  now runs the original's generator — a jittered 40-degree lattice (each
  nebula at 40 degrees times its index, nudged up to 15 degrees off, height
  under 600) driven by the original's own random-number stream. Every one of
  the 40 nebula rings found in the original's savegames replays exactly from
  a seed through this generator.
- The star field behind the system view now sits at the original's camera
  angle and scale. The original's own camera record (read out of the saved
  games and out of `ascend02.cob`) says the system view looks down at 18.4
  degrees through a 35-degree field of view, and its projection centre is the
  middle of the 458x465 star window; the rewrite was drawing that field at a
  30-degree tilt with a focal length fitted from a screenshot, which spread the
  stars over a narrower, wrongly-tilted band. The background stars and nebulae
  now land where the original puts them: the same field is now ~5 percent
  wider, the horizon sits 1.4 px from where the screenshot's grid says it is,
  and the field is symmetric about the view axis as a real pinhole must be.
- The background nebula pictures now sit as high and as low above the star
  plane as the original's do. Reading the original's own nebula table out of
  40 different saved games (360 nebulae) shows their heights span 0..597, while
  the rewrite was drawing them from a narrower 52..588 band measured from only
  two saved games — so the tallest and flattest nebulae the original can place
  never appeared here. The band now matches the original, and the picture
  positions shift accordingly.
- The lanes that bridge star clusters now connect the way the original
  connects them: each isolated cluster reaches out, in cluster order, from its
  star with the most spare lane capacity to the nearest star of the nearest
  cluster, and this repeats until the whole map is one connected network — so
  the finished map contains extra, redundant lanes that close loops, exactly
  like the original's maps (previously the port added only the minimum set of
  bridge lanes, leaving its maps noticeably sparser than the original).
## 2026-12-10
- Star lanes are now laid out the way the original lays them out: each star
  system reaches out once, to its nearest neighbour that still has room for
  another lane, scanning the map in system order and breaking ties by the
  earlier system (previously the port drew lanes by sorting every possible
  pair by distance, which produced a denser, differently-shaped cluster
  pattern). Reproduces both original maps' lane layout exactly.
- Star lanes now obey the original's per-star lane limits: each star class
  accepts at most its original maximum number of lanes (6 for the bright
  classes, 4 for the middle, 3 for the dim — read from the original's own
  table in memory), the connector lanes that bridge clusters obey the same
  limit, and each star system starts with exactly one lane like the original
  (previously the port capped lanes by an averaged guess and let connectors
  ignore the cap).
- Star lanes are no longer flat grey: each lane is drawn in the original's
  depth-shaded blue ramp, and the inter-cluster connector lanes — the links
  that join one star cluster to the next — are drawn permanently in red,
  exactly like the original's map (hovering one now also reads "Red Link").
- The system view's planet detail list now draws each orbital item's sprite
  next to its name, centred in the row like the original (the item picture
  from planitem.shp was missing; rows were text-only).
- The ship design screen's hull grid now draws real art: each filled slot
  shows its module's sprite (gizmos.shp, centred on the slot like the
  original's paint routine), hovering a slot with a module selected shows
  that module as a full-colour ghost over the slot (the original has no
  translucency — it's the same sprite), hovering with nothing selected shows
  the 8SHIPDES hover frame, and empty slots draw nothing instead of the old
  grey dot and "gN" text stand-ins.
- The ship design screen now draws the five stat bars (weapons, shields,
  drives, sensors, power) under the design name, exactly like the original:
  one row of little ship-part pips per stat from shipicon.shp, one pip per
  four points of the stat with the edge pip cut off mid-sprite, and an empty
  row when a stat is zero.
- The ship design screen's module list now looks like the original's: each row
  shows the module's own picture (the module's sprite from gizmos.shp, centred
  in the row's icon column) with its name centred under it in white, instead
  of a grey name pushed to the left edge. Clicking a row now marks it the way
  the original does — a solid bar across the whole row — and the mark follows
  your click rather than the auto-picked first row, so a freshly opened design
  screen shows no highlight until you pick one (switching category clears it,
  as in the original).

## 2026-12-09
- A hull's module slots now include the slot AT its capacity, not just the ones
  below it: the capacity number is the last usable slot index, so a hull
  legally carries one more module than a strict count suggests. Measured across
  70,810 ship records in the original's savegames, the strict count fails on
  230 of them (Medium hulls carrying an eleventh module) while the inclusive
  count holds on every one; the original's own placement routine admits the
  extra slot. Ship records now keep that slot's module charge instead of
  zeroing it on rewrite.
- The ship design screen now shows how long the ship will take to build: the
  design name is followed by "(N Days)", counting the turns your build
  planet's industry needs to pay for the hull plus every module bolted on
  (Small 70, Medium 170, Large 240, Enormous 410, plus each module's industry
  cost). A ship whose modules fill the hull past its last usable cell costs
  nothing extra for that extra module, matching the original, and the day count
  disappears when the build planet has no industry to pay with — the name still
  shows, exactly as the original does
- Your ship designs now have names. A new design starts out named after its
  hull size ("Small", "Medium", "Large", "Enormous"), and the design screen
  shows that name in quotes above the hull grid. Changing the hull size renames
  the design to the new size, exactly like the original, while a hull change
  the game refuses (too small to hold your modules) leaves the name alone.
  Module upkeep charge is also no longer silently discarded when ship records
  are rewritten
- The ship design screen now lets you actually build the ship: click a module
  in the list to select it, then click a cell on the hull to bolt it on, and
  right-click a placed module to remove it. Only cells inside your hull's
  silhouette take modules (Small 5, Medium 10, Large 15, Enormous 25), the
  list shows only modules your research has unlocked, the screen opens on the
  ENERGY tab like the original, and changing hull size keeps your modules —
  compacting them into the new hull, or refusing the change when the smaller
  hull cannot hold them all
- Pressing HULL on the ship design screen now changes the ship's hull size. It
  steps to the next size up — Small, Medium, Large, Enormous, then back to
  Small — skipping any size your research has not unlocked yet (Large needs
  Advanced Exploration, Enormous needs Large Scale Construction), and it stops
  without changing anything when no other size is available to you. Pressing
  it no longer switches the component list to a blank category, which is all
  it did before
- The system view now has galaxies and nebulae behind the star field again. The
  original paints up to nine background pictures from its own art library on a
  wide ring around the map centre, so they swing around when you rotate the
  view and stay put when you jump to another system; the rewrite simply never
  loaded that library. They sit behind the stars and never grow or shrink as
  you zoom, exactly as in the original
- Orbital ship slots and the build list's ship row now draw your own race's
  hull again (reported twice: they were drawing the Orbital Missile Base icon).
  The game picked the ship picture by species number out of a table that is
  indexed by player slot, so any race whose species number is 7 or higher —
  fourteen of the twenty-one — fell through to the missile-base icon; the
  table is now loaded per player slot from the game's own roster, the way the
  original does it
- Clicking a planet in the system view no longer wipes the bottom-right
  buttons: rotate, zoom, grid, elevation, recenter and abandon stay visible
  and keep working while the planet's detail panel is open (in the original
  they never disappear — only the top two button rows swap out for the
  planet's build slots)

## 2026-12-08
- Planets in the system view are now the original's own planet pictures, not
  flat owner-coloured discs: each planet draws the sprite for its terrain and
  size class from the game's planets art file, sized and anchored the way the
  original draws it, with the selection box under the body. The coloured disc
  survives only as the active-build marker and as the fallback when a slot
  has no art — the original skips the blit there too.
- Star lanes now end in the original's round lane marker, and that marker is
  what you click: the system view draws the original's marker sprite at the top
  of each lane line (the blue disc from the game's own lanes file, at the same
  size and spot as the original) instead of leaving a bare line with nothing to
  aim at
- The special-ability dialog now matches the original: pressing Use Ability
  while it's still charging collapses the dialog to a single "OK" bar (no
  accidental fire, no false "Done." panel); reopening shows both buttons again
- Hovering a sun, planet, or star lane in the system view now shows the
  original's popup text ("Sun Icarus", "Planet Crell II / Owned by Human",
  "Star Lane to Vega") at the bottom of the field
- The made-up "[yours]/[other]/[neutral]" label at the bottom of the system
  view is gone, replaced by that hover text

## 2026-12-07
- Research finished by a special ability now pops the Science Report next turn
- Special ability dialog hides the Use button while still charging
- Automating a planet square now queues a build and marks the cell
- Your species ability now fires when you press Use Ability
- Research tree lines now stay attached as circles scroll off screen

## 2026-12-06
- Research now announces ruins discoveries and first-ship readiness
- Picking Ship from a planet's build list now opens the Ship Design screen
- Xeno Dig is now offered only on ruins squares, never in orbit
- Orbital ship slots now draw the race's own ship art, not the build icon
- Planet tiles grey out under the mouse; a picked project ghosts its art
- Abandon on the planet popup now destroys the structure it points at
- System view now draws background stars that rotate with yaw, not zoom
- System view rotate/zoom now move only while the button is held
- System view now draws star-lane droplines in the vendor's colours

## 2026-12-05
- System view: the sun now stands on the grid with a stalk under it
- Clicking a system row now opens the object-detail panel
- System screen now draws the panel framing its right-side buttons
- System screen: clicking an object-list row selects it, boxing the body
- Newly built ships now stay in orbit and are hidden from the system list
- Confirms the AI orbital-arms thresholds against 2969 vendor saves
- fix three compile warnings reported by the user from the pushed build

## 2026-12-01
- tRESEARCH-EVENT: D38-5 shipped — vendor NEVER auto-picks research for the human (0x764ae==0 SELF-MANAGED measured in 50.sav; picker 0x40018 runs for the player row only at -1, gate 0x3eae5..0x3eb1d) and completion posts event00 '%s Science Report: Our researchers have discovered %s.' ring topic 0 player-row-only (0x46c70/0x46c86, help.txt 2513-2528), target:=0xffff no re-pick (0x46c67). researchPhase mayPick gate + idle zeroing; CampaignEvent.topic; modal 'Go to Research' for topic 0; contAdvanceHalts topic leg; setAutoResearch exposes the opt-in auto mode; human_clicks plays the research disk click. Pins 696/0 (4 new). Gate green.

## 2026-11-29
- tPOPUPLAYOUT-1: D37 ITEM 4 LAW DERIVED + PORTED, EVIDENCE GATES LEFT OPEN. LAW (cited, ui-runtime.md + _wip_tPOPUPLAYOUT.md): popup text engine FUN_0002fb38 — DSL transform ('_'->space '@'->newline), word-wrap at LAST space (0x2fbd4..0x2fc35, never mid-word), pitch faceH+2 (0x2fc42 add eax,2)=12 logical, centre-in-box at REAL ink width (flags bit0/1), EVENTWIN text box window+0xf (painter 0x2b3bc); refcap pixel witness scripts/tPOPUPLAYOUT_census.py offsets +0.0 PASS. PORT: layout.{h,cpp} popupDslTransform/popupWrap/popupCentreX/kPopupLinePitch; ui.cpp EVENTWIN modal + square/indicator block (title y0+34 body y0+91) + ability dialog + button labels real metrics; mid-name 'Amoroso / I.' wrap RETIRED. PINS test_poplayout_tPOPUPLAYOUT H1-H4; SUITE 671/0. HONEST NEGATIVE: mutation sweep budget-killed mid-run NO VERDICT (residue verified clean), OURS census witness written unrun (tools/xsend path to verify) -> OQ-POPTEXT STAYS OPEN, tPOPUPLAYOUT-2 assigned both gates. TRAPS: sweep wrapper dies on foreground tool-timeout (3rd witness); pkill -f self-match kills own shell (bracket a char); cd-in-function breaks sweep anchors.
- tHALT-1 pre-sweep checkpoint: halt law ported (ring-count gate, toggle, no-nextturn-cancel, disarm-on-popup), 667/0, both witnesses PASS
- tHUMANBUILD-1: D37 ITEM 1 CLOSED — NO AUTO-BUILD FOR THE HUMAN PLAYER. kBuildOrder stand-in DELETED (its 'if (!aiPick)' branch picked Factory/Lab/Agriplot/Shipyard for the HUMAN player with no click — double violation of our own S-T341/S-T342 +0x5a selector law AND the user law 'it shouldn't auto-build for the human player'); pick site -> 'if (!aiPick) continue;' (vendor shape: FUN_0003ea54 never enters the selector on human planets; pre-selector growth/notice legs keep running for tEVENTS); human queue arms ONLY via orderProject 0x38840 cmd0. AUDIT: campaign.cpp:1145/:1822 were comments only, rewritten/reworded — no human pick path anywhere else. PINS test_humanbuild_thb1.cpp H1-H4 (200t no-click: pending -1 every turn + items 1->1; AI control 200/200 armed + gains; manual arms + 0x388e2 rejects concurrent; completion stands, 200t no re-arm); MUTATION 6/6 CAUGHT restore md5-ok. FIXTURES: t274 pins the cited empty-queue law; tLISTLABEL P6 auto-queue pin RETIRED per its own instruction; 4 economy loops play the user's clicks via new tests/human_clicks.h (test-side policy, not engine law). PLAYTHROUGH re-recorded HONESTLY: passive bot — 2024 Extinct t604->t405, 23 t497->t1224, 13 t536->t654, all FINITE, gate 3l green. TRAPS: mutation sweep leaves the mutant BINARY in build/ (rebuild before re-record); orphan Xvfb :77 makes record_playthrough.sh die rc=1 silently (pkill first). SUITE 669/0 GATE 0 LEDGER OK open=[016,019] honest negative. NEXT tHALT-1 (D37 item 2, tEVENTS dependency now landed)
- tEVENTS-1 checkpoint: stashed partial adopted, E3 re-pinned to observable law (probe: COST-1 party always completes same tick, FLAGS-0x20 leg unreachable in both engines), E6 edge-not-level + E7 star-operand pins added, suite 666/0 — mutation sweep next

## 2026-11-28
- tLISTLABEL-1: BUILD-LIST LABEL LAW CLOSED AT MEASUREMENT — vendor renders NO reason suffix for ANY gate (fill 0x3b6f3 writes item index + zero u32, no string path; pixel witness scratchpad/original-planet-screen-build-list.png bare names uniform colour), all four gates are MEMBERSHIP-or-SILENCE incl. QUEUE-BUSY rows unchanged (0x388e2 is in order-cmd fn 0x38840 not checker 0x3830c, reject SILENT); ROOT CAUSE of D36 = paint site labelled rows from projectOrderable whose only reachable failure for a listed row is the queue leg -> '(no free population)' was a 100% misattribution (pin witness pop=30 freePop=30 rows=5 orderable=0); STALE-INDICATOR half measured TRUTHFUL (status key == queue star, completion clears, cost 30/30 turns) so only the label lied; AMPLIFIER MEASURED: port auto-queues PLAYER planets (campaign.cpp:1396 !aiPick kBuildOrder, no vendor counterpart per S-T341/T342) busy 41/60 turns -> mislabel fired most turns, auto-queue KEEP-vs-FAITHFUL ask raised in DECISIONS D36; shipped planetview.h projectRowLabel() + ui.cpp suffix/dim DELETED, click legs already correct; suite 653->659/0, MUTATION 5/5 CAUGHT restore md5-ok, GATE_EXIT=0, LEDGER AUDIT OK + INDEX OK, open=[016,019] unchanged (D36 row not OQ, honest negative); _wip_tBUILDLOCK.md D36 annotation falsifies starvation story for the user case; TRAPS: pre-flight a mutation snapshot (killed sweep poisons it) and never grep '^    FAIL ' (name printed without newline -> M2 false-SURVIVED); PUSH-READY for the user's GitHub re-test; NEXT tEVENTS-1
- tFIRSTCONTACT-VERIFY: mutations M1-M6 ALL CAUGHT + live witness ASYMMETRIC — event04 verbatim exactly-once over 12 seeds (seed2 t534 Menthol, seed4 t535 Millitrin); leg B (event08/09) MEASURED-UNREACHABLE because the AI NEVER LAUNCHES (0 launches 1600t x 4 seeds, FC_DEBUG census removed before ship; AI selector never queues a Shipyard, every AI at 1 star) -> queued tAI-LAUNCH; star-latch SUPPRESS never fires live either (pinned only). Two doc defects fixed: event09 cite 2746->2726 (2744 is event10) and the FALSE 'PLAYTHROUGH regenerated' claim replaced with the real witness + the file actually regenerated (seed 23 Control t1582->t1639, finite; run-B budget 1600->2000 per T202B precedent; gate seed 2024 unchanged Extinct t1436). Law diplomacy.md S22; _wip S10-S13; Hanshak = user-vs-vendor ASK in DECISIONS D34 disposition. Suite 650/0/0 (code delta = comments only), GATE_EXIT=0, LEDGER AUDIT OK + INDEX OK, open=[016,019] unchanged (D34 row, not OQ).
- tFIRSTCONTACT partial (session KILLED at wall budget, iteration 480): contactPhase + verbatim event04/event08 strings + pair latch + 4 pins COMMITTED GREEN (650/650, 0 warnings) but mutation sweep + live witness UNRUN - verification owed, row re-queued; S7 SA_KnowRaces pre-contact MEASURED NEGATIVE (three sweeps) -> Hanshak-from-turn-1 is a user-vs-vendor ruling question, not a code gap

## 2026-11-27
- fix(build): drop unused 'out' binding at campaign.cpp:2204 (resolveEngagement runs for side effects; capture verdict is the D33 module/shield law) - user-reported warning; clean build, 635/635
- tPF5-A checkpoint: indicator-popup frame law fn + help.shp blit + 4 pins (pre-mutation)

## 2026-11-26
- tPF6-SHIP CHECKPOINT (mid-mutation-cycle: DO NOT git-checkout touched files) — 0x402d8 body+table ID RECOVERED (1+SOLE_STARS-SHIPS+HOME_BIT; row+7 = t246 home-star ptr; 0x40ec0 = race ship census; 0x39a9c = ACTIVE-yard AND census>0 AND pop-PASS-only), SHIPPED: vendorShipLegAllowed gates item 23 in projectOptionsFor + ui popup lambda; pins ship_leg_tpf6ship + wiring widened; order path 0x38840 gate-free (projectOrderable unchanged). Suite 602/0/0
- tPF-6a CHECKPOINT (mid-mutation-cycle: DO NOT git-checkout touched files)

## 2026-11-25
- tPF-5 checkpoint: strip ANCHOR law closed at bytes + fix + 5 pins (569/0/0)

## 2026-11-22
- tNGS cycle 3c (adopted adoption of killed session): C3 CONTROL FIRED on production (RFB click x2, orange 0.679->0.006) => dbg build input-deaf class CLOSED (R-tNGS3c); W1 CLOSED BY MEASUREMENT — newgame field does NOT auto-spin (run c3-20261122-215511, 6 frames/60 s, centroid median 0.0 px, control 0); P4 PORT LANDED (S15 shell law FUN_00022878 + camera/focal 769.1 + class ladder + no idle spin; shellRadiiFor public; menulaw.h previewDraws/previewStar; 5 pins, mutation-verified, suite 494/494); P5 re-packaged NG-usergrade.png 18/18 PASS t441 rc=0; radial-census pin retired honest-negative (R-tNGS3c-B); gate 0, ledger OK, open=[016,019]

## 2026-11-21
- tNG-B cycle 3: B4 begin-press -> settings-apply seam CLOSED (state-identity law cited: arms write play state base 0x12e10 at click time; Begin applies ONLY atmosphere byte[0x13bc4] 0x52b3c/0x52b44 + world layer; race-count identity owners=species word verbatim; honest negative: no deferred density/species apply exists) + CampaignConfig.govByte plumbed to dip charge + Begin rebuild w/ LIVE terms + pins x2 + witness GREEN (apply(75,6,2)==live) + mutation 4/4 CAUGHT named; t441 18/18, run_tests 488/488, ctest 0, gate green; NEXT -> tNG-U user-grade package + park
- tNG-B cycle 2: B2 species wheel -> player-count behavior seam CLOSED (cited 0x52e58 arm + FUN_00022ce4 race-assignment law: positions PRESERVED, wrap 8->3; vendor default 5/k7 defect found+fixed; chip-count hypothesis REFUTED literal-7 loop; pins x1 + log/pixel witness GREEN + mutation 4/4 CAUGHT; t441 18/18, ctest 0 failed, gate green; NEXT -> tNG-B cycle 3 B4 begin-press seam)
- tNG-B cycle 1: B1 density-wheel REBUILD CLOSED (cited 0x52db9..0x52e57 straddle+regen law in code, wheelGal per-click rebuild, cosmosHash pure gen-key, Begin starfield follows wheel) + B3 anchors verified best-shift-at-origin; pins x6, LOG witness GREEN (regen/cosmos-n/h15 six-distinct), MUTATION 8/8 CAUGHT named, t441 18/18, ctest 0 failed, gate green; NEXT -> tNG-B cycle 2 B2 species arm

## 2026-11-19
- t427b checkpoint: witness PASS + capsule retired + selector laws pinned (pre-mutation)
- t426 cycle 2: CHROME-BAND GRADIENT LAW — option (a) confirmed by chi-square. Top band rows 0..6 = per-row census (disjoint bright->mid->dark->near-black families, cross-screen identity 92-99.8% -> same screen-fixed field, census tables not a ramp); chain runs ALONG-band (copy-left 25%, no repeat-up; edge-normal 5/25 blows rows 2-4 chi2 147/182/168 vs 17/14/12). Right field-edge strip x466..472 per-column (idx58/173/59 ridge 133.6/133.7 absent from kRight -> flat law refuted there; no mirror symmetry). Bottom band stays flat: scratchpad census 24-100% OFF, refcaps clip at screen 439 -> named seam. PINS test_bandgrad_t426c x3 mutation x4 CAUGHT, suite 437/0/0; witness t426c_grad_witness.sh PASS (row means 109.0..28.8 vs vendor 106.5..28.3). LEDGER closes NOTHING (no OQ owner). GATE_EXIT=0; audits OK.

## 2026-11-18
- t423 CONT cycle 2: PLAYER-COLOUR LAW CLOSED + racering index==colour index — racering.shp = 8 colour-tinted rings (palette run-decode census k0 green..k6 orange,k7 NEUTRAL == t414 chip palette order); DESC ring=k<idx> (measured (0,142,69)==k0), RACELIST rows=k7 (zero-chroma ring edges C2-F6); FUN_000232ec capstone reassign law (slot0=clicked verbatim, AI rand()%7 distinct j<i, guard 1<count; decompiler collision-flag INVERTED — capstone settles); MSG 0 != inert (t401 REFUTED, 0x529d2 handler); port: newgameChipAt+assignRaceColours+click+ring sites, tests 423/0/0, witness t423c_chip_shot.sh green->pink 1105px; scale law (d): NO ~98px square record archive-wide (elimination census) => smrace stretched 2x via cited FUN_0005d5a1, TYPE-10 scale SOURCE unfound (string-pointer route DEAD R-t423c) — honest negative, cycle 3 owns vtable hunt + byte+8 campaign plumbing. GATE_EXIT=0; audits OK 17/3 (closes NOTHING)
- t423 CYCLE 1: NEW GAME LAWS LANDED — wheels k(idx)/k(count+2)/k10-12 (dispatcher 0x528eb, port EQUIVALENT); k12 HOSTILE ORB fixed (truncation IN shipped ascend01.cob blob md5 b2550068.., walkRows partialOk last-record-only, test_shp pin flipped WITH law + content witness); preview = circle r300 x depth 1000+-300 VOLUME (FUN_00022728, LCG) + cos_star sprites SEL=4*K+cls K=0 seam k1..k3 native; spin pump hover zone x379..493 y420..472 (script @0x69b8 SET ds:0x7458e, 43 xrefs zero state-3 writers) x6; rings = racering k0 53x53 @2x both sites; 3cfgnew.tmp = sparse chrome layer NOT screenshot. Defects b,e,f,g FIXED w/ witnesses (t423_hostile_shot.sh red orb; t412 volume starfield); a law-equiv, c no-delta; d 4x-scale + player-colour reassign -> CONT cycle 2. NEXT t423 CONT cycle 2 extracts t423CONT2. 421/0/0; GATE_EXIT=0; audits OK (17/3, closes NOTHING)

## 2026-11-17
- t418b checkpoint: grid law impl + 4 pins (417/0/0) — pre-mutation snapshot

## 2026-11-16
- t409 checkpoint: ability dialog + species menu landed, 384/0, witness PASS, seeds exact (pre-mutation)

## 2026-11-15
- t401 checkpoint: newgame art law + code + witness (pre-mutation)
- t400 checkpoint: rail placement + species flags + hover + texture laws (pre-mutation)

## 2026-11-14
- t384 RENAME 'requires' FIELD (user catch 2026-11-14): PlanetItem::requires -> reqByte, minRequiresDemolishPick param -> reqCol + every use-site (one missed by regex, caught by compiler at campaign.cpp:1285). 'requires' is a C++20 keyword: -Wc++20-compat fired 15x per build and any future -std=c++20 consumer hit a hard error. PROVEN: g++ -std=c++20 -fsyntax-only economy.cpp campaign.cpp audio.cpp RC=0 (was error); full rebuild 0 warnings; suite 270/0; gate ALL PASS
- PORTABILITY FIX (user build athens 2026-11-14, notes/cmake-error.txt): audio.h hand-forward-declared 'struct Mix_Music', but SDL2_mixer 2.8.0 tags it _Mix_Music while 2.8.1 tags it Mix_Music — typedef conflict killed ascend_ui, so build/ascendancy never linked on 2.8.0 boxes (ours is 2.8.1: invisible here). Fix: include <SDL_mixer.h> in audio.h, drop both hand tags. ascendancy builds clean, suite 270/0

## 2026-11-12
- t382 CHECKPOINT: --save OBSERVER boot (raw .SAV ship-block marker law + star-slot table + savestate import), 6 pins, suite 269/0
- t381 CHECKPOINT: handler-1 charge law + resolveInvasion count-limited consumption (FUN_0003a174 0x3a2a2..0x3a38b) + 10 witness pins, suite 263/0
- t380 CHECKPOINT: quantizer rest-on-grid law (walk/placement/scatter stores quantize UNCONDITIONALLY, _wip_t380 S1c/S1d) + 6 pins + census tool r380_grid_census.py, suite 253/0
- t379 CHECKPOINT: count-window seam (liveCount/countWindow/orphanedShips) + finalizer store-set correction (+0x62/+0x63/+0x68 RETAINED per 5-word corpse witness) + 5 pins, suite 247/0 — mutation campaign next
- t378 CHECKPOINT: issueDestination/clearDestination seam + 4 pins, suite 242/0 — mutation campaign next

## 2026-11-10
- t366 checkpoint: write-side writer (serializeRecord/writeShipRecords/rebaseRecord) + 3 pins (226/0) + churn census, BEFORE mutation campaign
