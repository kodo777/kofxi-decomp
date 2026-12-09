#include "symbols.h"

extern unsigned short g_1dcf370;
extern int g_9bd430[32];
extern void file_resetLoadStatus(void);
extern void file_createLoadBcccFileTask(int a0, int *out, int *a2);

/* scene_GamePlayLoadPackSlot5Step 0x32D0A0, 208 bytes */
/* desc: loads the language-specific packed file for GamePlay and installs it in pack slot 5, returning 1 when done */
int scene_GamePlayLoadPackSlot5Step(void)
{
    switch (g_1dcf370) {
    case 0:
        file_resetLoadStatus();
        file_createLoadBcccFileTask((int)g_fightPackPaths + g_settings.arcadeMode * 20, g_9bd430, &g_1dcf368);
        g_1dcf370 = g_1dcf370 + 1;
    case 1:
        if (file_getLoadStatus(0, 1) != -2) {
            file_setPackSlot(5, g_1dcf368);
            return 1;
        }
    default:
        return 0;
    }
}
