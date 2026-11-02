#include "symbols.h"

extern int FUN_00142270(int obj);

/* FUN_00145460 0x145460, 80 bytes */
int FUN_00145460(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    *(unsigned short *)(FUN_00142270(obj) + a * 2 + 1030) = b;
    return 2;
}
