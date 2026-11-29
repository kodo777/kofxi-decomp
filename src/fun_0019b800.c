#include "symbols.h"

/* gfx_setStringColor 0x19B800, 16 bytes */
/* desc: Stores the value that callers set to -1 just before drawing strings. */
void gfx_setStringColor(int a)
{
    g_9bd560 = a;
}
