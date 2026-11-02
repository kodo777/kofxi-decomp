/* NON-MATCHING best attempt: 84.9%: sp frame/instr count match (buf[64]), only scheduling/reg alloc of the short stores (g_cam.scrollRangeX/20/3e/22) and a3/t0/a1 differ; tried locals, store reorder */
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
    y = g_92f10a;
    g_cam.scrollRangeX = g_92f108 - 320;
    g_cam.scrollX = 448;
    g_cam.scrollRangeY = y - 240;
    g_cam.scrollY.v = 224;
    g_92f348 = 0;
    g_9bd9c8 = 0;
    FUN_001297c8(buf, s_3dd148, arg, y);
    h = heap_allocFirstFit64(0x380000);
    g_1d31e50 = h;
    FUN_001a3db0(buf, h);
    FUN_00309710();
}
