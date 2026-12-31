/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_9cb280 g_9cb280_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
#undef g_9be688
#undef g_700000c0
#undef g_700000d0
#undef g_9cb280
#undef FUN_00102810
#undef FUN_0010cee0

#define s128_1A0F90 __int128
typedef struct {
    float x;
    float y;
    float z;
    unsigned int col;
} E314180;
typedef struct {
    unsigned int n;
    E314180 e[1];
} P314180;
extern int *g_1dc0370;
extern int g_9be688;
extern int g_700000c0[];
extern int g_700000d0[];
extern volatile unsigned char g_9cb280;
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void gfx_drawPolygonCallback(P314180 *);

/* gfx_drawPolygonCallback 0x314180, 688 bytes */
/* desc: Draw-queue callback that sends an entry's coloured vertices to the GS as an untextured primitive. */
void gfx_drawPolygonCallback(P314180 *p)
{
    unsigned int i;
    E314180 *e;
    unsigned int c;
    int a;
    int n;
    int r;
    int g;
    int b;
    e = p->e;
    g_1dc0370 = g_700000d0;
    ((unsigned long *)g_1dc0370)[0] = (unsigned long)(p->n >> 2) | ((unsigned long)0x8000 | (unsigned long)0x80264000 << 32);
    ((unsigned long *)g_1dc0370)[1] = 0x51515151;
    g_1dc0370 += 4;
    for (i = 0; i < p->n; i++) {
        c = e->col;
        r = (int)(c & 0xFF0000) >> 16;
        g = (int)(c & 0xFF00) >> 8;
        b = c & 0xFF;
        a = (int)(((c & 0xFF000000) >> 24) + 1) / 2;
        g_1dc0370[0] = r;
        g_1dc0370[1] = g;
        g_1dc0370[2] = b;
        g_1dc0370[3] = a;
        g_1dc0370 += 4;
        g_1dc0370[0] = (int)e->x * 16 + 0x6C00;
        g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)((int)e->y * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                   : (int)e->y * 16 + 0x7100;
        g_1dc0370[2] = -0x57CD;
        g_1dc0370[3] = 0;
        g_1dc0370 += 4;
        e++;
    }
    n = p->n * 2 + 1;
    *(s128_1A0F90 *)g_700000c0 = 0;
    g_700000c0[0] = n + 0x10000000;
    *(s128_1A0F90 *)&g_700000d0[n * 4] = 0;
    g_700000d0[n * 4] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
