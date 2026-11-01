#include "symbols.h"

extern void FUN_0017a360(int);

/* FUN_0017a3d0 0x17A3D0, 48 bytes */
void FUN_0017a3d0(int a)
{
    if (a > 255) {
        a = 255;
    }
    FUN_0017a360((a << 24) | 0xFFFFFF);
}
