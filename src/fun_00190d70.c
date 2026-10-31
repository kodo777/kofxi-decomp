#include "symbols.h"

/* FUN_00190d70 0x190D70, 96 bytes */
int FUN_00190d70(short a)
{
    int r = 0;
    if (a <= -1 && a >= -10) return 1;
    if (a < -10 && a >= -30) return 2;
    if (a < -30) r = 3;
    return r;
}
