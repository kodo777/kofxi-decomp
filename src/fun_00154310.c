#include "symbols.h"
#include "camera.h"
/* separate views of g_cam.scrollX/scrollY/homeX/homeY: through g_cam CW reorders these stores (see cam_resetScroll) */

/* stage_loadMenuBg 0x154310, 224 bytes */
/* desc: loads a "MENU\%s" background as stage id 9 and resets the camera */
void stage_loadMenuBg(int arg)
{
    char buf[64];
    int h;
    unsigned short y;

    pool_resetSlots9eb900();
    file_resetSceneResources();
    gfx_setFadeColors(0, 0, 0);
    g_stageId = 9;
    g_9bda20 = 1;
    FUN_00152b10();
    y = g_stage.rangeY;
    g_cam.homeX = g_stage.rangeX - 320;
    g_cam.homeY = y - 240;
    (*(short *)&g_cam.scrollX) = 448;
    (*(short *)&g_cam.scrollY) = 224;
    g_92f348 = 0;
    g_9bd9c8 = 0;
    FUN_001297c8(buf, s_3dd148, arg, y);
    h = heap_allocFirstFit64(0x380000);
    g_1d31e50 = h;
    file_loadDataSync(buf, h);
    stage_parseModelData();
}
