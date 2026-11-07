#include "symbols.h"

extern void gameOpts_reset(void);
extern void FUN_00336ca0(void);
extern void FUN_00336d00(void);
extern void practice_resetOpts(void);
extern void FUN_00127120(void *dst, int src, int n);
extern void pool_freeBlockCoalesce(int p);
extern unsigned char g_9bec40[];
extern unsigned char g_4049e8[];
extern unsigned char g_9cb290[];

/* FUN_00336d50 0x336D50, 192 bytes */
void FUN_00336d50(void)
{
    int p;
    gameOpts_reset();
    FUN_00336ca0();
    FUN_00336d00();
    practice_resetOpts();
    FUN_001272d8(g_9bec90, 0, 0x4A);
    FUN_001272d8(g_9bec40, 0, 6);
    FUN_001272d8(g_9bec50, 0, 0x2A);
    g_9bec80 = 0;
    p = heap_allocFirstFit64(0x20000);
    FUN_001a3db0(g_4049e8, p);
    FUN_00127120(g_9cb290, p, 0x1CC24);
    pool_freeBlockCoalesce(p);
}
