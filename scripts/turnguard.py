"""Hard stop for batch items: after TURNGUARD_MAX (40) tool calls without a better `fn.py check` result, the agent may only record
its best attempt and stop (2026-12-22: the parked Opus items averaged 88 turns, the tail of them without progress; docs/TOOLS.md
'Turn guard'). A Claude Code PreToolUse hook (.claude/settings.json); inactive unless KOFXI_ITEM is set (batch.sh sets it per item
and clears build/turnguard/), so interactive sessions are never affected.

  python3 -I scripts/turnguard.py pre      hook: reads the tool call (JSON on stdin), counts it, and denies it once the limit is
                                           passed unless it is on the closing list below
Gain: a line of build/turnguard/progress.tsv (unit, mean match %, verify ok; written by `fn.py check` during a batch item) with a
higher % than any before, or a byte-identical image (after that nothing is limited). Closing list, always allowed: fn.py fail/done/
rename/status/check (check at most TURNGUARD_CHECKS (2) more times, to confirm a restored best attempt), git add/commit/status/diff/
log/show, Read, Write and Edit. Everything else (explain, colorsolve, grep, info, ...) is denied with the reason."""
import json, os, re, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D = os.path.join(R, 'build', 'turnguard')
MAX = int(os.environ.get('TURNGUARD_MAX', 40))
CHECKS = int(os.environ.get('TURNGUARD_CHECKS', 2))
CLOSE = re.compile(r'^\s*(cd \S+ *&& *)?(python3 -I scripts/fn\.py (fail|done|rename|status)\b|git (add|commit|status|diff|log|show)\b)')
CHECK = re.compile(r'^\s*(cd \S+ *&& *)?python3 -I scripts/fn\.py check\b')

def load():
    try: return json.load(open(os.path.join(D, 'state.json')))
    except (OSError, ValueError): return {'calls': 0, 'gain_at': 0, 'best': None, 'seen': 0, 'matched': False, 'checks_after': 0}

def progress(st):
    """fold new progress lines into the state: a better % moves gain_at to the current call"""
    try: lines = open(os.path.join(D, 'progress.tsv')).read().splitlines()
    except OSError: return
    for l in lines[st['seen']:]:
        c = l.split('\t')
        if len(c) < 3: continue
        pct, ok = float(c[1]), c[2] == '1'
        if ok and pct >= 100.0: st['matched'] = True
        if st['best'] is None or pct > st['best']: st['best'] = pct; st['gain_at'] = st['calls']
    st['seen'] = len(lines)

def pre():
    if not os.environ.get('KOFXI_ITEM'): return 0
    try: ev = json.load(sys.stdin)
    except ValueError: return 0
    os.makedirs(D, exist_ok=True)
    st = load(); st['calls'] += 1; progress(st)
    tool = ev.get('tool_name', ''); cmd = (ev.get('tool_input') or {}).get('command', '') if tool == 'Bash' else ''
    deny = None
    if not st['matched'] and st['calls'] - st['gain_at'] > MAX:
        if tool in ('Read', 'Write', 'Edit') or (tool == 'Bash' and CLOSE.match(cmd)): pass
        elif tool == 'Bash' and CHECK.match(cmd) and st['checks_after'] < CHECKS: st['checks_after'] += 1
        else:
            deny = ('Hard stop: %d tool calls without a better fn.py check result (best %s%%). Record the best attempt now and stop: '
                    'make sure src/<unit>.c holds it (fn.py check may run %d more time(s) to confirm), then '
                    '`python3 -I scripts/fn.py fail <unit> "best NN.N%%: what differs and what was tried"` and commit as in the '
                    'skill step 7. Only fn.py fail/done/check/status, git add/commit/status/diff and Read/Write/Edit are allowed now.'
                    % (st['calls'] - st['gain_at'] - 1, st['best'] if st['best'] is not None else '-', CHECKS - st['checks_after']))
            st.setdefault('denied', 0); st['denied'] = st.get('denied', 0) + 1
            if st['denied'] == 1:
                with open(os.path.join(R, 'build', 'turnguard_stops.tsv'), 'a') as f: f.write('%s\t%d\t%s\n' % (os.environ['KOFXI_ITEM'], st['calls'], st['best']))
    json.dump(st, open(os.path.join(D, 'state.json'), 'w'))
    if deny:
        print(json.dumps({'hookSpecificOutput': {'hookEventName': 'PreToolUse', 'permissionDecision': 'deny', 'permissionDecisionReason': deny}}))
    return 0

if __name__ == '__main__':
    if sys.argv[1:] == ['pre']: sys.exit(pre())
    print(__doc__); sys.exit(2)
