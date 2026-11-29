#include "symbols.h"

extern char s_404650[];

/* pause_createOverlayTask 0x330330, 160 bytes */
/* desc: Creates the task named PAUSE. */
void pause_createOverlayTask(void)
{
    task_create(FUN_00330350, s_404650, 0, 0, 0);
}

void FUN_00330350(void)
{
    if (g_9e9738 == 0) {
        FUN_00155ca0();
    }
    if (g_gameMode == 8) {
        if (g_9e95c0 == 9) {
            FUN_00302db0();
        } else {
            FUN_00302d60();
        }
    } else {
        FUN_00302db0();
    }
}
