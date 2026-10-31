#include "symbols.h"

extern unsigned char g_3d3f10[][2];

/* FUN_00342800 0x342800, 160 bytes */
void FUN_00342800(int a, int b)
{
    int i;
    int found = -1;

    for (i = 0; i < 34; i++) {
        if (a == g_3d3f10[i][0]) {
            if (g_3d3f10[i][1] == 0xFF) {
                found = i;
                break;
            }
            if (b == g_3d3f10[i][1]) {
                found = i;
                break;
            }
        }
    }
    if (found >= 0) {
        if (g_9becb8[found] != 0xFF) {
            g_9becb8[found] = 0xFF;
            g_9e9718 |= 0x8000;
        }
    }
}
