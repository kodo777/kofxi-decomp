# mwcc-diag: diagnostic native mwccps2 b198

Patches on top of sozud/mwcc-decomp (CC0) commit 131c319, applied in the local clone `~/re/mwcc-diag` (the prior-art clone
stays read-only). The result is installed as `tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native` (gitignored).

- `0001-native_glue-...patch`: link with `NATIVE_LD` (bfd; lld is not installed here), the docs/TOOLS.md 'Native compiler' edits.
- `0002-mwcc-diag-...patch`: `MWCC_DIAG=<file>` in the environment appends a record of the back end's decisions to `<file>`:
  - `== FUNC | LABEL`: the pcode after every back-end pass (the `DUMP` points of CodeGen.c) and after layout (`Final layout`,
    with each instruction's byte offset `oN`), one `@id op fFLAGS uRELOC oOFF operands` line per instruction; ids are the
    instruction's address (low 24 bits), stable through one compile;
  - `COLOR class C round R free MASK`: one line per coloured node in colouring order, with the register it got, its
    variable, the registers its already-coloured neighbours held (`reg:nNODE`) and `grow` lines when a callee-saved
    register had to be added to the class;
  - `SCHED coloring C` / `SBLOCK B`: each scheduled block's dependence graph (latency, kind, height, latest, successors)
    and every pick with the ready list's tie-break values (`L` latest, `u` uncovers, `h` height, `k` kind, `p` pressure
    priority in pressure mode `P`) and instructions waiting on latency;
  - `SLOT`: every delay-slot fill of a scheduled block (the branch before and after, the slot instruction, and whether it
    was the block's own instruction or a copy).
- `0003-...SLOTCFG...patch`: `SLOTCFG B<n> B<succ><-B<pred>,...` before each fill: the predecessor lists the filler decides
  move/copy on (`/0` = an empty block).
- `0004-...IGRAPH...patch`: `IGRAPH`/`g<i>` lines (the interference graph, degrees, flags, neighbours) at the start of
  BE_SimplifyGraph and `IGCOST` (spill costs, once computed); scripts/colorsolve.py replays simplify from them.
  The stream is opened before main with a static buffer, and nothing is allocated or written to the compiler's state, so the
  object is the same with or without it. Built with `-DMWCCPS2_DIAG=1` (tools/mwccpsp/native.py); everything is under
  `#if MWCCPS2_DIAG`.

Build (about 10 s after the first full build):

    git clone ~/re/prior-art/mwcc-decomp ~/re/mwcc-diag && cd ~/re/mwcc-diag
    git am <repo>/patches/mwcc-diag/*.patch
    mkdir -p orig && cp -r ~/re/prior-art/mwcc-decomp/orig/PS2_3_0_1_b198 orig/
    NATIVE_LD=-fuse-ld=bfd python3 tools/mwccps2/b198/native_b198.py -j 8 -o build/PS2_3_0_1_b198/mwccps2
    cp build/PS2_3_0_1_b198/mwccps2 <repo>/tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native

Then `python3 -I scripts/nativecheck.py -j 8 --set all` (must give the same objects as before) and the same with
`MWCC_DIAG=/dev/null` (the record on must not change an object). Used by scripts/explain.py (docs/TOOLS.md).
