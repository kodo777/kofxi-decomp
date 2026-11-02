#include "symbols.h"

/* result_resetState 0x1762F0, 64 bytes */
void result_resetState(void)
{
    mem_setWords(g_9ba240, 0, 0x50);
    g_9ba220 = 0;
    g_9ba230 = 0;
}
