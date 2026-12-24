/* gsreplay: replays a PCSX2 GS dump through the port's GS (port/gs/gs.c) for check 1 (docs/PORT.md 'Check 1').
   Input: the directory scripts/check1.py writes from a dump:
     vram.bin   4 MB local memory at the dump's start (GS address order)
     priv.bin   8192 bytes, the privileged registers (0x12000000 + offset)
     init.bin   one A+D GIF packet restoring the general registers of the saved state (written by check1.py)
     stream.bin records: u8 type (0 transfer, 1 vsync, 3 registers), u32 size, data (transfer: GIF data; registers: 8192 bytes)
   Or, from the port's PORT_GSREC (docs/PORT.md 'Speed'): state.bin (the whole GS state, gs_state_load) instead of
   vram/priv/init.bin, and stream.bin may also hold records 2 (privileged register write: u32 offset, u64 value) and 4 (a
   local-to-host read of u32 bytes, replayed into a scratch buffer).
   Output: OUT/frame000.png (the display at the start, before any packet) and OUT/frameNNN.png after each vsync
   (GSREPLAY_EVERY=N: only every N-th; 0: none). The replay's CPU time goes to stdout (rasterizer timing).
   Usage: gsreplay DIR OUTDIR */
#include "gs.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

unsigned int port_frames, port_max_frames;
void port_log(const char *fmt, ...)
{
    va_list ap; va_start(ap, fmt); fputs("[gsreplay] ", stderr); vfprintf(stderr, fmt, ap); fputc('\n', stderr); va_end(ap);
}

static void *slurp(const char *dir, const char *name, long *n)
{
    char p[1024]; snprintf(p, sizeof p, "%s/%s", dir, name);
    FILE *f = fopen(p, "rb"); if (!f) { fprintf(stderr, "gsreplay: cannot open %s\n", p); exit(2); }
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    void *b = aligned_alloc(16, (size_t)((*n + 15) & ~15L) + 16); memset(b, 0, (size_t)((*n + 15) & ~15L) + 16);
    if (fread(b, 1, (size_t)*n, f) != (size_t)*n) { fprintf(stderr, "gsreplay: short read %s\n", p); exit(2); }
    fclose(f); return b;
}

static void priv_load(const unsigned char *r)
{
    static const unsigned offs[] = { 0x0000, 0x0010, 0x0020, 0x0030, 0x0040, 0x0050, 0x0060, 0x0070, 0x0080, 0x0090, 0x00A0,
                                     0x00B0, 0x00C0, 0x00D0, 0x00E0, 0x1000, 0x1010, 0x1040, 0x1080 };
    for (unsigned i = 0; i < sizeof offs / sizeof offs[0]; i++) { u64 v; memcpy(&v, r + offs[i], 8); gs_priv_write(offs[i], v); }
}

static u32 img[1024 * 1024];
static unsigned every = 1;
static void shot(const char *out, unsigned n)
{
    if (!every || n % every) return;
    char p[1024]; int w, h; snprintf(p, sizeof p, "%s/frame%03u.png", out, n);
    if (!gs_display(img, &w, &h)) { fprintf(stderr, "gsreplay: frame %u: display off\n", n); return; }
    if (gs_png_write(p, img, w, h)) { fprintf(stderr, "gsreplay: cannot write %s\n", p); exit(2); }
    printf("frame %u %dx%d %s\n", n, w, h, p);
}

int main(int argc, char **argv)
{
    if (argc != 3) { fprintf(stderr, "usage: gsreplay DIR OUTDIR\n"); return 2; }
    long n;
    { const char *e = getenv("GSREPLAY_EVERY"); if (e) every = (unsigned)atoi(e); }
    char sp[1024]; snprintf(sp, sizeof sp, "%s/state.bin", argv[1]);
    FILE *sf = fopen(sp, "rb");
    if (sf) {
        fclose(sf);
        unsigned char *s = slurp(argv[1], "state.bin", &n);
        if ((size_t)n != gs_state_size()) { fprintf(stderr, "gsreplay: state.bin is %ld bytes, this GS has %zu\n", n, gs_state_size()); return 2; }
        gs_state_load(s);
        goto stream;
    }
    u32 *vm = slurp(argv[1], "vram.bin", &n);
    if (n != 4 << 20) { fprintf(stderr, "gsreplay: vram.bin is %ld bytes, not 4 MB\n", n); return 2; }
    memcpy(gs_vram(), vm, 4 << 20);
    unsigned char *pr = slurp(argv[1], "priv.bin", &n);
    if (n != 8192) { fprintf(stderr, "gsreplay: priv.bin is %ld bytes\n", n); return 2; }
    priv_load(pr);
    unsigned char *in = slurp(argv[1], "init.bin", &n);
    if (n % 16) { fprintf(stderr, "gsreplay: init.bin is not whole qwords\n"); return 2; }
    gs_gif((u32)(unsigned long)in, (u32)(n / 16));
stream:
    shot(argv[2], 0);
    unsigned char *st = slurp(argv[1], "stream.bin", &n);
    clock_t c0 = clock();
    unsigned frame = 0; long i = 0; unsigned long long bytes = 0;
    while (i < n) {
        unsigned type = st[i]; u32 sz; memcpy(&sz, st + i + 1, 4); i += 5;
        if (i + sz > n) { fprintf(stderr, "gsreplay: record past the end\n"); return 2; }
        if (type == 0) {
            if (sz % 16) port_log("transfer of %u bytes: not whole qwords (the last %u bytes ignored)", sz, sz % 16);
            unsigned char *b = aligned_alloc(16, (sz + 15) & ~15u); memcpy(b, st + i, sz);
            gs_gif((u32)(unsigned long)b, sz / 16); free(b); bytes += sz;
        } else if (type == 1) {
            port_frames = ++frame; gs_vsync(); shot(argv[2], frame);
        } else if (type == 3) {
            if (sz != 8192) { fprintf(stderr, "gsreplay: registers record of %u bytes\n", sz); return 2; }
            priv_load(st + i);
        } else if (type == 2) {
            u32 r; u64 v; memcpy(&r, st + i, 4); memcpy(&v, st + i + 4, 8); gs_priv_write(r, v);
        } else if (type == 4) {
            u32 k; memcpy(&k, st + i, 4); unsigned char *b = malloc(k ? k : 1); gs_read(b, k); free(b);
        }
        i += sz;
    }
    double cpu = (double)(clock() - c0) / CLOCKS_PER_SEC;
    printf("replayed %u vsyncs, %llu transfer bytes, %.2f s CPU (%.1f vsyncs/s)\n", frame, bytes, cpu, cpu > 0 ? frame / cpu : 0);
    const char *vo = getenv("GSREPLAY_VRAM_OUT");   /* local memory after the replay (check1 debugging: what the replay changed) */
    if (vo) { FILE *f = fopen(vo, "wb"); if (!f || fwrite(gs_vram(), 1, 4 << 20, f) != 4 << 20) { fprintf(stderr, "gsreplay: cannot write %s\n", vo); return 2; } fclose(f); }
    gs_report();
    return 0;
}
