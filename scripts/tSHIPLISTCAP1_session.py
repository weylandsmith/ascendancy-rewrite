#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPLIST-CAP1 — ONE live capture of the planet build list, debugger class.

WITNESSES (docs/re/_wip_t631SHIPLISTALIGN.md F15..F19, ledger OQ-SHIPLISTALIGN):
  W1 geo.L  the LOADED shape-lib geometry entry the row blit actually uses.
      The destination law is VERIFIED static (F19):
          dest = ( rect.x0 + arg4 + geo.L , arg5 + rect.y0 + geo.T )
          geo  = lib + *(lib + 8 + 8*shapeIndex)        (0x61058 self-deref)
          L=geo[+8] T=geo[+0xc] R=geo[+0x10] B=geo[+0x14]
      The ONLY free parameter is geo.L, which reads 0 in every banked save
      (the loaded-lib pointer table is not resident offline). A stop at the
      row painter's art blit 0x3a9b8 hands us the whole arg block:
          arg1 [esp+0x00] row rect      arg2 [esp+0x04] loaded LIB (0x1fc34 ret)
          arg3 [esp+0x08] shape index   arg4 [esp+0x0c] X offset (expect 0x28)
          arg5 [esp+0x10] out_y         arg6 [esp+0x14] surface (0x28ac44 live)
      so geo.L is READ, not inferred.
  W2 R2 PITCH: the PLANLIST widget's row-pitch word +0x8c9 (static install
      writes 0x4b=75 at 0x3b731; the witness band measures 71.9 px; the banked
      saves hold the ctor default 14). Read PRE-install and POST-install.
  W3 THE MSG-51 PAINTER INSTALL (F12's honest negative): a stop at 0x3b743
      (`call 0x33458`) shows eax = the widget being configured (name @+0x20)
      and edx = the live painter immediate (expect P0+0x3a8fc, the value the
      UNALIGNED immediate carries per F10). Settles whether the fill handler
      writes the PLANLIST registry record or another allocation.

LEGS (file offsets; linear = P0 + off, P0 = 0x1bf450, EXPECT_BASE 0x1bf4d8):
  install_3b743  0x3b743  msg-51 fill handler 0x3aa0a's `call 0x33458`
  paint_blit     0x3a9b8  row painter 0x3a8fc's `call 0x5d5a1` art blit
FirePat last-4 tokens AB93 / A405: unique (t305 audit law).

DRIVE (proven legs of the r299/r293 drive class, nothing new): scratch
game-wp ONLY, OWN ring dir, private Xvfb :97, core=normal, -time-limit,
kill-by-recorded-PID. Navigation = t253 FLEET rowjump (553,184 -> row 200,93)
which lands in the PLANET/orbital view (t332 S7a: PLIND/PLBUILD/PLANETALLOC).
Legs are armed ONLY around the PLBUILD click (t302 freeze law: never arm
across choreography you are not polling).

EXIT 0 = at least one paint_blit stop banked WITH its arg block decoded.
     1 = honest negative (no fire / lottery lost / base mismatch).
     2 = harness error (never retry).
"""
import json
import os
import os.path as op
import struct
import sys
import time

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r299_leg_session as L                                    # noqa: E402
import r1_dbg_session as D                                       # noqa: E402

P0 = L.P0
TAG = "tSHIPLISTCAP1"

# ---- legs (added to the single-source-of-truth table) ----------------------
L.LEGS["install_3b743"] = 0x3B743
L.LEGS["paint_blit"] = 0x3A9B8
LEGS = ["install_3b743", "paint_blit"]

# F19/F2 reference numbers for the post-session arithmetic (guest px).
PANEL_X0 = 120          # windows.txt PLANLIST rect x0
MEASURED_ART_LEFT = {   # F2 vendor witness, panel-relative guest px
    "row0_Shipyard": 12.5, "row1_Ship": -0.8,
    "row2_OrbShield": 14.8, "row3_OrbMissile": 11.7,
}
FILE_BBOX_L = {22: -35, 23: -34, 26: -35, 28: -34}   # planitem.shp (F17/F19)
FILE_BBOX_L_SHIP = {"smship19": -27}                 # race hull lib rec0 (F4)


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def s32(b, o):
    return struct.unpack_from("<i", b, o)[0]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


class Cap1(D.DbgSession):
    """DbgSession + the custom stop reader this witness needs."""

    def __init__(self, *a, **kw):
        super().__init__(*a, **kw)
        self.widget = None          # the widget the install stop names
        self.reads = []             # every decoded stop, in fire order

    # ---- one stop, decoded for THIS witness -------------------------------
    def bank_custom(self, tag):
        s = self.s
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {}
        for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp",
                  "esp"):
            v = s.read_reg(r)
            regs[r] = v
            if v is None:
                s.log(f"STOP {tag}: EV {r} unanswered — partial bank")
                break
        rec["regs"] = {k: (hex(v) if isinstance(v, int) else v)
                       for k, v in regs.items()}
        eip = regs.get("eip")
        leg = s.attribute(eip) if eip else None
        rec["leg"] = leg
        rec["eip_file_off"] = hex(eip - P0) if eip and eip > P0 else None
        esp = regs.get("esp")
        s.log(f"STOP {tag} leg={leg} eip={hex(eip) if eip else None} "
              f"file={rec['eip_file_off']} eax={hex(regs.get('eax') or 0)} "
              f"edx={hex(regs.get('edx') or 0)} esp={hex(esp) if esp else None}")
        if not (esp and 0x1000 < esp < 0x1000000):
            self.reads.append(rec)
            s.hits.append(rec)
            s.resume_and_rearm(leg)
            return rec

        # ---- the install stop: eax = widget, edx = live painter immediate --
        if leg == "install_3b743":
            w = regs.get("eax")
            edx = regs.get("edx")
            rec["install"] = {"widget": hex(w) if w else None,
                              "widget_file_off": (hex((w & 0xFFFFFF) - P0)
                                                  if w and P0 <= (w & 0xFFFFFF)
                                                  < 0x900000 else None),
                              "edx_painter": hex(edx) if edx else None,
                              "edx_painter_file_off":
                                  (hex((edx & 0xFFFFFF) - P0)
                                   if edx and P0 <= (edx & 0xFFFFFF)
                                   < L.CODE_END else None),
                              "expect_painter_file_off": "0x3a8fc"}
            if w and 0x1000 < w < 0x10000000:
                head = s.dump_mem(w, 0x30, f"{tag}_wdh")
                if head and len(head) >= 0x30:
                    rec["install"]["magic"] = hex(u32(head, 0))
                    rec["install"]["magic_ok"] = u32(head, 0) == 0x12345678
                    rec["install"]["name"] = head[0x20:0x2c].split(b"\0")[0] \
                        .decode("latin1", "replace")
                pre = s.dump_mem(w + 0x8c0, 0x40, f"{tag}_wdpre")
                if pre and len(pre) >= 0x40:
                    rec["install"]["pre_install"] = {
                        "+0x8c9_pitch": u16(pre, 0x09),
                        "+0x8fa_painter": hex(u32(pre, 0x3a)),
                        "+0x8fa_file_off": hex(u32(pre, 0x3a) - P0)
                            if u32(pre, 0x3a) > P0 else None,
                        "+0xab": u32(pre, 0x0b),
                        "+0xc6": pre[0x06],
                        "raw": pre.hex()}
                    s.log(f"INSTALL {tag}: widget={rec['install'].get('name')!r} "
                          f"painter_imm={rec['install']['edx_painter']} "
                          f"pre pitch={u16(pre, 0x09)} "
                          f"pre +0x8fa={hex(u32(pre, 0x3a))}")
                self.widget = w
        # ---- the row-painter art blit: the whole arg block ------------------
        elif leg == "paint_blit":
            ab = s.dump_mem(esp, 0x30, f"{tag}_args")
            if not ab or len(ab) < 0x18:
                rec["args"] = "DUMP FAILED"
            else:
                a = [u32(ab, 4 * i) for i in range(12)]
                rec["args_raw"] = [hex(v) for v in a]
                rect_p, lib, idx, xoff, yoff, surf = a[0], a[1], a[2], a[3], a[4], a[5]
                rec["arg_map"] = {"arg1_rect": hex(rect_p),
                                  "arg2_lib": hex(lib),
                                  "arg3_shape_index": idx,
                                  "arg4_xoff": xoff,
                                  "arg5_yoff": s32(ab, 0x10),
                                  "arg6_surface": hex(surf)}
                rb = s.dump_mem(rect_p, 0x14, f"{tag}_rect") if 0x1000 < rect_p < 0x1000000 else None
                if rb and len(rb) >= 0x14:
                    rec["row_rect"] = {"surface": hex(u32(rb, 0)),
                                       "x0": s32(rb, 4), "y0": s32(rb, 8),
                                       "x1": s32(rb, 0xc), "y1": s32(rb, 0x10)}
                if lib and 0x1000 < lib < 0x1000000:
                    lb = s.dump_mem(lib, 0x10, f"{tag}_lib")
                    slot = s.dump_mem(lib + 8 + 8 * (idx & 0xFF), 8,
                                      f"{tag}_slot")
                    if lb and slot and len(slot) >= 4:
                        off = u32(slot, 0)
                        geo = lib + off
                        gb = s.dump_mem(geo, 0x18, f"{tag}_geo")
                        rec["geo"] = {"lib_head": [hex(u32(lb, 4 * i))
                                                   for i in range(4)],
                                      "slot_addr": hex(lib + 8 + 8 * (idx & 0xFF)),
                                      "slot_selfrel": off,
                                      "geo_addr": hex(geo)}
                        if gb and len(gb) >= 0x18:
                            rec["geo"].update({
                                "L": s32(gb, 8), "T": s32(gb, 0xc),
                                "R": s32(gb, 0x10), "B": s32(gb, 0x14),
                                "w": s32(gb, 0x10) - s32(gb, 8) + 1,
                                "h": s32(gb, 0x14) - s32(gb, 0xc) + 1,
                                "raw": gb.hex()})
                            x0 = (rec.get("row_rect") or {}).get("x0")
                            if x0 is not None:
                                rec["dest_x_predicted"] = x0 + xoff + s32(gb, 8)
                                rec["art_left_panel_rel"] = (x0 + xoff
                                                             + s32(gb, 8)
                                                             - PANEL_X0)
                if self.widget and 0x1000 < self.widget < 0x10000000:
                    post = s.dump_mem(self.widget + 0x8c0, 0x40,
                                      f"{tag}_wdpost")
                    if post and len(post) >= 0x40:
                        rec["widget_post"] = {
                            "widget": hex(self.widget),
                            "+0x8c9_pitch": u16(post, 0x09),
                            "+0x8fa_painter": hex(u32(post, 0x3a)),
                            "+0x8fa_file_off": hex(u32(post, 0x3a) - P0)
                                if u32(post, 0x3a) > P0 else None}
        rec["widget_addr_known"] = bool(self.widget)
        self.reads.append(rec)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        s.resume_and_rearm(leg)
        return rec

    def bank_loop(self, tag, seconds, cap=6):
        s = self.s
        t_end = time.time() + seconds
        recs = []
        while time.time() < t_end and len(recs) < cap:
            txt = s.pty_new()
            if txt and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                recs.append(self.bank_custom(f"{tag}#{len(recs)}"))
                continue
            time.sleep(1.0)
        s.log(f"BANK-LOOP {tag}: {len(recs)} stops in {seconds}s")
        return recs

    def custom_poll(self, tag, budget=20.0):
        """Replaces Sess.poll_stop ON THE INSTANCE (s.poll_stop =
        self.custom_poll, set in run_phases). Same trigger loop as the base
        version, but stops are banked through bank_custom so the ARG BLOCK /
        geo read is taken. THE NECESSITY IS MEASURED (attempt a1
        dbg-tSHIPLISTCAP1a1-20261219-210753): the paint_blit leg FIRED at
        21:09:36 (eip=0x1f9e08 file=0x3a9b8, eax=0x48a998 edx=0x2e1128
        ebp=0x10000) but it was caught by resume_and_rearm's post-rearm poll,
        which calls Sess.poll_stop -> Sess.bank_stop = registers only. The fire
        happened and the datum was lost. An override on the DbgSession subclass
        is NOT enough: poll_stop is called as s.poll_stop on the L.Sess
        instance, so the substitution must be an instance attribute."""
        s = self.s
        t0 = time.time()
        recs = []
        while time.time() - t0 < budget:
            txt = s.pty_new()
            if txt and any(p.search(txt) for p in s.leg_pats):
                s.log(f"FIRE-CANDIDATE(custom) {tag} "
                      f"after {time.time()-t0:.1f}s")
                time.sleep(1.5)
                s.pty_new()
                recs.append(self.bank_custom(f"{tag}#{len(recs)}"))
                time.sleep(1.0)
                txt2 = s.pty_new()
                if txt2 and any(p.search(txt2) for p in s.leg_pats):
                    continue
            time.sleep(1.0)
        return recs

    # ---- navigation + the armed PLBUILD window ------------------------------
    def planet_view(self):
        """t253 FLEET rowjump into the PLANET/orbital view (t332 S7a)."""
        s = self.s
        if not s.assert_on_map("planet_pre"):
            return False
        im0 = s.grab("map0")
        s.send(["click", "553", "184"])          # FLEET sidebar
        time.sleep(2.5)
        imf = s.grab("fleet")
        rails = s.fleet_open(imf) if imf else 0
        d = s.diff_px(im0, imf) if imf else -1
        s.log(f"NAV fleet diff={d} rails={rails}")
        s.send(["click", "200", "93"])           # row 1 -> its orbital view
        time.sleep(3.0)
        imp = s.grab("planet")
        d2 = s.diff_px(imf, imp) if imp else -1
        s.log(f"NAV planet diff={d2}")
        s.drain_popups()
        # PLANLIST frame check: windows.txt rect 120,120..520,420 — light tan
        # frame lines (F1 colour 116,102,88). Confirms the layout is the
        # windows.txt layout before clicking PLBUILD at (547,57).
        frame = {}
        if imp is not None:
            px = imp.load()
            def tan(p):
                return abs(p[0] - 116) < 40 and abs(p[1] - 102) < 40 \
                    and abs(p[2] - 88) < 40
            frame["top_line"] = sum(1 for x in range(125, 515)
                                    if tan(px[x, 121]))
            frame["bot_line"] = sum(1 for x in range(125, 515)
                                    if tan(px[x, 419]))
            frame["left_line"] = sum(1 for y in range(125, 415)
                                     if tan(px[121, y]))
            frame["right_line"] = sum(1 for y in range(125, 415)
                                      if tan(px[519, y]))
            s.log(f"NAV PLANLIST frame tan-pixel counts {frame}")
        s.probes.append({"probe": "planet-view", "fleet_diff": d,
                         "rails": rails, "planet_diff": d2, "frame": frame})
        return True

    def run_phases(self):
        s = self.s
        out = {}
        # THE FIX (measured need, attempt a1): Sess.resume_and_rearm calls
        # s.poll_stop, and the BASE bank_stop records registers only — a1's
        # paint_blit fire (eip 0x1f9e08 file 0x3a9b8, ebp=0x10000 = scale 1.0)
        # was caught there and its arg block was lost. Substitute the custom
        # poller on the Sess INSTANCE before any leg can fire.
        s.poll_stop = self.custom_poll
        if not self.planet_view():
            out["nav"] = "FAILED"
            return out
        out["nav"] = "ok"
        if not s.arm_census(self.legs):
            out["arm"] = "FAILED"
            return out
        out["arm"] = "ok"
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr}")
        time.sleep(0.5)
        # PLBUILD panel (windows.txt 463,8..632,106 -> centre 547,57) opens the
        # build list: the msg-51 fill handler 0x3aa0a runs (install leg) and the
        # list repaint calls the row painter (blit leg). Fallbacks (553,200)
        # (593,218) are the points t332 measured as PLBUILD hits, tried inside
        # the SAME armed window so no extra BREAK lottery is spent. After each
        # banked stop, ROW CLICKS inside the list (x=300; rows at y=157/232 per
        # the MEASURED pitch 75 from window+0x8c9, first row 120+37) force
        # selection repaints -> more painter calls.
        for i, (cx, cy) in enumerate(((547, 57), (553, 200), (593, 218))):
            s.send(["click", str(cx), str(cy)])
            s.log(f"PLBUILD click #{i} at {(cx, cy)}")
            recs = self.bank_loop(f"plbuild{i}", 75,
                                  cap=6 - len(out.get("stops", [])))
            out.setdefault("stops", []).extend(recs)
            if any(r.get("leg") == "paint_blit" and r.get("geo")
                   for r in out["stops"]):
                break
            for ry in (157, 232, 307):
                s.send(["click", "300", str(ry)])
                s.log(f"row click y={ry}")
                recs = self.bank_loop(f"row{ry}", 40,
                                      cap=6 - len(out.get("stops", [])))
                out.setdefault("stops", []).extend(recs)
                if any(r.get("leg") == "paint_blit" and r.get("geo")
                       for r in out["stops"]):
                    break
            if any(r.get("leg") == "paint_blit" and r.get("geo")
                   for r in out["stops"]):
                break
        s.disarm_run("plbuild")
        im = s.grab("after")
        out["screenshot_after"] = im is not None
        s.persist()
        with open(op.join(s.out, "reads.json"), "w") as fh:
            json.dump(self.reads, fh, indent=1)
        return out


def analyse(run_dir):
    """Print the witness table: geo.L per row + the dest-law prediction vs the
    F2 vendor measurement, and the install witness."""
    p = op.join(run_dir, "reads.json")
    if not op.exists(p):
        print("no reads.json")
        return 1
    reads = json.load(open(p))
    print(f"reads: {len(reads)}")
    for r in reads:
        if r.get("leg") == "install_3b743":
            ins = r.get("install", {})
            print(f"\n[INSTALL {r['tag']}] widget={ins.get('name')!r} "
                  f"magic_ok={ins.get('magic_ok')} "
                  f"addr={ins.get('widget')} (file {ins.get('widget_file_off')})")
            print(f"  painter immediate edx={ins.get('edx_painter')} "
                  f"file={ins.get('edx_painter_file_off')} "
                  f"(expect {ins.get('expect_painter_file_off')})")
            pre = ins.get("pre_install") or {}
            print(f"  PRE-install widget+0x8c9 pitch={pre.get('+0x8c9_pitch')} "
                  f"+0x8fa={pre.get('+0x8fa_painter')} "
                  f"file={pre.get('+0x8fa_file_off')}")
        if r.get("leg") == "paint_blit":
            am = r.get("arg_map") or {}
            geo = r.get("geo") or {}
            rr = r.get("row_rect") or {}
            post = r.get("widget_post") or {}
            print(f"\n[PAINT {r['tag']}] idx={am.get('arg3_shape_index')} "
                  f"lib={am.get('arg2_lib')} xoff={am.get('arg4_xoff')} "
                  f"yoff={am.get('arg5_yoff')} surf={am.get('arg6_surface')}")
            print(f"  row rect {rr}")
            print(f"  geo {geo.get('geo_addr')} slot={geo.get('slot_addr')}"
                  f" selfrel={geo.get('slot_selfrel')} -> "
                  f"L={geo.get('L')} T={geo.get('T')} R={geo.get('R')} "
                  f"B={geo.get('B')} w={geo.get('w')} h={geo.get('h')}")
            print(f"  dest_x predicted={r.get('dest_x_predicted')} "
                  f"panel-rel={r.get('art_left_panel_rel')}")
            if post:
                print(f"  POST-install widget+0x8c9 pitch="
                      f"{post.get('+0x8c9_pitch')} +0x8fa="
                      f"{post.get('+0x8fa_painter')} "
                      f"file={post.get('+0x8fa_file_off')}")
    paints = [r for r in reads if r.get("leg") == "paint_blit" and r.get("geo")]
    print("\nCOMPARE vs the F2 vendor witness (panel-relative guest px):")
    for k, v in MEASURED_ART_LEFT.items():
        print(f"  measured {k:16s} art left {v}")
    for r in paints:
        print(f"  witness  {r['tag']:16s} idx={r['arg_map']['arg3_shape_index']}"
              f" L={r['geo'].get('L')} panel-rel left="
              f"{r.get('art_left_panel_rel')}")
    print(f"\nfile-declared bbox L (planitem): {FILE_BBOX_L} "
          f"ship {FILE_BBOX_L_SHIP}")
    return 0 if paints else 1


def free_display(start=99, tries=6):
    """Pick an X display with NEITHER a lock file nor a socket (t344 pitfall:
    a stale socket without a lock still makes Xvfb fail). Lock owner alive =>
    skip; lock dead and socket stale => report it, do NOT delete (not mine)."""
    for n in range(start, start + tries):
        lock = f"/tmp/.X{n}-lock"
        sock = f"/tmp/.X11-unix/X{n}"
        if op.exists(lock) or op.exists(sock):
            owner = None
            if op.exists(lock):
                try:
                    owner = int(open(lock).read().strip())
                except Exception:
                    owner = None
            alive = bool(owner) and op.exists(f"/proc/{owner}")
            print(f"disp :{n} busy (lock={op.exists(lock)} owner={owner} "
                  f"alive={alive} sock={op.exists(sock)}) — skipped")
            continue
        return str(n)
    return None


def attempt(tag, disp, port):
    ds = Cap1(tag, LEGS, ["planetbuild"], window=75, disp=disp, port=port,
              tl=3000, settle=45, star_max=0, out_prefix="dbg")
    s = ds.s
    run_dir = s.out
    rc = 1
    try:
        s.log(f"{tag} start out={s.out} legs={LEGS}")
        s.launch()
        if s.connect() is None:
            s.log("NEGATIVE: no MCP connection")
            return 1, run_dir
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1, run_dir
        # NO title-arm BREAK. Attempt 1 (20261219-210305) lost the MCP channel
        # outright on a BREAK issued 45 s after spawn at the TITLE screen
        # ("REQ 2 BREAK" logged by the ControlClient, then no PONG — the same
        # failure tSYSSCR9fA-a1 hit 3x). The runs that DID win the lottery
        # (dbg-tSYSSCR9fA-a2, -gA, -gB 2026-12-03) all issued their first
        # BREAK AFTER wait_title + enter_campaign, ~4 min in. Nothing in this
        # session needs the debugger before the planet view, so the first stop
        # is taken by arm_census() in-game (it retries BREAK 3x itself).
        s.log("settling 60s, then title (no title-arm BREAK — see comment)")
        time.sleep(60)
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1, run_dir
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1, run_dir
        time.sleep(10)
        s.log(f"post-load drain closed {s.drain_popups()}")
        rows = s.ring_mem_rows()
        if not rows or not rows[-1].get("recs"):
            s.log("NEGATIVE: ring has no ship records")
            return 1, run_dir
        mem = s.read_mem(rows[-1]["path"])
        import r1_slot as SL
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={hex(B) if B else None} expect {hex(L.EXPECT_BASE)}")
        if B != L.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — armed addresses invalid")
            return 1, run_dir
        s.legs = LEGS
        s.census = True
        s.pay = open(L.R293.PAYLOAD, "rb").read()
        res = ds.run_phases()
        _cnt = {k: (v if isinstance(v, str) else ("true" if v is True else
                  ("false" if v is False else len(v))))
                for k, v in (res or {}).items()}
        s.log(f"PHASES {json.dumps(_cnt)}")
        s.probes.append({"probe": "phases-shape", "counts": _cnt})
        ds.whole_log_census()
        stops = (res or {}).get("stops") or []
        rc = 0 if any(r.get("leg") == "paint_blit" and r.get("geo")
                      for r in stops) else 1
    finally:
        ds.teardown()
    return rc, run_dir


def main():
    rc = D.preflight(LEGS)
    if rc:
        return rc
    final = 1
    run_dir = None
    for att in (1, 2):
        disp = free_display()
        if disp is None:
            print("HARNESS ERROR: no free X display in 99..104")
            return 2
        port = 55997 + att - 1
        if not D.port_free(port):
            print(f"HARNESS ERROR: port {port} busy")
            return 2
        tag = f"{TAG}a{att}"
        print(f"=== ATTEMPT {att} disp=:{disp} port={port} "
              f"{time.strftime('%H:%M:%S')}", flush=True)
        rc, run_dir = attempt(tag, disp, port)
        print(f"attempt {att} rc={rc} run={run_dir}", flush=True)
        final = rc
        if rc == 0:
            break
    print(f"RUN DIR {run_dir}")
    analyse(run_dir)
    return final


if __name__ == "__main__":
    sys.exit(main())
