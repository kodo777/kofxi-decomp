/* Platform layer, M0 (headless): the EE hardware registers the game touches (include/ee_hw.h) and the disc image handle.
   Later milestones add SDL3 window, input, audio and pacing here (docs/PORT-DESIGN.md sections 2 and 3). */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ps2rt.h"
#include "../gs/gs.h"

static FILE *iso;
static struct timespec t0;

void port_platform_init(const char *path)
{
    if (!(iso = fopen(path, "rb"))) { fprintf(stderr, "port: cannot open the disc image %s\n", path); exit(2); }
    clock_gettime(CLOCK_MONOTONIC, &t0);
}

/* Timer 0 counts BUSCLK/256 (576 kHz) in 16 bits (sys_main sets T0_MODE = 0x83). M0: the wall clock; a statcheck build will
   make it a function of the frame number (docs/PORT-DESIGN.md section 3). */
int port_disc_read(unsigned int lsn, unsigned int nsect, void *buf)
{
    if (fseeko(iso, (off_t)lsn * 2048, SEEK_SET) || fread(buf, 2048, nsect, iso) != nsect) return 0;
    return 1;
}

/* ISO9660 lookup: path with '\\' or '/' separators, case-insensitive, ";1" optional; 1 = found */
static int name_eq(const unsigned char *n, int nl, const char *p, int pl)
{
    int i;
    if (nl > 2 && n[nl - 2] == ';') nl -= 2;
    if (pl > 2 && p[pl - 2] == ';') pl -= 2;
    if (nl != pl) return 0;
    for (i = 0; i < nl; i++) { int a = n[i], b = (unsigned char)p[i]; if (a >= 'a' && a <= 'z') a -= 32; if (b >= 'a' && b <= 'z') b -= 32; if (a != b) return 0; }
    return 1;
}
int port_disc_find(const char *path, unsigned int *lsn, unsigned int *size)
{
    static unsigned char pvd[2048], dir[65536];
    unsigned int dl, ds;
    if (!port_disc_read(16, 1, pvd)) return 0;
    dl = pvd[156 + 2] | pvd[156 + 3] << 8 | pvd[156 + 4] << 16 | (unsigned)pvd[156 + 5] << 24;
    ds = pvd[156 + 10] | pvd[156 + 11] << 8 | pvd[156 + 12] << 16 | (unsigned)pvd[156 + 13] << 24;
    for (;;) {
        unsigned int i = 0, found = 0, el = 0, es = 0, fl = 0; int pl;
        while (*path == '\\' || *path == '/') path++;
        if (!*path) return 0;
        for (pl = 0; path[pl] && path[pl] != '\\' && path[pl] != '/'; pl++) {}
        if (ds > sizeof dir || !port_disc_read(dl, (ds + 2047) / 2048, dir)) return 0;
        while (i < ds) {
            unsigned char *e = dir + i;
            if (!e[0]) { i = (i / 2048 + 1) * 2048; continue; }
            if (name_eq(e + 33, e[32], path, pl)) {
                el = e[2] | e[3] << 8 | e[4] << 16 | (unsigned)e[5] << 24; es = e[10] | e[11] << 8 | e[12] << 16 | (unsigned)e[13] << 24;
                fl = e[25]; found = 1; break;
            }
            i += e[0];
        }
        if (!found) return 0;
        path += pl;
        while (*path == '\\' || *path == '/') path++;
        if (!*path) { if (fl & 2) return 0; *lsn = el; *size = es; return 1; }
        if (!(fl & 2)) return 0;
        dl = el; ds = es;
    }
}

static unsigned int timer0(void)
{
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    unsigned long long ns = (unsigned long long)(t.tv_sec - t0.tv_sec) * 1000000000ull + (unsigned long long)(t.tv_nsec - t0.tv_nsec);
    return (unsigned int)(ns * 576 / 1000000) & 0xFFFF;
}

unsigned int ee_hw_read32(unsigned int addr)
{
    switch (addr) {
    case 0x10000000: return timer0();            /* T0_COUNT */
    case 0x10000010: return 0x83;                /* T0_MODE as sys_main sets it */
    case 0x1000A000: return 0;                   /* D2_CHCR: STR clear, the GIF DMA has finished (the DMA walker runs it at once) */
    }
    port_log("TRAP: read of unemulated EE register 0x%08X", addr);
    exit(3);
}

void ee_hw_write32(unsigned int addr, unsigned int v)
{
    switch (addr) {
    case 0x10000000: case 0x10000010: return;    /* Timer 0 setup: the counter is derived */
    case 0x1000A000: return;                     /* D2_CHCR: a start goes through the SDK's DMA send */
    }
    port_log("TRAP: write of 0x%X to unemulated EE register 0x%08X", v, addr);
    exit(3);
}

/* g_1000a000 in game C (port/include/port_prelude.h): each read is a fresh ee_hw_read32 of D2_CHCR */
volatile unsigned int *port_hw_d2_chcr(void) { static volatile unsigned int v; v = ee_hw_read32(0x1000A000); return &v; }

/* SetGsCrt: the display mode the game chose (M1 opens the window from it) */
static int crt_inter, crt_omode, crt_ffmode;
void port_gs_crt(int inter, int omode, int ffmode)
{
    crt_inter = inter; crt_omode = omode; crt_ffmode = ffmode;
    port_log("display mode: %s, omode 0x%X, %s", inter ? "interlaced" : "progressive", omode, ffmode ? "frame" : "field");
}

/* GIF transfers: M0 counts them (M1's GS interpreter reads the packets) */
unsigned int port_gif_transfers, port_gif_qwords;
void port_gif_send(unsigned int addr, unsigned int qwc) { port_gif_transfers++; port_gif_qwords += qwc; gs_gif(addr, qwc); }

/* one vsync (sceGsSyncV): headless runs as fast as it can; --window shows the frame, takes input and paces to 59.94 Hz */
void port_vsync_callback(void);
/* --dump-at N OUT: the arena at the N-th sceGsSyncV call (on entry, before the vsync callback), in the snapshot layout
   (mipsdiff.py snapshot / fnstat: RAM 0x100000-0x2000000, then the 16 KB scratchpad), for the boot-state comparison with a
   PCSX2 capture paused at the same call (docs/PORT.md, M0 step 6). Host code pointers stay host values: the comparison
   translates them by name. */
unsigned int port_dump_at; const char *port_dump_out;
/* the arena to PATH in the snapshot layout (also PORT_ARGDUMP's dumps at an attempt's call, ps2rt.c) */
void port_dump_arena(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f || fwrite((void *)0x100000, 1, 0x2000000 - 0x100000, f) != 0x2000000 - 0x100000
        || fwrite((void *)0x70000000, 1, 0x4000, f) != 0x4000 || fclose(f)) { port_log("dump: cannot write %s", path); exit(2); }
}
static void dump_arena(void)
{
    port_dump_arena(port_dump_out);
    port_log("dump: arena at sceGsSyncV call %u written to %s", port_frames + 1, port_dump_out);
}

/* PORT_FPS=N: every N frames, log the frames per second of wall time since the previous line (profiling, docs/PORT.md) */
static void fps_log(void)
{
    static int every = -1; static double last;
    if (every < 0) { const char *e = getenv("PORT_FPS"); every = e ? atoi(e) : 0; }
    if (every <= 0 || port_frames % (unsigned)every) return;
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    double now = ts.tv_sec + ts.tv_nsec * 1e-9;
    if (last > 0) port_log("fps: %.1f over frames %u-%u", every / (now - last), port_frames - every + 1, port_frames);
    last = now;
}

void port_frame(void)
{
    if (port_dump_out && port_frames + 1 == port_dump_at) { dump_arena(); port_report(); exit(0); }
    port_frames++;
    fps_log();
    gs_vsync();
    port_window_frame();
    port_vsync_callback();
    if (port_max_frames && port_frames >= port_max_frames) { port_report(); exit(0); }
}
