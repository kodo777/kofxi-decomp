#include "symbols.h"
extern unsigned short g_9bea26, g_9bea32;
extern void FUN_0014e3f0(int, int);

/* menu_moveCursorLeftRight 0x3366D0, 240 bytes */
/* desc: Moves a wrapping cursor on left or right presses from the selected pads and plays the cursor sound. */
signed char menu_moveCursorLeftRight(signed char idx, signed char cnt, signed char flags)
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
