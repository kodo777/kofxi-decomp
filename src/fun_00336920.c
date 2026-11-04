#include "symbols.h"

extern unsigned short g_9bea26, g_9bea32;
extern void FUN_0014e3f0(int, int);

/* FUN_00336920 0x336920, 128 bytes */
int FUN_00336920(int a, int max)
{
    int v = a;
    unsigned int f = (unsigned short)(g_9bea26 | g_9bea32);

    if (f & 0xa0) {
        v += 1;
        if (f & 0x80) {
            v -= 2;
        }
        if (v < 0) {
            return 0;
        }
        if (v >= max) {
            return max;
        }
        FUN_0014e3f0(0x125, 0);
    }
    return v;
}
