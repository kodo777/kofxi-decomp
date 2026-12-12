# Hit, guard, KO, dizzy and guard-crush reactions (evidence for the 2026-12-12 renames)

The functions at 0x180130-0x180740 and 0x187A20-0x187CE0, and 0x33AB40, were named as an "activation" family (actor_*Activation*,
practice_applyActivationGaugeMode, actor_*GaugeS0c/S0e*). The evidence below shows they are the hit/guard reaction code; they were renamed
from it (table "Names"). Air guard (+0x530 bit 0x800): **not checked yet** (runtime check 1 below; the static evidence is consistent but
not conclusive). Old names in this text are the ones the evidence was gathered under.

Flow per frame: `actor_checkInterrupts` (0x181AC0) → `actor_checkActivationRequests` (0x180740) → … → `actor_getActivationMove` (0x180640)
→ guard resolution (0x180190) or hit-reaction pick (0x1802A0). Contact record = actor +0x520 (type byte at +0xC); attacker = actor +0x518.

## Status bits at actor +0x4F0 (field `activationReqBits`), from their only setters
| bit | set by | when | meaning |
|---|---|---|---|
| 0x80 | `actor_applyHealthDelta` 0x1870E0 (src/fun_001870e0.c:59) | member health reaches 0; also counts the KO (`side_countKoByType`) | **KO** |
| 0x40 | `actor_applyGaugeS0cDelta` 0x187A20 | member gauge s0c drops below 0 (not while KO'd) | **dizzy** (Mad Gear RE independently: +0x4F0 bit 0x40 = dizzy) |
| 0x20 | `actor_applyGaugeS0eDelta` 0x187C20 | member gauge s0e drops below 0, only while +0x494 bit 0x200 | **guard crush** |

So member `s0c` = stun gauge, `s0e` = guard gauge (both refilled to 0x70 by 0x180740 when the state starts).

## 0x180740 `actor_checkActivationRequests` handles exactly those three states
- 0x80: if the team's health sum is 0 → `g_1d4d918 |= 0x80` (round over); event 0x106 to the opponent, sound 0x2FF, KO move (0x12D/0x12E airborne, 0x142, or the contact's reaction).
- 0x40: stun gauge refilled (0x70), timer +0x582 = 300, decremented by 4 per pad press (`pad_getSlotInput`), cleared at < 0 → **dizzy with mash-out**.
- 0x20: guard gauge refilled (0x70), side flag 1, move 0x124 / 0x142, spark event 0x101 at the hit position → **guard crush**.

## Guard vs hit (0x180640 → 0x180190 / 0x1802A0)
- Contact types 0x1C/0x1D/0x1E (28–30) go to `actor_resolveGuardContact`:
  - 0x1C standing guard fails against a low attack (attacker +0x280 bit 0x80);
  - 0x1D crouching guard fails against an overhead (bit 0x40);
  - a failed guard becomes type 2 (hit); a held one sets +0x530 bit 0x400;
  - 0x1E always holds and sets bit 0x800 (air guard, most likely).
- Then, unless +0x530 has 0x400/0x800 (the guard held), `actor_pickActivationMove` picks the **hit reaction** from `g_9bb840`:
  - 0x3C shorts per attack class (contact +1, 0x20..0x6F);
  - +15 per hit level (from `practice_forceCounterHitType`), +5 when KO, +4 when dizzy, +2 / +1 from stance bits.
- `actor_isActivationUsable` 0x180230 is the same 28/29/30 test as a predicate (1 = the guard holds), used by the partner/bullet contact handlers.
- `actor_applyActivationFlags` 0x180130: +0x530 bit 0x400 → +0x494 |= 0x1600, bit 0x800 → |= 0x1A00. 0x200 is the "guarding" bit that 0x187C20 requires before it damages the guard gauge.

## practice_applyActivationGaugeMode 0x33AB40 is the practice GUARD option
- It reads `g_practice.o4`, which the practice menu draws as `g_3d2ab0[o4]` (src/fun_00338b80.c:103).
- The labels (ELF 0x3D2AB0, 20-byte entries) are: OFF, GUARD, 1HIT-GUARD, CRASH, DOWN, F-GC, B-GC, S-SHIFT.
- o4 == 2 (1HIT-GUARD) arms the 60-frame timer `g_1dde8d8`.
- o4 == 3 (CRASH) sets the dummy's guard gauge to −1. `actor_regenGaugeS0e` also pins it at −1 for o4 == 3, so the next blocked hit crushes.

## Names (applied 2026-12-12; old -> new)
| addr | old | new | conf |
|---|---|---|---|
| 0x180130 | actor_applyActivationFlags | actor_applyGuardStunFlags | likely |
| 0x180230 | actor_isActivationUsable | actor_guardHolds | likely |
| 0x1802A0 | actor_pickActivationMove | actor_pickHitReactionMove | likely |
| 0x180640 | actor_getActivationMove | actor_getContactReactionMove | likely |
| 0x180740 | actor_checkActivationRequests | actor_checkKoDizzyGuardCrush | likely |
| 0x33AB40 | practice_applyActivationGaugeMode | practice_applyGuardOption | likely |
| 0x187A20 | actor_applyGaugeS0cDelta | actor_applyStunDamage | likely |
| 0x187C20 | actor_applyGaugeS0eDelta | actor_applyGuardGaugeDamage | likely |
| 0x187CE0 | actor_regenGaugeS0e | actor_regenGuardGauge | likely |
| 0x9BB840 | g_9bb840 | g_hitReactionTable | guess |
| field +0x4F0 | activationReqBits | koDizzyCrushBits (0x80 KO, 0x40 dizzy, 0x20 guard crush) | likely |
| member +0x0C / +0x0E | s0c / s0e | stunGauge / guardGauge | likely |
| field +0x280 | activationFlags | attackHeightFlags (0x80 low, 0x40 overhead) | likely |
| field +0x582 | timedModeTimer | dizzyTimer | likely |
| 0x187B50 | actor_regenGaugeS0c | actor_regenStunGauge | likely |
Unchanged: 0x180170 actor_clearContactRequests, 0x180190 actor_resolveGuardContact, 0x1806C0 actor_initDefaultContact.
The desc comments of all of these, and of the caller 0x181AC0, were reworded to match.

## Static evidence on air guard (inconclusive)
- `actor_checkContactType1` 0x1810E0 also sets +0x530 bit 0x800 (its guard case 3; cases 1-2 set 0x400).
- The 0x800 path skips the turn-around and the guard spark (event 0x101), and calls `FUN_0018c780(o, 2)` instead of mode 1.
- Contact type 0x1E always holds against lows and overheads, which fits an air guard.

## Left open → PCSX2 breakpoints (debugger, practice mode, P2 dummy)
1. **Air guard = +0x530 bit 0x800.** Break at 0x180214 (the `sw` of `|= 0x800`; the 0x400 stores are 0x1801E8 standing and 0x180208 crouching), dummy GUARD=GUARD, jump at it with a jumping attack while it jumps.
   It should hit only for air-blocked hits; standing/crouching blocks should stop at 0x1801E8 / 0x180208 instead.
2. **Guard crush path.** GUARD=CRASH, attack the guarding dummy once. Expected order:
   - break at 0x187CD0 (the `sb` of `|= 0x20` in 0x187C20) first;
   - then the 0x20 branch of 0x180740 (`li 0x124` / `0x142`);
   - with a guard-crush spark and animation on screen.
3. **Dizzy.** GUARD=OFF, combo until the dummy is dizzy. Expected:
   - 0x187B0C (the `sb` of `|= 0x40` in 0x187A20) fires;
   - +0x582 starts at 300 and drops by 4 per P2 button press.
4. **Hit-reaction index.** Break at 0x1802A0's table loads (`lh` from 0x9BB840) for a light/heavy, standing/crouching, normal/counter hit; log `idx`.
   This names the +15 levels and the +2/+1 stance bits.
5. **1HIT-GUARD.** GUARD=1HIT-GUARD: watch 0x1DDE8D8 become 60 after the first hit, then the dummy guards while it counts down.
Only 1 is needed for the names above; 2–5 would confirm the details for the desc comments.
