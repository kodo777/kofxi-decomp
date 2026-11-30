#include "symbols.h"

/* menu_stepValueLeftRight 0x342CA0, 96 bytes */
/* desc: Decrements or increments a value on left or right input, clamped to the range below the maximum. */
unsigned char menu_stepValueLeftRight(unsigned char max, unsigned char cur, unsigned short buttons)
{
    int new_var;
    int v;
    int m;
    if (buttons & 0x80) {
        v = cur;
        if (v == 0) {
            v = 0;
        } else {
            v = v - 1;
        }
        cur = v;
    } else if (buttons & 0x20) {
        new_var = max - 1;
        v = cur;
        if (v == new_var) {
            m = new_var;
        } else {
            m = v + 1;
        }
        cur = m;
    }
    return cur;
}
