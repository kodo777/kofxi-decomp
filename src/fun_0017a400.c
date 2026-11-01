#include "symbols.h"

extern void FUN_0017a360(int);

/* FUN_0017a400 0x17A400, 48 bytes */
void FUN_0017a400(int a)
{
    if (a > 255) {
        a = 255;
    }
    FUN_0017a360(a << 24);
}

int func_0017A420(int *unused, int *p)
{
    return p[3] = p[2];
}
