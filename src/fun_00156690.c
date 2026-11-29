#include "symbols.h"

/* fx_opWaitOwnerFlag20 0x156690, 48 bytes */
/* desc: script op: yields (0x80) until the owner's +0x498 has bit 0x20, then advances 1 */
int fx_opWaitOwnerFlag20(int a0, char *a1)
{
    if (!(*(int *)(*(int *)(*(int *)(*(int *)(a1 + 0x5dc) + 0x1c) + 0x10) + 0x498) & 0x20)) {
        return 0x80;
    }
    return 1;
}
