#include "symbols.h"

extern int FUN_0018e020(int, int, int);

/* FUN_0018c120 0x18C120, 208 bytes */
float FUN_0018c120(unsigned int a, int b, int c)
{
    unsigned int i = (a & 0xc) >> 2;
    unsigned char v = g_9bdb57[i * 0x248];
    float r;
    if (v < 3) {
        r = 1.0f;
    } else if ((unsigned char)FUN_0018e020(b, c, 1) != 0) {
        int t = (int)((unsigned)v >> 1) * 5 + 25;
        r = (float)(100 - t) / 100.0f;
    } else {
        r = 1.0f;
    }
    return r;
}
