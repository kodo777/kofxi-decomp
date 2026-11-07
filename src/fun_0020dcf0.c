#include "symbols.h"

extern void FUN_0020da00(int, int, int, int, int, int, int, int, int, int);

/* FUN_0020dcf0 0x20DCF0, 176 bytes */
void FUN_0020dcf0(int a0, int a1, int a2, int a3, int a4, unsigned short a5)
{
    int b;
    int c;
    int d;

    if (a5 < 272) {
        b = 2;
        c = a5 % 16;
        d = ((unsigned)a5 >> 4) + 4;
    } else if (a5 < 288) {
        b = 2;
        c = a5 % 16;
        d = 31;
    } else {
        b = 2;
        c = a5 % 16;
        d = 21;
    }
    FUN_0020da00(a0, a1, a2, a3, a4, b, c << 4, d << 4, 16, 16);
}
