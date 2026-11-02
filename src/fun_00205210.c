#include "symbols.h"

extern void FUN_00205180(int);

/* FUN_00205210 0x205210, 64 bytes */
void FUN_00205210(void)
{
    int i = 0;
    do {
        FUN_00205180(i);
        i++;
    } while (i < 16);
}
