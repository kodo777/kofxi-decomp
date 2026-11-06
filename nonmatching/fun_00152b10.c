/* NON-MATCHING best attempt: best 75.0%: branch layout (if g_stageId<9 call else consts) matches; needs g_stage.w/g_stage.h volatile (reloads) but then tail scheduling differs: target loads w(t1)/h(a3) with all luis hoisted, srl not sra, y=0 local with sign-extended +0x20; tried unsigned int/short locals, load order, chained assignment */
#include "symbols.h"

/* FUN_00152b10 0x152B10, 336 bytes */
int FUN_00152b10(void)
{
    unsigned int w, h;
    short y;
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
    w = g_stage.w;
    g_stage.rangeX = g_stage.halfW = w >> 1;
    h = g_stage.h;
    g_stage.halfH = h >> 1;
    g_stage.outLeft = 0;
    g_stage.rangeY = h - 0xF0;
    g_stage.outBottom = h;
    g_stage.outTop = 0;
    y = 0;
    g_stage.marginTop = y;
    g_stage.marginBottom = (short)h - 0x20;
    g_stage.outRight = w;
    g_stage.marginLeft = y + 0x20;
    g_stage.marginRight = (short)w - 0x20;
    return 0;
}
