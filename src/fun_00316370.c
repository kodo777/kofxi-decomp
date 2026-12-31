#define FUN_001014c8 FUN_001014c8_symbols_h
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_001014c8
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here: the target keeps using the pointer it just stored */
void FUN_001017f0(void *li, void *image);   /* sceGsExecLoadImage (port: needs a declaration) */
int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */

void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);
int gfx_texSizeLog2(int a);

typedef struct { char pad[0x1c]; unsigned short w; unsigned short h; unsigned short data[1]; } Hdr316;
typedef struct {
    Hdr316 *hdr;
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
} O316;

#define CEIL(d, e) { float t_ = (e); d = (int)t_; if ((float)d != t_) d++; }

/* desc: Draw-queue callback that uploads the entry's palette and 8-bit texture when they changed and draws the sprite. */
void gfx_drawSpriteEntryPalettedCallback(void *arg)
{
    int h, w;
    int x0, x1, y0, y1;
    O316 *o = (O316 *)arg;
    int u0, u1, v0, v1;
    int k;
    unsigned int r, g, b;
    int a;
    Hdr316 *hdr = o->hdr;
    float cx = (float)o->cx;
    float cy = (float)o->cy;
    int ca;
    long *d;
    long *q;
    int *t;

    w = hdr->w;
    h = hdr->h;
    if (!(o->flags & 1)) {
        x0 = (int)(cx - (float)o->x * o->sx);
        CEIL(x1, cx + (float)(o->w - o->x) * o->sx);
    } else {
        x1 = (int)(cx - (float)o->x * o->sx);
        CEIL(x0, cx + (float)(o->w - o->x) * o->sx);
    }
    if (!(o->flags & 2)) {
        y0 = (int)(cy - (float)o->y * o->sy);
        CEIL(y1, cy + (float)(o->h - o->y) * o->sy);
    } else {
        y1 = (int)(cy + (float)o->y * o->sy);
        CEIL(y0, cy - (float)(o->h - o->y) * o->sy);
    }
    k = 0;
    u0 = o->u * 16 + 8;
    u1 = (o->u + o->w) * 16;
    v0 = o->v * 16 + 8;
    v1 = (o->v + o->h) * 16;
    a = (int)(((unsigned)(o->col & 0xff000000) >> 24) + 1) >> 1;
    r = (((o->col & 0xff0000) >> 16) + 1) >> 1;
    g = (((o->col & 0xff00) >> 8) + 1) >> 1;
    b = ((o->col & 0xff) + 1) >> 1;
    if (o->col2 & 0xffffff) {
        k = 3;
        ca = (o->col2 & 0xff0000) >> 16;
        a += ca >> 1;
    }
    if (o->clut != (char *)g_1da4780) {
        FUN_001014c8(g_70000000, 0x3e80, 1, 2, 0, 0, 16, 16);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000000, o->clut);
        FUN_00101150(0, 0);
        g_1da4780 = (int)o->clut;
    }
    if (hdr->data != g_1da4790) {
        FUN_001014c8(g_70000060, 0x3480, 4, 0x13, 0, 0, w, h);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, hdr->data);
        FUN_00101150(0, 0);
        g_1da4790 = hdr->data;
    }
    g_1dc0370 = (int *)g_700000d0;
    d = (long *)g_1dc0370;
    d[0] = 0x1000000000000004L;
    d[1] = 0xe;
    d[2] = 0;
    d[3] = 0x3f;
    q = (long *)(*(int *volatile *)&g_1dc0370 + 8);
    g_1dc0370 = (int *)q;
    *q = ((long)k << 35) | (((long)gfx_texSizeLog2(w) << 26) | 0x1313480 | ((long)gfx_texSizeLog2(h) << 30) | 0x400000000L) | 0x2017d00000000000L;
    q[1] = 6;
    q[2] = 0;
    q[3] = 0x14;
    q[4] = 5;
    q[5] = 8;
    q[6] = 0x60ab400000008001L;
    q[7] = 0x513513;
    t = g_1dc0370;
    g_1dc0370 = t + 16;
    t[16] = u0;
    g_1dc0370[1] = v0;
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
    t[4] = x0 * 16 + 0x6c00;
    g_1dc0370[1] = g_9cb280 ? ((int)(y0 * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000) & ~15 : y0 * 16 + 0x7100;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = u1;
    g_1dc0370[1] = v1;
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
    t[4] = x1 * 16 + 0x6c00;
    g_1dc0370[1] = g_9cb280 ? (int)(y1 * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000 : y1 * 16 + 0x7100;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
