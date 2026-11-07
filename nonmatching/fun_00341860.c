/* NON-MATCHING best attempt: best 99.7%: only addu operand order differs at 0x341878+ (target v0,v0,a1 i.e. (g_1dde900*192)+ptr with ptr loaded first; ours a1,v0). Uses __int128 stores for sq, q=g_1ddea48; q+=g_1dde900*192. Tried ptr+idx, idx+ptr, cast-array index, int+ptr */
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
