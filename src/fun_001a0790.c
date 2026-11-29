#include "symbols.h"

extern unsigned char g_9bdaa0;

/* side_saveEntryStates 0x1A0790, 224 bytes */
/* desc: copies each side's entry state byte to the saved copy */
void side_saveEntryStates(void)
{
    unsigned char i;
    for (i = 0; i < g_9bdaa0; i++) {
        g_9bdac0[i] = g_9bdab8[i];
    }
}
