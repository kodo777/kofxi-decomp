#include "symbols.h"

int director_isCtrlDone(int a, int b);
void pause_open();

/* scene_GamePlayStartCtrlTask 0x1917C0, 256 bytes */
/* desc: Runs the opening director control, then starts the battle BGM, ends itself and opens the pause menu in game mode 8. */
void scene_GamePlayStartCtrlTask(void *arg0)
{
    unsigned char *p = *(unsigned char **)((char *)arg0 + 16);

    switch (p[1]) {
    case 0:
        director_createCtrlTask(0, 1, 2);
        p[1] = 1;
    case 1:
        if (director_isCtrlDone(0, 2) == 0) {
            return;
        }
        p[1] = 0x30;
    case 0x30:
        if (g_sceneId == 0x102) {
            hud_createAttractDemoCtrl();
        }
        g_1d4d918 |= 4;
        scene_GamePlayStartBgm(0);
        task_destroy(arg0);
        if (g_gameMode == 8) {
            g_9e95c8 = 0;
            if (g_1d11d40 == 0) {
                pause_open();
            }
        }
        break;
    }
}
