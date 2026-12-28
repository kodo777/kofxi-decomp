#!/usr/bin/env python3
"""Real-hardware float harness: the PCSX2 run (docs/PORT.md 'Real-hardware float test harness').

    python3 -I scripts/hwfloat/pcsx2run.py [--timeout S] [--close] [--console[=A|B]] [--suite table|roll]
    (--suite table|roll: the float-table suite of build/hwfloat/table/ or the roll check of build/hwfloat/roll/, result
    build/hwfloat/results/pcsx2-<suite>-<stamp>.bin)
    (--console: run a console build instead, A = hwfloat.elf (default) or B = hwfloat-B.elf, through its USB step, and print its screen log)

Starts PCSX2 (flatpak net.pcsx2.PCSX2) on build/hwfloat/hwfloat-pcsx2.elf (the emulator build: no file output compiled in, so
nothing can reach the emulator's memory card), then, inside the flatpak sandbox (where the PINE socket is; `flatpak enter`),
waits for the harness's mailbox, waits until the cases are done and reads the result from EE RAM to
build/hwfloat/results/pcsx2-<stamp>.bin. PCSX2 is left running for you to close (or --close).
The run uses PCSX2's current settings (EE interpreter, as for the fnstat validation captures: they are printed, not changed).
Inner mode (run by the outer one inside the sandbox): pcsx2run.py --pine OUT TIMEOUT
"""
import os, struct, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
MAILBOX, RESULT_BASE, LOG_BASE = 0x018FFF00, 0x01900000, 0x01830000
APP = 'net.pcsx2.PCSX2'
INI = os.path.expanduser('~/.var/app/%s/config/PCSX2/inis/PCSX2.ini' % APP)

def die(m): sys.stderr.write('pcsx2run.py: %s\n' % m); sys.exit(2)

def inner(out, timeout, console=False):
    sys.path.insert(0, os.path.join(HERE, '..', 'fnstat')); import pine
    t0 = time.time(); p = None
    while p is None:
        try: p = pine.Pine()
        except OSError:
            if time.time() - t0 > 120: die('no PINE socket after 120 s')
            time.sleep(1)
    def mailbox():
        try: return p.read32(MAILBOX)
        except OSError: return None       # PINE refuses reads until the VM runs (socket up, ELF not booted yet)
    while mailbox() != 0x4D48584B:
        if time.time() - t0 > 180: die('harness mailbox not seen after 180 s (BIOS boot + ELF load)')
        time.sleep(0.5)
    print('harness running (mailbox seen after %.0f s)' % (time.time() - t0), flush=True)
    last = -1
    while True:
        st, done = p.read32(MAILBOX + 4), p.read32(MAILBOX + 16)
        if done != last: print('  cases done: %d' % done, flush=True); last = done
        if st >= (3 if console else 2): break
        if time.time() - t0 > timeout: die('timeout: state %d after %d s' % (st, timeout))
        time.sleep(2)
    if st == 5: die('the harness stopped on a bad case')
    ln = p.read32(MAILBOX + 20)
    if 0 < ln <= 0x10000:
        log = p.read(LOG_BASE, (ln + 7) // 8 * 8)[:ln].decode(errors='replace').replace('\r', '\n')
        open(out + '.screen.txt', 'w').write(log)
        if console: print('--- screen ---\n' + '\n'.join(l for l in log.split('\n') if l.strip() and not l.strip()[0].isdigit()) + '\n--- state %d ---' % st)
    n = p.read32(MAILBOX + 12)
    b = p.read(RESULT_BASE, n)
    if b[:4] != b'KXHR': die('result at 0x%X does not start with KXHR' % RESULT_BASE)
    open(out, 'wb').write(b)
    print('read %d bytes -> %s' % (n, out))

def outer(argv):
    cv = [a for a in argv if a.startswith('--console')]   # a console build (A or B; USB output path, no memory-card code)
    console = bool(cv); v = cv[0].partition('=')[2] or 'A' if cv else ''
    if v not in ('', 'A', 'B'): die(__doc__)
    suite = argv[argv.index('--suite') + 1] if '--suite' in argv and argv.index('--suite') + 1 < len(argv) else 'v2'
    if suite not in ('v2', 'table', 'roll'): die(__doc__)
    table = suite != 'v2'
    d = 'build/hwfloat/%s/' % suite if table else 'build/hwfloat/'
    elf = os.path.abspath(d + (('hwfloat.elf' if v == 'A' else 'hwfloat-B.elf') if console else 'hwfloat-pcsx2.elf'))
    if not os.path.exists(elf): die('%s missing: scripts/hwfloat/build.sh%s' % (elf, ' --suite ' + suite if table else ''))
    timeout = int(argv[argv.index('--timeout') + 1]) if '--timeout' in argv else 1800
    ini = open(INI).read() if os.path.exists(INI) else ''
    sec = ini.split('[EmuCore/CPU/Recompiler]')[1].split('\n[')[0] if '[EmuCore/CPU/Recompiler]' in ini else ''
    print('PCSX2 settings:', ', '.join(l.strip() for l in sec.splitlines() if l.split('=')[0].strip() in ('EnableEE', 'EnableVU0', 'vu0Overflow', 'vu0ExtraOverflow', 'vu0SignOverflow', 'vu0Underflow', 'fpuOverflow', 'fpuExtraOverflow', 'fpuFullMode')))
    if 'EnablePINE = true' not in ini: die('PINE is off in %s (Settings > Advanced > Enable PINE)' % INI)
    if subprocess.run(['flatpak', 'ps', '--columns=application'], capture_output=True, text=True).stdout.count(APP): die('PCSX2 is already running: close it first')
    os.makedirs('build/hwfloat/results', exist_ok=True)
    out = os.path.abspath('build/hwfloat/results/pcsx2-%s%s.bin' % (suite + '-' if table else '', time.strftime('%Y%m%d-%H%M%S')))
    log = open('build/hwfloat/results/pcsx2-run.log', 'w')
    emu = subprocess.Popen(['flatpak', 'run', APP, '-elf', elf], stdout=log, stderr=subprocess.STDOUT)
    inst = None
    for _ in range(60):
        time.sleep(1)
        for l in subprocess.run(['flatpak', 'ps', '--columns=instance,application'], capture_output=True, text=True).stdout.splitlines():
            if APP in l: inst = l.split()[0]
        if inst: break
    if not inst: die('PCSX2 did not start (build/hwfloat/results/pcsx2-run.log)')
    r = subprocess.run(['flatpak', 'enter', inst, 'python3', '-I', os.path.abspath(__file__), '--pine', out, str(timeout)] + (['--console'] if console else []))
    if '--close' in argv: subprocess.run(['flatpak', 'kill', APP]); emu.wait(timeout=30)   # the launcher alone is not the emulator
    if r.returncode or not os.path.exists(out): die('inner run failed (exit %d; flatpak enter may not pass the exit code on)' % r.returncode)
    print(('next: python3 -I scripts/hwfloat/rollcheck.py %s' if suite == 'roll' else 'next: python3 -I scripts/hwfloat/table.py make %s --out build/scratch/eefloat_table-pcsx2.txt (an emulator table: tests only)' if table else 'next: python3 -I scripts/hwfloat/compare.py %s build/hwfloat/results/eepy.bin') % os.path.relpath(out))

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['--pine']: inner(a[1], int(a[2]), '--console' in a)
    elif a and a[0] not in ('--timeout', '--close', '--suite') and not a[0].startswith('--console'): die(__doc__)
    else: outer(a)
