#include "symbols.h"

extern int FUN_0013e440(void);

/* FUN_0013f600 0x13F600, 128 bytes */
int FUN_0013f600(int unused, char *p)
{
    int f = *(int *)(p + 568);
    if (!(f & 0x1000)) {
        *(int *)(p + 568) = f | 0x1000;
        *(short *)(p + 556) += (short)FUN_0013e440();
    }
    if (*(short *)(p + 556) > *(short *)(p + 552)) {
        return 1;
    }
    *(int *)(p + 568) &= ~0x1000;
    return 0;
}
