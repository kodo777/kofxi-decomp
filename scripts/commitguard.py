"""Commit guard for batch items: a `git commit` that includes build inputs is allowed only after a passing `make verify` (run by
`fn.py check`, `fn.py done` and `fn.py fail` too) with those inputs exactly as they are now (2026-12-25; docs/TOOLS.md 'Commit guard').
A Claude Code PreToolUse hook (.claude/settings.json, matcher Bash); like scripts/turnguard.py inactive unless KOFXI_ITEM is set
(batch.sh sets it per item and clears build/turnguard/, so a verification never carries over from one item to the next), so
interactive sessions and batch.sh's own commits (not tool calls) are never affected.

  python3 -I scripts/commitguard.py mark   called by `make verify` on MATCH: records the fingerprint of the build inputs
                                           (build/turnguard/verified.json)
  python3 -I scripts/commitguard.py pre    hook: reads the tool call (JSON on stdin); denies a `git commit` that would include a
                                           build input unless the fingerprint now equals the recorded one
Build inputs (INPUTS): src/, include/, calib/, config/cfiles.tsv, config/splat.yaml, config/symbol_addrs.txt, config/gap_pad.tsv,
config/size_small.txt. The fingerprint hashes the content of every tracked or untracked (not ignored) file under them, so any edit
after the verification, or a new file, changes it; docs, nonmatching/ and the queue files are not inputs (fn.py done/fail write them
after their verify). Files the commit would include: the index, the paths of `git add` segments in the same command, and every
modified tracked file for `git commit -a/--all`. A commit of none of the inputs (docs, wip bookkeeping without src/) is allowed.
A staged input whose working-tree file differs from the index (and is not re-added in the command) is refused too: the commit
would take the unverified index version. A tooling error in the guard allows the call and is logged in
build/commitguard_errors.log; every denial is a line of build/commitguard_denials.tsv (item, command)."""
import hashlib, json, os, re, shlex, subprocess, sys, time

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D = os.path.join(R, 'build', 'turnguard')
INPUTS = ['src', 'include', 'calib', 'config/cfiles.tsv', 'config/splat.yaml', 'config/symbol_addrs.txt', 'config/gap_pad.tsv',
          'config/size_small.txt', 'config/size_large.txt', 'config/dstrip_units.txt', 'config/port_native_units.txt']
COMMIT = re.compile(r'(^|[;&|(]\s*|\s)git\s+(-C\s+\S+\s+)?commit\b')

def git(*a, inp=None):
    r = subprocess.run(['git', '-C', R] + list(a), input=inp, capture_output=True)
    if r.returncode: raise RuntimeError('git %s: %s' % (' '.join(a), r.stderr.decode(errors='replace').strip()))
    return r.stdout

def fingerprint():
    files = sorted(set(f for f in git('ls-files', '-co', '--exclude-standard', '-z', '--', *INPUTS).decode().split('\0') if f))
    present = [f for f in files if os.path.isfile(os.path.join(R, f))]   # a deleted tracked file is listed by ls-files -c
    objs = git('hash-object', '--stdin-paths', inp='\n'.join(present).encode()).decode().split() if present else []
    h = hashlib.sha1()
    for f, o in zip(present, objs): h.update(('%s %s\n' % (f, o)).encode())
    return h.hexdigest()

def is_input(path):
    p = os.path.normpath(path)
    return any(p == i or p.startswith(i + os.sep) for i in INPUTS) or p in ('.', '')

def short_all(a):
    """-a inside a short-option cluster (-a, -am, -va), before an option that takes the rest as its value (-m, -F, -c, -C, -t)"""
    if not a.startswith('-') or a.startswith('--'): return False
    for ch in a[1:]:
        if ch == 'a': return True
        if ch in 'mFcCt': return False
    return False

def commit_paths(cmd):
    """the repo-relative paths the commit in `cmd` would include"""
    paths = set(f for f in git('diff', '--cached', '--name-only', '-z').decode().split('\0') if f)
    try: toks = shlex.split(cmd, posix=True)
    except ValueError: toks = cmd.split()
    seps = {'&&', '||', ';', '|', '&'}
    i = 0
    while i < len(toks):
        if toks[i] == 'git':
            j = i + 1
            if j + 1 < len(toks) and toks[j] == '-C': j += 2
            sub = toks[j] if j < len(toks) else ''
            k = j + 1; args = []
            while k < len(toks) and toks[k] not in seps: args.append(toks[k]); k += 1
            if sub == 'add':
                fs = [a for a in args if not a.startswith('-')]
                if not fs or any(a in ('-A', '--all', '-u', '--update') for a in args): fs = ['.']
                paths.update(fs)
            elif sub == 'commit':
                if any(a == '--all' or short_all(a) for a in args):
                    paths.update(f for f in git('diff', '--name-only', '-z').decode().split('\0') if f)
                if '--' in args: paths.update(args[args.index('--') + 1:])
            i = k
        else: i += 1
    return paths

def staged_unverified(cmd):
    """staged build inputs whose working-tree content differs from the index and that no `git add` in the command restages: the
    commit would take the index version, which make verify never saw"""
    staged = set(f for f in git('diff', '--cached', '--name-only', '-z').decode().split('\0') if f and is_input(f))
    differ = set(f for f in git('diff', '--name-only', '-z').decode().split('\0') if f)
    added = set()
    for m in re.finditer(r'git\s+(?:-C\s+\S+\s+)?add\s+([^;&|]*)', cmd):
        try: added.update(os.path.normpath(a) for a in shlex.split(m.group(1)) if not a.startswith('-'))
        except ValueError: pass
    return sorted(f for f in staged & differ if not any(f == a or f.startswith(a.rstrip('/') + '/') or a == '.' for a in added))

def mark():
    if not os.environ.get('KOFXI_ITEM'): return 0
    os.makedirs(D, exist_ok=True)
    json.dump({'fingerprint': fingerprint(), 'time': time.time()}, open(os.path.join(D, 'verified.json'), 'w'))
    return 0

def deny(reason):
    print(json.dumps({'hookSpecificOutput': {'hookEventName': 'PreToolUse', 'permissionDecision': 'deny', 'permissionDecisionReason': reason}}))

def pre():
    if not os.environ.get('KOFXI_ITEM'): return 0
    try: ev = json.load(sys.stdin)
    except ValueError: return 0
    if ev.get('tool_name') != 'Bash': return 0
    cmd = (ev.get('tool_input') or {}).get('command', '') or ''
    if not COMMIT.search(cmd): return 0
    try:
        inputs = sorted(p for p in commit_paths(cmd) if is_input(p))
        if not inputs: return 0
        try: rec = json.load(open(os.path.join(D, 'verified.json')))
        except (OSError, ValueError): rec = None
        stale = staged_unverified(cmd)
        if rec and rec.get('fingerprint') == fingerprint() and not stale: return 0
        why = ('no passing make verify in this item' if rec is None else
               'build inputs changed since the last passing make verify' if rec.get('fingerprint') != fingerprint() else
               'staged content differs from the verified working tree (%s)' % ', '.join(stale[:4]))
    except Exception as e:   # the guard must never break a batch item on its own error: allow, and log
        with open(os.path.join(R, 'build', 'commitguard_errors.log'), 'a') as f: f.write('%s\t%s\t%r\n' % (os.environ['KOFXI_ITEM'], cmd, e))
        return 0
    with open(os.path.join(R, 'build', 'commitguard_denials.tsv'), 'a') as f: f.write('%s\t%s\t%s\n' % (os.environ['KOFXI_ITEM'], why, cmd.replace('\n', ' ')))
    deny('Commit refused: %s (%s). Run `python3 -I scripts/fn.py check <unit>` (or `fn.py done <unit>`, or `fn.py fail ...` for a '
         'best attempt) after your last edit, so make verify passes on exactly what you commit, then commit again. Build inputs in '
         'this commit: %s' % (why, 'none recorded' if rec is None else 'fingerprint differs', ', '.join(inputs[:8])))
    return 0

if __name__ == '__main__':
    if sys.argv[1:] == ['pre']: sys.exit(pre())
    if sys.argv[1:] == ['mark']: sys.exit(mark())
    print(__doc__); sys.exit(2)
