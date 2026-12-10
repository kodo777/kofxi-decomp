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
