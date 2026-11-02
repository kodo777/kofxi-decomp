#include "symbols.h"

/* side_setReady 0x1A0CC0, 48 bytes */
void side_setReady(void)
{
    g_9bdae0 &= 0xFC;
    g_9bdad8 |= 3;
}
