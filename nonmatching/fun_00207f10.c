/* NON-MATCHING best attempt: best 98.4%: only diff still sh v1,0x2e(sp) (dead r.d store) scheduled after sh a0,0x2a vs target after lw g_menuCtx. Parked retry 20261127 tried (no gain or worse): struct copy via cast *(struct R*)&g_39a380 (83.8%, base reg), extern struct R g_39a380 + r=g (91.8%, dead stores dropped), r.d=g_39a386 after v (93.3%, dead store dropped), short r[4] array (same 98.4), MenuCtx *p=g_menuCtx loaded before r[3] store (same), direct r.x=g without temporaries (same). Likely needs permuter or a scheduling pragma */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_002076c0 FUN_002076c0_shared_h
#define FUN_0020c180 FUN_0020c180_shared_h
#define gfx_flushUiQuads FUN_00303440_shared_h
#include "symbols.h"
#undef FUN_002076c0
#undef FUN_0020c180
#undef gfx_flushUiQuads
#include "../include/menuctx.h"

extern void FUN_00207cf0(void *, void *, int, int, int, int);
extern void FUN_0020c180(char *);
extern void FUN_0020c440(int, int);
extern void FUN_002076c0(void);
extern void gfx_flushUiQuads(void);
extern unsigned char g_39a360[];
extern char g_39a368[], g_39a370[], g_39a378[];
extern short g_39a380, g_39a382, g_39a384, g_39a386;
extern char *g_9eb7e8;

/* FUN_00207f10 0x207F10, 496 bytes */
void FUN_00207f10(void *a0)
{
    short r[4];
    MenuCtx *p;
    int i, n;
    int v;
    __int128 *q;
    r[0] = g_39a380;
    r[1] = g_39a382;
    r[2] = g_39a384;
    p = g_menuCtx;
    r[3] = g_39a386;
    v = p->f502 * 16 + 60;
    r[2] = v;
    r[3] = v;
    FUN_00207cf0(g_39a368, g_39a370, 0, 0, 0, 64);
    gfx_flushUiQuads();
    if (g_1c0a060 & 1)
        FUN_0020c180(g_9eb7e8);
    if (g_1dde818 != 0) {
        FUN_00207cf0(g_39a378, &r, 34, 34, 34, 128);
        FUN_002076c0();
    }
    if (g_1c0a068 != 0) {
        for (i = 0; i < 3; i++)
            FUN_0020c440(i, (g_39a360 + g_1dde818 * 3)[i]);
        q = g_1c0a488;
        *q = 0;
        n = g_1c0a480 - q;
        *(int *)q = n + 0x0FFFFFFF;
        g_1c0a488[n] = 0;
        *(int *)&g_1c0a488[n] = 0x70000000;
        FUN_0010cee0(0, n * 16, q);
        FUN_00102810(g_9be688, g_1c0a488);
    }
    g_1c0a060 = 0;
    g_1c0a068 = 0;
    g_1c0a480 = g_1c0a488 + 1;
    while (g_1000a000 & 0x100)
        ;
}
