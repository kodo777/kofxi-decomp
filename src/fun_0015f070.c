#include "symbols.h"

/* actor_setFlag276Bit40 0x15F070, 48 bytes */
/* desc: Sets bit 0x40 of halfword 7 of the block at actor+0x268 when asked, otherwise masks the halfword to that bit. */
int actor_setFlag276Bit40(unsigned short *p, int flag)
{
    if (flag) {
        p[7] = p[7] | 0x40;
    } else {
        p[7] = p[7] & 0x40;
    }
    return 0;
}
