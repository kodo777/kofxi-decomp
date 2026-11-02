#include "symbols.h"

extern int FUN_00166eb0(int a, int b, int c);
extern int FUN_001672c0(int a, int b);

/* FUN_00167260 0x167260, 96 bytes */
int FUN_00167260(int a, int b, unsigned short c)
{
    int t = b & 0xffff;
    int f = 0;
    if (t < 35) {
        if (c & 0x100) {
            f = 1;
        }
        if (FUN_00166eb0(a, b & 0xff, f) != 0) {
            return 1;
        }
        return 0;
    }
    return FUN_001672c0(a, t - 35) != 0;
}
