#include "symbols.h"

int director_isCtrlDone(int a, int b);
void pause_open();

/* FUN_001917c0 0x1917C0, 256 bytes */
void FUN_001917c0(void *arg0)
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
            FUN_00193970();
        }
        g_1d4d918 |= 4;
        scene_GamePlayStartBgm(0);
        FUN_00155ca0(arg0);
        if (g_gameMode == 8) {
            g_9e95c8 = 0;
            if (g_1d11d40 == 0) {
                pause_open();
            }
        }
        break;
    }
}
