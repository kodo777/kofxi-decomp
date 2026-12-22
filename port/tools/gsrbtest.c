/* gsrbtest: local-to-host (read-back) test of the port's GS (port/gs/gs.c) through the port's own sceGsSetDefStoreImage
   (port/sdk/pure/libgraph.c) and sceGsExecStoreImage (port/sdk/graph.c). For each pixel format and size it uploads random
   pixels with a host-to-local transfer, reads them back with the two library functions and checks that the bytes come back
   unchanged, that the packet's TRXREG height is rounded exactly when the byte count is not a multiple of 16 (the MIPS's rule),
   that the bytes after the area in dst are untouched, and that a second read-back of the same area gives the same bytes (the
   rounded transfer's extra qwords were drained). Cross-format reads (PSMT8 in, PSMCT32 out, the stage pre-swizzle) use the same
   layout code the rasterizer does and are covered by check 1, not here. Usage: gsrbtest (exit 0: all passed). */
#include "gs.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* what port/sdk/graph.c refers to, outside the two functions under test */
unsigned int port_frames;
void port_log(const char *fmt, ...) { va_list ap; va_start(ap, fmt); fputs("[gsrbtest] ", stderr); vfprintf(stderr, fmt, ap); fputc('\n', stderr); va_end(ap); }
void port_gif_send(unsigned int addr, unsigned int qwc) { gs_gif(addr, qwc); }
void port_frame(void) {}
void port_report(void) {}
void port_gs_crt(int inter, int omode, int ffmode) { (void)inter; (void)omode; (void)ffmode; }
void FUN_00102810(unsigned int chan, unsigned int tag) { (void)chan; (void)tag; }
int FUN_001016b0(void *sp, int sbp, int sbw, int spsm, int x, int y, int w, int h);   /* sceGsSetDefStoreImage */
int FUN_00101970(void *sp, int dst);                                                   /* sceGsExecStoreImage */

static unsigned int rnd = 12345;
static unsigned char next(void) { rnd = rnd * 1103515245u + 12345u; return (unsigned char)(rnd >> 16); }

/* host-to-local: an A+D packet (BITBLTBUF, TRXPOS, TRXREG, TRXDIR 0) and an IMAGE GIFtag with the data */
static void upload(u32 bp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h, const unsigned char *data, u32 bytes)
{
    u32 qwc = (bytes + 15) / 16;
    u64 *p = aligned_alloc(16, 16 * (6 + qwc));
    memset(p, 0, 16 * (6 + qwc));
    p[0] = (u64)1 << 60 | 0x8000 | 4; p[1] = 0x0E;   /* NREG 1, EOP, NLOOP 4, A+D */
    p[2] = (u64)bp << 32 | (u64)bw << 48 | (u64)psm << 56; p[3] = 0x50;
    p[4] = (u64)x << 32 | (u64)y << 48; p[5] = 0x51;
    p[6] = (u64)w | (u64)h << 32; p[7] = 0x52;
    p[8] = 0; p[9] = 0x53;
    p[10] = (u64)2 << 58 | 0x8000 | qwc; p[11] = 0;    /* IMAGE, EOP */
    memcpy(p + 12, data, bytes);
    gs_gif((u32)(unsigned long)p, 6 + qwc);
    free(p);
}

static int run(u32 psm, u32 bits, u32 bw, u32 x, u32 y, u32 w, u32 h)
{
    u32 bytes = w * h * bits / 8, rounds = bytes & 15, guard = 64;
    unsigned char *in = malloc(bytes + 16), *out = aligned_alloc(16, ((bytes + guard + 15) & ~15u)), *out2 = aligned_alloc(16, ((bytes + guard + 15) & ~15u));
    u64 *sp = aligned_alloc(16, 16 * 7);
    int fail = 0;
    for (u32 i = 0; i < bytes; i++) in[i] = next();
    if (bits == 24) {}                                /* CT24: every byte is pixel data */
    upload(0x1000, bw, psm, x, y, w, h, in, bytes);
    for (int pass = 0; pass < 2; pass++) {
        unsigned char *o = pass ? out2 : out;
        memset(o, 0xA5, bytes + guard);
        FUN_001016b0(sp, 0x1000, (int)bw, (int)psm, (int)x, (int)y, (int)w, (int)h);
        /* the MIPS's rounded height can still give fewer qwords than it reads (PSMT8 1x1: 8 rows of 1 byte, one qword read):
           on the hardware the FIFO never fills and the call times out with -1; the port returns -1 too */
        u32 hr8 = (h + 7) & ~7u, rq = bits == 8 ? (w * hr8) >> 4 : bits == 4 ? (w * hr8) >> 5 : ~0u;
        int want = (rounds && rq < bytes / 16 + 1) ? -1 : 0, got = FUN_00101970(sp, (int)(unsigned long)o);
        if (got != want) { printf("FAIL psm 0x%02X %ux%u: returned %d, expected %d\n", psm, w, h, got, want); fail = 1; break; }
        if (want) { printf("ok   psm 0x%02X %3ux%-3u: -1 as the hardware's timeout (rounded transfer shorter than the qwords read)\n", psm, w, h); free(in); free(out); free(out2); free(sp); return 0; }
        u32 hr = (u32)(sp[8] >> 32);
        if ((hr != h) != (rounds != 0)) { printf("FAIL psm 0x%02X %ux%u: TRXREG height %u (byte tail %u)\n", psm, w, h, hr, rounds); fail = 1; }
        if (memcmp(o, in, bytes)) {
            u32 k = 0; while (o[k] == in[k]) k++;
            printf("FAIL psm 0x%02X %ux%u pass %d: byte %u of %u differs (0x%02X, uploaded 0x%02X)\n", psm, w, h, pass, k, bytes, o[k], in[k]); fail = 1;
        }
        for (u32 k = bytes; k < bytes + guard; k++) if (o[k] != 0xA5) { printf("FAIL psm 0x%02X %ux%u: byte %u after the area written\n", psm, w, h, k); fail = 1; break; }
    }
    if (!fail) printf("ok   psm 0x%02X %3ux%-3u at %u,%u (%u bytes%s)\n", psm, w, h, x, y, bytes, rounds ? ", height rounded" : "");
    free(in); free(out); free(out2); free(sp);
    return fail;
}

int main(void)
{
    static const struct { u32 psm, bits, bw; } F[] = { {0x00, 32, 4}, {0x01, 24, 4}, {0x02, 16, 4}, {0x0A, 16, 4}, {0x13, 8, 4},
                                                       {0x14, 4, 4}, {0x30, 32, 4}, {0x32, 16, 4} };
    static const u32 S[][4] = { {0, 0, 256, 64}, {0, 0, 64, 32}, {3, 5, 13, 7}, {0, 0, 5, 3}, {17, 2, 1, 1}, {8, 8, 33, 9} };
    int fails = 0;
    for (unsigned f = 0; f < sizeof F / sizeof *F; f++)
        for (unsigned s = 0; s < sizeof S / sizeof *S; s++) {
            u32 w = S[s][2];
            if (F[f].bits == 4 && (w * S[s][3]) & 1) continue;   /* an odd PSMT4 pixel count: half a byte, no whole-byte image */
            fails += run(F[f].psm, F[f].bits, F[f].bw, S[s][0], S[s][1], w, S[s][3]);
        }
    printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    return fails != 0;
}
