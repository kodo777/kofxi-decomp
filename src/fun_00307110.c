#include "symbols.h"

extern unsigned char g_9e9730;
extern void pause_setPage(void *a);

/* pause_openCommandList 0x307110, 96 bytes */
/* desc: Selects the current character's command list and switches to the command list page. */
void pause_openCommandList(void)
{
    int a;
    if (g_gameMode == 0xE) {
        a = 0;
    } else {
        a = g_9e9730;
    }
    pause_setCommandListPage(pause_getCommandListCharaId(a), 0xFF);
    pause_setPage((void *)pause_commandListPage);
    pause_commandListPage();
}
