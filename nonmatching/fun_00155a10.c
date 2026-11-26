/* NON-MATCHING best attempt: best 88.0%: b = (Blk *)mem_setWords(&g_92f7c0, 0, 0x20202) (return value) beats b = &g_92f7c0 (86.8): loops match, tail uses v0 instead of s0 (frame 0x10 vs 0x20). #pragma opt_propagation off around the whole function gives the exact s0 tail (lui/addiu s0 before the call, sw via s0) but breaks both loops (index reg form); the same pragma on a static inline helper holding the tail is ignored (const-propagated again). opt_reverseloops on breaks the first loop. Try next: opt_propagation off with loops rewritten (pointer loops) to match under it, or a non-inline-able tail structure that keeps b live across the call (b used after via a second var) */
#include "symbols.h"

/* task_initPool 0x155A10, 320 bytes */
void task_initPool(void)
{
    int i;
    Blk *b;

    for (i = 0; i < 256; i++) {
        g_9b0be0[i].f22 = 0;
        g_9b07e0[i] = &g_9b0be0[i];
    }
    for (i = 0; i < 256; i++) {
        g_9affd0[i][0] = 0;
        g_9affd0[i][1] = 0;
    }
    b = (Blk *)mem_setWords(&g_92f7c0, 0, 0x20202);
    b->a = 0;
    b->b = 0x80808;
    g_92f7b8 = b;
    g_9b07d0 = 0;
}
