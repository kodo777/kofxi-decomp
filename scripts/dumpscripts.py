"""Dump the game's scripts as text (CPU only, reads the disc image; writes nothing outside build/scripts/).
  python3 -I scripts/dumpscripts.py [--iso PATH] [--chara ID,...] [--diff]
ISO: --iso, else $KOFXI_ISO, else ../kofxips2/original/kofxi.iso. The image is only read (a small ISO 9660 reader below; no extraction).
Output, build/scripts/ (gitignored like the rest of build/; game data must never be committed):
  <id>_<NAME>/cpu.txt           CPU AI data of \\DATA\\PL(2)\\<id>.UNI: range table, command list, random rows, class records, reaction table,
                                and every behaviour script decoded with the docs/AI-VM.md opcode names
  <id>_<NAME>/moves_<class>.txt the 16-bit object scripts (fighter / bullet / effect tables, char resource types 4/6/8) with the
                                g_opTable handler names (config/symbol_addrs.txt) and their argument words
  <id>_<NAME>/*_a.txt           the same from \\DATA\\PLA(2): the Arcade rules data (g_settings.arcadeMode = 1, the default); the base
                                files are the Arrange data (\\DATA\\PL(2), arcadeMode = 0). Written only when it differs
  common.txt                    FIGHT.BCC (pack slot 5, Arrange; FIGHTA.BCC under Arcade rules): input scripts (entry 5), CPU parameter tables (entry 9),
                                CPU decision tables (entry 10)
  stats.txt                     opcode use over all characters (AI: per group and operand; object scripts: per op)
  BALANCE-DIFF.md               with --diff: per character, what differs between the Arcade and Arrange data (battle table records,
                                fighter/bullet/effect script steps, command records; other resource types by size)
Buttons: A LP, B LK, C SP, D SK, E blowback (5th button), F provocation (taunt) (include/buttons.h).
Names: the fixed-width name table at 0x3998F0 in the ELF (48 names, assumed in id order; ids past it are CHR<id>).
Formats: docs/AI-VM.md (CPU AI VM, object script VM)."""
import os, re, struct, sys
from collections import Counter, defaultdict
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
ELF = 'orig/SLPS_256.60'
OUT = 'build/scripts'

# ---------------------------------------------------------------- disc
class Iso:
    def __init__(s, path):
        s.f = open(path, 'rb'); pvd = s.read(16, 2048)
        if pvd[1:6] != b'CD001': sys.exit('%s: not an ISO 9660 image' % path)
        s.root = s._rec(pvd[156:190])
    def read(s, lba, n): s.f.seek(lba * 2048); return s.f.read(n)
    def _rec(s, b):
        return dict(lba=struct.unpack_from('<I', b, 2)[0], size=struct.unpack_from('<I', b, 10)[0],
                    name=b[33:33 + b[32]].decode('ascii', 'replace').split(';')[0])
    def ls(s, d):
        data = s.read(d['lba'], d['size']); out = []; i = 0
        while i < len(data):
            if data[i] == 0: i = (i // 2048 + 1) * 2048; continue
            r = s._rec(data[i:i + data[i]]); i += data[i]
            if r['name'] not in ('\x00', '\x01'): out.append(r)
        return out
    def get(s, path):
        d = s.root
        for part in path.strip('/').split('/'):
            m = [r for r in s.ls(d) if r['name'].lower() == part.lower()]
            if not m: return None
            d = m[0]
        return s.read(d['lba'], d['size'])

def unbcc(d):   # file_decompressLzChunk (0x1A44B0): u32 size, then literal bytes; 0xC0|n: n=0 end, 1 escaped literal, n>=2 copy n from back dist
    size = struct.unpack_from('<I', d)[0]; i = 4; out = bytearray()
    while i < len(d):
        b = d[i]; i += 1
        if b & 0xC0 != 0xC0: out.append(b); continue
        k = b & 0x3F
        if k == 0: break
        if k == 1: out.append(d[i]); i += 1; continue
        p = len(out) - d[i]; i += 1
        for _ in range(k): out.append(out[p]); p += 1
    if len(out) != size: print('warning: BCC size %d, header says %d' % (len(out), size), file=sys.stderr)
    return bytes(out)

u8 = lambda b, o: b[o]
u16 = lambda b, o: struct.unpack_from('<H', b, o)[0]
s16 = lambda b, o: struct.unpack_from('<h', b, o)[0]
u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]

# ---------------------------------------------------------------- ELF side
elf = open(ELF, 'rb').read()
ev = lambda va: va - 0x100000 + 0x100
SYM = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l)
    if m: SYM[int(m.group(2), 16)] = m.group(1)
NAMES = []
for i in range(64):
    s = elf[ev(0x3998F0) + i * 19: ev(0x3998F0) + i * 19 + 19].split(b'\0')[0]
    if not s or not all(32 <= c < 127 for c in s): break
    NAMES.append(s.decode())
GLAST = [struct.unpack_from('<i', elf, ev(0x3DCB70) + 4 * g)[0] for g in range(20)]   # g_comOpGroupLast
OPT = [struct.unpack_from('<I', elf, ev(0x35DDB0) + 4 * i)[0] for i in range(157)]     # g_opTable
# words consumed per object-script op (low nibble of the handler's constant return; flag 0x10 = end of this frame's step,
# 0x20 = delete the object). Taken from the matched/attempted C of every handler (one constant return each; 0x29 and 0x30
# return 0 or 0x20).
OPRET = [1, 1, 5, 6, 1, 1, 1, 1, 0, 1, 1, 2, 2, 0, 2, 2, 0, 1, 1, 1, 4, 0, 0, 0, 1, 1, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 2, 1, 6, 2,
         0x10, 0, 2, 2, 2, 2, 6, 2, 0, 1, 3, 2, 2, 2, 2, 4, 1, 1, 2, 2, 2, 4, 4, 0, 2, 4, 0, 2, 3, 3, 3, 2, 0, 0, 0, 0, 1, 1, 2,
         0, 6, 6, 1, 1, 1, 2, 2, 1, 1, 2, 1, 1, 0x10, 0, 0, 3, 0, 0, 0, 5, 5, 6, 8, 3, 3, 2, 1, 0, 4, 0, 0, 1, 3, 3, 3, 4, 4,
         3, 6, 3, 1, 2, 2, 2, 2, 2, 2, 1, 2, 1, 2, 0, 0, 5, 3, 1, 1, 3, 0, 1, 2, 3, 3, 4, 2, 2, 1, 1, 2, 2, 2, 2, 0, 4, 4, 1, 1]
assert len(OPRET) == 157

# ---------------------------------------------------------------- input notation
NUMPAD = {0: '5', 1: '8', 2: '2', 4: '4', 8: '6', 5: '7', 9: '9', 6: '1', 10: '3'}   # pad bits 1 up 2 down 4 back 8 forward
DIRIDX = {0: '5', 1: '5', 2: '8', 3: '9', 4: '6', 5: '3', 6: '2', 7: '1', 8: '4', 9: '7'}  # pad_feedSlotStep direction index
def buttons(b):
    s = ''.join(c for bit, c in ((0x100, 'A'), (0x200, 'B'), (0x400, 'C'), (0x800, 'D'), (0x1000, 'E'), (0x2000, 'F')) if b & bit)
    return s or '-'

class Common:
    def __init__(s, data):
        s.d = data; s.n = u32(data, 0)
    def entry(s, n):
        a = u32(s.d, 4 + 4 * n); b = u32(s.d, 8 + 4 * n) if n + 1 < s.n else len(s.d)
        return a, b
    def inscripts(s):   # entry 5: u16 count, u16 byte offsets; script: u16 n, n x (v, ?, m) shorts, newest first
        a, _ = s.entry(5); d = s.d; n = u16(d, a); out = []
        for i in range(n):
            p = a + u16(d, a + 2 + 2 * i); k = u16(d, p); steps = []
            for j in range(k):
                v, x, m = struct.unpack_from('<3H', d, p + 2 + 6 * j)
                if v & 0x4000: steps.append('*'); continue
                bit = next((b for b in (1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80) if m & b), 0)
                x = {1: 1, 2: 2, 4: 4, 8: 8, 0x10: 5, 0x20: 9, 0x40: 6, 0x80: 10}.get(bit, 0)
                steps.append('%s(%d)' % (NUMPAD[x], ((v & 0xfe0) >> 5) + 1))
            out.append(' '.join(reversed(steps)))
        return out
    def table(s, entry, idx):
        a, _ = s.entry(entry); return a + u16(s.d, a + 2 * idx)

def motion(idx, ins):
    if idx < 0x23: return DIRIDX.get(idx, 'dir%d' % idx)
    k = idx - 0x23
    return 'in%d[%s]' % (k, ins[k] if k < len(ins) else '?')

# ---------------------------------------------------------------- CPU AI decode
STANCE_END = ['', ' end:threat', ' end:threat,abort', ' end:oppflag', ' end:oppflag,abort']
COMBO = {0: '6+C', 1: '6+D', 2: 'F(taunt)', 3: '6+AB', 4: '4+AB', 5: 'E', 6: '6+AB', 7: '4+AB', 8: 'E', 9: 'AC', 10: 'BD'}
STATE = ['airborne', 'notBusy', 'f282', 'f281.10', 'vy<0', 'landed']
def wait_frames(n):
    if n < 30: return '%d' % (n + 1)
    if n < 36: return '%d-%d' % ((n - 30) * 10 + 1, (n - 30) * 10 + 9)
    return '31-60' if n == 36 else '1-30'
def cond_text(g, n):
    if g == 11: return ['memberFieldNonPos(own)', 'h30[cur]<=0'][n]
    if g == 12: return 'chance 1/%d' % (1 << (n + 1)) if n < 4 else 'chance %d/%d' % ((1 << (n - 2)) - 1, 1 << (n - 2))
    if g == 13: return ['own<=opp', 'own>=opp', 'hp>=84', 'hp>=56', 'hp>=28', 'hp<84', 'hp<56', 'hp<28'][n]
    if g == 14: return 'power>=%d' % (n + 1) if n < 5 else 'skill>=%d' % (n - 4)
    if g == 15:
        if n < 2: return '%s:b01==b03' % ('own' if n == 0 else 'opp')
        k = (n - 2) % 6; who = 'own' if n < 8 else 'opp'
        return '%s members %s' % (who, ['>=3', '>=2', '>=2', '<3', '<2', '<2'][k])
    if g == 16: return ('set ' if n < 4 else 'clear ') + ['sit1(own494.80000)', 'sit2(opp494.200)', 'sit4(own494.20000)', 'sit10(opp530.10000)'][n % 4]
    if g == 17: return 'time<=%d' % [50, 40, 30, 20, 10][n]
    if g == 18: return ['flag20000 set', 'abortIf flag20000'][n] if n < 2 else 'g18.%d(undefined)' % n
def aiop(b, cmdlist, cmdrec, rnd, ins):
    g = next(i for i in range(20) if b <= GLAST[i]); n = b - (GLAST[g - 1] + 1 if g else 0)
    if g == 0: return g, n, '%s%s' % (['stand', 'crouch'][n // 5], STANCE_END[n % 5])
    if g == 1: return g, n, 'guard %s' % (['stand', 'crouch', 'auto', 'none3', 'none4', 'none5'][n])
    if g == 2: return g, n, '%s%s' % (['walkFwd', 'walkBack', 'run', 'backstep'][n // 5], STANCE_END[n % 5])
    if g == 3: return g, n, 'jump%s %s' % (['Hold', 'Tap', 'In30Tap', 'In30Hold'][n // 3], ['8', '9', '7'][n % 3])
    if g == 4: return g, n, 'combo %s' % COMBO.get(n, '5 (none%d)' % n)
    if g == 5: return g, n, 'release' if n == 0 else 'button %s%s' % ('2' if n > 5 else '5', 'ABCDE'[(n - 1) % 5])
    if g == 6: return g, n, 'rangeWait %s' % ('cameraEdge' if n == 4 else 'thr%d' % n)
    if g == 7: return g, n, 'wait %s' % wait_frames(n)
    if g == 8: return g, n, 'waitState %s' % STATE[n]
    if g == 9:
        if cmdlist is None or n >= len(cmdlist): return g, n, 'command %d' % n
        c = cmdlist[n]; rid = c & 0x7f; r = cmdrec.get(rid)
        desc = ' %s+%s move%d' % (motion(r['motion'], ins), buttons(r['buttons']), r['move']) if r else ''
        return g, n, 'command %d -> rec %d%s%s' % (n, rid, ' chain' if c & 0x80 else '', desc)
    if g == 10:
        row = rnd[n] if rnd and n < len(rnd) else None
        return g, n, 'random %d %s' % (n, ' '.join('%d:%s' % (w, act(i)) for w, i in row) if row else '')
    if g == 19: return g, n, ['skip', 'end'][n]
    return g, n, 'need %s' % cond_text(g, n)
def act(i):
    if i < 2: return ['run', 'backstep'][i]
    if i < 8: return 'combo(%s)' % COMBO[i - 2]
    if i < 10: return 'combo(%s)' % COMBO[i + 1]
    if i < 20: return 'button%d' % (i - 9)
    return 'cmd%d' % (i - 20)

def blobents(d):
    n = u32(d, 0); return {w >> 24: w & 0xffffff for w in struct.unpack_from('<%dI' % n, d, 4)}

def cmdrecords(d, ents):   # char param table (type 1) sub-table 4: u16 count, 22-byte records (actor_loadCharCmdEntry 0x165F70)
    if 1 not in ents: return {}
    base = ents[1]; t = base + u16(d, base + 8); n = u16(d, t); out = {}
    for i in range(n):
        p = t + 2 + 22 * i
        out[i] = dict(move=u16(d, p), motion=u16(d, p + 2), buttons=u16(d, p + 10) & 0x3f00, mash=(u16(d, p + 4) >> 4) & 0xf,
                      frames=u16(d, p + 12) & 0x1fff)
    return out

def ai_dump(d, ents, ins, stats, out):
    if 18 not in ents: out.append('no CPU AI block (type 18)'); return
    a = ents[18]; end = min([v for v in ents.values() if v > a] + [len(d)])
    blk = d[a:end]; recs = cmdrecords(d, ents)
    top = struct.unpack_from('<8H', blk)
    out.append('CPU AI block at file +0x%X, %d bytes; variant table (actor +0xF7): %s' % (a, len(blk), ' '.join('%d' % x if x != 0xffff else '-' for x in top)))
    done = set()
    for v, off in enumerate(top):
        if off == 0xffff or off in done: continue
        done.add(off); subs = struct.unpack_from('<6H', blk, off)
        starts = sorted(set(off + s for s in subs)); bound = lambda x: min([y for y in starts if y > x] + [len(blk)])
        S = [off + s for s in subs]; L = [bound(x) - x for x in S]
        out.append('\n==== variant %d (entry +0x%X), sub-lists at %s, sizes %s' % (v, off, ' '.join('+0x%X' % x for x in S), ' '.join(map(str, L))))
        # 0 range table
        out.append('\n-- range table: per opponent id, 12 rows of 6 bytes (x2 = distance); rows 0-7 situation (4 own air, 2 opp air, 1 attack in range), 8/9 threat band ground/air, 10/11 byte0 corner widths')
        for opp in range(L[0] // 72):
            p = S[0] + opp * 72
            out.append('  vs %02X %-10s %s' % (opp, NAMES[opp] if opp < len(NAMES) else '', ' | '.join(' '.join('%3d' % x for x in blk[p + r * 6:p + r * 6 + 6]) for r in range(12))))
        cl = list(blk[S[1]:S[1] + L[1]])
        out.append('\n-- command list (group 9 operand -> command record; record: motion + buttons, move id)')
        for i, c in enumerate(cl):
            r = recs.get(c & 0x7f)
            out.append('  %2d: rec %3d%s%s' % (i, c & 0x7f, ' chain' if c & 0x80 else '',
                       '  %s+%s move %d frames %d%s' % (motion(r['motion'], ins), buttons(r['buttons']), r['move'], r['frames'], ' mash' if r['mash'] else '') if r else ''))
        rnd = [[(blk[S[2] + i * 8 + 2 * k], blk[S[2] + i * 8 + 2 * k + 1]) for k in range(4)] for i in range(L[2] // 8)]
        out.append('\n-- random rows (group 10 operand: weight:action)')
        for i, row in enumerate(rnd): out.append('  %2d: %s' % (i, '  '.join('%3d:%s' % (w, act(x)) for w, x in row)))
        nrec = (L[3] - 2) // 24
        out.append('\n-- class records (header %d): ground 0-15 (class c picks 4 from [0,1,3,5,7,9,11,12][c]), air rising 16-19, falling 20-23' % u16(blk, S[3]))
        for i in range(nrec):
            p = S[3] + 2 + 24 * i; r = blk[p:p + 24]
            if any(r): out.append('  %3d: %s | %s | %s' % (i, ' '.join('%3d' % x for x in r[:16]), ' '.join('%3d' % x for x in r[16:20]), ' '.join('%3d' % x for x in r[20:])))
        nre = (L[4] - 2) // 8
        out.append('\n-- reaction table (header %d): opponent move id -> class record per zone (0-4 distance band, 5/6 corner), 7 unused' % u16(blk, S[4]))
        for i in range(nre):
            p = S[4] + 2 + 8 * i; r = blk[p:p + 8]
            if any(r): out.append('  move %3d: %s' % (i, ' '.join('%3d' % x for x in r)))
        # 5 scripts
        hdr = u16(blk, S[5]); offs = []; j = 1
        while S[5] + 2 * j + 2 <= S[5] + L[5]:
            o = u16(blk, S[5] + 2 * j)
            if offs and o <= 2 * j: break
            offs.append(o); j += 1
            if j > 2 + hdr + 256: break
        nscr = min(len(offs), (min(offs) - 2) // 2) if offs else 0
        out.append('\n-- scripts (directory header %d, %d scripts)' % (hdr, nscr))
        for i in range(nscr):
            p = S[5] + offs[i]; line = []
            while p < len(blk):
                b = blk[p]; g, n, t = aiop(b, cl, recs, rnd, ins); line.append(t)
                stats['ai'][(g, n)] += 1; stats['aig'][g] += 1
                if b == 0xff: break
                p += 1
            out.append('  script %3d (+0x%X, %d ops): %s' % (i, offs[i], len(line), '; '.join(line)))

KINDTT = {'fighter': (4, 5), 'bullet': (6, 7), 'effect': (8, 9)}
def script_steps(d, ents, kind, stats):
    """[(offset, steps)] for every script of a fighter/bullet/effect table; a step is a list of op texts (EndStep splits steps)."""
    tt = KINDTT[kind][0]
    if tt not in ents: return []
    a = ents[tt]; n = u16(d, a); base = a + 2 + 2 * n
    offs = [u16(d, a + 2 + 2 * i) for i in range(n)]
    tend = min([v for v in ents.values() if v > a] + [len(d)]) - base
    srt = sorted(set(offs + [tend])); res = []
    for i in range(n):
        end = base + srt[srt.index(offs[i]) + 1]; p = base + offs[i]; steps = [[]]
        while p + 2 <= end:
            w = u16(d, p); p += 2
            if w == 0xffff: steps[-1].append('END'); break
            if w & 0xf000 != 0xa000 or (w & 0xfff) >= 157: steps[-1].append('?%04X' % w); stats['bad'] += 1; continue
            op = w & 0xfff; na = OPRET[op] & 0xf; args = [u16(d, p + 2 * j) for j in range(na)]; p += 2 * na
            stats['mv'][op] += 1
            nm = SYM.get(OPT[op], 'op%02X' % op).replace('bullet_cmd', '')
            if OPRET[op] == 0x10 and nm == 'EndStep': steps.append([]); continue
            if nm == 'BeginStep': continue
            steps[-1].append('%s(%s)' % (nm, ','.join('%X' % x for x in args)) if args else nm)
        res.append((offs[i], [x for x in steps if x]))
    return res

def moves_dump(d, ents, kind, stats, out):
    tt, ot = {'fighter': (4, 5), 'bullet': (6, 7), 'effect': (8, 9)}[kind]
    if tt not in ents: out.append('no %s table' % kind); return
    a = ents[tt]; n = u16(d, a); base = a + 2 + 2 * n
    out.append('%s scripts: table at file +0x%X, %d scripts (char resource type %d; anim index table type %d)' % (kind, a, n, tt, ot))
    if ot in ents:
        b = ents[ot]; top = struct.unpack_from('<8H', d, b)
        for v, off in enumerate(top):
            if off == 0xffff: continue
            t = b + off; cnt = u16(d, t)
            out.append('  anim index table variant %d: %d entries (anim id -> script): %s' % (v, cnt, ' '.join('%d:%d' % (k, u16(d, t + 4 + 4 * k + 2)) for k in range(min(cnt, 4096)))))
            break
    for i, (o, steps) in enumerate(script_steps(d, ents, kind, stats)):
        out.append('  script %d (+0x%X, %d steps)' % (i, o, len(steps)))
        for k, st in enumerate(steps): out.append('    %3d: %s' % (k, ' '.join(st)))

def same(x, y):   # equal apart from the title line and file offsets (the PLA files are laid out differently)
    f = lambda t: re.sub(r'file \+0x[0-9A-F]+', 'file +?', t.split('\n', 1)[-1])
    return f(x) == f(y)

# ---------------------------------------------------------------- Arcade / Arrange diff (--diff)
RESNAME = {0: 'anim attribute table (charRes f24, actor_getCharAnimAttrTable)', 1: 'parameter tables (f20, actor_getCharParamTableBase)',
           2: 'charRes f40', 3: 'battle table (f44)', 4: 'fighter scripts', 5: 'fighter anim index', 6: 'bullet scripts', 7: 'bullet anim index',
           8: 'effect scripts', 9: 'effect anim index', 10: 'charRes f18 (actor_getCharScriptBase)', 11: 'charRes f1c', 12: 'header words',
           17: 'charRes f58', 18: 'CPU AI block', 19: 'charRes f60', 20: 'charRes f64', 22: 'charRes f00 (graphics)'}
# battle table (resource type 3): u16 offset directory (actor_getCharBattleTable); record sizes and labels from the readers
BATTLE = {0: (18, 'attack records (actor_getAttackParam: 18 bytes, gauge/score amounts and more)'),
          1: (2, 'damage values (actor_getDamageTableValue: lo byte / hi byte, hi in single and endless play)'),
          2: (2, 'jump velocity x, y, z (actor_loadJumpVelocity)'),
          3: (6, 'entries (actor_getCharBattleTableEntry 0)'), 4: (6, 'entries (actor_getCharBattleTableEntry 1)'),
          5: (2, 'close-range distance per button A-D (actor_isOpponentBeyondButtonRange)'),
          6: (1, 'per-index bytes (FUN_0012e830, default g_35c2e0)'), 11: (2, 'first halfword (actor_getCharBattleTable11Value)')}
def resblk(d, ents, t):
    if t not in ents: return None
    a = ents[t]; return d[a:min([v for v in ents.values() if v > a] + [len(d)])]
def subtables(b):
    offs = []
    while 2 * len(offs) + 2 <= len(b):
        v = u16(b, 2 * len(offs)); good = [o for o in offs if o != 0xffff]
        if good and 2 * len(offs) >= min(good): break
        offs.append(v)
    good = sorted(set(o for o in offs if o != 0xffff)) + [len(b)]
    return [(i, o, good[good.index(o) + 1]) if o != 0xffff else (i, None, None) for i, o in enumerate(offs)]
def battle_diff(b0, b1):
    out = []; s0 = subtables(b0); s1 = subtables(b1)
    for (i, o0, e0), (_, o1, e1) in zip(s0, s1):
        if o0 is None or o1 is None:
            if (o0 is None) != (o1 is None): out.append('- sub-table %d: present only in %s' % (i, 'Arcade' if o0 is None else 'Arrange'))
            continue
        r0, r1 = b0[o0:e0], b1[o1:e1]
        if r0 == r1: continue
        size, label = BATTLE.get(i, (1, 'unknown'))
        out.append('- sub-table %d, %s%s:' % (i, label, '' if len(r0) == len(r1) else ' (%d -> %d bytes)' % (len(r0), len(r1))))
        for k in range(max(len(r0), len(r1)) // size):
            x, y = r0[k * size:(k + 1) * size], r1[k * size:(k + 1) * size]
            if x == y: continue
            if i == 1 and len(x) == len(y) == 2: out.append('  - entry %d: lo %d -> %d, hi %d -> %d' % (k, x[0], y[0], x[1], y[1]))
            elif i in (2, 5, 11) and len(x) == len(y) == 2: out.append('  - %s: %d -> %d' % ('xyz'[k] if i == 2 and k < 3 else 'ABCD'[k] if i == 5 and k < 4 else 'entry %d' % k, struct.unpack('<h', x)[0], struct.unpack('<h', y)[0]))
            elif len(x) == len(y): out.append('  - record %d: %s' % (k, ', '.join('+%d %d -> %d' % (j, x[j], y[j]) for j in range(len(x)) if x[j] != y[j])))
            else: out.append('  - record %d: %s -> %s' % (k, x.hex(' ') or '-', y.hex(' ') or '-'))
    return out
def animmap(d, ents, kind):
    ot = KINDTT[kind][1]; m = defaultdict(list)
    if ot in ents:
        b = ents[ot]; top = struct.unpack_from('<8H', d, b)
        for off in top:
            if off == 0xffff: continue
            t = b + off
            for k in range(min(u16(d, t), 4096)): m[u16(d, t + 4 + 4 * k + 2)].append(k)
            break
    return m
def opname(t): return t.split('(')[0]
def step_diff(x, y):   # two steps (lists of op texts) -> short text
    if len(x) == len(y) and all(opname(a) == opname(b) for a, b in zip(x, y)):
        return ', '.join('%s -> (%s)' % (a, b.split('(', 1)[1][:-1] if '(' in b else '') for a, b in zip(x, y) if a != b)
    return '%s  ->  %s' % (' '.join(x) or '-', ' '.join(y) or '-')
def scripts_diff(d0, e0, d1, e1, kind, stats):
    import difflib
    S0 = script_steps(d0, e0, kind, stats); S1 = script_steps(d1, e1, kind, stats); am = animmap(d1, e1, kind); out = []
    if len(S0) != len(S1): out.append('- %d scripts in Arrange, %d in Arcade' % (len(S0), len(S1)))
    for i in range(max(len(S0), len(S1))):
        a = S0[i][1] if i < len(S0) else None; b = S1[i][1] if i < len(S1) else None
        if a == b: continue
        anims = am.get(i, [])
        head = '- script %d%s' % (i, ' (anim %s)' % ','.join(map(str, anims[:6])) if anims else '')
        if a is None or b is None: out.append('%s: only in %s' % (head, 'Arcade' if a is None else 'Arrange')); continue
        lines = []
        for tag, i0, i1, j0, j1 in difflib.SequenceMatcher(None, [' '.join(x) for x in a], [' '.join(x) for x in b], autojunk=False).get_opcodes():
            if tag == 'equal': continue
            if tag == 'replace' and i1 - i0 == j1 - j0:
                lines += ['step %d: %s' % (i0 + k, step_diff(a[i0 + k], b[j0 + k])) for k in range(i1 - i0)]
            else:
                lines += ['Arrange step %d: %s' % (k, ' '.join(a[k])) for k in range(i0, i1)]
                lines += ['Arcade step %d: %s' % (k, ' '.join(b[k])) for k in range(j0, j1)]
        out.append('%s, %d -> %d steps:' % (head, len(a), len(b)))
        out += ['  - ' + l for l in lines[:14]] + (['  - ... %d more' % (len(lines) - 14)] if len(lines) > 14 else [])
    return out
def balance_diff(I, only, ins):
    st = {'ai': Counter(), 'aig': Counter(), 'mv': Counter(), 'bad': 0}
    md = ['# Arcade vs Arrange: per-character data differences', '',
          'Generated by `python3 -I scripts/dumpscripts.py --diff` from the disc image (build/, never committed). The game loads',
          '`DATA/PLA(2)/<id>.UNI` and `PACK/FIGHTA.BCC` under Arcade rules (`g_settings.arcadeMode` = 1, the default option) and',
          '`DATA/PL(2)` and `PACK/FIGHT.BCC` under Arrange rules (0). Every change below reads `Arrange -> Arcade`. Script steps use',
          'the g_opTable handler names (bullet_cmd prefix dropped), arguments in hex; `step k: Op(a) -> (b)` means only the arguments changed.', '']
    summary = []; body = []
    for cid in range(0x40):
        if only is not None and cid not in only: continue
        f = {}
        for alt in (0, 1): f[alt] = I.get('data/%s/%04X.UNI' % (('pla' if alt else 'pl') + ('2' if cid >= 0x18 else ''), cid))
        if f[0] is None or f[1] is None: continue
        name = NAMES[cid] if cid < len(NAMES) else 'CHR%02X' % cid; e0, e1 = blobents(f[0]), blobents(f[1])
        sec = []; counts = Counter(); other = []
        b0, b1 = resblk(f[0], e0, 3), resblk(f[1], e1, 3)
        if b0 != b1 and b0 and b1:
            x = battle_diff(b0, b1); counts['battle'] = sum(1 for l in x if l.startswith('  - ')); sec += ['**Battle table**', ''] + x + ['']
        for kind in ('fighter', 'bullet', 'effect'):
            if resblk(f[0], e0, KINDTT[kind][0]) == resblk(f[1], e1, KINDTT[kind][0]): continue
            x = scripts_diff(f[0], e0, f[1], e1, kind, st); counts[kind] = sum(1 for l in x if l.startswith('- script'))
            if x: sec += ['**%s scripts**' % kind.capitalize(), ''] + x + ['']
        r0, r1 = cmdrecords(f[0], e0), cmdrecords(f[1], e1); cx = []
        for k in sorted(set(r0) | set(r1)):
            a, b = r0.get(k), r1.get(k)
            if a == b: continue
            if a is None or b is None: cx.append('- record %d: only in %s' % (k, 'Arcade' if a is None else 'Arrange')); continue
            cx.append('- record %d (move %d): %s' % (k, a['move'], ', '.join('%s %s -> %s' % (fk, motion(a[fk], ins) if fk == 'motion' else buttons(a[fk]) if fk == 'buttons' else a[fk],
                       motion(b[fk], ins) if fk == 'motion' else buttons(b[fk]) if fk == 'buttons' else b[fk]) for fk in a if a[fk] != b[fk])))
        counts['commands'] = len(cx)
        if cx: sec += ['**Command records** (parameter table sub-table 4)', ''] + cx + ['']
        for t in sorted(set(e0) | set(e1)):
            if t in (3, 4, 6, 8): continue
            x, y = resblk(f[0], e0, t), resblk(f[1], e1, t)
            if x == y: continue
            if x is None or y is None: other.append('type %d %s only in %s' % (t, RESNAME.get(t, ''), 'Arcade' if x is None else 'Arrange')); continue
            nb = sum(1 for i in range(min(len(x), len(y))) if x[i] != y[i])
            other.append('type %d %s: %s' % (t, RESNAME.get(t, ''), '%d bytes differ' % nb if len(x) == len(y) else '%d -> %d bytes' % (len(x), len(y))))
        if other: sec += ['**Other resource types** (not decoded)', ''] + ['- ' + o for o in other] + ['']
        summary.append('| %02X | %s | %d | %d | %d | %d | %d | %d |' % (cid, name, counts['battle'], counts['fighter'], counts['bullet'], counts['effect'], counts['commands'], len(other)))
        body += ['## %02X %s' % (cid, name), ''] + (sec or ['No differences.', ''])
    md += ['| id | character | battle records | fighter scripts | bullet scripts | effect scripts | command records | other types |',
           '|---|---|---|---|---|---|---|---|'] + summary + [''] + body
    open(os.path.join(OUT, 'BALANCE-DIFF.md'), 'w').write('\n'.join(md) + '\n')
    print('wrote %s/BALANCE-DIFF.md: %d characters' % (OUT, len(summary)))

def main():
    args = sys.argv[1:]; iso = os.environ.get('KOFXI_ISO', os.path.join(os.path.dirname(R), 'kofxips2/original/kofxi.iso')); only = None; diff = False
    while args:
        a = args.pop(0)
        if a == '--iso' and args: iso = args.pop(0)
        elif a == '--chara' and args: only = {int(x, 16) for x in args.pop(0).split(',')}
        elif a == '--diff': diff = True
        else: sys.exit(__doc__)
    if not os.path.exists(iso): sys.exit('no disc image at %s (--iso PATH or KOFXI_ISO)' % iso)
    I = Iso(iso); os.makedirs(OUT, exist_ok=True)
    com = {}
    for k, f in ((0, 'FIGHT.BCC'), (1, 'FIGHTA.BCC')): com[k] = Common(unbcc(I.get('data/pack/' + f)))
    ins = com[0].inscripts()
    with open(os.path.join(OUT, 'common.txt'), 'w') as o:
        for k in (0, 1):
            c = com[k]; o.write('==== %s (g_settings.arcadeMode = %d)\n-- input scripts (pack 5 entry 5; pad command 0x23 + index), numpad(frames), oldest first\n' % (['FIGHT.BCC', 'FIGHTA.BCC'][k], k))
            for i, s in enumerate(c.inscripts()): o.write('  in%-3d (cmd 0x%02X): %s\n' % (i, 0x23 + i, s))
            for e, nm in ((9, 'CPU parameter tables (entry 9)'), (10, 'CPU decision tables (entry 10)')):
                a, b = c.entry(e); offs = []; j = 0
                while a + 2 * j < b:
                    v = u16(c.d, a + 2 * j)
                    if offs and (v == 0 or v <= 2 * j): break
                    offs.append(v); j += 1
                o.write('-- %s: %d tables\n' % (nm, len(offs)))
                bounds = offs + [b - a]
                for t, ofs in enumerate(offs):
                    end = min([x for x in bounds if x > ofs] + [b - a]); raw = c.d[a + ofs:a + end]
                    o.write('  table %d (%d bytes): %s\n' % (t, len(raw), ' '.join('%d' % x for x in raw[:400]) + (' ...' if len(raw) > 400 else '')))
    stats = {'ai': Counter(), 'aig': Counter(), 'mv': Counter(), 'bad': 0}; chars = 0
    for cid in range(0x40):
        if only is not None and cid not in only: continue
        files = {}
        for alt in (0, 1):
            dr = ('pla' if alt else 'pl') + ('2' if cid >= 0x18 else '')
            files[alt] = I.get('data/%s/%04X.UNI' % (dr, cid))
        if files[0] is None: continue
        chars += 1; name = NAMES[cid] if cid < len(NAMES) else 'CHR%02X' % cid
        dd = os.path.join(OUT, '%02X_%s' % (cid, re.sub(r'[^A-Za-z0-9]+', '', name))); os.makedirs(dd, exist_ok=True)
        texts = {}
        for alt in (0, 1):
            d = files[alt]
            if d is None: continue
            ents = blobents(d); st = stats if alt == 0 else {'ai': Counter(), 'aig': Counter(), 'mv': Counter(), 'bad': 0}
            out = ['%s (id 0x%02X) %s' % (name, cid, ['DATA/PL (Arrange)', 'DATA/PLA (Arcade)'][alt])]
            ai_dump(d, ents, ins, st, out); texts[('cpu', alt)] = '\n'.join(out) + '\n'
            for kind in ('fighter', 'bullet', 'effect'):
                out = ['%s (id 0x%02X) %s' % (name, cid, ['DATA/PL (Arrange)', 'DATA/PLA (Arcade)'][alt])]; moves_dump(d, ents, kind, st, out)
                texts[('moves_' + kind, alt)] = '\n'.join(out) + '\n'
        for (k, alt), t in texts.items():
            if alt == 1 and same(texts.get((k, 0), ''), t):
                p = os.path.join(dd, k + '_a.txt')
                if os.path.exists(p): os.remove(p)
                continue
            open(os.path.join(dd, k + ('_a' if alt else '') + '.txt'), 'w').write(t)
    with open(os.path.join(OUT, 'stats.txt'), 'w') as o:
        o.write('%d characters (DATA/PL, the Arrange data)\n\n-- AI ops per group\n' % chars)
        for g in range(20): o.write('  group %2d: %d\n' % (g, stats['aig'][g]))
        o.write('\n-- AI ops per (group, operand)\n')
        for (g, n), c in sorted(stats['ai'].items()): o.write('  %2d.%-2d %-40s %d\n' % (g, n, aiop((GLAST[g - 1] + 1 if g else 0) + n, None, {}, None, ins)[2], c))
        o.write('\n-- object script ops (%d undecodable words)\n' % stats['bad'])
        for op in range(157): o.write('  0x%02X %-44s %d\n' % (op, SYM.get(OPT[op], hex(OPT[op])), stats['mv'][op]))
    print('wrote %s: %d characters' % (OUT, chars))
    if diff: balance_diff(I, only, ins)

main()
