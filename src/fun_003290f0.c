#include "symbols.h"

extern int g_1dcf058;
extern unsigned char g_1dcf060;
extern int director_isCtrlDone(int a, int b);

/* scene_GameOverDirectorLoop 0x3290F0, 176 bytes */
/* desc: Director state of scene_GameOver that starts the control script, waits for it to finish and sets the done flag. */
void scene_GameOverDirectorLoop(void)
{
    switch (g_1dcf058) {
    case 0:
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        director_createCtrlTask(0, 1, 0);
        g_1dcf058 = 1;
        break;
    case 1:
        if (director_isCtrlDone(0, 0) != 0) {
            g_1dcf058 = 48;
        }
        break;
    case 48:
        g_1dcf060 = 1;
        break;
    }
}
