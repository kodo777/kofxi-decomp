/* NON-MATCHING best attempt: best 88.9% (unchanged): parked retry 2026-11-27: opt_propagation off around the 88.9% source has no effect (still 88.9%, same diff; neighbours 0x152F20/0x153000 need it, this one does not); grouping out/margin per side (outTop,marginTop,outBottom,marginBottom,...) is worse; top/bottom pair then margins then left/right pair then margins 80.7%. Target store order is halfW,rangeX,halfH,outLeft=0,rangeY,outBottom,outTop=0,marginTop,marginBottom,outRight,marginLeft,marginRight; ours puts outBottom before rangeY and outRight before outLeft. Untried: locals for w/h/zero (short top=0,left=0), other pragmas (opt_common_subs off, schedule variants), permuter */
#include "symbols.h"

/* FUN_00152b10 0x152B10, 336 bytes */
int FUN_00152b10(void)
{
    if (g_stageId < 9) {
        unsigned short *p = (unsigned short *)stage_getParamSection(2);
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
