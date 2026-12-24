/* NON-MATCHING best attempt: best 90.6% (3056 vs 3080 bytes, frame 0x1e0 vs 0x200): tiled 256x256 sprite draw, sibling of nonmatching 0x3177c0 (which it was adapted from) and matched 0x314e40. Got the colour extraction right with the two-step form (a = col>>24; ...; a = (a+1)>>1, unsigned r/g/b with (int) casts; 87.9->88.5) and the tile test via inline visible() taking both tile edges (88.5->90.6). Left: g/b still spill as sq (target sw); v - j*256 not hoisted to a stack slot; (i+1)*256 is strength-reduced to i*256+256 (target keeps s5+1 then sll 8; writing <<8 and swapping u/v declaration changed nothing); store order of g_70000190/g_700000c0 at loop end; registers follow. Not tried: colorsolve, pragmas */
#define FUN_001014c8 FUN_001014c8_symbols_h
#define g_1da4790 g_1da4790_symbols_h
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_001014c8
#undef g_1da4790
#undef g_1dc0370
extern int *g_1dc0370;
extern char *g_1da4790[];
void FUN_001017f0(void *li, void *image);   /* sceGsExecLoadImage (port: needs a declaration) */
int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */
void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);

typedef struct { char pad[0x18]; unsigned char type; char pad19[3]; unsigned short w; unsigned short h; char data[1]; } Hdr316b;
typedef struct {
    Hdr316b *hdr;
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
} O316b;

#define CEIL(d, c, e) { float t_ = (e); d = (int)t_; if ((float)c != t_) d++; }
#define GSY(y) ((int)((y) * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000)

static inline int visible(int u0, int u1, int v0, int v1, int x, int x2, int y, int y2)
{
    if (u1 < x || u0 >= x2)
        return 0;
    if (v1 < y || v0 >= y2)
        return 0;
    return 1;
}

/* FUN_00316bb0 0x316BB0, 3088 bytes */
void FUN_00316bb0(O316b *o)
{
    int x0, x1, y0, y1;
    unsigned int j;
    int f, t2;
    int a;
    unsigned int r, g, b;
    int k;
    Hdr316b *hdr = o->hdr;
    float cx = (float)o->cx;
    float cy = (float)o->cy;
    int w, h;
    int u, v;
    unsigned int i;
    int step;
    char *tex;
    int nx;
    unsigned int ny;
    int ue, ve;
    int type;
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
    v = o->v;
    u = o->u;
    ve = v + o->h;
    ue = u + o->w;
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
        for (i = 0; i < nx; i++, tex += step) {
            if (visible(u, ue, v, ve, i * 256, (i + 1) << 8, j * 256, (j + 1) << 8)) {
                int a0, c, a3;
                int sx0, sx1, sy0, sy1;

                if (tex != g_1da4790[0]) {
                    if (type != 2) {
                        FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, 256, 256);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, tex);
                        FUN_00101150(0, 0);
                    } else {
                        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, 256, 256);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, tex);
                        FUN_00101150(0, 0);
                    }
                    g_1da4790[0] = tex;
                    g_1da4790[1] = 0;
                    g_1da4790[2] = 0;
                    g_1da4790[3] = 0;
                }
                a0 = (int)(i * 256) > u ? 0 : u - i * 256;
                c = (int)(j * 256) > v ? 0 : v - j * 256;
                a3 = (int)((i + 1) << 8) < ue ? 256 : ue - i * 256;
                if ((int)((j + 1) << 8) < ve) {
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
                d[0] = 0x1000000000000004L;
                d[1] = 0xe;
                d[2] = 0;
                d[3] = 0x3f;
                if (type != 2)
                    d[4] = ((long)k << 35) | 0x2000000620213480L;
                else
                    d[4] = ((long)k << 35) | 0x2000000620013480L;
                d = (long *)g_1dc0370;
                d[5] = 6;
                d[6] = 0;
                d[7] = 0x14;
                d[8] = 5;
                d[9] = 8;
                d[10] = 0x60ab400000008001L;
                d[11] = 0x513513;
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
