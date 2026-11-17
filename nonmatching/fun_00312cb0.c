/* NON-MATCHING best attempt: best 81.5%: first full C attempt (3 checks). Struct arg {hdr*,col,f8,x,y,flags,dx,dy,sx,sy}; hoisting y2/ty2/448-480 scaled Y into outer loop gave +5%, int w/h and colour temps +3%. Remaining: frame 0x250 vs 0x230 and spill slot layout (target spills hdr ptr sq 0x110, h as int sw 0x1c0), loop regs s1/s2/s3/s5 permuted, ours 2336 vs 2264 bytes; tail 0x70000190/0x700000c0 stores use literal 0x7000 lui in target. Untried: literal (Q*)0x70000190 addresses, inner-loop guard placement of row precompute, short w/h param via lh */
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
int FUN_00312c20(int a);

/* FUN_00312cb0 0x312CB0, 2272 bytes */
void FUN_00312cb0(SprArg *a)
{
    SprHdr *hdr = a->hdr;
    unsigned char nx = hdr->nx;
    unsigned char ny = hdr->ny;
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
    long kk;
    int ty;
    unsigned int i, j;
    int x, tx;
    int vis;
    int x2, y2;
    int ty2, sy1, sy2;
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
    kk = (long)k << 35;
    ty = y * 16 + 0x7100;
    for (j = 0; j < ny; j++) {
        x = x0;
        tx = x * 16 + 0x6c00;
        y2 = y + stepY;
        ty2 = y2 * 16 + 0x7100;
        sy1 = ((ty - 0x8000) * 448 / 480 + 0x8000) & ~15;
        sy2 = ((ty2 - 0x8000) * 448 / 480 + 0x8000) & ~15;
        for (i = 0; i < nx; i++) {
            vis = 1;
            x2 = x + stepX;
            if (!(a->flags & 1)) {
                if (x2 < 0) vis = 0;
                if (x > 640) vis = 0;
            } else {
                if (x < 0) vis = 0;
                if (x2 > 640) vis = 0;
            }
            if (!(a->flags & 2)) {
                if (y2 < 0) vis = 0;
                if (y > 480) vis = 0;
            } else {
                if (y < 0) vis = 0;
                if (y2 > 480) vis = 0;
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
                    *p = kk | (((long)FUN_00312c20(w) << 26) | 0x213480 | ((long)FUN_00312c20(h) << 30) | 0x400000000L) | 0x2000000000000000L;
                } else {
                    *p = kk | (((long)FUN_00312c20(w) << 26) | 0x13480 | ((long)FUN_00312c20(h) << 30) | 0x400000000L) | 0x2000000000000000L;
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
                t[4] = tx;
                g_1dc0370[1] = g_9cb280 ? sy1 : ty;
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
                t[4] = x2 * 16 + 0x6c00;
                g_1dc0370[1] = g_9cb280 ? sy2 : ty2;
                g_1dc0370[2] = -0x57cd;
                g_1dc0370[3] = 0;
                *(Q *)(g_700000d0 + 0xc0) = 0;
                *(int *)(g_700000d0 + 0xc0) = 0x70000000;
                *(Q *)&g_700000c0 = 0;
                *(int *)&g_700000c0 = 0x1000000c;
                g_1dc0370 += 4;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (g_1000a000 & 0x100)
                    ;
            }
            src += stride;
            tx += stepX * 16;
            x += stepX;
        }
        ty += stepY * 16;
        y += stepY;
    }
}
