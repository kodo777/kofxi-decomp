#include "symbols.h"
#include "camera.h"
/* separate views of g_cam.scrollX/scrollY/homeX/homeY: through g_cam CW reorders these stores (see cam_resetScroll) */
extern short g_9bdb20, g_9bdb22, g_9bdb3c, g_9bdb3e;

/* FUN_00154310 0x154310, 224 bytes */
void FUN_00154310(int arg)
{
    char buf[64];
    int h;
    unsigned short y;

    FUN_001a4b00();
    FUN_0032c7d0();
    gfx_setFadeColors(0, 0, 0);
    g_stageId = 9;
    g_9bda20 = 1;
    FUN_00152b10();
    y = g_stage.rangeY;
    g_9bdb3c = g_stage.rangeX - 320;
    g_9bdb3e = y - 240;
    g_9bdb20 = 448;
    g_9bdb22 = 224;
    g_92f348 = 0;
    g_9bd9c8 = 0;
    FUN_001297c8(buf, s_3dd148, arg, y);
    h = heap_allocFirstFit64(0x380000);
    g_1d31e50 = h;
    FUN_001a3db0(buf, h);
    FUN_00309710();
}
