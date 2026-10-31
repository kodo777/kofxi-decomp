#include "symbols.h"

/* obj_dispatchFlagHandlers 0x1847B0, 144 bytes */
void obj_dispatchFlagHandlers(int *obj, unsigned flags)
{
    int i;
    obj[0xf8 / 4] |= flags;
    for (i = 0; i < 32; i++) {
        if (flags & (1 << i))
            g_flagHandlers[i](obj, (unsigned short)i);
    }
}
