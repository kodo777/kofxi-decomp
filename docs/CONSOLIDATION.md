# Consolidation: from one function per file to original-style translation units

Status: plan, with one pilot (2026-12-25). Nothing here changes the matching workflow: units stay one function per file until a
whole candidate file is matched.

## Why
The matching build compiles every function as its own unit (`src/fun_XXXXXXXX.c`), each with private copies of the types, externs and
helpers it needed. That was the fastest way to match, but it is not the game's source: SNK compiled a few dozen files, each with shared
headers, file-local `static` functions and one string pool. The goal after matching is source that reads like that and still builds
byte-identical. Linking stays with GNU ld (no overlays; no need for mwldps2).

## Inputs
1. Proven same-file runs (docs/FILE-SPLITS.md 'Verified files', scripts/filesplit.py): shared strong rodata literals, inverted
   single-owner data order. 59 runs covering 705 of 2985 functions (2026-12-25); the merge tier already joins fully matched ones.
   An inverted edge counts only when no item between its two items belongs to code far away (filesplit.py, 2026-12-25: 49 runs).
2. Other file-boundary evidence (LOG 2026-12-25, item 9b): duplicate literals (1 exact boundary, 13 narrowed); a static callee
   defined earlier in a file lets CodeWarrior keep argument registers live across the call (item 8), so a target that does this is
   positive same-file evidence and a target that does not rules it out (see the pilot).
3. An external file list: file names, with the functions of each file in order, mapped onto our addresses by shared strings,
   constants, callees and function shape (local working table, build/; not in git). Each file maps to one contiguous block of our
   functions, so it gives names and likely boundaries for runs the layout cannot prove. It is a cross-check, not proof: a boundary
   is used only where layout evidence agrees or nothing contradicts it, and a disagreement sends the layout evidence back for review
   (it found the unsound inverted edges of item 1). Names of files come from it only after review.

## Method (per candidate file)
1. Merge tier (scripts/mergetier.py / filemerge.py): all units of the run joined in address order, string literals owned by the file,
   `make verify` MATCH. This is the mechanical step and it already runs nightly.
2. File-local functions `static`: only where every call and every address reference (lui/addiu pair or data word) is inside the
   file. Its prototype leaves include/funcs.h (gcc, in the port build, rejects a static after a global declaration). Each one verified on its own: static knowledge can change the caller's code (pilot: 1 of 4 changed it).
3. One declaration per function: every extern takes the definition's signature (return and scalar parameter types exactly; pointer
   parameters the definition's struct types once they are shared). These go into shared headers by subsystem (include/stage.h,
   include/obj.h, ...) instead of per-file extern lines.
4. Types: per-file private structs replaced by one shared type per real structure (include/*.h), duplicates within a file merged,
   member names from the struct passes (docs/PARKED-GROUPS.md, scripts/membername.py). A type used by one file only stays in it.
5. Data: file-local globals `static` where the evidence allows; rodata order already follows the file (the merge tier checks it).
6. After every step `make verify` (byte-identical) and the port census; a step that changes a byte is undone and recorded here.
Automation later: steps 2-3 can run in the merge tier (CPU only, per-function try and verify, as filemerge.py does for
declarations); step 4 needs judgement (struct pass, analyst agent).

## Pilot: src/fun_00150cc0.c (0x150CC0-0x151A70, 7 functions, merged 2026-12-04)
What was there: the merge tier's join of 7 units: 8 private typedefs (two identical under different names, P78 and P70), 14 extern
prototypes, 6 string literals owned by the file.
- statics: 4 functions qualify (calls and address references only in the file). stage_createPanelTasks, stage_PanelTask and
  stage_createObjectTasks static: byte-identical. stage_calcParallaxPos static: DIFFERENT, two instructions swapped in its caller
  stage_createPanelTasks (lh v0,164(sp) / sb a0,200(sp)): the caller is scheduled with the static callee's known register use. So in
  the original stage_calcParallaxPos was global although nothing outside calls it (the item 8 mechanism; 0x192D60 is the same case).
- prototypes: 12 of the 14 externs disagreed with their definitions (void vs int returns, unsigned short vs int / short parameters,
  each file's own struct names). With the definitions' return and scalar types (pointers as void *): byte-identical. So one shared
  declaration per function works here; the pointer types wait for shared struct types.
- duplicate types: P70 replaced by the identical P78: byte-identical. The other 6 private types are used by this file only; Q has
  same-named but different structs in 3 other files (rename when shared).
- rodata: nothing to do (the merge tier already gives the file its string pool in order). The `" \0\0\0"` literal that pads a string to
  8-byte alignment stays until the whole pool is in one file and the padding can be checked as natural.
Result: the file with 3 statics, the definitions' prototypes and one type fewer builds byte-identical (branch consolidation-pilot).
What broke: only the one static whose callee knowledge changes scheduling. Nothing broke from shared prototypes or merged types in
this file; the larger risk is elsewhere: attempts (not matched files) declare partners with prototypes that conflict with their
definitions (0x176DB0, item 8), so consolidation is for fully matched files only.

## Blockers (fix before the consolidation work starts)
- Fixed 2026-12-29 (wave 0; docs/TOOLS.md 'Merge tier'), recorded here for the history:
- **filemerge.py: rename-out #defines of a later unit land after the shared #include** (found 2026-12-26, merging 0x304290 + 0x3046E0).
  A unit that keeps its own declaration renames the shared one out of the way (`#define X X_shared_h` / `#include "symbols.h"` /
  `#undef X`). In a merged file the `#include` is kept once, from the first unit, so a later unit's `#define`/`#undef` pairs come after
  it and no longer rename anything: the shared declaration and the unit's own collide ("identifier ... redeclared") and the merge fails to
  compile (filemerge restores, nothing breaks, but such a merge cannot match). With the pairs moved in front of the one `#include` the
  pilot merge matched. Fix in filemerge.py: gather every unit's rename-out `#define`s before the first `#include "symbols.h"` and their
  `#undef`s right after it (deduplicated), keeping per-unit local declarations where they are; refuse when two units keep conflicting
  declarations of the same renamed name. Many adopted units (2026-12-26) use rename-outs, so most merges of them hit this.

## Next
- Shared headers for the stage subsystem (the 12 stage_* / obj_* prototypes above), then re-run the pilot with them.
- Step 2 as a merge-tier pass: per function, static, verify, keep or record "global in the original (callee knowledge)".
- A census of extern/definition disagreements over all matched files (cost of step 3 per subsystem).
- **Dead-stripped stand-ins (2026-12-27, user)**: 0x31BDA0, 0x31B5E0, 0x313590, 0x319010 and 0x324E30 each carry their own
  `dstrip_isNegative` (config/dstrip_units.txt): a double comparison compiled before the function, which the original linker dropped.
  Where they share an original file, one dead-stripped function in that file should replace the stand-ins when it is consolidated
  (the double state then comes from it once, or from a real function of the file that compiles double code first). Evidence as of
  2026-12-27: 0x319010 and 0x31B5E0 are in the proven run 0x3177C0-0x31BDA0 (9 functions, strong rodata 0x4037B0 shared by
  0x3177C0, 0x318350 and 0x31B5E0; docs/FILE-SPLITS.md). 0x31BDA0 starts at the run's end and 0x313590 lies before it (0x313590-0x3177C0
  has no join edge yet), so both are adjacent but not proven to be in that file; 0x324E30 is 0x9000 further on, a separate region
  with no evidence for the same file. Check each against the layout evidence before merging, and verify the merged file with the
  single stand-in (or none) before dropping the per-unit entries from config/dstrip_units.txt.

## Waves (approved 2026-12-29, revised 2026-12-30)
- Wave 0: the rename-out blocker (above). Wave 1: layout-proven ranges, smallest first, by `mergetier.py --only` in this order;
  wave 2: single-range files with layout + file-list evidence, after a full test-batch. One file per commit, byte-identical.
- First wave 1a pass (2026-12-30): 0 of 18 merged. 8 failed on types (units of one file declaring one global or struct differently),
  7 on string pools, 1 DIFFERENT (0x330970), 1 .bss range (0x1983B0), 1 parse (PORT_TYPE definition, 0x166EB0).
- Revised order (user, 2026-12-30): types first. Each global/struct the units declare differently gets one shared include/*.h type,
  every user switched to it (fn.py check + make verify, layout rows in config/struct_layout.tsv), committed `types: ...`; then the merge.
- String pools: classified before falling back to extern strings (docs/TOOLS.md 'Merge tier'): data used inside the range or by
  nothing -> extern; used by code outside -> a boundary question in docs/MERGE-REVIEW.md, not merged. First classification: 0x14B090
  shares its pool with 0x14BA80-0x14BD10 (the next candidate, whose merge failed too): possibly one file.
- Open boundary question: 0x136040-0x1370B0 (merged with its strings extern, 2027-01-02). Its string pool 0x3DC640-0x3DC68B holds ""
  (0x3DC650) and "LR" (0x3DC688), which 0x139620 uses too. Rule (user, 2027-01-02): extend to the smallest range the pool needs
  (0x136040-0x139D50) only if other evidence (layout, calls, data) also links it to 0x139620; a shared empty string alone is not enough.
  Found so far: no strong layout edge, calls only between neighbours.
- Dropped: 0x15B9D0-0x15CA40 (types unified, merged file MATCHes) has no filesplit evidence since the 2026-12-25 rule (its inverted
  edges cross data of the fx script functions 0x157xxx-0x15Axxx, 0x35E960..); the layout hints at a larger file from ~0x157900.
- 0x3177C0 (two dead-strip stand-ins): the exact config/dstrip_units.txt change (collapse to one stand-in) goes to the user first.

