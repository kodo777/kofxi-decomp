#include "symbols.h"

extern signed char g_9bcf28;
int director_isCtrlDone(int a, int b);

/* scene_Id30AFadeLoop 0x193C50, 192 bytes */
/* desc: State of the scene 0x30A load task that waits on the fade and request, then sets the scene's ready flag. */
void scene_Id30AFadeLoop(void)
{
    switch (g_9bcf28) {
    case 0:
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        director_createCtrlTask(0, 1, 0);
        g_9bcf28 = 1;
        break;
    case 1:
        if (director_isCtrlDone(0, 0) != 0) {
            gfx_setFadeColors(0, 0, 0);
            director_killAllTasks();
            g_9bcf28 = 0x30;
    case 0x30:
            g_9bcf20 = 1;
        }
        break;
    }
}
