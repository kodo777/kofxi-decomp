/* NON-MATCHING best attempt: best 94.7%: tag stmt before ptr (*(int*)&g_1cc2490 = n*18 + 0x10000000; p = &g_1cc24a0[n*18]) fixes shift order and lui a3 const (92.6->94.7). Left: target schedules lw g_1cb0c60 before addiu %lo(g_1cc24a0); ours after. Tried n read before the sq clear (87.2%), no n local (same 94.7%) */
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
    *(int *)&g_1cc2490 = g_1cb0c60 * 18 + 0x10000000;
    p = (__int128 *)&g_1cc24a0[g_1cb0c60 * 18];
    *p = 0;
    *(int *)p = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1cc2490);
}
