#include "symbols.h"

/* FUN_0018a1c0 0x18A1C0, 80 bytes */
unsigned char FUN_0018a1c0(void)
{
    unsigned char mask = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (g_sides[i].b0a == 2) {
            mask |= (1 << i);
        }
    }
    return mask;
}
