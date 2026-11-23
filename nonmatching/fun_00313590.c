/* NON-MATCHING best attempt: best 87.5%: full write-up from sibling FUN_00312cb0 layout + 4-corner rotate loop (px[0]=px[2]=x etc, px[n]-=cx, (unsigned)(tx*fs-ty*fc+0.5) -> fptodp/dpadd/dptoul; plain int cast links dptoli which is absent). 2.4->84.4 with the write-up; nx/ny as unsigned int (target keeps them in sq spill slots, no andi) and 'x0+=dx; stepX=-stepX' order -> 87.5. Ours 3072 vs 3056 bytes. Remaining: w16/h16/r/g/b spill sw in target, sq in ours; colour unpack order (target al,r then b,g); rotate tail ordering (target addu cy, addu cx, sw py, sw px); header packet p[2]/p[3] sd ordering and pcpyld for 0xc0aa4000_00008001 (try a 128-bit/long long temp); XY else-arm beqzl. Untried: frame-slot levers, w16/h16 computed inside the loop, splitting colour statements. */
/* Rotated sprite-tile drawer; layout follows FUN_00312cb0 (nonmatching sibling) plus a 4-corner rotation. */
#define FUN_001014c8 FUN_001014c8_symbols_h
#include "symbols.h"
#undef FUN_001014c8

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef int Q __attribute__((mode(TI)));

typedef struct {
    char pad[0xc];
    int ofs;
    short w;
    short h;
    unsigned char nx;
    unsigned char ny;
    unsigned short flag;
    unsigned char type;
} SprHdr;

typedef struct {
    SprHdr *hdr;
    int col;
    int f8;
    int x;
    int y;
    unsigned int flags;
    int dx;
    int dy;
    unsigned int sx;
    unsigned int sy;
    int ang;
    int cx;
    int cy;
} SprArg;

void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);
void FUN_001017f0(void *p, void *a);
void FUN_00101150(int a, int b);
int FUN_00312c20(int a);
float FUN_00312900(int a);

#define RGBA \
    t = g_1dc0370; \
    g_1dc0370 = t + 4; \
    t[4] = r; \
    g_1dc0370[1] = g; \
    g_1dc0370[2] = b; \
    g_1dc0370[3] = al;

#define UV(u, v) \
    t = g_1dc0370; \
    g_1dc0370 = t + 4; \
    t[4] = (u); \
    g_1dc0370[1] = (v); \
    g_1dc0370[2] = 0; \
    g_1dc0370[3] = 0;

#define XY(n) \
    t = g_1dc0370; \
    g_1dc0370 = t + 4; \
    t[4] = px[n] * 16 + 0x6c00; \
    if (g_9cb280 != 0) { \
        v = py[n] * 16 + 0x7100; \
        v -= 0x8000; \
        v = (v * 0x1c0 / 480 + 0x8000) & ~0xF; \
    } else \
        v = py[n] * 16 + 0x7100; \
    g_1dc0370[1] = v; \
    g_1dc0370[2] = -0x57cd; \
    g_1dc0370[3] = 0;

/* FUN_00313590 0x313590, 3056 bytes */
void FUN_00313590(SprArg *a)
{
    SprHdr *hdr = a->hdr;
    unsigned int nx = hdr->nx;
    unsigned int ny = hdr->ny;
    int w = hdr->w;
    int h = hdr->h;
    char *src = (char *)hdr + hdr->ofs;
    int stride;
    int x0, y;
    int stepX, stepY;
    int w16, h16;
    int col;
    int f8;
    int r, g, b, al;
    int k;
    unsigned int i, j;
    int x;
    int n;
    int cx, cy;
    int tx, ty;
    int v;
    float fc, fs;
    int px[4], py[4];
    int *t;
    long *p;

    stride = w * h * 2;
    if (hdr->type == 2) {
        stride = w * h * 4;
    }
    if (hdr->flag) {
        ((Unal *)0)->v = 1;
    }
    stepX = (w * a->sx) >> 8;
    w16 = w << 4;
    x0 = a->x;
    if (a->flags & 1) {
        x0 += a->dx;
        stepX = -stepX;
    }
    stepY = (h * a->sy) >> 8;
    h16 = h << 4;
    y = a->y;
    if (a->flags & 2) {
        y += a->dy;
        stepY = -stepY;
    }
    col = a->col;
    f8 = a->f8;
    al = (col & 0xff000000) >> 24;
    r = (col & 0xff0000) >> 16;
    g = (col & 0xff00) >> 8;
    b = col & 0xff;
    al = (al + 1) >> 1;
    r = (r + 1) >> 1;
    b = (b + 1) >> 1;
    g = (g + 1) >> 1;
    k = 0;
    if (f8 & 0xffffff) {
        int fa = (f8 & 0xff0000) >> 16;
        k = 3;
        al += fa >> 1;
    }
    fc = FUN_003128d0(a->ang);
    fs = FUN_00312900(a->ang);
    for (j = 0; j < ny; j++) {
        x = x0;
        for (i = 0; i < nx; i++) {
            px[0] = px[2] = x;
            px[1] = px[3] = x + stepX;
            py[0] = py[1] = y;
            py[2] = py[3] = y + stepY;
            cx = a->cx;
            cy = a->cy;
            for (n = 0; n < 4; n++) {
                px[n] -= cx;
                py[n] -= cy;
                tx = px[n];
                ty = py[n];
                px[n] = (unsigned)(tx * fs - ty * fc + 0.5);
                py[n] = (unsigned)(ty * fs + tx * fc + 0.5);
                py[n] += cy;
                px[n] += cx;
            }
            if (src != (char *)g_1da4790) {
                if (hdr->type != 2) {
                    FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, w, h);
                    FUN_0010cee0(0);
                    FUN_001017f0(g_70000060, src);
                    FUN_00101150(0, 0);
                } else {
                    FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, w, h);
                    FUN_0010cee0(0);
                    FUN_001017f0(g_70000060, src);
                    FUN_00101150(0, 0);
                }
                g_1da4790 = (unsigned short *)src;
            }
            src += stride;
            p = (long *)g_700000d0;
            g_1dc0370 = (int *)p;
            p[0] = 0x1000000000000004L;
            p[1] = 0xe;
            p[2] = 0;
            p[3] = 0x3f;
            p = (long *)(g_1dc0370 + 8);
            g_1dc0370 = (int *)p;
            if (hdr->type != 2) {
                *p = ((long)k << 35) | (((long)FUN_00312c20(w) << 26) | 0x213480 | ((long)FUN_00312c20(h) << 30) | 0x400000000L) | 0x2000000000000000L;
            } else {
                *p = ((long)k << 35) | (((long)FUN_00312c20(w) << 26) | 0x13480 | ((long)FUN_00312c20(h) << 30) | 0x400000000L) | 0x2000000000000000L;
            }
            p = (long *)g_1dc0370;
            p[1] = 6;
            p[2] = 0;
            p[3] = 0x14;
            p[4] = 5;
            p[5] = 8;
            p[6] = 0xc0aa400000008001L;
            p[7] = 0x513513513513L;
            t = g_1dc0370;
            g_1dc0370 = t + 16;
            t[16] = 8;
            g_1dc0370[1] = 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            RGBA
            XY(0)
            UV(w16, 8)
            RGBA
            XY(1)
            UV(8, h16)
            RGBA
            XY(2)
            UV(w16, h16)
            RGBA
            XY(3)
            *(Q *)0x700001f0 = 0;
            *(int *)0x700001f0 = 0x70000000;
            *(Q *)0x700000c0 = 0;
            *(int *)0x700000c0 = 0x10000012;
            g_1dc0370 += 4;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, &g_700000c0);
            while (*(volatile int *)0x1000a000 & 0x100)
                ;
            x += stepX;
        }
        y += stepY;
    }
}
