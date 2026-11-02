#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_0013e200(int p);

/* fun_0013c470 0x13C470, 96 bytes */
int FUN_0013c470(int *a)
{
    if (FUN_0018a010(a[55]) == 0) {
        return 0;
    }
    if (a[143] & 0x800) {
        return 0;
    }
    return FUN_0013e200(1) != 0;
}
