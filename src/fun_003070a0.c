#include "symbols.h"

extern unsigned char g_9e9730;
extern void pause_setPage(void *a);

/* pause_openCommandListDirect 0x3070A0, 112 bytes */
/* desc: Creates the pause background task and then opens the command list page, for pauses that start on it. */
void pause_openCommandListDirect(void)
{
    int a;
    pause_createOverlayTask();
    if (g_gameMode == 0xE) {
        a = 0;
    } else {
        a = g_9e9730;
    }
    pause_setCommandListPage(pause_getCommandListCharaId(a), 0xFF);
    pause_setPage((void *)pause_commandListPage);
    pause_commandListPage();
}
