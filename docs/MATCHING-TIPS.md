# Matching tips (CodeWarrior PS2 3.0.1 b198, `-O4,p -sdatathreshold 0`)

Lessons from the calibration functions. Add to this as we learn. Each item names the function where it showed up.

## Flags and environment
- **Globals use `lui`+offset, so always pass `-sdatathreshold 0`.** The default puts small globals in `.sbss/.sdata` addressed through `$gp`; the original binary never does that for the game's globals. (setSceneId)
- **Don't trust `.comment`** ("MW MIPS C Compiler 2.4.1.01"). The real compiler is a 3.0.1 build; with the calibration set only b198/b205 match. (docs/CALIBRATION.md)
- **`,p` is required**: `-O4` and `-O3` without `,p` give different instruction counts on any function with a loop, a switch or float code. `-O3,p` == `-O4,p` on every function tried.
- Run wibo with absolute paths. `MWCIncludes` warning is harmless.
- `-O4,p` compiles `extern` globals to separate `lui`s per access; don't try to CSE them in source.

## Reading Ghidra output
- **Ghidra's statement order isn't reliable.** setSceneId shows `prev = cur; g_9bd9d0 = 0; cur = arg` but the source that compiles to the original is `prev = cur; cur = arg; g_9bd9d0 = 0` (the scheduler moves the byte store). Try permutations of independent stores before changing anything else.
- Ghidra's types for globals are often wrong: `uRam004155c0 = 0` was a byte store (`sb`), `sRam009bdaa8` an unsigned halfword (`lhu`), `uRam0092f340` in a switch is a **signed char** (`lb`). Check the load/store opcode in the disassembly.
- A `puVar[0x75]` on an `undefined2 *` is a byte offset 0xEA; Ghidra's pointer arithmetic is in element units. Keep the same element type (`unsigned short *`) in source and it compiles to the same addressing. Using `char *` + byte offsets made the compiler CSE the address (`addiu s0,s1,234`) and changed registers. (FUN_00163500)
- Ghidra printed float constants as doubles (`0.001`, `11.8`) and as integers (`2.52234e-43` = the int 180). Look at the instruction: `lui`+`ori`+`mtc1`/`sw` of the raw bits means a float literal, `li`+`sw` an int. (FUN_001541c0)
- Local arrays that Ghidra shows as `aiStack_20[0] = DAT_...; ...` are initialised from a rodata template through `lwc1/swc1` word copies. Write a normal initialised array: `int tbl[5] = { 0, 2, 1, 4, 3 };`. Read the values from the ELF. (FUN_0031ff10)
- Ghidra can't recover jump tables ("Treating indirect jump as call"); when it can, it prints a `switch` with the right cases. Use it as a guide, then confirm the case count (`sltiu at,v0,11`).

## Control-flow idioms
- **CodeWarrior does emit branch-likely** (`bnel`, `beqzl`, `bltzl`) at `-O4,p`, so branch-likely is not a library fingerprint. The delay-slot nop ratio is. (FUN_0031ff10, FUN_0014d580)
- Early `return` inside a loop became `result variable + break` in the original: `int r = 0; do { if (x == tbl[i]) { r = i; break; } i++; } while (i < 5); return r;` produced the `move v0,zero` before the loop and `move v0,a2` at the exit. A `return i;` in the loop gives different code. (FUN_0031ff10)
- Loops: `for` and `do/while` compile the same; a `do { } while (i < N)` with an index is what matched. Pointer-increment forms needed more instructions. (FUN_0031ff10)
- Nested `if/else` chains that return constants: whether the source uses `r = ... ; break;` or direct `return` changes the layout. In `FUN_0014d580`, case 1 matched with `if (*p >= 0 && *p < 0x422) r = 1; else r = 2;` and case 4 with `if (*p < 0x189) r = 3; else r = (*p < 0x506) ? 2 : 1;` (a plain else-if chain did not). Try `&&` merges and a ternary for the tail.
- If-body order follows the branch polarity: the original had `if ((int)(rand*5.0f) & 1) spd = 2.6f; else spd = 11.8f;`, written the other way round it compiles to the inverse branch. Read the first branch after the test and put that case last. (FUN_001541c0)
- Struct-with-array fields: `Emitter { Part parts[100]; int a, b; }` with a `Part *p = e->parts; ... p++;` loop gave the exact pointer-increment loop. (FUN_001541c0)
- Float to `unsigned char`: `(unsigned char)(x * 3.0f)` generates the `c.le.s` / `bc1tl` / `sub.s` 2^31 handling; `(unsigned char)(int)(...)` would not. (FUN_001541c0)
- `x * 2.0f + 0.5f` generates `adda.s` + `madd.s`; no special source needed. (FUN_001541c0)
- Declaration order decides register allocation of saved registers: swapping `unsigned short *d, *s;` to `*s, *d;` swapped `s0`/`s1`. (FUN_00163500)
- Signed vs unsigned halfword copies: `lh` vs `lhu` follows the C type, so copy via `short *` when the original loads signed. (FUN_00163500)
- **A fixed odd temp register (`a2`/`$6` in a leaf that takes 2 args) means Sony library inline asm**, not compiler output: C always picks `v1`. libvu0 functions are `__asm__ __volatile__("lq $6,0x0(%1)\n sq $6,0x0(%0)\n" : : "r"(v0), "r"(v1) : "$6");` and CW accepts this GCC syntax. Compare against the libvu0 source before spending attempts. (sceVu0CopyVector 0x30BA50)
- Test-and-set on a packed array: when the result (`srlv`) lands in `v1` and the OR in `v0`, write it as two statements on the array element, `int r = (a[i] >> sh) & 3; a[i] |= 1 << sh; return r;` (CW CSEs the load). An explicit `old = *p` temp swaps `v0`/`v1`. (FUN_001659a0)
- **Comparison operand order changes register allocation, not just the `slt` operands.** `g + c >= *a` and `*a <= g + c` give the same instruction stream, but the sum went to `a0` and the test to `v0` in one form and to `v1`/`at` in the other. When only registers differ in a chain of compares, flip `x >= y` to `y <= x` per test. (FUN_0013e8b0: 94.2% -> 100%)
- **Where a pointer temp is assigned shifts every register, even though the scheduler hoists the `addiu` to the same spot.** FUN_001876a0: `a = p + 0x4a6` right after the first load put a hoisted shared `lui 0x1` in `a1` instead of `v1` (91%); moving it to just before the `if` that first follows its last input gave 100%. Also `srl` (not `sra`) after `andi` means the source variable is `unsigned`.

## Tools
- `scripts/cmp.py SYMBOL BUILD "FLAGS"` shows a unified diff of the normalised instruction text (relocation operands shown as `X`). `jal 0 X` vs `jal X` lines are only the relocation display.
- `scripts/calibrate.py` for the whole build x flags sweep, `scripts/linkcheck.py` for an unmasked check against the original with relocations resolved.
- **mwccgap pitfalls**: argument order is `c_file o_file` (swapped, it deletes your source); it blocks if stdin is not a tty; the assembler must be `-march=r5900 -mabi=o64` (not `32`), and generated asm should use numeric registers (see docs/BUILD-DESIGN.md). Use `scripts/gap.sh BUILD IN.c OUT.o`, which refuses the swapped order.
- `python3 -I` ignores the script directory, so mwccgap (which imports from its own folder) must be run without `-I`.

## Whole-image build (splat + GNU ld)
- A splat segment boundary must be a **16-byte-aligned function start**; otherwise the next object is padded and everything after it shifts. (docs/BUILD-DESIGN.md)
- A decompiled function's C subsegment runs from its start to the **next function start**, not to the end of its code: the zero padding is supplied by the linker.
- The function size you pass to calibrate/linkcheck is the unpadded size (to the last delay slot); the splat range is the padded one.
- Data that sits inside code (found: `lld`, `sc`, `scd`, `swc2`, `ldc1` junk) cannot be assembled from disassembly; `scripts/fix_asm.py` turns those lines into `.word`.
- splat's `rodata` type can change sizes (string alignment/padding); keep unknown data as `data` until the layout is known.
- A C object's `.rodata` (jump tables) must land at the original address: split the read-only region around it (`rodatabin` pieces before and after, the C file contributes `[.. , .rodata, name]`). The link orders groups as `.text`, `.data`, `.rodata` here (splat `section_order`).
- mwccgap-built or plain CW objects link next to GNU o64 objects with `ld -m elf32ltsmip --no-check-sections`.

## Scene init functions (11 matched with the queue loop, 2026-10-29)
- Almost all scene inits share one shape: `s0 = a0` (saved param), a run of `jal` calls, `setSceneId(N)`, `scene_setNext(fn)`, `scene_change(callback, p)`. Plain C in call order matches first try; the prologue (`sd ra`, `sq s0`) and the `lq/ld` epilogue come out right by themselves. Functions that do not use the parameter have a 16-byte frame and no `s0`.
- **The scheduler reorders independent loads and stores**: it hoists a load above stores to other globals and sinks a store into the `jal` delay slot. So the asm order is not the source order. FUN_00306d50: asm was `lbu g; sb 0,a; sb 0,b; ori; jal (delay: sb g)`; the matching source was `g |= 2; a = 0; b = 0;`, not the load-first order the asm suggests. A `volatile` read or a temp variable moved the load but changed registers: wrong. Write the source in the order the *effects* appear, read-modify-write first.
- Each global is its own `lui/%lo` pair at `-sdatathreshold 0` (no base-register sharing even for adjacent addresses, e.g. the 0x1DDE7D8 block): declare them as separate scalars, not as one struct. `sb` = `unsigned char`, `sw` = `int`, `sh` = `unsigned short`.
- `li reg, 8` appearing early in the asm (before unrelated stores) is the constant hoisted by the scheduler for a later store; keep the assignment in its natural place.
- Strings: leave them in the original rodata and declare `extern char s_xxxxxx[];` (named in calib/symbols.tsv); `lui/addiu` + relocation then matches without the C file owning any rodata. Function addresses stored as ints (`FUN_00156380((int)FUN_003303d0)`) need an explicit cast. A callee that is called without arguments in one place and passed as `SceneFn` in another: declare it unprototyped (`extern void f();`) and cast at the pointer use.
- C89 only: declarations at the top of a block (`undefined identifier` otherwise).
- Callees with unknown signatures: declare the minimum from the call site (`move a0,zero; move a1,zero; move a2,zero` => `(int,int,int)`); no return value use => `void`.
- Workflow facts: one-function units (`scripts/fn.py start`) work because the unit range runs to the next 16-aligned function start; a new global needs a `calib/symbols.tsv` line before the link resolves it.
- CW emits `switch` compare chains in reverse source order: to get tests 4,3,2,1,0 write `case 0: case 1: ... case 4:` ascending (scene_Id300 inner switch).
- `beq x,K,case; nop; b default` (with the default block's first insn in the `b` delay slot) is a one-case `switch (x) { case K: ...; break; default: ... }`, not `if/else` (if/else gives `bne` to else; 91.2% -> 100%, FUN_00156450).
- Constant-trip-count `for` loops get unrolled by CW; to keep the loop as in the original, use `do { ...; i += 6; ...; p += 6; } while (i < 7);` with a separate pointer and counter (FUN_00301fd0).
- Cases sharing a body must be written as grouped labels (`case 0: case 2: i = 0; break; case 1: case 3: i = 1; break;`): separate cases with identical bodies made CW copy the compare constant (`move t0,v1`) instead of the original's `beql` + `li` delay slots. Indexing through an owner struct (`arg0->slot[idx].x`) instead of a precomputed slot pointer stopped an early `addiu` of the field address (92.2% -> 100%, FUN_001680b0).
- "if (x) a = K; return a;" with a branch-likely + `li` delay slot: write `if (!x) return a; a = K; return a;` (early return first), 0x14CEF0.

## Open: float constant folding (FUN_0014aaf0, FUN_0014ab80)
The original does `div.s` of two `lui`-loaded immediates at runtime (e.g. 999.0f/255.0f); our CW folds it. Literals, float/int locals and a static inline helper did not stop the fold. Untried: volatile operands, operands passed in from a caller, `-O` pragma changes around the function.

## Open: varargs prologue (FUN_0015c870, nonmatching/fun_0015c870.c, 79.8%)
Target: `li v1,2` then a runtime `slti v0,v1,8`, `sd a2..t3` into the save area at 96..136(sp), and va_start = address of the last named arg minus `(8-n)*8` when n<8 (n = number of named GPR args, 2 here).
- Works: `char *ap = (char *)__builtin_next_arg(a1) - (n >= 8 ? 0 : (8 - n) * 8);` gets the save area and the offset right.
- Fails: CW folds `n = 2` so the `li/slti` test disappears. `__builtin_args_info(0)` (what a stdarg.h would use for n) ICEs the compiler (CodeGen.c 897) in this setup.
- Untried: `volatile int n`, passing n via a static, other `__builtin_*` spellings from the CW MIPS stdarg.h, `#include <stdarg.h>` with `va_start` (decomp.me builds under tools/compilers ship no headers, so the real header is not available here).
- Research: web searches (CodeWarrior/mwcps2 + va_start, __builtin_args_info, stdarg) found no CW-specific write-up; only GCC-era va-mips.h, which also uses `__builtin_next_arg` plus `__builtin_args_info`. That suggests the original source used the stock `va_start` macro, so the real MIPS CW stdarg.h is the thing to find (a CodeWarrior for PS2 install or MSL headers).

## Structs and flag bytes (struct recovery, 2026-10-29)
- `li v0,0xff` as `addiu` (target) vs `daddiu` (ours) for a returned constant: the local and the return type are `int`, not `unsigned char`; a `u8` return/local gives `daddiu` (FUN_0018ba10, 97.9% -> 99.3%).
- `li v1,0xffff; sh` (ori) needs an `unsigned short` store of `0xffff`; a signed `short` store gives `addiu v1,zero,-1`. (FUN_0032a750)
- **Global struct members compile like separate scalars**: `g_settings.opt0 = x` is `lui %hi(g_settings+3)` / `sb %lo(g_settings+3)`, one pair per access, no shared base register; converting scalar globals into one `extern` struct changed no instruction in scene_CntDemoB, scene_AttractLeaderSel, scene_TitleToDemo.
- **The original used masks, not bitfields**, for flag bytes: CW compiles a 1-bit field test to `lbu; dsll32 28; dsrl32 31; beqz` and a store to `li -5; and; andi zero,1; sll; or; sb`, never the original's `andi 0x8` / `ori 0x4` / `andi 0xfb`. Keep `unsigned char flags` + `#define` masks. (CW does allocate bitfields from the LSB, and an `unsigned int` bitfield struct of 8 bits has sizeof 1.)
- **Separate CW bss globals sit on 8-byte boundaries**; runs of adjacent single bytes (0x92F358..0x92F365) are one aggregate. Use that to choose a struct base.
- Give a struct a size in calib/symbols.tsv (4th column, e.g. `0xE`) so splat writes `g_settings + 0xC` in the target asm instead of `D_0092F364`; otherwise objdiff shows a cosmetic relocation-name diff (99.8%) on a byte-identical function.
- **`g_arr[i].field` vs `T *p = &g_arr[i]; p->field`** compile differently: the first folds the member offset into the address constant (`lui/addiu %lo(g_sides+0xa)`, then `sb 0(v0)`), the second keeps it in the access (`addiu %lo(g_sides)`, `sb 0xa(v0)`). Pick the form from the asm. (FUN_001a0400 needs the pointer form; FUN_00137130's `addiu %lo(g+1)` is the folded form.)
- Casting a sized struct array to bytes (`((unsigned char *)g_sides)[i * 0x248 + 10] = 0`) stopped CW from unrolling the loop in FUN_001a0910 (128 vs 272 bytes); the old `extern unsigned char g_9bdb50[]` and the member form `g_sides[i].b0a = 0` both unroll x8 as in the original.
- **A struct member is not CSE'd across a switch like a scalar global was**: in scene_ModeSetup, `g_92f364 |= 4; switch ... case 6: g_92f364 &= 0xfb;` reused the |= value from a register (96.3%); with `g_settings.flags` CW reloads it as the original does, and `flags &= ~SETF_2;` written *before* `playStyle = 3;` gives the original schedule (load first). So converting a cluster to its real struct can fix a near-miss.
- Compare operand order picks the registers: `best < c` loaded/allocated differently from `c > best` (FUN_0014ce20: the second matched); then the early-return-first rule fixed the branch sense (`if (c <= best) return 0xff; return best.a;`).
- **Induction variables the optimizer creates get registers in a different order from user variables**: in FUN_00130980 a separate counter (`int t = r; ... n++, t++` with `t % 11`) had its temp register swapped with a neighbouring local; writing `(r + n) % 11` (CW strength-reduces it into the same counter) fixed it (98.6% -> 99.1%). If two temps in a loop are swapped, try folding a hand-written counter back into an index expression.
- A callee that takes fewer args than the caller passes: if the original reuses a live register for an argument that the caller never sets (FUN_0019ffc0: a1 = 0xFF left over before `jal FUN_0019fe60`), the call has fewer arguments; an explicit extra arg adds an `li`.
- **Divide traps**: `bnez d; div zero,x,d; break 0,7` in the target means the file was built with `#pragma divbyzerocheck on` (a CW MIPS pragma, found in the compiler binary): `#include "divcheck.h"` before the function. Without it CW emits a bare `div`. (FUN_001507e0 went from 95.9% to 98.5%, remaining diff register-only.) Never skip such a function as "GCC code". A simple byte clear `for (k = 0; k < 18; k++) g[k] = 0;` gets unrolled x6 by CW like the original.
- **Unaligned store (swl/swr)**: `#pragma pack(1)` struct `{char pad; int v;}` and `((Unal *)0)->v = 1;` gives `swr 1(zero); swl 4(zero)` exactly (FUN_0019f270, a deliberate crash stub).
- `p ? p + x : 0` (ternary) yields beqzl with `move v0,zero` in the delay slot; if/else forms gave bnezl+b or plain beqz (FUN_00153340).
- **Pure store runs with a `li` constant**: the asm order of stores is not the source order and the sunk store takes `a0`; if the register/lui pairing is off, permute the *other* stores, not only the constant one (FUN_003302f0: asm 810,7e8,7d0,7c8,7c0,7e0 came from source 810,7d0,7c8,7c0,7e8,7e0; took 6 tries).
- **Zeroing loop**: `for (unsigned i = 0; i < 64; i++) arr[i] = 0;` makes CW unroll by 8 itself (`addiu 8`, `sltiu 0x40`); hand-writing 8 stores per iteration gets fully unrolled. `unsigned` gives sltiu (FUN_00152290).
  The store count per unrolled iteration divided by 8 gives the stores per source iteration: 16 `sh` with `i += 8; i < 64` is a 64-entry `{u16 x, y;}` pair array cleared field by field (FUN_00171810, 92.2% to 96.7%).
- `andi 0xff` then `andi 0xfe` on a byte global (FUN_001a0cf0) is `g |= 2; g &= 0xFE;` as two separate statements; a single expression folds the masks, a `u8` temp changes the schedule.
- A sign test that the original compiles as `slti at,a0,0; beqz` (not `bgez`): write `a <= -1` instead of `a < 0` (FUN_00190d70).
- **Target reloads a global where ours keeps it in a register => the global is `volatile`.** Typical sign: after a clamp (`if (g <= 0) g = 0;`) CW keeps `g` in a register and emits a `dsll32/dsra32 16` sign-extend of the stored constant, while the target does a fresh `lh`/`lw` of the same address for the next test (and loads in source order). Declare the global volatile in `src/symbols.h` (`extern struct { volatile short v; } g_9bdb22;`) instead of casting at every use; check `make verify` since other users of the symbol change too. (FUN_0031fe50: 79.4% -> 100%; it was not a type mismatch.)
- **Allocator avoids a0 (or a1..) for no clear reason => a later call takes the parameter unchanged.** Locals sit in a1/a2 instead of a0/a1 because a0 still holds the incoming argument for a callee prototyped `(void)` by mistake. Check the callee for a store/use of a0 before any write to it (FUN_0014cb80: `FUN_0014c0c0(id)`, 90.8% -> 100%).
- **Pool pointer + separate offset counter in a loop (`addu v1,a1,a3` with `a3 += 12`) = array indexing by the counter**: write `cur->next = &g_pool[n + 1]; g_pool[n + 1].prev = cur; ... n++;` and let CW strength-reduce; hand-written `pool + off` gets folded into one pointer (FUN_00307f20, 91.9% -> 100%).
  Leaf temps in t0..t2 (a4..a6) were assigned in *reverse* declaration order there: last declared local got t0. Permute declarations until it lines up (3 orders, 3 builds).
- **Accumulate loop `n = n*10 + d` scheduled wrong (`sll n,2` in the branch delay slot instead of `addiu d,c,-48`)**: split it as `n *= 10; p++; n += c - '0';` (str_nextInt 0x34BAA0, 93.3% -> 100%; temp `d`, for/while/do forms did not help).
- Tail `beqzl` with the return-value sign-extend (`dsll32`) in its delay slot and `li -1; b` as fallthrough: write `if (a != 0 || b != 0) return -1; return (short)idx;`; the `a == 0 && b == 0` form and the ternary gave bnez+nop (FUN_00177350).
