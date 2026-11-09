/* NON-MATCHING best attempt: best 93.1%: loop matches; tail differs only in scheduling/reg alloc: target keeps lui 0x1000 const in a3 and addiu of g_1cc24a0 into a1 early, stores g_1cc2490 before sq; ours merges. Tried n local, char* arith, GsQ*18 index, pointer-cast const */
#include "symbols.h"

extern __int128 g_1cc2490;
extern unsigned g_1cb0c58;
extern int g_1cb0c60;
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_003020a0 0x3020A0, 304 bytes */
void FUN_003020a0(void)
{
    unsigned i;
    int n;
    __int128 *p;
    for (i = 0; i < g_1cb0c58; i++) {
        FUN_0010cee0(0);
        FUN_001017f0(g_1cc2180 + i * 0x60, (void *)g_1cb0cb0[i]);
        FUN_00101150(0, 0);
        FUN_001017f0(g_1cc1e80 + i * 0x60, (void *)g_1cb0ce0[i]);
        FUN_00101150(0, 0);
    }
    g_1cc2490 = 0;
    n = g_1cb0c60;
    p = (__int128 *)((char *)g_1cc24a0 + n * 0x120);
    *(int *)&g_1cc2490 = (int)((char *)0x10000000 + n * 0x12);
    *p = 0;
    *(int *)p = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1cc2490);
}
