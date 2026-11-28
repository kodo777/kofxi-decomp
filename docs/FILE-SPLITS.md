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
  - **Scope:** merged files that turn strings into literals start with the pragma. Every other unit keeps `extern char s_xxxxxx[]`.
- **objdiff:** `fn.py check UNIT` reports a merged unit below 100% only from symbol names (an anonymous string label such as
  `@6` against the target's `s_3dc5a8`) and from function offsets inside the merged object. `make verify`, a byte-identical
  image, is the proof. `fn.py unitof ADDR` and `uname()` find the unit that contains a function, not only the one that starts at it.

## Verified files

| File (unit) | Range | Functions | Evidence | Rodata owned |
|---|---|---|---|---|
| src/scene_attractleadersel.c | 0x1346C0-0x134930 | scene_AttractLeaderSel, FUN_001347f0, scene_LeaderSelect | string 0x3DC5A8 "LeaderDirector" used once in the image by 0x1346C0 and 0x134850 (deduplicated) | strings 0x3DC5A8-0x3DC5E8 |
| src/scene_leaderselectb.c | 0x15DA50-0x15DBA0 | scene_LeaderSelectB, scene_LeaderSelectC | string 0x3DD350 used by both | strings 0x3DD350-0x3DD360 |
| src/fun_0014ad20.c | 0x14AD20-0x14AF50 | FUN_0014ad20, FUN_0014adf0 | string 0x3DCDD0 used by both | strings 0x3DCDD0-0x3DCDF4 |

Pool boundaries seen while doing this (evidence for the neighbours, not yet used):
- **Before 0x3DC5A8:** a jump table at 0x3DC590 used by 0x1322C0.
- **After 0x3DC5E8:** a jump table at 0x3DC5F0 used by code at 0x134C5C.
- This is consistent with link order on both sides, so neither neighbour is excluded from the file.

## Not merged yet (reason)

| Range | Functions | Reason |
|---|---|---|
| 0x13E1D0-0x13E6C0 | 9 | **Type disagreement between units.** FUN_0013e540's unit declares `unsigned char FUN_0013e5e0(void *)` (the target masks the result with `andi 0xff` after the call); the definition matched as `int FUN_0013e5e0(char *a)`. In one file both cannot hold. Changing the definition to return `unsigned char` breaks its own code (34 bytes differ). The fix is a re-match of FUN_0013e5e0 with the `unsigned char` return, a lead for the type pass. Evidence: table 0x3DC870 (`tbl_3dc870`) used by 0x13E1D0 and 0x13E6A0. |
| 0x150CC0-0x151A70 | 7 | Refused: `task_create` is declared with three different private struct return types in the units (`O151820 *`, `Task *` with `int c`, `Task *` with `Task *c`). These need one shared `Task` declaration first (struct pass). Evidence: 0x3DD0B0 used by 0x150CC0 and 0x151820. |
| 0x15D110-0x15D980 | 3 | Refused: `task_create` declared as `TObj *` and `Task *` (same cause). Evidence: 0x3DD320 used by 0x15D110 and 0x15D790. |
