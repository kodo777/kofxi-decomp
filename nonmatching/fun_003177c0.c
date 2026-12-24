/* NON-MATCHING best attempt: best 93.5% (2026-12-25: the 94.4% version compared ue/ve unsigned, sltu where the target has slt, and drew tiles the original skips (mipsdiff: 9 differences); the tile test is now an inline tileVisible() with int ue/ve parameters: signed compares, ue/ve stay unsigned in the caller; mipsdiff VERIFIED 66/66). Earlier note, 94.4% (size 2952 exact, 2 checks plus explain runs; was 91.5%). FIXED: (1) the 0x318350 form: unsigned ue, ve; unsigned nx; tile test inline with vis = 1 / if / else-if; ve > (j+1)*256: s0-s2 rotation and all slots (126 -> 96 words in explain); (2) u = o->u; v = o->v; ue = u + o->w; ve = v + o->h in this order with int u, v: u/v registers and the 0x120/0x130 slots, entry block exact; (3) loop-end swap: for (...; tex += step, i++) instead of i++, tex += step gives addu s3 then addiu s1 in the slot; try (3) on 0x316bb0 and 0x318350, which list the same swap. LEFT: four ue/ve compares sltu, target slt (words 251 263 319 325); packet header d[0]-d[11]: target base t3 and stores strictly in order, ours base v1 and zero stores early; order of the 0x70000190 / 0x700000c0 tag stores (target sq 190, sw 190, sq c0, sw c0). NO HELP: volatile long *d (same code); *d++ stores (same out-of-order header); g_1dc0370 = g_700000d0 then d = (long *)g_1dc0370 (94 vs 96 words, before fixes 2 and 3, global volatile; no real change); g_1dc0370 redeclared non-volatile (270 words, 8 words short, frame 0x20 small). NOT TRIED: unsigned ue/ve passed to int parameters of an inline visible(), volatile casts on the tag stores, header split with q = d + 4, permuter on this version */
#define FUN_001014c8 FUN_001014c8_symbols_h
#define g_1da4790 g_1da4790_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_001014c8
#undef g_1da4790
extern char *g_1da4790[];
extern int g_4037b0[];
void FUN_001017f0(void *li, void *image);   /* sceGsExecLoadImage (port: needs a declaration) */
int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */
void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);

typedef struct { char pad[0x18]; unsigned char type; char pad19[3]; unsigned short w; unsigned short h; char data[1]; } Hdr3177;
typedef struct {
    Hdr3177 *hdr;
    char *clut;
    int col;
    int col2;
    int cx;
    int cy;
    int x;
    int y;
    unsigned int flags;
    int u;
    int v;
    unsigned int w;
    unsigned int h;
    float sx;
    float sy;
} O3177;

#define CEIL(d, c, e) { float t_ = (e); d = (int)t_; if ((float)c != t_) d++; }
#define GSY(y) ((int)((y) * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000)

static inline int tileVisible(int ue, int u, int ve, int v, unsigned int i, unsigned int j)
{
    int vis = 1;

    if (ue < (int)(i * 256) || u >= (int)((i + 1) * 256))
        vis = 0;
    else if (ve < (int)(j * 256) || v >= (int)((j + 1) * 256))
        vis = 0;
    return vis;
}

static inline void loadTile(int n, char *tex)
{
    if (tex != g_1da4790[n]) {
        FUN_001014c8(g_70000060, g_4037b0[n], 4, 2, 0, 0, 256, 256);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, tex);
        FUN_00101150(0, 0);
        g_1da4790[n] = tex;
    }
}

static inline long clutTag(int n)
{
    return *(int *)((char *)g_4037b0 + n * 4) | 0x620210000L;
}

void FUN_003177c0(O3177 *o)
{
    int x0, x1, y0, y1;
    unsigned int j;
    int f, t2;
    int a;
    unsigned int r, g, b;
    int k;
    Hdr3177 *hdr = o->hdr;
    float cx = (float)o->cx;
    float cy = (float)o->cy;
    unsigned int w, h;
    int u, v;
    unsigned int i;
    int step;
    char *tex;
    unsigned int nx;
    unsigned int ny;
    unsigned int ue, ve;
    int type;
    int vis;
    int ca;
    long *d;
    int *t;

    w = hdr->w;
    h = hdr->h;
    tex = hdr->data;
    type = hdr->type;
    if (!(o->flags & 1)) {
        x0 = (int)(cx - (float)o->x * o->sx);
        CEIL(x1, x1, cx + (float)(o->w - o->x) * o->sx);
    } else {
        x0 = (int)(cx - (float)o->x * o->sx);
        CEIL(x1, x0, cx + (float)(o->w - o->x) * o->sx);
    }
    if (!(o->flags & 2)) {
        y0 = (int)(cy - (float)o->y * o->sy);
        CEIL(y1, y1, cy + (float)(o->h - o->y) * o->sy);
    } else {
        y0 = (int)(cy - (float)o->y * o->sy);
        CEIL(y1, y1, cy + (float)(o->h - o->y) * o->sy);
    }
    u = o->u;
    v = o->v;
    ue = u + o->w;
    ve = v + o->h;
    a = (unsigned)(o->col & 0xff000000) >> 24;
    r = (o->col & 0xff0000) >> 16;
    g = (o->col & 0xff00) >> 8;
    b = o->col & 0xff;
    a = (a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    k = 0;
    if (o->col2 & 0xffffff) {
        k = 3;
        ca = (o->col2 & 0xff0000) >> 16;
        a += ca >> 1;
    }
    ny = h >> 8;
    nx = w >> 8;
    step = 0x20000;
    if (type == 2)
        step = 0x40000;
    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; tex += step, i++) {
            if (tileVisible(ue, u, ve, v, i, j)) {
                int a0, c, a3;
                int sx0, sx1, sy0, sy1;

                loadTile(i, tex);
                a0 = (int)(i * 256) > u ? 0 : u - i * 256;
                c = (int)(j * 256) > v ? 0 : v - j * 256;
                a3 = (int)((i + 1) * 256) < ue ? 256 : ue - i * 256;
                if (ve > (int)((j + 1) * 256)) {
                    f = 0;
                    t2 = 256;
                } else {
                    t2 = ve - j * 256;
                    f = 1;
                }
                if (!(o->flags & 1)) {
                    sx0 = (int)((float)x0 + o->sx * (float)(int)(a0 + i * 256 - u));
                    sx1 = (int)((float)x0 + o->sx * (float)(int)(a3 + i * 256 - u));
                } else {
                    sx0 = (int)((float)x1 - o->sx * (float)(int)(a0 + i * 256 - u));
                    sx1 = (int)((float)x1 - o->sx * (float)(int)(a3 + i * 256 - u));
                }
                if (!(o->flags & 2)) {
                    sy0 = (int)((float)y0 + o->sy * (float)(int)(c + j * 256 - v));
                    sy1 = (int)((float)y0 + o->sy * (float)(int)(t2 + j * 256 - v));
                } else {
                    sy0 = (int)((float)y1 - o->sy * (float)(int)(c + j * 256 - v));
                    sy1 = (int)((float)y1 - o->sy * (float)(int)(t2 + j * 256 - v));
                }
                d = (long *)g_700000d0;
                g_1dc0370 = (int *)d;
                *d++ = 0x1000000000000004L;
                *d++ = 0xe;
                *d++ = 0;
                *d++ = 0x3f;
                *d++ = ((long)k << 35) | clutTag(i) | 0x2000000000000000L;
                *d++ = 6;
                *d++ = 0;
                *d++ = 0x14;
                *d++ = 5;
                *d++ = 8;
                *d++ = 0x60ab400000008001L;
                *d++ = 0x513513;
                t = g_1dc0370;
                g_1dc0370 = t + 24;
                t[24] = a0 * 16 + 8;
                g_1dc0370[1] = c * 16 + 8;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = sx0 * 16 + 0x6c00;
                g_1dc0370[1] = g_9cb280 ? GSY(sy0) & ~15 : sy0 * 16 + 0x7100;
                g_1dc0370[2] = -0x57cd;
                g_1dc0370[3] = 0;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = a3 * 16;
                g_1dc0370[1] = t2 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                t = g_1dc0370;
                g_1dc0370 = t + 4;
                t[4] = sx1 * 16 + 0x6c00;
                if (f)
                    g_1dc0370[1] = g_9cb280 ? GSY(sy1) : sy1 * 16 + 0x7100;
                else
                    g_1dc0370[1] = g_9cb280 ? GSY(sy1) & ~15 : sy1 * 16 + 0x7100;
                g_1dc0370[2] = -0x57cd;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_70000190 = 0;
                *(int *)&g_70000190 = 0x70000000;
                g_700000c0 = 0;
                *(int *)&g_700000c0 = 0x1000000c;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (EE_HW_R32(D2_CHCR) & 0x100)
                    ;
            }
        }
    }
}
