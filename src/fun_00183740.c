#include "symbols.h"

extern int FUN_00183570(int a, int b);
extern int FUN_00183600(int a, int b);
extern int FUN_00183690(int a, int b);

/* fun_00183740 0x183740, 112 bytes */
int FUN_00183740(int a, int b)
{
    if (FUN_00183570(a, b)) {
        return 1;
    }
    if (FUN_00183600(a, b)) {
        return 1;
    }
    return FUN_00183690(a, b) != 0;
}
