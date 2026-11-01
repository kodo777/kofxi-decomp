#include "symbols.h"

/* FUN_0019f1e0 0x19F1E0, 80 bytes */
float FUN_0019f1e0(void)
{
    int i;
    if (g_9bd588 == 255) {
        g_9bd588 = 0;
    }
    i = g_9bd588;
    g_9bd588 = i + 1;
    return g_9bd5a0[i];
}
