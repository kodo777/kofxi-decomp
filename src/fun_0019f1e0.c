#include "symbols.h"

/* rand_nextTableFloat 0x19F1E0, 80 bytes */
/* desc: Returns the next float from a 256-entry table, wrapping the index at 255 back to 0. */
float rand_nextTableFloat(void)
{
    int i;
    if (g_9bd588 == 255) {
        g_9bd588 = 0;
    }
    i = g_9bd588;
    g_9bd588 = i + 1;
    return g_9bd5a0[i];
}
