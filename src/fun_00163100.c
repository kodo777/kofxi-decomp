#include "symbols.h"

extern unsigned char D_361DF0[][4];
extern int FUN_0018e810(int);

/* FUN_00163100 0x163100, 80 bytes */
int FUN_00163100(int a, unsigned char b)
{
    unsigned char v = D_361DF0[a][b * 2];
    if (v != 0xff) {
        return FUN_0018e810(v) != 0;
    }
    return 1;
}
