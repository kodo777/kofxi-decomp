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
12 (XYOFFSET TEX0 TEX1 CLAMP MIPTBP1 MIPTBP2 SCISSOR ALPHA TEST FBA FRAME ZBUF), 7 vertex words (RGBAQ ST UV, then four whose
order is not settled: XYZ-like and FOG-like values, not restored), two transfer ints (380 bytes so far), then 45 bytes whose
meaning is not known, then the 4 MB local memory at offset 425 (`info` prints what is left after it, 84 bytes; --vram-off overrides).
425 is measured (2026-12-22, idle-title dumps): the port's own local memory at the idle title (GS_VRAM_AT) equals the dump's in
2156 non-zero 256-byte blocks at 425 and 275 at 381, and its font texture and CLUT appear in the dump 44 bytes after where 381
put them. 381 (the first measurement, 2026-12-21) had only the right byte phase (381 = 425 - 44: every colour of the title
dumpshot is an aligned 32-bit word at either); at 381 the title's PRESS START / SNK PLAYMORE text came out garbled (the CLUT at
CBP 0x3F20 read 44 bytes early). Dumps whose images are all uploaded in-stream replay identically at either offset (memcard,
logo, fight), so only memory PCSX2 wrote before the dump shows the difference (the title's font). Layout read from the 2026-12-21 dumps' values (no PCSX2 code): with this
order every register holds a value of its own kind (TEXA TA1 0x80, COLCLAMP 1, BITBLTBUF of the last upload, TRXDIR 3 idle,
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
VTX = [(0x01, 'RGBAQ'), (0x02, 'ST'), (0x03, 'UV'), (None, 'vertex 4 (XYZ-like)'), (None, 'vertex 5 (FOG-like)'), (None, 'vertex 6'),
       (None, 'vertex 7')]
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
        if shlen and sw * sh * 4 == shlen: d['shot'] = (sw, sh, b[h + shoff:h + shoff + shlen])
        o = h + hsize
    else:
        d.update(version=None, crc=u32(0), serial='?'); ssize = u32(4); o = 8
    state = b[o:o + ssize]; o += ssize
    priv = b[o:o + 8192]; o += 8192
    if len(state) != ssize or len(priv) != 8192: die('the file ends inside the state or the registers')
    d['state_version'] = struct.unpack_from('<I', state, 0)[0]
    vo = 425 if vram_off is None else vram_off
    if vo + VRAM > len(state): die('state of %d bytes has no 4 MB local memory at offset %d' % (len(state), vo))
    d.update(state_size=ssize, vram_off=vo, tail=len(state) - vo - VRAM, vram=state[vo:vo + VRAM], priv=priv)
    regs = []; q = 4
    for a, n in GEN: regs.append((a, n, struct.unpack_from('<Q', state, q)[0])); q += 8
    for c in (0, 1):
        for a, n in CTX: regs.append((a + c, '%s_%d' % (n, c + 1), struct.unpack_from('<Q', state, q)[0])); q += 8
    for a, n in VTX: regs.append((a, n, struct.unpack_from('<Q', state, q)[0])); q += 8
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
