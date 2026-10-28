# Compiler calibration

Run: `python3 -I scripts/calibrate.py` (functions, symbols and sizes in `calib/manifest.tsv`; sources in `calib/*.c`). Raw output of the final sweep: `build/calib_run4.txt` (git-ignored, reproducible).
Method: `wibo mwccps2.exe -c -lang c -sdatathreshold 0 <-On[,p|,s]>`, take the function symbol from `.text`, compare word by word with the ELF bytes. Words covered by a relocation are masked (jal: 26-bit target, others: 16-bit immediate). `-sdatathreshold 0` is required: by default the compiler addresses globals via `$gp`, the original uses `lui`+offset.
Sweep: 26 builds x 15 opt levels (`-O0..-O4` x {none,`,p`,`,s`}) x 7 functions.

## Functions
| function | address | words | what it exercises |
|---|---|---|---|
| setSceneId | 0x1A0530 | 9 | 3 global stores/loads (u8/u16), store scheduling |
| FUN_00329670 | 0x329670 | 59 | calls, branch, global stores, function-pointer args |
| FUN_00130000 | 0x130000 | 56 | calls with 5 args, string-address args, branch on a global |
| FUN_0031ff10 | 0x31FF10 | 30 | local array initialised from rodata (lwc1/swc1 copy), search loop, branch-likely |
| FUN_0014d580 | 0x14D580 | 53 | `switch` on a signed char, 11 cases, jump table, range tests |
| FUN_001541c0 | 0x1541C0 | 84 | 100-iteration loop, float math (`madd.s`, `trunc.w.s`), float->u8 conversion, FP-returning calls, struct array |
| FUN_00163500 | 0x163500 | 59 | struct field copies at many offsets, float constant, 3-iteration loop |

## Result: best row per build (OK = identical with relocations masked)

| build | setSceneId | FUN_00329670 | FUN_00130000 | FUN_0031ff10 | FUN_0014d580 | FUN_001541c0 | FUN_00163500 | rows with all 7 OK |
|---|---|---|---|---|---|---|---|---|
| mwcps2-2.3-991202 | 8/9 | len66/59 | len62/56 | len32/30 | 14/53 | len78/84 | len90/59 | 0 |
| mwcps2-2.3.3-000906 | 8/9 | 28/59 | 30/56 | len32/30 | len92/53 | len78/84 | 44/59 | 0 |
| mwcps2-2.4-001213 | 8/9 | 28/59 | 30/56 | len32/30 | len92/53 | len78/84 | 45/59 | 0 |
| mwcps2-3.0-011126 | 8/9 | len71/59 | len67/56 | len32/30 | len92/53 | len78/84 | 31/59 | 0 |
| mwcps2-3.0.1-020123 | 8/9 | len71/59 | len67/56 | len32/30 | len92/53 | len78/84 | 31/59 | 0 |
| mwcps2-3.0.3-020716 | 8/9 | len68/59 | len63/56 | len32/30 | len92/53 | len93/84 | 31/59 | 0 |
| mwcps2-3.0b22-020926 | 8/9 | len68/59 | 22/56 | len32/30 | len92/53 | len92/84 | len75/59 | 0 |
| mwcps2-3.0b38-030307 | 8/9 | len68/59 | 22/56 | len32/30 | len92/53 | len92/84 | len75/59 | 0 |
| mwcps2-3.0b50-030527 | 8/9 | len68/59 | 22/56 | len32/30 | len92/53 | len92/84 | len75/59 | 0 |
| mwcps2-3.0b52-030722 | 8/9 | len68/59 | 22/56 | len32/30 | len92/53 | len92/84 | len75/59 | 0 |
| mwcps2-3.0.1b44-030325 | 7/9 | len68/59 | len63/56 | len36/30 | len92/53 | len92/84 | OK | 0 |
| mwcps2-3.0.1b51-030512 | 7/9 | len68/59 | len63/56 | len36/30 | len92/53 | len92/84 | OK | 0 |
| mwcps2-3.0.1b74-030811 | 7/9 | len68/59 | len63/56 | len36/30 | len92/53 | len92/84 | OK | 0 |
| mwcps2-3.0.1b75-030916 | 7/9 | len68/59 | len63/56 | len36/30 | len92/53 | len92/84 | OK | 0 |
| mwcps2-3.0.1b87-031208 | OK | len68/59 | len63/56 | 12/30 | len92/53 | len92/84 | OK | 0 |
| mwcps2-3.0.1b95-040309 | OK | len68/59 | len63/56 | 12/30 | len92/53 | len95/84 | OK | 0 |
| mwcps2-3.0.1b103-040528 | OK | len68/59 | len63/56 | 12/30 | len92/53 | len95/84 | OK | 0 |
| mwcps2-3.0.1b119-040914 | OK | OK | OK | 12/30 | len92/53 | 12/84 | OK | 0 |
| mwcps2-3.0.1b145-050209 | OK | OK | OK | 6/30 | 35/53 | len95/84 | OK | 0 |
| mwcps2-3.0.1b151-050317 | OK | OK | OK | 6/30 | 35/53 | len95/84 | OK | 0 |
| mwcps2-3.0.1b198-051011 | OK | OK | OK | OK | OK | OK | OK | 2 |
| mwcps2-3.0.1b205-051227 | OK | OK | OK | OK | OK | OK | OK | 2 |
| mwcps2-3.0.1b210-060308 | OK | len68/59 | len63/56 | OK | OK | OK | OK | 0 |
| mwcps2-3.0b22-011126 | 8/9 | len71/59 | len67/56 | len32/30 | len92/53 | len78/84 | 31/59 | 0 |
| mwcps2-3.0b22-020123 | 8/9 | len71/59 | len67/56 | len32/30 | len92/53 | len78/84 | 31/59 | 0 |
| mwcps2-3.0b22-020716 | 8/9 | len68/59 | len63/56 | len32/30 | len92/53 | len93/84 | 31/59 | 0 |

## Conclusion
- **Only 3.0.1 b198 and b205 match all seven functions**, at `-O3,p` and `-O4,p` (4 of the 390 rows). Everything else fails at least one function: b119/b145/b151 fail the three new ones (switch/jump table, FP loop, array-search loop), b210 fails two of the original three (extra instructions), older builds fail more.
- **Equivalence groups (all that this evidence supports):**
  - builds {3.0.1 b198, 3.0.1 b205} are indistinguishable on all 7 functions;
  - flags `-O3,p` and `-O4,p` are indistinguishable on all 7 functions;
  - `,p` (inline/peephole) is required: without it every function with a loop, a switch or float code differs in length.
- **Default (decision):** `mwcps2-3.0.1b198-051011` with `-O4,p -sdatathreshold 0 -lang c`, i.e. the earliest build of the group and the conventional PS2 optimisation level. Revisit only if a function later matches under one build or level but not the other. The remaining open split is b198 vs b205 and -O3,p vs -O4,p.
- The `.comment` string "MW MIPS C Compiler (2.4.1.01)" is not the compiler version (2.4 is 28-30 words off on the big functions).

## How the three hard functions were matched (source lessons)
See docs/MATCHING-TIPS.md.

## Caveat
Object-level evidence on seven functions, relocations masked. The scripts/linkcheck.py "ideal link" (docs/BUILD-DESIGN.md) resolves relocations with the original symbol addresses and compares with no masking; it passes for setSceneId, FUN_00329670 and FUN_00130000 only (the others need more symbols mapped).
