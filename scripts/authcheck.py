"""Claude sign-in checks for the unattended run (batch.sh pre-flight, batch.sh after a failed item, nightly.sh start).
usage:
  authcheck.py status      exit 0 if `claude` is signed in: prints 'signed in (...)', or 'WARNING: ...' when the sign-in ends within
                           WARN_DAYS (default 3) days; exit 1 (message on stdout) if it is not signed in or `claude auth status` fails
  authcheck.py log FILE    exit 0 if FILE (the item log of a `claude -p` that exited non-zero) shows a sign-in/auth failure, else 1.
                           A usage-limit log ('resets ...') is never an auth failure, and the routine 'this sign-in ends between ...'
                           warning that heads every log is ignored.
Expiry: the earliest date of `claude auth status --text` ("Sign-in ends: between A and B"), else loginExpiresAt of --json; a long-lived token
(CLAUDE_CODE_OAUTH_TOKEN from `claude setup-token`) may report no expiry, which is fine.
"""
import datetime as dt, json, os, re, subprocess, sys

WARN_DAYS = float(os.environ.get('WARN_DAYS', '3'))
AUTH_FAIL = re.compile(r'please run /login|invalid api key|authentication_error|oauth token (?:has )?(?:expired|revoked)|invalid bearer token'
                       r'|not logged in|not signed in|api error:?\s*401|failed to authenticate|(?:sign-in|login|session|token) (?:has )?expired', re.I)
ROUTINE = re.compile(r'sign-in ends between|run claude auth login before then', re.I)


def run(*args):
    try:
        return subprocess.run(['claude', 'auth', 'status'] + list(args), capture_output=True, text=True, timeout=60)
    except (OSError, subprocess.TimeoutExpired) as e:
        return subprocess.CompletedProcess([], 127, '', str(e))


def status():
    r = run('--json')
    try:
        j = json.loads(r.stdout)
    except ValueError:
        print('`claude auth status` failed (exit %d): %s' % (r.returncode, (r.stdout + r.stderr).strip()[:300])); return 1
    if not j.get('loggedIn'):
        print('claude is NOT signed in (`claude auth status`: loggedIn false)'); return 1
    how = j.get('authMethod') or 'signed in'
    t = run('--text').stdout
    m = re.search(r'Sign-in ends:[^\n]*?(\d{4}-\d{2}-\d{2}(?:T[\d:.]+Z)?)', t)
    raw = m.group(1) if m else j.get('loginExpiresAt')
    if not raw:
        print('signed in (%s), no expiry reported' % how); return 0
    end = dt.datetime.fromisoformat(raw.replace('Z', '+00:00'))
    if end.tzinfo is None: end = end.astimezone()   # a bare date: local midnight
    days = (end - dt.datetime.now(dt.timezone.utc)).total_seconds() / 86400
    line = (re.search(r'Sign-in ends:[^\n]*', t) or [raw])[0]
    if days < WARN_DAYS:
        print('WARNING: the claude sign-in ends in %.1f days at the earliest (%s); an unattended run will fail after that. '
              'Run `claude auth login`, or set up a long-lived token (docs/TOOLS.md "Sign-in for the nightly unit")' % (days, line)); return 0
    print('signed in (%s), %s (%.1f days)' % (how, line, days)); return 0


def log(path):
    try:
        txt = open(path, errors='replace').read()
    except OSError:
        return 1
    if re.search(r'resets\s+\S', txt, re.I): return 1   # usage limit
    return 0 if any(AUTH_FAIL.search(l) for l in txt.splitlines() if not ROUTINE.search(l)) else 1


if __name__ == '__main__':
    if len(sys.argv) == 2 and sys.argv[1] == 'status': sys.exit(status())
    if len(sys.argv) == 3 and sys.argv[1] == 'log': sys.exit(log(sys.argv[2]))
    print(__doc__); sys.exit(2)
