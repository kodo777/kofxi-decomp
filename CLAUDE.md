# KOF XI matching decompilation
Target: analysis/work/SLPS_256.60 (SLPS_256.60, VER 1.03). Background: analysis/notes/FINDINGS.md, analysis/notes/SCENES.md.
Goal: C that compiles to byte-identical code with the original Metrowerks CodeWarrior PS2 compiler.

# Rules
- Every claimed match must be verified by the build/objdiff, never by eye.
- Never commit the ELF, ISO, extracted assets, or generated asm/bin (gitignore them).
- Don't download compilers or tools without asking me first.
- Skip SSL/crypto/network library code unless asked.
- Log progress and decisions in docs/LOG.md.
- Destructive test commands (git reset/clean/checkout, appends to tracked files) in a worktree or other scratch copy: nothing may be able to run outside it. Start with `cd <absolute path> || exit 1` (or use `git -C` and absolute paths throughout), and check `git rev-parse --show-toplevel` is that copy before any reset.
- Never edit batch.sh or fn.py in place while a batch is running; write a new file and mv it over.
- Commit automatically after each verified milestone: a function matches, a tool or script works, or docs are updated after a finding. Use git add on specific paths, never -A. Write clear messages, e.g. match: setSceneId (0x1A0530). Never commit failing or unverified work except as an explicitly labelled wip: commit. Never push.

# Nightly routine
- Start: `make nightly-start` (N=150, HOURS=10 = overall runtime cap; or `scripts/nightly.sh start N HOURS`). It runs `scripts/overnight.sh` as the systemd user unit `kofxi-batch` (--collect, explicit PATH, systemd-inhibit; run `loginctl enable-linger $USER` once so it survives logout). overnight.sh loops `scripts/batch.sh N`; on a usage-limit exit (7) it sleeps until 5 min after the "resets ... (Australia/Melbourne)" time in the item log, then restarts. If that reset is past the runtime cap (e.g. the weekly limit) it keeps the permuter worker on the parked tier until the cap instead of stopping (scripts/permute_only.sh, no Claude calls). Permuter only, for days when the allowance is exhausted: `make permute-start HOURS=n` (unit kofxi-permute, log logs/permute-<stamp>.log; `make permute-stop`). Limits: MAX_RUNTIME (HOURS, default 10 h), MAX_RESTARTS (6). Pre-flight also starts the permuter worker (one, 3 jobs); when its queue is empty it permutes parked register-allocation rows for 3 h each (parked tier, docs/TOOLS.md). Check on it: `make nightly-status`, `make nightly-follow` (journal), `logs/overnight-<stamp>.log`, `make status`; stop: `make nightly-stop`. These targets work while a batch runs; other make targets refuse.
- batch.sh stops only on infrastructure-like misses (INFRA_MAX = 3 in a row): a tooling error in batch.sh's own steps (judged by exit code, e.g. diffkind; the item is requeued, not parked), no attempt recorded (no best % / 0%), an empty item log, or a final saved attempt that does not compile. The agent's transcript is never scanned (a mistyped tool call is benign). Ordinary low-match items are parked and do not count.
- Agent scratch notes go in `build/scratch/` (gitignored), written with Write/Edit; no other files are created in the repo. batch.sh moves untracked leftovers (scratch-like names, or 0-byte files outside src/ include/ nonmatching/ calib/ config/) to `build/stray/<stamp>/` and logs each; any other untracked file, or strays on 3 items in a row (STRAY_MAX), stops the batch with exit 4.
- Pre-flight warns loudly if the local mwccgap patch is missing (patches/, docs/TOOLS.md 'Local patches'). dis.py and fn.py print usage and exit 2 on bad arguments.
- Pre-flight in batch.sh also ports permuter score-0 results (scripts/permport.py: substitute, fn.py check, make verify, commit `match: ... via permuter`; a failed port is rolled back and left pending with a note in build/permuter/<name>/port.txt).
- `scripts/test-batch.sh [--reuse] [--keep]` tests batch.sh's stray/dirty-tree handling with a stub claude in a throwaway worktree (docs/TOOLS.md); run it after changing batch.sh, never while a batch runs.
- Pre-flight in batch.sh commits QUEUE.md, config/queue_pct.tsv, nonmatching/ bookkeeping and an interrupted attempt's symbol declarations (calib/symbols.tsv, config/symbol_addrs.txt, src/symbols.h; only if make verify MATCHes), so a restart needs no manual cleanup.
- Morning: `make status` (read-only), `python3 -I scripts/fn.py parked`, `build/permuter/summary.txt` and `build/permuter/*/port.txt` (score-0 results are ported by pre-flight; only ones left pending need a hand port, verified with `fn.py check`), then report matches, bytes, Opus/permuter split, parks and failure types.
- Never edit batch.sh, overnight.sh or fn.py in place while one is running (see Rules).
