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
- match FUN_0033d070 (0x33d070): parked; the delete-path memmove scheduling (size before the g_9e8b10+idx*0x4B4 base) was fixed by one function-scope `unsigned short n` shared by all four FUN_001271d0 sizes (`n = count - g + 1; ...n * 2`); block-scoped temps, an inline helper, a local base pointer and an array-of-struct index all gave the same 95.8%. Earlier attempts also lacked `--rodata 0x404EB0 0x404F08` for the 22-entry jump table (objdiff 100% while the image still differed) (95.8% -> 100%, 5 checks).
- match FUN_003000f0 (0x3000f0): parked group D; target compares -2,0,-1 with layout -1,-2,default,0: make `case 0:` just `break;` (source order -1,0,-2,default) and put its body after the switch, so CW reverse-order compares give -2,0,-1 while the case-0 code lands last (95.7% -> 100%, 2 checks).
- match FUN_002ff230 (0x2ff230): parked group L; copied the matched sibling FUN_00300bb0 shape: `FP(f)` = `(void (*)(void))(int)(f)` cast on the 16-callback (puts li a0 in the jal delay slot; the cast changes the argument evaluation order), `g = 1;` as its own statement before the call, `do { } while (1)` loop, and `return` (not break) after the case -2 if/else (gives the b-chain plus the hoisted lui) (95.7% -> 100%, 2 checks).
- match FUN_001844e0 (0x1844e0): parked group C; the 4th saved reg (a separate andi copy as index) comes from `i = (unsigned char)s` in both branches but the later compare written `(s & 0xff) == 0 || (s & 0xff) == 4` (int s): CW does not CSE the AND with the zero-extend, so s/i no longer merge into 3 regs; `--rodata 0x363db0 0x363e60` for the three local-array templates; objdiff 99.8% only from the `@7` template labels, image byte-identical (95.7% -> 100%, 3 checks).
- match FUN_0013b910 (0x13b910): parked group J; `o->f242 > 0x960` (not `>= 0x961`) gives `slti at`; the counter loop is `a = 0; do { s = 0; if (a > 10) break; {...} } while (s);` (the `break` jumps straight past the bottom `bnezl s1`; `if (a <= 10) {...}` exits into the bottom test, while/for put the slti at the bottom) (95.7% -> 100%, 3 checks).
- match FUN_00158e30 (0x158e30): parked; saved-reg swap fixed by reusing the parameter `o` for the child work struct (`o = (O *)r->p;` instead of a new local `t`), so o/t share s0 and get coloured first (95.3% -> 99.2%); then `O *r;` declared first among locals put r last in s4 (99.2% -> 100%, 3 checks).
- match FUN_00321c80 (0x321c80): parked group J; `(u & 3) ^ ((u >> 6) & 3)` in one expression is folded by CW to `(a ^ b) & 3`; splitting into `unsigned char lo = u & 3; unsigned char hi = (u >> 6) & 3; d = lo ^ hi;` (with `int k` param, `unsigned char u = k`) keeps both masks and the andi 0xff (95.3% -> 100%, 4 checks).
- match FUN_0019be70 (0x19be70): parked group F; source order of the global stores decides the hi-base registers and the shared constant 1 register: `t = g_9bd4d8; g_9bd510 = t; g_9bd4d8 = 0; g_9bd514 = t; g_9bd4f8 = 1;` (chained assign / 510,4f8,514,4d8 order 95.2%; 4d8=0 first 99.2%; then 510 before 4d8=0 100%, 4 checks).
- match FUN_00344d70 (0x344d70): parked group K; reusing one inner counter `j` for both inner loops (like FUN_00345020) and an indexed final loop with `FUN_002099d0(fn)` as one argument (a1 was leftover) gave 98.4% (was 95.2%); declaring `int j;` before `int i;` rotated i into s4 for 100% (3 checks).
- match FUN_001614a0 (0x1614a0): parked group F; the function has a third param passed straight through to FUN_00161040(a, b, mode): with a2 live the compiler takes a3 as the temp and moves s1,a0 first (2-arg version 95.1% -> 100%, 1 check).
- match FUN_00346100 (0x346100): parked group D; not a branch-layout issue: the switch value is the result of the FIRST call (FUN_00225ee8, `move s0,v0` sits in the delay slot of the second jal), FUN_00225ed8 result discarded; swapping which call returns r took 95.0% -> 100% (1 check). Read delay-slot moves before blaming register allocation.
- match FUN_0013e340 (0x13e340): parked group L; not argument scheduling: the loop walked a hand pointer (`q = w; ...; q++`); indexing `w[i]` instead (CW strength-reduces it itself, so i=0 is set before a1=&w and the loop-exit nop appears) took 94.8% -> 100% (1 check).
- match FUN_0020b9b0 (0x20b9b0): parked group F; s0/s1 swap (z vs p) fixed by the type of the pass-through param z: `int z` 94.5%, `short z` 95.3% (right regs + sign-extend), `unsigned int z` 100% (2 checks). Param signedness changes saved-register order.
- match FUN_00196ae0 (0x196ae0): parked group D; early returns with the compare written as `if (s <= d) return -1;` (slt at + bnezl to the body; `d >= s` computed slt into v0, `s > d` gave beqzl), and no t/u locals: `g = p[0]; ... g += (short)f;` kept the sum in t0 like the target; 94.5% -> 95.3% -> 96.6% -> 100% (3 checks).
- match FUN_0033e790 (0x33e790): parked group L; state temp in a1 not a0 because FUN_00155ca0 gets the untouched param (`FUN_00155ca0(arg)`, no a0 setup) 94.4% -> 94.5%; plain switch with breaks and one shared `e->x = x` tail (old `default: goto skip` duplicated stores) -> 97.8%; `if (x <= e->f18)` (slt at) and `w = 192; if (type == 3) w = 64;` -> image MATCH (objdiff 99.6% only from target D_ reloc labels inside g_3d37b0); table rows were off by one (3 checks).
- match FUN_0016e9b0 (0x16e9b0): parked group K; the +0x507 byte read through a foreign cast struct `((ActorTail *)obj)->b507` made CW keep &obj->b507 in a register (addiu v0,s0,0x507; sb 0(v0)), 94.2%; reading it through Actor's own padding `*(unsigned char *)&obj->pad504[3]` folds the offset -> 100% (2 checks, no header change needed).
- match FUN_00321490 (0x321490): parked group F; the u8 narrowing belongs in the callee prototypes (`FUN_0018e810(unsigned char)`, `FUN_0018efc0(unsigned char, ...)`) with an int param passed uncast: CW then keeps the param in s0 from entry and redoes `andi a0,s0,0xff` at each call; explicit `(unsigned char)a` casts were CSEd into s0 (94.1% -> 100%, 1 check).
- match FUN_00321ac0 (0x321ac0): parked group J; load order decides the registers: `y = a[0]; x = a[1];` (a[0] first in source, the scheduler swaps the loads) keeps `a` live past the first load so y gets a3 and li v0,2 lands after the loads; `x = a[1]; y = a[0];` reused a0 for y (93.9% -> 100%, 3 checks).
- match FUN_0015d790 (0x15d790): parked group D; CW hoisted `g_9b4074 = 1` above the `g_9b4070[idx] += 4` byte store because it knew they were different objects. Writing the flag as `g_9b4070[4] = 1` (the same address) makes the stores alias, so the target order and registers (t0/t1) come out byte-identical (93.9% -> MATCH). objdiff shows 99.9% only because the reloc is named g_9b4070+0x4 instead of g_9b4074 (4 checks).
- match FUN_00348830 (0x348830): parked group K; walking the table with `int *p = (int *)g_1dedddc0` (fields p[1], p[2], p[3], p[0x10], `p += 0x61`) keeps the base in s1 so `n = p[1]` reads `lw s0,4(s1)` and -1 stays in v1; a `char *p` with `*(int *)(p + 4)` was constant-folded to `%lo(g_1dedddc0+4)` (93.8% -> 100%, 3 checks).
- match FUN_00156700 (0x156700): parked group L; the target's `beq`/`b`-with-delay-slot head and the nop after the first loop come from `switch (*a) { case 1: ...; break; default: ...; }`, not if/else (93.7% -> 97.2%); the flag test indexes `g_9b4080[]` (stride 0x24), not `g_9b4078[].c`; `for (i = 0, acc = 0, e = g_9b4070; ...)` gives the target init order; separate g_9b4071/g_9b407c and g_sideWork members in the clear block give objdiff 100% (3 checks).
- match FUN_001631a0 (0x1631A0): parked group L; with byte-pointer access (`p[8]`, `*(int *)(p + 220)`) `lw a0` came first and `lbu a1` landed in the jal delay slot. A struct with members (`p->f4 = FUN_0012f9c0(p->flags, p->b8)`, the shape of fun_00142520) gives the target order: lbu a1, then jal with lw a0 in the delay slot (93.0% -> 100%, 1 check).
- match FUN_001672c0 (0x1672C0): parked group D; the unshared `b end; move v0,zero` blocks with `bnezl` to the continuation come from a result variable in an if/else-if chain (`if (p == 0) r = 0; else if (...) r = 0; else {...}`), not early returns (92.8% -> 99.8%); the last `slt v0` vs `slt at` was fixed by the operand flip `*p <= arg1` (-> 100%, 3 checks).
- match FUN_00205650 (0x205650): parked group E; the first block's early `lui g_9bea26` hoist came from the `PadEnt g_9bea26[]` struct-array view with unsigned char/short callee params; the sibling FUN_00205510 shape (`extern char g_9bea26[]`, `*(unsigned short *)(g_9bea26 + g_9e9480 * 12)`, int callee params, `unsigned char *` out-params) gives the target order (92.8% -> 100%, 2 checks).
- match FUN_00131e40 (0x131E40): parked group J; `unsigned short id` param with the front (flag/-1 test + switch) as `static inline int sub(u16 id, int flag)` called as a statement `r = sub(id, flag);` and the three team loops as `static inline int team(int player, u16 id, int r)` in `return team(player, id, r);` re-does `andi a1,0xffff` per block like the target (92.8% -> same size, only the jump table reloc left); the row also needed `--rodata 0x3dc550 0x3dc58c`, and the table showed the old case bodies were shifted by one (case 40 empty, 41..47 test 0x80..0x2000) -> 100% (3 checks).
- match FUN_0012e9c0 (0x12E9C0): parked group I; the second fill loop also needed the hand-unrolled `do { p[0] = ..; j += 8; p[16] = ..; ...; p += 128; } while (j < 16);` form like the first (the `for` version compiled to different code) (92.7% -> 100%, 1 check).
- match FUN_0016abf0 (0x16ABF0): parked group K; copying the shape of the matched sibling FUN_0016af30 fixed it: `unsigned id` read as `id & 0xffff` at each use, the table entry as `struct {u8 a,b,c,d;} *e = (void *)(r + 1); e[id & 0xffff].a` (keeps the target's `addiu +4` before the `sll` instead of folding it into the `lbu`), `case 0: case 0x10:` listed before 0x20..0x60, and `volatile int` loads of +0xdc for the FUN_0018e180 args (92.6% -> 100%, 1 check).
- match FUN_001a1600 (0x1A1600): parked group E; the two 64-bit stores (g_9be790/g_9be880 = 0x3f80000080000000) go after all four 9-bit bitfield stores (g_9be6c8/6f0/700/7f0), as in the matched sibling FUN_001a1450; storing g_9be790 before g_9be7f0 cost the shared -512 mask register (92.5% -> 100%, 1 check).
- match FUN_0013da20 (0x13DA20): parked group E; raw `char *` offsets (`*(int *)(a0 + 220)`, `*(unsigned short *)(a0 + 234)`, ...) as in the matched sibling FUN_0013db70 instead of a K struct view: with the struct, CW scheduled `lw a0,0xdc` before the lhu/lbu args of FUN_0018dc80; with casts it loads a0 last like the target (92.1% -> 100%, 3 checks).
- match FUN_00169590 (0x169590): parked group F; copying the shape of the matched sibling FUN_001696e0 fixed the s0/s1 swap: `unsigned char idx` declared before `unsigned short s0`, FUN_00168420 returning `unsigned short`, FUN_00168d30 taking `unsigned short`, and the gameMode/challenge tests as nested ifs instead of `&&` chains (92.1% -> 100%, 2 checks).
- match FUN_0014b550 (0x14B550): parked group E; final block written as in sibling FUN_0014b2f0: `g_415d50[(unsigned char)b] = (unsigned)g_415d48;` then `g_415d48 += (int)(long long)n;` instead of an `old` temp with the g_415d48 store written first (CW still emits the g_415d48 store first; the source order fixed the a0/a1/v1 allocation) (92.1% -> 100%, 2 checks).
- match FUN_001745f0 (0x1745F0): parked group D; `i = slot & 0xff` repeated inside both if/else arms gives the `bnezl; andi` delay-slot copy, `int v` (not uchar) drops the extra andi, and `if (g_9e9478 != 0) return 0;` before the call gives the `beqzl; move a1,zero; b end; move v0,zero` shape (91.9% -> 100%, 2 checks).
- match FUN_0015f6d0 (0x15F6D0): parked; the hoisted dsll32/dsra32-of-zero is CW forwarding a stored 0 into a following |=: `*(short *)(q+0xc) = 0; *(short *)(q+0xc) |= (short)(w & 0x3ff); if (*(short *)(q+0xc) & 0x200) ... |= 0xfc00;`. The sltu bools come from `more = (hi & 0x2000) != 0; } while (more);`. Also: an unconditional q+0x11 = 0 before the if (delay slot), `for (i = 0, q = c; ...)` init order, (signed char) -1 store, `(signed char)((w >> 8) & 0xff)`, if (w != 0) arm first, and one fewer cur++ (91.6% -> 100%, 3 checks).
- match FUN_00158220 (0x158220): parked group J; switch written `case 1; case 2; case 3: case 4: default:` (one shared 0x2c block) gives the target's beq/beql 4,3,2,1 chain (91.5% -> 96.5%); then `s1 > 4` gives slti at, the 0x35e928 store is a symbol (`extern char g_35e928[]`: lui/addiu, not lui/ori), and fdc must be non-volatile (no reload of s0->fdc) (-> 100%, 2 checks).
- match FUN_0032ba40 (0x32BA40): parked group J; `int r1 = math_compareOp(...) & 0xffff; int r2 = ... & 0xffff; if ((r1 != 0) && (r2 != 0))` (as in FUN_001449b0) gives the andi s0 in the jal delay slot and the beqz/beqzl tail; ushort temps or nested ifs did not (92.8% -> 100%, 1 check).
- match FUN_00152220 (0x152220): parked group D; declaring debug_printfStub(int, const char *, ...) and passing s_3dd100 without an (int) cast, with a plain if/else (store first), puts the else-block lui v0 first so CW fills the beqzl slot with it; the (int) cast scheduled lui a1/addiu first and left beqz+nop (91.2% -> 100%, 2 checks).
- match FUN_003565f0 (0x3565F0): parked group F; the single `flags = flags | 0x1000000 | 0x40` was two RMWs around other statements: `flags |= 0x1000000; w18 |= 1; g_sides[..].i3c = 224; flags |= 0x40;` (CW merges them into one lw/sw and sinks the store past w18 and the i3c setup) (91.1% -> 100%, 2 checks).
- match FUN_00300830 (0x300830): parked group L; passing the fn ptr as `(void (*)(void))(int)FUN_003008a0` (cast through int) makes CW evaluate it before the literal 0 second arg, so `move a1,zero` lands in the jal delay slot instead of addiu a2 (91.0% -> 100%, 2 checks).
- match FUN_0018f5f0 (0x18F5F0): parked group D; the case 0x20 copy matches the sibling FUN_0018f790 shape: g_9bcee0 declared int[4] (read as [0]), plain non-volatile dsts, and the state store `g_9bced0 = 0x21` written after all four copies (CW then keeps lw/sw sequential and schedules the sb before the last lw) (91.0% -> 100%, 2 checks).
- match FUN_00209f00 (0x209F00): parked group K; the sibling FUN_00209a40 shape `volatile struct {u16 timer; u16 b;} *t = (...)&g_1dfbe92; t->timer--; if (t->timer == 0)` keeps &g in a0 with 0(a0) accesses; a plain `volatile u16 *` to the symbol or a literal address folded/reloaded differently (90.8% -> 100%, 1 check).
- match FUN_00344720 (0x344720): parked group L; typing the third param as `unsigned short *` (the wide string FUN_0020a360/FUN_0020dda0 take) and writing `c + 32` instead of int `c + 64` moved `addiu a2,s2,0x40` into the last jal delay slot (90.7% -> 100%, 1 check).
- match FUN_00191cf0 (0x191CF0): parked group D; FUN_00191d00's state machine is a `switch (s->state)` with case 0 falling through into case 1 (no default), case 2 last: CW then emits beq 2 / beql 1 / beqzl 0 / b end; the if/else chain with goto gave bnezl to the epilogue (90.7% -> 100%, 1 check). Also renamed func_00191D00 -> FUN_00191d00 (referenced by fun_0030ff20).
- match FUN_0016eea0 (0x16EEA0): parked group K; reading b507 as a struct member in both if tests but storing 0xff through `*((unsigned char *)o + 0x507)` (and passing `(short *)((char *)o + 0x28c)`) stops CW CSEing &o->b507 into a1, giving sb 0x507(s0) and li v0,1 in the bnezl slot (90.5% -> 100%, 1 check).
- match FUN_00184da0 (0x184DA0): parked group J; writing each bit update of the unsigned short as compound assignments (`v &= 0xfff7; v |= 0x20;`) instead of one expression `v = (ushort)(v & 0xfff7) | 0x20` stops CW reusing the masked test temp for the body and places the andi 0xffff between and/or (90.0% -> 100%, 1 check).
- match FUN_00307fc0 (0x307FC0): parked group F; copying the matched sibling FUN_003080a0 shape (`cur->next = &g_recNodes[n + 1]; g_recNodes[n + 1].prev = cur; n++;`, n unsigned, `x = (int)(p + x)` instead of `+=`) gives the t2 offset / t0 base / t1 pointer strength reduction (89.5% -> 100%, 1 check).
- match FUN_001a43f0 (0x1A43F0): parked group F; LZ-style byte decompressor; assigning the offset byte back into the header variable (`c = src[1]; k = cnt - 1; p = dst - c;`) instead of a separate `off` local or `dst - src[1]` makes CW coalesce off into c's a2, leaving cnt in a3 and k in v1 (89.3% -> 100%, 2 checks).
- match FUN_003577b0 (0x3577B0): parked group D; the earlier attempt declared FUN_0018a040(void), but the target passes g_9e9720 in a0 (`p = FUN_0018a040(i)`). With the int argument and plain `g_challenge.flags |= 0x01000000; w18 |= 1; flags |= 0x40;` the prologue RMW scheduling matches (88.4% -> 100%, 1 check).
- match FUN_00336a10 (0x336A10): parked group E; both globals as unsigned short locals loaded before the 0xF0 test, with the later-tested one (g_9bea24/30) declared first (`b = g_9bea24; a = g_9bea20;`), puts the b lhu in the beqz delay slot and gives its andi 0xffff re-mask (88.0% -> 100%, 2 checks).
- match FUN_00300eb0 (0x300EB0): parked group L; the `(void (*)(void))(int)D_3441F0` cast on the last FUN_002fe3d0 arg (MATCHING-TIPS fn-ptr cast tip) put addiu a2 before the jal and move a1,zero in its delay slot (87.1% -> 100%, 1 check). Parked FUN_00300e50 has the same symptom.
- match FUN_00331760 (0x331760): parked group K; (1) casting the last of three identical `FUN_00156380((int)FUN_003303d0)` uses to `(unsigned int)` stops CW caching the address in s0 (as in s_352240); (2) writing the computed store before the constant g_1dde818 store (cases 2 and 3) gives the target's load-before-store schedule; (3) passing FUN_00331ae0 uncast to a `void *` param (as in fun_003303d0) instead of `(int)` puts the fn-address lui after the arg arithmetic (86.4% -> 87.1% -> 97.2% -> 100%, 3 checks).
- match FUN_0031f0a0 (0x31F0A0): parked group E; stores in plain field order (a4c right after a48, a6c after a68) with `(int)(128.0f * f)` written twice instead of one temp: CW CSEs the conversion and hoists the li 0x6c00/-1 constants to the top as in the target (85.7% -> 100%, 1 check).
- match FUN_00163080 (0x163080): parked group D; `if (p[0x24] == 0) return i;` inside the guarded do-while instead of `break` keeps the target's unfused `bnezl (i++ in delay slot); b exit` branch-over-jump; the break, if/else and continue forms all fuse to one beqz (85.6% -> 100%, 3 checks).
- match FUN_001765d0 (0x1765D0): parked group D; CW emits a small switch's compare chain in REVERSE source order, so `case 0/1/2` written ascending gives the target's beql 2 / beql 1 / beqzl 0 chain with delay-slot stores (if-chains give bnel+b); also g_9ba344 holds the task, not its data (85.0% -> 86.6% -> 100%, 3 checks).
- match FUN_00197cf0 (0x197CF0): parked group D; one `if (f == 0 || g == 0 || m == 0) return -1;` puts the shared li -1/b end block before the body (last test inverted to bnezl), strided `(char *)&g_sides[0].field + a * 0x248` gives the folded %hi(g_sides+0x78), `k > 15` (not >= 16) uses at, and an `int` return with `-(short)(cond)` gives sext-then-negu (85% -> 96.9% -> 100%, 3 checks).
- match FUN_0013cfa0 (0x13CFA0): parked group F, but not register allocation: indexing `g_sides[i].b05` / `(&g_sides[i].b28)[n]` in a plain for loop (instead of a Side pointer and byte cursor) fixed the t0 index and the count reload (85% -> 94.3%); `return;` in every switch case instead of `break;` kept the dead beql-copy instructions (94.3% -> 100%, 2 checks).
- match FUN_00302410 (0x302410): parked group B; access the volatile write pointer through a non-volatile view `#define G (*(struct GsQ **)&g_1cc2480)` (reloads then come from aliasing, 85% -> 90.3%), and write each quad as `w = (G += n); w->a = ...` with a local w so the field loads stay below the pointer store while the address folds to old+off (`G += n; G->a` lost the forwarding: 86.1%; -> 100%, 3 checks).
- match FUN_00342c10 (0x342C10): parked group J; the modified value is the `cur` param itself (raw copy in s0) with `unsigned char old = cur;` as the masked a1 (83.6% -> 87.3%), and the ternaries written with the special case first, `(old == 0) ? 0 : old - 1`, give the bnezl/bnel polarity (-> 100%, 3 checks).
- match FUN_00352210 (0x352210): parked group E; CW scheduling pulls the second-to-last store up to slot 2 (a0 base), as in the matched sibling FUN_003302f0, so the source order is 810,7d0,7c8,7c0=1,7e0 rather than the asm order 810,7c0,7d0,7c8,7e0 (82.5% -> 100%, 3 checks; inline helpers and goto labels did nothing).
- match FUN_00342af0 (0x342AF0): parked group D; ternaries with the special case first, `(c == 0) ? n-1 : c-1` and `(c == n-1) ? 0 : c+1`, give the target bnezl/bnel polarity (82.3% -> 100%, 1 check; same rule as FUN_00342c10).
- match FUN_003083a0 (0x3083A0): parked group F; copied the loop shape of the matched sibling FUN_00307fc0, `cur->next = &arr[n + 1]; arr[n + 1].prev = cur; n++;` with the index kept unincremented in the subscripts, which gives the target's base copy + byte offset + &arr[i] pointer (82.3% -> 100%, 1 check; separate base/off/pointer locals had not worked).
- match FUN_00300e50 (0x300E50): parked group L; passing the callback as `(void (*)(void))(int)scene_MainMenu_D` (int round-trip cast, as in matched callers FUN_003000f0/FUN_002fef50) moves `addiu a2` before the jal and leaves `move a1,zero` in the delay slot (81.8% -> 100%, 1 check).
- match FUN_0019eb30 (0x19EB30): parked group F; the "register-only" diff was a missing argument: FUN_0019eda0 takes the side (a0 left untouched before the jal), so `FUN_0019eda0(side)` fixed the a1/a2/a3 numbering (81.7% -> 83.2%), and writing `g_sides[s].b0a = 0;` before `bit = 1 << s;` fixed the mul-chain schedule (-> 100%, 2 checks).
- match FUN_0013dc70 (0x13DC70): parked group D; computing the whole shifted value `f = (o->dc & 0xc) >> 2;` as a local before `r = 0` (not just the mask, shifting at the call) puts the 0xdc load in the bnezl delay slot and the srl in the beqz slot (81.3% -> 100%, 1 check).
- match FUN_00130fa0 (0x130FA0): parked group F; the two near-identical slot loops are one `static inline swapSlot(unsigned char *cur, unsigned char val)` called with &g_4159b0/0 and &g_4159b1/1 (80.9% -> 81.1%), and reading `k = *(volatile unsigned char *)cur` in it gives the reload of b0/b1 before each loop and the target's register numbering (-> 100%, 2 checks).
- match FUN_0019c670 (0x19C670): parked group L; the "arg-li scheduling" diff was the address form: a typed struct with an 8-byte-entry array member at 0x100 (`a0->ent[i].a = 0x203`) gives `addu v1,idx,a0` and lets the tail-call li's schedule early, vs char-pointer math `a0 + (i << 3)` (80.5% -> 100%, 1 check).
- match FUN_003005f0 (0x3005F0): parked group L; casting every function-address third argument through int, `(void (*)(void))(int)FUN_00300450` (as the matched sibling FUN_003000f0 does), puts `addiu a2` before the jal and `move a1` in the delay slot (79.8% -> 100%, 1 check).
- match FUN_003392e0 (0x3392E0): parked group L; `#pragma push / opt_propagation off / pop` around the function stops CW folding `y -= 24` into every call's a2 (target keeps s1 -= 24, bnel delay slot) (79.6% -> 97.3%); with propagation off the `for` keeps its entry test, so a do-while with `i = 0;` before `p = x + 32;` (-> 100%, 4 checks).
- match FUN_00206b30 (0x206B30): parked group D; the "register allocation" diff came from the 12-arg call's last argument: computing `s = (s + 1) >> 1;` once before the switch (not `(s+1)>>1` in each of the 6 calls) freed t-registers, plus `c2 = 0;` before `if (r < 64) return;` and `c3 = v * 8;` first in the else branch (79.5% -> 99.9%); the rest was the jump table, which needs rodata 0x3ef7e0-0x3ef7f8 on the unit (-> 100%, 3 checks).
- match FUN_0017fba0 (0x17FBA0): parked group D; `switch (a1) { case 0: ... break; case 1: ... break; }` with an uninitialised `idx` (no default; reassigning `a0 = a0->+0x518` in case 0) lets CW put idx in a0, so the default path `b`s straight to the shared `sll` tail (79.4% -> 100%, 1 check).
- match FUN_001a4610 (0x1A4610): parked group D; chaining each global from the previous pointer-typed global (`g_9eb7d8 = g_9eb7e8 + 0x300000;`, casts through char*) gives the `lui at; addu` chain with no reloads, and CW emits small-switch tests in reverse label order: `case 0: case 2: A; case 1: B;` tests 1,2,0 with A first (77.0% -> 100%, 2 checks).
- match FUN_0017db00 (0x17DB00): parked group F; the rolled 2-iteration loop needed `#pragma opt_unroll_loops off`, the 0xFF-in-a-register head is `f = 0xFF; f &= g_9bb830[0]; f &= g_9bb831;`, and `i = 0;` written before the pointer inits (then `for (; i < 2; i++)`) put `move t1,zero` ahead of the addius (76.6% -> 89.6% -> 100%, 3 checks).
- match FUN_00195ee0 (0x195EE0): parked group D; copying the matched sibling FUN_00195f40 shape fixed it: `unsigned char a1` param with `(unsigned char)(a1 - 15) > 13` wrapping a nested `if (!(g & 4)) return 0;` and a shared trailing `return -1;` gives the bnezl/li -1 and bnez/b/move layout (76.4% -> 100%, 1 check).
- match FUN_0018ec60 (0x18EC60): parked group F; the target relocations named g_charRes (include/charres.h), so plain `g_charRes[idx].fXX = (int)d + off;` in every case (no pointer locals, no private struct) let CW produce the separate `%hi(g_charRes+8/+0x14/+0x78)` bases, the idx*152 multiply and the hoisted field addresses itself; case 22 sits between 12 and 13 in source order; needed `--rodata 0x3de860 0x3de8bc` for the jump table (76.4% -> 100%, 2 checks).
- match FUN_001a11f0 (0x1A11F0): parked group E; reach 0x9BE4B1 through the g_9be4b0 union byte view (as in sibling FUN_001a10a0, no separate g_9be4b1 symbol), and write `g_9be530.h.m = (unsigned char)z;` (z a zero local) BEFORE `g_9be4b0.q = 0; g_9be4b0.h.lo = 8;`: that statement order delays the sq and hoists the -0xff1 mask/sll (76.2% -> 100%, 2 checks).
- match FUN_00197070 (0x197070): parked group L; the callee prototype `int FUN_0018e020(unsigned short, unsigned char, int)` from matched sibling FUN_001970a0 lets CW load lbu a1/lhu a0 straight into the arg registers with `move a2,zero` in the jal delay slot (an int/int/int prototype went through v0 and hoisted a2) (74.2% -> 100%, 1 check).
- match FUN_001647c0 (0x1647C0): parked group K; `g_sides[side].wc0[idx] = (int)t1;` / `.w100[idx]` struct members instead of `(char *)g_sides + side*0x248 + 0xc0 + idx*4` fixed both the lui/addiu bases and the whole s-register allocation (73.4% -> 93.1%); then `if (t2 != 0) FUN_00155ca0(t2); return 0;` and `if (p != 0) {...} else idx = -1;` gave the target branch layout (-> 100%, 2 checks).
- match FUN_0013c5a0 (0x13C5A0): parked group D; the 2,1,0 compare order with case bodies laid out 0,1,2 is a `switch (r)` with cases written 0,1,2 (case 2 `return 0;`, 0/1 `break;` to a tail `return 1;`); `default: return 1;` at the end reused the compare constant (`move v0,v1`) and added a block (94.9%), moved to the top 98.8%, and `default: break;` as the FIRST label gave the separate `li v0,1; b end` default block (71.5% -> 100%, 3 checks).
- match FUN_00344d10 (0x344D10): parked group K; a `volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90` pointer local (as in sibling FUN_00344fa0) kept the address in a0 for lhu/sh and gave bnezl with the sh in its delay slot (70.8% -> 75.6%); writing the failing branch first (`if (v >= g_1de42f8) {...} else { *t = v; ... }`) then gave the target block order (-> 100%, 2 checks).
- match FUN_00357030 (0x357030): parked group L; copying matched sibling FUN_00357420 (u8 return of FUN_0018a040, b03 load into a local before the me*0x248 offset, `(m << 5) + (base + o)` address, volatile byte store of b30, plain g_challenge.step/perSide members) took it from 68.2% (85.7% on reseed) to 100% (2 checks).
- match FUN_002fff90 (0x2FFF90): parked group L; switch compare order is sorted by value but bodies follow source: `case 0: case -1:` first (gives beq -1 then beqz), then `case -2:`, then default; the -1/0 body as `if (c != 2) fe270 else {...}` gave the beql with the lw in its slot, and `(void (*)(void))(int)FUN_002fff90` put the a1 move in the jal slot (66.8% -> 70.2% -> 100%, 2 checks).
- match FUN_0019b810 (0x19B810): parked group I varargs, solved: the EABI GCC va-mips.h spelling `__builtin_next_arg(a0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)` compiles (index 2, not 0, which ICEs) and keeps the runtime li/slti test; va_arg as `*(int *)((ap += 8) - 8)`, and `int r;` declared before ap fixed the s1/s2 swap (65.7% -> 80.9% -> 99.5% -> 100%, 3 checks). Same recipe should apply to 0x19B8C0, 0x31EF60, 0x15C870.
- match FUN_0019b8c0 (0x19B8C0): parked group I varargs, the 0x19B810 recipe (`__builtin_args_info(2)` va_start, `*(int *)((ap += 8) - 8)` va_arg, `int r;` first) matched on the first check; the 16 skipped bytes between the two va_args are a plain `ap += 16;` (65.0% -> 100%, 1 check).
- match FUN_0014da40 (0x14DA40): parked group D; the `b merge` blocks with an empty or delay-slot-only body come from redundant assigns: `unsigned char v = 0x21;` default-init plus `v = 0x21;` repeated in the 0x80/0x200/0x800 branches (CW keeps each branch, the constant lands in a1 via daddiu); empty branches fold to bnez (0%), long v gave addiu v0 (62%); return `(a & ~0xFFF) | ((long)v | 0x100)` avoids the dsll32/dsra32 (62.0% -> 100%, 2 checks).
- match FUN_001654d0 (0x1654D0): parked group M; the self-compares (`bne a0,a0` / `bne v1,v1`) are the side/slot bits of arg+0xdc recomputed through a macro and compared with the saved locals (`SIDE(arg) == s && SLOT(arg) == t`; CW CSEs the recomputation but does not fold the compare), 61.7% -> 95.0%; the `lw 0x10` in the `bne a0` delay slot needed `o = o[4]` as a comma expression before the first compare, `o && (o = (int *)o[4], SIDE(arg) == s) && SLOT(arg) == t` (between the compares: 92.6%), 100% (3 checks).
- match FUN_00189e10 (0x189E10): parked group D; the dead `move v0,zero; b end` + `move v0,zero` blocks are the `return 0;` of `case 1:` and the `return 0;` after the switch: `switch (a) { case 0: return 1; case 1: return 0; } return 0;` (case 0 reuses the li v0,1 compare constant). A result variable with default/extra cases stayed at 61.5%; 100% on the first check.
- match FUN_00347dd0 (0x347DD0): parked group K; the base kept in s0 across the call comes from the sibling idiom `p = (int *)&g_1dedddc0 + 0x40 / 4 - 0x40 / 4;` with a struct type (as FUN_00350850), then `&p[0x10]` / `p[0x20]`; plain int*/char*/struct pointer folded the base (59.2% -> 100%, first check).
- match FUN_0034b300 (0x34B300): parked group K; the base kept in s0 across the call (32-byte frame, sq s0) comes from holding the address in an `int` local (`int p = (int)g_1dedddc0; f(g, p + 12); g2 = *(int *)(p + 0x4c);`); int*/char*/struct pointer locals, the `+ 0x44/4 - 0x44/4` sibling trick and an inline helper all folded the base (50.2%/57.1% -> 100%, third check).
- match FUN_00147760 (0x147760): parked group L; the stack triple is three separate `unsigned short x[2], y[2], z[2]` arrays (declared x,y,z -> x at 0x5c) indexed by the rand pick, not a 2D `p[3][2]` (that added a 4B slot at 0x50), and the two random offsets as `dx`/`dy` temps before the call fixed the scheduling (49.4% -> 99.9% -> 100%, second check).
- match FUN_0019f0c0 (0x19F0C0): parked group K; it is `void f(int x) { FUN_0011ad70(C * x); }` with a double literal and native double math, so CW emits the soft-float calls itself and schedules the constant into s0 before them; explicit litodp/dpmul/dptofp prototypes (and a void signature, since a0 is the caller's) gave 42.9%. An `int` param emits litodp (0x122EC8); `long` is 64-bit in CW and emits __floatdidf (42.9% -> 100%, third check). C = 0x3F1921A180000000 = 13176076.0/137438953472.0.
- match FUN_003361d0 (0x3361D0): parked group C; the old infra block is gone: an exact 4-aligned `--rodata 0x4049d0 0x4049e8` (only the 24-byte jump table) links fine. The old draft also read the wrong global (0x9db288; the real one is g_9cb288 = lui 0x9d, -0x4d78; stale calib row removed) and needed `unsigned char g_3d1e80[]` for lbu (0% -> 99.4% -> 100%, second check).
- match FUN_00175ee0 (0x175EE0): parked group C; exact `--rodata 0x3dd6a0 0x3dd6c4` (36-byte jump table only) links, s_3dd6c8 stays with FUN_001765d0. The old draft read the wrong global (0x93f338; `lui 0x93` + -0xcc8 is g_92f338), passed a split constant (it is 0xffff00) and cast strings to int: a `const char *` second param puts `lui v0` before `lui a1`; `> 8` gives `slti at` (0% -> 93.4% -> 100%, second check).
- match FUN_0016b500 (0x16B500): parked group C; exact `--rodata 0x3dd460 0x3dd484` (36-byte jump table, trailing zero word left to the image) links. Two levers: CW only builds the 9-entry table if the empty cases 1-4,6,7 are listed (with only 0/5/8 it emits a compare chain), and a sparse switch's compare chain tests cases in reverse source order (77 first => list 40,44,...,54 then 77) (0% -> 87% -> 100%, third check).

## 2026-11-25 parked pass before phase 2 (pragma sweep, routing and deferral rules)
- Phase 1 of the parked tier (453 attempts, 18-24 Nov): 166 matched (156 Opus, 10 via the permuter), 41 deferred, 246 still parked.
- batch.sh `perm_ok`: >= PERM_MIN (95) % and register-only, or at most PERM_NONREG_MAX (4) non-register words at the same length -> permuter
  (parked and retry tiers; parked_perm.py takes such rows after the register-only ones). The parked tier no longer defers below 80% (that
  band matched 29% in phase 1, more than 80-90%); no gain on a second attempt still defers. 31 rows deferred only for < 80% revived.
- 30 rows whose notes named the permuter as the next step but were never permuted queued in build/permuter_queue.tsv (16 F + 1 F deferred, 10 E, 3 D).
- CW ignores unknown pragmas silently, so `optsweep.py --verify 400` first established which settings change code (34 of ~160 on/off settings).
  `optsweep.py --parked` (315 rows x 35 variants): 147 rows improved by one pragma; 141 of 142 rechecked through gap.sh held. 5 matched
  outright (0x152F20, 0x153000, 0x156140, 0x145CA0 opt_propagation off; 0x20B3F0 opt_foldconstants off). The other rows carry the hint in
  their queue note; 112 that reach the target length or lose words at the same length -> retry tier (Opus first), the rest stay for phase 2.
- test-batch.sh: new scenarios permok, parkedlow, parkeddefer (second attempt); the worktree starts a new parked phase when the real one is
  complete (all parked scenarios had failed once phase 1 finished); authsoon stub expiry 2 UTC days ahead (1 day was negative in the AEDT morning).
- fn.py `parked-phase new` truncated config/parked_phase.txt before reading it (wrote an empty phase; test-batch had passed on the empty
  phase because its checks compared against the same empty value). Fixed (read first), phase set to 2; test-batch now requires a numeric
  phase. test-batch ALL PASS (144 checks) after the fix.

## 2026-11-25 phase 2 order
- Moved the 112 sweep rows from retry back to parked, so they go through the parked tier. Its prompt (`fn.py brief`) includes the queue note, which carries the pragma hint. The retry tier gives no brief.
- New config/parked_order.txt, read by `fn.py peek --tier parked` (listed rows first, in file order), with 153 rows:
  - the 112 same-length sweep rows, by estimated % after the pragma, (words − differing words) / words from the gap.sh sweep build (an objdiff % wasn't computed for each variant);
  - the 29 sweep rows still differing in length, fewest length-difference words first;
  - the 12 rows revived on 2026-11-25 that aren't sweep rows, by best %. The other 19 revived rows are sweep rows.
- The 12 sweep rows also in build/permuter_queue.tsv are still skipped until the permuter has run them (existing peek rule), as are register-only rows the permuter hasn't tried.
- The new test-batch scenario `order` caught a bug: the rank was the line index, comments included, so the last 3 listed rows tied with unlisted ones. Fixed it (the rank now counts listed rows only). `doneint` drops the order file in its setup. test-batch ALL PASS (145).
- match: FUN_00168f40 (0x168F40), parked row 91.5% -> 100%: pragma opt_rebuildconditionals off (optsweep hint), int s1/s0 holding (unsigned char)/(unsigned short)-cast call results with casts again at the table index and the 0xFFFF compare (97.2%), s2 back to u8 (daddiu constants, 99.2%), FUN_0018cc50's third param u8 like its real definition (unmasked move, 100%).
- match: FUN_0016b440 (0x16B440), parked row 88.8% -> 100%: #pragma opt_propagation off (optsweep hint) keeps q = p+0x314 in s2 instead of folding into 0x39f(s1) (91.5%); the q assignment moved before the first call puts its addiu in the first jal delay slot (100%).
- match: FUN_003321e0 (0x3321E0), parked row 92.1% -> 100%: #pragma opt_propagation off (optsweep hint) fixes the size (94.5%); in cases 6-8 `xm = x - 32` inline in the second call plus separate statements `xp = x + 32; i = g_gameOpts.oN;` before the first-row table call give the target order (s3 before the index lbu, index before table address) (100%).
- match: FUN_00145fc0 (0x145FC0), parked row 93.0% -> 100%: #pragma opt_rebuildconditionals off (optsweep hint) fixes the size (93.3%, flag lbu after x/y lh); the flag local as int instead of unsigned char puts the lbu first with target regs (100%).
- match: FUN_00171d40 (0x171D40), parked row 92.0% -> 100%: #pragma opt_dead_assignments off (optsweep hint, 94.6%); in the loop load c = e[j0] before q = e[j1] (99.0%); declare i first and acc, rel, prs last (CW gives the last-declared local the first free temp: prs a3, rel t0, acc t1, i t2; 99.8%); jump table needs --rodata 0x3dd580 0x3dd5b0 (100%).
- match: FUN_001a5710 (0x1A5710), parked row 96.0% -> 100%: a block-scoped bound `unsigned m; ... m = cnt - 1; for (i = 0; i < m; i++)` makes CW decrement s0 in place before the loop (with `i < cnt - 1` or `cnt--` it rematerialised cnt-1 in the loop test); the optsweep hint opt_rotateloops off was worse here (90.1%).
- match: FUN_0033c9c0 (0x33C9C0), parked row 93.7% -> 100%: #pragma opt_propagation off (optsweep hint) keeps x=192/y=128 in s1/s0 (97.2%); do-while loop removes the entry guard that propagation off adds to the for loop (99.4%); FUN_00155ca0(task) (task unlink, a0 passed through) shifts the entry/switch a-regs up by one (match).
- match: FUN_0014db80 (0x14DB80), parked row 95.5% -> 100%: optsweep hint opt_unpromotetypes on was worse here (91.5%); declaring FUN_0014d2a0 as returning unsigned char drops the andi before the addu (97.6%); `unsigned int t` with `t = (unsigned char)(t - 1)`, `switch ((unsigned char)t)` and `(unsigned char)t * 5` in the case bodies gives beqz on raw s2 and bodies on the switch value v1 (match).
- match: FUN_00177e30 (0x177E30), parked row 78.3% -> 100%: `#pragma opt_propagation off` with `int sz = 12;` at the top keeps 12 in a2 for a real `mult` (93.2%; the optsweep hint was opt_dead_assignments off, propagation is what mattered); `if (p != 0) { stores; return 1; } return 0;` gives the beqzl return-0 layout (match). The alloc is the 2-arg FUN_001a5270(&g_9bad78, size).
- match: FUN_00174f40 (0x174F40), parked row 90.0% -> 100%: CW keeps -4.0f + 20.0f unfolded (lui c080/41a0 + add.s) when -4.0f is a function-scope local `float base = -4.0f;` and the add is a separate statement `y = base; y += 20.0f;` (the same split `y = g[..]; y += 20.0f;` in branch 1 fixes the add.s operand order); the optsweep hint opt_repositioncode on was worse (51%) and an inline helper still folded.
- match: FUN_001667f0 (0x1667F0), parked row 98.5% -> 100%: `if (!(c & 0x7800)) return 0; switch (k) {...}` gave bnezl-to-switch + `b end; move v0,zero`; `if (c & 0x7800) switch (k) {...} else return 0;` gives the target `beqzl end; move v0,zero` (optsweep hint opt_repositioncode not needed).
- match: FUN_0013be80 (0x13BE80), parked row 97.6% -> 100%: loop1 test written `if (!(FUN_0013c1e0(...) != 0) == 0) return 1;` gives the target sltu/xori + bnezl (plain `!= 0` gave beqzl), and `out = 0;` moved after `side = (t->id & 0xc) >> 2;` puts lw 0xdc in the bnezl delay slot and the sw after andi (both in one attempt; optsweep hint opt_common_subs off not needed).
- match: FUN_001531f0 (0x1531F0), parked row 97.4% -> 100%: copied the shape of sibling FUN_001530c0 (same FUN_00152ae0 table getter): `int r = *tbl < idx; E *base = (E *)(tbl + 1); if (!r) { src = base + idx; r = 0; copy } else r = -1; return r;` with a {u16,u16} struct; early-return / `*p++` forms and the optsweep hint opt_common_subs off all stayed at 85%.
- match: FUN_00145c20 (0x145C20), parked row 89.8% -> 100%: copied sibling FUN_00145ca0: `#pragma opt_propagation off` + `register float z = 0.0f;` stored as float in one arm, the other arm an int store of 0x43340000 (optsweep hint opt_common_subs off not needed).
- match: FUN_00357f00 (0x357F00), parked row 43.8% -> 100%: `#pragma opt_propagation off` + `unsigned short m = 0x3FFF; unsigned short v = m ^ g; g2 |= v & 0x3FFF;` keeps 0x3fff in a register (daddiu + xor) instead of xori; an int m gave addiu and an extra `and` (86.6%); the optsweep hint schedule off was wrong (19.6%).
- match: FUN_0014d9e0 (0x14D9E0), parked row 89.2% -> 100%: uchar param reassigned (c = 42) + switch with case labels in ascending order 2,3,4 and an explicit `default: break;` gives the target's descending compare chain 4,3,2 (labels 4,3,2 without default gave 2,4,3); the optsweep hint no_branch_likely was wrong (61.5%, target uses beql).
- match: FUN_003383d0 (0x3383D0), parked row 85.2% -> 100%: `if (g == 0) { if (!call) g = f(g); } else { g = f(g); }` gives the target's separate bnezl tail (the `g != 0 || !call` form merged it, 10 words short); compare-chain switch written 13,14,12,11 gives target compares 11,12,14,13; g_9e95c0 store before g_1dde880; the jump table needs `--rodata 0x404ca0 0x404ccc`. The optsweep hint (opt_repositioncode) was not needed.
- match: FUN_0020be50 (0x20BE50), parked row 68.0% -> 100%: sibling 0x301130 P/W macros plus `t = g_9cb280 ? 1 : 0;` (long long t); the ternary splits a basic block so CW reloads g_1c0a458 after the lbu (as the target does), `!= 0` kept one load (68%); no pragma needed (optsweep peephole hint unused).
- match: FUN_0034af70 (0x34AF70), parked row 99.8% -> 100%: `i = (i % 20) * 34; ((unsigned char *)(i + (int)g_3d4098))[1] |= q;` (pointer cast to int, offset first, same idiom as sibling 0x34ACB0) gives the target's `addu offset,base` and also fixes the q register (t0, not a4); the Ent34[i] struct index and `i + ptr` kept base first; the optsweep opt_common_subs hint made it worse.
- match: FUN_00350940 (0x350940), parked row 94.8% -> MATCH: passing arg2 of FUN_002ebe08 as `g_3d4530.name` (char *, struct {char name[0x100]; int n;}) instead of `(int)&g_3d4530` moves the lui/addiu of g_3d4530 after the g_3d40a0 load as in the target; g_3d4640 kept a separate char[][32]; the 99.8% objdiff left is only t1/a5 register aliases and the g_3d4530+0x100 vs g_3d4630 reloc name (image byte-identical). Pragma hint not needed.
- match: FUN_002fec50 (0x2FEC50), parked row 99.1% -> 100%: writing the fn-ptr args as `(void (*)(void))(int)FUN_x` (as siblings 0x2ffd60/0x2ffb30 do) in the three calls whose `li a0` sits in the jal delay slot moves the constant after the a1/a2 setup; inline wrappers, int temps and fn-ptr locals did nothing; pragma hint not needed.
- match: FUN_00305940 (0x305940), parked row 64.9% -> 100%: moving `g_9e9738 = 0;` (char store) after the two short &= statements in each body lets the scheduler place the sb after both lhu loads as in the target; bodies kept textually different (~9 vs 0xFFF6) so CW does not merge the identical if/else.
- match: FUN_00155780 (0x155780), parked row 59.2% -> 100%: plain `void f(int side)` calling `FUN_0019f740((unsigned char)side)` then a `static inline body(unsigned char s)` with `body(side)`: side stays live across the call in s1, the u8 conversion is CSEd into s0 and the inline param copy gives `move v0,s0`; wrapping the call inside the inline too (single impl) lost the s1 copy, and nested inlines were refused by CW.
- match: FUN_00300490 (0x300490), parked row 99.9% -> 100%: in the case -2 body, `if (a == 2) { f(); return; } g(); return;` instead of `if (a == 2) f(); else g(); return;`: the if/else join made the then-arm branch to the else arm's exit `b` instead of straight to the epilogue (1 check).
- match: FUN_003012f0 (0x3012F0), parked row 99.8% -> 100%: index the 160-byte element from the base pointer via a local `i = g_1cb0c30` as `p[i*10+1] = 0; ((int *)p)[i*40+4] = 0x70000000;`: gives `addu v0,v0,a1` (idx+base) and the int store still CSEs the address; `p = &p[i*10]`, a char* sum or a 160-byte struct type gave base+idx or the wrong load order (4 checks).
- match: FUN_001484d0 (0x1484D0), parked row 99.8% -> 100%: moving `int f = p[0];` from last to first of the initialised locals (f,c,d,a,b) moved its lhu up to the target slot (p[3],p[5],p[0],p[2],p[4]) without changing any register; the load schedule followed the order of the initialisers (1 check).
- match: FUN_00203ba0 (0x203BA0), parked row 99.7% -> 100%: the byte is a 2-D table member `((u8 (*)[16])(base + 0x524))[c][x]` (row c, column x), not `[c][0x524]` from x+base; the natural index gave the `addu c*16,(x+base)` operand order directly (3 checks).
- match: FUN_0033e170 (0x33E170), parked row 99.7% -> 100%: case 4 body is a `static inline selectSide(unsigned char a)` helper (`g_sides[a].b06=1; g_sides[a^1].b06=0; FUN_0033dfc0(a^1);`) called with `(unsigned char)arg0 - 1`; the inlined parameter took a2 and the constant 1 a3, which no local/temp/cast form of the same code gave (4 checks).
- match: FUN_00194e10 (0x194E10), parked row 99.5% -> 100%: the third parameter is `int c` with the table index `(unsigned char)c` cast at the use, not an `unsigned char c` parameter; the mask went to a fresh a3 and a2 was passed through unmasked (1 check).
- match: FUN_00137710 (0x137710), parked row 99.4% -> image MATCH: `pad` declared before `pad2` fixed the s2/s3 swap (99.7%); the random column as an int temp `t = 2.0f * rand_unitFloat(); tbl[p->sel][t]` fixed the v0/v1 addu order (all code words equal); the {1,2},{0,2},{0,1} local template needed `fn.py start --rodata 0x35db80 0x35db98` (objdiff 99.8% = `@6` template name only, 4 checks).
- match: FUN_0033de90 (0x33DE90), parked row 99.3% -> 100%: the function returns `int r` (the picked slot); a void function put r in a2, returning it kept r in v0 for mfhi/index/compare with no extra instruction (3 checks; callers read it as unsigned char).
- match: FUN_002039e0 (0x2039E0), parked row 99.3% -> 100%: struct member `s->tbl[idx + t*16]` (no pointer temp) fixed the idx+s addu order (99.7%); `s->f20 * 0x100` instead of `s->f20 << 8` put t*0xC00 first in the last addu (3 checks).
- match: FUN_001594c0 (0x1594C0), parked row 99.3% -> 100%: case 28 `if (..) call;` falling through into `case 27: v = 22; break;` (shared v=22 block is a case label) turned our bnezl+copied v=22 into the target bnez+nop (1 check).
- match: FUN_00208cf0 (0x208CF0), parked row 99.1% -> 100%: clamp as a ternary `*s1 = v > 11 ? 11 : v;` gave the target bnez+nop instead of bnezl with sb in the slot (99.5%); `tbl[f65 + (f5C << 4)]` fixed the f65/f5C register swap and `+ tbl[..] * 16` last (not `<< 4`) the final addu order; an explicit `return;` closing the 0x400 block gave the branch to the shared `b` epilogue join (6 checks).
- match: FUN_00152150 (0x152150), parked row 98.6% -> 100%: the function returns the outcode (`unsigned short f(p) { unsigned short b = stage_outcode(p) | cam_outcode(p); ...; return b; }`): v0 left holding b at `jr ra` was the hint; returning it gave the target v0 colouring where void + every pragma/type lever stayed 98.6% (3 checks).
- match: FUN_00167800 (0x167800), parked row 98.6% -> 100%: block2's empty `else if (r & 4) {}` arm needed a redundant `ext = 0;` to keep the `b end` (99.8%); the `slt at` vs `slt v0` compare was fixed by a `long s = sum;` temp then `if ((short)lim >= s) cnt++;` (inline `sum > lim`/`sum <= lim` give `slt at`, `lim < sum` inline reorders the operands) (4 checks).
- match: FUN_001756b0 (0x1756B0), parked row 98.6% -> 100%: the 128.0f block written as `if (p[7] != 1) { if (s[0] != 0) DRAW } else DRAW` (not `if (p[7] == 1) DRAW else if (s[0]) DRAW`) gave the target beql to the else copy with the s[0] test falling through (1 check).
- match: FUN_0018efc0 (0x18EFC0), parked row 98.4% -> 100%: inner break test written `if (f70 <= j + i*n) break;` (f70 operand first) makes CW load f70 before the mult, giving the target lhu a0 / mult v1 / slt at,v1,a0; `j + i*n >= f70` and `!(j + i*n < f70)` stayed 98.4% (2 checks).
- match: FUN_001588e0 (0x1588E0), parked group J 98.3% -> 100%: the sh/lh spill of p[4] (not sq/lq + dsll32/dsra32 re-extend) came from declaring FUN_0015c820's params `short` with short locals (int locals gave a sw spill, 99.4%; volatile short gave sh but a smaller frame, 99.9%); `(u8)k > 5` gave slti at; the 9-entry jump table needed `--rodata 0x3dd2d0 0x3dd2f4` (added to the existing cfiles row) for a byte-identical image (5 checks).
- match: FUN_0019d740 (0x19D740), parked group C 98.3% -> 100% image (objdiff 99.9%, jump-table names only): a separate uchar counter k with `int i = k` after the loop gave the target's a1 counter + move s0,a1 copy; 0x30a `(unsigned)(g_9bda08 - 1) < 5` gave addiu/sltiu; FUN_0019ef10's param `int` (not uchar) gave the andi a0,a2 / move a0,s0 argument copies and fixed x's register; 0x30f uses its own uchar y/t with uchar prototypes for FUN_0019eae0/eb30 (4 checks).
- match: FUN_0016aa50 (0x16AA50), parked group E 97.9% -> 100%: with the volatile V v[4] stack array, writing `p[0].a = 16.0f;` between `fx = px;` and `fy = py;` (before the v[0].x/y stores) put sw 0x41800000,0x38(sp) right after the first cvt like the target; statement order decided the last misplaced store (2 checks).
- match: FUN_0020b7d0 (0x20B7D0), parked group F 97.6% -> 100%: int param d copied into a local `unsigned int d = d0;` (as in sibling 0x20ba90) gives the conversion-created vreg (target saved-reg order, extra move a3,v0) with a plain move instead of the short param's dsll32/dsra32 sign-extend (1 check).
- match: FUN_00334f60 (0x334F60), parked group C 97.6% -> 100%: in case 3 writing `g_1dde820 = g_3d2288[g_1dde808];` BEFORE the `g_1dde818 = 0; g_1dde800 = 0;` stores gave the target's a2/a3 table regs and store schedule (target emits sb 818 / sw 800 / sb 820, but source order is 820, 818, 800); jtbl own rodata 0x404910-0x404930 (4 checks).
- match: FUN_00141510 (0x141510), parked group I 97.6% -> 100%: preloading the FUN_0018dc80 args into the function's reused int locals (`s1 = *(u16*)(a+0xea); s0 = *(u8*)(a+0xf7);`, as in sibling 0x13dd00) fixed the lw a0 order (99.6%), and reusing s0 as the loop counter instead of a separate i gave the target's a1 counter / a2 pointer (5 checks).
- match: FUN_0031ef60 (0x31EF60), parked group I 97.0% -> 100%: varargs via __builtin_args_info(2); reusing the param x itself as the x-position (`x = (unsigned short)(x*16)`, no separate px) gave the target s2 (99.7%), and putting `x = (unsigned short)(x + 16);` BEFORE `g_1da2a10++;` swapped the a1/a2 temps to the target (4 checks).
- match: FUN_0033f2c0 (0x33F2C0), parked group J 96.9% -> 100%: in case 3 the target reloads g_1ddea64 at the clamp join before the FUN_003019d0 call; reading it there through `*(volatile int *)&g_1ddea64` (only at the call site, symbols.h unchanged) removed the bnezl/forwarded a0 and the dsll32/dsra32 (2 checks).
- match: FUN_0033d9b0 (0x33D9B0), parked group J 96.4% -> 100%: an else-if chain with `return;` ending the 0xa000 and 0x4000 branches and the shared loop after the chain (no goto) fixed the tail join b/nop and bnel to the epilogue (98.0%); the memmove size needs a double zero-extend, `int n; if ((n = (unsigned short)(count - c8)) != 0) ... (unsigned short)n * 2` (6 checks).
- match: FUN_00159930 (0x159930), parked group F 95.9% -> 100%: the source reuses the param `o` for r->p (`o = (O159930 *)r->p;` used through a cast), one variable with the larger live range took the target s0 for o/t where separate locals gave s=s0 (99.6%); then `short x, y` declaration order (not first-assignment order) fixed s3/s2 (4 checks).
- match: FUN_00344ad0 (0x344AD0), parked group E 94.8% -> 100%: g_1de42f8/42fc/4300 are one `int g_1de42f8[3]` (local extern, non-volatile): a store to one element kills the cached others (the 42fc/4300 reloads after each clamp) while the 4300 store still sinks into the bnez delay slot; volatile subsets could not do both. objdiff 99.0% is only reloc naming (g_1de42f8+4 vs g_1de42fc); image byte-identical (3 checks).
- match: FUN_00146130 (0x146130), parked group J 94.8% -> 100%: `#pragma opt_propagation off` (push/pop) + struct view of p (short x,y; u8 fl at 0x8c, fl loaded first) + `short x, y` locals updated with compound `x += h * f;` / `x -= ...` (no explicit (short) casts) fixed both the lbu-first load order and the x=a0/y=v1 binding; same shape should finish sibling FUN_00145e50 (99.3%, int x/y with casts) (1 check).
- match: FUN_0017e2d0 (0x17E2D0), parked group L 94.8% -> 100%: reading arg 2 of FUN_0018e400 as `*(volatile int *)(u + 0xdc)` moved its `lw a1` into the jal delay slot after the `lhu a2,0xea` (temps, comma form and an int third parameter made no difference); passing `u[0x586]` as arg 1 instead gave 97.8% with an lbu reload (3 checks).
- match: FUN_00339930 (0x339930), parked group E 89.7% -> 100%: `#pragma opt_common_subs off` (push/pop) + sequential 11-byte copy g_1dde868..872 = g_practice.o0..oA with `g_1dde8f0 = 0` after the copy; earlier pragma-free sequential orders peaked at 89.7% (this exact order without the pragma not re-checked), and opt_propagation off with 8f0 first stayed 89.6% (2 checks).
- match: FUN_0017cff0 (0x17CFF0), parked group F 88.0% -> 100%: first-assignment order p, x=p[0], y=p[0x20], z=p[0x40], wa, wb, hi, lo, f (first assigned = highest temp reg: x t1, y t0, z a3, wa a2, wb a1) fixed the prologue colouring; previous order wb, p, wa, x, y, z gave wb/wa the high regs (3 checks).

## 2026-11-28 file splits, first candidates
- scripts/filesplit.py (layout evidence: shared literals, inverted single-use data order, divcheck, pragmas) gives 59 candidate files, 22 of them made entirely of matched C units.
- scripts/filemerge.py merges and verifies one candidate at a time, in the worktree build/wt-split (branch filesplit), so the build stays out of the running permuter's way.
- Finding: the original build had read-only strings. CW's default puts literals in .data; with `#pragma readonly_strings on` the string pools reproduce exactly (order, dedup, 8/16 alignment).
- 3 files verified, each `make verify` MATCH: 0x1346C0-0x134930 (3 functions), 0x15DA50-0x15DBA0 (2), 0x14AD20-0x14AF50 (2).
- 3 not merged:
  - 0x13E1D0 (9 functions): FUN_0013e5e0's return type disagrees between units;
  - 0x150CC0 and 0x15D110: `task_create` declared with different private struct types.
- fn.py uname() and unitof now find the unit that contains a function, needed for multi-function units. Details in docs/FILE-SPLITS.md.

## 2026-11-28 file splits: the all-matched candidates
- 22 candidates are made entirely of matched C units. Results:
  - 14 files verified (33 functions), each one `make verify` MATCH, evidence in docs/FILE-SPLITS.md;
  - 8 blocked by type disagreements between the units, added to docs/PASS-PLAN.md as T1-T5 (Task first).
- filemerge changes:
  - multi-name `extern` lines are split;
  - prototypes without `extern` count as declarations;
  - on a disagreement it tries each unit's variant (up to 16) and records the one that matches (2 files matched that way);
  - `--no-strings` keeps strings extern when the pool holds strings used only from a data table (2 files).
- fn.py check scores from the linked image first: a byte-identical function is 100%; objdiff's % is shown only for real differences. Merged files no longer show `@N`/offset noise. progress.py already scored by image range: all 33 merged functions are counted (2760 total unchanged).
- readonly_strings as the build default:
  - `-str readonly` on the command line: the full rebuild is DIFFERENT in one unit (fun_00159a70, register allocation, 12 bytes). The no-op `-str reuse` gives the same difference, so the cause is the extra argument (command-line sensitivity, like the environment pad in gap.sh), not read-only strings.
  - `#pragma readonly_strings on` at the top of src/symbols.h: the full clean rebuild of all units is MATCH. Today only the merged files contain real string literals (the other quoted text in src/ is inline asm), so nothing else is affected. Not adopted yet; the per-file pragma in the merged files stays.

## 2026-11-28 readonly_strings is the build default
- `#pragma readonly_strings on` moved to the top of src/symbols.h; the per-file pragmas of the 8 merged files that own strings are removed, and filemerge.py no longer adds one.
- Clean rebuild of every unit + make verify: MATCH. (`-str readonly` in CFLAGS stays rejected: it shifts allocation in fun_00159a70.)

## 2026-11-28 T1: one Task (include/task.h)
- include/task.h: `Task` (0x34 bytes: prio 0x04, fn 0x08, work 0x10, next/prev 0x14/0x18, arg 0x1C, age 0x20, name 0x22) from task_create, the unlink (0x155CA0) and the scheduler (0x155DD0); `Task *task_create(void *fn, char *name, int prio, int size, int arg)`. Included from src/symbols.h.
- All 70 private task_create declarations and the 41 private return-type views (`{ char pad[0x10]; X *data; }` and similar) are removed; uses go through `->work` (cast where the code dereferences it). `void *fn` because CW rejects `void (*)(void)` for a typed function-pointer parameter; `int arg` because callers pass ints and pointers (pointer callers cast).
- Pitfall: a declaration-stripping regex that allowed whitespace as the "type" also deleted bare call statements (scene_AttractRanking lost a call; the image shrank 1632 bytes). Redone with a regex that needs a type word. Pointer arithmetic on the old `char *` return (`task_create(..) + 0x10`) has to become `->work`.
- make verify MATCH (clean rebuild of every unit). 30 units still have `{ char pad[16]; X *p; }` views that may be task parameters (task functions' `t`); left for the Actor/naming passes.

## 2026-11-29 T5: one prototype per function (include/funcs.h)
- scripts/funcs.py: survey + apply; include/funcs.h at the end of src/symbols.h. Safe prototypes in four address batches (334, 761, 510,
  348) then a final pass, each `make verify` MATCH; conflict/upgrade pass (definition prototypes for callers that disagreed) adopted 154,
  excluded 529 (compile errors) and 72 (code changes). Total 2142 prototypes; private declarations removed from about 1300 units.
- Pitfalls: a funcs.h reader that skipped lines with a trailing comment dropped the earlier batches (caught: count went from 1095 to
  762); `shared_types` must only count headers that symbols.h includes (`Actor` in include/actor.h broke every unit); `make -j4` output
  interleaves compiler messages, so error attribution recompiles each failing unit alone; calls inside `#define` bodies are reported at
  the expansion line.
- Hand fixes: FUN_003036d0/FUN_00303610 (stubs) take the string their callers pass, FUN_00303610 returns the value its caller tests;
  FUN_00170ec0 takes the scene argument; casts at call sites for FUN_0018efc0 (`(unsigned char)a`, `(int *)`, `(char *)0x4000`),
  FUN_0018e750/FUN_0018f420/FUN_0018f4b0, and the 0x3059F0 units (narrowing casts). All fn.py check 100% and make verify MATCH.
- filemerge: compares function declarations by type, puts prototypes after the types, leaves out a generated prototype whose types are
  defined between the functions. Merged 0x321490 (2), 0x170CB0 (4), 0x3059F0 (5). 0x150CC0 and 0x15D110 now need private-struct
  unification (T6). Finding on narrow parameter types (callers without prototypes in the original?) in docs/PASS-PLAN.md.


## 2026-11-29 Saved attempts after T1/T5
- 55 nonmatching/ attempts did not compile with include/task.h + include/funcs.h, 4 compiled to different code. Rebuilt 59 from their
  pre-T1 versions (87e72248) with the rename technique (scripts/nmfix.py), not with casts: it keeps each attempt's own declarations, so
  its code and stored % hold by construction. Check: scripts/nmcmp.sh against 87e72248: 260 of 261 SAME, all 261 compile.
- Drop: fun_0032cc50 (stored 98.5%): with the new headers it compiles to different registers (27 of 96 words differ; 0 with the old
  headers, i.e. it may be a full match in the old environment). Left as committed; listed for the re-sweep.

## 2026-11-29 No-prototype experiment (FUN_00336a10, `int FUN_00336a10(unsigned short mask, char sides)`, 7 caller units)
- Old-style (K&R) definition: matches (0 of 54 words differ).
- `extern int FUN_00336a10();` at the callers, casts removed: every caller is shorter (the target narrows the second argument at each call).
- `int FUN_00336a10();` with explicit `(signed char)(x + 1)` casts: 5 of 6 callers match; fun_00333300 differs (31 words): CW computes the
  explicit cast once and keeps it in s0, the target narrows again at every call, which is what a prototype conversion does.
- The definition's own prototype `(unsigned short, char)` at every caller, all `(signed char)` casts removed: the whole image MATCHES.
- Conclusion for this function: the callers saw the real prototype; the casts and `(int, int)` declarations were artefacts of matching
  each caller alone. The "callers without prototypes" reading in PASS-PLAN.md does not hold here. It also shows the conflict pass
  over-excluded: FUN_00336a10 is in config/funcs_exclude.txt as a compile error, but its definition prototype compiles and matches in
  every caller (the error attribution blamed every candidate name within 4 lines of an error). funcs.h unchanged (as asked).

## 2026-11-29 Actor offset census (docs/ACTOR-CENSUS.md)
- scripts/actorcensus.py on the original code: 207 functions take an Actor (134 seeded, 73 propagated), 216 offsets 0x000..0x608, widths
  agree except 0x46C; work area of the Actor tasks is 0x60C (likely sizeof(Actor)); 20 of 22 actor.h members seen; nothing at
  0x100..0x1FF; member addresses 0x268/0x28C/0x29C/0x314/0x5F8 passed to callees (embedded objects).

## 2026-11-29 funcs.h exclusions retested one at a time (scripts/funcs_try.py)
- 601 excluded names, each alone: prototype added, every unit that mentions it recompiled and compared with a verified baseline build.
  Kept 79 (the batched conflict pass had blamed every candidate name within 4 lines of an error, e.g. FUN_00336a10). Rejected 521 with a
  per-function reason in config/funcs_exclude.txt: 470 compile errors (mostly implicit pointer/int conversions at a call), 51 code changes.
  funcs.h now 1915 prototypes. make verify MATCH. 7 saved attempts then clashed with the new prototypes; rewritten with nmfix.py, nmcmp.sh
  vs HEAD SAME, 261/261 compile. scripts/funcs_conflicts.sh removed.

## 2026-11-29 Correction: fun_0032cc50 is argv/pad-sensitive, not header-sensitive
- The "drop" above was a measurement artefact: nmcmp.sh compiled the REF copy from a longer path (build/nmcheck/.../ref/...), and the
  longer argv alone moves fun_0032cc50 from s0 to s1. Same paths, old vs new headers (worktree at 87e72248): identical code for all 260
  attempts that compile at REF (fun_0020ed00 is a GCC unit). nmcmp.sh now compiles REF in a detached worktree.
- Pad scan (0..2400): fun_0032cc50 matches fully at pads <= 680 (the build uses 930; FUN_00159030 needs 696..1160). fun_001859f0 also
  moves (59 -> 43 words from 1600). fun_0015dc30 and fun_00309e80 show 0 differing words (relocations masked) at every pad: their
  remaining difference is in relocations/data; to check. Per-unit pad proposed in docs/TOOLS.md, not adopted.

## 2026-11-29 Actor struct (include/actor.h, 0x60C)
- Generated from the census: the 22 named members kept as they were, plus one member per accessed offset (type from width and load
  sign; name = type letter + offset; comment = functions seen, seeded count, "census-uncertain" when only propagated functions use it).
  218 members, no overlaps, all naturally aligned; 0x100..0x1FF one opaque array; size check sizeof == 0x60C. make verify MATCH.
- First files: fun_001699c0 (17 raw offsets -> members), fun_0016e9b0 (B507 macro through pad504[3] -> b507); then scripts/actorconv.py
  over every unit with `Actor *` variables: 21 more accesses in 16 units, none restored. Objects identical, make verify MATCH,
  261/261 saved attempts compile (the one that uses Actor: same code).
- Left: 79 matched census functions reach the Actor only through `char *`/`int` variables (list: `python3 -I scripts/actorcensus.py`, then
  docs/actor/actor_census_functions.tsv minus the units that declare Actor). Switching them retypes variables, where earlier passes saw
  CSE/register changes (FUN_00141280, FUN_00146490): file by file with make verify.
- 2026-11-29 match: fun_0032cc50 (0x32CC50) with its per-unit pad 400 (config/gap_pad.tsv): the parked 98.5% attempt is byte-identical at pads 0..680.

## 2026-11-29 Per-unit pad + pad scan
- scripts/gap.sh reads config/gap_pad.tsv (default 930); fun_0032cc50 matched with pad 400 (window 0..680). batch.sh reverts agent edits
  to the file (test-batch doccommit, ALL PASS 146; test-batch limit raised to 60 min since that scenario rebuilds every object twice).
- scripts/padscan.py over the 246 parked/deferred saved attempts, pads 0..2400 step 100: none matches at another pad; only fun_001859f0 is
  pad-sensitive (59 words at 930, 43 from 1300 up). Added to the re-test list (docs/PASS-PLAN.md).

## 2026-11-29 Actor: symbols.h includes actor.h; raw users retyped
- actor.h included from src/symbols.h (MATCH, saved attempts compile). Actor-typed prototypes into funcs.h with funcs_try: FUN_0016b700 kept;
  FUN_0013cfa0, FUN_001699c0, FUN_0017fed0, FUN_0033a9b0 rejected (callers pass private views or call them undeclared).
- scripts/actorretype.py, one function at a time, kept only if the defining unit and every caller compile to identical objects: 40 of the
  79 raw users retyped (parameter or task-work local -> Actor *, raw offsets -> members, other uses cast back to the old type; funcs.h
  prototypes updated with (Actor *) casts at the calls). 8 of those reverted again: census-propagated only, and none of their offsets is
  used by a seeded function (0x0..0x6 point-like accesses in FUN_00143280/001432f0/001433c0/00143490/00143740, 0x280 in FUN_0017fdd0/
  FUN_00180230, 0x35C..0x36F in FUN_00180170): an identical object does not show the pointer is an Actor. Kept 32; make verify MATCH;
  nmcmp vs ebabc76a: 259 SAME (fun_0020ed00 is GCC).
- Left 47: 11 task functions with the Actor local in another form, 7 with a private view struct parameter (S161040, Obj17e980, ...),
  12 with int/char */void */int * parameters accessed in other forms, 3 whose code changes (CSE: FUN_0015f340, FUN_00164740, FUN_0016b500),
  8 unproven (above). Evidence for an embedded struct: FUN_00141a70's Blk141 view at actor+0x3F0..0x480 (the halfword region 0x400..0x47F).

## 2026-11-29 Naming tier for batch.sh
- Nights had no work left (parked tier empty; the permuter alone used 3 of 16 cores). New `batch.sh --tier naming`: scripts/naming.py
  bundles the 2488 matched-but-unnamed functions into 72 bundles of 40 (config/naming_bundles.tsv; scene, hud, gfx, cam first). One
  Sonnet agent per bundle reads a CPU-built context (code, callers/callees, strings, globals) and writes only a proposals TSV; batch.sh
  validates and applies it (fn.py rename --no-split, one make split + verify, commit or restore). overnight.sh runs it once todo, retry
  and parked are empty. Design choice: the agent never renames or edits tracked files itself (a tracked edit stops the batch, exit 4),
  so one bad bundle cannot leave the tree half-renamed. test-batch: scenarios naming + namingedit, ALL PASS 155 (the namingedit stub
  edits one .c unit: a header edit forces a full rebuild in the exit verify and ran over the 600 s per-call limit).

## 2026-11-30 Naming tier n001-n005 reviewed; descriptions, convention, normalisation
- Review of the first night (n001-n005, 161 renames): quality good, `guess` names kept.
- Persisted: confidence was already in calib/symbols.tsv (all 161 checked); the reasons are now `/* desc: ... */` comments above each
  definition (naming.py apply writes them; backfilled for n001-n005 with `naming.py backfill`). make verify MATCH with the comments.
- Rule: no `Alt` names; identical bodies with no difference in use -> NAME_2 + "identical body to NAME". 0x12ED00
  gfx_tryLoadCharaPalettesAlt -> gfx_tryLoadCharaPalettes_2 (identical body; only its caller differs: one-shot member load
  FUN_00321410 vs the staged load FUN_003212a0).
- Convention (scripts/naming.py CONVENTION, docs/TOOLS.md): scene_change(fn, task) only sets task->fn, so Loop/Exit handlers are task
  states; Task = task_create's function; scene-owned code uses scene_<Scene> stems, menu_ only for cross-scene helpers. Normalised 34 of
  the 161: e.g. menu_charaSelectDirectorTask -> scene_CharaSelectDirectorLoop (installed by scene_change, not task_create),
  scene_titleReturnRelease -> scene_ReturnToTitleExit (a state, not a direct call), scene_rankingLoadTask -> scene_AttractRankingLoadTask,
  result_task* -> result_load*, fx_createToolBack -> fx_createToolBackTask. make verify MATCH, 258/258 saved attempts compile.
- fn.py rename kept only 3 columns of calib/symbols.tsv: it now keeps a global's size column.
- describe() first matched call sites too (2 backfilled comments landed in a caller; moved). test-batch ALL PASS 157 (naming: Alt rejected, desc comment written).

## 2026-12-02 Build from a user-supplied ELF (private GitHub repo prep)
- The ELF path is now `ORIG ?= orig/SLPS_256.60` (Makefile, exported; scripts read `$ORIG`); `orig/` is gitignored and refused by the
  pre-commit hook. Locally orig/SLPS_256.60 is a symlink to the existing ELF. config/splat.base.yaml carries the top-level
  `sha1: 5b40279f...` (VER 1.03); splat exits 2 on another file (tested). gen_splat_yaml.py fills target_path from ORIG.
- README.md (what it is, ELF/compiler not included, setup: orig/, compiler, wibo, mwccgap + patch, .venv from requirements.txt;
  make split && make verify) and requirements.txt (the venv's pinned splat stack).
- config/ghidra_starts.txt (9331 function starts) is tracked, so fingerprint.py no longer needs the private Ghidra export
  (`--from-ghidra` regenerates it); fp.tsv identical. inventory.py and gen_queue.py exit 0 with a message when analysis/ is missing;
  CLAUDE.md marks analysis/notes as local only. History not rewritten (as decided).
- Fresh clone (scratch, no analysis/, no network): ELF copied to orig/, compiler/wibo/mwccgap set up per README -> make split +
  make verify MATCH, splat.yaml regenerated unchanged. Makefile now creates build/ before fp.tsv.
- naming.py build appends the next round after the highest bundle id, keeping existing rows (it used to reuse n001.. and would have
  overwritten build/naming results). test-batch builds a round when none is todo. Two test-batch runs started at once collide in
  build/test-batch/ (both failed); one clean run: ALL PASS 157.

## 2026-12-03 n038 fixed; naming round 2 queued; test-batch lock; retest.sh
- n038 (round 1, "make split/verify failed after 40 renames"): the renames are fine; the desc comment above 0x159A70
  (fx_cmdSpawnEffectAnim39, 117 bytes) changes its register allocation (s1/s2/s3 swapped, 12 bytes). A one-word comment or a blank line
  matches, a two-line comment or the same comment at the top of the file does not: code generation depends on the source length, the
  same quirk as GAP_ENV_PAD (its neighbour FUN_00159030 is pad-sensitive, docs/TOOLS.md). Objects are deterministic (a harmless comment
  gives an identical .o), so naming.py apply now, when verify fails, compiles each commented unit with and without its new comments and
  drops them where the object differs; the description goes to config/naming_desc.tsv. Replayed in a scratch worktree: n038 40 renamed,
  0x159A70's description in the TSV, MATCH (apply 5.5 min).
- Round 2: n038 back to todo (it runs first) plus n073-n102 from `naming.py build` (438 more functions; 478 in all).
- test-batch.sh: flock on build/test-batch.lock (a second run exits 9, tested); the worktree is reused and kept by default (`--fresh`,
  `--clean`; --reuse/--keep accepted).
- scripts/retest.sh REF: the re-test pass (verify, check-nonmatching, `NONAMES=1 nmcmp.sh` (new: names mapped to addresses, so a rename
  compares SAME), diffkind rescore of DIFF attempts next to the stored %, test-batch).
- retest.sh against the round-1 start (7dba7840, i.e. the whole of naming round 1): verify MATCH, 257/257 saved attempts compile, nmcmp
  NONAMES 256 SAME, 0 DIFF, 1 REFFAIL (fun_0020ed00: its INCLUDE_ASM needs build/asm_inc, which nmcmp's REF worktree never splits; the
  attempt is GCC library code at 57.9%), test-batch ALL PASS 157. RETEST PASS. (A test-batch run before it failed only "main working tree
  still clean": I edited docs during the run; every scenario passed.)

## 2026-12-04 Round 2 retest; merge tier; T2; source-size sensitivity
- permport (pre-flight step) by hand: nothing new; --retry: 0x18FEB0, 0x311EB0 still pending (old port.txt notes). make verify MATCH.
- Naming round 2 (n038 + n073-n102) ran overnight. n038: the agent proposed 28 of 40 and left 0x159A70 unnamed, so desc_guard
  did not trigger; 12 of n038's functions stay unnamed for a later round.
- retest.sh c1fb8ca3 (round 2): verify MATCH, 257/257 attempts compile, nmcmp NONAMES 257 SAME, 0 DIFF, test-batch ALL PASS 165. RETEST PASS.
  Fixes on the way: nmcmp's REF worktree is split (INCLUDE_ASM attempts compare; fun_0020ed00 REFFAIL -> SAME), `echo -nn` printed
  nothing (NONAMES shared the plain cache dir), inc_asm --src regenerates pieces older than the last split; test-batch re-splits and
  cleans a reused worktree (a reused worktree from before round 2 failed to link, then an interrupted run's untracked file).
- fn.py rename did not update config/funcs_exclude.txt: 440 of 526 names were stale FUN_ names after the two rounds (a funcs.py apply
  would have put them back into funcs.h). Repaired by address; rename and naming.py now cover the file.
- Merge tier (scripts/mergetier.py, batch.sh pre-flight, docs/TOOLS.md): auto-merges filesplit-evidence candidates only; tries in
  config/merge_attempts.tsv (seeded with the T-item ranges and 0x32C930: file_findDiscEntry void/int conflict); name-prefix runs (242
  runs, 1925 units) only in docs/MERGE-REVIEW.md. First real merge: 0x13E1D0-0x13E6C0 (9 units).
- T2 needed no re-match: the caller casts `(unsigned char)` at both calls of the int definition (byte-identical), which unblocked that merge.
- Source-size sensitivity (n038): only the .c file's byte size matters (not position, content, lines or headers); boundaries 2071|2072 and
  4088|4089. 0x159A70: <= 2071 and >= 4089 match, 2072..4088 not; >= 4089 matches at every pad 0..1200, <= 2071 only at 700..1000. All units
  padded to 4100: 2698 identical, 5 differ, and those 5 match only <= ~4088 at any pad. Tool: scripts/sizefloor.sh.
- Proposal (not adopted): gap.sh pins a size class instead of normalising (no single size suits every unit): pad each source to >= 4096+
  bytes before compiling, except the units listed in a config/size_small.txt (the 5 above; regenerated with sizefloor.sh). The padded copy
  goes through a second fixed-length symlink (/tmp/kp-<hash>/src/<unit>.c, same argv length as now). Gains: comments, longer names and other
  edits can no longer move the 2698 units across a boundary, 0x159A70-like units become robust to the environment size too (0..1200),
  and new matches are found under the same rule. Cost: one more per-unit table like gap_pad.tsv; the 5 listed units stay fragile
  (desc_guard still covers them). Check before adopting: a full build with the rule (expected MATCH) and check-nonmatching/nmcmp for the
  saved attempts (an attempt's best % may move).

## 2026-12-04 T3-T6 struct pass
- T3 done: include/discfile.h `FileEnt` (0x20) for `g_366de0[920]` (disc file table: name, lsn 0x08, size 0x10, sector count 0x18 as a
  union of `int w` (lw users) and `long long d` (ld users)); the four private views (F1A3D, F1A3E, F1A42, SceneEnt) are gone. make verify
  MATCH unchanged. Merge 0x1A3DB0-0x1A43F0 (6 units) MATCH.
- T4 done, wider than planned: the 0x22E records at 0x9B48C0 are the 8 pad input slots (8 * 0x22E reaches g_charTbl at 0x9B5A30 exactly).
  include/padslot.h `PadSlot` (flags, prev/cur/press/rel, held, kind8, holdTime[6], head + hist[64], head2 + hist2[64], count, repeat
  period/timer, turbo[4], lock) replaces RbBuf and 11 private SlotXXXX views in 12 units; D_9B48C0 -> g_padSlots (likely; a duplicate
  calib row dropped). 171f40's byte view of the input halfword is `*(unsigned char *)&p->hist[k].input` (same code). The 7 saved
  attempts with their own declaration use the symbols.h rename technique (nmcmp: all SAME).
  Merge 0x16A050-0x16A650 needed `--no-strings` (s_362dd0 is a data table that lies before other files' data, not a string of this file)
  and com_inputCharCommand's `c` as `unsigned short`: the callee pad_feedSlotCommand masks its `unsigned short a2` itself (int a2 drops
  that andi), and with an `int c` the caller gains one. MATCH.
- T6 done: 0x15D110: one `V4 {x,y,z,w}` and the `V4 f[4]` + `f44` Obj in all three units; fx_createToolBackTask calls gfx_makeVertex
  with `&a.x` and the definition's `float *` prototype. Merge (3 units) MATCH.
  0x150CC0: `Rec` renamed PanelRec (stage_createPanelTasks) / ObjRec (stage_createObjectTasks), they are different records; the
  definition prototypes of stage_calcParallaxPos/stage_setQuadUvs/stage_setQuadColors with pointer casts at the calls (no code change).
  The merge then differed only in the string pool: the 2-byte " " (0x3DD0D0) followed LensFlare (ends 0x3DD0CA) at 8 alignment, but CW
  aligns a string literal of <= 4 bytes to 4 (1/2/4-byte literals: readelf align 4) and 5+ bytes to 8. Written `" \0\0\0"` (5 bytes):
  MATCH (7 units). docs/MATCHING-TIPS.md "Short string literals".
- make verify MATCH, make check-nonmatching 257/257 after each step.
- Member naming tier (scripts/membername.py, `batch.sh --tier members`, overnight.sh after the naming phase; docs/TOOLS.md): 207
  offset-named Actor members in 11 bundles (config/member_bundles.tsv). Tested in a scratch worktree: s000/s002 -> posX/posY (45 s),
  b8c -> sideBits renamed in 32 files and left in the 19 where it belongs to another struct (compile check per file), MATCH; bad style,
  existing name and out-of-bundle proposals rejected. test-batch scenario `members`. check_nonmatching.py now generates build/asm_inc for
  INCLUDE_ASM attempts (a fresh worktree failed fun_0020ed00).
- T3-T6 in one Opus session (analyst, own worktree, merged as 94f90001): include/discfile.h FileEnt (T3), include/padslot.h PadSlot for the
  8 pad slots at 0x9B48C0 = g_padSlots (T4), one V4/Obj (T6 0x15D110), PanelRec/ObjRec (T6 0x150CC0); merges 0x1A3DB0 (6), 0x16A050 (4),
  0x15D110 (3), 0x150CC0 (7). Details in its own section above. Checked after the merge: split + verify MATCH, 257/257 attempts compile,
  structguard clean; retest.sh 044b059c: 257 SAME, test-batch ALL PASS 171. Only 0x32C930 is left in "Not merged yet".
- test-batch: the members scenario touches include/actor.h, so the next scenario's serial make rebuilt everything and doccommit hit the
  600 s limit; a parallel make verify after the members scenario fixes it. .claude/worktrees/ (agent worktrees) is gitignored.
- T2 was asked to go into the queue; it needed no queue item (a cast at the caller, see above).

## 2026-12-05/06: size floor, members review, 0x32C930 merged, targeted parked phase 3

- Permuter: today's runs ended at scores 55..335 (none 0); permport had nothing to port; make verify MATCH.
- **Size floor** (scripts/gap.sh, docs/TOOLS.md "Source file size"): every source < 4096 bytes is compiled from a copy padded to 4096 with a
  trailing comment (build/szf, reached through /tmp/kz-<hash> so argv keeps its length); config/size_small.txt (human-only, guarded by
  batch.sh like gap_pad.tsv) lists the units compiled as they are. Full rebuild MATCH. The n038 case: 0x159A70 grown to 2982 bytes differs
  with the floor off and matches with it. retest.sh vs 0cc99ea90: verify MATCH, 257/257 attempts compile, NONAMES 256 SAME, 1 DIFF:
  fun_00187e30 (parked) 14 -> 25 register words at the same 82 (its objdiff % went up, 93.2 -> 94.7). test-batch's only failure was the
  members scenario (all 11 bundles done, nothing to run): it now commits a fixture bundle of the offset-named members still left
  (i050 i054 h0f4 b264 b283 b3df s4d4) when peek is none; ALL PASS 171.
- naming_desc.tsv fallbacks: none existed (no naming round needed the fallback since desc_guard), so nothing to move back inline.
- **m006's 36 rejections** were not struct conflicts: the agent also proposed names for 0x430..0x482, outside its bundle; apply refused
  them ("not in the bundle") and m007 (20) and m008 (16) named all 36. No rename by hand needed. Members tier total: 200 of 207 renamed;
  left: i050 i054 h0f4 b264 b283 b3df s4d4 (agents gave no name).
- **0x32C930-0x32CDD0 merged** (4 units). The void/int declaration was not the blocker (0x32C930 alone compiles the same with `int`).
  Real blockers: (1) three units each had a local `struct Obj` (one task object): unified to 0x32CC50's definition, `cnt` = `v38`;
  (2) 0x32CC50 (file_LoadBcccFileReadLoop) has the s0/s1 swap in any file >= 4089 bytes, at every pad (merged 5.1 KB: 98.4% at pads
  0..2000). The merged file is kept at 3748 bytes (tab indentation; the four desc texts in config/naming_desc.tsv) and listed in
  config/size_small.txt; it matches at the default pad, so the old fun_0032cc50 gap_pad row is gone. filemerge also drops multi-line
  desc comments (0x32CBA0's): worth fixing in filemerge.py.
- **Targeted phase 3**: optsweep.py now compiles through gap.sh (pads, size floor; before it ran wibo directly). optsweep --parked
  (243 rows x 35 variants, 2 min at 14 jobs): 79 rows improved by a single pragma, one of them to 0 words (0x145E50);
  0x15DC30 was at 0 words already at base. scripts/parked_rescore.py (new) rebuilt
  every parked/deferred attempt and scored it with objdiff (unit %, functions weighted by size: a first version took only the row-address
  function and called 0x30E8C0's 16-byte thunk 100%). Two matches straight from it:
  - 0x145E50: saved attempt + `#pragma opt_rebuildconditionals off` -> MATCH (commit "match: fun_00145e50 ... via #pragma").
  - 0x15DC30: saved attempt, started with its jump table (`--rodata 0x3dd3e0 0x3dd40c`) as its queue note said -> MATCH.
  13 more rows improved over their recorded % (11 by a pragma variant, 2 by the headers) -> config/parked_order.txt with `only`
  (fn.py peek picks listed rows only; `fn.py brief` shows the rescore reason and the pragma to try), phase 3 started. 0x167C40 and
  0x18AB50 are register-only and wait for the parked permuter first. The other 228 rows wait for a later phase.
- test-batch on the phase-3 tools (only line, rescore reason in brief, members fixture): ALL PASS 172.
- match: fun_00204510 (0x204510), parked 98.9 -> 99.7% with #pragma opt_optimizecontrolflow off (optsweep hint), -> 100% by writing the mode==0 early return as `if (a == b) ; else return;` (target beq-to-body + b-return instead of bne-to-return; also fixed the mode register).
- match: fun_003114d0 (0x3114D0), parked 95.6 -> 97.9% with #pragma opt_dead_assignments off (optsweep hint), -> 100% by writing both side-HP lookups as `unsigned char o0 = g_sides[0].b28; y = g_sides[1].member[g_sides[1].b28].s08; x = g_sides[0].member[o0].s08;` (only the side0 byte in a temp; under the pragma the old two-temp form compiled to the exact side-mirror of the target).
- match: fun_0016b220 (0x16B220), parked 95.0 -> 95.5% adding #pragma opt_unpromotetypes on to opt_propagation off (fixed the o1/q s1/s2 swap), -> 100% by reading p+0xdc as `*(volatile int *)` in the 3 actor_getAnimScript/actor_getAnimFrameAttr calls (volatile load is emitted first, lw a0 before lhu a1/lbu a2; same as fun_0016abf0).
- match: fun_0032b7c0 (0x32B7C0), parked 91.2 -> 93.5% with #pragma opt_repositioncode on (optsweep hint), -> 97.4% with `unsigned short mode` local (gives the target andi 0xffff on mode) and `int t` (plain beqz), -> 100% by declaring locals t, mode, x, y (register order a4/a3/a2/v0 follows reverse declaration order; x before y fixes the lh order).
- match: fun_0014dea0 (0x14DEA0), parked 82.2% -> 86.3% with no pragma and an `unsigned char c` constant (daddiu 10, the uchar rule), -> 100% by assigning `c = 10;` after the clamp `if (t >= 2) t = 0;` (declared before it, the li was hoisted into a bnez delay slot; after it, CW copies it into the bnezl likely slot and the fall-through arm as the target does).

## 2026-12-06: filemerge dropped comments; fixed, merges repaired

- After phase 3's nightly (02:18-02:47: the 9 `only` rows, 5 matched by Opus: 0x204510, 0x3114D0, 0x16B220, 0x32B7C0, 0x14DEA0; 0x12E930
  99.4% -> permuter; the naming and members tiers had nothing left, so it stopped at exit 0) the merge tier was turned off by default for
  nightly runs (scripts/nightly.sh passes MERGE_TIER to the unit, default 0) until the fix below; now back to 1.
- **Audit** of all six `merge:` commits (54f9d889d 244ea284c 4338a68e7 880fb2c5a 74465743f 6e449cc71; today's pre-flight merged nothing):
  28 comments lost, every per-unit name line (`/* name 0xADDR, N bytes */`) after the first and 0x16A050's two-line desc; single-line
  descs directly above their function survived. 0x32C930's four descs were already in config/naming_desc.tsv (the file is kept <= 4088 bytes).
  Cause: filemerge's statements() normalised every comment-only header statement to "" (norm() strips comments), so only the first
  survived dedup, and a comment over several lines was glued to the next declaration (dropped with it when that was a duplicate).
- **Repair** (48d8cdf28): each lost comment put back directly above its function (found by address; name lines with the current name),
  the stranded first name line moved above its function too; make verify MATCH. 0x32C930 stays 3898 bytes.
- **filemerge.py**: the comment block above each function travels with its body; multi-line comments and trailing comments on declarations
  are their own header statements, deduplicated by text; a merge whose file would still lose a comment is REFUSED (exit 2, restored).
  Replays: 0x13E1D0's nine units from 6e449cc71^ -> MATCH with all 18 comments above their functions; 0x16A050 from 880fb2c5a^ keeps every
  comment (DIFFERENT as expected: that merge also needed a hand type change).
- test-batch scenario `mergecomments` (real filemerge via the merge tier on two small matched units with comments of every kind, and the
  refusal): 9 checks pass. The `order` scenario picked a row tonight's real phase 3 had already tried, so peek skipped it: it now uses a
  fresh phase (999). test-batch ALL PASS 181. Merge tier back on by default for nightly runs.

## 2026-12-06: structural pass (Actor users, Task views, members), parked phase 4

Done in a scratch worktree, one function or unit at a time, each compared object-for-object (disassembly + relocations) with a verified
baseline build; full rebuild MATCH, saved attempts vs 82c1b4593 (nmcmp): 250/250 SAME. 12 commits `types:`/`members:`.
- **Raw Actor users.** At function level 32 census functions were still raw (the 47 of 2026-11-29 included units since typed by later
  work). Proof rule, the same one that rejected the 8 on 11-29, now written down: a parameter becomes `Actor *` only if (1) at least one
  call site provably passes an Actor (census flow from the 11-29 seeds, which predate any retype; or a caller variable already typed Actor),
  (2) the function itself uses an offset >= 0x100 that seeded functions use at the same width (or passes the pointer to a proven Actor
  parameter), and (3) no caller is known to pass something else. build/scratch/actorproof.py reports (1) and (2) per function.
  - Typed (19): 0x153520, 0x15D980, 0x1699A0, 0x1897D0, 0x189A50 (S189a50 gone), 0x193FB0/0x194050 and their table handlers (O193/O194
    gone), 0x161040 (S161040: all 24 fields are Actor members), 0x18CC50 (4th param), 0x16B500 (one of the 3 that changed code: by hand,
    members, now SAME), 0x15F340 (the second one: `char *pp` alias keeps the original address computations, else CW CSEs p+0x314),
    0x15F6D0 (4th and 7th params), 0x17E980 (Obj17e980 gone), 0x182330 (S182330 gone), 0x1800F0, 0x1899C0, and the task functions
    0x1419A0, 0x15C6F0, 0x1860F0 (work loaded as `Actor *`). Callers updated (private externs, casts where they hold another type).
  - actor.h from the evidence: branchCond[6]/branchCondAlt[6] arrays (actor_loadBranchEntry indexes them with the counts); pointer members
    short *branchScriptPtr, unsigned char *subScriptPtr, unsigned char *fxScriptPtr; unsigned branchEntryBits/contactResultBits.
    scripts/actorconv.py and actorretype.py now parse pointer members (4 bytes; they skipped them, which would shift later offsets).
  - Left (13), with the reason: the 8 unproven of 11-29 (unchanged: point-like 0x0..0x6, or 0x280/0x35C.. not used by seeds);
    0x13E7F0 and 0x18B5A0 (no own offsets, pass the pointer to int/char * callees); 0x1654D0 (only 0xDC); 0x185FC0 (0xDC, 0x3EC: no seed
    uses 0x3EC); 0x164740 (callers pass bullet/effect work views, code changes). actor_updatePartner shows Actor offsets 0x9C, 0xE0, 0xE4,
    0xE8 with no member yet (left raw).
- **Task views.** 30 units: `{ char pad[0x10]; X *p; }` views -> `Task *` and `((X *)t->work)` (fx command/effect functions: the parent
  passed to fx_createEffectTask is Task.arg, and O156d50-style views read 0x1C = Task.arg; scene/actor task functions; side member tasks via
  Side.memberPtr; director control slots, whose first word is director_createCtrlTask's task; hud_stockCtrlTask). Not converted, no task
  evidence: 0x30A7E0/0x30A910 (stage draw nodes), 0x17D830/0x180BA0/0x18DE80 (Side.w64[]/0x6C slots: only read as +16, no creation site),
  0x323780 (Ent24.obj), 0x3236D0 (the 20-byte slot entry is not a Task; its first word is), 0x15C7C0 (no caller in C). The fx work areas
  are created by fx_createEffectTask with size 0x60C (the Actor size): their private S* views are the next Actor candidates.
- **Members.** h0f4 -> queuedMoveId (likely: queued by actor_updatePartner, taken by actor_takeQueuedMoveF4, reset with the other anim
  requests), b264 -> jumpStartCount (guess: cleared entering states 0x20/0x20000020/0x40000020, ++ by actor_checkJumpStart). Not clear
  from their users, left: i050, i054 (only zeroed after each axis step), b283 (no user in C), b3df (one challenge-mode test), s4d4 (written
  only: 1200, halved, 0). 202 of 207 named.
- **Parked phase 4.** optsweep --parked: 236 rows, 71 improved by a single pragma, none to 0 words. parked_rescore.py: 4 rows above their
  recorded best -> config/parked_order.txt (`only`) by new best: 0x167380 99.5 (opt_dead_assignments off), 0x330D40 99.1
  (opt_returnloopdepthinstatementvalue on), 0x167C40 98.0 (headers), 0x18AB50 96.7 (opt_common_subs off); phase 4. Of these, peek takes
  0x167380 now (the permuter tried it today: 315 -> 55); 0x330D40 waits in the permuter queue, 0x167C40 and 0x18AB50 are register-only
  and wait for the parked permuter. Stale queue line FUN_00145e50 (matched 12-05) dropped from build/permuter_queue.tsv.

## 2026-12-06: overnight.sh permuter-only when every tier is empty

- Nightly 20261206-181130 ran its one phase-4 item (0x167380 -> permuter at 99.9%) and stopped at exit 0 at 18:15 with ~10 h of cap left.
  overnight.sh now checks, on exit 0 before the cap, whether every tier is empty (fn.py peek, peek --tier retry, peek --tier parked,
  naming.py peek, membername.py peek all `none`); if so it runs scripts/permute_only.sh for the rest of the cap (same path as the
  past-cap usage-limit fallback, shared as permute_rest()), no Claude calls, then stops with "runtime cap reached (permuter-only time used)".
  test-batch scenario `allempty` (todo/retry rows skipped, `only` order file with no rows, stub worker, PERMUTE_ONLY_MAX=20): ALL PASS 188.
  The first run failed its setup only (WTHEAD's 4 test todo rows were left), fixed in the scenario.

## 2026-12-06: make permute-start JOBS=n, several functions in parallel

- `make permute-start [HOURS] [JOBS=3]` passes JOBS to permute_only.sh (nightly.sh validates it: a positive integer, else exit 2).
- Question: one function at -j12, or 3 functions at -j4? build/permuter/summary.txt: of the 66 score-0 results with a known run time
  (-j3), 47 came within 5 min, 54 within 15, 57 within 60, 63 within 120. Per-function search pays off early, so several functions at once
  should find more zeros per hour (an inference from this data, not a head-to-head run). Chosen: JOBS >= 8 -> JOBS/4 workers at -j4
  (JOBS=12: 3 x -j4); below 8, one worker at -jJOBS. nightly-start keeps the low default (3, one worker) because it shares the CPU with builds.
- Several workers: picks under build/permuter/pick.lock, claim in build/permuter/inflight/NAME (PID; stale if dead, released after
  each item and on a failed setup); claimed queue lines and parked rows are skipped. test-batch: default one worker at -j3, PERM_JOBS=12
  three at -j4 all stopped at the deadline, JOBS=0 refused, parked_perm skips a live claim and ignores a stale one. ALL PASS 194.

## 2026-12-07: parked permuter turns (30 min first, 2 h second)

- summary.txt: 54 of 66 score-0 finds came within 15 min; the parked tier's 3 h per function spent most of each run after any find would have
  come. PERM_PARKED_H default 3 -> 0.5 (hours, first turn for every candidate); then PERM_PARKED_H2 (default 2) gives one second turn, seeded
  from the best output, to rows whose first turn lowered the score without reaching 0 (by best score ascending). Records from before turns
  (55 rows, 3 h runs) count as done. Both settings pass through nightly.sh into kofxi-batch / kofxi-permute when set.
- Logs to compare: build/permuter/runs.tsv (one row per finished run: start, end, secs, tier, turn, hour cap, jobs, base, best) and
  scripts/permstats.py (finds per hour by setting). Baseline from summary.txt (run time estimated from line gaps): parked tier at 3 h:
  61 runs, 116.7 h, 20 zeros = 0.17/h, median 2 min to a find; queue at 2 h: 148 runs, 214.8 h, 59 zeros = 0.27/h.
- test-batch: parked_perm picks the turn-2 row only after every first turn, only for base > best > 0, never again after turn 2 or for
  pre-turn records, none with PARKED_H2=0. ALL PASS 200 (TB_TIMEOUT=9000 SCEN_TIMEOUT=1500: the first run timed out in retrypark with the
  3 x -j4 permute unit loading the CPU, load ~19 on 16 cores; it also left that scenario's batch.sh running after the outer timeout,
  which held the test-batch lock: test-batch's timeout kills only its direct child).

## 2026-12-07: test-batch guards (session kill, PID locks, permuter pause)

- Session kill: the outer test-batch.sh runs the inner run under `setsid -w timeout` and, at any exit (pass, fail, timeout, INT/TERM), kills
  every process left in that session. A scenario's `timeout` makes its own process group, so the old group kill missed it: on 12-06 a
  batch.sh outlived a timed-out run and held the old flock (fd 8 was inherited by every child), so the next run refused.
- PID locks: build/test-batch.lock (the outer PID, created with noclobber) replaces the flock; batch.sh's build/batch.lock check now also
  needs the PID to be a scripts/batch.sh. A dead or reused PID (a power cut left test-batch.lock behind) -> `stale ...: removed` line,
  the run goes ahead (batch.sh writes the line to its summary too).
- Load: permuter workers of the checkout are SIGSTOPped for the run and SIGCONTed at exit (TB_PERMUTER=pause default | refuse | run),
  pause intervals in build/permuter/pauses.tsv, subtracted by permstats.py. First version matched any process whose command line mentioned
  scripts/permute_all.sh and stopped the shell running the smoke test (and so the test itself); now a worker is a bash/sh with the script
  as argv[1], never one of the run's ancestors (test: a shell that only mentions the script is left alone).
- TB_TIMEOUT default 4500 -> 7200: an unloaded full run takes ~80 min now (it timed out at 75 min in naming with load ~1.6).
- test-batch scenario `guards` (nested outer run of the worktree's copy with a TB_LOCKTEST hook): live lock refused, dead and reused PID
  stale, worker paused and resumed, pause logged, a leftover in its own group killed, TB_PERMUTER=refuse; batch.sh stale lock. ALL PASS 210.

## 2026-12-07: test-batch quick mode

- test-batch's scenarios are in 13 groups (`if tb_group NAME; then` ... `fi  # NAME`; shared helpers and the fakeworker stub outside them).
  Quick (default): scripts/tb_groups.py maps the files changed since the base (master: the last full pass in build/test-batch/last_full.txt;
  a branch: merge-base with master; --base=REF) to groups; test-batch.sh's own hunks map to the block holding them, shared code and unknown
  scripts/tools/patches/Makefile to all, non-tool files to none (exit 0 at once). --only=G1,G2 runs named groups. --full runs every group and
  records last_full.txt on a pass.
- TB_PERMUTER: pause is the default for full runs only; quick and --only runs leave the workers running (a note line).
- Timings: --only=guards ~1 min (worktree reuse + pre-build); full ~61 min with the workers paused.
- Checks (guards group): docs-only -> none and a quick run exits 0, a hunk in the naming block -> naming, overnight.sh -> overnight, shared
  test-batch.sh code -> all, an unmapped script -> all, --only=bogus refused. Full suite ALL PASS 217; last_full.txt = dab736a73.

## 2026-12-08: name-prefix runs reviewed, 9 files merged on review evidence

- Ranking of the 239 MERGE-REVIEW runs (one-off script, not in the repo; output was build/merge/review_rank.tsv): calls between units of
  the run, functions called only from inside it, data items only the run's units use, function-pointer tables, struct types, divcheck and
  pragma consistency, size class (config/size_small.txt), filesplit candidates crossing the run. No run has layout proof (filesplit would
  have found it), so this is circumstantial evidence only. Top 20 shown to the user.
- Decisions (config/merge_review.tsv, with reasons): yes 0x307A00, 0x19FDD0, 0x19F120, 0x1969B0, 0x3122F0, 0x321F70, 0x194950, 0x30C780;
  0x18DC20 + 0x18DD60 merged as one file 0x18DB40-0x18E400 (the same table-getter pattern across the com_/actor_ name change); no to
  the rest (filesplit conflict: 0x14ACB0, 0x185720; table-only: 0x146B50, 0x16F3D0, 0x32B9C0, 0x3565F0; mixed topic: 0x1884C0, 0x1A0910,
  0x1785D0; weak: 0x162F60).
- filemerge: 3 merged as they were (0x19F120, 0x321F70, 0x19FDD0). 6 failed to compile, the T-item pattern: each unit's loose declarations
  (int returns, missing or extra arguments, char[] vs struct views of one global, two different local structs both named R) clash once
  the definitions are in the same file. Fixed in a scratch worktree with casts and declaration changes, each to make verify MATCH, then
  fast-forwarded to master and verified again (MATCH). Two kinds of fix changed code and needed the caller's view: a parameter declared
  unsigned char drops the caller's `andi 0xff` (definition takes int and narrows inside: actor_getCharBattleTable,
  actor_dispatchAttackCheck), and an int view of a short return drops the sign extension (caller casts). Calling through a cast function
  pointer is not an option (CW emits jalr). A one-argument call to a two-parameter function: old-style definition (stage_findNodeInTree).
- filemerge bug found: header statements were deduplicated by text, including `#pragma pack(1)` / `#pragma pack()`, so the second unit's
  packed struct lost its pack (0x307A00: Unal308480's unaligned store became an aligned `sw`). filemerge now keeps every preprocessor line
  other than #include. Earlier merges: none had two pack pairs (the 6 merges up to 12-06 all verified MATCH, so none was affected).
- mergetier.py shows config/merge_review.tsv decisions in a Reviewed column; docs/FILE-SPLITS.md has a "Merged by review (confidence:
  review)" section apart from the evidence-backed files.
- Full test-batch after these tool changes (filemerge preprocessor lines, mergetier Reviewed column): ALL PASS 217 (~58 min, no permuter
  running); build/test-batch/last_full.txt = 1b7bfb6d1 2026-12-08.

## 2026-12-09: CPU AI script VM documented (docs/AI-VM.md)
- The "177-entry op table g_35dd60" is two tables. The AI VM uses three 20-entry handler tables (start 0x35DCC0, done 0x35DD10,
  condition 0x35DD60), indexed by opcode group: the 256 one-byte opcodes fall into 20 ranges (g_comOpGroupLast 0x3DCB70). The 157
  pointers after them (g_opTable 0x35DDB0) belong to the 16-bit object/animation script VM. The debug-flag zone ops are there
  (g_9ba208 bit 0x800 draws the zone), and they are listed in the doc. In the AI VM the only debug bit is 0x8000 (CPU control off).
- The doc covers script storage and selection (char resource +0x5C sub-lists, reaction id x zone -> class record -> script), the
  per-frame step loop and its return codes, and every group's operands. The script has no branch opcodes: control flow comes from
  aborting on a failed condition, the replay of the previous action op during waits, and lookahead prestarts (cancels).
- 12 renames (fn.py rename, make verify MATCH, 250/250 nonmatching compile). Among them, com_inputAttackButton -> com_startJumpOp:
  its direction codes 2/3/9 are up/up-forward/up-back and it ends when airborne. com_stepCounterAttack and
  com_pickCounterAttackType call it, so those names are suspect (left alone).

## 2026-12-09: script dumper (scripts/dumpscripts.py), AI-VM open questions answered
- scripts/dumpscripts.py reads the disc image in place (its own ISO 9660 reader, the BCC LZ format of file_decompressLzChunk) and
  writes build/scripts/ (gitignored): per character the CPU AI data and its 256 scripts, the fighter, bullet and effect object
  scripts, the PLA variants when they differ, common.txt (FIGHT/FIGHTA.BCC input scripts and CPU tables) and stats.txt. 50
  characters in about 23 s. The object-script word counts (each handler's constant return) decode every script with no stray
  word.
- Answers (docs/AI-VM.md):
  - jump types: pad command 0x30 = input script 13 (632146), which leaves a down in the history, so the four types are jump /
    hop / hyper hop / super jump;
  - 0x1000/0x2000 are key functions 6/5 (5th and 6th pad buttons by default, g_3663d0); E is used in 129 command records,
    mostly supers;
  - Side.b01 is the team leader (the group 15 op gates Leader DMs);
  - group-16 bits 4/1 come from the contact handlers (actor_markAttackContact, was FUN_001800f0);
  - the end modes 3/4 bit is the opponent's anim sub-script step;
  - group 18: operand 0 is used once in the game, operands 1-10 never.
- Renamed com_stepCounterAttack -> com_stepJumpResponse and com_pickCounterAttackType -> com_pickJumpResponseType: they pick jump
  operands 0/1/9/10. make verify MATCH, 250/250 nonmatching compile.

## 2026-12-09 Naming round 3 (Opus, richer context)
- `naming.py build`: 194 matched functions still unnamed (176 of them skipped by both earlier rounds) -> 21 bundles n103-n123 (scene 46,
  actor 78, gfx 11, fx 11, net 10, file 7, ...; several bundles of 1-3 functions, as build groups by subsystem).
- naming.py context now adds per function its two named neighbours on each side (with their desc text), the Actor members at the offsets
  its code uses when it or a caller/callee is actor-like (actor/com/bullet/fx/side/cmd), and a background section; docs/AI-VM.md is
  appended in full when a function calls or sits next to the com_/bullet_cmd* VMs (n107, n109, n113), otherwise referenced.
- batch.sh NAMING_MODEL default sonnet -> opus (passed to apply, so the commit trailer names the model). Same validation, make verify and
  commit/restore as before. Runs tonight via overnight.sh: todo, retry and parked tiers are empty, so the naming tier starts first.

## 2026-12-09 Arcade/Arrange and the button set (PCSX2 results)
- g_gameOpts.o0 (0x9CB270) and g_settings.opt0 (0x92F35B) -> `arcadeMode`: 1 Arcade (default after gameOpts_reset), 0 Arrange
  (confirmed by the user in PCSX2). Arcade loads PACK\FIGHTA.BCC and DATA\PLA(2), so the dumper's `*_a` files are the Arcade
  data and the base files Arrange. Renamed g_3d1820 -> g_fightPackPaths, g_3d1e88 -> g_arcadeModeLabelParts (settings screen
  label parts), FUN_001a28b0 -> pad_mapKeyConfigButtons (deferred row), g_3663d0 -> g_keyFuncButtons; desc comments of
  file_buildCharaUniPath / scene_GamePlayLoadCommonPack say which files each mode loads.
- Buttons: include/buttons.h (BTN_A..BTN_F, BTN_AB/AC/BD): E 0x1000 = blowback (5th Atomiswave button, R1), F 0x2000 =
  Provocation (L1). Used in com_inputComboCommand, com_startButtonOp and the two roll ops. AI-VM.md open questions on F and
  opt0 closed; type 10 (charRes f18) added as open.
- make verify MATCH; check-nonmatching 250/250 after fixing the 4 saved attempts that used opt0. The permuter work dirs keep
  their own copies of the structs, so running jobs are unaffected; a score-0 result for FUN_0030da70, FUN_00196860 or
  FUN_001684e0 written with `opt0` will fail permport and stay pending (port.txt): replace opt0 with arcadeMode by hand.
- dumpscripts.py --diff -> build/scripts/BALANCE-DIFF.md (Arrange -> Arcade per character: battle-table records with field
  labels, script step diffs with anim ids, command records, other types by size). Output of the plain dump is unchanged apart
  from the Arcade/Arrange labels and `combo F(taunt)`. Most characters differ in battle sub-table 0 (attack records) and in type
  10; Magaki, Shion, Elisabeth and Momoko also in many fighter scripts.

## 2026-12-09 permport applies the rename history
- calib/rename_log.tsv + scripts/renamelog.py: every rename (fn.py rename `sym`, membername.py `member`, hand `text` entries), backfilled
  from git (2721 entries: 2516 sym, 202 member, 3 text). permport.py applies the entries newer than the permuter dir's base.c to the
  result and base before porting, so a score-0 result written against old names still ports (e.g. the opt0 -> arcadeMode rename of
  today no longer needs a hand port). docs/TOOLS.md "Permuter results are ported by pre-flight".
- scripts/test-permport-rename.sh (throwaway worktree): ALL PASS, 9 checks (control without entries not ported and rolled back; port
  through the chain g_3d1820 -> g_fightPackPaths -> g_fightPackPathsTest, FUN_0032d170 -> scene_GamePlayLoadCommonPack,
  g_settings.opt0 -> arcadeMode; committed `via permuter`, make verify MATCH). Main checkout untouched by it.
- Full test-batch on 4df9431a2 (started before the later commits): 211 PASS, 2 kinds of FAIL. (1) "overnight all tiers empty": its
  setup did not empty the naming tier, and round 3 (n103-n123 todo) made `naming.py peek` non-empty -> setup now marks queued
  naming/member bundles done (test-batch.sh). (2) "main working tree changed": the main checkout was changed during the run (my
  commits, plus `build/` un-ignored and staged outside this session at 18:23). Re-run --full once the main tree is clean.

## 2026-12-09 .gitignore guard
- At 18:23 the `build/` line was removed from .gitignore and build/ (with build/scripts game data dumps) staged outside the batch;
  the pre-commit hook's build/* rule stopped the commit. Unstaged and .gitignore restored on the user's word.
- scripts/ignoreguard.sh (docs/TOOLS.md ".gitignore guard"): pre-flight refuses with exit 3 and the pre-commit hook aborts when the
  rules no longer ignore build/, orig/, *.pnach, asm/, assets/, the ELF/ISO, tools, ... or start ignoring sources. Checked by hand: OK on
  the current file, fails on build/ + *.pnach removed and on a catch-all `*`; OK in the test-batch worktree (symlinked orig/tools).
- Full test-batch on 61082a5b1 (naming round 3, rename history, all-empty fix, .gitignore guard): ALL PASS 220 (last_full 61082a5b1).
  Nightly started: make nightly-start N=150 HOURS=8 (naming round 3 on Opus first; permuter kept running).
- match: FUN_00167c40 (0x167C40), parked 98.0% -> 100%: in the `short e` blocks write the compare with the field first and no `(short)e` cast (`a[1] <= e` / `!(a[1] < e)`); the cast plus e-first order put e's sign-extend in v1 instead of a0.
- match: FUN_0018ab50 (0x18AB50), parked 95.9% -> 100% (no pragma needed): rewritten after its sibling side_getCommandShiftTarget (0x18A7A0): `Actor *`, `int idx = ((unsigned)(id & 0xC) >> 2) & 0xFF`, and pass the live a1 through as `side_getShiftMember(idx, a1)`; the 1-arg callee had freed a1, so every temp was one register low.
- 2026-12-10 make permute-status (scripts/permstatus.py, read-only, allowed while a batch runs): (a) parked-tier turns done/left (now: first
  121 done / 0 left, second 23 done / 10 left), (b) live claims with tier/turn, elapsed of the cap, base/best score, iterations, (c) finds today
  (or DAY=) with port state, score-0 outputs waiting for pre-flight, failed ports needing a hand port (5: 0x161680 0x171810 0x18feb0 0x311eb0
  0x32c490, all "ported source did not verify"), (d) permstats for the last 7 days (0.06 finds/h overall). parked_perm.py now caches diffkind by
  (nonmatching sha1, size, diffkind.py sha1) in build/permuter/diffkind_cache.tsv and skips the unit lookup for rows done in the tier:
  --list 28 s -> 3 s, same output. kofxi-permute was stopped at 18:11:55 by a stop request, not by me; its 3 turn-2 items were cut short (not recorded, rerun next time).
- 2026-12-10 The 5 failed permuter ports, by cause (none was the base.c-dated rename history alone):
  - 0x32C490: a seeded second turn's base.c already held the permuter's `inline_fn`, so permport did not carry it (undefined inline_fn),
    and the seed came from a 2026-11 run, older than the FUN_0018a040 -> side_getPointActorByIndex rename (base.c's mtime said 12-09).
    Ported: match via permuter (56e24a203).
  - 0x161680: same seed age problem (FUN_0031f480 -> stage_getCombinedSideFlags). Ported (867a27bf9).
  - 0x18FEB0: needs the calib row 0x364D24 D_364D24 (removed when parked; its nonmatching note said so). Row added (f80ec48a0), ported
    (0b06768f2, with config/symbol_addrs.txt, which permport did not stage).
  - 0x171810: splat label D_9B48C0 from before g_padSlots was named (a first naming has no log entry); fn.py check refused it as an alias
    inside a struct. Ported via the new address-based renaming (2eb5baf52).
  - 0x311EB0: PERMUTER FALSE POSITIVE, not ported. The output's `int **new_var = &p` puts p on the stack: every instruction matches but the
    frame is 0x20 vs 0x10, which the permuter's score ignores. Hand variants without the address-of (temp q, casts, the permuter form
    without the stack slot) stay at 2 differing words, as the 94.6% attempt. Row stays deferred.
  Fixes: permute_setup brings seeds up to date and writes `since`; parked_perm passes the seed's age; permport uses `since`, retries
  with the whole history, judges helpers against the unit itself, stages symbol_addrs.txt, writes port.log and labels false positives;
  renamelog skips sym entries whose old name is a current symbol and maps address-based names by address. test-permport-rename.sh
  extended, ALL PASS (13).
- 0x141340 duplicate: a claim race plus a stale seed. Worker Y picked the turn-2 row with its 12-08 seed (FUN_00141340, renamed since
  to com_checkInputOpDone): the permuter exited at once ("Function com_checkInputOpDone not found in base.c", reproduced in
  build/scratch), Y wrote a `turn 2` record and removed its claim; worker Z's pick, under pick.lock for ~20 s, had read
  parked_tried.tsv before the record and checked the claim after its removal, so it ran the row again, unseeded (Y's setup had deleted
  the old outputs). Fixed: records and the claim's removal under pick.lock (also on setup failure), seeds renamed (above), a run with
  no base score logged as `permuter did not start`.
- Full test-batch on 4b9e00cc6: ALL PASS 220. make nightly-start N=150 HOURS=10 at 21:02: every tier empty (todo, retry, parked phase 4,
  naming, members), so overnight.sh runs the permuter only (1 worker, 3 jobs) until 07:02; first item FUN_0014d700 turn 2, seeded, started.
- 2026-12-10 Prior-art study -> docs/PRIOR-ART.md (clones in ~/re/prior-art, read-only, nothing built): 3s-decomp (mwcps2 3.0b38 -O0,p
  debug build with DWARF, CRI with EE GCC, mwldps2 relink), 3SX/3SXW (SDL3 native port: core renderer/input interfaces, SDK API on the
  host, software SPU2 + ADX, AFS reader, statcheck against FBNeo RAM dumps), sotn-decomp (PSP mwcc flags, per-function
  `#pragma optimization_level`, dups/mipsmatch, psyz PC build, FIX_UB rule). All four AGPL-3.0; this repo has no LICENSE (user's
  decision), so reference only. Tested on b198: `#pragma optimization_level`, -char unsigned, -opt nointrinsics, -str readonly
  accepted; added to MATCHING-TIPS.md as untried levers; the stale "Open: varargs" section replaced by the solved recipe (confirmed by
  Metrowerks' mw_stdarg.h). Port sketch: same-address 32-bit runtime, GIF packet interpreter, CRI ADX API, PCSX2 (PINE) statcheck;
  library boundary from matched C: ~300 callees (91 SDK, 12 libc, 33 CRI, 78 network).
- 2026-12-10 optsweep --parked: new variants `#pragma optimization_level 0..4` around the function (before it, `reset` after) and
  `-char unsigned`; 227 rows x 41 variants. -char unsigned improved no row. optimization_level was the best variant for 0x1A2570
  (length mismatch -> 66 words), 0x34FCE0 (-> 6 words at level 4), 0x32EA10, and improved 0x1A3130, 0x206DF0, 0x33BA50, 0x34AA00;
  no outright match. `optimization_level 4` around a function is not -O4,p (0x167380: 1 word -> 11). parked_rescore --order: 3 rows
  above their recorded best, all by optimization_level: 0x34FCE0 96.8 -> 98.9 (level 4), 0x34AA00 92.0 -> 95.4 (3), 0x1A2570
  92.0 -> 95.1 (3). Parked phase 5 started with those 3 only (config/parked_order.txt); rescore notes now say how to apply each
  variant kind.
- 2026-12-10 Float audit -> docs/FLOAT-AUDIT.md (scripts/fpu_census.py, scripts/fpu_roundcheck.py): 314 of 3027 game functions use
  the FPU; positions/velocities are 16.16 fixed point, but damage, random rolls (AI, damage variance, bullet/obj scripts), homing and
  hitbox scaling are float. Two regimes: EE single (round toward zero, no Inf/NaN) and libgcc soft double (IEEE RN, 25 functions incl.
  rand_unitFloat). Modelled: host round-to-nearest changes 0.47% of damage results by 1 point; (int)(20*rand) differs on 6 of 1e6 RNG
  values, x30 (AI wait frames) on 2; jump constants 0.67/1.5/1.6 safe. math_vectorAngleDeg divides unguarded (dx = 0 homing edge
  case). Port: SSE + MXCSR round-toward-zero for game floats, round-to-nearest kept for the soft-double sites, PS2 libm not host libm.
- 2026-12-10 Port step 1: function-level statcheck prototype, scripts/fnstat/ (docs/PORT-STATCHECK.md). actor_stepMoveVector (+
  math_mulFixed16, math_fabsf) builds natively with gcc -m32 against the project headers (two gcc blockers: __int128 -> 16-byte struct
  prelude, mode(TI) typedef rewritten in copies; Actor stays 0x60C). Freestanding runtime (no i686 glibc installed) maps EE RAM at its
  addresses; a 52-word EE hook at 0xFE100 parks the EE at entry and after the call for PINE reads. selftest (fake PINE server) PASS:
  planted 1-byte difference found and labelled Actor.velY; native output checked by hand. Not yet run against PCSX2: needs PINE on
  (PCSX2.ini EnablePINE = false now) and the PINE side run inside the flatpak sandbox (socket not visible to the host; runtime has
  python3). Quick test-batch (guards group, tb_groups mapping only) pending: the nightly was running.
- 2026-12-10 fnstat first real run (capture 20261210-225334): flatpak enter + PINE hook + native run worked, but the Actor
  (a0=0x9330B4) was at rest, and every PCSX2 write was background (counters, a 32 KB block at 0x924680, likely IOP DMA), landing
  between the reads where the two-read noise mask cannot see it. Fixed: compare now covers only the function's data (pointer
  arguments' objects by gcc sizeof, referenced data symbols, native writes) and prints RESULT MATCH / DIFFERENT / NOTHING TESTED
  (exit 0/1/4; that capture is NOTHING TESTED); capture got --survey N, --moving (Actor velX/velY/stepX/stepY non-zero) and
  --when EXPR (evaluated on the parked call; rejected calls run on). Selftest extended to 6 checks, PASS.
- 2026-12-10 fnstat batch: scripts/fnstat/batch.py + targets.tsv (26 functions: movement, collision, damage incl. float and
  soft-double paths, gauge/timer, AI conditions/rolls, RNG; filters where needed), all build. New: mx rounding mode (toward zero,
  nearest inside the 25 soft-double functions); offline on rand_unitFloat over 200 RNG states rz matches the PS2 model in 109, rn and
  mx in 200. Port layer rt/ps2lib.c starts with newlib rand() (0x128EF8). build --nonmatching for parked callees (FUN_00183340,
  FUN_001a3240, FUN_00196410; reported). gcc -std=gnu99 (C23 `f()`), wrapper inside the unit copy, atomic 64-bit entry write. Found:
  the flatpak's seccomp kills the i386 harness (SIGSYS), so compare runs on the host: either the whole batch on the host through
  /proc/<pid>/root (untested, PCSX2 not running) or run --no-compare in the sandbox + report on the host. Selftest 8 checks PASS.
- 2026-12-10 match FUN_0034fce0 (parked, 96.8%): `#pragma optimization_level 4`/`reset` inside the push/pop (99.1%), loop indexed `((E0 *)h)[i]` with no pointer induction variable (fixes init/increment order, 100% objdiff), and `> 99` instead of `>= 100` (slti at, not v1: image MATCH).
- 2026-12-11 Prior art round 2 -> docs/PRIOR-ART-2.md. sozud/mwcc-decomp's native mwccps2 b198 built locally from our exe (digest
  matches; lld absent, three local edits in the clone's native_glue.py for GNU ld) into tools/compilers/<b198>/mwccps2.native;
  gap.sh got an optional `MWCC=native` (+ `MWCC_UB_FILL`), the exe stays the reference. scripts/nativecheck.py over 2840 objects (all
  units + saved attempts): 2774 identical, 62 differ (register allocation), 4 native crashes (IRO_UnpromoteTypesLinear missing): not
  proven, so not used for sweeps/permuter. Cause of the 62: b198 leaves an operand's rclass/flags as stack residue and copy
  propagation tests flags & 8; scripts/ubprobe.py records the exe's residue under ptrace and replaying it into the native reproduces
  58 of 62 exactly, and FUN_00159030 at pads 930/2000 (residue words 0x6c23.. vs 0x6c26..). This is our env/argv/size sensitivity.
  Groups F/D/E mechanics from the source (colouring order, scheduler tie-breaks, delay-slot filler) added to MATCHING-TIPS.md and
  PARKED-GROUPS.md; 8 new ideas from Raikaru/MWCCPS2-Matching-Techniques (no licence: summarised only); Kazarov's mwccps2-debugger
  (GDB pass dumps, b210/2.4 only) and port.h macros noted. scripts/declsweep.py: declaration order x best pragma on parked rows.
- 2026-12-11 Prior art round 3 -> docs/PRIOR-ART-3.md. Mad Gear Edition v1.7 PPF decoded against our ISO (ELF at LBA 1228545): network
  libs 0x20ED00-0x2FC490 cut, zero cave 0x3A2D72-0x3B34BC, HIT BOX over dead stdio at 0x1141C0, 114 hooks in 77 of our functions (60
  matched). Names: actor_getSide returns the opponent side (wrong name); practice_overrideActivationLevel is the COUNTER: ON hit-type
  override; s_404658 is a mode table; g_9ba210 is a debug flag word (cleared, never set). Missed game code: 0x2FD030-0x2FDE60 (17 fns,
  save build/read/checksums, labelled library by classify.py). Hidden menu entries: practice SELECT BUTTON code lists carry COMMAND /
  COMMAND CLEAR / COMMAND EDIT past their counts with no handler case (cut feature); HOW TO PLAY gated by SETF_6. kofxi-international:
  file table, .MES, LZ fonts + cut tables, SPR00.GRC labels, 3-language cutscene blocks. Persona 4 (b210): 14 techniques compared,
  wrong-window detector finds 0 here. All untested on b198 so far; renames and the queue pocket wait for a batch-free window.
- 2026-12-11 match FUN_001354a0 (parked group F, 99.9%): j/c swapped in the b2d loop fixed by reusing `c` for the earlier playStyle test (was its own `t`): the loop's range of `c` is no longer the variable's first, so it gets a later vreg and the lower register (declaration order had no effect); `c >= 41` instead of `c > 40` gives `slti v0` not `at`; inner switch is case 1..7 -> 0x21..0x27 with 0 in default (jtbl entry 0), --rodata 0x3dc620-0x3dc640.
- 2026-12-11 match FUN_001721e0 (parked group F, 99.3% -> 100%): both remaining swaps fixed by the b198 colouring rule (later first assignment = lower register): `mask = g_9bdb00 | g_9bdb10` moved before the -1 init loop (temps a0/v1 fixed, 99.6 -> 99.8), and the first 2-loop written with an explicit pointer `for (i = 0, s = g_padSlots; ...; i++, s++)` so the pointer is assigned after the counter (a1/a2 fixed).
- 2026-12-11 match FUN_00304b30 (parked group D, 98.9% -> 100%): not a branch-layout issue after all; the 480.0f branch skips a2 because a 3rd parameter is live there: it is forwarded only to FUN_0019f3f0(buf, n, c), not to gfx_queuePolygon (forwarding to both shifted the else branch).
- 2026-12-11 match FUN_00142040 (parked group F, 98.8% -> 100%): not a colouring-rule problem; the function returns the u16 outcode (caller 0x144C70 stores it to outcodeBits), so `code` is coalesced with v0 (with a void return it went to a0). A register-only diff where the target keeps a value in v0 to the end: check whether the function returns it.
- 2026-12-11 match FUN_00148170 (parked group F, 98.8% -> 100%): not a colouring-order fix; cases 1/2 took the shape of the matched twin bullet_cmdJumpIfActorSideMemberValue (0x1482E0, same body plus one side_getPointActor call): `ix = inline(&g_sides[0].b29, i*0x248); tb = inline(&g_sides[0].member[0].s08, i*0x248); s1 = *(short *)((ix[0] << 5) + tb)`, which reorders the address arithmetic so i*0x248 reuses a1; case 0 keeps the r=0 loop. Proposed name bullet_cmdJumpIfSideMemberValue (likely; rename refused while the batch lock was held). Before permuting a register-only row, look for a matched twin.
- 2026-12-12 match FUN_0019c130 (parked group D, 98.8% -> 100%): not a delay-slot/branch-layout issue; an explicit guard `i = 0; if (b->n != 0) { k = d + e; do { ... i++; } while (i < b->n); }` puts addu s8 after the guard and, with k computed inside the guarded block, gives d=s0/e=s1 (the for-init `k = d + e` computed it before the guard and swapped the param registers).
- 2026-12-12 match FUN_00143620 (parked group F, 98.1% -> 100%): not a colouring-order problem; the first test of each nested pair compiled into a real temp (slt v0) instead of the branch-only `slt at`, and that extra node took v0 and pushed q/x/e up one register each. Writing the first test reversed (`if (e > *q) goto zero; if (x < *q) goto zero; return 1;`, so CW swaps the operands itself) gives `slt at` and the exact registers. Sibling 0x143500 likely the same.
- 2026-12-12 match FUN_0018a8c0 (parked group F, 98.0% -> 100%): not a colouring-order problem; the function has a second parameter passed straight through to side_getShiftMember(idx, a1) (callers 0x13E850 pass 0/1, siblings 0x18A7A0/0x18A9F0 do the same), so a1 is live to the call and every temp moves up one register (a1/a2/a3 -> a2/a3/t0). When a register-only diff skips an argument register, check the callee prototype and callers for an unused-looking pass-through parameter.
- 2026-12-12 match FUN_00153370 (parked group F, 97.7% -> 100%): not a colouring-order problem in the source sense; `n = *p++` (post-increment creates the new p after the load, so n/idx/tbl get a1/v1/a0, n interfering with p) plus `if (n >= idx) { loop; return v; } return 0;` (gives bnezl with move v0,zero in the slot). Separate `tbl = p + 1` was scheduled before the load whatever its source position (n landed in v0).
- 2026-12-12 match com_isScriptOpInGroup 0x13E750 (parked group D, 97.6% -> 100%, first try): the layout was already exact, so no delay-slot rule was involved. The diff was the compares: `tbl[i] >= a` built a value temp (slt v0) and shifted the registers; writing `a <= tbl[i]` / `a > g_3dcb6c[i]` gives the branch-only `slt at`. tbl[i-1] is the separate symbol g_3dcb6c (0x3DCB6C).
- 2026-12-12 match FUN_0033aaa0 0x33AAA0 (parked group D, 97.0% -> 100%): delay-slot rule 2 plus filler order. In the target, the first branch to reach the shared tail `move v0,a1` is o0==2's: it copies the move and skips to the jr (beql). Every later branch to that block (o1==11, o3, b07) gets a nop. Our `case 2: return v;` had its own return block, so o1==11 became the first and got the beql. `case 2: goto end;` (end: return v) sends o0 to the shared tail. When only one of several branches to a shared block is filled, find which branch reaches it first in the target.
- 2026-12-12 match FUN_00141ca0 0x141CA0 (parked group F, 96.8% -> 100%): not fixable by assignment order. Copy propagation folded the locals away, so every source order gave the same graph (n in a0, q in a1, q[idx] coalesced with v0). `#pragma opt_propagation off` together with `opt_common_subs off`, with locals `n = *p; q = p + 1; off = q[idx]; return (char *)(q + n) + off;`, keeps the creation order (rule 3: n created first gets the higher a1, q gets a0, base coalesces with v0). When temporaries make no difference under opt_common_subs off, try opt_propagation off.
- 2026-12-12 match FUN_0017df70 0x17DF70 (parked group D, 96.8% -> 100%, 5 tries): the delay-slot rule did not decide it, since the branch layout was already exact; the diff was register allocation and setup order. 'sd = &g_sides[id];' before 'sw = (unsigned char)id;', and 'i = 0;' as a statement before s2 = &g_sides[id] in loop 3, gave 99.6%. A fresh loop-2 counter 'j', declared after 't' ('int *t; int j;'), gave i/q/t the target's s2/s1/s3 (99.8% with j declared before t).
- 2026-12-12 Round 3 applied. Phase 6 scorecard (41 of 118 rows before the usage limit): 13 matched (32%), 20 to the permuter, 5 deferred;
  in the same 96.6-99.9% band phase 2 matched 38%, phase 1 58% (phase 6 rows had survived five phases). A usage-limit interruption
  had rewritten parked 0x14B8A0 as `failed: interrupted run` (uncommitted); restored. Renames from Mad Gear RE (names only, evidence in
  config/name_sources.tsv): 4 fixes (actor_getOpponentSide, practice_forceCounterHitType, actor_resolveGuardContact, g_mainMenuModes),
  18 new incl. save_buildFile/readFile/compute+verifyChecksums, g_debugFlags. 0x2FD030-0x2FDE60 pinned as game (label_overrides),
  16 new todo rows. docs/CUT-CONTENT.md. Persona 4 rules probed on b198: slt spelling grid, add.s order, addu array-index flip,
  pointer float-copy rotation, redundant guard and two argument clauses hold; strict argument order, narrow-param, global lq/sq
  suppression, operand-cost and shared-tail did not. scripts/cmpsweep.py on 210 parked rows: 0 matches, 11 saved gains.
- match: FUN_002fd030 (0x2FD030) saves g_9eb7c0 to g_1cb0c50 and g_9eb7c0+0x295B8 to g_1cb0c48 (char* globals); first try 100%.
- 0x2FD2C0 save_computeChecksums: 4 byte-sum checksums of 42349 bytes; plain nested loop with i,j,sum declared at function top matches (compiler unrolls 8x); locals in inner scope gave 96.6%
- 0x2FD3A0 save_verifyChecksums: mirror of save_computeChecksums, compares *p++ with the byte sum and returns 0/1; same loop shape matched first try (100%).
- 0x2FD280 FUN_002fd280: wrapper over save_bytesDiffer(g_9e7ec0, g_9cb250, 18) returning 0/1; must be written `r = call; if (r != 0) r = 1;` (a plain `if(call) return 1; return 0` gave 71.4% with sltu).
- 0x2FDAE0 FUN_002fdae0: sets bit 0 of g_1cb0c40, decrements g_1dfbe90 and calls FUN_002099d0(g_1dfbe80) at 0; the reload needs a local `*(volatile unsigned short *)&g_1dfbe90` cast (71.1% -> 100%); a global volatile in symbols.h breaks other units that redeclare it.
- 2026-12-12 tools: a cut-off item (usage limit, timeout, signal) in any tier keeps its row exactly (queue line, %, attempt file); it was rewritten `failed: interrupted run` and requeued as a retry: row (todo/retry), or restored only at the next pre-flight (parked), which never came on a permuter-only night. fn.py inflight save/restore/clear/tier, run_item saves before the agent and restores right after recover; a better % recorded before the cut is kept. test-batch new parkededit/todocut/todosig scenarios, parkedcut/parkedrm check a byte-for-byte row snapshot. A first --full run skipped the new checks silently (helpers defined after the scenarios that call them: "command not found" inside an if); fixed, and an empty snapshot now fails. --full on the branch: ALL PASS (244). Merged as 4fc8ae1f5.
- 2026-12-12 naming: the 'Activation' family is the hit/guard reaction code (ba308bd0d, docs/HIT-GUARD-REACTIONS.md): +0x4F0 = KO/dizzy/guard-crush request bits, +0xC/+0xE stun/guard gauges, practice GUARD option o4. +0x530 bit 0x800 as air guard: not checked yet (PCSX2 plan in the doc).
- Phase 6 band baseline for the 90-95% scorecard: phase 2 matched 10/70 = 14% of rows that started at 90-95% (by the `before` %; 16% was quoted). Phase 6 has 28 rows there, not reached yet.
- 0x2FDB40 FUN_002fdb40: mode-15 message confirm handler (sets bit 0 of g_1cb0c40, on confirm plays 0x126 and calls g_1dfbe80); `unsigned short buttons = pad_readButtons(3,0,0);` before the OR, first try 100%. Candidate name menu_waitMessageConfirm (rename refused: batch running).
- 0x2FDCA0 FUN_002fdca0: sibling of 0x2FDB40 (installed by 0x2FE0D0; sets bit 0 of g_1cb0c40, on `(unsigned short)(g_9bea22 | g_9bea2e) & 0x2000` plays 0x126 and calls g_1dfbe80), reads the two pad words directly; first try 100%. Name kept.
- 0x2FDD00 FUN_002fdd00: same shape as 0x2FDCA0 with mask 0x6000; first try 100%. Name kept.
- 0x2FD0B0 FUN_002fd0b0: gathers six option blocks into a buffer at 0x115F080 (g_115f080) with FUN_00127120; `#pragma opt_propagation off` with `unsigned char *p = g_115f080;` kept the base in s0 (55% -> 100%; a struct, a constant address and a static inline all folded it). Name kept.
- 0x2FD160 FUN_002fd160: returns 1 if any of the six option blocks differs from the buffer at g_115f080 (compare counterpart of 0x2FD0B0, same `opt_propagation off` base pointer); first try 100%. Name kept.
- 0x2FDBA0 FUN_002fdba0: two-choice confirm handler (0xA0 buttons toggle g_1dfbe90, 0x2000 confirms and calls g_1dfbe80 or g_1dfbe84); untimed sibling of 0x2FDE60, same source shape, first try 100%. Name kept.
- 0x2FDD60 FUN_002fdd60: same two-choice confirm handler as 0x2FDBA0, but reads g_9bea22 | g_9bea2e instead of pad_readButtons; first try 100%. Name kept.
- 0x2FD4A0 save_buildFile: builds the 0x295B8-byte save image at g_1cb0c50 (memset, option/record block copies, checksums, bounds-check crash stub). The end check is signed and must be `(int)g_1cb0c50 + 0x295B8`: pointer compare gave sltu (98.2%), `(int)(g_1cb0c50 + 0x295B8)` built the constant in `at` (98.5% -> 100%). Name kept.
- 0x2FD760 save_readFile: loads the save image back (checksums, version != 0, block copies, same crash stub); the row also holds four tail-call callbacks (0x2FDA10-0x2FDA70) and the countdown 0x2FDA90, all in one unit. 0x2FDA90 needed volatile access to g_1dfbe90 and `x = x - 1; if (x != 0)` (74.4% -> 100%). Name kept.
- 0x14D700 FUN_0014d700: clamps -15*f to [-15,15] and passes it to FUN_001b9d68 for slot idx when it changes. Register-only parked row (ours v1/fv0/a1 vs target v0/fv1/in-place a0): declaring the return type `float` (nothing returned; the caller ignores it) fixed every register (96.1% -> 100%). The return type changed which registers colouring could use, not the creation order. Name kept.
- 0x153260 FUN_00153260: scans stage param section 1 for an x-range [e0,e1] containing p[0], plus a height test against g_stage.h - buf[a] - c. Parked register-only row (95.7%), not a colouring-order problem: the target computes the first two tests in `$at`, so they are `<=` spellings; `x0 <= p[0] && p[0] <= x1` instead of `p[0] >= x0 && x1 >= p[0]` fixed every register (95.7% -> 100%, first try). Name kept.
- 0x31F9F0 FUN_0031f9f0: lowest Y (lh +2) of the active 4x3 side members, turned into a camera Y step clamped to [-16,16]. Parked group D row: both clamps were single-exit `if (d > 16) d = 16; else if (d < -16) d = -16;` inside the outer if/else, with one `return d` after it. That gives the -16 block one predecessor, so the slti is moved into the bnezl slot (D rule 2, moved not copied) and li -16 fills the b slot (95.6% -> 100%; an early `return 16`, a ternary and explicit returns all gave 91.9-95.6%). Name kept.
- 0x18C090 FUN_0018c090: switch on c selecting actor_getAttackParam(a,b,6/7) or 0 for c==2/3, result as short. Parked group D row: `case 2: case 3: r = 0; break;` (shared case labels) gives the move v0,zero block two predecessors, so beql case 2 copies it (D rule 2, copied, retargeted to the end) and the case 3 `b end` keeps a nop (95.3% -> 100%, first try; case 2 return 0 + case 3 r=0 gave 95.3%). Name kept.
- 0x152E00 FUN_00152e00: copies stage param section 7 (count byte to g_92f120, 12-byte records to 24-byte g_92f130 entries, 0.01f scales). Parked group F row: the loop was `for (i = 0; i < g_92f120; i++)` with `dst = &((Dst *)g_92f130)[i]` indexed from the global array, not a walking dst pointer with a `cnt = n & 0xff` limit. The global base lets CW prove g_92f120 is not aliased by the stores, so the limit is copy-propagated from the store late (andi v1 after the dst/0.01f setup; F rule: last-created value gets the lowest register), 94.1% -> 100%. Name kept.
- 0x194560 FUN_00194560: catch-box sweep over g_9bd1a0 actor pairs into a 2x3 Rec table, then resolves mutual catches and links the g_sides member tasks. Parked group E row (the remaining difference was LICM and register colouring, not the scheduler): passing the box addresses as array members (`b->box33c`, `a->box350`) instead of `(char *)a + 0x350` stops CW hoisting a+0x350 out of the inner loop, so the extra saved reg goes (87.7% -> 93.3%). Dropping `opt_returnloopdepthinstatementvalue` (keeping `no_branch_likely on`) gives 99.5%. Declaring `Act *b` before `Act *a` in the outer loop swaps s3/s4 (100%). Name kept.
- 0x3551E0 FUN_003551e0: challenge lesson step (state 0 sets flags|0x200000, w24=0, b0a=3, step++; state 1 counts b0a down when g_9e9720 wins). Parked group E row: the flags read-modify-write goes first in the source (`flags |= 0x200000; w24 = 0;`), not `u = flags; w24 = 0; flags = u | X`. Then the sw w24 fills the lw->or latency slot and the flags sw keeps its source-order place ahead of sb b0a (E rule: a tie keeps statement order), 91.9% -> 100%. The pragma opt_propagation off variants gave 81.4%. Name kept.
- 0x33BA50 FUN_0033ba50: practice input-palette open (reads list entry v[g_1dde8c8] of g_9e8b10 + g_9e9730 * 0x4B4, finds its bit in g_3d33f0 into g_1dde8a8, pause_setPage/scene_change). Parked group E row: `int v` instead of `unsigned short` drops the andi on the FUN_0033c3d0 arg (no volatile casts); with `#pragma opt_common_subs off`, writing `i = 0; g_1dde8a8 = i;` after the v load (the store fed by the local, not a literal 0) moves the sh after the lw/mult. The store now waits on the i=0 move, so it is no longer ready ahead of the load (E rule: readiness comes before statement order), 90.0% -> 100%. Name kept.
- 0x167E00 FUN_00167e00: two actor_getAnimAttrType(a) & 0xf0 classes (t1, t2) through nested switches return a 0/1/2/4 relation code (case 0x40 also tests e & 0x10 / e & 0x800000). Parked group D row: merging the 0x40 inner switch's 0x50 and 0x60 into `case 0x50: case 0x60: r = 1; break;` gives the shared 's0=1; b end' block two predecessors (D rule 2: the 0x60 beql copies it and is retargeted; the 0x50 beq keeps its nop), 88.7% -> 92.8%. `unsigned char r` and return type (not long/long long) gives daddiu for the constants and the beql slot in case 0x60, 100%. Name kept.
- 0x143C60 FUN_00143c60: script command, sets obj flags|1 and cmd ptr 0x478, draws a debug rectangle from obj x to x+-d (d = p[1]*scale) between g_stage.outTop/outBottom; sibling of bullet_cmdSetOpponentOffsetBranchX 0x143DE0. Parked group E row: written in the sibling's shape (float v[10] inside the if, even indices first then odd, each re-reading *(short *)obj, sibling's FUN_003046e0 prototype) instead of float temps; the scheduler then gives the target store order and t0-t2, 83.5% -> 86.9%; `if (flags & 2) +d else -d` (not negated) fixes the beqzl, 100%. Name kept (rename refused while the batch runs; proposal bullet_cmdSetOffsetBranchX, guess).
- 2026-12-13 fnstat: the host-mode batch (batch-20261213-005650) hung on actor_stepMoveVector --moving for a whole Arcade game at ~22 FPS. The host route through /proc/<pid>/root connected and installed. Causes, from the code and reproduced in the selftest: the deadline was only checked while waiting for a call, and a per-frame function always has one, so a search with every call rejected never timed out; every rejected --moving call parked the EE for ~20 PINE round trips (the slowdown); re-arming after the frame's other calls had run kept sampling the same first call per frame (probably why none moved). Also, every batch Ctrl-C ended in a ValueError (log flushed after close). Fixes: deadline over the whole search, hits and calls in the NO CALL line, --moving and --nonzero tested in the EE hook (no park for rejected calls), random re-arm after a Python --when rejection, Ctrl-C deferred to between PINE requests, 15 s PINE socket timeout. Selftest fake EE now interprets the real hook words: 12 checks PASS (4 new; the timeout check hung before the fix). All 26 targets rebuilt. Not yet re-run against PCSX2.
- 2026-12-13 fnstat, correction: the host batch hang was a second PINE connection. PCSX2 serves one client at a time (checked live: B unanswered while A is open, answered at once after A closes). batch.py kept its own connection open while cmd_install/cmd_capture each opened another; with no socket timeout (before 1abce72ca) install's title request blocked forever, and since 1abce72ca it failed after 15 s. The hook was never installed (checked on the running game after the failed runs: all 26 entries original, mailbox and hook area zero), so the 22 FPS was not ours (cause unknown), and the earlier "hook firing, calls rejected" reading was wrong for that run (those bugs were real and stay fixed). Fix: one connection per process (fnstat.session; batch passes its own to install/capture/uninstall), Pine.close(); the selftest's fake PINE server is single-client like PCSX2, with a check for it. Selftest 13/13 PASS.
- 2026-12-13 fnstat batch 20261213-134712 (MATCH 44, DIFFERENT 7, NOTHING 5, other 8) -> after fixes, 11 kept captures re-compared: MATCH 55, DIFFERENT 0. (1) rand_unitFloat DIFFERENT x5 (PCSX2 = rz): the game's soft double (fp-bit shape, pack_f 0x122380 / pack_d 0x122598) truncates and flushes denormals; checked against all 5 captures with an exact model (RZ = PCSX2, RN 1 ulp high). The path is integer code apart from an exact cvt.s.w, so PCSX2 equals the PS2 here. Port rule now RZ+FTZ/DAZ everywhere; fnstat verdict mode rz (mx kept as "old rule"); FLOAT-AUDIT.md section 4, random-roll table recomputed (K=5: 4, K=20: 16, K=30: 8, K=255: 6 vs a naive RN host). (2) The getOpponentDistanceX / getHealthDamageScale DIFFERENTs were MIPS register pass-through in matched C (void-declared functions using the caller's a0, a void callee's v0 used), not FPU effects. Build now runs a pass-through census over the original code; 5 functions in 12 of 26 targets; scripts/fnstat/passthrough.tsv patches the harness copies; both MATCH. (3) HARNESS FAILED = calls through function-pointer tables in data: build compiles in pointer-table targets, harness redirects PS2 function addresses to native code, runs return-only PS2 functions, reports other crashes with the function; both MATCH. (4) NO CALL: actor_vecLoadOffset only via motion data (replaced by actor_vecLoadVel); actor_isPastOpponentOffsetX dead in the shipped data (its arming script command is used 0 times; dropped); com_checkHealthCond needs a CPU K'/Magaki/Shingo/Clark/Malin/Vanessa/Ryo/Geese/Silber. (5) applyHealthDelta and applyPush got hook prefilters plus --when. Selftest PASS.
- 2026-12-13 pass-through fixed at the source: the 5 functions of scripts/fnstat/passthrough.tsv got real parameters/returns in src/ (byte-identical, fn.py check + make verify), and so did 4 callers relying on the same register (actor_updateAnimFreeze, side_getOpponentTeamId, side_getH12ByActor, side_setH12ByActor; funcs.h prototypes updated) and the 13 actor_clashCheck* thunks (j to FUN_00196750/FUN_00196860 passing a0/a1). None needed a PORT_FIX mark; passthrough.tsv is empty, the fnstat census over the 25 targets finds 0. New scripts/passthrough_census.py scans src/ and nonmatching/ (reads / void-used / short-call): src 41/52/65, nonmatching 4/17/11 candidates (docs/PORT-STATCHECK.md).
- 2026-12-13 prototype honesty pass (passthrough_census.py): nonmatching/ first: wrong prototypes fixed in 9 attempts and 4 callees; 4 rows matched once the missing argument was passed (0x20DB00, 0x20DEE0 FUN_0020da70/dcf0's 6th arg in t1; 0x34E2B0 FUN_0020db80's string; 0x19F060 a (void) row that reads its int: 31% -> match), 0x330970 98.1->99.0 and 0x187E30 94.7->96.8 (+0x17C4C0 94.5->94.6 from headers) start parked phase 7 with the 24 unattempted phase-6 rows. src/ in four batches (side/actor/com, task+net/stage/scene/director/menu/aft/fx, the rest, mem_copy), each make verify byte-identical: ~80 functions got real parameters/returns, task_destroy is prototyped (void *). Port marks (include/port.h, new): PORT_RETURN for 3 empty stubs and actor_getCharCmdList's missing case, PORT_TYPE/PORT_ONLY(return) for actor_dispatchStateCommands, PORT_ONLY(0) in FUN_0033bb40. Census sharpened (delay slots, b/j paths, at-call register trace, address-named local functions, library callees a0..a3 only, PORT_TYPE). Left: 5 reviewed findings in config/passthrough_known.tsv; --check runs in test-batch --full (weekly).
- 2026-12-13 census float/decl pass: FPRs tracked (f12..f19 args, f0 results; type-used), declaration-based checks for callees without C (decl-void-used, decl-short-call, variadic callees skipped), own-return check (ret-kind), decl-mismatch (textual, not gated). Fixed byte-identical: rand_gameUnitFloat, math_sinAngle16 return float; stray fptodp decl removed; FUN_0014d700 keeps float (void breaks the match), commented. Sweep of the 63 parked/deferred/failed rows < 90%: no register-level prototype mismatch (all 63 analysed); 14 textual decl mismatches all harmless (stubs called with extra args, matching-device params). A CFG liveness prototype (scratch) finds 4 path-only t-register reads in src (actor_getCharSubScriptTable, stage_parseSection2/5/8): uninitialized locals in the original, not parameters; FUN_0032f6e0's a3 is the same. No rows improved, so phase 7 is unchanged.
- 2026-12-13 census CFG liveness (RegFlow.live_args) beside the linear scan; registers no caller sets -> uninit-local (informational): actor_getCharSubScriptTable, stage_parseSection2/5/8 (C keeps the uninitialized local, faithful), FUN_0032f6e0 (known-list entry dropped). make verify MATCH.
- 2026-12-13 uninitialized locals for the port: PORT_UNINIT(x) in include/port.h (+ weak port_regT0). actor_getCharSubScriptTable's p traced statically through all three caller paths: 0 via bullet_startPendingAttackAnim, s_361f50 via actor_startPartnerAnim/actor_startExtraAnim (left by actor_getAnimAttrType); emulated with port_regT0 set in actor_getAnimAttrType and actor_getAnimFrameAttr. stage_parseSection2/5/8 cur: PORT_UNINIT(0) (impossible path). FUN_0032f6e0 attempt: PORT_UNINIT(0) on five locals pending per-stage g_9b4530 values (score unchanged 98.56). Census: unmarked uninit-local now fails --check; port checklist in its docstring. PCSX2 confirmation plan in docs/PORT-STATCHECK.md (not yet run). Done on branch port-uninit while the nightly ran; make verify MATCH there.
- 2026-12-14 match FUN_0032dee0 (0x32DEE0, parked group E, 84.3% -> 100%): #pragma opt_propagation off (CSE on) + explicit local i = p[0] in both tests (target reuses the test's lhu; 84.2%) + p += 4 written before s = img(base, i) (scheduler keeps statement order for the addiu s2,8 tie).
- 2026-12-14 match director_registerSprite (0x3235F0, parked group E, 81.6% -> 100%): the five 'globals' g_1dc9410/14/18/1c/24 are one 24-byte struct array (CW folds the member offset into each lui/addiu, so separate symbols looked right); separate named globals never alias, so the scheduler reordered them, while members of one struct keep statement order (load old first).
- 2026-12-14 match FUN_00302ea0 (0x302EA0, parked group E, 75.9% -> 100%): the counter increment goes at the end of the function (g_cnt += 1 after all stores through p = &g[g_cnt]); the scheduler then hoists the sw (it frees registers under pressure) and computes idx*17 into s0 before it, as in the target. With the increment written before the stores, the idx*17 chain was scheduled after the sw (75.7%).
- 2026-12-14 **Phases 6+7 scorecard (final).** Parked-tier attempts (config/parked_attempts.tsv), Opus match rate by the row's `before` %, phase 2 in brackets: >=98% 8/28 = 29% [20/48 = 42%]; 95-98% 9/25 = 36% [12/48 = 25%]; 90-95% 5/30 = 17% [10/70 = 14%]; 80-90% 4/21 = 19% [6/63 = 10%]; <80% 1/15 = 7% [5/43 = 12%]. Total 27/119 = 23% [53/272 = 19%]; to the permuter 25 (3 matched so far) [56, 12]; deferred 35 [50]; gains 29 [85]. Phase 6+7 rows had survived five phases, so equal rates mean the new rules work; the >=98% drop is the permuter tier skimming that band first. Causes of the 27: compiler rules 13 (D delay-slot rule 2: 4; E scheduler: 5; F colouring order: 4), compare spelling (`slt at`) 3, prototype/return 4 (0x304B30, 0x142040, 0x18A8C0, 0x14D700; 3 of them first diagnosed as colouring problems), struct 1 (0x3235F0), twin/sibling shape, guard, post-increment, pragma 6. Outside the phases the prototype pass matched 4 more (0x20DB00, 0x20DEE0, 0x34E2B0, 0x19F060), so prototypes contributed 8 in all.
- 2026-12-14 0x1956D0 matched: cmpsweep's 12 Dec attempt (scored 99.88%) was already byte-identical in the image, found by regenerating docs/PARKED.tsv (diffkind `exact`). nonmatching/fun_0019ba00.c no longer compiled after task_destroy became (void *) (check_nonmatching: 202/203); it now hides the header prototype and keeps its 4-register call (99.8%, unchanged). Lesson: after a prototype pass run scripts/check_nonmatching.py, and after a score-only sweep check `exact` rows with fn.py.
- 2026-12-14 Left: 2835/3060 functions, 655368/860792 bytes (76.1%). Parked 130 (122.6 KB; 33 register-only all >=95%, 44 structural >=95%), deferred 63 (46.4 KB; E 17, 12 of them <90%), failed 7 (4.2 KB), skip 4 (11.0 KB). Parked by group (n, >=95%): L 24/13, K 17/7, J 16/12, D 16/9, E 16/10, F 13/9, C 8/8, A 6/5, B 5/1, H/I/M 3 each.
- 2026-12-14 small items: CLAUDE.md push rule (only when asked in that message, one push per request); the pass-through census now runs on every test-batch run, including a quick run that needs no scenario, and no longer escalates a quick run to full. Stale worktrees removed: build/wt-po, wt-split, wt-tb, .claude/worktrees/agent-a1d17980... (all merged, only provisioning symlinks untracked) with their nested nmcheck worktrees, a prunable kofxi-wt-inflight entry; 10 merged branches deleted.
- 2026-12-14 docs/PORT-DESIGN.md (proposal, no code): game -> library call census (236 functions, 1632 sites, by subsystem, with a reimplement/replace decision each); only DMA channel 2 (GIF) is used (no VU1/VIF1); sound is CRI ADXT only (IOP module table g_366440: no MIDI/synth modules loaded); no movies/IPU; Timer 0 at BUSCLK/256 and a clock-seeded srand need controlling for statcheck; 1851 code pointers in static data need a load-time relocation list. Plan: same-address 32-bit runtime grown from fnstat's rt.c, GIF/GS interpreter with a software renderer first, ADX decoder behind the CRI API, port.h marks plus the census as the gate, three statcheck levels; milestones M0 (links and starts) to M3 (first playable fight, frame-level statcheck); 9 open questions.
- 2026-12-14 **Compiler-guided matching, step 2 pilot** (patches/mwcc-diag, scripts/explain.py, docs/TOOLS.md). The native b198 (local clone ~/re/mwcc-diag, our patches tracked in patches/mwcc-diag/) logs its back-end decisions with MWCC_DIAG=<file>: pcode per pass and after layout (byte offsets), colouring order with each node's register and the registers its neighbours already held, scheduler picks with the ready list's tie-break values, delay-slot fills. Read-only: nativecheck gives the same objects as the previous native on all 2856 builds (record off and on, MWCC_DIAG=/dev/null). explain.py ADDR replays the exe's stack residue into it (ubprobe's recorder; all three pilot rows reproduced the exe's object exactly) and explains each differing word. Pilot:
  - F 0x1985D0 (99.9%, register 1/55) **matched**: the one word was not colouring but the beqzl slot (ours copied `move v0,s1` from the shared return block, the target moved `move v0,zero` out of a block of its own); explain.py said so, and `if (v) {...} else { return 0; } return v;` matched on the 4th variant (each check takes seconds). fn.py check + make verify MATCH.
  - D 0x1A21D0 pad_pollAll (98.6%, structural 227/229): the 2 missing nops are **label alignment** (CW aligns a label in a loop block of weight >= 8 to 8 bytes: p2alignl, PCodeInfo.c func_00490370): the target's `*s3 = 3` block starts at a label, ours was the if's fall-through. `switch (v) { default: *s3 = 3; break; case 4: case 7: ... }` (default first) gives the target length; now register-only 23/229 (one s3/s4 swap between the pointer s3 and the temp i & 0xff, which is coloured first). Declaration moves (8 positions) do not fix the swap. New rule for group D: a nop before a loop-block label is alignment, not a hazard.
  - E 0x145130 (97.8%, structural 44/45): diagnosed, not matched. The missing `move a0,v0` is a branch-likely slot the target COPIED (its else block had two or more predecessors) where ours MOVES it (one predecessor). Five control-flow shapes (return/goto/do-while/else-return) did not give that block a second predecessor.
  - What explain.py gets wrong or misses so far: the colouring advice ("make X the later-created") is only the stack-order rule, not the simplify/spill-candidate order; register suggestions for temps name only the defining instruction. Next: the step-1 spike (exact native) is not needed for diagnosis (the residue replay already reproduces the exe on these rows), only for exe-free sweeps.
- 2026-12-14 hardware registers (decision: accessor macros, no fault handler): include/ee_hw.h (EE_HW_R32/EE_HW_W32, D2_CHCR, T0_COUNT, T0_MODE; the plain volatile access under CodeWarrior, platform calls natively). An ELF scan finds 29 game functions loading/storing through a lui 0x1000/0x1001/0x1200 base: the 8 matched ones converted (7 GIF CHCR polls, sys_main's Timer 0; four used the absolute symbol g_1000a000 and match with the literal form too), make verify MATCH; the 21 unmatched (all CHCR polls) take the macro when they match. 32-bit host packages installed by the user (glibc-devel.i686, SDL3-devel.i686 3.4.20). PORT-DESIGN.md section 4 and open questions 2-3 updated.
- 2026-12-14 the two never-attempted skip rows (0x14E3F0 7856 B, 0x134970 2864 B) -> retry tier (Opus first, 7200 s / 360 turns each), notes rewritten: the port needs C for them, so a complete faithful attempt is worth saving even below a match.
- 2026-12-14 **Compiler diagnosis of every parked row** (scripts/explain_all.py, config/parked_diag.tsv, docs/TOOLS.md). explain.py on all 129 parked rows (CPU, ~8 s at -j 8; the exe's residue replayed: native object == exe object on all 126 that compile). The 3 others use `#pragma opt_unpromotetypes`, which the native does not implement (IRO_UnpromoteTypesLinear): 0x13A500, 0x33BB40, 0x347AA0. explain.py now classifies every differing word (JSON: --json), pairs a missing and an extra copy of the same instruction as `moved`, recognises label-alignment nops and beq/beql slot-copy pairs, and no longer reports a relocated immediate (0 before the link) or a branch offset that only follows a shifted position. Group by the compiler's mechanism: D 12, E 49, F 26, A 5, undecided 37 (unexplained opcode/immediate/missing words outnumber the explained ones; these keep their plan/notes group); docs/PARKED.tsv takes it (group_src `explain`, 92 rows). **84 of 129 rows changed group**: the old letters were source-level guesses, and L (jal delay slot) 24 -> 9, K 17 -> 8 and J 16 -> 3 mostly became E (moved instructions) or F (register-only). Easy rows (<= 3 findings, all explained): 0x3516E0, 0x167380, 0x205EA0, 0x341860 (operand order), 0x30DA70, 0x162070, 0x3020A0 (one or two moved instructions), 0x356EC0 (beql copy), 0x145130 (the copied-slot case). Register-only with <= 3 words: 0x196410, 0x343980, 0x153640, 0x3034B0. Alignment nops appear in 15 rows but are never alone. Queue notes carry an `[explain 2026-12-14: ...]` prefix; `fn.py brief` prints the diagnosis for the parked-tier prompt and `fn.py explain ADDR` reruns it on the agent's working copy (agents may run fn.py only). Parked phase 8 (config/parked_order.txt): the 9 easy rows, then the 4 register rows, then the rest by best %. New PARKED-GROUPS section N (label alignment).
- 2026-12-14 **Solvers (step 3)**: two more records in the diagnostic native (patches/mwcc-diag 0003 SLOTCFG, 0004 IGRAPH/IGCOST; nativecheck: objects unchanged against the previous native, and record on = off, 2852 comparable). **pad_pollAll 0x1A21D0 matched** (98.6% -> 100%) with the colouring solver: the s3/s4 swap was the compiler temporary `@72 = zext i` (i & 0xff), numbered after every user variable, so it left simplify after `s3` in the same scan and was coloured first; no declaration move can change that. `int k = i;` declared first in the loop body (index and int arguments; the two `unsigned char` callees keep `i`) gives k a low number: byte-identical (fn.py check + make verify). scripts/colorsolve.py replays simplify exactly (the logged colour order reproduced on all 92 parked rows with register findings) and names the creation-order or cost change for each "X before Y" pair: 974 pairs, a creation-order change flips 729 of them (91 rows); in 16 more rows a temporary should become a declared variable as in pad_pollAll. Those 16 join parked phase 8 after the easy and one-swap rows (config/parked_order.txt, 29 rows listed). Delay slots, from 2654 matched units compiled with SLOTCFG: 1672 conditional branch-likely copies and 2320 moves follow "one predecessor: move, two or more: copy"; in 246 copies the second predecessor is an empty block (a call as the last statement of a branch before the join). 0x145130 not matched: in ours the else block has one predecessor (B6), and none of 20 shapes gives it another (if/else forms, returns, gotos, loops around it, switch on the mask, a label, single call with tail duplication, a result variable: the single-call form gives 40 words, not 45). Its next try: find the target's second edge into `obj_dispatchFlagHandlers(o, v)`.
- 2026-12-15 match: FUN_00134970 (0x134970, 2864 B, never attempted before): case 0 of FUN_001354a0's leader-select setup (copied as is) plus three side loops (b01 by playStyle; a random leader order from a local `unsigned char perm[6][3]` initializer at 0x35D850 into b28..b2a and member[].m10; then charaId/m05/m06 -> m01/pad02). 99.6% -> 100%: `if (b05 != 1) k = rand...; else k = 0;` gives the target's beql (`if (b05 == 1) k = 0; else ...` and the ternary give bne + b). The unit must own both its initializer (.data 0x35D850-0x35D864) and its jump table (.rodata 0x3DC5F0-0x3DC610): with the .data range alone the function was 100% but the unowned jtbl shifted FUN_001354a0's table at 0x3DC620 (image diff at 0x1357C4). The second pair was added to the cfiles.tsv row by hand (fn.py start refuses an existing unit).
- 2026-12-15 match: FUN_00167380 (0x167380, parked, group A): 99.9% -> 100%: the last swapped `and v0,v1,v0` came from `mask2 = msk & pad_toDirBitInput(e->code)`; swapping the C operands changed nothing (CW orders commutative operands itself), but a block-scoped temp `{ unsigned int r = pad_toDirBitInput(e->code); mask2 = r & msk; }` gives the target order with no extra andi (msk stays int; `mask2 = call; mask2 &= msk` had added a zext).
- 2026-12-15 match: FUN_0030da70 (0x30DA70, 3664 B, parked, group E): 99.7% -> 100%: the last word (addiu s5,%lo(g_sides) one slot early in the task-loop preheader) came from `s = &g_sides[i]` as the first loop statement; moving it after `id = (i<<2)&0xc; base = ...` initialises the s IV after the i and i<<2 IVs (preheader IV inits follow the order of first use in the body). Code was then 100% but make verify differed: the two o2 jump tables needed `fn.py start --rodata 0x403640 0x403678` (earlier attempts owned none).
- 2026-12-15 match: FUN_00341860 (0x341860, 176 B, parked, group A): 99.7% -> 100%: the swapped `addu v0,scaled,ptr` for the DMA end tag at g_1ddea48 + 16 + idx*192 came from indexing a 192-byte union array based at the +16 pointer, `((S192 *)(g_1ddea48 + 16))[g_1dde900].q = 0;` (raw byte arithmetic, (char*)/int casts, temps and a struct array at g itself kept the pointer first or loaded idx first).
- 2026-12-15 match: FUN_00162070 (0x162070, 2256 B, parked, group E): 99.6% -> 100%: the last misplaced word (lw a0,0xdc(s2) issued before lhu a1,0xea(s2) for gfx_copySpriteWorkChecked) came from the prototype: the second parameter is `int`, not `unsigned short`; widening the ushort argument makes CW load a1 first. Temps, statement order and opt_propagation off did not move it.
- 2026-12-15 match: FUN_00356ec0 (0x356EC0, 360 B, parked, group D): 98.7% -> 100%: the p==NULL `beqzl v0,epilogue+4; ld ra` needed the branch to target the epilogue itself. `if (p == 0) goto end;` with `end: return p;` got the direction right but left `end` as an empty block of its own (nop slot). Routing every exit through it (`p = 1/2; goto end;`, fall-out `p = 0;`) merges it into the epilogue. Early `return p`, else-return and opt_repositioncode all broke other blocks.
- 2026-12-15 match: FUN_00153640 (0x153640, 400 B, parked, group F): 99.8% -> 100%: the swapped `move s3,zero` (beqz delay slot) / `move s1,s2` was statement placement, not colouring: `i = 0;` before the `if (n != 0)` guard and `e = base;` inside it (the earlier attempt had both the other way round). explain reported it as reg-physical, but the words were the same two instructions in swapped order.
- 2026-12-15 match: FUN_001369a0 (0x1369A0, 1808 B, parked, group F): 99.5% -> 100%: colorsolve's hint was right: the strength-reduced j*4 temporary (@54) became a user variable `int k` declared before `n`, which swapped s0/s1; the for-loop put k=0 before the blez guard (99.2%), so the inner loop is a guarded do-while (`j = 0; if (j < (n = sd->b05)) { k = 0; do {...; j++; k += 4;} while (...); }`). The unit also needed --rodata 0x35D9A0 0x35DAC8 for its local array templates (image differed without it).
- 2026-12-15 match: FUN_00192710 hud_hitComboTask (0x192710, 1616 B, parked, group D): 98.9% -> 100%: one change fixed both the missing dsll32/dsra32 16 re-extend and all the loop registers. That change was `short a;` declared at the top of the sum block (after `int sum, i`) and assigned in the condition: `if ((a = s->vec[i].a) != 0) { sum += tbl[i*3]; if (a >= 2) ...`. A short local assigned in a separate statement inside the if-body gave no extend (still 98.9%). The unit also needed --rodata 0x364DB0 0x364E34 for the int tbl[33] initialiser template (image differed without it).
- 2026-12-15 match: FUN_0012f7f0 (0x12F7F0, 368 B, parked, group F): 98.5% -> 100%: colorsolve was right. In loop 4 the strength-reduced row pointers (@75/@77) became user pointers `unsigned char *pb, *pa;` declared first and stepped by 3 per row, with `int k, m;` and then `int n;` declared after them. That reversed all five registers. `k = 0;` placed before the pointer assignments (`for (; k < 4; k++)`) fixed the last scheduling word (97.8%).
- 2026-12-15 match: FUN_00143500 (0x143500, 288 B, parked, group F): 98.2% -> 100%: not register allocation but how each comparison was written. The range test `*q >= e && x >= *q` became `e <= *q && x >= *q` (constant on the left of the first test only). That gave the first test a compare-branch (`at`) and the second a setcc (`v0`), as in the target, and fixed every register. `e <= *q && *q <= x` gave 99.7%, with `at` in both tests. Declaration order did nothing.
- 2026-12-15 match: FUN_00163290 (0x163290, 624 B, parked, group E): 93.4% -> 100% in one try. colorsolve was right: the i*4 temporary (@37) became a user variable `int k;` declared just before `int i;`, with `k = i * 4;` in both branches. Both tables are read as `*(int *)((char *)g_361ef0 + k)` / `g_361f00 + k`. That gave i=s2 and k=s3. The second task_create arg/d1-store ordering fixed itself, since it was a consequence of the colouring. Rename (partner spawn: actor_spawnPartner?) refused during the batch.
- 2026-12-15 match: FUN_0032dc80 (0x32DC80, 608 B, parked, group E): 92.2% -> 100% in 3 tries. Indexing `pal[i]` / `g_1dde4c0[i]` instead of stepping src/dst pointers, with the sum inits in the order sb, sg, sr, gave 93.5%. Storing the packed word *before* the `sr += r; sb += b; sg += g;` sums gave 99.8% (it fixed the colouring and the loop-tail schedule). `r = div; r += tr;` as two statements fixed the last `addu` operand order (one-line `div + tr` and `tr + div` both gave rs=tr).
- 2026-12-15 match: FUN_00353890 (0x353890, 880 B, parked, group C): 99.8% -> 100% in 6 tries. The last diff was the order of the two `f*128.0` / `f*512.0` dptoul calls. Source order and declaration order of w/h never changed it. What fixed it was declaring w/h as `int` and writing the conversion as an explicit cast, `w = (unsigned int)(f * 128.0); x = 320 - w / 2;`. With `unsigned int w` and `(int)w / 2` the compiler always computed h first.
- 2026-12-15 match: FUN_0019ba00 (0x19BA00, 1040 B, parked, group K): 99.8% -> 100% in 6 checks. The last diff was the order of two independent stores (iC vs g_9bd4d8=0). It was fixed by storing the global straight into the member, `g->iC = g_9bd4d8; g_9bd4d8 = 0;`, instead of going through a local `t`; the call also became the plain one-arg `task_destroy(arg)`, so the prototype hack is gone. Store reorders, an int cast on g, a same-object alias and volatile views did not fix it.
- 2026-12-15 match: FUN_00301ae0 (0x301AE0, 1260 B, parked, group F): 99.4% -> 100% in 4 checks. Case 1 (base/table/index registers rotated) was fixed by routing the base through the user variable `p = (char *)(int)D_00E2D880;` before `g_1cb0c80 = (int)(p + g_3d1870[g_1dde820] * 0x20400);`: the (char *)(int) cast stops copy propagation, so the base is created first (a plain `p = D_00E2D880`, operand swaps and `idx[tbl]` changed nothing). The unit also needed its 13-entry jump table: `fn.py start --rodata 0x403260 0x403294`.
- 2026-12-15 match: FUN_0031ff90 (0x31FF90, 1836 B, parked, group F): 99.4% -> 100% in 4 checks. In the ternary scroll cases the sign-extended step and the scrollX load had their registers swapped (a0/v1). The load was created before the sext temp, so it was coloured later. The fix makes both of them user variables, declared step first: `short st, cur;` with `st = (short)(cond ? f(a) : f(b)); cur = g_cam.scrollX; g_cam.scrollX = cur + st;`. Declaration order then numbers cur after st, so cur is coloured first and gets v1. An operand swap (`t + scrollX`) and a `long` temp changed nothing. The unit needs `--rodata 0x403D80 0x403E00`.
- 2026-12-15 match: FUN_00137260 (0x137260, 1196 B, parked, group F): 99.3% -> 100% in 4 checks. In case 2's head the &g_415c00, -1, 0x40 and &g_415c48 registers were rotated. The fix routes both stores through the user variable p, `p = g_415c48[c->side]->in; p->b1 = 0x40; p = g_415c00[c->side]->in; p->b1 = -1;`. Swapping the two stores, a block-local table pointer and `opt_common_subs off` (72.9%) did not fix it. The unit also needs its .data, `0x35dac8 0x35db78` in cfiles.tsv: fn.py start does not carry the ranges over from nonmatching, and without them the image shifts.
- 2026-12-15 match: FUN_00328790 (0x328790, 80 B, parked, group A): 99.0% -> 100% in 2 checks. The x/y adds had addu v0,v0(b),v1(a) with a loaded first: b must be the left operand but its load created after a's. `b->x += -(-a->x);` does it: in a compound assignment CW evaluates a non-trivial right side first, then folds the double negation, so no negu is left. Plain `b->x += a->x`, `b->x = b->x - -a->x` (folded before evaluation order is fixed), temps, casts, volatile, inline getters, pointer walks and pragma levels all stayed at 97.8-99.0%.
- 2026-12-15 match: FUN_00331180 (0x331180, 724 B, parked, group D): 98.5% -> 100% in 1 check. Moving `p = (int *)arg0[4];` to right after `s = g_1dde820;`, before the first `if (s == 0)` block, did it. The load then sits in the entry block and fills the first bnez's delay slot (rule 1), so the filler no longer copies `li v0,19` into a bnezl. The inner test then gets the bnel copy. The earlier "p after the first if" form had fixed a load-order problem in a different version of the body; with the current body the plain early assignment is the right one.
- 2026-12-15 match: FUN_0013b460 (0x13B460, 376 B, parked, group F): 97.9% -> 100% in 6 checks. The register rotation (target flag=s0, s=s1, a=s2, c=s3, b=s4) came from the int variables `b = a + 1; c = a + 2;`. User variables are numbered first and had high degree, so they were coloured before the temporaries. Passing `a + 1` / `a + 2` directly at both call pairs (CSE temporaries, no variables) matched. Declaration reordering and inline helpers (locals or the whole body) all stayed at 97.9%. The body is now in a `static inline reroll(int t)`; that was not tested without it.
- 2026-12-15 match: FUN_00311c00 (0x311C00, 652 B, parked, group E): 96.6% -> 100% in 2 checks. Moving `Q(0) = 0x1000000000000004LL;` above the a2 shift chain did it: the `lui 0x1000` temp (n43) is then created before the last srl temp (n41), so n41 is coloured first and gets a2 (colorsolve: "create n43 first"), and the scheduling at the top follows. Keeps `#pragma opt_propagation off`.
- 2026-12-15 match: FUN_0034aa00 (0x34AA00, 432 B, parked, group E): 96.0% -> 100% in 3 checks. The pointer walkers `g`/`it` were compiler induction variables: plain index loops `for (i...) for (j...)` over `root[i].n` and `(char *)&root[i] + j * 0x94 + 0x110` matched. CW puts an induction variable's init in the preheader after the loop guard (target: `i=0` in the blez delay slot, `g=root` after it), while a user pointer initialised in the for-init is placed before the guard. Keeps `#pragma optimization_level 3`.
- 2026-12-15 match: FUN_00303b20 (0x303B20, 572 B, parked, group L): 95.9% -> 100% in 2 checks. Moving `z += 0.0001f;` to the start of the inner-loop tail (before j++/id++/x+=) made the float constant temp older than the `lbu b8D` condition load, so it got v1 and the add.s landed in the bnez delay slot (98.6%, both nops gone). Moving `z = 0.0f;` to the very top of the function (before `i = 0`) put the prologue `mtc1 zero,$f31` right after the f60 load (100%).
- 2026-12-15 match: FUN_001a5130 (0x1A5130, 184 B, parked, group F): 95.3% -> 100% in 2 checks. Under `#pragma opt_propagation off` the strength-reduced loop pointer started at `g_9eb8a0 + (i<<3)` (i==0 hidden); an explicit user pointer `u = (Used9 *)g_9eb8a0;` before the do, tested as `u->used` and stepped `u++` beside `i++` (the found branch still indexes `[i]`), gave the target's `a1 = &g_9eb8a0`.
- 2026-12-16 match: FUN_00206190 (0x206190, 296 B, parked, group E): 87.9% -> 100% in 2 checks. The clamp upper bound `v >= 32 ? 31 : v` gave `slti a6` and shifted the whole colouring; `v > 31 ? 31 : v` gives the target's `slti at,t2,32` and fixed every register and scheduling difference at once (keeps the opt_dead_assignments off pragma).
- 2026-12-16 match: FUN_00175160 (0x175160, 884 B, parked, group E): 87.3% -> 100% in 3 checks. Float args as locals in statement order decided the schedule: 3rd call with `x = g_363770[a*4+2]; y = ...[a*4+3];` assigned before `s = g_3660c0[ones+20];` (96.0%; s before x/y only 88.0%), and the 1st call's `x = g_363760[a];` as its own statement hoisted the lwc1 to the top of the call setup (100%).
- 2026-12-16 match: FUN_0020bbd0 (0x20BBD0, 640 B, parked, group B): 79.1% -> 100% in 2 checks. Copying sibling 0x20BE50's header (`#define P ((long long *)g_1c0a458)` / `W ((int *)...)` macros instead of a `long *p` local, `t = g_9cb280 ? 1 : 0`) gave the target's g_1c0a458 reload after the volatile read (96.6%); keeping `#pragma opt_foldconstants off` stopped `+0x7100-0x8000` folding into `-0xf00` (100%).
- 2026-12-16 match: FUN_003437a0 (0x3437A0, 224 B, parked, group K): 75.0% -> 100% in 2 checks. Copied the 0x1110 packet build from sibling FUN_0034fce0 (Pkt struct, `k = 0; k += g_1dfbeaa; k <<= 8; k += v; ...` accumulation, `#pragma opt_addtogetherconstantpartsoftreeexpressions off` + optimization_level 4); only addition: `t = k` after the second byte, passed with g_1dfbea9 to FUN_00129f70. Rename to net_sendRequest1110 refused while the batch runs.
- 2026-12-16 match FUN_00168470 (0x168470, failed row 99.8% -> 100%): the inner call result test needed separate early returns (`if (r != 0) { if (actor_isMoveSealed(a0, a1, r, 0) != 0) return 0; return r; } return 0;`) instead of a single `return r;` after `if (call) r = 0;`, so CW emits the non-likely `beqz v0` + nop + `move s0,zero` at the inner test and keeps the outer `beqzl s0` return-0.
- 2026-12-16 match FUN_003300b0 (0x3300B0, retry row 99.8% -> 100%): the add arm needed `{ short t = p->step; t = p->h2 + t; p->h2 = t; }` instead of `p->h2 = p->step + p->h2;` — the temp keeps the step load first while making the sum tree `h2 + step`, giving the target `addu v1,v1,a1` operand order.
- 2026-12-16 match FUN_00328760 (0x328760, failed row 98.0% -> 100%): same temp recipe as 0x3300B0 fixes the commutative `addu` operand order: load a->x into a temp then add b->x + temp so CW keeps a loaded first but emits `addu v1,v1,a2`; likewise for y.
- 2026-12-16 match FUN_003410b0 (0x3410B0, failed row 98.4% -> 100%): write the select as `g_1ddea94 = (a > b) ? b : a;` rather than `(a <= b) ? a : b;`; CW canonicalises it to the target's `c.le.s f2,f0` / `bc1tl` with `mov.s f0,f2` in the delay slot and stores f0 (coalescing the result with b instead of a).
- 2026-12-16 match com_checkInputOpDone (0x141340, parked 99.9% -> 100%): replace the `s0 = 0; if (x > 0x64) { store; s0 = 1; } return s0;` tail with `if (x > 0x64) { store; return 1; } return 0;`; CW then emits `lhu v0` + `slti at,v0,101` + `bnezl at` with `move v0,zero` in the delay slot, matching all tail words.
- 2026-12-16 match FUN_00343980 (0x343980, parked 99.9% -> 100%): drop the inline setLv helper and clamp the global directly (`g_9e9500 = s->unk4c; if (g_9e9500 <= 0) g_9e9500 = 1; if (g_1dedd90 && g_9e9500 > 99) g_9e9500 = 99;`). With no local parameter pinning the value, the upper clamp's constant `li a0,99; sb a0` matches the stored-value register; inline/local variable forms kept assigning it to v1.
- 2026-12-18 match FUN_00308b70 (0x308b70, failed row 97.6% -> 100%): the only remaining diff was the s/out saved-register swap (ours out=s0, s=s4). Swapping their declaration positions in place (t,s,a,b,r,out instead of t,out,a,b,r,s) flipped the two colours while leaving the other locals untouched; moving s earlier instead shifted r too (97.1%). Source code unchanged.
- 2026-12-18 match FUN_0013a500 (0x13a500, parked 99.8% -> 100%): the unit owns its local-array templates at `--rodata 0x35dc58 0x35dc84` (btn, col, perm); the target col bytes are `{{0,0,0},{0,0,1},{0,1,2}}` (the saved initializer had cols/rows rotated, so data differed), and declaring the loop locals in creation order `int i = 0; unsigned char *p = ...; unsigned short *bp = ...;` fixes the t1/t2/t3 3-cycle (bp=t1, p=t2, i=t3). Image now byte-identical; only local @NN template symbol names remain in objdiff (99.9%), image MATCH.
