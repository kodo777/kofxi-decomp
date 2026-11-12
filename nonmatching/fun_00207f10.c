/* NON-MATCHING best attempt: best 98.1%: only store order of sp2E (sh v1,0x2e) differs - target stores r[3] after r[2], ours hoists it; arrays/struct for the rect and unprototyped FUN_0010cee0() tried; remaining diffs are symbol naming and a4/a5=t0/t1 */
#include "symbols.h"
#include "../include/menuctx.h"

extern void FUN_00207cf0(void *, void *, int, int, int, int);
extern void FUN_0020c180(char *);
extern void FUN_0020c440(int, int);
extern void FUN_002076c0(void);
extern void FUN_00303440(void);
extern unsigned char g_39a360[];
extern char g_39a368[], g_39a370[], g_39a378[];
extern short g_39a380[4];
extern char *g_9eb7e8;

/* FUN_00207f10 0x207F10, 496 bytes */
void FUN_00207f10(void *a0)
{
    struct { short a, b, c, d; } r;
    int i, n;
    short v;
    __int128 *q;

    r.a = g_39a380[0];
    r.b = g_39a380[1];
    r.c = g_39a380[2];
    r.d = g_39a380[3];
    v = *((unsigned char *)g_menuCtx + 0x502) * 16 + 60;
    r.c = v;
    r.d = v;
    FUN_00207cf0(g_39a368, g_39a370, 0, 0, 0, 64);
    FUN_00303440();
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
