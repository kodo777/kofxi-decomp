"""Stand-in check (docs/PORT.md 'Stand-ins'): no stand-in in config/port_standins.tsv may reach shared gameplay state.

A stand-in skips an unverified function in the port. That is only harmless if nothing the function changes is read by game logic
later. This check walks each stand-in's static call graph in the original ELF (jal, bal and j/b to another function start), from
the stand-in's address, and fails if it reaches a function listed in config/standin_forbidden.tsv (kind func), or if a reached
function accesses a listed data range (kind data) through a lui+offset pair.
Indirect calls (jalr) cannot be followed statically: they are listed with their function, not counted as failures.
Function starts: build/labels.json plus every function the C units define (scripts/cstarts.py), as scripts/portcensus.py.
Usage: python3 -I scripts/standin_check.py [-v]   exit 0 clean, 1 a stand-in reaches forbidden state, 2 usage/input error."""
import json, os, struct, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
BASE = 0xFFF00          # file offset = address - BASE (one segment from 0x100000)
CODE_END = 0x358400


def die(msg):
    print('standin_check: ' + msg, file=sys.stderr); sys.exit(2)


def tsv(path):
    rows = []
    if not os.path.exists(path): return rows
    for line in open(path):
        if line.startswith('#') or not line.strip(): continue
        rows.append(line.rstrip('\n').split('\t'))
    return rows


def symbols():
    names = {}
    for line in open(os.path.join(R, 'config/symbol_addrs.txt')):
        p = line.split('=')
        if len(p) == 2 and p[1].strip().startswith('0x'):
            names[int(p[1].split(';')[0], 16)] = p[0].strip()
    return names


def main():
    verbose = '-v' in sys.argv[1:]
    if [a for a in sys.argv[1:] if a != '-v']: die('usage: scripts/standin_check.py [-v]')
    elf_path = os.path.join(R, 'orig/SLPS_256.60')
    if not os.path.exists(elf_path) or not os.path.exists(os.path.join(R, 'build/labels.json')):
        die('needs orig/SLPS_256.60 and build/labels.json (make build/labels.json)')
    elf = open(elf_path, 'rb').read()
    W = lambda a: struct.unpack_from('<I', elf, a - BASE)[0]
    import cstarts
    starts = sorted(set(int(k, 16) for k in json.load(open(os.path.join(R, 'build/labels.json'))))
                    | set(cstarts.c_functions()))
    starts = [a for a in starts if 0x100000 <= a < CODE_END]
    startset = set(starts)
    end = {a: (starts[i + 1] if i + 1 < len(starts) else CODE_END) for i, a in enumerate(starts)}
    names = symbols()
    nm = lambda a: names.get(a, 'FUN_%08x' % a)

    ffunc, fdata = {}, []
    for row in tsv(os.path.join(R, 'config/standin_forbidden.tsv')):
        if len(row) < 4 or row[0] not in ('func', 'data'): die('bad row in config/standin_forbidden.tsv: %r' % row)
        a = int(row[1], 16)
        if row[0] == 'func': ffunc[a] = row[3]
        else: fdata.append((a, a + int(row[2], 0), row[3]))

    def scan(f):
        """callees, indirect-call sites, data accesses of function f"""
        calls, ind, data, hi = set(), [], [], {}
        for a in range(f, end[f], 4):
            w = W(a); op = w >> 26; rs = w >> 21 & 31; rt = w >> 16 & 31; imm = w & 0xFFFF; simm = imm - (imm >> 15 << 16)
            if op in (2, 3):                                     # j, jal
                t = (a & 0xF0000000) | (w & 0x3FFFFFF) << 2
                if t in startset and (op == 3 or not f <= t < end[f]): calls.add(t)
            elif op == 0 and (w & 63) == 9:                      # jalr
                ind.append(a)
            elif op == 1 and rt == 17 or op == 4 and rs == 0 and rt == 0:   # bal; b to another function (tail call)
                t = a + 4 + (simm << 2)
                if t in startset and not f <= t < end[f]: calls.add(t)
            elif op == 15:                                       # lui
                hi[rt] = imm << 16
                continue
            ea = None
            if rs in hi and op in (9, 32, 33, 35, 36, 37, 39, 40, 41, 43, 49, 55, 57, 63, 30, 31):
                ea = (hi[rs] + simm) & 0xFFFFFFFF                # addiu and loads/stores, incl. lq/sq/ld/sd/lwc1/swc1
                data.append((a, ea))
            # register writes: addiu off a tracked base keeps tracking the result; any other write drops the register
            if op == 9 and ea is not None: hi[rt] = ea
            elif op in (8, 9, 10, 11, 12, 13, 14, 24, 25, 26, 27, 32, 33, 34, 35, 36, 37, 38, 39, 55): hi.pop(rt, None)
            elif op == 0 or op == 28: hi.pop(w >> 11 & 31, None)
        return calls, ind, data

    bad = 0; out = []
    for row in tsv(os.path.join(R, 'config/port_standins.tsv')):
        name = row[0]
        try: s = int(name.split('_')[-1], 16)
        except ValueError: s = next((a for a, n in names.items() if n == name), None)
        if s is None or s not in startset: die('stand-in %s: no function start at its address' % name)
        seen, todo, parent = {s}, [s], {s: None}
        hits, indirect = [], []
        while todo:
            f = todo.pop()
            if f in ffunc:
                hits.append((f, 'calls %s (%s)' % (nm(f), ffunc[f]))); continue
            calls, ind, data = scan(f)
            indirect += [(f, a) for a in ind]
            for (a, ea) in data:
                for lo, hi_, why in fdata:
                    if lo <= ea < hi_: hits.append((f, 'accesses 0x%X at 0x%X (%s)' % (ea, a, why)))
            for t in sorted(calls):
                if t not in seen: seen.add(t); parent[t] = f; todo.append(t)
        def path(f):
            p = []
            while f is not None: p.append(nm(f)); f = parent[f]
            return ' <- '.join(p)
        if hits:
            bad += 1
            for f, what in hits: out.append('FAIL %s: %s, via %s' % (name, what, path(f)))
        else:
            out.append('ok %s: %d functions reached, none forbidden%s' % (name, len(seen),
                       ', %d indirect calls not followed' % len(indirect) if indirect else ''))
        if verbose:
            for f, a in indirect: out.append('    indirect call at 0x%X in %s (via %s)' % (a, nm(f), path(f)))
    print('\n'.join(out))
    print('# stand-in check: %d stand-in(s), %d reach forbidden state' % (len(tsv(os.path.join(R, 'config/port_standins.tsv'))), bad))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
