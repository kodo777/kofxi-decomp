#include "symbols.h"

extern int FUN_0018a8c0(int a, int b);

/* fun_0013e850 0x13E850, 96 bytes */
int FUN_0013e850(int arg0)
{
    int r;
    if ((FUN_0018a8c0(arg0, 0) & 0xFF) != 0xFF) {
        r = 1;
    } else {
        r = (FUN_0018a8c0(arg0, 1) & 0xFF) != 0xFF;
    }
    return r;
}
