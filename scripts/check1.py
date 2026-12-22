"""Check 1 of M1 (docs/PORT.md 'Check 1'): the port's GS (port/gs) against PCSX2's software renderer on the same GS input.

A PCSX2 (v2.x) GS dump holds the GS state at its start (local memory, general and privileged registers), the screenshot PCSX2
showed then, and every GIF transfer / vsync / privileged-register write after it. This script prepares the dump for
build/port/gsreplay (make -C port gsreplay), replays it and compares images pixel by pixel:
  frame000  (the display of the loaded state)          against the dump's embedded screenshot: the display circuits
  frameNNN  (after replaying N vsyncs of GS input)      against a PCSX2 screenshot of that frame (--ref): the rasterizer
The *.dumpshot.png PCSX2 saves alongside a dump is not the last replayed frame: on the 2026-12-21 title dump its fade alpha
(0x2B) is that of the frame drawn before the dump (the replay's frames draw 0x2E and 0x30), so the replayed frame N differs
from it wherever the frame changes; a PCSX2 playback screenshot of frame N is the exact reference.
PCSX2 is the behaviour reference only; this file reads its dump format (layout below), no PCSX2 code is used.

  python3 -I scripts/check1.py info DUMP                     header, state layout, packet counts
  python3 -I scripts/check1.py run DUMP OUTDIR [--ref PNG] [--frame N] [--vram-off N]
  python3 -I scripts/check1.py compare A.png B.png [--diff OUT.png]

Dump layout (v2.x, written by PCSX2's GSDump): u32 0xFFFFFFFF, u32 header size, header (u32 state_version, state_size,
serial_offset, serial_size, crc, screenshot_width, screenshot_height, screenshot_offset, screenshot_size; offsets from the
header's start), serial, screenshot (RGBA); the saved GS state (state_size bytes); the privileged registers (8192 bytes);
then packets: 0 transfer (u8 path, u32 size, data), 1 vsync (u8 field), 2 read FIFO2 (u32 size), 3 registers (8192 bytes).
Older dumps start with u32 crc, u32 state_size (no header, no screenshot). The saved state: u32 version, 15 general registers
(PRIM PRMODECONT TEXCLUT SCANMSK TEXA FOGCOL DIMX DTHE COLCLAMP PABE BITBLTBUF TRXDIR TRXPOS TRXREG TRXREG; no PRMODE), per context
12 (XYOFFSET TEX0 TEX1 CLAMP MIPTBP1 MIPTBP2 SCISSOR ALPHA TEST FBA FRAME ZBUF), then the vertex and transfer state
(the state layout, field by field with sizes, is state_layout(): read from PCSX2's GSState::Freeze and GSDump as a reference,
no code taken; parse() checks the header's offsets and that the layout's total equals state_size, and takes the local memory's
offset from it: 425 for state version 9, after the vertex (RGBAQ ST 8, UV FOG u32, XYZ 8), 8 skipped bytes and the transfer
state m_tr (45 bytes). --vram-off overrides it for experiments. The first reading took 381, fitted by colour phase: 44 bytes
early, which garbled the title's font CLUT (2026-12-22). With this order every register holds a value of its own kind (TEXA TA1 0x80, COLCLAMP 1, BITBLTBUF of the last upload, TRXDIR 3 idle,
TRXREG twice; SCISSOR 640x448, FRAME/ZBUF bases, ALPHA 0x44). The first reading (16 general registers with PRMODE) shifted them
(ALPHA got TEST's value, TEXA SCANMSK's) and broke the title and fight frames.
The general registers are restored by one A+D packet (TRXDIR and XYZ left out: they would start a transfer or a vertex)."""
import os, struct, subprocess, sys, zlib

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VRAM = 4 << 20
GEN = [(0x00, 'PRIM'), (0x1A, 'PRMODECONT'), (0x1C, 'TEXCLUT'), (0x22, 'SCANMSK'), (0x3B, 'TEXA'), (0x3D, 'FOGCOL'),
       (0x44, 'DIMX'), (0x45, 'DTHE'), (0x46, 'COLCLAMP'), (0x49, 'PABE'), (0x50, 'BITBLTBUF'), (0x53, 'TRXDIR'), (0x51, 'TRXPOS'),
       (0x52, 'TRXREG'), (None, 'TRXREG (second copy)')]
CTX = [(0x18, 'XYOFFSET'), (0x06, 'TEX0'), (0x14, 'TEX1'), (0x08, 'CLAMP'), (0x34, 'MIPTBP1'), (0x36, 'MIPTBP2'), (0x40, 'SCISSOR'),
       (0x42, 'ALPHA'), (0x47, 'TEST'), (0x4A, 'FBA'), (0x4C, 'FRAME'), (0x4E, 'ZBUF')]
VTX = [(0x01, 'RGBAQ', 8), (0x02, 'ST', 8), (0x03, 'UV', 4), (None, 'FOG (m_v.FOG, u32)', 4), (None, 'XYZ (not restored: a write kicks a vertex)', 8)]


def state_layout(version):
    """(field, offset, size) of PCSX2's saved GS state (GSState::Freeze, read as a reference, no code taken): u32 version,
    15 general registers of 8 bytes (TRXREG twice; PRMODE after PRIM when version <= 6), per context 12 of 8 (TEX2 after TEX1
    when <= 6, then 28 bytes when <= 4), the vertex RGBAQ ST (8) UV FOG (u32) XYZ (8), 8 bytes skipped, the transfer m_tr
    (x y int; from version 9 also w h int, BITBLTBUF TRXPOS TRXREG 8 each, rect 16, total start end int, write bool), then
    the 4 MB local memory, 4 GIF paths (tag 16 + reg u32) and Q (float). The sum must equal the dump's state_size."""
    f = []; o = 0
    def add(n, z):
        nonlocal o; f.append((n, o, z)); o += z
    add('version', 4)
    for i, (a, n) in enumerate(GEN):
        add(n, 8)
        if i == 0 and version <= 6: add('PRMODE (old)', 8)
    for c in (1, 2):
        for a, n in CTX:
            add('%s_%d' % (n, c), 8)
            if n == 'TEX1' and version <= 6: add('TEX2_%d (old)' % c, 8)
        if version <= 4: add('ctx %d old words' % c, 28)
    for a, n, z in VTX: add(n, z)
    add('obsolete (skipped)', 8)
    add('tr.x', 4); add('tr.y', 4)
    if version >= 9:
        for n, z in (('tr.w', 4), ('tr.h', 4), ('tr.blit', 8), ('tr.pos', 8), ('tr.reg', 8), ('tr.rect', 16), ('tr.total', 4),
                     ('tr.start', 4), ('tr.end', 4), ('tr.write', 1)): add(n, z)
    add('local memory', VRAM)
    for k in range(4): add('path %d tag' % k, 16); add('path %d reg' % k, 4)
    add('q', 4)
    return f, o


SKIP = {0x53}                       # TRXDIR: writing it starts a transfer


def die(msg, code=2): print('check1: ' + msg, file=sys.stderr); sys.exit(code)


def load(path):
    b = open(path, 'rb').read()
    if path.endswith('.zst'):
        from compression import zstd
        b = zstd.decompress(b)
    elif path.endswith('.xz'):
        import lzma
        b = lzma.decompress(b)
    return b


def parse(b, vram_off=None):
    d = {'shot': None}
    u32 = lambda o: struct.unpack_from('<I', b, o)[0]
    if u32(0) == 0xFFFFFFFF:
        hsize = u32(4); h = 8
        ver, ssize, soff, slen, crc, sw, sh, shoff, shlen = struct.unpack_from('<9I', b, h)
        d.update(version=ver, crc=crc, serial=b[h + soff:h + soff + slen].decode('ascii', 'replace'))
        # GSDumpHeader (9 u32 after the 0xFFFFFFFF marker and header_size): serial right after it, the screenshot right after the
        # serial, header_size = 36 + serial + screenshot; the state follows the header, its size in state_size
        if soff != 36 or shoff != soff + slen or shlen != sw * sh * 4 or hsize != 36 + slen + shlen:
            die('dump header not understood: header_size %d, serial at %d (%d bytes), screenshot %dx%d at %d (%d bytes)' % (hsize, soff, slen, sw, sh, shoff, shlen))
        if shlen: d['shot'] = (sw, sh, b[h + shoff:h + shoff + shlen])
        o = h + hsize
    else:
        d.update(version=None, crc=u32(0), serial='?'); ssize = u32(4); o = 8
    state = b[o:o + ssize]; o += ssize
    priv = b[o:o + 8192]; o += 8192
    if len(state) != ssize or len(priv) != 8192: die('the file ends inside the state or the registers')
    d['state_version'] = sv = struct.unpack_from('<I', state, 0)[0]
    if d['version'] is not None and d['version'] != sv: die('header state_version %d, state block version %d' % (d['version'], sv))
    lay, total = state_layout(sv)
    if total != ssize: die('state version %d: the layout gives %d bytes, the dump says state_size %d (format not understood)' % (sv, total, ssize))
    off = {n: o_ for n, o_, z in lay}
    vo = off['local memory'] if vram_off is None else vram_off
    if vo + VRAM > len(state): die('state of %d bytes has no 4 MB local memory at offset %d' % (len(state), vo))
    d.update(state_size=ssize, vram_off=vo, vram_off_layout=off['local memory'], tail=len(state) - vo - VRAM, vram=state[vo:vo + VRAM], priv=priv)
    rd = lambda n, z: int.from_bytes(state[off[n]:off[n] + z], 'little')
    regs = [(a, n, rd(n, 8)) for a, n in GEN]
    for c in (0, 1):
        for a, n in CTX: regs.append((a + c, '%s_%d' % (n, c + 1), rd('%s_%d' % (n, c + 1), 8)))
    for a, n, z in VTX: regs.append((a, n, rd(n, z)))
    d['regs'] = regs
    recs = []; counts = {}
    while o < len(b):
        t = b[o]; o += 1
        if t == 0:
            path = b[o]; size = u32(o + 1); o += 5
            recs.append((0, b[o:o + size])); o += size
        elif t == 1: recs.append((1, b[o:o + 1])); o += 1
        elif t == 2: o += 4
        elif t == 3: recs.append((3, b[o:o + 8192])); o += 8192
        else: die('unknown packet type %d at offset %d' % (t, o - 1))
        counts[t] = counts.get(t, 0) + 1
    if o != len(b): die('the packets run %d bytes past the end of the file' % (o - len(b)))
    d.update(recs=recs, counts=counts)
    return d


def init_packet(regs):
    ad = [(a, v) for a, n, v in regs if a is not None and a not in SKIP]
    tag = len(ad) | (1 << 15) | (1 << 60)                           # NLOOP, EOP, FLG packed, NREG 1
    out = struct.pack('<QQ', tag, 0xE)                             # REGS: A+D
    for a, v in ad: out += struct.pack('<QQ', v, a)
    return out


def png_write(path, w, h, rgba):
    raw = b''.join(b'\0' + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))
    chunk = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                           + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def png_read(path):
    """(w, h, RGBA bytes) of an 8-bit non-interlaced RGB/RGBA PNG"""
    b = open(path, 'rb').read()
    if b[:8] != b'\x89PNG\r\n\x1a\n': die('%s: not a PNG' % path)
    o = 8; idat = b''; w = h = ct = None
    while o < len(b):
        n, t = struct.unpack_from('>I4s', b, o); d = b[o + 8:o + 8 + n]; o += 12 + n
        if t == b'IHDR':
            w, h, bd, ct, _, _, il = struct.unpack('>IIBBBBB', d)
            if bd != 8 or ct not in (2, 6) or il: die('%s: only 8-bit RGB/RGBA non-interlaced PNGs' % path)
        elif t == b'IDAT': idat += d
    bpp = 4 if ct == 6 else 3; stride = w * bpp
    raw = zlib.decompress(idat); out = bytearray(); prev = bytearray(stride); o = 0
    for _ in range(h):
        f = raw[o]; line = bytearray(raw[o + 1:o + 1 + stride]); o += 1 + stride
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0; up = prev[i]; c = prev[i - bpp] if i >= bpp else 0
            if f == 1: line[i] = (line[i] + a) & 255
            elif f == 2: line[i] = (line[i] + up) & 255
            elif f == 3: line[i] = (line[i] + ((a + up) >> 1)) & 255
            elif f == 4:
                p = a + up - c; pa, pb, pc = abs(p - a), abs(p - up), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else up if pb <= pc else c)) & 255
        prev = line
        if bpp == 4: out += line
        else:
            for x in range(w): out += line[3 * x:3 * x + 3] + b'\xff'
    return w, h, bytes(out)


def compare(a, b, diff=None, alpha=False):
    """pixel comparison of two PNGs (RGB; alpha too with alpha=True): (identical, report lines)"""
    for p in (a, b):
        if not os.path.exists(p): return False, ['%s missing (display off at that frame?)' % p]
    wa, ha, A = png_read(a); wb, hb, B = png_read(b)
    if (wa, ha) != (wb, hb): return False, ['size differs: %s %dx%d, %s %dx%d' % (a, wa, ha, b, wb, hb)]
    n = 0; mx = 0; box = [wa, ha, -1, -1]; D = bytearray(len(A))
    ch = 4 if alpha else 3
    for i in range(0, len(A), 4):
        dd = max(abs(A[i + k] - B[i + k]) for k in range(ch))
        if dd:
            n += 1; mx = max(mx, dd); x, y = (i // 4) % wa, (i // 4) // wa
            box = [min(box[0], x), min(box[1], y), max(box[2], x), max(box[3], y)]
            D[i:i + 4] = bytes((255, 0, 0, 255))
        else:
            g = (A[i] + A[i + 1] + A[i + 2]) // 6; D[i:i + 4] = bytes((g, g, g, 255))
    if diff and n: png_write(diff, wa, ha, bytes(D))
    if not n: return True, ['identical (%dx%d)' % (wa, ha)]
    return False, ['%d of %d pixels differ (max channel difference %d), in x %d-%d, y %d-%d%s' % (
        n, wa * ha, mx, box[0], box[2], box[1], box[3], ', marked in ' + diff if diff else '')]


def main(argv):
    if len(argv) < 2 or argv[0] not in ('info', 'run', 'compare'): print(__doc__, file=sys.stderr); return 2
    opt = lambda k, d=None: argv[argv.index(k) + 1] if k in argv else d
    if argv[0] == 'compare':
        ok, lines = compare(argv[1], argv[2], opt('--diff'))
        print('\n'.join(lines)); return 0 if ok else 1
    vo = opt('--vram-off'); d = parse(load(argv[1]), int(vo, 0) if vo else None)
    print('dump: serial %s, crc %08X, header version %s, state version %d, state %d bytes (local memory at %d, %d bytes after it)'
          % (d['serial'], d['crc'], d['version'], d['state_version'], d['state_size'], d['vram_off'], d['tail']))
    print('packets: %d transfers, %d vsyncs, %d FIFO reads, %d register sets; screenshot %s'
          % (d['counts'].get(0, 0), d['counts'].get(1, 0), d['counts'].get(2, 0), d['counts'].get(3, 0),
             '%dx%d' % d['shot'][:2] if d['shot'] else 'none'))
    if argv[0] == 'info':
        for a, n, v in d['regs']: print('  %-16s %s 0x%016X' % (n, '0x%02X' % a if a is not None else '  - ', v))
        return 0
    out = argv[2]; os.makedirs(out, exist_ok=True)
    open(os.path.join(out, 'vram.bin'), 'wb').write(d['vram'])
    open(os.path.join(out, 'priv.bin'), 'wb').write(d['priv'])
    open(os.path.join(out, 'init.bin'), 'wb').write(init_packet(d['regs']))
    with open(os.path.join(out, 'stream.bin'), 'wb') as f:
        for t, data in d['recs']: f.write(struct.pack('<BI', t, len(data)) + data)
    if d['shot']: png_write(os.path.join(out, 'pcsx2_start.png'), *d['shot'])
    exe = os.path.join(R, 'build/port/gsreplay')
    if not os.path.exists(exe): die('build/port/gsreplay missing: make -C port gsreplay')
    r = subprocess.run([exe, out, out], capture_output=True, text=True)
    sys.stdout.write(r.stdout); sys.stderr.write(r.stderr)
    if r.returncode: return r.returncode
    bad = 0
    if d['shot']:
        ok, lines = compare(os.path.join(out, 'frame000.png'), os.path.join(out, 'pcsx2_start.png'), os.path.join(out, 'diff000.png'))
        print('start display vs the dump screenshot: ' + '; '.join(lines)); bad |= not ok
    if opt('--ref'):
        n = int(opt('--frame', str(d['counts'].get(1, 0))))
        ours = os.path.join(out, 'frame%03u.png' % n)
        ok, lines = compare(ours, opt('--ref'), os.path.join(out, 'diff%03u.png' % n))
        print('frame %d vs %s: %s' % (n, opt('--ref'), '; '.join(lines))); bad |= not ok
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
