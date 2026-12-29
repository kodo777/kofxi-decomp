/* Native-vs-original probes (docs/PORT.md 'Native checks'; scripts/nativediff.py). A probe build (`make -C port probe
   PROBE=NAME,...`, output build/port-probe/kofxi) renames each listed function's definition to __real_NAME in its
   preprocessed unit and puts a trampoline named NAME in front of it (build/port-probe/gen/probe_gen.c, scripts/probegen.py),
   so every call reaches it: from the same unit, from other units and through relocated code pointers. The trampoline calls
   port_probe_enter with the caller's stack arguments, then the real function with 32 copied stack words, then port_probe_exit
   with eax, edx and the x87 result of a float/double function.

   PORT_PROBE_DIR=DIR captures, for calls at frames PORT_PROBE_FROM..PORT_PROBE_TO (default 0..any), the first PORT_PROBE_N
   (default 3) calls of each function with a distinct (argument tuple (first 8 words), frame), at most PORT_PROBE_MAX (default 64) in
   all and at most 4 at once (nested probes):
     DIR/NAME-K.before.raw  the arena at the call (snapshot layout, as PORT_ARGDUMP's dumps)
     DIR/NAME-K.after       the bytes the native call changed: records of (u32 address, u32 length, bytes)
     DIR/NAME-K.txt         name, frame, 32 stack words, eax, edx, the float result's double bits, nesting
   and DIR/calls.log lists every probed call in the window in order (frame, depth, name, first 4 words, eax), captured or not.
   nativediff.py runs the original MIPS function in ee.py from the translated before image with the same arguments and
   compares its writes and result with the native ones. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ps2rt.h"

#define ARENA_LO 0x100000u
#define ARENA_SZ (0x2000000u - 0x100000u)
#define SPR_AT 0x70000000u
#define SPR_SZ 0x4000u

extern const char *const port_probe_names[];
extern const unsigned int port_probe_count;

static int pinit, nper = 3, nmax = 64, ntotal;
static unsigned int from_f, to_f = 0xFFFFFFFFu;
static const char *dir;
static FILE *calls;
static unsigned int depth;
struct cap { int used, idx, k; unsigned char *copy; unsigned int frame, depth, args[32]; char nested[512]; };
static struct cap caps[4];
static unsigned int seen[4096][10]; static unsigned int nseen;
static unsigned int stackd[64];

static void init(void)
{
    const char *e;
    pinit = 1;
    dir = getenv("PORT_PROBE_DIR");
    if ((e = getenv("PORT_PROBE_FROM"))) from_f = (unsigned int)strtoul(e, NULL, 0);
    if ((e = getenv("PORT_PROBE_TO"))) to_f = (unsigned int)strtoul(e, NULL, 0);
    if ((e = getenv("PORT_PROBE_N"))) nper = atoi(e);
    if ((e = getenv("PORT_PROBE_MAX"))) nmax = atoi(e);
    if (dir) {
        char p[600]; snprintf(p, sizeof p, "%s/calls.log", dir);
        calls = fopen(p, "w");
        if (!calls) { port_log("probe: cannot write %s", p); exit(2); }
        port_log("probe: %u functions, captures in %s (frames %u..%u, %d per function, %d in all)", port_probe_count, dir, from_f, to_f,
                 nper, nmax);
    }
}

/* PORT_PROBE_TRACE=FILE (scripts/fntrace.py, the naming tier's runtime evidence): every probed call counted per (function,
   caller's return address), with its first and last frame; FILE written at exit: `idx<TAB>name<TAB>ra<TAB>calls<TAB>first<TAB>last`,
   then the per-scene lines `S<TAB>idx<TAB>name<TAB>scene<TAB>calls<TAB>frames<TAB>more<TAB>spans` and `T<TAB>frame<TAB>scene` (every change of g_sceneId, sampled each frame once tracing has started).
   No captures unless PORT_PROBE_DIR is set too. */
#define TR_N (1u << 16)
struct tr { unsigned int idx, ra, n, first, last; };
static struct tr *trt; static const char *trpath; static int trinit; static unsigned int trused;
/* per (function, scene: g_sceneId at the call): calls, distinct frames, and up to TS_SP spans of consecutive frames (`more`: spans
   past those, counted); and the scene timeline (ts_frame: g_sceneId sampled every frame). Lines `S` and `T`. */
extern unsigned short g_sceneId;
#define TS_N (1u << 15)
#define TS_SP 16
struct ts { unsigned int idx, scene, n, frames, lastf, nsp, more, sp[2 * TS_SP]; };
static struct ts *tst; static unsigned int tsused;
#define TT_N 4096
static unsigned int ttf[TT_N], tts[TT_N], ttn; static unsigned int tscene = 0xFFFFFFFFu;
static void ts_note(unsigned int idx)
{
    unsigned int sc = g_sceneId, f = port_frames;
    unsigned int h = ((idx * 0x9E3779B1u) ^ (sc * 0xC2B2AE35u)) & (TS_N - 1);
    while (tst[h].n && (tst[h].idx != idx || tst[h].scene != sc)) h = (h + 1) & (TS_N - 1);
    struct ts *e = &tst[h];
    if (!e->n) { if (tsused >= TS_N - TS_N / 8) return; tsused++; e->idx = idx; e->scene = sc; }
    if (!e->n || f != e->lastf) {
        int cont = e->n && f == e->lastf + 1;            /* the frame after the last one seen: the same span */
        e->frames++;
        if (cont && e->sp[2 * e->nsp - 1] == e->lastf) e->sp[2 * e->nsp - 1] = f;   /* extends the last stored span */
        else if (!cont) { if (e->nsp < TS_SP) { e->sp[2 * e->nsp] = e->sp[2 * e->nsp + 1] = f; e->nsp++; } else e->more++; }
        e->lastf = f;                                     /* (cont in an overflow span: nothing to store) */
    }
    e->n++;
}
static void ts_frame(void)   /* every frame (port_probe_frame): the scene timeline, independent of which functions are probed */
{
    unsigned int sc = g_sceneId;
    if (sc != tscene) { tscene = sc; if (ttn < TT_N) { ttf[ttn] = port_frames; tts[ttn] = sc; ttn++; } }
}
static void tr_write(void)
{
    FILE *f = fopen(trpath, "w");
    if (!f) { port_log("probe: cannot write %s", trpath); return; }
    for (unsigned int i = 0; i < TR_N; i++)
        if (trt[i].n) fprintf(f, "%u\t%s\t0x%X\t%u\t%u\t%u\n", trt[i].idx, port_probe_names[trt[i].idx], trt[i].ra, trt[i].n, trt[i].first, trt[i].last);
    for (unsigned int i = 0; i < TS_N; i++) {
        struct ts *e = &tst[i];
        if (!e->n) continue;
        fprintf(f, "S\t%u\t%s\t0x%X\t%u\t%u\t%u\t", e->idx, port_probe_names[e->idx], e->scene, e->n, e->frames, e->more);
        for (unsigned int k = 0; k < e->nsp; k++) fprintf(f, "%s%u-%u", k ? "," : "", e->sp[2 * k], e->sp[2 * k + 1]);
        fputc('\n', f);
    }
    for (unsigned int k = 0; k < ttn; k++) fprintf(f, "T\t%u\t0x%X\n", ttf[k], tts[k]);
    fclose(f);
}
static void tr_init(void)   /* at the first probed call or the first frame, whichever comes first */
{
    trinit = 1; trpath = getenv("PORT_PROBE_TRACE");
    if (trpath) {
        if (!(trt = calloc(TR_N, sizeof *trt)) || !(tst = calloc(TS_N, sizeof *tst))) { port_log("probe: out of memory"); exit(2); }
        atexit(tr_write); port_log("probe: tracing %u functions to %s", port_probe_count, trpath);
    }
}
static void tr_note(unsigned int idx, unsigned int ra)
{
    if (!trinit) tr_init();
    if (!trt) return;
    unsigned int h = ((idx * 0x9E3779B1u) ^ (ra * 0x85EBCA6Bu)) & (TR_N - 1);
    while (trt[h].n && (trt[h].idx != idx || trt[h].ra != ra)) h = (h + 1) & (TR_N - 1);
    if (!trt[h].n) {
        if (trused >= TR_N - TR_N / 8) return;             /* full: later new pairs are dropped (fntrace reports the count) */
        trused++; trt[h].idx = idx; trt[h].ra = ra; trt[h].first = port_frames;
    }
    trt[h].n++; trt[h].last = port_frames;
    ts_note(idx);
}

int port_probe_enter(unsigned int idx, const unsigned int *args) __attribute__((used));
int port_probe_enter(unsigned int idx, const unsigned int *args)
{
    unsigned int i, k = 0, t[10];
    int s;
    if (!pinit) init();
    tr_note(idx, args[-1]);                                   /* the return address (the trampoline puts it below the copied arguments): the caller */
    if (depth < 64) stackd[depth] = idx;
    depth++;
    if (!dir || port_frames < from_f || port_frames > to_f) return -1;
    for (s = 0; s < 4; s++)
        if (caps[s].used) {
            size_t l = strlen(caps[s].nested);
            if (l < sizeof caps[s].nested - 64) snprintf(caps[s].nested + l, sizeof caps[s].nested - l, "%s%s", l ? "," : "", port_probe_names[idx]);
        }
    t[0] = idx; memcpy(t + 1, args, 32); t[9] = port_frames;
    for (i = 0; i < nseen; i++) { if (!memcmp(seen[i], t, sizeof t)) return -1; if (seen[i][0] == idx) k++; }
    if (nseen < 4096) memcpy(seen[nseen++], t, sizeof t);
    if ((int)k >= nper || ntotal >= nmax) return -1;
    for (s = 0; s < 4 && caps[s].used; s++) {}
    if (s == 4) return -1;
    struct cap *c = &caps[s];
    if (!c->copy && !(c->copy = malloc(ARENA_SZ + SPR_SZ))) { port_log("probe: out of memory"); exit(2); }
    memcpy(c->copy, (void *)ARENA_LO, ARENA_SZ); memcpy(c->copy + ARENA_SZ, (void *)SPR_AT, SPR_SZ);
    c->used = 1; c->idx = (int)idx; c->k = (int)k + 1; c->frame = port_frames; c->depth = depth - 1; c->nested[0] = 0;
    memcpy(c->args, args, sizeof c->args);
    char p[600]; snprintf(p, sizeof p, "%s/%s-%d.before.raw", dir, port_probe_names[idx], c->k);
    port_dump_arena(p);
    ntotal++;
    return s;
}

/* PORT_ROLLTEST=FRAME,N,R,IDX (scripts/rolltest.py, run by scripts/native_fight.sh): a constructed roll at a real roll site.
   At frame FRAME the probe build writes a bullet script command (u16 IDX, u16 N) and its object at ROLL_AREA, sets rand's
   state so the next rand() returns R (the LCG inverted: next = R << 32), and calls bullet_cmdSetVarRandom (its trampoline
   when probed, so it is captured), which stores (u16)(N * rand_unitFloat()) at object + 0x406 + 2 IDX. nativediff compares
   the capture with the original in ee.py; rolltest.py checks the stored value is the console's (config/eefloat_rolls.txt). */
#define ROLL_AREA 0x01E80000u
#define ROLL_SPAN 0x1000u
#define RAND_NEXT ((unsigned long long *)(*(unsigned int *)0x35BDE8 + 168))
extern int bullet_cmdSetVarRandom(unsigned short *p, char *b);
void port_probe_frame(void)
{
    if (!trinit) tr_init();
    if (tst) ts_frame();
    static int parsed; static unsigned int rf, rn, rr, ri; static int on;
    if (!parsed) {
        const char *e = getenv("PORT_ROLLTEST");
        parsed = 1;
        if (e) {
            if (sscanf(e, "%u,%u,%u,%u", &rf, &rn, &rr, &ri) != 4 || rn > 0xFFFF || rr >= 1000000 || ri > 0x100) { port_log("rolltest: bad PORT_ROLLTEST %s (FRAME,N,R,IDX)", e); exit(2); }
            on = 1;
        }
    }
    if (!on || port_frames != rf) return;
    unsigned char *a = (unsigned char *)ROLL_AREA;
    for (unsigned int i = 0; i < ROLL_SPAN; i++) if (a[i]) { port_log("rolltest: 0x%X is in use (byte 0x%X non-zero)", ROLL_AREA, ROLL_AREA + i); exit(2); }
    unsigned short *p = (unsigned short *)a; char *b = (char *)(a + 0x100);
    p[0] = (unsigned short)ri; p[1] = (unsigned short)rn;
    unsigned long long inv = 6364136223846793005ull;          /* the multiplier's inverse mod 2^64 (Newton) */
    for (int k = 0; k < 6; k++) inv *= 2 - 6364136223846793005ull * inv;
    *RAND_NEXT = (((unsigned long long)rr << 32) - 1) * inv;
    int ret = bullet_cmdSetVarRandom(p, b);
    unsigned int v = ((unsigned short *)(b + 0x406))[ri];
    port_log("rolltest: frame %u, n %u, r %u: bullet_cmdSetVarRandom stored %u (returned %d)", rf, rn, rr, v, ret);
    if (dir) {
        char q[600]; snprintf(q, sizeof q, "%s/rolltest.txt", dir);
        FILE *f = fopen(q, "w");
        if (!f) { port_log("rolltest: cannot write %s", q); exit(2); }
        fprintf(f, "frame %u n %u r %u idx %u stored %u ret %d\n", rf, rn, rr, ri, v, ret); fclose(f);
    }
}

static void put_diff(FILE *f, const unsigned char *old, const unsigned char *now, unsigned int n, unsigned int at)
{
    unsigned int i = 0;
    while (i < n) {
        if (old[i] == now[i]) { i++; continue; }
        unsigned int j = i;
        while (j < n && (old[j] != now[j] || (j + 8 < n && memcmp(old + j, now + j, 8)))) j++;   /* runs joined over gaps < 8 */
        unsigned int hdr[2] = { at + i, j - i };
        fwrite(hdr, 4, 2, f); fwrite(now + i, 1, j - i, f);
        i = j;
    }
}

void port_probe_exit(int slot, unsigned int eax, unsigned int edx, const double *fret) __attribute__((used));
void port_probe_exit(int slot, unsigned int eax, unsigned int edx, const double *fret)
{
    if (depth) depth--;
    unsigned int idx = depth < 64 ? stackd[depth] : 0;
    if (calls && port_frames >= from_f && port_frames <= to_f) {
        fprintf(calls, "%u\t%u\t%s\t0x%X\t%s%d\n", port_frames, depth, port_probe_names[idx], eax, slot >= 0 ? "captured " : "", slot >= 0 ? caps[slot].k : 0);
    }
    if (slot < 0) return;
    struct cap *c = &caps[slot];
    char p[600];
    snprintf(p, sizeof p, "%s/%s-%d.after", dir, port_probe_names[c->idx], c->k);
    FILE *f = fopen(p, "wb");
    if (!f) { port_log("probe: cannot write %s", p); exit(2); }
    put_diff(f, c->copy, (const unsigned char *)ARENA_LO, ARENA_SZ, ARENA_LO);
    put_diff(f, c->copy + ARENA_SZ, (const unsigned char *)SPR_AT, SPR_SZ, SPR_AT);
    fclose(f);
    snprintf(p, sizeof p, "%s/%s-%d.txt", dir, port_probe_names[c->idx], c->k);
    if (!(f = fopen(p, "w"))) { port_log("probe: cannot write %s", p); exit(2); }
    unsigned long long fb = 0; if (fret) memcpy(&fb, fret, 8);
    fprintf(f, "name\t%s\nframe\t%u\ndepth\t%u\nargs", port_probe_names[c->idx], c->frame, c->depth);
    for (int i = 0; i < 32; i++) fprintf(f, "\t0x%X", c->args[i]);
    fprintf(f, "\neax\t0x%X\nedx\t0x%X\nfret\t%s0x%016llX\nnested\t%s\n", eax, edx, fret ? "" : "none ", fb, c->nested);
    fclose(f);
    port_log("probe: %s-%d captured (frame %u, depth %u)", port_probe_names[c->idx], c->k, c->frame, c->depth);
    c->used = 0;
}
