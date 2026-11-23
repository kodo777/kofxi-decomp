/* NON-MATCHING best attempt: best 88.9%: margins written as copies of the out* members (marginTop = outTop; marginBottom = outBottom - 0x20; marginLeft = outLeft + 0x20; marginRight = outRight - 0x20) reproduce the target's move-zero/sign-extend pattern (75% -> 88.9%, same size), no volatile needed; remaining diff is store order of outRight vs rangeY/outBottom and t1/t0 vs a5/a4 regs. Source order halfW,halfH,rangeX,rangeY,outTop,outBottom,outLeft,outRight,margins is best; writing the stores in target order drops to 72.8%. A static inline setMargins(top,bottom,left,right) folded the zeros (worse). */
#include "symbols.h"

/* FUN_00152b10 0x152B10, 336 bytes */
int FUN_00152b10(void)
{
    if (g_stageId < 9) {
        unsigned short *p = (unsigned short *)FUN_00152ae0(2);
        g_stage.w = p[0];
        g_stage.h = p[1];
    } else {
        g_stage.w = 0x600;
        g_stage.h = 0x2C0;
    }
    if (g_stage.w <= 0) {
        g_stage.w = 0x5F6;
    }
    if (g_stage.h <= 0) {
        g_stage.h = 0x2C0;
    }
    g_stage.halfW = g_stage.w / 2;
    g_stage.halfH = g_stage.h / 2;
    g_stage.rangeX = g_stage.w / 2;
    g_stage.rangeY = g_stage.h - 0xF0;
    g_stage.outTop = 0;
    g_stage.outBottom = g_stage.h;
    g_stage.outLeft = 0;
    g_stage.outRight = g_stage.w;
    g_stage.marginTop = g_stage.outTop;
    g_stage.marginBottom = g_stage.outBottom - 0x20;
    g_stage.marginLeft = g_stage.outLeft + 0x20;
    g_stage.marginRight = g_stage.outRight - 0x20;
    return 0;
}
