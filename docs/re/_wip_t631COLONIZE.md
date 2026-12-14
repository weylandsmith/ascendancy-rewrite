# t631-COLONIZE — colonization is a PLAYER COMMAND, not an arrival side-effect

Raised by the user 2026-12-14, verbatim:

> I'm concerned about this note: "t631-SHIPORDER d665f08f Ships now move on
> issued orders and colonize on arrival" - the only way to initiate
> colonization of a planet is to click on a ship in orbit around the planet
> that has an available colonizer module, and click "colonize".

## Verdict: the user is right; commit d665f08f shipped a rules violation.

`rewrite/src/game/campaign.cpp` (arrival resolution in `expansionPhase`, the
loop beginning `for (ShipInTransit& sh : fleet_)` at ~line 2764) does:

```
if (owner_[t] < 0 && shipCarriesColonizer(sh)) {
    owner_[t] = sh.owner;
    ... seedColonyBaseColony(t);
    events_.push_back({"owner N colonised <star>"});
}
```

i.e. ANY ordered ship carrying a Colonizer that arrives at an unowned star
settles it automatically, with no player action. That is not the vendor's law.

## Vendor evidence for the user's law

1. **The button exists.** `work/r1/game/static.txt` ids 57-64 are the ship /
   planet command-button labels:
   `"Cancel" "Create Colony" "Abandon" "Build" "Leave Orbit" "Refit"
   "Invade" "Automate"`.
   `"Create Colony"` is id **58** (`static.txt:181`). Colonizing is a button
   press, not an automatic arrival effect.
2. **The colonizer is a deliberate, single-use deployment.**
   `work/r1/game/gizhelp.txt:1398`: "The Colonizer is deployed from orbit and
   can be used only once." A module that is *deployed* and *used up* is an
   action, and the module must still be *available* (the user's wording:
   "an available colonizer module").
   `work/r1/game/ship.txt:329-332` (tutorial): "Colonizers ... allow a ship to
   colonize uninhabited worlds. Each time a world is colonized, the Colonizer
   is used up."
3. **The Colony Report is a consequence popup, not the trigger.**
   `work/r1/game/help.txt:3032` `help colonize` is the post-colonization
   report ("Our empire now contains %d colon%s") with a single `OK` button —
   it reports a completed colonization, it does not perform one.
4. **What the disassembly actually proves.** The `0x41cf9` transport-arrival
   branch (`0x41d5e` pop := 2, `0x41d64` owner store, `0x41d7b` CB picker) is
   the SETTLEMENT RESOLUTION code — it is what runs when a colonization is
   carried out (whether by an AI transport or by the player's issued command).
   d665f08f read it as "arrival with a colonizer claims", which conflates the
   resolver with the trigger. The type gate `type==3` proves transports settle;
   it says nothing about the player having to confirm. Treat the resolver as
   correct and the TRIGGER as the defect.

## Port gap that goes with it

`rewrite/src/ui/planetwin.h:175` already declares the vendor button enum
(`kPbCreateColony = 52`, `kPbLeaveOrbit = 55`, `kPbInvade = 57` — note the
port's enum is offset by 5 from the static-string ids above), but
`planetwin.cpp:134 popupButtonIds()` never emits `kPbCreateColony`: the
`cellItem == 0x17` (ship) branch pushes **no** buttons at all except the
trailing `kPbCancel` at `planetwin.cpp:159`. So the port has no Create Colony
affordance anywhere — which is why the arrival auto-claim was written: with no
button, arrival was the only reachable path.

## Fix shape (for the implementing iteration — derive, don't guess)

1. **Remove the auto-claim** from arrival resolution: an arrival lands the
   ship in orbit; ownership changes only through the explicit command path.
2. **Add the ship-popup command set** for an orbiting ship over an UNOWNED
   planet when the ship carries an unused Colonizer: `Create Colony`
   (`kPbCreateColony`). Derive the exact button list, order and rects from the
   vendor popup builder the `popupButtonIds` comments already cite
   (0x3d506 / 0x3d550 / 0x3d591 family in the planet-window handler) — the
   ship branch (`cellItem == 0x17`) needs its own disasm pass; the current
   code simply skips it.
3. **Consume the Colonizer** on a successful colonization (single use, per
   gizhelp) and drop the ship's transport predicate afterwards.
4. **Keep the Colony Report popup** (`help colonize`) as the confirmation the
   player gets after pressing the button.
5. **Re-pin**: the existing pins `shiporder_colonizer_claims_unowned_star_t631`
   (P1) and its P2 sibling in `rewrite/tests/test_shiporder_t631.cpp` pin the
   WRONG law (P1 asserts arrival claims). They must be rewritten to assert:
   arrival-with-colonizer does NOT claim; command-with-colonizer DOES claim
   and consumes the module; command without a colonizer does nothing.
   Mutation-verify the new pins.
6. CHANGELOG line (player-facing): colonization now requires the Create Colony
   command.

## Also affected

`t631-FREEPLANET` (free planets after Advanced Chemistry / Spacetime Surfing)
is a SEPARATE defect — no research-completion grant site exists in the port
(grep of `rewrite/src/game` finds none), so that one is still open on its own
merits. Do not "fix" it by assuming it was this auto-claim: the user saw
planets in ADJACENT systems, and an ordered march to an adjacent system with a
colonizer WOULD have auto-claimed there too, so this defect is a plausible
co-cause — but research completion must still be proven inert.
