"""Delay-slot census of the matched code: compile every src/*.c with the diagnostic native (MWCC_DIAG, patches/mwcc-diag 0003)
and tally how b198 filled the slot of each conditional branch that became branch-likely, against the predecessor count of its
target block (docs/MATCHING-TIPS.md "Measured with the diagnostic compiler").

Usage: python3 -I scripts/slotcorpus.py [-j N] [--no-build] [--examples KIND] [--only GLOB]
  Logs go to build/slotcorpus/<unit>.log (--no-build reuses them). Prints one line per (copy|move, predecessor count, kind of the
  other predecessors: empty block or code) with its count; --examples KIND lists units for that line, smallest source first
  (KIND as printed, e.g. "copy preds=2 other-empty").
The rule being checked (BE_schedule.c func_004B7E20): one predecessor -> the target's first instruction is moved into the slot;
two or more -> it is copied and the branch skips it. The branch target is the successor that is not the next block in the
layout (the fall-through). Read-only for the repo apart from build/slotcorpus/. Needs the diagnostic native installed as
tools/compilers/mwcps2-3.0.1b198-051011/mwccps2.native.
"""
import argparse, collections, concurrent.futures as cf, fnmatch, glob, os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = 'mwcps2-3.0.1b198-051011'
OUT = os.path.join(R, 'build/slotcorpus')
CB = {'beqz', 'bnez', 'beq', 'bne', 'blez', 'bgtz', 'bltz', 'bgez', 'bc1t', 'bc1f'}


def build(src):
    u = os.path.basename(src)[:-2]
    log = os.path.join(OUT, u + '.log')
    if os.path.exists(log):
        os.unlink(log)
    env = dict(os.environ, MWCC='native', MWCC_DIAG=log)
    subprocess.run([os.path.join(R, 'scripts/gap.sh'), B, src, os.path.join(OUT, u + '.o'), '-O4,p', '-i',
                    os.path.join(R, 'src'), '-i', os.path.join(R, 'include')], env=env, capture_output=True,
                   stdin=subprocess.DEVNULL)
    return os.path.exists(log)


def tally(logs):
    stat = collections.Counter()
    ex = collections.defaultdict(list)
    for f in logs:
        u = os.path.basename(f)[:-4]
        func = None
        cfg = {}
        for line in open(f, errors='replace'):
            if line.startswith('== '):
                func = line[3:].split(' | ')[0]
                continue
            if line.startswith('SLOTCFG '):
                p = line.split()
                cfg[p[1]] = p[2:]
                continue
            m = re.match(r'SLOT B(\d+) @\w+ (\w+) -> (\w+) f([0-9a-f]+) slot', line)
            if not m:
                continue
            b, op, new, fl = int(m.group(1)), m.group(2), m.group(3), int(m.group(4), 16)
            if op not in CB or new == op:
                continue                    # only conditional branches that became branch-likely
            succ = cfg.get('B%d' % b, [])
            tgt = [s for s in succ if not s.startswith('B%d<-' % (b + 1))] if len(succ) > 1 else succ
            if not tgt:
                continue
            preds = tgt[0].split('<-')[1].split(',') if '<-' in tgt[0] else []
            others = [x for x in preds if x != 'B%d' % b]
            kind = ('copy' if fl & 0x4000000 else 'move') + ' preds=%d' % len(preds) + \
                (' other-empty' if others and all(x.endswith('/0') for x in others) else ' other-code' if others else '')
            stat[kind] += 1
            ex[kind].append((u, func, 'B%d' % b, tgt[0]))
    return stat, ex


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('-j', type=int, default=os.cpu_count() or 4)
    ap.add_argument('--no-build', action='store_true')
    ap.add_argument('--examples')
    ap.add_argument('--only', default='*')
    a = ap.parse_args()
    os.chdir(R)
    srcs = sorted(s for s in glob.glob('src/*.c') if fnmatch.fnmatch(os.path.basename(s), a.only))
    if not a.no_build:
        if not os.path.exists('tools/compilers/%s/mwccps2.native' % B):
            sys.exit('no diagnostic native (patches/mwcc-diag/README.md)')
        os.makedirs(OUT, exist_ok=True)
        with cf.ThreadPoolExecutor(a.j) as x:
            ok = sum(x.map(build, srcs))
        print('%d of %d units compiled with the diagnostic native' % (ok, len(srcs)), file=sys.stderr)
    logs = [os.path.join(OUT, os.path.basename(s)[:-2] + '.log') for s in srcs]
    stat, ex = tally([l for l in logs if os.path.exists(l)])
    if a.examples:
        rows = sorted(ex.get(a.examples, []), key=lambda r: os.path.getsize('src/%s.c' % r[0]))
        for r in rows:
            print('\t'.join(r))
        return
    copies = sum(n for k, n in stat.items() if k.startswith('copy'))
    moves = sum(n for k, n in stat.items() if k.startswith('move'))
    against = sum(n for k, n in stat.items() if (k.startswith('copy preds=1') or k.startswith('copy preds=0')) or
                  (k.startswith('move') and not k.startswith('move preds=1')))
    for k, n in stat.most_common():
        print('%6d  %s' % (n, k))
    print('conditional -> branch-likely: %d copies, %d moves; %d against the rule' % (copies, moves, against))


if __name__ == '__main__':
    main()
