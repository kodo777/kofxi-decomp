# Contributing

Draft (2026-12-16); setup is in README.md. The goal of every change is the same: C that the original compiler (CodeWarrior PS2
3.0.1 b198, `-O4,p`) turns into the game's exact bytes, with `make verify` printing `MATCH: image is byte-identical`.

## What is left
`make status` (or `python3 -I scripts/fn.py parked` / `fn.py deferred`) lists the open functions. Every queued function
has been attempted at least once, so each open row comes with:
- a **best attempt** in `nonmatching/<unit>.c` whose header comment gives the best match % so far and what still differs;
- a **note** in its `docs/QUEUE.md` row: earlier tries, and since 2026-12-14 an `[explain ...]` line saying what the compiler did
  differently (delay slot, scheduler order, register colouring, ...);
- a **cause group** in `docs/PARKED.tsv` (column `group`), with the known techniques for that group in `docs/PARKED-GROUPS.md`.

Rows near 100% (`docs/PARKED.tsv`, `best_pct`) are the best place to start.

## Matching one function
```sh
python3 -I scripts/fn.py info 0xADDR     # the queue row (with its note), disassembly, callers, m2c draft
python3 -I scripts/fn.py start 0xADDR    # creates src/<unit>.c (seeded from nonmatching/ when there is an attempt) and re-splits
# edit src/<unit>.c
python3 -I scripts/fn.py check <unit>    # compiles with the real compiler, links the image, make verify + per-instruction diff
python3 -I scripts/fn.py done <unit>     # only after MATCH: re-verifies and marks the row matched
```
Commit with `git add` on the files that changed (the unit, `src/symbols.h`, `calib/symbols.tsv`, `config/cfiles.tsv`,
`config/splat.yaml`, `config/symbol_addrs.txt`, `docs/QUEUE.md`) and the message `match: <name> (0xADDR)`.

If you stop without a match, run `python3 -I scripts/fn.py fail <unit> "best NN.N%: what differs, what you tried"`: it moves your
attempt back to `nonmatching/`, keeps the higher %, and leaves the build byte-identical. Commit it as
`wip: <name> (0xADDR) best attempt, <short reason>` if it is better than the one there. Never leave a unit in `src/` that does not
match: master must always pass `make verify`.

## Finding what differs
- **docs/MATCHING-TIPS.md**: CodeWarrior idioms and the rules that decided earlier matches (declaration order, types, pragmas,
  struct members, delay slots, register colouring). Read the section for your difference before trying things blind.
- **The diagnostic compiler (optional, recommended).** A native build of the decompiled b198 back end that logs its decisions
  (`patches/mwcc-diag/README.md` has the build steps). With it, `python3 -I scripts/fn.py explain 0xADDR` explains every
  differing word of your attempt in seconds, and `python3 -I scripts/fn.py colorsolve 0xADDR` tells you for a register swap
  which value must be created first or whose use count must change. Its object files are byte-identical to the original
  compiler's (`scripts/nativecheck.py`).
- **decomp-permuter** for register-only differences near 100% (docs/TOOLS.md "decomp-permuter").
- `scripts/dis.py` and `objdiff` for side-by-side views (docs/TOOLS.md).

## Rules
- Every claimed match is checked by `make verify` (the whole image) and `fn.py check`, never by eye.
- Never commit the game executable, disc images, extracted assets, compilers or generated asm/bin (`.gitignore`; the optional
  pre-commit hook in `scripts/hooks/` refuses them).
- Shared declarations go in `src/symbols.h` / `include/`; a new global needs its address in `calib/symbols.tsv`. A global inside a
  struct or array of `include/*.h` is written as the member, not as a separate symbol (MATCHING-TIPS.md "Struct members, not aliases").
- One function per `match:` commit; say in the commit body what decided the match if it was not obvious, so it can go into the tips.
- Several open rows are also worked on by an automated nightly batch: mention the address in your pull request or issue so work
  is not done twice.

## With Claude Code
The repository includes a `match-function` skill and `matcher`/`analyst` agents (`.claude/`) that follow this workflow; the
nightly batch (`scripts/batch.sh`, docs/TOOLS.md) drives the same commands unattended.
