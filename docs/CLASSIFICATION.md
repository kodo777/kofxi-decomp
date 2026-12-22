# Game vs library classification (Phase 1 revisited, with alignment)

Scripts: `scripts/fingerprint.py` -> `scripts/segment.py` (HMM) -> `scripts/classify.py` (rules, call graph, pocket review) -> `scripts/gen_splat_yaml.py`.
`make classify` runs the first three; `make split` generates the splat segments from the result.

## New evidence: function start alignment
CodeWarrior aligns every function to 16 bytes; the GCC-built libraries align to 8. Measured: all 33 known game functions (scene functions)
start at 0 mod 16; known library functions are 50/50 (CRI 53%, network 48%, SSL 61%, SDK 46%). Over all 9,758 functions: 6,283 start at 0 mod 16,
3,460 at 8 mod 16, 6 at 4/12 (these 6 are `jal` targets inside a function, not functions; they are never used as cut points).
So **a start at 8 mod 16 is certain library code**, and a long run of 16-aligned starts is very unlikely to be library (0.5^n). This is
an exact property of the compiler, unlike the delay-slot fingerprint; it is now an emission of the HMM (game: 1-1e-9, library: fitted 0.50)
and a hard rule in the classifier. Second hard rule: a function containing `syscall` is library (60 of the 89 syscall stubs in libkernl were
labelled game before, because they are 16-aligned like CodeWarrior code).

**Exception (2026-11-08): the first function of a library object can be 16-aligned.** The 8-mod-16 rule is one-way: an 8-aligned start is
library, but a 16-aligned start is not proof of CodeWarrior. The linker aligns each object's .text to 16, so the first function of a GCC object
starts 16-aligned and only the ones after it show GCC's 8-byte alignment. 0x20ED00 (152 B) is such a case: it opens the library region
0x20ED00-0x2FDFA0, is followed by 8-aligned 0x20ED98, and was labelled game. Evidence that it is GCC-built: `sd` saves of s-registers (1 of 1,946
matched CW game functions, 4,337 of 7,050 library functions), `lui t5/t6/t7` address temps (6 of 1,946 CW, 485 of 7,050 library), and its rodata
strings `gssLobbyInit` / `Server[%d][%d]` (network lobby SDK). Its queue row is `gcc-unit`, and it is pinned `lib` in config/label_overrides.tsv
(2026-11-08: game totals 3001 -> 3000 functions, 857,312 -> 857,160 bytes; its callers 0x225F58/0x225FD8 and the 3,429 functions after it up to 0x2FDE60 are all library). A scan of every game-labelled function directly before an 8-aligned library function found only one other: 0x1A58D0, which is
matched in CW, so it is correctly game.

## Pocket review (the deferred review)
Method (`scripts/classify.py`): every run of at most 100 functions is compared with its neighbours. If at least 80% of the edges that
leave the run (calls in either direction, address constants) go to the other class, the run flips (library -> game only if all starts are 16-aligned).
A final smoothing step gives any run under 500 bytes the class of its larger neighbour unless a hard rule forbids it. Decisions are listed in
`build/classify_report.txt`; the main ones:
- 19 small "game" runs inside the SDK/library areas (e.g. 0x10D0E0, 0x111F40 (1,592 B, 100% of 47 edges to library), 0x118250, 0x1189E0, 0x274700 (10 functions), 0x279BE0 (7,032 B), 0x2FC520 (27 functions, 960 B)) -> library.
- 6 "library" runs inside game code -> game, among them **0x16B8D0 (88 functions, 20,640 B, all 16-aligned, 100% of 385 edges to game)**, which the old delay-slot HMM had called library, and 0x160790, 0x171B30.
- Kept as library although surrounded by game and 16-aligned: 0x15A150 (19 functions, 5.9 KB, 94% aligned), 0x178CF0 (2 functions, 5.7 KB), 0x31B5E0 (2), 0x324E30 (3, 9.2 KB). These need a hand look when the neighbouring game files are split. 2026-12-20: 0x1789E0, 0x178CF0 and 0x17A260 relabelled game (config/label_overrides.tsv): their only caller is result_objTask and they call only game code; the port reached them at the title screen. **2026-12-21: the three remaining pockets are game code too** (0x15A150 is inside the relabelled run 0x159FA0-0x15C2F0; 0x31B5E0 and 0x324E30 relabelled), see 'Update 2026-12-21' below.

## The "544 functions" review
Before: 544 library-labelled functions had only game callers (possible game leaf helpers). With the alignment rule and the pocket review this is **81**
(16-aligned, library-labelled, all callers game). They are not promoted to game: a library function that only game code calls (libc, SDK wrappers) looks exactly
the same, and it is 16-aligned half of the time anyway. The 81 are listed by `scripts/classify.py` logic (`only_game_callee`); a function counts as game only when it is inside a game run.

## Result
- Functions: 9,758. Game: **2751** functions, **878,912 of 2,458,616 code bytes (35.7%)**; library: 7007 functions.
- Cross-check against the earlier estimate (2,955 functions, 875 KB): same size, but the 8-aligned rule removed 31 impossible game functions and the
  pocket review moved ~90 functions in both directions.
- Remaining uncertainty: functions inside a library run that are really game code (small leaf helpers), and game code compiled with a different CodeWarrior
  setup (it would still be 16-aligned; the 0x16B8D0 block is the example).

## Runs (after review)
| class | range | functions | bytes |
|---|---|---|---|
| lib | 0x100008-0x12E830 | 745 | 190504 |
| game | 0x12E830-0x15A150 | 507 | 178464 |
| lib | 0x15A150-0x15B880 | 19 | 5936 |
| game | 0x15B880-0x178CF0 | 411 | 119920 |
| lib | 0x178CF0-0x17A360 | 2 | 5744 |
| game | 0x17A360-0x17AE9C | 13 | 2876 |
| lib | 0x17AE9C-0x17AF80 | 1 | 228 |
| game | 0x17AF80-0x1A5908 | 658 | 174472 |
| lib | 0x1A5908-0x203940 | 2798 | 385080 |
| game | 0x203940-0x20ED98 | 176 | 46168 |
| lib | 0x20ED98-0x2FDCA0 | 3426 | 978696 |
| game | 0x2FDCA0-0x31B5E0 | 291 | 121152 |
| lib | 0x31B5E0-0x31C510 | 2 | 3888 |
| game | 0x31C510-0x324E30 | 88 | 35104 |
| lib | 0x324E30-0x327240 | 3 | 9232 |
| game | 0x327240-0x3328A4 | 148 | 46692 |
| lib | 0x3328A4-0x332980 | 1 | 220 |
| game | 0x332980-0x358350 | 459 | 154064 |
| lib | 0x358350-0x358400 | 10 | 176 |

## What is NOT done: per-file splits
`config/splat.yaml` has one segment per run, game runs cut every ~48 KB at function starts, plus the four decompiled C units. The cuts inside a game run are
arbitrary (names `game_XXXXXX`), not real translation-unit boundaries; the real ones are unknown. Ideas for finding them: monotonic growth of the rodata
addresses each function references (string/table pools follow link order), `.rodata` jump tables, matching functions by call-graph communities.

## Update 2026-10-30: branch-likely removed from the HMM
CodeWarrior emits beql/bnel (see MATCHING-TIPS), and the fitted rates were nearly equal (game 0.21-0.23, library 0.17), so `scripts/segment.py` now ignores branch-likely
(`SEG_LIKELY=1` brings it back, `SEG_NOP=0` also drops the nop-slot term). Re-run `make classify` pipeline (segment, classify), then `make split`, `make verify` (MATCH):
- **0 functions change library -> game. 57 change game -> library** (2751 -> 2694 game): all 16-aligned, nop-slot ratio 0.10 (library-like), 27 of them had a branch-likely that had pushed them to game. Runs: 0x15B880 (8), 0x2FDCA0 (3), 0x30BB90 (6), 0x34BB50 (29), 0x34D7B0 (5) and 6 singles. None is in a C unit; all were `todo`, so they left the queue (2676 queued). They are probably 16-aligned GCC code. **Wrong (2026-12-21)**: those runs use CodeWarrior's `sq` saves and pilot C compiles to them exactly; relabelled game, see 'Update 2026-12-21'.
- Alignment-only variant (no codegen term at all, SEG_NOP=0): 2793 game, +42 library -> game, but those are the known library pockets (0x15A150, 0x178CF0, 0x31B5E0, 0x324E30, 0x2FD030 ...) with nop-slot ratio 0.08. Not adopted: alignment alone cannot separate 16-aligned GCC code. The 42 are NOT queued.
- New UNCERTAIN runs in the report: game 0x118250 (5), 0x30C060 (9), 0x316BB0 (9); library 0x1789E0 (4), 0x34C2C0 (29).

## Update 2026-12-21: save style separates game from every library; 76 functions relabelled game
Audit of every library label pinned or with P(game) > 0.1 (callers, callees, strings, address range; tables in build/audit/, gitignored), then a
compiler fingerprint and a pilot compile of one function per candidate run.
- **Save style.** Functions that save callee-saved registers: matched CodeWarrior 1,297 of 1,300 `sq` only (3 use both, 0 `sd` only); Sony/libc
  region 0x100000-0x12EF50 426 of 427 `sd` only (libgraph, libcdvd, libpad, libdma, libmc, sif, kernel, libvu0, libgcc all `sd`); CRI 1,512 `sd`,
  network 2,380 `sd`, 0 `sq` in either. The one library exception is 0x129B68 (Sony region, only CRI callers; stays library). So `sq` saves mark
  CodeWarrior code against Sony as well as CRI and network; alignment does not (every CW function is 16-aligned, so are about half of the library ones).
  scripts/sqcensus.py now fails `passthrough_census.py --check` (and so test-batch) on a library-labelled function with `sq` saves not in
  config/sq_lib_known.tsv.
  **Assumption: no library here was built with SN Systems' ProDG compiler** (SN's own build of ee-gcc). decomp-compat-kit (LinuxJessi,
  docs/SDK-ARCHIVE.md there) reads `sq`/16-byte saves as ProDG or pre-R3.0 CodeWarrior; a ProDG-built library would save with `sq` and
  this census would call it game code. Checked 2026-12-22: the ELF's compiler strings are only `Append: GCC2096 SCE3020` (Sony's ee-gcc
  2.96, SDK 3.0.2; 9 copies in the CRI/SCE rodata) and `MW MIPS C Compiler (2.4.1.01)`; nothing from SN/ProDG (no `SN Systems`,
  `ProDG`, `snsys`, `libsn`). If a library with `sq` saves turns up, check for an SN build before relabelling it.
- **Pilots** (our compiler, build/audit/pilot.py: words compared by position, relocations by symbol address): exact match 0x15AB90, 0x34C870,
  0x30BF00, 0x358350; near 0x17A360 (2 words swapped), 0x15AF80 (one word scheduled differently), 0x324E30 (registers only); same instruction
  shape but not near: 0x316370 (92.6%), 0x31BDA0 (87.4%), 0x1A7B70 (91.1%).
- **Relabelled game** (config/label_overrides.tsv, user decision): runs 0x159FA0-0x15C2F0 (27 functions; replaces the old borderline `lib` pin of
  0x159FA0), 0x34BB50-0x34DDD0 (34, the network lobby screens: installed by net_lobbyMenuLoop as task handlers; game code, not the network
  library), 0x30BB90-0x30C060 (6), 0x314E40-0x316BB0 (3), 0x31B5E0-0x31C510 (2), and 0x358350, 0x17A360, 0x324E30, 0x1A7B70. The two
  0x31xxxx runs call Sony functions (sceGsSetDefLoadImage, sceDmaSend, FlushCache) but build the same GIF packets as game 0x312CB0 and use the
  game's texture-cache and packet globals; 0x1A7B70's only caller is sys_main.
- **Boundaries.** 0x15AFAC is a false start (config/false_starts.tsv): 0x15AF80-0x15B060 is one function. 0x358350 is 104 bytes of code and zero
  padding to the end of code at 0x358400; labels.json also has a start in the data region (0x358910), which fn.py/inc_asm.py/draft.py unit ends
  and gen_splat_yaml.py cuts now ignore (code ends at 0x358400).
- Totals: game 3,063 -> 3,139 labels.

