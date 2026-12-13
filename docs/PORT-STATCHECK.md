# Function-level statcheck (scripts/fnstat/, prototype 2026-12-10)

First step of the port plan in PRIOR-ART.md: one matched function runs natively (i386 SSE, the EE RAM mapped at its PS2 addresses)
on PCSX2's RAM at the moment the game calls it, and the RAM it leaves is compared with what PCSX2 leaves after the same call.
Target of the prototype: `actor_stepMoveVector` (0x161040, a fighter's per-frame position and velocity step: 16.16 fixed point,
friction through `math_mulFixed16`, float only in swing mode through `math_fabsf`).

## Status

- **Works**:
  - the native build (3 units, 0 stubs);
  - the EE hook (assembled, relocated prologue checked in the disassembly);
  - the PINE client;
  - the whole flow against a fake PINE server (`fnstat.py selftest`: PASS). The planted one-byte difference is found and labelled `Actor.velY`, and the native result matches a hand calculation.
- **First real run** (2026-12-10, capture 20261210-225334): the pipeline worked end to end (flatpak enter, hook, PINE reads, native
  run), but the call was for an Actor at rest, so nothing was tested. PCSX2's other writes in that window were all background:
  one-off counters around 0x36E71A/0x37A97A/0x37D089 and a 32 KB block at 0x924680-0x92C67F (probably a sound or stream buffer
  filled by IOP DMA). They change *between* the before and after reads, not during one, so the two-read noise mask cannot catch
  them; hence the scoped compare and the call filters (`--survey`, `--moving`, `--when`). The selftest covers all of it (6 checks).

## How it fits together

| Piece | File | Notes |
|---|---|---|
| Native runtime | `rt/rt.c` | Freestanding i386, no libc (glibc-devel.i686 is not installed; raw `int $0x80`). `mmap` MAP_FIXED of 0x00100000-0x01FFFFFF and the scratchpad 0x70000000. Loads the image and the argument registers, sets MXCSR (`rz` = round toward zero like the EE FPU, `rn` = a PC's default; FTZ/DAZ on), calls, writes the image back. Host code at 0x40000000. |
| gcc for the decomp C | `rt/prelude.h`, `fnstat.py build` | `-m32 -msse2 -mfpmath=sse -malign-double -fwrapv -frounding-math -ffp-contract=off -fno-strict-aliasing -fno-builtin`. `__int128` becomes a 16-byte aligned struct (declarations only), and `mode(TI)` typedefs are rewritten in copies of the units and `src/*.h` (a quoted include always finds `symbols.h` next to the .c). `actor.h`'s own size check holds under gcc: Actor is 0x60C. |
| Linking | `fnstat.py build` | Data symbols (`config/symbol_addrs.txt` without `type:func`) are bound with `--defsym` to their PS2 addresses, so globals read and write the PCSX2 image. Callees with matched C in `src/` are compiled in, recursively. Other callees become stubs that stop the run with their name (exit 3; `--stub F` forces one). Data *defined* in a unit lives in the host image and is warned about. |
| Hook | `fnstat.py build` → `hook.json` | 52 MIPS words at 0xFE100 (mailbox 0xFE000, below the ELF; `install` refuses unless it reads zero). The function's first two words become `j hook; nop`. On an armed call (optionally only for a given `a0`) it stores a0-t3, sp, ra and f12-f15, parks (state 1) until PINE says go, calls the function through a trampoline (the two relocated words plus `j func+8`), stores v0 and f0, and parks again (state 3) until released. Unarmed calls pass straight through. |
| PINE client | `pine.py` | Read64 batched to PCSX2's reply cap (31 MB in about 70 requests). |
| Capture | `fnstat.py capture` | Reads RAM before and after the call twice each. Bytes that differ between two reads of the same moment are interrupt noise (vblank handlers run while the EE is parked) and are masked. |
| Compare | `fnstat.py compare DIR` | Runs the harness in `rz` and `rn` modes and compares **the function's data only**: the objects behind its pointer arguments (gcc `sizeof` of the pointee: the Actor, 0x60C), the data symbols it references (their `sizeof`, else the gap to the next symbol up to 0x100) and every byte the native run wrote. Everything else PCSX2 wrote is listed as background and not compared. Also excluded: the two-read noise mask, the mailbox page and 16 KB below `sp`. Differences are labelled with the Actor member or symbol, plus the return value if any. Ends with `RESULT: MATCH` (exit 0), `DIFFERENT` (exit 1, on an `rz` mismatch) or `NOTHING TESTED` (exit 4: the call changed nothing). |

## Running it against PCSX2

The flatpak's sandbox keeps `$XDG_RUNTIME_DIR/pcsx2.sock` inside it, so the PINE-side steps run *inside* the sandbox. Its runtime has
python3 3.13, and `~/re` is shared, so the scripts and build/fnstat are visible.

1. In PCSX2: Settings > Advanced > PINE on (slot 28011). EE rounding stays at the default "chop" (PCSX2.ini `FPU.Roundmode = 3`,
   as now). Start the game and get to a fight.
2. Host: `python3 -I scripts/fnstat/fnstat.py build actor_stepMoveVector`
3. Sandbox: `flatpak enter $(flatpak ps --columns=instance,application | awk '/PCSX2/{print $1}') python3 -I /home/z/re/kofxi-decomp/scripts/fnstat/fnstat.py install actor_stepMoveVector`,
   then `... capture actor_stepMoveVector --survey 200` lists the Actors seen (a0, position, velocity, how often moving): hold
   forward or jump with your fighter and note its a0. Then `... capture actor_stepMoveVector --moving [--a0 0xACTOR]` (or
   `--when EXPR`, e.g. `"s32(a0+0x1c) != 0"` for a jump) takes the first such call; the others run normally, a few ms each.
   The game freezes for the few seconds of reading, then continues. Then `... uninstall actor_stepMoveVector`.
4. Host: `python3 -I scripts/fnstat/fnstat.py compare build/fnstat/actor_stepMoveVector/<stamp>`

Untested so far:
- **`flatpak enter`** as the user: if it is refused, the socket has to be made visible to the host some other way (not yet worked out).
- **Whether PCSX2's recompiler sees code written over PINE**: if the hook never fires, `fnstat.py pnach NAME` writes the same hook as a patch file (`build/fnstat/NAME/fnstat.pnach`) to load instead of `install`.

## Known limits (prototype)

- One call per capture; about 4 × 31 MB of PINE reads.
- Functions that do `__int128` arithmetic, use inline asm, scratchpad DMA or hardware registers are out of scope until the port
  layer exists. Callees without matched C stop the run.
- Arguments: up to 8 integer/pointer and 4 float. A function taking a struct by value or 64-bit arguments needs the prototype
  generator extended.
- Interrupt noise is masked by comparing two reads, so a write by an interrupt handler that lands between the reads but not in
  both pairs could show as a difference. It would show identically in rz and rn and outside the function's object.
- The native run does not reproduce the EE's own float edge cases (FLOAT-AUDIT.md section 3): a difference in a float-heavy
  function is first a question of EE semantics, then of the C.

## Next steps

1. Run it on PCSX2 (above). Then the next targets: a float gameplay function (`actor_calcAttackDamage`, which calls
   `rand_unitFloat`: soft double, rz/rn should differ there as FLOAT-AUDIT.md predicts), and an AI VM op (`com_*`).
2. Several calls per capture (re-arm after release, store a ring of argument sets), and a small-read mode that reads only the pages
   the native run touched (the harness can report them) to cut the 31 MB reads.
3. Replace stubs with the port layer's library calls as it appears; feed the same harness from FBNeo-style recorded inputs later
   (3SX's statcheck in PRIOR-ART.md).

## Batch mode (scripts/fnstat/batch.py, targets.tsv; 2026-12-10)

`targets.tsv` lists 26 functions across movement, collision, damage, gauge/timer, AI and the RNG. Each has a capture count, a filter
where the bare call would not do anything, build options and a note. The choice was: matched, builds without stubs on the usual
path, relocatable entry, called during a fight. `batch.py build` (host) builds them all. `batch.py run` installs, captures and
uninstalls each target in turn while a match is played. A target with no call by `--timeout` (120 s) is NO CALL and the batch moves
on, and Ctrl-C releases the EE and restores the function. The report (`build/fnstat/batch-<stamp>/report.txt`) gives per function:
- the verdicts;
- whether the function has EE float (`float`) or soft double (`sd`) code in its call chain;
- where the rz and rn runs differ, which one PCSX2 agrees with.

### Where to run it

- **The harness cannot run inside the flatpak.** It is an i386 binary, and the sandbox's seccomp filter kills 32-bit `int $0x80`
  syscalls (SIGSYS, exit 159; checked with `flatpak run`).
- **Host route.** `pine.py` now also tries PCSX2's socket from the host through `/proc/<pid>/root/run/user/<uid>/pcsx2.sock` of a
  running `pcsx2-qt`. If that connects, run everything on the host:
  `python3 -I scripts/fnstat/batch.py run`.
- **The host route works**, as long as it uses one connection. On 2026-12-13, a process read titles, the 26 entries and
  the mailbox through `/proc/<pid>/root`.
- **PCSX2 serves one PINE client at a time.** Checked on the running game: while connection A is open, connection B gets no answer
  (5 s timeout), and B is answered at once after A closes. `batch.py` used to open its own connection, then `cmd_install` and
  `cmd_capture` opened another each. A command run on its own has one connection, which is why the single-target run of 12-10
  worked. Now there is one connection per process: `batch.py` passes its connection to install, capture and uninstall
  (`fnstat.session`), and the selftest's fake server serves one client at a time.

### The 2026-12-13 hang (fixed)

`batch.py run` on the host sat on `[1/26] actor_stepMoveVector --moving` for a whole Arcade game. There was no capture, the 120 s
timeout never fired, and PCSX2 ran at about 22 FPS instead of 60.

**The cause, found later the same day:** `cmd_install` waited for an answer on a second PINE connection (see above). The socket
had no timeout then, so it blocked for good. The hook was never installed: after two later failed runs, all 26 entries held the
original code and the mailbox was zero. So the 22 FPS did not come from our hook, and its cause is unknown.

The first diagnosis, below, was wrong about that run, but the bugs it found are real, are reproduced against the fake EE, and stay
fixed:
- **No timeout while calls keep coming.** `take_call` checked the deadline only while it waited for a call. A function that runs
  every frame always had one waiting, so a search whose calls were all rejected ended only at `--max-calls 20000`.
- **A slowdown.** `--moving` was tested in Python: every rejected call parked the EE through about 20 PINE round trips.
- **Biased sampling.** After a rejected call, the rest of that frame's calls ran before the hook was re-armed, so the search
  could keep seeing the same (first) call of each frame.
- **A Ctrl-C bug on the way out.** `cmd_run` closed its log and then flushed it, so every Ctrl-C of a batch ended in a
  `ValueError` traceback (the EE had been released by then).

The fixes:
- **The deadline covers the whole search.** Rejected calls count against it. The `NO CALL` line gives the calls looked at and
  `hook entered N times`; 0 means the hook is not firing.
- **`--moving` and the new `--nonzero OFF,...` (up to 4 word offsets) are tested in the EE hook.** a0 must be a word-aligned
  RAM address, and a call is taken only if a word at a0+OFF is non-zero. Rejected calls run on without parking, so the game keeps
  its speed. `hook.json` has `hook_filter`; an older build falls back to the Python filter with a note.
- **`--when` stays in Python.** After each rejected call it waits a random fraction of a frame before re-arming. Three targets got
  a `--nonzero` prefilter in front of their `--when`.
- **Ctrl-C only sets a flag.** It is acted on between PINE requests (a KeyboardInterrupt inside one could lose its reply and leave
  the next request waiting). The capture prints the calls looked at and the hook entries, and `batch.py` shows those lines and
  restores the function. A second Ctrl-C interrupts at once.
- **PINE replies have a 15 s socket timeout.**
- **The selftest's fake EE runs the hook's assembled words.** A small MIPS interpreter covers the instructions the hook uses,
  with calls arriving continuously. Four new checks:
  - a never-true `--when` ends at its timeout;
  - a never-true `--nonzero` parks no call;
  - batch NO CALL moves on to the next target;
  - Ctrl-C reports the search and restores the function.

  Before the fix, the first of these hung just as the real run did.

### Additions for the batch

- **Three rounding modes.** `mx` is the port rule from FLOAT-AUDIT.md: round toward zero, but round to nearest inside the 25
  software-double functions. Their definitions are renamed and wrapped in the unit copies, and `rt.c` switches MXCSR around them.
  `mx` decides the verdict; `rz` and `rn` show which rounding PCSX2 agrees with.
- **Offline check of the rule** on `rand_unitFloat`, over 200 random RNG states on the ELF's data image, against an exact model of
  the PS2 path (newlib LCG, then a round-to-nearest double divide and narrowing):

  | Mode | Equal to the PS2 |
  |---|---|
  | rz | 109 of 200 |
  | rn | 200 of 200 |
  | mx | 200 of 200 |

  **Wrong, corrected 2026-12-13.** The "exact model" assumed the soft double rounds to nearest. It truncates (FLOAT-AUDIT.md
  section 4), and PCSX2 agreed with rz on all 5 real captures. rz is now the verdict mode; mx stays as the old rule.
- **Port layer** (`rt/ps2lib.c`). The first library function in C is newlib `rand()` (0x128EF8: a 64-bit LCG, state at
  `(*0x35BDE8)+0xA8`), running on the PS2's own state. This unblocks every RNG user.
- **Nonmatching callees.** `build --nonmatching F,...` compiles a callee from its `nonmatching/` attempt. The report and the build
  output name them. Used for `FUN_00183340` (com_*, parked 97.2%), `FUN_001a3240` (damage) and `FUN_00196410` (box pair).
- **Compare scope** also covers a 0x60C window behind an untyped (`char *`, `int`) argument that holds a data address. For actor_ and
  com_ functions, a0 offsets are labelled with Actor members, marked `?`.
- **Install.** The function's two entry words go in as one 64-bit PINE write, so no call can see a half-written entry. A cave left
  by an earlier fnstat hook is reused.
- **gcc.** `-std=gnu99`, because the headers' `int f();` declarations mean "no arguments" in gcc 16's default C23. The call wrapper
  is appended to the target's own unit copy, where its local types are visible.
- **Selftest**: 8 checks, PASS. New: a batch run of two `--moving` captures (MATCH, entry restored, images dropped), and the
  `--no-compare` plus `report` path.

## Batch 20261213-134712 and the harness fixes after it

The first full run: MATCH 44, DIFFERENT 7, NOTHING TESTED 5, other 8. After the fixes below, the 11 captures that still had their
images were compared again: 55 MATCH, 0 DIFFERENT, 5 NOTHING TESTED, 4 NO CALL (`report.orig.txt` keeps the first report).
- **rand_unitFloat, DIFFERENT x5:** the soft double truncates. The verdict is now `rz` (FLOAT-AUDIT.md section 4).
- **Register pass-through.** Matched C can rely on MIPS registers carrying a value between functions: a function declared
  `(void)` uses its caller's a0, or a caller uses the v0 of a function declared `void`. Native code gets garbage there.
  - `fnstat.py build` now scans the original code of everything it compiles in. It flags a function that reads an argument
    register its C does not declare (callees reached first count, recursively; delay slots handled; a linear scan with no
    control flow), and a caller that uses v0 after calling a function its C declares void. These show as `PASS-THROUGH:` lines
    and as `passthrough` in hook.json.
  - **Found:** `side_getOpponentPointTask`, `actor_getOpponentSide` (void with a used result), `side_getPointActor`,
    `actor_getHealthDamageScale` and `versus_getHandicapDamageLevel`. They are in 12 of the 26 targets, including all the com_
    targets.
  - **Fixed in src/ (2026-12-13), all byte-identical:** the five above, their four other callers that relied on the same
    register (`actor_updateAnimFreeze`, `side_getOpponentTeamId`, `side_getH12ByActor`, `side_setH12ByActor`) and the 13
    `actor_clashCheck*` thunks (a bare `j` passing a0/a1 to `FUN_00196750` / `FUN_00196860`; now `int f(unsigned char *,
    unsigned char *)` returning the callee). The census over the 25 targets now finds nothing.
  - **`scripts/fnstat/passthrough.tsv`** is kept for a case that cannot be fixed in src/ without losing the match: it gives
    real parameters and returns in the harness copies only (a port marks such a place PORT_FIX-style). It is empty now. Each
    old text must occur exactly once, or the build stops.
  - **`scripts/passthrough_census.py`** runs the same scan over all of src/ and nonmatching/ (definitions always from both),
    with a third kind: a C call passing fewer arguments than the callee reads, and what the register holds at the call
    (`entry` = the caller's own incoming argument, `set@PC`, `after-call@PC` = garbage left by an earlier callee). Scans
    are linear (no control flow; a forward `b` is followed, a backward one ends the scan; delay slots handled; variadic
    callees skipped; a callee with no C anywhere counts only a0..a3, as library t0..t3 reads are va_list forwarding), so a
    finding is a lead to read. Output: build/passthrough/census.tsv.
  - **Prototype honesty pass (2026-12-13):** about 120 leads, all fixed in the C, byte-identical, except the ones below.
    nonmatching/: four rows matched outright once the missing argument was passed (0x20DB00, 0x20DEE0, 0x34E2B0,
    0x19F060), two improved (0x330970 98.1 -> 99.0, 0x187E30 94.7 -> 96.8; parked phase 7). src/: about 80 functions
    got their real parameters or returns; `task_destroy` is a real prototype (`void task_destroy(void *t)`).
  - **What cannot match honestly** is marked with include/port.h (empty under CodeWarrior): `PORT_RETURN(x)` for an
    empty stub whose caller reads v0 (pad_getCoinEventStub 0, gfx_pollTextureLoadStub 1, file_bytesToSectorsStub on a
    dead path), actor_getCharCmdList's missing case, `PORT_TYPE(int)` + `PORT_ONLY(return)` for actor_dispatchStateCommands
    (void, its checks return int or unsigned short), `PORT_ONLY(0)` for FUN_0033bb40's argument-less call. The harness
    compiles them as the port would, so passthrough.tsv lists them as comments only.
  - **Kinds since the float pass (2026-12-13):** float registers are tracked (f12..f19 arguments counted apart from
    a0..t3, f0 results; `type-used` = f0 after a non-float callee or v0 after a float one: rand_gameUnitFloat and
    math_sinAngle16 were void with the float left in f0). Callees with no C are judged by the unit's own declaration
    (`decl-void-used`, `decl-short-call`; variadic callees, which spill a1..t3 in the prologue, are skipped), `ret-kind`
    flags a v0/f0 write just before a return the C does not declare, and `decl-mismatch` (textual, not gated) compares a
    unit's declaration of a defined function with the definition. Entry reads use CFG liveness (RegFlow.live_args) besides
    the linear scan; a register no direct caller sets is `uninit-local` (informational): an uninitialized local in the
    original (actor_getCharSubScriptTable's p, FUN_0032f6e0's a3) or an impossible path (stage_parseSection2/5/8's cur).
    A port gets garbage there either way, as the original does. A sweep of the 63 parked/deferred/failed rows below 90%
    found no register-level prototype mismatch.
  - **Uninitialized locals (2026-12-13):** `uninit-local` fails `--check` until the local has `PORT_UNINIT(x)`
    (include/port.h, empty under CodeWarrior), x being the PS2's value there; marked ones are `uninit-marked`.
    - actor_getCharSubScriptTable's p (t0), read when flags has none of 0x8300, 0x600C00, 0x1803000 (an original bug).
      Every path of the three callers of actor_setAnimSubScript was traced (no branch into the stretch, no call in it
      writes t0 at any depth): bullet_startPendingAttackAnim -> 0 (actor_getAnimFrameAttr's t argument, set in the delay
      slot, which nothing below writes), so p = 0 and the function returns 0; actor_startPartnerAnim and
      actor_startExtraAnim -> 0x361F50 = s_361f50 (actor_getAnimAttrType's copy loop leaves t0 just past its 16-byte table
      initializer at 0x361F40), which the PS2 would read as a sub-script table (`58 00 00 01 00 3f ...`). The port
      emulates exactly that: port_regT0 is set by those two functions (what they leave in t0 on every call) and p is
      `PORT_UNINIT(port_regT0)`.
    - stage_parseSection2/5/8's cur: only on a path that cannot run (the loop needs a non-empty first entry, which sets
      cur): `PORT_UNINIT(0)`.
    - FUN_0032f6e0 (parked attempt): s0, s7, s8, a3 and fl are set only for g_9b4530 in 0..3. stage_loadShadowParams
      sets 1 or 3 for stages 9 and up and copies the stage file's byte (parameter section 3, +12) below 9: `PORT_UNINIT(0)`
      until those are read.
    - **Runtime confirmation (PCSX2, not yet run):**
      1. Debugger (Debug > Open Debugger): breakpoint at 0x0018DB40 with condition `(a0 & 0x1E0BF00) == 0` (none of the
         three class groups). Play versus matches with strikers/partner attacks and projectiles. A hit: note t0 and the
         caller (ra of actor_setAnimSubScript, saved in its frame) and step to 0x0018DC0C (v0 = the table returned).
         Expected: no hit, or t0 = 0 / 0x00361F50 as traced.
      2. g_9b4530 (u8 at 0x009B4530) on each of stages 0..8, after the stage has loaded (memory view, or a PINE Read8):
         any value above 3 means FUN_0032f6e0 passes garbage there, to be recorded in its PORT_UNINIT comments.
  - **Every test-batch run:** `passthrough_census.py --check` runs in `scripts/test-batch.sh` (quick and full) and fails it on a finding not in
    config/passthrough_known.tsv (accepted findings with their reason: five, all reviewed: an asm-only row, two scan
    artifacts, a dead path, scratch parameters).
  - **The two DIFFERENTs** (`getOpponentDistanceX`, `getHealthDamageScale`) now MATCH. Their inputs are in FLOAT-AUDIT.md
    section 4.
  - **MATCHes of those 12 targets from this batch** whose images were dropped were reached with garbage in these places. They
    need a new run.
  - **A port needs the same fixes** in its own source.
- **HARNESS FAILED (`actor_loadJumpVelocity`, `actor_checkBoxPair`): calls through function-pointer tables in game data.**
  `actor_runParamLoader` calls `g_361da0[idx & 0xf](...)`, and the box checks use tables at `D_365EA0` and `D_366040`. The
  entries are PS2 addresses, so native code jumped into the (non-executable) image.
  - The build now reads each data symbol the units use from the ELF. A leading run of code addresses is a pointer table, and
    the matched functions it names are compiled in (`pointer_targets` in hook.json).
  - The harness catches the fault. A PS2 function address goes on in its native version (`fnstat_ptrmap` in stubs.c).
  - A PS2 function that only returns (`jr ra` with a nop, v0 = 0 or v0 = an immediate in the delay slot) is run in place:
    0x194D30 returns -1.
  - Any other address stops the run as `STUB CALLED: indirect call to ...`.
  - Any other crash prints `CRASH signal N eip=... (in FUNC+0x..)` instead of a bare exit -11.
  - Both targets now MATCH on their captures.
- **NO CALL with 0 hook entries.** Reachability from the code and the decoded scripts (scripts/dumpscripts.py, build/scripts/):
  - **`actor_vecLoadOffset`** is loader 9 of `g_361da0`. Only motion-frame data selects it (`actor_decodeAnimFrame`); every
    static caller passes 1, 3, 4 or 6. Replaced by `actor_vecLoadVel` (loader 3: jumps, specials, motion data).
  - **`actor_isPastOpponentOffsetX`** runs only after the object-script command `bullet_cmdSetOpponentOffsetBranchX` arms bit 2
    of +0x470, and nothing else sets that bit. That command is used 0 times in every character's scripts (Arrange and Arcade
    data), so the function is dead in the shipped game. The target is dropped (commented out in targets.tsv).
  - **`com_checkHealthCond`** is AI condition group 13. The CPU must be one of the characters whose AI scripts use it: K' (17
    uses), Magaki and Shingo (4), Clark (3), Malin, Vanessa and Ryo (2), Geese and Silber (1). Kept, with that in its note.
- **NOTHING TESTED.** New filters:
  - **`actor_applyHealthDelta`** acts only on a pending delta (short at +0x4A8): `--nonzero 0x4a8 --when "s16(a0+0x4a8) != 0"`.
  - **`actor_applyPush`** acts on a push offset (12 shorts at +0x382..0x399) or bit 0x40 of +0x3A4. Hook prefilter on the
    words of the first two sides' offsets (0x380-0x38C), then `--when` over all 12 and the bit.
- **report** now takes each capture's latest result.json, so a capture compared again after a fix shows its new verdict.
