WIP, below needs to be edited so it's not slop.

# KOF XI matching decompilation

A matching decompilation of *The King of Fighters XI* for the PlayStation 2 (`SLPS_256.60`, NTSC-J, VER 1.03): C source that
compiles with the original Metrowerks CodeWarrior PS2 compiler into code byte-identical to the game's executable. Functions not yet
matched stay as assembly split from your copy of the executable, so the rebuilt image always equals the original.

**Not included:** the game executable, disc image or any extracted data, and the CodeWarrior compiler. You need your own copy of
the game and the compiler; the build reads both from local paths that git ignores.

## Requirements
- Linux x86_64 with 32-bit support (wibo runs the Windows compiler), Python 3.11+, `make`
- GNU binutils for MIPS: `mips64-linux-gnu-as`, `-ld`, `-objcopy`, `-objdump` (e.g. Fedora `binutils-mips64-linux-gnu`,
  Debian/Ubuntu `binutils-mips64-linux-gnuabi64` with the tools linked or aliased to the `mips64-linux-gnu-` prefix)

## Setup
1. **The executable.** Copy `SLPS_256.60` from your disc to `orig/` (or symlink it there):

   ```sh
   mkdir -p orig && cp /path/to/SLPS_256.60 orig/SLPS_256.60
   sha1sum orig/SLPS_256.60   # 5b40279f5de311847c5df352022dbb045d3ddd9c (VER 1.03)
   ```

   Another location works with `make ORIG=/path/to/SLPS_256.60 ...` (the scripts read `$ORIG` too), but `orig/` is simplest.
   splat checks the sha1 above and refuses other versions.

2. **The compiler.** Unpack CodeWarrior PS2 3.0.1 build 198 so that
   `tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.exe` exists (the decomp.me compilers archive
   `mwcps2-3.0.1b198-051011.tar.gz` from github.com/decompme/compilers has this layout; checksums in docs/TOOLS.md).

3. **wibo** (runs the Windows compiler on Linux): wibo 1.2.0 `wibo-i686` from github.com/decompals/wibo releases, installed as
   `tools/bin/wibo` and made executable (sha256 in docs/TOOLS.md).

4. **mwccgap** (compiles C files that still contain `INCLUDE_ASM` functions), plus the local patch:

   ```sh
   git clone https://github.com/mkst/mwccgap.git tools/mwccgap
   git -C tools/mwccgap checkout 147598b
   git -C tools/mwccgap apply ../../patches/mwccgap-brokenpipe.patch
   ```

5. **splat** and its Python dependencies, in `.venv/`:

   ```sh
   python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
   ```

6. Optional: `ln -sf ../../scripts/hooks/pre-commit .git/hooks/pre-commit` (refuses commits of the ELF, compilers or generated asm).

## Build

```sh
make split     # splat: asm/, assets/, build/slps.ld from orig/SLPS_256.60
make verify    # build and compare: "MATCH: image is byte-identical"
```

`make -j$(nproc) verify` builds in parallel. `make progress` reports matched game functions and bytes.

## Layout
- `src/` matched C, one unit per function or merged file; `src/symbols.h` and `include/` hold the shared declarations and structs
- `nonmatching/` best attempts at functions that do not match yet (not built)
- `config/` splat config (`splat.base.yaml` -> generated `splat.yaml`), symbol addresses and the function-start lists
- `scripts/` build and workflow tools (docs/TOOLS.md), `docs/` notes, queue and log
- Ignored local paths: `orig/` (the executable), `tools/` (compiler, wibo, mwccgap), `asm/`, `assets/`, `build/`, and
  `analysis/` (the author's private notes; the build does not need it)
