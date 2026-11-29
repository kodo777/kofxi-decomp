#include "symbols.h"

extern unsigned char g_415c58;

/* com_getDifficulty 0x13E170, 48 bytes */
/* desc: Returns the computer difficulty value taken from the game options, clamped to 7. */
int com_getDifficulty(void)
{
    unsigned char v = g_415c58;
    if (v > 7) {
        v = 7;
        g_415c58 = 7;
    }
    return v;
}
