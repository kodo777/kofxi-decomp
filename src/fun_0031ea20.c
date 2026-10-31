#include "symbols.h"

/* FUN_0031ea20 0x31EA20, 80 bytes */
int FUN_0031ea20(char c)
{
    int i = 0;
    char *p = s_3d0950;

    do {
        if (c == *p++)
            return i;
        i = (unsigned short)(i + 1);
    } while (i < 64);
    return 0;
}
