#include "symbols.h"

extern char g_9b4830;
extern void side_setReady(void);
extern void cam_updateView(void);

/* scene_CntDemoBLoop 0x170C20, 80 bytes */
/* desc: loop step of scene_CntDemoB, waits for the director done flag */
void scene_CntDemoBLoop(int a)
{
    if (g_9b4830 != 0) {
        side_setReady();
        scene_change(scene_CntDemoBExit, a);
    }
    cam_updateView();
}
