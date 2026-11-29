#include "symbols.h"

/* gfx_resetUiPacketPtr 0x301AC0, 32 bytes */
/* desc: Rewinds the quad queue's GS packet write pointer to the start of its buffer. */
void gfx_resetUiPacketPtr(int a)
{
    g_1cc2480 = g_1cc24a0;
}
