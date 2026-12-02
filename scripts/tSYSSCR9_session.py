#!/usr/bin/env python3
"""tSYSSCR-8 — SURFACE-PIXEL BPLM WATCHPOINT: who writes the SYSTEM-VIEW
PLANET-LIST ROW-0 sphere core at surface (542,177) = screen (544,184)?

STATIC LAW (docs/re/_wip_tSYSSCR8.md F0-F2): fn 0x2c150..0x2ceb0 holds three
scaled-blit loops (0x2cb72 / 0x2cdcc / 0x2ce9c) with selector 5*[+0x16]+[+0x14]
(planets.shp 5*terrain+size, t427 F1 3rd site) and scale 0x5555=1/3; t5 REFUTED
arming 0x2cdcc as a code leg (zero fires on view entry) -> the pixel watch
names the painter itself. The measured row-0 blob (t338 AND the t7b rig's own
ve_after grab, identical bbox x526..562 y166..202 screen) is a 37x37 warm
terrain sphere; surface = screen-(2,7) (t7b F12 law) -> (542,177). Map-state
value at that surface pixel = 128 (bank-verified t1086 + t377).

PHASES/ARM/FIRE-BANK machinery inherited verbatim from tSYSSCR7 (proven
twice). Storm cap 10. Exit 0 = >=1 non-artifact fire banked with EIP.
"""

import json
import os.path as op
import re
import struct
import sys
import time
import types

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r1_slot as SL                                          # noqa: E402
import r299_leg_session as L                                  # noqa: E402
import r1_dbg_session as D                                    # noqa: E402

P0 = L.P0
EXPECT_BASE = L.EXPECT_BASE
D_SEG = (EXPECT_BASE - 0x88) + 0x82bb0      # = 0x242000
RECTBLK_MEMBER = D_SEG + 0x4850C + 0x88     # member offset of rect block
PX, PY, STRIDE = 569, 254, 640  # t9: row-1 SHIP-ARM right lobe (screen
# (571,261) = surface (569,254); OUTSIDE sphere rect surface {523,243,560,280}
# and both name bands; the t8-a4 ve_after grab shows it COLOURED (56,158,255)
# inside the predicted ship-art box x496..591 y248..289 (F25)).
                                # (blob bbox surface 524..560 x 159..195,
                                # centre (542,177); screen = + (2,7)).
PX2, PY2 = 573, 258  # second probe cluster (inside ship-art right lobe)
FIRE_RE = re.compile(
    r"-\s*([0-9A-Fa-f]{1,2})\s*->\s*([0-9A-Fa-f]{1,2})")


def resolve_pix(mem):
    """-> (pixel_linear, hdr_linear, (pixels_lin, map_value)) or (None, ...).
    LAW (verified on banks t1086-preplay + t438-ring-2200): rect block at
    data:0x4850c = member 0x242000+0x4850c+0x88 holds the SURFACE LINEAR
    0x28a4f8; the PIXELS POINTER is the dword at the surface's FIRST member
    slot (member hdr+0x88) = 0x2f2af8; pixel (x,y) LINEAR = pix + y*640 + x,
    save-member = linear + 0x88."""
    hdr = struct.unpack_from("<I", mem, RECTBLK_MEMBER)[0]
    if not (0x1000 < hdr < len(mem) - 0x88):
        return None, hdr, None
    pix = struct.unpack_from("<I", mem, hdr + 0x88)[0]
    member = pix + 0x88 + PY * STRIDE + PX
    if not (0x88 < member < len(mem)):
        return None, hdr, None
    val = mem[member]
    return pix + PY * STRIDE + PX, hdr, (pix, val)


def classify(eip):
    if eip is None:
        return "no-eip"
    f = eip - P0 if eip > P0 else -1
    if 0x26b34 <= f <= 0x28e6e:
        return "BLOB"
    if 0x2c150 <= f <= 0x2ceb0:
        return "LIST-PAINTER-fn"
    if 0x5c000 <= f <= 0x5e000:
        return "blitter-family"
    if 0x2f784 <= f <= 0x30a60:
        return "text-family"
    if 0 <= f < 0x100000:
        return "payload-other"
    return "outside-payload"


class Wp7(D.DbgSession):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.fire_lin = None
        self.fires = []
        self.artifact = 0
        self.arm_val = None   # live pixel value at arm time (b1 law: when 0,
                              # first '00 -> v' fire is REAL, not artifact)

    # ---------- BPLM arm/disarm ----------
    def arm_wp(self, lin):
        for att in range(3):
            if att:
                self.s.req("EXEC RUN", 15.0)
                time.sleep(4.0)
            if not self.s.do_break():
                self.s.log(f"arm_wp {att}: BREAK lottery lost")
                continue
            cs = self.s.read_reg("cs")
            self.s.csseg = cs or 0x160
            self.s.req("EXEC BPDEL *", 15.0)
            lines, ok, hdr = self.s.req(f"EXEC BPLM {lin:08X}", 15.0)
            self.s.log(f"arm_wp {att}: BPLM {lin:08X} hdr={hdr} lines={lines}")
            lines, ok, hdr = self.s.req("EXEC BPLIST", 10.0)
            armed = [l for l in lines if "BPLM" in l]
            self.s.log(f"arm_wp {att}: BPLIST armed={armed}")
            if len(armed) == 1:
                self.s.req("EXEC RUN", 20.0)
                return True
            self.s.req("EXEC BPDEL *", 15.0)
        return False

    # ---------- fire banking ----------
    def bank_fire(self, tag, flines):
        s = self.s
        import re as _re
        clean = [_re.sub(r"\x1b\[[0-9;]*[A-Za-z]", "", l) for l in flines]
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S"),
               "fire_lines": clean[:4]}
        m = FIRE_RE.search(" ".join(clean))
        if m:
            rec["old"], rec["new"] = int(m.group(1), 16), int(m.group(2), 16)
        regs = {r: s.read_reg(r) for r in
                ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp")}
        rec["regs"] = {k: (hex(v) if v is not None else None)
                       for k, v in regs.items()}
        rec["eip_file_off"] = (regs["eip"] - P0) if (
            regs.get("eip") and regs["eip"] > P0) else None
        rec["klass"] = classify(regs.get("eip"))
        eip = regs.get("eip")
        if eip and P0 < eip < 0x400000:
            cb = s.dump_mem(eip - 16, 32, f"fire{len(self.fires)}_code")
            if cb:
                rec["code_before_eip"] = cb.hex()
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = s.dump_mem(esp, 0x140, f"fire{len(self.fires)}_esp")
            if eb and len(eb) >= 8:
                r0 = struct.unpack_from("<I", eb, 0)[0]
                rec["ret0"] = hex(r0)
                rec["ret0_file_off"] = (r0 & 0xFFFFFF) - P0 \
                    if P0 <= (r0 & 0xFFFFFF) < 0x200000 else None
                # EIP at fire = insn AFTER the store, mid-function: [esp] is
                # junk (a1 law). SCAN the stack for code-range dwords = the
                # real return chain (0x5ceb0/0x5d5a1 take [ebp+8] blit struct).
                chain = []
                for o in range(0, 0x110, 4):
                    v = struct.unpack_from("<I", eb, o)[0]
                    # CODE segment is LINEAR [0x1d4000,0x242000) = P0+[0x14bb0,
                    # 0x82bb0) (OQ-011); file = v - P0 (b1: 0x1d58bf -> 0x1646f
                    # = ret after 'call 0x5e940' in window proc 0x16420). Scan
                    # 0x110 bytes: 0x5d5a1 frame = -240 locals + 6 pushes.
                    if 0x1d4000 <= v < 0x242000:
                        chain.append(hex(v - P0))
                rec["code_stack"] = chain
        ebp = regs.get("ebp")
        if ebp and 0x1000 < ebp < 0x10000000:
            eb2 = s.dump_mem(ebp, 0x40, f"fire{len(self.fires)}_ebp")
            if eb2 and len(eb2) >= 0x20:
                rec["ebp_dwords"] = [hex(x) for x in
                                     struct.unpack_from("<16I", eb2, 0)]
                src = struct.unpack_from("<I", eb2, 8)[0]
                if P0 <= src < P0 + 0x400000:
                    sb = s.dump_mem(src, 0x20, f"fire{len(self.fires)}_src")
                    if sb:
                        rec["blit_struct"] = [hex(x) for x in
                                              struct.unpack_from("<8I", sb, 0)]
        # a3 (F13): at the 0x5d5a1 fire ebp is CLOBBERED by the inner loop
        # (push ebp; mov ebp,[ebp-0xcc]) — frame args are unreachable; the
        # SOURCE PIXEL POINTER esi is live. Dump esi-0x40..esi+0x20: the
        # sprite record header {.., h-1@+4, w-1@+8, sub-rect +8..+14,
        # pixel base} sits before the source pointer (0x5caac/0x61058 law).
        esi = regs.get("esi")
        if esi and 0x10000 < esi < 0x10000000:
            sb2 = s.dump_mem(esi - 0x40, 0x240, f"fire{len(self.fires)}_srchdr")
            if sb2 and len(sb2) >= 0x240:
                rec["src_hdr_dwords"] = [hex(x) for x in
                                         struct.unpack_from("<24I", sb2, 0)]
                rec["src_row_wide"] = list(sb2[0x40:0x220])
                rec["esi_off_in_rec"] = None
                # if a dword in the header window == (esi - k) pixel base,
                # record base = that dword's position; flag candidates:
                cands = []
                for o in range(0, 0x40, 4):
                    v = struct.unpack_from("<I", sb2, o)[0]
                    if v and esi - 0x40 <= v <= esi and (esi - v) >= 8:
                        cands.append({"hdr_off": o, "ptr": hex(v),
                                      "pxoff": esi - v})
                rec["rec_ptr_cands"] = cands
        if self.fire_lin:
            rb = s.dump_mem(self.fire_lin - 33, 66, f"fire{len(self.fires)}_row")
            if rb and len(rb) >= 66:
                rec["row456_522"] = list(rb[0:33])
                rec["row_x489_on"] = list(rb[33:66])
        artifact = (rec.get("old") == 0x00 and self.arm_val != 0
                    and not self.fires)
        rec["artifact"] = artifact
        self.fires.append(rec)
        with open(op.join(s.out, "wp_fires.json"), "w") as fh:
            json.dump(self.fires, fh, indent=1)
        s.log(f"WP-FIRE {tag} old={rec.get('old')} new={rec.get('new')} "
              f"eip={rec['eip_file_off'] and hex(rec['eip_file_off'])} "
              f"klass={rec['klass']} ret0={rec.get('ret0_file_off') and hex(rec['ret0_file_off'])} "
              f"artifact={artifact}")
        s.req("EXEC RUN", 20.0)
        return rec

    def wp_window(self, tag, seconds, cap=10):
        s = self.s
        t_end = time.time() + seconds
        n = 0
        px = getattr(s, "pulse_xy", None)
        n_left = getattr(s, "pulse_clicks", 0) if px is not None else 0
        t_pulse = time.time() + 1.5
        while time.time() < t_end and n < cap:
            txt = s.pty_new()
            if txt and "Memory breakpoint" in txt:
                fl = [l for l in txt.splitlines() if "Memory breakpoint" in l]
                time.sleep(1.0)
                s.pty_new()
                rec = self.bank_fire(f"{tag}#{n}", fl)
                n += 1
                if rec.get("artifact"):
                    self.artifact += 1
                continue
            # stopped-oracle: EXEC answering mid-window means CPU stopped
            if txt is not None and n and not self.artifact:
                pass
            if px is not None and n_left and time.time() >= t_pulse:
                s.log(f"PULSE {tag} at {px}")
                s.send(["click", str(int(px[0])), str(int(px[1]))])
                n_left -= 1
                t_pulse = time.time() + 1.5
                continue
            time.sleep(1.0)
        s.log(f"WP-WINDOW {tag}: {n} fires banked ({seconds}s, cap {cap})")
        return n

    def run_phases(self):
        s = self.s
        res = {}
        # resolve the watch target from THIS session's ring save
        rows = s.ring_mem_rows()
        mem = s.read_mem(rows[-1]["path"]) if rows and rows[-1].get("recs") else None
        if mem is None:
            return {"fail": "no ring mem"}
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={hex(B) if B else None} expect {hex(EXPECT_BASE)}")
        if B != EXPECT_BASE:
            return {"fail": f"base {B and hex(B)} != expect"}
        lin, hdr, pix = resolve_pix(mem)
        if lin is None:
            return {"fail": f"resolve failed hdr={hdr and hex(hdr)}"}
        self.fire_lin = lin
        self.arm_val = pix[1]
        s.log(f"TARGET pixel({PX},{PY}) linear={lin:#x} (hdr={hdr:#x} "
              f"pixels={pix[0]:#x} map-value={pix[1]})")
        if pix[1] != 128:
            s.log(f"WARN: pixel value {pix[1]} != 128 map-fill expectation")
        res["target"] = {"pixel_lin": hex(lin), "hdr": hex(hdr),
                         "pixels": hex(pix[0]), "map_value": pix[1]}
        if not self.arm_wp(lin):
            return {"fail": "arm lottery lost", "target": res["target"]}
        # PHASE 1 mapidle
        res["mapidle_fires"] = self.wp_window("mapidle", 40)
        # PHASE 2 viewentry: star click + pulses
        if not s.assert_on_map("ve_prearm"):
            res["viewentry"] = "not_on_map"
        else:
            s.close_eventwin()
            im0 = s.grab("ve_map")
            cands = self.star_candidates(im0) if im0 is not None else []
            if cands:
                _, xx, yy = cands[0]
                s.pulse_xy = (xx, yy)
                s.pulse_clicks = 4
                s.send(["click", str(int(xx)), str(int(yy))])
                s.log(f"VIEWENTRY star click ({xx},{yy}) + 4 pulses armed")
            res["viewentry_fires"] = self.wp_window("ve", 150)
            s.pulse_xy = None
            s.pulse_clicks = 0
            im1 = s.grab("ve_after")
            res["viewentry_diff"] = s.diff_px(im0, im1) if im1 else -1
            s.log(f"VIEWENTRY screen diff={res['viewentry_diff']}")
        # LIVE SURFACE DUMP at end of viewentry (decisive either way):
        # rect block + header + the disc strip from the LIVE pixel base.
        if s.do_break():
            rb = s.dump_mem(D_SEG + 0x4850C, 0x30, "live_rectblk")
            hdrb = s.dump_mem(hdr, 0xC0, "live_hdr") if hdr else None
            strip = s.dump_mem(pix[0] + 240 * STRIDE + 498, 0xC000,
                               "live_strip") if rb else None
            out = {"rectblk": rb.hex() if rb else None,
                   "hdr": hdrb.hex() if hdrb else None}
            if strip and len(strip) >= 70 * STRIDE:
                rows8 = {str(y): list(strip[(y - 240) * STRIDE + 2:
                                             (y - 240) * STRIDE + 2 + 100])
                         for y in range(240, 315)}
                out["list_strip_y240_314_x500_599"] = rows8
                res["live_strip"] = rows8
            with open(op.join(s.out, "live_surface.json"), "w") as fh:
                json.dump(out, fh, indent=1)
            s.req("EXEC BPDEL *", 15.0)
            s.req("EXEC RUN", 20.0)
            s.log("DISARM done (BPDEL * after live dump)")
        else:
            s.req("EXEC BPDEL *", 15.0)
            s.log("DISARM: BREAK lost, BPDEL * blind, RUN")
            s.req("EXEC RUN", 20.0)
        real = [f for f in self.fires if not f.get("artifact")]
        res["n_fires"] = len(self.fires)
        res["n_artifact"] = self.artifact
        res["n_real"] = len(real)
        res["klasses"] = sorted({f["klass"] for f in real})
        res["eips"] = sorted({hex(f["eip_file_off"]) for f in real
                              if f.get("eip_file_off") is not None})
        res["ret0s"] = sorted({hex(f["ret0_file_off"]) for f in real
                               if f.get("ret0_file_off") is not None})
        return res


def attempt(tag, disp, port, tl, settle):
    ds = Wp7(tag, [], ["wp"], 150, disp, port, tl, settle, 3)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR7 wp-session start out={s.out}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s")
        time.sleep(settle)
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        # t9 ENTRY GATE (2026-12-02 lesson): the title click (318,333) is a
        # LOTTERY, not a law — all five t9 attempts landed on the "Play
        # Tutorial" menu (dark-blue screen passes the orange<0.2 check; the
        # ring check passed on the stale autosave ring t=1086) and every
        # viewentry then had 0 green candidates. Gate on star candidates;
        # Escape + re-click up to 2x; fail fast if still not on the map.
        on_map = False
        for k in range(3):
            time.sleep(settle if k == 0 else 4)
            im = s.grab(f"entry_gate{k}")
            cands = ds.star_candidates(im) if im is not None else []
            if cands:
                s.log(f"ENTRY-GATE ok: {len(cands)} star candidates")
                on_map = True
                break
            s.log(f"ENTRY-GATE miss {k}: not on map (tutorial-menu trap?) "
                  f"— Escape + reclick 318,333")
            s.send(["key", "Escape"])
            time.sleep(2)
            s.send(["click", "318", "333"])
        if not on_map:
            s.log("NEGATIVE: entry gate never reached the map — fail fast")
            return 1
        time.sleep(2)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        res = ds.run_phases()
        s.probes.append({"probe": "phases", "result": res})
        with open(op.join(s.out, "verdict.json"), "w") as fh:
            json.dump(res, fh, indent=1)
        s.log(f"VERDICT {json.dumps(res)}")
        rc = 0 if res.get("n_real", 0) >= 1 else 1
        return rc
    finally:
        ds.teardown()


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tSYSSCR9")
    ap.add_argument("--disp", default="96")
    ap.add_argument("--port", type=int, default=55993)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--attempts", type=int, default=2)
    a = ap.parse_args()
    rc = D.preflight([])
    if rc:
        return rc
    with __import__("socket").socket() as sk:
        sk.setsockopt(__import__("socket").SOL_SOCKET,
                      __import__("socket").SO_REUSEADDR, 1)
        try:
            sk.bind(("127.0.0.1", a.port))
        except OSError:
            print(f"HARNESS ERROR: MCP port {a.port} busy")
            return 2
    for att in range(1, a.attempts + 1):
        print(f"=== attempt {att}/{a.attempts} ===", flush=True)
        rc = attempt(a.tag + f"-a{att}", a.disp, a.port, a.tl, a.settle)
        print(f"attempt {att} rc={rc}", flush=True)
        if rc in (0, 2):
            return rc
    return 1


if __name__ == "__main__":
    sys.exit(main())
