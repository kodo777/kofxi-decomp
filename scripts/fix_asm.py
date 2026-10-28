"""Make splat's asm reproduce the original bytes exactly.
splat/spimdisasm output is not always re-assemblable (data disassembled as code, opcodes GNU as rejects, pseudo-ops that encode
differently). This tool patches the offending instruction lines to `.word 0x........` using the raw word in splat's line comment
(`/* FILEOFF VRAM WORD_AS_BYTES */`). Two modes:
  fix_asm.py assemble FILE.s...        iterate: assemble, patch every line GNU as rejects, until it assembles
  fix_asm.py mismatch ORIG.elf IMAGE   patch every line whose assembled word differs from the original (needs a built image)
Patched lines are counted and listed in build/fix_asm_report.txt."""
import os, re, subprocess, sys
AS = ['mips64-linux-gnu-as', '-EL', '-march=r5900', '-mabi=o64', '-G0', '-Iinclude']
CMT = re.compile(r'^(\s*)/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s*(.*)$')
FILES = ['asm/sdk.s', 'asm/game1.s', 'asm/libs.s', 'asm/game2.s']          # code segments (the data segment is .word already)
def word_of(hexbytes): return int.from_bytes(bytes.fromhex(hexbytes), 'little')
def patch(path, lines_to_patch, why, report):
    L = open(path).read().split('\n'); n = 0
    for ln in sorted(lines_to_patch):
        m = CMT.match(L[ln - 1])
        if not m or m.group(5).startswith('.word'): continue
        rest = m.group(5)
        L[ln - 1] = '%s/* %s %s %s */ .word 0x%08X /* was: %s */' % (m.group(1), m.group(2), m.group(3), m.group(4), word_of(m.group(4)), rest.replace('*/', '* /'))
        report.write('%s:%d %s %s\n' % (path, ln, why, rest)); n += 1
    open(path, 'w').write('\n'.join(L)); return n
def assemble(path, obj):
    r = subprocess.run(AS + ['-o', obj, path], capture_output=True, text=True)
    errs = {int(m.group(1)) for m in re.finditer(r'^%s:(\d+): Error' % re.escape(path), r.stderr, re.M)}
    other = [l for l in r.stderr.splitlines() if 'Error' in l and not re.match(r'^%s:(\d+): Error' % re.escape(path), l)]
    return r.returncode, errs, other
def main():
    os.makedirs('build/asm', exist_ok=True)
    rep = open('build/fix_asm_report.txt', 'a')
    if sys.argv[1] == 'assemble':
        for path in sys.argv[2:] or FILES:
            obj = 'build/' + path + '.o'; os.makedirs(os.path.dirname(obj), exist_ok=True)
            for it in range(20):
                rc, errs, other = assemble(path, obj)
                if rc == 0: print('%s: assembles (%d iterations)' % (path, it)); break
                if other and not errs: print('%s: non-line errors: %s' % (path, other[:3])); sys.exit(1)
                n = patch(path, errs, 'as-error', rep); print('%s: patched %d lines (iteration %d)' % (path, n, it))
                if n == 0: print('no progress'); sys.exit(1)
    elif sys.argv[1] == 'mismatch':
        orig = open(sys.argv[2], 'rb').read(); img = open(sys.argv[3], 'rb').read()
        assert len(orig) == len(img), 'image size %d != original %d' % (len(img), len(orig))
        bad = {i for i in range(0, len(orig), 4) if orig[i:i + 4] != img[i:i + 4]}
        print('mismatching words:', len(bad))
        todo = 0
        for path in FILES:
            idx = {}
            for ln, l in enumerate(open(path).read().split('\n'), 1):
                m = CMT.match(l)
                if m: idx[int(m.group(2), 16)] = ln
            hit = {idx[o] for o in bad if o in idx}
            if hit: todo += patch(path, hit, 'mismatch', rep)
        print('patched', todo)
        sys.exit(0 if not bad else 2)
main()
