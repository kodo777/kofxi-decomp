/* NON-MATCHING best attempt: best 89.1%: parked retry 2026-12-12 (b198 rule): swapping the zero stores (outLeft=0 before outBottom, outTop=0 after it, then outRight, margins) fixes the outLeft/outTop order (88.9->89.1). Remaining: ours stores outBottom (sh h, ready at the lhu) before rangeY (h-240, one addiu later) and hoists outRight + the marginRight chain (dsll32/dsra32/addiu, height 4) right after it; target keeps rangeY first and puts outRight/marginRight at the very end. So the remaining difference breaks rule 3 (height): the longer marginRight chain wins in ours but not in the target, suggesting the target's marginRight is not computed from w in the same block shape (or that chain is shorter there). Tried and worse: full target store order as source order 72.8% (rangeX then went before halfW); outRight moved after marginBottom with outLeft,outTop,outBottom 84.4% (outLeft=0 hoisted to the top). Untried: locals for w/h (short w = g_stage.w) feeding the margins, marginRight from a separate expression (w - 0x20 unsigned), opt_common_subs off, permuter */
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
