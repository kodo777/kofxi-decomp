/* NON-MATCHING best attempt: best 97.7%: moving the g_1d50990 store before g_1d50980/988 in source fixed the scheduling (69.6->97.7). Left: call args lui a1 (g_1d509c0) before a0 (s_403770), and the a2/a3 swap (target keeps &g_1d509c0 in a3, loaded values in a2). Writing base+off as off+base changed nothing. Next to try: arg types/casts on the call (void* vs (int)), register allocation (permuter) */
#include "symbols.h"

/* FUN_00311a40 0x311A40, 160 bytes */
void FUN_00311a40(void)
{
    file_loadDataSync(s_403770, (int)g_1d509c0);
    g_1d4d940 = 0;
    g_1d4d938 = 0;
    g_1d4d930 = 0;
    g_1d4d928 = g_1d509c0[0];
    g_1d4d920 = g_1d509c4;
    g_1d50990 = (int *)((char *)g_1d509c0 + g_1d509c8);
    g_1d50980 = g_1d509d0;
    g_1d50988 = g_1d50a10;
}
