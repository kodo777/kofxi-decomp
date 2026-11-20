# Progress log

## 2026-10-28 — Phase 1 (calibration planning)
- Created docs/INVENTORY.md, scripts/inventory.py, scripts/calibrate.py, .gitignore (analysis/, ELF/ISO, build output, tools/compilers/* ignored).
- Finding: the library strings show `GCC2096 SCE3020`. Sony/CRI/OpenSSL code is probably GCC-built, so only game code is a CW candidate. This needs verification from the instructions.
- Decision: SSL/crypto/network ranges are classified only. They are excluded from calibration per CLAUDE.md unless the user asks.
- Blockers: no MIPS disassembler and no wibo on the host; compilers not yet in tools/compilers/. Nothing has been compiled or compared. No match has been claimed.

## 2026-10-28 — Phase 1b (compilers, calibration, estimate)
- Downloaded wibo 1.2.0 (i686) and all 23 `mwcps2-*` builds from decompme/compilers `values.yaml` plus 3 extra mwcps2 builds that share `ps2_compilers.tar.xz` (26 total). Details, versions and sha256 in docs/TOOLS.md. No missing-DLL failures.
- Created `.venv` with rabbitizer and spimdisasm (not used yet). Disassembly is done with `mips64-linux-gnu-objdump -EL -m mips:5900` via `scripts/dis.py`.
- Calibration sweep: 26 builds x 15 opt levels x 3 functions (`calib/`, `scripts/calibrate.py`). Result: 3.0.1 builds b119, b145, b151, b198, b205 match all three at -O3/-O4 (relocations masked); everything else fails. `.comment` 2.4.1.01 is not the compiler. Two sub-groups {119,145,151} and {198,205} differ on a richer probe. See docs/CALIBRATION.md. Needs `-sdatathreshold 0`.
- Learned: Ghidra's statement order for `setSceneId` is not source order (store scheduling).
- Inventory improved with codegen fingerprint + HMM + call graph. Estimate about 3,000 game functions (range 2.7k-3.5k), about 0.9 MB. See docs/INVENTORY.md (Update 2).
- docs/BUILD-DESIGN.md: mwccgap verified from its README (PSP-oriented, PS2 unconfirmed); metrowrap unverified.
- Nothing committed. No claim of byte-identical matching beyond the object-level, relocation-masked comparison of three functions.

## 2026-10-28 — Auto-commit setup
- CLAUDE.md: added the auto-commit rule (commit after verified milestones, specific paths only, `wip:` label for unverified work, never push).
- .claude/settings.json: `git add` and `git commit` are allowed without prompting. `git push`, reset, rebase, `--amend`, `--no-verify`, clean, restore and similar still prompt (`ask`).
- scripts/hooks/pre-commit (symlinked into .git/hooks): rejects the ELF/ISO, anything under analysis/ or tools/compilers/ (except .gitkeep), `*.s`/`*.bin`/`*.asm`, build/out, and any staged file whose content starts with the ELF magic. Tested against synthetic staged files; it rejects all of them and passes a clean commit.
- First commit made with the work so far. Still no byte-identical match claimed.

## 2026-10-28 — Phase 1c (second calibration round, mwccgap)
- Added 4 calibration functions (calib/): FUN_0031ff10 (array init + search loop), FUN_0014d580 (switch + jump table), FUN_001541c0 (FP loop), FUN_00163500 (struct copies). All four now match under b198 `-O4,p` after source iteration (tips in docs/MATCHING-TIPS.md).
- Full sweep (26 builds x 15 opts x 7 functions): only 3.0.1 b198 and b205, at `-O3,p` / `-O4,p`, match all seven. b119/b145/b151 are out (they matched the first three but not the new ones).
- Decision: equivalence group {b198, b205} x {-O3,p, -O4,p}. Default = mwcps2-3.0.1b198-051011 with `-O4,p -sdatathreshold 0 -lang c`. Revisit only if a later function separates them.
- mwccgap cloned (commit 147598b) and proven on PS2: five asm/C mixes of three functions give objects identical to plain C, and an unmasked "ideal link" against the ELF passes. Needed `-mabi=eabi`, numeric registers, `objdump -M no-aliases`. Pitfalls recorded (swapped arg order deletes the source; reads stdin).
- socom2-decomp README read (first 200 KB of 228 KB): per-function scoring, no INCLUDE_ASM seen. Comparison in docs/BUILD-DESIGN.md. Recommendation: per-function scoring while matching, mwccgap for the final link.
- Open: jump-table/rodata asm, whole-image link, splat segments. The game-pocket and 544-function reviews are deferred until the splat segments are defined (user decision).
- Committed: scripts, docs, calib sources, .gitignore. CLAUDE.md left untracked (user file).

## 2026-10-28 — mwccgap jump-table round trip
- asmgen `--jumptable`, linkcheck `--rodata`, gaptest cases `sw-asm`/`sw-c`: FUN_0014d580 (switch + 44-byte table) built through mwccgap as asm+rodata and as plain C; both match the ELF byte for byte after ideal link (function and table). Verified by `python3 -I scripts/gaptest.py` (7 cases, all pass).
- Other session's commit 88b52f9 had already committed the earlier files; this commit adds the jump-table work on top.

## 2026-10-28 — splat skeleton, all-asm image is byte-identical
- `config/splat.yaml`: coarse segments sdk 0x100000, game1 0x12EF50, libs 0x1A8250, game2 0x2FDFF0, data 0x358400-0x4056FF (rodata+data not yet split), bss 0x405700 (size 0x19F6880), plus the ELF header (0x100 B) and trailer (0x1D8 B) as `bin` segments. Boundaries must be 16-byte-aligned function starts: GNU as aligns each .text to 16, and a boundary at 0x1A81E8 gave 8 bytes of padding and a shifted image.
- `make split && make && make verify`: sha256 of the rebuilt file == original (ab4aa3eb...ebe4bd). 20 instructions that GNU as rejects (data in code: lld/sc/swc2/ldc1...) are patched to `.word` by `scripts/fix_asm.py`; nothing else needed patching. Header and trailer come from the original via splat's `bin` extraction (assets/, git-ignored).
- Assembler ABI: splat's output uses o32 register names ($t4..$t7), so it needs `-mabi=o64` (64-bit GPRs, o32 names); `-mabi=eabi` rejects `$t4`.

## 2026-10-28 — wrapper and C swap-in, image still byte-identical
- `scripts/gap.sh` rewritten (order BUILD IN.c OUT.o; refuses source-looking outputs; stdin from /dev/null; timeout). gaptest 7/7 on b198 and b205 with `-mabi=o64`. Commit d816dac.
- `src/` holds the three decompiled functions (setSceneId, FUN_00329670, FUN_0014d580). Built with b198 `-O4,p -sdatathreshold 0` and placed by splat `c` subsegments; `make verify` says the image is byte-identical (sha256 ab4aa3eb...ebe4bd). Breaking one constant makes it fail, restored makes it pass.
- Lessons in docs/BUILD-DESIGN.md and docs/MATCHING-TIPS.md. Open: INCLUDE_ASM inside the real link, rodata/data split, finer segments, the deferred reviews.

## 2026-10-28 — duplicate-symbol test
- Added scene_next (0x156340-0x15638F) as a three-function C file; matched on the first try (scene_setNext, FUN_00156350, FUN_00156380). `scripts/duptest.py` links all 8 asm/C mixes into the full image: all byte-identical, the duplicate undefined symbol is harmless for GNU ld. Matched functions in `src/`: 6.

## 2026-10-28 — rodata/data boundary
- `scripts/dataref.py` classifies code references into 0x358400-0x4056FF. Writable data clusters in 0x358400-0x3D46FF; strings dominate from 0x3D8400; 5 stray write targets above (genuine, so the layout is not two clean blocks). Estimate: `.data` 0x358400-0x3D46FF, `.rodata` 0x3D4700-0x4056FF (docs/DATA-LAYOUT.md).
- Rodata is a real segment (`rodatabin`), C `.rodata` is no longer renamed, `section_order` is `.text .data .rodata .bss`. `make verify`: byte-identical.

## 2026-10-28 — alignment-based classification, pocket and 544 reviews, refined segments
- New exact evidence: CodeWarrior functions start at 0 mod 16, the GCC libraries at 0/8 mod 16 (50/50). 8 mod 16 => library; `syscall` => library. Added to the HMM and as hard rules (scripts/segment.py, scripts/classify.py).
- Pocket review done: 19 small game runs -> library (60 of them were libkernl syscall stubs), 6 library runs -> game incl. 0x16B8D0 (88 functions, 20 KB). The "544" list shrinks to 81 (not promoted). Result: 2,751 game functions, 878,912 of 2,458,616 code bytes (35.7%). Details: docs/CLASSIFICATION.md.
- config/splat.yaml is now generated (config/splat.base.yaml + config/cfiles.tsv + classifier runs): 38 code segments (game runs chunked at ~48 KB, no real file boundaries yet) + 4 C units. `make verify`: byte-identical.
- Makefile: implicit rules disabled (`MAKEFLAGS += -r`): a stray prerequisite made make try to "rebuild" analysis/work/SLPS_256.60 from the .c export with cc; it failed on an option and the ELF is unchanged (sha256 re-checked).

## 2026-10-28 — progress target and objdiff config
- `make progress`: 6 / 2751 game functions, 592 / 878,912 bytes (0.07%). Negative test OK. `make objdiff-targets` builds build/target/*.o and objdiff.json (unvalidated: objdiff not installed; asking before downloading).
- match: FUN_001a0660 (0x1A0660) = scene 5 init (FUN_00155a10, FUN_0014d1f0, FUN_0031e7f0(0,0,0), setSceneId(5), scene_change(FUN_001a06c0, p)); matched first try.

## 2026-10-29 — matching loop, objdiff, first scene functions
- objdiff-cli 3.8.3 installed and validated (R5900 `lq sq pnor mfhi1 madd paddw mtsa div1` decode identically to objdump). docs/TOOLS.md.
- docs/QUEUE.md (scripts/gen_queue.py): 2,751 game functions, scene tier 33 + callees 124, then leaves, then the rest by size. scripts/fn.py drives start/check/done/fail. `.claude/skills/match-function`.
- Headless `claude -p` test: matched FUN_001a0660 on its own (needs `--allowedTools`, see docs/HEADLESS.md).
- Interactive run, 10 more scene functions matched: FUN_00163b80, 001a0700, 0017bb20, 0017b4e0, 0017b6b0, 00306d50 (3 attempts: scheduler order), 0032fc40, 0032fba0, 0032faf0, 00130000. Progress 17 / 2751 functions, 2,352 / 878,912 bytes. Patterns in docs/MATCHING-TIPS.md.
- Not done: m2c (not installed, needs permission); names are still FUN_xxxxxxxx (purposes known only as "scene N init").
- scene_AttractDemoFight (0x30D6C0) matched first try: setSceneId(0x102), setNext(scene_AttractRanking), label s_4035f8, timer g_9bda38=1200.
- Batch run 1 (scripts/batch.sh): matched scene_AttractDemoFight (0x30D6C0) unattended, then stopped on a dirty tree (regenerated symbol_addrs; batch.sh now commits it).
  Run 2 exposed two bugs in fn.py, found because the agent stopped and reported instead of working around them: `fail` truncated cfiles.tsv before reading it (now reads first, refuses an almost empty result), and
  `start --rodata 0 0` was accepted (now validated). State restored from HEAD, 18 / 2751 verified, fail path re-tested (stub unit dropped, image MATCH).
- match: scene_AttractLeaderSel (0x1346C0) in 1 attempt; task_create takes a 5th arg (t0 = 0) that m2c omitted, check call arg count against `move t0,zero`.
- scene_Id202_B (0x306EC0) matched: variant of scene_Id202_A; picks next scene via g_9e9718 / FUN_002fd280.
- scene_CharaSelect (0x130EE0) matched first try; scene setup, sets id 0x301, next=scene_LeaderSelect, task 0x131170 (name s_3dc4e0).
- scene_LeaderSelect (0x134850) matched first try: sets scene 0x302, skips to scene_GamePlay if FUN_001347f0() nonzero.
- scene_GamDemo (0x328E10) matched: sets scene 0x306, creates task 0x328F50 (name s_4043d0), next scene 0x328EB0; globals 0x1DCF058/0x1DCF060 cleared.
- Wrong `m2c` package audit: PyPI `m2c` 0.4.7 (yangbinnnn, 2018) is a pure-Python wheel (no setup.py, so no install-time code) of a Go/swagger code generator; its wheel is still in pip's cache and was read:
  it only reads/writes `.m2c`/`.env` in the working directory and calls gofmt/git/tar for Go projects. It ran twice (`m2c --help`, `python -m m2c --help`) from the repo root with no `.m2c`/`.env`, so it only printed 3 lines / an
  "init first" message; no network, no file writes (no `.m2c`/`.env` in the repo). Removed with psutil/watchdog/pyyaml; pyyaml 6.0.3 reinstalled (splat needs it). `.venv` now holds the real m2c (matt-kempster, commit c632946), PyYAML, no psutil/watchdog.
- scripts/duptest.py generates its own per-function asm (build/duptest/asm via asmgen.py), restores src/scene_next.c in a `finally`, exits non-zero on any difference. All 8 mixes IDENTICAL without any splat asm present.
- Planned: scene_Id300 parked (idea: model 0x92F338-0x92F364 as a struct with bitfield flags at 0x92F364); struct-recovery pass after the scene-callee tier (include/ headers, `make verify` after each step).
- scene_Id307_E (0x328C70) matched first try; same shape as 307_D, scene_change target is FUN_00328d00.
- scene_Id30c (0x17BF20) matched: setSceneId(0x30C) init, setNext(0x19D740), change(0x17BFA0)
- match: FUN_0014d1f0 (0x14D1F0) = loop over 14 slots (stride 0x4180 at 0x415DC0) calling FUN_001b9280/FUN_0014ca70 unless id&0xFFF in {0x125,0x126,0x13E}, then clears flags; struct with pad sized to stride; matched on 2nd check.
- match: FUN_001558c0 (0x1558C0) = common scene-entry reset: calls FUN_0031e7f0(0,0,0), 155a10, 14cc60, 14d1f0, 197f80, 19f540, clears bytes 9BD9A8/9BD3A8, sets ints 3663C0/3663C8 = -1, tail FUN_00303640; matched first try.
- match: task_create (0x155B50) = alloc 0x34-byte Task (156000), optional zeroed buffer (156070/19f590), name copy 15 bytes, append to per-id (<256) list head/tail at 9AFFD0; matched on 4th check (assign allocs inside the if condition, declare buf after head/tail, f20=0 before the name-copy call so it fills the delay slot).
- match: FUN_001a0d40 (0x1A0D40) = loops slots 0..3, for each bit set in g_9bdb08 calls FUN_0019ffc0(slot) and clears the bit; matched first try.
- match: FUN_00134660 (0x134660) = for 4 players (stride 0x248 at 9BDB50) copies bit 1 of byte +0x50 into byte array 4158A0; matched on 3rd check: do-while with `i = 0; p = ..; q = ..;` assigned in that order (declaring pointers with initialisers gave the wrong lui/addiu scheduling).
- FUN_00197f80 (0x197F80): frees 32 pointers at 0x9BD3B0 via FUN_001b04a0, calls FUN_00197ff0, clears 0x9BD3A0. Matched first try.
- match: FUN_001a0430 (0x1A0430) = for slots 0..3 clears bytes at 0x9BDAC0/0x9BDAB8/0x9BDA90 then calls FUN_001a0400(slot); matched first try with a plain for loop.
- match: FUN_001a0910 (0x1A0910) = latches 9BDB10 into 9BDB00, clears 9BDAF8/9BDB10/9BDAE8/9BDB08, then clears byte +0xA of each of g_9bdaa0 slots (stride 0x248 at 9BDB50; compiler unrolls x8). Plain for loop; 2nd check: store order in source must be b10,af8,b08,ae8.
- match: FUN_0014cc60 (0x14CC60) = calls FUN_001ba088(g_8fe4c0,-999) and FUN_001bb010(g_8fe4c0,1), then sets bytes 415CE8=0, 35E058=35E068=0xFF. Matched first try (u8 globals).
- match: FUN_00301fd0 (0x301FD0) = fills 13 bytes at 1CB0C70 with 0xFF (6-byte body x2 then trailing store). for-loops with constant trip count get fully unrolled; a do-while with pointer p+=6 and separate i+=6 (i<7) keeps the loop. 4 attempts.
- match: FUN_0019f320 (0x19F320) = empty no-op stub taking (int,int,char*); prototype in symbols.h must be reused in the definition. 1 attempt.
- 0x19F120 rand_unitFloat: (float)(rand()%1000000)/1000000.0; soft-float runtime fptodp/dpdiv/dptofp at 0x1224C0/0x122C28/0x123048 (linker names reveal them).
- 0x1A49D0 pool_allocSlot9eb900: first free slot (word +12 == 0) in 400x20-byte pool at g_9eb900; on full does *(int*)1 = 1 (deliberate crash). Matched as int* loop.
- 0x1A5870 FUN_001a5870 matched: clears g_9eb7f8 and two 20-int arrays (g_9eb800/g_9eb850); CW unrolls plain loop x5.
- 0x1A4DB0 pool_freeBlockCoalesce: finds node by key (+8) in list g_9eb8f0, marks free (+12=0 via used=1 then merges) and coalesces with prev/next free nodes (size +16). Matched with plain for(;n;n=n->next) + return; do-while/pre-check variants gave wrong delay slots.
- 0x339E90 FUN_00339e90: calls FUN_003396f0 twice (this, this+0x48) with string pairs selected by flag; matched first try.
- 0x171AD0 FUN_00171ad0 matched: zeroes 12 halfwords (skipping +0xC) of slot i in array D_9B48C0, stride 0x22E; plain struct-pointer stores matched first try.
- 0x14CEF0 FUN_0014cef0 matched: returns 0xff if slot (g_415dc0, stride 0x4180) byte 0 is set, else the unmasked arg; param must be int (index uses a & 0xff).
- 0x19FE60 FUN_0019fe60 matched: zeroes 6 x 3 halfwords at slot(g_9bdb50, stride 0x248)+0x1ac; needed manual 5x-unrolled do-while with char* p += 30 and Slot* cast per iteration, then remainder v[i].

## 2026-10-29 scene and mode names (from analysis/notes/scene-observations.md)
Renamed via `fn.py rename`: scene_ReturnToTitle (0x2, likely), scene_GameOverExit (0x5), scene_TitleToDemo (0x8), scene_AttractTitle (0x100), scene_TitleMenu (0x201), scene_MainMenu_A..F (0x202), scene_ModeSetup (0x300, was Id300), scene_CharaSelect, scene_Continue (0x304, likely), scene_GameOver (0x306, likely), scene_WinQuote_A/B (0x308, likely), scene_NameEntry (0x30C). 0x9E9780 is now g_gameMode with enum GameMode in include/gamemode.h (Makefile gets `-i include`); matched code uses GM_* constants. 0x006, 0x200, 0x305, 0x307 stay unnamed (see Still unknown in the notes). make verify MATCH; gaptest and duptest pass (calib names updated).

## 2026-10-29 struct recovery: settings block 0x92F358 (include/settings.h)
- `Settings g_settings` at 0x92F358 (14 bytes, size column 0xE in calib/symbols.tsv): optB/optA (copies of g_9cb272/g_9cb271 at init), playStyle (0x35A: 0 arcade/practice, 1 single, 2 team, 3 endless), opt0/opt3/opt4 (copies of g_9cb270/273/274 per mode), b06..b0b, flags (0x364, SETF_0..SETF_6 masks), b0d. Layout from the init function FUN_001549b0.
- Base is 0x92F358, not 0x92F338: 0x92F338/340/348/350 are 8 apart like every separately declared CW bss global; they stay scalars (g_92f338, g_92f340, g_92f348, D_0092F350).
- Bitfields rejected: CW emits dsll32/dsrl32 extraction and and/or merges; the original has andi/ori masks (tested on scene_CntDemoB, 97.3% with a bitfield vs MATCH with `& SETF_3`). Tip added.
- Switched: scene_CntDemoB (flags & SETF_3), scene_AttractLeaderSel (playStyle/opt0/opt3), scene_TitleToDemo (b08). Each checked with fn.py check: MATCH and objdiff 100%. Nonmatching attempts (scene_id300, fun_00137130, fun_001507e0, fun_0019ffc0) renamed textually.
- Old names g_92f35a/5b/5c/5d/60/64 removed from calib/symbols.tsv. scripts/gen_symbol_addrs.py takes an optional 4th size column (splat `size:`), so target asm reads `g_settings + 0xN`. The frozen calibration sources still use g_92f360: scripts/linkcheck.py also reads calib/aliases.tsv (names never given to splat). gaptest and duptest pass; make verify MATCH.

## 2026-10-29 struct recovery: per-side records 0x9BDB50 (include/scene.h)
- `Side g_sides[4]` at 0x9BDB50 (0x248 bytes each, size 0x920 in calib/symbols.tsv). Named members: b0a (cleared per round), h14/i44 (endless/normal checks in FUN_0017c0a0), b50 (bit 1 -> g_4158a0), w64[3], memberPtr[3] at 0x78 (was g_9bdbc8), member[3] (SideMember, 0x20 bytes at 0x14C; s08 at +8 was g_9bdca4, charaId at +4), vec[6] at 0x1AC; the rest is padding with asm-only offsets marked likely.
- g_9bda58/g_9bda59 -> `unsigned char g_9bda58[]` (per-side bits, indexed by side in FUN_0017c0a0).
- Not grouped: g_sceneId, g_prevSceneId, g_9bd9d0, g_9bdad8, g_9bdae0, g_9bdb00.. each sit in their own 8-byte slot, i.e. separate globals in the original; they stay scalars. 0x9BDB18..0x9BDB4F (halfwords, g_9bdb20/22/3c/3e) is an aggregate of unknown shape, left alone.
- Switched with fn.py check after each: FUN_00134660 (Side *p; p++), FUN_001a0400 (pointer form needed, see tip), FUN_0017c0a0, FUN_00189f20, FUN_0018a210, FUN_0019fe60 (local Slot type dropped), FUN_001a0910 (member form needed: the byte-cast form lost the x8 unroll), FUN_0033a5f0 (kept as an int view `(int *)g_sides`), the four g_9bda58[0]/[1] users. All MATCH / objdiff 100%. Removed names: g_9bdb50, D_009BDB51/52, g_9bdbc8, g_9bdca4, g_9bda59.
- match: FUN_00137130 (0x137130) = resets side arg0: b01 = playStyle ? 0xFF : 0, b02 = 0, member ids/m05 = 0xFF, then member[0..2] from arg1 (member 0 via FUN_0013b150/0013b010). Matched with Side members (the old blocker was only the D_009BDB51/52 relocation names); needed `g_sides[arg0].b02 = 0` before `s = &g_sides[arg0]` (a0/v1 swap otherwise). 4 checks.
- match: scene_ModeSetup (0x130B80) on retry after the settings struct: with g_settings members CW reloads flags in case GM_ENDLESS/14 (the scalar version CSE'd it); `flags &= ~SETF_2` before `playStyle = 3`. 3 checks. Unit renamed scene_modesetup (old attempt nonmatching/scene_id300.c removed).
- retry FUN_00130980 (0x130980): still 98.6% (saved-register rotation, not struct-related); 5 more levers listed in the queue note.
- retry FUN_00156070 (0x156070): still 98.7% (a0/a4 allocation of prev vs sz+8), 5 levers in the queue note.
- retry FUN_001a3f30 (0x1A3F30): table 0x366DE0 is now `struct F1A3E g_366de0[920]` (size 0x7300; g_366df8 = its f18 removed); still 97.3% (v0/v1 and s3/s4 order).
- retry FUN_0019ffc0 (0x19FFC0): 95.7% -> 98.0%, same size: FUN_0019fe60 is called with one argument (a1 = 0xFF only by coincidence), inits moved next to the loop. Remaining: two temp registers rotated.
- match: FUN_0014ce20 (0x14CE20) on retry: tail compare written `if (c <= (unsigned short)best.b) return 0xff; return best.a;` (operand order fixed the registers, early-return-first fixed the branch sense). 3 checks.
- retry FUN_00131e40 (0x131E40): still 92.8-92.9% (CW CSEs the u16 id extension; target re-extends at every use). Member form gives identical code.
- retry FUN_001507e0 (0x1507E0): 91.5% -> 95.9% with an indexed clear loop; blocked by a divide-by-zero trap (bnez/div/break 7) in the target that CW b198 does not emit for %. Tip added.
- retry FUN_0014cb80 (0x14CB80): still 90.8% (a1/a0 vs a2/a1), 4 levers in the note.

## 2026-10-30 compiler-level blockers: calibrate sweep
- scripts/calibrate.py gained `--extra` (flags added to every compile, e.g. absolute `-i src -i include`; kept out of the object name).
- Swept FUN_001507e0, FUN_00131e40, FUN_0014aa00, FUN_0014aaf0, FUN_0014ab80 (best-attempt sources in nonmatching/) over all 26 CW builds x -O0..-O4 x {"", ,p, ,s} (390 compiles per function). No build/flag row matches any of them. 131e40 and 14aaf0 never reach the target length; 1507e0 best same-length row is 47/88 words different (b103/b119 -O4,p), far worse than b198's 95.9%; none of the 390 objects for 1507e0 contains `break 0,7`.
- Alignment: all five start at 0 mod 16 (0x1507E0, 0x131E40, 0x14AA00, 0x14AAF0, 0x14AB80), so the 8 mod 16 library rule does not flag them.
- `break 0,7` (word 0x1CD) occurs 322 times in 0x100000-0x3D0000, 29 in 0x130000-0x1B0000. None inside the 115 C units, but no matched function contains a division either, so this says nothing yet about whether game code uses it.
- Still open: ee-gcc 2.96 test (needs a download, waiting for approval).
- ee-gcc 2.96 (decompme/compilers release, in tools/compilers/ee-gcc2.96, gitignored; runs natively, no wibo) tested via new scripts/gcccal.py on the 5 blockers at -O0..-O3, -msoft-float, -mcheck-zero-division: none matches (lengths differ; the sources are CW-shaped). Two findings:
  - GCC's default for `%` is `bnez; div; break 7` exactly like FUN_001507e0's target (CW emits none in 390 variants). So 1507e0 is consistent with GCC output or a GCC-built TU, but the CW-shaped C cannot be checked against it without rewriting.
  - GCC folds 999.0f/255.0f too (len24 vs 36 for 14aaf0), so the unfolded float divides are NOT explained by GCC; more likely the operands are runtime values in the original source (macros over variables / non-const globals).
  - Branch-likely is not a GCC marker here: 16 matched CW units contain beql/bnel, so that fingerprint (docs/INVENTORY.md) is wrong for this CW build.
- decomp-permuter set up (see docs/TOOLS.md); smoke test on FUN_0019ffc0 ran (base score 275). Started scripts/permute_all.sh 2 4 in the background (2 h each on 0019ffc0, 130980, 156070, 1a3f30).

## 2026-10-30 reclassification without branch-likely
- segment.py no longer uses branch-likely (env switches SEG_LIKELY / SEG_NOP). Result: 0 library->game, 57 game->library (details and the rejected alignment-only variant in docs/CLASSIFICATION.md). Queue regenerated (2676 items, 117 matched / 22 failed kept), splat regenerated, make verify MATCH.
- The earlier batch (scripts/batch.sh 10) stopped after 3 non-matches: 0x14d2f0 failed, 0x17c410 failed (sonnet 99.5%, opus retry failed too), 0x17c330 failed (sonnet 93.6%, opus retry failed). 0 matched, 2 Opus retries.
- GCC-pattern scan: `break 0,7` in 20 game functions -> docs/GCC-UNITS.md (15 address groups). 18 queue rows marked `gcc-unit` (new `fn.py gcc ADDR reason`; `next` only takes `todo`). Cluster inference refuted: matched CW function 0x341080 sits between trap functions in G15, so only functions that contain the trap are marked.
- Requeued FUN_0014aa00/14aaf0/14ab80 as C-shape problems (note: try runtime divisors).
- Permuter run finished (2 h each, -j4, 2026-10-30 02:14-10:14). No score-0 candidate, so nothing to verify or commit. Best scores (base -> best): FUN_0019ffc0 275 -> 10, FUN_00130980 155 -> 50, FUN_00156070 75 -> 10, FUN_001a3f30 140 -> 20. Candidates are in build/permuter/<name>/output-<score>-N/source.c (gitignored). Next: diff the score-10 sources against nonmatching/ for a hand-portable change.
- match: FUN_0019ffc0 (0x19FFC0) from the permuter's score-10 candidate: i declared before p, the first loop's pointer shares v1 with the second loop, then a3 = p before v1 = p (found by hand). 98.0% -> 100%.
- match: FUN_00156070 (0x156070) via the permuter (reseeded from the 99.8% version, score 0 in 20 s): compare written (unsigned)(sz+8) > (unsigned)b->size, and nb replaced by the explicit (HB *)((char *)b + sz) in the four later uses. 98.7% -> 100%. Permuter reseeding from a near-miss is cheap: it found in seconds what hand retries missed.
- GCC cluster report (scripts/gcc_report.py, docs/GCC-UNITS.md): the 20 trap functions call no SDK (mc/pad/cd/net/ssl/CRI) code, reference one string (TOOL_BACK), call soft-float/libgcc-style helpers; no clustering on the console-only side demonstrable (console-only scenes not identified).
- match: FUN_0017c410 (0x17C410) via the permuter (score 0 in 2 min): loop written i <= 9 and the compare as t->thr <= a (operand order flips the slt destination to at). 99.5% -> 100%. Same lever probably helps sibling FUN_0017c330 and FUN_00156070-style compares.
- batch.sh routing: failed item >= PERM_MIN (95) % with a register-only difference (new scripts/diffkind.py, compares the standalone-compiled nonmatching file word by word with register fields masked) goes to build/permuter_queue.tsv instead of Opus; Opus only for structural differences. Opus retry limit unchanged. fn.py size added.

## 2026-10-30 divide traps are a CW pragma
- Leaf batch 20261030-180216: 20/20 matched by Sonnet (all tiny leaves), 0 failures, so 0 Opus retries and 0 permuter routes; 140/2694 matched afterwards. The rate says little about harder items, the first leaves are 16-byte stubs.
- `strings mwccps2.exe` shows `divbyzerocheck` among the pragma names; `#pragma divbyzerocheck on` makes CW emit `bnez; div; break 0,7`. include/divcheck.h added, 18 gcc-unit rows reverted to todo, GCC-UNITS.md corrected, MATCHING-TIPS divide tip rewritten. FUN_001507e0 98.5% (register-only), queued for the permuter.
- 0x19F270 crash_unalignedStore (guess): stores 1 to unaligned address 1 (swr/swl), matched with a packed struct.

## 2026-10-30 build lock, read-only progress
- `make progress` failure during batch 60 (asm/lib_20ed90.s, lld/sc/swc2/scd/ldc1) was a race, not a classification gap: `make progress` -> `make split` rewrote asm/ while batch.sh was building, before fix_asm.py had patched the file. A fresh `make split` now patches the same 20 lines in lib_20ed90.s at iteration 0, assembles, and `make verify` is MATCH.
- Lock: scripts/batch.sh writes build/batch.lock (pid, stamp), removes it on exit, exports BATCH_RUNNING=1 for its own makes; the Makefile errors out while the lock's pid is alive (override: BATCH_RUNNING=1). A second batch exits with 9.
- `make status` / `scripts/progress.py --ro`: read-only progress (no build, no image check, shows the running batch). Safe anytime.
- Baseline before the 100-item overnight batch: 200/2694 functions, 17648/856864 game bytes (2.06%).
- 0x30BA50 matched as sceVu0CopyVector (likely): Sony libvu0 inline asm with a `$6` clobber; CW accepts the GCC-style `__asm__`. The `a2` temp that C could not produce was the clue.
- 0x12efb0 math_fabsf: matched as 'if (x > 0.0f) return x; return -x;' (the 'if (x <= 0) x = -x' form gives bc1fl + extra movs)
- 0x1A0610 floatToFixed16: (int)(65536.0f*x), matched first try (guess name)
- 0x301110 FUN_00301110: returns g_9eb7d8 + ((int*)g_9eb7d8)[(u16)idx], i.e. offset-table lookup relative to table base; matched first try
- 0x343000 FUN_00343000: g_9e9480 = ((g_9bea22 & 0x2000) != 0) ^ 1; ('== 0' gives xor/sltiu instead of sltu/xori)
- 0x153340: lookup in u16 offset table at g_92ef80 (null-safe), matched with ternary.
- 0x1769F0 FUN_001769f0: ctype-table lookup (g_ctype_tbl 0x3DD6E8, bit 0), returns signed char; matched first try.
- 0x19F510 debug_printfStub: empty variadic stub `void f(int, int, ...) {}` gives the a2..t3 register save area; matched first try.
- 0x3087d0 list_getLast: walks ->next (+0xC) to the last node (likely)
- FUN_003128d0 (0x3128D0) matched: float table lookup g_trigTable360[(a+0x7FFF+0xCA1)%360] (0x4037D0, stays in original rodata). 1 attempt.
- FUN_00322180 (0x322180) matched: if (g_1dcf030 < g_1dcf02c) g_1dcf010 = (short)g_1dcf02c (running max). 1 attempt.
- 0x15CA40 FUN_0015ca40 matched: vec4 set (d,x,w,y,z); w arrives in a1 as int, params spilled via a volatile float v[4] stored in arg order x,w,y,z.
- 0x1635F0 FUN_001635f0 matched: Side word lookup via g_sideWords (= g_sides+0xA8, separate symbol so the offset isn't folded into the lw); a must be unsigned for srl. 2 attempts.
- 0x1659A0 FUN_001659a0 matched (retry): 2-bit test-and-set on g_9b47e0 (returns old 2-bit field, sets low bit); needed `r = (a[i]>>sh)&3; a[i] |= 1<<sh;` instead of an `old` temp. 3 attempts.
- side_setH12 (0x18AE10): sets g_sides[(a&0xc)>>2].h12 (guess)
- 0x18B420 side_isMemberFieldNonPositive: side[(a&0xC)>>2].short@0x9BDB7E <= 0 (unsigned arg needed for srl)
- side_getMemberM01 (0x18B4B0): g_sides[(a&0xc)>>2].member[(a&0x30)>>4].m01 (guess); objdiff 99.4% only from D_009BDC9D vs g_sides+0x14d reloc naming, image identical

## 2026-10-31 batch 20261031-021254 (stopped at item 66 by the 5-hour usage limit)
- 61 matched (1 by Opus: 0x1659a0, 98.7% structural -> matched), 4 not matched (0x19c100, 0x352210, 0x357f00, 0x189e10; all 48-64 byte functions whose constants/ladders CW folds differently), 0 routed to the permuter. 362/2694 functions, 24976/856864 game bytes (2.91%).
- 0x193f70 was interrupted by the limit, not failed: stays `todo`.
- New status `asm-only` (fn.py asm ADDR "reason"): permanent asm, never picked. 0x1a0560 (nop sled + b-self halt stub) marked; a scan of all todo rows <= 96 bytes found no other nop/branch-only stubs.
- Permuter: FUN_001a3f30 and FUN_001507e0 ported and matched; FUN_0017c330 reached score 10 twice (2 runs) without 0.

## 2026-10-31 optimisation-level sweep on the misses (scripts/optsweep.py)
- Sweep of 0x357F00, 0x352210, 0x189E10, 0x19C100 and the float-divide trio 0x14AA00/0x14AAF0/0x14AB80, each with its best nonmatching source, on b198: -O0..-O4 x {-, ,p, ,s} on the command line, project flags + `#pragma optimization_level 0..4`, project flags (and -O3/-O2/-O1 ,p) + each single `#pragma opt_<x> off` (28 switches), and all 378 pairs of switches at -O4,p (510 variants per function).
- Result: no variant matches any of the seven. Best: 0x352210 stays at 3 words differing at -O3/-O4 (no lower level improves), 0x189E10 and 0x19C100 only get to equal length with `opt_common_subs off` / `opt_rebuildconditionals off` (15 and 6 words differ), 0x357F00 reaches equal length only at -O2 (10 of 12 words differ), the trio never reaches equal length (0x14AB80 46 words at -O1). Their target code is fully scheduled -O4-style (mtc1/nop slots, branch-likely), so these look like source-shape problems, not lower optimisation. No per-unit optimisation flags needed in the build.
- Address clustering: 18 failed rows in the whole queue, spread over 0x130980-0x357F00; in the 0x34D000+ region 2 of 7 attempted rows failed (0x352210, 0x357F00; 0x350D80, 0x351C80, 0x351F90, 0x351FA0, 0x353FC0 matched with the project flags). No evidence the mode 13/14 area uses other flags.

## 2026-10-31 stop-loss: `parked` status
- New queue status `parked` (fn.py park ADDR "note" [--keep-note], fn.py parked, fn.py park-pending): an item that fails the Sonnet attempt, the Opus retry and (if routed) the permuter is parked with its notes, not investigated further. Revisit after the struct and naming passes, when callers and types may show the source shape. `fn.py parked` is the list for the weekly report.
- batch.sh parks automatically after the final failure (counted in the summary line); the permuter worker (permute_all.sh) appends losses to build/park_pending.tsv, applied between batches with `fn.py park-pending` (it must not edit the queue while a batch runs). The worker started before this change still runs the old script: park FUN_0017c330 by hand when it ends.
- Parked now (7): 0x14AA00, 0x14AAF0, 0x14AB80 (float-divide trio), 0x189E10, 0x19C100, 0x352210, 0x357F00 (notes in docs/QUEUE.md, incl. optsweep results). The 11 older `failed` rows stay failed.
- FUN_0020d5c0 matched: lookup of u16 id in 284-entry table g_39a390, returns index or 0xfffe; needs `unsigned short` return type and pointer-walk loop.
- FUN_003302f0 matched: resets six globals at 0x1DDE7C0-0x1DDE810 (state clear, `g_1dde7c0 = 1`); source store order differs from asm order (see MATCHING-TIPS).
- FUN_00152290 matched: clears g_92eff0[64] and g_92f0f8 (compiler-unrolled by 8).
- 0x165950 counters_clear: zeroes the 16-word g_9b47e0 counter table (guess). Matching needed a short-index loop with g[i+k] (i+=8); pointer-increment form got fully unrolled.
- 0x18B460 side_incCounter: g_sides[i].h14 (+0x14) saturating counter, cap 99; u8 index matched first try.
- FUN_001a0e00 matched: g_sides[i] h24++ if b01==arg else h26++ (counters, guess). Added Side.h24/h26 in scene.h.
- 0x20D600 FUN_0020d600: char-to-index lookup in 280-byte table g_39a5d0 (space/not found -> 0xfffe). Matched with int param masked in place and int counter wrapped manually '(i+1)&0xffff'.
- 0x31ea20 FUN_0031ea20: index of char in 64-entry table at 0x3d0950 (base64-like); matched with int i and i=(unsigned short)(i+1) in do/while
- 0x31fe00 FUN_0031fe00: clamp g_9bdb20 (scroll x?) to [0, g_92f100-640]; matched only with the global declared 'volatile short' (original reloads after the store; non-volatile caches in a register and adds dsll32/dsra32).
- 0x1527b0 FUN_001527b0: sets/clears bit1 of g_92f348 by arg (0 set, 1 clear), then always sets bit0. Matched with the global as unsigned short (lhu) and a switch with case 1 written before case 0.
- 0x163c80 FUN_00163c80: clears 386 bytes at g_9b4610 with a u16 index; CW unrolls x8 and the loop test is (i+8)<378, so the C bound is 386 (not 378).
- 0x190d70 FUN_00190d70: short arg bucketed into 0..3 (<0 and >=-10 ->1, >=-30 ->2, else <-30 ->3). Matched with the sign test written `a <= -1` (`a < 0` gives bgez instead of slti+beqz).
- 0x197230 FUN_00197230: clears 12x12 short table g_9bcf50 (inner loop unrolled x6 by CW).
- FUN_0030a780 (0x30A780): clears g_1d33dc0[470] words + g_1d33ba8; plain pointer loop `*p++ = 0` over 470 words, CW unrolls x8 itself; declare `int *p` before `int i` to get p in a1/i in a0.
- FUN_0032d2a0 (0x32D2A0): looks up byte id (0xff = none) in 3-entry u8 table g_9e9700, returns parallel int g_9e9708[i] or 0. Plain for loop with early returns matched first try.

## 2026-10-31 cleanup after batch 20261031-163036 (usage limit at 0x150e70)
- Parked the 5 remaining failures of batch 20261031-110608 (0x309E80, 0x312100, 0x15EE90, 0x1A3130, 0x31FE50; all Sonnet-only, below the 90% Opus bar). The other two of its 7 misses (0x13D4C0, 0x17C330) were permuter wins, now matched.
- 0x150E70 was interrupted, not failed: requeued.
- batch.sh pre-flight (after the lock): recover, requeue `interrupted run, never verified` rows (new `fn.py interrupted`), apply park-pending, commit that bookkeeping, then exit 3 on a dirty tree or failing `make verify`. CLAUDE.md: never edit batch.sh/fn.py in place during a batch.

## 2026-10-31 structured match %, misroute check
- The escalation rule read the % from the start of the note (`^[0-9.]+`). Notes like "best 92.6%: ...", "retry: 97.9%: ..." or "code matches 99.4%" never matched, so those items skipped Opus/permuter. Now `fn.py fail` records the best % in config/queue_pct.tsv (first N% of the reason, or `--pct N`, keeps the max) and batch.sh uses `fn.py pct ADDR`. Backfilled 23 rows.
- Misrouted (>=90% but never Opus/permuter): 0x2076F0 (92.6%, structural) -> `retry` tier; 0x342ca0 (97.9%, register-only after an Opus pass, was parked) -> failed + build/permuter_queue.tsv; 0x14D2F0 (99.4%, now `blocked`); the older 0x131E40/14CB80/171810/130980 are already `retry`.

## 2026-10-31 audit: does gen_splat_yaml.py silently drop units? (report only)
- The reported bug (unit dropped when another ends exactly where it starts) was fixed by f477a86 (2026-10-29 21:32, "adjacent units keep their cuts"); the 0x301AE0 wip commit (a62983c) is from 19:07 the same day. Re-adding fun_00301ae0 (0x301AE0-0x301FD0 + rodata 0x403260-0x4032A0) next to fun_00301fd0 in either row order now yields both `c` cuts.
- Randomised check: 30 trials, each adding 12 queue-range units (shuffled row order, 287 adjacent pairs overall) to a copy of cfiles.tsv: every unit got its `c` cut in 29 trials; the 30th died on the existing loud `assert s % 16 == 0` (an 8-aligned end in my synthetic unit), not a silent drop. No evidence of silent dropping now.
- So the 0x301AE0 `blocked` reason is stale. Suggest unblocking it (requeue as retry/todo). Not changed yet.

## 2026-10-31 manual look at two parked items
- 0x31FE50 MATCHED: the target reloads g_9bdb22 (lh) after the clamp store instead of keeping it in a register (ours: dsll32/dsra32 sign-extend of 0): the original accessed it as volatile. `(*(volatile short *)&g_9bdb22)` for all four accesses gives a byte-identical function (macro G_V in the unit). Not a 64-bit/32-bit type mismatch. Worth trying `volatile` on other "CW keeps the value in a register, target reloads" misses.
- 0x1A3130 stays parked: the note was right (scheduling only: 17 instructions, 6 words differ by position); the 63.8% is that shift cascading. scripts/diffkind.py had a bug here: the queue size includes the alignment padding, so it reported "structural length 17/20" for such functions; it now strips trailing nop words. Permuter 10 min: best 90, no 0.

## 2026-10-31 volatile at the declaration
- `extern struct { volatile short v; } g_9bdb22;` in src/symbols.h (the only other user, fun_0031fb40, is unaffected): `make verify` MATCH, so 0x31FE50's casts were removed. Pattern added to MATCHING-TIPS.md and the match-function skill.

## 2026-10-31 diffkind re-run over parked/failed/retry rows (after the padding fix)
- 26 rows with a nonmatching attempt; 16 changed text, only 2 changed class: 0x342CA0 (97.9%, now `register 6/21`) and 0x130980 (98.6%, now `register 23/125`), both were "structural length" only because of the padding. Both are queued for the permuter (build/permuter_queue.tsv). Others stay structural (e.g. 0x1A3130 6 words, 0x189E10 12, 0x14CB80 2 non-register + 11 register).

## 2026-10-31 scan of parked rows for "target reloads a global, ours keeps it in a register" (report only)
Method: per parked nonmatching attempt, count loads in target vs ours, loads of the same global (lui/lo16) repeated in the target, and dsll32/dsra32 sign-extend words in ours. No parked row has fewer loads in ours than the target. Weak candidates:
- 0x305940: target loads g_9bea22 and g_9bea2e twice each (read in both branches); we have the same 6 loads. Try `volatile` on those two (flag words with `& 0xFFF6`).
- 0x15EE90: g_9b44a0 loaded twice in the target (ours 3 loads in total).
- 0x18BC20: ours has 3 sign-extend pairs from `short hi = g_9bdb30 + 32; short lo = g_9bdb32 - 32;`; the target compares without them (globals g_9bdb30, g_9bdb32). Possibly volatile or int locals.
- 0x15C870 (g_360c50 handler table, 2 loads) and 0x3019D0 (sign-extends but array targets): unlikely.
Not tried; the rest (float trio, 0x19C100, 0x352210, 0x357F00, 0x189E10, 0x312100, 0x185EB0, 0x154310, 0x155A10, 0x14CF30) show no repeated-load signature.
- 0x130980 retry (3 attempts): `(r + n) % 11` instead of a hand-written `t++` counter fixed the temp registers, 98.6% -> 99.1%. Left: saved-reg rotation (j in s3, target s0). Flat `[36][3]` indexing was much worse. Saved in nonmatching/; next is a permuter run from this base.
- 0x14CB80 retry: matched on attempt 1. The callee FUN_0014c0c0 takes the id byte in a0, so the original passes `id` through. The earlier 90.8% came from a `void` prototype that let a0 be reused as a temp.

## 2026-10-31 retry batch 20261031-200032 and cheap tries
- Retry batch (5 rows, Opus first): 0x14CB80 matched by Opus (90.8%->100%); 0x130980 reached 99.1% register-only, routed to the permuter; 0x2076F0 (92.6%), 0x171810 (96.7%), 0x131E40 (92.8%) parked. The permuter worker (cap -j3 of 16 cores) found score 0 for 0x342CA0 (20:00, ported: new_var = max-1) and 0x130980 (20:06, ported: loop var j replaces a), both matched. Routing Opus -> permuter -> park confirmed.
- 0x18BC20 MATCHED: the nonmatching attempt had the right pieces; layout came from early returns in this order: `if (v <= hi) return -1; if (v >= lo) return -2; return 0;` (hi/lo stay short, the target has the sign-extends).
- 0x305940: volatile does not apply (target loads each global once per branch); stays parked, note updated.
- 0x20A680 MATCHED: 4-entry byte set at 0x1C0A450 (find arg or insert at first free/wrap to 0); it must return the index (int), which is what keeps the counter in v0.
- 0x3037C0 MATCHED: the 99.6% retry was only the reloc name D_01D11544; giving g_1d11540 its size (0x800) in calib/symbols.tsv makes splat write g_1d11540+4. Same C as the nonmatching attempt.
- 0x31e4e0: queue push into 0x118-byte (7*0x28) entries at g_1da4df0; index as (g_1da29e0++ * 7) * 0x28 on char* in one expression matches.
- 0x31FF10 failed again (98.3%, code identical): local tbl at 0x3D0A00 (20 B) is followed by the shared global D_003D0A18; CW emits each .data object as its own 16-aligned section, so it cannot sit at +0x18. Needs an 8-aligned unit range end (0x3D0A18) or merged .data pieces.
- gfx_setScreenSizeByMode (0x33A8D0): switch on g_9cb246 sets 560x224 dims; matched with case 1 listed first (CW emits tests in reverse source order).
- FUN_00171cb0 (0x171CB0) matched: switch(b) over u16 fields of 558-byte records at g_charTbl (0x9B5A30), jump table 0x3DD550. 1 attempt.
- 0x1847b0 obj_dispatchFlagHandlers: ORs flags into obj+0xF8, calls g_flagHandlers[bit] (0x366240) per set bit
- 0x184bb0 obj_clearFlagHandlers: counterpart; clears flags in obj+0xF8, calls g_flagClearHandlers[bit] (0x366340) per set bit. 1 attempt.
- 0x342EE0 versus_clampedDiff: (g_9e94f8-g_9e9500)/5 clamped to ±9, sign flipped unless arg==g_9e9490; match needs 'if (v > 9)' (not v>=10) so slti uses at.
- 0x307F20 FUN_00307f20: builds doubly-linked list over g_nodePool (12-byte nodes) from 100-byte records until a zero byte, crash stub if >=470; matched on retry via array-index form + decl order; g_nodePool sized 0x1614 (guess, 471 nodes) to fix reloc name. 3 attempts.
- 0x308480 FUN_00308480: 44-byte-record list builder into 16-byte node pool at 0x1D347C0 (sibling of 0x307F20); matched with &pool[n+1] index form.
- 0x162d30: u8 clamp of (g_9b4538 - 0.3*(672-a)); copy to short r then &0xff gives the extra dsll32/dsra32.
- 0x3081C0 FUN_003081c0: 60-byte-record list builder into 20-byte ListNode pool g_listPool (sibling of 0x307F20); matched on retry with &pool[n+1] index form and crash check 'if (++n >= 32)' inside the loop (pointer-cursor form stuck at 92%); g_listPool sized 0x294 (33 nodes, guess) to fix reloc name. 3 attempts.

## 2026-11-01: nightly routine
- batch.sh: the stop guard now counts only infrastructure-like misses (no best % recorded / 0% / empty item log), INFRA_MAX=3 in a row; ordinary low-match parks reset the counter. Exit code 6 now means that.
- Pre-flight also commits config/queue_pct.tsv.
- New scripts/overnight.sh: loops batch.sh, sleeps through usage limits (parses "resets [Mon D, ]H[:MM]am|pm (tz)", +5 min), max runtime/restarts, logs/overnight-<stamp>.log, runnable under systemd-run --user. Parser tested on the 12:30am, 4pm and "Nov 2, 9pm" forms.
- Installed by mv while batch 20261101-075957 was running (it keeps the old script in memory; the new guard applies from the next start).
- 0x34BAA0 str_nextInt (guess): skip to first digit, parse decimal, advance *pp. Retry matched on attempt 2: `n *= 10; p++; n += v - '0';` split statements fixed the digit-loop schedule (93.3% -> 100%).
- math_wrapDegrees (0x142AF0): wraps angle into [0,360) with two sequential ifs; matched first try (guess name).
- 0x1438c0 math_compareOp (likely): 7-case compare-op switch (==,!=,>,<,>=,<=,true) + 0x143970 halfword copy in the same unit; matched on attempt 3 using 'if (cmp) return 1; break;' per case and a final 'return 0'.
- 0x156450 FUN_00156450: set/clear flag 0x100 at slot->inner+0x498 for both sides' 3 slots; retry matched on attempt 1 by writing the if/else as a one-case switch (91.2% -> 100%).
- 0x171be0 FUN_00171be0: reads a halfword field from the 0x22E-byte record table at 0x9B48C0 via a 9-entry switch (jump table 0x3DD520); in game mode 8 it flips the side index when the bit mask at 0x415BF8 allows. Matched on attempt 2 after fixing mistyped globals.
- 0x177350 FUN_00177350: returns the next queued index from the halfword list at *0x9BA7B0 (cursor 0x3637F0, limit 0x9BA7D0), skipping flag 0x40 entries; retry matched on attempt 2 by turning the final `a == 0 && b == 0` return into `if (a != 0 || b != 0) return -1; return (short)idx;` (90.6% -> 100%).
- 0x13e8b0 FUN_0013e8b0: range test of *a/*b against g_92f11c+c/d and g_92f11e-c/d, returns 2/1/0; retry matched on attempt 1 by writing the first two tests as `*a <= g + c` instead of `g + c >= *a` (94.2% -> 100%).
- 0x1680b0 FUN_001680b0: fills one of two 28-byte hit slots at arg0+0x3B0 (index from arg1+33: 0/2 -> 0, 1/3 -> 1) from the record arg1; retry matched on attempt 3 with grouped case labels and owner-struct indexing (92.2% -> 100%).
- 0x1876a0 FUN_001876a0: per-side timer at p+0x4A6 counting down and adding into the g_sides[side] entry at +0x14C (capped, or sets +0x36 = 600); retry matched on attempt 2 with `unsigned v` and the `p + 0x4a6` assignment moved down next to the side check (92.7% -> 100%).
- 0x18a520 FUN_0018a520: counts the live members of a side (memberPtr[i] set and obj+0x4F0 bit 0x80 clear, or member[i].s08 >= 0 when g_92f35a is set); retry matched on attempt 1 with plain for loops over g_sides[side] (92.1% -> byte-identical; objdiff 99.7% only from the g_9bdb55 relocation name).
- 0x312a30 FUN_00312a30 matched: ring-buffer slot init (g_1da4df0 stride 0x118), same pattern as 0x31e4e0; float first arg then 12 int slots
- 0x17f730 FUN_0017f730: returns 1 unless obj (entry+0x10) is in its side's memberPtr[3], +0xA8[6] or +0x100[8/16] tables; retry matched on attempt 3 with the side index `(obj+0xDC & 0xC) >> 2` in an `unsigned char` local (keeps the `andi 0xff`); the loop1 delay-slot nop was only a knock-on (97.3% -> 100%).
- 0x1a0e50 FUN_001a0e50: bumps g_sides[side].vec[idx].a by one, idx coming from obj+0x3EC (0x00..0x60) and flag; retry matched on attempt 1 by grouping case 0x00/0x10/0x20 into one idx=2 body (98.4% -> 100%).
- 0x20a510 FUN_0020a510: 7-way switch (jump table 0x3ef980) writing three out-ints from g_frameA/g_frameB; matched on attempt 4 by writing the sign test as `if (x >= 0)` first and duplicating the /40 body in both branches.
- 0x15c2f0 FUN_0015c2f0: state reset zeroing g_9b3fe0[32] (CW unrolls the loop x8) plus ~35 scattered bytes/words at 0x9b4070-0x9b4104 and 0x9bd9c0/c8; matched on attempt 1 with plain stores in asm order (u8 vs int per sb/sw).
- 0x190dd0 FUN_00190dd0: code now matches (copy signed char param into local w, 90.8% -> 99.4%); still parked because its local-array templates need .data range 0x364D98-0x364DB0 and fn.py start only takes 16-aligned ranges (0x364D90 belongs to the previous unit's table).
- 0x1a5390 FUN_001a5390: frees the block with the given addr in pool g_9eb8a4[*id] (free=1, merges with a free prev/next, moves the split to a 64-byte boundary); retry matched on attempt 1 with `return;` instead of `break;` in the search loop, which keeps the dead branch-likely copies (97.6% -> 100%).
- 0x31df90 FUN_0031df90: appends two 0x118-byte entries (id, float, u32 ms = (unsigned)(1000*f)+0x80000000, fn=FUN_0031e0f0) to g_1da4df0, crashing via unaligned store at 0 if idx>=399; matched on attempt 3 using `g_1da29e0++` inline in both index expressions (a local/long index gave 65-76%).
- 0x12f9c0 FUN_0012f9c0 matched: counter table lookup (u8 [6][11][2] + float [][11]); unsigned args give srl, mul in temp per branch avoids madd.

## 2026-11-01: tooling errors, mwccgap patch, nightly unit
- Root cause of the dis.py "crashes" (08:51, 09:14, 10:05): the agent called `dis.py --help` / no args; dis.py raised ValueError/IndexError. All three items matched; no failed/parked item was a crash. dis.py and fn.py now print usage and exit 2 (objdump failure -> TOOLING ERROR, exit 3).
- 14:50 mwccgap exceptions: BrokenPipeError raised inside mwccgap's error report when its output was piped to `head`; reproduced. Fixed in the (untracked) clone, recorded as patches/mwccgap-brokenpipe.patch + PR text, docs/TOOLS.md "Local patches"; batch pre-flight checks it with `git apply --check -R`.
- 14:55 wibo core dump: a permuter candidate (random mutation) crashed CW; harmless, counted by the permuter as an error.
- batch.sh: tooling errors come from exit codes of its own steps only (diffkind); guard also counts a non-compiling final attempt.
- scripts/nightly.sh + make nightly-start/stop/follow/status: unit kofxi-batch (--collect, explicit PATH, systemd-inhibit).
- 0x18A2F0 sides_getB06Mask: OR of (g_sides[i].b06 & 1) << i over g_9bdaa0 sides; plain for loop matched first try (CW unrolls x8).
- 0x1873F0 FUN_001873f0: `(m == 8 || m == 7) && ...` made CW fold to a range check (sltiu); early `if (m != 8 && m != 7) return;` gives the target's two compares. Tail (4 copies) is a macro with `if (x <= 0) {stores} else {x--}` order.
- 0x307C60 FUN_00307c60: builds a 0xC0-stride node tree from an opcode byte stream (0/1/2, 0xFF end) then relocates offset fields in the following records. Matched in 5 checks: `p + off` pointer arithmetic (not `off += p`) gives `addu t0,a1,t0`; the terminator store to the separate symbol 0x1D378A0 must come before `p++` (else lui/addu scheduled differently).
- 0x339FF0 FUN_00339ff0: jump-table switch (12 entries, rodata 0x404DC0-0x404DF0) over g_9cb241 with one-case/multi-case inner switches; empty `case 0: case 11:` needed so the table range is 0..11 (sltiu 12).
- 0x161A40 FUN_00161a40 (retry, unit of 9 funcs): 99.0% -> 100% in 1 check. func_00161AB0's tail `g_9bdb20 += g_9b4510; g_9bdb22 += g_9b4508;` interleaves the loads, which the volatile declarations of g_9bdb20/g_9bdb22 forbade; casting volatile away (`*(short *)&g_9bdb20 += ...`) in natural order matched.
- 0x3231A0 FUN_003231a0 (retry): 97.2% -> 100% in 1 check. Float ramp into g_1dc9410[i].f, then copies between entries (all the tail globals are g_1dc9410[n].f, n = 19..61); the last three copy just-stored globals. Writing them literally (`g_1dc9738 = g_1dc9618;`, no float temps) let CW forward the stored register and gave the target's lwc1/swc1 schedule.
- 0x160790 FUN_00160790 (retry, unit of 7 funcs): 98.4% -> 100% in 1 check. Case 2 clamp: `c = p->s6; p->s6 = c + p->sA;` hoisted the sh and used bnezl; writing `p->s6 += p->sA;` (as in case 3) plus `if (e > 255)` let CW sink the sh into the bnez delay slot.
- 0x30C780 FUN_0030c780 (retry): 99.9% -> 100% in 1 check. Prologue regs fixed by dropping the `idx = obj[44]` local and writing `scale = ((float *)a[12])[obj[44]];` first, before dst/src/n.
- FUN_0013b360 (0x13B360) matched: reads next byte from 47-byte buffer g_415bc0 (index g_415bf0), skipping 0xFF, refilling via FUN_0013b290. Needed (unsigned) cast for sltiu and p=base; p+=idx for reg order.
- 0x14AC40 FUN_0014ac40: call + inline asm sync/ei matched with __asm__ __volatile__
- 0x143c10/0x143c40: pair of pointer-table callbacks (set sound/idx from byte; set flag 0x10 + store halfword) matched in one unit; unsigned mask needed for srl.
- 0x14DDA0 FUN_0014dda0 matched (retry): `unsigned char c = 0x30; c += f()` with f declared returning unsigned char; u8 local gave daddiu, u8 return dropped the extra andi on v0.

## 2026-11-02: struct and naming pass (docs/PASS-PLAN.md)
- Unit-range fix not possible as proposed: 8-aligned unit ends fail the 16-alignment of gas .text and gen_splat_yaml. The four affected rows (0x1A58D0, 0x20ED00, 0x332800, 0x17AAB0) are `blocked` with the reason; levers noted in the plan. `fn.py requeue` accepts blocked rows.
- S1: MenuCtx for g_1c09bf8 (14 files, no type disagreements). S2: CameraState `g_cam` at 0x9BDB1A (12 members); struct access did not change codegen. 18 renames. All steps `make verify` byte-identical.
- 0x321F90 was interrupted and requeued (its stale 0.0% entry in queue_pct.tsv was discarded). Correction: it was NOT a usage limit. The user stopped the batch with `make nightly-stop` at 16:57:31 (the journal shows `Stopping kofxi-batch.service`; the batch log has no exit-7 line). It was not this session.
- 0x351970 FUN_00351970 matched: local buffer must be unsigned char buf[4] (sp+28) not a scalar.
- 0x1492E0 FUN_001492e0 matched on retry (92.3% -> 100%, 1 attempt): the "unused" move t0,a1 was a 5th call argument; FUN_00160f80 takes 5 args (src/fun_00160f80.c), m2c and the first attempt dropped it.

## 2026-11-03 Stray-file handling
- The 22:07 stop (exit 4) was an empty untracked `docs/LOG.md.tmpnote` left by 0x19F060's agent (`cat >> ...` is not an allowed command, so it could not remove it). The old cleanup only matched names ending in .tmp/.new/.bak/.orig/.rej. Item result was unaffected (0x19F060 failed at 31.2%, attempt committed).
- batch.sh `clean_strays`: scratch-like names (.tmp/.new/.bak/.orig/.rej anywhere in the name) and 0-byte files outside src/ include/ nonmatching/ calib/ config/ are moved (never deleted) to build/stray/<stamp>/ and logged; STRAY_MAX (3) items in a row with strays stops the batch (exit 4); any other untracked file still exits 4.
- Tested with a stub `claude` on PATH: 0-byte + non-empty in docs/ moved and logged (exit 0); a non-empty file in src/ exit 4; 3 in a row exit 4. Test rows removed from docs/MODELS.tsv.
- Agents now keep scratch notes in build/scratch/ (skill, CLAUDE.md, docs/HEADLESS.md).

## 2026-11-03 FUN_002054b0 (0x2054B0)
Matched in 4 attempts. `base + idx` operand order (addu a1,a1,a2) came from `(unsigned int)idx_var + (unsigned int)ptr` with the index in its own local; pointer-side arithmetic was canonicalised the other way. New global g_9eb7d0 (0x9EB7D0).

## 2026-11-02 PCSX2 results applied
Camera block renamed from the PCSX2 session (margin*/view*/home*/unk_4A, scrollX/scrollY and stage size confirmed), gfx_setBgColors -> gfx_setFadeColors (confirmed; params
topLeft/topRight/bottom, 0xAARRGGBB). Applied by build/apply-pcsx2.sh with `make verify` byte-identical after each group; details in docs/PASS-PLAN.md section 5.

## 2026-11-03
FUN_00173ac0 matched: loops FUN_00173b30/FUN_00160750 over n 0x28-byte entries. Register order fixed by local declaration order (i, q, cnt).
FUN_00209a40 matched (retry, 92.1% -> 100%): countdown of g_1dfbe90; the once-materialised base address needed a volatile struct-pointer member access.

## 2026-11-03 (crash recovery, pre-night fixes)
- Crash at 15:17 (SIGTERM during 0x154680): ran recover/requeue by hand as pre-flight would (row back to todo, attempt kept in nonmatching/), git fsck --full clean, `make clean && make verify` MATCH. Only damage: the permuter worker had just popped FUN_00152150 from build/permuter_queue.tsv (0 bytes) and died 34 s into the run, with no summary.txt line; the entry was re-appended.
- `fn.py rename` now runs `make split` and refuses while a batch runs. Split warnings before/after the renames since 056361c: identical (4 Range check notes); no new warnings.
- Permuter score-0 results were never ported automatically (permute_all.sh only logged them; 0x342CA0 and 0x130980 were ported by hand). Added scripts/permport.py and a batch.sh pre-flight step. First run ported 8 waiting results (0x1761C0, 0x17D830, 0x1877A0, 0x1878B0, 0x1A0580, 0x1A44B0, 0x31E590, 0x3417F0), each verified and committed.
- Unit-range blocker: INCLUDE_ASM of swallowed library stubs (inc_asm.py, packtext.py, fn.py start). 0x1A58D0 matched; 0x20ED00 back to todo. 0x332800 and 0x17AAB0 were not stub cases: 0x3328A4 and 0x17AE9C are Ghidra false starts (config/false_starts.tsv); 0x332800 is back to todo (size 164 -> 376), 0x17AAB0 stays blocked (the unit holds ~7 uncatalogued callbacks referenced from a .data table). Side fixes: asmgen handled `s8`, dis.py --raw now keeps zero words (objdump collapsed them to `...`).
- scripts/test-batch.sh added and run: all scenarios pass. It found one real batch.sh bug, fixed: a stray moved to build/stray/ overwrote an earlier one with the same address prefix (same item retried).

## 2026-11-03 (hidden functions)
- Scan (scripts/hidden.py) of the 3,001 game labels (857 KB): 143 labels have code after their real end, 424 pieces: 262 data-referenced, 44 lui/addiu-referenced, 1 plain prologue (307 real functions, 35,892 bytes), 117 jump-table case bodies (6,152 bytes, rejected), 0 left unexplained. 33 of the 307 were already C inside matched units; 274 are new todo rows (226 leaf, 48 rest), taking 37,668 bytes off their parents' row sizes. 0x17AAB0 is a 64-byte handler, not a 1004-byte function; requeued as todo.
- Only 18 game labels (20,816 bytes: two UNCERTAIN classifier runs at 0x30C060 and 0x316BB0) have no queue row; queued=2,983 of 3,001.
- Side effects: re-fitting the HMM flipped 3 borderline labels (pinned in config/label_overrides.tsv); 26 func_XXXXXXXX names in 10 matched sources became FUN_xxxxxxxx; fn.py start named fresh stubs with the lower-case unit name (fun_...), now the symbol name. make verify MATCH after each step.

## 2026-11-04 pre-flight bookkeeping commit
- 22:55 stop (exit 3): the interrupted 0x1476C0 attempt left symbol declarations (calib/symbols.tsv, config/symbol_addrs.txt, src/symbols.h) besides the queue/nonmatching bookkeeping; the pre-flight commit only allowed the latter, so the tree was 'not clean'. make verify MATCHed with them; committed by hand.
- batch.sh: pre-flight now also commits those three files (only if make verify MATCHes and nothing else is dirty). test-batch.sh: restart + pending park scenario (exit 0) and the same with an untracked src/oops.c (exit 3). ALL PASS.
- progress.py regex missed one-line functions (0x161ca0-0x161ce0): headline 1397 vs queue 1402 -> both 1402.
- match: FUN_001820a0 (0x1820A0) on opus retry: `unsigned char ok` + compare flip `p[1] <= g_9bdb18 + 0x128` (97.4% -> 100%).
- match: FUN_0017ab20 (0x17AB20) on opus retry: dropped the early `cnt = g_9bb570` copy; natural `g_9bb580[..] = 0; if (a1->0x19 == g_9bb570) g_9bb570--;` lets CW hoist the g load past the store itself (scheduler tip) (92.6% -> 100%).
- match: FUN_0032b3e0 (0x32B3E0) on opus retry: direct `(unsigned short)(float expr)` cast (no `(unsigned int)` middle) gives the andi at both conversion path ends (96.4% -> 100%).
- match: FUN_001821e0 (0x1821E0): same shape as wip FUN_00181f40; flipping the else-branch compare to `*(short*)p > g_92f11c` gives `slt at` (100%). Try the same flip on 0x181f40.
- match: FUN_0017ae90 (0x17AE90): unit holds 3 data-table callbacks (0x17AE90, func_0017AEC0, func_0017AF00; the data table needs the `func_XXXXXXXX` names to link). `g_9bac60[(x>>12)-1]` folds the -1 into the %lo; use a separate `n--` local plus `p[n]` to keep the addiu (90% -> 100%).
- match: FUN_00328440 (0x328440) on opus retry: early `li v0,-1` with v1 temps came from a local `m = -1;` assigned after the f24 store and stored at the end of each branch (90.5% -> 100%).
- wip: FUN_003555c0 (0x3555C0) retry 90.8% -> 93.6%: g_sides[i].field (one symbol) fixed the case 1 sw/lw order; switch exits (case 0, final bnezl) still differ.
- match: FUN_001455e0 (0x1455E0) on opus retry: `int a = c->a` (not ushort) removed the re-zero-extend that made the switch use beql+andi; locals in struct field order (a, mode, dx, dy) fixed the prologue load order (94.2% -> 100%).
- match: FUN_00357ae0 (0x357AE0) on opus retry: g_sides[g_9e9720].i38/i3c/b07/h24/h26 (one symbol) instead of separate g_9bdb88/g_9bdb8c/g_9bdb57 arrays kept the b07 lbu after the two sw (aliasing); 94.6% -> image MATCH, objdiff 99.3% (relocation names only).
- match: FUN_0017a5d0 (0x17A5D0): clear loop `i += 8; i < 80` over 32-byte entries needs a nested `for (j<8) p->v[j]=0` inside the outer loop (struct `{int v[8];}`, p++); flat 8-store bodies got unrolled x5.
- match: FUN_002ffab0 (0x2FFAB0) on retry: `(void (*)(void))(int)` casts on the function-pointer args moved `li a0,6` into the jal delay slot (98.7% -> 100%).

## 2026-11-04 second struct and naming pass (docs/PASS-PLAN.md, status 2026-11-04 and section 4b)
- S3: Side gained flags0c/h2e/w100 and SideMember s0a/s0c/s0e; 28 matched files moved to `g_sides[i].field` (byte-identical). Reverted (verify failed, kept on separate symbols): 0x18CC20, 0x14CCB0, 0x18B5F0, 0x17D830.
- New headers, all byte-identical: charres.h (g_charRes[19], 0x9BBD50, 15 files), practice.h (g_practice/g_practiceSaved, 10 files), stage.h (g_stage 0x92F100, 22 files), sidework.h (g_sideWork[3], 3 files). S4 pair arrays: 8-aligned scalars, left alone.
- 21 renames (7 globals, 14 functions; confirmed: g_stage members w/h/half/margins, cam_clampScrollX/Y; likely: practice_*, cam_outcode, stage_outcode, charRes_*, g_charSlot; guess: the rest). None reverted.
- Parked retries: matched 0x354F80, 0x3550B0, 0x356C20 (g_sides folded fields), 0x357690, 0x356B80 (g_1dfbf0c store through the g_1dfbed2 symbol: the 0x1DFBE80 block is one object). Image byte-identical; objdiff 99.4-99.7% from relocation/register names only (same as 0x357AE0 earlier).
- Improved and re-parked: 0x355740 90.3%, 0x18B7C0 99.4% (register swap only; permuter candidate), 0x31F610 67.2%, 0x154310 85.5%, 0x354D30 92.3%, 0x3552C0 81.7%.
- Finding: a float store at 0x9BDB24 through g_cam (0x9BDB1A) compiles to swl/swr, so the camera struct is 4-aligned (likely base 0x9BDB18).
- Parked list regrouped (116 rows): A5 B9 C2 D17 E14 N6 F24 G7 H7 I5 J10 K6 L3 M1 (N, L, M new).
- 2026-11-05 retry 0x1530C0 (3 attempts, best stays 98.1%). Tool issue: `fn.py fail` on a retry wrote the worse current attempt (93.7%) into nonmatching/ under the 98.1% label; the 98.1% body was restored by hand. fn.py should keep the saved file when its pct is higher.
- 2026-11-05 match FUN_0019b970 (retry, 98.2% -> 100%): the float store had to come first in source (before the earlier-in-asm `sb g_9bd4f8`) and the int stores in the order 520,524,528,52c (asm 524,520,528,52c).
- 2026-11-05 retry 0x1956D0 (3 attempts, best stays 94.2%): uchar flag gives the target's beql+daddiu but an extra andi before the test; an early return of the u8 range test gives the target's slti at but breaks branch threading. Same fn.py fail issue as 0x1530C0 (worse body saved over the 94.2% one; restored by hand).

## 2026-11-06 housekeeping before the third pass
- Batch 20261105-064500 ended on a usage limit during the Opus retry of 0x31EA90 (Sonnet 94.3%); recover left the row `failed | interrupted run, never verified`, which pre-flight would have requeued to todo and lost the note. Parked instead, with the 94.3% note kept (below the new 95% threshold).
- g_nodePool range-check warning: declared 0x1614 (471 x 12) overlapped g_nodes307c60 at 0x1D37890 by 4; the gap is 0x1610 (470 nodes + 8 pad; fun_00307f20 traps at n >= 470). Size set to 0x1610, warning gone, make verify MATCH. g_listPool has the same kind of note (0x294 = 33 x 20 declared, 0x280 = 32 x 20 emitted), not changed.
- docs/MODELS.tsv was missing 8 batches (overnight restarts never appended); backfilled from logs/models-*.tsv, stub test runs 20261103-075038/075050 left out.
- Opus escalation by Sonnet's best %: >=95: 15/27 (56%), 90-95: 15/38 (39%), retry tier 1/5; total 31/70 (44%). Last three batches 1/6, 90-95 band 0/5. ESC_MIN 90 -> 95, OPUS_MAX 10 -> 3. test-batch.sh ALL PASS (incl. the restart scenario's parked-row assertion).

## 2026-11-06 third struct and naming pass (docs/PASS-PLAN.md, status 2026-11-06 and section 4c)
- New headers, all byte-identical: actor.h (Actor, 37 files), challenge.h (g_challenge 0x1DFBED0, 17 files + 7 parked attempts), callq.h (g_callQueueA/B, 5 files), GameOpts g_gameOpts (0x9CB270, practice.h, 6 files). CameraState rebased to 0x9BDB18 (marginTop, scale, s28/s2a; 8 files). g_9bdb57 stride view -> g_sides[i].b07 (25 files), g_9cb249 -> g_practice.o9.
- 0x1DFBE80 block: only the 0x1DFBED0.. half is one object (challenge state); the 0x80..0xC3 half (transition callbacks/timers) stays scalars.
- g_listPool size 0x294 -> 0x280 (32 nodes; FUN_003081c0 writes node [32] before its >= 32 check, onto g_listPool2[0]).
- Reverted: actor_tickTimer (0x187000) through Actor members (member-address CSE, blezl lost); kept on raw casts.
- 17 renames (12 functions, 5 globals), none reverted.
- Parked retries: 12 matched (0x31F610 0x154310 0x355740 0x3558B0 0x3555C0 0x3552C0 0x354D30 0x355A20 0x357390 0x15ED90 0x15EE90 0x185F10), group N now empty. Not improved: 0x352210, 0x1A3130, 0x336A10. Parked regrouped (124): A6 B10 C2 D22 E13 F28 G7 H7 I5 J12 K6 L4 M1 O1.
- Method: single-file compile + relocation-folded objdump compare (0.3 s/variant) driving statement-permutation searches (scratch tool, not committed).
- Found: nonmatching/fun_0020a460.c no longer compiles (g_1c0a480 = g_1c0a488 + 0x10, int to char *).
- After the third pass, a diffkind sweep of all 134 parked/failed attempts found 12 'error': 5 had a NON-MATCHING header closed early by '*/' in the note (fn.py fail now escapes it), 1 was a false alarm (diffkind looked for FUN_00155a10, renamed task_initPool; now resolved by address), fun_0020a460 needed a cast after the symbols.h type change (fixed). Still not compiling, fix at their next retry (local probe declarations conflict with newer symbols.h types/prototypes): 0x18A250 (volatile g_9bdb55 view), 0x3221B0 and 0x3225E0 (own g_1dcd810 struct), 0x15C870 (own prototype), 0x300830 (FUN_002fe1b0 3rd arg int vs fn), 0x300EB0 (own prototype).

## 2026-11-06 HOURS and the parked-permuter tier
- `make nightly-start [N=150] [HOURS=10]`: HOURS goes to overnight.sh as MAX_RUNTIME (validated, decimals allowed).
- Parked-permuter tier: batch.sh pre-flight starts permute_all.sh (one worker, PERM_JOBS 3, unchanged cap); with its queue empty and the nightly run active it runs parked rows from scripts/parked_perm.py for PERM_PARKED_H (3) hours each at nice 10. Candidates at the start: 16 register-only parked rows (99.7% .. 97.1%), then 19 more from group F (config/parked_perm.tsv). Tried rows go to build/permuter/parked_tried.tsv; the best earlier output seeds the run. Score-0 results are ported by the existing permport pre-flight step.
- permute_setup.py / permport.py now map the FUN_x work dir to the real symbol (renamed functions such as task_initPool would have failed to substitute).
- Matched FUN_0014b190 (0x14B190): six calls to FUN_0014b2f0(u8, i, u8) reading per-side bytes; needed the u8 prototype.
- test-batch.sh runs with PERM_PARKED_H=0 and checks no worker is started and that parked_perm.py picks a parked row without touching the tree.
- Trial of the parked tier (PARKED_H=0.01, test lock, 5 min): 7 parked rows at 36 s each; FUN_0018BA10 reached score 0. permport by hand ported it and a pending score-0 from the 11-05 queue run (FUN_00205410); both verified (make verify MATCH) and committed. The 6 rows that got only 36 s were removed from parked_tried.tsv so they get a full run; FUN_00203ba0's earlier outputs restored.
- Matched FUN_0019ca50 (0x19CA50): flag/clear helper calling side_getMemberM01 then charRes_get; needed an 8-byte struct-array view at p+0x100 (`[idx].v`) for the lhu index.
- Matched FUN_0032cba0 (0x32CBA0): per-frame chunk step calling FUN_001a44b0 (decompress-style, returns <0 = need more); unnamed 0x4045D0 string logged, then pool_freeBlockCoalesce + FUN_00155ca0.
- Matched FUN_00354ed0 (0x354ED0, retry from 99.4%): the li a3/addiu a0 swap was aliasing; `g_sides[i].i3c/i38` + `g_challenge.h32` (void callee) gave image MATCH at once (objdiff 99.3%, relocation names only). Sibling 0x354E20 (parked, same note) likely needs the same fix.
- Matched FUN_00195550 (0x195550, retry from 95.2%): the beql + daddiu flag set was a one-case switch with an `unsigned char` flag.
- Matched FUN_001a1380 (0x1A1380): `(x & ~0x1FF) | c` on a u16 is a 9-bit bitfield write (`struct {u16 x:9; u16 y:7;}`); constants then sit in registers as in the target. Callee 0x1A77F0 is void(void).
- Matched FUN_00356800 (0x356800, retry from 97.4%): the lui/lbu order of the step reload was aliasing again; `g_challenge.step` / `g_challenge.perSide[side]` (challenge.h) matched at once, while separate globals failed even with both volatile. Image MATCH, objdiff 99.2% (relocation names only).
- Matched FUN_0032c110 (0x32C110, retry from 97.6%): direct `(unsigned short)floatExpr` cast plus an `unsigned int` local for the lhu-loaded multiplicand (no pre-mask); array index on `(u16 *)(s + 0x242)` fixed the addu order.
- Matched FUN_00351bb0 (0x351BB0): scene tick; when FUN_002eda40(s_1ddfe60,s_1ddfe58)==7 it resets state and calls FUN_002099d0(g_1dfbe80), otherwise counts g_1dfbe90 frames and calls FUN_00346c60(9) at 1800. Plain C matched first try; new globals declared locally in the unit.

## 2026-11-08 pass 4
- 0x3088A0 (interrupted by the usage limit at 06:35, run then ended at its cap): requeued with its attempt kept, as pre-flight would.
- Step 1, `make check-nonmatching` (new; scripts/check_nonmatching.py): 14 of 189 attempts did not compile. Causes: symbols.h retyped g_1c0a480/g_1c0a488 to `__int128 *` (0x20A460, 0x20B3F0: cast through char *), and symbols.h prototypes/declarations added by matched callers clashing with an attempt's own (0x15C870, 0x18A250, 0x20DDA0, 0x20DEE0, 0x300830, 0x300EB0, 0x307630, 0x311EB0, 0x31EA90, 0x31EB30, 0x3221B0, 0x3225E0: the symbols.h name is #define'd out of the way around the include). All 14 checked with scripts/nmref.sh: same disassembly and relocations as the attempt's newest compiling commit, so the stored % are unchanged. A call-site cast of the function was tried first and rejected (CW calls through jalr). 189/189 compile, make verify MATCH.
- Step 2, 0x20ED00 is GCC library code, not CW: sd s-reg saves (1/1946 matched CW vs 62% of library), lui t5-t7 temps (0/1946-ish vs 7%), rodata strings 'gssLobbyInit' / 'Server[%d][%d]'; it is the first function of the library region and only 16-aligned as the first function of its object. Row -> gcc-unit (label kept, game totals unchanged). Exception noted in docs/CLASSIFICATION.md; scan of all game->8-aligned-lib boundaries found no other case.
- Step 3, Actor: 39 matched files moved off raw Actor offsets (state entries 0x16BE50..0x170890, transition checks 0x1889xx..0x18B580, 0x13E0B0, 0x147B20, 0x168CE0/0x168E60, 0x164A20, FUN_0016b700's private view); 11 new members with confidence words in include/actor.h. Reverted: 0x141280 (member addresses CSE'd) and 0x146490 (extra s-register); actor_tickTimer kept raw as before.
- Step 4, S3: all 55 symbols inside g_sides removed (14 unused, then 41 after converting their 45 matched users and 12 parked attempts); the g_sides range-check warning is gone. The earlier separate-symbol exceptions (0x14CCB0, 0x18B5F0, 0x17D830) and the new ones (0x190C80, 0x18CC20, 0x13EDB0) match with a `(char *)&g_sides[0].field + i*0x248` base or `g_sides[*arg0].b05`. Parked attempts checked by compiling against their newest compiling commit with relocations folded to addresses: 11 same, 0x354E20 changed. Side: h30[3], h36, wa8[6], wc0[16], objTbl[3]; w100 shortened to 16.
- Step 4, S4: int g_9bbc10[3][4] (12 ints at 4-byte spacing); include/slot.h Slot g_slots[14] (7 private views; parked 0x14D700/0x14CF30 moved, g_419f10/g_415dc4 dropped). g_slots left unsized (a size makes spimdisasm split it at an auto func_00416180). 0x9BD0C0../0x9BD140.., g_charSlot/g_9bbc40 and g_9bbb60 stay separate.
- Step 5, parked review (docs/PASS-PLAN.md 4d, 168 rows): matched 0x354E20, 0x185EB0, 0x310630, 0x18A250, 0x187B50, 0x183930 (1946 -> 1952). Improved: 0x14CF30 89.2 -> 94.4% (#pragma opt_unroll_loops off), 0x185420 84.2 -> 96.0%, 0x18B7C0 99.4 -> 99.5%, 0x14D700 (slti fixed, 96.1% kept). No change: 0x3114D0, 0x17CFF0, 0x19EB30. Tips in docs/MATCHING-TIPS.md "Struct pass 4".

### 2026-11-08 after pass 4: 0x20ED00 relabelled library
Pinned `lib` in config/label_overrides.tsv. Neighbours checked: callers 0x225F58/0x225FD8 are library; 0x20ED98..0x2FDD60 (3,429 functions) all library; the preceding 0x20EBB0 calls game code (0x20C180 ...) and stays game. Splat segment lib_20ed90 becomes lib_20ed00. Game totals 3001 -> 3000 functions, 857,312 -> 857,160 bytes (65.07% / 26.03%). make verify MATCH.

### 2026-11-08 after pass 4: routing the improved parked rows
queue_pct.tsv already held the pass-4 bests (0x14CF30 94.4, 0x185420 96.0, 0x18B7C0 99.5). diffkind now: 0x14CF30 structural (86/84 words), 0x185420 structural (53/52 words), 0x18B7C0 register 5/145.
- 0x18B7C0 (>= 95, register-only): parked-permuter candidate; `parked_perm.py --list` puts it 3rd (after 0x341860 99.7, 0x203B00 99.6). No row change needed.
- 0x185420 (>= 95, structural): parked -> `retry` (Opus first). `fn.py retry` only accepts failed/blocked rows, so the row was set the same way by hand.
- 0x14CF30 (94.4 < 95): stays parked.

### 2026-11-08 FUN_00303a30 (0x303A30) matched
Retry, 99.1% -> 100% on attempt 3 of 3: both globals (g_9bdb30, g_9bdb2c) read through local `volatile short` casts. Statement reordering alone did not change the schedule.

### 2026-11-08 FUN_003476e0 (0x3476E0) matched
Retry, 95.8% -> 100% on attempt 1 of 3: x/y counters replaced by index expressions (`j * 32 + 208`, `i * 32 + 128`), with `i`/`j` reused for both loops, so CW creates the induction variables itself.

### 2026-11-09 FUN_00307a90 (0x307A90) matched
Attempt 1: resets the 0x307xxx node/list pool heads to 0 and memsets all pools (g_nodes307c60, g_nodePool, g_recNodes, g_listPool2, g_listPool, g_1d34cc0, g_recNodesB, g_poolB). Plain globals/externs matched first try.

### 2026-11-09 FUN_0014b090 (0x14B090) matched
Attempt 5 of 6: clamp-to-48 local needs `daddiu`, so the param is `unsigned short a` (gives `move s3,a0` + `andi 0xffff`); `unsigned char b` param stops CSE of `b & 0xff` into a saved reg. Loads per-slot resource (slot 0/1) when id changes.

### 2026-11-09 FUN_0013c870 (0x13C870) parked at 99.6%, image byte-identical
Picks the highest-s08 member of a side in b28 order and stores its id at +0x25D. The g_sides struct form with `int i` declared before `best` gives `make verify` MATCH (96.2% -> 99.6%). Not marked matched because the match rule needs objdiff 100.0%: the rest is relocation names (g_9bdb53/55/78 vs g_sides+0x3/0x5/0x28). Removing those aliases from calib/symbols.tsv would fix it, but parked fun_00351420 still uses g_9bdb78. Working code is in nonmatching/fun_0013c870.c.

### 2026-11-09 FUN_0013f8a0 (0x13F8A0) matched
Retry, attempt 3 of 3 (96.7% -> 100%): the `o->i214 = s3` restore belongs after the if/else, not at the end of the then-block; CW pulled it into the `b` delay slot. Saves fields, runs the handler from table g_35dcc0, then restores them. 0x238 is a plain (not volatile) `&=`/`|=` chain. Written with a local struct whose 0x20C and 0x214 members agree with Actor; whether the object is an Actor, and whether the struct is required for the match, was not tested.

### 2026-11-09 FUN_0020a220 (0x20A220) matched
Retry, attempt 2 of 3 (98.2% -> 100%): the missing `move t0,v0` is the status from FUN_0021ee90 passed as the 5th argument of the final FUN_00225f58 log call. Assigning it inside the first condition (attempt 1) changed nothing. FUN_00209b70 (0x209B70, still todo) has the same `move t0,v0` and log tail, so the same fix should apply.

### 2026-11-09 FUN_00329560 (0x329560) matched
Retry, attempt 1 of 3 (96.6% -> 100%): the extra `dsll32/dsra32` after the store was CW forwarding the stored value into a later read of the global. No local: `if (g_1dcf090 < 255) g_1dcf090 += 2; FUN_0017a3d0(g_1dcf090);`.

### 2026-11-09 FUN_00185420 (0x185420) matched
Retry, attempt 3 of 3 (95.8% -> 100%): the switch tail was a `break;` out of the loop after the switch, in place of `return 1;` (image byte-identical at 99.8%, attempt 2). The last 0.2% was the `g_9bdb55` vs `g_sides+0x5` relocation name, closed by reading the count as `g_9bdb55[s * 0x248]` with a local extern; it is the same field as `g_sides[s].b05`, so this only affects the objdiff score.

### 2026-11-09 FUN_0018a7a0 (0x18A7A0) matched
Callee FUN_0018a630 takes (idx, a1): passing the caller's unused a1 through keeps a1 reserved (target never touches a1) and the temps shift to a2/a3/t0. `idx` is an int masked with 0xFF and re-cast to u8 for the 0x248 stride index.

### 2026-11-09 FUN_00345e50 (0x345E50) matched
Retry, attempt 1 of 3 (97.1% -> 100%): declaring FUN_00345db0 unprototyped and passing `(unsigned long)FUN_00345f70` directly fixed the `li a2,3600` scheduling that full prototypes and a `long e` local could not.

### 2026-11-09 FUN_00352dc0 (0x352DC0) matched
Menu cursor draw (grid of 10 columns, x += 16 on rows 1 and 3, else draws three strings at y=400). 4th attempt: `4 < g_1dde818 && g_1dde818 != 5` fixed `slti at` vs `v0`; `z = y*64+112` computed before the row test fixed the schedule.

### 2026-11-09 FUN_003579c0 (0x3579C0) retry, still 98.1%
3 attempts. The saved note missed a real difference: the last store needs `g_sides+0x15a` folded into `lui/addiu` through a struct member, since `(char *)&g_sides[0] + 0x15a` gives `0x15a(v0)` and a separate symbol reorders the `sh` (86.2%). Now fixed. The only remaining difference is a dead `li a1,7` at the start of the case 0 body. Switching on the global directly, a local `v = 7` before the switch and a `static inline` helper did not remove it.

### 2026-11-09 FUN_00137fc0 (0x137FC0) retry, matched
3 attempts, 95.2% -> 100%. `case 0: return;` left a dead copy of each case body's first instruction after the `beql` fill; `case 0: break;` removed all three. The struct-of-3-fields indexing alone changed nothing, and flat indexing was not retested with `break`. A size of 0x18 on `g_35dba0` in calib/symbols.tsv cleared the cosmetic relocation-name diff (99.3% -> 100%).

### 2026-11-10 FUN_00355ed0 (0x355ED0) retry, image MATCH, not marked matched
3 attempts, 97.6% -> 99.7%. Writing the store and load as `g_sides[i].i3c` / `g_sides[i].flags0c` (one symbol) keeps the store before the load, and `make verify` prints MATCH. Not marked matched because the match rule needs objdiff 100.0%: the rest is relocation names (D_009BDB8C/D_009BDB5C vs g_sides+0x3c/+0xc). D_009BDB5C is still used by matched fun_00355c40, so removing the aliases means switching that unit to g_sides first. A g_sides store with a D_009BDB5C load loses the match (97.5%). Working code is in nonmatching/fun_00355ed0.c.

### 2026-11-10 FUN_0013de30 (0x13DE30) retry, matched
2 attempts (first was the seeded baseline), 97.2% -> 100%. Copied two forms from already-matched siblings: `FUN_0018dc80` declared with all-`int` params and its args written directly in the call (FUN_0013db70), and range checks written `b2 <= g - x` (FUN_0013dd00).

### 2026-11-10 FUN_0019ef10 (0x19EF10) retry, matched
2 attempts, 97.9% -> 100%. The 4/5 tail is `switch (r % 2) { case 0: return 5; default: return 4; }`. Early returns (`if (r % 2) return 4; return 5;`) stayed at 97.9% because CW merged the two return blocks into one shared `b`. Purpose still unclear, so the name stays.

## 2026-11-10 pass 5
- `fn.py retry` accepts parked rows. The permuter worker is nightly-only: overnight.sh exports KOFXI_NIGHTLY=1, a one-off batch.sh starts none, and the parked tier needs the kofxi-batch unit. test-batch gains a one-off scenario.
- check-nonmatching: 1 of 257 attempts broke since pass 4 (fun_00155780, symbols.h prototype); fixed with the rename pattern.
- **Build was environment-dependent.** A forced rebuild of matched FUN_00159030 failed `make verify` in an interactive shell (12 bytes, registers). The source and headers were correct; the compiler's register choice changes with the size of its environment (bands by size; a nightly-sized environment matches, a shell over ~1.3 KB does not). It went unnoticed because make reused the batch's object. gap.sh now pins the environment (docs/TOOLS.md). Full rebuild MATCH from both a large and a minimal caller environment. Only this function differs out of 2,168 at the sizes tried.
- Regroup: 244 parked rows into groups (PASS-PLAN 4e). Techniques that cracked: one-statement float read-modify-write (9 rows), implicit float conversion (1), pointer type for `lui at` adds (1).
- Step 3: 28 aliases inside g_sides (all re-added by batches since pass 4) removed. 2 parked rows were exact already (0x13C870, 0x355ED0) and 3 more became exact from the conversion (0x351420, 0x170350, 0x170650). 0x1645E0 improved. `make split` no longer warns about g_sides.
- Pass 5 result: 244 -> 228 parked, 2168 -> 2184 matched (16 functions, all via fn.py check and make verify). Not cracked: 0x312100 (F), 0x19C100, 0x189E10 (D), 0x352210 (E).
- Permuter compile.sh now runs scripts/gap.sh (fixed environment and path). The old direct-wibo script scored matched FUN_00159030 at 60 from an interactive shell; through gap.sh FUN_00159030 and FUN_00148890 score 0, from that shell and from a minimal one. Existing work dirs get the new script when permute_setup recreates them.
- 2026-11-11: match FUN_0020c180 (retry): the post-loop sext test was a re-read of g_1c0a498 (store forwarding), not a local counter.
- 2026-11-11: match FUN_00140dd0 (retry, 97.8% -> 100%): same fix as MATCHING-TIPS 'argument load order depends on prototype' — int-param prototype for FUN_0018dc80 with loads inline as args.
- 2026-11-11: match FUN_001690a0 (retry, 98.1% -> 100%): flags and table selector are one reused `unsigned short` local; FUN_0018cc50 prototyped (int, uchar, ushort, void *).
- 2026-11-11: match FUN_00332800: same shape as FUN_00334e00 (volatile Col* for the colour table, x/y from a g_3d1e90[idx][2] table); objdiff shows 0% only because the queue size (164) was a Ghidra false start, image is byte-identical.
- 2026-11-12: match FUN_00300bb0 (retry, 98.9% -> 100%): the `(void (*)(void))(int)FUN_x` arg cast (tip from FUN_002ffab0) fixed the jal delay-slot scheduling; a `return;` inside the `if` branch instead of one shared after the if/else fixed the unthreaded `b`. Parked FUN_003005f0 has the same delay-slot symptom.
- 2026-11-12: match FUN_00320d60 (scene init, 400 B): nested side/member loop needs a byte pointer `p` stepped by 0x20 and an outer `s` stepped by 0x248 with a separate `base += 3`; init `j = 0, p = s` in that order to get the s3/s0 setup order.
- 2026-11-12: match FUN_0034f3d0 (retry, 96.0% -> 100%): the two hand-stepped pointers (p += 0xd8, off += 0x4c) became index expressions `(char *)h + i * 0xd8`, `i * 0x4c`; CW strength-reduces them and gets the target's s3/s1/s0 order plus the post-blez init placement (same lesson as FUN_003476e0).
- 2026-11-12: match FUN_0015cf70 (retry, 96.1% -> 100%): the callee FUN_0015d110 takes `(float, signed char)` (f12, a0); calling it `(o->f44, o->b48)` with that prototype, directly with no temps, put `lb a0` first and `lwc1 f12` in the jal delay slot.
- 2026-11-12: nightly 20261111-175841 (HOURS=14) ended at its cap (06:36, next reset 08:50 past the cap): 3 batches, 71 matched (4 by Opus) + 2 via permuter, 30 parked; 2184 -> 2276 matched (75.87%), bytes 37.68%. 0x1a54f0 was cut off by the 5-hour limit and requeued by hand.
- 2026-11-12: match FUN_001a54f0 (pool block resize, retry): crash tail is the `#pragma pack(1)` Unal store (not `volatile int *`); computing `e = sz - b->size` before `m = b->next` fixed the a0/a1/a2 allocation (99.4% -> 100%).
- 2026-11-12: merged permute-only: overnight.sh keeps the permuter worker on the parked tier until the cap when a usage limit resets past it (scripts/permute_only.sh, no Claude calls); `make permute-start HOURS=n` / `permute-stop` (unit kofxi-permute). permute_only's stop now waits for the worker tree to exit (KILL after 10 s): before, it returned right after TERM, so the unit could end before the worker. test-batch's pre-flight-commit checks now look at commits since the test HEAD only (real batch history matched `head -3`). test-batch ALL PASS (44 checks) in the worktree, make verify MATCH after the merge.
- 2026-11-12: match FUN_0016a050 (random pick of 6-bit mask, 464 B): local array initialised from rodata is a 3-iteration lh/sh copy loop; needs `fn.py start --rodata 0x363090 0x3630a0` (below 0x3D4700 = .data); pointer decls order i,q,p and `for (i=0,q=bits,p=list;...)` fixed a1/a2 allocation. Table halfwords are 0x100..0x2000 (little-endian read).
- 2026-11-12: match FUN_001711b0 (5-state scene init/teardown, 464 B): the target loop `beqz s1` after `addiu s1,1` is `i=0; do {...} while (++i == 0);` (a `for (i<1)` gets unrolled); a separate symbol D_9BBB74 is needed for objdiff 100% (image already matched); no-arg call needs K&R `void FUN_00322030();`.
- 2026-11-12: match FUN_003206d0 (scene state machine 0/10/20/21/22/30/40, 464 B): `do {...i++;} while (i == 0);` for the 1-iteration loops (a `for (i<1)` gets unrolled); switch cases in ascending source order (CW emits compares in reverse source order), `case 0x40: return 1;` last with no default and a trailing `return 0`; the 0x403E00 string arg is a symbol (`s_403e00`).
- 2026-11-13: match FUN_00159a70 (retry, 96.9% -> 100%, spawns object via FUN_00164aa0): the switch result local is `unsigned short` (join `andi` + `daddiu` default), and in case 78-80 `t->f298 += 3;` goes before `a = k - 43`.
- 2026-11-13: match FUN_001779c0 (slot queue pump loop, 472 B): `for (cur = g_3637e0;; cur = g_3637e0)` with `int cur` (short adds dsll32/dsra32), inner `do { if (!(!f(lim))) goto out; cnt++; } while (...)` gives the sltu/xori+jump-back-to-call, a single `out:` label shares the epilogue (no beqzl), and a temp `link = (flags>>12)-1; if (link == n)` fixes bne operand order.
- 2026-11-13: match FUN_0019d250 (retry, 99.9% -> 100%, 480 B, returns state 1/2/4/6/7/8 from scene/mode checks): separate `case 1: return 1; case 2: return 1;` bodies and the `if/else` result form in both switches.
- 2026-11-13: match FUN_00350e10 (480 B, packs 6 team bytes of g_sides[g_9e9490] member[k].charaId/m05/m06 into an 8-byte buffer, then sets g_1de4318[0..3]): `(char *)&g_sides[0].member[k].field + idx * 0x248` per field gives a separate lui/addiu per field; `if (call != 0) { ...; return 1; } return 0;` gives the beqzl. Image identical, objdiff 98.2% (a4-a7 vs t0-t3 names, D_ vs g_sides+off relocs only).
- 2026-11-13: match FUN_0018ea60 (512 B, claims a g_charRes slot for a char id: sets g_charSlot/g_9bbc40, loads resource into member 0x78): `int s = f() & 0xff` plus `(unsigned char)s` index casts gave the right regs; if-chain not switch; callees 0x1a4b80/0x32d300 take 1 arg; `g_9bbdc8` via `(char *)&g_9bbdc8 + s*0x98` keeps the reloc name for 100%.
- 2026-11-13: match FUN_001890f0 (retry, 98.7% -> 100%, dispatches via D_363EE0/F20/F60 handler tables): the tail `if (!f()) s1 = -1; return s1;` gave bnezl + duplicated move; the ternary `s1 = f(...) ? s1 : -1;` gave the target beqzl/li s1,-1.
- 2026-11-13: match FUN_0034acb0 (retry, 98.2% -> 100%): `q = g_9bece0[g_1dfbe94].b` in each branch fixed the tail regalloc; `(s1 + (int)g_3d4098)` gave the offset-first addu.
- 2026-11-13: permuter results re-scored with the current compile.sh (gap.sh): all unported score-0 outputs, including the three from before the switch (0x181F40, 0x18B7C0, 0x19D050), still score 0. The port failures were permport's: (a) the permuter adds helpers (`inline T inline_fn(...)`) that permport dropped -> ported unit did not compile ("no match line"); now carried as `static inline <fn>_inline` (helpers = definitions not in the dir's base.c, used directly or via another helper). (b) definition lookup required the brace on its own line; `int f(char *a) {` now found. (c) 0x18B7C0 and 0x1482E0: image byte-identical, objdiff 99.8/99.7% only from relocation names: the target asm used `g_9bdc9d`/`D_009BDCA4` (an alias inside g_sides, re-added by the 0x307040 item, which also makes splat emit D_ labels there), the C `g_sides+0x14d`. Dropped g_9bdc9d (FUN_00203ea0 -> `g_sides[0].member[0].m01`). Not a permuter scoring problem: its scorer compares the bytes and was right. permport gained --retry and an ADDR filter. Ported via permuter: 0x142BB0, 0x181F40, 0x19D050, 0x205250, 0x205390, 0x1482E0, 0x18B7C0 (each fn.py check 100% + make verify).
- 2026-11-13: match FUN_0014b2f0 (retry, 99.6% -> 100%): param `unsigned short a` gave the `daddiu s4,zero,0x30`.
- 2026-11-13: match FUN_001a01e0 (side init, clears Side fields): m2c showed a 2nd arg 0xFF for FUN_0019fe60 but a1 was a stale register; the call is one-arg (no `li a1`). Second loop: init counter `j = 0` before the stores and `r = c` after the first two to get a0/v1 order.
- 2026-11-14: match FUN_001422c0 (retry): a0 is already fl, so the else-branch call is `FUN_00189f20(fl)` (direct jal, no jalr); null check as `if (r != 0) {...return 1;} return 0;` gives the beqzl/move-zero shape. Switch emits its own 6-entry jump table (--rodata 0x3dcd40 0x3dcd60).
- 2026-11-14: match FUN_00150940 (retry, ~95% -> 100%): if/else-if chain on g_gameMode (not switch: `bnel` with the next case constant in the delay slot), and every branch assigns g_stageId directly (no local r); `g_stageId >= 7` then `+= 2` reuses a0 without reload.
- 2026-11-14: match FUN_00332f20 (retry, 99.5% -> 100%): the last block is `case 11:`, not `default:` (an out-of-range id falls through to the epilogue); that alone fixed the a0/a1 switch-value register. Own 13-entry jump table (--rodata 0x4047e0 0x404820).
- 2026-11-14: match FUN_00197950 (retry, 95.7% -> 100%): `#pragma opt_unroll_loops off` kept the final 4x3 clear loop rolled; that loop is `((Obj97 *)p0)->v[0][j] = 0; ... p0 += 3;` (pointer advance only, no second local); `if (flags == 3) {...} else if (big) {...}` instead of an early `return` gave the `b epilogue; nop`.
- 2026-11-14: match FUN_00309a20: transforms 8 points (FUN_00309d70, 16-byte stride) and returns 1 if all x < 1728 or > 2368, or all y > 2272 or < 1824 (screen cull test); written as plain chained &&, matched first try.
- 2026-11-14: match FUN_001902f0 (per-side state machine on work->state 0/1/0x10/0x11/0x20/0x21, calls FUN_00323890 with per-side ids): switch cases in ascending source order (fallthrough 0 -> 1) gave the descending compare chain; write `side != 0` first and `b05 == 1` first in the inner ifs.
- 2026-11-14: match FUN_001543f0 (stage loader: loads stage file, parses 4-byte entries type<<24|off24 into g_92ef88/80/78): `switch` with cases written 0,1,2,3 gives the descending compare chain; locals declared n,i,tbl,p fixed s2/s3/s1 allocation.
- 2026-11-14: match FUN_003215d0 (0x3215D0, 704-byte unit): loader wrapper plus five vtable-referenced slot-init callbacks (func_00321640..00321820, must be defined in the same unit as the data refs them). A `switch (t)` with case 1 then case 2 gives the original test order; `short v = p[0]` re-extends (dsll32/dsra32) when only stored, `int v` when shifted; unsigned char prototype params make the callee mask per call.
- 2026-11-14: struct alias guard. scripts/struct_ranges.py derives 13 struct/array ranges from include/*.h (sizes/offsets from the compiler via a gap.sh probe; g_sides 0x920 and g_settings 0xE agree with the hand-entered sizes) and writes their sizes into calib/symbols.tsv; scripts/structguard.py lists symbols/D_ labels inside them with the member form; fn.py start/check/done refuse, `fn.py aliascheck`; pre-flight drops an interrupted attempt's uncommitted aliases and stops (exit 3) on a committed one. g_menuCtx (pointer) and the Actor pool (heap) have no address range. Sweep: 142 aliases in all 13 structs removed, users (88 matched units, 38 nonmatching attempts) converted; image byte-identical and all 88 units 100% in objdiff. The constant-offset cast `*(T *)((char *)&g + off)` changed 13 units (CW keeps base+off in a register); the member-address cast `(*(T *)&g.member)` reproduced the separate-symbol code everywhere. New members: CameraState.s40, Challenge.b30 (were padding). 21 nonmatching attempts that did not compile (alias type clashes with symbols.h) now do.
- 2026-11-14: re-scored the 21 parked attempts that compile again after the alias sweep (fn.py start/check, diffkind). None at 100%. Register-only >= 95% (parked tier picks them; none was in parked_tried): 0x14D700 96.1, 0x18A8C0 98.0, 0x18AB50 95.9, 0x33E170 98.8. Structural >= 95% -> retry: 0x1484D0 95.0, 0x158480 98.2, 0x336FE0 96.2, 0x353CE0 98.6. Stay parked (< 95%): 0x1549B0 70.5, 0x161680 91.2, 0x1654D0 61.7, 0x169590 92.1, 0x3112F0 63.1, 0x3114D0 94.2, 0x31F4C0 57.9, 0x324000 91.8, 0x32B7C0 39.7, 0x32BA40 91.4 (was 92.8), 0x339930 89.7, 0x353F20 93.3, 0x3551E0 91.9 (was 81.4). config/queue_pct.tsv holds the new values.
- 2026-11-14: match FUN_00349680 (0x349680, 720 B): two 10-entry draw loops over g_9bece0 (stride 34) plus a % / 20 cursor tail; per-loop block-scoped locals fixed the s-register order.
- 2026-11-14: match FUN_00178170 (0x178170, 736 B, retry from 98.3%): `int r = FUN_00163df0(); if (r == (int)g_9baf68 ...)` makes CW reload the global after the call instead of caching it in s0; then declaration order `int a, b; unsigned lim; unsigned char *st;` (separate assignments) fixed s1/s2/s3.
- 2026-11-14: match FUN_00320ef0 (0x320EF0, 768 B, retry from 96.4%): the jump table has 14 entries (`sltiu 0xe`); case 11 falls through into `case 12: return 1;`, case 13 is a `break`. Case 0 ends in `break` (not `return 0`), which fixed case 1's beqz/beqzl. The earlier attempt had wrong addresses from misreading `lui`+negative `%lo` (0x93f340 is g_stageId 0x92f340, 0x9cdc9d is g_sides[0].member[0].m01, 0x9c9dd0 is 0x9b9dd0); those calib rows were fixed. The unit needs `--rodata 0x403e70 0x403eb0`.
- 2026-11-15: match FUN_00327f10 (0x327F10, 816 B, retry from 99.6%): `c->x2 = c->x - rc->w / 2;` fixed the subtract registers (the `-(w >> 1) + x` form did not), and an all-`int` prototype `FUN_00323820(int, int, int, int)` (instead of short params) fixed the a1/a3 arg load order (MATCHING-TIPS "argument load order ... prototype").
- 2026-11-15: match FUN_0014c2e0 (0x14C2E0, 1024 B): FUN_00119288 is an unprototyped (K&R) 4/5-arg call (dli a1; 5th arg only in the 0x8150 call); a `for(;;){ if(f()==3) break; g(); }` avoids loop rotation; pass the stack array as a pointer, not `(int)`, to keep the delay-slot order.
- 2026-11-15: match FUN_00163e80 (0x163E80, 816 B, retry from 99.2%): the `FUN_0017fdd0` test is a one-case `switch (...) { case 0: ...; break; }` falling into the shared 0x5f0-decrement tail (beqzl + `b tail+4`), not if/else/goto.
- 2026-11-15: match FUN_0015f340 (0x15F340, 912 B): a branch block laid out after the main body is the `else` of `if (!(v & mask)) {body} else {clear}`, not an early goto; halfword byte extraction needs an `unsigned int` temp (`unsigned short` gave `sra` instead of `srl`); the 0x361D00 fallback is a rodata symbol (g_361d00).
- 2026-11-15: match FUN_00191dd0 (0x191DD0, 960 B): a CW `switch` with sparse cases tests them in REVERSE source order (source ascending 0..0x70 gave tests 0x70..0x10, then `beqz` for 0); `case 2: case 3: default:` shares one body; task_create takes 5 args (trailing `move t0,zero`).

## 2026-11-15: retry tier first each night round
- overnight.sh runs `batch.sh --tier retry N` before the todo pass in every round (shared N budget). test-batch ALL PASS (new scenario "overnight retry-first").
- Counts: skip went 4 -> 6 because two agents marked rodata-layout blockers `skip` (0x1983B0 on 11-13, 0x32F4B0 on 11-14, the latter 100% objdiff) instead of `fn.py block`. make status 2425 vs queue 2426: 0x30AFD0 is matched and verified but its K&R definition (`void f(a0, n) int *a0; Node *n;`) is not recognised by the definition regex in progress.py.
- 2026-11-15: match FUN_00353ce0 (retry, was 98.5%): moved the FUN_00357ec0 prototype out of symbols.h into each user; this caller declares `short`, the others `unsigned short`.
- 2026-11-15: match FUN_00336fe0 (retry, was 96.2%): `if (g_9e9738 || g_9bd590) return 0;` plus `if (o0 == 0) { if (o1 == 11) return 1; ... return 0; } return 1;`. The first `start` had no --rodata (jump tables 0x404BA0-0x404BF0), so fail + start again. objdiff shows 99.9% only because the jtbl label names differ (@53 vs jtbl_); make verify: image byte-identical.
- 2026-11-15: match FUN_003054d0 (retry, was 99.5%): FUN_0014d0e0 is `void(void)` (its matched definition). The saved attempt passed g_gameMode/1, so CW used a0 for the case-1 compare constant. No-arg calls fixed it; a0 holds 1 only by chance, left over from the earlier `g_9e9738 = 1`.
- 2026-11-15: match FUN_00329960 (0x329960, ~16 checks, over the 6 limit): state-machine scene fn (g_1dcf2a8 = 0,16,32,33,34,48). Small local initialised arrays (int[3], int[4], short[4], short[9]) have their templates in .data (0x3D16D0-0x3D1720, `--rodata`); declaration order w1, w0, sh4, tbl9 gave the right stack layout. 9-loops are `unsigned` (sltiu), the 4-loop `int`; clear loop must be a do/while with a pointer (else unrolled 3x); case 48 needs `case 0,1,2` ascending plus a separate `default`; `break` (not `return`) at the end of case 34. Registers: `j = 0; pw = w0; ps = sh4;` before the loop and j declared last. objdiff 99.5% only from a4/t0 naming of $8; make verify: image byte-identical.
- 2026-11-15: match FUN_00151cb0 (0x151CB0, 3 checks): sprite-quad vertex setup, sibling of FUN_00151af0 (camera parallax offset). Declaring all float temps (`float x, y, w, h, x2, y2;`) at the top and assigning later fixed the $f5/$f6 swap; duplicating the 0x40/0x5c (and 0x28/0x60) stores in both if/else arms gave the delay-slot store.
- 2026-11-15: match FUN_0015d110 (0x15D110, 4 checks): spawns the 0x15CF70 task and builds 4 quad vectors via FUN_0015ca40 (side 0/1). Needs `#include "divcheck.h"` and `800 / (o->b40 = 40)` (a separate local d got constant-folded and dropped the div/break); task_create takes a 5th arg 0; 8 separate V4 temps (one per call) with struct assignment into o->f[i].
- 2026-11-15: match FUN_00305090 (0x305090, 7 checks): validates a 0x40-byte record copy (type flags 0x100..0x1000000 in a&~0xFF). CW emits switch case tests in REVERSE source order; case labels that share an entry (li; b; sw + beql-skip block) are one body: groups {0x100,0x200},{0x400,0x800,0x200000,0x400000},{0x1000,0x2000,0x800000,0x1000000},{0x4000},{0x8000..0x40000},{0x80000},{0x100000}. Call result into a local (`r = charRes_get(b); if (d->f0 != r)`) stops the f0 load being hoisted above the call.
- 2026-11-15: match FUN_00180740 (0x180740, ~16 checks): fighter hit-state handler (flag bits 0x80/0x40/0x20 of +0x4F0). Fields strided in g_sides that the original used as separate symbols need `*((unsigned char *)&g_sides[0].b05 + i * 0x248)` (and `(char *)&g_sides[0].member[0].s0c + i * 0x248`) to keep the folded base; a `short v` / `unsigned char w` pair of locals fixed addu operand order. FUN_0015c870 is called with 6 args here, so symbols.h now declares it unprototyped.
- 2026-11-15: match FUN_00208770 (0x208770, 5 checks): menu cursor/page handler (B(0x62) state 0..4). Switch case tests come out in reverse source order, so write bodies 0,2/1,3,4 in source (`case 2: case 1:` gives the target compare order 1 then 2); if/else branch order decides which arm falls through (`if (B61 != 0)` first).
- 2026-11-15: match FUN_00320900 (0x320900, 5 checks): scene load state machine (switch on g_1dc03e0, 14 cases, jump table 0x403e30). A unit with a local initialised array AND a jump table needs both ranges: `fn.py start ADDR --rodata 0x3d0c70 0x3d0cc0 0x403e30 0x403e70` (.data template + .rodata table). Case 1's early exit is `if (f()) {...} break;` (not `return 0`, which turned the next case's beqz into beqzl).
- 2026-11-15: match FUN_00146b50 (0x146B50, retry, 1 check): hit-box overlap test with a debug rectangle draw (g_9ba208 & 0x800). From 96.4% to 100% with two changes: the compare written as `dx <= qw + w2` (gives slt at) and the right vertex order (v[1]/v[7]/v[9] = y-h2, v[3]/v[5] = y+h2).
- 2026-11-16: match FUN_003061f0 (0x3061F0, 4 checks): 6-entry menu update (g_1dde8f0 cursor, g_1dde818 state 0/1/2; 44-byte entries at 0x403430). Needed `case 4: case 5:` order, `(x != 0) ^ 1` for the toggle, two separate pointers (q for string, p for x/y) declared q,p, and g_1dde8f0 read as `*(signed char *)` only for the 0x3365e0 argument.
- 2026-11-15: FUN_0033c510 (0x33C510, retry, 3 checks): function objdiff 100% (FUN_0033cc90 takes an int: `cc90(v)` for cases 4-6, `cc90(7)` for case 7; `g_9e95c0 = 0` written before `g_1dde818 = 1`), but the image differs. The 36-byte jump table at 0x404E40 is followed by g_404e68, and the unit cannot own it alone (16-aligned --rodata END, CW pads each object to 16). Blocked on infra, same as FUN_00148e90; code in nonmatching/fun_0033c510.c.
- 2026-11-16: match FUN_00303d60 (0x303D60, retry, 1 check): copies n 28-byte vertices to a stack buffer minus the camera view origin (y flipped as 480-y when g_1d11500), then FUN_0019f450/3e0. Was 95.8% with every register shifted by one: the function takes a 3rd arg (callers load `lw a2,0x7c(obj)`) and passes `(buf, n, tex)` through to the callees.
- 2026-11-16: match FUN_00337e70 (0x337E70, 6 checks): scene-state switch on g_1dde818 (11-entry jtbl 0x404C70, --rodata 0x404C70 0x404CA0). Inner switch chain is emitted in reverse source order (write cases ascending to get 25..0); literal args 24/25 get constant-folded from the compare register (write literals, not the global); an `if (f()) return;` with nothing after gives `beqz; b end`.
- 2026-11-16: match FUN_003303d0 (0x3303D0, 4 checks): mode-select scene state switch on g_1dde818 (0,9,1,2,4,5 in ascending source order). Store `g_1dde7c0 = 3` after the table lookup; keep g_1dde808 in a local across the task fields (else it reloads); FUN_0030d630 declared `()` since case 2 calls it with stale a0; test `!= 11 && != 7 && != 10` first.

## 2026-11-16: parked phase, tooling step
- diffkind, check_nonmatching and nmref compile through gap.sh (the build's pipeline). 0x32CC50 was "exact" under the old diffkind and is register 27/96 now; no parked row is "exact" or "error" any more.
- docs/PARKED.tsv is generated by scripts/parked_survey.py (432 parked rows after this step).
- Section alignment: no SUBALIGN(16) on .main, scripts/align_pieces.py aligns raw pieces by their start and trims gas's size padding; fn.py --rodata ranges 4-aligned. Matched: 0x148E90, 0x3212A0, 0x32F4B0 (was skip), 0x33C510 (was blocked), 0x31FF10, 0x190DD0, 0x14D2F0 (was blocked). 0x1983B0 skip -> todo (blocker gone; draft never built). 0x13B010 stays blocked (82.6% code, its data0 template still lands 0x10 off).
- progress.py counts K&R definitions (0x30AFD0); make status and the queue agree again.
- 8 non-compiling attempts repaired (447/447 compile); 7 SAME under nmref, 0x32DC80 never compiled before and scores its stored 75.8%.
- Group tests (parked phase plan step 4): B, smallest member 0x31EA90: CodeWarrior inline asm (`asm { }`, `asm void f()`, `asm("...")`) compiles under mwccgap but is no lever (block instructions are scheduled/folded with the rest, empty block no barrier, `#pragma optimizewithasm off` no effect) -> the 14 B rows below 80% deferred, 4 above stay parked. I, smallest unrolling member 0x166EB0: matched (explicit pair copy loop that CW keeps rolled) -> group I stays in the parked tier; technique in docs/PARKED-GROUPS.md and MATCHING-TIPS.
- Parked tier built: batch.sh --tier parked, deferred status, fn.py brief/inflight, overnight fall-through; test-batch ALL PASS (76 checks).
- 0x332980 retry: 97.6% -> 99.4% (writing one g_1dde7f0[j] use as a raw cast stops the CSE and fixes the case-2 register assignment); left: the task_create loop's i copy register; stays nonmatching.

- FUN_00340870 (0x340870) matched: grid-cursor input handler (3/6 column modes). Tips: switch compare order is reverse of case-label source order; hoisting x=cur%N and putting (signed char) cast inside each branch of a call matched.

- FUN_00333300 (0x333300) matched on attempt 5: 2-player selection screen state machine (states 0/1/2/9). Tips: `g_x++ > 30` (not `>= 31`) gives the `slti at` form; a trailing `g_a |= 1; g_b = 1;` order lets the lbu hoist above the sb; two-symbol address overlays need a cast of the existing symbol, not a new tsv row.

- FUN_00182d40 (0x182d40) matched on attempt 5: actor state-end handler. Tips: a volatile field read once into a local (`w = o->f538`) and reused for the first test and the later store removes the extra reload; inline `(id & 0xC) >> 2` expressions instead of locals gave the original and/shift order; 0x1DFBEDC is g_challenge.w0c.
- 0x3106e0 FUN_003106e0 matched (scene tick, playStyle 0/1/2 winner logic, attempt 6 of the checks): outer playStyle must be an if-chain (`!=0`, `==2`, `==1`, else), inner switches ascending (CW emits tests in reverse source order); FUN_0018a1c0 declared int + `n = f() & 0xff; t = n;` for the tail; the `g_9bda00 = -1` store goes after the two member stores. New symbols 0x30e8c0/0x30e8d0 (scene fns).
- 0x134000 FUN_00134000 matched: two-case (kind 0/1) icon-draw loop; inline-duplicated (idx<41?idx:idx-1) expr (macro), unsigned short t0/t1 args, init l after loading kind.
- 0x1338a0 FUN_001338a0 matched (kind 0/1 select-panel draw, attempt 8): CW emits switch tests in reverse source order, so write `case 0` first and 2/1 last; shared `default: case 1: case 2:` body keeps the default branch to the same block; `idx >= 41` branch first then the div-by-7 path; t0/t1 unsigned short. New symbol 0x415998 (state table).
- 0x338b80 FUN_00338b80 matched (menu-help draw, 26-case switch + 12-case inner switch, attempt 6 of the checks): jump tables owned via cfiles rodata 0x404cd0-0x404d68; case 24 duplicates case 0 body (no merge); list all 12 inner cases (not default) to get a table; a shared else block lands last when written `if (!a && (b||c)) T else A`; `case 1: case 2:` before `case 0` reproduces the 0,2,1 test order; table symbols g_3d2xxx at each 20-byte-stride base, flags are g_practice members.
- 0x3543f0 FUN_003543f0 matched (challenge-mode per-type AI step, 14-case switch on g_challenge.w18; retry 98.2% -> 100% in one check): branch threading is inverted from intuition here: a nested `if (a) { if (b) {...} } return 0;` gives the threaded `bnezl/beqzl end; move v0,zero` on the outer test, an explicit `if (!a) return 0;` gives `bnez; nop; b end`. Case 4 needed `if (g&0x1f) { if (rand%16==0) { ...; switch (no default); return 0; } } break;` (rand miss returns 1); `g_9bda60 > 1` (short) gives `slti at` vs `>= 2` giving `slti v0`.
- 0x341cc0 FUN_00341cc0 matched (retry 99.9% -> 100%, 2 checks): early return on the u8 g_1dde818 written `if (g <= 2) return;` gives the target's `slti at` (`(int)g < 3` gave `slti a1`); volatile reads of g_1ddea94/aa8/aac/ea78 done locally with self-referencing macros `#define g_x (*(volatile T *)&g_x)` so other units stay unchanged.
- 0x32d410 FUN_0032d410 matched (char-slot loader state machine on g_1dcf360, 14 states with fall-through, 2 checks after build fixes): put `case 0xFF: break;` LAST in source so CW emits the compare chain 13..0 then 255 (an early `return` before the switch gives a jump table instead); the 256-byte local buffer sets the 0x140 frame; declare callee args as char*/int* (no int casts) to keep the per-call `addiu a0,sp,64` instead of a hoisted copy; g_sides[i].member[j].charaId reads.
- 0x183c40 FUN_00183c40 matched (per-side member input-table selector: 2 local templates T[8][8], A[2][16] in .data via --rodata 0x363cf0 0x363db0, 5-way mode if-chain; 5 checks): the outer counter spilling to the stack (frame 0x170) needs s-regs for `char *p = (char*)sd; p += 4` (k loop, `k = 0` declared before `p =`) and a separate `q = s3->f268` assigned right after s3; `FUN_00171b30` returns unsigned char (andi 0xff before the u16 s1). 0x1DFBF14 is g_challenge.b44 (alias check).
- 0x149df0 FUN_00149df0 matched (2288 B, object edge-trigger/flag updater, 4 checks): per-flag `n = H(o,off); if (cb(...)) { n==0xffff ? set : clear; return (short)n; }` via macros; u16 flag clears need mask `0xffff ^ bit` (andi, not addiu+and); args for the FUN_0018a010 calls preloaded into `int x; unsigned short y;` (x declared first -> s3) so no andi on the int flag.

## 2026-11-17 — 0x196410 row split; skip is human-only
- 0x196410 (skip, set by the 2026-11-16 batch: "13 j-thunks, needs a split of the row"): the agent was right that the row spanned several functions, wrong that they cannot be C. The 1440-byte row held FUN_00196410 (0x270 bytes), 13 16-byte `j f; nop` callbacks at 0x196680-0x196740 and FUN_00196750 / FUN_00196860; the 13 are the function-pointer table 0x366040 that FUN_00196410 calls through `jalr`. CW does emit such tail-call thunks (9 matched rows, e.g. FUN_00140740 = `void f(void) { FUN_00140750(); }`). hidden.py had rejected 0x196680 as `jtcase` (the parent loads the table) and its walk follows the thunk's `j` as an in-function branch. The 15 starts are `manual` rows in config/extra_starts.tsv (kept by `hidden.py --write`); 0x196410 is todo at 624 bytes and the 15 new rows are todo. Image byte-identical; game functions 2478/3015. The same jtcase rule rejects 116 more pieces in 16 parents with no register `jr` (mostly inside matched units whose C holds them): left alone, see docs/TOOLS.md "Hidden functions".
- `fn.py skip` now requires `--human` (exit 2 otherwise); the match-function skill tells agents to `fn.py block` with a concrete reason and says size is not a blocker. batch.sh no longer calls skip itself: an Opus escalation that ends without a result now parks the row directly (the old skip was overwritten by the stop-loss park anyway). test-batch scenarios skip/retrypark.

## 2026-11-17 — callback-table parents split; safe regeneration; size-only skips to retry
- The 7 unmatched parents whose callback functions hidden.py had rejected (jtcase) are split with 29 `manual` starts taken from the data references: 0x156D50 (1), 0x158480 (1), 0x158E30 (1), 0x17D2E0 (15 tail-call stubs), 0x194E10 (8), 0x327240 (2, todo, no attempt), 0x356000 (1). The six parked attempts held these functions; they were split per function (func_00XXXXXX -> FUN_00xxxxxx, macros expanded) and re-scored with fn.py start/check: 21 matched (0x156D50 itself, 0x1585B0, 0x158F60, 0x17D4F0-0x17D770, 0x194E60, 0x195000, 0x195020). Parked again with their own scores: 0x158480 99.7%, 0x194E10 99.5% (was 84.1% with the helpers), 0x158E30 95.3%, 0x356000 91.4%, 0x17D2E0 82.5%. Todo with their attempts: 0x156FC0 94.2%, 0x194E70/EC0/F10/F60/FB0 84.1%, 0x3561A0 68.8%. Matched parents (9) left alone.
- hidden.py --write merges (never drops, never adds inside a C unit); gen_queue.py keeps header, names, notes and hand-set rows (gcc-unit 0x20ED00 had been dropped); regenerated QUEUE.md = hand-patched one apart from row positions of the split rows and 136 refreshed callee names; idempotent.
- The 7 size-only skips of batch 20261116-220211 are retry rows (Opus first); batch.sh's per-item timeout and turns scale with size (3x above 2 KB).
- Progress: game functions 2499/3044 (82.10%), bytes 55.77%.
- Noted, not changed: calib/symbols.tsv has two stray labels at function addresses, s_3465e0 and s_352240 (added with the 0x34B170 and 0x3540B0 matches), so splat names those functions s_...; QUEUE.md keeps FUN_ names.
- match FUN_0033ea40 (0x33EA40, 2176 B, ex-skip): menu state machine, two jump tables owned via --rodata 0x404f10 0x404f70 (state-4 table precedes state-1 table in rodata yet straight source order matched).
- match FUN_001810e0 (0x1810E0, 2368 B, ex-skip, 3 attempts): actor state handler, local u8[8] template owned via --rodata 0x363c90 0x363c98; levers: `flags = 0` declared before the array, u8 count copied to an int for the 0x102 call (no extra andi), array_setS16 value declared int, shared `return r` after the 0x1000 if/else.
- 0x194F60 FUN_00194f60 matched with `(uchar)(b-15) > 12` (not `>= 13`); same fix should apply to 0x194e70/0x194ec0/0x194f10 (99.4% slti at vs v0).
- match FUN_00156fc0 (0x156FC0, retry, 1 attempt): 95.7% -> 100% by writing the `a0[1] == 1` test as a one-case switch (beql + b with duplicated lhu).

## 2026-11-18: nightly report decisions (attempt limits, routing, sign-in checks)
- Night of 11-17: 2499 -> 2523 functions (82.88%, 56.50% bytes). Retry tier: 0x33EA40 and 0x1810E0 matched (Opus); 0x13FAF0 99.3, 0x352240 98.3,
  0x33D070 95.8, 0x206DF0 90.6, 0x312CB0 81.5 parked. None came near the scaled timeout (4-14 min, 20-33 turns of 360): all stopped on the 3-attempt limit.
  Run ended at 08:18 by a machine shutdown while sleeping for a usage limit (not the cap).
- Retry/parked tiers: attempt limit 6 for rows already >= 95%, else 3 (batch.sh tier_limit; OPUS_LIMIT_HI, LIMIT_HI_MIN).
- 0x13FAF0 queued for the permuter by hand (tgt/side s1/s2 swap; diffkind says "structural 9 non-register, 27 register" because the two prologue
  moves follow the swap, so batch.sh had not routed it). Parked-tier peek now skips rows queued in or running in the permuter.
- 0x337230 parked at 0% (stub only) -> todo, note: --rodata ranges are 4-aligned now, so the unit can own its 3 jump tables.
- Sign-in: scripts/authcheck.py; batch.sh exit 10 (pre-flight signed out, or an auth failure after an item), overnight.sh stops on 10 without
  sleeping, pre-flight warns within 3 days of expiry; nightly.sh start checks too and passes ~/.config/kofxi/claude.env (long-lived token from
  `claude setup-token`) as EnvironmentFile. docs/TOOLS.md "Sign-in for the nightly unit".
- test-batch: new scenarios (attempt limits, signed out / expiring / auth failure in batch and overnight, usage limit with the routine sign-in
  warning still exit 7); the test's git excludes now include the user's global excludes. ALL PASS, 108 checks.
- match: FUN_00337230 (0x337230) on retry. The "register allocation" near-miss was a wrong argument: the case-1 calls pass 7 (target reuses
  the `li a1,7` of the `o2 != 7` compare as the argument), not 0; plus case 7's call order inverted, `case 7: break;` in the o2 switch
  (jump table of 8), `>= 544` (slti v1) and the p[4] load hoisted into a local.
- match: FUN_001380f0 (0x1380F0). Two jump tables at 0x3DC690/0x3DC6B0 (`--rodata 0x3dc690 0x3dc6c8`; lui 0x3e + addiu -0x3970 is 0x3DC690, not 0x3EC690).
  FUN_0013adf0 call needs the sibling prototype (f1,f2 after the ints) for the `mov.s f14,f13` delay slot; `if (x == 0) {..}` with no else
  matched only as `switch (x) { case 0: ..; break; }` (beqzl shape); kind switch bodies in order `case 0: case 2:` then `case 1: case 3:`.
- match: FUN_00324260 (0x324260). Retry: volatile-cast reads of g_cam.viewLeft/viewTop kept both lh up front (99.4% -> code 100%); the unit also needed `--rodata 0x403f00 0x403f34` for its 13-entry jump table.
- match: FUN_001986e0 (0x1986e0). LZ unpack, 8 unrolled flag-bit steps each with a 16-case fallthrough copy switch (8 jump tables, --rodata 0x3de9a0 0x3dec14, added to cfiles.tsv by hand after a plain `start`); char* src/dst (lb), `unsigned char *g = g_9bae00` hoists the flag base, early-out path uses an uninitialised state pointer (s0) as in the original.
- match: FUN_00346c60 (0x346c60). Parked retry: explicit `return;` after the inner if/else of the arg==9 arm keeps the unthreaded `b end` at 0x346ec8 (99.9% -> 100%).
- match: FUN_00157f40 (0x157f40). Parked retry: the case-1 inner test is `(q->h60a & 0xff) == 1` (the loaded halfword, not s->dc), and the unit needed `--rodata 0x3dd2b0 0x3dd2d0` for its 8-entry jump table (99.9% -> 100%).
- match: FUN_001941f0 (0x1941f0). Parked retry: the second E10[] access is indexed from a different base, `&((struct E10 *)(a + 0x319))[d]`, which gives index-first addu (99.9% -> 100%); the dead `off = d*10` local must stay.
- match: FUN_0013ce20 (0x13ce20). Parked retry: the switch default passes `1` as the 4th argument too (`a3` set by the last case compare `li a3,1`); the earlier 3-argument default left the compare in `v1` (99.8% -> 100%).
- match: FUN_00158480 (0x158480). Parked retry: s2/s3 swap fixed by writing `s = o->p;` before `x = a->a;` (source statement order, not asm load order); declaration order had no effect (99.7% -> 100%).
- match: FUN_0019d430 (0x19d430). Parked retry: `daddiu a0,zero,1` came from `unsigned short x, s` plus ushort prototypes for FUN_0019eae0/FUN_0019eb30; the unit also needed its jump table range (`--rodata 0x3def80 0x3defa8`), missing in earlier attempts (99.7% -> 100%).
- match: FUN_00203b00 (0x203b00). Parked retry: menuctx.h `s->tbl[s->f65 + t*16]` fixed the `f65+base` addu; the remaining swapped addu needed `int k = t * 0xC00;` as a separate earlier statement (99.6% -> 100%).
- match: FUN_00346610 (0x3465e0 unit). Parked retry: the two argument-less FUN_001a48c0() calls really pass 2 and 13 (a0 left by the compares `v == 2` / `v == 13`); explicit args matched on the first attempt (99.6% -> 100%).
- match: FUN_0030a2b0 (0x30a2b0). Parked retry: copied the shape of matched siblings FUN_0030a190/FUN_0030a3f0: `v = s->f11c;` reused as a local before the FUN_00309e20 call gives the a3-first arg load order (99.6% -> 100%, first attempt).
- match: FUN_0033a9b0 (0x33a9b0). Parked retry: `if (v > 4)` instead of `v >= 5` put the slti in `at` (99.5% -> 100%, first attempt; MATCHING-TIPS slti-at tip).
- match: FUN_0033c200 (0x33c200). Parked retry: FUN_00302ae0 takes (str, x, y); passing params b, c through on every call keeps a1/a2 live so a&0xffff lands in t0 (99.5% -> 100%, second attempt).
- match: FUN_001802a0 (0x1802a0). Parked retry: `unsigned short idx` with plain `idx += N` / `tbl[idx]` (no `& 0xFFFF` masks) keeps idx in s1 on every path (99.5% -> 100%, third attempt).
- match: FUN_00182330 (0x182330). Parked retry: the earlier 0x30000000 switch value got its own local instead of reusing loop-1 index `i`, which fixed the a2/a3 swap of i and q (99.5% -> image byte-identical, sixth attempt; objdiff 99.9% only from D_00363CC8/D_00363CB0 label names).
- match: FUN_0019f780 (0x19f780). Parked retry: merging the g_9e9478 test and the t-6<3 range check into one `||` early return fixed the `move; b; nop` block; the unit owns its 3 jump tables with --rodata 0x3df310 0x3df370 (image byte-identical, objdiff 99.9% from jtbl label names only; first attempt).

## 2026-11-19
- 06:15 exit 3 on 11-19: parked-tier item 0x332980 was cut off by the usage limit after `fn.py done` had passed (verify byte-identical, nonmatching/
  git rm'd) but before its commit; `fn.py recover` then failed the "interrupted" attempt, rewrote nonmatching/fun_00332980.c beside the staged
  deletion (D + ??), and the agent had also appended a tip to docs/MATCHING-TIPS.md. Recovered by hand: match: FUN_00332980 (0x332980), 99.4% -> 100%.
- batch.sh/fn.py: `fn.py donepending` lists units whose row is matched but src/ is uncommitted; batch.sh `finish_done` (pre-flight and after each
  item, before recover) re-checks each with `fn.py check` and commits the match (recording a parked-tier attempt as matched). `fn.py fail` and
  `inflight restore` unstage the saved attempt (`git reset -- nonmatching/<unit>.c`), so a restored row is tracked and committed as bookkeeping.
- Shared docs: agents no longer edit docs/ beyond one LOG.md line in their match commit (skill rule; technique notes go in the queue note or
  LOG/commit message; passes update MATCHING-TIPS). batch.sh `doc_strays` saves an uncommitted docs/ edit (not QUEUE.md/MODELS.tsv) as
  build/stray/<stamp>/<when>-docs__<file>.patch and reverts it, instead of stopping on a dirty tree. The 0x332980 tip is in
  build/stray/manual-20261119/docs__MATCHING-TIPS.md.patch (not applied).
- test-batch: scenarios parkedrm (cut-off parked item with a staged deletion) and doneint (cut-off after `fn.py done`, plus a doc edit); test
  commit turns 4 parked rows into todo when the queue has none. A run hung in "overnight past-cap limit": the stub's fixed reset "Nov 20, 5am"
  was now inside the cap, so overnight.sh slept 31495 s. Stub reset times are now relative (now + 7 days / now + 2 min), new scenario
  "overnight within-cap limit", and timeouts: 45 min overall (a full run is ~35 min), 10 min per batch/overnight call (docs/TOOLS.md).
- test-batch ALL PASS (133 checks, 34 min).
- Applied the 0x332980 store-lever tip to MATCHING-TIPS. batch.sh `commit_doc_guard` (after each item, also a cut-off one): a docs/ change
  in the agent's own commits other than QUEUE.md/MODELS.tsv is saved as build/stray/<stamp>/<addr>-committed-docs__<file>.patch and amended
  out of HEAD (`--only` those paths). Exception: a LOG.md change that only adds lines (<= LOG_ADD_MAX, 4), the skill's match-commit LOG line.
  test-batch scenario doccommit; ALL PASS, 140 checks.
- match FUN_0012f700 (0x12F700): the c compare's `bnel v0,a2` order came from reading the field into a temp (`int t = g[i].c; if (t == c)`), not the compare form (99.3% -> image match); sizing g_415200 (0x300) in calib/symbols.tsv removed the D_ relocation-name diff (99.5% -> 100%).
- match FUN_0013faf0 (0x13FAF0): declaring `side` before `tgt` fixed the s1/s2 swap (99.3% -> 99.6%); moving `tgt = 0;` before the first call (`r = FUN_00171ab0(...)`) put `move s1,zero` in the jal delay slot (99.6% -> 100%).
- match FUN_0020dda0 (0x20DDA0): the "u16 temp in t1 vs a0" diff was a missing 6th argument: FUN_0020dcf0 takes the u16 as arg 6 (t1, symbols.h prototype, as in sibling FUN_0020de20); passing `c` matched (99.2% -> 100%). A temp landing in t0-t3 hints at an unused extra call argument.
- match FUN_0013f360 (0x13F360): parked group J; writing the switch-case thresholds as `v > K-1` instead of `v >= K` put slti in at (99.2% -> 100%, first try, MATCHING-TIPS line 243 lever).
- match FUN_0018ce80 (0x18CE80): parked group F; `int side = (unsigned char)(...)` instead of an `unsigned char` local fixed the side/p s0/s2 swap, with `short *p` scoped inside the outer loop (99.1% -> 100%).
- match FUN_0014c130 (0x14C130): parked group D; `int t = g_9cb26a & 7` (no compare mask) and indexing the second table select by the just-stored global `g_35e080[g_415d88]` (CW forwards the stored value as per-branch `andi a3,0xff`) instead of t or an inline param (98.9% -> 97.4% via inline(g_415d88) -> 100% written out directly).
- match FUN_00180e60 (0x180E60): parked group L; declaring FUN_0017fed0's third param `unsigned char` instead of `int` made CW set a0/a1/a2 in order (lw a0 in the beqzl delay slot) instead of hoisting the lbu a2 (98.9% -> 100%, first try).
- match FUN_00192190 (0x192190): parked group D; the "0x60/key register" diff was a hidden call argument: `FUN_00155ca0(arg)` keeps the function argument live in a0 through the switch chain, so CW puts 0x60 in a1 and the key in a2 (98.7% -> 100%).
- match FUN_0013e5e0 (0x13E5E0): parked group D; the null path has no return statement at all (falls off the int function), so CW returns the call result left in v0 and puts `ld ra` in the beqzl delay slot; `return 0`/`return (int)o` emitted `daddu v0,zero,zero` (98.6% -> 100%, first try).
- match FUN_0020c040 (0x20C040): parked group E; copied the shape of its matched twin FUN_0020d380: `p = *(__int128 **)&g_1c0a490` re-read into the same local before the indexed store makes CW load the pointer before the index (98.5% -> 100%, first try).
- match FUN_00357420 (0x357420): parked group M; declaration order of the 0x248 index temps decides it: `o = (side ^ 1) * 0x248` before `me` puts the xori ahead of the me chain (92.6% -> 99.4%), then declaring the `m = b03[o]` load before `me = side * 0x248` gives the g_sides+3 base a0 (100%).
- match FUN_003342d0 (0x3342D0): parked group K; copied the shape of matched sibling FUN_00331ca0: global g_1dde7c8 used directly in the switch and call args (no local n) with prototype `(void (*)(), int, signed char, int, int, int)` and no `(int)` cast on the fn pointer fixes the lui a0 scheduling (98.5% -> 99.9%); the rest was the two jump tables, owned with `--rodata 0x404890 0x4048e0` (100%).
- match FUN_00153150 (0x153150): parked group D; `int n = *tbl++; int bad = n < idx;` as named locals gives `lhu v1` + `slt v0` (85.6% -> 90.9%), then body-first `if (!bad) {...; ret = 0;} else ret = -1; return ret;` gives the bnezl polarity (100%).
- match FUN_0016e550 (0x16E550): parked group L; the hoisted `addiu a0,s1,0x507` was CW CSE-ing two identical address expressions: reading the byte as `*((unsigned char *)obj + 0x507)` but storing 0xFF through the struct view `((V507 *)obj)->b` gives `lbu/sb 0x507(s1)` and the bnezl delay slot (98.4% -> 100%).
- match FUN_003530f0 (0x3530F0): parked group F; `y = 240 - h/2 - 16` folds to 224 - h/2 and a separate `y -= 16` gets sunk into each call; a `static inline int center(int c, int s) { return c - s/2; }` helper with `y = center(240, h) - 16; x = center(320, w);` keeps subu then addiu -16 and gives target s0=x/s1=y (98.3% -> 100%).
- match FUN_00333930 (0x333930): parked group J; the late `addiu t0,v0,0x90` came from copying g_1dde7c8 into a local `n` for the inner switch/args: using the global directly (`switch (g_1dde7c8)`, `FUN_0032ff70(FUN_00333d60, 0, g_1dde7c8, -512, (g_1dde7c8 - 1) * 32 + 144, 300)`, prototypes `void (*)(), int, signed char, ...` as in sibling fun_00332980) gives the target order (98.2% -> 100%); the jump table needs `--rodata 0x404850 0x404870`.
- match s_352240 (0x352240): parked; casting the second of two identical `FUN_00156380((int)FUN_003303d0)` calls to `(unsigned int)` stops CW CSE-ing the function address into s0 (target rematerializes lui/addiu); fill-loop test `i >= 33 && i <= 37` instead of `i > 32 && i < 38` gives the sext temp a0 and `slti v0` (98.3% -> 99.9%); the two jump tables need `--rodata 0x405590 0x4055D8` (unit was first made without it).
- match FUN_00335d40 (0x335D40, unit also holds FUN_00335d70): parked group L; `FUN_003367c0` takes two args (siblings fun_00331ca0/fun_003303d0 pass `x, 2`): `g_9cb288 = FUN_003367c0(g_9cb288, 2)` lets CW reuse the `== 2` compare constant in a1, so `li a1,2` comes before `sw g_1dde808` and the sw fills the bne delay slot (98.2% -> 100%); the jump table needs `--rodata 0x4049B0 0x4049C8` (unit was first made without it).
- match FUN_001530c0 (0x1530C0): parked group D; the compare result is a variable: `int r = *tbl < idx;` declared BEFORE `base = tbl + 1`, then `if (!r) {copy; r = 0;} else r = -1;` gives slt into v0 + `bnezl v0; li v0,-1` (98.1% -> 94.0% with r after base -> 100%).
- match FUN_002094c0 (0x2094C0): parked group D; the store is a 2D array view `((unsigned short (*)[0x200])&g_9bf242)[c->f5C][c->f64 + c->f20 * 256 + c->tbl[c->f5C * 16 + c->f65] * 16]` written inline (no locals): the row base is added last and f64 loads before f20 (98.1% with locals and a flat byte offset -> 100%).
- match FUN_0012fb50 (0x12FB50): parked; result var `f` with every switch arm but 0x4000 ending in `f = ...; break;` (group +/- 0.001f*cnt, default `f = FUN_001a0560()`) and `case 0x4000: return x;`, then `return f`: no join block at the group tail and the t0/a4 temp fixed itself (98.1% with returns in every arm; all-break with `f = x` coalesced f into f12; only the group breaking moved the body below the switch).
- match FUN_00340680 (0x340680): parked group M; the last call is a `static inline` helper `drawC(p, k, x, y)` with `x -= D_3D3834[k][0] >> 1;` as its own statement before `FUN_00302ae0(p + k * 12, x, y)`: passing a+64 as parameter x fixes the a1/v1 allocation (98.0 -> 98.2%) and the separate statement puts the table load before p+k (-> 100%).
- match FUN_0033dfc0 (0x33DFC0): parked group J; the side flag is an `unsigned char f = a & 1;` reused in place, `f = f ? 3 : 0; n = f;`: the ternary lands in f's register (v0) and the uchar copy gives the `andi s1,v0,0xff` (97.9% with an int f and `n = f ? 3 : 0` -> 100%).
- match FUN_0031c510 (0x31C510): parked group E (misfiled: the diff was a spill, not globals); stack arg a20 declared `long long` and stored to an int field: the truncated copy (lw of the low word) stays live in a register across the memcpy call and is spilled via sq/lq to 0xb0(sp), frame 0xd0 (97.8% with int a20 reloaded from its arg slot -> 100%, first try).
- match FUN_001a10a0 (0x1A10A0): parked group E; g_9be4b0 is one 16-byte union (q / h{a:15,hi:1} / b{pad0, p:7, b:1}) like FUN_001a0f90, and the bit-15 store goes through the byte view `g_9be4b0.b.b = 1` instead of a separate g_9be4b1 symbol (alias row removed): the separate symbol hoisted its lui 2 insns early (97.6% -> 100%).
- match FUN_00300f90 (0x300F90): parked; the -2 case written `if (g) { call(); } else { g = 1; continue; } return;` gives the target's jump to a shared `b epilogue` join before the default block (97.6% with `if (g) { call(); return; } g = 1; continue;` -> 100%, first try).
- match FUN_00177420 (0x177420): parked group D; CW fills the epilogue's `ld ra` into a branch-likely only for a `return` statement branch: early `if (g == 0) return;` plus `break` (not `return`) for both loop exits gives the target's beqzl on the null check (97.5% with returns in the loop -> 100%).
- match FUN_00342a40 (0x342A40): parked group J; reuse the u8 param itself as the result and keep a u8 copy `b = a` for the index/compare: CW then copies raw a into s0 and extends the copy (`move s0,a1; andi a1,s0,0xff`); a separate result local `r = a` folded the extension into s0 (97.3% -> 100%).
- match FUN_00144f10 (0x144F10): parked group J; the float->u16 convert written implicitly into the u16 local (`t = 256.0f * rand_unitFloat();`) gives the target's extra join `andi 0xffff` after the per-branch ones; a `(unsigned short)(unsigned int)` cast via a u32 temp folded it away (97.3% -> 100%, first try).
- match FUN_00335420 (0x335420): parked group K; copying the matched sibling FUN_00333930's shape (switch on an `int st = g_1dde818` local, `g++`, `void (*)()` + `signed char` prototypes, y expression inline in the call) moved the inner switch var to a3 and fixed the lui schedule (97.3% -> 99.9%); the rest was only the unowned jump table, fixed with --rodata 0x404950 0x404980 (-> 100%).
- match FUN_00132290 (0x132290): parked group M; declaring the table as a real 2D array `extern unsigned char g_35c550[][10]` (was `signed char []` plus casts) makes CW fold the field offset into the symbol (`lui/addiu g+9`, `g+7`) for the nested case-5 lookup g[g[i][9]][7], which pointer arithmetic, struct views and 2D casts never did (97.3% -> 99.9%, first try); the rest was the unowned jump table, fixed with --rodata 0x3dc590 0x3dc5a8 (image identical; objdiff 99.9% is only @73/D_0035C559 relocation names).
- match FUN_00143aa0 (0x143AA0): parked group F; the 'param copies a0->t0, a1->t2' were the callee's 7th argument: FUN_00142520 takes `b` in t2 (a6), so passing `b` as a 7th arg made CW copy a1 into t2 (97.2% -> 100%, first try). A param copied into an arg register (t0-t3) that is still live at a jal is a hint of an extra call argument.
- match FUN_0034ecb0 (0x34ECB0): parked group J; `slti at` (not v0) came from `*q > 99` instead of `*q >= 100`; the init order (s4=0 in the guard's delay slot, s2/s1 after) needed an explicit `i = 0; if (i < b->n) { p = b; off = 0; do {...} while (++i < b->n); }` instead of a for loop (97.2% -> 100%, 2 tries). The a4/a5 vs t0/t1 lines were only register-name aliases.
- match FUN_00335b20 (0x335B20): parked group M; two separate static inline helpers glyphU(c)/glyphV(c), each doing `c -= 32` on the raw char, made CW recompute (c-32) for the /16 and fixed the v1/a0 swap of the 16/3 stack args; one helper taking c-32 or a shared local CSEs it (97.1% -> 100%, first try).
- match FUN_001439c0 (0x1439C0): parked group F; the 'param copies a0->a2, a1->t1' meant FUN_001422c0 takes a 6th arg (t1 = a1, its src/ prototype already said so); passing a1 as the 6th arg fixed both copies and the lhu a1/a2 order (97.0% -> 100%, 3rd try).
- match FUN_001410d0 (0x1410D0): parked group D; the separate `beqzl s0` (delay-slot lh) after the 4,3,2,1 compare chain was an empty `case 0: break;` written first, with no default (97.0% -> 100%, first try). An empty case 0 that shares the post-switch tail still gets its own compare.
- match FUN_002ff700 (0x2FF700): parked group D; the "omitted" 5th arg of FUN_0011f028 was -1 (t0 reused from the switch `case -1` constant, same as all sibling calls), and the shared if/else-then-return tails became separate `return`s in each branch (case -2 then-block and the g_1cb0c28 if), which gave the extra `b end` join and the direct branch to the epilogue (96.8% -> 98.3% -> 100%, 3 tries).
- match FUN_0031d590 (0x31D590): parked group L (really control flow); the bounds test was two `||` early returns, `if (x0 > 640 || x1 < 0) return; if (y0 > 480 || y1 < 0) return;`: each pair gives beqz-to-exit then bgez(l)-over-`b exit`, and it also fixed the dead delay-slot srl copies of the uint->float cvts (one 4-way || or nested ifs: 96.7% -> 100%, 3rd try).
- match FUN_00139620 (0x139620): parked group C, really control flow; the 11-entry jump table (0x3DC720, own `--rodata 0x3dc720 0x3dc74c`) showed an 11-state machine with fallthrough (`state++;` then the next `case N:` label, `if (!f()) break;`), not the nested 7-case shape, which fixed the case-0 state++ scheduling (96.6% -> 99.4%); then inner switch cases written 0,1,2,3 (CW compares in reverse), `if (unsigned short)` for the lhu, and `d = p->data; d[1] = 64;` through a reused local to swap a2/a3 (100%, 4 tries). Read the jump table before trusting a switch shape.
- match FUN_0015cbe0 (0x15CBE0): parked group I, really types/decl order; the "hoisting" diff was `int changed` (needs `unsigned char` for `daddiu v0,zero,1`, returned as signed char without a cast), the flags/delta stack slots swapped by declaring `d[4]` before `flags[4]`, and the sub-loop lbu/lhu order fixed by making `d` an `unsigned char` array instead of `signed char` + `(unsigned char)` casts (96.4% -> 99.7% -> 100%, 3 tries).
- match FUN_00161040 (0x161040): parked group J; the "dead `if(x<0&&t!=0) t+=0`" (andi 0xffff / bgez / beqzl / `addiu 0`) is just CW's signed `x % 65536` (the -0x10000 fixup truncated to addiu 0), and the unfolded `andi 3 / sra 6 / andi 3 / xor / andi 0xff` prologue is an accumulator `flags = mode & 3; flags ^= (mode >> 6) & 3;` on an `unsigned char` (96.4% -> 99.3% -> 100%, 2 tries).
- match FUN_00159380 (0x159380): parked group F; the s0/s1 swap (arg1 vs outer p10) was fixed by copying the param into a local `o = arg1;` that is reused for the inner `o = r->p10`, so the param copy, not the parameter, shares s0 with the inner pointer (96.3% -> 100%, 4 tries; distinct struct types 90.6%, inline helper 87.7%).
- match FUN_00159db0 (0x159db0): parked group F; sibling of FUN_00159380 (only `-3` and g_35e9b0 differ), its `o = arg1;` param-copy-reused-as-inner-pointer shape matched first try (96.3% -> 100%, 1 try): other parked rows with the same s0/s1 + s3/s2 swap note should take that template.
- match FUN_00311f50 (0x311f50): parked group L; the "jal delay-slot" miss was a wrong callee prototype: FUN_00311ae0 is `void(void)` (its matched unit), the a0/a1/a2 before the jal are plain temps (a&0xff, b&0xff, base) allocated to arg registers, so calling it with no arguments put `sw g_1d4d948=0` in the slot (96.3% -> 100%, 6 tries; check a callee's real signature in src/ before chasing delay-slot order).
- match FUN_0018cc50 (0x18cc50): parked group A; the fp reg alloc (cvt.s.w into f1, const in f0) was not operand order but the conversion: a float temp with a compound multiply, `f = x; f *= 1.5f; x = f;`, matched (direct `x = 1.5f * x` 96.3%, `f = x; x = 1.5f * f` 99.5%, compound 100%); case bodies written in offset order x,y,z (4 tries).
- match FUN_0034a7d0 (0x34a7d0): parked group L; the i=0/off=0 init order was not placement but the induction variable: index a 34-byte record struct by `i` (`t[i].name`, CW strength-reduces it into the off register) with the volatile base read into a local once per iteration; tail kept as `g_3d4098 + (int)n*0x22 + 2` (struct form there 88.3%) (96.2% -> 100%, 4 tries).
- match FUN_00157120 (0x157120): parked group C, but the miss was code, not layout: `flags & 0x80` written inline in case 10 (CW hoists the loop invariant into s5 at the loop preheader; a named s5 local landed in the beqz delay slot), `s2 = obj->c5dc->b->e` before the flags read, `int i` declared before s2 (fixes s2/s3 swap), and `g_sides[a0].b28` (stride 0x248, not 0x249) (95.9% -> 100%, 6 tries).
