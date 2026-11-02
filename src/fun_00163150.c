#include "symbols.h"

extern unsigned char D_361DF0[][4];
extern void FUN_0018ea60(int);

/* FUN_00163150 0x163150, 80 bytes */
int FUN_00163150(int a, unsigned char b)
{
    unsigned char v = D_361DF0[a][b * 2];
    if (v != 0xff) {
        FUN_0018ea60(v);
        return 1;
    }
    return 0;
}
