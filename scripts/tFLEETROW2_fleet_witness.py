#!/usr/bin/env python3
"""tFLEETROW-2-WITNESS — drives the PLAYER's own clicks until the fleet window
holds a player-BUILT ship, then screenshots it so
scripts/tFLEETROW2_fleet_census.py can measure the row-art clip on screen.

WHY A DRIVER AT ALL: scripts/t407_fleetlist_witness.sh died with tHUMANBUILD-1
(d533a104) — a passive bot never queues a build, so the fleet census is
permanently empty and the Ships window has never been opened over a ship the
PLAYER built.

THE BUILD ORDER IS FORCED BY THE MEASURED INCOME LAW (F6), not by taste:
the player's home world yields RES 0 (colonyChannel campaign.cpp:93 grants the
+1 kColonyIncomeGrant on the COMPRESSED IND channel ONLY; "the uncompressed RES
channel has NO grant: home worlds have acc 0 and +0x46 == 0 on 157/157 homes")
— MEASURED 89 UI turns: owner 0 bucket 0 every turn while owners 1..6 accrued
15..29 (scripts/tFLEETROW2_res0_probe.sh). So tech 0 (cost 50 RES) can NEVER
complete from a cold start. The ONLY tech-free RES producer in planitem.txt is
LABORATORY (idx 2, IND 0 RES 1 COST 50 REQ 255). Hence:
   Laboratory (no tech, 50 IND) -> RES 1/turn -> tech row 0 (Orbital
   Structures, cost 50) -> Shipyard (idx 22, REQ 0, COST 240 IND) -> tech row 1
   (Interplanetary) -> Ship (idx 23, REQ 1, needs an ACTIVE Shipyard per
   vendorShipLegAllowed 0x39a9c) -> Ships rail.
Budget: IND is the compressed channel floor((acc+1)^0.85) = 1/turn at a cold
home, so ~50 + 50 + 240 + cost(row1) + 20 turns; continuous advance runs ~6
turns/s, so this is MINUTES of pumping, not hours.

COMPLETION DETECTION: tech ownership is read from the app's OWN planlist
membership (projectOptionsFor filters requiresAvailable(planitem[+5]),
planetview.cpp:114), so "22 in the offered list" IS "tech row 0 owned" and "23
in the list" IS "tech row 1 owned AND a Shipyard is active". Build completion
is the unconditional "build complete star %d item %d cell %d owner %d"
(campaign.cpp:1866) filtered to owner 0 (the AI builds item 22 too). NOTE the
two DIFFERENT failure diagnostics proven in F6: NO "dbg-res ... owner 0" line
at all = the study topic is unset (the idle leg continues before the print at
campaign.cpp:2583); owner-0 lines with bucket 0 every turn = no RES producer
built.

MODALS: an EVENTWIN notice logs NOTHING on arrival and is modal, so it is
detected by PIXELS (336x256 rgb(150,130,110) frame at EVENTWIN 60,100-395,355
over an (8,12,20) fill) and dismissed with ESCAPE — never the OK button, which
NAVIGATES for topics carrying a goto arm (event00 research-complete arms the
RESEARCH screen) and NEXTTURNCONT is map-only, so OK would strand the pump.

LATCH: contMode is read FROM THE LOG (presses - cancelled - halts - stops > 0),
never modelled — the app disarms it behind the driver's back on every notice.

Usage: tFLEETROW2_fleet_witness.py [--out DIR] [--species N] [--seed N]
                                   [--max-min N]
Exit 0 = the fleet window opened over a player-built ship and row 0 selected.
"""
import argparse
import os
import os.path as op
import re
import subprocess
import sys
import time

import numpy as np
from PIL import Image

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
XSEND = op.join(ROOT, "tools", "xsend")
WINPOS = op.join(ROOT, "tools", "winpos")

RAIL_STATUS = (553, 145)
RAIL_SHIPS = (553, 184)
RAIL_RESEARCH = (553, 223)
NEXT_TURN_CONT = (594, 67)
PLBUILD = (547, 57)
BUILD_BAR = (227, 353)          # tPLACE1: left quarter of 162..477, y 339..367
PLANLIST_ROW_Y = 158            # kProjectListRect.y0 120 + 2 + pitch/2
PLANLIST_PITCH = 72
PLANLIST_SCROLL_DOWN = (499, 404)
ORBIT_SLOT_0 = (40, 145)        # orbitalSlotHitFor k = ((x-13)/70)*5+(y-119)/70
ORBIT_SLOT_1 = (40, 215)
ORBIT_SLOT_2 = (40, 285)
FLEET_ROW0 = (300, 105)
FLEET_ROW1 = (300, 208)         # kFleetRowsTop 52 + pitch 106 -> row 1 hit y
RESUME = (318, 335)
RES_PAN_DOWN = (578, 465)
STATUS_ROW0 = (300, 100)
MODAL_RGB = (150, 130, 110)
ITEM_LAB, ITEM_YARD, ITEM_SHIP = 2, 22, 23

# tPLACE1_witness.sh tile-centre tables: per planet size class, the BUILDABLE
# cell rectangle (base col B, count C) and the pixel centre of cell (row,col).
_T1_B = [0,0,0,0,4,4,5,0,0,0,0,0,0,0,0,
         0,0,0,4,3,4,5,6,0,0,0,0,0,0,0,
         0,0,0,3,2,3,3,4,5,7,0,0,0,0,0,
         0,1,1,2,2,3,4,5,7,0,0,0,0,0,0,
         1,0,0,0,1,1,2,3,4,5,7,0,0,0,0]
_T1_C = [0,0,0,0,2,3,2,0,0,0,0,0,0,0,0,
         0,0,0,1,3,3,3,1,0,0,0,0,0,0,0,
         0,0,0,1,4,4,5,4,4,1,0,0,0,0,0,
         0,0,2,5,6,6,7,6,6,5,2,0,0,0,0,
         3,6,7,8,8,9,8,8,7,6,3,0,0,0,0]


def tile_centres(size):
    # tPLACE1_witness.sh law VERBATIM (probe5 proved it: the ids=54 BUILD
    # popup appeared at (478,331) = 410+9*34-7*34, 127+9*17+7*17; dropping the
    # -row*34 term makes every click land on one cell).
    out = []
    for row in range(15):
        b = _T1_B[size * 15 + row]
        for col in range(b, b + _T1_C[size * 15 + row]):
            out.append((410 + col * 34 - row * 34, 127 + col * 17 + row * 17))
    return out


lines = []
fails = []
app = None
OUT = "/tmp/tfr2w"
LOG = OUT + "/app.log"
ENV = dict(os.environ)


def say(msg):
    print(f"{time.strftime('%H:%M:%S')} {msg}", flush=True)


def rescan():
    """Re-read app.log. The app OWNS that fd — shell appends get overwritten
    by the app's own write offset (t408 note), so probe state lives in memory
    and is dumped to probe.log at the end."""
    try:
        with open(LOG, errors="replace") as fh:
            got = fh.read().splitlines()
    except FileNotFoundError:
        got = []
    if got != lines:
        lines[:] = got
    return lines


def last(pat):
    m = None
    for l in lines:
        if re.search(pat, l):
            m = l
    return m


def lastm(pat):
    """Like last() but returns the MATCH (last() returns the raw line, so
    calling .group() on its result is a bug — this is the group-safe form)."""
    m = None
    for l in lines:
        mm = re.search(pat, l)
        if mm:
            m = mm
    return m


def count(pat):
    return sum(1 for l in lines if re.search(pat, l))


def click(xy, pause=0.35):
    subprocess.run([XSEND, "Ascendancy", str(xy[0]), str(xy[1])], env=ENV,
                   capture_output=True, timeout=20)
    time.sleep(pause)


def key(name, pause=0.45):
    subprocess.run([XSEND, "Ascendancy", "key", name], env=ENV,
                   capture_output=True, timeout=20)
    time.sleep(pause)


def click3(xy, pause=0.5):
    """Right click (xsend click3 -> button3): the FLEET window's RIGHT-CLICK
    DESELECT (ui.cpp ~2581: clears fleetSel anywhere inside the window, logs
    'ui fleet deselect'). Used before the 2-row baseline shot so the row-0
    selection highlight cannot leak into the row-1 differential."""
    subprocess.run([XSEND, "Ascendancy", "click3", str(xy[0]), str(xy[1])],
                   env=ENV, capture_output=True, timeout=20)
    time.sleep(pause)


def grab(path):
    g = subprocess.run([WINPOS, "Ascendancy"], env=ENV, capture_output=True,
                       text=True, timeout=20).stdout.split()
    if len(g) < 4 or g[2] != "640" or g[3] != "480":
        say(f"winpos FAIL {g}")
        return None
    # env=ENV IS MANDATORY: the driver exports DISPLAY=:97 (and starts Xvfb
    # when needed); a launcher shell with no DISPLAY would otherwise give
    # `import` an empty one — "unable to open X server ''" — and the pixel
    # modal-detector silently goes blind (measured 2026-12-12: the halt modal
    # stayed up, every click after it was inert, and the run died 60 s later
    # as "advertised centre never named row 0").
    r = subprocess.run(["import", "-window", "root", "-crop",
                        f"{g[2]}x{g[3]}+{g[0]}+{g[1]}", "+repage", path],
                       capture_output=True, text=True, timeout=90, env=ENV)
    if not op.exists(path):
        # LOUD (tFLEETROW-2-ROW2): a silent grab failure made notice_up()
        # return False forever, the t50 halt modal stayed up, and every later
        # click was inert — the failure surfaced 60 s later as "advertised
        # centre never named row 0", three layers from its cause.
        say(f"grab FAIL import rc={r.returncode} {r.stderr.strip()[:200]}")
        return None
    return path


def notice_up():
    """Pixel-detect the EVENTWIN modal (it logs nothing on arrival). STRICT:
    both horizontal edges >=90% match AND a dark centre, so a false positive
    cannot click through whatever is actually up."""
    p = grab(op.join(OUT, "_probe.png"))
    if not p:
        return False
    try:
        im = np.asarray(Image.open(p).convert("RGB")).astype(np.int16)
    except Exception:
        return False
    want = np.array(MODAL_RGB)
    xs = list(range(70, 390, 13))

    def edge(y):
        return sum(1 for x in xs if np.abs(im[y, x] - want).max() <= 24)

    need = int(len(xs) * 0.9)
    return edge(100) >= need and edge(355) >= need and im[200, 227].max() <= 40


def clear_modals(budget=12):
    # PIXEL-DRIVEN FIRST (authoritative): a modal is on screen iff the
    # EVENTWIN frame is visible, and grab() now passes env=ENV so the pixel
    # path cannot go blind (the 2026-12-12 failure: import without DISPLAY ->
    # detector blind -> the t50 halt modal stayed up -> every later click was
    # inert, ui.cpp:1131 modal swallows all input). LOG-COUNT FALLBACK only
    # when grab FAILS: undismissed = halts - dismissals (ui.cpp:2624 halt,
    # ui.cpp:1142 dismiss). The log count UNDERCOUNTS on purpose-safe side:
    # a halt logs once per pump-halt but can queue TWO notices (Scientist
    # Report + "Construction complete" — campaign.cpp pushes both for a
    # Laboratory), and notices arriving while the pump is disarmed log NO
    # halt at all — so the fallback can under-press, never over-press into
    # the D2 quit-to-title hazard (Escape on the bare map). ONE press per
    # scan with a 0.3 s pause so the dismissal line lands before the next
    # scan (the app's event loop runs at ~16 ms paint pacing).
    n = 0
    for _ in range(budget):
        p = grab(op.join(OUT, "_probe.png"))
        if p is None:
            rescan()
            if count(r"ui cont advance halt") - count(r"ui notice dismiss") <= 0:
                return n
            key("Escape", pause=0.3)
            n += 1
            continue
        if not notice_up():
            return n
        key("Escape", pause=0.3)     # NEVER the OK button: it navigates
        n += 1
    say(f"modal still up after {budget} dismissals")
    return n


def armed():
    """contMode read from the log, never modelled: the press line arms it and a
    notice halt / cancel / game-over disarms it (ui.cpp:2605-2645)."""
    return (count(r"ui click next-turn-cont")
            - count(r"cont advance cancelled")
            - count(r"ui cont advance halt")
            - count(r"cont advance stop")) > 0


def turns_seen():
    m = lastm(r"ui cont advance t(\d+)")
    return int(m.group(1)) if m else 0


def pump(chunk_sec, done, label=""):
    """Advance turns until done() is truthy or chunk_sec elapses. done() reads
    `lines`; the caller owns what 'done' means (a log line, or a planlist
    re-probe). Returns the truthy value, APP_EXITED, RUN_ENDED, or None.

    MUST BE CALLED FROM THE MAP SCREEN: NEXTTURNCONT (mapchrome.h 557,52-632,82
    -> 594,67) lies INSIDE the planet screen's PLBUILD panel rect
    (planetwin.h kPlanetPanels[4] 463,8-632,106), so pressing it while the
    planet view is up toggles the project list open/closed forever and advances
    ZERO turns (measured: 19 tile walks then open/close forever, 0 "ui cont
    advance" lines). to_map() first, always."""
    to_map()
    t0 = time.time()
    while time.time() - t0 < chunk_sec:
        if app.poll() is not None:
            say(f"app EXITED during pump ({label})")
            return "APP_EXITED"
        clear_modals()
        if not armed():
            click(NEXT_TURN_CONT, pause=0.1)
        time.sleep(0.4)
        rescan()
        r = done()
        if r:
            if armed():
                click(NEXT_TURN_CONT, pause=0.25)   # disarm before handing back
            clear_modals()
            return r
        if last(r"harness-turn-cap|game over|ui quit cause"):
            say(f"run ended during pump ({label})")
            return "RUN_ENDED"
    say(f"pump chunk exhausted ({label}) at turn {turns_seen()}")
    return None


def pump_to(build_turn, label, budget):
    """Pump until the day `build_turn` is reached (a completion line for that
    item is the real signal; the day count is the backstop so a missed log line
    cannot hang the run)."""
    t0 = time.time()
    while time.time() - t0 < budget:
        r = pump(60, lambda: None, label)
        if r in ("APP_EXITED", "RUN_ENDED"):
            return r
        if turns_seen() >= build_turn:
            return "DAYS"
    return None


def go_planet():
    clear_modals()
    click(RAIL_STATUS, pause=0.9)
    click(STATUS_ROW0, pause=1.0)
    rescan()
    return last(r"ui status select") is not None


def screen_now():
    """The app's own screen state, read from its own log line
    'ui screen A -> B (reason)'. Returns the current screen name or None."""
    m = lastm(r"ui screen (\S+) -> (\S+)")
    return m.group(2) if m else None


def to_map(max_esc=4):
    """Escape back to the map, ONE PRESS AT A TIME, watching the app's own
    screen line. NEVER press Escape while already on the map: Escape at the
    bottom screen QUITS THE CAMPAIGN TO THE TITLE
    ('ui quit cause=escape-key-at-bottom' -> 'ui to title', measured 2026-12-12
    when a blind double-Escape ended a 50-turn run)."""
    for _ in range(max_esc):
        rescan()            # screen_now() reads the cached log: refresh FIRST,
                            # otherwise a stale value escapes PAST the map and
                            # the next Escape quits the campaign to the title.
        clear_modals()
        rescan()
        s = screen_now()
        if s is None or s == "map":
            return True
        key("Escape", pause=0.5)
    clear_modals()
    return screen_now() == "map"


def ensure_list_open():
    """Open the project list and PROVE it opened. PLBUILD is a TOGGLE
    (ui.cpp:2286 projectOpen = !projectOpen), and leaving the planet screen
    clears projectOpen SILENTLY (ui.cpp:1175/1714/2538 set it false with no log
    line) — so no counter of the open/close log lines can know the state, and
    clicking blind when a stale open is believed CLOSES it (measured: the
    Shipyard row click then hit nothing and no pick line appeared).
    Self-correcting instead: click, require a NEW 'open' line; if the click
    produced a 'closed' line instead, click once more."""
    for attempt in range(2):
        n_open_before = count(r"ui planet project-list open")
        click(PLBUILD, pause=0.8)
        rescan()
        if count(r"ui planet project-list open") > n_open_before:
            return True
        say(f"PLBUILD click #{attempt + 1} closed the list instead of opening "
            f"it; clicking again")
    return list_open()


def list_open():
    """Best-effort: the last list-state LINE in the log. Only a click logs
    'closed', so this is a hint for callers that want to warn — the AUTHORITATIVE
    open/close state lives in the app (projectOpen, ui.cpp:210) and is cleared
    silently on screen change, which is why ensure_list_open() probes instead
    of trusting this."""
    io = ic = -1
    for i, l in enumerate(lines):
        if "ui planet project-list open" in l:
            io = i
        elif "ui planet project-list closed" in l:
            ic = i
    return io > ic


def planlist_ids():
    """Open PLBUILD (only if closed) and read the app's OWN offered-item list
    (it already applies the tech gate). Leaves the list open for the row
    click."""
    ensure_list_open()
    line = last(r"ui planlist opts n=(\d+) \[([\d,]*)\]")
    if not line:
        return None, 0
    m = re.search(r"n=(\d+) \[([\d,]*)\]", line)
    return [int(v) for v in m.group(2).split(",") if v != ""], int(m.group(1))


def order_surface(item, name):
    """Order a SURFACE item the tPLACE1-verified way (probe5 PASS, 2026-12-12):
    walk tile centres until a tile's popup offers ids=54 (BUILD), RE-CLICK that
    tile, press the Build bar (which OPENS the project list — clicking PLBUILD
    again would toggle it shut), then click the item's PLANLIST row. Returns
    the 'ui planet project ... ordered' line or None."""
    m = re.search(r"ui planet home-cb cell \d+ size (\d+)",
                  last(r"ui planet home-cb") or "")
    size = int(m.group(1)) if m else 0
    hit = None
    for (tx, ty) in tile_centres(size):
        click((tx, ty), pause=0.3)
        rescan()
        ln = last(r"ui planet tile \d+ selected") or ""
        if "ids=54" in ln:
            hit = (tx, ty)
            say(f"BUILD-eligible tile at {hit}: {ln.strip()[-60:]}")
            break
    if not hit:
        say(f"no BUILD-eligible tile found for size {size}")
        return None
    click(hit, pause=0.4)                      # re-open the popup on that tile
    click(BUILD_BAR, pause=0.6)                # opens the project list
    rescan()
    m = lastm(r"ui planlist opts n=(\d+) \[([\d,]*)\]")
    if not m:
        say("Build bar did not open the project list")
        return None
    ids = [int(v) for v in m.group(2).split(",") if v != ""]
    if item not in ids:
        say(f"planlist does not offer {item} ({name}): {ids}")
        return None
    idx = ids.index(item)
    want_first = min(idx, max(0, int(m.group(1)) - 4))   # kProjectVisibleRows=4
    for _ in range(want_first):
        click(PLANLIST_SCROLL_DOWN, pause=0.3)
    y = PLANLIST_ROW_Y + (idx - want_first) * PLANLIST_PITCH
    click((300, y), pause=0.7)
    rescan()
    ln = last(rf"ui planet project .*{re.escape(name)}.*ordered")
    if not ln:
        ln = last(rf"ui planet project .*{re.escape(name)}")
    return ln


def order_orbital(item, name, slot_xy):
    """Order an ORBITAL item: PLANLIST row click arms it, the ring-cell click
    places it (planetview.cpp orbitalSlotHitFor)."""
    # NB: no PLBUILD click here — planlist_ids() opens it if needed, and
    # PLBUILD is a toggle (clicking it twice closes the list, which is what
    # killed the first Shipyard attempt).
    ids, n = planlist_ids()
    if ids is None or item not in ids:
        say(f"planlist does not offer {item} ({name}): {ids}")
        return None
    idx = ids.index(item)
    want_first = min(idx, max(0, n - 4))
    for _ in range(want_first):
        click(PLANLIST_SCROLL_DOWN, pause=0.3)
    y = PLANLIST_ROW_Y + (idx - want_first) * PLANLIST_PITCH
    click((300, y), pause=0.5)
    rescan()
    if not last(rf"ui planet pick {re.escape(name)}"):
        say(f"row click (slot {idx - want_first}, y={y}) gave no pick line")
        return None
    click(slot_xy, pause=0.7)
    rescan()
    return last(rf"ui planet project .*{re.escape(name)}")


def study(row):
    """Set the study topic by clicking the ADVERTISED centre (t408 law: the app
    logs the on-screen centre of the hovered row, so the driver never re-derives
    tree geometry). Pan until the centre names the wanted row."""
    clear_modals()
    click(RAIL_RESEARCH, pause=0.9)
    t0 = time.time()
    while time.time() - t0 < 60:
        rescan()
        m = lastm(r"ui research center (\d+) (\d+) (\d+) (\w+)")
        if m and int(m.group(1)) == row and m.group(4) == "available":
            click((int(m.group(2)), int(m.group(3))), pause=0.6)
            rescan()
            got = last(r"ui research study ")
            if got:
                say("study: " + got.strip())
                return True
            say(f"centre click on row {row} produced no study line")
            return False
        # A notice that lands AFTER the top clear_modals() makes every rail
        # and pan click INERT (the modal swallows all input, ui.cpp:1131) —
        # measured 2026-12-12: the t50 halt queues TWO notices (Scientist
        # Report AND "Construction ... complete", campaign.cpp pushes both)
        # but logs ONE halt line, so any log-count dismissal under-counts;
        # the pixel detector is the authoritative one and must run every
        # poll. A rail click that lands on a modal logs nothing at all, so
        # re-click the rail after clearing.
        if clear_modals():
            click(RAIL_RESEARCH, pause=0.6)
        click(RES_PAN_DOWN, pause=0.45)
    say(f"advertised centre never named row {row}")
    return False


def offers(item):
    """Tech/eligibility gate read from the app's own planlist. Leaves no blind
    Escape behind: to_map() is screen-aware and a stray Escape at the map quits
    the campaign to the title."""
    if not go_planet():
        return None
    ids, n = planlist_ids()
    to_map()
    return None if ids is None else (item in ids)


def main():
    global app, OUT, LOG
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", default=op.join(ROOT, "rewrite/build/ascendancy"))
    ap.add_argument("--out", default="/tmp/tfr2w")
    ap.add_argument("--species", default="19")   # class-3 lib, composed x = -4
    ap.add_argument("--seed", default="5")
    ap.add_argument("--max-min", type=int, default=25)
    ap.add_argument("--rows", type=int, default=1,
                    help="2 = also order a SECOND Ship so the fleet window "
                         "holds two rows (tFLEETROW-2-ROW2: row 1's clip band "
                         "y 153..258 is otherwise never witnessed)")
    a = ap.parse_args()
    OUT, LOG = a.out, op.join(a.out, "app.log")
    os.makedirs(OUT, exist_ok=True)
    if op.exists(LOG):
        os.remove(LOG)
    ENV.update(DISPLAY=os.environ.get("DISPLAY") or ":97",
               SDL_AUDIODRIVER="dummy")
    xvfb = None
    if subprocess.run(["xdpyinfo"], env=ENV, capture_output=True).returncode:
        subprocess.run(["rm", "-f", f"/tmp/.X{ENV['DISPLAY'][1:]}-lock",
                        f"/tmp/.X11-unix/X{ENV['DISPLAY'][1:]}"],
                       capture_output=True)
        xvfb = subprocess.Popen(["Xvfb", ENV["DISPLAY"], "-screen", "0",
                                 "640x480x24"], stdout=subprocess.DEVNULL,
                                stderr=subprocess.DEVNULL)
        time.sleep(1.5)
    app = subprocess.Popen([a.bin, "--ui", "--seed", a.seed, "--species",
                            a.species, "--dbg-res", "--campaign", "40000"],
                           stdout=open(LOG, "w"), stderr=subprocess.STDOUT,
                           env=ENV, cwd=ROOT)
    rc = 2
    t_start = time.time()
    budget = a.max_min * 60

    def owner0_studying():
        return last(r"dbg-res t\d+ owner 0 ") is not None

    def res_flowing():
        m = lastm(r"dbg-res t\d+ owner 0 bucket (\d+)")
        return m is not None and int(m.group(1)) > 0

    try:
        time.sleep(4.0)
        rescan()
        # GUARD (F4c): SDL silently falls back to KMSDRM when DISPLAY is
        # present-but-empty; the app boots, paints nowhere and the title quits,
        # so xsend would talk to a ghost window. Fail loudly instead.
        if not last(r"video driver: x11"):
            say("FATAL: no X11 window (DISPLAY empty?) — "
                + " | ".join(lines[:5])[:180])
            return 2
        click(RESUME, pause=1.2)
        rescan()
        say("after RESUME: " + (last(r"ui screen .*") or "no screen line")[:80])

        # ---- STEP 1: Laboratory. Nothing else can start: the home world's
        # RES channel is 0 by law (F6), and Laboratory is the only tech-free
        # RES producer (planitem idx 2, RES 1, COST 50, REQ 255).
        if not go_planet():
            fails.append("planet view never opened (status rail + row 0)")
            return 2
        ln = order_surface(ITEM_LAB, "Laboratory")
        say("laboratory order: " + (ln.strip()[:130] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("the Laboratory order never landed — nothing else in "
                         "this chain can be reached")
            return 2
        lab_done = pump(budget,
                        lambda: last(r"build complete star \d+ item 2 .*owner 0$"),
                        "laboratory completes")
        if lab_done in (None, "APP_EXITED", "RUN_ENDED"):
            fails.append(f"the Laboratory never completed ({lab_done})")
            return 2
        say("laboratory built: " + lab_done.strip()[:100])

        # ---- STEP 2: the RES channel must now actually flow (F6's falsifier).
        pump(30, lambda: None, "res warmup")
        if not owner0_studying():
            if not study(0):
                fails.append("could not set the study topic to tech row 0")
                return 2
            to_map()
            pump(20, lambda: None, "study settle")
        if not res_flowing():
            fails.append("owner 0's RES bucket is STILL 0 after a completed "
                         "Laboratory — F6's premise is wrong, stop and re-derive")
            return 2
        m = lastm(r"dbg-res t(\d+) owner 0 bucket (\d+) add (\d+) prog ([\d.]+)")
        say("RES is flowing: " + m.group(0))

        # ---- STEP 3: tech row 0 (Orbital Structures) -> Shipyard offered.
        if not offers(ITEM_YARD):
            if not study(0):
                fails.append("could not set the study topic to tech row 0")
                return 2
            to_map()
            got = False
            while time.time() - t_start < budget:
                if pump(60, lambda: None, "tech0 -> shipyard") in (
                        "APP_EXITED", "RUN_ENDED"):
                    return 2
                got = offers(ITEM_YARD)
                say(f"poll: planlist offers Shipyard = {got} "
                    f"(turn ~{turns_seen()})")
                if got:
                    break
            if not got:
                fails.append("the planlist never offered item 22 Shipyard")
                return 2

        # ---- STEP 4: Shipyard onto an orbital cell, then wait it out.
        if not go_planet():
            fails.append("planet view did not open for the Shipyard order")
            return 2
        ln = order_orbital(ITEM_YARD, "Shipyard", ORBIT_SLOT_0)
        say("shipyard order: " + (ln.strip()[:130] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("the Shipyard order never landed")
            return 2
        to_map()
        r = pump(budget, lambda: last(r"build complete star \d+ item 22 .*owner 0$"),
                 "shipyard completes")
        if r in (None, "APP_EXITED", "RUN_ENDED"):
            fails.append(f"the player's Shipyard never completed ({r})")
            return 2
        say("shipyard built: " + r.strip()[:100])

        # ---- STEP 5: tech row 1 (Interplanetary) -> Ship offered.
        if not offers(ITEM_SHIP):
            if not study(1):
                fails.append("could not set the study topic to tech row 1")
                return 2
            to_map()
            got = False
            while time.time() - t_start < budget:
                if pump(60, lambda: None, "tech1 -> ship") in (
                        "APP_EXITED", "RUN_ENDED"):
                    return 2
                got = offers(ITEM_SHIP)
                say(f"poll: planlist offers Ship = {got} (turn ~{turns_seen()})")
                if got:
                    break
            if not got:
                fails.append("the planlist never offered item 23 Ship (needs "
                             "tech row 1 AND an ACTIVE Shipyard)")
                return 2

        # ---- BASELINE SHOT of the Ships window with NO PLAYER SHIP YET. The
        # census is a DIFFERENTIAL (fleet-empty vs fleet-with-row), so every
        # differing pixel is something the row drew; two post-row shots differ
        # only by the selection highlight (measured: 270 px at x 160..481, the
        # NAME column, and zero art pixels — the first run's mistake).
        clear_modals()
        click(RAIL_SHIPS, pause=1.2)
        clear_modals()
        grab(op.join(OUT, "fleet-empty.png"))
        say("shot fleet-empty.png (no ship yet)")
        key("Escape", pause=0.6)

        # ---- STEP 6: the Ship itself.
        if not go_planet():
            fails.append("planet view did not open for the Ship order")
            return 2
        ln = order_orbital(ITEM_SHIP, "Ship", ORBIT_SLOT_1)
        say("ship order: " + (ln.strip()[:130] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("the Ship order never landed")
            return 2
        rescan()
        if last(r"ui ship-design open"):
            key("Escape", pause=0.6)     # the builder pops WITH its level
        to_map()
        r = pump(budget, lambda: last(r"build complete star \d+ item 23 .*owner 0$"),
                 "ship completes")
        if r in (None, "APP_EXITED", "RUN_ENDED"):
            fails.append(f"the player's Ship never completed ({r})")
            return 2
        say("ship built: " + r.strip()[:100])

        # ---- STEP 7: the fleet window over a PLAYER-BUILT ship.
        clear_modals()
        click(RAIL_SHIPS, pause=1.2)
        clear_modals()
        grab(op.join(OUT, "fleet-open.png"))
        say("shot fleet-open.png")
        click(FLEET_ROW0, pause=0.8)
        rescan()
        sel = last(r"ui fleet select row (\d+)")
        grab(op.join(OUT, "fleet-selected.png"))
        if not sel:
            fails.append("no 'ui fleet select row': the fleet list has no row")
            rc = 2
        else:
            say("fleet row selected: " + sel.strip())
            rc = 0

        # ---- STEP 8 (tFLEETROW-2-ROW2): a SECOND player-built ship, so the
        # fleet window holds TWO rows and row 1's clip band (y 153..258) can be
        # MEASURED instead of inferred. fleetRows() is transit-then-orbiter in
        # ARRAY order (fleetlist.cpp:23-31) and both built ships are orbiters
        # (campaign.cpp:1889 orbitStar=s), so ship 2 is row index 1.
        # FEASIBILITY (planetview.cpp:51-80 vendorShipLegAllowed):
        # 1 + soleStars(1) - ships(1) + homeBit(1) = 2 > 0, and Ship upop 1
        # against a pop that grows 1/turn — the row stays orderable.
        if a.rows < 2:
            return rc
        # The Ships window (kFleetWnd 7,7-632,472) COVERS the STATUS rail, and
        # go_planet()'s "ui status select" probe would read a STALE hit from
        # step 1 — close the fleet window via the screen-aware to_map() first.
        if not to_map():
            fails.append("could not leave the Ships screen for the second "
                         "Ship order")
            return rc
        if not go_planet():
            fails.append("planet view did not open for the SECOND Ship order")
            return rc
        ln = order_orbital(ITEM_SHIP, "Ship", ORBIT_SLOT_2)
        say("ship #2 order: " + (ln.strip()[:130] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("the SECOND Ship order never landed (fleetRows row 1 "
                         "cannot be witnessed)")
            return rc
        rescan()
        if last(r"ui ship-design open"):
            key("Escape", pause=0.6)
        to_map()
        ship_done_re = r"build complete star \d+ item 23 .*owner 0"

        def two_ships():
            return count(ship_done_re) >= 2

        r = pump(budget, two_ships, "second ship completes")
        if r in (None, "APP_EXITED", "RUN_ENDED"):
            fails.append("the player's SECOND Ship never completed (%s, "
                         "completed item-23 lines = %d)"
                         % (r, count(ship_done_re)))
            return rc
        say("second ship built (item-23 completion lines >= 2)")

        # ---- STEP 9: the TWO-ROW fleet window. fleet-open.png (1 row) is the
        # BASELINE for the row-1 differential: both shots hold a row, so the
        # empty-list line is in NEITHER and every changed pixel below the
        # header is something ROW 1 drew.
        clear_modals()
        click(RAIL_SHIPS, pause=1.2)
        clear_modals()
        # Deselect first (right-click clears fleetSel anywhere in the window,
        # ui.cpp ~2589): step 7 left row 0 SELECTED, and while the selection
        # ink only recolors the NAME text (x>=159, outside the art column),
        # the baseline is cleaner with no selection state at all.
        if last(r"ui fleet select row"):
            click3((300, 300), pause=0.5)
            rescan()
            say("deselect before the 2-row baseline: "
                + (last(r"ui fleet deselect .*") or "no deselect line"))
        grab(op.join(OUT, "fleet-2row.png"))
        say("shot fleet-2row.png")
        click(FLEET_ROW1, pause=0.8)
        rescan()
        sel1 = last(r"ui fleet select row (\d+)")
        grab(op.join(OUT, "fleet-2row-selected.png"))
        if not sel1:
            fails.append("no 'ui fleet select row' after clicking row 1 — the "
                         "fleet list still holds one row")
        else:
            say("row-1 click selected: " + sel1.strip())
            if "row 1" not in sel1:
                fails.append(f"the row-1 click selected {sel1.strip()!r}, not "
                             f"row 1 — only one row exists")
            else:
                say("ROW 1 EXISTS and is selectable (fleet select row 1)")
    finally:
        subprocess.run(["kill", str(app.pid)], capture_output=True)
        if xvfb:
            subprocess.run(["kill", str(xvfb.pid)], capture_output=True)
        time.sleep(0.5)
        rescan()
        with open(op.join(OUT, "probe.log"), "w") as fh:
            fh.write(f"bin={a.bin} seed={a.seed} species={a.species} rc={rc}\n")
            fh.write("\n".join(lines) + "\n")
        print("--- key lines ---")
        for pat in (r"ui planet project", r"ui research study",
                    r"ui planlist opts", r"ui ship-design",
                    r"build complete star \d+ item (2|22|23) .*owner 0",
                    r"ui fleet select", r"dbg-res t\d+ owner 0 bucket [1-9]"):
            hits = [l for l in lines if re.search(pat, l)]
            for l in hits[:6]:
                print("  " + l[:150])
            if len(hits) > 6:
                print(f"  ... {len(hits)-6} more matching {pat}")
        print(f"turns pumped: ~{turns_seen()}; wall {time.time()-t_start:.0f}s")
        if fails:
            print("FAILURES:")
            for f in fails:
                print("  FAIL " + f)
    return rc


if __name__ == "__main__":
    sys.exit(main())
