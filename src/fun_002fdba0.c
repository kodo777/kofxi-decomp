#include "symbols.h"

extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(int);
extern int g_1dfbe80;
extern int g_1dfbe84;
extern unsigned char g_1cb0c40;

/* FUN_002fdba0 0x2FDBA0, 256 bytes */
void FUN_002fdba0(void)
{
    unsigned short pad = pad_readButtons(3, 0, 0);
    int s0;

    if (g_1dfbe90 != 0) {
        g_1cb0c40 = g_1cb0c40 | 5;
    } else {
        g_1cb0c40 = g_1cb0c40 | 3;
    }
    s0 = pad & 0xFFFF;
    if (s0 & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        if (g_1dfbe90 != 0) {
            g_1dfbe90 = 0;
        } else {
            g_1dfbe90 = 1;
        }
    }
    if (s0 & 0x2000) {
        if (g_1dfbe90 != 0) {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(g_1dfbe84);
        } else {
            FUN_0014e3f0(0x126, 0);
            FUN_002099d0(g_1dfbe80);
        }
    }
}
