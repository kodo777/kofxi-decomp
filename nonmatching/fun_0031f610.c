/* NON-MATCHING best attempt: best 39.7%: scheduler hoists both lhu loads (g_stage.halfW, g_stage.h) and computes x before the stores in target, uses a1/a2/a3 temps; ours keeps source order with a0/a1. Tried plain, locals, volatile-cast, 4-arg callee proto (worse), early int locals. */
#include "symbols.h"
#include "camera.h"

extern void FUN_0031f4c0(void);
extern float g_9bdb24;

/* FUN_0031f610 0x31F610, 80 bytes */
void FUN_0031f610(void)
{
    int w = g_stage.halfW;
    int h = g_stage.h;
    g_cam.scrollX = w - 320;
    g_9bdb28 = 0;
    g_9bdb24 = 1.0f;
    g_cam.scrollY.v = h - 480;
    g_9bdb2a = 0;
    FUN_0031f4c0();
}
