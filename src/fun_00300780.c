#include "symbols.h"
extern void FUN_003013a0(int);

/* fun_00300780 0x300780, 112 bytes */
extern unsigned char g_1cb0c40;

void FUN_00300780(void)
{
    int i;

    g_1c0a458 = g_1c0a490 + 0x10;
    for (i = 0; i < 3; i++) {
        if (g_1cb0c40 & (1 << i)) {
            FUN_003013a0(i);
        }
    }
    g_1cb0c40 = 0;
}
