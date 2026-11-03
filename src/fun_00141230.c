#include "symbols.h"

/* FUN_00141230 0x141230, 80 bytes */
int FUN_00141230(int a0, int a1, char *p)
{
    int f = *(int *)(p + 568);
    if ((f & 0x400) || (f & 0x800)) {
        *(int *)(p + 532) = 1;
        return 2;
    }
    if (*(short *)(p + 524) == 0) {
        *(int *)(p + 532) = 1;
        return 2;
    }
    return 0;
}
