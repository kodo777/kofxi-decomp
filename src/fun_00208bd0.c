#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00208bd0 0x208BD0, 144 bytes */
int FUN_00208bd0(unsigned char a0, unsigned int a1, unsigned short a2)
{
    int v = a1;
    a1 = (unsigned char)v;
    if (a2 & 0x10) {
        if (a1 != 0) {
            v = (unsigned char)(v - 1);
        }
    } else if (a2 & 0x40) {
        if (a1 != a0 - 1) {
            v = (unsigned char)(v + 1);
        }
    }
    if ((unsigned char)v != (unsigned char)a1) {
        FUN_0014e3f0(0x125, 0);
    }
    return v;
}
