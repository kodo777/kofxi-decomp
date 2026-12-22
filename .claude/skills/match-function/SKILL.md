---
name: match-function
description: Match the next function from docs/QUEUE.md (or a given address) to byte-identical C with the CodeWarrior PS2 compiler, verify with make verify and objdiff, then commit "match: name (addr)" or record the best attempt and move on. Use for KOF XI matching decompilation work, interactive or headless.
allowed-tools: Read, Edit, Write, Bash(python3 -I scripts/fn.py *), Bash(python3 -I scripts/dis.py *), Bash(make *), Bash(git add *), Bash(git commit *), Bash(git status*), Bash(git diff*), Bash(git log*), Bash(grep *), Bash(ls *)
---

# match-function

Goal: one queue item -> C in `src/` that makes `make verify` print `MATCH` (whole image sha256 identical) and objdiff 100%.
Arguments: optional address (`/match-function 0x1a0660`) and optional attempt limit `N` (default **6** build/diff rounds).
Without an address take the first `todo` row of docs/QUEUE.md.

## Hard rules (they make unattended `claude -p` runs possible)
- Use ONLY the commands in `allowed-tools`: `python3 -I scripts/fn.py ...`, `python3 -I scripts/dis.py`, `make`, `git add <paths>`, `git commit`, `grep`, `ls`, and Read/Edit/Write.
  No `cd` (the working directory is the repo root), no `&&`/`;` chains, no `git checkout --`/`restore`/`reset`/`clean`, no pip/curl/wget/downloads, no `rm`.
  If a step seems to need something else, record the reason in the queue note (`fn.py block`/`fail`) and move on; never ask the user.
- **Keep tool output small** (every turn re-reads the whole conversation): read docs/MWCC-LEARNINGS.md once at the start (short, the
  CodeWarrior patterns); docs/MATCHING-TIPS.md is the evidence archive: grep it for a keyword (`grep -n -i -m 8 volatile docs/MATCHING-TIPS.md`),
  never Read it whole. grep with `-m N` (or `-c`/`-l`), name the files, one pattern family per call; look a prototype up by name
  (`grep -n -m 3 -w FUN_xxxxxxxx include/funcs.h src/symbols.h`). Never Read or cat whole large files (`include/funcs.h`, `src/symbols.h`,
  `docs/LOG.md`, `build/explain/*.txt`): grep them. `fn.py explain` prints one entry per root cause; grep its per-word file for an offset.
- Never edit: `analysis/`, `orig/`, `build/`, `asm/`, `config/splat*.yaml`, `config/symbol_addrs.txt` (generated), `docs/QUEUE.md` (use fn.py), the ELF.
- Edit only: `src/<unit>.c`, `src/symbols.h`, `calib/symbols.tsv`, and one line of `docs/LOG.md` in the match commit. Never `config/gap_pad.tsv`
  (per-unit compiler pad: set only by a human after scripts/padscan.py; batch.sh reverts agent edits).
- Never edit shared docs (`docs/MATCHING-TIPS.md`, `docs/PARKED-GROUPS.md`, `docs/TOOLS.md`, any other `docs/` file). Technique notes go in the row's
  queue note (the `fn.py fail` reason) or, on a match, the LOG line and the commit message; passes collect them into MATCHING-TIPS.md. batch.sh saves
  an uncommitted edit of a shared doc as a patch in `build/stray/` and reverts it.
- Edit files in place with Edit. Put scratch notes and backups in `build/scratch/` (gitignored, exists), written with the Write/Edit tools (not `cat >>` or `echo >`, which are not allowed commands); never create any other file in the repo, and never `*.new`, `*.bak`, `*.tmp` or stray units. batch.sh moves leftovers to `build/stray/` and stops the batch if it has to three items in a row. Use `fn.py start` only with an address copied from the queue row, with its full digits (`0x14aa00`, not `0xaa00`).
- `git add` specific paths only (never `-A`/`.`). Never push, never amend. Commit trailer: `Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>`.
- A match is claimed only after `fn.py check` shows `MATCH: image is byte-identical` AND objdiff `100.0%`; `fn.py done` re-runs `make verify` and refuses otherwise.

## Procedure
1. **Pick**: `python3 -I scripts/fn.py next` (or `info ADDR`). It prints size, queue flags, disassembly, callers. Block rows that cannot be matched from C (see Block below).
   If the row has a `rodataN` flag grep docs/MATCHING-TIPS.md for "rodata" first.
2. **Understand**: read the disassembly. Look at the callees in `src/*.c`, `src/symbols.h`, `calib/symbols.tsv` and `grep -rn FUN_xxxxxxxx src/ docs/` for what is known.
   `fn.py next/info` already prints an m2c draft (`fn.py draft ADDR` to rerun). Start from it, then fix: `&D_xxxx` arguments are function addresses or `extern char s_xxxxxx[]` strings,
   `u8/s32` temps usually become the global's own type, m2c keeps the asm order of loads/stores (see "Scheduling" in MWCC-LEARNINGS.md). Do not install anything.
   CodeWarrior idioms are in docs/MWCC-LEARNINGS.md (read it now if not yet), with evidence in docs/MATCHING-TIPS.md (grep only) (stack frame, `sq`/`lq` of s0, `ld/sd ra`, `move` as `daddu rd,rs,zero`, int vs short globals, etc.).
   **Similar matched functions**: `fn.py info` lists the 3 matched functions whose target code is most similar (scripts/similar.py, opcode sequence
   with registers/immediates stripped). At a score >= 0.45 they are usually the same family (sibling screens, the same helper, the same struct's
   users): read their C first (`python3 -I scripts/fn.py similar 0xADDR --c 2` prints it) and copy their types, struct access, idioms and local
   declaration order; it is byte-identical C from the same compiler. Below 0.4 they are generic look-alikes (marked `(weak)`).
3. **Create the unit**: `python3 -I scripts/fn.py start 0xADDR` (adds the unit to config/cfiles.tsv, writes a stub `src/fun_xxxxxxxx.c`, re-splits; ~15 s).
   Add `--rodata START END` ONLY for a jump table or float/own constants that the compiled C will emit (4-aligned START/END, inside 0x358400-0x4056FF: own exactly your table or templates, never another unit's string head; one .data and one .rodata range). Strings stay in the original rodata:
   declare `extern char s_xxxxxx[];` (add the address to calib/symbols.tsv) and omit `--rodata`. Never pass `--rodata 0 0`.
4. **Write the C** in `src/<unit>.c`. Shared externs/prototypes/globals go in `src/symbols.h`; every NEW global needs its address in `calib/symbols.tsv`
   (`0xADDR<TAB>name`), every renamed function too. `include/task.h` (`Task`, `task_create`) and `include/funcs.h` (one prototype per
   function, generated by scripts/funcs.py) are already included through symbols.h: do not redeclare those functions; when a call needs
   other types, cast at the call (`(int *)g_x`, `(unsigned char)a`). Functions not in funcs.h are declared in the unit as before.
5. **Check**: `python3 -I scripts/fn.py check <unit>`. It builds with the real compiler (gap.sh, CW b198 `-O4,p`), links the whole image, prints the `make verify` result,
   and the objdiff table (`target:` original vs `ours:` per differing instruction).
   - Compile error: fix the C. Treat each check as one attempt; stop after N attempts.
   - Target reloads a global that ours keeps in a register (extra `dsll32/dsra32` sign-extend, missing second `lh`/`lw`): make the global `volatile` in `src/symbols.h` (MATCHING-TIPS.md, "volatile"); run `make verify` since all users change.
   - **Ask the compiler first** (if `tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native` is the diagnostic build, patches/mwcc-diag/README.md):
     `python3 -I scripts/fn.py explain 0xADDR` compiles your src/ copy with the logging compiler and explains the differing words in a few seconds, one entry per root cause with the word offsets it covers (`--full` prints
     every word; the per-word output is also in build/explain/<unit>.txt):
     which delay-slot fill (move or copy, and the target block's predecessor list), label-alignment nop, scheduler pick and tie-break, or register
     choice (which node held the wanted register, and whether it is a variable or a compiler temporary `@NN`). For register swaps,
     `python3 -I scripts/fn.py colorsolve 0xADDR` replays the colouring and names the value that must be created first or whose use count must
     change. Follow what they say before trying levers blind; the rules they rest on are in MWCC-LEARNINGS.md "How b198 decides".
   - Register/ordering differences: try the usual levers (see MWCC-LEARNINGS.md): declaration order of locals, `int` vs `short`/`char`, `if/else` order, `for` vs `while`,
     temporaries, `register`, constant folding order, argument evaluation order, signed vs unsigned compare, putting a call in a condition. A compiler
     temporary that takes your variable's register cannot be fixed by declaration order: make it a variable declared before yours (pad_pollAll 0x1A21D0).
   - Instruction-count differences usually mean a wrong type or a missing/extra local.
6. **On match** (`MATCH` + 100%):
   a. `python3 -I scripts/fn.py done <unit>`  (re-verifies, updates QUEUE.md, prints the new progress line).
   b. If the purpose is now clear, rename with `python3 -I scripts/fn.py rename 0xADDR newName confirmed|likely|guess` (updates `calib/symbols.tsv` addr/name/confidence and every reference in
      src/, nonmatching/, calib/ and the queue), then `fn.py check <unit>` (re-splits) and `fn.py done <unit>` again. Confidence: `confirmed` = a label string, a runtime observation or a name in analysis/notes;
      `likely` = a task/class name or consistent call context; `guess` = inferred from behaviour only. Naming: `scene_*` for scene functions, `<system>_<verb>`; keep `FUN_xxxxxxxx` if unsure
      (placeholders carry confidence `-`). New globals: add `0xADDR<TAB>g_name<TAB>-` (or a real name with a confidence). Note the finding in docs/LOG.md (one line).
   c. Commit: `git add src/<unit>.c src/symbols.h calib/symbols.tsv config/cfiles.tsv config/splat.yaml config/symbol_addrs.txt docs/QUEUE.md docs/LOG.md` (only paths that changed), message
      `match: <name> (0x<ADDR>)`, plus the progress line in the body.
7. **On failure** (N attempts used, or blocked): `python3 -I scripts/fn.py fail <unit> "best NN.N%: what differs and what was tried"` (the batch routes on that percentage, stored in config/queue_pct.tsv; add `--pct NN.N` if the reason has no percentage; it keeps the highest value). It moves the best attempt to
   `nonmatching/<unit>.c`, removes the unit, rebuilds and checks the image is identical again. Commit `git add nonmatching/<unit>.c config/cfiles.tsv config/splat.yaml config/queue_pct.tsv docs/QUEUE.md`
   with message `wip: <name> (0x<ADDR>) best attempt, <short reason>`. Failed code lives only in `nonmatching/` (outside the build: the Makefile compiles `src/*.c` only), so master always passes `make verify`.
   Never leave a half-finished unit in `src/`/`config/cfiles.tsv`; if you must stop, run `fn.py fail`.
8. **Learn**: if something surprising decided the match (a type, a construct, an ordering rule), say it in one sentence with the before/after % in the
   LOG line and the match commit message (on a failure: in the `fn.py fail` reason, which becomes the row's queue note). Do not edit docs/MATCHING-TIPS.md:
   passes read the LOG and queue notes and update it.
9. **Next**: unless an address was given, repeat from step 1 until the batch size asked for is done (default one function).

## Retry mode
A row whose note starts with `retry:` was already tried (best attempt in `nonmatching/<unit>.c`). `fn.py start` seeds `src/<unit>.c` from it, so continue from that code and the note's list of what failed;
try the levers not yet tried. If you end worse than before, `fn.py fail` keeps the better saved attempt. A retry that matches commits the removal of the stale `nonmatching/<unit>.c` together with the match.

## Proven source shapes (check these first)
- Float read-modify-write with a call on the right: one statement, `tbl[(unsigned short)i + K] -= n * rand_unitFloat();`. Do not split into temporaries.
- Float-to-integer conversion: leave it implicit (`unsigned char t = 5.0f * f();`), no explicit casts.
- `lui at` + `addu` with a large constant: the base is a pointer (`char *g; g + 0x200000`).
- **Struct members, not aliases.** Never add a `calib/symbols.tsv` row (or use a splat `D_` label) inside a struct/array global from `include/*.h`: g_sides, g_cam, g_slots, g_charRes, g_challenge, g_stage, g_settings, g_sideWork, g_callQueueA/B, g_practice, g_practiceSaved, g_gameOpts (`python3 -I scripts/fn.py aliascheck` lists them; the ranges are generated from the headers). `fn.py start/check/done` refuse while one exists and print the member to use. Write:
  - `g_cam.scrollX` when your type is the member's type;
  - `(*(short *)&g_cam.scrollX)` when it is not (another signedness, no `volatile`, a float view of an int): this keeps the separate-symbol code;
  - `((T *)&g_x.member)` for an array view, and `(T *)((char *)&g_sides[0].field + i * 0x248)` for a field strided across elements;
  - never `*(T *)((char *)&g_cam + 0x8)` (a constant offset from the base): CW keeps that address in a register and the code changes.
  If the offset is padding, add the member to the header (it is regenerated automatically). docs/MATCHING-TIPS.md "Struct members, not aliases".

## Block (do not spend attempts)
`fn.py skip` is human-only (it refuses without `--human`; never pass it). When a row cannot be matched from C for a concrete reason, run
`fn.py block 0xADDR "reason"` with the evidence (addresses, instructions): the function is really data; it contains asm-only constructs
(`mfc0`, `syscall`, `cache`, VU0 macro mode), `lld/scd` sequences; the row spans several functions (e.g. callbacks reached only through a data
table: name their addresses so the row can be split); or it is SSL/crypto/network library code (CLAUDE.md). A blocked row comes back once the
blocker is fixed. Size or difficulty is not a blocker: attempt the function and `fn.py fail` with the best % (the batch parks it).

## Report
End with: unit, result (matched / failed / blocked), attempts used, the progress line, the commit hash(es).
