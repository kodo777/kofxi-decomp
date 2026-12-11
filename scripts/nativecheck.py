#!/usr/bin/env python3
"""Check the native mwccps2 (MWCC=native in gap.sh) against mwccps2.exe: byte-identical objects for every unit and saved attempt.

    nativecheck.py [-j N] [--only GLOB] [--pad N[,N...]] [--set src|nonmatching|all] [--build B] [--out DIR]

Compiles each file twice through scripts/gap.sh (MWCC=exe and MWCC=native, same flags as the Makefile: -O4,p -i src -i include) and
compares the objects byte for byte. --pad also builds both at each GAP_ENV_PAD given (the env/argv size sensitivity, docs/TOOLS.md),
recording whether each backend's object changes with the pad. Writes DIR/report.tsv (file, pad, verdict, exe sha, native sha,
seconds exe, seconds native) and prints a summary. Verdicts: SAME, DIFF, EXE_FAIL, NATIVE_FAIL, BOTH_FAIL.
Read-only for the repo: objects go to DIR (default build/nativecheck/).
"""
import argparse, concurrent.futures as cf, glob, hashlib, os, subprocess, sys, time

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def build(backend, src, out, build_id, pad):
    env = dict(os.environ, MWCC=backend)
    env.pop('GAP_ENV_PAD', None)
    if pad is not None:
        env['GAP_ENV_PAD'] = str(pad)
    if os.path.exists(out):
        os.unlink(out)
    t = time.time()
    p = subprocess.run([os.path.join(R, 'scripts/gap.sh'), build_id, src, out, '-O4,p', '-i', os.path.join(R, 'src'),
                        '-i', os.path.join(R, 'include')], env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       stdin=subprocess.DEVNULL)
    dt = time.time() - t
    if p.returncode or not os.path.exists(out):
        return None, dt, p.stdout.decode(errors='replace')[-400:]
    return hashlib.sha256(open(out, 'rb').read()).hexdigest()[:16], dt, ''


def one(job):
    src, pad, outdir, build_id = job
    rel = os.path.relpath(src, R)
    base = os.path.join(outdir, 'obj', rel.replace('/', '__') + (f'.pad{pad}' if pad is not None else ''))
    os.makedirs(os.path.dirname(base), exist_ok=True)
    he, te, ee = build('exe', src, base + '.exe.o', build_id, pad)
    hn, tn, en = build('native', src, base + '.native.o', build_id, pad)
    if he is None and hn is None: v = 'BOTH_FAIL'
    elif he is None: v = 'EXE_FAIL'
    elif hn is None: v = 'NATIVE_FAIL'
    else: v = 'SAME' if he == hn else 'DIFF'
    if v == 'SAME':   # keep objects only for differences
        for s in ('.exe.o', '.native.o'):
            os.unlink(base + s)
    return rel, pad, v, he or '-', hn or '-', te, tn, (ee or en).replace('\n', ' | ')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('-j', type=int, default=max(1, (os.cpu_count() or 2) - 2))
    ap.add_argument('--only', default=None, help='glob relative to the repo, e.g. "src/fun_0015*.c"')
    ap.add_argument('--set', default='all', choices=['src', 'nonmatching', 'all'])
    ap.add_argument('--pad', default=None, help='comma list of GAP_ENV_PAD values (default: gap.sh default only)')
    ap.add_argument('--build', default='mwcps2-3.0.1b198-051011')
    ap.add_argument('--out', default=os.path.join(R, 'build/nativecheck'))
    a = ap.parse_args()
    if a.only:
        files = sorted(glob.glob(os.path.join(R, a.only)))
    else:
        files = []
        if a.set in ('src', 'all'): files += sorted(glob.glob(os.path.join(R, 'src/*.c')))
        if a.set in ('nonmatching', 'all'): files += sorted(glob.glob(os.path.join(R, 'nonmatching/*.c')))
    pads = [int(x) for x in a.pad.split(',')] if a.pad else [None]
    jobs = [(f, p, a.out, a.build) for f in files for p in pads]
    os.makedirs(a.out, exist_ok=True)
    rows, counts, t0 = [], {}, time.time()
    with cf.ThreadPoolExecutor(a.j) as ex:
        for i, r in enumerate(ex.map(one, jobs), 1):
            rows.append(r); counts[r[2]] = counts.get(r[2], 0) + 1
            if r[2] != 'SAME':
                print(f'{r[2]:11} {r[0]} pad={r[1]} {r[7][:200]}', flush=True)
            if i % 200 == 0:
                print(f'.. {i}/{len(jobs)} {counts} {time.time() - t0:.0f}s', file=sys.stderr, flush=True)
    with open(os.path.join(a.out, 'report.tsv'), 'w') as f:
        f.write('file\tpad\tverdict\texe\tnative\tsec_exe\tsec_native\tnote\n')
        for r in rows:
            f.write('\t'.join([r[0], str(r[1] if r[1] is not None else 'default'), r[2], r[3], r[4], f'{r[5]:.2f}', f'{r[6]:.2f}', r[7]]) + '\n')
    te = sum(r[5] for r in rows); tn = sum(r[6] for r in rows)
    print(f'{len(rows)} builds: ' + ', '.join(f'{k} {v}' for k, v in sorted(counts.items())))
    print(f'gap.sh time: exe {te:.0f}s, native {tn:.0f}s (x{te / tn if tn else 0:.2f}); wall {time.time() - t0:.0f}s')
    if len(pads) > 1:   # does each backend's object depend on the pad?
        by = {}
        for r in rows:
            by.setdefault(r[0], []).append(r)
        for be, k in (('exe', 3), ('native', 4)):
            n = sum(1 for v in by.values() if len({x[k] for x in v}) > 1)
            print(f'{be}: {n} files change with the pad')
    sys.exit(0 if set(counts) <= {'SAME'} else 1)


if __name__ == '__main__':
    main()
