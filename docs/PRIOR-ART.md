# Prior art: 3s-decomp / 3SX / 3SXW and sotn-decomp (study 2026-12-10)

Read-only study. Clones (shallow, not in this repo): `~/re/prior-art/{3s-decomp,3sx,3sxw,sotn-decomp}`. Nothing from them was built or run.

| Repo | What | Licence | Last push |
|---|---|---|---|
| crowded-street/3s-decomp (was apstygo/sfiii-decomp) | SF III 3rd Strike, PS2 (Anniversary Collection), matching; game code 100%, CRI partly | AGPL-3.0 | 2026-04 |
| crowded-street/3sx | native PC port built from the finished decomp | AGPL-3.0 | 2026-12-10 |
| guimaraf/3sxw | hard fork of 3SX (saves, portable data dir, input, debug mode) | AGPL-3.0 | 2026-12-07 |
| Xeeynamo/sotn-decomp | Castlevania SotN: PSX (GCC/PsyQ), PSP (mwccpsp), Saturn; in-tree PC build | AGPL-3.0 | 2026-12-07 |

## 1. 3s-decomp: toolchain

- **Compiler**: `mwcps2-3.0b38-030307` (an earlier 3.0 build than our b198) at `-O0,p`. THIRD_U.BIN is a *debug* build with DWARF (`dtk dwarf dump` gives signatures, locals, line numbers). Neither applies to us: KOF XI is `-O4,p` b198 (docs/CALIBRATION.md) and has no debug info.
- **Flags**: `-gccinc -O0,p -c -lang c -str readonly -fl divbyzerocheck -sdatathreshold 128 -DTARGET_PS2`. zlib is built with `-inline off` too. CRI middleware is compiled with **EE GCC 2.96** in the same build, and its functions are matched as well (cri-progress.md). We have the same split: SCE/CRI code is GCC 2.96 (docs/INVENTORY.md, docs/GCC-UNITS.md).
- **mwccgap**: used through `--use-wibo --as-march r5900 --as-mabi eabi --target-encoding shift_jis`. They use `eabi`, we use `o64` (docs/MATCHING-TIPS.md 'Tools'). Both work because mwccgap only reassembles the INCLUDE_ASM parts.
- **Link**: the whole ELF is relinked with `mwldps2.exe` from an LCF that `tools/lcf/generate_lcf.py` makes from splat's entries. `splice_elf.py` puts the original header and footer back, and `compare_bytes.py` compares one range. We link with GNU ld (docs/BUILD-DESIGN.md), which has served us.
- **Quirks they work around**:
  - `tools/patch_alignment.py` raises the section alignment of specific `.rodata` sections to 16 in the `.o` after compiling, from a hand-kept table.
  - **Shift-JIS strings**: MWCC "drops a byte" from some SJIS literals. Cause: the second byte 0x5C of characters such as 表 (0x95 0x5C) is read as a backslash. They write those literals as `\x..` escapes. Our rule is to keep strings in rodata (`extern char s_x[]`), so this only matters if we ever emit Japanese strings from C.
  - **`include/mw_stdarg.h`** (a Metrowerks file, (c) 2001): its `va_start` is `__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * __va_reg_size)`. This is the recipe we found ourselves for 0x19B810 (docs/LOG.md). It confirms that the original source used the stock CW `va_start`. The "Open: varargs prologue" section of MATCHING-TIPS.md was stale and now points to the recipe.
- **Workflow**: decomp.me preset + `m2ctx.py` context, `INCLUDE_ASM` per function, PRs per function. Ours is the scripted queue plus the batch.
- **Game source shared with the port**: 260 game files carry `#if defined(TARGET_PS2)` / `#if !defined(TARGET_PS2)` blocks. On non-PS2 `INCLUDE_ASM` is empty and `not_implemented()` / `fatal_error()` exist. That is how the decomp prepared the port. 3SX itself is a fork that dropped the PS2 branches.

## 2. 3SX: how the PC port is structured

Native C (C23, CMake, SDL3), 64-bit; no emulation and no recompilation. Requires the user's own `SF33RD.AFS` from the disc.

| Layer | Directory | What replaced the PS2 side |
|---|---|---|
| Game | `src/sf33rd/Source` | decomp C, PS2 branches removed; pointer casts fixed with `uintptr_t` (73 sites) |
| Game-side SDK wrappers | `src/sf33rd/AcrSDK/{common,ps2}` | Capcom's own render/pad/vram layer (flps2render, flPADUSR, foundaps2), kept but rewritten to call `core/` |
| Core interfaces | `src/core` | `renderer.h` (`Renderer_CreateTexture/SetTexture/DrawSprite/DrawSolidQuad/...`, about 10 calls), `input.h`, `app.h` |
| Platform back ends | `src/platform/{video,input,app,netplay}` | video: `sdl_gpu`, `sdl_generic`, `opengl`, `psp`; input: SDL; netplay: GekkoNet rollback over SDL_net |
| PS2 SDK API on the host | `src/port/sdk`, `src/sdk/*.h` | `sdk_libpad2.c` implements scePad2 on SDL; 3SXW's `sdk_libmc.c` implements sceMc* on files (virtual cards in `data/saves/slotN`). The game keeps calling the SDK API |
| Sound | `src/port/sound` | the game's sound driver (CapSndEng `eml*`, normally RPC to the IOP) goes through `emlShim.c` into a software **SPU2** (`spu.c`, 48 voices, ADSR, interpolation table); `adx.c` / `adx_decoder.c` decode CRI ADX streams |
| File I/O | `src/port/io` | `afs.c` reads the AFS archive with the same async shape the game expects (`AFS_Open/Read/RunServer/GetState`) |
| Frame loop | `src/main.c` | `Main_StepFrame()` = pad read, `njUserMain()`, draw. One callable step per frame is what makes rollback (save/restore state) possible |

- **Non-matching functions in the port build**: none left. The decomp reached 100% before the port started, so 3SX never had to mix asm and C. Before that, the decomp's `!TARGET_PS2` build compiled `INCLUDE_ASM` to nothing with `not_implemented()` stubs.
- **Behaviour verification ("statcheck", docs/statcheck.md)**:
  1. Fightcade replays of the **arcade** version are run headless in a forked FBNeo that dumps CPS3 RAM every frame into SCRD archives (XOR with the previous frame, then zero-run encoding: 80-100x smaller).
  2. A STATCHECK build of 3SX feeds the same inputs and compares per-frame engine state against the dumps: health, positions, stun, super meter, timer, round phase. It stops at the first mismatch and prints both values.
  3. `tools/statcheck_runner.py` runs thousands of replays and aggregates the results. They also say they fix the PS2 version's arcade-balance regressions.
- **3SXW** (hard fork): memory-card emulation, all data in the game folder, focus/pause/controller-disconnect handling, deadzones, optional bezels, `--debug-mode` with frame-pacing/audio/I/O logs, single instance.

## 3. sotn-decomp: CodeWarrior (PSP) techniques

- **One C source for all versions**: `#if TARGET == TARGET_PSP` (1189 blocks), `VERSION >= VER_JP11`, and `FIX_UB`. FIX_UB is a strict rule (include/version.h): it fixes undefined behaviour only (out-of-bounds, uninitialised reads, missing returns, mismatched signatures), never gameplay. The PC build defines it.
- **PSP compile line** (tools/builds/gen.py): `-gccinc ... -c -lang c -sdatathreshold 0 -char unsigned -fl divbyzerocheck -Op -opt nointrinsics`, through mwccgap. Per-file overrides: `PSPO=` in the splat config sets `-O` per file. `tools/pspas` is a Rust wrapper that rewrites VFPU opcodes for the assembler (PSP only).
- **`#pragma optimization_level 0` ... `reset`** around a function (`src/get_lang.h`, `src/dra_psp/63C08.c`). **Tested here: b198 accepts it**: `#pragma optimization_level 1` before a loop function gave 19 lines of code where the same function after `reset` gave 66 at `-O4,p`. That is a per-function optimisation level, which our docs did not have. It is a lever for parked rows that look "too naive" for `-O4,p` (unrolling missing, everything reloaded). It is now in MATCHING-TIPS.md as untried.
- **Our b198 also accepts** `-char unsigned`, `-opt nointrinsics`, `-str readonly` and `-fl divbyzerocheck` (tested on a scratch file). `-char unsigned` changes code: plain `char` is signed by default in our build (`sra` vs no shift). We use the per-function `#pragma divbyzerocheck on` instead of the global flag, which is correct for us: the original mixes both kinds of division.
- **Tools we do not have**:
  - `tools/dups` (Rust): finds identical or near-identical functions across overlays and versions, so one match is reused.
  - `mipsmatch` (BSD-3): fingerprints functions in one binary and finds them in another.
  - `sotn_permuter/permuter_loader.py`: imports a function from the splat config straight into decomp-permuter, with per-version settings and weights.
  - `sotn_str`: a string pre-compiler that turns readable strings into the game's encoding before CW sees them.
- **Takeaway**: sotn has no write-up of CW idioms comparable to our MATCHING-TIPS.md. Their CW knowledge is in flags and per-function pragmas, not in source idioms. What we did not have is the `optimization_level` pragma and the flag list above.
- **sotn's PC build** (`src/pc`, CMake):
  - It compiles the *same* decomp tree with the host compiler, on **psyz**, a reimplementation of the PSX SDK (MIT, platform part MPL-2.0).
  - `stubs.c` defines the globals that the matching build gets from the original data.
  - `ovl_stubs.c` / `null.c` cover overlays and functions not decompiled yet.
  - `replay.c` records and replays inputs (chunks OS, PARA, INIT) for repeatable runs.

## 4. What applies to us

1. **Matching** (cheap, now):
   - Try `#pragma optimization_level N` on parked rows whose shape looks less optimised than `-O4,p`.
   - Try `-char unsigned` on rows where `char` sign handling is the only diff. Our matched sources mostly spell out the signedness, so this is per-row.
   - Varargs needs nothing new.
   - A `dups`/`mipsmatch`-style pass over our parked and deferred rows against matched functions (same shape, different addresses) would reuse matches. Our fingerprint.py and siblings notes do part of this already.
2. **Library code**:
   - KOF XI links the same **CRI ADX/ADXF/SFD** family as 3S (0x14a9c0-0x14e3f0 glue, 0x1ab000-0x1e8000 middleware) and the same SCE 3.x libs, built with GCC 2.96.
   - 3s-decomp's matched CRI sources (cri-progress.md) cover functions that are probably near-identical in our binary. The versions may differ, so compare the function bytes before relying on it.
   - But AGPL (section 6): reading them to understand the API is fine; copying them in makes this repo AGPL.
3. **Port** (section 5):
   - 3SX's layering (game C unchanged above a small renderer/input/sound/file interface, the SDK API reimplemented on the host) and its statcheck method both transfer.
   - Our verification source would be **PCSX2**, not FBNeo, because the reference is the PS2 build itself. KOF XI's arcade original is Atomiswave, and we have no dumps of it.

## 5. First sketch: a KOF XI port

**Where we stand**: 2781 / 3044 game functions matched (91.4%), 73.8% of game bytes. Library code stays asm.

**Boundary measured from the matched sources** (`src/*.c` calls to functions outside the game queue):

| Callees | Call sites | Library |
|---|---|---|
| 91 | 815 | Sony SDK (crt0, libgraph, libdma, libsd, libcdvd, libpad, libmc, libvu0, libmpeg) |
| 12 | 358 | libc (memset 0x1272d8, memcpy 0x127120, printf 0x1284a8, strcmp, ...) |
| 33 | 141 | CRI ADX/SFD |
| 78 | 295 | network/SSL (KDDI online mode: drop it) |

The total is about 300 functions. Most are the same few: memset, DMA send (0x10cee0, 0x102810), pad, CD and sound calls.

**Hazards found in the matched sources**:
- `__int128` qword stores into GS packets (16 files).
- `asm` blocks (6).
- Scratchpad 0x70000000 (11).
- Hardware registers 0x1000xxxx / 0x1200xxxx (25).
- Pointer/int casts (209 files).
- `#pragma` (53).
- Floats in 205 files: the **EE FPU is not IEEE**. It has no Inf/NaN, flushes denormals and rounds toward zero, so float-heavy logic (camera, effects, some physics) can drift from PCSX2. Integer fight logic should not.

### Shape

```
port/
  game/        our src/*.c unchanged (TARGET_PS2 off), plus nonmatching/*.c for the 263 unmatched game functions
  ps2rt/       "same-address" runtime: EE RAM arena, symbol table, fn-pointer map, scratchpad, hw-register stubs
  sdk/         SDK API on the host: libdma/libgraph -> packet sink; libpad -> SDL; libmc -> files; libcdvd -> ISO reader; libsd + CRI -> audio
  gfx/         GIF/GS packet interpreter -> SDL_GPU/OpenGL (first); later high-level hooks at our gfx_* functions
  audio/       ADX decoder + mixer (CRI ADXT/ADXF API as the game calls it); SPU2-style voices only if the game drives libsd directly
  platform/    SDL3 app, window, input, timing (60 Hz step)
  verify/      PINE client for PCSX2, per-frame state archive, statcheck comparer
```

### Key decisions

1. **Keep the PS2 memory layout at first.** Build 32-bit (x86 `-m32`) and map a 32 MB "EE RAM" arena with `mmap(MAP_FIXED)` at the original addresses (0x00100000 and up is above Linux's `mmap_min_addr`). Then:
   - Load the original ELF's data segments into the arena unchanged, including the data no C defines yet.
   - Place every global of `src/symbols.h` at its address with linker `--defsym`, from config/symbol_addrs.txt.
   - Loaded data files (PACK\*.BCC, DATA\PL*, the u16-offset char resources of docs/AI-VM.md) keep their layout. `(int)ptr` casts and struct layouts with 4-byte pointers (Actor) stay valid.

   This avoids 3SX's `uintptr_t` audit up front. A 64-bit build can come later, once structs are typed.

   Costs:
   - **Code pointers stored in data** (scene tables such as g_35e940, AI-VM op tables, callback fields) hold MIPS addresses. The runtime needs a MIPS-address -> host-function map, made from symbol_addrs.txt. Each indirect call goes through it, or the tables are patched at load from DATA-LAYOUT.md's known table ranges.
   - `__int128` does not exist on i386: give `ps2rt` a 16-byte struct type for those stores (`#ifndef TARGET_PS2`).
2. **Unmatched game functions**: take the `nonmatching/` attempt when `scripts/diffkind.py` calls it `register`-only, since those are semantically the same code. Every other row is flagged in a list and checked by statcheck first.
3. **Graphics**: KOF XI builds GIF packets in game code and kicks them through the SDK DMA calls (0x10cee0, 0x102810). So the first renderer is a **GIF/GS packet interpreter**: PACKED/REGLIST modes, sprites, triangles, textures/CLUT uploads, alpha, scissor. That gets a picture with no knowledge of each gfx_* function.

   Later, as 3SX did with flps2render, replace hot paths with direct calls at our gfx_* layer for widescreen and resolution. Check whether any path uploads VU1 microcode (VIF MSCAL). If so, that path needs either a VU1 interpreter or a rewrite at its caller.
4. **Sound**:
   - CRI ADX is the music and voice path (ADXF_*, 141 call sites into CRI). Implement the CRI API the game calls on top of an ADX decoder. 3SX's decoder shows the format but is AGPL; the format is public.
   - Sound effects need a check: the game may drive libsd/IOP directly (`snd_*`, 62 named functions).
   - SFD movies (Sofdec, MPEG-1 + ADX): skip or decode with a host MPEG-1 decoder.
5. **Files**: read the user's own ISO (libcdvd -> ISO 9660 reader, as 3SX reads AFS from the disc). Never ship assets.
6. **Frame step**: find the game's per-frame entry (the scene loop under `main` 0x1A1600 and `setSceneId`). Expose it as `step_frame()`, as 3SX's `Main_StepFrame`. Prerequisite for replays, statcheck and any later rollback.
7. **Network mode**: stub out (KDDI/DNAS servers are gone; CLAUDE.md: skip SSL/crypto/network code).

### Verification (statcheck for KOF XI)

- **Reference**: PCSX2 running our ISO.
  - Inputs: PCSX2 input recordings (`.p2m2`).
  - Per-frame state: PINE IPC memory reads, or a pnach hook that copies state to a ring buffer.
- **What to compare**: our structs make this easy. Per side and actor: HP, position, state/anim id, meters, guard crush, timer, round phase. Use the Actor members (include/actor.h), g_sides and g_settings. Store frames XOR+zero-run (as SCRD).
- **Port side**: a STATCHECK build replays the same inputs from the same start state and stops at the first differing field, printing the function that last wrote it (address-tagged watch list).
- **Unit-level variant, before a full port**: with the same-address arena, load a PCSX2 RAM snapshot, call one game function natively (e.g. one actor update), and compare RAM against PCSX2 one frame later. That tests the decomp C, and especially the nonmatching rows, without graphics or sound.

### Order of work

1. ps2rt arena + symbol placement + fn-pointer map; link all matched C plus register-only nonmatching C for x86-32, with every other symbol a trapping stub.
2. Unit-level statcheck harness on PCSX2 snapshots (logic only).
3. SDK shims: pad, file/ISO, memcard; frame step; headless replay.
4. GIF interpreter renderer; ADX audio.
5. Full statcheck over many recorded matches; then widescreen, 64-bit, netplay (GekkoNet, BSD-2).

## 6. Licences and reuse

- **The four studied repos are all AGPL-3.0.** Copying their code into this repo (or into a port) makes the combined work AGPL-3.0. That includes 3SX's renderer, SPU, ADX decoder, AFS reader and sdk_libpad2/libmc shims, and 3s-decomp's CRI sources and tools. Distributing it, or serving it over a network, then requires AGPL terms.
  - **This repo has no LICENSE file yet.** The decision is yours. Until then, use them as **reference only** (APIs, structure, formats, ideas; none of these are copyrightable) and write our own code.
- **`3s-decomp/include/mw_stdarg.h` is (c) Metrowerks**: neither AGPL code nor ours. Use the idea only (already done).
- **Permissive, reusable as-is with notice**:
  - Tools: mwccgap (MIT; already in use), decomp-permuter (MIT; in use), mipsmatch (BSD-3), decomp-toolkit (Apache-2.0).
  - Port libraries: psyz (MIT core, MPL-2.0 platform part; PSX SDK, so only its design is relevant to PS2), GekkoNet (BSD-2), SDL3 (zlib).
- **Not reusable**: anything from the games themselves (assets, the Metrowerks/Sony/CRI headers). The port must read the user's own disc, as 3SX requires.
