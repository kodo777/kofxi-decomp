# Unattended matching (`claude -p`)

`claude -p` cannot answer permission prompts. The project allows only `git add *` / `git commit *` in `.claude/settings.json`; the skill's `allowed-tools`
frontmatter did **not** grant the other commands in the headless test (first run: blocked at `python3 -I scripts/fn.py next`).
The test that worked passed the commands on the command line:

    claude -p "/match-function" --permission-mode acceptEdits --max-turns 60 \
      --allowedTools "Bash(python3 -I scripts/fn.py *)" "Bash(python3 -I scripts/dis.py *)" "Bash(make *)" \
      "Bash(git add *)" "Bash(git commit *)" "Bash(git status*)" "Bash(grep *)" "Bash(ls *)"

(`--permission-mode acceptEdits` lets it Edit/Write files in the repo. No `cd`, no downloads, no destructive git, no push.)
To make plain `claude -p` and interactive runs prompt-free, the same patterns can be added to the `allow` list of `.claude/settings.json` (left to the owner of that file).

Headless test result: `FUN_001a0660` (scene 5 init) matched on the first attempt, commit 06822ab, verified independently afterwards (`make verify` MATCH, progress 8/2751).

## Batch runs
`scripts/batch.sh N [attempt-limit]` loops over the queue (one `claude --model sonnet -p "/match-function ADDR"` per item, explicit `--allowedTools` as above, `--permission-mode acceptEdits`),
logs to `logs/` (gitignored), and stops on: non-zero exit of claude (usage limit, per-item timeout `ITEM_TIMEOUT`, default 2400 s), dirty tree after an item (it first runs `fn.py recover`),
failing `make verify`, or 3 consecutive non-matches. It ends with `make verify` and the progress line. Failed attempts are committed as `wip:` and live only in `nonmatching/`
(outside the build), so master keeps passing `make verify`. Since 2026-10-29 the four patterns fn.py/dis.py/make/grep are in `.claude/settings.json`.

## batch.sh exit codes
0 all N items ran (or queue emptied); 3 dirty tree at start; 4 dirty tree after an item; 5 make verify failed; 6 three consecutive non-matches; 7 claude exited non-zero (usage limit, error); 8 per-item timeout. The agent keeps scratch notes in `build/scratch/` (gitignored) and creates no other files; batch.sh's `clean_strays` moves untracked leftovers (names with .tmp/.new/.bak/.orig/.rej, or 0-byte files outside src/ include/ nonmatching/ calib/ config/) to `build/stray/<stamp>/` and logs them; 3 items in a row with strays (STRAY_MAX) stops the batch with exit 4, as does any other untracked file.
