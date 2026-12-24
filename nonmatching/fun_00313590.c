/* NON-MATCHING best attempt: best 99.8%: 16 register-only words left (a2 in target vs a0 ours: px reload in corner loop +0x330/344/34c, DMA poll and x/i, y/j reloads +0xb38..0xba4; reg-lowerfree, a0/a1 busy in the target). Fixed 98.8->99.8: px[n] += cx before py[n] += cy (slti schedule), UV(8,h16) as 'g_1dc0370 += 4; *g_1dc0370 = 8;' (s0/s1 swap: 8 created after the pointer load), EE_HW_R32(D2_CHCR) poll (neutral, reloc-free like the target). Worse: literal 0x700000c0/1f0 pointers (-16 bytes), py -= before px -=. No effect: tx/ty before cx/cy. Next: permuter (register-only). */
/* Rotated sprite-tile drawer; layout follows FUN_00312cb0 (nonmatching sibling) plus a 4-corner rotation. */
#define FUN_001014c8 FUN_001014c8_symbols_h
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_001014c8
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here: the target keeps using the pointer it just stored */

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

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
int gfx_texSizeLog2(int a);
float math_cosDeg(int a);

#define RGBA \
    *(g_1dc0370 += 4) = r; \
    g_1dc0370[1] = g; \
    g_1dc0370[2] = b; \
    g_1dc0370[3] = al;

#define UV(u, v) \
    *(g_1dc0370 += 4) = (u); \
    g_1dc0370[1] = (v); \
    g_1dc0370[2] = 0; \
    g_1dc0370[3] = 0;

#define XY(n) \
    *(g_1dc0370 += 4) = px[n] * 16 + 0x6c00; \
    g_1dc0370[1] = g_9cb280 ? ((int)(py[n] * 16 + 0x7100 - 0x8000u) * 0x1c0 / 480 + 0x8000) & ~0xF : py[n] * 16 + 0x7100; \
    g_1dc0370[2] = -0x57cd; \
    g_1dc0370[3] = 0;

/* 99.8% (16 words). Declaration order w16..stride, a (cast from void *arg), x, al, r, g, b gives the target's spill slots.
 * The 128-bit local `tag` gives the pcpyld and the g_1dc0370 reload after it (97.3 -> 98.8); a cast alone is folded here.
 * px[n] += cx before py[n] += cy fixed the corner-loop slti schedule (98.8 -> 99.8); `g_1dc0370 += 4; *g_1dc0370 = 8;`
 * for UV(8, h16) fixed the s0/s1 swap (8 created after the pointer load). EE_HW_R32(D2_CHCR) poll: same, matches the target's
 * reloc-free lui. Left, registers only: target a2 where ours a0 (px reload at +0x330, DMA poll and x/i, y/j reloads at
 * +0xb38..0xba4): a0/a1 busy in the target. Worse: literal 0x700000c0/1f0 pointers (constant CSE, -16 bytes), py -= before px -=.
 * No effect: tx/ty declared before cx/cy. */
/* FUN_00313590 0x313590, 3056 bytes */
void FUN_00313590(void *arg)
{
    unsigned int w16, h16;
    unsigned int i, j;
    int x0, y;
    int stepX, stepY;
    int w, h;
    int stride;
    SprArg *a = (SprArg *)arg;
    int x;
    int al;
    unsigned int r, g, b;
    SprHdr *hdr = a->hdr;
    unsigned int nx = hdr->nx;
    unsigned int ny = hdr->ny;
    char *src;
    int k;
    int n;
    int cx, cy;
    int tx, ty;
    float fc, fs;
    int px[4], py[4];
    long *d;
    long *p;
    long tex;
    unsigned __int128 tag;

    w = hdr->w;
    h = hdr->h;
    src = (char *)hdr + hdr->ofs;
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
    al = (unsigned)(a->col & 0xff000000) >> 24;
    r = (a->col & 0xff0000) >> 16;
    g = (a->col & 0xff00) >> 8;
    b = a->col & 0xff;
    al = (al + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    k = 0;
    if (a->f8 & 0xffffff) {
        int fa = (a->f8 & 0xff0000) >> 16;
        k = 3;
        al += fa >> 1;
    }
    fc = math_sinDeg(a->ang);
    fs = math_cosDeg(a->ang);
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
                py[n] = (unsigned)(tx * fc + ty * fs + 0.5);
                px[n] += cx;
                py[n] += cy;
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
            g_1dc0370 = (int *)g_700000d0;
            d = (long *)g_1dc0370;
            d[0] = 0x1000000000000004L;
            d[1] = 0xe;
            d[2] = 0;
            d[3] = 0x3f;
            p = (long *)(*(int *volatile *)&g_1dc0370 + 8);
            g_1dc0370 = (int *)p;
            if (hdr->type != 2) {
                tex = ((long)gfx_texSizeLog2(w) << 26) | 0x213480;
                *p = ((long)k << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
            } else {
                tex = ((long)gfx_texSizeLog2(w) << 26) | 0x13480;
                *p = ((long)k << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
            }
            ((long *)g_1dc0370)[1] = 6;
            ((long *)g_1dc0370)[2] = 0;
            ((long *)g_1dc0370)[3] = 0x14;
            ((long *)g_1dc0370)[4] = 5;
            ((long *)g_1dc0370)[5] = 8;
            tag = 0xc0aa400000008001UL;
            ((long *)g_1dc0370)[6] = tag;
            ((long *)g_1dc0370)[7] = 0x513513513513L;
            *(g_1dc0370 += 16) = 8;
            g_1dc0370[1] = 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            RGBA
            XY(0)
            UV(w16, 8)
            RGBA
            XY(1)
            g_1dc0370 += 4;
            *g_1dc0370 = 8;
            g_1dc0370[1] = h16;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            RGBA
            XY(2)
            UV(w16, h16)
            RGBA
            XY(3)
            g_1dc0370 += 4;
            g_700000c0 = 0;
            *(int *)&g_700000c0 = 0x10000012;
            g_700001f0 = 0;
            *(int *)&g_700001f0 = 0x70000000;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, &g_700000c0);
            while (EE_HW_R32(D2_CHCR) & 0x100) {
            }
            x += stepX;
        }
        y += stepY;
    }
}
