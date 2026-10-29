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
