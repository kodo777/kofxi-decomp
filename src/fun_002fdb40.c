#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);
extern unsigned char g_1cb0c40;

/* FUN_002fdb40 0x2FDB40, 96 bytes */
void FUN_002fdb40(void)
{
    unsigned short buttons = pad_readButtons(3, 0, 0);

    g_1cb0c40 |= 1;
    if (buttons & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_1dfbe80);
    }
}
