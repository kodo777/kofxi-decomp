#include "symbols.h"

/* FUN_0031fea0 0x31FEA0, 112 bytes */
int FUN_0031fea0(int a)
{
    int r = 0;
    int tbl[16] = { 0, 9, 8, 7, 6, 2, 1, 15, 14, 13, 12, 11, 10, 4, 3, 5 };
    int i;
    for (i = 0; i < 16; i++) {
        if (a == tbl[i]) {
            r = i;
            break;
        }
    }
    return r;
}
