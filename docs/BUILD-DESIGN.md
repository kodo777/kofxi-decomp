# Build design notes

Status: mwccgap proven on PS2 for plain functions (below). Jump tables / rodata, whole-binary link and splat integration are NOT done.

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
Command: `scripts/gap.sh BUILD OUT.o IN.c [mwcc flags]` (defaults `-O4,p`; `-sdatathreshold 0 -lang c` always). Test matrix: `python3 -I scripts/gaptest.py [BUILD] [FLAGS]`.
- Assembler: `mips64-linux-gnu-as -march=r5900 -mabi=eabi -G0`. **`-mabi=32` is wrong**: gas expands `sd` into two `sw`. The original needs real `sd`/`sq`/`ld`/`lq` and 64-bit `daddu` moves.
- Generated asm (scripts/asmgen.py) must use **numeric registers** (`$8`): under `-mabi=eabi`, gas reads `$t0` as register 12, objdump o32 names mean 8. It also must be generated with `objdump -M no-aliases` (otherwise `move` assembles as `or` instead of `daddu`, `nop` as is). `FUN_00130000` failed on exactly this until fixed (`daddu t0,zero,zero` vs `daddu t4,zero,zero`).
- Glue: a `macro.inc` with a `glabel` macro, an `include_asm.h` with empty `INCLUDE_ASM`/`INCLUDE_RODATA`, `-i` (not `-I`) for the include path.
- Gotchas: (1) CLI argument order is `c_file o_file`; swapping them makes it treat your source as the output file and **delete it**. (2) It reads stdin when stdin is not a tty and blocks forever; the wrapper passes `</dev/null`. (3) Paths must be absolute for wibo/mwcc.

## Round-trip proof
`scripts/gaptest.py` builds five mixes of {setSceneId, FUN_00329670, FUN_00130000} as C or INCLUDE_ASM, each also built as plain C. Checks:
1. per function, `.text` bytes (unmasked) and relocation records (offset, type, symbol, addend) are identical between the mwccgap object and the plain-C object (`scripts/objcmp.py`);
2. "ideal link": relocations resolved with the original symbol addresses (`calib/symbols.tsv`) and the function bytes compared with the ELF at its address, no masking (`scripts/linkcheck.py`).
Result on mwcps2-3.0.1b198-051011 `-O4,p` and on mwcps2-3.0.1b205-051227 `-O3,p`: all five cases, all three functions identical to plain C and to the original bytes. One cosmetic difference remains in the symbol table: mwccgap objects carry an extra undefined entry for a symbol that the object also defines (e.g. `setSceneId`); this does not affect relocation resolution, but GNU ld/mwld behaviour on a full link is untested.

## Not yet tested (open)
- `.rodata`/jump tables: CW puts a switch table in a 16-byte-aligned `.rodata` section with `R_MIPS_32` relocations against the function (seen in `FUN_0014d580.o`: 0x2C bytes, relocs at +0x20/+0x24/+0x28 ...). mwccgap has code for this (`INCLUDE_RODATA`, rodata in `.s`), but asmgen does not emit it and there is no test.
- Whole-image link (linker script for the single RWX segment at 0x100000, `.sdata` is unused because of `-sdatathreshold 0`), function ordering and 16-byte alignment padding between functions, `mwldps2` vs GNU ld.
- Large asm files, `.data`/`.bss` splitting, strings (rodata splitting is a splat-stage problem).

## Next steps
1. Define splat segments (the "pocket" and "544 functions" reviews are deferred until then).
2. asmgen: emit rodata and jump tables; test with FUN_0014d580.
3. Whole-image link experiment with a handful of functions.
