/* NON-MATCHING best attempt: best 86.8%: first loop now MATCHES with statements swapped (g_9b0be0[i].f22 = 0; then g_9b07e0[i] = &g_9b0be0[i];, plain index loop). Remaining only the tail: target keeps &g_92f7c0 in s0 across mem_setWords (sq s0 frame 0x20, sw zero,0(s0)/sw v1,4(s0)/sw s0 to g_92f7b8); ours (local Blk *b = &g_92f7c0 assigned after loops) is const-propagated to direct %lo(g_92f7c0) stores, frame 0x10. Early b assignment hoisted it before the loops (76.5%). Try next: b from a call/return value, volatile-free alias via a separate pointer global, b declared register/static, or Blk * returned by mem_setWords (b = mem_setWords(...)?) */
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
    b = &g_92f7c0;
    mem_setWords(b, 0, 0x20202);
    b->a = 0;
    b->b = 0x80808;
    g_92f7b8 = b;
    g_9b07d0 = 0;
}
