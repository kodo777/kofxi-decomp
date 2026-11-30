#include "symbols.h"

extern unsigned short g_1dcf370;
extern int g_9bd430[32];
extern void file_resetLoadStatus(void);
extern void file_createLoadBcccFileTask(int a0, int *out, int *a2);

/* FUN_0032d0a0 0x32D0A0, 208 bytes */
int FUN_0032d0a0(void)
{
    switch (g_1dcf370) {
    case 0:
        file_resetLoadStatus();
        file_createLoadBcccFileTask((int)g_3d1820 + g_settings.opt0 * 20, g_9bd430, &g_1dcf368);
        g_1dcf370 = g_1dcf370 + 1;
    case 1:
        if (FUN_00198080(0, 1) != -2) {
            file_setPackSlot(5, g_1dcf368);
            return 1;
        }
    default:
        return 0;
    }
}
