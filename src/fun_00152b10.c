/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_00152b10 FUN_00152b10_shared_h
#define stage_getParamSection stage_getParamSection_shared_h
#define g_stageId g_stageId_shared_h
#include "symbols.h"
#undef FUN_00152b10
#undef stage_getParamSection
#undef g_stageId

int FUN_00152b10(void);
void *stage_getParamSection(unsigned char k);
extern char g_stageId;

/* FUN_00152b10 0x152B10, 336 bytes */
/* desc: Stage size from the stage parameters (section 2; 1536 x 704 for stages 9 and above or when zero): halves, parallax
 * range (w / 2, h - 240), the outcode bounds and the margins 32 inside them. */
int FUN_00152b10(void)
{
    unsigned short *p;
    int l8;
    int l4;
    int l0;

    if (g_stageId < 9) {
        p = stage_getParamSection(2);
        g_stage.w = *p++;
        g_stage.h = *p++;
    } else {
        g_stage.w = 1536;
        g_stage.h = 704;
    }
    if (g_stage.w <= 0) {
        g_stage.w = 1526;
    }
    if (g_stage.h <= 0) {
        g_stage.h = 704;
    }
    g_stage.halfW = g_stage.w / 2;
    g_stage.halfH = g_stage.h / 2;
    g_stage.rangeX = g_stage.w / 2;
    g_stage.rangeY = g_stage.h + -240;
    g_stage.outLeft = 0;
    g_stage.outRight = g_stage.w;
    g_stage.outTop = 0;
    g_stage.outBottom = g_stage.h;
    g_stage.marginTop = g_stage.outTop;
    g_stage.marginBottom = g_stage.outBottom - 32;
    g_stage.marginLeft = g_stage.outLeft + 32;
    g_stage.marginRight = g_stage.outRight - 32;
    return 0;
}
