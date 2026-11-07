/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

extern int FUN_0018e020(int, int, int);

/* FUN_0018c120 0x18C120, 208 bytes */
float FUN_0018c120(unsigned int a, int b, int c)
{
    unsigned int i = (a & 0xc) >> 2;
    unsigned char v = g_9bdb57[i * 0x248];
    if (v < 3) {
        return 1.0f;
    }
    if ((unsigned char)FUN_0018e020(b, c, 1) == 0) {
        return 1.0f;
    }
    return (float)(100 - ((unsigned)v >> 1) * 5 - 25) / 100.0f;
}
