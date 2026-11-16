"""Set the section alignment of an assembled asm/data piece (build/asm/data/<piece>.s.o) to what its start address allows: the largest power
of two dividing the start, at most 16. Run by the Makefile after assembling each data piece.
Why: the main segment has no SUBALIGN (config/splat.base.yaml `subalign: null`), so the linker honours each input section's own alignment.
CodeWarrior gives a small rodata/data object (a string head, a local-array template) alignment 8 and the original image packs them that way;
SUBALIGN(16) forced every object to 16 and made ranges like a 24-byte jump table followed by a string inexpressible. Raw pieces are assembled
by GNU as with alignment 16 (.data/.bss) or 1 (.rodata); this gives each the alignment of its real start, which reproduces the old layout for
16-aligned starts and lets a piece start right after a unit's 4/8-aligned range end.
Usage: python3 -I scripts/align_pieces.py build/asm/data/rodata7.s.o ..."""
import os, re, subprocess, sys
OFF = 0xFFF00
starts = {}
for l in open('config/splat.yaml'):
    m = re.match(r'\s*- \[0x([0-9A-Fa-f]+), (\w+), (\w+)\]', l)
    if m: starts[m.group(3)] = int(m.group(1), 16) + OFF
for o in sys.argv[1:]:
    piece = os.path.basename(o).split('.')[0]          # rodata7.s.o -> rodata7, data3.data.s.o -> data3, bss.bss.s.o -> bss
    if piece == 'bss': continue                         # the bss segment is top-level with its own SUBALIGN(16); not part of .main
    v = starts.get(piece)
    if v is None: sys.exit('align_pieces.py: %s: no splat.yaml subsegment named %s' % (o, piece))
    al = min(16, v & -v)
    sec = '.rodata' if piece.startswith('rodata') else '.data' if piece.startswith('data') else '.bss' if piece.startswith('bss') else None
    if sec is None: sys.exit('align_pieces.py: %s: cannot tell the section of %s' % (o, piece))
    r = subprocess.run(['mips64-linux-gnu-objcopy', '--set-section-alignment', '%s=%d' % (sec, al), o], capture_output=True, text=True)
    if r.returncode: sys.exit('align_pieces.py: objcopy failed on %s: %s' % (o, r.stderr.strip()))
