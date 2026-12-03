#include "symbols.h"

extern int g_1d347a0; /* 0x1D347A0 */
extern char g_nodes307c60[]; /* 0x1D37890 */
extern int g_headB; /* 0x1D347BC */
extern char g_poolB[]; /* 0x1D347C0 */
extern char g_1d34cc0[]; /* 0x1D34CC0 */

/* stage_clearModelPools 0x307A90, 256 bytes */
/* desc: Zeroes the model list heads and clears the node and record pools before stage data is parsed. */
void stage_clearModelPools(void)
{
    g_1d347a0 = 0;
    g_nodeHead = 0;
    g_1d347a8 = 0;
    g_listHead2 = 0;
    g_listHead = 0;
    g_1d347b4 = 0;
    g_1d347b8 = 0;
    g_headB = 0;
    FUN_001272d8(g_nodes307c60, 0, 0x16080);
    FUN_001272d8(g_nodePool, 0, 0x1608);
    FUN_001272d8(g_recNodes, 0, 0x8E8);
    FUN_001272d8(g_listPool2, 0, 0x7D0);
    FUN_001272d8(g_listPool, 0, 0x280);
    FUN_001272d8(g_1d34cc0, 0, 0x280);
    FUN_001272d8(g_recNodesB, 0, 0x300);
    FUN_001272d8(g_poolB, 0, 0x200);
}
