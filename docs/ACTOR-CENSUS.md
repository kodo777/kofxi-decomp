# Actor offset census (2026-11-29)

Every load and store through an Actor pointer in the original machine code (matched and unmatched functions alike), from
`python3 -I scripts/actorcensus.py` (CPU only, read-only; full tables in docs/actor/: `actor_census.tsv` per offset,
`actor_census_functions.tsv` per function, `actor_census_subobjects.tsv` for member addresses passed to calls).

## Method
- **Seeds (src/):** parameters typed `Actor *` or cast `((Actor *)p)`, declarations `F(Actor *...)`, and task functions that load the
  Actor from their task (`(Actor *)arg[4]` = `lw rX, 0x10(aK)`).
- **Seeds (task creation):** `task_create(fn, name, prio, 0x60C, arg)` and the two creators that pass a function on
  (`FUN_001647c0(parent, a1, fn1, fn2, ...)`: fn1's task gets a 0x60C work area and fn2's task shares it; `FUN_00164aa0`). Their task
  functions take the task in a0 and the Actor at task+0x10. Constants come from `lui`/`addiu` tracking.
- **Following the pointer:** a linear scan per function. Moves copy it, `addiu rX, actor, imm` gives Actor+imm, any other write and every
  call (after its delay slot) kill it. A callee whose argument register holds the Actor at a `jal` (and that reads that register before
  writing it) takes an Actor too; repeated to a fixpoint.
- **Limits:** linear, not control-flow aware (a branch merge can keep or drop the pointer wrongly); indexed addressing (`addu rX, actor, i`)
  is not followed; propagated functions are less reliable than seeded ones (the `seeded_functions` column).

## Results
- **207 functions take an Actor** (134 seeded, 73 propagated). **216 offsets, 0x000..0x608, 2206 accesses.**
- **Size:** the work area of the Actor tasks is 0x60C bytes and the highest offset seen is 0x608 (a word): `sizeof(Actor) == 0x60C`
  (likely).
- **Widths agree:** one offset only is used with two widths (0x46C: byte and halfword, 5 functions, all propagated).
- **include/actor.h:** 20 of its 22 members are seen (0x20C s20c and 0x260 b260 come from FUN_00141280, which is kept on raw offsets and
  was not a seed). 196 offsets are not modelled yet.
- **Gaps:** nothing is seen at 0x100..0x1FF (an array or sub-object reached through indexed addressing, or not touched by these
  functions).
- **Member addresses passed to calls:** 0x268 (to FUN_0015ef60, FUN_001614a0, FUN_0015eff0, FUN_0015f6d0), 0x28C (array_setS16), 0x29C,
  0x314 (FUN_00193e80/FUN_00193e90), 0x5F8 (FUN_00161a40): candidates for embedded structs or arrays.
- **Dense regions:** 0x400..0x47F (55 offsets, mostly halfwords, mostly propagated functions 0x141xxx-0x14Axxx: likely an array of
  shorts), 0x480..0x4FF (21, nearly all in seeded functions: the state/flag words 0x48C..0x4A4 and the timers 0x4FC..0x502).

## Offsets used by three or more functions

| Offset | Width | Loads/stores | Functions | include/actor.h |
|---|---|---|---|---|
| 0x0 | 2 | 28/8 | 11 (1 seeded) |  |
| 0x2 | 2 | 12/13 | 16 (8 seeded) |  |
| 0x4 | 4 | 4/4 | 4 (4 seeded) |  |
| 0x1C | 4 | 13/3 | 5 (0 seeded) |  |
| 0x8C | 1 | 41/35 | 40 (31 seeded) | unsigned char b8c |
| 0xDC | 4 | 295/0 | 142 (111 seeded) | unsigned int id |
| 0xEA | 2 | 32/0 | 26 (16 seeded) | unsigned short hea |
| 0xEC | 2 | 6/2 | 4 (1 seeded) |  |
| 0xEE | 2 | 2/2 | 3 (0 seeded) |  |
| 0xF0 | 2 | 2/9 | 5 (2 seeded) |  |
| 0xF2 | 2 | 5/7 | 8 (2 seeded) |  |
| 0xF7 | 1 | 8/0 | 6 (1 seeded) |  |
| 0x264 | 1 | 0/3 | 3 (3 seeded) | unsigned char b264 |
| 0x266 | 2 | 8/4 | 4 (4 seeded) |  |
| 0x270 | 4 | 141/136 | 103 (92 seeded) | unsigned int flags270 |
| 0x281 | 1 | 3/1 | 3 (0 seeded) |  |
| 0x2AE | 1 | 0/6 | 4 (4 seeded) |  |
| 0x2D6 | 1 | 0/4 | 4 (4 seeded) |  |
| 0x2FE | 1 | 0/4 | 4 (4 seeded) |  |
| 0x39A | 2 | 1/19 | 6 (4 seeded) |  |
| 0x39C | 2 | 1/19 | 6 (4 seeded) |  |
| 0x39F | 1 | 3/3 | 3 (0 seeded) |  |
| 0x3A4 | 2 | 8/7 | 8 (7 seeded) | unsigned short h3a4 |
| 0x3EC | 1 | 1/2 | 3 (0 seeded) |  |
| 0x3F8 | 4 | 1/4 | 4 (1 seeded) |  |
| 0x3FC | 4 | 1/3 | 4 (1 seeded) |  |
| 0x404 | 2 | 1/4 | 3 (1 seeded) |  |
| 0x410 | 4 | 37/26 | 5 (1 seeded) |  |
| 0x42E | 2 | 2/3 | 3 (0 seeded) |  |
| 0x430 | 2 | 1/3 | 3 (0 seeded) |  |
| 0x432 | 2 | 1/3 | 3 (0 seeded) |  |
| 0x434 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x436 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x438 | 1 | 9/8 | 6 (1 seeded) |  |
| 0x43C | 2 | 1/2 | 3 (0 seeded) |  |
| 0x43E | 2 | 1/2 | 3 (0 seeded) |  |
| 0x440 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x442 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x444 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x446 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x448 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x44A | 2 | 1/2 | 3 (0 seeded) |  |
| 0x44C | 2 | 1/2 | 3 (0 seeded) |  |
| 0x44E | 2 | 1/2 | 3 (0 seeded) |  |
| 0x450 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x452 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x454 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x456 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x458 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x45A | 2 | 1/2 | 3 (0 seeded) |  |
| 0x45C | 2 | 1/2 | 3 (0 seeded) |  |
| 0x45E | 2 | 1/2 | 3 (0 seeded) |  |
| 0x460 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x462 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x464 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x466 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x468 | 2 | 1/2 | 3 (0 seeded) |  |
| 0x46A | 2 | 1/2 | 3 (0 seeded) |  |
| 0x46C | 1,2 | 49/20 | 5 (1 seeded) |  |
| 0x470 | 4 | 4/2 | 3 (1 seeded) |  |
| 0x474 | 4 | 8/7 | 4 (1 seeded) |  |
| 0x48C | 4 | 123/166 | 115 (108 seeded) | unsigned int state |
| 0x490 | 4 | 27/7 | 19 (10 seeded) | unsigned int flags490 |
| 0x494 | 4 | 66/34 | 38 (30 seeded) | unsigned int flags494 |
| 0x498 | 4 | 43/36 | 19 (9 seeded) | unsigned int flags498 |
| 0x49C | 4 | 18/5 | 8 (0 seeded) |  |
| 0x4A0 | 4 | 12/7 | 6 (4 seeded) | unsigned int w4a0 |
| 0x4D4 | 2 | 2/16 | 14 (14 seeded) |  |
| 0x4F0 | 1 | 4/1 | 4 (1 seeded) |  |
| 0x4F6 | 2 | 2/3 | 3 (1 seeded) |  |
| 0x4F8 | 2 | 1/2 | 3 (1 seeded) |  |
| 0x4FE | 2 | 9/5 | 13 (12 seeded) | short timer |
| 0x500 | 2 | 3/5 | 8 (8 seeded) | short t500 |
| 0x507 | 1 | 3/6 | 5 (5 seeded) |  |
| 0x518 | 4 | 3/4 | 3 (0 seeded) |  |
| 0x530 | 4 | 15/14 | 5 (1 seeded) |  |
| 0x538 | 4 | 12/3 | 3 (0 seeded) |  |
| 0x540 | 1 | 0/10 | 3 (1 seeded) |  |
| 0x544 | 4 | 0/3 | 3 (1 seeded) |  |
| 0x5E0 | 2 | 3/1 | 3 (3 seeded) | unsigned short h5e0 |
| 0x5F1 | 1 | 4/0 | 4 (2 seeded) |  |

## Next (Actor struct, plan step 2)
- Opus writes the definition from these tables (member types from the widths, sub-objects from the member-address calls, size 0x60C) and
  converts the first file; then file by file with `make verify`. Include actor.h from src/symbols.h so the Actor prototypes can go into
  include/funcs.h (funcs.py now treats `Actor` as a unit-private type, so no funcs.h prototype mentions it).
