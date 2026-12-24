/* NON-MATCHING best attempt: best 91.5% (size 2952 and frame 0x200 exact, 2 checks plus explain runs). FIXED: (1) visible(u,v,ow,oh,i,j) with r = 1 cleared by if/else-if and (i+1)*256, (j+1)*256 shared with the later tests, as in 0x318350; (2) no ue/ve variables: int ow,oh and (u + ow), (v + oh) written at every use makes both sums sq/lq temporaries as in the target and fixes the frame (187 -> 143 differing words in explain); (3) colours extracted first, then halved in place, gives all the sw slots (143 -> 127); (4) unsigned w,h gives srl for nx/ny (91.3 -> 91.5). LEFT: the target computes u+w and v+h right after loading u,v (block before the col2 test, slots 0x130/0x120, before ny 0x110); ours hoists them to the loop preheader, after ny (ny 0x130, sums 0x120/0x110); s0-s2 rotation (target nx s0, i*256 s1, j*256 s2); packet header temps and the store order at the loop end. NO HELP: early dead sums (u + ow or (u + ow) * 16) are removed before CSE; early sums kept in variables and used by the later tests while visible recomputes them turn back into sw variables (129 words). Not tried: unsigned ow/oh with int casts (edit made, never measured), BUMP macro and volatile reload of the packet pointer from 0x319010, colorsolve on this version (needs --size 2952, over 2 min). (2) likely applies to 0x318350, 0x319010, 0x316bb0 */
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

static inline int visible(int u, int v, int w, int h, unsigned int i, unsigned int j)
{
    int r = 1;

    if (u + w < (int)(i * 256) || u >= (int)((i + 1) * 256))
        r = 0;
    else if (v + h < (int)(j * 256) || v >= (int)((j + 1) * 256))
        r = 0;
    return r;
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
    int v, u;
    unsigned int i;
    int step;
    char *tex;
    int nx;
    unsigned int ny;
    int ow, oh;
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
    ow = o->w;
    oh = o->h;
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
            if (visible(u, v, ow, oh, i, j)) {
                int a0, c, a3;
                int sx0, sx1, sy0, sy1;

                loadTile(i, tex);
                a0 = (int)(i * 256) > u ? 0 : u - i * 256;
                c = (int)(j * 256) > v ? 0 : v - j * 256;
                a3 = (int)((i + 1) * 256) < u + ow ? 256 : u + ow - i * 256;
                if ((int)((j + 1) * 256) < v + oh) {
                    f = 0;
                    t2 = 256;
                } else {
                    t2 = v + oh - j * 256;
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
                d[4] = ((long)k << 35) | clutTag(i) |0x2000000000000000L;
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
