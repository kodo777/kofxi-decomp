/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_drawMesTextUpperPageCallback FUN_0031c9d0_shared_h
#define g_9bd500 g_9bd500_shared_h
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_1da4794 g_1da4794_shared_h
#define g_1da4798 g_1da4798_shared_h
#define g_1da479c g_1da479c_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_70000190 g_70000190_shared_h
#define g_1da4780 g_1da4780_shared_h
#define g_1da4790 g_1da4790_shared_h
#define g_70000000 g_70000000_shared_h
#define g_70000060 g_70000060_shared_h
#define g_9cb280 g_9cb280_shared_h
#define FUN_001014c8 FUN_001014c8_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#include "symbols.h"
#include "ee_hw.h"
#undef gfx_drawMesTextUpperPageCallback
#undef g_9bd500
#undef g_1dc0370
#undef g_9be688
#undef g_1da4794
#undef g_1da4798
#undef g_1da479c
#undef g_700000c0
#undef g_700000d0
#undef g_70000190
#undef g_1da4780
#undef g_1da4790
#undef g_70000000
#undef g_70000060
#undef g_9cb280
#undef FUN_001014c8
#undef FUN_00102810
#undef FUN_0010cee0

#define s128_1A0F90 __int128
typedef struct {
    unsigned short c;
    short x;
    short y;
    short k6;
    float s;
} C31c9d0;
typedef struct {
    signed char q[0xC];
    int x;
    int y;
    signed char q2[0x1C];
    short size;
    signed char q3[0xA];
    C31c9d0 c[1];
} L31c9d0;
typedef struct {
    signed char q[0x10];
    L31c9d0 *l;
} W31c9d0;
typedef struct {
    int k0;
    int k4;
    int pal;
    int px;
} F31c9d0;
typedef struct {
    F31c9d0 *f;
    unsigned int n;
    W31c9d0 *w;
} P31c9d0;
typedef struct {
    short u;
    short v;
    short k4;
} U31c9d0;
typedef struct {
    signed char q[0xC];
    U31c9d0 *u;
} D31c9d0;
extern D31c9d0 g_9bd500;
extern int *g_1dc0370;
extern int g_9be688;
extern int g_1da4794;
extern int g_1da4798;
extern int g_1da479c;
extern int g_700000c0[];
extern int g_700000d0[];
extern int g_70000190[];
extern signed char *g_1da4780;
extern signed char *g_1da4790;
extern signed char g_70000000[];
extern signed char g_70000060[];
extern volatile unsigned char g_9cb280;
void FUN_00101150(int, int);
void FUN_001014c8(void *, short, int, int, int, int, short, short);
void FUN_001017f0(void *, void *);
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void gfx_drawMesTextUpperPageCallback(P31c9d0 *);

/* gfx_drawMesTextUpperPageCallback 0x31C9D0, 1488 bytes */
/* desc: Draw-queue callback that draws the message glyphs, or the parts of them, that lie in the upper 512 rows of the font
 * texture. */
void gfx_drawMesTextUpperPageCallback(P31c9d0 *p)
{
    signed char *pal;
    F31c9d0 *f;
    unsigned short q;
    int size;
    unsigned int i;
    L31c9d0 *l;
    int v0;
    signed char *px;
    int u0;
    int x1;
    int x;
    U31c9d0 *u;
    D31c9d0 *d;
    int y;
    int sz;
    unsigned int u1;
    C31c9d0 *c;
    int v1;
    int y1;
    d = &g_9bd500;
    l = p->w->l;
    f = p->f;
    px = (signed char *)f + f->px;
    pal = (signed char *)f + f->pal;
    if (pal != g_1da4780) {
        FUN_001014c8(g_70000000, 0x3E80, 1, 2, 0, 0, 8, 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000000, pal);
        FUN_00101150(0, 0);
        g_1da4780 = pal;
    }
    if (px != g_1da4790) {
        FUN_001014c8(g_70000060, 0x3480, 16, 0x14, 0, 0, 0x400, 0x200);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, px);
        FUN_00101150(0, 0);
        g_1da4790 = px;
        g_1da4794 = 0;
        g_1da4798 = 0;
        g_1da479c = 0;
    }
    for (i = 0; i < p->n; i++) {
        q = l->c[i].c;
        u = d->u;
        u += q;
        x = l->c[i].x + (short)(l->x >> 16);
        size = l->size;
        sz = size * l->c[i].s;
        y = l->c[i].y + (short)(l->y >> 16);
        x1 = x + sz;
        if (g_9cb280) {
            y = y * 448 / 480;
        } else {
            y -= 16;
        }
        y1 = y + sz;
        u0 = u->u;
        u1 = u0 + (short)size;
        v0 = u->v;
        v1 = v0 + (short)size;
        if (v0 < 512) {
            if (v1 > 512) {
                y1 -= v1 - 512;
                v1 = 512;
            }
            g_1dc0370 = g_700000d0;
            ((unsigned long *)g_1dc0370)[0] = (unsigned long)4 | (unsigned long)0x10000000 << 32;
            ((unsigned long *)g_1dc0370)[1] = 0xE;
            ((unsigned long *)g_1dc0370)[2] = 0;
            ((unsigned long *)g_1dc0370)[3] = 0x3F;
            ((unsigned long *)g_1dc0370)[4] = (unsigned long)0x3480 | (unsigned long)16 << 14 | (unsigned long)0x14 << 20 | (unsigned long)10 << 26 | (unsigned long)9 << 30 |
                                     (unsigned long)1 << 34 | (unsigned long)1 << 35 | (unsigned long)0x3E80 << 37 | (unsigned long)2 << 51 | (unsigned long)0 << 55 |
                                     (unsigned long)0 << 56 | (unsigned long)1 << 61;
            ((unsigned long *)g_1dc0370)[5] = 6;
            ((unsigned long *)g_1dc0370)[6] = 0;
            ((unsigned long *)g_1dc0370)[7] = 0x14;
            ((unsigned long *)g_1dc0370)[8] = 5;
            ((unsigned long *)g_1dc0370)[9] = 8;
            ((unsigned long *)g_1dc0370)[10] = (unsigned long)0x8001 | (unsigned long)0x60AB4000 << 32;
            ((unsigned long *)g_1dc0370)[11] = 0x513513;
            g_1dc0370 += 24;
            g_1dc0370[0] = u0 * 16 + 8;
            g_1dc0370[1] = v0 * 16 + 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = 0x80;
            g_1dc0370[1] = 0x80;
            g_1dc0370[2] = 0x80;
            g_1dc0370[3] = 0x80;
            g_1dc0370 += 4;
            g_1dc0370[0] = x * 16 + 0x6C00;
            g_1dc0370[1] = y * 16 + 0x7200;
            g_1dc0370[2] = -0x57CD;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = u1 * 16;
            g_1dc0370[1] = v1 * 16;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = 0x80;
            g_1dc0370[1] = 0x80;
            g_1dc0370[2] = 0x80;
            g_1dc0370[3] = 0x80;
            g_1dc0370 += 4;
            g_1dc0370[0] = x1 * 16 + 0x6C00;
            g_1dc0370[1] = y1 * 16 + 0x7200;
            g_1dc0370[2] = -0x57CD;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            *(s128_1A0F90 *)g_700000c0 = 0;
            g_700000c0[0] = 0x1000000C;
            *(s128_1A0F90 *)g_70000190 = 0;
            g_70000190[0] = 0x70000000;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, g_700000c0);
            while (EE_HW_R32(D2_CHCR) & 0x100)
                ;
        }
    }
}
