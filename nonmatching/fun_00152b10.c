/* NON-MATCHING best attempt: no new gain: marginRight short/ushort casts from w/outRight keep 89.1%; earlier outRight/rangeY statement swaps produce lower scores. */
/* NON-MATCHING best attempt: best 89.1%: parked retry 2026-12-16 (3 attempts, saved code unchanged). Tried and worse: #pragma opt_common_subs off 50.1% (w/h reloaded per use, +36 bytes); short locals left/top/bottom/right feeding out* and margins 74.1% (CW folds left+0x20 to li 0x20, so the target really reads the margins back from the out* globals, copy-propagated); outRight=w + marginRight moved after marginLeft (store order outLeft,outBottom,outTop,mTop,mBottom,mLeft,outRight,mRight) 72.7% (outLeft=0 hoisted to the top again). Remaining is only the order of outBottom/rangeY and the early outRight/marginRight chain. Untried: permuter, volatile on g_stage subsets is impossible (one struct), marginRight from (short)g_stage.w - 0x20 */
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
    g_stage.outLeft = 0;
    g_stage.outBottom = g_stage.h;
    g_stage.outTop = 0;
    g_stage.outRight = g_stage.w;
    g_stage.marginTop = g_stage.outTop;
    g_stage.marginBottom = g_stage.outBottom - 0x20;
    g_stage.marginLeft = g_stage.outLeft + 0x20;
    g_stage.marginRight = g_stage.outRight - 0x20;
    return 0;
}
