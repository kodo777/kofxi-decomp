#include "symbols.h"

/* pause_flushCommandListRender 0x3122B0, 64 bytes */
/* desc: Called from the main loop to render the selected command list page if a redraw was requested. */
void pause_flushCommandListRender(void)
{
    if (g_1d4d930 != 0) {
        pause_renderCommandListPage(*(unsigned char *)&g_1d4d940, *(unsigned char *)&g_1d4d938);
        g_1d4d930 = 0;
    }
}
