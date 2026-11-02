/* NON-MATCHING best attempt: 76.5% best: sizes equal (312). Remaining: reg alloc of first loop (target e=a1,p=a0,i=a2; ours e=a0,p=v1,i=a1) and s0 for &g_92f7c0 is materialized after loops in target, before in ours. Tried hand-unrolled, simple loops, int[256][2] for g_9affd0, register b, late b assignment */
#include "symbols.h"

/* task_initPool 0x155A10, 320 bytes */
void task_initPool(void)
{
    int i;
    Blk *b = &g_92f7c0;

    for (i = 0; i < 256; i++) {
        g_9b07e0[i] = &g_9b0be0[i];
        g_9b0be0[i].f22 = 0;
    }
    for (i = 0; i < 256; i++) {
        g_9affd0[i][0] = 0;
        g_9affd0[i][1] = 0;
    }
    mem_setWords(b, 0, 0x20202);
    b->a = 0;
    b->b = 0x80808;
    g_92f7b8 = b;
    g_9b07d0 = 0;
}
