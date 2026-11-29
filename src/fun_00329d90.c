#include "symbols.h"

extern short g_1dcf2a8;
extern signed char g_1dcf2a0;
extern unsigned char g_9bdb10;
extern void side_resetByMode(int, int);
extern int director_isCtrlDone(int a, int b);
extern unsigned short pad_getSlotInput(int a, int b);

/* scene_HowToDirectorLoop 0x329D90, 560 bytes */
/* desc: Director state of the how-to scene that runs its control scripts, allows skipping by button and sets the done flag. */
void scene_HowToDirectorLoop(void)
{
    unsigned short pad = 0;
    int mode;

    switch (g_settings.b07) {
    case 0:
        mode = 6;
        break;
    case 1:
        mode = 6;
        break;
    case 2:
        mode = 6;
        break;
    default:
        mode = 6;
        break;
    }

    switch (g_1dcf2a8) {
    case 0:
        side_resetByMode(48, g_1dcf2a8);
        gfx_setFadeColors(0xffffff, 0xffffff, 0xffffff);
        director_resetSlots();
        director_createCtrlTask(mode, 1, 0);
        director_createCtrlTask(9, 1, 0);
        g_1dcf2a8 = 1;
        break;
    case 1:
        if (g_9bdb10 & 1) {
            pad |= pad_getSlotInput(0, 2);
        }
        if (g_9bdb10 & 2) {
            pad |= pad_getSlotInput(1, 2);
        }
        if (g_9bdb10 & 4) {
            pad |= pad_getSlotInput(2, 2);
        }
        if (g_9bdb10 & 8) {
            pad |= pad_getSlotInput(3, 2);
        }
        if (pad & 0x1f00) {
            g_1dcf2a8 = 32;
        }
        if (director_isCtrlDone(mode, 0) == 0) {
            break;
        }
        g_1dcf2a8 = 32;
    case 32:
        snd_startFade0();
        director_createCtrlTask(8, 1, 0);
        g_1dcf2a8 = 33;
        break;
    case 33:
        if (director_isCtrlDone(8, 0) == 0) {
            break;
        }
        g_1dcf2a8 = 48;
    case 48:
        gfx_setFadeColors(0, 0, 0);
        g_1dcf2a0 = 1;
        break;
    }
}
