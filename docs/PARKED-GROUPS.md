# Parked groups: cause and techniques (prompt context for the parked tier)

`python3 -I scripts/fn.py brief ADDR` prints the section for a row's group (from docs/PARKED.tsv, overridden by config/parked_groups.tsv)
plus the row's own notes; `batch.sh --tier parked` puts that text into the Opus prompt. Group letters are those of docs/PASS-PLAN.md
section 4e (N: label alignment, added with the compiler diagnosis). Since 2026-12-14 most rows' group comes from the diagnostic
compiler (scripts/explain_all.py, group_src `explain` in docs/PARKED.tsv): it names the back-end mechanism (delay-slot fill D,
scheduler pick E, colouring F, operand order A), which can differ from the source-level guess the plan/notes gave (e.g. a constant
kept in a register, K, shows up as moved instructions, E); brief also prints the row's word-by-word diagnosis, and
`fn.py explain ADDR` reruns it on the working copy. One section per letter, starting `## <letter>`; keep each short and concrete: what the difference looks like, what has
matched before (with the function), what is known not to work. Tips in full: docs/MATCHING-TIPS.md.

## A — operand order only
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
The instruction stream is right but one `addu`/`and`/`or` has its two source registers swapped (or a compare has its operands the other way).
- Swap the C operands (`a + b` vs `b + a`), and try the comparison written the other way round (`x < y` vs `y > x`): it changes register
  allocation, not only the `slt` operands (MATCHING-TIPS "Comparison operand order").
- Where the temp is assigned matters even when the scheduler hoists it (FUN_001876a0); an index temp changes register choice: inline it
  (FUN_0030c780).
- If only registers differ (diffkind `register`), the permuter is the tool; these rows reach Opus after a parked-permuter run.

## B — GS packet writers
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
Functions that fill GS/GIF/DMA packets (128-bit `sq`, 64-bit `sd` headers) at a fixed buffer (g_1dde510, g_1c0a458, g_1cc2480 ...).
Typical difference: the target keeps the packet base in one register (`lui/addiu t4`, every store `0x..(t4)`) and reloads volatile
pointers per store; ours folds each store to its own `lui/%lo` or hoists constants into s-registers.
- Base in a register: `char *b = g_1dde510; *(int *)(b + 0x80) = ...` or a struct-typed extern (`struct S510 g_1dde510` via `char *b`).
  For these buffers the char-base form is what the original did (unlike struct members: MATCHING-TIPS "Struct members, not aliases").
- 128-bit zero stores: `typedef int Q __attribute__((mode(TI)));` gives `sq zero` (FUN_0031ea90).
- Tested 2026-11-16 on the smallest member (0x31EA90): CodeWarrior `asm { }` blocks, `asm void f()` and `asm("...")` all compile under
  mwccgap, but they are not a lever: CW schedules the block's instructions with the rest (an `addiu` inside the block was folded away),
  an empty `asm { }` is no scheduling barrier, and `#pragma optimizewithasm off` changed nothing. Do not spend the attempt on inline asm.
- Rows of this group below 80% are deferred (docs/PARKED.tsv); the ones above get one attempt per phase.

## C — data/section layout (tooling)
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
Code matches; the image differs because of where a table/template/string lands. Since 2026-11-16 a unit may own any 4-aligned range:
`fn.py start ADDR --rodata START END` with exactly the unit's own bytes (jump table, constants, local-array templates), no stand-ins for a
neighbour's string head (MATCHING-TIPS "Data ranges need not be 16-aligned"; 0x148E90, 0x3212A0, 0x31FF10, 0x14D2F0 matched this way).
objdiff may stay at 98-99% because a local template is `@7` in our object; `make verify` byte-identical is the match.

## D — branch layout (dead blocks, branch-likely, shared returns, switch order)
**Rule (b198 BE_schedule.c, the delay-slot filler; checked against the native source 2026-12-11).** For each branch, in this order:
1. An instruction of the branch's own block that the scheduler left for the slot goes in. Nothing else happens.
2. Otherwise, with optimisation on, the target block's first instruction is used:
   - **The target has exactly one predecessor:** it is *moved* into the slot. The target loses it, so no duplicate is visible.
   - **The target has two or more predecessors:** it is *copied* into the slot. The target keeps its own copy for the other ways in,
     and the branch skips past it. That kept copy is the "dead" instruction at the head of the target.
   - **A conditional branch becomes branch-likely (`beqzl`, `bnezl`, ...) in both cases.** An unconditional `b`/`j` stays as it is.
   - If the instruction after the used one is a plain `b L`, the branch is retargeted straight to `L`.
3. Otherwise a `nop`. That happens when `no_branch_likely` is on, the target's first instruction is itself a branch, a label or
   pinned, or (b198 only) it is marked kind 5.

**How to steer it from C:**
- **Want branch-likely plus a duplicate (target has it, ours doesn't):** give the target block a second predecessor. Make two
  paths reach the same code: a shared tail (`goto` or the same statement after an if/else), a loop head also reached by `continue`, or
  a `break` into code that the fall-through also reaches.
- **Want a moved slot (target has no duplicate, ours does):** give the target block only one way in. Duplicate the shared tail into
  each branch, use `return` in place of `break` + common exit, or split the `||`.
- **Want a nop or a plain branch (target has no branch-likely):** `#pragma no_branch_likely on` around the function. Or make the
  branch's own block supply an independent instruction (rule 1): an assignment the branch doesn't depend on, placed just before the
  `if`.
- **Want branch-likely but have a nop:** the target's first instruction is blocked (a label or call there, or it depends on the
  branch). Reorder the statements at the head of the target.
- The branch-likely forms in "Control-flow idioms" (MATCHING-TIPS) are all instances of this rule.
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
- Sweep 2026-11-25 (19 D rows improved): `no_branch_likely on` (5) and `opt_repositioncode on` (4) are the usual levers for the
  bnez+nop / unfilled `b; nop` / dead branch-likely copy pattern; `opt_rebuildconditionals off` for 0x19C100's folded ==0/-1 test.
- Branch polarity follows the if-body order: put the case the target falls into first, the branched-to case last (FUN_001541c0).
- `return` inside a loop vs `break`, `r = ...; break;` vs direct return, `||` early returns, switch with/without `default:`, a dead
  `li v0,K; b end` block = its own `case K: return K;`: MATCHING-TIPS "Control-flow idioms" and "Pass 5" list the exact signatures.
- `beqz a; move; b else-part` at the top = `switch (a & 0xff) { case 0: ...; return; }` then the other path (FUN_00180c40).
- Tail `beqzl v0; li sN,-1; move v0,sN` = `x = call() ? x : -1; return x;` (FUN_001890f0).
- 0x19C100 (9 forms) and 0x189E10 were studied in pass 5 without success: the dead blocks there did not appear from any form tried.

## E — load/store scheduling around adjacent globals
**Rule (b198 Scheduler.c, list scheduling per basic block; checked against the native source 2026-12-11).**
- It runs twice: before colouring (registers still virtual) and after.
- Of the instructions whose inputs are ready, the scheduler takes the first in **source order**, unless a later one is strictly
  better by, in this order:
  1. it has reached its latest start cycle while the current pick has not;
  2. it uncovers more successors (instructions that wait only on it);
  3. it has a greater height (longer path to the end of the block);
  4. *before colouring only*, its class is lower: move < no-result (stores, branches) < other arithmetic < load < result-from-nothing
     (`lui`/`li`).
- **A tie keeps statement order.** When a register class is full before colouring, all of this is replaced by "take the
  instruction that frees the most registers".
- **Memory:** two accesses to *different named globals* never depend on each other (alias analysis), so their order is free and
  decided by the rules above. An access through a pointer, or to a global that may be aliased (address taken, array, struct accessed
  through a pointer), is ordered against the accesses it may alias. Volatile accesses keep their order.

**How to steer it from C:**
- **Two stores to different globals in the wrong order:** swap the two statements (equal height and class, so source order
  decides).
- **A load placed too early or too late:** change what depends on it. A load whose value feeds a longer chain has greater height and
  goes first. Splitting `a = b = 0` or merging it changes which store "uncovers" the other.
- **A reload after a store:** the store and the load may alias. Write through the struct member rather than a pointer, or the
  target writes through a pointer here (then so must we).
- **Order differs only before colouring** (a `lui` or `li` sinks next to its use): rule 4. A constant used once is class 4 and goes
  last among ties.
- For struct globals, use the struct member (`g_sides[0].field`), never an alias symbol inside the struct.
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
- Sweep 2026-11-25 (13 E rows improved): `opt_propagation off` (3), `no_branch_likely on`, `opt_common_subs off`. For store/load order that
  ignores the source, try these before more statement or volatile permutations.
The target loads/stores neighbouring globals in a different order, or reloads one after a store.
- A volatile global (or one written through a pointer) forces the reload; try `volatile` on subsets of the globals involved (0x352210 did
  not crack with all 32 subsets of five globals: then the order comes from statement order, not volatility).
- Statement order and chained assignment (`a = b = 0`) change the store order; a call result in a local first lets CW reload a global
  after the call (FUN_00178170).

## F — loop / register allocation
**Rule (b198 Coloring.c, Chaitin colouring per register class; checked against the native source 2026-12-11).**
1. **Simplify.** Virtual registers are numbered in **creation order** (roughly the order their first definition appears in the IR,
   which follows source order). Simplify scans them by number, low to high, and pushes each one whose degree is below the number of
   registers onto a stack. It repeats until none is left. When only high-degree ones remain, the one with the lowest cost/degree is
   pushed as a spill candidate (loop-weighted use count; compared in x87 precision).
2. **Select.** The stack is popped, so the **last-created register is coloured first**. Each gets the **lowest-numbered register**
   that no already-coloured neighbour holds. The set of usable registers starts with the scratch registers and grows one at a time
   in the class's allocation order (s-registers after the scratch ones) when nothing fits.
3. **Consequence:** among values live at the same time, the earliest-created one ends up in the highest register (s2 > s1 > s0,
   t-regs likewise). Coalesced moves share a node; a value never live across a call stays in a scratch register.
4. **Numbering, measured (2026-12-14, the IGRAPH record):** user variables first, in **declaration** order, then the compiler
   temporaries `@NN` (CSE, zero-extension of an `unsigned char`, address constants), then the code generator's values. So no
   declaration move puts a variable after a temporary; to colour a variable before a temporary, turn the temporary into a variable
   declared before it. pad_pollAll (0x1A21D0) matched that way: `@72 = i & 0xff` (zext) -> `int k = i;` first in the loop body,
   used for the index and the int arguments (the `unsigned char` callees still take `i`). `fn.py colorsolve ADDR` replays
   simplify exactly from the compiler's own graph and says which value must be created first, or whose use count must change.

**How to steer it from C:**
- **Two values with swapped registers:** swap the order in which they are first *assigned* (not declared). The value whose first
  assignment comes later gets the lower register. This gave 0x314AB0 its full register match, where declaration order had no effect.
- **Declaration order matters only when it changes creation order:** initialised declarations are assignments, so
  `int a = x, b = y;` vs `b` first swaps them (0x31EB30 matched this way: `hi` declared after `lo4`; FUN_00163500 `*s, *d`).
  scripts/declsweep.py tries this mechanically.
- **A value is in an s-register where the target has a t-register, or the reverse:** it is (or isn't) live across a call. Move its
  computation after the call, or keep a copy across it.
- **Saved registers wrong inside a loop:** move the loop body into a `static inline` helper called from the loop
  (`static inline void pad_update(unsigned char i)`, 0x17D2E0: s0/s1/s2 fixed, 82.5% -> 96.2%). The inlined copy creates its
  temporaries at the call site, which changes the creation order.
- **Extra temporary in a register:** CSE or copy propagation created (or merged) a value. `#pragma opt_common_subs off` (6 F rows)
  or `opt_dead_assignments off` changes which values exist.
- **Residue:** b198 reads an uninitialised operand flag (stack residue), so a register-only difference can be layout, not C. Run
  `python3 -I scripts/ubprobe.py ADDR` before spending attempts. The 2026-12-11 run found no parked row that matches by
  residue alone.
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
- Sweep 2026-11-25 (15 F rows improved): `opt_common_subs off` (6) is the main lever for register-rotation-only rows, then
  `opt_dead_assignments off`.
- Pointer vs index loops: `do { } while (i < N)` with an index matched where pointer increments needed more instructions (FUN_0031ff10);
  a pointer type change cracked FUN_00309710; one statement split cracked FUN_00148890 and siblings.
- A rolled small constant-count loop with stray nops before `bnez` = `#pragma opt_unroll_loops off` (FUN_00197950).
- Register-only rows go to the parked permuter first.

## G — g_sides accessors
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
`g_sides[s]` (0x248-byte side records): use the member form; for a stride across sides from a field,
`(T *)((char *)&g_sides[0].field + i * 0x248)`; for a 2-D table on a member, cast the member base `((int (*)[146])g_sides[0].wc0)[s][n]`
(FUN_001645E0). Never declare a symbol inside g_sides.

## H — float constants kept at run time
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
The target materialises a float constant at run time (`lui/mtc1`, or a load from a table) where CW folds it, or the reverse.
- Leave float-to-integer conversions implicit (FUN_0014D830); a float read-modify-write with a call on the right is ONE statement
  (pass 5, 9 rows with 0x148990).
- Open: FUN_0014aaf0 / FUN_0014ab80 (MATCHING-TIPS "Open: float constant folding").

## I — unrolling / varargs
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
Loop shape: the target's loop is rolled where CW unrolls, or unrolled where CW keeps it rolled.
- **Rolled in the target, unrolled (or lq/sq) in ours: write the element loop explicitly.** 0x166EB0 matched 2026-11-16 (group test):
  two 32-byte local tables copied with `P *s = g.p, *d = t.p; int n = 8; do { *d++ = *s++; } while (--n > 0);` over 8 x {short,short};
  a struct assignment gave lq/sq and a short-array for loop got unrolled. `#pragma opt_unroll_loops off` is the other lever (0x14CF30).
- **Unrolled in the target, rolled in ours: unroll by hand in the source.** 0x12E9C0's first fill loop matched as
  `do { p[0] = ..; p[1] = ..; ...; i += 8; } while (...)`; use the target's unroll factor and its trip-count test.
- Varargs (0x19B810, 0x19B8C0, 0x31EF60, 0x15C870): `__builtin_next_arg(a) - (n >= 8 ? 0 : (8 - n) * 8)` gives the frame, but CW folds the
  constant n so the target's runtime `li v1,n; slti` test is missing; `__builtin_args_info(0)` crashes the compiler, `__builtin_va_start`
  does not exist, a volatile n stores to the stack. Unsolved: skip the varargs members unless there is a new idea.

## J — sign/zero-extend temporaries, slti destination
**Rule (b198, measured 2026-12-12):** `<` and `>=` give `slt(i) $vN` exactly when the emitted branch is `bnez`; `<=` and `>` always use `$at`. For a lone `$at`/`$vN` (or `slti` destination) difference, respell only that comparison: `x >= K` <-> `x > K-1` / `K <= x`, `x < K` <-> `x <= K-1` (`scripts/cmpsweep.py ADDR` tries every single respelling; MATCHING-TIPS "Rules from the Persona 4 decomp").
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
Extra or missing `andi 0xff`/`sll/sra` pairs, or `slti` into a different register.
- The C type of the temp decides it: `unsigned short` local vs `unsigned char` (a u8 local drops the join `andi`, pass 5 switch example);
  `lh` vs `lhu` follows the pointer type (copy via `short *` for signed loads).
- An `unsigned short` or-chain with `andi 0xffff` after every `or` = an accumulator `r = a; r |= b & 0xF0; r |= c;`.
- `(unsigned char)(x * 3.0f)` vs `(unsigned char)(int)(...)` differ (FUN_001541c0).

## K — constant or address kept in a register (not folded)
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
The target keeps a constant/address in a register across uses (or computes `lui at; addu`), ours folds it into each use, or the reverse.
- `lui at, N; addu rd, rs, at` = pointer arithmetic with a large offset on a pointer global (`char *g; g + 0x200000`, FUN_00309710).
- A base kept in a register for many stores = char-base pointer local (see B); folded per use = direct global/member access.
- `-0x8000` added separately after `+0x7100` (not folded): two statements or a temp.

## L — call-argument / jal delay-slot scheduling
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
Which argument setup lands in the `jal` delay slot, or argument registers set in a different order.
- Argument evaluation order follows the C argument expressions; a temp computed before the call moves its setup earlier.
- A `beql` with `move a0,vN` in the delay slot = the case body calls `f(K)` with the case constant (MATCHING-TIPS control-flow).
- An argument register never set before the call = the call has fewer arguments; every temp shifted one register up = params passed
  through untouched (MATCHING-TIPS control-flow).

## M — inlined-helper residue / no CSE
- **Pragma hint first:** if the queue note carries an `optsweep 2026-11-25` hint, wrap the function in `#pragma push` / that setting /
  `#pragma pop` and start from there (the hint gives the differing words before and after, built through gap.sh; MATCHING-TIPS "Per-function pragmas").
The target repeats a computation (no CSE) or shows the shape of an inlined helper.
- Write the helper as a `static inline` function or a macro and call it twice; CW does not CSE across the inlined copies the way it does
  within one expression.
- A load CW CSEs in ours but the target repeats: split into two statements on the element (`int r = (a[i] >> sh) & 3; a[i] |= 1 << sh;`).

## N — label alignment nops
A `nop` the target has right before an 8-aligned address, not after a branch or load: CW aligns a label whose block is in a loop
(block weight >= 8) to 8 bytes (p2alignl 3, relative to the function start; PCodeInfo.c func_00490370, not with optimizesize).
The target has a label there and ours falls through without one (or the reverse: an extra nop in ours). Make that point a label in the
same way as the original: a case/else/loop head/goto target, e.g. `switch` with `default` first instead of an `if` (0x1A21D0, pad_pollAll:
the alignment nops went away with `switch (v) { default: ...; case 4: case 7: ...; }`). `fn.py explain ADDR` marks these
`nop-align`.
