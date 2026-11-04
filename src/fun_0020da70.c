#include "symbols.h"

extern void FUN_0020da00(int, int, int, int, int, int, int, int, int, int);

/* FUN_0020da70 0x20DA70, 144 bytes */
void FUN_0020da70(int a0, int a1, int a2, int a3, int a4, int a5)
{
    int v = a5 & 0xffff;
    int b;
    int c;
    int d;

    if (v < 272) {
        b = (unsigned)v >> 7;
        c = v % 8;
        d = ((unsigned)v >> 3) - b * 16;
    } else {
        b = 2;
        c = v % 8;
        d = (v < 280) ? 11 : 12;
    }
    FUN_0020da00(a0, a1, a2, a3, a4, b, c << 5, d << 5, 32, 32);
}
