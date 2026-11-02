#include "symbols.h"

extern void FUN_00171810(int a, int b);

/* fx_initAll8 0x1717D0, 64 bytes */
void fx_initAll8(void)
{
    int i = 0;
    do {
        FUN_00171810(i, 255);
        i++;
    } while (i < 8);
}
