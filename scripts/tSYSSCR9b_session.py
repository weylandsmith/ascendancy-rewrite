#!/usr/bin/env python3
"""tSYSSCR-9B — MULTI-PIXEL BPLM: who writes the ROW-1 OVERLAY CHROME?

t9c-a1 proved the rig (fresh Xvfb, entry gate) and that the single arm pixel
(569,254) sat INSIDE the row-1 planets.shp rec44 sphere footprint (fire chain
0x14c75 -> 0x5ccf9, esi == rec44 EXACT). THIS run arms THREE pixels that the
t9c-a1 live strip proves are OUTSIDE the rec44 opaque mask (F31, computed
against BOTH the law dest (492,212) and the best-fit dest (489,217)):

  A surf (585,281) cluster-2 dense lobe  (ship-art candidate, F26 lobe)
  B surf (581,296) cluster-2 deep tail   (fully outside the rec canvas opaque)
  C surf (505,291) cluster-3 name-text   (idx family 195/201/203 = text)

Row-0 pip strip (screen y205..215) is ZERO-coloured in ve_after -> arm C per
the assignment's own skip rule.

Expected chains (F20/F23/F25): 0x14f28 raw smship blit 0x5caac (non-own),
0x5cf96 translated (own-row team block, ret 0x53ed3), 0x53dd8 pip site,
0x2fb38 text, or 0x14c75 sphere (= footprint model wrong, honest negative).
BPLM x3 (BPLIST==3 gate); ve cap 24. Exit 0 = >=1 non-artifact fire banked.
"""

import json
import os.path as op
import re
import struct
import sys
import time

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
STRIDE = 640
# (name, surface x, surface y) — F31 arm map (docs/re/_wip_tSYSSCR8.md F31)
ARMS = [("A_lobe", 585, 281), ("B_deep", 581, 296), ("C_text", 505, 291)]
FIRE_RE = re.compile(r":\s*([0-9A-Fa-f]{6,8})\s*-\s*([0-9A-Fa-f]{1,2})\s*->\s*([0-9A-Fa-f]{1,2})")


def resolve_pix(mem, px, py):
    """-> (pixel_linear, hdr_linear, (pixels_lin, map_value)) or (None,...).
    LAW: rect block data:0x4850c holds surface linear; pixels pointer = dword
    at surface first-member hdr+0x88; pixel linear = pix + y*640 + x."""
    hdr = struct.unpack_from("<I", mem, RECTBLK_MEMBER)[0]
    if not (0x1000 < hdr < len(mem) - 0x88):
        return None, hdr, None
    pix = struct.unpack_from("<I", mem, hdr + 0x88)[0]
    member = pix + 0x88 + py * STRIDE + px
    if not (0x88 < member < len(mem)):
        return None, hdr, None
    val = mem[member]
    return pix + py * STRIDE + px, hdr, (pix, val)


def classify(eip):
    if eip is None:
        return "no-eip"
    f = eip - P0 if eip > P0 else -1
    if 0x26b34 <= f <= 0x28e6e:
        return "BLOB"
    if 0x14bb0 <= f <= 0x15100:
        return "ROW-PAINTER-fn-0x14bc0"
    if 0x2c150 <= f <= 0x2ceb0:
        return "LIST-PAINTER-fn"
    if 0x53d00 <= f <= 0x53f00:
        return "PIP-fn-0x53dd8/58"
    if 0x5c000 <= f <= 0x5e000:
        return "blitter-family"
    if 0x2f784 <= f <= 0x30a60:
        return "text-family"
    if 0 <= f < 0x100000:
        return "payload-other"
    return "outside-payload"


class Wp(D.DbgSession):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.lin_of = {}      # linear -> arm name
        self.arm_val = {}     # arm name -> live value at arm time
        self.fires = []
        self.artifact = 0

    # ---------- BPLM arm/disarm (multi-pixel) ----------
    def arm_wp(self, lins):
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
            okall = True
            for lin in lins:
                lines, ok, hdr = self.s.req(f"EXEC BPLM {lin:08X}", 15.0)
                self.s.log(f"arm_wp {att}: BPLM {lin:08X} hdr={hdr} "
                           f"lines={lines}")
                okall = okall and ok
            lines, ok, hdr = self.s.req("EXEC BPLIST", 10.0)
            armed = [l for l in lines if "BPLM" in l]
            self.s.log(f"arm_wp {att}: BPLIST armed={armed}")
            if okall and len(armed) == len(lins):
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
            rec["addr"] = int(m.group(1), 16)
            rec["old"], rec["new"] = int(m.group(2), 16), int(m.group(3), 16)
            rec["arm"] = self.lin_of.get(rec.get("addr"), "?")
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
                chain = []
                for o in range(0, 0x110, 4):
                    v = struct.unpack_from("<I", eb, o)[0]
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
        esi = regs.get("esi")
        if esi and 0x10000 < esi < 0x10000000:
            sb2 = s.dump_mem(esi - 0x40, 0x240, f"fire{len(self.fires)}_srchdr")
            if sb2 and len(sb2) >= 0x240:
                rec["src_hdr_dwords"] = [hex(x) for x in
                                         struct.unpack_from("<24I", sb2, 0)]
                rec["src_row_wide"] = list(sb2[0x40:0x220])
                cands = []
                for o in range(0, 0x40, 4):
                    v = struct.unpack_from("<I", sb2, o)[0]
                    if v and esi - 0x40 <= v <= esi and (esi - v) >= 8:
                        cands.append({"hdr_off": o, "ptr": hex(v),
                                      "pxoff": esi - v})
                rec["rec_ptr_cands"] = cands
        lin = rec.get("addr")
        if lin:
            rb = s.dump_mem(lin - 33, 66, f"fire{len(self.fires)}_row")
            if rb and len(rb) >= 66:
                rec["row_before"] = list(rb[0:33])
                rec["row_at_on"] = list(rb[33:66])
        # artifact rule PER ARM: first fire on an arm whose arm-time value was
        # nonzero and whose old==0 is the known map-fill arm artifact.
        nm = rec.get("arm")
        artifact = (rec.get("old") == 0x00
                    and self.arm_val.get(nm) not in (None, 0)
                    and not any(f.get("arm") == nm and
                                not f.get("artifact") for f in self.fires))
        rec["artifact"] = artifact
        self.fires.append(rec)
        with open(op.join(s.out, "wp_fires.json"), "w") as fh:
            json.dump(self.fires, fh, indent=1)
        s.log(f"WP-FIRE {tag} arm={nm} old={rec.get('old')} "
              f"new={rec.get('new')} eip="
              f"{rec['eip_file_off'] and hex(rec['eip_file_off'])} "
              f"klass={rec['klass']} artifact={artifact} "
              f"chain={rec.get('code_stack', [])[:3]}")
        s.req("EXEC RUN", 20.0)
        return rec

    def wp_window(self, tag, seconds, cap=24):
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
        rows = s.ring_mem_rows()
        mem = s.read_mem(rows[-1]["path"]) if rows and rows[-1].get("recs") else None
        if mem is None:
            return {"fail": "no ring mem"}
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={hex(B) if B else None} expect {hex(EXPECT_BASE)}")
        if B != EXPECT_BASE:
            return {"fail": f"base {B and hex(B)} != expect"}
        hdr = None
        lins = []
        for nm, px, py in ARMS:
            lin, hdr, pix = resolve_pix(mem, px, py)
            if lin is None:
                return {"fail": f"resolve failed {nm} hdr={hdr and hex(hdr)}"}
            self.lin_of[lin] = nm
            self.arm_val[nm] = pix[1]
            lins.append(lin)
            res[f"target_{nm}"] = {"px": [px, py], "lin": hex(lin),
                                   "map_value": pix[1]}
            s.log(f"TARGET {nm} ({px},{py}) linear={lin:#x} "
                  f"map-value={pix[1]}")
        res["target_hdr"] = hex(hdr)
        if not self.arm_wp(lins):
            return {"fail": "arm lottery lost", **res}
        # PHASE 1 mapidle
        res["mapidle_fires"] = self.wp_window("mapidle", 30, cap=6)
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
            res["viewentry_fires"] = self.wp_window("ve", 150, cap=24)
            s.pulse_xy = None
            s.pulse_clicks = 0
            im1 = s.grab("ve_after")
            res["viewentry_diff"] = s.diff_px(im0, im1) if im1 else -1
            s.log(f"VIEWENTRY screen diff={res['viewentry_diff']}")
        # LIVE SURFACE DUMP at end of viewentry
        if s.do_break():
            lin0 = next(k for k, v in self.lin_of.items() if v == ARMS[0][0])
            strip = s.dump_mem(lin0 - 19 * STRIDE - 85,
                               0xC000, "live_strip") if hdr else None
            out = {"hdr": res["target_hdr"]}
            if strip and len(strip) >= 70 * STRIDE:
                # strip origin x = 585-85 = 500, y = 281-19 = 262
                rows8 = {str(y): list(strip[(y - 262) * STRIDE:
                                            (y - 262) * STRIDE + 100])
                         for y in range(262, min(262 + len(strip) // STRIDE,
                                                 332))}
                out["list_strip_y262_331_x500_599"] = rows8
                res["live_strip_rows"] = len(rows8)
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
        res["arms_fired"] = sorted({f.get("arm") for f in real})
        res["eips"] = sorted({hex(f["eip_file_off"]) for f in real
                              if f.get("eip_file_off") is not None})
        return res


def attempt(tag, disp, port, tl, settle):
    ds = Wp(tag, [], ["wp"], 150, disp, port, tl, settle, 3)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR9b wp-session start out={s.out}")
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
        # ENTRY GATE (F28/F29 law): fresh display + star-candidate gate.
        on_map = False
        for k in range(3):
            time.sleep(settle if k == 0 else 4)
            im = s.grab(f"entry_gate{k}")
            cands = ds.star_candidates(im) if im is not None else []
            if cands:
                s.log(f"ENTRY-GATE ok: {len(cands)} star candidates")
                on_map = True
                break
            s.log(f"ENTRY-GATE miss {k}: Escape + reclick 318,333")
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
    ap.add_argument("--tag", default="tSYSSCR9b2")
    ap.add_argument("--disp", default="98")
    ap.add_argument("--port", type=int, default=55998)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--attempts", type=int, default=3)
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
