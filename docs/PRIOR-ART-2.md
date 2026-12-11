# Prior art, round 2 (2026-12-11)

Three repositories, cloned read-only into `~/re/prior-art/` (plus one they point to). Nothing from them is in this repo: the native
compiler is a local tool like `mwccps2.exe`, and the techniques kit has no licence, so its text is summarised here, not copied.

| Repo | Commit | Licence | What it is |
|---|---|---|---|
| sozud/mwcc-decomp | 131c319 | CC0 | Decompiled CodeWarrior compilers built as native 64-bit programs, including mwccps2 3.0.1 **b198** (ours) |
| Raikaru/MWCCPS2-Matching-Techniques | 7315793 | none stated (all rights reserved: summarise only) | An agent skill: matching workflow, 16 register-allocation recipes, 10 more source recipes, safeguards (from a b210 project) |
| TheMoonPeople/Kazarov | 04bd301 | MIT | Shared build system of two PS2 decomps: container, CMake, MWCC helpers, `port.h`, shared host port code |
| Raikaru/mwccps2-debugger (pinned by Kazarov) | d1a2fec | MIT | GDB-driven dumps of the compiler's internal passes (b210 and 2.4 live profiles) |

## Summary

1. **The native b198 builds and agrees with `mwccps2.exe` on 2774 of 2840 objects** (every unit and saved attempt), 2x faster through
   gap.sh and 2-8x faster per compile. 62 differ and 4 crash, so it is **not proven**. It is an optional backend
   (`MWCC=native scripts/gap.sh ...`). It is not used for sweeps or the permuter: the plan's condition was byte-identical for every unit.
   `make verify` keeps the exe.
2. **Our environment, argv and source-size sensitivity is one compiler bug, now explained.** b198 leaves two fields of an instruction
   operand uninitialised (stack residue), and copy propagation tests one bit of them. The residue is part of a stale pointer, so it moves
   with the process layout. Replaying the exe's recorded residue into the native reproduces the exe's object for 58 of the 62 differences,
   and for the pad-sensitive FUN_00159030 at each pad.
3. **Groups F, D and E read straight off the source**: the colouring order (F), the scheduler's tie-breaks (E), the delay-slot filler (D).
   Details below, each tied to the tips that already worked.
4. **Techniques kit**: most of its 26 recipes are already in MATCHING-TIPS.md under other names. 8 are new to us (listed below). The two
   pragma recipes had already been covered by our sweep with no effect on b198. CPU trials: the residue probe and the declaration x pragma sweep (results
   at the end: one match, 0x31EB30; no row is purely a residue case).
5. **Kazarov**: `mwccps2-debugger` dumps the compiler's passes (frontend IR, PCode after each backend pass, register-allocation
   priorities, every scheduler choice) through GDB, but only for b210 and 2.4. With the native b198 source we can get the same for our
   exact compiler without a debugger. `port.h` is three macros (`PORT_INIT`, `PORT_RETURN`, `PORT_FIX`) plus a `PORT_OVERRIDE` tag
   that a script uses to strip PS2 definitions from the port build. That is a small, proven way to keep one source tree for both, worth
   adopting when the port starts.

## 1. mwcc-decomp: native mwccps2 b198

### Setup (local, gitignored; docs/TOOLS.md "Native compiler")

- Original: our `tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.exe` has the SHA-256 mwcc-decomp's `get_orig.py` checks (`41983e89...`).
  It was copied into the clone's `orig/PS2_3_0_1_b198/`, so nothing was downloaded.
- Build: `python3 tools/mwccps2/b198/native_b198.py -j 8 -o build/PS2_3_0_1_b198/mwccps2` (clang 22). The glue step expects lld, which
  is not installed. Three local edits in the clone's `tools/mwccpsp/native_glue.py` make it work with GNU ld:
  - `NATIVE_LD=-fuse-ld=bfd` picks the linker;
  - the undefined-symbol parser also reads bfd's "undefined reference to" lines;
  - `--error-limit=0` is skipped for bfd.
  Not upstreamed.
- Installed as `tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native` (8.6 MB). `MWCC=native scripts/gap.sh ...` uses it; everything
  else in gap.sh is unchanged: fixed environment, symlinked paths, size floor, mwccgap.

### Byte identity (scripts/nativecheck.py)

Every `src/*.c` (2600) and `nonmatching/*.c` (240), built through gap.sh with both backends, objects compared byte for byte
(build/nativecheck/report.tsv):

| | src | nonmatching | total |
|---|---|---|---|
| identical | 2564 | 210 | 2774 |
| differ | 35 | 27 | 62 |
| native fails | 1 | 3 | 4 |

- **The 4 failures** all stop at `not implemented: IRO_UnpromoteTypesLinear (0x0056D3E0)`, a function mwcc-decomp has not decompiled.
- **The 62 differences** are all register-allocation-only (spot-checked: fun_0013c870, fun_00332980, fun_00149020).
- **No pad reproduces them.** The exe at 12 pads from 0 to 4000 never gives the native's bytes, and the native's output does not depend
  on the pad.
- **Speed.**

  | Measure | Exe | Native | Gain |
  |---|---|---|---|
  | Through gap.sh, all 2840 builds | 486 s | 232 s | 2.1x (mwccgap's Python start-up dominates) |
  | Direct compile, small unit | 68 ms | 8 ms | about 8x |
  | Direct compile, 18 KB unit | 116 ms | 57 ms | about 2x |

  wibo's start-up costs about 60 ms of each exe compile.

### Why they differ: b198's stack residue

mwcc-decomp documents it, in `src/psp/backend/VReg.c` and `CopyPropagation301.c`:
- **The bug.** The function at 0x4D0000 (`func_004C3C60` in their names) builds the machine operand for a memory or immediate operand
  and never writes its `rclass` byte or `flags` halfword. They keep whatever the stack held: the read sites are 0x4D006F and 0x4D00A4.
- **The test.** Copy propagation then refuses a copy if **any** operand of the instruction has `flags & 8`. b198 does this test outside
  the register match, and b210 fixed it. So a stale bit can block a copy that would otherwise be propagated. That changes live ranges,
  and with them register allocation.
- **The native's choice.** It writes 0 there. `MWCC_UB_FILL=operand=0x8` writes 8 instead, and gap.sh passes it through for native
  builds. With 8, 38 of the 62 match, but 121 differ overall: no constant fits every unit.
- **Replay.** The native can also replay a recorded sequence (`MWCCPS2_B119_RESIDUE=FILE`). `scripts/ubprobe.py` records the exe's
  residue with its own ptrace recorder: a breakpoint at both read sites, run as gap.sh runs it, with the same argv and environment
  lengths. Results:
  - **58 of the 62 differing objects become byte-identical** with the exe's residue replayed into the native.
  - **4 stay different:** fun_00204be0, fun_00335bf0, fun_00349390 and the attempt fun_003145a0. The first two are size-floor
    exceptions (config/size_small.txt), so they may involve a second uninitialised read.
  - **Only bit 3 matters.** Tested bit by bit on 4 units: every flags bit 0-15, and the rclass byte at 0 and 0xFF. The effect needs
    several operands together: on fun_00149020 no single flip changes the object, but all-clear does.

**This explains our environment, argv and size sensitivity** (docs/TOOLS.md "Compiler output depends on the environment size"):
- **The values are pointer fragments.** The residue words are mostly 0 or 1 and pieces of pointers: high halves of wibo stack addresses
  (0x7ffe, 0x7fff) and of heap addresses.
- **FUN_00159030, the pad-sensitive function, as the example.**

  | Pad | Exe object | Residue words |
  |---|---|---|
  | 930 | the committed one | 0x6c23… |
  | 0 | the same | not compared |
  | 2000 | different | 0x6c26… (the two differing operands) |

  Replaying each pad's sequence into the native gives that pad's exe object.
- **So layout drives the residue.** The environment size shifts the stack, while argv length and source size shift the heap. Each
  changes which pointer fragment lands in the uninitialised fields.
- **gap.sh's existing fixes are the right model.** gap_pad.tsv, the fixed-length symlinks and the size floor all hold that layout fixed.
  The original build had its own layout per file, which is why a per-unit pad can be needed.

### Groups F, D and E from the source

- **F (register allocation): `src/psp/backend/Coloring.c`.**
  - **The algorithm.** Chaitin-style simplify over the interference graph, walking nodes in increasing virtual-register number. Each node
    of degree below k is pushed onto a stack. Colours are then assigned popping the stack, so the last-pushed (latest-created) value is
    coloured first. Each value takes the **lowest free register in the class's allocation order**. A class grows one register at a time
    (`func_00462090`) when nothing is free, which is how s-registers get added.
  - **What follows.** Values created earlier are coloured later and end up in the higher registers. That is the rule our parked tier
    found by trial: "order of first assignment ... first assigned gets the high register" (0x314AB0) and "reverse declaration order"
    (FUN_00349680).
  - **Spill choice** is the lowest cost/degree ratio, computed in x87 extended precision.
  - **Where the residue comes in.** It acts before colouring. A blocked copy leaves an extra virtual register and an interference edge,
    which reorders the whole colouring.
  - **Practical consequence.** A group F row whose remaining diff is a register rotation may be a residue case, not a source one: probe
    it (scripts/ubprobe.py) before spending attempts.
- **E (load/store scheduling): `Scheduler.c`.** List scheduling per basic block, twice (before and after colouring). Among ready
  instructions the choice is, in order:
  1. one whose latest cycle has come;
  2. the one that uncovers more successors;
  3. greater critical-path height;
  4. before colouring only, the instruction class: move < no register result < other < load < result from no registers;
  5. otherwise, list order, which is source order.

  Stores to two different globals do not alias (they name different objects), so they tie on everything and keep statement order. That
  is why statement order and chained assignment moved store order in our E rows. Loads go after moves and arithmetic of equal height.
  Register pressure overrides all of it when a class is full.
- **D (branch layout): `BE_schedule.c`.** The delay-slot filler takes an instruction from the branch's own block if one fits. Otherwise,
  when optimising, it takes the **target's first instruction**: moved if the branch is the target's only predecessor, **copied**
  otherwise. A conditional branch that receives such an instruction becomes branch-likely, unless `no_branch_likely`. Otherwise it
  emits a nop.
  - A dead copy left behind (our "dead copy of a branch-likely delay-slot instruction") means the target block had another predecessor.
    `return` vs `break`, a shared tail or an explicit `return;` changes that count, which is exactly the D tips.
  - b198 also copies a target instruction marked 6 into a branch-likely slot, which b210 does not (`B198_SLOT_COPY`).

### Where the native helps (and where it must not be trusted)

- **Diagnostics without risk.** Residue probe; and, with the source, internal dumps for our exact build. Most of the native's dump hooks
  (`MWCCPS2_DUMP`, `MWCCPSP_TRACE`) printed nothing for b198 in a test. They are guarded for the older builds, so b198 dumps need small
  additions to the clone.
- **Fast pre-filter, exe confirms.** A sweep can score with the native and rebuild only the best few with the exe. On 97.7% of files the
  answer is the same, but the exceptions are register-allocation cases, which is what the parked tier is mostly about.
- **Not for scoring the permuter.** For register-only rows the native's verdict can be wrong in both directions.

## 2. MWCCPS2-Matching-Techniques: comparison with MATCHING-TIPS.md

**No licence file**, so no text is copied here, only a short statement of each idea. Its evidence comes from a b210 project, and our
compiler is b198. The kit itself says its numbers were not rerun.

**Already ours** (same idea, our wording and example): native float-to-byte casts; separate integer and float argument banks; a
pre-call snapshot vs a reload; first assignment and declaration order for s-registers; pass-through parameters; switch with or without
`default`; comparison-operand flips (`x > K-1`); `opt_propagation off` / `opt_common_subs off` / `peephole off` per function; native
array initialisers; struct-array element type for addressing; real aggregates for frames; `no_branch_likely on`; "a pragma only counts
once shown to change code".

**New to us:**

| # | Idea (kit's label) | Status here |
|---|---|---|
| 1 | Pragma x declaration order as a 2x2, not one at a time (R02) | Tried: scripts/declsweep.py (below) |
| 2 | `opt_loop_invariants on` + a fresh bound expression (R07) | Default at our -O4,p (sweep: "on" changes 0 of 400 units). Only `off` matters for us. |
| 3 | `opt_scalarize off` keeps a real aggregate (S02) | Swept 2026-11-25: changes 0 of 400 matched units on b198. Kept as a probe for frame-size rows only. |
| 4 | Make a same-file helper `static` (R12): the caller loses a move/save | Not testable in single-function units. Relevant to merged files (mergetier), noted for docs/PARKED-GROUPS.md M. |
| 5 | Give the new value to a dead existing local, not a fresh one, for float operand order (R15, S05) | Agent technique; added to the tips list |
| 6 | Native signed `/` and `%` instead of hand-expanded shifts (R08, S08) | Agent technique; check parked rows with `sra`/`srl 31` sequences |
| 7 | Compound update on a narrow cursor (`u16 n; n /= 10;`) (S07) | Agent technique |
| 8 | Ternary vs if vs switch-on-bool at one select site (R10) | Agent technique |

**Methods worth taking:**
- **Record a result vector, not one score.** Instruction classes, CFG targets, register-only words: our diffkind already does part of this.
- **Run a negative control on the measuring setup.** Example: does the probe flag a planted wrong candidate? Our selftests do this for
  tools, not for matches.
- **Minimise a winning candidate**: remove each of its changes and see which ones the match still needs.

**Safeguards that match our rules:** never fake arguments or volatility, a pragma inside a function body governs the whole function,
masked byte equality is not link proof (our `make verify`).

## 3. Kazarov

- **mwccps2-debugger** (Raikaru; Kazarov installs it at a pinned commit in its image). Python plus GDB on Windows, against an
  exact-fingerprint compiler.
  - **What it writes.** Frontend boundaries, numbered PCode before and after each backend pass (CSE, copy propagation, peephole,
    pipeline, macro expansion, loop invariants, before scheduling), register-allocation priorities and physical assignments, and every
    scheduler ready-list choice, plus JSON.
  - **What it adds.** An experiment runner, a solver and a cross-version corpus.
  - **Profiles.** Live profiles exist for b210 and 2.4 only; b151, b198 and b205 have fingerprints and object corpora but no live
    layout.
  - **For us.** The native b198 (section 1) gives the same visibility for our exact build by instrumenting source instead of driving a
    debugger, and adding printfs to the clone is simpler than writing a GDB profile for b198.
- **port.h and host builds.** One source tree serves the PS2 build and the port. `include/kazarov/port.h`:
  - `PORT_INIT(x)` gives an initialiser only in the port;
  - `PORT_RETURN(x)` gives a final return the PS2 code lacks;
  - `PORT_FIX(...)` holds port-only code;
  - all three are empty under MWCC, and a test checks that the macro uses compile to the same bytes as hand-written PS2 text;
  - `PORT_OVERRIDE` tags a port definition, and `scripts/build/port_override.py` strips the same-named definition from the PS2 units when
    building the port.

  Host code lives apart: Vulkan graphics, audio, platform, and `sce/` reimplementations of the PS2 SDK libraries. Two details:
  - kernel threads run as cooperative fibres;
  - an arena allocator keeps blocks above 4 GiB and has helpers for widening truncated 32-bit pointers, because the port is 64-bit.

  Build: CMake and Ninja, MWCC under wibo in a container, `kz-mwcc` wrapping one compile with a depfile, host configurations with
  ordinary toolchains.
- **For our port** (docs/PORT-STATCHECK.md): fnstat runs matched C in a 32-bit harness at PS2 addresses. A real port is 64-bit, so it
  needs Kazarov's truncated-pointer handling or a 32-bit address space. `port.h`'s three macros are the least intrusive way to carry
  port fixes in matched sources without changing PS2 bytes.

## Plan

1. **Keep the exe as the reference.** The native is optional (`MWCC=native`) for diagnostics and quick looks. Revisit if mwcc-decomp
   decompiles `IRO_UnpromoteTypesLinear` and the remaining 4 residue-replay differences are understood.
2. **Residue-aware triage of parked rows (CPU).** Run `scripts/ubprobe.py` after each parked phase. A RESIDUE_MATCH row has the right
   C, and only the layout differs. For those, scan pads with the exe (`scripts/padscan.py`), or a file-size class, to find a layout that
   gives the needed residue, then add a gap_pad.tsv entry by the usual rule. A NO_EFFECT row is a real source problem. First run: no
   RESIDUE_MATCH, so this stays a check for new near misses, not a source of matches today.
3. **Instrument the native for b198 dumps** (in the clone, not here): PCode before and after copy propagation, the interference graph
   and colouring stack, scheduler choices. That gives a "why" tool for group F, D and E rows, like mwccps2-debugger but for our build.
4. **Native as a sweep pre-filter** (optsweep, declsweep): score all variants with the native, confirm the top N with the exe. Only if
   a sweep's wall time becomes a problem: today gap.sh's Python start-up costs as much as the compile.
5. **Tips**: add the 8 new ideas to MATCHING-TIPS.md (our wording; R12 to PARKED-GROUPS M), and the F/D/E mechanics above to
   PARKED-GROUPS.md so the parked-tier prompts carry them.
6. **Port**: adopt `PORT_INIT` / `PORT_RETURN` / `PORT_FIX` / `PORT_OVERRIDE` (our own header, same idea; Kazarov is MIT) when the first
   port unit is written.

## CPU trials on the parked rows

**Residue probe** (scripts/ubprobe.py; 226 parked/deferred attempts; build/ubprobe/report.tsv):

| Verdict | Rows |
|---|---|
| RESIDUE_MATCH | 0 |
| RESIDUE_GAIN | 23 |
| NO_EFFECT | 191 |
| SKIPPED | 12 |

- **No parked row is a pure layout problem.** No residue we can produce makes any attempt match, so a pad or size scan would not
  finish one either.
- **The residue moves some rows by a fair amount.** Largest gains: 0x1A2570 95.1 -> 97.8, 0x313590 87.5 -> 90.1, 0x31D8F0 83.0 -> 85.6,
  0x32E5E0 62.5 -> 64.9, 0x33B1A0 77.8 -> 79.2. In those rows part of the remaining register difference is the residue, and the rest is
  the C.
- **Skipped (12):** 5 objects objdiff cannot score, 3 recording failures, and 4 whose replay does not reproduce the exe (0x13A500 and
  0x33BB40 among them; the native crashes on 3 of the attempts too).

**Declaration order x pragma** (scripts/declsweep.py; 226 rows; build/declsweep/report.tsv):

| Verdict | Rows |
|---|---|
| DECL_MATCH | 1 |
| DECL_GAIN | 10 |
| COMBO_MATCH / COMBO_GAIN | 0 |
| NONE | 135 |
| NO_DECL_BLOCK | 80 |

- **One match: 0x31EB30.** Parked at 94.4%, it is 100% with `hi` declared after `lo4`. The attempt's own note had named that order as
  the next thing to try. Committed after `fn.py check` (byte-identical image).
- **Gains above the recorded %:** 0x18F8D0 91.3 -> 92.8 (reversed), 0x31D8F0 83.0 -> 84.3, 0x13B290 92.9 -> 93.2, 0x17C4C0 94.1 -> 94.5,
  0x2062F0, 0x312CB0, 0x31E820 (+0.2 to +0.3). The best sources are in build/declsweep/<unit>/best.c, not yet saved as attempts.
- **The pragma combination never beat both single factors.** The kit's R02 effect did not show here. Many rows' pragma hints are stale:
  the attempt changed after the 2026-11-25 sweep, and the hint now lowers the score.
- **NO_DECL_BLOCK (80):** fewer than 2 movable declarations, mostly because the initialisers call functions or use each other.
