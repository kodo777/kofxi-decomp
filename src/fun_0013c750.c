#include "symbols.h"

extern int FUN_0013c790(int a);
extern int FUN_0013c800(int a);

/* FUN_0013c750 0x13C750, 64 bytes */
int FUN_0013c750(int a)
{
    if (FUN_0013c790(a) != 0) {
        return 1;
    }
    return FUN_0013c800(a) != 0;
}
