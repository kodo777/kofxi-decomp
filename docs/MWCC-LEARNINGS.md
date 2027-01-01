# CodeWarrior PS2 b198 learnings (read every item)
CW 3.0.1 b198, `-O4,p -sdatathreshold 0`. Patterns only: symptom in the target -> C that produces it. Evidence, examples and history:
docs/MATCHING-TIPS.md (grep it for a keyword; do not read it whole). Kept short by passes; agents do not edit it.

## How b198 decides
- **Registers**: virtual registers are numbered user variables first (declaration order), then compiler temporaries (CSE results,
  zero-extensions, address constants), then codegen values. The latest-created value is coloured first and takes the lowest free
  register, so the last-declared local gets s0 / the lowest temp. A temporary can never be moved after a variable by declaration
  order: make it a variable declared before the one it displaces. More (loop-weighted) uses = coloured earlier among saved registers.
- **Scheduling**: ready instructions by deadline, uncovered successors, critical path, then class (move < no result < other < load),
  then source order. Stores to different globals do not alias and keep statement order: reorder statements, not declarations.
- **Delay slots**: an instruction from the branch's own block, else the target's first instruction, moved if the target has one way
  in, copied (branch becomes branch-likely, dead copy left at the target) if it has two or more. A dead copy, or its absence, is a
  predecessor count: return vs break, a shared tail, an explicit `return;`, an empty then-block after a call.
- **Label alignment**: a label in a loop block is aligned to 8 (relative to the function start). A lone target `nop` before an
  8-aligned address = the target starts a block at a label there (case/else/goto); ours falls through.
  Labels made inside an expression (`?:`/`&&`/`||`, incl. if/else rebuilt by opt_rebuildconditionals) are never aligned.
- **Stack residue**: some register-only near misses depend on the process layout, not the C (`scripts/ubprobe.py`).

## Order of attack
Instruction count and control flow first, then types and instruction selection, then scheduling, then registers, then the frame.
Operand order (`addu a,b` vs `b,a`) usually follows the other register differences: fix those first.

## Control flow
- `return` inside a loop vs `break` + result variable lay out differently; `break` lets CW thread jumps and drop dead slot copies.
- Each case body starting with a dead copy of its `beql` slot insn = `return;` in the switch that should be `break;` (and vice versa).
- `bnezl/bgezl` chain with the next test in the slot then `b exit` = one `if (a || b || c) return;`; nested ifs give plain branches.
- `beq x,K; nop; b default` = one-case `switch (x) { case K: ...; break; default: ... }`, also for call results and fields.
- `beqzl x,end` (`li v0,A` in slot) then `b end` (`li v0,B`) = `switch (x) { case 0: return A; default: return B; }`.
- Switch compare chains are emitted in reverse source order; body layout follows source order. Shared bodies are grouped labels.
- Jump table: count entries (`sltiu at,v0,N`); an out-of-range branch to the epilogue means no `default:`.
- If-body order follows branch polarity: the first block after the test is the else-part in source.
- Constant-count `for` loops unroll; keep a rolled loop with a do-while on a separate pointer and counter, or
  `#pragma opt_unroll_loops off`. Unrolled by 8 from a plain `for (unsigned i...)` clear is CW's own unroll.
- Hand-written extra counters/strided pointers get worse registers than index expressions CW strength-reduces (`p + i * 0xd8`).
- Early-return-first (`if (!x) return a; a = K; return a;`) vs if/else changes branch-likely use.
- Ternary `p ? p + x : 0` gives `beqzl` with `move v0,zero` in the slot; `g = c ? A : B` gives `movz` and one store.
- `return f() == 0;` = `xor; sltiu`. `return !f();` = `sltu; xori`.

## Comparisons
- `<` and `>=` give `slt(i) $vN` when the branch is `bnez`; `<=` and `>` go through `$at`. Lone `$at`/`$vN` difference: respell that
  one comparison (`x >= K` vs `x > K-1`, `a < 0` vs `a <= -1`). `a < b` == `b > a`; `a >= b` != `b <= a`.
- Flipping operand order of a compare (`g + c >= *a` vs `*a <= g + c`) changes register allocation, not only `slt` operands.
- A signedness change that raises the score is suspect: verify it (port rows: the mipsdiff recheck). Unsigned `ue`/`ve` gave
  0x3177C0/0x318350/0x316BB0 the target's sq spills (+0.5 to +1.3%) but `sltu` where the target has `slt`: tiles the original skips were
  drawn, 0x316BB0 looped on real inputs. Check the compare opcodes (`slt`/`sltu`, `sra`/`srl`, `div`/`divu`, `lb`/`lbu`) of every
  changed use; batch.sh rejects such a change of an attempt with a port row (scripts/portguard.py).

## Types
- Load/store opcode is the type: `lb` signed char, `lbu` unsigned char, `lh/lhu` short/ushort, `sw` int. Ghidra types are often wrong.
- `daddiu` constant = `unsigned char`/`unsigned short` local or param; `addiu` = int / signed char.
- A redundant `andi 0xff`/`0xffff` = a narrow local re-extended at each use; its absence where expected = an int local.
- `srl` after `andi` = unsigned; `lui/ori` 64-bit mask on a u16 = a long literal (`& -32771L`).
- Flag bytes use masks, never bitfields (CW bitfields give `dsll32/dsrl32` sequences).
- Leave float->int conversions implicit; `(unsigned short)floatExpr` masks on both paths, via `(unsigned int)` only once.
- 128-bit copies: plain assignment of a 128-bit type (or a struct copy) gives `lq`/`sq`.
- `+` is always `addu`/`addiu`: trapping `add`/`addi` in the target is not CW C output.

## Globals and memory
- Each global access is its own `lui/%lo` pair; do not CSE in source. `g_arr[i].f` folds the offset into `%lo`; `T *p = &g_arr[i]; p->f`
  keeps it in the access. `(char *)&g[0].field + i * stride` gives `%lo(sym+off)` + `addu`.
- Target reloads a global ours keeps in a register = volatile (whole symbol, or for one unit:
  `#define g_x (*(volatile T *)&g_x)` after the includes). The reverse: cast volatile away locally.
- A reload after a store to a "different" global = they are one object (aliasing); write the store through the first symbol/struct.
- A count reloaded after record stores = count and records are one struct.
- An address materialised once and reused (`addiu a0,%lo; lhu 0(a0)`) = access through a volatile struct pointer.
- Separate CW bss globals sit on 8-byte boundaries; 1-byte spacing means one aggregate. Never add a symbol inside a struct global.
- Stack: small locals first (8-aligned), then 16+-byte locals 16-aligned; an 8-aligned 32-byte buffer is a member of a frame struct.

## Calls and arguments
- An argument register never set before a call = the value is already there: a parameter passed through, a compare constant
  (`li a1,7; beq`) or a previous call's result. Fix the arity/argument, not the shapes. `t0` = 5th argument.
- Temps pushed one register up and a1/a2 untouched = those parameters are live into a later call.
- Args are set up right to left; the last lands in the `jal` slot. A float param goes to f12 whatever its position: the load order
  tells the parameter order.
- Callee prototype at the call site changes argument load order (narrow types, unprototyped `extern void f();`, `(int)` casts of
  function addresses). Prototypes may differ per unit: copy the form a matched caller with the same load order uses.
- A value read before a call and used after it is cached in an s-register; if the target reloads after the call, put the call result
  in a local first. A same-file `static` callee lets the caller keep an argument register across the call (no s-register save).
- A call in an argument is evaluated first and parked in a saved register.

## Statements and expressions
- Write effects in the order they appear (read-modify-write first); the scheduler hoists loads and sinks stores into slots.
- A float read-modify-write with a call on the right is ONE statement (`b[i] -= n * f();`).
- Compound assignment vs a temp changes store timing (`p->x += y` keeps the store late).
- `x |= k1; x |= k2;` = one store, two `ori`; `x |= k1 | k2` folds to one constant.
- Copy chains between globals: write them literally (`A = X; B = A;`), no temps.
- Pointer + int always puts the pointer first in `addu`; integer addition keeps written order. `base[i*K + c]` gives `addu idx,base`,
  `*(T *)(base + i*4 + c)` gives `addu base,idx`.
- `x += c` puts the variable first in `add.s`; `y = x + c` puts the constant first.
- Remove single-use locals before reordering them; give a reused variable its own local when two loop registers swap.
- Permuter copies (`new_var = p`) inside a loop are noise: drop them. A pointer to a global that must stay in a saved register
  across a call needs copies (`q = p = &g; p = f(p, ...);`, result unused): without them the stores fold to absolute `%lo(g)`
  addresses (0x155A10; docs/PERM-CLEANUP.md).

## Structural levers (when local variants stop gaining, change the kind of transformation)
- global <-> local copy; inlined helper or macro <-> call (a `static inline` with `int` parameters converts unsigned arguments:
  signed compares inside while the caller's variables stay unsigned); struct field <-> array index; switch <-> if-chain;
  loop form (for / while / do-while, pointer walk vs index, `i++` position); early return <-> single exit; split a statement
  into temporaries or merge temporaries into one expression.
- Kept variable vs temporary: a local with one definition is propagated away (spilled as a 128-bit `sq`/`lq` temporary) only
  if its definition and every use are in its own type; a type conversion at the definition or at any use keeps it a named
  variable, spilled with 32-bit `sw`/`lw` in declaration order. Pointer casts do not count. Read the target the same way: a
  `sw` spill of a value assigned once means a conversion somewhere; an `sq` spill means none. Temporaries' slots follow the
  order of the statements that create them. (0x316BB0: `int ue = u + (int)o->w` with int-only uses; 0x164C60: `base`
  converted at each use; 0x314E40: `r = (int)(r + 1) >> 1`.)
- Struct members alias each other: stores to one member force reloads of the others; separate globals do not (no reload).
  The target reloading a neighbour after a store means one struct; a struct grouping alone does not reorder stores.
- Signedness that fixes registers but turns `slt` into `sltu` is not a gain: the attempt then behaves differently (port).

- Double state: once the file has compiled a function that compares a `double` (even an unreferenced static, even
  `(double)f < 0`), later functions get another register order. Inline helpers, prototypes, double constants or variables
  and a double-returning identity do not trigger it. A target that matches only with such a dummy earlier in the file means
  the original file had double code before it. (0x3034B0, 0x302F50, 0x304290, 0x3046E0, 0x20AA20: 3-31 words without it,
  0 with it; reconstructed as dead-stripped stand-ins: docs/TOOLS.md "Dead-stripped functions".) A section pragma cannot
  hold such a function: `#pragma define_section` with `__declspec`/`__attribute__((section))` drops it before codegen.
- Source size: a third register-allocation boundary at 32760|32761 bytes of source (0x17C4C0; docs/TOOLS.md "Source file
  size", config/size_large.txt).

## Pragmas (per function: `#pragma push` / setting / `#pragma pop`)
- Unknown pragmas are silently ignored: a pragma counts only after it changes code.
- Useful: `opt_propagation off` (= `opt_dead_assignments off` where both help), `opt_unroll_loops off`, `opt_common_subs off`,
  `opt_foldconstants off`, `divbyzerocheck on` (target has `bnez d; div; break 7`: `#include "divcheck.h"`).
- Inline asm is no scheduling barrier in b198.

## Declarations
- A K&R-style definition after a prototype whose parameters are not the promoted types is an error ("identifier ... redeclared"):
  `void f(unsigned char, int, unsigned char);` then `void f(a, b, c) unsigned short a; int b; int c; {`. So one translation unit
  cannot give callers a narrow prototype and the definition an old-style one (tried for snd_loadMemberBank 0x14B2F0, 2027-01-01).
- A K&R declaration `void f();` before a prototype definition whose parameters are narrow (`unsigned short`) is the same error;
  callers under a K&R declaration zero-extend narrow arguments (`andi 0xffff`) that a prototype passes as they are
  (snd_startAfsRead / snd_pollAfsRead: the caller file had K&R declarations, the definitions' file prototypes).
- Original files have K&R-style definitions: net_drawRoomRowFrame (0x34E1E0) matches with `void *` parameters, its callers in
  the same file pass `int` (with `int` parameters the definition is rescheduled; with casts both sides change). A K&R definition
  `f(a, b, c) void *a; void *b; int c; {` gives no prototype, so the later callers' int arguments are legal and pass unchanged;
  merged, all three units match (2027-01-01). When a callee's definition and its callers disagree on promotion-stable types
  (int / pointer / unsigned int), try a K&R definition plus K&R declarations before suspecting the file boundary.
- String literal alignment (readonly_strings, one .rodata section per literal): <= 4 bytes (with the NUL) 4-aligned, 5..16 bytes
  8-aligned, longer 16-aligned. An original string at an 8-aligned address with a free 4-aligned zero slot before it was >= 5 bytes:
  0x33C9C0's ">" (0x404E68, after a jump table ending at 0x404E64) matches only as ">\0\0\0"; a static const char[] is 4-aligned too.
  filemerge pads such strings (2027-01-02).
