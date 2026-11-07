#include "symbols.h"

extern void FUN_0020da70(int, int, int, int, int, int);

/* FUN_0020db80 0x20DB80, 176 bytes */
void FUN_0020db80(int a0, int a1, int a2, int a3, int a4, unsigned short *p)
{
    unsigned short v;

    for (v = *p; v != 0xffff; v = *p, a0 += 32) {
        if (v != 0xfffe) {
            FUN_0020da70(a0, a1, a2, a3, a4, v);
        }
        p++;
    }
}
