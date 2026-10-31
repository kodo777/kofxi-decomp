# KOF XI matching decompilation
Target: analysis/work/SLPS_256.60 (SLPS_256.60, VER 1.03). Background: analysis/notes/FINDINGS.md, analysis/notes/SCENES.md.
Goal: C that compiles to byte-identical code with the original Metrowerks CodeWarrior PS2 compiler.

# Rules
- Every claimed match must be verified by the build/objdiff, never by eye.
- Never commit the ELF, ISO, extracted assets, or generated asm/bin (gitignore them).
- Don't download compilers or tools without asking me first.
- Skip SSL/crypto/network library code unless asked.
- Log progress and decisions in docs/LOG.md.
- Never edit batch.sh or fn.py in place while a batch is running; write a new file and mv it over.
- Commit automatically after each verified milestone: a function matches, a tool or script works, or docs are updated after a finding. Use git add on specific paths, never -A. Write clear messages, e.g. match: setSceneId (0x1A0530). Never commit failing or unverified work except as an explicitly labelled wip: commit. Never push.

# Nightly routine
- Start: `systemd-run --user --unit=kofxi-overnight --working-directory="$PWD" scripts/overnight.sh 150` (survives closing the terminal; run `loginctl enable-linger $USER` once). It loops `scripts/batch.sh N`, and on a usage-limit exit (7) sleeps until 5 min after the "resets ... (Australia/Melbourne)" time in the item log, then restarts. Limits: MAX_RUNTIME (10 h), MAX_RESTARTS (6). Log: `logs/overnight-<stamp>.log`; follow with `journalctl --user -u kofxi-overnight -f`; stop with `systemctl --user stop kofxi-overnight`.
- batch.sh stops only on infrastructure-like misses (INFRA_MAX = 3 in a row: no result recorded, 0%, or an empty item log). Ordinary low-match items are parked and do not count.
- Pre-flight in batch.sh commits QUEUE.md, config/queue_pct.tsv and nonmatching/ bookkeeping, so a restart needs no manual cleanup.
- Morning: `make status` (read-only), `python3 -I scripts/fn.py parked`, `build/permuter/summary.txt` (port score-0 results by hand and verify with `fn.py check`), then report matches, bytes, Opus/permuter split, parks and failure types.
- Never edit batch.sh, overnight.sh or fn.py in place while one is running (see Rules).
