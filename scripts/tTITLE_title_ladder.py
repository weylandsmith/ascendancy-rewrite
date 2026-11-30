#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tTITLE-SAVE / tTITLE-LOAD-ART — vendor title-menu input ladder + screens.

D34 verbatim: "At the title screen, the save game button does nothing, and the
load game button has incorrect background art — another one of those 'not used
anywhere, leave as a historical curiosity' pieces."

Q1 Does the vendor's title SAVE button open a screen at all?
Q2 What does the vendor's LOAD screen paint as its backdrop?

Run 1 (work/r1/tTITLE-20261130-044203) was a CONTROLLED NEGATIVE: two RFB
clicks at the LOAD row changed ZERO pixels (PNG byte-identical), and the
r287_vncinput.keyev() call RESET the RFB connection — x11vnc logged
"keyboard: skipping 0x0 keysym" then "unknown message type 255 ... closing
connection". CAUSE [measured]: r287_vncinput.keyev packs ">BBB3sI" = 9 BYTES;
the RFB KeyEvent is 8 (u8 type, u8 down, u16 padding, u32 key) — the extra pad
byte desynced the stream. THIS SCRIPT SENDS ITS OWN 8-BYTE KeyEvent and runs a
rung ladder so the FIRST FIRING CHANNEL is identified rather than assumed
(R-tNGS3c method law).

Ladder (each rung recorded separately; hover rung first proves the channel):
  A move -> LOAD row centre            hover repaint witness
  B click pair (2x)                    screen change?
  C press-hold 1.2 s                   screen change?
  D Alt-L via RFB (Alt_L down, l, Alt_L up)   vendor's own hotkey
  E Alt-S via RFB                      vendor's own hotkey
  F click pair on the SAVE row
Geometry is windows.txt ONLY (R13): LOAD (159,360)-(477,390) c=(318,375);
SAVE (159,400)-(477,430) c=(318,415). The root-offset law (80/100) is
RE-VERIFIED in-session against the content bbox of the first grab, not
assumed.

SAFETY: scratch work/r1/game-wp only (asserted, never game/); own Xvfb :95 +
x11vnc 5913; headless, nosound, -time-limit 600; kills only its own pids.
"""
import json
import os
import os.path as op
import shutil
import struct
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.join(ROOT, "scripts"))

SCRATCH = op.join(ROOT, "work/r1/game-wp")
PROD_BIN = "/usr/bin/dosbox-x"
XV_BIN_SYS = shutil.which("x11vnc")
XV_DEB = op.join(ROOT, "work/r1/localdeb/root/usr/bin/x11vnc")
XV_LIB = op.join(ROOT, "work/r1/localdeb/root/usr/lib/x86_64-linux-gnu")
DISP = ":95"
VNC_PORT = 5913
ROW_LOAD = (318, 375)      # windows.txt L113-127
ROW_SAVE = (318, 415)      # windows.txt L138-152
try:
    from PIL import Image, ImageChops
except ImportError:
    Image = None

KSYM_ALT_L = 0xffe9
KSYM_l = 0x006c
KSYM_s = 0x0073
KSYM_ESC = 0xff1b


def log(logp, msg):
    line = f"{time.strftime('%H:%M:%S')} {msg}"
    print(line, flush=True)
    if logp:
        with open(logp, "a") as fh:
            fh.write(line + "\n")


def orange_frac(im):
    """r293:129 law in GAME coords (title ~0.64-0.68)."""
    if im is None:
        return -1.0
    px = im.load()
    tot = orange = 0
    for y in range(0, 330, 3):
        for x in range(0, 640, 4):
            r, g, b = px[x, y]
            tot += 1
            if r > 140 and g > 50 and b < 110 and r - b > 70:
                orange += 1
    return orange / max(1, tot)


def changed(a, b):
    """(changed_px, bbox) between two game-cropped shots, RGB-safe law
    (min of the three zero-bins; the histogram-SUM form is degenerate)."""
    if a is None or b is None:
        return -1, None
    d = ImageChops.difference(a, b)
    h = d.histogram()
    npix = a.size[0] * a.size[1]
    return npix - min(h[0], h[256], h[512]), d.getbbox()


def grab_raw(name, out):
    raw = op.join(out, f"raw_{name}.png")
    r = subprocess.run(["import", "-window", "root", raw],
                       capture_output=True, timeout=30,
                      env=dict(os.environ, DISPLAY=DISP))
    if r.returncode != 0:
        log(op.join(out, "session.log"), f"grab FAILED {name}: {r.stderr[:160]!r}")
        return None
    return Image.open(raw).convert("RGB")


class Rfb:
    """Minimal RFB client: pointer + CORRECT 8-byte KeyEvent."""

    def __init__(self):
        self.s = None
        self.xoff = 80
        self.yoff = 100

    def open(self):
        import socket
        try:
            s = socket.create_connection(("127.0.0.1", VNC_PORT), timeout=10)
            ver = s.recv(12)
            if not ver.startswith(b"RFB"):
                return False
            s.sendall(b"RFB 003.003\n")
            # measured x11vnc flow (r287): zero-terminated type list, then
            # 1-byte selection; proceeds to ServerInit with no SecurityResult
            types = b""
            while True:
                s.settimeout(2.0)
                b1 = s.recv(1)
                if not b1 or b1 == b"\x00":
                    break
                types += b1
            s.sendall(b"\x01")
            hdr = b""
            while len(hdr) < 24:
                c = s.recv(24 - len(hdr))
                if not c:
                    return False
                hdr += c
            nlen = struct.unpack(">I", hdr[20:24])[0]
            if 0 < nlen < 4096:
                try:
                    s.settimeout(1.0)
                    s.recv(nlen)
                except Exception:
                    pass
            self.s = s
            return True
        except Exception as exc:
            log(op.join(ROOT, "work/r1", "tTITLE_rfb_open_err.txt"), repr(exc))
            return False

    def ptr(self, x, y, mask=0):
        self.s.sendall(struct.pack(">BBHH", 5, mask, x + self.xoff, y + self.yoff))

    def click(self, x, y):
        self.ptr(x, y)
        time.sleep(0.3)
        self.ptr(x, y, 1)
        time.sleep(0.1)
        self.ptr(x, y, 0)

    def hold(self, x, y, secs=1.2):
        self.ptr(x, y)
        time.sleep(0.3)
        self.ptr(x, y, 1)
        time.sleep(secs)
        self.ptr(x, y, 0)

    def key(self, keysym, down):
        # RFB KeyEvent = u8 type(4), u8 down, u16 padding, u32 key  == 8 BYTES
        self.s.sendall(struct.pack(">BBHI", 4, 1 if down else 0, 0, keysym))

    def hotkey(self, mod, keysym):
        self.key(mod, True)
        time.sleep(0.05)
        self.key(keysym, True)
        time.sleep(0.08)
        self.key(keysym, False)
        time.sleep(0.05)
        self.key(mod, False)

    def close(self):
        try:
            time.sleep(0.2)
            self.s.close()
        except Exception:
            pass


def main():
    leg = (sys.argv[1] if len(sys.argv) > 1 else "save").lower()
    out = op.join(ROOT, "work", "r1",
                  f"tTITLE-{leg}-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(out, exist_ok=True)
    logp = op.join(out, "session.log")
    rec = {"task": f"tTITLE-SAVE/LOAD-ART-ladder-{leg}", "out": out,
           "steps": [], "verdict": None}

    def save():
        with open(op.join(out, "witness.json"), "w") as fh:
            json.dump(rec, fh, indent=1)

    assert op.abspath(SCRATCH).startswith(op.join(ROOT, "work")), SCRATCH
    assert not op.abspath(SCRATCH).startswith(op.join(ROOT, "game") + op.sep)
    if Image is None:
        log(logp, "HARNESS: PIL missing (run with ~/tools/revenv/bin/python)")
        return 2
    xv_bin = XV_BIN_SYS or (XV_DEB if op.exists(XV_DEB) else None)
    if not xv_bin:
        log(logp, "HARNESS: no x11vnc")
        return 2
    rec["x11vnc"] = xv_bin

    xv = child = vnc = None
    rfb = Rfb()
    try:
        conf = op.join(out, "session.conf")
        with open(conf, "w") as fh:
            fh.write(f"""[dosbox]
machine=svga_s3
memsize=16
captures={out}/caps
autosave=10 41-60
saveremark=false
[sdl]
output=x11
fullscreen=false
autolock=false
[mixer]
nosound=true
[autoexec]
MOUNT C {SCRATCH}
C:
ASCEND.EXE
""")
        xv = subprocess.Popen(["Xvfb", DISP, "-screen", "0", "800x600x24"],
                              stdout=open(op.join(out, "xvfb.out"), "wb"),
                              stderr=subprocess.STDOUT)
        time.sleep(2)
        assert op.exists(f"/tmp/.X11-unix/X{DISP[1:]}"), "Xvfb failed"
        env = dict(os.environ, DISPLAY=DISP, TERM="xterm")
        for k in ("http_proxy", "https_proxy", "HTTP_PROXY", "HTTPS_PROXY"):
            env.pop(k, None)
        child = subprocess.Popen(
            [PROD_BIN, "-conf", conf, "-nogui", "-savedir",
             op.join(out, "save"), "-time-limit", "600"],
            stdout=open(op.join(out, "dosbox.out"), "wb"),
            stderr=subprocess.STDOUT, cwd=out, env=env, close_fds=True)
        rec["dosbox_pid"] = child.pid
        vnc = subprocess.Popen(
            [xv_bin, "-display", DISP, "-rfbport", str(VNC_PORT),
             "-localhost", "-nopw", "-forever", "-shared"],
            stdout=open(op.join(out, "x11vnc.out"), "wb"),
            stderr=subprocess.STDOUT,
            env=dict(os.environ, LD_LIBRARY_PATH=XV_LIB))
        rec["vnc_pid"] = vnc.pid
        log(logp, f"dosbox={child.pid} vnc={vnc.pid}")
        time.sleep(3)

        # ---- title wait + IN-SESSION offset re-verification ----
        t0 = time.time()
        base = None
        hits = 0
        while time.time() - t0 < 300:
            if child.poll() is not None:
                rec["verdict"] = f"HARNESS: dosbox exited rc={child.returncode}"
                save()
                return 2
            time.sleep(5)
            raw = grab_raw(f"titlepoll{int(time.time()-t0)}", out)
            if raw is None:
                continue
            o = orange_frac(raw.crop((80, 100, 720, 580)))
            log(logp, f"title poll orange={o:.3f} bbox={raw.getbbox()}")
            if o > 0.20:
                hits += 1
                if hits >= 2:
                    base = raw
                    break
            else:
                hits = 0
        else:
            rec["verdict"] = "NEGATIVE: title never appeared (300s)"
            save()
            return 1

        bbox = base.getbbox()
        rec["content_bbox"] = list(bbox)
        rfb.xoff, rfb.yoff = bbox[0], bbox[1]      # measured, not assumed
        log(logp, f"root offsets from content bbox: +{bbox[0]},+{bbox[1]}")
        time.sleep(20)
        base = grab_raw("title_settled", out).crop((bbox[0], bbox[1],
                                                   bbox[0] + 640, bbox[1] + 480))
        rec["title_orange"] = round(orange_frac(base), 3)
        save()

        if not rfb.open():
            rec["verdict"] = "HARNESS: RFB connect failed"
            save()
            return 2

        shots = {}

        def crop(img):
            return img.crop((bbox[0], bbox[1], bbox[0] + 640, bbox[1] + 480))

        def teal_rows(im):
            """c3 hover-band census (game coords): rows with >50 teal px."""
            if im is None:
                return []
            px = im.load()
            rows = []
            for y in range(100, 420):
                c = 0
                for x in range(95, 405, 3):
                    r, g, b = px[x, y]
                    if g > 55 and b > 60 and r < 40:
                        c += 1
                if c > 50:
                    rows.append(y)
            return rows

        def rung(label, act, settle=10):
            act()
            time.sleep(settle)
            im = crop(grab_raw(label, out))
            px, bx = changed(base, im)
            o = orange_frac(im)
            rows = teal_rows(im)
            rec["steps"].append({"rung": label, "changed_px": px,
                                 "bbox": bx, "orange": round(o, 3),
                                 "teal_rows": (rows[:3] + rows[-3:]) if rows else []})
            save()
            log(logp, f"RUNG {label}: changed_px={px} bbox={bx} orange={o:.3f} "
                      f"teal={len(rows)}")
            return im, px, o

        # ---- A: CHANNEL PROOF at the row c3 proved fires (250,295 = the
        # New Game row, windows.txt FRESHGAME 280..310). c3 run
        # c3-20261122-215511 rung A: hover -> teal rows 280..310. If THIS
        # session reproduces that, the RFB channel is live and any later
        # zero-change on LOAD/SAVE is the VENDOR's behaviour, not the rig.
        base_rows = teal_rows(base)
        rec["base_teal_rows"] = (base_rows[:2], base_rows[-2:]) if base_rows else None
        chan_im, chan_px, _ = rung("A_channel_proof",
                                   lambda: rfb.ptr(250, 295), settle=4)
        moved = teal_rows(chan_im) != base_rows
        rec["channel_live_rfb"] = moved
        save()
        log(logp, f"RFB hover moved highlight: {moved}")

        # ---- A2: the OTHER banked channel. xsend (t245 law: XSendEvent +
        # XSetInputFocus; the production dosbox-x accepts sends) WARPED to the
        # New Game row. If RFB was deaf and xsend moves the highlight, every
        # later rung must go through xsend.
        if not moved:
            def xwarp():
                subprocess.run([op.join(ROOT, "tools", "xsend"), "DOSBox",
                                "warp", "250", "295"], capture_output=True,
                               timeout=20,
                               env=dict(os.environ, DISPLAY=DISP))
            chan_im, chan_px, _ = rung("A2_xsend_warp", xwarp, settle=4)
            rec["channel_live_xsend"] = teal_rows(chan_im) != base_rows
            save()
            log(logp, f"xsend warp moved highlight: "
                      f"{rec['channel_live_xsend']}")

        def activate(row):
            """Click a title row through the channel that is actually live."""
            x, y = row
            if rec.get("channel_live_rfb"):
                rfb.click(x, y)
                time.sleep(2)
                rfb.click(x, y)
            else:
                for _ in range(2):
                    subprocess.run([op.join(ROOT, "tools", "xsend"), "DOSBox",
                                    "click", str(x), str(y)],
                                   capture_output=True, timeout=20,
                                   env=dict(os.environ, DISPLAY=DISP))
                    time.sleep(1.0)

        def press_key(key):
            if rec.get("channel_live_rfb"):
                rfb.key(key, True)
                time.sleep(0.05)
                rfb.key(key, False)
            else:
                name = {KSYM_ESC: "Escape"}.get(key)
                if name:
                    subprocess.run([op.join(ROOT, "tools", "xsend"), "DOSBox",
                                    "key", name], capture_output=True,
                                   timeout=20,
                                   env=dict(os.environ, DISPLAY=DISP))

        fired = {}
        screens = {}

        def settle_shot(name):
            time.sleep(6)
            s = crop(grab_raw(name, out))
            cpx, bx = changed(base, s)
            rec["steps"].append({"rung": name, "changed_px": cpx, "bbox": bx,
                                 "orange": round(orange_frac(s), 3)})
            save()
            log(logp, f"SETTLE {name}: changed_px={cpx} bbox={bx} "
                      f"orange={orange_frac(s):.3f}")
            return s

        # ---- B: LOAD row (windows.txt 360..390) ----
        im, px, o = rung("B_click_load", lambda: activate(ROW_LOAD))
        fired["B_click_load"] = px
        if px > 0:
            screens["load"] = settle_shot("load_settled")
        else:
            def hot_l():
                rfb.hotkey(KSYM_ALT_L, KSYM_l)
            im, px, o = rung("B2_altL", hot_l)
            fired["B2_altL"] = px
            if px > 0:
                screens["load"] = settle_shot("load_settled")

        # ---- C: Escape -> back to title? ----
        back_on_title = False
        if screens.get("load") is not None:
            im, px, o = rung("C_escape", lambda: press_key(KSYM_ESC), settle=8)
            fired["C_escape"] = px
            post = settle_shot("post_esc")
            back_on_title = orange_frac(post) > 0.20
            rec["escape_returns_to_title"] = back_on_title
            save()

        # ---- D: SAVE row (windows.txt 400..430) from the title ----
        if back_on_title or screens.get("load") is None:
            im, px, o = rung("D_click_save", lambda: activate(ROW_SAVE))
            fired["D_click_save"] = px
            if px > 0:
                screens["save"] = settle_shot("save_settled")
            else:
                def hot_s():
                    rfb.hotkey(KSYM_ALT_L, KSYM_s)
                im, px, o = rung("D2_altS", hot_s)
                fired["D2_altS"] = px
                if px > 0:
                    screens["save"] = settle_shot("save_settled")

        if "load" in screens and "save" in screens:
            px, bx = changed(screens["load"], screens["save"])
            rec["load_vs_save"] = {"changed_px": px, "bbox": bx}
            save()
            log(logp, f"LOAD vs SAVE screens: changed_px={px} bbox={bx}")

        rfb.close()
        rec["fired"] = fired
        rec["screens_captured"] = sorted(screens)
        rec["verdict"] = "LADDER BANKED"
        save()
        return 0
    finally:
        rfb.close()
        for p, nm in ((vnc, "x11vnc"), (child, "dosbox-x"), (xv, "Xvfb")):
            if p is None:
                continue
            try:
                p.terminate()
                for _ in range(20):
                    if p.poll() is not None:
                        break
                    time.sleep(0.5)
                if p.poll() is None:
                    p.kill()
            except Exception as exc:
                log(logp, f"cleanup {nm} failed: {exc}")
        log(logp, "cleanup done (own pids only)")


if __name__ == "__main__":
    raise SystemExit(main())
