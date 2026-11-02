# Struct and naming pass: plan, evidence, PCSX2 checks

Written 2026-11-02 after the batch stopped at 966 matched. Confidence words follow include/scene.h: **confirmed** = type and offset seen in
matched code and asm, **likely** = from usage in matched code, **guess** = meaning inferred from call context only.
A rename or struct change is only applied when `make verify` stays byte-identical. Naming does not depend on matching: parked functions
are named from their callers.

## 0. Findings that change the order of work

- **Unit-range limit (blocked, not fixed).** A unit ends at the next 16-aligned label. Four rows have an unqueued library function that
  starts 8-aligned right after them (0x1A58D0 -> 0x1A5908, 0x20ED00 -> 0x20ED98, 0x332800 -> 0x3328A4, 0x17AAB0 -> 0x17AE9C), so the unit
  swallows library code and fails to link. Ending the unit at `addr+size` is not possible with the current layout: gas .text is 16-aligned,
  splat cuts and `gen_splat_yaml.py` assert 16-aligned ends. All four rows are now `blocked`. Candidate levers: `objcopy
  --set-section-alignment .text=8` on the following asm piece, or `INCLUDE_ASM` of the swallowed library functions (src/include_asm.h exists, unused).
  Same limit as the .data case of 0x31FF10 (docs/LOG.md). None of the four was in the next 150 todo rows.
- **g_1c09bf8** has 14 files with 14 private struct views and **0 type or size disagreements** at 46 distinct offsets (names differ only at the
  0x824 sub-struct). Two files use `char *` + raw offsets (+0x824 passes the sub-struct, +0x8E is a 1024-byte buffer). No union is needed.

## Status (2026-11-02, end of the first pass session)

- **S1 done** (3 commits): `include/menuctx.h`, all 14 files switched, byte-identical each step. Union-or-wrong-guess list stayed empty.
- **S2 done** (1 commit): `include/camera.h`, symbol `g_cam` at 0x9BDB1A, 12 members, 11 matched files and 3 nonmatching attempts switched, byte-identical.
  Result of the experiment: members of one struct did NOT change CW's code (1421F0 uses four members and stayed identical).
  An address can carry only one symbol name, so a struct base needs an address whose old symbol is renamed (base 0x9BDB1A; 0x9BDB10 was in use).
  Not yet in the struct (seen only in nonmatching/0x31F610): 0x9BDB24 float (`= 1.0f`), 0x9BDB28 and 0x9BDB2A shorts.
- **Names applied** (3 commits, byte-identical): 14 functions (table in section 2) and 4 globals (`g_menuCtx`, `g_slots`, `g_stageW`, `g_stageH`).
  `fn.py rename` now also rewrites include/*.h; `fn.py` unit names no longer follow renamed symbols (a rename must not move nonmatching/ attempts).
- **Not done:** S3 (`Side` accessors) and S4 (pair arrays); retest of parked groups E and G (they depend on S3); the unit-range fix (blocked, section 0).
- **Cannot be done yet:** PCSX2 confirmation, so names stay at their stated confidence.

## 1. Struct stages (each: change, `make verify`, commit)

| Stage | Change | Notes |
|---|---|---|
| S1 | `include/menuctx.h`: one `MenuCtx` for `*g_1c09bf8` (46 offsets), sub-struct `MenuIn` at 0x824 | Switch the 14 files in 3 steps of about 5 files. |
| S2 | `include/camera.h`: halfword block 0x9BDB1A..0x9BDB4F as one struct | Experimental: members of one struct can share a lui, separate symbols cannot. If a matched function breaks, revert that file and list it. |
| S3 | `Side` (g_sides 0x9BDB50, stride 0x248) accessors in the parked cluster | Only after S2. Retest parked group G (0x185EB0, 0x187B50, 0x18B7C0, 0x183930, 0x18EC60). |
| S4 | Pair arrays 0x9BD0F8/0x9BD178, 0x9BBB60/0x9BBCC0, 0x415xxx Slot arrays | Look before touching; separate 8-aligned scalars stay scalars (scene.h rule). |

### S1 field table (g_1c09bf8, name `MenuCtx`, guess)

| Offset | Type | Seen in (FUN_00xxxxxx) | Notes |
|---|---|---|---|
| 0x00, 0x04, 0x08, 0x0C, 0x14, 0x18, 0x1C, 0x20 | int | 203960 203A70 2041A0 205C80 205D60 208150 208190 2081D0 | |
| 0x64, 0x65 | u8 | 204F50 205C80 | |
| 0x4F1, 0x4F6, 0x4F7, 0x4F9..0x501 | u8 | 208150 208190 2081D0 205C80 205D60 | 0x4F9..0x501 are set together |
| 0x524 | u8 table | 203960 | |
| 0x824 | `MenuIn` sub-struct: x, y (short), 0x82E/0x830 shorts, xo, yo, f30/f31 (+0x854/855), bx, by (+0x860/862), dx, dy (int, +0x864/868), f8c (+0x8B0) | 203CB0 204050 | name differs per file (f824/x, ...), types agree |
| 0xA94 | u32 | 204050 | flag word, `& 0x92400` |
| 0xAD9..0xB2D | u8 | 203D20 | nine bytes cleared to 0 or 0xFF |
| +0x8E | 1024-byte buffer | 2062C0 | `FUN_00127088(g_1c09bf8 + 0x8E, D_9BF240 + idx*1024, 1024)`; not yet in the struct |

**Union-or-wrong-guess list: empty** (no offset has two types or sizes in the 12 parseable views). Open points: 0x8E buffer and 0x824 pointer use in
the two raw `char *` files.

### S2 camera block (0x9BDB1A, name `CameraState`, likely)

Halfword fields, 2-byte spacing, so one aggregate (separate CW globals would sit 8-aligned). It ends where `g_sides` begins (0x9BDB50).

| Offset | Current name | Proposed | Evidence | Conf. |
|---|---|---|---|---|
| 0x1A | g_9bdb1a | `marginBottom` | scrollY + 448 = view bottom - 32; alt set g_92f11a = stageH - 32 (PCSX2). Was `top`: refuted | confirmed |
| 0x1C | g_9bdb1c | `marginLeft` | scrollX + 32; alt g_92f11c = 32 (PCSX2) | confirmed |
| 0x1E | g_9bdb1e | `marginRight` | scrollX + 608; alt g_92f11e = stageW - 32 = 1504 (PCSX2) | confirmed |
| 0x20 | g_9bdb20 | `scrollX` (volatile) | 31FE00 clamps to [0, g_92f100 - 640]; PCSX2: X 446..896, clamps at 896 = W-640 | confirmed |
| 0x22 | g_9bdb22.v | `scrollY` (volatile) | 31FE50 clamps to [0, g_92f102 - 480]; PCSX2: rests at 224 = H-480, drops when jumping (y-down) | confirmed |
| 0x2C, 0x2E | g_9bdb2c/2e | `viewTop`, `viewBottom` | = scrollY, scrollY + 480 (PCSX2); 1421F0 outcode bits 1 and 2 | confirmed |
| 0x30, 0x32 | g_9bdb30/32 | `viewLeft`, `viewRight` | = scrollX, scrollX + 640 (PCSX2); outcode bits 4 and 8; 18BC20 compares with +-32 | confirmed |
| 0x3C, 0x3E | g_9bdb3c/3e | `homeX`, `homeY` | constants 448/224 = home scroll ((W-640)/2, H-480); 151AF0 `(scroll - home) / home` = camera offset from home, -1..+1 (PCSX2) | confirmed |
| 0x4A | g_9bdb4a | `unk_4A` | 153520 subtracts it from o[0] under flag tests. PCSX2: unchanged during the landing camera shake, so `shakeOffset` is refuted; purpose unknown | unknown |

Stage extents 640x480 are the screen size; `g_92f100`/`g_92f102` are the stage width and height (confirmed: 1536, 704; 0x92F104/106 = W/2, H/2).
Also seen in PCSX2: 0x9BDB24 is a float, constant 1.0 (zoom/scale?, guess); 0x9BDB28 and 0x9BDB2A are shorts, not yet modelled. 0x9BDB18 tracks scrollY (224 -> 198 when jumping): a candidate for scrollY plus shake, and the struct may really start at 0x9BDB18 (open, user checks).

## 2. Names (apply with `fn.py rename ADDR NAME confidence`, verify each)

Evidence read from the sources in src/ and nonmatching/. Parked functions are named too.

| Address | Current | Proposed | Evidence | Conf. |
|---|---|---|---|---|
| 0x155A10 | FUN_00155A10 (parked, 52 refs) | `task_initPool` | Fills `g_9b07e0[256]` with `&g_9b0be0[i]`, clears `g_9affd0[256][2]`, resets block list `g_92f7c0`. `src/task_create.c` uses the same arrays. Called first in every scene init. | likely |
| 0x1558C0 | FUN_001558C0 | `sys_resetForScene` | Calls 31E7F0(0,0,0), 155A10, 14CC60, 14D1F0, 197F80, 19F540, then zeroes globals. Scene-init prologue. | guess |
| 0x14D1F0 | FUN_0014D1F0 (48 refs) | `slots_releaseAll` | Loops the 14 `Slot g_415dc0[]`, skips types 0x125/0x126/0x13E, calls 1B9280 and 14CA70 per slot, then clears globals. | guess |
| 0x14CC60 | FUN_0014CC60 | `slots_resetGlobals` | Resets g_8fe4c0 through 1BA088(-999) and 1BB010, then three flags. | guess |
| 0x31E7F0 | FUN_0031E7F0 (51 refs) | `gfx_setFadeColors` (was `gfx_setBgColors`) | Stores a, b, c, c into the four words at 0x1DA2A00..0C. `(0,0,0)` in 25 scene inits, `(0xFFFFFF x3)` once (scene 0x307_D). Four words with the last duplicated looks like a gradient: see PCSX2. PCSX2: the four words are the corner colours of the full-screen fade/transition quad (a,b top corners; c,c bottom), format 0xAARRGGBB, converted for the GS when drawn; all four 0x800000FF gave a blue flash, 0x80FF0000 red. | confirmed |
| 0x1A0D40 | FUN_001A0D40 | `side_flushPending` | For i<4: if bit i of g_9bdb08 is set, calls 19FFC0(i) and clears the bit. | likely |
| 0x1A0CC0 | FUN_001A0CC0 | `side_setReady` | `g_9bdae0 &= 0xFC; g_9bdad8 |= 3;` | guess |
| 0x1A0C00 | FUN_001A0C00 | `side_resetByMode` | Clears the low 2 bits of g_9bdae0/g_9bdad8; in GM_ENDLESS/GM_CHALLENGE sets `g_9bdad8 = 1 << (g_9e9720 ^ 1)`. | guess |
| 0x1762F0 | FUN_001762F0 | `result_resetState` | memset g_9ba240 (0x50 words), clears g_9ba220/230. | guess |
| 0x1768A0 | FUN_001768A0 | `result_createTask` | `task_create(FUN_001763F0, ..., 0xD8)`, fills the task data (self, arg, byte). | guess |
| 0x178450 | FUN_00178450 | `result_clearFlag` | `g_9bace8 = 0`. | guess |
| 0x1717D0 | FUN_001717D0 | `fx_initAll8` | Calls FUN_00171810(i, 255) for i in 0..7 (171810 is parked). | guess |
| 0x197F80 | FUN_00197F80 | `slots32_release` | Releases the 32 pointers in g_9bd3b0, calls 197FF0, clears g_9bd3a0. | guess |
| 0x303640 | FUN_00303640 | `gfx_swapQueue` | `g_1d11518 = g_1d11528; g_1d11510 = g_1d11520;` | guess |

Globals (names go through symbols.h and calib/symbols.tsv; only after S1/S2):
`g_1c09bf8` -> `g_menuCtx` (guess, 93 refs, the most-used global); `g_1c0a458` -> packet pointer for GS writers (22 refs, 8 parked functions
read it per store: see group B); `g_415dc0` -> `g_slots` (Slot[14], stride 0x4180); `g_92f100/g_92f102` -> `g_stageW/g_stageH` (likely).

## 3. PCSX2 checks

EE addresses are the ELF virtual addresses (the debugger memory view takes them directly, e.g. 0x009BDB20). Use breakpoints and memory write
breakpoints; for each, what to watch and what would refute the name.

| Claim | Where | Watch | Confirms | Refutes |
|---|---|---|---|---|
| 0x9BDB20/0x9BDB22 are the camera scroll | write-watch 0x009BDB20, 0x009BDB22 | Values while a stage scrolls | Change with screen scrolling, stay in [0, W-640] x [0, H-480] | Constant, or large values unrelated to the view |
| 0x92F100/0x92F102 are stage size | read 0x0092F100, 0x0092F102 | Value at stage load | Stage width/height larger than 640/480 | Equal to 640/480 on every stage |
| 0x9BDB2C..0x9BDB32 cull rectangle | read-watch these in 1421F0 (breakpoint 0x001421F0) | Return value vs on-screen position of the object | Returns 0 when on screen, bits 1/2/4/8 when above/below/left/right | Never non-zero |
| 0x9BDB1A/1C/1E are y-top, x-left, x-right bounds | breakpoints 0x00143280, 0x001432F0, 0x001433C0 | a1 (alt set) and the compared value | Hits when an object touches the screen edge | No relation to the screen edge |
| 0x9BDB3C/3E scroll range | breakpoint 0x00151AF0 | Result as the camera moves | Result goes 0 -> 1 across the scroll range | Value independent of scroll |
| 0x9BDB4A shake offset | write-watch 0x009BDB4A | During hits or impacts | Non-zero only for a few frames at hit events | Always 0 |
| FUN_0031E7F0 sets background colours | breakpoint 0x0031E7F0, write-watch 0x01DA2A00..0x01DA2A0C | a0/a1/a2 at each scene start; the screen background | (0,0,0) = black background at scene init; scene 0x307 (0xFFFFFF x3) = white. Four words with the last duplicate = gradient corners | No visible link to background or fade |
| 0x155A10 is the task pool init | breakpoint 0x00155A10, watch 0x009B07E0.. | Table of 256 pointers; first task_create after it | After the call `[0x9B07E0+4*i] = 0x9B0BE0 + i*size` | The table is built elsewhere |
| 0x1558C0 scene-init prologue | breakpoint 0x001558C0 | Call order on a scene change | Called once per scene init, before task_create | Called per frame |
| 0x1A0D40 / 0x1A0CC0 / 0x1A0C00 side helpers | breakpoints at these; watch 0x009BDB08, 0x009BDAD8, 0x009BDAE0 | Bits in a versus match vs endless/challenge mode | 0x1A0C00 sets `1 << (g_9e9720 ^ 1)` only in endless/challenge | Bits identical in all modes |
| 0x14D1F0 releases the 14 slots | breakpoint 0x0014D1F0 | Per-slot calls to 0x1B9280, 0x14CA70 | 14 iterations skipping slot types 0x125/0x126/0x13E | Fewer or no per-slot calls |
| g_1c09bf8 is one UI/menu object | read 0x01C09BF8 (a pointer) | Pointer target; fields +0x824 (x,y), +0xAD9..0xB2D | One heap object, fields change with menu cursor movement | Pointer changes object type between scenes |

## 4. Parked-row groups (hypothesis and first try)

Kept here so the pass can retest them after S1/S2. A: operand order only (0x203B00 first). B: GS packet writers (0x20B3F0). C: local-array
data layout (0x190DD0). D: dead switch blocks / beql (0x189E10). E: store/lui scheduling on adjacent globals (0x352210) - retest after S2.
F: loop register allocation (0x156140). G: `g_sides` accessors (0x18B7C0) - after S3. H: float constants kept at runtime (0x14AAF0). I: unrolling
and varargs (0x171810). J: sign-extend temporaries (0x196F10). K: constant-address folding (0x301AE0).

## 5. Order and stop rules

1. S1 in 3 steps, then S2. After each step: `make verify`, `git add` the specific paths, commit. A step that breaks verify is reverted entirely.
2. Renames after S2, one `fn.py rename` at a time, `make verify` after each batch of up to 5.
3. Retest E and G parked rows only after S2/S3, one at a time, with `fn.py check`.
4. No batch restart until the report.

## 5. PCSX2 results, 2026-11-02 (stage 1536x704, Practice)

Confirmed: scrollX/scrollY (0x9BDB20/22), g_stageW/g_stageH (0x92F100/102; 0x92F104/106 = W/2, H/2), the view rectangle 0x2C..0x32, the margin bounds
0x1A/1C/1E (renamed from top/left/right), home scroll 0x3C/3E, and FUN_0031E7F0 (now `gfx_setFadeColors`: called at every scene init with (0,0,0); word 0 alone
= 0xFFFFFFFF gave a white top-left triangle at the next scene change).
Refuted: 0x9BDB4A as `shakeOffset` (now `unk_4A`).
Still open (user, later): 0x155A10 task pool breakpoint; 0x9BDB18 vs 0x9BDB22 during a shake (does the struct start at 0x9BDB18?).
