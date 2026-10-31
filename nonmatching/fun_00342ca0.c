/* NON-MATCHING best attempt: 92.4%: only the 0x20 branch differs; ours duplicates andi a1,v1,0xff into the beql delay slot (88 vs 84 bytes). Tried if/else, ternary, int/unsigned m, ==/!= swaps. */
#include "symbols.h"

/* FUN_00342ca0 0x342CA0, 96 bytes */
unsigned char FUN_00342ca0(unsigned char max, unsigned char cur, unsigned short buttons)
{
    int v;
    if (buttons & 0x80) {
        v = cur;
        if (v == 0) {
            v = 0;
        } else {
            v = v - 1;
        }
        cur = v;
    } else if (buttons & 0x20) {
        unsigned int m = max - 1;
        v = cur;
        if (v != m) {
            m = v + 1;
        }
        cur = m;
    }
    return cur;
}
