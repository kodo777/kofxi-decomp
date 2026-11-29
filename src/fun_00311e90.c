#include "symbols.h"

/* pause_resetCommandListPacket 0x311E90, 32 bytes */
/* desc: Resets the command list packet write pointer to the start of its buffer. */
void pause_resetCommandListPacket(void)
{
    g_1d4d950 = g_1d4d970;
}
