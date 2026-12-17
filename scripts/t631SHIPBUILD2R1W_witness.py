#!/usr/bin/env python3
"""t631-SHIPBUILD2-R1W — on-screen witness of the drydock viewport.

Drives the CURRENT build through the vendor's own affordances (no debug
state injection) to the ship-design screen:
  RESUME -> Laboratory (tile popup Build bar) -> pump -> study row 0
  -> Shipyard (orbital slot 0) -> pump -> study row 1 -> Ship row ->
  orbital slot 1 -> openShipDesign opens BY ITSELF (ui.cpp:2325).
Then shoots the design screen (S0 = pending hull class 3, the queue
default campaign.h:135), presses HULL (kShipDesignTabs[1] rect
524,7-593,37 -> centre 558,22) and shoots S1/S2; the class of each shot
comes from the app's own "ui ship-design hull cycle (pending) a -> b"
line, never from a model.

GRADING (docs/re/_wip_t631SHIPBUILD2R1.md F10):
  G1 non-empty: the viewport crop 7,114..321,336 holds >= 2 distinct
     colours beyond the backdrop (the record painted something).
  G2 exact: the expectation model (dkship{species} record == hull class,
     decoded with the port's OWN shp.cpp law re-implemented in Python,
     game.pal 6->8, transparent = skip) matches EVERY written pixel of
     the screenshot crop exactly.
  G3 selector: the three crops are pairwise different (HULL moves the art).
  G4 R3b: bottom band x 5..125 y 430..479 has ZERO neutral-text pixels
     (the t631SHIPBUILD2R3_bandbmp.py measure, run on THIS screenshot).

Run:  ~/tools/revenv/bin/python scripts/t631SHIPBUILD2R1W_witness.py
Exit 0 iff G1..G4 all pass.
"""
import os
import re
import struct
import subprocess
import sys
import time

import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
XSEND = os.path.join(ROOT, "tools", "xsend")
WINPOS = os.path.join(ROOT, "tools", "winpos")

RAIL_STATUS = (553, 145)
RAIL_RESEARCH = (553, 223)
NEXT_TURN_CONT = (594, 67)
PLBUILD = (547, 57)
BUILD_BAR = (227, 353)
PLANLIST_ROW_Y = 158
PLANLIST_PITCH = 72
PLANLIST_SCROLL_DOWN = (499, 404)
ORBIT_SLOT_0 = (40, 145)
ORBIT_SLOT_1 = (40, 215)
HULL_BUTTON = (558, 22)
RESUME = (318, 335)
RES_PAN_DOWN = (578, 465)
STATUS_ROW0 = (300, 100)
MODAL_RGB = (150, 130, 110)
ITEM_LAB, ITEM_YARD, ITEM_SHIP = 2, 22, 23

# viewport rect (shipdesign.h kDrydockX0/Y0/X1/Y1, inclusive)
VX0, VY0, VX1, VY1 = 7, 114, 321, 336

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
    out = []
    for row in range(15):
        b = _T1_B[size * 15 + row]
        for col in range(b, b + _T1_C[size * 15 + row]):
            out.append((410 + col * 34 - row * 34, 127 + col * 17 + row * 17))
    return out


lines = []
fails = []
app = None
OUT = "/tmp/r1w_witness"
LOG = OUT + "/app.log"
ENV = dict(os.environ)


def say(msg):
    print(f"{time.strftime('%H:%M:%S')} {msg}", flush=True)


def rescan():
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


def grab(path):
    g = subprocess.run([WINPOS, "Ascendancy"], env=ENV, capture_output=True,
                       text=True, timeout=20).stdout.split()
    if len(g) < 4 or g[2] != "640" or g[3] != "480":
        say(f"winpos FAIL {g}")
        return None
    r = subprocess.run(["import", "-window", "root", "-crop",
                        f"{g[2]}x{g[3]}+{g[0]}+{g[1]}", "+repage", path],
                       capture_output=True, text=True, timeout=90, env=ENV)
    if not os.path.exists(path):
        say(f"grab FAIL import rc={r.returncode} {r.stderr.strip()[:200]}")
        return None
    return path


def notice_up():
    # MEASURED 2026-12-17 (R1W; validated 5-vs-1: fires 25/25 px on the
    # stalled-run _probe.png of the t558 construction-complete modal at ALL
    # three rows, and 0 on map / research / planet-view / planet-with-list /
    # the design-screen comparison image): the notice dialog
    # (kHelpDialogWin 80,120..415,375, t631-POPUPFRAME) paints its lower band
    # at the button-well fill (8,32,49) (ui.cpp noticeButtons fill, the
    # noticeButtons wells span the probed x-range), rows y=340/352/364 across
    # x 90..402. Tolerance 6 matters: the DESIGN SCREEN's own dark band is
    # (16,16,24), which false-matched at tol 24. The tFLEETROW2 signature
    # ((150,130,110) edges y100/y355) predates t631-POPUPFRAME and missed
    # both of this iteration's modals; a centre-darkness test also misfires
    # (body text at (240,240) reads (235,235,235) on the t558 popup).
    p = grab(os.path.join(OUT, "_probe.png"))
    if not p:
        return None  # grab failed: caller falls back to the log count
    try:
        im = np.asarray(Image.open(p).convert("RGB")).astype(np.int16)
    except Exception:
        return None
    want = np.array([8, 32, 49])
    xs = list(range(90, 403, 13))

    def edge(y):
        return sum(1 for x in xs if np.abs(im[y, x] - want).max() <= 6)

    return edge(340) >= 23 and edge(352) >= 23 and edge(364) >= 23


def clear_modals(budget=12):
    # LOG-COUNT with @@-ARITHMETIC (R1W runs 2+3, 2026-12-17, measured):
    # the halt line "ui cont advance halt t%d notice: %s" (ui.cpp ~3099)
    # prints noticeQueue.front().text, and the t558 line PROVES queued
    # notices are JOINED with the DSL '@@' separator into that one text
    # ("Construction of Shipyard is complete on Amoroso II.@@Amoroso II has
    # 10 free population..."). So notices queued == sum over halt lines of
    # (1 + text.count("@@")), and pending = that minus dismissals
    # ("ui notice dismiss (esc|ok)", ui.cpp:1254/1308). Run 3 died exactly
    # here: 4 halt LINES, 5 notices, 4 escs -> naive line-count netted 0 and
    # the t558 modal swallowed every later click. The pixel detector is NOT
    # the gate (tFLEETROW2's y100/y355 (150,130,110) signature predates
    # t631-POPUPFRAME's (12,32,48) fill; my rows-352/364 replacement missed
    # the t558 popup because its centre test hit bright body text at
    # (240,240)=(235,235,235) — measured on the stalled-run _probe.png).
    n = 0
    for _ in range(budget):
        rescan()
        up = notice_up()   # None => grab failed: fall back to the log count
        if up is False:
            return n
        if up is None:
            queued = sum(1 for l in lines if "ui cont advance halt" in l)
            if queued - count(r"ui notice dismiss") <= 0:
                return n
        # Escape safety: eventPumpOpen (layout.h:206) displays the notice
        # modal ONLY on the map screen (stateId == 1), so a pixel-confirmed
        # modal implies the map underneath and Escape dismisses the notice
        # rather than hitting the quit-to-title Escape. (The halt-line count
        # alone is NOT a safe trigger: the construction-complete notice
        # carries a joined "@@" paragraph, and run 2 measured TWO dismissals
        # for ONE halt line — the count drifts both ways.)
        key("Escape", pause=0.35)
        n += 1
    say(f"modal still up after {budget} dismissals")
    return n


def armed():
    return (count(r"ui click next-turn-cont")
            - count(r"cont advance cancelled")
            - count(r"cont advance halt")
            - count(r"cont advance stop")) > 0


def turns_seen():
    m = lastm(r"ui cont advance t(\d+)")
    return int(m.group(1)) if m else 0


def pump(chunk_sec, done, label=""):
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
                click(NEXT_TURN_CONT, pause=0.25)
            clear_modals()
            return r
        if last(r"harness-turn-cap|game over|ui quit cause"):
            say(f"run ended during pump ({label})")
            return "RUN_ENDED"
    say(f"pump chunk exhausted ({label}) at turn {turns_seen()}")
    return None


def go_planet():
    clear_modals()
    click(RAIL_STATUS, pause=0.9)
    click(STATUS_ROW0, pause=1.0)
    rescan()
    return last(r"ui status select") is not None


def screen_now():
    m = lastm(r"ui screen (\S+) -> (\S+)")
    return m.group(2) if m else None


def to_map(max_esc=4):
    for _ in range(max_esc):
        rescan()
        clear_modals()
        rescan()
        s = screen_now()
        if s is None or s == "map":
            return True
        key("Escape", pause=0.5)
    clear_modals()
    return screen_now() == "map"


def ensure_list_open():
    for attempt in range(2):
        n_open_before = count(r"ui planet project-list open")
        click(PLBUILD, pause=0.8)
        rescan()
        if count(r"ui planet project-list open") > n_open_before:
            return True
        say(f"PLBUILD click #{attempt + 1} closed the list; clicking again")
    return list_open()


def list_open():
    io = ic = -1
    for i, l in enumerate(lines):
        if "ui planet project-list open" in l:
            io = i
        elif "ui planet project-list closed" in l:
            ic = i
    return io > ic


def planlist_ids():
    ensure_list_open()
    line = last(r"ui planlist opts n=(\d+) \[([\d,]*)\]")
    if not line:
        return None, 0
    m = re.search(r"n=(\d+) \[([\d,]*)\]", line)
    return [int(v) for v in m.group(2).split(",") if v != ""], int(m.group(1))


def order_surface(item, name):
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
            break
    if not hit:
        say(f"no BUILD-eligible tile for size {size}")
        return None
    # The tile click that revealed ids=54 LEFT the popup open with the Build
    # button live: band y 337..367, two-button split x 160..319 / 320..479
    # (planetwin.cpp popupButtonRects 0x3d594 law), so Build centre is
    # (239,352), NOT the tFLEETROW2 BUILD_BAR (227,353) which lands inside
    # the same two-button split — either way press Build DIRECTLY. Re-clicking
    # the hit tile can land on Cancel (measured 2026-12-17 R1W run 1: the
    # hit-tile re-click at (478,399) logged "ui planet popup cancel" — the
    # popup frame covers it), so retry only via dismiss-then-reselect.
    def planlist_open():
        click((239, 352), pause=0.6)
        rescan()
        return lastm(r"ui planlist opts n=(\d+) \[([\d,]*)\]")
    m = planlist_open()
    if not m:
        click((300, 60), pause=0.4)   # outside the frame: teardown, selects nothing
        rescan()
        click(hit, pause=0.5)
        rescan()
        m = planlist_open()
    if not m:
        say("Build bar did not open the project list")
        return None
    ids = [int(v) for v in m.group(2).split(",") if v != ""]
    if item not in ids:
        return None
    idx = ids.index(item)
    want_first = min(idx, max(0, int(m.group(1)) - 4))
    for _ in range(want_first):
        click(PLANLIST_SCROLL_DOWN, pause=0.3)
    y = PLANLIST_ROW_Y + (idx - want_first) * PLANLIST_PITCH
    click((300, y), pause=0.7)
    rescan()
    return last(rf"ui planet project .*{re.escape(name)}.*ordered")


def order_orbital(item, name, slot_xy):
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
        return None
    click(slot_xy, pause=0.7)
    rescan()
    return last(rf"ui planet project .*{re.escape(name)}")


def study(row):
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
        if clear_modals():
            click(RAIL_RESEARCH, pause=0.6)
        click(RES_PAN_DOWN, pause=0.45)
    say(f"advertised centre never named row {row}")
    return False


def offers(item):
    if not go_planet():
        return None
    ids, n = planlist_ids()
    to_map()
    return None if ids is None else (item in ids)


# ---------------------------------------------------------------- expectation
def load_pal():
    raw = open(os.path.join(ROOT, "extracted/ascend01/data/game.pal"), "rb").read()
    assert len(raw) == 768, len(raw)
    pal = np.zeros((256, 3), dtype=np.uint8)
    for i in range(256):
        v = raw[i * 3:i * 3 + 3]
        pal[i] = [(int(b) << 2) | (int(b) >> 4) for b in v]
    return pal


def dkship_record(species, k):
    """Decode dkship{species} record k with the PORT's law (shp.cpp):
    dims = bbox-diff (R-L+1,B-T+1) of the signed quad at stream-0x10;
    stream = rec+8 (k0) / rec+0x18 (k>=1); row-walk S9 grammar, writes
    clamp at W, stream advances. Returns (L, T, W, H, plane) where plane
    holds palette indices and -1 = transparent-skip (dst untouched)."""
    path = os.path.join(ROOT, "extracted/ascend02/data", f"dkship{species:02d}.shp")
    d = open(path, "rb").read()
    assert d[:4] == b"1.10"
    n = struct.unpack_from("<I", d, 4)[0]
    tsz = struct.unpack_from("<I", d, 8)[0]
    te = 0x10 + tsz
    starts = [te] + [struct.unpack_from("<Q", d, 0x10 + 8 * i)[0]
                     for i in range(n - 1)]
    rec = starts[k]
    s_off = rec + 8 if k == 0 else rec + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from("<iiii", d, b_off)
    W, H = R - L + 1, B - T + 1
    plane = np.full((H, W), -1, dtype=np.int16)
    i = s_off
    for r in range(H):
        p = 0
        while True:
            C = d[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += d[i]; i += 1
                continue
            cnt = C >> 1
            if C & 1:  # literal run
                for j in range(cnt):
                    if p < W:
                        plane[r, p] = d[i]
                    p += 1
                    i += 1
            else:      # repeat run
                val = d[i]; i += 1
                for j in range(cnt):
                    if p < W:
                        plane[r, p] = val
                    p += 1
    return L, T, W, H, plane


def expected_viewport(species, hull_class, pal):
    """The viewport crop as the PORT would paint it: backdrop under the
    record's WRITTEN pixels. Returns (H,W,3) uint8 of expected RGB where
    written, and a written-mask. Backdrop pixels are marked not-written."""
    L, T, W, H, plane = dkship_record(species, hull_class)
    crop_w, crop_h = VX1 - VX0 + 1, VY1 - VY0 + 1
    exp = np.zeros((crop_h, crop_w, 3), dtype=np.uint8)
    mask = np.zeros((crop_h, crop_w), dtype=bool)
    for y in range(H):
        gy = VY0 + T + y
        if not (VY0 <= gy <= VY1):
            continue
        for x in range(W):
            gx = VX0 + L + x
            if not (VX0 <= gx <= VX1):
                continue
            v = plane[y, x]
            if v < 0:
                continue
            exp[gy - VY0, gx - VX0] = pal[v]
            mask[gy - VY0, gx - VX0] = True
    return exp, mask


def is_text(p):
    r, g, b = int(p[0]), int(p[1]), int(p[2])
    return (max(r, g, b) - min(r, g, b)) <= 26 and 55 < (0.299 * r + 0.587 * g + 0.114 * b) < 210


def main():
    global app
    os.makedirs(OUT, exist_ok=True)
    if os.path.exists(LOG):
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
    app = subprocess.Popen(
        [os.path.join(ROOT, "rewrite/build/ascendancy"),
         "--ui", "--seed", "5", "--species", "19", "--dbg-res",
         "--campaign", "40000"],
        stdout=open(LOG, "w"), stderr=subprocess.STDOUT, env=ENV, cwd=ROOT)
    rc = 2
    budget = 25 * 60
    t_start = time.time()
    try:
        time.sleep(4.0)
        rescan()
        if not last(r"video driver: x11"):
            say("FATAL: no X11 window")
            return 2
        m = lastm(r"newgame .*species (\d+) seed (\d+)")
        species = int(m.group(1)) if m else 19
        say(f"player species = {species} (dkship{species:02d}.shp expected lib)")
        click(RESUME, pause=1.2)
        rescan()

        # Laboratory first (RES channel law, tFLEETROW2 F6).
        if not go_planet():
            fails.append("planet view never opened")
            return 2
        ln = order_surface(ITEM_LAB, "Laboratory")
        say("laboratory order: " + (ln.strip()[:100] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("Laboratory order never landed")
            return 2
        if pump(budget, lambda: last(r"build complete star \d+ item 2 .*owner 0$"),
                "lab") in (None, "APP_EXITED", "RUN_ENDED"):
            fails.append("Laboratory never completed")
            return 2

        if not offers(ITEM_YARD):
            if not study(0):
                fails.append("study row 0 failed")
                return 2
            to_map()
            got = False
            while time.time() - t_start < budget:
                if pump(60, lambda: None, "tech0") in ("APP_EXITED", "RUN_ENDED"):
                    return 2
                got = offers(ITEM_YARD)
                say(f"poll Shipyard = {got} (turn ~{turns_seen()})")
                if got:
                    break
            if not got:
                fails.append("planlist never offered Shipyard")
                return 2
        if not go_planet():
            fails.append("planet view for Shipyard order")
            return 2
        ln = order_orbital(ITEM_YARD, "Shipyard", ORBIT_SLOT_0)
        say("shipyard order: " + (ln.strip()[:100] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("Shipyard order never landed")
            return 2
        to_map()
        if pump(budget, lambda: last(r"build complete star \d+ item 22 .*owner 0$"),
                "shipyard") in (None, "APP_EXITED", "RUN_ENDED"):
            fails.append("Shipyard never completed")
            return 2

        if not offers(ITEM_SHIP):
            if not study(1):
                fails.append("study row 1 failed")
                return 2
            to_map()
            got = False
            while time.time() - t_start < budget:
                if pump(60, lambda: None, "tech1") in ("APP_EXITED", "RUN_ENDED"):
                    return 2
                got = offers(ITEM_SHIP)
                say(f"poll Ship = {got} (turn ~{turns_seen()})")
                if got:
                    break
            if not got:
                fails.append("planlist never offered Ship")
                return 2

        # ---- the design screen opens BY ITSELF on the armed-cell order.
        if not go_planet():
            fails.append("planet view for Ship order")
            return 2
        ln = order_orbital(ITEM_SHIP, "Ship", ORBIT_SLOT_1)
        say("ship order: " + (ln.strip()[:130] if ln else "NONE"))
        if not ln or "ordered" not in ln:
            fails.append("Ship order never landed")
            return 2
        rescan()
        if not last(r"ui ship-design open"):
            fails.append("design screen did not open on the Ship order")
            return 2
        say("design open: " + last(r"ui ship-design open").strip())

        pal = load_pal()
        shots = []
        shot0 = os.path.join(OUT, "design-s0.png")
        if not grab(shot0):
            fails.append("grab S0 failed")
            return 2
        shots.append(("S0", shot0, 3))  # pendingHullClass default 3 (campaign.h:135)
        click(HULL_BUTTON, pause=0.8)
        rescan()
        m = lastm(r"ui ship-design hull cycle \(pending\) (\d+) -> (\d+)")
        if not m:
            fails.append("first HULL press produced no cycle line")
            return 2
        say("hull cycle 1: " + m.group(0))
        shot1 = os.path.join(OUT, "design-s1.png")
        grab(shot1)
        shots.append(("S1", shot1, int(m.group(2))))
        click(HULL_BUTTON, pause=0.8)
        rescan()
        m = lastm(r"ui ship-design hull cycle \(pending\) (\d+) -> (\d+)")
        if m:
            say("hull cycle 2: " + m.group(0))
            shot2 = os.path.join(OUT, "design-s2.png")
            grab(shot2)
            shots.append(("S2", shot2, int(m.group(2))))

        # ---- GRADE
        crops = {}
        for tag, path, hull in shots:
            im = np.asarray(Image.open(path).convert("RGB")).astype(np.int16)
            crop = im[VY0:VY1 + 1, VX0:VX1 + 1]
            crops[tag] = (crop, hull)

        # G1 non-empty: distinct colours in the viewport beyond the modal
        # frame grey.
        for tag, (crop, hull) in crops.items():
            cols = {tuple(p) for p in crop.reshape(-1, 3)[::7]}
            say(f"{tag}: {len(cols)} distinct colours (sampled) in viewport")
            if len(cols) < 3:
                fails.append(f"G1 {tag}: viewport looks empty ({len(cols)} colours)")

        # G2 exact on written pixels.
        for tag, (crop, hull) in crops.items():
            exp, mask = expected_viewport(species, hull, pal)
            diff = np.abs(crop.astype(np.int16) - exp.astype(np.int16)).max(axis=2)
            bad = int(((diff > 0) & mask).sum()) if mask.any() else -1
            tot = int(mask.sum())
            say(f"{tag}: hull class {hull} -> dkship{species:02d} rec {hull}: "
                f"{bad} of {tot} written px mismatch")
            if bad != 0:
                fails.append(f"G2 {tag}: {bad}/{tot} written px mismatch")

        # G3 selector responds.
        pairs = [("S0", "S1")]
        if "S2" in crops:
            pairs.append(("S1", "S2"))
        for a, b in pairs:
            d = int((np.abs(crops[a][0] - crops[b][0]).max(axis=2) > 12).sum())
            say(f"G3 {a} vs {b}: {d} differing px")
            if d < 500:
                fails.append(f"G3 {a} vs {b}: viewport did not change ({d} px)")

        # G4 R3b closure, CORRECTED WINDOW (measured this run): the original
        # G4 window y430..479 x5..125 CROSSES THE PANEL BOUNDARY — the
        # design panel is kShipDesignPanel{7,114,476,472} (shipdesign.h:42),
        # and rows 472..479 are the bottom chrome, which carries ~96
        # text-ish px on EVERY screen (measured: map / research / planet-view
        # grabs all 96 at x5..125). The R3 residue (docs/re/
        # _wip_t631SHIPBUILD2R3.md F6) is specifically the phantom grey
        # vector-rect strip: contiguous RGB(112,112,113) at guest y469..471
        # x7..474, the tPLN2-5 stand-in rect's bottom edge, removed by sub-A
        # (76a62e2e). Grade THAT: no >50-px grey run anywhere in the panel
        # interior rows 455..471, and no neutral-text px inside the panel
        # y430..471 (vendor rows 465..472 are black + frame per F6).
        im0 = np.asarray(Image.open(shots[0][1]).convert("RGB")).astype(np.int16)
        n_text = sum(1 for gy in range(430, 472) for gx in range(7, 476, 2)
                     if is_text(im0[gy, gx]))
        grey_runs = 0
        for gy in range(455, 472):
            run = 0
            for gx in range(7, 476):
                p = im0[gy, gx]
                if abs(int(p[0]) - 112) <= 6 and abs(int(p[1]) - 112) <= 6 \
                        and abs(int(p[2]) - 113) <= 6:
                    run += 1
                    grey_runs = max(grey_runs, run)
                else:
                    run = 0
        say(f"G4 panel-interior neutral-text px y430..471: {n_text} (want 0; "
            f"original has ~87 from frame/diamond AA — the law is NO BUTTON "
            f"TEXT, t631-SHIPBUILD2R3 F5)")
        say(f"G4 phantom grey-strip longest run y455..471: {grey_runs} px "
            f"(want <=50; sub-A removed the 600-px rect edge at y~469)")
        if n_text != 0:
            fails.append(f"G4: {n_text} neutral-text px inside the design "
                         f"panel (vendor band is black + frame)")
        if grey_runs > 50:
            fails.append(f"G4: phantom grey strip still painted "
                         f"({grey_runs}-px run)")

        rc = 0 if not fails else 1
    finally:
        if app and app.poll() is None:
            app.terminate()
        if xvfb:
            xvfb.terminate()
    print("\n== RESULT ==")
    for f in fails:
        print("FAIL:", f)
    print("PASS" if rc == 0 else "FAILURES: %d" % len(fails))
    return rc


if __name__ == "__main__":
    sys.exit(main())
