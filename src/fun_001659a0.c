#include "symbols.h"

/* pad_markCommandChecked 0x1659A0, 64 bytes */
/* desc: Returns the 2-bit cache field of a motion command and sets its checked bit. */
int pad_markCommandChecked(int idx)
{
    int sh = (idx & 0xf) * 2;
    int r = (g_9b47e0[idx >> 4] >> sh) & 3;

    g_9b47e0[idx >> 4] |= 1 << sh;
    return r;
}
