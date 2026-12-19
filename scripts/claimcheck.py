"""Check claims in an open row's notes ("CODE MATCHES", "should be a full match", "unverified", ...) by building the saved attempt.

An agent that runs out of attempts often writes what it believes is left ("only reloc-name diffs: CODE MATCHES", "change [1] to
[0]; should be a full match (attempt limit hit, unverified)"). 2026-12-18: of two such notes, one was right as stated and one
was wrong twice (0x13A500). So a claim is treated as unverified until the build says MATCH:
  - the saved attempt nonmatching/<unit>.c is built as it is (scripts/trysrc.py: fn.py start, fn.py check, make verify);
  - a match is committed `match: ... (claimed in the note, verified by claimcheck)`;
  - otherwise the row's note gets `[claimcheck DATE: the saved attempt builds to N%, not a match; the claim is unverified]` in front
    (committed `queue: claimcheck ...`) and the % it measured; the parked tier ranks such rows first (fn.py peek).
A row is checked once per version of its attempt (build/claimcheck.tsv: addr, sha1 of nonmatching/<unit>.c).

Usage: python3 -I scripts/claimcheck.py ADDR...     (batch.sh after a parked-tier attempt)
       python3 -I scripts/claimcheck.py --all       (pre-flight: every open row whose newest note or attempt header claims)
       python3 -I scripts/claimcheck.py --list      (print the rows that carry a claim; builds nothing)
Exit: 0 checked or nothing to check, 10 at least one match committed, 3 tree or image not restored (batch.sh stops), 2 usage."""
import datetime, hashlib, os, re, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import trysrc as T

CLAIM = re.compile(r"CODE MATCHES|code matches|should be a (?:full|complete) match|should (?:now )?(?:fully )?match|would (?:fully )?match|"
                   r"\bunverified\b|attempt limit hit|only reloc(?:ation)?[- ]name diffs", re.I)
OPEN = ('parked', 'deferred', 'failed', 'retry')
CACHE = 'build/claimcheck.tsv'

def rows():
    out = {}
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[2].startswith('0x'): out[int(c[2], 16)] = c
    return out

def newest(note):
    """the newest part of a note: notes are prepended, segments joined by ' / ' (setrow) or ' | batch note: '; take up to the
    first older claimcheck/explain marker, at most 700 characters"""
    note = re.sub(r'^\[(?:explain|claimcheck)[^\]]*\]\s*', '', note)
    cut = re.search(r'\[claimcheck ', note)
    return note[:cut.start() if cut else 700][:700]

def header(u):
    p = 'nonmatching/%s.c' % u
    if not os.path.exists(p): return ''
    m = re.match(r'/\*(.*?)\*/', open(p, errors='replace').read(4000), re.S)
    return newest(m.group(1)) if m else ''

def claim(addr, c):
    u = T.unit(addr)
    t = newest(c[9]) + ' ' + header(u)
    m = CLAIM.search(t)
    return m.group(0) if m and os.path.exists('nonmatching/%s.c' % u) else None

def cache():
    return {l.split('\t')[0]: l.split('\t')[1].strip() for l in open(CACHE) if '\t' in l} if os.path.exists(CACHE) else {}

def annotate(addr, text, pct):
    L = open('docs/QUEUE.md').read().split('\n')
    for i, l in enumerate(L):
        c = l.split('|')
        if len(c) == 11 and c[2].strip() == '0x%x' % addr:
            c[9] = ' %s %s ' % (text.replace('|', '/'), c[9].strip()); L[i] = '|'.join(c)
    open('docs/QUEUE.md', 'w').write('\n'.join(L))
    if pct:
        P = [l for l in open('config/queue_pct.tsv').read().split('\n') if l.strip() and not l.startswith('0x%x\t' % addr)]
        old = next((l.split('\t')[1] for l in open('config/queue_pct.tsv') if l.startswith('0x%x\t' % addr)), None)
        if old is None or float(pct) > float(old):   # a higher measured % is the row's new best; never lower it
            P.append('0x%x\t%s' % (addr, pct)); P.sort(key=lambda l: int(l.split('\t')[0], 16))
            open('config/queue_pct.tsv', 'w').write('\n'.join(P) + '\n')

def check(addr, c, cc):
    u = T.unit(addr); text = open('nonmatching/%s.c' % u).read()
    h = hashlib.sha1(text.encode()).hexdigest()
    if cc.get('0x%x' % addr) == h: return 0
    good, pcts, out = T.attempt(addr, text)
    with open(CACHE, 'a') as f: f.write('0x%x\t%s\n' % (addr, h))
    if good:
        ok = T.done(addr, 'match: %s (0x%X): the saved attempt, claimed in its note, verified by claimcheck\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (c[3], addr))
        print('0x%X: claim checked: MATCH, committed' % addr if ok else '0x%X: claim checked: MATCH but fn.py done refused (rolled back)' % addr)
        return 10 if ok else 0
    num = [float(x) for x in pcts if x.replace('.', '', 1).isdigit()]
    pct = '%.1f' % min(num) if num else ''
    annotate(addr, '[claimcheck %s: the saved attempt builds to %s, not a match; the claim is unverified]' % (datetime.date.today().isoformat(), (pct + '%') if pct else 'no result'), pct)
    T.sh(['git', 'add', 'docs/QUEUE.md', 'config/queue_pct.tsv'])
    T.sh(['git', 'commit', '-q', '-m', 'queue: claimcheck 0x%x: %s, not a match\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (addr, (pct + '%') if pct else 'no result')])
    if not T.clean(): print('claimcheck: tree dirty after 0x%x' % addr); sys.exit(3)
    print('0x%X: claim checked: %s, not a match (note annotated)' % (addr, (pct + '%') if pct else 'no result'))
    return 0

def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'): print(__doc__, file=sys.stderr); sys.exit(2)
    R = rows()
    if a == ['--list']:
        for addr, c in sorted(R.items()):
            if c[8] in OPEN and claim(addr, c): print('0x%x\t%s\t%s' % (addr, c[8], claim(addr, c)))
        return 0
    T.refuse()
    if a == ['--all']: todo = [x for x, c in sorted(R.items()) if c[8] in OPEN]
    else:
        try: todo = [int(x, 16) for x in a]
        except ValueError: print(__doc__, file=sys.stderr); sys.exit(2)
    cc = cache(); rc = 0
    for addr in todo:
        c = R.get(addr)
        if not c or c[8] not in OPEN or not claim(addr, c): continue
        rc = max(rc, check(addr, c, cc))
    return rc

if __name__ == '__main__':
    sys.exit(main())
