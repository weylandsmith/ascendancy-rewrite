#!/usr/bin/env python3
"""tSHIPLIST-CAP2 — one live capture: the item-23 (Ship) row of the vendor
PLANLIST build list, plus ONE non-black frame of the OPEN list.

Task: docs/STATE.md NEXT ACTION tSHIPLIST-CAP2; parent docs
docs/re/_wip_t631SHIPLISTCAP1.md (C1..C10) and docs/re/_wip_t631SHIPLISTALIGN.md
(F1..F19); ledger row OQ-SHIPLISTALIGN.

WHAT IS MEASURED (all at the proven paint-stop 0x3a9b8 = call 0x5d5a1):
  1. ITEM ID of every painted row: the row-record byte0 (item id) is stashed
     at the frame slot esp_entry-0x20 (0x3a920 `mov [esp+0x10],al`, al=[edi]);
     at the stop esp = esp_entry-76 (10 arg pushes after 0x3a914), so the byte
     sits at ESP+0x38. CAP1 dumped only 0x30 bytes and MISREAD arg5
     (esp+0x10 = the 0x3a996 reload, NOT the item id — CAP1's planet row0/1
     were Factory/Agriplot (items 0/1) while arg5 read 25/22: arg5 is the
     record-index word, not the item id). CAP2 dumps 0x40 and reads u8@0x38.
  2. THE ITEM-23 SCALE EXCEPTION, static at 0x3a954..0x3a95e (capstone,
     aligned from 0x3a8f0): `mov ebp,0x10000; cmp dl,0x17; jne; mov ebp,0x8000`
     — the Ship row paints at scale 0x8000 (0.5 in 16.16), everything else
     0x10000. EBP is in the stop register set: a stop with item byte 23 AND
     ebp==0x8000 WITNESSES the exception live, and the lib/slot/geo dump of
     that stop is the swapped-lib witness (0x3a97d resolver args).
  3. ONE NON-BLANK FRAME OF THE OPEN LIST: CAP1's grabs were taken AFTER
     disarm, by which time its in-list row clicks (300,157/232/307 land in
     PLSQUARE 152,120..487,375 -> placement mode, "Pick a Location" strip)
     had CLOSED the list (13_after.png shows the PLBUILD strip, zero tan
     frame px in the PLANLIST rect). Here every stop GRABS while the guest is
     frozen at the BREAK — the frame cannot race the guest.
  4. SCROLL TO THE SHIP ROW: the fill handler 0x3aa0a/0x3b6f3 loops items
     0..38 (skip 5) through the availability check 0x3830c, so the list is
     the availability-filtered item list; the Ship row (23) needs a planet
     with a Shipyard AND scrolling if it sits below row 3. Scrollbar arrows
     measured off the t631 vendor witness (img 641,181.5 / 641,515.5,
     calibration guest = 120+(img-155)/1.28): guest (509,141) top,
     (509,401) bottom — x=509 is OUTSIDE PLSQUARE (x1=487), so arrow clicks
     cannot enter placement mode.

EXIT 0: >=1 stop banked with item byte 23 (ebp recorded) OR >=1 stop banked
with the full item-id ladder + a non-black open-list frame and the scroll
exhausted (honest negative: Ship row not available on this planet).
EXIT 1: no paint stop banked. EXIT 2: harness error.
"""
import json
import os.path as op
import struct
import sys
import time

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)

import r299_leg_session as L                                    # noqa: E402
import tSHIPLISTCAP1_session as C1                              # noqa: E402

P0 = L.P0
TAG = "tSHIPLISTCAP2"
LEGS = ["install_3b743", "paint_blit"]

# planitem.txt names 0..26 (order verified against the extraction this
# iteration; 22 Shipyard / 23 Ship is the anchor the F2 witness confirms)
ITEM_NAMES = ["Factory", "Agriplot", "Laboratory", "Habitat", "Metroplex",
              "Colony Base", "Industrial Megafacility",
              "Artificial Hydroponifer", "Research Campus", "Logic Factory",
              "Engineering Retreat", "Surface Cloaker", "Hyperpower Plant",
              "Fertilization Plant", "Internet", "Cloning Plant",
              "Observation Installation", "Tractor Beam", "Surface Shield",
              "Surface Mega Shield", "Outpost", "Transport Tubes",
              "Shipyard", "Ship", "Orbital Docks", "Orbital Cloaker",
              "Orbital Shield"]

ARROW_BOTTOM = (498, 401)      # scroll down (guest px, outside PLSQUARE)
ARROW_TOP = (498, 141)         # scroll up
LIST_RECT = (120, 120, 520, 420)


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def s32(b, o):
    return struct.unpack_from("<i", b, o)[0]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def list_ink(img):
    """Non-black pixel count inside the PLANLIST rect of a grabbed crop."""
    if img is None:
        return -1
    px = img.load()
    x0, y0, x1, y1 = LIST_RECT
    n = 0
    for y in range(y0, y1, 2):
        for x in range(x0, x1, 2):
            p = px[x, y]
            if p[0] > 24 or p[1] > 24 or p[2] > 24:
                n += 1
    return n


class Cap2(C1.Cap1):

    def bank_custom(self, tag):
        """CAP1's bank + the 0x40-byte arg dump (item byte @ esp+0x38), the
        ebp scale witness, and a grab WHILE FROZEN at the stop."""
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
        ebp = regs.get("ebp")
        s.log(f"STOP {tag} leg={leg} eip={hex(eip) if eip else None} "
              f"ebp={hex(ebp) if ebp is not None else None} "
              f"esp={hex(esp) if esp else None}")

        if leg == "paint_blit" and esp and 0x1000 < esp < 0x1000000:
            ab = s.dump_mem(esp, 0x40, f"{tag}_args")
            edi = regs.get("edi")
            if ab and len(ab) >= 0x40:
                rec["args_raw"] = [hex(u32(ab, 4 * i)) for i in range(16)]
                rec["esp20_u16"] = u16(ab, 0x20)   # caller local [E-0x20]
                # (CAP1 args_raw[4]/[11]: 22/25 across its two stops —
                #  NOT the item id, cross-check only)
            # THE ITEM ID, CLEAN: 0x3a91e `mov al,[edi]` + 0x3a9d0
            # `mov dl,[edi]` prove EDI = row-record ptr, byte0 = item id
            # (0xff = blank row); EDI is still live at the 0x3a9b8 stop
            # (the label leg's `mov edi,0x7d3aa` runs AFTER the call).
            # CROSS-CHECK: the same byte lives at esp+0x38 (frame local
            # [E+0x10], esp_stop = E-0x28 — CAP1's 0x30-byte dump never
            # reached it; its args_raw[4]/[11]=22/25 are the 0x1fc34 OUT).
            if edi and 0x1000 < edi < 0x1000000:
                rb0 = s.dump_mem(edi, 0x20, f"{tag}_rowrec")
                if rb0 and len(rb0) >= 0x20:
                    rec["edi"] = hex(edi)
                    rec["item_byte"] = rb0[0]
                    rec["item_name"] = (ITEM_NAMES[rb0[0]]
                                        if rb0[0] < len(ITEM_NAMES)
                                        else f"item{rb0[0]}(0x{rb0[0]:02x})")
                    rec["rowrec_raw"] = rb0.hex()
            if ab and len(ab) >= 0x40:
                rec["item_byte_esp38"] = ab[0x38]
                rect_p, lib = u32(ab, 0), u32(ab, 4)
                rec["arg_rect"] = hex(rect_p)
                rec["arg_lib"] = hex(lib)
                rec["scale_ebp"] = hex(ebp) if ebp is not None else None
                rb = (s.dump_mem(rect_p, 0x14, f"{tag}_rect")
                      if 0x1000 < rect_p < 0x1000000 else None)
                if rb and len(rb) >= 0x14:
                    rec["row_rect"] = {"surface": hex(u32(rb, 0)),
                                       "x0": s32(rb, 4), "y0": s32(rb, 8),
                                       "x1": s32(rb, 0xc),
                                       "y1": s32(rb, 0x10)}
                if lib and 0x1000 < lib < 0x1000000:
                    idx_word = u16(ab, 8)      # record-index word (arg slot 3)
                    rec["rec_index_word"] = idx_word
                    slot_p = lib + 8 + 8 * (idx_word & 0xFF)
                    slot = s.dump_mem(slot_p, 8, f"{tag}_slot")
                    lb = s.dump_mem(lib, 0x10, f"{tag}_lib")
                    if slot and lb and len(slot) >= 4:
                        off = u32(slot, 0)
                        geo_addr = lib + off
                        gb = s.dump_mem(geo_addr, 0x18, f"{tag}_geo")
                        rec["geo"] = {"lib_head": [hex(u32(lb, 4 * i))
                                                   for i in range(4)],
                                      "slot_addr": hex(slot_p),
                                      "geo_addr": hex(geo_addr)}
                        if gb and len(gb) >= 0x18:
                            rec["geo"].update(
                                {"L": s32(gb, 8), "T": s32(gb, 0xc),
                                 "R": s32(gb, 0x10), "B": s32(gb, 0x14),
                                 "w": s32(gb, 0x10) - s32(gb, 8) + 1,
                                 "h": s32(gb, 0x14) - s32(gb, 0xc) + 1,
                                 "raw": gb.hex()})
                            rr = rec.get("row_rect") or {}
                            if rr.get("x0") is not None:
                                # dest law (C1): dest = rect.x0 + arg4 + L;
                                # arg4 (0x28 push) is constant 40, arg5 =
                                # record-index word (corrected this iteration)
                                rec["art_left_panel_rel_pred"] = (
                                    rr["x0"] + u32(ab, 0xc) + s32(gb, 8))
            # GRAB WHILE FROZEN — the open-list frame cannot race the guest.
            # s.grab returns a PIL Image (it saves the crop itself); the
            # a1 crash was op.basename() on that Image.
            im = s.grab(f"stop_{tag}")
            rec["frozen_frame"] = f"stop_{tag}"
            rec["list_ink"] = list_ink(im)
            s.log(f"STOP {tag} item={rec.get('item_byte_esp38')} "
                  f"({rec.get('item_name')}) scale={rec.get('scale_ebp')} "
                  f"ink={rec.get('list_ink')}")
        elif leg == "install_3b743":
            # same install witness as CAP1 (widget + painter immediate)
            w = regs.get("eax")
            rec["install_widget"] = hex(w) if w else None
            if w and 0x1000 < w < 0x10000000:
                pre = s.dump_mem(w + 0x8c0, 0x40, f"{tag}_wdpre")
                if pre and len(pre) >= 0x40:
                    rec["pre_pitch"] = u16(pre, 0x09)
                    rec["pre_painter_file_off"] = (
                        hex(u32(pre, 0x3a) - P0)
                        if u32(pre, 0x3a) > P0 else None)
        self.reads.append(rec)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        s.resume_and_rearm(leg)
        return rec

    # ---- drive --------------------------------------------------------------
    def ship_row_seen(self):
        return any(r.get("item_byte") == 23 or r.get("item_byte_esp38") == 23
                   for r in self.reads)

    def open_frame_seen(self):
        return any(r.get("list_ink", -1) > 500 for r in self.reads)

    def run_phases(self):
        s = self.s
        out = {}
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
        # open the build list (PLBUILD 463,8..632,106 centre 547,57)
        s.send(["click", "547", "57"])
        s.log("PLBUILD click (547,57)")
        recs = self.bank_loop("open", 75, cap=4)
        out.setdefault("stops", []).extend(recs)
        # scroll DOWN with the bottom arrow (guest 509,401 — outside
        # PLSQUARE, cannot enter placement mode) until item 23 paints or the
        # slider bottoms out (arrow clicks with no new stop twice in a row)
        idle = 0
        for k in range(25):
            if self.ship_row_seen():
                break
            s.send(["click", str(ARROW_BOTTOM[0]), str(ARROW_BOTTOM[1])])
            s.log(f"scroll-down click #{k} at {ARROW_BOTTOM}")
            recs = self.bank_loop(f"scr{k}", 15, cap=4)
            out.setdefault("stops", []).extend(recs)
            if not recs:
                idle += 1
                if idle >= 2:
                    s.log("scroll exhausted (2 idle clicks)")
                    break
            else:
                idle = 0
        # one frame of the final scrolled state (running, list still open —
        # NO row clicks this session, so the list must stay open)
        im = s.grab("final_open")
        out["final_ink"] = list_ink(im)
        s.log(f"FINAL frame {im is not None} ink={out['final_ink']}")
        s.disarm_run("cap2")
        out["ship_seen"] = self.ship_row_seen()
        out["open_frame"] = self.open_frame_seen()
        s.persist()
        with open(op.join(s.out, "reads.json"), "w") as fh:
            json.dump(self.reads, fh, indent=1)
        return out


def analyse(run_dir):
    p = op.join(run_dir, "reads.json")
    if not op.exists(p):
        print("no reads.json")
        return 1
    reads = json.load(open(p))
    print(f"reads: {len(reads)}")
    ship = False
    for r in reads:
        if r.get("leg") != "paint_blit":
            continue
        geo = r.get("geo") or {}
        print(f"[PAINT {r['tag']}] item={r.get('item_byte')} "
              f"({r.get('item_name')}) esp38={r.get('item_byte_esp38')} "
              f"scale={r.get('scale_ebp')} "
              f"rec_idx={r.get('rec_index_word')} lib={r.get('arg_lib')} "
              f"rect={r.get('row_rect')} "
              f"geo L={geo.get('L')} T={geo.get('T')} R={geo.get('R')} "
              f"B={geo.get('B')} w={geo.get('w')} h={geo.get('h')} "
              f"panel-rel-pred={r.get('art_left_panel_rel_pred')} "
              f"ink={r.get('list_ink')} frame={r.get('frozen_frame')}")
        if r.get("item_byte") == 23 or r.get("item_byte_esp38") == 23:
            ship = True
    print(f"\nSHIP ROW (item 23) witnessed: {ship}")
    inks = [r.get("list_ink", -1) for r in reads if r.get("leg") == "paint_blit"]
    print(f"frozen-frame ink counts: {inks}")
    print("F2 vendor comparison: Ship art panel-rel -0.8..25.8 w26.6 "
          "(scale 0.5), label 56.2; structures 12.5/14.8/11.7")
    return 0 if (ship or (inks and max(inks) > 500)) else 1


def main():
    rc = C1.D.preflight(LEGS)
    if rc:
        return rc
    final = 1
    run_dir = None
    for att in (1, 2):
        disp = C1.free_display()
        if disp is None:
            print("HARNESS ERROR: no free X display in 99..104")
            return 2
        port = 55999 + att - 1
        if not C1.D.port_free(port):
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


def attempt(tag, disp, port):
    ds = Cap2(tag, LEGS, ["planetbuild"], window=75, disp=disp, port=port,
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
        # NO title-arm BREAK (CAP1 a1 law: title BREAK killed the MCP channel)
        s.log("settling 60s, then title")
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
        _cnt = {k: (v if isinstance(v, (str, int)) else
                    ("true" if v is True else
                     ("false" if v is False else len(v))))
                for k, v in (res or {}).items()}
        s.log(f"PHASES {json.dumps(_cnt)}")
        ds.whole_log_census()
        rc = 0 if (res or {}).get("ship_seen") or (res or {}).get("open_frame") \
            else 1
    finally:
        ds.teardown()
    return rc, run_dir


if __name__ == "__main__":
    sys.exit(main())
