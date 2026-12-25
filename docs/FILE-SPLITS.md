# Source-file splits (evidence and verified merges)

The game code was built from many functions per source file. The tools here find adjacent functions that the layout
proves belong to the same file, then merge their one-function C units into one file and check that the image stays
byte-identical. Each file lists its evidence. A boundary that no evidence proves stays a unit boundary: units are only
merged where the evidence forces it.

## Method

- `python3 -I scripts/filesplit.py [--all] [--tsv OUT]` (CPU only, read-only) lists candidate files from these signals:
  - **shared** (strong for constants and strings): two functions up to 12 functions apart use the same constant or string. One copy in
    the image means one literal pool, so one file (CW deduplicates a string inside a file; two files would each emit
    their own copy). For `.data` this counts as weak, because a global can be shared across files.
  - **inverted** (strong): function j after function i uses an item that only j uses, placed before an item that only i uses. A
    file's data comes out in link order, in the same order as its text, so i and j cannot be in different files.
    Only sound when both items are that file's own data. An item is the exact address the code references, not the object
    around it, so an element of another file's table looks like a single-use item (0x192DA0 reads entry 14 of `g_3660c0`,
    0x366130, whose other entries functions at 0x175160 use), and a global used by one function may be defined in
    another file. So the edge is weak when any item between the two is referenced by a function more than 2 x SPAN
    functions from i..j (2026-12-25: 59 -> 49 candidate files; no merged file lost its evidence).
  - **divcheck** (split signal, listed as a conflict): one function has the divide-by-zero trap and a neighbour divides without it.
  - **pragma** (weak): the matched units' per-function pragmas, listed for each candidate.
  - A run of functions linked by strong edges, including everything between the two ends, is a candidate file.
- `python3 -I scripts/filemerge.py START END [--name UNIT]` (scratch worktree) merges the C units covering START..END.
  - **Inputs:** the units must all be matched.
  - **Merging:** each header statement is kept once; a function defined in the file gets its own signature as the
    prototype; a `()` declaration gives way to a prototype; any other disagreement between the units is refused.
  - **Strings:** each `extern char s_xxxxxx[]` used only inside the range becomes a C literal, and the merged unit owns
    the string pool's address range.
  - **Verification:** `make split` and `make verify`. A DIFFERENT image is restored.
- **String literals and `#pragma readonly_strings on`.**
  - **Default:** CW 3.0.1 b198 puts string literals in `.data`, one section per string.
  - **What the original shows:** jump tables (`.rodata`) and strings interleave in function order, so the original build
    had read-only strings.
  - **With the pragma:** the strings go to `.rodata`, still one section per string, deduplicated inside the file, in order
    of first use, 8-aligned, or 16-aligned when longer than 16 bytes. That reproduces the original pools exactly.
  - **Scope:** the pragma is the build default (top of `src/symbols.h`, 2026-11-28). Merged files that own their strings use literals; every other unit keeps `extern char s_xxxxxx[]`.
- **objdiff:** `fn.py check UNIT` reports a merged unit below 100% only from symbol names (an anonymous string label such as
  `@6` against the target's `s_3dc5a8`) and from function offsets inside the merged object. `make verify`, a byte-identical
  image, is the proof. `fn.py unitof ADDR` and `uname()` find the unit that contains a function, not only the one that starts at it.

## Verified files

Confidence **evidence**: the layout proves the functions share a file (the evidence column). Files merged on review
evidence only are listed separately under "Merged by review" below.

| File (unit) | Range | Functions | Evidence | Rodata owned |
|---|---|---|---|---|
| src/scene_attractleadersel.c | 0x1346C0-0x134930 | scene_AttractLeaderSel, FUN_001347f0, scene_LeaderSelect | string 0x3DC5A8 "LeaderDirector" used once in the image by 0x1346C0 and 0x134850 (deduplicated) | strings 0x3DC5A8-0x3DC5E8 |
| src/scene_leaderselectb.c | 0x15DA50-0x15DBA0 | scene_LeaderSelectB, scene_LeaderSelectC | string 0x3DD350 used by both | strings 0x3DD350-0x3DD360 |
| src/fun_0014ad20.c | 0x14AD20-0x14AF50 | FUN_0014ad20, FUN_0014adf0 | string 0x3DCDD0 used by both | strings 0x3DCDD0-0x3DCDF4 |

| src/fun_0015f340.c | 0x15F340-0x1601A0 | 2 | inverted .data: 0x361CF8 (only 0x15F6D0) before 0x361D00 (only 0x15F340) | none |
| src/fun_001769f0.c | 0x1769F0-0x176AB0 | 4 | constant 0x3DD6E8 used by all four | none |
| src/fun_00198140.c | 0x198140-0x1982C0 | 2 | string 0x3DE910 used by both | strings 0x3DE910-0x3DE91C |
| src/fun_001a1550.c | 0x1A1550-0x1A1AB0 | 2 | inverted rodata: 0x3DF380 (only 0x1A1600) before 0x3DF3A0 (only 0x1A1550) | strings 0x3DF390-0x3DF3B4 |
| src/fun_003128d0.c | 0x3128D0-0x312930 | 2 | constant 0x4037D0 used by both | none |
| src/fun_00334f60.c | 0x334F60-0x335420 | 2 | inverted .data: 0x3D2230 (only 0x335250) before 0x3D2288 (only 0x334F60) | 0x404910-0x404950 (existing) |
| src/fun_00358030.c | 0x358030-0x3581E0 | 2 | strings 0x405640, 0x405658 used by both | strings 0x405640-0x405668 |
| src/scene_cntdemoa.c | 0x1709D0-0x170C20 | 4 | string 0x3DD4D0 used by 0x1709D0 and 0x170B20. The units differed on `g_9b4868` (`char` / `unsigned char`) and `task_create`; the matching declarations are `extern char g_9b4868;` and `Task *task_create(void (*fn)(void), char *name, int a, int b, int c)` | strings 0x3DD4D0-0x3DD4E0 |
| src/fun_002fe460.c | 0x2FE460-0x2FEA80 | 2 | four strings 0x403070-0x4030C8 used by both | 6 strings 0x403070-0x4030D4 |
| src/fun_001a36f0.c | 0x1A36F0-0x1A3C40 | 2 | strings 0x3DF480, 0x3DF4E0 used by both. Strings stay extern: the pool holds strings used only from a data table. The units differed on `FUN_0010f948` and `FUN_00115fe8`; `(void *, ...)` and `(void *, int, char *)` match | none |
| src/fun_00349390.c | 0x349390-0x349950 | 2 | six strings 0x3D6750-0x3D6DA0 used by both (strings stay extern, same reason) | none |
| src/fun_00321490.c | 0x321490-0x321890 | 2 | string 0x403EC8 used by both (after T5: FUN_0018efc0/FUN_003036d0/FUN_00303610 prototypes) | none |
| src/fun_00170cb0.c | 0x170CB0-0x171380 | 4 | inverted .data: 0x363428 (only 0x1711B0) before 0x3635C8 (only 0x170CB0); strings stay extern (after T5 and FUN_00170ec0 taking the scene argument) | none |
| src/fun_003059f0.c | 0x3059F0-0x306C90 | 5 | rodata 0x403350 shared (after T5 casts in fun_003061f0/fun_003066e0 and one MenuEnt field name) | none |

**Totals (2026-11-29): 22 candidates made entirely of matched C units, 17 verified files (44 functions), 5 blocked (after T1 and T5; was 14 files, 33 functions, 8 blocked)
(listed below and in docs/PASS-PLAN.md "Struct-pass list from the file merges", Task first).**

Pool boundaries seen while doing this (evidence for the neighbours, not yet used):
- **Before 0x3DC5A8:** a jump table at 0x3DC590 used by 0x1322C0.
- **After 0x3DC5E8:** a jump table at 0x3DC5F0 used by code at 0x134C5C.
- This is consistent with link order on both sides, so neither neighbour is excluded from the file.

## Merged by review (confidence: review)

These files have **no layout proof**. They are name-prefix runs from docs/MERGE-REVIEW.md that the user accepted on review evidence:
calls between the units of the run, data that only the run's units use, functions called only from inside the run. Each decision
and its reason is in config/merge_review.tsv. `make verify` MATCH shows the merge keeps the image byte-identical; it does not prove
the boundary. If later evidence (a shared constant or string, inverted data order) puts a boundary inside one of these files, or
extends it, the file is split or regrouped.

| File (unit) | Range | Units | Review reason | Fixes the shared file needed |
|---|---|---|---|---|
| src/fun_0019f120.c | 0x19F120-0x19F270 | 4 (rand_) | internal calls (3 of 3), private data (table, seed) | none |
| src/fun_00321f70.c | 0x321F70-0x3221B0 | 5 (director_) | internal calls (2 of 2), private data (2 .bss) | none |
| src/fun_0019fdd0.c | 0x19FDD0-0x1A04B0 | 7 (side_ reset/clear) | internal calls (all 5) | none |
| src/fun_0030c780.c | 0x30C780-0x30D6C0 | 11 (stage_ anim) | internal calls (7, 7 called only from inside) | stage_stopAnimEntry takes the 4 arguments its caller passes; `(int)a`; stage_updateAnimStopTimers(a) |
| src/fun_0018db40.c | 0x18DB40-0x18E400 | 18 (com_/actor_ table getters, two runs as one) | internal calls (11 of 12) | `(void *)` casts on int-returning getters; actor_getCharBattleTable takes (int, int) and narrows inside |
| src/fun_003122f0.c | 0x3122F0-0x3128D0 | 13 (net_auth) | internal calls, private data (3) | g_1da29d0/g_1da29c0 one Ev type; FUN_00273a80/FUN_00347280 unprototyped; `(short)` at one FUN_001a3420 call |
| src/fun_001969b0.c | 0x1969B0-0x197440 | 10 (actor_ box contact/push) | private data (7 .bss, push table) | second local struct R renamed R6; g_9bd178 Obj97 *; casts for g_9bd148, g_9bd0c0, g_9bd140 |
| src/fun_00194950.c | 0x194950-0x1956D0 | 18 (actor_ hit checks) | internal calls, private data (2 .data) | actor_dispatchAttackCheck takes (int, int, int), narrows inside; `(short)actor_checkBoxPairs()` |
| src/fun_00307a00.c | 0x307A00-0x3087D0 | 16 (stage_ model tree) | private data (8 .bss, model pools) | g_1d33ba0 through `*(int *)&`; char[]/N307c60 casts; `&g_1d347a0`; stage_findNodeInTree old-style; Unal308480 packed again |

The fixes follow the T-item pattern: in one file, the definitions' prototypes replace each unit's own loose declarations, and CW
rejects implicit pointer/int conversions. Where a declaration changed the code (an `andi 0xff` or a `short` sign extension the old
declaration produced), the definition takes the caller's view and narrows inside, or the caller casts. Every file: make verify MATCH
(2026-12-08).

## Not merged yet (reason)

0x13E1D0-0x13E6C0 (9 functions) merged 2026-12-04 by the merge tier after T2 (a cast at the caller, docs/PASS-PLAN.md).

Since 2026-12-04 the merge tier (scripts/mergetier.py, docs/TOOLS.md) tries new evidence-backed candidates at every batch pre-flight;
its results are in config/merge_attempts.tsv, and name-prefix runs (no layout evidence) are listed in docs/MERGE-REVIEW.md.

The T-item ranges are all merged (2026-12-04, docs/PASS-PLAN.md "Status after T3, T4 and T6"): 0x1A3DB0-0x1A43F0 (6, T3 FileEnt),
0x16A050-0x16A650 (4, T4 PadSlot; `--no-strings`, caller `unsigned short c`), 0x15D110-0x15D980 (3, T6 V4/Obj), 0x150CC0-0x151A70 (7, T6
PanelRec/ObjRec and casts; the 2-byte " " literal written `" \0\0\0"` for its 8-byte alignment). Merged later (2026-12-06): 0x32C930-0x32CDD0
(the void/int declaration was not the blocker: see the table below).

| Range | Functions | Disagreement | Fix |
|---|---|---|---|
| 0x32C930-0x32CDD0 | 4 | not the declaration (`int` alone gives the same code for 0x32C930): three units defined their own `struct Obj` (one task object; unified to the 0x32CC50 one, `cnt` = `v38`), and 0x32CC50 has the s0/s1 swap in a file >= 4089 bytes at every pad, so the merged file is kept at 3748 bytes (tab indentation, desc texts in config/naming_desc.tsv) and listed in config/size_small.txt | merged 2026-12-06 |

filemerge tries each unit's variant of a disagreeing declaration (up to 16 combinations) and `make verify` decides. The eight T-item
ranges failed in every combination: CW rejects the implicit pointer conversions, and the return-type cases change code.
