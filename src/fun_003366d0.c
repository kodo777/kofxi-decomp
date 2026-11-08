#include "symbols.h"
extern unsigned short g_9bea26, g_9bea32;
extern void FUN_0014e3f0(int, int);

/* FUN_003366d0 0x3366D0, 240 bytes */
signed char FUN_003366d0(signed char idx, signed char cnt, signed char flags)
{
    unsigned short m = 0;
    if (flags & 1) m |= g_9bea26;
    if (flags & 2) m |= g_9bea32;
    if (m & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        idx++;
        if (m & 0x80) idx -= 2;
        if (idx < 0) idx = cnt - 1;
        else if (idx >= cnt) idx = 0;
    }
    return idx;
}
