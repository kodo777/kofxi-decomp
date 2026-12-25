/* NON-MATCHING best attempt: best 98.8% (2026-12-25: the 99.3% version compared the unsigned ue/ve with sltu where the target has slt; mipsdiff: 552 differences, the attempt loops past 2M instructions on 176 runs the original finishes. Now the tile test is an inline tileVisible() with int parameters and the a3 and ve > (j+1)*256 compares cast ue/ve to int: 8 slt / 2 sltu as in the target, but ue/ve spill as sw variables again (target: sq temps at 0x110/0x120). Every signed spelling tried loses the sq spills: int parameters of inline helpers for all four compares, an int copy in the loop body, int ue/ve from unsigned sums (all 98.82); the target looks like an unsigned-typed temporary compared signed, which C does not say directly). Earlier note, 99.3% (size/frame exact, confirmed by a second check): NEW: no ow/oh locals; ve = v + o->h; ue = u + o->w right after v = o->v; u = o->u (the o->w/o->h loads are CSE'd from the CEIL branches as in the target) with ue/ve used at every use (tile test written inline with vis = 1 / if / else-if, a3, the ve > (j+1)*256 test, t2 = ve - j*256): 98.0 -> 98.8%. unsigned ue/ve turns their spills from sw (0x180/0x190) into the target's sq temps at 0x110/0x120 and fixes every type/colour slot: 99.3%, LEFT: the four ue/ve compares become sltu (target slt, words 265 277 355 361) and the loop-end swap (addu s3,s3,s4 / addiu s1,s1,0x100 at 747-749). (int)ue casts at the compares give slt again but back to sw spills (98.8%); long ue/ve 94.4% (dsll32/dsrl32, dsubu); dead entry sums (ve = (v+oh)*16 unused) are removed before CSE, sums land in the preheader (95.7%). Spill kind seems to follow the value's type at its uses (int -> sw, unsigned -> sq). Not tried: char * / enum / register ue,ve, signed compare by another spelling (ue - i*256 < 0 is not the target), u/v load order (target loads v s7 first: v = o->v before ...), permuter on this version */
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

/* the value is computed before the pointer is bumped (as in FUN_00314e40) */
#define BUMP(n, x) (bp = g_1dc0370, g_1dc0370 = bp + (n), bp[n] = (x))

static inline int visible(int u, int v, int ue, int ve, unsigned int i, unsigned int j)
{
    int r = 1;

    if (ue < (int)(i * 256) || u >= (int)((i + 1) * 256))
        r = 0;
    else if (ve < (int)(j * 256) || v >= (int)((j + 1) * 256))
        r = 0;
    return r;
}

/* FUN_00316bb0 0x316BB0, 3088 bytes */
static inline int tileVisible(int ue, int u, int ve, int v, unsigned int i, unsigned int j)
{
    int vis = 1;
    if (ue < (int)(i * 256) || u >= (int)((i + 1) * 256))
        vis = 0;
    else if (ve < (int)(j * 256) || v >= (int)((j + 1) * 256))
        vis = 0;
    return vis;
}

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
    unsigned int w, h;
    int v, u;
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
    long *q;
    int *bp;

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
            if (tileVisible(ue, u, ve, v, i, j)) {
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
                a3 = (int)((i + 1) * 256) < (int)ue ? 256 : ue - i * 256;
                if ((int)ve > (int)((j + 1) * 256)) {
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
                g_1dc0370 = (int *)g_700000d0;
                d = (long *)g_1dc0370;
                d[0] = 0x1000000000000004L;
                d[1] = 0xe;
                d[2] = 0;
                d[3] = 0x3f;
                if (type != 2)
                    d[4] = ((long)k << 35) | 0x2000000620213480L;
                else
                    d[4] = ((long)k << 35) | 0x2000000620013480L;
                q = (long *)(*(int *volatile *)&g_1dc0370);
                q[5] = 6;
                q[6] = 0;
                q[7] = 0x14;
                q[8] = 5;
                q[9] = 8;
                q[10] = 0x60ab400000008001L;
                q[11] = 0x513513;
                BUMP(24, a0 * 16 + 8);
                g_1dc0370[1] = c * 16 + 8;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                BUMP(4, r);
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                BUMP(4, sx0 * 16 + 0x6c00);
                g_1dc0370[1] = g_9cb280 ? GSY(sy0) & ~15 : sy0 * 16 + 0x7100;
                g_1dc0370[2] = -0x57cd;
                g_1dc0370[3] = 0;
                BUMP(4, a3 * 16);
                g_1dc0370[1] = t2 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                BUMP(4, r);
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                BUMP(4, sx1 * 16 + 0x6c00);
                if (f)
                    g_1dc0370[1] = g_9cb280 ? GSY(sy1) : sy1 * 16 + 0x7100;
                else
                    g_1dc0370[1] = g_9cb280 ? GSY(sy1) & ~15 : sy1 * 16 + 0x7100;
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
        }
    }
}
