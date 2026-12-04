# Struct and naming pass: plan, evidence, PCSX2 checks

Written 2026-11-02 after the batch stopped at 966 matched. Confidence words follow include/scene.h: **confirmed** = type and offset seen in
matched code and asm, **likely** = from usage in matched code, **guess** = meaning inferred from call context only.
A rename or struct change is only applied when `make verify` stays byte-identical. Naming does not depend on matching: parked functions
are named from their callers.

## 0. Findings that change the order of work

- **Unit-range limit (blocked, not fixed).** A unit ends at the next 16-aligned label. Four rows have an unqueued library function that
  starts 8-aligned right after them (0x1A58D0 -> 0x1A5908, 0x20ED00 -> 0x20ED98, 0x332800 -> 0x3328A4, 0x17AAB0 -> 0x17AE9C), so the unit
  swallows library code and fails to link. Ending the unit at `addr+size` is not possible with the current layout: gas .text is 16-aligned,
  splat cuts and `gen_splat_yaml.py` assert 16-aligned ends. All four rows are now `blocked`. Candidate levers: `objcopy
  --set-section-alignment .text=8` on the following asm piece, or `INCLUDE_ASM` of the swallowed library functions (src/include_asm.h exists, unused).
  Same limit as the .data case of 0x31FF10 (docs/LOG.md). None of the four was in the next 150 todo rows.
- **g_1c09bf8** has 14 files with 14 private struct views and **0 type or size disagreements** at 46 distinct offsets (names differ only at the
  0x824 sub-struct). Two files use `char *` + raw offsets (+0x824 passes the sub-struct, +0x8E is a 1024-byte buffer). No union is needed.

## Status (2026-11-08, fourth struct/naming pass, 1946 -> 1952 matched)

Every step `make verify` byte-identical and committed on its own. Steps 1-2 (make check-nonmatching, 0x20ED00 -> gcc-unit) are in docs/LOG.md.

- **Actor (step 3):** 39 more matched files off raw offsets (all remaining state entries 0x16BE50..0x170890, transition checks 0x188930/0x188CE0/
  0x18ACD0/0x18AFA0/0x18B580/0x189000, 0x13E0B0, 0x147B20, 0x168CE0, 0x168E60, 0x164A20; FUN_0016b700's private view). New members (all
  confirmed type): s18, b8c, hea (0xEA), s20c, i214, b260, h3a4, flags498, w4a0, h5e0, slot5e4 (0x5E4, index into Side.wc0/w100).
  **Reverted (code changes):** FUN_00141280 (CW CSEs the 0x214/0x260 member addresses, like actor_tickTimer) and FUN_00146490 (through
  `((Actor *)p)->id` p moves to an s-register). Kept raw as before: actor_tickTimer. Five actor_getSide wrappers (0x189E50, 0x189F60,
  0x18A0E0, 0x18AE50, 0x18AEA0) have no Actor offsets. Actor-shaped but not switched (other offsets or sub-objects): 0x161A40, 0x17F730,
  0x1876A0/0x1877A0/0x1878B0, 0x187A20, 0x19FFC0, 0x33A790, 0x13EDB0, and the g_9bd0f8/g_9bd178 users 0x1969B0/0x1970F0/0x197190.
- **S3 finished (step 4): no symbol is left inside g_sides** (55 dropped: 14 unused, then the last 41 once their users were converted); splat emits the full 0x920
  `.space` and the `g_sides ... emitted 0x1` range-check warning is gone. Side gained h30[3], h36, wa8[6], wc0[16], objTbl[3] (w100 is now 16
  ints and ends at 0x140). All matched users converted (45 files), including the three earlier exceptions: the separate-symbol
  codegen comes back with a `(char *)&g_sides[0].field + i * 0x248` base (FUN_0014ccb0, FUN_0018b5f0, FUN_00190c80, FUN_0018cc20,
  FUN_0013edb0); FUN_0017d830's first count read is `g_sides[*arg0].b05`. 12 parked attempts converted; 11 compile to the same code with
  relocations folded to addresses, 0x354E20 changed (and then matched). The other remaining range-check warning is g_settings (0x92F358,
  declared 0xE, emitted 0x2), not part of this pass.
- **S4:** 0x9BBC10..0x9BBC3C (12 ints at 4-byte spacing, unlike the 8-aligned scalar slots) is one object: `int g_9bbc10[3][4]` (4 files).
  `include/slot.h` (Slot g_slots[14] at 0x415DC0, stride 0x4180) replaces 7 private views; parked 0x14D700/0x14CF30 use it, g_419f10 and
  g_415dc4 (inside g_slots) dropped. g_slots stays unsized: with size 0x39500 spimdisasm splits it at an auto symbol func_00416180 (new
  warning). Left as scalars after looking: 0x9BD0C0../0x9BD140.. (8-aligned slots; g_9bd0f8/g_9bd178 are Actor pointers of the two copies of
  the same code 0x1970F0/0x197190), g_charSlot/g_9bbc40 (two separate 128-byte id maps, two bases in charRes_resetAll), g_9bbb60 (a byte).
- **Parked retries (step 5), 6 matched:** 0x354E20 (99.4%), 0x185EB0 (87.9%), 0x310630 (78.9%), 0x18A250 (80.5%), 0x187B50 (68.0%),
  0x183930 (92.8%). Improved and re-parked: 0x14CF30 89.2 -> 94.4% (`#pragma opt_unroll_loops off`), 0x185420 84.2 -> 96.0%, 0x18B7C0
  99.4 -> 99.5%, 0x14D700 slti fixed (96.1% stays). No change: 0x3114D0 (shared lui, 94.2%), 0x17CFF0, 0x19EB30. The 14 attempts fixed in
  step 1 were declaration-only (nmref SAME), so their % hold; not retried. Levers in docs/MATCHING-TIPS.md "Struct pass 4".
- **Open:** G 0x18B7C0 / 0x3114D0 and F rows for the permuter; Actor views in the files listed above; g_settings size.

## Status (2026-11-06, third struct/naming pass, 1710 -> 1722 matched)

Scope: the 151 functions matched since fdd7af43 plus the open items of 2026-11-04. Every step `make verify` byte-identical and committed separately.

- **New headers:** `include/actor.h` (Actor, the fighter object behind task[4]: id 0xDC, b264, flags270, state 0x48C, flags490/494, b4a4,
  shorts 0x4FC..0x502; 25 state-entry handlers 0x16B8D0..0x16FBF0 and 12 transition checks/handlers switched from private views),
  `include/challenge.h` (Challenge g_challenge at 0x1DFBED0 = the challenge/lesson half of the "0x1DFBE80 block": step 0xED2, flags 0xEE4,
  perSide[2] 0xF0C, ...; 17 matched files + 7 parked attempts), `include/callq.h` (g_callQueueA 0x9B44A0 / g_callQueueB 0x9B44D0:
  count byte + records), GameOpts g_gameOpts (0x9CB270, 11 bytes, in practice.h, 6 files).
- **0x1DFBE80 block split:** 0x1DFBE80..0x1DFBEC3 (callbacks 0x80/0x84/0x88 typed int / void* / fn ptr by file, timers 0x90/0x92) is the
  screen-transition code's (0x2FDxxx..0x300xxx) and stays scalars; 0x1DFBED0.. is one object (consecutive bytes ED0/ED1/ED2, the aliasing
  evidence) and is now g_challenge. Not done: a union struct for the transition half (80 files declare the slots with different types).
- **CameraState rebased to 0x9BDB18** (g_cam; old base symbol is g_9bdb1a): marginTop 0x18 (paired with marginBottom by a flag in
  FUN_00149b20/FUN_00149460, likely), scale float 0x24 (guess), s28/s2a. 8 files moved off g_9bdb18/28/2a.
- **g_listPool:** 0x294 -> 0x280 (32 nodes, g_listPool2 follows at +0x280; FUN_003081c0 writes [32] before its >= 32 test, an
  off-by-one onto g_listPool2[0] in the original). Range-check note gone.
- **Other switches:** g_9bdb57[i*0x248] -> g_sides[i].b07 (25 files), g_9cb249 -> g_practice.o9 (2 files).
- **Reverted:** actor_tickTimer (0x187000) kept on raw `*(short *)(p + 0x4FE)`: through `((Actor *)p)->timer` CW CSEs the member
  address (`addiu a1,a0,0x4fe`) and drops a `blezl` (docs/MATCHING-TIPS.md). Nothing else failed.
- **Renames (17):** functions actor_getSide, actor_tickTimer, gameOpts_reset, callQueueA/B_push/_flush/_clear, cam_resetScroll (likely),
  practice_pickRandomStage, practice_changeStage (guess); globals g_stageId (0x92F340, likely), g_gameOpts, g_challenge, g_callQueueA,
  g_callQueueB (guess). None reverted.
- **Parked retries, 12 matched:** 0x31F610, 0x154310 (separate scalar views of the camera members + store order), 0x355740, 0x3558B0,
  0x3555C0, 0x3552C0, 0x354D30, 0x355A20, 0x357390 (g_challenge; two `flags |= k;` statements merge into one sw with two oris),
  0x15ED90, 0x15EE90 (count + records in one struct: count reloaded after the stores), 0x185F10 (loops over `(&g_sides[i].b28)[j]`).
  Tried without success: 0x352210 (8 variants, 3 words), 0x1A3130 (5 forms, 6 words), 0x336A10 (3 forms). Group N is empty now.
- **Method:** most matches came from a single-file compile-and-compare (mwccgap + objdump, relocation addends folded to addresses, about
  0.3 s per variant) driving a statement-permutation search; a full `fn.py check` takes about 18 s. See docs/MATCHING-TIPS.md.
- **Open:** nonmatching/fun_0020a460.c no longer compiles (`g_1c0a480 = g_1c0a488 + 0x10`: int to char * after a symbols.h type change);
  Actor offsets in the other ~45 raw-cast files (0x18xxxx transition checks, 0x13E0B0, 0x141280, ...) not switched yet.

## 4e. Parked groups after pass 5 (2026-11-11, 228 rows)

Groups as in 4d, with the 78 rows parked since then assigned from their notes. Pass 5 opened two more groups and emptied both: N (float
read-modify-write, 9 rows with 0x148990) and P (exact code blocked by alias symbols inside g_sides, 2 rows). Count = rows still parked.

| Group | Cause | Rows | Count |
|---|---|---|---|
| A | operand order only | 0x2039E0 0x203B00 0x203BA0 0x12F700 0x205250 0x20D380 0x3012F0 0x341860 | 8 |
| B | GS packet writers | 0x20BE50 0x20CDE0 0x20BBD0 0x311C00 0x31EB30 0x20B020 0x20B3F0 0x20C760 0x302410 0x31EA90 | 10 |
| C | data/section layout (tooling) | 0x31FF10 0x190DD0 | 2 |
| D | branch layout (dead blocks, branch-likely, shared returns, switch order) | 0x19C100 0x189E10 0x328790 0x195EE0 0x2076F0 0x14DA40 0x163080 0x17FBA0 0x12E930 0x33C3D0 0x13E750 0x33AAA0 0x1A3240 0x194E10 0x305940 0x152220 0x1531F0 0x13DC70 0x1530C0 0x18C090 0x342AF0 0x153150 0x353F20 0x13E5E0 0x153000 0x1672C0 0x1765D0 0x177420 0x13C5A0 0x191CF0 0x197CF0 0x31F9F0 0x1410D0 0x167E00 0x1A4610 0x3579C0 | 36 |
| E | load/store scheduling around adjacent globals | 0x352210 0x1A3130 0x20A460 0x302EA0 0x33C460 0x336A10 0x150BA0 0x152B10 0x3282B0 0x3503F0 0x307630 0x311A40 0x311EB0 0x20C040 0x145130 0x348AF0 0x154800 0x152F20 0x1548D0 0x3235F0 0x328B70 0x33BA50 0x3551E0 0x205650 0x154700 0x1549B0 0x344AD0 0x357DC0 0x20C440 0x339930 0x13D8C0 0x13DA20 0x187E30 0x1A10A0 0x31F4C0 0x31F0A0 0x30A2B0 0x3034B0 | 38 |
| F | loop / register allocation | 0x312100 0x17DB00 0x167A00 0x156140 0x351510 0x141B90 0x307FC0 0x3083A0 0x308520 0x12FE90 0x12F7F0 0x17CFF0 0x197620 0x314AB0 0x18EC60 0x155A10 0x3019D0 0x3396F0 0x1A43F0 0x13B290 0x141CA0 0x152150 0x205390 0x20DDA0 0x33DE90 0x142040 0x16A6B0 0x1491E0 0x153370 0x13CE20 0x1A5130 0x14D700 0x1614A0 0x19EB30 0x1439C0 0x143AA0 0x14D900 0x152E00 0x153260 0x1985D0 0x19BE70 0x1A5710 0x20B9B0 0x16A220 0x20BA90 0x20B7D0 0x13CFA0 0x143500 0x143620 0x34AF70 0x1484D0 0x18A8C0 0x18AB50 0x130FA0 0x159380 0x159930 0x159DB0 0x168F40 0x169590 0x1645E0 0x3397F0 0x321490 0x345420 0x155780 | 64 |
| G | g_sides accessors | 0x18B7C0 0x3114D0 | 2 |
| H | float constants kept at run time | 0x145BB0 0x145C20 0x145CA0 0x14AAF0 0x14AB80 0x14AA00 0x3414A0 | 7 |
| I | unrolling / varargs | 0x3221B0 0x3225E0 0x171810 0x14CF30 0x15C870 0x19B810 0x19B8C0 0x31EF60 | 8 |
| J | sign/zero-extend temporaries, slti dest | 0x357F00 0x14D9E0 0x181E10 0x321AC0 0x13F360 0x206190 0x196F10 0x32B7C0 0x1A3420 0x131E40 0x342C10 0x1956D0 0x342A40 0x14DB80 0x20E820 0x20E990 0x32BA40 0x33DFC0 0x144F10 0x184DA0 0x158480 0x33A9B0 | 22 |
| K | constant or address kept in a register (not folded) | 0x301AE0 0x209F00 0x34B300 0x19F0C0 0x344D10 0x347DD0 0x14DDF0 0x14DEA0 0x16B440 0x14DAB0 0x340FB0 0x177E30 0x3437A0 0x14DC50 0x3465E0 0x3020A0 0x204890 0x348830 0x16EEA0 0x16E9B0 | 20 |
| L | call-argument / jal delay-slot scheduling | 0x197070 0x300E50 0x300830 0x300EB0 0x19C670 0x344720 0x34A7D0 0x1631A0 0x13E340 | 9 |
| M | inlined-helper residue / no CSE | 0x1654D0 0x335B20 | 2 |

Studied in pass 5 (smallest members; see MATCHING-TIPS "Pass 5"):
- F, register allocation: 0x148890 and siblings cracked (one statement); 0x309710 cracked (pointer type); 0x312100 not (load order p before stride, 11 forms); 0x33DE90 not looked at beyond the diff.
- D, branch layout: 0x19C100 (9 forms) and 0x189E10 (2 forms) not cracked (dead blocks and the dsll32/dsra32 re-extend do not appear).
- E, scheduling: 0x352210 not cracked (volatile on all 32 subsets of its five globals, chained assignment).
- The environment-size effect (docs/TOOLS.md) was checked on 244 attempts at 52 pad sizes: no attempt changes, so it does not explain any parked row.

## 4d. Parked groups after the fourth pass (2026-11-08, 168 rows)

Groups A-M as in 4c (rows marked * are new since 4c: 52 parked by the batches of 2026-11-07/08). O is empty (0x20ED00 is gcc-unit);
0x18BA10 left A (matched). G lost five rows (matched) and 0x185420 (now a D switch-tail problem). Count = rows still parked.

| Group | Cause | Rows | Count |
|---|---|---|---|
| A | operand order only | 0x2039E0 0x203B00 0x203BA0 0x12F700 0x205250 0x20D380* 0x3012F0* 0x341860* | 8 |
| B | GS packet writers | 0x20BE50 0x20CDE0 0x20BBD0 0x311C00 0x31EB30 0x20B020 0x20B3F0 0x20C760 0x302410 0x31EA90 | 10 |
| C | data/section layout (tooling) | 0x31FF10 0x190DD0 | 2 |
| D | branch layout (dead blocks, branch-likely, shared returns, switch order) | 0x19C100 0x189E10 0x328790 0x195EE0 0x2076F0 0x14DA40 0x163080 0x17FBA0 0x12E930 0x33C3D0 0x13E750 0x33AAA0 0x185420* 0x1A3240 0x194E10 0x305940 0x152220 0x1531F0 0x13DC70 0x1530C0 0x18C090 0x342AF0 0x153150 0x353F20* 0x13E5E0* 0x153000* 0x1672C0* 0x1765D0* 0x177420* 0x13C5A0* 0x191CF0* | 31 |
| E | load/store scheduling around adjacent globals | 0x352210 0x1A3130 0x20A460 0x302EA0 0x33C460 0x336A10 0x150BA0 0x152B10 0x3282B0 0x3503F0 0x307630 0x311A40 0x311EB0 0x20C040* 0x145130* 0x348AF0* 0x154800* 0x152F20* 0x1548D0* | 19 |
| F | loop / register allocation | 0x312100 0x17DB00 0x167A00 0x156140 0x351510 0x141B90 0x307FC0 0x3083A0 0x308520 0x12FE90 0x12F7F0 0x17CFF0 0x197620 0x314AB0 0x18EC60 0x155A10 0x3019D0 0x3396F0 0x309710 0x1A43F0 0x13B290 0x141CA0 0x152150 0x205390 0x20DDA0 0x33DE90 0x142040 0x16A6B0 0x1491E0* 0x153370* 0x13CE20* 0x1A5130* 0x14D700* 0x1614A0* 0x19EB30* 0x30B980* 0x1439C0* 0x143AA0* 0x14D900* 0x152E00* 0x153260* 0x1985D0* 0x19BE70* 0x1A5710* 0x20B9B0* | 45 |
| G | g_sides accessors | 0x18B7C0 0x3114D0 | 2 |
| H | float constants kept at run time | 0x145BB0 0x145C20 0x145CA0 0x14AAF0 0x14AB80 0x14AA00 0x3414A0 | 7 |
| I | unrolling / varargs | 0x3221B0 0x3225E0 0x171810 0x14CF30 0x15C870 0x19B810* 0x19B8C0* | 7 |
| J | sign/zero-extend temporaries, slti dest | 0x357F00 0x14D9E0 0x181E10 0x321AC0 0x13F360 0x206190 0x196F10 0x32B7C0 0x1A3420 0x131E40 0x342C10 0x1956D0 0x342A40* 0x148990* 0x14D830* 0x14DB80* | 16 |
| K | constant or address kept in a register (not folded) | 0x301AE0 0x209F00 0x34B300 0x19F0C0 0x344D10 0x347DD0 0x14DDF0* 0x14DEA0* 0x16B440* 0x14DAB0* 0x340FB0* 0x177E30* | 12 |
| L | call-argument / jal delay-slot scheduling | 0x197070 0x300E50 0x300830 0x300EB0 0x19C670* 0x344720* 0x34A7D0* | 7 |
| M | inlined-helper residue / no CSE | 0x1654D0 0x335B20* | 2 |

Next levers: the declaration/assignment-order permutation (MATCHING-TIPS "Struct pass 4") on the F rows that differ only in register
choice (0x1491E0 99.7%, 0x13CE20 99.8%, 0x1985D0 99.4%, 0x30B980 99.4%, 0x153370, 0x153260, 0x19BE70, 0x20B9B0); the `i = 0` /
early-return pattern on D rows with a count guard; `#pragma opt_unroll_loops off` where a target keeps a constant-count loop.

## 4c. Parked groups after the third pass (2026-11-06, 124 rows)

Groups A-M as in 4b; N is empty (all matched), O is new. New rows since 4b are marked *.

| Group | Cause | Rows | Count |
|---|---|---|---|
| A | operand order only | 0x2039E0 0x203B00 0x203BA0 0x12F700 0x18BA10 0x205250* | 6 |
| B | GS packet writers | 0x20BE50 0x20BBD0 0x311C00 0x20CDE0 0x20B020 0x20B3F0 0x20C760 0x302410 0x31EB30 0x31EA90* | 10 |
| C | data/section layout (tooling) | 0x31FF10 0x190DD0 | 2 |
| D | branch layout (dead blocks, branch-likely, shared returns, switch order) | 0x19C100 0x189E10 0x195EE0 0x2076F0 0x14DA40 0x33C3D0 0x13E750 0x194E10 0x1A3240 0x328790 0x152220 0x1531F0 0x33AAA0 0x17FBA0 0x163080 0x305940 0x12E930 0x13DC70* 0x1530C0* 0x18C090* 0x342AF0* 0x153150* | 22 |
| E | load/store scheduling around adjacent globals | 0x352210 0x1A3130 0x20A460 0x336A10 0x302EA0 0x33C460 0x152B10 0x150BA0 0x3282B0 0x3503F0* 0x307630* 0x311A40* 0x311EB0* | 13 |
| F | loop / register allocation | 0x156140 0x17DB00 0x141B90 0x307FC0 0x3083A0 0x351510 0x12FE90 0x12F7F0 0x197620 0x314AB0 0x155A10 0x1A43F0 0x13B290 0x141CA0 0x309710 0x152150 0x205390 0x308520 0x3019D0 0x167A00 0x3396F0 0x17CFF0 0x18EC60 0x312100 0x20DDA0* 0x33DE90* 0x142040* 0x16A6B0* | 28 |
| G | g_sides accessors | 0x185EB0 0x187B50 0x18B7C0 0x183930 0x18A250 0x185420 0x3114D0 | 7 |
| H | float constants kept at run time | 0x14AAF0 0x14AB80 0x14AA00 0x145BB0 0x145C20 0x145CA0 0x3414A0 | 7 |
| I | unrolling / varargs | 0x171810 0x3221B0 0x3225E0 0x14CF30 0x15C870 | 5 |
| J | sign/zero-extend temporaries, slti dest | 0x196F10 0x206190 0x32B7C0 0x357F00 0x181E10 0x1A3420 0x131E40 0x14D9E0 0x321AC0 0x13F360 0x342C10* 0x1956D0* | 12 |
| K | constant address kept in a register | 0x301AE0 0x209F00 0x34B300 0x347DD0 0x344D10 0x19F0C0 | 6 |
| L | call-argument / jal delay-slot scheduling | 0x197070 0x300E50 0x300830 0x300EB0* | 4 |
| M | inlined-helper residue | 0x1654D0 | 1 |
| O (new) | not CW output (GCC-like prologue, sll/sra char extend) | 0x20ED00* | 1 |

Next levers: E and L rows with the fast single-file compare + permutation search (it solved 9 of this pass's 12); E rows that store
into a counted table (0x302EA0, 0x20A460): test "count and table are one struct" first; O: check whether 0x20ED00 belongs to a GCC unit.

## Status (2026-11-04, second struct/naming pass, 1554 -> 1559 matched)

Every step below was `make verify` byte-identical and committed separately (`struct:`, `names:`, `match:`, `wip:`).

- **S3 done** (5 commits): `Side` gained `flags0c` (u32 0x0C), `h2e`, `w100[0x13]` (0x100), SideMember `s0a/s0c/s0e` (all confirmed from matched code).
  28 matched files moved from private stride views (`g_9bdb54[]`, `g_9bdb62[]`, `g_9bdbb4..bc[]`, `g_9bdc9d[]`, ...) to `g_sides[i].field`; 4 unused
  stride views dropped from symbols.h. **Kept on separate symbols (reverted, verify failed):** FUN_0018cc20 (short view of i38 by `b*2`), FUN_0014ccb0 and
  FUN_0018b5f0 (`p = g_9bdc9d + s*0x248` base: one symbol lets CW CSE `s*0x248+g_sides`), FUN_0017d830 (first count read `g_9bdb55[off]`).
- **S4 looked at, not a struct:** 0x9BD0C0..0x9BD0F8 and 0x9BD140..0x9BD178 are runs of 8-aligned slots (separate globals, scene.h rule), left as scalars.
  0x9BBC10..0x9BBC3C (4 ints x 3, switch-indexed) left as scalars for now.
- **New headers:** `include/charres.h` (CharRes g_charRes[19] at 0x9BBD50, stride 0x98, 15 files), `include/practice.h` (PracticeOpts g_practice 0x9CB240 /
  g_practiceSaved 0x9E8AE0, 11 bytes, 10 files), `include/stage.h` (StageInfo g_stage 0x92F100..0x92F11F, was g_stageW/g_stageH + 12 scalars, 22 files),
  `include/sidework.h` (SideWork g_sideWork[3] at 0x9B408C, stride 0x24, 3 files). Layout confirmed for all four; member names mostly offset-based (guess).
- **Gauges (guess):** Side.i38 = power gauge (560 = 5 x 112), Side.i3c = skill gauge (224 = 2 x 112): practice option o6 fills them
  (`practice_applyGaugeMode`, was `gfx_setScreenSizeByMode`), `side_checkGaugeLevel` compares with (n+1)*112. Worth a PCSX2 check (write-watch 0x9BDB88/0x9BDB8C in a match).
- **Not a struct yet (evidence collected):** the 0x1DFBE80..0x1DFBF1F block (58 files; 0x80 is used as int, pointer and function pointer by different
  scenes = union-like). Two parked rows matched only when a store to `g_1dfbf0c` was written through the `g_1dfbed2` symbol (aliasing), so it is one object in the
  original. Switching the 58 files is a separate step that must be tested file by file.
- **Camera base:** a float store at 0x9BDB24 through `g_cam` (0x9BDB1A) becomes swl/swr, so CameraState is 4-aligned and very likely starts at 0x9BDB18 (open point of section 5, now supported by codegen).
- **Renames (21):** globals g_charRes, g_charSlot (likely), g_charResCount, g_practice, g_practiceSaved, g_stage (confirmed members), g_sideWork; functions
  practice_applyGaugeMode, practice_resetOpts, practice_optsChanged (likely), practice_clampOpts (guess), cam_outcode, stage_outcode (likely), stage_outcodeFar (guess),
  cam_clampScrollX/Y (confirmed), charRes_resetAll, charRes_clear, charRes_get (likely), side_clearStats, side_checkGaugeLevel (guess). No rename was reverted.
- **Parked retries:** 5 matched (0x354F80, 0x3550B0, 0x356C20, 0x357690, 0x356B80), 6 improved and re-parked (0x355740 83->90%, 0x18B7C0 89->99.4%, 0x31F610 40->67%,
  0x154310 85->85.5%, 0x354D30 77->92%, 0x3552C0 76->82%); not retried: the other 110 (no struct/name touches them, or siblings of a failed retry such as 0x3558B0/0x355A20), see section 4b.

## Status (2026-11-02, end of the first pass session)

- **S1 done** (3 commits): `include/menuctx.h`, all 14 files switched, byte-identical each step. Union-or-wrong-guess list stayed empty.
- **S2 done** (1 commit): `include/camera.h`, symbol `g_cam` at 0x9BDB1A, 12 members, 11 matched files and 3 nonmatching attempts switched, byte-identical.
  Result of the experiment: members of one struct did NOT change CW's code (1421F0 uses four members and stayed identical).
  An address can carry only one symbol name, so a struct base needs an address whose old symbol is renamed (base 0x9BDB1A; 0x9BDB10 was in use).
  Not yet in the struct (seen only in nonmatching/0x31F610): 0x9BDB24 float (`= 1.0f`), 0x9BDB28 and 0x9BDB2A shorts.
- **Names applied** (3 commits, byte-identical): 14 functions (table in section 2) and 4 globals (`g_menuCtx`, `g_slots`, `g_stageW`, `g_stageH`).
  `fn.py rename` now also rewrites include/*.h; `fn.py` unit names no longer follow renamed symbols (a rename must not move nonmatching/ attempts).
- **Not done:** S3 (`Side` accessors) and S4 (pair arrays); retest of parked groups E and G (they depend on S3); the unit-range fix (blocked, section 0).
- **Cannot be done yet:** PCSX2 confirmation, so names stay at their stated confidence.

## 1. Struct stages (each: change, `make verify`, commit)

| Stage | Change | Notes |
|---|---|---|
| S1 | `include/menuctx.h`: one `MenuCtx` for `*g_1c09bf8` (46 offsets), sub-struct `MenuIn` at 0x824 | Switch the 14 files in 3 steps of about 5 files. |
| S2 | `include/camera.h`: halfword block 0x9BDB1A..0x9BDB4F as one struct | Experimental: members of one struct can share a lui, separate symbols cannot. If a matched function breaks, revert that file and list it. |
| S3 | `Side` (g_sides 0x9BDB50, stride 0x248) accessors in the parked cluster | Only after S2. Retest parked group G (0x185EB0, 0x187B50, 0x18B7C0, 0x183930, 0x18EC60). |
| S4 | Pair arrays 0x9BD0F8/0x9BD178, 0x9BBB60/0x9BBCC0, 0x415xxx Slot arrays | Look before touching; separate 8-aligned scalars stay scalars (scene.h rule). |

### Struct-pass list from the file merges (2026-11-28, docs/FILE-SPLITS.md), in this order

A candidate file is only blocked when its units disagree on a type (each unit matched alone with its own private view). Each item lists the
merge it unblocks. After each fix, rerun `scripts/filemerge.py START END` and `make verify`.

| # | Item | Disagreement | Unblocks |
|---|---|---|---|
| T1 | **done 2026-11-29** (include/task.h). **`Task`** (`task_create` 0x155B50, task data block) | `task_create` returns `O151820 *`, `Task *` or `TObj *` in different units; last argument `int c` vs `Task *c`; function argument `void *` / `void (*)(void)` / `void (*)()`. One `include/task.h`: a `Task` struct with the union of the fields the private views use, and one prototype. The task pool (`task_initPool` 0x155A10: `g_9b07e0[256]` -> `&g_9b0be0[i]`) gives the stride. | 0x150CC0-0x151A70 (7 functions), 0x15D110-0x15D980 (3); also makes every `task_create` caller consistent |
| T2 | **done 2026-12-04** (no re-match: the definition stays `int`, the caller com_getReactionScriptId casts `(unsigned char)` at both calls; 0x13E1D0 merged by the merge tier). `FUN_0013e5e0` return type | Its caller FUN_0013e540 needs `unsigned char` (target masks the result with `andi 0xff`); it matched as `int FUN_0013e5e0(char *a)`, and switching the return type alone breaks it (34 bytes differ). Re-match it with `unsigned char`. | 0x13E1D0-0x13E6C0 (9) |
| T3 | **done 2026-12-04** (include/discfile.h `FileEnt`; merged). `g_366de0` file table (0x366DE0, 920 entries: name, ?, f8, sector f18) | Four private views: `struct F1A3D`, `F1A3E`, `F1A42`, `SceneEnt`. One struct in include/. | 0x1A3DB0-0x1A43F0 (6) |
| T4 | **done 2026-12-04** (include/padslot.h `PadSlot`, `g_padSlots[8]`; merged). `struct RbBuf` | `FUN_0016a3d0` takes `struct RbBuf *`; a caller passes `D_9B48C0 + a0 * 0x22e` as `unsigned char *` (0x22E-byte records: an `RbBuf` array at 0x9B48C0). | 0x16A050-0x16A650 (4) |
| T5 | **done 2026-11-29** (include/funcs.h, see below). Shared prototypes | Same callee declared differently between units: `FUN_0018efc0` (`char *` vs `void *` args), `FUN_003036d0` (`char *` / `void *`), `FUN_00303610` (`int` vs `void` return); `FUN_001a3420` (`int` vs `short` return), `FUN_00336a10`, `FUN_003365e0` (`int` vs `signed char` arg), `FUN_003059e0`; `FUN_0018e750` (`int` vs `void *`), `FUN_0018f420` (`int *` / `void *`), `FUN_0018f4b0` (`float *` vs `char *`). CW rejects the implicit pointer conversions, so one prototype per callee plus casts at call sites, verified per file. The return-type ones (`short`/`int`, `int`/`void`) need the real type. | 0x321490-0x321890 (2), 0x3059F0-0x306C90 (5), 0x170CB0-0x171380 (4) |

#### Status after T1 and T5 (2026-11-29)

- **T1 Task:** include/task.h (`Task`, 0x34 bytes; `Task *task_create(void *fn, char *name, int prio, int size, int arg)`). 70 private
  declarations and 41 private views are gone; uses go through `->work`. 30 units still have `{ char pad[16]; X *p; }` views of a task
  passed to a task function; they go with the naming/Actor passes.
- **T5 prototypes:** include/funcs.h, generated by scripts/funcs.py from the matched definitions (or the one declaration all units
  agree on), 2142 prototypes, later 1835 (definitions only), then 1915 after the one-at-a-time retest; private declarations removed from about 1300 units. config/funcs_exclude.txt lists 601 functions kept
  private: 529 make a caller fail to compile with the definition's types (mostly pointer types: CW rejects implicit pointer
  conversions) and 72 change a caller's code. Still private by class: 99 disagree with the definition (not yet tried), 72 have no C
  definition and disagreeing declarations, 167 use a unit-private type, 26 are also declared as objects.
- **Finding (narrow parameter/return types):** many callees are defined with `unsigned short`/`char` parameters or `short` returns,
  but most callers' code has no narrowing at the call (they matched with `int` declarations), and a caller with the narrow
  prototype gains `andi`/sign-extension code (FUN_0018efc0: definition masks `0xffff` itself, callers mask `0xff`). That fits original
  callers that called these functions without a prototype (or through an old-style `f()` declaration). Where a merge needs it, an
  explicit cast at the call reproduces a narrow declaration (`(unsigned char)a`, `(short)f(...)`, `(signed char)(x + 1)`).
  Tested 2026-11-29 on FUN_00336a10 (docs/LOG.md): `int f();` without casts does not match, but the definition's own prototype at
  every caller with the casts removed matches the whole image. So at least there the original had the real prototype, and the conflict
  pass's exclusion list over-counts (attribution by nearby names); per-name retests can move more functions into funcs.h.
- **Merges:** 0x321490, 0x170CB0, 0x3059F0 merged (17 files, 44 functions). 0x150CC0 and 0x15D110 now need T6.

| # | Item | Disagreement | Unblocks |
|---|---|---|---|
| T6 | **done 2026-12-04** (both ranges merged). Private structs with one name and two layouts | 0x15D110: `Obj` (`float f[4][4]` vs `V4 f[4]` + `f44`), `V4` (`{x, y, z, w}` vs `float v[4]`); 0x150CC0: `Rec`, plus `FUN_00150f20(unsigned char *)` given a struct pointer | 0x15D110-0x15D980 (3), 0x150CC0-0x151A70 (7) |

#### Status after T3, T4 and T6 (2026-12-04, docs/LOG.md "T3-T6 struct pass")

- **T3:** include/discfile.h `FileEnt` (0x20; sector count at 0x18 is a union `int w` / `long long d`: the units load it with lw or ld).
- **T4:** the 0x22E records are the 8 pad input slots (0x9B48C0..0x9B5A30). include/padslot.h `PadSlot`, `g_padSlots[8]` (was
  D_9B48C0); 12 units switched, 7 saved attempts keep their own views through the symbols.h rename technique.
- **T6:** one V4/Obj in 0x15D110; PanelRec/ObjRec plus definition prototypes with casts in 0x150CC0.
- **Merges:** 0x1A3DB0 (6 units), 0x16A050 (4, `--no-strings`, caller `unsigned short c`), 0x15D110 (3), 0x150CC0 (7, `" \0\0\0"` for a
  short string's 8-byte alignment). Every T-item range is merged; config/merge_attempts.tsv rows say `match`.
- **Left:** g_366de0 keeps its address name; pad_feedSlotCommand is still in config/funcs_exclude.txt (its caller's code change is solved
  in the merged file by `unsigned short c`, so a funcs.py retest may move it into funcs.h); filemerge.py could pad 1..4-byte literals when
  the pool needs 8 alignment (docs/MATCHING-TIPS.md "Short string literals").

### Actor (step 2, 2026-11-29)
- include/actor.h is the full 0x60C object (218 members from docs/ACTOR-CENSUS.md; census-uncertain ones marked; 0x100..0x1FF opaque).
- Done: units with `Actor *` variables use members (fun_001699c0 first, then scripts/actorconv.py: 16 units).
- 2026-11-29: actor.h included from symbols.h; 32 of the 79 raw users retyped (scripts/actorretype.py); 47 left (docs/LOG.md: task locals
  in other forms, private view structs, other access forms, 3 CSE changes, 8 unproven). Next: the private views (FUN_00141a70's Blk141 at
  0x3F0 suggests an embedded struct 0x3F0..0x480), indexed accesses for 0x100..0x1FF, names.

### S1 field table (g_1c09bf8, name `MenuCtx`, guess)

| Offset | Type | Seen in (FUN_00xxxxxx) | Notes |
|---|---|---|---|
| 0x00, 0x04, 0x08, 0x0C, 0x14, 0x18, 0x1C, 0x20 | int | 203960 203A70 2041A0 205C80 205D60 208150 208190 2081D0 | |
| 0x64, 0x65 | u8 | 204F50 205C80 | |
| 0x4F1, 0x4F6, 0x4F7, 0x4F9..0x501 | u8 | 208150 208190 2081D0 205C80 205D60 | 0x4F9..0x501 are set together |
| 0x524 | u8 table | 203960 | |
| 0x824 | `MenuIn` sub-struct: x, y (short), 0x82E/0x830 shorts, xo, yo, f30/f31 (+0x854/855), bx, by (+0x860/862), dx, dy (int, +0x864/868), f8c (+0x8B0) | 203CB0 204050 | name differs per file (f824/x, ...), types agree |
| 0xA94 | u32 | 204050 | flag word, `& 0x92400` |
| 0xAD9..0xB2D | u8 | 203D20 | nine bytes cleared to 0 or 0xFF |
| +0x8E | 1024-byte buffer | 2062C0 | `FUN_00127088(g_1c09bf8 + 0x8E, D_9BF240 + idx*1024, 1024)`; not yet in the struct |

**Union-or-wrong-guess list: empty** (no offset has two types or sizes in the 12 parseable views). Open points: 0x8E buffer and 0x824 pointer use in
the two raw `char *` files.

### S2 camera block (0x9BDB1A, name `CameraState`, likely)

Halfword fields, 2-byte spacing, so one aggregate (separate CW globals would sit 8-aligned). It ends where `g_sides` begins (0x9BDB50).

| Offset | Current name | Proposed | Evidence | Conf. |
|---|---|---|---|---|
| 0x1A | g_9bdb1a | `marginBottom` | scrollY + 448 = view bottom - 32; alt set g_92f11a = stageH - 32 (PCSX2). Was `top`: refuted | confirmed |
| 0x1C | g_9bdb1c | `marginLeft` | scrollX + 32; alt g_92f11c = 32 (PCSX2) | confirmed |
| 0x1E | g_9bdb1e | `marginRight` | scrollX + 608; alt g_92f11e = stageW - 32 = 1504 (PCSX2) | confirmed |
| 0x20 | g_9bdb20 | `scrollX` (volatile) | 31FE00 clamps to [0, g_92f100 - 640]; PCSX2: X 446..896, clamps at 896 = W-640 | confirmed |
| 0x22 | g_9bdb22.v | `scrollY` (volatile) | 31FE50 clamps to [0, g_92f102 - 480]; PCSX2: rests at 224 = H-480, drops when jumping (y-down) | confirmed |
| 0x2C, 0x2E | g_9bdb2c/2e | `viewTop`, `viewBottom` | = scrollY, scrollY + 480 (PCSX2); 1421F0 outcode bits 1 and 2 | confirmed |
| 0x30, 0x32 | g_9bdb30/32 | `viewLeft`, `viewRight` | = scrollX, scrollX + 640 (PCSX2); outcode bits 4 and 8; 18BC20 compares with +-32 | confirmed |
| 0x3C, 0x3E | g_9bdb3c/3e | `homeX`, `homeY` | constants 448/224 = home scroll ((W-640)/2, H-480); 151AF0 `(scroll - home) / home` = camera offset from home, -1..+1 (PCSX2) | confirmed |
| 0x4A | g_9bdb4a | `unk_4A` | 153520 subtracts it from o[0] under flag tests. PCSX2: unchanged during the landing camera shake, so `shakeOffset` is refuted; purpose unknown | unknown |

Stage extents 640x480 are the screen size; `g_92f100`/`g_92f102` are the stage width and height (confirmed: 1536, 704; 0x92F104/106 = W/2, H/2).
Also seen in PCSX2: 0x9BDB24 is a float, constant 1.0 (zoom/scale?, guess); 0x9BDB28 and 0x9BDB2A are shorts, not yet modelled. 0x9BDB18 tracks scrollY (224 -> 198 when jumping): a candidate for scrollY plus shake, and the struct may really start at 0x9BDB18 (open, user checks).

## 2. Names (apply with `fn.py rename ADDR NAME confidence`, verify each)

Evidence read from the sources in src/ and nonmatching/. Parked functions are named too.

| Address | Current | Proposed | Evidence | Conf. |
|---|---|---|---|---|
| 0x155A10 | FUN_00155A10 (parked, 52 refs) | `task_initPool` | Fills `g_9b07e0[256]` with `&g_9b0be0[i]`, clears `g_9affd0[256][2]`, resets block list `g_92f7c0`. `src/task_create.c` uses the same arrays. Called first in every scene init. | likely |
| 0x1558C0 | FUN_001558C0 | `sys_resetForScene` | Calls 31E7F0(0,0,0), 155A10, 14CC60, 14D1F0, 197F80, 19F540, then zeroes globals. Scene-init prologue. | guess |
| 0x14D1F0 | FUN_0014D1F0 (48 refs) | `slots_releaseAll` | Loops the 14 `Slot g_415dc0[]`, skips types 0x125/0x126/0x13E, calls 1B9280 and 14CA70 per slot, then clears globals. | guess |
| 0x14CC60 | FUN_0014CC60 | `slots_resetGlobals` | Resets g_8fe4c0 through 1BA088(-999) and 1BB010, then three flags. | guess |
| 0x31E7F0 | FUN_0031E7F0 (51 refs) | `gfx_setFadeColors` (was `gfx_setBgColors`) | Stores a, b, c, c into the four words at 0x1DA2A00..0C. `(0,0,0)` in 25 scene inits, `(0xFFFFFF x3)` once (scene 0x307_D). Four words with the last duplicated looks like a gradient: see PCSX2. PCSX2: the four words are the corner colours of the full-screen fade/transition quad (a,b top corners; c,c bottom), format 0xAARRGGBB, converted for the GS when drawn; all four 0x800000FF gave a blue flash, 0x80FF0000 red. | confirmed |
| 0x1A0D40 | FUN_001A0D40 | `side_flushPending` | For i<4: if bit i of g_9bdb08 is set, calls 19FFC0(i) and clears the bit. | likely |
| 0x1A0CC0 | FUN_001A0CC0 | `side_setReady` | `g_9bdae0 &= 0xFC; g_9bdad8 |= 3;` | guess |
| 0x1A0C00 | FUN_001A0C00 | `side_resetByMode` | Clears the low 2 bits of g_9bdae0/g_9bdad8; in GM_ENDLESS/GM_CHALLENGE sets `g_9bdad8 = 1 << (g_9e9720 ^ 1)`. | guess |
| 0x1762F0 | FUN_001762F0 | `result_resetState` | memset g_9ba240 (0x50 words), clears g_9ba220/230. | guess |
| 0x1768A0 | FUN_001768A0 | `result_createTask` | `task_create(FUN_001763F0, ..., 0xD8)`, fills the task data (self, arg, byte). | guess |
| 0x178450 | FUN_00178450 | `result_clearFlag` | `g_9bace8 = 0`. | guess |
| 0x1717D0 | FUN_001717D0 | `fx_initAll8` | Calls FUN_00171810(i, 255) for i in 0..7 (171810 is parked). | guess |
| 0x197F80 | FUN_00197F80 | `slots32_release` | Releases the 32 pointers in g_9bd3b0, calls 197FF0, clears g_9bd3a0. | guess |
| 0x303640 | FUN_00303640 | `gfx_swapQueue` | `g_1d11518 = g_1d11528; g_1d11510 = g_1d11520;` | guess |

Globals (names go through symbols.h and calib/symbols.tsv; only after S1/S2):
`g_1c09bf8` -> `g_menuCtx` (guess, 93 refs, the most-used global); `g_1c0a458` -> packet pointer for GS writers (22 refs, 8 parked functions
read it per store: see group B); `g_415dc0` -> `g_slots` (Slot[14], stride 0x4180); `g_92f100/g_92f102` -> `g_stageW/g_stageH` (likely).

## 3. PCSX2 checks

EE addresses are the ELF virtual addresses (the debugger memory view takes them directly, e.g. 0x009BDB20). Use breakpoints and memory write
breakpoints; for each, what to watch and what would refute the name.

| Claim | Where | Watch | Confirms | Refutes |
|---|---|---|---|---|
| 0x9BDB20/0x9BDB22 are the camera scroll | write-watch 0x009BDB20, 0x009BDB22 | Values while a stage scrolls | Change with screen scrolling, stay in [0, W-640] x [0, H-480] | Constant, or large values unrelated to the view |
| 0x92F100/0x92F102 are stage size | read 0x0092F100, 0x0092F102 | Value at stage load | Stage width/height larger than 640/480 | Equal to 640/480 on every stage |
| 0x9BDB2C..0x9BDB32 cull rectangle | read-watch these in 1421F0 (breakpoint 0x001421F0) | Return value vs on-screen position of the object | Returns 0 when on screen, bits 1/2/4/8 when above/below/left/right | Never non-zero |
| 0x9BDB1A/1C/1E are y-top, x-left, x-right bounds | breakpoints 0x00143280, 0x001432F0, 0x001433C0 | a1 (alt set) and the compared value | Hits when an object touches the screen edge | No relation to the screen edge |
| 0x9BDB3C/3E scroll range | breakpoint 0x00151AF0 | Result as the camera moves | Result goes 0 -> 1 across the scroll range | Value independent of scroll |
| 0x9BDB4A shake offset | write-watch 0x009BDB4A | During hits or impacts | Non-zero only for a few frames at hit events | Always 0 |
| FUN_0031E7F0 sets background colours | breakpoint 0x0031E7F0, write-watch 0x01DA2A00..0x01DA2A0C | a0/a1/a2 at each scene start; the screen background | (0,0,0) = black background at scene init; scene 0x307 (0xFFFFFF x3) = white. Four words with the last duplicate = gradient corners | No visible link to background or fade |
| 0x155A10 is the task pool init | breakpoint 0x00155A10, watch 0x009B07E0.. | Table of 256 pointers; first task_create after it | After the call `[0x9B07E0+4*i] = 0x9B0BE0 + i*size` | The table is built elsewhere |
| 0x1558C0 scene-init prologue | breakpoint 0x001558C0 | Call order on a scene change | Called once per scene init, before task_create | Called per frame |
| 0x1A0D40 / 0x1A0CC0 / 0x1A0C00 side helpers | breakpoints at these; watch 0x009BDB08, 0x009BDAD8, 0x009BDAE0 | Bits in a versus match vs endless/challenge mode | 0x1A0C00 sets `1 << (g_9e9720 ^ 1)` only in endless/challenge | Bits identical in all modes |
| 0x14D1F0 releases the 14 slots | breakpoint 0x0014D1F0 | Per-slot calls to 0x1B9280, 0x14CA70 | 14 iterations skipping slot types 0x125/0x126/0x13E | Fewer or no per-slot calls |
| g_1c09bf8 is one UI/menu object | read 0x01C09BF8 (a pointer) | Pointer target; fields +0x824 (x,y), +0xAD9..0xB2D | One heap object, fields change with menu cursor movement | Pointer changes object type between scenes |

## 4. Parked-row groups (hypothesis and first try)

Kept here so the pass can retest them after S1/S2. A: operand order only (0x203B00 first). B: GS packet writers (0x20B3F0). C: local-array
data layout (0x190DD0). D: dead switch blocks / beql (0x189E10). E: store/lui scheduling on adjacent globals (0x352210) - retest after S2.
F: loop register allocation (0x156140). G: `g_sides` accessors (0x18B7C0) - after S3. H: float constants kept at runtime (0x14AAF0). I: unrolling
and varargs (0x171810). J: sign-extend temporaries (0x196F10). K: constant-address folding (0x301AE0).

## 4b. Parked groups after the second pass (2026-11-04, 116 rows)

Groups A-K as above, re-assigned from the notes of all parked rows; N, L, M are new. Count = rows still parked.

| Group | Cause | Rows | Count |
|---|---|---|---|
| A | operand order only (addu/bnel operands) | 0x2039E0 0x203B00 0x203BA0 0x12F700 0x18BA10 | 5 |
| B | GS packet writers (per-store pointer reloads, s-reg count) | 0x20BE50 0x20BBD0 0x311C00 0x20CDE0 0x20B020 0x20B3F0 0x20C760 0x302410 0x31EB30 | 9 |
| C | data/section layout (tooling, 8-aligned .data range) | 0x31FF10 0x190DD0 | 2 |
| D | branch layout: dead blocks, beql/bnezl vs beq+nop, shared returns | 0x19C100 0x189E10 0x195EE0 0x2076F0 0x14DA40 0x33C3D0 0x13E750 0x194E10 0x1A3240 0x328790 0x152220 0x1531F0 0x33AAA0 0x17FBA0 0x163080 0x305940 0x12E930 | 17 |
| E | load/store scheduling around adjacent globals (not g_sides) | 0x352210 0x1A3130 0x15EE90 0x15ED90 0x185F10 0x20A460 0x336A10 0x302EA0 0x33C460 0x154310 0x31F610 0x152B10 0x150BA0 0x3282B0 | 14 |
| N (new) | lesson/challenge state machines on g_1dfbed2 + g_sides gauges: 0x1DFBE80 block aliasing, volatile reads, shared return tails | 0x354D30 0x355A20 0x3552C0 0x355740 0x3558B0 0x3555C0 | 6 (5 matched this pass) |
| F | loop / register allocation | 0x156140 0x17DB00 0x141B90 0x307FC0 0x3083A0 0x351510 0x12FE90 0x12F7F0 0x197620 0x314AB0 0x155A10 0x1A43F0 0x13B290 0x141CA0 0x309710 0x152150 0x205390 0x308520 0x3019D0 0x167A00 0x3396F0 0x17CFF0 0x18EC60 0x312100 | 24 |
| G | g_sides accessors (base register / lui order) | 0x185EB0 0x187B50 0x18B7C0 0x183930 0x18A250 0x185420 0x3114D0 | 7 |
| H | float constants kept at run time | 0x14AAF0 0x14AB80 0x14AA00 0x145BB0 0x145C20 0x145CA0 0x3414A0 | 7 |
| I | unrolling / varargs | 0x171810 0x3221B0 0x3225E0 0x14CF30 0x15C870 | 5 |
| J | sign/zero-extend temporaries, li/daddiu form, slti dest | 0x196F10 0x206190 0x32B7C0 0x357F00 0x181E10 0x1A3420 0x131E40 0x14D9E0 0x321AC0 0x13F360 | 10 |
| K | constant address kept in a register (not folded) | 0x301AE0 0x209F00 0x34B300 0x347DD0 0x344D10 0x19F0C0 | 6 |
| L (new) | call-argument / jal delay-slot scheduling | 0x197070 0x300E50 0x300830 | 3 |
| M (new) | inlined-helper residue (unfolded self-compares) | 0x1654D0 | 1 |

Next levers: N and the rest of E with a real struct for the 0x1DFBE80 block (all members via one symbol, inline casts, no pointer local); E camera rows
(0x154310, 0x31F610) with CameraState rebased at 0x9BDB18; G 0x18B7C0 (99.4%, register swap only) and A rows for the permuter.

## 5. Order and stop rules

1. S1 in 3 steps, then S2. After each step: `make verify`, `git add` the specific paths, commit. A step that breaks verify is reverted entirely.
2. Renames after S2, one `fn.py rename` at a time, `make verify` after each batch of up to 5.
3. Retest E and G parked rows only after S2/S3, one at a time, with `fn.py check`.
4. No batch restart until the report.
5. At the end of every pass: `make check-nonmatching` (every nonmatching/ attempt must still compile). Fix a clash without changing the attempt's code and prove it with `scripts/nmref.sh UNIT` (SAME); see docs/TOOLS.md.

## 5. PCSX2 results, 2026-11-02 (stage 1536x704, Practice)

Confirmed: scrollX/scrollY (0x9BDB20/22), g_stageW/g_stageH (0x92F100/102; 0x92F104/106 = W/2, H/2), the view rectangle 0x2C..0x32, the margin bounds
0x1A/1C/1E (renamed from top/left/right), home scroll 0x3C/3E, and FUN_0031E7F0 (now `gfx_setFadeColors`: called at every scene init with (0,0,0); word 0 alone
= 0xFFFFFFFF gave a white top-left triangle at the next scene change).
Refuted: 0x9BDB4A as `shakeOffset` (now `unk_4A`).
Still open (user, later): 0x155A10 task pool breakpoint; 0x9BDB18 vs 0x9BDB22 during a shake (does the struct start at 0x9BDB18?).

## Naming tier (2026-11-29)
Unnamed matched functions are now named at night by `batch.sh --tier naming` (docs/TOOLS.md "Naming tier"): 72 bundles todo
(`python3 -I scripts/naming.py status`). Review the `naming:` commits in the morning; names with confidence `guess` are candidates for a
human pass. Run the re-test list after a night with naming commits (renames touch src/symbols.h and saved attempts).

## Re-test list (run after every header, struct or naming pass; CPU)
1. `make verify` (and test-batch if batch.sh/fn.py changed).
2. `python3 -I scripts/check_nonmatching.py`: every saved attempt compiles; fix clashes with `REF=<before> python3 -I scripts/nmfix.py UNIT`.
3. `REF=<commit before the pass> scripts/nmcmp.sh`: SAME means the attempt's stored % holds (REF compiled in a worktree: same paths).
4. `python3 -I scripts/funcs_try.py BASEDIR`: excluded prototypes that a pass made compatible.
5. `python3 -I scripts/padscan.py`: parked/deferred attempts that match at another compiler pad (config/gap_pad.tsv candidates).
6. `python3 -I scripts/optsweep.py --parked`: pragma sweep of the parked attempts; phase 3 only for rows that improve.
