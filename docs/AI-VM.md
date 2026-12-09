# CPU AI script VM

The computer player (prefix `com_`, code 0x13B890-0x1419FF plus the data accessors at 0x18DAD0-0x18DD5F) runs one-byte
behaviour scripts. Each frame it either picks a new script for the opponent's current move, or steps the current one. Ops
press virtual pad input, wait, or test conditions. This file describes how it works. Everything here comes from the matched C in
src/ (the near-misses in nonmatching/ where noted) and the data in orig/SLPS_256.60. The names marked *(inferred)* are
interpretations; they are not proven.

## The handler tables (and the "177 entries")

There are three function tables of 20 entries each, indexed by **opcode group** (not by opcode):

| Table | Address | Called as | Role |
|---|---|---|---|
| `g_comOpStart` | 0x35DCC0 | `start(n, actor)` (com_startScriptOp, com_prestartNextAction) | sets up or keeps feeding the op's input |
| `g_comOpDone` | 0x35DD10 | `done(group, n, actor)` (com_checkScriptOpDone) | returns 0 = stay on this op, 1 = advance and stop for this frame, 2 = advance and run the next op in the same frame |
| `g_comOpCond` | 0x35DD60 | `cond(n, actor)` (com_checkCondOpDone, com_findNextActionOp) | condition test, 1 = pass; `com_startNopOp` for groups that are not conditions |

The run of non-zero code pointers that starts at 0x35DD60 is 177 words long. Only the first 20 are `g_comOpCond`. The other 157,
from 0x35DDB0, are `g_opTable`. That is a different VM: the 16-bit **object / animation script** of fighters, bullets and effects
(the `bullet_cmd*` handlers, run by FUN_00141cf0). See "Not part of this VM" at the end. Three zero words follow at 0x35E024,
then `g_fnTable_35e030`.

## Instruction format

- A script is a byte string ending in **0xFF**. There are no inline operands: each byte is one complete instruction.
- `com_getScriptOpGroup(b)` finds the group: the first g with `b <= g_comOpGroupLast[g]` (0x3DCB70, 20 ints: the last opcode of
  each group).
- `com_getScriptOpIndex(b, g)` gives the operand: `b - (g_comOpGroupLast[g-1] + 1)`, or `b` itself for group 0.
- `g_3dcb6c` is the same array seen 4 bytes early, so that `[g]` reads entry g-1.
- `com_isScriptOpInGroup(b, g)` (0x13E750) tests whether byte b is in group g.

| Group | Bytes | Count | start | done | cond | Kind |
|---|---|---|---|---|---|---|
| 0 | 0x00-0x09 | 10 | com_startStanceOp | com_checkMoveOpDone | - | input: stand / crouch |
| 1 | 0x0A-0x0F | 6 | com_applyGuardInput | com_checkTimedOpDone | - | input: guard |
| 2 | 0x10-0x23 | 20 | com_startMoveOp | com_checkMoveOpDone | - | input: walk / run / backstep |
| 3 | 0x24-0x2F | 12 | com_startJumpOp | com_checkJumpOpDone | - | input: jumps |
| 4 | 0x30-0x3E | 15 | com_startComboOp | com_checkInputOpDone | - | input: rolls, throws, button pairs |
| 5 | 0x3F-0x49 | 11 | com_startButtonOp | com_checkInputOpDone | - | input: single button |
| 6 | 0x4A-0x4F | 6 | com_startRangeWaitOp | com_checkRangeOpDone | - | wait: until a distance is reached |
| 7 | 0x50-0x79 | 42 | com_startWaitOp | com_checkTimedOpDone | - | wait: frames |
| 8 | 0x7A-0x7F | 6 | com_startNopOp | com_checkStateWaitOpDone | com_checkActorStateCond | wait: until own actor state |
| 9 | 0x80-0xAF | 48 | com_startCommandOp | com_checkInputOpDone | - | input: character command (special moves) |
| 10 | 0xB0-0xBF | 16 | com_startRandomOp | com_checkInputOpDone | - | input: weighted random action |
| 11 | 0xC0-0xC1 | 2 | nop | com_checkCondOpDone | com_checkMemberValueCond | condition |
| 12 | 0xC2-0xC8 | 7 | nop | com_checkCondOpDone | com_checkRandomCond | condition |
| 13 | 0xC9-0xD0 | 8 | nop | com_checkCondOpDone | com_checkHealthCond | condition |
| 14 | 0xD1-0xD7 | 7 | nop | com_checkCondOpDone | com_checkGaugeCond | condition |
| 15 | 0xD8-0xE5 | 14 | nop | com_checkCondOpDone | com_checkMemberCountCond | condition |
| 16 | 0xE6-0xED | 8 | nop | com_checkSituationOpDone | com_checkSituationFlagCond | condition |
| 17 | 0xEE-0xF2 | 5 | nop | com_checkCondOpDone | com_checkTimeCond | condition |
| 18 | 0xF3-0xFD | 11 | nop | com_checkCondOpDone | com_checkScriptFlagToggle | condition |
| 19 | 0xFE-0xFF | 2 | nop | com_checkEndOpDone | - | 0xFE skip, 0xFF end |

Group 19's done handler `com_checkEndOpDone(group, n, actor)` returns 2 for 0xFE, which makes it a no-op the script steps over.
For 0xFF it returns 0, so the script stays at its end until com_update selects a new one.

**There are no jump or branch opcodes.** The script runs straight through, and control flow comes from three mechanisms:
- **Abort:** a failed condition, or an end mode of 2 or 4 (groups 0 and 2), clears the script pointer. com_update then chooses a
  new script.
- **Replay:** wait ops re-run the last action op that came before them (see group 7).
- **Lookahead:** an input op that is still running can start the next action op early, as a cancel (see "Lookahead").

"Jump" in this file means the fighter's jump, group 3.

## Per-frame flow (com_update 0x13B910)

Entry: com_updateMemberControl (0x184CC0), for a point actor with flag 0x200 (computer controlled). It does nothing while the
**debug flag word `g_9ba208` has bit 0x8000 set**, which switches all CPU control off. It also skips when actor+0x49C has bit
0x8000100 set. Practice and Challenge dummies are handled first by practice_updateDummy and challenge_updateDummy.

1. When the actor's +0xF7 byte changes, the control block is reset (com_resetState).
2. `g_415cc0 = com_calcAiLevel(actor)` (0x13D540) computes the AI level, 0-15. It is the sum of entries from shared parameter tables 0-4:
   - table 0: difficulty `g_415c58` and skill step `g_415c50`, each clamped to 0-7;
   - table 1: difficulty;
   - table 2: time rank, and time against the health comparison;
   - table 3: health rank;
   - table 4: members lost on each side;
   - plus a matchup bonus.

   The level selects the rows of the decision and class-weight tables.
3. com_updateSpecialStates and com_checkReactions run first: guard, recovery rolls, counters and shift. They work outside the
   script; when either one acts, the frame ends here.
4. A new script is needed when the pointer is 0, when it points at 0xFF, or when the current script has run for more than 2400
   frames.
   - First comes a think delay: com_getThinkDelay = shared table 5 `[difficulty + skill*8]` frames.
   - Then com_selectScript and com_resetScriptState run.
5. com_updateSituationFlags collects the bits that group 16 tests.
6. Step loop (at most 11 ops per frame):
   - `start(n)`, then `done(group, n)`.
   - A non-zero result moves the pointer on one byte and resets the op frame counters.
   - A result of 2 continues the loop in the same frame.
7. com_applyInput.

Input goes through `pad_feedSlotCommand(slot, dir, buttons, frames)`:
- Direction indices 0-34 are converted by pad_feedSlotStep (table g_tbl_3630a0). 0 is neutral. 2-9 go clockwise from up: 2 up,
  3 up-forward, 4 forward, 5 down-forward, 6 down, 7 down-back, 8 back, 9 up-back. In pad bits that is 1 up, 2 down, 4 back,
  8 forward.
- dir >= 0x23 plays input script dir-0x23 from gameplay pack 5 entry 5: 0x23 run (dash), 0x24 backstep, 0x30 is used before
  jumps.
- Buttons are bits 0x100-0x2000 (include/buttons.h: BTN_A..BTN_F). pad_mapKeyConfigButtons (0x1A28B0, was FUN_001a28b0) maps
  each of the 8 physical pad buttons to a key function (the key config row g_9cb250, defaults at 0x366400 = {1,2,3,4,6,5,7,12}
  for Square, Cross, Triangle, Circle, R1, L1, R2, L2), and `g_keyFuncButtons[function]` (0x3663D0, was g_3663d0) gives the bits:

  | Function | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
  |---|---|---|---|---|---|---|---|---|---|---|---|---|
  | Bits | 0x100 | 0x200 | 0x400 | 0x800 | 0x2000 | 0x1000 | 0x300 | 0x500 | 0xA00 | 0x1C00 | 0x1400 | none |

  KOF XI is a 5-button Atomiswave game (confirmed in PCSX2, 2026-12-09): A LP (Square), B LK (Cross), C SP (Triangle),
  D SK (Circle), **E 0x1000 = the 5th button, blowback** ("Blown off", replacing the Neo Geo C+D; R1), also in the inputs of
  some specials and Leader supers, and **F 0x2000 = Provocation (taunt)** (L1). R2 is A+B, L2 key function 12 = Command (no
  bits). 0x300 with forward/back is the roll. Command records press E in 129 records over the cast; scripts mostly use them
  right after a power-gauge condition (supers such as 236236+E). F is in 3 records. Group 4's standalone `combo F` op
  (`combo F; end`, 53 uses) is the taunt.
- A command record's button word can hold several bits (0x500 A|C in 94 records, 0xA00 B|D in 59). com_inputCharCommand then
  presses one of them at random, unless the record's flag 2 asks for all of them together.

## How scripts are stored and chosen

**Per-character CPU data.**
- `g_charRes[g_charSlot[charId]].f5c` (com_getCharRangeData 0x18DAD0) is a u16 offset table indexed by the actor's +0xF7 byte.
  0xFFFF there means entry 0.
- Each entry is a block that starts with u16 offsets to six sub-lists. com_getCharRangeList(actor, charId, +0xF7, k) returns
  sub-list k:

| k | Sub-list | Layout | Used by |
|---|---|---|---|
| 0 | range table | 72 bytes per opponent character id (opponent +0xEA), 12 rows of 6 bytes | zone, range wait, threat band |
| 1 | command list | 1 byte per group-9 operand: bits 0-6 command record id, bit 7 chain flag | group 9 |
| 2 | random action table | 8 bytes per group-10 operand: 4 x (weight, action id) | group 10 |
| 3 | class records | 2-byte header, then 24 bytes per record: script numbers | com_pickClassScript |
| 4 | reaction table | 2-byte header, then 8 bytes per opponent move id: record index per zone | com_selectScript |
| 5 | script directory | u16 offsets; script s is at sub-list 5 + offset[s+1] | com_selectScript |

**Range table rows.** A 6-byte row holds distance thresholds stored halved (the code doubles them).
- Rows 0-7 are indexed by com_getSituationIndex: +4 when the computer is airborne, +2 when the opponent is airborne, +1 when an
  opponent attack is in range.
- Rows 8/9 are threat bands, on the ground or in the air.
- Byte 0 of rows 10 and 11 (+0x3C, +0x42) holds the two corner widths.

**Shared CPU data** comes from gameplay pack 5:
- Entry 9 holds the parameter tables, read by com_getCommonParamTable:
  - 0-4: AI level;
  - 5: think delay;
  - 7: ground class weights, 8 per level;
  - 8: air class weights, 3 per level.
- Entry 10 holds the decision tables (com_getDecisionTable(0xFF, k)). In table 0, each AI level has 9 bytes of probabilities for
  the out-of-script reactions.
- The per-character decision data is at `g_charRes[..].f68`.

**Selection (com_selectScript 0x13CB60):**
1. **Reaction id** (com_getReactionScriptId, stored at +0x25A): the opponent's current move id, opponent +0x204.
   - In special state (0x238 bit 0x20), own moves 160-169 map to 240-249 and move 21 to 253.
   - 0xF5 waits for the animation to end.
   - An opponent outside the height range gives no script.
   - 0xFF means no script.
2. **Zone** (com_updateRangeZone, +0x255):
   - 5 or 6 when both fighters are near a stage edge (com_getCornerState: which one is cornered).
   - Otherwise 0-4: the number of thresholds in the situation row of the range table that the distance exceeds.
3. **Class record** = reaction table `[id*8 + zone]` (stored at +0x256).
4. **Script number** (com_pickClassScript 0x13D8C0, stored at +0x258) is drawn from the 24-byte record:
   - On the ground: a class 0-7 drawn from table 7, plus the bias `g_415c68`, clamped. Then one of 4 bytes at offset
     `g_3dc750[class]` = {0,1,3,5,7,9,11,12}.
   - Airborne and rising: a class 0-2 from table 8, then one of 2 bytes at {16,17,18}. +0x25B gets |0x40.
   - Airborne and falling: {20,21,22}. +0x25B gets |0x80.

   So bytes 0-15 of a record hold ground scripts, 16-19 air-rising scripts and 20-23 air-falling scripts.
5. The script pointer is +0x208 = sub-list 5 + its offset.

## Control block (actor +0x208 .. +0x260)

| Offset | Use |
|---|---|
| +0x208 | script pointer (current op byte); 0 means no script |
| +0x20C / +0x20E | op timer (counts down in com_startScriptOp) / the timer saved by replay |
| +0x210 / +0x211 | think-delay counter / selection state 0-2 |
| +0x214 | "op is new": set when an op ends, cleared by the start handler once its input is issued |
| +0x218 | the same flag, saved by replay |
| +0x21C | current opcode |
| +0x220 | op restart request (set by com_checkInputOpDone when a cancel is pending) |
| +0x226 | frames the input op has waited for its move (it times out above 100) |
| +0x228 / +0x22A / +0x22C | op elapsed frames / the previous op's / wait frames merged ahead by lookahead |
| +0x230 / +0x250 | lookahead: the next action op found / the scan pointer; +0x25C counts scan steps (at most 10) |
| +0x234 | condition result bits, set = failed: 1 situation, 2 gauge, 4 random, 8 health, 0x10 order, 0x20 members, 0x40 time, 0x80 member value, 0x100 group 18 |
| +0x238 | per-script flags (0 at selection): 1/2/4/0x10 situation, 8 random rolled, 0x40 guard issued, 0x80 prestarted, 0x100 state condition met, 0x200 button op, 0x400 threat seen, 0x800 opponent flag seen, 0x1000 wait merged, 0x2000 chain window loaded, 0x4000 command recognised, 0x8000 lookahead active, 0x10000 wait merged into this op, 0x20000 group-18 flag |
| +0x23C | persistent flags: 0x10000 shift cancel, 0x20000 waiting for the command to be recognised, ... |
| +0x242 / +0x244 | frames in the script / the previous script's length |
| +0x248 / +0x24A / +0x24C | chain input window / expected command id |
| +0x254 | action id picked by group 10 |
| +0x255 .. +0x25B | zone, class record, script number, reaction id, class |
| +0x25E / +0x25F / +0x260 | last +0xF7 / command-miss count (the script aborts above 10) / jump retry count |

## Opcodes by kind

Operand n = byte - first byte of its group. The "new op" path (+0x214 set) issues the input and sets the op timer. The handler
runs again every frame after that.

### Inputs

**Group 0, stance (0x00-0x09).** `n/5`: 0 stand (no input), 1 crouch (holds down). `n%5` is the end mode, in com_checkMoveOpDone:

| n%5 | Ends when |
|---|---|
| 0 | the timer runs out (1 frame) |
| 1 | an opponent attack comes in range (com_isMemberAttackInRange); latched in 0x238 bit 0x400 for the rest of the script |
| 2 | as 1, but the script is aborted |
| 3 | the opponent's +0x498 bit 0x80 is set (latched 0x800): their animation sub-script stepped (actor_setAnimSubScript / actor_stepAnimSubScript set it), i.e. the opponent's move reached its next marked frame |
| 4 | as 3, but the script is aborted |

On its own the op lasts one frame. A wait after it holds it (group 7).

**Group 1, guard (0x0A-0x0F).** com_applyGuardInput(n) feeds guard input only when an attack threat is detected: the opponent's
attack, their extra objects or slot objects (projectiles) in range.
- 0: stand guard (back).
- 1: crouch guard (down-back; down is fed at once).
- 2: guard by the attack's height (com_inputGuardByHeight).
- 3-5: they only flag 0x238 bit 0x40.

Practice (dummy guard settings) and Challenge mode (g_challenge.flags 0x80) force the threat on for listed character moves,
and Challenge also forces a crouch guard against some of them.

**Group 2, movement (0x10-0x23).** `n/5`:
- 0: walk forward (direction 4).
- 1: walk back (direction 8).
- 2: run (input script 0x23), unless already running (actor +0x48C bits 0x80000/0x100000/0x200000).
- 3: backstep (0x24), unless +0x48C bit 0x400000.

`n%5` is the end mode as in group 0. If the next byte is a range wait (group 6), the op feeds no input itself; the range wait replays it.

**Group 3, jump (0x24-0x2F)** (was com_inputAttackButton). `n%3` is the direction: 0 up, 1 up-forward, 2 up-back. `n/3` is the
jump type:
- 0: held jump;
- 1: tap (hop);
- 2: input script 0x30 then a tap: hyper hop;
- 3: 0x30 then held: super jump.

Pad command 0x30 is input script 13, 6-3-2-1-4-6 (build/scripts/common.txt). That puts a down input in the history just before
the up press, which is what turns a jump into a hyper hop or super jump. In the scripts all four types are used, in about equal
numbers (77-135 per operand).

It does nothing while the actor is airborne (+0x490 bit 0x2000). The timer is 6 frames. com_checkJumpOpDone ends the op when:
- the actor is airborne;
- for back jumps, the actor is in a run state;
- or the timer has run out five times.

com_stepJumpResponse (was com_stepCounterAttack) also calls this op, for the guard response chosen by com_chooseGuardResponse.
com_pickJumpResponseType (was com_pickCounterAttackType) returns 0-3, so +0x240 holds 2-5. That gives operands 0, 1, 9, 10: jump
up, jump forward, super jump up, super jump forward. The weights depend on the attacker's move class.

**Group 4, button pairs (0x30-0x3E).** com_startComboOp is a thunk to com_inputComboCommand. The op first feeds neutral, then:

| n | Input |
|---|---|
| 0 | forward + 0x400 (C: throw?) |
| 1 | forward + 0x800 (D: throw?) |
| 2 | F (0x2000), the taunt (Provocation) |
| 3, 6 | forward + A+B (forward roll) |
| 4, 7 | back + A+B (back roll) |
| 5, 8 | E (0x1000), blowback |
| 9 | A+C (0x500) |
| 10 | B+D (0xA00) |
| 11-14 | neutral only |

The timer is 2 frames, and the op sets +0x23C bit 0x20000 (waiting for the move to be recognised).

**Group 5, single button (0x3F-0x49).**
- 0: release; clears the pending command state.
- 1-5: buttons A, B, C, D, E (0x100-0x1000) standing (E = blowback).
- 6-10: the same buttons crouching (with down).

The op sets 0x238 bit 0x200, and the timer is 2.

**Group 9, character command (0x80-0xAF).** Operand n indexes sub-list 1. Bits 0-6 give the record id in the character's
command table (actor_loadCharCmdEntry).
- com_inputCharCommand feeds that record's motion with its button: fixed, or a random allowed button. Some records mash the
  button 5 times.
- The expected command id goes to +0x24C. com_updateSituationFlags sets 0x238 bit 0x4000 when the actor's move (+0xEC) matches
  it. After 10 misses the script is aborted.
- Bit 7 of the list byte: once the command is recognised, load the chain input window (+0x248/+0x24A) from the record.

**Group 10, weighted random action (0xB0-0xBF).** Row n of sub-list 2 holds 4 (weight, id) pairs. A roll of 0-255 picks one id:

| id | Action |
|---|---|
| 0-1 | run / backstep (group 2 operand id*5+10) |
| 2-7 | group 4 operand id-2 |
| 8-9 | group 4 operand id+1 |
| 10-19 | group 5 operand id-9 |
| 20+ | group 9 operand id-20; stays fed every frame |

The id is kept at +0x254.

**Input op completion, com_checkInputOpDone (0x141340, groups 4, 5, 9, 10).**
- It waits for the op timer.
- If this byte or the next one is a range wait, it returns 2 at once.
- When the actor is idle (neither busy, +0x490 bit 2, nor airborne), the op is done. Only an op the lookahead prestarted
  (0x238 bit 0x80) that is not a button op is re-issued (+0x220), so that its input really goes out.
- While the move runs, the op ends as soon as a prestarted command is recognised.
- In a cancel window (actor +0x282 non-zero, or +0x281 bit 0x10), or a shift opportunity (+0x494 bits 0x20000 and 0x8000000
  with com_hasShiftPartner), it prestarts the next action op.
- A next op of group 8 operand 1 ("until idle", trigger type 1 from com_getNextOpTriggerType) suppresses all of this.
- The op times out after 100 frames.

### Waits

**Group 6, range wait (0x4A-0x4F).** It replays the previous action op (com_replayPreviousOp with flag 1: any op except groups
6, 7 and 19) until com_checkRangeOpDone(n) passes.
- The threshold is byte n of the situation row of the range table, times 2.
- n = 4 has no distance test: it only checks the camera edge (g_cam margin ± 45).
- The direction comes from the actor's state (com_getStateMoveDirection), or else its x velocity, or else the previous op
  (com_getScriptOpMoveDirection: group 2 operands 5-9 and 15-19 are moving away).
- Approaching ends at distance <= threshold. Retreating ends at distance >= threshold or at the camera edge.
- Like the timed waits, it also ends on a latched threat (0x400) or opponent flag (0x800).

**Group 7, wait frames (0x50-0x79).** com_getScriptWaitFrames(n):

| n | Frames |
|---|---|
| 0-29 | n+1 |
| 30-35 | (n-30)*10 + random 1-9, i.e. 1-9, 11-19, ... 51-59 |
| 36 | random 31-60 |
| 37-41 | random 1-30 |

- During the wait, the last earlier action op is replayed every frame (scanning back at most 10 bytes over other waits). This is
  how "walk forward; wait 20" holds forward for 20 frames.
- With flag 0, only groups 0, 1, 2, 5, 9 and 10 are replayed. Jumps (3), button pairs (4), waits, state waits and conditions
  are not.
- It ends early on 0x238 bit 0x400/0x800.
- When the lookahead already passed this wait while the previous op ran (0x238 bit 0x10000), those frames (+0x22A) are taken
  off.

**Group 8, wait for own state (0x7A-0x7F).** com_checkStateWaitOpDone:
- If the actor is neither busy nor airborne, the op is skipped at once.
- Otherwise it waits until com_checkActorStateCond(n) is met. It sets 0x238 bit 0x100.

| n | Waits until |
|---|---|
| 0 | airborne (+0x490 bit 0x2000) |
| 1 | not busy (+0x490 bit 2 clear) |
| 2 | +0x282 non-zero (cancel window) |
| 3 | +0x281 bit 0x10 (cancelable) |
| 4 | y velocity (+0x1C) < 0 |
| 5 | landed (not airborne) |

In the lookahead a met state condition is stepped over like a passing condition.

### Conditions (groups 11-18)

A condition **passes** (returns 1) or **fails** (returns 0, and its bit in +0x234 is set). On a fail, com_checkCondOpDone clears
the script pointer, so the script is abandoned and a new one is selected. In effect each condition is an "abort unless". On a
pass the done handler returns 2 and the next op runs in the same frame. Group 16 has its own done handler
(com_checkSituationOpDone), with the same result.

| Group | n | Passes when |
|---|---|---|
| 11 member value | 0 | side_isMemberFieldNonPositive(own side) (used once) |
|  | 1 | own side `h30[current member]` <= 0 (never used, so Side.h30 stays unexplained here) |
| 12 random | 0-3 | a 1 in 2, 4, 8 or 16 chance |
|  | 4-6 | a 3 in 4, 7 in 8 or 15 in 16 chance |
| 13 health (max 112) | 0 / 1 | own <= opponent / own >= opponent |
|  | 2-4 | own >= 84 / 56 / 28 |
|  | 5-7 | own < 84 / 56 / 28 |
| 14 gauge | 0-4 | power gauge (Side.i38) >= 1-5 stocks (x112) |
|  | 5-6 | skill gauge (Side.i3c) >= 1-2 stocks |
| 15 team | 0 / 1 | own / opponent side: `b01 == b03`, the fighter on point is the team **leader** (b01 = leader index). Always passes when playStyle != 0. Operand 0 is used 165 times. 93 of those are followed by `need power>=2`, most of the rest directly by an E super command, so it gates the Leader Desperation Move *(inferred)*. |
|  | 2-7 | own remaining members >= 3, >= 2, >= 2, < 3, < 2, < 2 |
|  | 8-13 | the same for the opponent |
| 16 situation | 0-3 | 0x238 bit set (sources below the table) |
|  | 4-7 | the same bits clear |
| 17 time | 0-4 | round timer `g_415c60` <= 50 / 40 / 30 / 20 / 10 |
| 18 flag | 0 | 0x238 bit 0x20000 (own +0x494 bit 0x1000000) set. Used once in the whole game. |
|  | 1 | returns 0 either way, and fails only when the flag is set |
|  | 2-10 | no case, so the return value is undefined and +0x234 is unchanged. Never used: no script in the game uses operands 1-10 (build/scripts/stats.txt). |

Group 16 bits, as com_updateSituationFlags collects them:

| 0x238 bit | Source | Meaning |
|---|---|---|
| 1 (856 uses) | own +0x494 bit 0x80000 | set in the contact handlers when actor_isActivationUsable fails. Scripts use it as a confirm after an attack, followed by `need power>=2` (68), `need power>=1` (57), a random chance or a skip, then a special or super. |
| 4 (538 uses) | own +0x494 bit 0x20000 | set together with 0x40000 by actor_markAttackContact (0x1800F0, was FUN_001800f0) on every contact of the own attack. It is the hit/guard confirm before chaining specials, and com_checkInputOpDone needs it, with 0x8000000, for a shift. |
| 2 (31 uses) | opponent +0x494 bit 0x200 | set by a group of state entry handlers (g_3631c0 slots 32-47) *(meaning of those states not established)* |
| 0x10 (4 uses) | opponent +0x530 bit 0x10000 | contact result bit set in a hit-table handler (0x17FED0) when the outcome class is 3, 4 or 6 |

The random condition rolls once per op (0x238 bit 8) and returns the stored result afterwards.

## Lookahead (com_findNextActionOp 0x13F6E0, com_prestartNextAction 0x13F8A0)

When an input op allows a cancel, com_prestartNextAction scans forward from the byte after the current one (at most 10 steps):
- Passing conditions (through `g_comOpCond`, groups 8 and 11-18), 0xFE bytes and waits are stepped over. The wait frames are
  added up in +0x22C, and 0x238 bit 0x10000 is set.
- The scan stops at the first action op (groups 0, 2, 4, 5, 9, 10).
- A failed condition stops the scan; a failed random condition (group 12) also clears the script.

The start handler of the action op found is called at once, with the current op's timers and flags preserved. The fighter cancels
into it, and the step loop reaches it normally later. This lookahead is the only reason the condition handlers are a table of
their own: `g_comOpCond` lets conditions be evaluated without running their done handlers.

## Debug flag

`g_9ba208` is the game's debug flag word. The AI VM reads only bit 0x8000 (com_updateMemberControl), which stops all CPU control.
The "zone" checks that draw debug geometry are in the object script VM, below.

## Not part of this VM: the object script ops at 0x35DDB0 (`g_opTable`, 157 entries)

FUN_00141cf0 steps an actor's or object's 16-bit script (+0x3F8):
- Each word is 0xA000|op (other forms log through FUN_001a0560); 0xFFFF ends the script.
- `g_opTable[op](args, actor, task)` returns `flags<<4 | words consumed`. Flag 0x10 ends this frame's step, 0x20 deletes the
  object.

Five of these ops test a zone around the object or its owner and draw it when **`g_9ba208` bit 0x800** is set:

| op | Combined index from 0x35DD60 | Handler | Zone |
|---|---|---|---|
| 0x0C | 32 | bullet_cmdSetOpponentOffsetBranchX (0x143DE0) | opponent x offset, debug line |
| 0x26 | 58 | bullet_cmdJumpIfOffsetInRange (0x1449B0) | +0x430/+0x432 offsets against limits |
| 0x51 | 101 | bullet_cmdJumpIfOpponentBoxOverlap (0x146B50) | box overlaps the opponent's box, debug rectangle |
| 0x55 | 105 | bullet_cmdJumpIfOwnerXCrossed (0x147040) | owner x between object x and a facing-relative point |
| 0x56 | 106 | bullet_cmdJumpIfOwnerXDistance (0x147220) | facing-relative x distance to the owner |

Other bits of g_9ba208 seen so far are outside both VMs:
- 0x400: stage part markers (0x152350);
- 0x100000: debug order select and a fixed stage id (0x1395B0, 0x150940).

The `bullet_` prefix of g_opTable's handlers is historical: the same VM runs fighters' move scripts too. Eight of its handlers
are still FUN_ (0x143C60, 0x144C70, 0x145130, 0x145E50, 0x146500, 0x147C80, 0x148170, 0x1491E0). Documenting that VM is a
separate job.

## Names given with this doc (2026-12-09, fn.py rename; make verify MATCH)

| Address | Old | New | Confidence |
|---|---|---|---|
| 0x35DCC0 / 0x35DD10 / 0x35DD60 | g_35dcc0 / g_35dd10 / g_35dd60 | g_comOpStart / g_comOpDone / g_comOpCond | confirmed |
| 0x3DCB70 | g_3dcb70 | g_comOpGroupLast | confirmed |
| 0x13E750 | FUN_0013e750 | com_isScriptOpInGroup | confirmed |
| 0x13ED10 | side_checkGaugeLevel | com_checkGaugeCond | confirmed |
| 0x140580 | com_inputAttackButton | com_startJumpOp | likely |
| 0x141280 | com_checkAttackOpDone | com_checkJumpOpDone | likely |
| 0x141340 | FUN_00141340 | com_checkInputOpDone | likely |
| 0x141980 | func_00141980 | com_checkEndOpDone | likely |
| 0x13D8C0 | FUN_0013d8c0 | com_pickClassScript | likely |
| 0x13D540 | FUN_0013d540 | com_calcAiLevel | likely |

## Script dump (scripts/dumpscripts.py)

`python3 -I scripts/dumpscripts.py [--iso PATH] [--chara ID,...]` reads the disc image (default ../kofxips2/original/kofxi.iso
or $KOFXI_ISO; a small read-only ISO 9660 reader, nothing is extracted). It writes build/scripts/, which is gitignored: game data
is never committed.
- Per character, `<id>_<NAME>/`:
  - cpu.txt: range table, command list with the decoded command records (motion in numpad notation + buttons, move id), random
    rows, class records, reaction table, and the 256 scripts with the mnemonics of this doc;
  - moves_fighter/bullet/effect.txt: object scripts split into frame steps, with the g_opTable handler names and their argument
    words;
  - `*_a.txt`: the PLA/PLA2 variant = the **Arcade** rules data, read when g_settings.arcadeMode = 1 (the default; 0 =
    Arrange, the base files). Written only when it differs. That is 10 characters' AI data, e.g. Ash's range rows for CHICK.
  - `--diff` writes BALANCE-DIFF.md: per character, Arrange -> Arcade changes in the battle table (resource type 3, records
    with the field readers' labels), fighter/bullet/effect script steps, command records, and the other resource types that
    differ (by size; type 10, charRes f18, differs for most characters and is not decoded yet).
- common.txt: FIGHT.BCC (Arrange) and FIGHTA.BCC (Arcade) (pack slot 5, g_fightPackPaths[arcadeMode]; the LZ format of file_decompressLzChunk). It holds the input scripts
  (entry 5) and the CPU parameter and decision tables (entries 9 and 10).
- stats.txt: opcode use over the cast.

Formats it relies on, all from the code:
- UNI file = the char resource blob of FUN_0018ec60 (u32 count, `type<<24 | offset` words). Type 18 is the AI block, 1 the
  parameter tables (sub-table 4 = 22-byte command records, actor_loadCharCmdEntry), 4/6/8 the fighter/bullet/effect script
  tables, 5/7/9 their anim index tables.
- AI block: an 8-entry variant table (only entry 0 used); sub-list sizes 48x72 range bytes, 48 commands, 16 random rows,
  256 class records, 255 reaction rows, 256 scripts (the directory header is the count).
- Object script word counts per op are the handlers' constant return values (every handler has one; 0x28/0x5C end the frame
  step, 0x29/0x30 may delete). They decode every script of every character with no stray word.
- Character names come from the fixed-width table at 0x3998F0: 48 names, assumed in id order. Ids 0x30 and 0x31 (no name, no
  AI block) are CHR30/CHR31.

Still open:
- Side.h30 (no script uses that test);
- what opponent +0x494 bit 0x200 means (the states that set it);
- the exact rule behind own +0x494 bit 0x80000 (actor_isActivationUsable);
- what resource type 10 (charRes f18, actor_getCharScriptBase) holds; it differs between Arcade and Arrange for most characters.

Closed (2026-12-09, PCSX2): F (0x2000) is Provocation (the taunt), E (0x1000) the blowback button. g_settings.opt0 is
`arcadeMode` (g_gameOpts.arcadeMode, 0x9CB270, copied per mode): 1 Arcade (default), 0 Arrange. Arcade loads FIGHTA.BCC and
DATA/PLA(2), and the per-side object slot loops (bullet_findFreeSlot, com_checkReactions, com_applyGuardInput, ...) run over 8
slots instead of 16.
