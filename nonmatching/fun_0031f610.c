/* NON-MATCHING best attempt: best 39.7%: scheduler hoists both lhu loads (g_92f104, g_92f102) and computes x before the stores in target, uses a1/a2/a3 temps; ours keeps source order with a0/a1. Tried plain, locals, volatile-cast, 4-arg callee proto (worse), early int locals. */
#include "symbols.h"

extern void FUN_0031f4c0(void);
extern float g_9bdb24;
extern short g_9bdb28, g_9bdb2a;

/* FUN_0031f610 0x31F610, 80 bytes */
void FUN_0031f610(void)
{
    int w = g_92f104;
    int h = g_92f102;
    g_9bdb20 = w - 320;
    g_9bdb28 = 0;
    g_9bdb24 = 1.0f;
    g_9bdb22.v = h - 480;
    g_9bdb2a = 0;
    FUN_0031f4c0();
}
