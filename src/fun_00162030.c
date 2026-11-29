#include "symbols.h"

extern unsigned char *aft_getWork();

/* aft_requestStop 0x162030, 64 bytes */
/* desc: Sets bit 1 in the afterimage work's flag byte, as used by the stop-afterimage command. */
int aft_requestStop(void)
{
    unsigned char *p = aft_getWork();
    if (p != 0) {
        p[16] |= 1;
    }
    return 0;
}
