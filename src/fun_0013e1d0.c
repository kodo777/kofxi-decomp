#include "symbols.h"

extern unsigned char tbl_3dc870[];

/* FUN_0013e1d0 0x13E1D0, 48 bytes */
int FUN_0013e1d0(int a0, char *a1)
{
    int v = tbl_3dc870[*(unsigned char *)(a1 + 516)];
    if (v == 0) {
        v = 3;
    }
    return v;
}
