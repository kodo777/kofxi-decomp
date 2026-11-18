/* NON-MATCHING best attempt: best 99.7%: only addu operand order at 0x3418b8 (target idxreg=idxreg+ptr, ptr in a1 loaded before idx). Opus parked retry also tried: (__int128*)g[idx*12+1] (extra insns), &g[idx*192+16] (folds +16, ptr first), (__int128*)g+idx*12 temp and int q=idx*192; q+=(int)g (both load idx first, ptr reg first). Not tried: struct-of-192 typed global, register keyword, permuter with stmt reordering */
#include "symbols.h"

/* FUN_00341860 0x341860, 176 bytes */
void FUN_00341860(void)
{
    char *p;
    char *q;

    *(__int128 *)g_1ddea48 = 0;
    *(int *)g_1ddea48 = g_1dde900 * 12 + 0x10000000;
    q = g_1ddea48;
    q = g_1dde900 * 192 + q;
    *(__int128 *)(q + 16) = 0;
    *(int *)(q + 16) = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1ddea48);
    while (g_1000a000 & 0x100) {
    }
    FUN_00341170();
}
