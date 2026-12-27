"""Progress for GAME code only (the number we track).
Game set   = functions labelled `game` by scripts/classify.py (build/labels.json), ~2,750 functions, ~879 KB.
Matched    = functions in a decompiled C unit (config/cfiles.tsv) that (1) are defined in C in src/<unit>.c (not INCLUDE_ASM) and
             (2) whose address range in the rebuilt image build/slps.bin is byte-identical to the original ELF.
Bytes      = distance to the next function start (includes the 16-byte alignment padding), the same measure as the game total.
Usage: python3 -I scripts/progress.py [--json build/progress.json]
       python3 -I scripts/progress.py --ro     read-only: never touches build/, trusts that committed C units verified (batch.sh checks
                                               make verify after every item), and shows the running batch. Safe during a batch."""
import csv, json, os, re, sys
OFF = 0xFFF00
lab = json.load(open('build/labels.json')); A = sorted(int(k, 16) for k in lab)
CODE_HI = 0x358400
sz = {A[i]: (A[i + 1] if i + 1 < len(A) else CODE_HI) - A[i] for i in range(len(A))}
game = [a for a in A if lab[hex(a)] == 'game']
names = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m: names[int(m.group(2), 16)] = m.group(1)
orig = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
RO = '--ro' in sys.argv
img = open('build/slps.bin', 'rb').read() if os.path.exists('build/slps.bin') and not RO else None
rows = [r for r in csv.reader(open('config/cfiles.tsv'), delimiter='\t') if r and not r[0].startswith('#') and r[0] != 'name']
matched, notes = [], []
for r in rows:
    name, s, e = r[0], int(r[1], 0), int(r[2], 0)
    src = re.sub(r'(?m)^\s*INCLUDE_ASM\(.*$', '', open('src/%s.c' % name).read())
    src = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group()), src, flags=re.S)   # comments may hold ( ) ; { }
    src = re.sub(r'//[^\n]*', '', src)
    ok_img = RO or (img is not None and img[s - OFF:e - OFF] == orig[s - OFF:e - OFF])
    for a in A:
        if not s <= a < e or a % 8: continue
        n = names.get(a, 'FUN_%08x' % a)
        in_c = re.search(r'(?m)^[^\n#;]*\b%s\s*\([^;{]*\)\s*(?:[^;{}()]+;\s*)*\{' % re.escape(n), src) is not None   # a definition: (params) [K&R declarations;] {
        if in_c and ok_img and lab[hex(a)] == 'game': matched.append(a)
        elif in_c and not ok_img: notes.append('%s (%s) is C but the image range differs / no image' % (n, name))
        elif in_c and lab[hex(a)] != 'game': notes.append('%s is matched but labelled library by the classifier' % n)
gb = sum(sz[a] for a in game); mb = sum(sz[a] for a in matched)
out = dict(game_functions=len(game), matched_functions=len(matched), game_bytes=gb, matched_bytes=mb,
           all_functions=len(A), code_bytes=sum(sz.values()), image_checked=img is not None)
print('GAME CODE   functions: %d / %d matched (%.2f%%)    bytes: %d / %d (%.2f%%)' % (len(matched), len(game), 100 * len(matched) / len(game), mb, gb, 100 * mb / gb))
print('(whole binary: %d functions, %d code bytes; library code stays as assembly)' % (len(A), sum(sz.values())))
for n in notes: print('  note:', n)
if img is None and not RO: print('  note: build/slps.bin missing, nothing counted as verified (run `make`)')
if '--json' in sys.argv: json.dump(out, open(sys.argv[sys.argv.index('--json') + 1], 'w'), indent=1)

if RO:
    import collections
    cnt = collections.Counter(l.split('|')[8].strip() for l in open('docs/QUEUE.md') if l.startswith('| ') and l.split('|')[1].strip().isdigit())
    print('queue: %d todo, %d retry, %d failed, %d parked, %d deferred | blocked (tooling/data, separate): %d | asm-only %d, skip %d, gcc-unit %d, matched %d' % tuple(
        cnt[k] for k in ('todo', 'retry', 'failed', 'parked', 'deferred', 'blocked', 'asm-only', 'skip', 'gcc-unit', 'matched')))
    import glob, subprocess
    print('(read-only: image not re-checked; last `make verify` is run by batch.sh after each item)')
    try:
        pid = int(open('build/batch.lock').read().split()[0]); os.kill(pid, 0)
        logs = sorted(glob.glob('logs/batch-2*.txt')); print('batch in progress (pid %d): %s' % (pid, logs[-1] if logs else '?'))
        if logs: print('  ' + '\n  '.join(open(logs[-1]).read().strip().split('\n')[-3:]))
    except (OSError, ValueError):
        # no batch.sh, but the nightly unit may be in its permuter-only phase (overnight.sh -> scripts/permute_only.sh, no Claude
        # calls) or kofxi-permute may run: say so, with the deadline and what the workers hold (2026-12-22: status said only
        # 'no batch running' while the unit ran the permuter for 7 h)
        import time
        root = os.path.realpath('.'); po = []; pa = []
        for d in os.listdir('/proc'):
            if not d.isdigit(): continue
            try:
                cmd = open('/proc/%s/cmdline' % d, 'rb').read().split(b'\0')
                if os.path.realpath('/proc/%s/cwd' % d) != root: continue
            except OSError: continue
            try: env = dict(e.split(b'=', 1) for e in open('/proc/%s/environ' % d, 'rb').read().split(b'\0') if b'=' in e)
            except OSError: env = {}
            # the deadline: permute_only.sh exports PERMUTE_ONLY_END after it starts, so only its workers' environment has it
            if len(cmd) > 1 and cmd[1].endswith(b'scripts/permute_only.sh'): po.append((int(d), env.get(b'PERMUTE_ONLY_END')))
            elif len(cmd) > 1 and cmd[1].endswith(b'scripts/permute_all.sh'): pa.append((int(d), env.get(b'PERMUTE_ONLY_END')))
        units = [u for u in ('kofxi-batch', 'kofxi-permute') if subprocess.run(['systemctl', '--user', 'is-active', '--quiet', u]).returncode == 0]
        if po or pa or units:
            held = sorted(f for f in os.listdir('build/permuter/inflight')) if os.path.isdir('build/permuter/inflight') else []
            until = next((time.strftime('%Y-%m-%d %H:%M', time.localtime(int(e))) for _, e in po + pa if e), None)
            print('no batch.sh running, but the permuter-only phase is active: %s%s%s; %d worker%s%s' % (
                'unit ' + ', '.join(units) if units else 'no systemd unit',
                ', scripts/permute_only.sh pid %s' % ','.join(str(p_) for p_, _ in po) if po else '',
                ' until %s' % until if until else '', len(pa), '' if len(pa) == 1 else 's',
                ' (permuting %s)' % ', '.join(held) if held else ''))
            print('  (no Claude calls; `make nightly-stop` or `make permute-stop` stops it)')
        else: print('no batch running')
