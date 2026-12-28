#!/usr/bin/env python3
"""The permuter cleanup worklist: matched functions whose C still carries decomp-permuter artifacts (generate only).

usage: python3 -I scripts/permclean.py [--check]     writes docs/PERM-CLEANUP.md (--check: exit 1 if it would change)

A function matched by the permuter (a `match: ... via permuter` commit), or matched with a permuter-style trick by hand or by an
agent, compiles byte-identically but can read like no programmer of 2005 wrote it: aliases named new_var, an assignment
hidden in an argument (`obj + (new_var2 = 4)`), self-assignments, `+ 0`, do/while(0), goto. Each is a candidate for a plain-C
rewrite that must stay byte-identical (scripts/fn.py check UNIT, make verify MATCH): either the artifact is not load-bearing
and goes, or it is, and the rewrite records why (a comment naming what the compiler needs). The list below is that worklist,
per function: the artifacts found in the function's current source, by kind, worst first; rows already rewritten carry a
`/* permclean: ... */` comment in the function and are listed as done.
Kinds (score): alias new_var/temp_/phi_ names (3), assignment inside an expression (3), self-assignment (3), no-op arithmetic
(2), do/while(0) (2), if (0)/if (1) (2), goto (1), empty statement (1), register keyword (1), noted variable reuse (3:
config list NOTES below, user rule 2026-12-22 for 0x14E3F0).
"""
import os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(R, 'docs/PERM-CLEANUP.md')
# functions matched with a reuse the permuter (or an agent copying it) introduced; user rule 2026-12-22 for 0x14E3F0
NOTES = {0x14E3F0: 'variable reuse: check whether a clean version (separate n) still matches (the slot number n shares the range-clamp variable lo)'}
KINDS = [  # (kind, score, regex on the function body with comments and strings blanked)
    ('alias name', 3, re.compile(r'\b(?:new_var\d*|temp_\w+|phi_\w+|saved_reg_\w+)\b')),
    ('assignment inside an expression', 3, re.compile(r'[(,]\s*\w+\s*=(?!=)[^;]*?\)')),
    ('self-assignment', 3, re.compile(r'(?<![\w.>])(\w+)\s*=\s*\1\s*;')),
    ('no-op arithmetic', 2, re.compile(r'[+\-|^]\s*0(?![\w.x])\s*[;)\],]|\*\s*1(?![\w.])\s*[;)\],]|\(\s*0\s*\+')),
    ('do/while(0)', 2, re.compile(r'while\s*\(\s*0\s*\)')),
    ('if (0)/if (1)', 2, re.compile(r'\bif\s*\(\s*[01]\s*\)')),
    ('goto', 1, re.compile(r'\bgoto\b')),
    ('empty statement', 1, re.compile(r';\s*;')),
    ('register keyword', 1, re.compile(r'\bregister\b')),
]


def blank(s):
    """comments and string/char literals replaced by spaces (positions kept)"""
    out = []; i = 0; n = len(s)
    while i < n:
        if s.startswith('/*', i):
            j = s.find('*/', i + 2); j = n if j < 0 else j + 2; out.append(re.sub(r'[^\n]', ' ', s[i:j])); i = j
        elif s.startswith('//', i):
            j = s.find('\n', i); j = n if j < 0 else j; out.append(' ' * (j - i)); i = j
        elif s[i] in '"\'':
            q = s[i]; j = i + 1
            while j < n and s[j] != q: j += 2 if s[j] == '\\' else 1
            out.append(' ' * (j + 1 - i)); i = j + 1
        else: out.append(s[i]); i += 1
    return ''.join(out)


def body(src, name):
    """(start, end) of the definition of name in src (blanked text), or None"""
    b = blank(src)
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), b):
        i = m.end(); depth = 1
        while i < len(b) and depth: depth += {'(': 1, ')': -1}.get(b[i], 0); i += 1
        j = i
        while j < len(b) and b[j] in ' \t\n': j += 1
        if j < len(b) and b[j] == '{' and (m.start() == 0 or b[:m.start()].rstrip()[-1:] not in ('=', ',', '(')):
            depth = 0; k = j
            while k < len(b):
                depth += {'{': 1, '}': -1}.get(b[k], 0); k += 1
                if depth == 0: break
            ls = b.rfind('\n', 0, m.start()) + 1
            return ls, k
    return None


def names():
    out = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+);', l)
        if m: out[int(m.group(2), 16)] = m.group(1)
    return out


def scan():
    """(rows, missing): rows (done, -score, addr, name, unit, how, found, note), sorted worst first"""
    sy = names()
    perm = {}
    for l in subprocess.run(['git', '-C', R, 'log', '--format=%h %as %s', '--grep=via permuter'], capture_output=True, text=True).stdout.splitlines():
        m = re.search(r'\((0x[0-9A-Fa-f]+)\) via permuter', l)
        if m: perm.setdefault(int(m.group(1), 16), (l.split()[0], l.split()[1]))
    rows, missing = [], []
    for a in sorted(set(perm) | set(NOTES)):
        unit = subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts/fn.py'), 'unitof', hex(a)], capture_output=True, text=True, cwd=R).stdout.strip()
        p = os.path.join(R, 'src/%s.c' % unit)
        name = sy.get(a, 'FUN_%08x' % a)
        if not unit or not os.path.exists(p): missing.append((a, name, 'no src unit (not matched any more?)')); continue
        src = open(p).read(); bb = body(src, name)
        if bb is None: missing.append((a, name, 'definition not found in src/%s.c' % unit)); continue
        text = src[bb[0]:bb[1]]; bl = blank(text)
        bl = re.sub(r'\bfor\s*\([^()]*(?:\([^()]*\)[^()]*)*\)', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), bl)   # for (;;) headers: not empty statements
        line0 = src.count('\n', 0, bb[0]) + 1
        found = []
        for kind, score, rx in KINDS:
            hits = [line0 + bl.count('\n', 0, m.start()) for m in rx.finditer(bl)]
            if hits: found.append((kind, score, hits))
        if a in NOTES: found.append(('noted: ' + NOTES[a], 3, []))
        pre = re.search(r'/\*\s*permclean:\s*((?:[^*]|\*(?!/))*)\*/\s*$', src[:bb[0]])   # the marker right above the definition, or inside it
        done = pre or re.search(r'/\*\s*permclean:\s*(.*?)\*/', text, re.S)
        score = sum(s * max(1, len(h)) for _, s, h in found)
        how = 'permuter %s %s' % perm[a] if a in perm else 'noted'
        rows.append((done is not None, -score, a, name, unit, how, found, done.group(1).strip() if done else ''))
    rows.sort()
    return rows, missing


def gen():
    rows, missing = scan()
    todo = [r for r in rows if not r[0] and r[6]]; clean = [r for r in rows if not r[0] and not r[6]]; done = [r for r in rows if r[0]]
    o = ['# Permuter cleanup worklist (generated by scripts/permclean.py; do not edit by hand)', '',
         'Functions matched by the permuter (or noted below) whose C still has permuter artifacts. Rewrite each as plain C that stays',
         'byte-identical (`fn.py check UNIT`, `make verify` MATCH), worst first; an artifact the compiler needs stays with a comment',
         'saying why, and the function gets a `/* permclean: what was tried, what stayed */` comment so it is listed as done.', '',
         '%d functions: %d with artifacts, %d done, %d with none found.' % (len(rows), len(todo), len(done), len(clean)), '',
         '| addr | function | unit | matched | score | artifacts (kind: source lines) |', '|---|---|---|---|---|---|']
    for _, s, a, name, unit, how, found, _ in todo:
        o.append('| 0x%X | %s | %s | %s | %d | %s |' % (a, name, unit, how, -s, '; '.join('%s: %s' % (k, ','.join(map(str, h)) or '-') for k, _, h in found).replace('|', '/')))
    if done:
        o += ['', '## Done', '', '| addr | function | unit | note |', '|---|---|---|---|']
        o += ['| 0x%X | %s | %s | %s |' % (a, name, unit, re.sub(r'\s+', ' ', note).replace('|', '/')) for _, _, a, name, unit, _, _, note in done]
    if clean:
        o += ['', '## No artifact found', '', ', '.join('0x%X %s' % (a, name) for _, _, a, name, *_ in clean)]
    if missing:
        o += ['', '## Not found', ''] + ['- 0x%X %s: %s' % m for m in missing]
    return '\n'.join(o) + '\n'


def main(a):
    if a not in ([], ['--check']): print(__doc__, file=sys.stderr); return 2
    t = gen()
    if a == ['--check']:
        old = open(OUT).read() if os.path.exists(OUT) else ''
        if old != t: print('permclean: docs/PERM-CLEANUP.md is stale (run scripts/permclean.py)'); return 1
        return 0
    open(OUT, 'w').write(t)
    print('permclean: %s' % t.split('\n')[6])
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
