# The native port: build, run, and milestone M0

Design and decisions: docs/PORT-DESIGN.md (section 12 holds the answers of 2026-12-19). Function-level checks against PCSX2:
docs/PORT-STATCHECK.md. This file is the working guide: how to build and run, and the M0 plan with its status.

## Build and run
- One-time: `cp port/local.cfg.example port/local.cfg` (gitignored) and set `iso =` and `elf =`. The runtime checks both sha1s at
  startup (ISO 5df730fa..., ELF 5b40279f...; cached in build/port/sha1.cache by path/size/mtime/inode). The ISO is read in
  place: never copied or extracted into the repo.
- Build: `make -C port -j16` -> build/port/kofxi (i686 gcc -m32, the fnstat float rules; game C in build/port/gobj, generated
  files in build/port/gen, written by scripts/portgen.py). The matching build is untouched.
- Run: `build/port/kofxi [--frames N] [--attempts] [--no-sha1]`.
  - A library function with no host version is a generated stub that traps (exit 3) naming it and its caller.
    `PORT_STUBS=log` logs each once and returns 0 instead: exploration only, never for a result anyone relies on.
  - `--attempts`: nonmatching/ attempts listed in config/port_verified.tsv (each verified by mipsdiff or fnstat) run in place of the original;
    any other attempt traps when reached.
  - Stand-ins (config/port_standins.tsv, `NAME<TAB>skip<TAB>reason`): an unverified attempt listed there is skipped (its gate
    returns 0) instead of trapping; the first use is logged with its caller and the end-of-run report counts the calls. A row
    goes when its attempt is verified or matches (portgen then ignores it and says so). PORT_ATTEMPTS=explore still runs the
    attempt. A platform version (recompiled stopgap or host function) is kept over an unverified attempt of the same function;
    a verified one stops the build until the platform row is dropped (scripts/portgen.py).
    A stand-in must not reach shared gameplay state: scripts/standin_check.py walks its static call graph in the original ELF
    (jal, bal, tail-call j/b) and fails if it reaches a function or touches (lui+offset) a data range listed in
    config/standin_forbidden.tsv (the rand_* draws, libc rand/srand, the network-mode random table). A skipped random draw
    shifts every later one, so the game would diverge. portgen refuses to build the port while it fails, and every
    test-batch run checks it. Indirect calls (jalr) are not followed; `-v` lists them with their call path.
  - `--window [SCALE]` (port/platform/window.c, SDL3 i686): the display output (what `--png` writes) in a window, 4:3
    letterboxed, paced to 59.94 Hz (`--no-pace`: unpaced); closing it ends the run with the report. Input reaches the game only
    through libpad (port/sdk/pad.c), port 0: a gamepad in SDL's standard layout (south CROSS, east CIRCLE, west SQUARE, north
    TRIANGLE, shoulders L1/R1, triggers L2/R2, back SELECT, start START, stick clicks L3/R3, d-pad, both sticks analog) or the
    keyboard (arrows d-pad, Enter START, Backspace SELECT, Z SQUARE, X CROSS, A TRIANGLE, S CIRCLE, Q L1, W R1, E L2, R R2).
    `--key FRAME[+N]:KEY[,KEY...]` pushes SDL key events (scancode names) through the same queue (scripted tests of the window
    path); `--window-shot N OUT.png` reads back what the window shows. SDL runs with the default MXCSR, the game with the EE's.
- Generated tables: scripts/portcensus.py (library calls from game code, code-pointer words in data, classified; ambiguous
  words reviewed in config/port_relocs_review.tsv). Library names with evidence: config/port_libnames.tsv.

## Rules for game C in the port
- Matched C is shared with the matching build. Any change for the port is behind a `PORT_*` mark in include/port.h (the
  original expression under `__MWERKS__`) and keeps `make verify` MATCH for every matched file touched.
- Asm-only units get hand C in port/game/fix/ (README there).
- `long` is 64-bit under CodeWarrior's EE ABI and 32-bit on i686: the port build preprocesses each game unit and rewrites every
  plain `long` to `long long` in the preprocessed text before compiling (port/Makefile LONGFIX; -malign-double gives it the
  EE's 8-byte alignment). The sources are untouched. Host code never uses plain `long` at an interface with game C.
- Undefined behaviour the PS2 resolves one particular way (a `return;` in an int function, an uninitialised local) is marked
  where it occurs with the include/port.h marks: `PORT_RETURN(x)` / `PORT_UNINIT(x)` give the value the EE leaves in v0 or the
  register (argued from the MIPS and the callers), `PORT_FIX` marks a correction whose original behaviour is in the comment.
  - `return;` in a non-void function is an error in the port build (-Wreturn-mismatch). The four such units are marked
    (2026-12-19): 0x12EC30/0x12ED00 return -1 there, 0x3579C0 returns 0x01E00000 (read as byte 0, not finished) and passes
    challenge_checkMatchResult's value through on its other paths, and 0x141510 returns the signed X distance.
  - The 13 that fall off the end of a non-void function (2026-12-19): PORT_RETURN with the PS2's value where it is known
    (0x13E5E0 returns 0 on its null path, 0x1429E0 returns x for x > 320, 0x356E10 passes challenge_checkMatchResult through)
    or the result is discarded by every caller (0x14BE50, 0x14D700, 0x19F750, attempt 0x173330); PORT_FIX(__builtin_trap();)
    where the end is unreachable (0x1427D0, the gallery pair 0x341640/0x3416C0) or follows the deliberate crash store
    (0x1A49D0, 0x1A54F0, 0x312C20). The port build now fails on -Wreturn-type (other warnings: build/port/gobj/**.warn). A result that depends on an unmarked case is not trusted.

## Verifying attempts (scripts/mipsdiff, decision B of 2026-12-19)
Source hashes (user rule, 2026-12-20): every config/port_verified.tsv row carries the source it was verified on (path@sha1-12:
the whole attempt file for a unit, the function's own text for host:/recomp: rows), as do config/port_uninit.tsv rows on the
attempt side; config/port_pending.tsv lists attempts checked but not verified (what is left, same hash). `scripts/portstale.py
--check` (run by `passthrough_census.py --check`, so by every test-batch run) fails when a verified attempt changed since its
check: re-run `mipsdiff.py check ... --record`. A pending row whose source changed shows `re-check`.
Static address check (user rule, 2026-12-20): `scripts/addrcheck.py --check` (also in the census): the global addresses an
attempt's object refers to (HI16/LO16 pairs, R_MIPS_26) must be among those the original code of the same functions forms
(lui pairs, jal/j targets); exceptions with their reason in config/addrcheck_known.tsv.
An unmatched attempt runs in the port only once it is verified (config/port_verified.tsv; portgen links the rest as traps,
PORT_ATTEMPTS=explore runs them anyway for exploration only). Verification compares the original MIPS with the attempt compiled
by CodeWarrior, both run in one R5900 interpreter (scripts/mipsdiff/ee.py), so FPU modelling cannot create or hide a difference.
- `python3 -I scripts/mipsdiff/mipsdiff.py check UNIT [--runs N] [--base IMAGE] [--record] [-v]`: the attempt is linked at
  0x02000000 (symbols by name from config/symbol_addrs.txt; an anonymous data section found in the original image without
  relocations is bound to the original's memory; a relocated one, a jump table, stays private and its original range is never
  mutated). Inputs: the base image (a PCSX2 RAM snapshot, default build/mipsdiff/base.bin; without one the ELF's load image),
  arguments from the original's call sites and the function's own constants, and mutated bytes among those read during the
  call (callees included; never code, .rodata 0x3D4700-0x405700 or the stack window). A run is kept when it reaches a new branch
  direction of the original. Compared after each run: every byte written outside the stack window, v0 or f0 by the prototype,
  callee-saved registers. A pointer argument into the stack window (a caller's stack buffer from a snapshot seed) puts the entry
  sp at or below it (2026-12-23), as in a real call; before, the callee's own frame could overlap the buffer, so a function
  saving more registers than the original (a host version) clobbered its saved s0. A run where the original faults or loops (a wild pointer from the mutation) is not an input and is
  not compared; an attempt that faults where the original returns is a difference. Differences go to build/mipsdiff/diffs/.
- Verified = no difference and every branch direction of the original covered; --record appends the unit with its runs,
  coverage and modelled library functions to config/port_verified.tsv. An uncovered direction leaves it unverified (it needs a
  better base image, or a justification that it is unreachable recorded with the row).
- Two checks, two purposes (decision of 2026-12-20, refining decision A). Attempt-vs-original equivalence needs no real
  hardware: mipsdiff decides it, hardware-touching functions included (MMIO log, below). fnstat, extended to log MMIO
  writes, is for validating the platform layer (host versions, the GS/DMA/pad/RPC replacements) against PCSX2 at M1; the
  "fnstat pending" notes are that later check.
- MMIO log: EE register accesses (0x10002000-0x1001FFFF) made by the function under test or the game code it calls are not
  performed. A write is logged as (register, width, value; a stack address as 'stack'); a read is an input: the k-th read of
  a register returns the k-th value of the input's sequence for it, then the input's base value (0 by default: a DMA channel
  reads idle), so a CHCR poll gets both outcomes. Verified = identical memory and identical ordered register-write logs, with
  every reachable branch direction covered; the row gets method `+mmio-log` and notes the registers written and read.
  Library code that touches registers is still made opaque (below). Clock inputs (decision of 2026-12-26, refining decision
  A): in attempt-vs-original checks of game code, the timer registers 0x10000000-0x10001FFF and COP0 Count are read the
  same way, a per-read value sequence varied across runs (writes logged and compared); verified = identical behaviour for
  all values with full coverage, method `+clock-input`. Decision A still holds for host versions of clock functions (fnstat
  at M1) and for library code (a library callee that reads a clock is never opaque). Still not verifiable here (check exits
  3): timer and Count reads outside that mode, the GS privileged registers 0x12000000, VU
  memory, COP0 other than the Status/DI/EI interrupt guard, and an unmodelled syscall on an unmutated input. Modelled
  without running them (listed in the record): SyncDCache (0x10D4B0), syscalls EndOfHeap, FlushCache, Deci2Call (absent on
  retail), Create/Delete/Signal/WaitSema, and PollSema whose success is part of the input.
- Opaque calls: a callee (library code, or a game function other than the one under test: shared code both sides run) that does hardware I/O itself (a syscall, COP0, or a
  hardware register page it builds) becomes opaque on both sides when a run reaches it: each call is recorded with its
  argument registers (stack addresses normalised: the frames differ) and returns a value that is part of the input. The call
  sequences must be equal too. A callee that reads a clock (timer registers, COP0 Count) is never opaque (decision A), except
  in clock-input mode (attempt-vs-original checks, 2026-12-26): a library function that reads a clock is made opaque, its
  return values varied like any opaque return, and the row is tagged +clock-input (first case: GetTimerSystemTime 0x1A6A40,
  under result_isTimeBudgetSpent, for 0x1770D0).
- Which registers an opaque call compares (`arity`, 2026-12-26): the argument registers a0-t3 the function reads on some path
  before writing them, by backward liveness over its control flow (delay and likely-branch slots, jump tables, calls reading
  their callees' arguments, tail calls, syscalls by number: `SYSCALL_ARGS`). Before, a linear scan in program order: it also
  ignored `lui` as a write until 2026-12-26 (over-counting only: false differences, e.g. leftover a0/a1 at 0x100438/0x100CD8
  in the libgraph host check) and a write on one branch arm hid a read on the other (could under-count). A varargs function's
  spills of its variadic registers count as reads (an opaque call never runs the body). Inside a scanned body, a call to a
  `VARARGS_RULES` function whose deciding argument is a constant on every path reads only the slots it uses: scePrintf,
  printf, sprintf (the format string's conversions), sceOpen (the mode only with SCE_CREAT). Checked in the library code on
  2026-12-26: the EE side copies the mode into the RPC packet on every open and the IOP's FILEIO (IOPRP310.IMG on the disc)
  hands it to IOMAN open on every open, so the device driver decides; the game's only constant-name sceOpen calls open
  rom0:ROMVER read-only, and ROMDRV's open never reads the mode. Another device opened without SCE_CREAT needs a recheck. Recomputed for every verified and pending
  row's opaque functions against the scan each was recorded with: no row's set grew (build/scratch/m1/aritydiff*.py).
- Data the game never writes is never mutated (2026-12-26; before, only .rodata 0x3D4700-0x405700 was): scripts/mipsdiff/
  neverwritten.py scans every function of the executable (constant addresses through lui/addiu/ori/move and the frame's
  spills, stores through them, and the escapes of an address: stored as a value, passed to a callee that reads that
  argument, returned, used in other arithmetic) and the image's pointer tables; an escaped address makes its object
  writable up to the next symbol, escaped address or config/mipsdiff_dataobjs.tsv row (reviewed starts of library data
  objects; a heuristic bound). About 20 KB of .data and 100 KB of .bss come out never written (cached in
  build/mipsdiff/neverwritten.json). The host C's copies of that data are checked statically instead:
  scripts/mipsdiff/hostlit.py requires every nonzero word a host-checked function of the original (and the library code it
  calls) reads from it to appear as a literal of the host function or the static helpers and macros it uses (exit 1
  otherwise; a changed coefficient in vu_sincos fails it). FUN_00103f78's 97 differences came from mutating the sine
  coefficients at 0x3584A0, which the host C holds as literals.
- A recorded check that does not verify a key withdraws the key's verified row and records it pending with the result
  (2026-12-26; before, a failing recheck of a host/recomp file left the old row, and a failing unit check added a pending row
  next to the stale verified one).
- Port-state bases (2026-12-21): `scripts/portsnap.py PORT.bin OUT.bin` turns a port arena dump (`--dump-at N`) into a base
  image by translating the host code pointers back to MIPS addresses (only words that are a host function's start and differ
  from the ELF's load image). It is an input only, for functions no PCSX2 snapshot drives (the title screen): both sides run
  from the same bytes, so equivalence is decided as with any base; it says nothing about what the PS2 holds. The base sha1s go
  into the row as usual; the dumps stay under build/mipsdiff/ (port-title1712/1918/1950 for 0x17A260 and 0x178CF0). The frame
  sampler runs only 3 frames from a title base: a Timer 1 read (0x10000800, a clock: not modelled) stops sys_updateFrame, so
  take the dump just before the function's first call. `--argseed LOG` tuples are now also run whole (argseed.py promised
  it, but only used the values per parameter).
- Re-check recipes (2026-12-23): every `check --record` also writes the arguments it ran with (bases, `--argseed`, `--runs`, `--src`)
  to config/port_recipes.tsv under the row's key, and `mipsdiff.py recheck KEY... | --stale [--dry-run]` re-runs them with --record; the
  STALE lines of scripts/portstale.py name the recheck command. A row recorded before recipes existed: recheck finds its bases by their
  recorded sha1 under build/mipsdiff/ and warns that an --argseed or --runs it needed is not known (0x14E3F0 needs
  config/mipsdiff/arglog/14e3f0-hand.log and 300000 runs, 0x313590 config/mipsdiff/arglog/313590.log; both seeded by hand). Argument logs
  are tracked in config/mipsdiff/arglog/ (the `arglog:` lines only, argument values; user decision 2026-12-23; capture them there with
  PORT_ARGLOG and keep only those lines); memory images stay local under build/mipsdiff/ (game RAM, never in git). A recipe whose base or
  log is not present in the checkout is not run: recheck and the STALE line name the missing files.
- Call-time bases (2026-12-22): `PORT_ARGDUMP=DIR` (with `PORT_ARGLOG=NAME[,NAME...]` (a list since 2026-12-25: one route run captures every function, tuples counted per function), `PORT_ATTEMPTS=explore`) writes the arena at the
  call for each of the first `PORT_ARGDUMP_N` (default 4) distinct argument tuples, as DIR/NAME-K.raw; portsnap.py makes the
  base. Use these rather than a `--dump-at` image of another frame: arguments logged at frames 1714-1930 point into heap
  memory that the frame-2000 image had reused, so 0x314180 ran on a loop count of 0x012BA800 and read 0xFFFFFFFF as a float.
  On its call-time state the original never sees that operand. Dumps: build/mipsdiff/argdump/.
  `PORT_ARGDUMP_FRAMES=F[,F...]` (2026-12-25) adds the arena at the first call at or after each frame F, as DIR/NAME-fFRAME.raw,
  whatever the arguments: later game states for a function with one tuple (0x1770D0: argdumpM1af).
- EE floats in ee.py (2026-12-22): exponent 255 is an ordinary number (no NaN or infinity), Fmax is 0x7FFFFFFF, overflow and
  x/0 clamp to +-Fmax, denormals read as zero and tiny results flush to zero, rounding toward zero. Before this an exponent-255
  operand made the function unverifiable. The port's x86 floats do not share this: a site where real game state carries an
  exponent-255 value needs a PORT_ mark (docs/FLOAT-AUDIT.md section 2); none found yet (0x314180, 0x3145A0: only from
  mismatched state, see above). PCSX2 clamps to 0x7F7FFFFF instead; validate's 13 captures do not reach either value.
- Several snapshots: `--base` may be given more than once (base.bin main menu, base-fight.bin Practice fight): each input
  belongs to one image, runs alternate, coverage is combined; the row records every image's sha1. A function the main menu
  never drives (the fight scenes of scene_dispatch) is covered from the fight snapshot.
- Budget: `--runs` (default 200000) is a ceiling; a check stops once every direction is covered after max(500, 1000 per
  conditional branch, at most 20000) runs. The original's step cap is 2M until 20 runs finish, then 20x the median finished
  run (at least 50000): a run the original does not finish is not an input.
- libcdvd and the LZ loader are modelled (2026-12-22), as the port has them (port/sdk/cdvd.c): sceCdRead (0x11C3A8) copies the
  sectors from the user's disc image, read in place through port/local.cfg after the sha1 check (the port's
  build/port/sha1.cache, same key), never copied; sceCdGetError 0 (0x30 past the image), sceCdDiskReady 2, sceCdSync 0.
  file_decompressLz (0x1A43F0, matched) runs as the same byte loop in Python on live memory: interpreted, the 12 MB
  DEMO\OPENING.GRC passes the step cap. Before, these were opaque: an opaque function returns the input's next `rets` value (0
  when they run out), so a seed or preset input spun in `while (sceCdRead(...) == 0)` and loaders parsed zeros.
- Presets may also give an opaque function's return values: `ret@FUNC=V[,V...]` (in call order, the last repeating).
- An input that makes a callee opaque (hardware reached in a library function) is run again with it opaque (before, it was
  dropped: a seed or preset tuple runs once, so 0x176DB0's presets never counted).
- config/port_opaque.tsv makes a library function opaque from the start for one function under test, with a reason: for
  branches that depend on library state the snapshot cannot reach (a finished file read on the main menu). The library code
  is the same on both sides, so this only widens the inputs.
- A difference in a run where a side read a stack byte nothing wrote (garbage: the two frames differ in layout) is set aside
  and counted (uninit-stack), with the first one shown; such runs still count for coverage. Every such read site goes to
  config/port_uninit.tsv with its evidence: the original is rerun with the stack prefilled 0x00 and 0xFF; when the results are
  identical the value never reaches a result and the site is decided `unused (auto)`. Any other site (fill-sensitive, or
  read only by the attempt) needs a PORT_UNINIT decision by hand: what the PS2 leaves there (an fnstat capture, or a
  snapshot where the bytes end up in a global), as zero / value V / unused, with the reason. scripts/passthrough_census.py
  reads the table (kind uninit-stack): a read in the function's own code also needs the value in the source
  (PORT_UNINIT_MEM / PORT_UNINIT, include/port.h), a read inside a library callee only the decision; --check fails otherwise.
- Rows whose run made hardware-touching library calls opaque get method `+opaque-hw` and a note "fnstat pending": the
  function's own code is verified, the hardware behind the opaque call is not; they stay flagged for the M1 fnstat check of
  the platform layer.
  `+opaque-listed` marks config/port_opaque.tsv use. `--record` replaces the unit's earlier row.
- Interrupt-guard directions (the library DI helper 0x116EA0 returned 0: the function was called with interrupts disabled) are
  justified by callers, not by runs: `python3 -I scripts/irqreach.py ADDR...` (direct callers, interrupt handlers and their reach,
  where address-taken callers go, DI sections; verdict `unreachable` or `check by hand`).
- Branch directions no valid input reaches are listed with their reason in config/port_unreachable.tsv; they are reported as
  justified and not required.
  Fix-up rows (the taken direction of CodeWarrior's u32->float `bltz[l] R` and float->u32 `c.le.s 2^31, x; bc1t[l]` fix-ups,
  reachable only by a value >= 2^31) are proved by `python3 -I scripts/mipsdiff/fixup.py scan ADDR [--tsv]`: reaching
  definitions of the tested register over the function's CFG (delay and likely slots as executed, dead likely-slot copies left
  out, calls clobbering the caller-saved registers, jump-table targets from the dispatch), then an interval per definition
  through its sources, integer and float (the EE accumulator of mula.s/madd.s included). Justified only if every definition is
  below 2^31; never for full-width loads, arguments, call results, loop-carried values, possibly negative differences, sums
  reaching 2^31, divisions by an interval holding 0, lwc1 outside .rodata. `--tsv` writes rows for the justified sites;
  `fixup.py check` re-derives every fix-up row of the table (a row not at a fix-up site, or a u32->float row claiming a
  reaching-definition check the tool cannot prove, fails); `fixup.py --test` is the self-test (31 synthetic cases, 20 of them
  must be refused). Both run in every test-batch pass. Rows the tool cannot prove keep a human reason (the 24 FUN_00178CF0
  float rows: a quotient int16 / (int16 + int16) whose divisor is never 0 for reasons outside the interval analysis).
- A word holding a code address of the function on each side (a saved return address a library copied into data) counts as
  equal; the count is reported. So does a word holding one of the unit's own functions, its original entry on one side and
  its attempt entry on the other (a callback the unit passes, e.g. net_findRoomInit storing FUN_0034f360 through
  FUN_002099d0), in check and in validate --matched; a pointer to a different function of the unit still differs.
- check prints a progress line every 2000 iterations (MIPSDIFF_PROGRESS=n), flushed: runs by outcome, differences,
  directions covered and justified, corpus, elapsed.
- `mipsdiff.py validate [--captures] [--matched N]`: the interpreter's checks, run after any change to ee.py. Every real PCSX2
  fnstat capture (title KOF XI; the selftest's are skipped) must write what PCSX2 wrote and return what it returned, and N
  matched units linked from their own CodeWarrior objects must agree with the original on every run (2026-12-19: 13 of 13
  captures, 40 of 40 units).
- `mipsdiff.py snapshot OUT`: the base image, read from a paused PCSX2 over PINE (fnstat's layout: RAM 0x100000-0x2000000, then
  the scratchpad), twice, refused if the reads differ.

## Native checks (matched C built natively vs the original MIPS; 2026-12-27)
Why: a matched function is byte-identical under CodeWarrior, so mipsdiff (which compiles the C with CodeWarrior) cannot see a
fault of the native build: undefined behaviour the EE tolerates (an uninitialised return, a pass-through register), long
width, signedness, float conversion, struct layout. First find (2026-12-27): 0x1970D0 actor_checkDefenderBoxFlag returned r
unset with the defender's flag clear; on the PS2 the caller's v0 passes through (b & (1 << j), never -1), gcc folded it to -1
always, so actor_checkBoxPair never ran and no hit connected (throws use the catch path). Fixed with PORT_UNINIT; the census
kind ret-passthrough now finds this class statically (scripts/passthrough_census.py).
- Probe build: `make -C port probe PROBE=NAME,...` -> build/port-probe/kofxi (its own gen/, PORT_GEN for portgen). Each listed
  function's top-level definition is renamed __real_NAME in its preprocessed unit (scripts/probegen.py rename) and an asm
  trampoline named NAME stands in front (probegen.py gen, build/port-probe/obj/port/probe_gen.c, with probe_gen.json: MIPS
  address, return kind, parameter kinds), so calls from the same unit, other units and relocated code pointers all reach it.
  The trampoline copies 32 stack words to the real call and hands eax, edx and an x87 result to port/tools/probe.c.
- Captures (port/tools/probe.c): `PORT_PROBE_DIR=DIR` with PORT_PROBE_FROM/TO (frames), PORT_PROBE_N (per function, default 3:
  distinct argument tuple and frame), PORT_PROBE_MAX (64): NAME-K.before.raw (the arena at the call), NAME-K.after (the bytes the
  native call changed), NAME-K.txt (stack words, eax/edx/float result, nested probes), calls.log (every probed call in the
  window, with its result: a function that never returns another value shows here first).
- Compare: `scripts/nativediff.py DIR`: the original runs in ee.py from the before image (host code pointers translated back,
  portsnap.py's rule) with the captured arguments; its writes and result (at the C width) against the native ones. Verdicts
  same / DIFF / not compared (an argument into the port's stack, a fault or hardware in the original); `first difference` is the
  earliest differing capture whose nested captures are all the same. ee.py starts each run with v0 = 0, so a pass-through of the
  caller's v0 shows as the original returning 0. Negative control (2026-12-27): with 0x1970D0's fix reverted, the three captures
  of actor_checkDefenderBoxFlag differ (original 0, native -1) and it is the first difference; with the fix all 43 are the same.
- Standing check: `scripts/native_fight.sh [--keep]` (also `make native-fight`): the probe build for config/native_fightpath.txt
  (collision pass, hit checks, catch, damage), the Practice hit route (practice.pads + practice-hits.pads, frames 6390-6780) and
  the attract demo fight (attract.pads, 4048-4400), nativediff on both; exit 0 pass, 1 a difference, 2 build/route failure; ~9 min.
  Arena images stay under build/nativediff/ and are deleted after the comparison unless --keep. 2026-12-27: pass (practice 49
  captures, 47 same, 2 not compared; attract 41, 40 same, 1 not compared). `scripts/test-batch.sh --full` runs it (a difference or a
  build/route failure fails the full run; skipped with a note without port/local.cfg); run it by hand after port fixes on the fight
  path; extend the list when a route reaches more matched fight code.
- Limits: a capture whose argument points into the port's stack is not compared (the base image has no port stack); a double
  parameter is not placed yet; only the functions listed are captured, so a difference in an unlisted callee shows in its
  listed caller (add the callee to narrow it down); the comparison is on the port's state, not the PS2's.

## VU0 macro mode in ee.py (2026-12-23; not validated yet)
Why: the menu backdrop (stage_resetModelState, stage_calcNodeTransforms) calls 9 libvu0 functions (0x103418, 0x1038A8, 0x103A48,
0x103AC8, 0x103B18, 0x103CC0, 0x103D90, 0x103E80, 0x103F78; 0x103D90/0x103E80/0x103F78 through 0x103D18, a sin/cos polynomial
with VSQRT). Their host versions are checked as native C against the original MIPS run in ee.py, so ee.py's VU semantics must be
right. Decision (user, 2026-12-23): documented behaviour first; rules documented only for the EE FPU (COP1) are tagged
**COP1-assumed** ("documented for COP1, assumed for VU"); where only PCSX2 decides, **PCSX2-reference** (its VU *interpreter*,
pcsx2/VUops.cpp and VUflags.cpp, read as a behaviour reference; no code taken); Sony's VU manual is not used. The public VU
documentation (ps2tek's VU pages) covers flags and timing only, not values.
- **Scope** (`EE.cop2`): lqc2/sqc2 (low 4 address bits ignored, as lq), qmtc2/qmfc2; VADD/VSUB/VMUL/VMADD/VMSUB in the plain,
  broadcast and Q forms and their accumulator forms (VADDA... VMSUBA); VMOVE, VMR32, VSQRT, VWAITQ, VNOP. VF0 reads (0, 0, 0, 1.0)
  and ignores writes; a masked lane is left as it was; VDIV and VOPMULA/VOPMSUB since 2026-12-25 (below). Anything else raises Unsupported: I forms, VRSQRT, VFTOI/VITOF,
  VMAX/VMINI, VABS, VCLIP, integer ops, cfc2/ctc2 (MAC/status/clip flags and VI registers are not modelled), VCALLMS, bc2.
- **Rules**, each counted per run when met (`ee.VU_EDGE`; mipsdiff prints the runs of the original that met each one, and the
  row's note lists them, so it is visible which verifications depend on a tagged rule):
  (These are the tags as first set; since the hardware run of 2026-12-28 each rule's status is `hardware`, `hardware-corrected`
  or `open`, with the behaviour the hardware showed: table in 'Real-hardware float test harness'. Corrected since: add/sub keep
  one guard bit (`ee.addq`), an overflowing MADD/MSUB product saturates the result; new: `mul_low`.)
  - `rz_ne_rn` COP1-assumed: results are rounded toward zero (exact value, then truncated); counted when IEEE round-to-nearest
    would give a different last bit (ps2tek on COP1: "the least-significant bit may vary ... not well understood"). PCSX2's
    default VU0 rounding is Chop/Zero too.
  - `addsub_align` open: add/sub round the exact sum; counted when the smaller operand loses bits in alignment, where hardware
    without a full sticky bit could differ (FLOAT-AUDIT.md section 3 raises the same question for the soft double).
  - `exp255_in`, `exp255_out`, `overflow` COP1-assumed: exponent 255 is an ordinary number on input and output; a result at or
    above 2^129 saturates to +-0x7FFFFFFF. PCSX2 differs here: it clamps exponent-255 operands and results to +-0x7F7FFFFF, so a
    PCSX2 capture that meets one of these is expected to differ (the validation lists them separately).
  - `denormal_in`, `denormal_out` COP1-assumed: a denormal operand reads as zero and a result below 2^-126 is flushed to zero;
    the zero keeps its sign (PCSX2-reference).
  - `zero_sign` PCSX2-reference: an exact-zero sum is +0, -0 only for -0 + -0 (and -0 - +0); a zero product has the sign of
    the xor.
  - `madd_fused` PCSX2-reference: VMADD/VMSUB/VMADDA/VMSUBA round the product before the add (two roundings; PCSX2's
    interpreter computes ACC + fs*ft as float expressions); counted when a single rounding would differ.
  - `sqrt_negative` COP1-assumed: VSQRT takes the root of |x| (ps2tek: the I flag is set; flags are not modelled).
  - Raw-bit moves (PCSX2-reference): VMOVE, VMR32 and qmtc2/qmfc2 copy bits without conversion.
  - Added 2026-12-26 for FUN_00309ca0 (screen transform with a clip test, a host version in libvu0.c), all tag open:
    `vu_flags`: the MAC (vi17), status (vi16) and clip (vi18) flags read or written by cfc2/ctc2. Each FMAC result (add, sub,
    mul, madd, msub, opmula, opmsub) sets MAC per dest field (Z: magnitude zero; S: sign bit; U: flushed to zero; O:
    saturated; bit 3 = x .. bit 0 = w; fields outside the mask cleared) and the status Z S U O bits (0-3) with their sticky
    copies (6-9) OR-ed in; VDIV sets I (0/0) or D (x/0) with sticky bits 10/11; ctc2 vi16 writes only the sticky bits; the
    hardware's flag pipeline delay is not modelled. `op_vftoi`: VFTOI0/4/12/15, truncation toward zero, saturating.
    `op_vmfir`: VMFIR from vi0 (VI1-15 are not modelled: Unsupported). Until captures validate them, a check using them is
    recorded pending with the rule named.
  - Added 2026-12-25 for the stage camera (sceVu0CameraMatrix 0x104148 and its callees OuterProduct 0x1034A8 / Normalize 0x103588,
    DivVector 0x103740, FUN_00309d70): VDIV and VOPMULA/VOPMSUB. Each use is counted (`op_vdiv`, `op_vopm`, tag open), so a
    check that runs them is recorded pending ("depends on unvalidated VU0 rule") until PCSX2 captures of these functions
    exercise them. VDIV: Q = fs.fsf / ft.ftf, the exact quotient rounded toward zero (as rz_ne_rn); `div_zero` COP1-assumed: a
    zero or denormal divisor gives +-0x7FFFFFFF with the sign of fs xor ft (the EE FPU's documented x/0 result; the D/I flags are
    not modelled; PCSX2 gives +-0x7F7FFFFF). VOPMULA.xyz: ACC.x = fs.y*ft.z, ACC.y = fs.z*ft.x, ACC.z = fs.x*ft.y (each product
    rounded); VOPMSUB.xyz: fd = ACC - (the same rotated products), product rounded first (madd_fused applies). Captures to take
    (stage camera on the main-menu backdrop): one fnstat capture each of 0x104148, 0x103588, 0x1034A8, 0x103740 and 0x309D70.
  - Q: VSQRT writes Q at once and marks it pending; reading Q before VWAITQ raises Unsupported (the value would depend on timing).
- **Gate**: `ee.VU0_VALIDATED`, the level the model has been validated against: `None` (now), `'pcsx2'` (fnstat captures from
  PCSX2's VU interpreter path, replayed by `mipsdiff.py validate`), `'hardware'` (the real-PS2 harness, later item below). While
  None, a check whose functions run any COP2 instruction is NOT VERIFIED; a clean one is recorded in config/port_pending.tsv with
  "VU0 model not validated yet" and its edge cases. A verified COP2 user records the level in its method (`+vu0-pcsx2`,
  `+vu0-hardware`) and note. When the level rises, `portstale.py --check` (the census) lists every row verified at a lower level
  as `VU0-UPGRADE ... re-check: mipsdiff.py recheck KEY` (informational, not a failure). Each level change is its own commit.
  Rule gate (user, 2026-12-23): `ee.VU0_VALIDATED_RULES` lists the `VU_EDGE` rules the validating captures exercised. A check
  whose original meets any other rule is recorded pending "depends on unvalidated VU0 rule X" (mipsdiff `vu_block`), not
  verified, whatever the level. A rule is added only with captures that exercise it.
  Validated-rule inputs (user, 2026-12-24): such a check still verifies when the runs whose original stays within
  `VU0_VALIDATED_RULES` alone cover every branch direction, with 0 differences over all runs (a difference on an excluded run
  blocks too). The excluded runs are compared but not counted; the row's method gets `+validated-inputs` and its note "verified
  (validated-rule inputs): N runs excluded, excluded rules: rule=n,...". If coverage needs an excluded run, the row stays pending
  (the pending note gives the validated-input coverage). Once every excluded rule of a row is in `VU0_VALIDATED_RULES`,
  `portstale.py --check` lists it as `VU0-RULES ... re-check` (informational).
  Since 2026-12-28 the level is `'hardware'` and VU0_VALIDATED_RULES holds the rules the hardware run confirmed (or confirmed
  after correction); rows recorded at the pcsx2 level keep their method until they are rechecked.
- **Status (2026-12-23): level `'pcsx2'`.** 30 fnstat captures at the main menu (build/fnstat/batch-20261223-185804, PCSX2 with
  the EE recompiler off, EE rounding Chop/Zero, VU0 clamping Normal): all MATCH in `mipsdiff.py validate` (43 captures with the
  earlier 13, 0 bad). Confirmed rules: `rz_ne_rn` (9-11 cases per rotation capture: PCSX2 agreed with round toward zero each
  time), `zero_sign`, `addsub_align`; plus every instruction form of the 9 functions and the VSQRT/VWAITQ/Q path. Not exercised
  (checks meeting them stay pending): `exp255_in`, `exp255_out`, `overflow`, `denormal_in`, `denormal_out`, `sqrt_negative`.
  `madd_fused` added from the 3D stage batch (ESAKA 2, build/fnstat/batch-20261223-193538, 30/30 MATCH; one case). The menu backdrop is static: several captures recompute the values already in memory (still compared byte for
  byte), and inputs vary little; a moving 3D stage (stage IDs >= 9, below) would add variety.
- **Where the stage code runs**: `stage_drawFrame` (from sys_main) works only when a task calls `stage_requestDraw`:
  stage_ModelDrawTask, created by `stage_createTasks` (0x150CC0) only for stage IDs >= 9 (IDs 0-8 are 2D panel/object stages
  and never reach libvu0; a fight capture on one gets NO CALL), net_stageDrawTask (network screens), and the menu backdrop.
  Stage IDs (2026-12-23, from the ELF): the Practice menu's stage option is `g_practice.o9`, stepped 0-17 with LEFT/RIGHT
  (fun_003383d0.c, `menu_moveCursorLeftRight(o9, 18)`), shown with the label `g_3d2c40[o9]` (20-byte entries) and loaded as
  stage `g_3d2db0[o9]` = o9 (an identity table). Debug names from `g_392150` (snd_pollStageBankLoad's print):
  0 CAMBODIA (Ruins), 1 JAPAN (Temple), 2 AMERICA (Alley), 3 RUSSIAN (Ice Festival), 4 SOUTH (Beach), 5 ITALY (White Town),
  6 SPAIN (Aqueduct), 7 BOSS1 (The Final Hall), 8 BOSS2 (The Different Space): 2D. **3D (model stages, libvu0):** 9 SHUTTLE 1,
  10 SHUTTLE 2, 11 ESAKA 1, 12 ESAKA 2, 13 WHEEL 1, 14 WHEEL 2, 15 CONCERT 1, 16 CONCERT 2 ("3D STAGE 1-8", files
  `\DATA\BG_BIN\KOF_01-08.BIN`, loaded by stage_loadModelData as id - 8); 17 RANDOM (0-16). Arcade picks from 0-6 and 9-16.
  To capture a moving 3D stage: Practice, stage SHUTTLE 1..CONCERT 2 (press RIGHT 9+ times from CAMBODIA, if the menu shows these
  labels), then run the targets-vu0 batch during the fight.
- **Validation** (before any host version is verified): `mipsdiff.py validate` replays fnstat captures (PCSX2 before/after images)
  in ee.py: captures of the 9 libvu0 functions and of stage_scaleMatrixAxes (0x309740, the one matched game function with inline
  COP2). A capture that meets an exponent-255 or overflow case is expected to differ from PCSX2 and is reported, not counted as a
  failure (`validate` prints each capture's COP2 count and edge cases).
- **PCSX2 session** (targets: scripts/fnstat/targets-vu0.tsv, 3 captures each; hooks from `fnstat.py build NAME --capture-only`,
  which needs no C):
  1. PCSX2 settings (checked in PCSX2's source, 2026-12-23; behaviour reference only):
     - Settings > Advanced > EmotionEngine (MIPS-IV): untick **Enable Recompiler** (the EE interpreter). Only then do macro-mode
       COP2 instructions run through the VU interpreter (pcsx2/VU0.cpp -> VUops.cpp: vuDouble, VU_MACx_UPDATE), the chosen
       reference. With the EE recompiler on, microVU's op generators compile them inline into the EE block
       (microVU_Macro.inl, `REC_COP2_mVU0`), whatever "Enable VU0 Recompiler (Micro Mode)" says: that box only decides how VU0
       microprograms run (VCALLMS), which these functions do not use. Leave it as it is.
     - Rounding: macro-mode ops run under the EE's FP control register on both paths (FPUFPCR; nothing loads VU0FPCR around them,
       only the microprogram dispatcher does), so **EmotionEngine Rounding Mode: Chop/Zero** (default; DAZ and FTZ on) is the one
       that applies. "VU0 Rounding Mode" does not apply to macro mode.
     - Clamping: the interpreter's vuDouble/VU_MACx_UPDATE use the VU0 overflow setting: **VU0 Clamping Mode: Normal** (default:
       exponent-255 operands and results clamped to +-0x7F7FFFFF, the expected differences listed by validate).
     - The EE interpreter is slow: get to the fight or the main menu with the recompiler on, make a save state, untick it, and load
       the state again (restart the game first if PCSX2 does not apply the change while running).
     - PINE on, slot 28011, as for the other fnstat sessions.
     - Optional second pass with the EE recompiler on (microVU macro path) into a separate batch: where it differs from the
       interpreter pass, PCSX2's two paths disagree; those captures are informational only.
  2. Host: `python3 -I scripts/fnstat/batch.py build scripts/fnstat/targets-vu0.tsv`
  3. Get to a screen with a 3D stage: a fight (any stage) or the main menu after START (its backdrop runs the same stage code).
  4. Sandbox: `flatpak enter $(flatpak ps --columns=instance,application | awk '/PCSX2/{print $1}') python3 -I
     /home/z/re/kofxi-decomp/scripts/fnstat/batch.py run /home/z/re/kofxi-decomp/scripts/fnstat/targets-vu0.tsv --no-compare`
     (each call parks the EE a few seconds while RAM is read; ~10 x 3 captures).
  5. Host: `python3 -I scripts/mipsdiff/mipsdiff.py validate`. All captures MATCH (or differ only where an exponent-255 case is
     listed as expected) -> set `ee.VU0_VALIDATED = 'pcsx2'` in its own commit, with the capture list, PCSX2 version and settings in
     LOG.md. Any other difference
     -> the rule is fixed first (and tagged), then captured again.
- **Host versions** (2026-12-23): port/sdk/pure/libvu0.c, the 9 functions as portable C (one helper call per VU operation in
  the original's order: products rounded before the sum, as `madd_fused`; add/sub decide the sign of a zero sum explicitly
  (`zero_sign`), the only VU0 rule the FPU and the host do not follow by themselves; the 0x103D18 polynomial and VSQRT as
  `vu_sincos`; raw copies as 32-bit words). `mipsdiff.py check host --src port/sdk/pure/libvu0.c --runs 20000 --record`: all 9
  with 0 differences and every branch direction covered (the 9 interrupt-guard directions are justified in
  config/port_unreachable.tsv, justified by callers with scripts/irqreach.py: no caller runs with interrupts disabled). Verified: 0x103AC8 and 0x103B18 (no COP2: raw lq/sq), and
  0x103CC0 (`+vu0-pcsx2`, rules met: zero_sign). 2026-12-24, on validated-rule inputs (`+vu0-pcsx2+validated-inputs`): 0x103418,
  0x1038A8, 0x103A48, 0x103D90, 0x103E80, 0x103F78 (436 to 1170 counted runs each; before, pending by the rule gate), whose originals meet `denormal_in` and `exp255_in` (all six), `exp255_out` (five), `overflow` and `sqrt_negative`
  (the rotations) and `denormal_out` (two rotations). The snapshot seeds give these through uninitialised and garbage matrices
  in the callers' frames; the game's own transforms (the captures) never met them. Recheck them with `mipsdiff.py recheck
  host:FUN_xxx` after a capture or the hardware harness validates those rules.
- **Unit test**: `scripts/mipsdiff/vu0_test.py` (31 checks, in test-batch's portfix group): each rule hit on purpose with the
  expected bits, and the instruction forms decoded from words of the original code.

## Host versions of library functions
Three kinds, tried in this order:
- Recompiled (scripts/recomp.py, config/port_recomp.tsv): pure library code (no syscall, no COP0, no hardware register page used
  as a base address) translated mechanically from the MIPS into C over an EE register context, generated into
  build/port/gen/recomp.c at build time (never committed: it is derived from the original code). The listed functions get a
  wrapper with the game's prototype; their library callees are recompiled too unless they have a host version or are game
  code. EE frames use a 64 KB stack at 0x01FF0000-0x02000000 (the host malloc stops below it). Checked with
  `mipsdiff.py check recomp --src build/port/gen/recomp.c --record` (the call tree of recompiled callees counts for coverage).
- Pure hand C (port/sdk/pure/*.c): the same check (`--src port/sdk/pure/X.c --record`, recorded as host:NAME).
  Gate (2026-12-26): a function a pure file defines with no host:NAME row in config/port_verified.tsv (unchecked, pending
  or failed) is gated like an attempt: portgen renames it NAME__host and the gate traps ("unverified host C") unless
  PORT_ATTEMPTS=explore; the explore report lists it with the attempts. Calls inside the same pure file reach the renamed copy
  directly (a verified caller's check ran them). Hand host versions (port/sdk, port/cri) are not gated.
- Hand host versions (port/sdk, port/cri): hardware, IOP, files, the clock. Values the PS2 leaves in memory come from the PCSX2
  main-menu snapshot (build/mipsdiff/base.bin) where the code cannot decide them (handler ids, the pad frame, the IOP RPC
  client block); each is cited at its use.

## Recompiled stopgaps
Everything scripts/recomp.py generates is a stopgap: a machine translation of original library code, marked RECOMPILED
STOPGAP in build/port/gen/recomp.c and counted in the port's startup log. Each one is replaced by a clean reimplementation
(portable C in port/sdk/pure/, checked by `mipsdiff.py check host --src ... --record`) and then dropped from
config/port_recomp.tsv; the recomp row in config/port_verified.tsv goes with it. Current list (config/port_recomp.tsv plus
the callees it pulls in):
- 2026-12-25: replaced by host C in port/sdk/pure/libgraph.c (rows dropped from config/port_recomp.tsv; host check queued, the
  recomp rows of config/port_verified.tsv go when it passes): 0x1004E8 sceGsSetDefDispEnv (the DTV paths still trap through
  0x100438/0x1004D8), 0x1009E8 sceGsSetDefDrawEnv, 0x100BD0 sceGsSetDefClear (context 1; 0x102280 is the context-2 twin),
  0x100DC0 sceGsSetDefDBuff, 0x101058 sceGsSwapDBuff, 0x101468 sceGsSetDefAlphaEnv, 0x1014C8 sceGsSetDefLoadImage (it does not
  call 0x101468). Attract and Practice route GIF totals unchanged after the swap.
- 0x1A77F0 and its twin 0x1A79B0 (not a stopgap, it was a stub): game code outside every game unit, the two blend-mode switches
  (normal (Cs - Cd) * As + Cd / additive Cs * As + Cd: the static packet at 0x1BF31C0 rebuilt and sent); host C in libgraph.c
  2026-12-25 (names to confirm). config/port_recomp.tsv is now empty: 0 recompiled functions linked; route GIF totals unchanged.
  0x1A7B70 left the list 2026-12-22: matched (src/fun_001a7b70.c, a static GS packet), so the port runs the matched C.
Order: the replacements follow M0 (they change no behaviour); a new stopgap needs a line here when it is added.

## M0: links and starts (headless to the frame loop) - done 2026-12-20
Done when the game runs N frames headless without a trap, the boot state matches a PCSX2 capture, and a trap report lists
the library functions M1 needs next.

Steps (status 2026-12-19):
1. Done: portcensus.py and the classified relocations (1,852 code-pointer words: 1,148 tables, 13 game references, 607
   library-internal, 84 ambiguous, of which 83 decided automatically and 1 by review; 1,161 relocated).
2. Done: the 73 compile failures (`__int128` as `_BitInt(128)` aligned 16; `PORT_VA_PTR` for EE varargs; lvalue casts;
   per-unit prototypes in port/include/port_protos.h). make verify MATCH.
3. Done: link (2,866 objects; PS2-address data symbols by defsym; code pointers rewritten at load).
4. Done: ps2rt start (arena mapped non-executable at the PS2 addresses, ELF loaded, sha1 checks, MXCSR RZ+FTZ+DAZ, sys_main).
5. Done (2026-12-20): iterate on traps until the frame loop:
   - done: libc, SIF/IOP (reboot, module loads; network adapter and HDD absent), libgraph GParam/ResetGraph/SetDefDrawEnv/
     SyncV/SyncVCallback, DMA reset/GetChan/PutDrawEnv, libpad (port 0 DualShock 2 analog, port 1 empty), libcdvd (sector
     reads by LSN through the game's own disc table; ReadClock, pinned by default to 2006-07-27 12:00:00, `PORT_CLOCK=YYYY-MM-DDTHH:MM:SS` or `PORT_CLOCK=now`: 'Determinism'), libsdr
     (accepted silently), CRI ADX (ADXF partitions over KOFXIBGM.AFS, the only AFS; silent ADXT players), malloc;
   - 2026-12-19, exploration mode (`PORT_STUBS=log PORT_ATTEMPTS=explore`): 1200 frames without a trap; the frame loop
     (scene_dispatch) runs from frame 153. Reached on the way: 27 stubs and 14 unverified non-matching attempts (the report
     at the end of a `--frames` run lists both). Without the exploration switches the first trap is the attempt
     fun_001a3130 (pad_pollAll, frame 31);
   - 2026-12-20: the boot stubs have host versions (libgraph SyncPath/draw env/load image, the vsync timer, memory card "no
     card", the "no adapter" network path) and the 11 attempts on the boot path are verified (config/port_verified.tsv:
     mipsdiff, with +mmio-log for 0x31E820). `--attempts --frames 6000` runs without a trap, 0 stubs reached; exploration
     mode reaches no unverified attempt either.
6. Done (2026-12-20): the boot-state comparison. `build/port/kofxi --attempts --dump-at 1 OUT` writes the arena at the first
   sceGsSyncV call (snapshot layout); build/mipsdiff/boot-vsync1.bin (sha1 6bbcec38...) is PCSX2 paused on a breakpoint at
   sceGsSyncV (0x1010B8), first hit, normal BIOS boot. `python3 -I scripts/bootcmp.py PCSX2.bin PORT.bin` classifies each
   differing word: host code pointers translated by name (1,162, all equal), config/port_bootmask.tsv ranges (human-reviewed:
   the Timer 1 overflow count, pad DMA buffers, an RPC client, the power-off thread's stack, the newlib heap, the main stack;
   194 words), library work areas (referenced only by library code, listed by owner; 2,026 words: CRI ADX, SIF, libc, cdvd,
   pad, sdr), and game globals: 0 differ. The trap report: `--attempts --frames 6000` reaches no stub and no trap.
   The two items left after it, closed the same day without a capture: srand/rand moved to port/sdk/pure/libc.c and
   verified by mipsdiff against the original (host rows, 20,000 runs each on the three snapshots, 0 differences; the
   equivalence check of the 2026-12-20 split, no hardware involved); the heap start read from the snapshots already taken
   (EE newlib rounds chunks to 16 bytes, so file_initFileSystem's 82-byte request is the 0x60 chunk at 0x1DFC398 in all
   three; the port's malloc now gives the same address and size word). M0 is done.

Gates on every step:
- `scripts/passthrough_census.py --check`, `make check-nonmatching`, and `make verify` MATCH whenever a matched file is touched.
- The stub count in the link report only goes down.
- Comparison rules: words in the arena that hold host code pointers (callbacks the game stores, e.g. GParam+8, task
  entries) are translated to their MIPS addresses by name (the binary is linked -rdynamic) before comparing; library work
  areas the port does not emulate (CRI ADXT work buffers and partition buffer, IOP-side state) are masked and listed.
- Boot state: the arena at the first `sceGsSyncV` is compared with a PCSX2 RAM capture at the same point (fnstat compare, with
  its noise masks). M0 closes only when the game globals match, apart from listed IOP/clock-dependent bytes.
- Reimplemented functions with game-visible results (rand/srand at least) are verified against the original before M0
  closes: by mipsdiff when they touch no hardware (port/sdk/pure), by fnstat at M1 otherwise (the platform layer).
- test-batch `--full` before merging port-m0; make verify MATCH after the merge.

Needed from the user: one PCSX2 capture at the first vsync after boot (the exact steps are given when the port reaches the
frame loop). Not needed for M0: GS dumps (M1), fight recordings (M3), the real PS2 (FLOAT-AUDIT edge cases, later).

## M1: first boot to the title screen (CPU software renderer; plan approved 2026-12-20)
Rules agreed with the plan:
- **Licence**: PCSX2 is GPL-3. Its software renderer is a behaviour reference only, like the AGPL prior art: no code, tables or
  swizzle code are copied or ported from it. Matching its output is fine. The renderer is written from the GS manual's
  rules (formats, swizzles, rasterization, blending).
- **Reference**: PCSX2's software renderer stands in for the real PS2 during M1. A pixel difference that only PCSX2 decides
  (behaviour the manual leaves open, or where PCSX2 may itself differ from the hardware) is tagged `PCSX2-reference` in the
  difference lists, so it can be rechecked on a real PS2 later.
- **Packet comparisons** (check 2) are anchored to a scene and game state (the title screen idle, an attract scene's first
  frame by g_sceneId), never to a frame index from boot.

Step 0, PATH1/VU1 census (`python3 -I scripts/pathcensus.py`, 2026-12-20): no VU1 interpreter is needed.
- VIF1 and its DMA channel (D1) are touched only by libgraph's sceGsSyncPath (0x101150, waits for idle) and the reset
  function 0x1003D0 and by sceGsExecStoreImage (0x101970, which runs VIF1 in reverse to read GS memory back; 2026-12-22, it was
  listed as a reset function here). The game never sends on channel 1: all 51 sceDmaSend calls pass the handle g_9be688,
  which sys_main gets from sceDmaGetChan(2). The only other sceDmaGetChan calls are channels 8/9 (scratchpad DMA) in
  library code at 0x1E20D8-0x1E2280. Nothing writes VU1 micro or data memory, and with no VIF1 transfer there is no MPG
  upload, no XGKICK (PATH1) and no DIRECT (PATH2). Everything reaches the GS through PATH3 (GIF DMA channel 2), plus the
  privileged registers written by libgraph (0x100230, 0x100860 sceGsPutDispEnv, 0x1010B8 sceGsSyncV, 0x101970; 0x1B2CD8 in CRI).
- Game code only polls D2_CHCR (35 functions); all transfers go through sceDmaSend.
- The 3D stage backgrounds use VU0 in macro mode on the CPU: libvu0's sceVu0 matrix/vector functions (0x103398-0x104320,
  12 called from game code by the stage_* functions) and three game functions with inline COP2 (stage_scaleMatrixAxes,
  0x309CA0, 0x309D70). The only VU0 micro-mode call (VCALLMSR at 0x102D70) is reached from library code only. The results
  go out as ordinary GIF packets (stage_drawMesh*).
- Scope change: the attract loop's demo fight (scene 0x102) draws a stage, so the 10-minute attract run of M1 needs libvu0's
  macro-mode functions and those three game functions in portable C (PORT-DESIGN placed them in M3). They are pure
  computations, so they are checked by mipsdiff once ee.py runs VU0 macro instructions. This is not a VU1 interpreter;
  it is listed as a separate M1 item after the title screen.

M1 status (2026-12-20):
- GS renderer (port/gs/gs.c, written from the GS manual): GIF unpacker (PACKED, REGLIST, IMAGE; A+D), the two contexts'
  register state, local memory with every PSM's block/column layout, host-to-local and local-to-local transfers, CLUT loads
  (CSM1/CSM2), sprites, triangles, strips, fans and lines, texture function, fog, alpha/destination-alpha/Z tests, blending,
  bilinear magnification, and the display merge (PMODE, DISPFB/DISPLAY 1/2). sceGsPutDispEnv (port/sdk/graph.c) now writes
  the privileged registers. `--png N OUT.png` (repeatable) writes the displayed image at sceGsSyncV call N; `--pad
  FRAME[+N]:BUTTONS` holds port-0 buttons for scripted runs. Not yet compared with PCSX2 pixel by pixel (that is check 1).
- First frames: the memory-card warning (frame 160 on) renders in verified mode. With `--pad 180:LEFT --pad 200:CIRCLE`
  ("Yes") and PORT_ATTEMPTS=explore, the logo sequence (LOGO01-04.DAT, frames 396-1176) renders: GameSync SDK, ACCESS
  NetFront, SNK Playmore. Exploration then stops at frame 1182 on a code pointer from result_runScript into 0x17AEC0.
- Frame-1182 stop fixed (2026-12-20) as a class: the C units define 120 functions at addresses build/labels.json does not list
  as starts (second entry points: script command handlers, op-table entries, the `return 0` default handler 0x157970 that fills
  2035 table words). scripts/cstarts.py lists them; portcensus.py counts them as function starts and portgen.py names them, so
  every data word pointing at one is relocated (2854 relocations, was 1161). Then the census's new `decl-order` kind (gated)
  found 23 declarations with the definition's int/float counts in another order (same EE registers, wrong i686 stack slots; the
  first one, gfx_drawString's gfx_queueStringQuad, read 17.0f as a pointer at frame 1186): fixed at the caller where that stays
  byte-identical, at the definition for gfx_addSpriteEntry and gfx_queueStringQuad, and per compiler (#ifdef __MWERKS__,
  which the census skips) in the fun_00173c20 attempt to keep its 93.3%. CRI additions: ADXT_GetStat, ADXT_GetOutVol,
  ADXT_StartAfs, ADXT_SetLpFlg, ADXT_Finish; libdma sceDmaSync.
- Now (explore mode, PORT_STUBS=log, `--pad 180:LEFT --pad 200:CIRCLE`): 3000 frames without a trap; the title screen's
  PRESS START BUTTON renders at frame 2000, without the title artwork: result_objTask's callees 0x1789E0, 0x178CF0, 0x17A260
  have no C yet (stubs returning 0). They were labelled library (a borderline classifier call, pinned) but are game code: their
  only caller is result_objTask, they call only game functions (result_getResData, gfx_queueSprite, gfx_queuePolygon,
  math_rotatePointAroundPivot, gfx_queueCircle) and the soft-double helpers, and use no strings. Relabelled game in
  config/label_overrides.tsv (2026-12-20); they enter the matching queue when QUEUE.md is regenerated on master. No host
  versions until that is decided.
- 2026-12-21 (window and title artwork):
  - Window and pad path done (`--window`, above). Tested with scripted SDL key events (`--key 180:Left --key 200:S`): the
    memory-card prompt is answered through the window's event queue and the title is reached; a real keyboard/gamepad session
    is the user's to try.
  - 0x17A260 (title circle) verified by mipsdiff on port-state bases: 1001 runs, 0 differences, its one other direction
    justified unreachable (the sign test of a u16 to float conversion). 0x178CF0 (title polygons, 95.9%): 0 differences but
    119/188 directions (its colour conversions' >= 2^31 and sign paths need large ratios): a `skip` stand-in for now.
    2026-12-22: verified (base-title.bin + port-title1712, 119/119; the other 69 justified unreachable by a reaching-definition
    check: 38 u32->float sign fix-ups of colour bytes, 30 float->u32 fix-ups bounded by 255 * 65537, the divide trap); the
    stand-in row is gone and it runs as a verified attempt.
    2026-12-23: matched by the batch (9ca0af3de), as were 0x307630 and 0x31D8F0: their attempt rows are gone from
    config/port_verified.tsv and the port compiles the matched C.
  - strncpy (0x12A598, called by task_create for task names; was a stub copying nothing) is a host function
    (port/sdk/pure/libc.c): 0 differences, 23/28 directions; the uncovered ones are the 16-byte-aligned copy loop (pending).
  - The verified-only run (`--attempts`, no explore) stops on the way to the title at unverified attempts: 0x14E3F0 (sound
    request, 98.3% covered; it was a `skip` stand-in until 2026-12-21, when scripts/standin_check.py found it draws
    rand_gameUnitFloat, so it traps again), then 0x307630 (still-image tiles, frame 203), 0x176DB0/0x1775A0/0x1770D0
    (result_* loaders, 1178-1182), 0x31D8F0/0x312CB0/0x314180/0x313590/0x3145A0 (draw-queue handlers, 1187-1919). Each needs a
    mipsdiff check (port-state bases where no snapshot drives it). Until then the title runs in explore mode only.
  - g_1000a000 (D2_CHCR by symbol spelling, 9 units) reads through the platform layer in the port (port/include/port_prelude.h).
  - 2026-12-24 attract demo (no input after the card prompt; the title times out into a CPU fight). Four classes fixed, each
    with a check so it cannot come back:
    - EE hardware access: 0x32E0F0 polled `*(volatile unsigned int *)0x1000A000` (frame 3768). scripts/hwcensus.py lists every
      game function whose original forms an EE register/VU/GS address and how its C spells it; only EE_HW_R32/W32 and
      g_1000a000 reach the platform layer. 4 raw literals converted (0x32E0F0/0x32E360/0x32E5E0/0x32EA10); now 34 ok, 0 raw,
      0 computed, 5 functions without C (0x316BB0, 0x3177C0, 0x318350, 0x319010, 0x31A090: stubs or asm). test-batch runs `--check` each pass.
    - `L` literals: LONGFIX rewrote the `long` keyword but not `4L`/`0x20000000L`, so `(4L << 32)` was 0 on i686: TEX0.TCC and
      CLD lost in 0x313590/0x314E40/0x315700, transparent card padding drawn opaque green on the card-fan title (GS_TRACE: TCC 0,
      PSMCT32, alpha test off; TEXA not involved). LONGFIX now rewrites integer-literal L suffixes; -Werror=shift-count-overflow.
    - 8-byte parameters: a `long` parameter is one EE register but two i686 stack slots. Census kind decl-width (gated) finds
      such functions reached through `int f();`, a 32-bit prototype or a function-pointer table: 18 findings, all fixed on the
      5 definitions with PORT_REGW(long) (include/port.h: int natively, CodeWarrior unchanged; each uses the low 32 bits):
      snd_resolveSeByActorFlags (table in 0x14E3F0, frame 4058), FUN_0015c870 (13 callers), FUN_001775a0,
      gfx_queueSpriteWithOverlay, net_awaitStatusChangeFrom.
    - K&R definitions were invisible to the census: FUN_00169cd0(o) called as FUN_00169cd0() from 0x188000 (short-call, frame
      4063); 0x188000 passes p now.
    - Renamed entry points: com_checkEndOpDone (0x141980, second function of src/fun_00141910.c) had a data-typed symbol, so its
      table pointer stayed a MIPS address (frame 4121); cstarts/portgen take any C definition at a code address as a function.
    Result: 7200 frames in explore mode without a trap (title, demo fight from ~3900, back to the title); 4 stubs on the way
    (0x31AD50, 0x3250E0, 0x3177C0, 0x31B310: stage/background drawing, the fight has no stage background yet).
  - 2026-12-24 main menu (START at 2500 and 3400): the frame-3404 trap in sceVu0CopyVector (stage_applyColorAnim reading a
    garbage table pointer) was port/include/port_prelude.h's `#define __int128 _BitInt(128) __attribute__((aligned(16)))`:
    in `__int128 *b4;` the attribute aligned the pointer member, so 0x308B70's node struct grew from 0xC0 to 0xE0 and node 0's
    packet pointers landed on entry 1 of g_nodes307c60 (found by bracketing PORT_ARGDUMP dumps, then simulating
    stage_parseObjectTree on KOF_BG01.BIN read in place from the ISO). The alignment is now on typedefs (port_i128/port_u128);
    0x308B70's struct was the only one with __int128 pointer members. The attempts that run on the way were checked from
    at-call bases (PORT_ARGDUMP + scripts/portsnap.py) and verified: 0x152B10 (with base-fight for the stage path),
    0x301600, 0x330970, 0x302F50. The menu now runs to frame 4100 without a trap; its 3D backdrop is black behind 8 stubs
    (0x30C700, libvu0 0x104320/0x104148/0x103740/0x1039E0, 0x309D70, ...).
  - The port's title differs from the PCSX2 title dump (XI logo on a red radial burst): the port shows a diamond pattern after
    the character art, and from frame 2219 the game reads the frame buffer back (local-to-host transfers, not implemented in
    port/gs: nothing is read back), after which the frame breaks up. Next renderer items: local-to-host transfers, then the
    title's own frames against check 1.
  - 2026-12-21: that was not read-back. The unverified attempt for 0x3145A0 (draw-queue handler, 59.1%) built its GIFtag as
    `(n + 2) | 0x2026c0008000L << 32`: NREG 12 and no EOP where the original has NREG 2, EOP, PRIM (lui 0x2026/ori 0xc000/
    dsll32, li 0x8000), and on the i686 host the `L` suffix is a 32-bit long, so the upper word was lost too (the Makefile's
    LONGFIX rewrites the `long` keyword, not literal suffixes: a `(long)` cast is safe). The unfinished PACKED tag swallowed
    the next sceGsExecLoadImage packet (0x312CB0's), and an image qword written as A+D TRXDIR (0x8863...) looked like a
    local-to-host request. Fixed in the attempt (31.9% now: one more saved register shifts the allocation; the queue keeps
    59.1% as its recorded best). port/gs now reports, once with the caller, a GIF send that starts inside an unfinished
    PACKED/REGLIST tag. With it the explore run shows the full title (logo, PRESS START BUTTON, (c) SNK PLAYMORE; frame 2900)
    with no read-back up to frame 3200; the teal background is correct for the idle title (it matches the 5-idle-title PCSX2
    dumps, see 'Idle title' below; the red-orange burst is the screen after START). From frame 3096 the title-demo path reaches two stubs (0x31AD50, 0x3250E0, from the
    0x327240 attempt). Read-back is not needed on the title path so far.
  - 2026-12-22: local-to-host transfers (read-back) in port/gs (`gs_read`: TRXDIR 1 hands the area out in SPSM packing), with
    sceGsSetDefStoreImage (0x1016B0, pure C in port/sdk/pure/libgraph.c, mipsdiff-host 0 differences) and a host
    sceGsExecStoreImage (0x101970, port/sdk/graph.c: the MIPS's byte count per SPSM, its TRXREG height rounding written
    back into the packet, the dropped extra qwords; -1 where the hardware would time out). The only caller is
    stage_initTextureDescriptors (0x309250): stage textures of type 8/4 are uploaded as PSMT8/PSMT4 at block 0x3480 and read
    back as PSMCT32 (the pre-swizzle), so stages need it, not the title. `make -C port gsrbtest` checks the round trip for
    every PSM size and odd areas; not yet seen in a run: the title path never reads back (frames 2219-3000 byte-identical
    with and without it, 0 local-to-host transfers) and the attract sequence loads no stage. Next: a stage run through a
    scripted --pad route into Practice.
  - 2026-12-24 read-back on a stage: the main menu's backdrop is a stage file (\DATA\MENU\KOF_BG01.BIN), and since the
    __int128 fix its load reaches stage_initTextureDescriptors: two read-backs at frame 3402 (SBP 0x3480 SBW 4 PSMCT32,
    256x64 = 65536 bytes and 256x32 = 32768 bytes, i.e. one type-8 and one type-4 texture). host sceGsExecStoreImage now logs
    each read-back and checks its round trip on the real data (`read-back:` lines: the area re-uploaded from dst in the same
    format with the GS state saved and restored; local memory must not change): both identical. Route: `--pad 180:LEFT
    --pad 200:CIRCLE --pad 2500:START --pad 3400:START` (main menu at 3404). What this does not show: that the PSMT8/PSMT4 ->
    PSMCT32 layouts match the hardware (our GS is consistent with itself by construction); that needs check 1 on a PCSX2 GS
    dump of the menu or a stage (the backdrop is black here behind 8 stubs: 0x30C060/0x30C2A0/0x30C700, libvu0
    0x104320/0x104148/0x103740/0x1039E0, 0x309D70).
    Practice route (to reach a fight stage): add `--pad 3500+3:DOWN` x5 (every 20 frames to 3580), `3620+3:CIRCLE`, then
    CIRCLE every 40 frames from 3900: character select (3640, PS.GRC), order select (4179, ORDER.GRC, small portraits at
    ~4440), then from 4580 a white screen that ignores every input (START, CROSS, RIGHT runs draw identical pixel counts). No
    stage loads by 6000. The unverified attempt that starts there, 0x139D50 (director control task), is mipsdiff-checked from
    at-call bases (argdump FUN_00139d50-1/2 + base-fight): 3000 runs, 0 differences, 49/50 directions, so most likely not
    the cause; the select screens draw through stubs 0x3250E0, 0x31AD50 (115662 calls, returns 0), 0x319010, 0x3177C0 (on the
    2026-12-24 nightly's todo tier), and a stubbed result the scene waits on is the next suspect. Retry the route once those
    have verified attempts.
    2026-12-24 night (master merged in, 12 of the 19 draw-queue/0x3250E0 rows matched, the rest run as explore attempts): the
    'white screen' is gone: from 4580 the order select draws ('Select 1st Character'), and it was waiting for input, not hung.
    Order select takes one button per character (light punch / light kick / strong punch: SQUARE, CROSS, TRIANGLE...), so
    CIRCLE or SQUARE pressed over and over leaves it waiting (frames 4900-8000 pixel-identical, GS memory unchanged, game memory
    still changing). With every button cycled every 40 frames from 4700 (build/scratch/practice3.pads, kept in this entry's
    commit as config/port_routes/practice.pads; attract.pads is the attract-demo route; use as build/port/kofxi ... $(cat config/port_routes/practice.pads)) the fight loads: LOAD.GRC and BG\BG00.BCC (Cambodia) at 5172, PACK\FIGHTA.BCC,
    the practice menu over the stage at 5600, the fight on the stage background at 8000. The attract demo draws its stage
    (BG01.BCC at 3581, the fight from 4048) and runs to the ranking screen and back to OPENING.GRC by 7200. Neither stage
    reads GS memory back (only the menu backdrop, 2 areas at 3402).

### Temporary port arrangements
Each goes when its function matches (or its definition is settled); `scripts/passthrough_census.py` lists them (kind dual-decl; 0x324E30 as a known type-used finding).
| where | what | why |
|---|---|---|
| nonmatching/fun_00173c20.c | PORT_DUAL_DECL: gfx_nextLayerDepth declared (int, float, int) for CodeWarrior, (float, int, int) for the port, through a LAYER() call macro | the attempt scores 93.3% with its own order, 93.0% with the definition's; the same EE registers, but the port's i686 stack needs the definition's order (census decl-order) |
| src/fun_001789e0.c (0x1789E0, matched by the 2026-12-20 batch) | PORT_DUAL_DECL: gfx_queueSprite declared with the depth float last for CodeWarrior, called in the definition's order (depth first) for the port, through a SPRITE() call macro | the definition's order does not match (argument moves in another order); same EE registers (f12 either way), but the i686 port passes arguments in order (census decl-order) |
| src/fun_0019adf0.c (0x19ADF0/0x19AED0, matched 2026-12-27) | PORT_DUAL_DECL: gfx_queueMesTextDraw declared with the depth float last for CodeWarrior, called in the definition's order (depth first) for the port, through a MESTEXT() call macro | the definition's order does not match (the arguments load in another order; temporaries are propagated away); same EE registers (f12 either way), but the i686 port passes arguments in order (census decl-order) |
| config/port_standins.tsv | (empty since 2026-12-22: FUN_00178cf0 verified; 0x14E3F0's row dropped 2026-12-21: it draws rand_gameUnitFloat) | rows must pass scripts/standin_check.py |
| src/fun_00324e30.c (0x324E30, relabelled game 2026-12-21; matched 2026-12-27) | `int f32_roundAwayFromZero();` declared without a prototype (no symbols.h; census type-used, config/passthrough_known.tsv: real original bug, kept for matching) | the original calls it K&R-style: fptodp promotes the float into a0, the callee (float(float)) reads f12 and the caller reads an int from v0. **Pending port item**: once it matches, or before 0x324E30 runs in the port, find what f12 and v0 really hold at the two calls on the PS2 (mipsdiff on the snapshots; scripts/explain.py if the f12 value is compiler residue, e.g. the mul.s in the fptodp delay slot) and decide PORT_FIX vs faithful, as for the other pass-through cases |

### Check 1 PCSX2 session: captures to take
Check 1 compares the port's GS with PCSX2's software renderer on the same GS input, from PCSX2 GS dumps:
`make -C port gsreplay`, then `python3 -I scripts/check1.py run DUMP build/check1/NAME [--ref SHOT.png] [--frame N]`
(info/compare subcommands too; .gs, .gs.xz and .gs.zst). It loads the dump's starting state (4 MB local memory, general and
privileged registers) into port/gs, writes frame000.png and compares it with the screenshot PCSX2 embeds in the dump (the
display circuits), then replays the dump's transfers and vsyncs and compares frame N (default: the last) with a PCSX2
screenshot of the same frame (the rasterizer). Differences are counted with their box and marked in diffNNN.png. Dumps and
screenshots hold game art: keep them under build/ (gitignored), never commit them. `GS_TRACE=X,Y` logs every pixel write at frame
buffer (X, Y) with its draw state (port/gs, gsreplay and the port alike).
Results (2026-12-21, the user's dumps in build/check1/, PCSX2 v2.8 software renderer, deinterlacing off): the `*.dumpshot.png`
PCSX2 saves with each dump is the displayed frame after the dump's vsyncs (640x448; the embedded screenshot is the 640x480
start), so it serves as the rasterizer reference: memory card and logo identical; fight 14815 of 286720 pixels differ (the
two fighters and a monkey: PCSX2's sprites look filtered where ours show the texture's doubled texels, which our bilinear path
reproduces as stored: open); title 198793 differ (the red radial background and PRESS START are missing; the logo matches).
Correction (2026-12-22, from the user): the third dump is not the idle title but the screen after pressing START (red
radial burst); the idle title is blue/teal on PCSX2 too, and the port's teal title is right (confirmed by the idle-title dumps below). The dump directory is now
build/check1/3-after-start; compare the port's idle title against base-title.bin-time visuals (build/mipsdiff/base-title.bin,
PCSX2 paused at the idle title after the intro cutscene, sha1 194b8379...) before calling anything there a bug.
Idle title (2026-12-22, the user's dumps build/check1/5-idle-title-a and -b, 8 s apart, before START): the port's own run
(`PORT_STUBS=log PORT_ATTEMPTS=explore --attempts --pad 180:LEFT --pad 200:CIRCLE`, frames 2480-3090 every 10) matches them
once the background's colour cycle is in the same phase (the cycle moves ~1.5 per channel per frame; PCSX2's a and b differ
from each other by 23.8 on average): frame 3010 vs b has no pixel off by more than 8 (text included); 2980 vs a and 2800 vs b
the same outside PRESS START, which is in its off blink phase there.
The idle title lasts to frame ~3096 (then attract mode, stub 0x31AD50). So the idle title is right. The replay of those dumps
first garbled PRESS START and (c) SNK PLAYMORE: check1.py read the dump's local memory at state offset 381, 44 bytes early (the
font's CLUT at CBP 0x3F20 is only in the memory PCSX2 wrote before the dump; the dump uploads only to 0x3480). The offset is
425, computed from the state layout (check1.py state_layout(), from PCSX2's GSState::Freeze/GSDump read as a reference: the
vertex fields and the transfer state m_tr come before local memory; the layout's total must equal the header's state_size,
4194813 for all six dumps, and the header's serial/screenshot offsets are checked), and confirmed against the port's own local
memory (GS_VRAM_AT: 2156 equal blocks at 425, 275 at 381). With 425 the replay's
frame 2 is within 7 (a) and 5 (b) of PCSX2's shots everywhere, text included; the later replayed frames move by ~1.5 per channel
per frame, the background's colour cycle (the same rate as in the port's own run), not a rasterizer drift. 3-after-start
improves by 3213 pixels at 425; memcard, logo and fight are unchanged (all their images are uploaded in-stream).
Debug switches: `GS_VRAM_AT=N:PATH` (port, gsreplay) writes the 4 MB local memory at sceGsSyncV call N; gsreplay's
`GSREPLAY_VRAM_OUT=PATH` writes it after the replay.
check1.py's reading of the saved GS state was wrong (16 general registers with PRMODE; the real order, read from the values,
has 15 without PRMODE): it shifted ALPHA/TEST/TEXA and broke the title and fight frames until fixed.
Play-test dumps (2026-12-27; build/check1/6-menu, 7-japan-fight (the Japan stage, a six-fighter team line-up rather than the
two-fighter Practice frame asked for), 8-fade (the NEXT STAGE / Aqueduct loading screen, 12 vsyncs) and 8-fade-wipe (the orange
wipe just before it); the game's own options were Graphic Setting: screen type B, focus normal, character type 6, which matters
when comparing the port's run, not the replay): two rasterizer faults in port/gs draw_triangle, both fixed.
(1) Z in float: weights in float times a 32-bit Z put Z one or two units off at scattered pixels of triangles whose vertices
share one Z, so the menu's GEQUAL-tested layers (TEST 0x5000F) failed there: the rotating background and its ring text were
stippled noise. Now the edge functions are exact 64-bit integers, the weights double, and a flat Z is copied.
(2) The top-left fill rule was mirrored: right and bottom edges kept, left and top dropped. The menu's boxes are quads split at
x = 64 and 288 whose left piece then sampled one texel past its image (transparent: grey seams through MAIN MENU and right of the
VS tags), and a full-screen quad left column 0 and row 0 undrawn (the fade's dark sliver at the left edge, the menu's stripe in
rows 0-2). An offline test on a split square now covers [0, 10) exactly once for both windings. Sprites were already right.
Pixels differing from the dumpshot, before -> after: memcard and logo identical (both), 4-fight 14815 -> 13939, 6-menu 110566
-> 92351, 7-japan-fight 17771 -> 17169, 8-fade 75624 -> 67605, 8-fade-wipe 78117 -> 78047; 3 and 5 unchanged. The rest is
animation phase (the dumpshot is a frame before the dump; the menu's rotation, the wipe's band height), not rendering: the
replayed menu matches PCSX2's frame shape for shape. The 640x480 dumpshots show the display window offset by screen type B
(black bands), which the 640x448 frame compare does not include.
Correction (2026-12-28): the dumpshot is not a frame after the dump: it equals frame000 pixel for pixel on all ten dumps, i.e. the
framebuffer PCSX2 had drawn when it took the dump, so no replayed frame is the same moment and every dumpshot count above includes
animation. The user's playback screenshots (build/check1/N-name.playback.png: PCSX2's GS dump player on the same dump) are the
reference now (`check1.py run DUMP OUT --ref N-name.playback.png --frame K`, K the best frame): 4-fight frame 1: 828 differ, all in
two animated stage props (the parrot flying in, the monkey's pose), 0 elsewhere: the fighters are identical, so the earlier
"filtered vs doubled texels" note was the dumpshot's other moment, not TEX1 filtering (closed). 7-japan-fight frame 4: 5001, of
which 3023 are the bottom letterbox (a black quad sliding 4 rows a frame, 418/422/426 in the dump, 430 in the playback) and the
rest idle-animation poses. 6-menu (78713) and 8-fade (51575) align with no frame: both render into FBP 0x8C and read it back, and
the player's later loops show other phases (props and sweep lines keep moving); a second loop without reloading local memory
does not reproduce them either. Not rendering differences; sprite UVs sampled at the pixel centre or in double make 7 worse or
no different (top-left sampling stays).
PCSX2 settings for the whole session (v2.8): Graphics -> Renderer: Software; Deinterlacing: Off; Media Capture -> Screenshot
size: Internal Resolution (Uncorrected), PNG; any GS dump compression. Hotkeys -> Graphics: "Save Single Frame GS Dump" bound.
- Dumps (one single-frame dump each; they land in PCSX2's snaps folder): (1) the memory-card warning screen, (2) a logo with
  the image fully faded in (e.g. SNK Playmore), (3) the title screen with its artwork and PRESS START BUTTON, (4) a fight
  frame in Practice.
- Reference for each: the `*.dumpshot.png` PCSX2 writes next to the dump (its software-renderer frame); no playback
  screenshot is needed (user, 2026-12-27). Give me the dump paths.
- Dumps for the display faults of the 2026-12-27 play test: (5) the main menu with its backdrop (\DATA\MENU\KOF_BG01.BIN),
  (6) a fight frame on the Temple stage, which is the JAPAN stage (index 1, BG01; not CAMBODIA, which is the Ruins, BG00),
  (7) a frame of the fade at fight load, with the sliver at the left edge.
The GS dumps of check 1 (software renderer, plan M1) and, in the same session, these RAM snapshots for mipsdiff (`mipsdiff.py
snapshot OUT` with PCSX2 paused from its own menu, not the game's pause menu; PINE on). Real play only: no edits to the team
list or other game memory.
- build/mipsdiff/base-proj.bin, for FUN_0014e3f0 (snd_ sound-code resolver): Practice, player 1 team Athena (id 0x12 = 18),
  Ramon (0x17 = 23), Malin (0x18 = 24); player 2 team with Kula (0x1C = 28: branch 0x14FC08, sound idx 1). In the fight, with Athena on point, throw a Psycho Ball (down,
  down-forward, forward + punch) and pause while the ball is on screen. Covers the projectile directions 0x14E9B8/0x14EA38
  (obj->bulletTask +0x5DC set) and the character branches 0x14FC88-0x14FDCC (ids 23, 18, 24 must be in the team list
  g_415d80; the main-menu and fight snapshots have 7, 2, 9, 3, 4, 5).
- Check after taking it: `python3 -I -c "d=open('build/mipsdiff/base-proj.bin','rb').read(); print(list(d[0x315d80:0x315d86]))"`
  (file offset = address - 0x100000) lists 18, 23, 24 among the ids. Then `mipsdiff.py check fun_0014e3f0 --base
  build/mipsdiff/base.bin --base build/mipsdiff/base-fight.bin --base build/mipsdiff/base-proj.bin --record`.

## Real-hardware float test harness (VU0 + EE FPU; planned 2026-12-23, built, run in PCSX2 and on an SCPH-50000 2026-12-28)
Why: the ee.py VU0 model (decision of 2026-12-23: PCSX2's VU interpreter is the reference; rules taken from COP1 docs are tagged
"documented for COP1, assumed for VU"; Sony's VU manual is not used) and the FPU rules of FLOAT-AUDIT.md rest on PCSX2 where
nothing public documents the behaviour. A test ELF run on a real PS2 confirms or corrects each tagged rule. Until the VU0 model
is validated (fnstat captures first, this harness later), the 9 libvu0 host versions stay pending.
- **What it runs.** (1) The 9 libvu0 functions the menu backdrop needs (0x103418, 0x1038A8, 0x103A48, 0x103AC8, 0x103B18, 0x103CC0,
  0x103D90, 0x103E80, 0x103F78) as the game's own bytes, not ps2sdk's libvu0: N input sets each (random and edge vectors),
  recording outputs and VU0 status/MAC/clip flags. (2) VU0 edge cases, one macro instruction each in fixed inline asm: overflow to
  the max value, exponent-255 inputs, denormal inputs and results, VDIV x/0 and 0/0, VSQRT/VRSQRT of a negative, VFTOI0/4/12/15
  saturation and VITOF, VMADD against VMUL+VADD (fused or two roundings), VMAX/VMINI with mixed signs and exponent 255, the ACC of
  VMULA/VMADDA/VOPMULA/VOPMSUB. (3) Last-bit sweeps for ADD/SUB/MUL/MADD (~10^5 operand pairs each, mismatches against
  round-toward-zero stored). (4) The EE FPU cases of FLOAT-AUDIT.md: add/sub/mul/div rounding, x/0 -> +-max, cvt.w.s saturation,
  min/max, madd.s/msub.s, and the soft-double helpers (0x1215E8-0x123140) on rand_unitFloat's inputs.
- **Addresses.** ps2sdk ELFs load at 0x100000, over the libvu0 addresses, and the copied code is not position-independent: all 9
  `jal 0x116EA0` and `j 0x116EF0` (shared helpers, 0x50 and 0x18 bytes), and 0x103D90/0x103E80/0x103F78 also `jal 0x103D18` and
  `j` inside themselves (their `lui 0x3FC9` is a float constant, pi/2, not an address). Plan: a linker script that loads the test
  ELF higher (e.g. 0x1000000, under the 32 MB EE RAM top, stack and heap placed to match) and leaves 0x100000-0x120000 free; at run
  time the harness copies the needed game ranges (0x103418-0x104070, 0x103D18, 0x116EA0-0x116F08, the soft-double helpers) to their
  original addresses, flushes the caches (FlushCache 0 and 2), and calls them there. Fallback if the low range can't be kept free
  (EE kernel/loader use): relocate the copies, patching every j/jal (and any lui/addiu address pair, found by the same scan, which
  must report zero unexplained ones) and checking the patched code against the original by disassembly. The game bytes come from
  the user's own SLPS_256.60 at build time (sha1 checked); nothing from the game is committed.
- **Output and host side.** One binary result file (header with the build hash and case-list hash; a record per case: id, inputs,
  outputs, flags) to USB (mass:/) only. scripts/hwfloat/: `gen.py` (the case list, so the PS2 side does
  no maths of its own), `build.sh` (needs ps2sdk and its gcc: download only after the user approves), `compare.py` (every case
  through ee.py, differences listed by rule tag). The same ELF also runs in PCSX2: hardware vs PCSX2 vs ee.py shows which
  PCSX2-reference rules PCSX2 itself gets wrong. Each tagged rule in this file then becomes "hardware-confirmed (case ids)" or is
  corrected. Run time: under a few minutes (user, 2026-12-23).
- **Target (user, 2026-12-23):** SCPH-50000, homebrew booted from FMCB (Free McBoot). The ELF is started from FMCB's launcher
  (uLaunchELF) off USB; results go to mass:/ only (2026-12-28: no memory-card fallback, slot 1 is the FMCB card). The model is recorded
  in every result file's header, since results may differ between hardware revisions.
- **Built (2026-12-28), scripts/hwfloat/.** Toolchain: the prebuilt ps2dev release (github.com/ps2dev/ps2dev, release
  "latest", ps2dev-ubuntu-latest.tar.gz, 275231997 bytes, sha256 291d0876...: from the GitHub API, user-approved), unpacked to
  tools/ps2dev/ (gitignored) by `build.sh --unpack`, which checks the pinned hash; EE gcc 15.2.0 runs on Fedora.
  - `gen.py`: the case list and one MIPS stub per kind (`stub(in, out)` at 0x01800000; input block at 0x01810000, output at
    0x01820000 prefilled with 0xCD), so the PS2 side does no maths of its own and the PS2, PCSX2 and ee.py run the same bytes.
    102 cases, 118533 records: the 9 libvu0 functions (48 input sets each, every sixth with edge values), VU0 edge cases
    (VADD/VSUB/VMUL/VMAX/VMINI on all pairs of 28 edge values, VMADD/VMSUB and their ACC forms, VMULA, VOPMULA+VOPMSUB,
    VFTOI0/4/12/15, VITOF0/4/12/15, VDIV/VSQRT/VRSQRT; status and MAC after each), the last-bit sweeps (~10^5 pairs each of
    VADD, VSUB, VMUL, VMADD), the FPU cases (add/sub/mul/div/min/max/sqrt/rsqrt/madd/msub on the same pairs plus 400 random,
    cvt.w.s, cvt.s.w; FCR31 after each) and the soft double on rand_unitFloat's path (x -> cvt.s.w -> fptodp -> dpdiv(1e6) ->
    dptofp, 2012 inputs including the five fnstat captures). Reading the ACC goes through ACC + 0 (vmaddx fd, vf0, vf0x) and
    Q through 1.0 * Q (vmulq.w); an ACC is set as init * 1.0 (vmulaw / mula.s): the same on every side, recorded as such.
  - Game code: game.bin, from orig/SLPS_256.60 (sha1 checked) at build time: 0x103418-0x104070, 0x116EA0-0x116F08,
    0x1215E8-0x123140 and three data ranges the address scan found (0x3584A0 sin/cos coefficients; 0x3DB630 the soft double's
    leading-zero table; 0x3DB730 its NaN result record, returned by 0x122730/0x122CC8). The scan (every j/jal and lui of the
    copied code) explains all 38 sites, 0 unexplained; the build stops otherwise.
  - `build.sh [--with-b] [MODEL]`: ELFs from the same cases.bin, loaded at 0x01000000 (ps2sdk linkfile moved; heap 1 MB; layout
    checked). For the console, result to mass:/hwfloat_MODEL.bin only, no memory-card code at all (memory card slot 1 is the
    FMCB card, user 2026-12-28; a USB failure is shown on screen with every return code and the run stops):
    hwfloat.elf, the default since build A wrote the SCPH-50000 result on 2026-12-28 (until then hwfloat-A.elf: no IOP reset, no module loading: the USB drivers the launcher left running, found by binding the fileXio
    RPC server; wLaunchELF does not reset the IOP when starting an ELF unless its "reset IOP on ELF load" setting is on) and, with
    --with-b only, hwfloat-B.elf (IOP reset, then wLaunchELF_ISR's USB setup: its precompiled iomanX, fileXio, bdm, bdmfs_fatfs and
    usbmass_bd, ps2sdk builds from 2023 in its iop/__precompiled/ at commit 74550d86c08b, copied by hand to
    build/hwfloat/wle-irx/ and pinned by sha256 in build.sh, plus ps2sdk's usbd; its load order and its delay(3) busy wait
    before the first access). Both list the IOP's resident modules (smod) and, after a 30 s wait, mass0:..mass3:.
    hwfloat-pcsx2.elf has no file output compiled in. The ELFs hold game bytes and stay in build/.
  - Console USB runs: (1) one write to mass: after the drivers were loaded with no real wait: failed; (2) wait 15 s, own
    ps2sdk 2026 modules: all start 0, mass0:/mass: -12 for 15 s; (3) ps2_drivers' order, 30 s, module lists: IOP reset clean
    (24 ROM modules), ours resident, mass0-3 -12, getstat mass:/ -6, replugging the stick during the wait froze the console.
    wLaunchELF 4.43x_isr (BDM drivers) reads the same stick on the same console: builds A and B separate "the launcher's
    drivers work after the launch" from "its 2023 module builds and setup work after our reset".
  - `pcsx2run.py --close`: runs hwfloat-pcsx2.elf in the flatpak PCSX2 with its current settings (EE interpreter) and reads the
    result over PINE. `compare.py model` runs every case through ee.py (one EE for the run, so flags carry as on the PS2;
    per-record VU_EDGE rules in eepy.bin.rules.json); `compare.py A B` compares two results by group, with the rules of the
    differing records.
- **PCSX2 run (2026-12-28, PCSX2 2.8.2, BIOS 0170JC20030206, EE interpreter), against ee.py:** two runs identical. 112997 of
  118533 records same, 4328 differ, 1208 no ee.py model (VMAX, VMINI, VITOF, VRSQRT). Same: all four sweeps (100052 records:
  round toward zero on normal operands agrees exactly), UnitMatrix, cvt.w.s/cvt.s.w, the soft double (all 2012, the five
  captures included). The differences, by cause:
  - exponent 255 in or out: PCSX2 clamps to +-0x7F7FFFFF (and x/0 to +-0x7F7FFFFF); ee.py keeps exponent 255 (the COP1-assumed
    rules exp255_in/exp255_out/overflow/div_zero): the bulk of every VU and FPU group. The hardware decides.
  - `vu_flags`: after `ctc2 $0, $vi16` PCSX2 reads status 0 where ee.py keeps the non-sticky bits (CopyVector/CopyMatrix,
    48 of 48); ee.py's "ctc2 vi16 writes only the sticky bits" is open. The hardware decides.
  - denormal inputs and zero signs: a few per group (sqrt of -0 is -0 on PCSX2, +0 in ee.py).
  - ee.py's FPU sqrt.s is wrong for small operands (sqrt(2^-126) = 2^-63 exactly: PCSX2 0x20000000, ee.py 0; sqrt(0x0DA24260):
    PCSX2 0x26901D7C, ee.py 0x26900000), which also shows in rsqrt.s; rsqrt.s also differs by 1 ulp on normal inputs (PCSX2
    rounds to nearest there?). To fix in ee.py after the hardware run (84 + 147 records).
  - madd.s/msub.s near Fmax: 6 records where PCSX2's result is 0 or 1 ulp below ee.py's.
  Full table: `compare.py build/hwfloat/results/pcsx2-*.bin build/hwfloat/results/eepy.bin`.
- **Harness v2 (2026-12-28, after the hardware run; groups `v2.*`, added to the v1 cases, which are unchanged):**
  - `v2.vu0.flags.*` (VADD, VSUB, VMUL, VMADD, VMSUB on the edge pairs): status and MAC read right after the op (as v1) and again
    after four vnops, to separate the op's own flags from the pipeline (rule vu_flags).
  - `v2.vu0.q.*` (VDIV 6784, VSQRT 3784, VRSQRT 3784 records: the edge pairs, random pairs and exact quotients/squares +-1 ulp):
    Q read exactly with `cfc2 $8, $vi22` (v1 read 1.0 * Q, and the multiplier is not exact for 1.0 * x), status immediate and
    delayed, MAC delayed, and VADDq.x from VF0.x = 0 as a second exact readout (rules op_vdiv, the VSQRT readout).
  - `v2.fpu.sweep.*`: mul.s 37500 (random, near-exact products from short mantissas +-1 ulp, 1.0 * x and x * 1.0), div.s 30000
    (random, exact quotients +-1 ulp), sqrt.s 10000 (random, exact squares +-1 ulp): material for a multiplier/divider model
    (rules mul_low, op_vdiv).
  - `v2.game.damage`: actor_calcAttackDamage's float sequence in the original's operand order (q = (float)(s0 + s2) / 100,
    f = (float)(100 - t) / 100 or the constant 1.0, fq = f * q, gfq = g * fq, v = (int)((float)s1 * gfq)) for tsum 50..150,
    the constant and 27 combo factors, the health scales of actor_getHealthDamageScale's table (0x364270) and 1.0: 8484 rows.
    Each row checks s1 = 1..399 on the console against the exact floor of s1 * gfq (integer multiply and shift) and keeps the
    mismatches (up to 11 per row, and their count), so the 3.4 million products need 64 bytes per row. compare.py models
    the rows with ee.py's float functions directly (the interpreter would need ~10^8 steps) and checks that model against
    the stub run in ee.py on the first records of every chunk.
  - `v2.game.health`: q = (float)h / 112, t = 100 * q for h = 0..4095 (actor_getHealthDamageScale's thresholds).
  - `v2.game.rolls`: x = rand_unitFloat's float path for n = the round fractions of K = 2, 5, 9, 11, 16, 20, 30, 48, 255, 256
    (+-2) and 1500 random n, then K * x and x * K for each K (3800 records; the game writes both orders, e.g. 9.0f * x).
  - PCSX2 (2026-12-28): the FPU sweeps and all three game groups agree with ee.py in every record (8484 damage rows with no
    console mismatch); the VU groups differ where v1 did (exponent 255, the adder, flags). The self-check is recorded against
    this PCSX2 result until the console has run v2 (`selfcheck.py --record` then takes the hardware result).
- **Hardware run (2026-12-28, SCPH-50000, ROMVER 0190JC20030822, launched from wLaunchELF 4.43x_isr, build A: the launcher's
  USB drivers; result build/hwfloat/results/hw-SCPH-50000-20261228.bin, local).** Same cases.bin hashes as the PCSX2 run.
  Against the ee.py of that morning: 58831 of 118533 records same; against PCSX2: 49302. Field by field
  (`compare.py`, and the fits below) the hardware does this:
  - **Adder (FPU add/sub/adda/suba and the add of madd/msub, VU0 VADD/VSUB and the FMAC accumulate):** the smaller operand
    is aligned to the larger one's exponent keeping **one guard bit**, the bits below it dropped (no sticky bit), the sum
    rounded toward zero. This matches all 100000 VADD/VSUB sweep lanes and all FPU add.s/sub.s records; the exact sum rounded
    toward zero (ee.py and PCSX2) matched 73% of the lanes, the result 1 ulp larger in magnitude in the rest (opposite signs,
    bits lost in alignment). Zero guard bits: 79%; two: 89%. Now `ee.addq`.
  - **Multiplier (FPU mul.s, VU0 VMUL and the products of MADD/MSUB/OPM):** the round-toward-zero result or **one lower**,
    one lower only where the exact product's bits below the result lsb are under 0.0026 ulp (145 of 101292 lanes; 365 lanes
    that small came out exact). Not commutative: x * 1.0 was exact in all 31 edge lanes, 1.0 * x lost a bit for some
    mantissas (0xAAAAAB, 0xCCCCCD, 0xFFFFFF, 0xA24260, 0xC9F2CA; not 0x800000, 0x800001, 0xC00000). PCSX2's source says the
    same (iFPU.cpp, above FPU_MUL: Booth multiplication with Wallace trees, equal to round toward zero or smaller by one; it
    has no exact model either). Truncated partial-product arrays (AND array, radix-4 Booth, cut at bit T, with a bias) fit at
    most 100664 of 100781 lanes: no exact model. ee.py keeps round toward zero and counts the products at risk as `mul_low`
    (open).
  - **Divider and square root (FPU div.s, sqrt.s; VU0 VDIV):** the round-toward-zero result or **one higher** (div.s 250 of
    1184 one higher, sqrt.s 260, VDIV 47 of 784); neither round-to-nearest (969 and 1087 of 1184) nor any rounding of the
    exact value fits. rsqrt.s: one lower or one higher. Model not known (`op_vdiv` open; FPU: FLOAT-AUDIT.md).
    VSQRT: every Q equal to ee.py's or one lower, which is what the harness's Q readout (`vmulq.w $vf3w, $vf0w, $Q`, 1.0 * Q
    through the lossy multiplier) does to a right Q: consistent, not proven (a harness v2 reads Q with VADDq from 0).
  - **Overflow in MADD/MSUB:** a product that overflows gives the saturated product (+-0x7FFFFFFF, its own sign) whatever ACC
    holds; ee.py added it to ACC (e.g. ACC -Fmax + product +overflow: hardware +Fmax, ee.py 0). Corrected.
  - **Exponent 255, overflow, denormal inputs, zero signs:** as ee.py modelled them (COP1-assumed until now): exponent 255 is
    an ordinary exponent in and out (0x7F800000 + 0 = 0x7F800000; PCSX2 clamps), results >= 2^129 saturate to +-0x7FFFFFFF,
    denormal operands read as signed zero, -0 + -0 = -0. The FPU too, where ee.py gave +0 for -0 + -0 (corrected). Denormal
    results flush to signed zero in every VADD/VSUB/VMUL edge record, but one VMSUB underflow (ACC 0x00800000 - 1.5 *
    0x00800001) gave 0x80000002: `denormal_out` stays open.
  - **FPU min.s/max.s:** compare the raw bits as sign-magnitude integers (a denormal beats 0, +0 beats -0); ee.py compared
    values. Corrected. VMAX/VMINI (not in ee.py) pass denormals through the same way.
  - **cvt.w.s, cvt.s.w, VFTOI0/4/12/15, the soft double:** all records as modelled. VFTOI leaves MAC and status as they were.
  - **FCR31:** bits 24 and 0 read as 1 after `ctc1 $0, $31`; ee.py's cfc1 now returns them (its flag bits are still not
    modelled).
  - **Flags:** `ctc2 $0, $vi16` leaves the non-sticky status bits (they follow MAC), as ee.py has it (PCSX2 clears them). VSQRT
    of a negative operand, -0 included, sets I (status bit 4, sticky bit 10); not modelled. Not settled: the stubs read MAC and
    status with non-interlocked `cfc2` right after the op, and some of what they saw is the pipeline (e.g. sticky Z/S after a
    VMADD whose own result is neither); `vu_flags` stays open (harness v2: `cfc2.i` or vnops before the reads).
  With the corrections, ee.py matches the hardware on every record of AddVector, TransMatrix, CopyVector, CopyMatrix,
  UnitMatrix, VADD/VSUB (edge and sweep), VFTOI, cvt and the soft double; every record where it still differs meets an open
  rule (mul_low, op_vdiv, div_zero, denormal_out), so the gate (VU0_VALIDATED = 'hardware', VU0_VALIDATED_RULES) cannot pass
  a run the hardware would decide differently, as far as this run reaches. The remaining value differences are one ulp (or a
  few after cancellation) below or above.
  **VU0 rules after the run** (ee.py VU_EDGE; status `hardware` = confirmed, `hardware-corrected` = the model was changed to
  the hardware's behaviour and then matched it, `open`):

  | rule | status | hardware |
  |---|---|---|
  | exp255_in, exp255_out, overflow, denormal_in, zero_sign | hardware | as modelled (PCSX2 differs: clamps, flushes) |
  | madd_fused | hardware | product rounded first, then the sum (now with the guard-bit adder) |
  | op_vftoi, op_vopm | hardware | values as modelled; FTOI leaves the flags; every OPM difference is a mul_low product |
  | sqrt_negative | hardware | sqrt(abs(x)), and I/IS set, -0 included (I/IS modelled since v2) |
  | addsub_align, rz_ne_rn | hardware-corrected | one guard bit, no sticky, then round toward zero (addq) |
  | overflow (MADD/MSUB product) | hardware-corrected | an overflowing product gives the saturated product |
  | denormal_out | open | flush to signed zero, except one VMSUB record (0x80000002) |
  | op_vdiv | open | round toward zero or one higher (v2, Q read exactly: 2308 of 6784) |
  | div_zero | open | consistent (+-0x7FFFFFFF read back as 0x7FFFFFFE through 1.0 * Q) |
  | mul_low (new) | open | multiplier: round toward zero or one lower; since v2 counted for the FPU too (best fit 99.55%) |
| div_round (v2) | open | FPU div.s/rsqrt.s: round toward zero or one higher, depends on both operands |
| sqrt_round (v2) | open | sqrt.s/rsqrt.s/VSQRT: round toward zero or one higher, fraction above 1/2 only |
| fcr31_flags (v2) | open | cfc1 $31: the FPU cause/sticky flags are not modelled |
  | vu_flags | open | v2: no pipeline in the reads; MADD/MSUB product flags in the sticky bits and VSQRT's I added; open: an O bit on exponent-255 ACC lanes (20 records) |
  | op_vmfir | open | not in the run |

  The port: port/sdk/pure/libvu0.c adds with the host's round-toward-zero `a + b` (exact sum), so it does not follow the
  hardware adder; the libvu0 rows were rechecked against the corrected model (LOG.md 2026-12-28).
- **Hardware run v2 (2026-12-28, same console, launcher and build A; result build/hwfloat/results/hw-SCPH-50000-v2-20261228.bin,
  local; ROMVER 0190JC20030822).** The case hash matches the PCSX2 v2 run. Field by field (scratch fits, numbers below):
  - **Flags.** Every status and MAC read right after an op equals the read four vnops later, in every v2 record, so v1's
    reads were not pipeline artifacts. ee.py had two gaps:
    - VSQRT of a negative-signed operand, -0 included, sets I and IS (1229 of 1229). VDIV and VSQRT update I/D, and FMAC
      ops keep them. The I seen in every v2 flags record came from v1's VSQRT edge records.
    - VMADD/VMSUB OR the product's own Z/S/U/O into the sticky bits; the non-sticky bits follow the result. For example, a
      zero product under a nonzero result sets ZS.
    With both corrected, ee.py agrees with all 980 v2 flags records and with every status of the Q groups. `vu_flags` stays
    open: on 20 v1 ACC-destination records (VMULA/VMADDA/VMSUBA) the hardware sets an O bit for an exponent-255 lane that
    ee.py does not.
  - **Q, read exactly** (`cfc2 vi22`, and VADDq.x from 0 as a second readout):
    - VDIV: the truncated quotient or one higher in magnitude (2308 of 6784);
    - VSQRT: the truncated root or one higher (887 of 3784, only where the fraction is above 1/2);
    - the same behaviour as the FPU divider below.
  - **mul.s (37500):**
    - Inexact products are truncated, except 10 that are one lower.
    - Of the 15761 exact products, 7599 come out one lower. `1.0 * x` (1.0 in fs) is one lower in 7410 of 7547; `x * 1.0` is
      exact in all 7561. So the multiplier recodes ft.
    - Best fit: radix-4 Booth digits of ft; negative partial products in one's complement, with the +1 left out below digit 8;
      the array truncated below column 12. It matches 37331 of 37500 records (99.55%): not exact. Other forms do worse
      (carry-save trees with split truncation, correction constants).
    - Kept as `mul_low` (open). The existing criterion flags every hardware-low product.
  - **div.s (30000):**
    - The truncated quotient or one higher (11160), never for an exact quotient.
    - One higher becomes more likely as the fraction grows: 1% at 1/4, 35% at 1/2, 82% at 3/4. Even for the fixed divisor 100
      it is not a function of the fraction: it depends on both operands, as an SRT divider with an estimated remainder would.
    - Round to nearest matches 84%; reciprocal multiplies (2^N/b, ceil/floor/round, N = 24-59) at most 81%.
    - New open rule `div_round` (div.s, rsqrt.s).
  - **sqrt.s (10000):** the truncated root or one higher (2357 of 9987 inexact), only where the fraction is above 1/2. New open
    rule `sqrt_round` (sqrt.s, rsqrt.s, VSQRT).
  - **FPU gate.** Until this run, FPU arithmetic counted no rule, so a port row could verify through an FPU path the hardware
    decides differently. ee.py now counts:
    - `mul_low` for mul.s, mula.s, madd.s and msub.s;
    - `div_round` and `sqrt_round` for inexact results;
    - `fcr31_flags` for every `cfc1 $31` read: the FPU cause and sticky bits (U, O, D, I), which the hardware sets in the v1 FPU
      edge records, are not modelled.
    Every one of the 40285 records where the hardware and ee.py differ meets an open rule. Self-check step 5 keeps it so.
  - **Gameplay operands:**
    - **Damage (8484 rows, s1 = 1..399).** In all 3.4 million products the console's (int)(s1 * gfq) equals the exact floor of
      s1 * gfq, so the final multiply never moves an integer.
      - gfq itself differs from ee.py's in 6062 rows: q = tsum/100 is one higher in 2772 of them, the factor c/100 in 1212,
        and then the products differ.
      - **The damage differs in 21 rows** (663 (row, s1) pairs). Example: tsum 125, factor (100 - 40)/100, health scale 0.5.
        The hardware gives 60/100 as 0x3F19999A (one higher), then fq = 0.75 and gfq = 0.25 exactly. Truncation gives
        0x3F199999 and gfq just below 0.25, so every s1 that is a multiple of 4 loses one point.
      - So the port's floats (eefloat.c = ee.py) are not PS2-exact for such combos until the divider has a model.
    - **Health scale:** t = 100 * (h / 112) differs from ee.py in 316 of h = 0..4095. The class (thresholds 40 and 15) differs
      in none.
    - **Rolls:** `K * x` (K in fs) is one lower in 13947 of 38000 products; `x * K` never is. (int) of the product differs in
      none of 76000.

## Speed

Measured 2026-12-24, headless (no window, no pacing), demo fight frames 3961-4320 of the attract run:
- Flags: game C `-O2 -g -msse2 -mfpmath=sse` (GAMECC), runtime `-O2 -g` (HOSTFLAGS), gs/gs.c and gsreplay `-O3` (GSOPT).
- gprof of one fight stretch (two `-pg` runs to 3960 and 4320, flat profiles subtracted): the rasterizer in gs/gs.c is ~98%
  (pixel 43%, draw_triangle 27%, px_read 18%, vertex 5%, texel 3%); game logic, GIF unpacking and the platform are each under 2%.
  GS changes are checked on a recording (the game run was not deterministic when this was measured; it is now, see
  'Determinism', and a recording still isolates the GS):
- `PORT_GSREC=DIR[:FROM[:N]]` (default 3960:360) writes DIR/state.bin (the whole GS state at vsync FROM) and DIR/stream.bin (every
  GS input after it); `build/port/gsreplay DIR OUT` replays it deterministically and prints its CPU time (vsyncs/s);
  `GSREPLAY_EVERY=N` writes every N-th frame (0: none), `GSREPLAY_VRAM_OUT=PATH` the final local memory. A speed change must
  leave every frame and the final memory byte-identical.
- `PORT_FPS=N` logs the frame rate every N frames.
- Results (best of 3 replays / game runs): baseline 43.1 vsyncs/s replayed, 42.6-44.7 fps in the game; `static inline`
  px_read/px_write, |area| hoisted, log2f skipped for q = 1: 43.6; `-O3` on gs.c: 49.7 replayed, 47.0-50.9 fps in the game
  (output identical). Not taken: `-march=native -ffp-contract=off` (51.8, ties the binary to the build machine). What is left
  is spread over texel fetch (one switch per texel), px_write (1.8 calls per pixel: Z and colour) and the bounding-box edge
  tests; anything further is a renderer change (spans instead of the bounding box, per-format pixel functions).

## Determinism

Identical inputs (--pad, --key, --frames, the disc image, the binary) give identical runs: arena, scratchpad and GS local memory
equal at every vsync. Checked 2026-12-24 with `PORT_HASHLOG=FILE` (per frame: a 64-bit hash of each MB of the arena, the
scratchpad, and each MB of GS local memory; first differing frame and chunk, then `--dump-at N` from two runs and a diff of the
dumps to find the writer). Two causes, both fixed:
- The RTC: sceCdReadClock returned the host's local time unless PORT_CLOCK was set, and sys_main seeds rand from it, so runs
  started in different seconds differed from frame 0 (rand state at 0x300000-0x3FFFFF; runs started in the same second
  agreed, which hid it). Now pinned by default to 2006-07-27 12:00:00; `PORT_CLOCK=now` takes the host time.
- The host stack: game code stores addresses of its locals in game memory (14 words in the 0x118-byte entries of g_1da4df0
  from frame 3727 of the attract run: 0xFFC03470 in one run, 0xFFA29840 in the other), and the host stack moves with ASLR and
  with the size of the environment and argv. sys_main now runs on its own 8 MB stack mapped at 0x6F000000 (ps2rt.c,
  makecontext/swapcontext).
- Also: Timer 0 (T0_COUNT) was the host's monotonic clock; it is now a function of the frame number and the reads in the
  frame (the game's only read, at the end of sys_main's loop, discards the value).
Not covered: --window input (the keyboard and gamepad) and its pacing, which are real time by nature.
Stack addresses in comparisons: the EE stack is the top 512 KB of RAM (0x1F80000-0x2000000, crt0's SetupThread with stack -1
and size 0x80000), the port's game stack 0x6F000000-0x6F800000; frames differ in size, so a stored stack address never
equals its PS2 counterpart. scripts/bootcmp.py classifies a differing word as `stack` when the port word is in the port stack
and the PS2 word in the EE stack (both sides: a value test on one side alone is useless, since the range holds thousands of
data words per dump, ASCII text with 'o' = 0x6F among them). For mipsdiff bases, `PORT_STACK_AT=0x5F000000` moves the game
stack: a second dump of the same run with it (same arguments and frame) differs from the first in exactly the stack-address
words, by 0x10000000 (runs are deterministic), and `scripts/portsnap.py PORT.bin OUT.bin --stack2 PORT2.bin` translates
those to the EE stack address at the same distance from the top (dangling addresses of finished frames, as on the PS2);
without --stack2 it only counts the candidates. Checked at frame 3728 of the attract run: 14 stack addresses (the
g_1da4df0 entries, 0x6F7FFEF0 -> 0x1FFFEF0), 4189 data words in the range left alone; bootcmp on a synthetic PS2 image puts
the 14 in `stack` and still flags a changed game word. Dumps from before the fixed stack (fb07c0053) hold 0xF... host
stack addresses instead and need a new dump.
Check: `scripts/portdet.sh [FRAMES]` (default 600, ~35 s; run by scripts/test-batch.sh on every pass): builds the port if out of
date, runs it twice one after the other (the second with a 5000-byte larger environment and a longer argv) and compares the
hash logs; exit 1 names the first differing frame and memory. Negative control: `PORTDET_RUN2_ENV=PORT_CLOCK=now
scripts/portdet.sh 60` fails at frame 0. Confirmed 2026-12-24 on two sequential 7200-frame attract runs and two Practice-route
runs to 4700 (see docs/LOG.md).


## Exact floats

Decisions (2026-12-28):
- First: PS2-exact float semantics for gameplay state, native for pure rendering.
- Then, after the measurement below: **PS2-exact for all game C**. That is the simplest, leaves no classification to get wrong,
  and costs nothing measurable.
- config/port_native_units.txt is a human-only allowlist of units built native, empty so far. batch.sh and commitguard revert
  agent edits to it.
- Native-vs-exact is a measurement tool, not a build mode that ships. The shared C is not changed.

Mechanism (port/Makefile, FLOATS):
- Every game unit is compiled `-msoft-float` instead of `-msse2 -mfpmath=sse`, so gcc turns each float operation into a libgcc
  call (`__addsf3`, `__mulsf3`, `__ltsf2`, `__fixsfsi`, `__floatsisf`, ...).
- The calling convention is then the same in every game unit: under -msoft-float a float is returned in eax, not in st(0).
  Mixing hard- and soft-float units would break every float-returning call between them. No port runtime function returns
  a float to game C, and `sqrtf` is renamed too.
- After compiling, `objcopy --redefine-syms` renames the calls per object:
  - by default to port/ps2rt/eefloat.c's `__ee_` functions;
  - for a unit in config/port_native_units.txt, to its `__nat_` wrappers (native SSE arithmetic under the port's MXCSR).
- Doubles and their conversions stay native everywhere. `sqrtf` becomes `__ee_sqrtf` (CodeWarrior inlines sqrtf as sqrt.s) or
  `__nat_sqrtf`.
- `make -C port native-floats` (measurement only) builds build/port-native/kofxi with the old hard-float SSE game code.
- eefloat.c is integer code with ee.py's semantics, operation by operation:
  - the guard-bit adder;
  - truncated mul/div/sqrt;
  - denormals as zero and exponent 255 ordinary;
  - saturation, and x/0 = +-Fmax;
  - cvt.w.s saturation;
  - compares with -0 == +0.
- scripts/eefloat_test.py compares eefloat.c with ee.py on random, edge and cancellation operands. It is part of the hwfloat
  self-check, so an ee.py change that eefloat.c does not follow fails it.
- Limits:
  - The hardware multiplier is sometimes one lower, and div/sqrt one higher (rules mul_low, div_round, sqrt_round). There is no
    exact model yet. The gameplay divisions by constants and the products that use them come from the float table instead
    (below); everything else stays on the model, counted where it is at risk.
  - CodeWarrior's fused mula.s/madd.s become two calls. The result is the same except for an overflowing product (madd_fused).
  - CodeWarrior's own unsigned conversions are modelled from C semantics (`__ee_fixunssfsi`, `__ee_floatunsisf`).
- Measurement switches:
  - `PORT_EEFLOAT_LOG=FILE`: every `__ee_` operation also computes the native result. At exit it writes one line per call site
    where they differed (return address, operation, count, first and last frame; addr2line names the function).
  - `PORT_HASHLOG_MASK=1`: the per-frame hash log ignores host code and stack addresses, so two binaries compare.

Measurement (2026-12-28: every unit exact against the hard-float native build, the two native-fight routes):

| route | frames | GS local memory | arena (host addresses masked) | ops differing (all add/sub) |
|---|---|---|---|---|
| attract (CPU fight from ~3727) | 4410 | equal in every frame | differs from frame 2297 in one MB (0x1D00000) | 19 call sites |
| practice (+ hits) | 6790 | equal in every frame | from frame 2297 (0x1D00000), 3646 (0x900000) | 21 call sites |

- The differing words are float fields of 1-4 ulp:
  - g_1da4df0's 0x118-byte task entries of effect and stage objects;
  - heap words near 0x935400 at frames 3646-3647, gone by 4500;
  - plus leftover stack words in the same entries, shifted because the soft-float build's stack frames differ (not a float result).
- Every differing op is in drawing or effect code:
  - screen and vertex coordinates: FUN_003145a0, FUN_00313590, FUN_00319010, FUN_00315700, FUN_00302f50;
  - the gauge vertices: FUN_0018fcc0, FUN_0018feb0, FUN_0018f8d0, FUN_001900c0;
  - the y coordinate of FUN_0032f6e0 (gfx_alphaByStageX's caller);
  - the draw-depth floats of obj_createScriptTask, stage_createObjectTasks and stage_createPanelTasks;
  - math_rotatePointAroundPivot for effects.
- No mul, div, conversion or compare differed. No gameplay function (damage, rolls, movement, AI) had a differing op.
- So within these 4410 + 6790 frames, native floats never diverged gameplay state, and the rendered output is identical.
- What this does not cover:
  - The hardware's own mul/div deviations, which no model has yet. The gameplay operands of harness v2 settle those.
  - Inputs the two routes do not reach.
- Run time: 141.9 s (exact) against 141.5 s (native) for the attract route; the rasterizer dominates.

## Float table

Decision (2026-12-28): census every FPU div/sqrt and VU VDIV/VSQRT reachable from gameplay code; measure on the console every
operand combination the census shows is finite; the exact-float port uses the measurement where the operands are in it and
the model elsewhere, counting the at-risk operations it could not look up.

**Census** (`scripts/fdivcensus.py --all --tsv config/fdiv_census.tsv`): 194 divider/sqrt sites in 0x100000-0x3D4700, each with
its function, class and operands traced back inside the function (docs/FLOAT-AUDIT.md section 7).
- Gameplay: 4 finite (the damage chain's /100 and /112, with dividends bounded from the source), 11 exact (divisors 2, 4, 65536),
  16 model (bullet homing: float / float and sqrt of a float).
- The other finite sites with integer dividends: FUN_001900c0's health / 112 (the gauge), FUN_00153930's / 896 (camera) and
  FUN_0014aa00's 999 / 255.
- The VU0 VDIV/VSQRT sites (libvu0, FUN_00309ca0/309d70) take float operands: model.

**Why the table holds products too.** The hardware's low products (mul_low) and high quotients (div_round) mostly cancel in the
damage chain. With the hardware's quotients but the model's multiplier, damage differs from the hardware in 1080 of the v2 run's
8484 rows (8170 values), against 21 rows with the model alone. So a division-only table would make damage worse, and the
products the quotients feed are measured as well.

**Groups** (scripts/mipsdiff/eetable.py, the one definition; operand order as the original's instructions, fs then ft):

| group | operation | operands | entries |
|---|---|---|---|
| div | (float)n / d | d in {100, 112, 255, 896}, n in [-65536, 65536) | 524288 |
| hp | 100.0f * q | q = div(h, 112), h a short | 65536 |
| p9 | f * (float)d | f = div(s0, 100), s0 in 0..255, d in [-1024, 1024) | 524288 |
| fq | f * q | f = 1.0 or div(c, 100) (the 127 combo rates), q = div(tsum, 100), tsum in -4..259 | 33792 |
| gfq | g * fq | g in {1.0, 0.75, 0.5}, fq every fq result | 101376 |

- Each entry is a 2-bit code against the model's result: 0 the model's, 1 one higher in magnitude, 2 one lower, 3 an exception
  line with the hardware's bits. config/eefloat_table.txt holds the codes as hex, plus the result file it came from.
- A lookup is by operand bits, so it holds wherever those operands meet in that order, not only at the census sites:
  - a division is in the table when the divisor is one of the four and the dividend is exactly (float)n in range (-0 and
    denormals are not);
  - a product is in it when its operands are a measured quotient (identified by inverting the division and checking the
    table) and the other operand of the group.
- Rolls `(int)(K * x)` stay on the model: they never differed in 76000 hardware products.
- The final `(int)((float)s1 * gfq)` stays on the model too; the table run checks it on the console against the exact floor for
  s1 = 1..1023 and reports mismatches (none in the v2 run).

**Users of the table.**
- ee.py: FPU div.s and mul.s look the operands up first. A hit records the validated rule `hw_table`, not div_round/mul_low.
- port/ps2rt/eefloat.c: the same lookups on a C copy generated by `scripts/eefloat_table_c.py` (port/Makefile:
  $(B)/eefloat_table.inc). The divisions are inverted by candidate and checked, the fq results by a sorted index.
- Without config/eefloat_table.txt (no hardware table run yet) both use the model alone. `EEFLOAT_TABLE=path|none` overrides the
  table (tests). vu0_test.py and the hwfloat self-check pin `none`: their recorded expectations are the model's.
- `PORT_EEFLOAT_MISS=FILE`: at exit, the at-risk operations the table did not hold, per call site. At risk means an inexact
  division, every inexact sqrt, and a product under the mul_low criterion, the same tests as ee.py's `_divchk`, `_sqrtchk` and
  `_mulchk`. Each line has the return address, operation, count, first and last frame; a first line has the totals and the
  table hits. `make native-fight` reports each route's totals and its busiest sites by function name.
- scripts/eefloat_test.py builds eefloat.c with a synthetic table of random codes. It checks the C lookups against eetable.py
  (every group, neighbours one ulp away, -0), ee.py's instructions against both, and the C's miss count against ee.py's rules.

**The table run** (harness suite `table`; same harness, USB-only output):
- `scripts/hwfloat/build.sh --suite table` builds build/hwfloat/table/{hwfloat.elf, hwfloat-pcsx2.elf}: 402 cases from 4 stubs
  (tdiv, thp, tp9, tchain), the loops generated on the console.
- The result, mass:/hwfloat_table_MODEL.bin (3.0 MB), stores the low 16 bits of every result. The rest is fixed by the model,
  which is within a few ulp.
- `scripts/hwfloat/table.py model [N]` runs the stubs in ee.py against eetable.py's model. `table.py make RESULT` writes
  config/eefloat_table.txt. It only takes a hardware result named hw-table-*.bin; an emulator result is accepted only with
  `--out` to a test path. It checks each value within 2^15 of the model, the chain's own q and f against the div group (the
  same division, measured twice), and every gfq operation measured twice.
- PCSX2 (2026-12-28, plumbing only): all 402 cases ran; every entry is the model's (PCSX2 truncates); q and f agree in all
  33792 chain records; 0 final-floor mismatches.
- **Console run (SCPH-50000, 2026-12-28):** config/eefloat_table.txt.
  - div: 161451 of 524288 quotients one higher than truncation;
  - hp: 3658 of 65536 products one lower; p9: 7680 of 524288; fq: 2594 of 33792; gfq: 76570 of 101376;
  - no exception (every value within one ulp of the model);
  - the chain's q and f equal the div group's in all 33792 records; 50199 gfq operations measured twice agree;
  - 0 final-floor mismatches in 101376 rows.
- **Independent check:** with the table, ee.py reproduces the v2 run's damage in all 8484 rows (the model alone: 21 differ)
  and the health class in all 4096. compare.py's damage model looks up the table the same way; the self-check pins
  EEFLOAT_TABLE=none, so its recorded counts stay the model's.

**Operand order in the port.** gcc's soft-float calls do not keep the original's fs, ft: its canonical form puts a constant
second and orders two values by SSA version. `100.0f * q` (fs = 100, as the original) reaches `__mulsf3(q, 100)`. In the fight
routes 1.97 M of 2.50 M table hits (practice) came in reversed. eefloat.c therefore looks a product up in the call's order,
then reversed (counted as "operands reversed"), and counts a product as at risk when either order meets the mul_low criterion
(conservative). ee.py runs the original instructions and keeps the exact order, so native-fight shows any site where a
reversed lookup would be wrong. None so far.

**Miss report** (`scripts/eefloat_misses.py`, run by `make native-fight` per route):
- First line (the headline): the gameplay misses, at sites in the census's gameplay subsystems (actor_, com_, bullet_, obj_, ...).
- Listed apart, not counted: gameplay sites whose original function has no FPU instruction of that kind. rand_unitFloat is
  `(float)(r % 1000000) / 1000000.0`; the original divides in the soft double, and gcc narrows it to a float division, which
  under truncation gives the same result.
- Then rendering/other, with the busiest sites.

Native-fight with the table (2026-12-28), both routes pass:

| route | gameplay misses | table hits | rendering/other misses |
|---|---|---|---|
| practice | 4 (obj_scriptOpJumpRandom) | 2495321 | 764780 at 68 sites |
| attract | 249 at 8 sites | 758873 | 122432 at 54 sites |

- Before the table: 7 and 100 gameplay misses (health scale, rolls).
- What is left is random rolls: `(int)(rand_unitFloat() * (float)n)` with a variable n (choice counts, frame ranges: 4, 256, 240,
  ...) in com_pickClassScript, com_inputCharCommand, com_rollDecision, com_startRandomOp, com_pickWeightedChoice and
  obj_scriptOpJump*, plus one in bullet_cmdCreateEffect.
- The v2 run's rolls (fixed K, inputs where K * x crosses an integer) never changed an integer in 76000 products. No
  measurement covers the variable n of these sites yet.

**rand_unitFloat** (`scripts/randfloat_check.py`, 2026-12-28): `(float)(rand() % 1000000) / 1000000.0`. The original computes it
in the soft double (cvt.s.w, __extendsfdf2, __divdf3 by 1e6, __truncdfsf2). gcc narrows the port's expression to
`__ee_divsf3(__ee_floatsisf(r), 1e6f)`. rand() is `(state >> 32) & 0x7FFFFFFF`, so r takes the values 0..999999. The check runs
the original's three helpers in ee.py (their MIPS code) and the port's two calls for all 1000000 values: **all equal** (both
truncate at every step). So the port keeps the float division.

**The original's operand order per site** (eefloat_misses.py `operand_order`):
- Every product instruction of the original function has fs and ft traced: a constant, an integer converted by cvt.s.w
  (CodeWarrior's unsigned conversion included: x >> 1 | x & 1, cvt, add.s r, r, r), or a float.
- An instruction decides the order when exactly one mapping of the logged operands fits it.
- eefloat.c logs per site how many products were at risk in the call's order and how many reversed. The report counts the
  ones of the decided order, or either when undecided.
- Result: 7 of the 8 roll sites decided, all `n (fs) * rand (ft)` or `rand (fs) * n (ft)` as the source reads.
  bullet_cmdCreateEffect (65436.0 * 2.0, both operands integral) stays undecided and counted.

**Roll check** (harness suite `roll`: `build.sh --suite roll`, `pcsx2run.py --suite roll`, `scripts/hwfloat/rollcheck.py`):
- For every n = 1..1024 (eetable.ROLL_N) and m = 1..n-1, the console takes r = r0-1, r0, r0+1 with r0 = ceil(m * 10^6 / n). These
  are the only rand outputs where n * x lands on or just above an integer, so the only place one ulp can move `(int)(n * x)`.
- It computes x through the game's own soft double, multiplies both n * x (fs = n) and x * n (fs = x), and compares cvt.w.s of
  each with the exact floor (integer arithmetic): 1571328 products per order.
- Per n it stores the products tested, the mismatches per order and the first mismatching r (16 KB).
- `rollcheck.py model` runs the stub in ee.py. Equal for n = 1..64, and an injected one-ulp-low product is caught.
  PCSX2 (plumbing): 0 mismatches.
- The suite also measures single products in both orders (gen.py ROLL_PAIRS, case r.pair). First:
  bullet_cmdCreateEffect's 65436.0 * 2.0. Its original is `mul.s $f0, $f1, $f0` with fs = (float)(unsigned)a0[3] and
  ft = the float at a1+0x90. That decides which source operand is ft, but not which of the two integral values it held at
  runtime. A site with a single at-risk product whose operands are a measured pair, equal to the model in both orders,
  counts as measured.
- `rollcheck.py RESULT --record` writes config/eefloat_rolls.txt from a hardware result (hw-roll-*.bin) only.
- A miss site counts as covered by it when three things hold:
  - every at-risk product there had a roll's operands (eefloat.c `roll_shaped`: an integer 1..1024 and a rand_unitFloat
    output);
  - the original's product goes straight to cvt.w.s (`int_only`, CodeWarrior's unsigned conversion included);
  - the recorded run has no mismatch in that order.
- Covered products are listed apart, not counted.
- **First console run (SCPH-50000, 2026-12-28, n = 1..1024): rolls do differ.**
  - fs = x: 128 mismatches, all x = 0.5 exactly (r = 500000) with n = 2 mod 4 and n >= 514. For example 0.5 * 514 comes out
    256.99998 instead of 257, the known low result of exact products with a power-of-two fs.
  - fs = n: 13 mismatches at 9 n (541, 559, 611, 629 x2, 637, 683 x2, 819, 899 x3, 913).
  - bullet_cmdCreateEffect's pair: both orders equal the model.
  - That run kept only the last mismatching r per n, so its record is not used.
- **Every product of a rand result in the original takes fs = the multiplier.** A scan traced 77 products to
  rand_unitFloat, rand_gameUnitFloat and rand_nextTableFloat; the multipliers are integer constants, script values or
  counts, including 1536 and -10 in stage weather particles.
- So the suite now runs n = 1..2048 and records every mismatch with the console's product bits: n, r, order, bits, up to
  ROLL_EXC = 256 per case. Overflow and per-n count agreement are checked.
- Applying the list:
  - `rollcheck.py --record` writes the list (`exc` lines, `exclist N`).
  - ee.py's mul.s returns the console's bits for a listed (order, n, r) (rule `hw_roll`, hardware).
  - eefloat.c does the same from a generated sorted list of the fs = n entries, without an order: gcc may swap the operands,
    and the scan says fs = n everywhere. native-fight against ee.py, which keeps the real order, shows a site where that
    would be wrong.
- A roll site converted straight to int then counts as covered, the mismatching products included.
- PCSX2 plumbing run: 6288384 products per order, 0 mismatches, 165 KB.
- **Second console run (SCPH-50000, 2026-12-28, n = 1..2048), recorded in config/eefloat_rolls.txt:**
  - 718 exceptions (fs = n 70 at 49 n, fs = x 648, all at r = 250000/500000/750000).
  - For n <= 1024 it matches the first run exactly (per-n counts and last r).
  - bullet_cmdCreateEffect's pair: both orders as the model.
  - native-fight with the record: gameplay misses 0 on both routes. No listed exception came up on either route
    (roll exceptions 0); the roll sites count as covered.
- **Constructed roll (scripts/rolltest.py, native-fight's third step).** Neither route rolls a listed exception, so one is
  forced at a real roll site. At frame 200 the probe build (port/tools/probe.c, PORT_ROLLTEST=FRAME,N,R,IDX) writes a
  bullet_cmdSetVarRandom command (N from the record) and sets rand's state for R; the LCG is inverted, next = R << 32. It then
  calls the function through its probe trampoline. The capture must be `same` in nativediff (the original in ee.py with
  rule hw_roll), and the stored value must be the console's. The entry is picked by property: the first fs = n exception
  whose integer differs from the model's, now n 541, r 909427, 491 against the model's 492. Control: with EEFLOAT_ROLLS=none,
  ee.py stores 492 and nativediff reports the byte.

Console steps for the roll check:
1. copy build/hwfloat/roll/hwfloat.elf to the USB stick and run it from wLaunchELF;
2. bring back mass:/hwfloat_roll_SCPH-50000.bin (165 KB) as build/hwfloat/results/hw-roll-SCPH-50000-<date>.bin;
3. `rollcheck.py` it with --record;
4. then `make native-fight`.
