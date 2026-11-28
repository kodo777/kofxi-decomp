# Build design notes

Status: mwccgap proven on PS2 for plain functions and for a function with a jump table in `.rodata` (below). Whole-binary link and splat integration are NOT done.

## Two approaches compared

| | mwccgap (https://github.com/mkst/mwccgap) | socom2-decomp (https://github.com/dabdavis/socom2-decomp) |
|---|---|---|
| What I read | the repo, all of its Python source (1,362 lines) and README, then ran it | the README (first 200,000 of 228,368 characters; the last 28 KB are unread) |
| Idea | a C file keeps `INCLUDE_ASM("dir", fn)` lines. Each is compiled as `asm void mwccgap_fn() { nop x N }`, the object is patched with the real GNU-as output, symbols and relocations are transplanted | compile only the functions that are matched; a Python tool (`scdiff.py`/`sccheck.py`) compiles with wibo + mwccps2 and scores every function against the disc image; `src/MATCHED.txt` is a baseline that fails on regression |
| Unmatched code | stays in the build as real asm, so a link of the whole binary is possible at any time | not built. The README says the image is checked per function and per variable, and mwldps2 "keeps object order" |
| Assembly in C | none needed; asm lives in `.s` files | hand-written VU0 code is written as CodeWarrior `asm void f(...) { ... }` functions (documented as matching exactly, delay slots included); `asm volatile { }` inside C |
| Build system | plain tool called per C file (works under make/ninja); needs GNU as for the target | custom Python scripts, no splat/INCLUDE_ASM seen in what I read |
| Compiler | any CW with a driver exe (`--mwcc-path`), tested by the author on PSP | CW PS2 3.0b52/3.0b50 (their claim); flags: `-O4,p`, `-sdatathreshold 0`, `-inline ...`, `-enum min`, `-gccinc` |
| Notable details | function alignment, `.rodata` per symbol (alignment forced to 4), `@`/`$` symbol renaming, `__sinit_` fixups | every CW function starts on a 16-byte boundary padded with zero words; switch tables are matched by target, string literals by text |

Takeaway: the two are not alternatives. socom2's approach (per-function scoring, no INCLUDE_ASM) is what `scripts/calibrate.py` and `scripts/linkcheck.py` already do, and is the right matching loop. mwccgap is the right tool for the final link, where the unmatched functions have to be present for a byte-identical image. I recommend using both: per-function checks during matching, mwccgap-based build for whole-binary checks.

## mwccgap on PS2: what had to change (verified)
Command: `scripts/gap.sh BUILD IN.c OUT.o [mwcc flags]` (argument order changed to mwccgap's own on 2026-10-28; see "Wrapper" below) (defaults `-O4,p`; `-sdatathreshold 0 -lang c` always). Test matrix: `python3 -I scripts/gaptest.py [BUILD] [FLAGS]`.
- Assembler: `mips64-linux-gnu-as -march=r5900 -mabi=o64 -G0` (o64 = 64-bit GPRs with o32 register names; the first rounds used `eabi`, which also works but renames `$t4..$t7`, see below). **`-mabi=32` is wrong**: gas expands `sd` into two `sw`. The original needs real `sd`/`sq`/`ld`/`lq` and 64-bit `daddu` moves.
- Generated asm (scripts/asmgen.py) must use **numeric registers** (`$8`): under `-mabi=eabi`/`n32`, gas reads `$t0` as register 12 (with `o64`, as in the splat build, names and numbers agree, but numeric registers cost nothing), objdump o32 names mean 8. It also must be generated with `objdump -M no-aliases` (otherwise `move` assembles as `or` instead of `daddu`, `nop` as is). `FUN_00130000` failed on exactly this until fixed (`daddu t0,zero,zero` vs `daddu t4,zero,zero`).
- Glue: a `macro.inc` with a `glabel` macro, an `include_asm.h` with empty `INCLUDE_ASM`/`INCLUDE_RODATA`, `-i` (not `-I`) for the include path.
- Gotchas: (1) CLI argument order is `c_file o_file`; swapping them makes it treat your source as the output file and **delete it**. (2) It reads stdin when stdin is not a tty and blocks forever; the wrapper passes `</dev/null`. (3) Paths must be absolute for wibo/mwcc.

## Round-trip proof
`scripts/gaptest.py` builds five mixes of {setSceneId, FUN_00329670, FUN_00130000} as C or INCLUDE_ASM, each also built as plain C. Checks:
1. per function, `.text` bytes (unmasked) and relocation records (offset, type, symbol, addend) are identical between the mwccgap object and the plain-C object (`scripts/objcmp.py`);
2. "ideal link": relocations resolved with the original symbol addresses (`calib/symbols.tsv`) and the function bytes compared with the ELF at its address, no masking (`scripts/linkcheck.py`).
Result on mwcps2-3.0.1b198-051011 `-O4,p` and on mwcps2-3.0.1b205-051227 `-O3,p`: all five cases, all three functions identical to plain C and to the original bytes. One cosmetic difference remains in the symbol table: mwccgap objects carry an extra undefined entry for a symbol that the object also defines (e.g. `setSceneId`); this does not affect relocation resolution, but GNU ld/mwld behaviour on a full link is untested.

## Jump table / rodata (verified)
`FUN_0014d580` (11-case switch) as `INCLUDE_ASM` with its table as a `.rodata` symbol (`scripts/asmgen.py ... --jumptable 0x3dcf90:11`; `macro.inc` gained `dlabel`; table lines must look like `/* 0000 */ .word .L_...` because mwccgap counts rodata bytes by matching ` .word `). On b198 `-O4,p`, both the asm build and the plain-C build pass the unmasked ideal link: function 212 bytes @0x14d580 and table 44 bytes @0x3dcf90 identical to the ELF (`scripts/linkcheck.py --rodata 0x3dcf90`, `scripts/gaptest.py` cases `sw-asm`, `sw-c`). The asm object defines `jtbl_3dcf90` (global, object, 0x2C bytes) where the C object has a local `@39`; the linker sees the same bytes.

## Wrapper
`scripts/gap.sh BUILD IN.c OUT.o [flags]` refuses: input that is not an existing `*.c`; output ending in `.c .h .s .S .asm .inc .py .sh .yaml .md`; input == output; an existing output that is not an ELF object; an unknown build id. It redirects stdin from /dev/null and bounds the run with `timeout` (300 s, `GAP_TIMEOUT`). Tested: swapped arguments exit 2 without touching the source.

## Whole-image rebuild with splat (verified)
`make split && make && make verify` (Makefile, config/splat.yaml; splat64 0.50.1 with `compiler: MWCCPS2`, `platform: ps2`).
1. **All-asm baseline** (commit f300de7): segments sdk, game1, libs, game2 (asm), data 0x358400-0x4056FF, bss, plus the 0x100-byte ELF header and 0x1D8-byte trailer as `bin` (extracted by splat from the original). Linked with splat's ld script, `objcopy -O binary`: **sha256 identical to the original ELF**. Only 20 instructions needed help (`lld`, `sc`, `scd`, `swc2`, `ldc1` found where data sits inside code), patched to `.word` by `scripts/fix_asm.py`; no silent encoding differences at all (no pseudo-op or `%hi/%lo` mismatches).
2. **C swapped in** for `setSceneId` (0x1A0530), `FUN_00329670` (0x329670) and `FUN_0014d580` (0x14D580, with its 44-byte jump table at 0x3DCF90): `src/*.c` compiled with b198 `-O4,p -sdatathreshold 0` through `scripts/gap.sh`, placed by splat's `c` subsegments. **sha256 identical again.** A deliberate change of one constant in `set_scene_id.c` makes `make verify` fail (first diff at the expected offset), so the check is sensitive.

What this covered, and what we learned about it:
- **Alignment/ordering**: every object `.text` is 16-byte aligned (CW and GNU as), so a segment boundary must be a 16-byte-aligned function start; a boundary at 0x1A81E8 inserted 8 padding bytes and shifted the image. The padding after a C function (e.g. 12 zero bytes after `setSceneId`) is produced by the linker fill and equals the original's zeros, so the C subsegment is [function start, next function start).
- **INCLUDE_ASM in the real link**: temporarily replacing all three C files by `INCLUDE_ASM(...)` stubs (asm from `scripts/asmgen.py`, including the jump table) also gives a byte-identical image. 
- **ABI flags**: CW objects (ABI none) and GNU o64 objects link together with `ld -m elf32ltsmip --no-check-sections`. `--no-check-sections` is needed because splat's trailer section has a VMA that overlaps the bss VMA (file layout vs memory layout). `-T build/undefined_syms_auto.txt -T build/undefined_funcs_auto.txt` supply splat's guessed symbols (`D_FFFF`, ...).
- **rodata**: splat's `rodata` segment type is not byte-safe here (`.align 2` and `.asciz` padding changed the size by 0x120). The region is split by an estimated boundary (docs/DATA-LAYOUT.md): `.data` (asm `.word`) first, then `.rodata` as `rodatabin` (raw bytes `.incbin`'d into `.rodata`), with splat `section_order` set to `.text .data .rodata .bss`. The C objects' real `.rodata` (jump table of `FUN_0014d580`) is placed at 0x3DCF90 between two `rodatabin` pieces; the earlier trick of renaming it to `.data` is gone.
- **Symbols**: names in `config/symbol_addrs.txt` come from `calib/symbols.tsv` (generated by `scripts/gen_symbol_addrs.py`), so the asm and C use the same names (`setSceneId`, `scene_setNext`, `g_prevSceneId`, ...). All referenced globals were already defined by splat's bss/undefined-symbol output; no extra linker script was needed.
- **Provenance**: ELF header and trailer (section header table, `.comment`, `.reginfo`) are copied from the original, not rebuilt. The text and data are rebuilt from asm/C.

## Duplicate-symbol case in the real link (verified)
`scripts/duptest.py`: `src/scene_next.c` holds three adjacent functions, A `scene_setNext` (0x156340), B `FUN_00156350` (calls C then A), C `FUN_00156380`. All eight C/INCLUDE_ASM mixes (ccc, cca, aca, cac, aaa, aac, caa, acc) were linked into the full image and **all give the byte-identical ELF**. Where a C function calls an `INCLUDE_ASM` function defined in the same file (cca, aca, acc), `nm` shows the asm function twice in the object (once defined, once undefined); the GNU linker resolves it with no warning. The reverse direction (asm calling a C function in the same file: cac, aac, caa) produces no duplicate entry and also links correctly. The asm for these came from splat's own `asm/nonmatchings/scene_next/*.s` (macro.inc from splat; `gap.sh` uses `include/macro.inc` when present). `mwldps2` was not tried.

## Progress and objdiff
- `make progress` (scripts/progress.py): **the tracked number.** Game set = functions the classifier labels `game` (2,751 functions, 878,912 bytes, docs/CLASSIFICATION.md). A function counts as matched only if it is defined in C in `src/<unit>.c` (not `INCLUDE_ASM`) **and** its address range in the rebuilt `build/slps.bin` is byte-identical to the original. Bytes are measured to the next function start (padding included), the same measure as the total. Current: **6 / 2751 functions, 592 / 878,912 bytes (0.07%)**. Breaking a constant in a C file drops it to 5 / 544 and prints a note; restoring brings it back.
- `make objdiff-targets` (scripts/gen_target_objs.py, scripts/gen_objdiff.py): runs splat once more in `build/target_work/` with an empty `src/` so it writes per-function asm for each C unit, assembles that into `build/target/<unit>.o` (the original code, same symbol names, helper `*.NON_MATCHING` symbols stripped) and writes `objdiff.json` (target = those objects, base = `build/src/<unit>.c.o`, progress category `game`). **Not validated with objdiff itself**: it is not installed and CLAUDE.md says to ask before downloading tools. objdiff's MIPS support may not decode R5900-only instructions (`sq`, `lq`, MMI), which appear in function prologues here.

## String literals: `readonly_strings` (verified 2026-11-28, docs/FILE-SPLITS.md)
- **Default:** CW 3.0.1 b198 puts each C string literal in its own `.data` section.
- **The original:** strings sit in the data region interleaved with switch tables (`.rodata`), in function order: for example table 0x3DC590 (0x1322C0), the strings of 0x1346C0..0x134850, then table 0x3DC5F0 (0x134C5C). A `.data` string pool could not interleave with `.rodata` like that.
- **With `#pragma readonly_strings on`:** literals go to `.rodata`, one section per string, deduplicated inside the file, in order of first use, 8-aligned, or 16-aligned when longer than 16 bytes. The merged files reproduce the original pools byte for byte.
- **Likely a project-wide original setting:** a command-line option (`-str readonly` or similar) rather than a per-file pragma.
- **Build default (adopted 2026-11-28):** `#pragma readonly_strings on` at the top of `src/symbols.h`, which every unit includes. A clean rebuild of all 2707 units is byte-identical. `-str readonly` on the command line is not used: any extra mwcc argument (even a no-op `-str reuse`) shifts register allocation in fun_00159a70 (12 bytes), the same layout sensitivity as gap.sh's environment pad. One-function units still use `extern char s_xxxxxx[]` (MATCHING-TIPS); merged files that own their strings use literals.

## Not yet tested (open)
- `mwldps2` vs GNU ld, CW-specific sections (`.sdata`, `.sbss`, `.ctor`) in objects of other functions; string literals in C: done, see `readonly_strings` above.
- Several rodata symbols per function (strings, float constants), `.data`/`.bss` splitting; rodata splitting is a splat-stage problem.
- Large asm files and functions whose tables are shared between functions.

## Next steps
1. Finer per-file splits; then the deferred pocket and 544-function reviews (segment boundaries now exist).
2. Find the rodata/data boundary and split them.
3. A function with strings/float constants in C, and one via INCLUDE_ASM in the real link.
