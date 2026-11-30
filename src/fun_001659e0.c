#include "symbols.h"

/* pad_markCommandMatched 0x1659E0, 64 bytes */
/* desc: Sets the matched bit in a motion command's 2-bit cache field and returns the field. */
int pad_markCommandMatched(int idx)
{
    int sh = (idx & 0xf) * 2;
    unsigned int *p = &g_9b47e0[idx >> 4];
    unsigned int v = *p | (2 << sh);

    *p = v;
    return (v >> sh) & 3;
}
