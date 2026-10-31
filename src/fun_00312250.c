#include "symbols.h"

/* FUN_00312250 0x312250, 80 bytes */
void FUN_00312250(int a, int b)
{
    if ((b & 0xff) == 0xff) {
        if (g_1d4d940 == (a & 0xff))
            b = (unsigned char)g_1d4d938;
        else
            b = 0;
    }
    g_1d4d940 = a & 0xff;
    g_1d4d938 = b & 0xff;
}
