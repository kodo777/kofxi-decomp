# Tools

Downloaded 2026-10-28 with the user's permission. Binaries live in `tools/` (git-ignored).

## wibo
- decompals/wibo 1.2.0, `wibo-i686` (Linux i686 static): https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686
- sha256 `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304`, installed as `tools/bin/wibo`.
- No missing-DLL failures with any compiler below; `wibo_dlls`/msvcrt was not fetched.

## Python venv
- `.venv`: rabbitizer 1.16.2, spimdisasm 1.42.4 (not used yet).
- Disassembler: `mips64-linux-gnu-objdump -EL -m mips:5900` (system binutils), wrapped by `scripts/dis.py`.

## CodeWarrior PS2 compilers
Source list: github.com/decompme/compilers `values.yaml`. Archive sha256 is of the downloaded file; the version is what the compiler prints.

| id | URL | compiler exe | reported version | archive sha256 |
|---|---|---|---|---|
| mwcps2-2.3-991202 | https://github.com/decompme/compilers/releases/download/compilers/ps2_compilers.tar.xz | mwccmips.exe | 2.3 | `f337a65a4fbab5cf0e335efe266dcbc7cf69b19c665c6b3a8924736df151a02a` |
| mwcps2-2.3.3-000906 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.3.3-000906.tar.gz | mwccps2.exe | 2.3.3 () | `c2a4e463f8f7b324350d6bfb26d6daed83f4d5cb46df8b20dcfec8617b22ad5d` |
| mwcps2-2.4-001213 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.4-001213.tar.gz | mwccps2.exe | 2.4 (Engineering Build 0017) | `0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e` |
| mwcps2-3.0-011126 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0-011126.tar.gz | mwccps2.exe | 3.0 | `b83fef398fd765aaeb48576dae0fa0751bf9c1496036d0d878e7a2a0e71c2a7f` |
| mwcps2-3.0.1-020123 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1-020123.tar.gz | mwccps2.exe | 3.0.1 | `72d823d85943c92ca13378e93d56ac1870298ccbfda0ef8a2efb9650692e968c` |
| mwcps2-3.0.3-020716 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.3-020716.tar.gz | mwccps2.exe | 3.0.3 | `63f89baae691403294724178efbcfc9e1b9ac48151536b6a321b17eb8f9970e5` |
| mwcps2-3.0b22-020926 | https://github.com/decompme/compilers/releases/download/compilers/ps2_compilers.tar.xz | mwccps2.exe | 3.0 build 22 | `f337a65a4fbab5cf0e335efe266dcbc7cf69b19c665c6b3a8924736df151a02a` |
| mwcps2-3.0b38-030307 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0b38-030307.tar.gz | mwccps2.exe | 3.0 build 38 | `db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276` |
| mwcps2-3.0b50-030527 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0b50-030527.tar.gz | mwccps2.exe | 3.0 build 50 | `74afc8c7cc13d129d3da205ebaed749a3f5eb789a321c7a669709f11d3d7c653` |
| mwcps2-3.0b52-030722 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0b52-030722.tar.gz | mwccps2.exe | 3.0 build 52 | `5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5` |
| mwcps2-3.0.1b44-030325 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b44-030325.tar.gz | mwccps2.exe | 3.0.1 build 44 | `90d99e3e6272369215b317548fe2626694aa1ead57cec0251f7343d266d9b0ed` |
| mwcps2-3.0.1b51-030512 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b51-030512.tar.gz | mwccps2.exe | 3.0.1 build 51 | `985fce55737848ce46c145cd357df247a3cd12d1c944d8cc325cfe46cde5a124` |
| mwcps2-3.0.1b74-030811 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b74-030811.tar.gz | mwccps2.exe | 3.0.1 build 74 | `5c14bea69f68cf46498a4eab3e18ea89aff289e6e12c613c55ff2d05b06dd23c` |
| mwcps2-3.0.1b75-030916 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b75-030916.tar.gz | mwccps2.exe | 3.0.1 build 75 | `f665dc6ce76f3551097a87cd1c36672d93cd23b10021ca412fbd23d38e3444d8` |
| mwcps2-3.0.1b87-031208 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b87-031208.tar.gz | mwccps2.exe | 3.0.1 build 87 | `3718581319518c9a3cece4ded2951a5e7828123c069c9bbc4d854e8b1c46b718` |
| mwcps2-3.0.1b95-040309 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b95-040309.tar.gz | mwccps2.exe | 3.0.1 build 95 | `6f9357a1e74b48e43466c8bcb7af9b1b3d69fa870eb9b37269708cd579351bbc` |
| mwcps2-3.0.1b103-040528 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b103-040528.tar.gz | mwccps2.exe | 3.0.1 build 103 | `a6db36760445e18da840bda70f3e7b97dc563ba421d13651c121e8867013c0c9` |
| mwcps2-3.0.1b119-040914 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b119-040914.tar.gz | mwccps2.exe | 3.0.1 build 119 | `5c6984d5d52f21b62b6bc9161749bde7bb14e136fbee41f0f4df7fcee7b06c13` |
| mwcps2-3.0.1b145-050209 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b145-050209.tar.gz | mwccps2.exe | 3.0.1 build 145 | `d021f7d02ab63da770c13dc246637276141321ca08221ee2333a7acadf82482b` |
| mwcps2-3.0.1b151-050317 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b151-050317.tar.gz | mwccps2.exe | 3.0.1 build 151 | `5050a211954f0828cf1c0f56333943407d20f7e85bc68b23e3c539bb5d8ee947` |
| mwcps2-3.0.1b198-051011 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b198-051011.tar.gz | mwccps2.exe | 3.0.1 build 198 | `436af8060249e7ea0aa2dfa98a86b4667ee3716b3384cca577c52c5b68e4934a` |
| mwcps2-3.0.1b205-051227 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b205-051227.tar.gz | mwccps2.exe | 3.0.1 build 205 | `456cdfc1894f20bcaecc627ff674222888f093c3ec37c91e4f0fe6baae3b5a9d` |
| mwcps2-3.0.1b210-060308 | https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0.1b210-060308.tar.gz | mwccps2.exe | 3.0.1 build 210 | `456746b70862a744a0be75585a4e163a142111843661cbb7e483230dd85502c5` |

`mwcps2-2.3-991202` and `mwcps2-3.0b22-020926` share `ps2_compilers.tar.xz` (sha256 `f337a65a4fbab5cf0e335efe266dcbc7cf69b19c665c6b3a8924736df151a02a`) in values.yaml. The same archive holds three more mwcps2 builds, extracted as well:

| id | compiler exe | reported version |
|---|---|---|
| mwcps2-3.0b22-011126 | mwccps2.exe | 3.0 |
| mwcps2-3.0b22-020123 | mwccps2.exe | 3.0.1 |
| mwcps2-3.0b22-020716 | mwccps2.exe | 3.0.3 |

## mwccgap
- https://github.com/mkst/mwccgap, shallow clone of commit `147598b36b198f267e80adbe04dd5804d070dbb3` (2026-06-21, "fix alignment calculation from sh_addralign (#42)") in `tools/mwccgap/` (git-ignored).
- Cloned because you asked me to prove the PS2 round-trip. I read all of its Python source before running it (it compiles, assembles and rewrites ELF objects; no network access). Wrapper: `scripts/gap.sh`.

## splat
- `splat64[mips]` 0.50.1 in `.venv` (pulls spimdisasm 1.42.4, rabbitizer 1.16.2, n64img, crunch64, ...). Installed 2026-10-28 for the skeleton step you asked for. Compiler setting `MWCCPS2`, platform `ps2` (EABI64 in spimdisasm).
- GNU as/ld/objcopy: binutils `mips64-linux-gnu-*` (system). Assembler flags `-EL -march=r5900 -mabi=o64 -G0`; link with `-m elf32ltsmip --no-check-sections`.

## objdiff-cli 3.8.3 (downloaded with the user's permission, 2026-10-29)
- URL: https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64
- sha256: e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008
- Installed at `tools/bin/objdiff-cli` (gitignored; copy kept in `tools/dl/objdiff/`).
- Usage: `tools/bin/objdiff-cli diff -1 build/target/<unit>.o -2 build/src/<unit>.c.o -o - --format json <symbol>`
  (one-shot JSON; per-symbol `match_percent`, per-instruction `formatted`/`diff_kind`).
- Validation of `objdiff.json` and the target objects: both ends of `chara_switch` read 100% on `FUN_0014d580`.
- R5900: a hand-assembled object with `lq sq pnor mfhi1 madd(3-op) mult(3-op) paddw mtsa div1` was
  decoded identically to `mips64-linux-gnu-objdump -m mips:5900`. R5900 MMI/128-bit ops are supported.
- Known cosmetic diff: `.rodata` of `chara_switch` shows 97.7% because the target object includes the 4 bytes
  of alignment padding after the 44-byte jump table (splat segments are 16-aligned). Functions are unaffected.

## m2c (installed with the user's permission, 2026-10-29)
- Source: https://github.com/matt-kempster/m2c at commit c632946b8cfbe8fce442b522dba92dfa72f1f317, installed into `.venv` with
  `.venv/bin/pip install "git+https://github.com/matt-kempster/m2c.git@c632946b..."` (pip reports version 0.1.0). Entry point `.venv/bin/m2c`.
- **Pitfall:** the PyPI package named `m2c` (0.4.7, by someone else) is an unrelated project. It was installed by mistake first, then removed together with
  the dependencies it pulled in (psutil, pyyaml, watchdog). Removing pyyaml broke splat, which needs it; pyyaml was reinstalled and `make split` + `make verify` re-checked. Never `pip install m2c`.
- Use: `python3 -I scripts/fn.py draft ADDR` (also printed by `fn.py next/info`). It writes `build/draft/<name>.s` (scripts/asmgen.py `--auto`, registers as names) and runs
  `m2c -t mipsel-gcc-c --globals none`. R5900 `sq/lq/sd/ld` of s0/ra are handled. Output is a starting point: types are guesses (`u8`, `&D_xxxx` for function pointers) and never match CodeWarrior as is.

## decomp-permuter (regalloc near-misses)
- Setup (done once, approved): `git clone https://github.com/simonlindholm/decomp-permuter tools/dl/permuter/src`; `python3 -m venv tools/dl/permuter/venv && tools/dl/permuter/venv/bin/pip install toml pyyaml`. Patched `src/src/objdump.py`: `-m mips:5900` and `mips64-linux-gnu-objdump` first in the list (little-endian R5900). tools/dl is gitignored.
- `scripts/permute_setup.py FUN_x unit` builds build/permuter/FUN_x (gcc -E base.c, target.o from build/target/, compile.sh = wibo + b198 -O4,p). Verified: base score 275 for FUN_0019ffc0.
- `make status` / `progress.py --ro` reports a permuter-only phase (overnight.sh past the cap or kofxi-permute: the unit, permute_only.sh, its deadline from the workers' environment, what they hold) instead of "no batch running".
- `scripts/permute_all.sh [hours] [jobs]` is the worker: it pops build/permuter_queue.tsv (register-only batch failures, `hours` each, summary in build/permuter/summary.txt). Score-0 outputs are ported and verified by batch.sh pre-flight (permport.py below). A line whose function has matched since it was queued (src/<unit>.c, no nonmatching/<unit>.c: stale lines from the PR replays, 0x14AB80, 0x196750, 0x347AA0, 0x167020) is skipped with `skipped: already matched` in the summary instead of failing setup on gcc -E.
- **Parked-permuter tier.** Under the nightly unit only (overnight.sh exports KOFXI_NIGHTLY=1; a one-off `batch.sh` starts no worker and leaves routed rows in the queue file), batch.sh pre-flight starts the worker if it is not running (PERM_H 2 h per queued item, PERM_JOBS 3 jobs, one worker at most). When the queue is empty and the nightly unit kofxi-batch is active, it takes the next parked row from `scripts/parked_perm.py` and gives it a first turn of PERM_PARKED_H hours (default 0.5 since 2026-12-07, was 3; 0 disables), at nice 10 with the same job count. Once every candidate has had its first turn, rows whose turn lowered the permuter score without reaching 0 (base > best > 0) get one second turn of PERM_PARKED_H2 hours (default 2; 0: none), seeded from their best output, by best score ascending (`parked_perm.py --list` shows them as `turn 2`). Both are environment settings, passed into the units by nightly.sh when set (`PERM_PARKED_H=0.25 PERM_PARKED_H2=1 make nightly-start` or `make permute-start`). Every finished run adds a row to build/permuter/runs.tsv (start, end, seconds, tier, turn, hour cap, jobs, base, best; a run cut off by a stop is not recorded); `python3 -I scripts/permstats.py [--since DATE]` prints runs, hours, score-0 finds, finds per hour, improved-without-match and median minutes to a find per setting, plus a rough baseline from summary.txt for the runs before runs.tsv. The queue is re-checked before each parked item, so batch routes go first, except that after every PARK_EVERY (default 2; 0: never) queue items in a row the worker takes one parked item first if there is one (2026-12-23: from 12-16 on, 5-9 rows routed each night at 2 h each kept the queue from ever emptying, and the parked tier had no turn for 12 days). A finished queue run (runs.tsv, tier queue) counts as the row's first turn (it was routed, ran PERM_H hours and lost), so a row that improved there is due its second turn (0x18E400 and 0x330970: queue runs 225 -> 30 and 245 -> 10 on 12-15, then listed as untried behind every newer row); rows still in the queue are no parked candidates. Candidates are the register-only parked rows (diffkind), then group F (loop / register allocation) listed in `config/parked_perm.tsv`, each by best % descending; `python3 -I scripts/parked_perm.py --list` shows them. A row run in this tier is recorded in build/permuter/parked_tried.tsv (`best N (Hh)`, `base N`, `turn 1|2`; records from before turns count as done) and not run again after its turns (delete its lines to retry); the best earlier output is used as the seed (build/permuter_seeds/). Parked-tier losses are not written to park_pending.tsv. The worker dies with the nightly unit, so an item cut off at the end of the night is not recorded and runs again next time. permute_setup.py and permport.py resolve renamed functions (FUN_x work dir, real symbol via calib/symbols.tsv).

## Pre-flight bookkeeping commit
batch.sh pre-flight commits what it (or the interrupted attempt it recovers) leaves behind: docs/QUEUE.md, config/queue_pct.tsv, nonmatching/*.c and the symbol declarations calib/symbols.tsv, config/symbol_addrs.txt, src/symbols.h, but only if `make verify` still MATCHes and nothing else is dirty. Anything else (src/*.c, strays) is not committed and the clean-tree check exits 3. `scripts/progress.py` counts one-line functions (`int f(void) { return 0; }`) as matched, so the headline equals the queue's matched count.

## PERM regions (2026-12-24)
A parked attempt can confine the permuter to the statements that hold its remaining difference: `#include "perm.h"` and
`PERM_RANDOMIZE( ... )` around complete statements in nonmatching/<unit>.c (decomp-permuter: with a PERM macro present it
randomizes only inside the marked regions; several regions are allowed; no preprocessor lines inside one). include/perm.h makes
the mark the identity for every compiler that builds the attempt (CodeWarrior via fn.py/gap.sh: variadic macros work in b198;
the port; fnstat), so fn.py check scores the marked file exactly as before. scripts/permute_setup.py preprocesses with
`-DPERM_KEEP` so the marks reach base.c, and does not use a seed for a marked attempt (a seed is a whole-function output with no
marks); scripts/permport.py strips the marks and the include from a ported result (scripts/permregions.py: has_marks, strip,
`--test`). A matched src/ unit carries no marks. Test: `scripts/test-perm-regions.sh` (throwaway worktree: the marked attempt
compiles to the same code, base.c keeps the mark, the seed is ignored, a score-0 port commits with no mark left).
Both scripts now preprocess with `-D__MWERKS__` (the CodeWarrior side of include/port.h and ee_hw.h; before, an attempt using
PORT_ONLY/PORT_UNINIT got port.h's host declarations in base.c and the permuter could not compile it: 0x33BB40, 0x32F6E0).
The 19 parked/deferred rows at >= 99% are marked (2026-12-24, each region with a one-line reason from its queue note): 0x20AA20,
0x1770D0, 0x33BB40, 0x352B30, 0x324E30, 0x31BDA0, 0x3034B0, 0x206DF0, 0x12E930, 0x3046E0, 0x304290, 0x207750, 0x31E0F0,
0x147C80, 0x330970, 0x32F6E0, 0x302F50, 0x301600, 0x190F30; each still scores its best % and its base.c compiles in the
permuter. The approved re-eligibility rule 2 (>= 99% + PERM region) can now be implemented.

## Permuter cleanup worklist (scripts/permclean.py)
`python3 -I scripts/permclean.py [--check]` regenerates docs/PERM-CLEANUP.md: every function matched `via permuter` (plus noted rows,
e.g. 0x14E3F0's variable reuse) with the permuter artifacts left in its source, scored, worst first. A rewrite must stay
byte-identical (`fn.py check UNIT` 100%, `make verify` MATCH); the function then gets a `/* permclean: what went, what stayed and
why */` comment right above it and is listed as done. Generate only: nothing runs it automatically.

## Permuter results are ported by pre-flight (scripts/permport.py)
batch.sh pre-flight runs `scripts/permport.py` after the clean-tree/`make verify` check. For every `build/permuter/FUN_x/output-0-*/source.c` whose unit is still a `nonmatching/` attempt it substitutes the permuted function (the permuter re-prints the whole file, so a textual diff of base.c does not apply) into `nonmatching/<unit>.c`, then `fn.py start`, `fn.py check` (every function 100%), `make verify`, `fn.py done`, and commits `match: FUN_x (0xADDR) via permuter`. A failure is rolled back (tree and image restored, `make split`/`verify` re-run) and left pending: `build/permuter/<name>/port.txt` holds the output's sha1 and the reason, and it is not retried until a different output appears; batch.sh prints these lines in the summary. By hand: `python3 -I scripts/permport.py` (no batch running, clean tree). `park-pending` (permuter losses) is unchanged.
Rename history (2026-12-09): a permuter dir keeps the names of the day it was made, so a match found after a rename used to fail the
port. Every rename is now logged in calib/rename_log.tsv (scripts/renamelog.py; `time kind old new source`): `fn.py rename` appends a
`sym` entry (whole word), membername.py apply a `member` entry (`.old`/`->old`), and renames done by hand go in renamelog.py's HAND list
as `text` entries (literal, e.g. `g_settings.opt0` -> `g_settings.arcadeMode`, since GameOpts/PracticeOpts share `o0`). The log was
backfilled from git history (`renamelog.py backfill`: calib/symbols.tsv name changes, include/actor.h `was X` comments, HAND; a name
that moved address in a struct rebase is not a rename). permport applies the entries newer than the dir's base.c mtime, in time
order (chains A -> B -> C work), to the result and its base before substituting; make verify still decides. `renamelog.py show
[SINCE]`, `renamelog.py apply SINCE FILE` show what would change. Test: `scripts/test-permport-rename.sh` (throwaway worktree in
build/scratch/pprt).
Seeds and the rest (2026-12-10, after 5 score-0 results failed to port): a seed (a second turn starts from the first turn's best output,
which may itself come from a much older run) keeps its old names, so base.c's mtime said nothing about the text's age. Now:
- `permute_setup.py` brings a seed up to date before using it (renamelog.apply with the seed's age from `<seed>.since`, written by
  parked_perm.py; unknown = the whole history) and refuses a seed without the function; every dir gets `since` (the age of its names).
  A stale seed used to make the permuter exit at once with "Function X not found" (0x141340).
- permport uses `since` (else base.c's mtime), and a failed port is tried once more with the whole history. Every port is verified,
  so an unneeded rename can only fail, never match.
- renamelog.apply never applies a `sym` entry whose old name is a current symbol, and ends with `by_address`: an address-based name
  (FUN_x, func_x, D_X, g_x, s_x) that is no symbol now becomes the one current name at that address (data symbols named for the first
  time have no earlier row, so no log entry: D_9B48C0 -> g_padSlots).
- Helpers (`inline_fn`) are judged against the unit preprocessed fresh, not against base.c (a seeded base.c already holds them).
- `config/symbol_addrs.txt` is staged with the match (fn.py start regenerates it after a new calib row) and restored on rollback.
- A failed port writes the check output to `build/permuter/<name>/port.log` and its first real error line into port.txt; every
  function 100% with the image still different is labelled PERMUTER FALSE POSITIVE (the permuter's score ignores e.g. the stack
  frame size: 0x311EB0, `int **v = &p` put p on the stack, frame 0x20 vs 0x10).
Test: `scripts/test-permport-rename.sh` (throwaway worktree in build/scratch/pprt, ~10 min, fun_0032d170): a negative control with a
name that exists nowhere (not ported, rolled back, port.log), a rename after the dir was made, then a result as a seeded second turn
leaves it (FUN_0032d170 / g_3d1820 -> g_fightPackPaths -> g_fightPackPathsTest / g_settings.opt0 from the log, D_1DCF368 and
FUN_0032cf90 by address, a permuter helper also in base.c, `since` newer than every entry) that must port through the whole-history
retry, verified and committed with the newest names and the helper; and permute_setup.py with a stale seed.
Worker records (permute_all.sh, 2026-12-10): the parked_tried/runs/summary record and the claim's removal are done under
build/permuter/pick.lock, so a pick never sees neither (0x141340 was run twice: a pick read parked_tried.tsv before the record and
checked the claim after its removal); a run whose log has no base score is logged `permuter did not start: <first log line>`, log
kept as <name>.nostart.log.

## Library functions inside a unit range (INCLUDE_ASM stubs)
A unit ends at the next 16-aligned function start, so 8-aligned library functions after the queued one are inside it and splat gives them no asm piece. `fn.py start` appends `INCLUDE_ASM("build/asm_inc", FUN_x);` for each of them (`scripts/inc_asm.py ADDR`, which writes `build/asm_inc/*.s` with asmgen --auto; D_ names are defined as absolute symbols, data-referenced code addresses inside get `alabel func_XXXXXXXX`). The Makefile calls `inc_asm.py --src` before compiling such a unit and `scripts/packtext.py` after: mwccgap leaves one 16-aligned .text per function and splat's `.main ... SUBALIGN(16)` would keep them 16-aligned, so packtext marks the code sections 8-aligned and merges them with `ld -r` into one .text (laid out 8-aligned inside). Keep the INCLUDE_ASM lines when matching the function. `config/false_starts.tsv` lists Ghidra function starts that are really mid-function (0x3328A4, 0x17AE9C); inc_asm.py and fn.py ignore them. Proven byte-identical (the whole unit as asm) for 0x1A58D0, 0x20ED00, 0x332800 and 0x17AAB0; 0x1A58D0 then matched in C. 0x17AAB0 stays blocked (the unit also holds callbacks referenced from a .data table).

## Worktree setup (scripts/wt_setup.sh; 2026-12-25)
`scripts/wt_setup.sh DEST [--src MAIN] [--no-build]` provisions a linked worktree (DEST must not be the main tree): it symlinks orig/,
analysis/, .venv, tools/ (bin, dl, mwccgap, wibo, compilers), port/local.cfg and build/fnstat from the main tree; build/mipsdiff is a
real directory whose base images, argument dumps and arglog are symlinks (one shared copy, read-only); include/macro.inc is copied.
Everything else is built from scratch (`make build/labels.json`, `make split`, `make verify`; about 7 min, about 90 MB) instead of
copying build/ (a reflink copy is a full copy on this filesystem, 12-35 GB). test-batch.sh's provision() and the standalone tests
(test-perm-regions.sh, test-permport-rename.sh, test-portguard.sh) use it. Tools that need other generated files make them
(e.g. `python3 -I scripts/dataref.py` for filesplit.py).

## scripts/test-batch.sh (regression test for batch.sh housekeeping)
`scripts/test-batch.sh [--fresh] [--clean]` runs the real `scripts/batch.sh` in a throwaway worktree of HEAD (`build/test-batch/wt`) with a stub `claude` on PATH. Scenarios: a 0-byte stray and a `.tmpnote` stray are moved to `build/stray/<stamp>/` (exit 0), a non-empty untracked file in src/ stops the batch (exit 4), three strays in a row stop it at STRAY_MAX (exit 4, nothing overwritten), a note in build/scratch/ is left alone, and two restart scenarios: an item interrupted mid-attempt plus a pending park entry (pre-flight must recover, requeue, park, commit that bookkeeping and go on, exit 0), and the same with an untracked src/oops.c pre-flight did not produce (nothing committed, exit 3). The permuter is disabled (PERM_MIN=101, OPUS_MAX=0, PERM_PARKED_H=0, no build/permuter in the worktree; the restart scenario checks no worker was started), and `parked_perm.py` must pick a parked row with a nonmatching/ attempt without touching the tree; tools/ entries and analysis are symlinked read-only and the script fails if anything under them changed or the main tree became dirty. The main tree must be clean (the worktree is built from HEAD). The worktree is reused and kept by default (the first run copies build/ and checks the image, a minute or two); `--fresh` recreates it, `--clean` removes it afterwards (or `git worktree remove --force build/test-batch/wt`). Only one run at a time: it holds an flock on build/test-batch.lock and a second run exits 9 (two concurrent runs share build/test-batch/ and both fail).
Every pass (quick and full, quick-none included) also runs `scripts/portdet.sh`. It builds the port first (`make -C port`; no disc image needed, so it runs on any checkout: a static/prototype or rename gap between game C and the port headers fails it, 2026-12-25), then, with port/local.cfg: two sequential 600-frame port runs must give identical arena/scratchpad/GS hashes every frame (docs/PORT.md 'Determinism'; skipped with a note when there is no port/local.cfg; builds the port first when it is out of date).
Fixture queue (2026-12-24, scripts/tb_fixture.py): after the pre-build the worktree's queue is rewritten to fixed states for a
fixed set of rows, chosen by property among the open rows with an attempt (by address): 4 todo, 4 structural parked at
50/70/85/92% (matched siblings preferred), 4 register-only parked at 96/98/99.2/99.6%, 1 deferred row with a matched sibling (the
rule-1 reopen scenario); every other open row `skip`, the fixture rows' notes 'test fixture: ROLE', their % in queue_pct.tsv and
PARKED.tsv, parked_attempts.tsv and parked_order.txt emptied (a test commit; build/test-batch/fixture.txt lists the rows).
Scenarios no longer depend on what the live queue holds (the cause of the 50-90% parked-row and PR #2 failures); a role that
cannot be filled stops the run before any scenario (exit 3, 'the fixture queue cannot be built'). It replaces the old setup
that made the 4 lowest-% parked rows todo when the queue had fewer than 4.
Fixture rule (2026-12-27): no test hard-codes a function address. Every test picks its fixture by property at runtime
(scripts/tb_pick.py KIND, from the current tree; the fixture queue's roles likewise), or uses a synthetic unit/address outside the
image (fun_7ffff0x0, 0x9FFFF0), and fails clearly when nothing qualifies. Fixed addresses went stale whenever a row matched or lost its
port rows (the port-guard test on 0x31AD50, the colouring-tier test on 0x3034B0, 2026-12-26/27). tb_pick.py kinds: pguard
(test-portguard.sh: an open row with a saved attempt and a port_verified mipsdiff row whose base images are here, the quickest recorded
recheck first; the behaviour change is a stub with the function's signature that does nothing or returns a constant), colortier (a
register-only candidate whose function has a named parameter; colorsolve is a stand-in via COLORSOLVE that reports that parameter in a
pair), rename (test-permport-rename.sh: a matched unit with a renamed function, global and member), region (test-perm-regions.sh: a
matched unit with a one-line call statement), alias (an address inside a struct global), declorder (a function with integer and float
parameters, for the portfix decl-order finding), hostfn (a FUN_ function the platform layer defines). Injected records are dated now,
not on a fixed day (a PERM-region commit newer than a row's latest run reopens it). Where the property is history, not code, the
fixture is synthetic: the re-eligibility test (group parked) defers a parked row in the test copy and gives it and a structural parked
row a matched sibling outside the image (0x7FFFF100: an empty `match:` commit made there, listed as 0.9 similar through
SIMILAR_EXTRA=FILE, whose rows scripts/similar.py --open appends as given); the real 0.45 threshold applies. pguard takes only rows
whose recorded recheck is <= PGUARD_MAX_S (300 s), since the test runs two full rechecks. scripts/duptest.py picks its unit (tb_pick.py
dupunit: three address-ordered functions, one calling another). The tb_groups scenario's own quick run sets TB_QUICK_LIGHT=1: only the
~3 s checks; portdet, fixup and the port guard run in the outer run.
Real-tree checks in the background (2026-12-29): port determinism, then (full runs) native fight, and the port-row guard (from the test worktree at the fixture commit; the run waits until its own worktree exists) start before the first scenario and are collected after the last; a check that leaves no result fails the run.

Guards (2026-12-07): one run at a time through build/test-batch.lock, which holds the outer run's PID; a lock whose PID is gone or now belongs to something that is not a test-batch.sh (power cut, reused PID) is removed with a `stale ...` line. The inner run is a session of its own (setsid); at exit, timeout (TB_TIMEOUT, default 10800 s = 3 h since 2026-12-29, when a full run took 1 h 58 min; was 7200 s) or Ctrl-C/TERM every process left in it is killed, including a scenario's batch.sh that its `timeout` put in a process group of its own. Permuter workers of the checkout (bash/sh running scripts/permute_all.sh, never the run's own ancestors) are paused with SIGSTOP for the run and resumed with SIGCONT at exit (TB_PERMUTER=pause, the default; refuse: exit 9; run: leave them, warning); the pause goes to build/permuter/pauses.tsv and scripts/permstats.py subtracts it, but the paused item's hour cap keeps counting, so that run is cut short. batch.sh removes a stale build/batch.lock the same way and logs it in the batch summary.
Quick mode (2026-12-07, the default): `scripts/test-batch.sh [--quick | --full | --only=GROUP,...] [--base=REF]`. The scenarios are in 13 groups (blocks `if tb_group NAME; then` ... `fi  # NAME`: stray restart alias permok parked merge auth overnight permute guards naming members doccommit); `scripts/tb_groups.py` maps the files changed since the base to groups: on master the base is the last full pass (build/test-batch/last_full.txt: commit and date, written by a passing `--full`), on a branch its merge-base with master; batch.sh and fn.py need every batch group, overnight.sh `overnight`, the permuter scripts `permute`, mergetier/filemerge `merge`, naming.py/membername.py their tier, and so on (MAP in tb_groups.py); a change to test-batch.sh needs the groups whose blocks hold its hunks (shared code: all); any other file under scripts/, patches/ or tools/, or the Makefile, needs all; src/, docs/, config/ need none (quick runs only the ~3 s pass-through census and exits). A quick run leaves the permuter workers running (TB_PERMUTER=pause to pause them) and ends with the date of the last full pass and a loud line once it is a week old. Run `--full` (pauses the workers by default; ~60 min unloaded) before merging tool changes to master and weekly.
Hang guard (2026-11-19): the whole run is under `timeout` (TB_TIMEOUT, default 2700 s: a full run takes ~35 min, mostly the pre-flight rebuilds of the restart scenarios; the whole process group is killed and a loud `TIMED OUT ... SOME FAILED` line printed), and every batch.sh/overnight.sh/permute_only.sh call under SCEN_TIMEOUT (600 s; a loud `TIMEOUT` line, counted as a failure). Stub usage-limit reset times are relative to now (weekly: now + 7 days, always past the cap; 5-hour: now + 2 min), never fixed dates: a fixed "Nov 20, 5am" fell inside the cap on 11-19 and overnight.sh really slept 8.7 h. Scenario "overnight within-cap limit" (MARGIN=-180) checks the sleep/restart path without waiting.
Committed shared-doc edits (2026-11-19): batch.sh `commit_doc_guard` amends any docs/ change in the item's commits (except QUEUE.md, MODELS.tsv, and a LOG.md change that only adds at most LOG_ADD_MAX=4 lines) out of HEAD, saving it as build/stray/<stamp>/<addr>-committed-docs__<file>.patch; scenario doccommit.

## fn.py rename
`fn.py rename ADDR NAME confirmed|likely|guess` rewrites calib/symbols.tsv and every reference (src, include, nonmatching, calib, docs/QUEUE.md) and now runs `make split` itself (prints rc and the warning count); it refuses while a batch is running. Split warnings (4 `Range check` notes) are identical before and after the renames since 056361c (compared in temp worktrees at 056361c~1 and HEAD).

## Hidden functions (scripts/hidden.py, config/extra_starts.tsv)
Ghidra's export plus the jal scan miss functions only reachable through data tables or lui/addiu function pointers; they sit inside the range of the preceding label, so the queue showed them as part of a bigger "function". `python3 -I scripts/hidden.py` walks every game label range (function end = a `jr ra` that no forward branch reaches past), takes the next non-zero code after the padding as a candidate and classifies it: `data` (16-aligned, a data word points at it), `codeptr` (address built in code by lui+addiu/ori), `prologue`, or `jtcase` (referenced by a jump table that the parent itself loads: a switch case body, not a function; rejected). `--write` records the accepted ones in `config/extra_starts.tsv`; scripts/fingerprint.py adds them to the function starts (and removes config/false_starts.tsv), the pipeline is `make build/labels.json`, `make split`, `scripts/gen_queue.py`. `config/label_overrides.tsv` pins labels that a re-fit would flip (classify.py applies it). Hidden functions inside matched units were already C (named func_XXXXXXXX); they are FUN_xxxxxxxx now, matching the symbol splat gives the data references.
Rows of kind `manual` in config/extra_starts.tsv are added by hand. The first ones (2026-11-17) split 8 rows whose parent calls or registers a function-pointer table that hidden.py rejects as `jtcase` (it treats a table the parent loads as a switch, even when it is called through `jalr` or handed on; its walk also follows a tail call's `j` as an in-function branch, so runs of `...; j f` stubs merge): 0x196410 (13 `j f; nop` thunks + 2 functions), and 0x156D50, 0x158480, 0x158E30, 0x17D2E0 (15 tail-call stubs), 0x194E10 (8), 0x327240 (2), 0x356000. The starts there come from the data references (every 16-aligned address after the parent's end that a data word points at). CW emits such thunks (`void f(void) { g(); }`; FUN_00140740 and 8 more). The same rule rejects pieces in 9 matched parents (0x141910, 0x1577F0, 0x1601C0, 0x17A650, 0x193FB0, 0x194050, 0x194CF0, 0x195040, 0x3215D0); their C units hold them and are left alone.
Regeneration is safe: `hidden.py --write` merges (every existing row is kept, only new accepted starts are added, never one inside a config/cfiles.tsv unit, which it reports instead), so it can be re-run on the current labels. `gen_queue.py` keeps the header text, each row's name, status and note, and every row it no longer generates whose status is not todo (gcc-unit 0x20ED00, now labelled library), after the row it followed; it is idempotent. Pipeline after adding a start: `make build/labels.json`, `make split`, `python3 -I scripts/gen_queue.py`, `make verify`. A parent with a multi-function attempt in nonmatching/ needs that file split per function (2026-11-17: build/scratch/splitnm.py, then `fn.py start`/`check` per function).

## make check-nonmatching (scripts/check_nonmatching.py, scripts/nmref.sh)
Compiles every `nonmatching/*.c` attempt with the build's CodeWarrior flags (4 in parallel, objects in build/nmcheck/) and lists those that no longer compile; exit 1 if any fail. Run it after every struct/naming pass: matched code adds or retypes declarations in src/symbols.h and include/, and a saved attempt's own declaration of the same name then clashes. `-v` prints the compiler errors. To fix a clash without changing the attempt's code, rename the symbols.h declaration out of the way for that one file and keep the attempt's own:
`#define FUN_0010cee0 FUN_0010cee0_symbols_h` / `#include "symbols.h"` / `#undef FUN_0010cee0` / `extern void FUN_0010cee0(int, void *);`. A cast of the function at the call site does NOT work (CW then loads the address and calls through jalr), and dropping the attempt's prototype changes its argument setup. For a global retyped to another pointer type, cast through `char *` (`(void *)((char *)g + 0x10)`) so byte offsets stay bytes. `scripts/nmref.sh UNIT` then compiles the attempt as it was at its newest compiling commit (with that commit's headers) and compares disassembly plus relocations with the current file: SAME means the stored % still holds.

## Local patches
`tools/mwccgap` is a plain clone of https://github.com/mkst/mwccgap.git (gitignored, not a submodule), so edits there are not tracked. Patches live in `patches/` and must be reapplied after a fresh clone or an upstream update.
- `patches/mwccgap-brokenpipe.patch` (against 147598b): ignore `BrokenPipeError` while reporting a compile failure, so `make 2>&1 | head` no longer produces an unhandled exception (and an abrt crash report). PR text: `patches/mwccgap-brokenpipe.PR.md` (to be opened upstream by the repo owner).
  - apply: `git -C tools/mwccgap apply ../../patches/mwccgap-brokenpipe.patch`
  - check it is applied: `git -C tools/mwccgap apply --check -R ../../patches/mwccgap-brokenpipe.patch` (succeeds only if applied). `scripts/batch.sh` pre-flight runs this check and warns loudly if it fails.

## Compiler output depends on the environment size (2026-11-10)
- **Source file size (2026-12-04, n038).** The size in bytes of the .c file the compiler reads is a second input, besides the environment
  size. Position, content and line count do not matter (a comment at the top, above the definition or at the end gives the same result),
  nor do the headers (src/symbols.h +3 KB: no change). Observed boundaries: 2071|2072 and 4088|4089 bytes.
  - fun_00159a70 (0x159A70) at pad 930: <= 2071 bytes match, 2072..4088 another register allocation, >= 4089 match again (up to 17 KB
    tested). Pad x size map: >= 4089 bytes match at every pad 0..1200, <= 2071 only at pads 700..1000, 2072..4088 never.
  - All 2703 units padded to 4100 bytes (trailing comment): 2698 objects identical, 5 differ (fun_00187ce0, fun_001986e0, fun_00204be0,
    fun_0032cc50, fun_00335bf0); each of the 5 matches only while its file stays <= ~4088 bytes, at no pad 0..2400 above it.
  - gap.sh cannot make the output size-independent, so since 2026-12-05 it pins the size class: **size floor**. A source smaller than
    `GAP_SIZE_FLOOR` (default 4096) is compiled from a copy padded with a trailing comment to 4096 bytes (build/szf/<same relative path>,
    reached through a second fixed-length symlink /tmp/kz-<hash> so argv keeps its length). Units in `config/size_small.txt` (the 5 above)
    are compiled as they are. Everything that compiles through gap.sh gets it: the build, diffkind, check-nonmatching, nmref, the permuter.
    Full rebuild with the floor: MATCH. Comments and renames can no longer move a unit across 2071|2072 or 4088|4089 (only a unit that grows
    past 4096 by itself leaves the padded class, which is the >= 4089 class anyway). `GAP_SIZE_FLOOR=0` turns it off for scans.
  - A new unit that matches only unpadded: check with `scripts/sizefloor.sh 4100 UNIT` (it runs with the floor off: `DIFF` = padding
    changes it) and add it to config/size_small.txt (human-only, like gap_pad.tsv), reason in docs/LOG.md.
  - A small-list unit is still size-sensitive: naming.py's desc_guard keeps comments out of a unit where they change the object.
  - A third boundary, 32760|32761 bytes (2026-12-26): FUN_0017c4c0 (0x17C4C0, deferred) has 40 words of another register allocation
    below it and matches from 32761 bytes on (bisected with a trailing comment; contents do not matter). No unit of ours is that large.
  - **Large-file pad class** (2026-12-26, user decision): `config/size_large.txt` (`unit size`, `#` comments; human-only like
    size_small.txt, guarded by batch.sh and commitguard) makes gap.sh pad the unit's source the size-floor way up to `size` bytes. An
    entry stands in for an original file larger than ours (the original TU > 32 KB) and is dropped when consolidation makes the real
    file that large. Entries: fun_0017c4c0 32768.
- **Double state (2026-12-26).** A file that has defined a function using `double` before the target changes the target's register
  allocation even if that function is never called: `static int f(double x) { return x < 0; }` placed earlier in the file makes 0x3034B0,
  0x302F50, 0x304290, 0x3046E0 and 0x20AA20 match (0 register words left; 3-31 without it). No neighbouring function of ours uses double
  and no soft-float call is near them, so there is no file-boundary evidence for a merge. Only a real function definition with a double
  comparison triggers it (also `(double)f < 0` on a float); a `static inline` double helper in an included header (unused), a prototype,
  a `static const double`, an extern double or a function that only returns its double argument do not. The five rows match with a
  dead-stripped stand-in (next section; user decision 2026-12-26).

## .bss placement (scripts/bssplace.py; 2026-12-27)
A unit's file- or function-local statics are zero storage of its own object: CodeWarrior emits one `.bss` section per static
(a function-local one is named NAME$N), and the original linker put them at addresses one GNU ld glob cannot give (0x199510:
four 4-byte statics 8 bytes apart, not in section order). A config/cfiles.tsv range at or above 0x405700 (the .bss region,
up to 0x1DFBF80) says the unit owns that part of .bss; each static is then placed by name at the address of its
config/symbol_addrs.txt entry, which must lie in the range:
- after the compile (Makefile, units from `bssplace.py units`; such objects also depend on cfiles.tsv and symbol_addrs.txt):
  `bssplace.py obj` renames each one-symbol `.bss` section to `.bss.NAME`; it refuses a section with several symbols, or a static
  without an entry in the range;
- after `make split`: `bssplace.py ld build/slps.ld` takes the unit's `(.bss)` line out of .main_bss and adds one NOLOAD output
  section per static at its address, inside splat's SECTIONS before /DISCARD/ (after it the catch-all discards them).
NOLOAD: the image does not change; the code's relocations resolve to the original addresses. gen_splat_yaml.py leaves .bss
ranges out of the data region; `fn.py start --rodata` accepts one .bss range; filemerge.py refuses units with one (merging
them is not supported yet). The unit still needs its .rodata range (jump tables) as usual. First user: 0x199510 (2026-12-27).

## Dead-stripped functions (scripts/dstrip.py; 2026-12-26)
The original linker (mwldps2) dead-strips functions nothing references, but the compiler had compiled them, and a compiled function can
change the code of the functions after it in the same file (the double state above). A **dead-stripped stand-in** reconstructs such a
function: compiled into the unit, absent from the image.
- Form: in front of the function that needs it, a `static` function named `dstrip_<name>` inside `#ifdef __MWERKS__` ... `#endif`, with a
  comment saying what it stands in for. `static` is required: a global one in several units is a multiple definition at link even in a
  discarded section. The guard keeps it out of the port (the port's gcc also drops an unused static without a warning).
- Build: gap.sh passes the object of a source that mentions `dstrip_` through scripts/dstrip.py, which renames the function's `.text`
  section (mwccgap gives every function its own) to `.dstrip`; the splat linker script's `/DISCARD/ { *(*); }` drops it. A section pragma
  does not work: with `#pragma define_section` and `__declspec(...)`/`__attribute__((section(...)))` CodeWarrior drops the function before
  compiling it (no state change), and `#pragma code_seg`/`segment` are ignored.
- Refusals (the build stops): a unit not listed in **config/dstrip_units.txt** (human-only, a user decision per unit, guarded by batch.sh
  and commitguard like size_large.txt); a `dstrip_` symbol whose section is not a `.text` of its own (each symbol is mapped by its own
  section index, so a second pass or a shared section is refused rather than renaming a real function); any reference to it from outside
  its own section and the `.mwcats` tables. A real function mislabelled `dstrip_` fails `make verify` in every case tested: an undefined
  reference from its callers, a reference into the discarded section, or the image short of its bytes.
- Not counted anywhere: it has no address, so labels, the queue, `make progress`, the coverage and address checks and cstarts.py never
  see it; the census and portunit (static) skip it.
- filemerge.py keeps one stand-in per merged file: the first in address order stays in front of its unit's function (its state carries
  on: 0x304290 + 0x3046E0 merged match with one), an identical later one is dropped, a differing one with the same name is refused, and
  the merged unit takes over the units' entries in config/dstrip_units.txt (mergetier.py commits and restores the file with the merge).
- Units: fun_0020aa20, fun_00302f50, fun_003034b0, fun_00304290, fun_003046e0 (`static int dstrip_isNegative(double x) { return x < 0; }`).
CodeWarrior under wibo can pick different registers depending on the size of its process environment. `scripts/gap.sh` therefore runs the compiler with `env -i`, a fixed PATH/HOME and a fixed pad (`GAP_ENV_PAD`, default 930). The checkout path reaches the compiler through argv as well, so gap.sh compiles through a fixed-length symlink (`/tmp/kg-<hash>`); a clone or worktree at another path then builds the same bytes. FUN_00159030 is the one known sensitive function: it matches only with a pad of 696..1160; a full rebuild without the pin differed in that function alone (12 bytes in an interactive shell, 27 with an empty environment). Before the pin a stale object hid it: `make verify` reused the `.o` the batch had built. The permuter's compile.sh (written by scripts/permute_setup.py) runs scripts/gap.sh, so its scores come from the same pipeline: matched FUN_00159030 and FUN_00148890 score 0, while the old direct-wibo compile.sh scored FUN_00159030 at 60 from an interactive shell. diffkind, check_nonmatching and nmref compile through scripts/gap.sh as well since 2026-11-16 (before, diffkind called 0x32CC50 exact while the build scored it 98.5%); `make verify` remains the authority.
- **Second sensitive function (2026-11-29): fun_0032cc50 (parked, recorded 98.5%).** Its saved attempt is a full match (0 of 96 words differ)
  with `GAP_ENV_PAD` 0..680 and has the s0/s1 swap from 690 up (the default is 930). The same holds for the argv: compiled from a longer
  source/include path it matched even at 930. Header contents do not matter: old (87e72248) and new headers give the same code at the
  same paths. FUN_00159030 needs 696..1160, so **no single pad serves both**. Over all 261 saved attempts at pads 0..2400 only one other
  changes (fun_001859f0: 59 differing words, 43 from pad 1600 up). The original toolchain compiled each file from its own path, so
  argv length varied per file; a per-unit pad (e.g. config/gap_pad.tsv read by gap.sh, default 930) would model that. Not adopted
  (asked to report first).

## Permuter only (2026-11-11)
`scripts/permute_only.sh SECONDS` keeps one permuter worker (`scripts/permute_all.sh`: its queue, then the parked tier) running until SECONDS have passed, then stops it and its permuter processes. It makes no Claude calls and no git writes; score-0 outputs are ported by the next batch pre-flight. It exports `PERMUTE_ONLY_END`, so the worker's parked tier keeps going outside a nightly unit. Compiles go through `scripts/gap.sh` as in a batch.
- **overnight.sh**: each round (the first start and every restart after a usage limit) runs `batch.sh --tier retry N` first when retry rows exist, then `batch.sh <N minus the items the retry pass ran>` (todo, then any retry rows added meanwhile); a non-zero retry pass is handled like any batch exit (7 sleeps and restarts the round). test-batch.sh: scenario "overnight retry-first".
- **overnight.sh**: when a usage limit resets after the runtime cap (e.g. the weekly limit), it runs `permute_only.sh` for the rest of the cap instead of stopping. Exit code stays 7.
- **`make permute-start [HOURS=10] [JOBS=3]`** / **`make permute-stop`** (JOBS: permuter jobs. From 8 up, permute_only.sh runs JOBS/4 functions in parallel at -j4 each (PERM_PAR overrides the count); below 8, one function at -jJOBS. Why: of 66 score-0 results with a known run time at -j3, 47 came within 5 min and 54 within 15 min (summary.txt, 2026-12-06), so more functions at once beat more jobs on one. Workers pick under build/permuter/pick.lock and claim the function in build/permuter/inflight/NAME (their PID; a dead PID is a stale claim); permute_all.sh skips a claimed queue line and parked_perm.py a claimed parked row. nightly-start keeps 3 jobs, one worker: it shares the CPU with builds): the systemd user unit `kofxi-permute` runs `permute_only.sh` (log `logs/permute-<stamp>.log`). It refuses while kofxi-batch, kofxi-permute or a batch.lock is active (one worker at most), and `make nightly-start` refuses while kofxi-permute runs.
- **`make permute-status [DAY=YYYY-MM-DD]`** (`scripts/permstatus.py`, read-only, allowed while a batch runs, ~3 s): one screen with (a) parked-tier candidates, first turn done/left and second turn done/left (parked_tried.tsv and `parked_perm.py --list`; rows being permuted count under running); (b) each live claim in build/permuter/inflight/: function, tier and turn, elapsed of its hour cap (cap from the worker's environment), base and best score so far (lowest output dir) and iterations; (c) score-0 finds of runs that ended today (or DAY) with their port state, score-0 outputs waiting for the next pre-flight, and failed ports that need a hand port (port.txt holds that output's sha1); (d) `permstats.py --since` the last 7 days. parked_perm.py caches diffkind results in build/permuter/diffkind_cache.tsv (key: the nonmatching source's sha1, size, diffkind.py's sha1), so `--list` and each worker pick take ~3 s instead of ~30 s.
- test-batch.sh checks both: a stub-claude usage limit with a far reset makes overnight.sh run a stub worker for `PERMUTE_ONLY_MAX` seconds and stop it, with no further Claude calls; `permute_only.sh` alone starts and stops the stub; `permute-start 0` is rejected.

## Struct alias guard (scripts/struct_ranges.py, scripts/structguard.py; 2026-11-14)
`struct_ranges.py` parses `include/*.h` for globals of struct or sized-array type, compiles a probe of `sizeof`/`offsetof` values through scripts/gap.sh and
reads them back, and writes build/struct_ranges.tsv (start, end, name, type, count, element size, header) and build/struct_members.tsv (members down to
nested structs). These two are generated and not committed. structguard.py regenerates them whenever a header or calib/symbols.tsv is newer. The script
also writes each struct's size into calib/symbols.tsv's 4th column (splat then writes `name + off` references). `structguard.py` lists every calib/symbols.tsv
row and every `D_` label used in src/ or the headers that falls inside a range, with the member access to use (`fn.py aliascheck [--fresh]`).
`fn.py start/check/done` refuse while there is one. Batch pre-flight runs struct_ranges.py (new sizes are committed with the bookkeeping if make verify matches),
drops uncommitted alias rows an interrupted attempt left (`--drop-new`, logged), then stops with exit 3 if a committed one remains. Globals with no address
range are not covered: g_menuCtx is a pointer, and the Actor pool is heap data. A global needs a calib/symbols.tsv address to get a range.

## Section alignment: no SUBALIGN, scripts/align_pieces.py (2026-11-16)
CodeWarrior emits every rodata/data object (a jump table, a local-array init template, a string head) as its own section; the big ones are aligned 16, small ones 8, and the original image packs them that way (0x14D2F0's nine templates at 8-byte steps). splat's linker script had `SUBALIGN(16)` on `.main`, which forced every input section to 16, so a 24-byte jump table followed by another unit's string (0x148E90, 0x3212A0, 0x32F4B0, 0x33C510) or packed templates could not be expressed. Now:
- `config/splat.base.yaml` sets `subalign: null` on the main segment: the linker honours each section's own alignment.
- `scripts/align_pieces.py` runs once over the asm objects before the link (Makefile, slps.elf rule) and patches section headers in place: a raw data piece (build/asm/data/) gets the largest power of two dividing its start (at most 16; GNU as gave .data 16 and .rodata 1) and its size trimmed to its real extent (gas pads a section's size to its assembly-time alignment; only zero padding is trimmed, otherwise exit 2); a code piece's EMPTY .data/.rodata/.bss sections get alignment 1 (they still padded the location to 16). CodeWarrior objects have no empty sections. The bss segment keeps its SUBALIGN(16). Stale pieces from an earlier layout are skipped.
- `fn.py start --rodata START END` takes 4-aligned ranges: a unit owns exactly its table/templates and the next raw piece starts right after.
The layout is unchanged for 16-aligned starts (make verify MATCH before any unit used it). objdiff can still show < 100% for such a unit because CW names a local template `@7` where the target object has `D_xxxxxx`; the image is what counts.

## Parked tier and the deferred status (2026-11-16)
- `batch.sh --tier parked N`; overnight.sh falls through to it in a round once `fn.py peek` (todo, then retry) returns none, with what is left of N.
- Order: `fn.py peek --tier parked` = rows listed in `config/parked_order.txt` first, in file order (optional; phase 2 lists the 141 pragma-sweep rows by estimated % after the pragma, then the rows revived on 2026-11-25), then parked rows by best % descending (then smaller first), skipping rows already attempted in the current phase (`config/parked_phase.txt`, attempts in `config/parked_attempts.tsv`: addr, phase, date, before, after, result) and register-only rows (docs/PARKED.tsv) the parked permuter has not run yet.
- Each item: one Opus attempt (OPUS_LIMIT), prompt = the usual /match-function line plus `fn.py brief ADDR` (group cause and techniques from docs/PARKED-GROUPS.md, group from config/parked_groups.tsv over docs/PARKED.tsv, and the row's queue note). Outcome: matched; `perm_ok` (>= PERM_MIN % and register-only, or at most PERM_NONREG_MAX = 4 non-register words at the same length) -> permuter queue (row parked); no attempt recorded at all -> `deferred`; no gain with an earlier Opus attempt on record (docs/MODELS.tsv or a no-gain parked attempt) -> `deferred`; otherwise parked again (`gain`/`no-gain`). A low % alone no longer defers (dropped 2026-11-25: rows below 80% matched 29% in phase 1, more than the 80-90% bands). Each outcome is committed (`queue: parked tier ADDR: ...`).
- A cut-off item (usage limit, timeout, signal), in **every** tier (todo, retry, parked), is not counted and leaves its row exactly as it was: run_item saves the row's queue line and recorded % (`fn.py inflight save ADDR TIER`, build/inflight.txt) and, right after a cut-off claude run, `fn.py recover` + `fn.py inflight restore` put back the line (status and note), the % and the saved attempt nonmatching/<unit>.c as in HEAD (a partial attempt goes to build/interrupted/). Only a better % recorded before the cut is kept (with its attempt; the line is still restored). A signal ends batch.sh at once, so the next pre-flight does the same restore before requeueing; only a row left `failed: interrupted run, never verified` without a saved line (a crash) is still requeued with a `retry:` note. Before 2026-12-12 only the parked tier was saved and only pre-flight restored it: after a weekly limit the night went permuter-only, no pre-flight came, and parked 0x14B8A0 stayed rewritten as failed. test-batch: parked `parkedcut`/`parkededit`/`parkedrm`, restart `todocut`/`todosig`.
- New phase (every parked row gets one more attempt): `python3 -I scripts/fn.py parked-phase new`. config/parked_phase.txt is `N [manual|auto DATE]`
  (a plain number is manual, dated by its last commit).
- Re-eligibility (rules approved 2026-12-23, build/reports/parked-eligibility-2026-12-22.md). Rule 1, new sibling: a row whose last parked
  attempt is older than the newest `match:` commit of a function scoring >= 0.45 against it (build/similar_open.tsv, SIBLING_MIN) gets one more
  attempt: `fn.py peek --tier parked` treats a phase-done parked row as not done, and batch.sh pre-flight revives such deferred rows
  (`fn.py reopen --apply`, committed `queue: revive ...`; REOPEN=0 skips; `fn.py reopen` lists them). The next attempt is newer than the match, so
  it fires once per new sibling. Rule 3, automatic phase: when every tier is empty with time left on the cap, overnight.sh runs
  `fn.py parked-phase auto` once (exit 1 if the phase is younger than PARKED_PHASE_DAYS, 7) and commits `parked: phase N (automatic ...)`; an
  `auto` phase reopens only rows whose last parked attempt was a gain (plus rule-1 rows and rows never tried); if it opens none the phase file is
  put back. Rule 4 (a deferral under a rule that was dropped later) was a one-off: 0x20CDE0, revived by hand with phase 9. Rule 2 (>= 99% with a
  new PERM region) waits for PERM regions.
- Targeted phase (2026-12-06): `python3 -I scripts/parked_rescore.py [--no-build] [--order]` compiles every parked/deferred row's saved
  attempt against the current headers (check_nonmatching.py: gap.sh, size floor, pads) and scores it with objdiff (the % `fn.py check`
  reports and agents record), plus the best single-pragma variant from `optsweep.py --parked` when there is one; writes
  build/rescore/parked_rescore.tsv (recorded %, now %, pragma variant and %, new best, improved) and lists rows whose new best is above the
  recorded %. `--order` writes config/parked_order.txt with those rows by new best % and an `only` line (fn.py peek then picks listed rows
  only: the rest wait for a later phase) and revives improved deferred rows. Then `fn.py parked-phase new`.
- `deferred`: out of every tier, counted by `make status`; `fn.py defer ADDR "why"`, `fn.py deferred` lists them, `fn.py revive ADDR` -> parked, `fn.py retry ADDR` -> retry tier. Group B rows below 80% were deferred on 2026-11-16 after the inline-asm test (docs/PARKED-GROUPS.md B).
- test-batch.sh scenarios: permok (the routing rule, 8 cases), parked, parkedlow (50% with no gain on a first attempt stays parked), parkeddefer (no gain on a second attempt -> deferred), parkedcut (stub `startlimit`: restored, not counted), overnight parked fall-through.


## Skip is human-only; per-item budget scales with size (2026-11-17)
- `fn.py skip ADDR "reason" --human` (exit 2 without `--human`). Agents `fn.py block` with a concrete reason (asm-only, data, several functions in one row, library); size is not a blocker. batch.sh never skips: an Opus escalation that ends without a result is parked. `fn.py retry` also takes skip rows (a human moving them to the retry tier).
- batch.sh gives each item ITEM_TIMEOUT (2400 s) and 120 agent turns per started KB of the row, at most ITEM_SCALE_MAX (3) times: <= 1 KB 40 min / 120 turns, 1-2 KB 80 min / 240, > 2 KB 120 min / 360. No item had hit the flat 2400 s before; rows of 1-2 KB took up to 30 min. The item line logs the budget.

## Attempt limit by score; sign-in checks (2026-11-18)
- **Attempt limit.** The 7 large retry rows (2.1-2.4 KB) used 4-14 min and 20-33 turns of their 120 min / 360 turns: every agent stopped on the
  skill's 3-attempt limit, not on time. The retry and parked tiers now pass `(attempt limit OPUS_LIMIT_HI)` = 6 when the row's best recorded %
  (config/queue_pct.tsv) is already >= LIMIT_HI_MIN (95), else OPUS_LIMIT (3). Sonnet on todo rows keeps LIMIT (6); the todo-tier Opus escalation
  keeps 3. The size-scaled timeout and turn budget are unchanged. The batch log shows it: `retry tier: opus first (1), attempt limit 6 (best 96%)`.
- **Parked tier waits for the permuter.** `fn.py peek --tier parked` skips a row that is waiting in build/permuter_queue.tsv or has a permuter.py
  process on build/permuter/<NAME>, so Opus is not spent on a row the permuter is working on (e.g. 0x13FAF0, queued by hand).
- **Sign-in.** scripts/authcheck.py: `status` (exit 1 if `claude auth status` says signed out; WARNING when the sign-in ends within 3 days, using
  the earliest date of `claude auth status --text`) and `log FILE` (an auth error in an item log; a usage-limit log with `resets ...` and the routine
  "sign-in ends between" header never count).
  - batch.sh pre-flight: signed out -> loud refusal, exit 10; ends within 3 days -> loud `!!!!!! WARNING` line, the batch runs.
  - batch.sh after a failed `claude -p`: an auth error in the item log, or no `resets` line while `claude auth status` says signed out -> exit 10
    (not 7). overnight.sh stops on 10 at once with a loud `!!!!!! STOPPING` line: no sleep, no restart.
  - nightly.sh start runs the same check (in the unit's environment) and refuses with exit 10 when signed out.

### Sign-in for the nightly unit (long-lived token)
The claude.ai login of the interactive CLI expires (the logs warn "this sign-in ends between ..."). For unattended runs use a token:
1. `claude setup-token` (interactive, opens the browser; needs the subscription) prints a long-lived OAuth token (`sk-ant-oat01-...`).
2. Store it outside the repo, readable only by you:
   `mkdir -p ~/.config/kofxi && install -m 600 /dev/null ~/.config/kofxi/claude.env`, then put one line in that file:
   `CLAUDE_CODE_OAUTH_TOKEN=sk-ant-oat01-...` (no quotes, no `export`).
3. Check it: `( set -a; . ~/.config/kofxi/claude.env; claude auth status --text )`.
4. `make nightly-start` passes the file to the unit as `EnvironmentFile=` (the token is never on a command line or in the repo) and checks the
   sign-in with it first. Another path: `KOFXI_CLAUDE_ENV=/path scripts/nightly.sh start`. Delete the file to go back to the interactive login.

## Pragma sweep (scripts/optsweep.py --verify / --parked)
- CodeWarrior ignores an unknown `#pragma` silently (a made-up name gives a byte-identical object), so a pragma only counts once it changes code.
  `python3 -I scripts/optsweep.py --verify N` compiles N matched src/ units (spread by size) with -O4,p plus every boolean pragma name found in
  mwccps2.exe, each `on` and `off`, and writes build/optsweep/pragma_effect.tsv (units changed per setting).
- `python3 -I scripts/optsweep.py --parked` then compiles every parked/deferred row's nonmatching/ attempt with each effective single setting and
  writes build/optsweep/parked_sweep.tsv (base and best differing words, every improving variant), printing the improved rows by pragma and by
  address run (neighbours sharing a pragma suggest a file boundary). Scratch only under build/optsweep/; CPU only, no Claude calls.
- Since 2026-12-06 every optsweep compile goes through scripts/gap.sh (fixed environment and path, config/gap_pad.tsv, the size floor),
  the source named after the unit (build/optsweep/<unit>/<variant>/<unit>.c, so per-unit pads and size_small entries apply); before, it
  ran wibo directly, so its base counts could differ from the build's (sweeps before that: build/optsweep/parked_sweep-20261125.tsv).

## Shared prototypes (scripts/funcs.py, include/funcs.h; 2026-11-29)
- `python3 -I scripts/funcs.py survey [--list CLASS]` (read-only) classifies every function's private declarations against its matched
  definition: safe, upgrade (`f()` declarations), conflict-def, conflict-nodef, private (unit-private type), object (also declared as
  data), excluded (config/funcs_exclude.txt), shared (already in src/symbols.h or an included header), static.
- `funcs.py apply LO HI [--only NAMES] [--also NAMES]` (scratch worktree) adds the safe functions in that address range (or the named
  conflict ones, with the definition's prototype) to include/funcs.h and deletes the units' private declarations of them. Then
  `make verify`. Rerun it after new matches to pick up their prototypes.
- `python3 -I scripts/funcs_try.py BASEDIR [NAME ...]` (scratch worktree) retests excluded names one at a time: the definition's prototype
  alone, every unit that mentions the name recompiled and compared with the baseline objects in BASEDIR (a copy of build/src/ from a
  verified build); kept when all are identical, otherwise the exclusion reason becomes the first compile error or the units whose code
  changes. `make verify` afterwards. (It replaces the batched conflict loop, whose error attribution blamed every candidate name near an
  error: 2026-11-29 it kept 79 of 601 exclusions.)
- include/funcs.h is included at the end of src/symbols.h. Only types from headers that symbols.h includes may appear in it.


## Member naming tier (scripts/membername.py; 2026-12-04)
`batch.sh --tier members N` (overnight.sh runs it after the function naming tier): the naming-tier flow for struct Actor's offset-named
members (include/actor.h: s002, b8c, ...; 207 members in 11 bundles of 20, config/member_bundles.tsv; `membername.py build` adds new ones).
- context: build/members/<id>.md per member: declaration and census comment, docs/actor/actor_census.tsv row (widths, loads/stores,
  example functions by current name), every `->name`/`.name` use with its function. The agent writes old/new/confidence/reason only.
- apply (batch.sh, KOFXI_NAMING_APPLY=1): lowerCamelCase 2..24 chars, not a C keyword or macro, not already a member; renames the declaration
  (comment `0xOFF was OLD (conf): reason | census comment`) and the uses in src/ and nonmatching/, compiles each touched file; a file
  that fails held another struct's member of the same name and is reverted (b8c: 32 files Actor, 19 other structs); a file failing both ways,
  or a use in another header, rejects the member. Then make split + parallel make verify (actor.h rebuilds everything, ~1 min); not MATCH
  restores all. Commit `members: bundle <id> (Actor): k renamed, j rejected`; results in build/members/<id>.result.txt.
- test-batch scenario `members`.

## Merge tier (scripts/mergetier.py; 2026-12-04)
CPU only, run by batch.sh pre-flight after permport (`MERGE_TIER=0` skips it; by hand: `python3 -I scripts/mergetier.py [--dry-run] [--retry] [--only START END]`).
- Auto-merges only layout evidence: scripts/filesplit.py candidates (shared constants/strings, inverted data order) whose functions are all
  matched C units, spanning 2+ units, with no conflict listed. Each goes through scripts/filemerge.py (split + verify, restored on DIFFERENT);
  MATCH is committed as `merge: START-END, N units -> one file (filesplit ...)`.
- config/merge_attempts.tsv records every try (range, units, date, result, reason); a row is not retried while its range and units are the
  same (`--retry` forces it). Seeded with the five T-item ranges (docs/PASS-PLAN.md) and 0x32C930 (`file_findDiscEntry` void/int conflict).
  At most MERGE_MAX (2) tries per run, since a filemerge is a split + verify per declaration combination.
- Name-prefix runs (3+ adjacent units whose names share a prefix) are never merged: docs/MERGE-REVIEW.md (regenerated) lists them with any
  filesplit candidate that overlaps, for review by hand.
- Review decisions (since 2026-12-08): config/merge_review.tsv (human-only; start, end, yes/no/merged, date, reason) records each
  name-prefix run the user decided on; MERGE-REVIEW.md shows the decision in its Reviewed column for a run with the same range, so it is
  not asked again (a run whose range changes is). Runs merged on review are listed under "Merged by review" (confidence: review) in
  docs/FILE-SPLITS.md, apart from the evidence-backed files. The review ranking (calls between units, data only the run uses, filesplit
  crossings, tables, divcheck/pragma, size) was a one-off script (2026-12-08 LOG entry), not part of the tier.
- filemerge keeps every preprocessor line other than `#include` (since 2026-12-08): a second unit's `#pragma pack(1)` ... `#pragma pack()`
  pair used to be dropped as a duplicate header line, which left that unit's struct unpacked (0x307A00: an unaligned store became `sw`).
- Comments (since 2026-12-06): filemerge keeps every comment of the units. The comment block directly above a function (its name line, its
  `/* desc: */`, one line or several) goes with the function body; header comments are their own statements, deduplicated by their text; a
  comment on a declaration becomes its own line. A merge whose file would still lose a comment (e.g. one struct with a different comment
  inside it in two units) is REFUSED (exit 2, units restored). Before the fix every name line after the first unit's and every multi-line
  desc was dropped; the six merges up to 2026-12-05 were repaired by hand (LOG 2026-12-06).
- test-batch scenario `merge` (stub filemerge, injected candidates) and `mergecomments` (the real filemerge on two small matched units with
  comments of every kind; and the refusal); every other scenario runs with MERGE_TIER=0.
- Rename-outs (2026-12-29): every unit's `#define X X_..._h` (X_shared_h, X_symbols_h, X_funcs_h, X_h) goes before the one
  `#include "symbols.h"`, its `#undef` after the last `#include` (port.h or funcs.h may declare the name), deduplicated. A name renamed to
  two targets, or renamed and declared differently by two units (two private types of one global), is refused. Definitions spelled
  `PORT_TYPE(t) name(...)` (include/port.h) are recognised. Scenario `mergerename`.
- String pools (2026-12-30): non-zero bytes between the range's strings are classified by who references them (code references from
  build/dataref.tsv, plus data words pointing into the bytes, credited to the item that holds the word): used only inside the range
  (another section order of the same file) or not referenced at all (usually the tail of a table a unit declared as an `s_` string):
  the strings stay extern and the merge goes on; used by code outside the range: `BOUNDARY:`, refused, recorded as `boundary` in
  config/merge_attempts.tsv and listed under "Boundary questions" in docs/MERGE-REVIEW.md (the file may extend into that code; user
  decision 2026-12-30: look before merging). Strings more than 256 bytes apart are separate pools (extern too).
  `filemerge.py START END --classify` runs only this check.
- `mergetier.py --only START END` (2026-12-30): one candidate, a recorded failure tried again, an ineligible one refused (exit 2):
  consolidation waves run by hand in the approved order (docs/CONSOLIDATION.md). Scenario `merge` covers it and the boundary row.

## Re-test pass (scripts/retest.sh; 2026-12-03)
`scripts/retest.sh REF [--no-test-batch]` after a naming or struct pass (REF = the commit before it): make verify, make check-nonmatching,
`NONAMES=1 REF=REF scripts/nmcmp.sh` (NONAMES maps every symbol name to its address in each tree, so renames compare SAME and a DIFF is a
real code change), then for each DIFF attempt diffkind.py now and in REF's worktree next to the stored % (config/queue_pct.tsv), then
test-batch. Output in build/retest/<stamp>/ (summary.txt, rescore.tsv). Exit 0 if verify, check-nonmatching and test-batch pass; DIFF
attempts are listed for a look (better ones: `fn.py check` by hand), not failures.

## Saved attempts after a header pass (scripts/nmcmp.sh, scripts/nmfix.py; 2026-11-29)
- `REF=<commit> scripts/nmcmp.sh` compiles every nonmatching/ attempt as it is and as it was at REF (with REF's headers) and prints SAME /
  DIFF / NOCOMPILE per attempt. SAME means the attempt's stored % (config/queue_pct.tsv) still holds.
- `REF=<commit> python3 -I scripts/nmfix.py UNIT...` rewrites the named attempts from their REF version with the rename technique above
  (each name the attempt declares itself, a private `Task`, and each include/funcs.h function it called undeclared, which then gets
  `extern int f();`). Rerun nmcmp.sh: it should print SAME.
- fun_0032cc50 is argv/environment-sensitive, not header-sensitive (2026-11-29, see "Compiler output depends on the environment size"); nmcmp.sh
  compiles REF in a worktree so both sides have the same paths.

## Actor offset census (scripts/actorcensus.py; 2026-11-29)
`python3 -I scripts/actorcensus.py [--min-callers N] [--out build/actor_census.tsv]` (CPU only, read-only): loads/stores through Actor
pointers in the original code, from src/ seeds and 0x60C task creations, followed through registers and calls. Writes the per-offset,
per-function and member-address TSVs; docs/ACTOR-CENSUS.md describes the method and the 2026-11-29 results.

## Actor members (scripts/actorconv.py; 2026-11-29)
`python3 -I scripts/actorconv.py BASEDIR [UNIT ...]` (scratch worktree): in units with `Actor *v` variables, `*(T *)((char *)v + 0xOFF)`
becomes `v->member` when include/actor.h has a member of exactly type T there; each unit is recompiled and kept only if its object equals
BASEDIR's (a copy of build/src/ from a verified build). Casts whose type differs from the member are listed, not changed. `make verify` after.

## Per-unit compiler pad (config/gap_pad.tsv, scripts/padscan.py; 2026-11-29)
- scripts/gap.sh takes the pad for a unit (the source file's basename, so a saved attempt in nonmatching/ gets its unit's pad) from
  config/gap_pad.tsv (`unit<TAB>pad<TAB>reason`), else 930; a GAP_ENV_PAD set by the caller still wins (scans). Objects depend on the file.
- Rules: an entry only for a unit that fails at 930 and matches at the pad; the reason records the evidence (scan window); a merged file
  has one pad (its unit); agents never edit the file (batch.sh's doc guards revert it; test-batch doccommit checks that).
- `python3 -I scripts/padscan.py [--jobs N] [--step S] [UNIT ...]` compiles the saved attempts of parked/deferred rows at pads
  0..2400 (step 100, plus 930) and counts differing words (relocations masked); MATCH-AT-PAD rows are candidates: start the unit from the
  attempt, add the pad (mid-window), fn.py check, make verify. build/padscan.tsv has every pad's count.
- First entry: fun_0032cc50 at 400 (window 0..680), matched 2026-11-29.

## Naming tier (scripts/naming.py, `batch.sh --tier naming`; 2026-11-29)
Work for the nights when nothing is left to match (todo, retry and the parked phase all empty): overnight.sh then runs
`batch.sh --tier naming <rest of N>`. `naming.py build` groups the matched queue rows still named FUN_xxxxxxxx into bundles of 40
(config/naming_bundles.tsv: id, subsystem guess, status todo|done|failed|empty, renames, addresses; scene, hud, gfx, cam first, then by
address; 72 bundles from 2488 functions). Per bundle batch.sh writes the context (`naming.py context ID` -> build/naming/ID.md: each
function's C, callers, callees, strings, globals, its two named neighbours on each side by address with their descriptions, the Actor
members (include/actor.h, name and comment) at offsets its code uses when it works with actors, and the naming rules; docs/AI-VM.md in
full when a function is next to or calls into the com_/bullet_cmd* VMs, a pointer to it otherwise), runs one agent (NAMING_MODEL: opus
since round 3, sonnet before; the commit trailer follows it; NAMING_TIMEOUT 1800 s,
NAMING_TURNS 80; tools Read/Grep/Glob/Write and `fn.py info` only) that writes build/scratch/naming-ID.tsv
(`ADDR<TAB>name<TAB>confirmed|likely<TAB>evidence<TAB>reason`, or `ADDR<TAB>skip<TAB><TAB><TAB>what is missing`; format since the
readability-tier approval of 2026-12-28) and nothing else, applies the usual stray/tracked-file checks (a tracked edit -> exit 4,
nothing applied), then `KOFXI_NAMING_APPLY=1 naming.py apply ID FILE`: each line is validated (address in the bundle and still unnamed,
confidence confirmed or likely (no guess: a skip line instead), at least one evidence item `string:` `caller:` `member:` `table:` `task:`
`pattern:` `trace:` separated by ` ; ` (a caller: must name one of the function's callers, a pattern: an existing function, a trace: a
function the runtime trace saw run), prefix_camelCase, not reserved, name unused), renamed with `fn.py rename --no-split`, then one make
split + make verify; MATCH -> commit `naming: UNIT[, UNIT...] (bundle ID, subsystem): n renamed, m rejected, k skipped` (the evidence of
each name in the body and in the result file), else every touched file is restored and the bundle is marked failed. Each function's
context carries its runtime trace line when build/trace/fntrace.tsv exists (Runtime trace below). Result
per bundle: build/naming/ID.result.txt. `naming.py status` counts bundles; `naming.py build` adds the next round (functions still unnamed and not in a
todo bundle) as new bundles numbered after the highest id, keeping every existing row and its build/naming/ files. Tested by test-batch scenarios `naming` and `namingedit`.
Persisted per name (2026-11-30): the confidence in calib/symbols.tsv (column 3, written by fn.py rename) and the agent's reason as
`/* desc: ... */` directly above the definition in src/ (naming.py apply; `naming.py backfill` rewrites them from build/naming/*.result.txt).
Some units' code generation moves with the length of their source (the quirk behind GAP_ENV_PAD; 0x159A70 picks other s-registers with a
117-byte comment, which failed bundle n038 in round 1). When verify fails after the comments, apply compiles each commented unit with and
without them; where the object differs the comments are dropped and the description goes to config/naming_desc.tsv (addr, name, text).
Later renames update names inside desc comments (fn.py rename rewrites every word match). Rules checked by apply: no `Alt` names (name by
usage); `NAME_2`..`_9` only with a reason starting "identical body to NAME". The naming convention is the CONVENTION text in
scripts/naming.py (it goes into every bundle's context):
- prefix = subsystem; scene_<Scene> = scene-table entry; everything a scene owns (task states, tasks it or its director creates, Init,
  Release) uses the capitalised scene stem (scene_CharaSelectLoop, scene_CharaSelectPortraitTask); a scene family shares the main scene's
  stem (AttractLeaderSel -> LeaderSelect); menu_ only for helpers used by more than one scene family.
- scene_change(fn, task) only sets task->fn, so handlers are task states: <stem>Task = the function given to task_create; <stem>Loop =
  a later per-frame state; <stem>Exit = the last state; other states <stem><Phase>; <stem>Init / <stem>Release = direct calls, never
  states; creators <prefix>_create<Thing>Task (result_createTask).

- Review rules (user review of bundle n124, 2026-12-30): a name that only restates an id (`scene_Id04Exit`: `Id` + hex digits) is
  rejected ("find what the scene/id is, or skip"); `Stub` only for a function whose original body is empty or returns a constant
  (`jr ra`, nops and at most one constant into v0, read from the ELF). 4 older Stub names have a body (result_commitRecordStub,
  actor_getCmdMoveOverrideStub, scene_getDispatchChoiceStub, debug_printfStub) and 18 older names restate an id (scene_Id200 ...):
  listed for the user, not renamed. Existing knowledge goes into the context: per function, excerpts of docs/PORT*.md and
  docs/LOG.md that mention its address, FUN_ name or name (`known:`, port docs first, ranges like 0x176DB0-0x178560 skipped) and its
  queue row note (`note:`).
- config/naming_fixes.tsv (corrections from the user's reviews: addr, current name, new name or `-` for back to FUN_, reason = the
  new desc, status): `naming.py apply` renames the `todo` rows with the next bundle, in its commit ("N fixed", listed in the body),
  and marks them done (`stale` when the current name differs, `refused` for a name in use or of a bad style). A `-` row drops the
  name's calib/symbols.tsv row, so the function is in a later bundle again. Scenario `namingrules` (naming group).
## Runtime trace (scripts/fntrace.py; 2026-12-29)
The naming tier's `trace:` evidence. `fntrace.py run` builds a probe binary (port/tools/probe.c, scripts/probegen.py) of every matched
function still named FUN_/func_ in game code in build/port-trace/ (names the probe build refuses, static or struct by value, are dropped
and listed), runs the practice and attract routes from boot (native_fight.sh's pads; practice: title, menus, character select, a Practice
fight, frames to 6790; attract: title and the attract demo's CPU fight, frames to 4410) with PORT_PROBE_TRACE (every probed call counted
per function and caller return address, first and last frame; no captures) and writes build/trace/fntrace.tsv (local, never in git:
addr, name, route, calls, first, last, callers by count). `fntrace.py show ADDR` prints a function's line. naming.py context adds it per
function ("not reached on the routes" when probed and never called). About 22 min (the probe build of ~400 names is most of it). Run it
in the checkout the nightly uses after new functions are matched or renamed (the file is per checkout).
probegen since 2026-12-29: a definition that calls itself or takes its own address keeps a prototype under the original name; the
trampoline copies only the argument words the function takes (a 64-bit one two, variadic 32) into a zeroed buffer in its own frame and
passes that to probe.c and the real call (32 words read past the arguments ran off the top of a thread's stack: FUN_001a7b70, frame 151).
Scenes and input (2026-12-29, user request): the probe also counts calls per (function, scene), g_sceneId at the call, with the
number of active frames and up to 16 spans of consecutive frames (more counted), and samples g_sceneId every frame (port_probe_frame)
for the scene timeline. fntrace.py writes build/trace/fnscenes.tsv, build/trace/scenes.tsv and build/trace/fnsummary.tsv (every
probed function's line; `fntrace.py summary` rewrites it). The line adds, per route, the scenes a function ran in (the label from the
local analysis/notes/SCENES.md where present, quoted and marked "label from notes, unverified": a hint, user decision 2026-12-29): "1 call on each of N active frames (range a-b, S spans)" or "N calls on F active
frames, x per active frame (...)", "active on every frame of the scene" only when it was (from the per-frame timeline; at >= 95%
"active on F of the scene's S frames"), and `input: k of m spans start within 8 frames of a scripted press (buttons)` when at least
3 spans and 60% of them follow a press of the route's pad script. naming.py's context describes these fields for `trace:` items.

## Struct layout rows (config/struct_layout.tsv, scripts/layoutcheck.py; 2026-12-29)
`TYPE<TAB>FIELD<TAB>OFFSET<TAB>SIZE` (hex) for struct fields the code relies on, append only (`layoutcheck.py add TYPE FIELD` takes the
values from the header). Checked three ways: `layoutcheck.py model` against scripts/struct_ranges.py's model of include/*.h
(build/struct_members.tsv); CodeWarrior compiles `layoutcheck.py gen`'s assertion file (one negative-array typedef per row) before
slps.elf is linked (build/layout/mwcc.ok, through scripts/gap.sh: a wrong row is an "illegal constant expression"); the port build
compiles it with the game units' rule (GAMECPP, LONGFIX: long is 8 bytes, -malign-double) before kofxi is linked
(build/port/layout.ok). Two seed rows (Actor.posY, Task.fn).

## Struct tier (scripts/structtier.py, `batch.sh --tier struct`; 2026-12-29)
Raw-offset accesses in matched C (`*(int *)(o + 0x238)`, `((short *)(p + 8))[i]`) replaced with struct fields, one source file per item,
the code byte-identical (prompt approved 2026-12-28). `structtier.py build` writes config/struct_items.tsv (id, unit, accesses, status
todo|done|nochange|failed, converted, note): one item per matched unit (every queue function in it matched, no nonmatching/ attempt, no
INCLUDE_ASM, no port_verified/port_pending row) with at least 3 raw accesses, 3..80 accesses first by count, bigger units after (253
items). Per item batch.sh writes the context (`structtier.py context ID` -> build/structtier/ID.md: the rules; every access with its
line, type, base and offset; candidate structs of include/*.h whose size covers the largest offset, with their members at those
offsets; the current layout rows; the other users: every raw access in src/ with the same access type and offset; the source), runs one
agent (READ_MODEL opus, READ_TIMEOUT 3600 s, READ_TURNS 150; tools Read/Grep/Glob/Edit/Write, `fn.py check`/`info`, `make verify`,
`layoutcheck.py add`/`model`), then `KOFXI_TIER_APPLY=1 structtier.py gate ID PRE`: only src/UNIT.c, the item's candidate headers and
appended layout rows may change; fewer raw accesses than at PRE; then layoutcheck model, make verify MATCH (with the CodeWarrior layout
check), structguard, passthrough census --check (portstale too), the port build (gcc layout check) and native-fight. Pass -> commit
`struct: UNIT N accesses -> fields`; otherwise every touched file is restored and only the item's status is committed (`struct: UNIT
item ID failed|nochange (...)`). An agent interrupted by a timeout or usage limit: its edits restored, the item stays todo. Result per
item: build/structtier/ID.result.txt. TIER_NATIVE=0 / TIER_PORT=0 skip native-fight / the port build (test-batch.sh only).

## Permclean tier (scripts/permcleantier.py, `batch.sh --tier permclean`; 2026-12-29)
One function of docs/PERM-CLEANUP.md per item rewritten as plain C, byte-identical (prompt approved 2026-12-28). `permcleantier.py peek`
takes the worst-scoring row with artifacts, not done, in a matched unit (as the struct tier), not tried before (config/permclean_attempts.tsv:
addr, name, date, result, note). Context (build/permclean/ADDR.md): the rules, each artifact with its line, the function, three done
functions' permclean comments as examples. Same agent setup as the struct tier (no layoutcheck). Gate: only src/UNIT.c, and in it only the
function and the comments directly above it (the rest of the file compared with the function cut out); a `/* permclean: ... */` comment
at the function; fn.py check MATCH, make verify MATCH, census, port build, native-fight. Pass -> docs/PERM-CLEANUP.md regenerated, commit
`permclean: UNIT NAME (ADDR)`; otherwise the unit restored and the try committed (`permclean: UNIT NAME (ADDR) failed (...)`).

## Readability tiers at night (overnight.sh; 2026-12-29)
After the naming and member naming phases overnight.sh runs `--tier struct` then `--tier permclean`, each up to tonight's cap:
NAMING_NIGHT (3 bundles of 40 names since 2026-12-30; was 1), STRUCT_NIGHT (0 since 2026-12-29: held until its files are consolidated; was 5), PERMCLEAN_NIGHT (10 functions since 2026-12-30, was 5; all three passed into the unit by nightly.sh when set); the user's start values, raised only after a
review of the first morning's commits. A cap counts this overnight run's `<tier>: ` commits since its start (restarts after a usage limit
keep the count). A tier at its cap counts as empty for the permuter-only fallback. Every commit of a tier starts with `<tier>: `, so a
night can be reverted per tier (`git log --since=... --grep '^struct: '`). Tested by test-batch scenario group `readtier` (struct: a
code-identical conversion committed, a breaking one and an edit outside the item restored; permclean: a comment-only rewrite committed,
an edit outside the function restored) and `naming` (evidence rules).
A native-fight probe-build failure in either gate (scripts/native_fight.sh exit 4; 2 is a route failure, 1 a difference) is a
tooling error, not the item's (user, 2027-01-02, after stale config/native_fightpath.txt names failed all ten permclean items of
2027-01-01): the gate restores the item (its edit kept as build/<tier>/<id>.tooling.diff), records and commits nothing, exits 4,
and batch.sh stops with code 6, which overnight.sh does not restart. fn.py rename rewrites config/native_fightpath.txt (naming.py
commits it). Tested in `readtier` (a stub native-fight exiting 4, both tiers) and `naming` (the list follows a rename).

## .gitignore guard (scripts/ignoreguard.sh; 2026-12-09)
The ignore rules are what keeps the ELF, ISO, game data dumps (build/scripts/), extracted assets, asm/, PCSX2 .pnach files and the
compilers out of git. `scripts/ignoreguard.sh` checks them: 30 path names that must be ignored (build/..., orig/..., SLPS_256.60,
analysis, *.elf, *.iso, *.pnach, asm/, assets/, *.bin, *.s, *.o, out/, logs/, tmp/, .venv/, tools/compilers|bin|dl|mwccgap|wibo,
include/macro.inc, src/auto/, calib/gap/asm/) and 8 that must not be (src/*.c, include/*.h, scripts/, docs/, config/, nonmatching/,
tools/compilers/.gitkeep, .gitignore). It runs `git check-ignore` in an empty scratch repo holding only copies of .gitignore and
info/exclude, so symlinked orig/analysis/tools entries, the user's global excludes and test-batch's env excludes play no part.
On a miss it prints `!!!!!! .gitignore GUARD ...` with the paths and exits 1. Callers: batch.sh pre-flight, before any pre-flight
commit (exit 3, loud line) and scripts/hooks/pre-commit (commit aborted; the hook is .git/hooks/pre-commit -> scripts/hooks/pre-commit).
Tested in test-batch group guards (pre-flight refusal, hook refusal). To add a path: append it to MUST or MUSTNOT.

## Function statcheck (scripts/fnstat/; 2026-12-10)

`python3 -I scripts/fnstat/fnstat.py build|install|capture|uninstall|pnach|compare|selftest` runs one matched function natively
(gcc -m32 freestanding, EE RAM mapped at the PS2 addresses, data symbols --defsym'd to them, callees without matched C stubbed) on a
PCSX2 RAM image taken at its entry through a PINE-armed EE hook, and diffs the RAM with PCSX2's after the same call (rz and rn MXCSR
modes). PINE-side commands are stdlib only and run inside the PCSX2 flatpak (`flatpak enter`). `selftest` needs no emulator (fake PINE
server). Batch: `scripts/fnstat/batch.py build|run|report` over scripts/fnstat/targets.tsv (26 functions; mx/rz/rn rounding modes;
port-layer C in scripts/fnstat/rt/ps2lib.c). Call filters: `--moving` / `--nonzero OFF,...` are tested in the EE hook (rejected calls
are not parked), `--when EXPR` in Python (each rejected call parks the EE briefly); `--timeout` bounds the whole search. Details, flatpak steps and limits: docs/PORT-STATCHECK.md. Outputs in build/fnstat/ (gitignored; captures are 31 MB each).

## Native compiler (MWCC=native; tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native; 2026-12-11)

The native x86-64 build of mwccps2 b198 from sozud/mwcc-decomp (CC0). Optional, never the reference: `make verify` and every tool keep
`mwccps2.exe` unless `MWCC=native` is set. On 2840 objects (every unit and saved attempt) it agrees with the exe on 2774, differs on 62
(register allocation, from b198's stack residue) and crashes on 4 (`not implemented: IRO_UnpromoteTypesLinear`). Findings and plan:
docs/PRIOR-ART-2.md.
- **Setup** (local, gitignored; no download: our exe has the SHA-256 the build checks):
  1. `git clone https://github.com/sozud/mwcc-decomp ~/re/prior-art/mwcc-decomp`;
  2. `mkdir -p orig/PS2_3_0_1_b198 && cp <repo>/tools/compilers/mwcps2-3.0.1b198-051011/{mwccps2.exe,LMGR8C.DLL,LMGR326B.DLL} orig/PS2_3_0_1_b198/`;
     `python3 tools/mwccps2/b198/get_orig.py` then only verifies the digests;
  3. without lld (not installed here), three edits in the clone's `tools/mwccpsp/native_glue.py`:
     - `LINK = [os.environ.get("NATIVE_LD", "-fuse-ld=lld"), "-lstdc++", "-lm"]`;
     - the undefined-symbol regex `undefined (?:symbol: |reference to \`)(...)`;
     - skip `-Wl,--error-limit=0` when the linker is bfd;
  4. `NATIVE_LD=-fuse-ld=bfd python3 tools/mwccps2/b198/native_b198.py -j 8 -o build/PS2_3_0_1_b198/mwccps2` (clang, about 3 min);
  5. `cp build/PS2_3_0_1_b198/mwccps2 <repo>/tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native`.
- **gap.sh**:
  - `MWCC=native` runs the native through mwccgap without wibo; everything else is unchanged (fixed environment, symlinks, size floor,
    pads).
  - `MWCC_UB_FILL=operand=0xN` (native only) sets the value the native uses for the residue (default 0).
  - The native ignores the environment pad.
- **`python3 -I scripts/nativecheck.py [-j N] [--set src|nonmatching|all] [--only GLOB] [--pad N,...]`** builds every file with both
  backends and compares the objects (build/nativecheck/report.tsv; objects kept only for differences). Rerun it after rebuilding the native.
- **`python3 -I scripts/ubprobe.py [ADDR ...] [-j N]`**: residue probe for parked rows.
  - It records the exe's residue words under ptrace, with the same argv and environment as gap.sh. The two read sites are 0x4D006F and
    0x4D00A4.
  - It checks that replaying them into the native gives the exe's object.
  - It then searches residues on bit 3 of the operand flags and scores each new object against the target.
  - Verdicts: RESIDUE_MATCH (the attempt matches under some residue, so the C is right and the layout is not: scan pads/sizes with the
    exe), RESIDUE_GAIN, NO_EFFECT, SKIPPED (replay did not reproduce the exe).
  - Output in build/ubprobe/report.tsv.
- **`python3 -I scripts/declsweep.py [ADDR ...] [-j N]`** tries a parked attempt's declaration order (block reversed, adjacent swaps)
  plain and combined with the row's best single pragma from build/optsweep/parked_sweep.tsv. Builds go through gap.sh with the exe.
  Report in build/declsweep/report.tsv, the best source in build/declsweep/<unit>/best.c.

## Compiler-guided diagnosis (scripts/explain.py, patches/mwcc-diag; 2026-12-14)
The native compiler built with patches/mwcc-diag (README there: local clone `~/re/mwcc-diag`, installed as the usual
`mwccps2.native`) records its back-end decisions when `MWCC_DIAG=<absolute file>` is set (gap.sh passes it through for
`MWCC=native`): pcode after every pass and after layout (byte offsets), the colouring order with each node's register and
the registers its neighbours already held, every scheduler pick with the ready list's tie-break values, every delay-slot
fill. Off, it is the same compiler (nativecheck: identical objects on all 2856 builds, with the record off and on).
- **`python3 -I scripts/explain.py ADDR [--src FILE] [--size N] [--all] [--keep] [--no-residue]`**: compiles the attempt
  (default nonmatching/fun_<addr>.c; `--src` takes any copy inside the repo with the same file name, for variants in
  build/scratch/) with the exe, records the exe's stack residue under ptrace and replays it into the diagnostic native (as
  ubprobe.py; it says so when the replayed object is the exe's, and warns when not), lines the object up with the target
  word by word (by the final layout offsets) and explains each differing word:
  - a register: the virtual register and C variable behind it, its colouring position, who already held the target's
    register (and so which of the two must be created later), or that a callee-saved register was added in colour order;
  - a delay slot: own block, moved, or copied from the branch target, against what the target's slot holds and whether
    the target moved or copied it (a target block with one predecessor is moved into the slot, two or more copied);
  - a missing word that the target copied into a branch-likely slot (the target's block had a second predecessor);
  - an order difference: the scheduler pick that put ours first, both instructions' ready-list values and the first rule
    that separated them;
  - branch offsets that follow a length difference are not listed (shown with `--all`).
  Output on stdout; `--keep` leaves the record and objects in build/explain/<unit>/. Pilot results: docs/LOG.md 2026-12-14.

### Every parked row (scripts/explain_all.py, config/parked_diag.tsv; fn.py explain)
`python3 -I scripts/explain_all.py [-j 8] [--notes] [--deferred] [--only ADDR,...]` runs explain.py on every parked row with a
saved attempt (about 8 s for 129 rows at -j 8, CPU only) and writes config/parked_diag.tsv: addr, group, easy, finding categories
with counts, and the first finding per category on one line. explain.py `--json FILE [--quiet]` gives the findings, each with a
category: `reg-taken` (the wanted register was held by an earlier-coloured interfering node), `reg-lowerfree` (free, but a lower one
was chosen), `reg-callee-order` (callee-saved registers handed out in colour order), `reg-physical` (an argument/return register
before colouring), `reg-postcolour` (an instruction made after colouring); `slot-move` / `slot-copy` / `slot-own` /
`missing-copied-slot` / `branch-likely` (delay-slot filler: b198 moves a single-predecessor target block's first instruction,
copies it into a branch-likely slot when the block has two or more predecessors); `nop-align` (label alignment, PARKED-GROUPS N),
`nop-branch`, `nop-hazard`; `sched-tie` / `sched-pressure` / `sched-dag` / `sched-notready` (the scheduler's pick rule), `moved`
(a missing and an extra word that are the same instruction, registers and relocated immediates aside), `order`/`order-block`;
`operand-order`, `sign`; and the unexplained `opcode`, `imm`, `missing`, `extra`, `extra-nop`. The row's group: the most frequent
structural group (register findings decide only a register-only row, F; operand order is ignored next to register findings), or `-`
when unexplained words outnumber explained ones; `easy` = at most 3 findings, all explained, at least one structural; `swap` =
register-only, at most 3 findings. parked_survey.py takes the group from it (group_src `explain`) after config/parked_groups.tsv
and before the PASS-PLAN table and note keywords. `--notes` puts a `[explain DATE: group ...; categories; first finding]` prefix on
each row's queue note (replacing the previous one). `fn.py brief` prints the row's diagnosis; batch agents rerun it with
`python3 -I scripts/fn.py explain ADDR [--all]` (src/<unit>.c after `start`, else nonmatching/), since their allowed tools are fn.py
and dis.py. Rows the native cannot compile (`#pragma opt_unpromotetypes`: IRO_UnpromoteTypesLinear is not implemented in the
native) are `error` with that reason.

### Solvers (scripts/colorsolve.py, SLOTCFG; patches/mwcc-diag 0003-0004; 2026-12-14)
Two more records from the diagnostic native: `SLOTCFG B<n> B<succ><-B<pred>,...` before each delay-slot fill (the predecessor lists
the filler sees; `/0` marks an empty block), and `IGRAPH class C k K first F end E` with one `g<i> cost deg fl var adj ...` line
per node (the interference graph simplify starts from) plus `IGCOST i:cost ...` (the spill costs, computed after the first
simplify scan).
- Delay slots: explain.py states the rule against the real lists (`[the branch target B10 has predecessors B6: one, so its first
  instruction is MOVED ...]`). `scripts/slotcorpus.py [-j N] [--no-build] [--examples KIND]` re-measures it over the matched code (2026-12-16: 2690 units, 1726 conditional branch-likely copies, 2400 moves, 95% following "one predecessor: move, two or more: copy"; 215 do not and are not understood yet, `--examples "move preds=2 other-code"` lists them); in 371 copies the second predecessor is an empty block, the rest of a branch whose last statement is a call (`if (c) { f(); }` before the join). 0x145130 is still open: its else block needs a second
  predecessor and none of 20 shapes tried gives one (docs/LOG.md).
- `python3 -I scripts/colorsolve.py ADDR [--src FILE] [--summary]` (agents: `fn.py colorsolve ADDR`): compiles with explain.py,
  replays BE_SimplifyGraph in Python (float32 cost/degree ratios, index-order scans, spill list from the last scanned) and checks
  that the replay gives the logged colour order (it did on all 92 parked rows with register findings). Then for every "colour X
  before Y" finding it tries a creation-order change (Y numbered before X) and the smallest single spill-cost change of X or Y,
  and prints the C-level fix: a temporary to turn into a declared variable (with the temporary's defining instruction, e.g.
  `zext @72, i, 8`), a declaration to move, or a use count to change. explain_all.py puts the summary in config/parked_diag.tsv
  (6th column) and fn.py brief prints it.

## Similar matched functions (scripts/similar.py; 2026-12-17)
The idea comes from the Snowboard Kids 2 decomp ("The Long Tail of LLM-Assisted Decompilation"): late in a project, the C of the
*matched* functions most similar to an unmatched one is the best reference an agent can get (the same compiler wrote both).
`python3 -I scripts/similar.py ADDR [-n N] [--c K] [--max-chars C]` (agents: `fn.py similar ADDR ...`) turns each function's target
words into normalised opcodes (mnemonic only: primary opcode plus the funct/fmt/sub-op fields; registers, immediates, offsets and
call targets dropped) and ranks the `matched` queue rows whose C is in src/ by Levenshtein distance normalised to 0..1 (score = 1 -
distance / longer length, as ethteck/coddog), bit-parallel (Myers/Hyyro) on Python ints. Prefilter: length ratio >= 0.5, call counts
within half (at least 2 apart), same fpu flag (dropped if it leaves fewer than N). One query takes ~0.2 s; `--open` writes the top N
of every open row to build/similar_open.tsv in under a second.
- Check on 20 random matched functions: a top score >= 0.45 was the same family every time (scene_Id307_* screens, MainMenu_A/B/F,
  challenge_judge*, actor partner checks, KeyConfig/settings pages, net_draw* lists, heap_alloc*); below 0.4 the hits are generic
  look-alikes. 2026-12-17: 51 of 163 open rows have a hit >= 0.45 (26 >= 0.6).
- Wired in: `fn.py info` lists the top 3 (`(weak)` below 0.45); `fn.py brief` (the parked-tier prompt) appends the C of the top 2
  scoring >= 0.45 (`similar.py --prompt`, 4000 chars each at most); the match-function skill says to read them first.


## Pick order, claim checks and the colouring tier (scripts/claimcheck.py, scripts/colortier.py; 2026-12-18)
- **Pick order** (`fn.py peek --tier parked`): rows in config/parked_order.txt first; then rows whose newest note names a concrete untried
  change or an unverified claim (`next_step()` in fn.py: "next step", "CODE MATCHES", "should be a full match", "unverified", or a `Next:` /
  `Untried:` clause that names a source change, not only "permuter" or "find a way"); then structural rows with a matched function of similar
  target code (scripts/similar.py score >= 0.45, build/similar_open.tsv, refreshed by `similar.py --open` in every pre-flight); then the rest;
  by best % within each. Register-only rows at >= 99% get no Opus attempt at all (the colouring tier and the permuter take them).
- **Claims are unverified** until `fn.py check` prints MATCH (0x13A500, 2026-12-18: a "CODE MATCHES" note hid a wrong data table and three
  rotated registers). `fn.py brief` prints an `UNVERIFIED CLAIM` line for such a note. `scripts/claimcheck.py ADDR... | --all | --list`
  builds the saved attempt of a row whose note (or the attempt's header comment) claims a match: a match is done and committed (`match: ...
  verified by claimcheck`, exit 10); otherwise the note gets `[claimcheck DATE: the saved attempt builds to N%, not a match; the claim is
  unverified]`, queue_pct is raised only if higher, and that is committed (`queue: claimcheck ...`). Once per version of an attempt
  (build/claimcheck.tsv). batch.sh runs it on the parked row after each parked-tier attempt and with `--all` in pre-flight (CLAIMCHECK
  replaces the command; exit 3 = tree not restored stops the batch).
- **Colouring tier** (CPU only, no Claude): `scripts/colortier.py [ADDR...] [--min-pct P] [--max-min M] [--rounds N] [--list]`. For each open
  register-only row (docs/PARKED.tsv), colorsolve.py --json on every function of the unit, then variants: a declaration moved before or after
  the other of a "colour X before Y" pair of declared variables (and all such moves together); for a pair with no variable of its own, the
  statements that mention the source names its value is made from (colorsolve `ysrc`/`xsrc`, through the nodes' definitions) moved up (Y) or
  down (X) by one and two statements in their block. Each variant compiles standalone (build/ct/) and is compared word by word; the best that
  differs in fewer words is the next round's base (3 rounds). A variant equal to the target goes through scripts/trysrc.py (fn.py start,
  check, make verify) and is committed `match: ... via colortier`. Not applied, reported: spill-cost changes (a use count has no mechanical
  source form), parameter pairs (the parameter list fixes their numbers). Reports build/colortier/<unit>.txt, tries build/colortier.tsv
  (once per version of an attempt). Runs in batch.sh pre-flight and in scripts/permute_only.sh before the workers start, COLOR_TIER_MIN
  minutes at most (default 20, 0 skips; test-batch exports 0).
- scripts/trysrc.py: the shared try-a-source helper of both (write nonmatching, fn.py start, check; on a match fn.py done and a commit, else
  rollback like permport).
- Pilot (2026-12-18, the 18 register-only rows at >= 99%): no match; see docs/LOG.md.
- test-batch (group parked): register-only >= 99% row skipped although listed first, a planted `Next:` note picked first, the brief's claim
  warning, claimcheck on a planted claim (annotated, committed, a second run does nothing), the pre-flight and parked-outcome hooks with a stub
  (exit 10 counted as a match, exit 3 stops), colortier.py on one row; group permute: permute_only.sh runs the colouring tier, then the worker.
- **opt_unpromotetypes in the diagnostic native** (not done): sources with `#pragma opt_unpromotetypes on` (0x13A500 and one more in src/;
  nonmatching 0x33BB40, 0x347AA0) stop with `not implemented: IRO_UnpromoteTypesLinear (0x0056D3E0)`, so explain/colorsolve/colortier
  cannot see them. It needs the b198 functions IRO_UnpromoteTypesLinear (0x2E0 bytes), IRO_MarkUnpromotableTypesLinear (0x161),
  IRO_MarkWalker (0x56D860, 0x460), IRO_CPTypeChecker (0x56DCC0, 0x764), IRO_SignedType (0x56EF90, 0x110), IRO_UnsignedType (0x56F0A0),
  the helper at 0x56F1B0 and probably IRO_is_CPtypeequal (0x56EE20, 0x130), about 4.9 KB of x86, decompiled into ~/re/mwcc-diag (the other
  callees are there already: CInt64.c, IroUtil.c, CParser.c). UnpromoteTypesLinear itself is decoded: optional mark pass; for every linear
  node `rtype = unk18`; a typecast (Op1Arg, nodetype 0x32) whose unk18 equals its child's (or IRO_TypesEqual), not flag 0x80, cut out with
  IRO_LocateFather_Cut_And_Paste_Without_Nopping becomes a Nop (expr NULL, IROLF_Reffed cleared); an int constant gets
  `u.node->rtype = unk18`. The mark pass and the CP type checker are the bulk.

## Port-row guard (scripts/portguard.py; 2026-12-25)
batch.sh run_item, after the item's make verify: when the item changed nonmatching/<unit>.c of a unit with a config/port_verified.tsv or
config/port_pending.tsv row (a match needs nothing: byte-identical), the row's mipsdiff recheck (stored recipe, PORTGUARD_TIMEOUT 3600 s)
runs. 0 differences: the change stands and the rechecked rows are committed (`port: recheck after ADDR`). Differences, or a recheck that
did not run or finish (e.g. the checkout lacks the base images under build/mipsdiff/, local and never in git): the previous attempt, its
config/queue_pct.tsv value and the port tables are restored, the rejected attempt goes to build/rejected/<stamp>-<unit>.c with the recheck
summary and the diff in .txt, the row note starts "higher score rejected: behaviour differs (...)", commit `port: ADDR change rejected:
behaviour differs from the original (mipsdiff)`. A tree it cannot put back stops the batch (exit 4). Origin: the parked tier's unsigned
ue/ve attempts of 0x3177C0/0x318350/0x316BB0 (higher %, sltu where the target has slt). Test: scripts/test-portguard.sh (~3 min, its own
worktree; skipped without build/mipsdiff/argdump), run by every test-batch pass.

## Port-fixes list (scripts/portfixes.py, config/port_fixes.tsv; 2026-12-21)
Every path that commits code runs one post-commit step: `scripts/portfixes.py baseline` before, `scripts/portfixes.py record LABEL` after.
batch.sh: baseline at pre-flight start, record `pre-flight` after its hooks (finish_done, permport, merge tier, claimcheck, colortier),
record of the item before at the top of every loop iteration (todo, retry, parked, with the parked tier's claimcheck), and once after the
loop; naming/members iterations take a fresh baseline instead (renames change census keys, not code). permute_only.sh: around colortier.
`record` runs `passthrough_census.py --keys` (every gated finding, known or not) and appends each src/ finding that was not in the baseline
and is not already listed to config/port_fixes.tsv (date, label, commit = the last commit since the baseline that touched the file, unit,
function, kind, subject, detail, status `open`), commits it `port: fixes list after LABEL`, and makes the current state the baseline.
The match stands; a failure is logged loudly and never stops a batch. Rows are fixed like census findings (the real parameter or return;
include/port.h marks; a reviewed entry in config/passthrough_known.tsv), then their status is set by hand. Origin: the 0x1789E0 match
(2026-12-20) declared gfx_queueSprite in another order; the census only caught it at the next merge. test-batch group `portfix`.
Port checks (scripts/portunit.py, 2026-12-22), in the same `record`: each src/*.c unit added or changed since the baseline commit is
compiled alone with the port's flags (`make -C port build/port/gobj/src/<unit>.o`, no link; kind `port-compile`, subject the
undeclared function when that is the error), and its functions are compared with what the port already runs: a recompiled stopgap
of config/port_recomp.tsv (`port-recomp-dup`), a function the platform layer defines in port/**.c (`port-host-dup`), and a
config/port_verified.tsv attempt row for the unit (`port-verified-replaced`). Origin: the 2026-12-22 master merge, where five net
units matched that day called functions without a declaration (the port's gcc refuses), 0x1A7B70 duplicated its stopgap and
0x17A260's attempt row was left over; nothing saw them until the next port build. Same rows, same status handling; the match stands.
EE hardware census (scripts/hwcensus.py, 2026-12-28), in the same `record`: `hwcensus.py --keys` lists the src/ functions whose
original code forms an EE/VU/GS register address but whose C spells it raw (`hw-raw`: a literal or an unrouted symbol, a bad memory
access in the port) or nowhere (`hw-computed`). A raw literal of a register include/ee_hw.h names is rewritten in place
(`hwcensus.py --fix FILE`: `*(volatile T *)0xADDR = v` -> EE_HW_W32(NAME, v), a read -> EE_HW_R32(NAME), `#include "ee_hw.h"` added),
`fn.py check UNIT` must give MATCH, and the file is committed `port: EE_HW spelling in UNIT after LABEL`; otherwise it is restored
and listed. Unnamed addresses, symbols and computed ones become rows (add the register to ee_hw.h, or fix by hand). Origin: the
adopted 0x31B5E0 and 0x31BDA0 (2026-12-27) polled D2_CHCR through `*(volatile int *)0x1000A000`, and the port trapped at frame
3824 of the Practice route; test-batch ran the census but only at the next full pass. test-batch group `portfix` (scenario hwfix).

## Generated-file check (scripts/regen_check.sh; 2026-12-21)
Regenerates config/splat.yaml and config/symbol_addrs.txt from their inputs (build/labels.json via make, config/cfiles.tsv,
calib/symbols.tsv) and compares; exit 1 on a difference, working copies put back (`--fix` keeps the regenerated ones; then make split,
make verify, commit). test-batch runs it on every pass (quick and full). docs/QUEUE.md is left out: scripts/gen_queue.py also reads
analysis/notes/SCENES.md (the private notes repo behind the analysis/ symlink) and keeps QUEUE.md unchanged without it, so it is not
determined by committed state; regenerate it on master by hand after a merge that changes labels or units (CLAUDE.md). Origin: the
2026-12-21 merge resolved a splat.yaml conflict by taking master's side, which dropped 76 relabelled cut points (make verify still
MATCHed: cuts do not change the image); test-batch's fresh build caught it.

## Save-style census (scripts/sqcensus.py, config/sq_lib_known.tsv; 2026-12-21)
CodeWarrior saves callee-saved registers with `sq`, every GCC-built library here (Sony, libc, CRI, network) with `sd` (docs/CLASSIFICATION.md
'Update 2026-12-21'). `python3 -I scripts/sqcensus.py [--check]` lists library-labelled functions (build/labels.json minus
config/false_starts.tsv) with an `sq` save of s0-s7/fp/ra to the stack; `--check` exits 1 on one not in config/sq_lib_known.tsv (addr, reason).
`passthrough_census.py --check` runs it, so test-batch does on every pass. A new finding: relabel it game in config/label_overrides.tsv after a
look at callers and callees (a pilot compile settles it), or list it as a reviewed exception (0x129B68: Sony region, CRI callers only).

## Register pass-through census (scripts/passthrough_census.py, config/passthrough_known.tsv; 2026-12-13)
Finds C that matches only because a MIPS register carries a value the C does not name: a function reading an argument
register its C does not declare (`reads`), a caller using the v0 of a function whose C is void (`void-used`), a call with
fewer arguments than the callee reads (`short-call`, with what the register holds at the call). `python3 -I
scripts/passthrough_census.py [--src-only | --nonmatching-only] [UNIT ...]` (under a second; build/passthrough/census.tsv).
Float registers count (f12..f19, f0); callees without C are judged by the unit's own declaration (decl-* kinds); entry
reads use CFG liveness too, and a register no caller sets is reported as `uninit-local` (informational).
`--check` exits 1 on a finding not in config/passthrough_known.tsv (decl-mismatch and uninit-local are not gated);
`scripts/test-batch.sh` runs it on every run, quick (also when no scenario is needed) and full (2026-12-14; the script maps to no scenario in tb_groups.py).
Fix a finding in the C (the real parameter or return; `make verify`), or, when that cannot match, mark the place with
include/port.h (PORT_RETURN / PORT_ONLY / PORT_TYPE / PORT_FIX: empty under CodeWarrior) and say why. Only a reviewed
false positive goes into passthrough_known.tsv. docs/PORT-STATCHECK.md 'Register pass-through'.
`--check` also runs scripts/portstale.py --check (port verifications whose attempt source changed or has no hash) and
scripts/addrcheck.py --check (attempts referring to a global address the original never forms; config/addrcheck_known.tsv):
docs/PORT.md 'Verifying attempts' (2026-12-20).
`decl-order` (gated, 2026-12-20): a declaration with the definition's integer/float counts in another order (byte-identical on the
EE, wrong arguments on the port's i686 stack); declarations inside `#ifdef __MWERKS__` are skipped (the port never sees them).

## Native checks (scripts/probegen.py, scripts/nativediff.py, scripts/native_fight.sh; 2026-12-27)
Matched functions built natively by the port, against the original MIPS in ee.py on the port's own state: a probe build
(`make -C port probe PROBE=...`, build/port-probe/kofxi) captures the arena, arguments and results around each listed
function's calls (port/tools/probe.c, PORT_PROBE_DIR), and nativediff.py runs the original from each capture and compares writes
and result. `scripts/native_fight.sh` is the standing fight-path check (config/native_fightpath.txt; Practice hit route and
attract demo; exit 0/1/2, 3 skipped without port/local.cfg), run by every `scripts/test-batch.sh --full` (a
difference fails it). Details, limits and the negative control: docs/PORT.md 'Native checks'. The census kind
ret-passthrough (passthrough_census.py) covers the class it found first statically.

## Item cost cuts (2026-12-22)
Measured over the 93 headless items of the 2026-12-21 night: Sonnet median 1.4M cache-read tokens per item (36 turns), parked Opus
8.8M mean (88 turns); every turn re-reads the conversation, so turns and large tool outputs are the cost. Changes:
- **docs/MWCC-LEARNINGS.md** (< 10 KB, CodeWarrior patterns only: no function names, scores or commits) is what agents read every
  item; docs/MATCHING-TIPS.md (77 KB) stays the evidence archive, grepped, never read whole. Passes keep both (agents edit neither).
- **`fn.py explain` is brief by default** (`scripts/explain.py --brief`): one entry per root cause with the word offsets it covers,
  largest first, at most 12 (`--max-groups`); the per-word output goes to build/explain/<unit>.txt; `fn.py explain ADDR --full`
  prints it (60k -> 3.4k characters on a 1008-byte row).
- **`fn.py info` skips the m2c draft** when the row has a nonmatching/ attempt (`fn.py start` seeds src/ from it; `fn.py draft` prints
  the draft).
- **Skill output rules**: grep with `-m`/`-c`/`-l`, by name, one pattern family per call; never Read whole large files.
- **Turn guard** (scripts/turnguard.py, PreToolUse hook in .claude/settings.json): during a batch item (batch.sh sets KOFXI_ITEM and
  clears build/turnguard/), `fn.py check` appends its unit's mean match % to build/turnguard/progress.tsv; after TURNGUARD_MAX (40) tool
  calls without a better result the hook denies every call except fn.py fail/done/rename/status, git add/commit/status/diff/log/show
  and Read/Write/Edit (plus TURNGUARD_CHECKS = 2 more `fn.py check`), with a reason that says to record the best attempt. A match
  lifts it. batch.sh logs `turn guard: hard stop on ADDR after N tool calls`; every stop is in build/turnguard_stops.tsv. Opus attempt
  limits are unchanged. Interactive sessions are unaffected (no KOFXI_ITEM). test-batch group `guards`.
- **Commit guard** (scripts/commitguard.py, PreToolUse hook on Bash in .claude/settings.json, 2026-12-25): during a batch item a
  `git commit` that includes a build input (src/, include/, calib/, config/cfiles.tsv, splat.yaml, symbol_addrs.txt, gap_pad.tsv,
  size_small.txt; from the index, the `git add` paths of the same command, or `-a`) is denied unless a passing `make verify` (also
  run by `fn.py check/done/fail`) recorded a fingerprint of those inputs (content hashes of every tracked or untracked file under
  them, build/turnguard/verified.json, written by `commitguard.py mark` from the Makefile's verify target) equal to the current one,
  and no staged input differs from its working-tree file. Docs-only commits pass; batch.sh's own commits are not tool calls; outside
  a batch item (no KOFXI_ITEM) it does nothing. Denials: build/commitguard_denials.tsv; a guard error allows the call and is logged in
  build/commitguard_errors.log. test-batch group `guards`.

## Real-hardware float harness (scripts/hwfloat/; 2026-12-28)
A test ELF that runs the 9 libvu0 functions, VU0 edge cases, last-bit sweeps, EE FPU cases and the soft double on the PS2, in
PCSX2 and in ee.py from the same stubs and inputs: `build.sh [--with-b] [MODEL]` (needs tools/ps2dev, `build.sh --unpack`;
hwfloat.elf is build A, the launcher's USB drivers, which wrote the SCPH-50000 result; --with-b adds hwfloat-B.elf), `pcsx2run.py
--close [--console[=A|B]]`, `compare.py model`, `compare.py A.bin B.bin [--only PREFIX] [--show N]`. Layout, cases, findings and the console steps:
docs/PORT.md 'Real-hardware float test harness'. Build outputs and results stay in build/hwfloat/ (they hold game bytes).
Self-check (`scripts/hwfloat/selfcheck.py`; `--record` after a deliberate change): gen.py's case-list hash equals
config/hwfloat_known.tsv's, the address scan is clean, build/hwfloat/cases.bin was built from that case list, and ee.py run on every
case against the stored result the record names (the hardware run since 2026-12-28; `--record [RESULT]` picks the latest
build/hwfloat/results/hw-*.bin of the current cases.bin, else pcsx2-*.bin) gives the recorded same/differ/no-model counts per
group; port/ps2rt/eefloat.c equals ee.py (eefloat_test.py); and, against a hardware result, every record where the hardware
and ee.py differ meets a rule outside ee.VU0_VALIDATED_RULES (so the port-row gate cannot verify through a path the model gets
wrong; a rule marked hardware too early fails it). ~10 s. test-batch runs
it on every full run and in quick mode when scripts/hwfloat/, scripts/mipsdiff/ee.py or config/hwfloat_known.tsv changed
(scripts/tb_groups.py maps scripts/hwfloat/ to no batch scenario and writes the self-checks a change needs to
build/test-batch/selfchecks); a missing local prerequisite (orig/, tools/ps2dev, build/hwfloat/) is a note, not a failure.
Float table (docs/PORT.md 'Float table'): `scripts/fdivcensus.py [--all] [--tsv OUT]` (the divider census,
config/fdiv_census.tsv), `build.sh --suite table` and `pcsx2run.py --suite table` (the table run, build/hwfloat/table/),
`scripts/hwfloat/table.py model [N]` (the stubs in ee.py against the groups) and `table.py make RESULT [--out PATH]`
(config/eefloat_table.txt from a hardware result only; an emulator table only to --out), `scripts/eefloat_table_c.py OUT.inc`
(the C copy, run by port/Makefile). The groups are defined once, in scripts/mipsdiff/eetable.py.
