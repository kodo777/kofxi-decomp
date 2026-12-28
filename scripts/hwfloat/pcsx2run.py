#!/usr/bin/env python3
"""Real-hardware float harness: the PCSX2 run (docs/PORT.md 'Real-hardware float test harness').

    python3 -I scripts/hwfloat/pcsx2run.py [--timeout S]

Starts PCSX2 (flatpak net.pcsx2.PCSX2) on build/hwfloat/hwfloat-pcsx2.elf (the emulator build: no file output compiled in, so
nothing can reach the emulator's memory card), then, inside the flatpak sandbox (where the PINE socket is; `flatpak enter`),
waits for the harness's mailbox, waits until the cases are done and reads the result from EE RAM to
build/hwfloat/results/pcsx2-<stamp>.bin. PCSX2 is left running for you to close (or --close).
The run uses PCSX2's current settings (EE interpreter, as for the fnstat validation captures: they are printed, not changed).
Inner mode (run by the outer one inside the sandbox): pcsx2run.py --pine OUT TIMEOUT
"""
import os, struct, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
MAILBOX, RESULT_BASE = 0x018FFF00, 0x01900000
APP = 'net.pcsx2.PCSX2'
INI = os.path.expanduser('~/.var/app/%s/config/PCSX2/inis/PCSX2.ini' % APP)

def die(m): sys.stderr.write('pcsx2run.py: %s\n' % m); sys.exit(2)

def inner(out, timeout):
    sys.path.insert(0, os.path.join(HERE, '..', 'fnstat')); import pine
    t0 = time.time(); p = None
    while p is None:
        try: p = pine.Pine()
        except OSError:
            if time.time() - t0 > 120: die('no PINE socket after 120 s')
            time.sleep(1)
    while p.read32(MAILBOX) != 0x4D48584B:
        if time.time() - t0 > 180: die('harness mailbox not seen after 180 s (BIOS boot + ELF load)')
        time.sleep(0.5)
    print('harness running (mailbox seen after %.0f s)' % (time.time() - t0), flush=True)
    last = -1
    while True:
        st, done = p.read32(MAILBOX + 4), p.read32(MAILBOX + 16)
        if done != last: print('  cases done: %d' % done, flush=True); last = done
        if st >= 2: break
        if time.time() - t0 > timeout: die('timeout: state %d after %d s' % (st, timeout))
        time.sleep(2)
    if st == 5: die('the harness stopped on a bad case')
    n = p.read32(MAILBOX + 12)
    b = p.read(RESULT_BASE, n)
    if b[:4] != b'KXHR': die('result at 0x%X does not start with KXHR' % RESULT_BASE)
    open(out, 'wb').write(b)
    print('read %d bytes -> %s' % (n, out))

def outer(argv):
    elf = os.path.abspath('build/hwfloat/hwfloat-pcsx2.elf')
    if not os.path.exists(elf): die('%s missing: scripts/hwfloat/build.sh' % elf)
    timeout = int(argv[argv.index('--timeout') + 1]) if '--timeout' in argv else 1800
    ini = open(INI).read() if os.path.exists(INI) else ''
    sec = ini.split('[EmuCore/CPU/Recompiler]')[1].split('\n[')[0] if '[EmuCore/CPU/Recompiler]' in ini else ''
    print('PCSX2 settings:', ', '.join(l.strip() for l in sec.splitlines() if l.split('=')[0].strip() in ('EnableEE', 'EnableVU0', 'vu0Overflow', 'vu0ExtraOverflow', 'vu0SignOverflow', 'vu0Underflow', 'fpuOverflow', 'fpuExtraOverflow', 'fpuFullMode')))
    if 'EnablePINE = true' not in ini: die('PINE is off in %s (Settings > Advanced > Enable PINE)' % INI)
    if subprocess.run(['flatpak', 'ps', '--columns=application'], capture_output=True, text=True).stdout.count(APP): die('PCSX2 is already running: close it first')
    os.makedirs('build/hwfloat/results', exist_ok=True)
    out = os.path.abspath('build/hwfloat/results/pcsx2-%s.bin' % time.strftime('%Y%m%d-%H%M%S'))
    log = open('build/hwfloat/results/pcsx2-run.log', 'w')
    emu = subprocess.Popen(['flatpak', 'run', APP, '-elf', elf], stdout=log, stderr=subprocess.STDOUT)
    inst = None
    for _ in range(60):
        time.sleep(1)
        for l in subprocess.run(['flatpak', 'ps', '--columns=instance,application'], capture_output=True, text=True).stdout.splitlines():
            if APP in l: inst = l.split()[0]
        if inst: break
    if not inst: die('PCSX2 did not start (build/hwfloat/results/pcsx2-run.log)')
    r = subprocess.run(['flatpak', 'enter', inst, 'python3', '-I', os.path.abspath(__file__), '--pine', out, str(timeout)])
    if '--close' in argv: subprocess.run(['flatpak', 'kill', APP]); emu.wait(timeout=30)   # the launcher alone is not the emulator
    if r.returncode: die('inner run failed (exit %d)' % r.returncode)
    print('next: python3 -I scripts/hwfloat/compare.py %s build/hwfloat/results/eepy.bin' % os.path.relpath(out))

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['--pine']: inner(a[1], int(a[2]))
    elif a and a[0] not in ('--timeout', '--close'): die(__doc__)
    else: outer(a)
