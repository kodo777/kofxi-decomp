/* ps2rt: the "same-address" runtime of the native port (docs/PORT-DESIGN.md section 4, docs/PORT.md).
 *  - maps the EE RAM the game uses (0x00100000-0x01FFFFFF) and the scratchpad (0x70000000, 16 KB) at their PS2 addresses,
 *    readable and writable, never executable: a jump into MIPS code faults and is reported as a trap with the MIPS name
 *  - loads the ELF's one segment unchanged and clears its BSS, so data and tables are at their original addresses
 *    (globals are bound there at link time: build/port/gen/defsym.ld)
 *  - rewrites the code-pointer words of build/port/gen/relocs.c to host functions
 *  - reads port/local.cfg (iso = PATH, elf = PATH), checks the sha1 of both, then calls sys_main with the EE's rounding rule
 *    (docs/FLOAT-AUDIT.md: toward zero, FTZ/DAZ)
 * Options: --attempts  let nonmatching/ attempts that config/port_verified.tsv lists (an fnstat MATCH) run; others trap
 *          --frames N  stop cleanly after N frames (sceGsSyncV calls; M0's done condition), default: run until a trap
 *          --pad FRAME[+N]:BUTTON[,BUTTON...]  hold buttons on port 0 from sceGsSyncV call FRAME for N frames (repeatable)
 *          --png N OUT.png  write the display output at sceGsSyncV call N (repeatable)
 *          --window [SCALE]  show the display in an SDL3 window (640x480 x SCALE, default 2), paced to 59.94 Hz, with keyboard
 *                    and gamepad input on port 0 (port/platform/window.c); --no-pace: unpaced; closing the window ends the run
 *          --key FRAME[+N]:KEY[,KEY...]  push SDL key events (scancode names) at FRAME, released after N frames (window tests)
 *          --window-shot N OUT.png  read back what the window shows at sceGsSyncV call N
 *          --dump-at N OUT  write the arena at the N-th sceGsSyncV call to OUT (snapshot layout) and stop
 *          --no-sha1   skip the image checks (tests only) */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <execinfo.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>
#include "ps2rt.h"
#include "../gs/gs.h"

#define RAM_LO 0x00100000u
#define RAM_HI 0x02000000u
#define SPR_LO 0x70000000u
#define SPR_SZ 0x4000u

extern const struct { unsigned int at, mips; void (*fn)(void); } port_relocs[];
extern const unsigned int port_nrelocs;
extern const struct { unsigned int addr; const char *name; char game; } port_mips_names[];
extern const unsigned int port_nmips_names;
extern const struct { const char *name, *unit; char verified, standin; } port_attempts[];
extern const unsigned int port_nattempts;
extern const unsigned int port_nrecomp_stopgaps;   /* scripts/recomp.py */
extern unsigned char port_attempt_ok[];
static const char *attempt_where(unsigned int idx);
extern void sys_main(int argc, char **argv);
#define GAME_STACK_AT 0x6F000000u   /* the game's stack (8 MB, below the scratchpad mapping): fixed, for deterministic runs */
#define GAME_STACK_SZ 0x00800000u
/* PORT_STACK_AT=ADDR moves it (scripts/portsnap.py --stack2: a second dump from a run with the stack at 0x5F000000 shows which
   words are stack addresses: exactly those differ, by the shift; docs/PORT.md 'Determinism') */
static unsigned int GAME_STACK_LO = GAME_STACK_AT;
static ucontext_t main_uc, game_uc;
static void game_entry(void)
{
    static char a0[] = "cdrom0:\\SLPS_256.60;1";
    static char *ps2argv[] = {a0, 0};
    sys_main(1, ps2argv);
}

static char cfg_iso[4096], cfg_elf[4096];
unsigned int port_frames, port_max_frames;
int port_log_traps;

/* ---------------------------------------------------------------- messages */
void port_log(const char *fmt, ...)
{
    va_list v; va_start(v, fmt);
    fprintf(stderr, "[port %5u] ", port_frames); vfprintf(stderr, fmt, v); fputc('\n', stderr);
    va_end(v);
}

const char *port_mips_name(unsigned int a, unsigned int *start)
{
    int lo = 0, hi = (int)port_nmips_names - 1, best = -1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (port_mips_names[m].addr <= a) { best = m; lo = m + 1; } else hi = m - 1; }
    if (best < 0) return "?";
    if (start) *start = port_mips_names[best].addr;
    return port_mips_names[best].name;
}

static void host_name(void *p, char *buf, size_t n)
{
    Dl_info d;
    if (dladdr(p, &d) && d.dli_sname) snprintf(buf, n, "%s+0x%x", d.dli_sname, (unsigned)((char *)p - (char *)d.dli_saddr));
    else snprintf(buf, n, "%p", p);
}

static void backtrace_frames(void)
{
    void *f[16]; int n = backtrace(f, 16);
    for (int i = 2; i < n; i++) { char b[160]; host_name(f[i], b, sizeof b); fprintf(stderr, "      from %s\n", b); }
}

void port_gs_backtrace(void) { backtrace_frames(); }   /* port/gs: who started an unsupported transfer */

int port_stub_log = -1;   /* PORT_STUBS=log: exploration only (each stub logs once and returns 0; nothing after it counts) */
static struct { unsigned int idx, frame; char caller[96]; } attempts_run[256];
static unsigned int nattempts_run;
/* stand-ins (config/port_standins.tsv): an unverified attempt whose function is skipped instead of trapping */
static struct { unsigned int idx, frame, calls; char caller[96]; } standins_hit[64];
static unsigned int nstandins_hit;
/* the stubs reached (PORT_STUBS=log): the trap report lists them with their call counts and first caller */
static struct { unsigned int mips, calls, frame; const char *name; char caller[96]; } stubs_hit[1024];
static unsigned int nstubs_hit;

unsigned int port_stub_soft(unsigned int mips, const char *name, void *caller)
{
    unsigned int i;
    if (port_stub_log < 0) { const char *e = getenv("PORT_STUBS"); port_stub_log = e && !strcmp(e, "log"); }
    if (!port_stub_log) port_stub(mips, name, caller);
    for (i = 0; i < nstubs_hit && stubs_hit[i].mips != mips; i++) {}
    if (i == nstubs_hit) {
        if (i == sizeof stubs_hit / sizeof *stubs_hit) { port_log("more than %u distinct stubs reached", i); exit(3); }
        stubs_hit[i].mips = mips; stubs_hit[i].name = name; stubs_hit[i].frame = port_frames;
        host_name(caller, stubs_hit[i].caller, sizeof stubs_hit[i].caller); nstubs_hit++;
        port_log("stub: %s (0x%X) from %s, returning 0", name, mips, stubs_hit[i].caller);
    }
    stubs_hit[i].calls++;
    return 0;
}

/* the end-of-run report (--frames reached): frames, GIF traffic, and every stub reached, the library functions to implement next */
void port_report(void)
{
    extern unsigned int port_gif_transfers, port_gif_qwords;
    unsigned int i;
    gs_report();
    port_log("report: %u frames, %u GIF transfers (%u qwords), %u stubs reached%s", port_frames, port_gif_transfers, port_gif_qwords,
             nstubs_hit, nstubs_hit ? " (first frame, calls, name, first caller):" : "");
    for (i = 0; i < nstubs_hit; i++)
        fprintf(stderr, "    %5u %8u  %-14s 0x%06X  %s\n", stubs_hit[i].frame, stubs_hit[i].calls, stubs_hit[i].name, stubs_hit[i].mips, stubs_hit[i].caller);
    if (nattempts_run) port_log("report: %u unverified attempts run (PORT_ATTEMPTS=explore; first frame, unit, first caller):", nattempts_run);
    for (i = 0; i < nattempts_run; i++)
        fprintf(stderr, "    %5u  %s  %s\n", attempts_run[i].frame, attempt_where(attempts_run[i].idx), attempts_run[i].caller);
    if (nstandins_hit) port_log("report: %u stand-ins used (config/port_standins.tsv: skipped, nothing drawn or written; first frame, calls, name, first caller):", nstandins_hit);
    for (i = 0; i < nstandins_hit; i++)
        fprintf(stderr, "    %5u %8u  %-14s %s\n", standins_hit[i].frame, standins_hit[i].calls, port_attempts[standins_hit[i].idx].name, standins_hit[i].caller);
}

void port_stub(unsigned int mips, const char *name, void *caller)
{
    char b[160]; host_name(caller, b, sizeof b);
    port_log("TRAP: %s (0x%X) has no host version yet; called from %s", name, mips, b);
    backtrace_frames();
    exit(3);
}

/* an attempt reached without permission. PORT_ATTEMPTS=explore (exploration only, like PORT_STUBS=log: nothing after it counts)
   lets it run once logged; the report lists it. */
/* where a gated function lives: nonmatching/UNIT.c, or the host-C file of an unverified port/sdk/pure/ function (unit host:FILE) */
static const char *attempt_where(unsigned int idx)
{
    static char b[192]; const char *u = port_attempts[idx].unit;
    if (!strncmp(u, "host:", 5)) snprintf(b, sizeof b, "unverified host C %s, %s", port_attempts[idx].name, u + 5);
    else snprintf(b, sizeof b, "nonmatching/%s.c", u);
    return b;
}
static int attempt_explore = -1;
/* PORT_ARGLOG=NAME[,NAME...] (with PORT_ATTEMPTS=explore): every distinct argument tuple NAME is called with is logged as
   `arglog: NAME a0 a1 a2 a3` (the first four stack words; seeds for mipsdiff --argseed, scripts/mipsdiff/argseed.py). The
   gate stays closed for NAME so each call comes through here.
   PORT_ARGDUMP=DIR in addition: the arena at the call (before NAME runs) for each of the first PORT_ARGDUMP_N (default 4)
   distinct tuples, as DIR/NAME-K.raw (snapshot layout; scripts/portsnap.py makes the mipsdiff base): the tuple's own state,
   where arguments logged at one frame and a --dump-at image of another may not belong together (heap memory is reused). */
static const char *arglog_name; static int arglog_init;
static unsigned int arglog_seen[8192][5]; static unsigned int arglog_n;   /* (attempt index, a0..a3): tuples are per function */
static int arglog_wanted(unsigned int idx)   /* NAME in the comma-separated PORT_ARGLOG list */
{
    const char *n = port_attempts[idx].name, *p = arglog_name; size_t l = strlen(n);
    if (!p) return 0;
    while ((p = strstr(p, n)) != NULL) {
        if ((p == arglog_name || p[-1] == ',') && (p[l] == ',' || p[l] == 0)) return 1;
        p += l;
    }
    return 0;
}
/* PORT_ARGDUMP_FRAMES=F[,F...] (with PORT_ARGDUMP): also the arena at the first call of NAME at or after each frame F, as
   DIR/NAME-fFRAME.raw, whatever the arguments: a function called with one tuple (a void(void) one) gets bases from later
   game states too (frames already passed by then share that dump). */
static void arglog_frames(unsigned int idx, const char *dir)
{
    static int init, nfr, nf; static unsigned int fr[32], fidx[64], fmask[64];
    int i, j, s;
    if (!init) {
        const char *p = getenv("PORT_ARGDUMP_FRAMES"); char *q;
        init = 1;
        while (p && *p && nfr < 32) { fr[nfr++] = (unsigned int)strtoul(p, &q, 0); if (*q != ',') break; p = q + 1; }
    }
    if (!nfr || !dir) return;
    for (s = 0; s < nf && fidx[s] != idx; s++) {}
    if (s == nf) { if (nf == 64) return; fidx[nf] = idx; fmask[nf++] = 0; }
    for (i = 0; i < nfr; i++) {
        char path[512];
        if ((fmask[s] & 1u << i) || port_frames < fr[i]) continue;
        for (j = 0; j < nfr; j++) if (port_frames >= fr[j]) fmask[s] |= 1u << j;
        snprintf(path, sizeof path, "%s/%s-f%u.raw", dir, port_attempts[idx].name, port_frames);
        port_dump_arena(path);
        port_log("arglog: %s frame dump (PORT_ARGDUMP_FRAMES): %s", port_attempts[idx].name, path);
        return;
    }
}
static void arglog(unsigned int idx, const unsigned int *args)
{
    arglog_frames(idx, getenv("PORT_ARGDUMP"));
    unsigned int i, k = 0, t[5];
    static const char *dir; static int ndump = -1;
    t[0] = idx; memcpy(t + 1, args, 16);
    for (i = 0; i < arglog_n; i++) { if (!memcmp(arglog_seen[i], t, 20)) return; if (arglog_seen[i][0] == idx) k++; }
    if (arglog_n < 8192) memcpy(arglog_seen[arglog_n++], t, 20);
    k++;                                      /* this function's tuple number */
    if (ndump < 0) { const char *e = getenv("PORT_ARGDUMP_N"); dir = getenv("PORT_ARGDUMP"); ndump = e ? atoi(e) : 4; }
    if (dir && k <= (unsigned)ndump) {
        char path[512];
        snprintf(path, sizeof path, "%s/%s-%u.raw", dir, port_attempts[idx].name, k);
        port_dump_arena(path);
        port_log("arglog: %s 0x%X 0x%X 0x%X 0x%X (arena at the call: %s)", port_attempts[idx].name, args[0], args[1], args[2], args[3], path);
        return;
    }
    port_log("arglog: %s 0x%X 0x%X 0x%X 0x%X", port_attempts[idx].name, args[0], args[1], args[2], args[3]);
}
int port_attempt_trap(unsigned int idx, void *caller, unsigned int *args)
{
    char b[160];
    if (!arglog_init) { arglog_name = getenv("PORT_ARGLOG"); arglog_init = 1; }
    if (arglog_wanted(idx)) {
        arglog(idx, args);
        if (port_attempt_ok[idx] == 2) return 0;
    }
    host_name(caller, b, sizeof b);
    if (attempt_explore < 0) { const char *e = getenv("PORT_ATTEMPTS"); attempt_explore = e && !strcmp(e, "explore"); }
    if (attempt_explore && nattempts_run < sizeof attempts_run / sizeof *attempts_run) {
        port_log("attempt (unverified, explore): %s (%s) from %s", port_attempts[idx].name, attempt_where(idx), b);
        attempts_run[nattempts_run].idx = idx; attempts_run[nattempts_run].frame = port_frames;
        memcpy(attempts_run[nattempts_run].caller, b, sizeof attempts_run[0].caller - 1); nattempts_run++;
        port_attempt_ok[idx] = arglog_wanted(idx) ? 2 : 1;   /* 2: logged, gate kept */
        return 0;
    }
    if (port_attempts[idx].standin) {          /* skipped: the gate returns 0 without running the attempt */
        unsigned int k;
        for (k = 0; k < nstandins_hit && standins_hit[k].idx != idx; k++) {}
        if (k == nstandins_hit && k < sizeof standins_hit / sizeof *standins_hit) {
            standins_hit[k].idx = idx; standins_hit[k].frame = port_frames; standins_hit[k].calls = 0;
            memcpy(standins_hit[k].caller, b, sizeof standins_hit[0].caller - 1); nstandins_hit++;
            port_log("stand-in: %s (nonmatching/%s.c, not verified) skipped from %s; config/port_standins.tsv", port_attempts[idx].name,
                     port_attempts[idx].unit, b);
        }
        if (k < nstandins_hit) standins_hit[k].calls++;
        return 1;
    }
    if (!strncmp(port_attempts[idx].unit, "host:", 5))
        port_log("TRAP: %s is unverified host C (%s: no host:%s row in config/port_verified.tsv); called from %s", port_attempts[idx].name,
                 port_attempts[idx].unit + 5, port_attempts[idx].name, b);
    else
    port_log("TRAP: %s is a non-matching attempt (nonmatching/%s.c) %s; called from %s", port_attempts[idx].name, port_attempts[idx].unit,
             port_attempts[idx].verified ? "and runs only with --attempts" : "not verified (no row in config/port_verified.tsv)", b);
    backtrace_frames();
    exit(3);
}

static void on_segv(int sig, siginfo_t *si, void *ctx)
{
    ucontext_t *uc = ctx;
    unsigned int eip = uc->uc_mcontext.gregs[REG_EIP], addr = (unsigned int)si->si_addr;
    char b[160];
    if (eip == addr && eip >= RAM_LO && eip < RAM_HI) {   /* a jump into MIPS code */
        unsigned int st = 0; const char *n = port_mips_name(eip, &st);
        unsigned int ret = *(unsigned int *)uc->uc_mcontext.gregs[REG_ESP];
        host_name((void *)ret, b, sizeof b);
        fprintf(stderr, "[port %5u] TRAP: jump into MIPS code at 0x%X (%s%s), from %s: an unrelocated code pointer or a missing "
                "host function\n", port_frames, eip, n, eip == st ? "" : " + offset", b);
    } else {
        host_name((void *)eip, b, sizeof b);
        fprintf(stderr, "[port %5u] TRAP: %s at address 0x%X in %s\n", port_frames, sig == SIGSEGV ? "bad memory access" : "fault", addr, b);
    }
    _exit(4);
}

static void on_term(int sig)   /* `timeout` or ^C: say where the game was (a hang: usually a wait loop on a stub's result) */
{
    fprintf(stderr, "[port %5u] stopped by signal %d in:\n", port_frames, sig);
    void *f[24]; int n = backtrace(f, 24);
    for (int i = 2; i < n; i++) { char b[160]; host_name(f[i], b, sizeof b); fprintf(stderr, "      %s\n", b); }
    _exit(5);
}

/* ---------------------------------------------------------------- startup */
static void read_cfg(const char *root)
{
    char p[4200], line[4200];
    snprintf(p, sizeof p, "%s/port/local.cfg", root);
    snprintf(cfg_elf, sizeof cfg_elf, "%s/orig/SLPS_256.60", root);
    FILE *f = fopen(p, "r");
    if (!f) { fprintf(stderr, "port: %s is missing; copy port/local.cfg.example and set iso = /path/to/kofxi.iso\n", p); exit(2); }
    while (fgets(line, sizeof line, f)) {
        char k[64], v[4096];
        if (line[0] == '#' || sscanf(line, " %63[a-z_] = %4095[^\n]", k, v) != 2) continue;
        if (!strcmp(k, "iso")) snprintf(cfg_iso, sizeof cfg_iso, "%s", v);
        else if (!strcmp(k, "elf")) snprintf(cfg_elf, sizeof cfg_elf, "%s", v);
    }
    fclose(f);
    if (!cfg_iso[0]) { fprintf(stderr, "port: no `iso = ...` line in %s\n", p); exit(2); }
}

/* sha1 of a file, cached by (size, mtime, inode) in build/port/sha1.cache so the 2.5 GB image is hashed once */
static int check_sha1(const char *root, const char *path, const char *want)
{
    struct stat st; char cache[4200], key[4400], line[4400], got[41];
    if (stat(path, &st)) { fprintf(stderr, "port: cannot open %s: %s\n", path, strerror(errno)); return 0; }
    snprintf(cache, sizeof cache, "%s/build/port/sha1.cache", root);
    snprintf(key, sizeof key, "%s %lld %lld %llu", path, (long long)st.st_size, (long long)st.st_mtime, (unsigned long long)st.st_ino);
    FILE *f = fopen(cache, "r");
    if (f) {
        while (fgets(line, sizeof line, f)) {
            size_t n = strlen(key);
            if (!strncmp(line, key, n) && line[n] == ' ') { fclose(f); return !strncmp(line + n + 1, want, 40); }
        }
        fclose(f);
    }
    if (!sha1_file(path, got)) { fprintf(stderr, "port: cannot read %s\n", path); return 0; }
    if ((f = fopen(cache, "a"))) { fprintf(f, "%s %s\n", key, got); fclose(f); }
    if (strcmp(got, want)) { fprintf(stderr, "port: %s has sha1 %s, expected %s\n", path, got, want); return 0; }
    return 1;
}

static void map_fixed(unsigned int at, unsigned int size)
{
    void *p = mmap((void *)at, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p != (void *)at) { fprintf(stderr, "port: cannot map 0x%08X-0x%08X: %s\n", at, at + size, strerror(errno)); exit(2); }
}

static void load_elf(void)
{
    FILE *f = fopen(cfg_elf, "rb");
    unsigned char h[52], ph[32];
    if (!f || fread(h, 1, 52, f) != 52 || memcmp(h, "\177ELF", 4)) { fprintf(stderr, "port: cannot read the ELF %s\n", cfg_elf); exit(2); }
    unsigned int phoff = *(unsigned int *)(h + 28), phnum = *(unsigned short *)(h + 44), loaded = 0;
    for (unsigned int i = 0; i < phnum; i++) {
        fseek(f, phoff + i * 32, SEEK_SET);
        if (fread(ph, 1, 32, f) != 32) break;
        unsigned int type = *(unsigned int *)ph, off = *(unsigned int *)(ph + 4), va = *(unsigned int *)(ph + 8);
        unsigned int filesz = *(unsigned int *)(ph + 16), memsz = *(unsigned int *)(ph + 20);
        if (type != 1 || !memsz) continue;   /* PT_LOAD; the scratchpad has one too (0x70000000, BSS only) */
        if (!((va >= RAM_LO && va + memsz <= RAM_HI) || (va >= SPR_LO && va + memsz <= SPR_LO + SPR_SZ))) { fprintf(stderr, "port: segment 0x%X+0x%X is outside the arena\n", va, memsz); exit(2); }
        fseek(f, off, SEEK_SET);
        if (fread((void *)va, 1, filesz, f) != filesz) { fprintf(stderr, "port: short read of the ELF segment\n"); exit(2); }
        memset((void *)(va + filesz), 0, memsz - filesz);
        port_log("ELF segment 0x%08X-0x%08X loaded, BSS to 0x%08X", va, va + filesz, va + memsz);
        loaded++;
    }
    fclose(f);
    if (!loaded) { fprintf(stderr, "port: no loadable segment in %s\n", cfg_elf); exit(2); }
}

static void apply_relocs(void)
{
    for (unsigned int i = 0; i < port_nrelocs; i++) {
        unsigned int *w = (unsigned int *)port_relocs[i].at;
        if (*w != port_relocs[i].mips) {
            fprintf(stderr, "port: relocation at 0x%X expects 0x%X, finds 0x%X (stale build/port/gen?)\n", port_relocs[i].at,
                    port_relocs[i].mips, *w);
            exit(2);
        }
        *w = (unsigned int)port_relocs[i].fn;
    }
    port_log("%u code-pointer words relocated", port_nrelocs);
}

int main(int argc, char **argv)
{
    int attempts = 0, nosha = 0, window = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--attempts")) attempts = 1;
        else if (!strcmp(argv[i], "--no-sha1")) nosha = 1;
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc) port_max_frames = (unsigned)atoi(argv[++i]);
        else if (!strcmp(argv[i], "--pad") && i + 1 < argc) { if (port_pad_script(argv[++i])) { fprintf(stderr, "bad --pad %s (FRAME[+N]:BUTTON[,BUTTON...])\n", argv[i]); return 2; } }
        else if (!strcmp(argv[i], "--png") && i + 2 < argc) { unsigned n = (unsigned)atoi(argv[++i]); gs_png_at(n, argv[++i]); }
        else if (!strcmp(argv[i], "--dump-at") && i + 2 < argc) { port_dump_at = (unsigned)atoi(argv[++i]); port_dump_out = argv[++i]; }
        else if (!strcmp(argv[i], "--window")) { window = 1; if (i + 1 < argc && argv[i + 1][0] >= '1' && argv[i + 1][0] <= '9') window = atoi(argv[++i]); }
        else if (!strcmp(argv[i], "--no-pace")) port_window_nopace();
        else if (!strcmp(argv[i], "--key") && i + 1 < argc) { if (port_key_script(argv[++i])) { fprintf(stderr, "bad --key %s (FRAME[+N]:KEY[,KEY...], SDL scancode names)\n", argv[i]); return 2; } }
        else if (!strcmp(argv[i], "--window-shot") && i + 2 < argc) { unsigned n = (unsigned)atoi(argv[++i]); port_window_shot_at(n, argv[++i]); }
        else { fprintf(stderr, "usage: %s [--attempts] [--frames N] [--dump-at N OUT] [--png N OUT.png]... [--pad FRAME[+N]:BUTTONS]... [--window [SCALE]] [--no-pace] [--key FRAME[+N]:KEYS]... [--window-shot N OUT.png]... [--no-sha1]\n", argv[0]); return 2; }
    }
    read_cfg(PORT_ROOT);
    if (!nosha) {
        if (!check_sha1(PORT_ROOT, cfg_elf, PORT_ELF_SHA1) || !check_sha1(PORT_ROOT, cfg_iso, PORT_ISO_SHA1)) return 2;
        port_log("ELF and disc image sha1 checked");
    }
    struct sigaction sa; memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = on_segv; sa.sa_flags = SA_SIGINFO;
    signal(SIGTERM, on_term); signal(SIGINT, on_term);
    sigaction(SIGSEGV, &sa, 0); sigaction(SIGBUS, &sa, 0); sigaction(SIGILL, &sa, 0); sigaction(SIGFPE, &sa, 0);
    map_fixed(RAM_LO, RAM_HI - RAM_LO);
    map_fixed(SPR_LO, SPR_SZ);
    load_elf();
    apply_relocs();
    unsigned int ok = 0;
    arglog_name = getenv("PORT_ARGLOG"); arglog_init = 1;
    /* a function in PORT_ARGLOG stays gated even when verified, so each of its calls comes through the trap and is logged
       (a verified attempt was called directly and never logged: 0x139D50 and others, 2026-12-26) */
    for (unsigned int i = 0; i < port_nattempts; i++) if ((port_attempt_ok[i] = attempts && port_attempts[i].verified && !arglog_wanted(i))) ok++;
    port_log("%u attempt functions gated, %u allowed%s", port_nattempts, ok, attempts ? "" : " (no --attempts)");
    port_log("%u recompiled stopgap functions linked (build/port/gen/recomp.c; docs/PORT.md 'Recompiled stopgaps')", port_nrecomp_stopgaps);
    port_platform_init(cfg_iso);
    if (window) port_window_open(window);
    /* the EE FPU's rule (docs/FLOAT-AUDIT.md): round toward zero, flush denormals (FTZ) and treat them as zero (DAZ) */
    unsigned int mx = (0x1F80 & ~0x6000) | 0x6000 | 0x8000 | 0x0040;
    __asm__ volatile("ldmxcsr %0" : : "m"(mx));
    /* the game runs on its own stack at a fixed address: game code stores addresses of its locals in game memory (e.g. the
       0x118-byte entries of g_1da4df0 from frame ~3727), and the host stack moves with ASLR, the environment and argv, so
       identical inputs gave different arena contents (docs/PORT.md 'Determinism') */
    { const char *e = getenv("PORT_STACK_AT"); if (e) GAME_STACK_LO = (unsigned int)strtoul(e, 0, 0) & ~0xFFFu; }
    map_fixed(GAME_STACK_LO, GAME_STACK_SZ);
    getcontext(&game_uc);
    game_uc.uc_stack.ss_sp = (void *)GAME_STACK_LO; game_uc.uc_stack.ss_size = GAME_STACK_SZ; game_uc.uc_link = &main_uc;
    makecontext(&game_uc, game_entry, 0);
    port_log("calling sys_main (stack 0x%08X-0x%08X)", GAME_STACK_LO, GAME_STACK_LO + GAME_STACK_SZ);
    swapcontext(&main_uc, &game_uc);
    port_log("sys_main returned");
    return 0;
}

/* ---------------------------------------------------------------- PORT_VA_PTR (include/port.h) */
char *port_va_slots(va_list v)
{
    static long long ring[16][16];
    static unsigned int next;
    long long *s = ring[next++ & 15];
    for (int i = 0; i < 16; i++) s[i] = va_arg(v, int);
    return (char *)s;
}

/* recompiled library code (scripts/recomp.py, recomp_rt.h) */
unsigned int port_ee_sp = 0x02000000u;
void port_recomp_break(unsigned int pc) { port_log("TRAP: MIPS break in recompiled code at 0x%X", pc); port_report(); exit(3); }
void port_recomp_overflow(void) { port_log("TRAP: recompiled code's EE stack (64 KB) overflowed"); port_report(); exit(3); }
