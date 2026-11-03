#include "symbols.h"

extern void FUN_0013f450(int a, char *p);

/* FUN_00141830 0x141830, 128 bytes */
int FUN_00141830(int x, int a, char *p)
{
    int f = *(int *)(p + 1168);
    if (!(f & 2) && !(f & 0x2000)) {
        return 2;
    }
    if (*(int *)(p + 544) == 0) {
        FUN_0013f450(a, p);
        *(int *)(p + 532) = 1;
    }
    if (*(int *)(p + 568) & 0x100) {
        return 2;
    }
    return 0;
}
