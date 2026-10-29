#include "symbols.h"

/* FUN_00156000 0x156000, 64 bytes */
Ent *FUN_00156000(void)
{
    if (g_9b07d0 < 256)
        return g_9b07e0[g_9b07d0++];
    return 0;
}
