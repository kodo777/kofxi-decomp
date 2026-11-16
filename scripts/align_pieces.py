"""Set the section alignment of the assembled asm pieces before the link (the Makefile runs it once over $(ASMOBJS) in the slps.elf rule).
Why: the main segment has no SUBALIGN (config/splat.base.yaml `subalign: null`), so the linker honours each input section's own alignment.
CodeWarrior gives a small rodata/data object (a string head, a local-array template) alignment 8 and the original image packs them that way;
SUBALIGN(16) forced every object to 16 and made ranges like a 24-byte jump table followed by another unit's string inexpressible.
  data pieces  build/asm/data/<piece>.s.o: GNU as gives .data/.bss alignment 16 and .rodata 1; the piece's section gets the largest power of
               two dividing its start address (splat.yaml), at most 16. That reproduces the old layout for 16-aligned starts and lets a piece
               start right after a unit's 4/8-aligned range end.
  code pieces  build/asm/<piece>.s.o: their EMPTY .data/.rodata/.bss sections (aligned 16 by GNU as) still pad the location to 16 and would
               push the data piece after such a range end; they get alignment 1 (CodeWarrior objects emit no empty sections).
gas also pads a section's size to its alignment, so a data piece's sh_size is trimmed to its real extent (zero padding only).
The section headers are patched in place (sh_addralign / sh_size), and only when the value changes. The bss segment is top-level with its own
SUBALIGN(16) and is left alone.
Usage: python3 -I scripts/align_pieces.py OBJ.o ...    (exit 2 if a data piece's excess size is not zero padding)"""
import os, re, struct, sys
OFF = 0xFFF00
starts = {}; order = []
for l in open('config/splat.yaml'):
    m = re.match(r'\s*- \[0x([0-9A-Fa-f]+), ([\w.]+), (\w+)\]', l)
    if m: starts[m.group(3)] = int(m.group(1), 16) + OFF; order.append(int(m.group(1), 16) + OFF)
    m = re.match(r'  - name: tail', l)
    if m: order.append(0x405700)          # main ends where the tail bin segment starts (rom 0x305800)
order = sorted(set(order))
def real_size(v): return next(x for x in order if x > v) - v   # a data piece runs to the next subsegment start

def sections(b):   # ELF32 little-endian: [(name, header offset, size, align, file offset)]
    shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    hdr = lambda i: shoff + i * shentsize
    stroff = struct.unpack_from('<I', b, hdr(shstrndx) + 0x10)[0]
    out = []
    for i in range(shnum):
        h = hdr(i); nm, = struct.unpack_from('<I', b, h); size, = struct.unpack_from('<I', b, h + 0x14); al, = struct.unpack_from('<I', b, h + 0x20)
        fo, = struct.unpack_from('<I', b, h + 0x10)
        e = b.index(b'\0', stroff + nm); out.append((b[stroff + nm:e].decode(), h, size, al, fo))
    return out

total = 0
for o in sys.argv[1:]:
    b = bytearray(open(o, 'rb').read()); want = {}; n = 0
    if '/data/' in o:
        piece = os.path.basename(o).split('.')[0]          # rodata7.s.o -> rodata7, data3.data.s.o -> data3
        if piece == 'bss': continue
        v = starts.get(piece)
        if v is None: continue           # a stale piece from an earlier layout (asm/data/ is not cleaned); not in the linker script
        sec = '.rodata' if piece.startswith('rodata') else '.data' if piece.startswith('data') else None
        if sec is None: print('align_pieces.py: %s: cannot tell the section of %s' % (o, piece), file=sys.stderr); sys.exit(2)
        want[sec] = min(16, v & -v)
        # gas pads a section's size to its alignment at assembly time (.data: 16); trim it back to the piece's real extent, zero padding only
        rs = real_size(v)
        for nm, h, size, al, fo in sections(b):
            if nm == sec and size > rs:
                if any(b[fo + rs:fo + size]):
                    print('align_pieces.py: %s: %s is 0x%X bytes but the piece is 0x%X and the excess is not zero padding' % (o, sec, size, rs), file=sys.stderr); sys.exit(2)
                struct.pack_into('<I', b, h + 0x14, rs); n += 1
    for nm, h, size, al, fo in sections(b):
        if '/data/' not in o and nm in ('.data', '.rodata', '.bss') and size == 0: want[nm] = 1
        if nm in want and al != want[nm]:
            struct.pack_into('<I', b, h + 0x20, want[nm]); n += 1
    if n: open(o, 'wb').write(b); total += n
