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
