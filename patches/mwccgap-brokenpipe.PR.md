# Upstream PR description (mkst/mwccgap) - to be opened by the maintainer of this repo

**Title:** Don't crash when stderr is closed while reporting a compile failure

When compilation fails, `main()` reports the failure with three `sys.stderr.write` calls inside `except Exception`.
If the reader has already gone away (the usual case is `make ... 2>&1 | head -N` or `| grep -m1 ...`), the first
write raises `BrokenPipeError` *inside the handler*. Nothing catches it, so the process dies with an unhandled
exception before the `args.o_file.unlink(missing_ok=True)` cleanup runs, and crash reporters (abrt, apport) log a crash
for what is an ordinary compile error.

The fix wraps the report in `try/except BrokenPipeError: pass`; the cleanup and `sys.exit(1)` still happen.

Repro: `python3 mwccgap.py bad.c out.o <flags> 2>&1 | head -1` with a C file that has a syntax error.
Before: unhandled `BrokenPipeError` traceback / crash report. After: exit status 1, no crash report, `out.o` removed.

Patch: `patches/mwccgap-brokenpipe.patch` (against mkst/mwccgap 147598b).
