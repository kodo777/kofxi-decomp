#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* menu_stepValueLeftRightSe 0x342C10, 144 bytes */
/* desc: Steps a clamped value down or up on left/right and plays the cursor sound when it changes. */
unsigned char menu_stepValueLeftRightSe(unsigned char count, unsigned char cur, unsigned short flags)
{
    unsigned char old = cur;
    if (flags & 0x80) {
        cur = (old == 0) ? 0 : old - 1;
    } else if (flags & 0x20) {
        cur = (old == count - 1) ? count - 1 : old + 1;
    }
    if (cur != old) {
        FUN_0014e3f0(0x125, 0);
    }
    return cur;
}
