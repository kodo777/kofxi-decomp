# KOF XI native port: design proposal (2026-12-14)

Proposal only: no code yet. It builds on the first sketch in PRIOR-ART.md section 5, on the fnstat harness (PORT-STATCHECK.md)
and on the port rules of FLOAT-AUDIT.md. Every number below was measured on 2026-12-14 from the original ELF and the queue
(2835 of 3060 game functions matched, 76.1% of game bytes); the scripts are in section 11.

**Approach in one paragraph.** The decompiled game C runs natively, unchanged, in a 32-bit process that maps the PS2's EE RAM at its
original addresses. Below it, a platform layer reimplements the **Sony SDK and CRI APIs the game calls**. Graphics start as a GIF/GS
packet interpreter, sound as our own ADX decoder behind the CRI ADXT/ADXF API, and files come from the user's own disc image.
The game's frame loop stays as it is: the platform paces it at the PS2's vsync. Three levels of statcheck keep every step honest:
- the register census, on every build;
- fnstat, comparing single functions against PCSX2, including our library reimplementations;
- per-frame game state, compared against PCSX2 recordings.

---

## 1. The boundary: what game code calls

A census of every `jal` from game functions (all queue rows, matched or not) to code outside the game finds **236 library
functions, called from 1632 sites**. Indirect calls (73 `jalr` in 53 game functions) go through pointers and are covered in
section 4.

| Subsystem | Functions | Call sites | Game callers | Port strategy |
|---|---|---|---|---|
| libc (memcpy, memset, memmove, strcmp, strcpy, strlen, sprintf, printf, rand/srand, malloc) | 13 | 394 | 163 | reimplement (host libc, except rand/srand: PS2's exact LCG) |
| GS / libgraph (SyncV, SyncPath, SwapDBuffDc, SetDefDBuffDc, ResetGraph, SetDefLoadImage, ExecLoadImage, SyncVCallback) | 15 | 194 | 44 | reimplement: feeds the GS interpreter, owns frame pacing |
| soft float/double + int64 helpers (fptodp, dpmul, dpadd, dpdiv, litodp, dptoul, dptofp, __divdi3) | 10 | 169 | 25 | disappear: gcc emits native ops; the RZ+FTZ/DAZ rule (FLOAT-AUDIT.md) gives the PS2 results |
| network: gss lobby/CRS/sockets/netIF (KDDI online) | 58 | 158 | 89 | replace with stubs: "no network adapter" |
| CRI ADX: ADXT, ADXF (AFS), ADXM/SVM, cvFs, DVCI | 33 | 133 | 27 | reimplement the API on our ADX decoder and mixer |
| memory card (libmc: Init, Open, Read, Write, Close, GetDir, GetInfo, Sync, ...) | 11 | 133 | 32 | reimplement on host files (virtual cards) |
| VU0 math (libvu0: RotMatrixX/Y/Z, MulMatrix, ApplyMatrix, ...) | 16 | 109 | 15 | reimplement in C, checked against PCSX2 with fnstat |
| kernel syscalls (FlushCache x90, GetThreadId, ChangeThreadPriority, CreateThread, CreateSema, WaitSema) | 6 | 103 | 66 | no-ops (FlushCache, threads, semaphores; only the power-off thread uses threads) |
| stdio / kprintf | 3 | 43 | 31 | log |
| DMA / libdma (GetChan, Send, Initialize) | 4 | 42 | 40 | reimplement: a DMA chain walker in front of the GS interpreter |
| CD/DVD / libcdvd (Init, Read, Sync, DiskReady, GetError, Mmode, ReadClock) | 12 | 35 | 15 | reimplement on an ISO 9660 reader of the user's disc image |
| SIF/IOP (InitRpc, RebootIop, SyncIop, LoadModule) | 11 | 25 | 5 | no-ops reporting success (network/HDD modules: reported absent) |
| pad / libpad | 11 | 24 | 7 | reimplement on SDL3 input, same button-word layout |
| SPU2 / libsd RPC (sceSdRemote) | 2 | 19 | 1 | translate into mixer settings (master volume, effect); all 19 calls are in `snd_init` |
| network config (netcnfif) | 8 | 15 | 13 | stubs, as network |
| SDK pockets (DMA debug, timer read) and misc | 11 | 20 | 11 | case by case |
| libm (atanf) | 1 | 4 | 1 | port the PS2's own algorithm (FLOAT-AUDIT.md: not the host libm) |
| CRI SFD (movies) | 1 | 1 | 1 | stub: the disc has no movie files |

**Findings that shape the design:**
- **Only DMA channel 2 (GIF) is used.** `sceDmaGetChan` is called once, with channel 2 (`sys_main`). No VIF1 and no VU1 microcode, so
  no VU1 interpreter is needed. 28 game functions also poke the GIF channel's registers directly (`D2_CHCR` at 0x1000A000: kick and
  busy-wait).
- **VU0 macro mode appears in only five game functions**: 0x309740, 0x309CA0 and 0x309D70 (COP2 instructions; the last two are
  `skip` rows with no C), plus inline `asm` in a few more (6 source files have `asm`). Everything else uses libvu0 calls.
- **Sound is ADX only.** The IOP module table (`g_366440`, 16 entries) loads SIO2MAN, PADMAN, DEV9, ATAD, MCMAN, MCSERV, LIBSD, SDRDRV,
  CRI_ADXI and the network stack. The MIDI/synth modules on the disc (ezmidi, modhsyn, modmidi) are never loaded. Music, voices and
  effects all go through CRI ADXT: music streams from `data/zdx/kofxibgm.afs`, effects play from memory through `ADXT_StartMemIdx`.
  libsd is used only for `snd_init`'s master and effect settings.
- **No movies, no IPU.** The disc has no SFD/PSS files. The one SFD call is cleanup.
- **Timer 0** is set to BUSCLK/256 in `sys_main` (`T0_MODE = 0x83`) and read for `sys_getTimeMicros`.
- **The RNG is seeded from the clock**: `srand(sceCdReadClock word / 256)` in `sys_main`. The port must make this seed
  controllable (section 9).

---

## 2. What the platform layer provides

```
port/
  game/       src/*.c and nonmatching/*.c, compiled by the host gcc unchanged (no __MWERKS__), plus port/game/fix/*.c for
              the few functions that have no C (section 8)
  ps2rt/      the "same-address" runtime: EE RAM arena, ELF data load, symbol placement, code-pointer map, hardware-register
              page, trap handler (grows out of scripts/fnstat/rt/rt.c)
  sdk/        the Sony API on the host: libgraph, libdma, libvu0, libpad, libmc, libcdvd, libsd, kernel/SIF stubs, libc pieces
  cri/        the CRI API on the host: ADXT, ADXF/AFS, ADXM, cvFs/DVCI; SFD stub
  gs/         GIF/GS interpreter (section 6) and its renderers
  audio/      ADX decoder, voice mixer, SDL audio output
  platform/   SDL3 window, input, audio device, timing, ISO file access, save directory
  net/        stubs for gss/netcnfif ("no adapter")
  verify/     statcheck: PINE client, recordings, state comparer (reuses scripts/fnstat)
```

The game never sees SDL. It calls the same SDK/CRI functions it calls on the PS2, by the same names, which link to
`sdk/` and `cri/` instead of the asm. This is 3SX's layering (PRIOR-ART.md section 2), with one difference: we keep the game
C byte-for-byte the matching source rather than forking it.

**Reimplement vs replace.** The rule: reimplement at the SDK/CRI API whenever the game's own code builds the data (GS packets, pad
buffers, save images, AFS reads), because then the game logic stays untouched and statcheck can compare it. Replace higher up only
where the API is a protocol to hardware we do not have (network, IOP modules, SPU2 register writes, threads). No game function is
replaced in the first milestones. Later, hot drawing paths may get direct renderer calls at our `gfx_*` layer (widescreen, high
resolution), as 3SX did with flps2render. That is optional and comes after the first playable fight.

---

## 3. Frame loop and timing

`sys_main` (0x1A1600) is the whole frame loop and stays as it is:

```
for (;;) {
    do { pad_pollAll(); FUN_00343980(); } while (sys_checkSoftReset());
    frame counter++; time = sys_getTimeMicros();
    sys_updateFrame();                                   // all game logic: scenes, tasks, fight
    while (g_9be498) { sceGsSyncV(0); pad_pollAll(); }   // deliberate extra waits (slowdown)
    sceGsSyncV(0);                                       // vsync
    gfx_updateScreenOffset(); FlushCache(0) x2; sceGsSyncPath(0,0);
    sceGsSwapDBuffDc(...);                               // flip
    stage_drawFrame(); gfx_flushDrawQueue(); ... ;       // build and send this frame's GS packets
    g_frameB++;
}
```

**Timing model:**
- `sceGsSyncV` is the only pacing point. The platform's version does four things:
  1. runs the registered vsync callbacks (`sceGsSyncVCallback`: `sys_vsyncExitCallback`, `snd_vsyncCallback`) once, in registration
     order;
  2. services the CRI server (the ADXM threads on the PS2);
  3. presents the previous frame and pumps SDL events;
  4. sleeps to the next 59.94 Hz tick (NTSC; 640x448 interlaced, or 480p with the progressive combo).
- The game is lock-step with vsync: no delta time anywhere in the loop. A slow host frame means slow game time, never skipped logic,
  which is the property statcheck needs.
- **Timer 0** (`sys_getTimeMicros`, which reads T0 through a small SDK pocket) is derived from a **virtual clock**: frames ×
  16683 µs plus the time spent in the current frame, scaled to BUSCLK/256. The default is the wall clock. A statcheck build makes
  it a pure function of the frame number.
- **Asynchronous work** (CD reads, memory card, ADX loading) completes at a defined point: in the next `sceGsSyncV` by default, or
  after a configurable number of frames to imitate the PS2's load timing. This matters for statcheck (section 9).
- A `step_frame()` entry (one loop iteration callable from outside, needed for replays and later rollback) is **not** needed for the
  first milestones. When it is, it can be had without editing `sys_main`: run the game on its own fiber and switch back to the
  platform in `sceGsSyncV`. Splitting `sys_main` in the source is the alternative, but costs a PORT mark in a matched function.

---

## 4. Memory model: the PS2 address layout first

The fnstat harness already does this for single functions (`rt.c`). The port reuses it whole:

- **32-bit host** (`gcc -m32`, SSE2 float).
- **One arena** mapped `MAP_FIXED` at **0x00100000-0x01FFFFFF**, the 32 MB EE RAM. Scratchpad 0x70000000 (16 KB) mapped too.
  Host code and the host heap live at 0x40000000 and up (linker script), out of the game's way.
- **Load the ELF's one segment unchanged**: 0x00100000-0x004056FF from the file, BSS zeroed to 0x01DFBF80. All data and rodata,
  including tables no C defines yet, are then at their original addresses. The MIPS code bytes 0x100000-0x35A000 stay as
  read-only data, mapped non-executable (see the trap below).
- **Globals at their addresses**: every data symbol of `config/symbol_addrs.txt` is bound with `--defsym`, as fnstat does. Data
  defined in a C unit (rare: matched sources keep data in the asm data blocks) is placed by the same table or flagged.
- **Pointers stay 4 bytes**, so `Actor` (0x60C), the task structs, the loaded character resources (u16 offset tables, AI-VM.md)
  and the 209 files with pointer/int casts all keep working without the `uintptr_t` audit 3SX needed.
- **Heap**: the game's own allocators (pools at fixed addresses) and the libc `malloc` used at boot (`FUN_001265f8`, for the file list) run inside the arena; `malloc` gets an arena-backed host version.
- **Code pointers in data.** The data area holds **1851 words equal to a function start** (1000 to game functions, 851 to library
  functions, the latter mostly CRI internals), in 46 pages: scene tables, task callbacks, AI-VM and bullet script op tables. Natively
  compiled code that stores `&func` writes a host address, so only **static data** needs fixing. At load, a relocation list
  rewrites each such word to the host function's address. The list comes from `scripts/dataref.py`'s code-pointer runs plus the
  symbol map, and is reviewed once rather than scanned at run time, because an integer that happens to equal a code address
  must not be rewritten. The reverse map (host to MIPS address) serves the few places that compare pointers with constants, and the
  statcheck labels.
- **The trap** (also the coverage tool): the MIPS code range is mapped readable, not executable, and so is every library function
  with no host version. A jump into it (an unrewritten table entry, or a call to an unimplemented SDK function) faults. The
  handler then prints the MIPS address, its symbol name and the caller, and stops.
- **Hardware registers** (decided 2026-12-14: accessor macros, no fault handler). `include/ee_hw.h`: `EE_HW_R32(addr)` and
  `EE_HW_W32(addr, v)` with `D2_CHCR`, `T0_COUNT`, `T0_MODE`; under CodeWarrior they are the plain volatile access, natively
  calls to `ee_hw_read32` / `ee_hw_write32` in the platform layer, which emulates CHCR (STR reads idle once the DMA walker has run
  the chain) and Timer 0. A scan of the ELF finds 29 game functions that load or store through a `lui 0x1000/0x1001/0x1200` base:
  the 8 matched ones (7 GIF CHCR polls, `sys_main`'s Timer 0) are converted (make verify: byte-identical; the four that used the
  absolute symbol `g_1000a000` match with the literal form too); the 21 unmatched ones (13 parked, 7 deferred, 1 failed; all CHCR
  polls) take the macros when they match. A DMA *start* goes
  through the SDK (`sceDmaSend`-style library calls), which the platform layer reimplements, so no write needs trapping.
- **64-bit build: later.** It needs typed pointer members everywhere (or 32-bit handles in structs), so it comes after the
  struct recovery is complete and statcheck can prove each step.

---

## 5. Unmatched game functions in the port

225 game functions are not matched (130 parked, 63 deferred, 7 failed, 4 skip, 2 asm-only, 1 blocked, 1 gcc-unit). All 203 saved
attempts in `nonmatching/` compile (checked today, after fixing 0x19BA00).

| Kind | Rows | Port use |
|---|---|---|
| attempt differs only in register allocation (`diffkind` register) | 33 parked | same code semantically: use as is |
| attempt with structural differences | ~160 | use, but each must pass fnstat against PCSX2 before it is trusted; a list of unverified ones is printed at startup |
| no C at all: 0x14E3F0 (7856 B, sound/scene), 0x134970 (2864 B, character select), 0x13B010 (blocked on splat, attempt at 82%) | 3 | write functional (non-matching) C first: these are reached at boot / char select |
| VU0 macro-mode asm: 0x309CA0, 0x309D70 (`skip`), 0x309740 (COP2 in matched C) | 3 | C versions in `port/game/fix/`, verified by fnstat |
| asm-only: 0x1A0560 (halt stub), 0x309E80 | 2 | trivial C in `port/game/fix/` |
| gcc-unit 0x20ED00 | 1 | network library, stubbed |

Matching continues independently. A row that gets matched simply replaces its attempt in the port build.

---

## 6. Graphics: GIF/GS packet interpreter first

The game builds GS packets itself and sends them through `sceDmaSend` on channel 2, `sceGsExecLoadImage` and the direct `D2_CHCR`
kicks. So the first renderer interprets exactly what the PS2's GS receives, and needs no knowledge of the 134 named `gfx_*` functions:

1. **DMA walker**: source-chain tags (`cnt`, `next`, `ref`, `refe`, `call`/`ret`, `end`; 0x70000000 in the packets is an `end` tag,
   not the scratchpad), with QWC and addresses read from the arena.
2. **GIF**: PACKED, REGLIST and IMAGE modes, the A+D path, EOP.
3. **GS state**: PRIM, RGBAQ, ST/UV, XYZ2/XYZF2 with vertex kick, TEX0/TEX1/TEX2 and CLUT loading (PSMT4/PSMT8, CSM1), ALPHA, TEST,
   ZBUF, FRAME, SCISSOR, XYOFFSET, PRMODECONT, BITBLTBUF/TRXPOS/TRXREG/TRXDIR, plus the privileged display registers set through
   `sceGsPutDispEnv`/`sceGsSetDefDBuffDc` (PMODE, DISPFB, DISPLAY).
4. **GS local memory**: 4 MB, with the real page/block swizzle for PSMCT32/16, PSMT8 and PSMT4, so textures uploaded in one format
   and read in another behave as on the PS2.
5. **Renderer, first**: a software rasterizer at the native 640x448. KOF XI is 2D sprites and a few 3D background layers, so a CPU
   rasterizer is fast enough, it is exact, and it is the reference for anything later.
6. **Renderer, later**: a GPU backend (SDL_GPU) behind the same interpreter, then optional high-level hooks for widescreen and
   resolution.

The interpreter's input stream is also a test artefact. A frame's packets can be dumped and replayed, and compared with PCSX2's
GS dump of the same frame (section 9).

---

## 7. Sound: CRI ADX on our decoder

- **API**: implement the CRI functions the game calls (33, from the census): `ADXT_Create/Destroy`, `ADXT_StartAfs`,
  `ADXT_StartMemIdx`, `ADXT_Stop`, `ADXT_GetStat`, `ADXT_SetOutVol/GetOutVol`, `ADXT_SetOutPan/GetOutPan`, `ADXT_SetOutBalance`,
  `ADXT_Pause`, `ADXT_GetTime`, `ADXT_SetReloadSct`, `ADXF_*` (AFS partition load, open, read, status), `ADXM_*`/SVM setup, and
  `cvFsAddDev`/`dvCiLoadDirInfo` for the file list (`zdx\0flistht.dir`). Same handle and status semantics, so `snd_*` game code
  runs unchanged.
- **Decoder**: our own ADX decoder (the format is public: 4-bit ADPCM with per-block scale and two prediction coefficients, looping
  by sample offsets in the header). 3SX's decoder is AGPL: read for reference only (PRIOR-ART.md section 6).
- **Mixer**: one voice per ADXT handle, stereo pan and volume in the ADX units the game passes, 48 kHz output through SDL3 audio.
  `snd_init`'s 19 `sceSdRemote` calls (master volume 0x3FFF, effect mode and depth) become mixer master gain and an optional
  reverb, which is off until checked against PCSX2 audio.
- **Timing**: the CRI server runs once per `sceGsSyncV`, as ADXM's vsync-driven threads do on the PS2. `ADXT_GetTime` (used for
  music sync, if any) comes from the mixer's sample counter.

---

## 8. How PORT_FIX / PORT_UNINIT and the other marks plug in

`include/port.h` is the one switch between the two builds. Under CodeWarrior (`__MWERKS__`) every mark is empty, so the
matched bytes cannot change. The port build is simply "not `__MWERKS__`":

| Mark | Uses today | Native effect |
|---|---|---|
| `PORT_RETURN(x)` | 4 | the value the PS2 leaves in v0 for a stub whose caller reads it |
| `PORT_ONLY(x)` | 10 | an argument/keyword only the port has (e.g. `PORT_ONLY(return)` where a caller reads v0) |
| `PORT_TYPE(t)` | 1 | a real return type where the original is void but its callers read v0 |
| `PORT_FIX(...)` | 3 | statements only the port runs (e.g. setting `port_regT0`) |
| `PORT_UNINIT(x)` | 9 | the PS2's value for a local read uninitialized on some path (0 for an impossible path) |

Additions the port will need, all following the same rule (empty under CodeWarrior, a comment saying what the PS2 does):
- **`__int128`** (16 files, GS packet qwords): the 16-byte struct from fnstat's `prelude.h`, natively.
- **Inline `asm`** (6 files) and **COP2**: C versions natively. In the matched file, `#ifdef __MWERKS__ asm ... #else C #endif`
  if the block is small; a separate `port/game/fix/` function otherwise.
- **Hardware access**: the trap page first (section 4); `EE_HW32` only if we choose option (b).

The census (`scripts/passthrough_census.py --check`, now on every test-batch run) keeps this honest. Every MIPS-register dependency
in the C (an undeclared argument read, a void result used, a short call, an uninitialized local) must be a real parameter or return,
a PORT mark, or a reviewed entry in `config/passthrough_known.tsv`. A new finding fails the check, so the port cannot silently
inherit a register the host does not have.

---

## 9. Statcheck: keeping every step honest

Three levels, each already started or a direct extension of what exists:

1. **Static (every build)**: the pass-through census (above), `check_nonmatching.py` (every attempt compiles), and a link-time
   report of every library function still trapped. That report is the port's coverage number, like the decomp's match percentage.
2. **Function level (fnstat, PORT-STATCHECK.md)**: one function runs natively on PCSX2's RAM at the moment the game calls it, and the
   memory it writes is compared. Uses in the port:
   - every **structural `nonmatching/` attempt** the port uses gets a MATCH before it leaves the "unverified" list;
   - every **reimplemented library function with game-visible results** (libvu0 matrix ops, rand/srand, atanf, the soft-double
     paths, ADXT status/volume conversions) is checked the same way. Hook the *original* library function in PCSX2 and run ours on
     the captured arguments and memory. This is how we know `sdk/` reproduces the PS2 and not our reading of a manual;
   - the float rule (RZ + FTZ/DAZ) is already validated this way (`rand_unitFloat`, 55 MATCH after the harness fixes).
3. **Frame level (the 3SX method)**: a PCSX2 input recording (`.p2m2`) of a fight, plus a per-frame capture of game state over PINE:
   Actor members, `g_sides`, timer and round phase, RNG state, meters. The port replays the same inputs and stops at the first
   differing field, naming the function that last wrote it (address-tagged watch list).

   Two prerequisites:
   - **Same start state**: start both from a PCSX2 save state taken in a loaded fight (the port loads the RAM image into its arena),
     not from boot, so CD load timing cannot shift frames.
   - **Determinism**: a fixed RNG seed (the clock seed of section 1 is replaced by the recorded value), the virtual Timer 0, and
     asynchronous work completing at fixed frames.

   Graphics get their own check: the interpreter's output for a dumped frame against PCSX2's **software** GS renderer for the same
   frame (the hardware renderers differ by design).

The order of trust is always the same: a new piece (a library reimplementation, an unverified attempt, a renderer feature) is not
used by the next milestone until its level-2 or level-3 check passes.

---

## 10. Milestones

**M0: links and starts (no graphics).**
- **Work**: ps2rt arena, ELF data load, `--defsym` globals, the code-pointer relocation list and trap; all game C plus the
  `nonmatching/` attempts plus `port/game/fix/` built for x86-32; every library function a trapping stub; IOP/SIF/kernel no-ops.
- **Done when**: `sys_main` runs headless into the frame loop, and the trap report lists the next library functions needed.

**M1: first boot to title screen.**
- **Work**: libgraph/libdma, the DMA walker and GIF/GS interpreter with the software renderer; libcdvd on the ISO; cvFs/ADXF file
  access (sound may be silent: `ADXT_*` accepted, no output); libpad on SDL3; libmc reporting "no card"; vsync pacing.
- **Done when**:
  - the boot logos and title screen appear and the attract loop (FINDINGS.md) cycles for 10 minutes without a trap;
  - the title frame's GS output matches PCSX2's software renderer;
  - fnstat MATCH for every library function used on that path that has game-visible results.

**M2: menus, sound and saves.**
- **Work**: the ADX decoder and mixer (music from `kofxibgm.afs`, voices, effects), `snd_init`'s mixer settings, libmc on virtual
  cards (the 0x295B8-byte save image unchanged), options, the character-select path (0x134970 needs functional C).
- **Done when**: a new save written by the port loads in PCSX2 and the reverse; character select works for all modes in the menu.

**M3: first playable fight.**
- **Work**: arcade 1P against the CPU to a KO: stage backgrounds (libvu0 and the VU0 asm functions, verified), the HUD, the AI-VM,
  and the remaining trapped calls on that path.
- **Done when**: frame-level statcheck on a recorded PCSX2 fight (a save state in a loaded fight, the same inputs) matches for every
  frame to the KO; a human-played fight at full speed.

**M4 and later (this repo).** Statcheck over many recordings and all modes, and the faithful-port work that keeps it exact
(PS2-exact floats: docs/PORT.md 'Exact floats'). GPU renderer, widescreen/resolution, `step_frame` and rollback netplay are PC
Edition features (decision 13), built on the hook points this repo leaves.

---

## 11. Sources of the numbers

- Census of library calls, syscall stubs, hardware addresses and code pointers in data: an inline script over the ELF and
  docs/QUEUE.md (2026-12-14; to be added as `scripts/portcensus.py` with the first port code, so the table above can be regenerated).
- IOP module table: `g_366440` (0x366440, 84-byte entries, path + state). Frame loop: `src/fun_001a1550.c` (`sys_main`,
  `file_initFileSystem`). Sound init: `src/fun_0014c2e0.c` (`snd_init`). Timer: `src/fun_0019f600.c` (`sys_getTimeMicros`).
- Disc listing: analysis/notes/disc-files.txt (no SFD/PSS; one AFS, `data/zdx/kofxibgm.afs`).

---

## 12. Decisions (answered 2026-12-19; the questions of 2026-12-14 are kept in git history)

1. **Licence and home**: private. The port lives in this repo under `port/` and shares `src/`; the licence is decided later.
2. **32-bit host** (2026-12-14): `-m32`; glibc-devel.i686 and SDL3-devel.i686 3.4.20 are installed.
3. **Hardware registers** (2026-12-14): accessor macros, no fault handler (section 4; `include/ee_hw.h`).
4. **Unverified attempts**: structural `nonmatching/` attempts may run in the port with the startup flag, each only once it passes
   fnstat. Register-only attempts run as they are (section 5).
5. **Reference platform**: PCSX2 everywhere. A real Japanese PS2 (FreeMcBoot / wLaunchELF) can run small test ELFs for the
   FLOAT-AUDIT.md edge cases when one is needed.
6. **Network**: stubbed so the menu reaches its "no adapter" error path (the entries stay).
7. **HDD**: reported absent. *Assumption to confirm later*: ATAD.IRX and `g_9e97b0` serve only the network setup, and the game has
   no HDD install or cache feature.
8. **Saves**: the PS2 save image format is kept byte-for-byte (0x295B8 bytes), so saves move to and from real cards.
9. **Renderer**: CPU software renderer first (the reference), GPU backend later (section 6).
10. **Disc image** (M0): read in place from the path in the gitignored `port/local.cfg` (`iso = /path/kofxi.iso`), sha1 checked at
    startup (5df730fae1e8f13294cd497f2b0939497038033e), never copied or extracted into the repo.
11. **Code-pointer relocations** (M0): `scripts/portcensus.py` classifies the 1851 code-pointer words; only the ambiguous ones are
    listed for review, and the boot-state comparison catches mistakes.
12. **Later goal, no work yet: a shiftable build** (noted 2026-12-22, after Snowboard Kids 2's SHIFTABILITY work): the matching build
    still links correctly when code or data moves, because every reference is a symbol or relocation rather than a fixed address
    (data tables with code or data pointers, the `D_`/`s_` labels splat emits, hard-coded addresses in the C). It needs the same
    pointer classification as the port's code-pointer relocations (item 11, scripts/portcensus.py) applied to the data segments too,
    plus a test that inserts padding and checks the build still runs. Prerequisite for modding and for matched-C changes that move
    code; not needed for the port, which already runs with its own layout.
13. **Roadmap** (2026-12-28): this repo is the faithful edition: the matching decompilation and a PS2-exact port. Its milestones
    are M1, M2 (audio) and M3 (frame-exact fights against the PS2). Afterwards a separate **PC Edition** repo (UI, quality of
    life, balance, netplay) is built on this one as its upstream. Consequences for this repo:
    - **No PC Edition features here**: no new UI, options the original lacks, balance changes, netplay or rollback.
    - **Clean hook points**: where a port design choice comes up, prefer the option that leaves a clean seam for the PC Edition
      without touching matched C. The seams are input (the libpad layer), menus (scene and menu entry points as the original
      calls them), rendering options (the GS/renderer backend behind the GIF/GS interpreter) and state save/restore for rollback
      (all game state in the arena, scratchpad and GS memory, plus platform state that can be listed and serialised; nothing
      hidden in host statics that a snapshot would miss).
    - The matched C in src/ stays as matched. Port-side behaviour lives in port/ (platform, ps2rt, sdk), as now.
