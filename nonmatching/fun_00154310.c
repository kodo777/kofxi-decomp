/* NON-MATCHING best attempt: best 85.5%: struct-pass retry (2 checks): non-volatile g_cam stores (85.5%), no y local (84.4%); the target hoists both g_stage loads above the first camera store, ours loads rangeY after. Same shape as 0x31F610 (camera base at 0x9BDB18 untested here) */
#include "symbols.h"
#include "camera.h"

/* FUN_00154310 0x154310, 224 bytes */
void FUN_00154310(int arg)
{
    char buf[64];
    int h;
    unsigned short y;

    FUN_001a4b00();
    FUN_0032c7d0();
    gfx_setFadeColors(0, 0, 0);
    g_92f340 = 9;
    g_9bda20 = 1;
    FUN_00152b10();
    y = g_stage.rangeY;
    g_cam.homeX = g_stage.rangeX - 320;
    *(short *)&g_cam.scrollX = 448;
    g_cam.homeY = y - 240;
    *(short *)&g_cam.scrollY.v = 224;
    g_92f348 = 0;
    g_9bd9c8 = 0;
    FUN_001297c8(buf, s_3dd148, arg, y);
    h = heap_allocFirstFit64(0x380000);
    g_1d31e50 = h;
    FUN_001a3db0(buf, h);
    FUN_00309710();
}
