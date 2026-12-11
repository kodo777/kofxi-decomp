/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order swap2 gives 85.86% (was 85.61% as saved); best 85.6% (saved attempt kept): named ty/ty2/sy1/sy2 computed at inner-loop top + x2 assigned in the vis compares ((x2 = x + stepX) < 0) and ternaries g_9cb280 ? sy1 : ty: frame becomes 0x230 like target and size 2248 (target 2264) but 83.9%, hdr/nx/ny regs shift (s0 nx -> a2). Adding #pragma opt_propagation off on top: 70.0%, frame 0x2b0 (worse). Next: keep the named-var shape (fixes frame) and fix the nx/ny/hdr register assignment, e.g. read a->hdr->nx/ny directly or move the named-var block inside if (vis) */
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
} SprArg;

void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);
void FUN_001017f0(void *p, void *a);
void FUN_00101150(int a, int b);
int gfx_texSizeLog2(int a);

/* FUN_00312cb0 0x312CB0, 2272 bytes */
void FUN_00312cb0(SprArg *a)
{
    SprHdr *hdr = a->hdr;
    unsigned char nx = hdr->nx;
    int w = hdr->w;
    unsigned char ny = hdr->ny;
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
    int vis;
    int *t;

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
        stepX = -stepX;
        x0 += a->dx;
    }
    stepY = (h * a->sy) >> 8;
    h16 = h << 4;
    y = a->y;
    if (a->flags & 2) {
        stepY = -stepY;
        y += a->dy;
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
    for (j = 0; j < ny; j++) {
        x = x0;
        for (i = 0; i < nx; i++) {
            vis = 1;
            if (!(a->flags & 1)) {
                if (x + stepX < 0) vis = 0;
                if (x > 640) vis = 0;
            } else {
                if (x < 0) vis = 0;
                if (x + stepX > 640) vis = 0;
            }
            if (!(a->flags & 2)) {
                if (y + stepY < 0) vis = 0;
                if (y > 480) vis = 0;
            } else {
                if (y < 0) vis = 0;
                if (y + stepY > 480) vis = 0;
            }
            if (vis) {
                long *p;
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
                p = (long *)g_700000d0;
                g_1dc0370 = (int *)p;
                p[0] = 0x1000000000000004L;
                p[1] = 0xe;
                p[2] = 0;
                p[3] = 0x3f;
                p = (long *)(g_1dc0370 + 8);
                g_1dc0370 = (int *)p;
                if (hdr->type != 2) {
                    *p = ((long)k << 35) | (((long)gfx_texSizeLog2(w) << 26) | 0x213480 | ((long)gfx_texSizeLog2(h) << 30) | 0x400000000L) | 0x2000000000000000L;
                } else {
                    *p = ((long)k << 35) | (((long)gfx_texSizeLog2(w) << 26) | 0x13480 | ((long)gfx_texSizeLog2(h) << 30) | 0x400000000L) | 0x2000000000000000L;
                }
                p = (long *)g_1dc0370;
                p[1] = 6;
                p[2] = 0;
                p[3] = 0x14;
                p[4] = 5;
                p[5] = 8;
                p[6] = 0x60ab400000008001L;
                p[7] = 0x513513;
                t = g_1dc0370;
                g_1dc0370 = t + 16;
                t[16] = 8;
                g_1dc0370[1] = 8;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = al;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = x * 16 + 0x6c00;
                g_1dc0370[1] = g_9cb280 ? (((y * 16 + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~15 : y * 16 + 0x7100;
                g_1dc0370[2] = -0x57cd;
                g_1dc0370[3] = 0;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = w16;
                g_1dc0370[1] = h16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = al;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = (x + stepX) * 16 + 0x6c00;
                g_1dc0370[1] = g_9cb280 ? ((((y + stepY) * 16 + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~15 : (y + stepY) * 16 + 0x7100;
                g_1dc0370[2] = -0x57cd;
                g_1dc0370[3] = 0;
                *(Q *)0x70000190 = 0;
                *(int *)0x70000190 = 0x70000000;
                *(Q *)0x700000c0 = 0;
                *(int *)0x700000c0 = 0x1000000c;
                g_1dc0370 += 4;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (*(volatile int *)0x1000a000 & 0x100)
                    ;
            }
            src += stride;
            x += stepX;
        }
        y += stepY;
    }
}
