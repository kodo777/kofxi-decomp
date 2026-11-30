#include "symbols.h"

extern void FUN_0014e3f0(int, int);
extern unsigned short g_9bea26;
extern unsigned short g_9bea32;

/* menu_moveCursorUpDown 0x3365E0, 240 bytes */
/* desc: Moves a wrapping cursor on up or down presses from the selected pads and plays the cursor sound. */
signed char menu_moveCursorUpDown(signed char a, signed char b, signed char c)
{
    unsigned short m = 0;
    if (c & 1) {
        m |= g_9bea26;
    }
    if (c & 2) {
        m |= g_9bea32;
    }
    if (m & 0x50) {
        FUN_0014e3f0(0x125, 0);
        a++;
        if (m & 0x10) {
            a -= 2;
        }
        if (a < 0) {
            a = b - 1;
        } else if (a >= b) {
            a = 0;
        }
    }
    return a;
}
