#include "symbols.h"

extern int FUN_00171ab0(int a);
extern int FUN_001672c0(int a, int b);

/* FUN_0016a000 0x16A000, 80 bytes */
int FUN_0016a000(int a)
{
    if (FUN_001672c0(FUN_00171ab0(*(int *)(a + 0xdc)), 0x30) != 0) {
        *(int *)(a + 0x498) |= 2;
    }
    return -1;
}
