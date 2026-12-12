#include "symbols.h"

extern unsigned char g_1cb0c40;
extern void (*g_1dfbe80)(void);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_002fdd00 0x2FDD00, 96 bytes */
void FUN_002fdd00(void)
{
    g_1cb0c40 |= 1;
    if ((unsigned short)(g_9bea22 | g_9bea2e) & 0x6000) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_1dfbe80);
    }
}
