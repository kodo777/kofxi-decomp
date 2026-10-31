#include "symbols.h"

/* FUN_00342ca0 0x342CA0, 96 bytes */
unsigned char FUN_00342ca0(unsigned char max, unsigned char cur, unsigned short buttons)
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
