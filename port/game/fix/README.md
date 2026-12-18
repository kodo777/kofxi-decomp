# port/game/fix: native C for game units whose matched or saved source is MIPS asm

Each file here replaces the game unit of the same name in the port build (port/Makefile drops `src/<unit>.c` or
`nonmatching/<unit>.c` when `fix/<unit>.c` exists). Keep the function names and signatures of the original unit, say what the
asm does, and list the unit in docs/PORT.md's fnstat queue: none of these is trusted until fnstat compares it against PCSX2.
