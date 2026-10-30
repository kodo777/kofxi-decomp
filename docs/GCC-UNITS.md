# CORRECTION 2026-10-30: these are CodeWarrior functions
`#pragma divbyzerocheck on` (a CW MIPS pragma; the name is in mwccps2.exe next to `no_branch_likely`, `warn_inlineasm`) makes CW emit exactly the target's `bnez d; div zero,x,d; break 0,7`.
Verified on FUN_001507e0: with `include/divcheck.h` the trap is there and the function is 98.5% (register-only left, 21/88 words); no inline asm needed. All 20 trap functions also have the
CW prologue/epilogue (`sd ra` + `sq`/`lq` register saves in 16 of 20; the other 4 are small leaf-ish ones) and a CW-like delay-slot profile. So the 18 queue rows are back to `todo`
(with the note to include divcheck.h); the GCC theory below is wrong and kept only as history. The ee-gcc 2.96 download stays in tools/compilers (unused).

# GCC-built functions inside game code

Pattern: `bnez d; div; break 0,7` (word 0x000001CD), the divide-by-zero trap. GCC 2.96 emits it for every `/` and `%` by a non-constant
(verified: ee-gcc 2.96 `-O2` on FUN_001507e0); CW b198 never does (390 compiles over 26 builds x 15 flag sets, scripts/calibrate.py).
Scan: all 2694 game-labelled functions (after the 2026-10-30 reclassification) -> 20 contain it. Library code: 75/3596 16-aligned and 78/3462 8-aligned functions (about 2% each; game 0.7%).

18 of the 20 are in the queue and marked `gcc-unit` (CW batches only take `todo`, so they are skipped; they stay as asm). The other two (0x30C060, 0x30C2A0) sit in the
UNCERTAIN game run 0x30C060 (n=9), which is not queued at all.

| group | functions with the trap | span | note |
|---|---|---|---|
| G1 | 0x12EFD0 (1696 B) | alone | nop-slot 10/66 |
| G2 | 0x13B1F0 (160 B) | alone, neighbours 0x13B150/0x13B290 gcc-like | 0x13B150 is a matched CW function |
| G3 | 0x148E90 | alone | |
| G4 | 0x1507E0 | alone, neighbours 0x150570/0x150BA0 gcc-like | best CW attempt 95.9% in nonmatching/ |
| G5 | 0x15D110 (1088 B) | alone | nop-slot 1/23 |
| G6 | 0x1682E0 | alone | |
| G7 | 0x178990 (80 B) | alone | |
| G8 | 0x19F780 (1440 B) | alone | |
| G9 | 0x2067B0 | alone | |
| G10 | 0x20D850, 0x20E500 | 0x20D850-0x20E6F0, 22 functions | two hits 0xCB0 apart |
| G11 | 0x30C060, 0x30C2A0 | 0x30C060-0x30C350, 3 functions | UNCERTAIN run, not queued |
| G12 | 0x3145A0 (1296 B) | alone | |
| G13 | 0x321EC0 | alone | |
| G14 | 0x335BF0 | alone | |
| G15 | 0x340470, 0x340870, 0x341910, 0x341CC0 | 0x340470-0x3424C0, 19 functions, 8272 B | four hits in 0x1850 bytes |

## What this does and does not show
- Each hit function is GCC-compiled (or hand-written asm, unlikely at these sizes). Most have a library-like nop-slot ratio too.
- Hits are NOT proof of whole GCC files. First attempt marked every function between two hits in a group as well; that was reverted because 0x341080, inside G15 and bracketed by hits,
  is already matched byte-identically with CW. So in G15 at least, CW and GCC functions interleave (a GCC-built object linked between CW ones, or per-function compilers).
  Only functions containing the trap are marked; neighbours stay `todo`.
- Matching the marked ones needs ee-gcc 2.96 (tools/compilers/ee-gcc2.96, scripts/gcccal.py). Not started.
- Only the divide trap was scanned. Other GCC-only patterns (e.g. `break 6` overflow checks, `.mdebug`-style prologues) are not checked yet.

## What the 20 trap functions do (scripts/gcc_report.py -> build/gcc_report.txt, 2026-10-30)
Method: for each function, its jal/address-constant callees tagged by the library ranges in INVENTORY.md, its strings (lui/addiu into rodata), its callers, and the scene functions that reach it within 7 call levels.
- **No SDK calls at all.** None calls libmc / libpad / libcdvd / libsd, the network ranges (0x21F018-0x2F2178), SSL, or CRI. Callees are other game functions (in 16 of 20), libc memset/memcpy-like, and three kinds of `lib?` helpers:
  0x19F780 calls 0x1229D8, 0x122EC8, 0x122F78 (right next to fptodp/dpdiv at 0x1224C0-0x123048, i.e. soft-float double routines);
  0x3145A0 and 0x341910 call 0x102810, 0x10CEE0, 0x101150, 0x1014C8, 0x1017F0 (48-93 callers each, low addresses next to crt0, likely libgcc-style helpers: 64-bit mul/div). So these are number-crunching functions, not I/O.
- **Strings: only one**: 0x15D110 references `TOOL_BACK` (a tool/debug menu screen). The other 19 reference no string.
- **Callers**: always game functions, usually one (a private helper of one larger function: 0x13B1F0 <- 0x13B290, 0x1507E0 <- scene_ModeSetup + scene_AttractLeaderSel, 0x340870 <- 0x33EA40/0x33F2C0). 0x20D850 and 0x20E500 are called from the 0x34B230-0x351A40 region.
- **Scenes**: the scene functions known so far are arcade-flow and shared-flow scenes (title, attract, ranking debug, leader/chara select, game play, win/continue, game over, name entry). Six trap functions (0x13B1F0, 0x178990, 0x20D850, 0x340470, 0x340870, 0x341CC0) are reachable from them within 4-7 levels, which just means they sit in shared engine code. We have no scene identified for memory card, network match, Gallery, Challenge, Endless or Practice (analysis/notes/SCENES.md), so no trap function can be tied to one of them.

## Do the GCC functions cluster on the console-only side?
**No evidence for it, and no evidence against it either.**
- Feature strings in game code (25 console-ish: `LoadFile`, `MES DATA LOAD`, `MISSION0\%02d.GRC`, DNAS/NET_MES loaders at 0x1A36F0-0x1A48C0 and 0x20A220; 18 arcade-ish: `RankingDirector`, `cntDemoDirector`, `WIN\...`, `STAGE SELECT`): within two call hops, 17 of 20 trap functions touch none of them. The three that do (0x15D110, 0x340870, 0x341CC0) reach both kinds, through generic hubs (file loaders, `DEMO_*` tasks).
- The functions are spread over the whole game range (0x12EFD0-0x341CC0), not concentrated near the network/DNAS code (0x1A3xxx-0x1A4xxx, 0x209xxx-0x20Axxx) or in one half.
- Taken together: the trap functions look like arithmetic helpers (scaling, averaging, percentage, random) of individual engine files, possibly from a different programmer or middleware, not a console-only module. Whether console-only features exist as separate files is unknown until their scenes are identified.
Next step if wanted: identify the Gallery/Challenge/Endless/Practice/memory-card scenes (string search for those words in rodata, scene ids via setSceneId constants) and re-run this correlation.
